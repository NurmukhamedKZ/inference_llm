#!/usr/bin/env python3
"""Logging passthrough proxy: Hermes (Mac, 127.0.0.1:18080) -> Strata (Windows Tailscale :8080).
Logs each POST: message roles/lengths, tools hash, first-diff vs previous chat request,
and cached_tokens seen in the SSE stream. Full request bodies -> probe-requests.jsonl (local only).
"""
import hashlib, http.client, json, re, threading, time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

UPSTREAM = ("<tailscale-ip>", 8080)
LOG = open("/Users/nurma/.hermes/probe-proxy.log", "a", encoding="utf-8", buffering=1)
REQLOG = open("/Users/nurma/.hermes/probe-requests.jsonl", "a", encoding="utf-8", buffering=1)
prev_messages = None
lock = threading.Lock()

def content_chars(m):
    c = m.get("content")
    if isinstance(c, str):
        return len(c)
    if isinstance(c, list):
        return sum(len(p.get("text", "")) if isinstance(p, dict) else 0 for p in c)
    return 0

def summarize(msgs):
    return [(m.get("role"), content_chars(m)) for m in msgs]

class H(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self, *a):
        pass
    def _forward(self, method):
        global prev_messages
        length = int(self.headers.get("Content-Length") or 0)
        body = self.rfile.read(length) if length else b""
        info = {}
        if method == "POST" and body:
            try:
                j = json.loads(body)
            except Exception:
                j = {}
            msgs = j.get("messages") or []
            tools = j.get("tools") or []
            info = {"path": self.path, "model": j.get("model"), "stream": j.get("stream"),
                    "n_msgs": len(msgs), "summary": summarize(msgs),
                    "tools_n": len(tools),
                    "tools_sha": hashlib.sha256(json.dumps(tools, sort_keys=True).encode()).hexdigest()[:12],
                    "keys": sorted(j.keys())}
            with lock:
                if prev_messages is not None and self.path.rstrip("/").endswith("chat/completions"):
                    fd = None; chars_before = 0
                    for i, (a, b) in enumerate(zip(prev_messages, msgs)):
                        if a != b:
                            fd = i
                            chars_before = sum(content_chars(x) for x in msgs[:i])
                            break
                    if fd is None and len(msgs) != len(prev_messages):
                        fd = min(len(msgs), len(prev_messages))
                        chars_before = sum(content_chars(x) for x in msgs[:fd])
                    info["first_diff_msg"] = fd
                    info["chars_before_diff"] = chars_before
                    info["prev_n_msgs"] = len(prev_messages)
                if self.path.rstrip("/").endswith("chat/completions"):
                    prev_messages = msgs
            REQLOG.write(json.dumps({"ts": time.time(), "path": self.path, "body": j}, ensure_ascii=False) + "\n")
        conn = http.client.HTTPConnection(UPSTREAM[0], UPSTREAM[1], timeout=1800)
        headers = {k: v for k, v in self.headers.items()
                   if k.lower() not in ("host", "connection", "content-length")}
        t0 = time.time()
        try:
            conn.request(method, self.path, body=body if method == "POST" else None, headers=headers)
            resp = conn.getresponse()
        except Exception as e:
            msg = f"UPSTREAM-ERR {e}".encode()
            self.send_response(502); self.send_header("Content-Length", str(len(msg))); self.end_headers()
            self.wfile.write(msg)
            LOG.write(f"{time.strftime('%H:%M:%S')} ERR {method} {self.path} {e}\n")
            return
        self.send_response(resp.status, resp.reason)
        for k, v in resp.getheaders():
            if k.lower() not in ("transfer-encoding", "connection"):
                self.send_header(k, v)
        self.send_header("Connection", "close")
        self.end_headers()
        tail = b""; total = 0
        try:
            while True:
                chunk = resp.read1(65536)
                if not chunk:
                    break
                total += len(chunk)
                self.wfile.write(chunk); self.wfile.flush()
                tail = (tail + chunk)[-262144:]
        except (BrokenPipeError, ConnectionResetError):
            pass
        conn.close()
        cached = re.findall(rb'"cached_tokens"\s*:\s*(\d+)', tail)
        info.update({"status": resp.status, "secs": round(time.time() - t0, 2), "resp_bytes": total,
                     "cached_tokens_seen": [int(x) for x in cached[-3:]]})
        LOG.write(f"{time.strftime('%H:%M:%S')} {method} {json.dumps(info, ensure_ascii=False)}\n")
        self.close_connection = True
    def do_GET(self):
        self._forward("GET")
    def do_POST(self):
        self._forward("POST")

if __name__ == "__main__":
    LOG.write("PROXY-START\n")
    ThreadingHTTPServer(("127.0.0.1", 18080), H).serve_forever()
