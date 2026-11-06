"""SSD read throughput, bypassing the macOS page cache (F_NOCACHE).

Usage: python3 bench_ssd.py <test_file> [size_gb]
Measures what matters for streaming weights: big sequential reads and
random expert-sized chunks, at queue depth 1 and with parallel readers.
"""
import fcntl, os, random, sys, time
from concurrent.futures import ThreadPoolExecutor

F_NOCACHE = 48  # macOS: don't keep this file's pages in the unified buffer cache
MB = 1 << 20


def make_file(path, size):
    if os.path.exists(path) and os.path.getsize(path) == size:
        return
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC)
    fcntl.fcntl(fd, F_NOCACHE, 1)
    buf = os.urandom(64 * MB)  # random so APFS can't compress/dedupe
    for _ in range(size // len(buf)):
        os.write(fd, buf)
    os.fsync(fd)
    os.close(fd)


def read_bench(path, size, chunk, threads, total, randomized):
    fd = os.open(path, os.O_RDONLY)
    fcntl.fcntl(fd, F_NOCACHE, 1)
    n = total // chunk
    if randomized:
        offsets = [random.randrange(size // chunk) * chunk for _ in range(n)]
    else:
        offsets = [(i * chunk) % size for i in range(n)]
    t = time.perf_counter()
    with ThreadPoolExecutor(threads) as ex:  # os.pread releases the GIL
        done = sum(len(b) for b in ex.map(lambda o: os.pread(fd, chunk, o), offsets))
    dt = time.perf_counter() - t
    os.close(fd)
    assert done == n * chunk, "short read"
    return done / dt / 1e9


if __name__ == "__main__":
    path = sys.argv[1]
    size = int(float(sys.argv[2]) if len(sys.argv) > 2 else 8) * 1024 * MB
    make_file(path, size)
    total = min(size, 4096 * MB)
    print(f"{'pattern':<12}{'chunk':>8}{'threads':>9}{'GB/s':>8}")
    for randomized in (False, True):
        for chunk in (2 * MB, 16 * MB):
            for threads in (1, 4, 8):
                gbs = read_bench(path, size, chunk, threads, total, randomized)
                name = "random" if randomized else "sequential"
                print(f"{name:<12}{chunk // MB:>6}MB{threads:>9}{gbs:>8.2f}", flush=True)
