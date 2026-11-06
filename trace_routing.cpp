// Routing trace for IMPROVEMENTS.md B3: which experts every token picks, in every layer.
//
// Runs real prompts (chat template, no thinking) through llama.cpp on the CPU and, through the
// graph eval callback, copies chosen tensors out as they are computed:
//   ffn_moe_topk-<L>         int32 [10, tokens]   expert ids chosen by the router
//   ffn_moe_weights_norm-<L> f32   [1?, 10, tokens] their weights
//   ffn_moe_logits-<L>       f32   [512, tokens]  router scores for all experts
//   --input NAME             the router's input [2560, tokens] (for next-layer prefetch, P1)
//
// Build: clang++ -std=c++17 -O2 trace_routing.cpp -I/opt/homebrew/include -L/opt/homebrew/lib \
//          -lllama -lggml -lggml-base -o build/trace_routing
// Usage: build/trace_routing -m <first shard> -p data/trace_prompts.txt -o results/trace-<date>
//          [-n 128] [--input NAME] [--list]
//   --list   decode one token and print every graph tensor name (layer suffix stripped), op,
//            type and shape, then exit; use it to find the router input's name.
//
// Output in -o: index.tsv (kind prompt phase step layer ne0 ne1 ne2 type offset bytes),
// <kind>.bin (raw rows, in index order), tokens.tsv (prompt phase pos id piece), meta.txt.
// phase: 0 = prompt (prefill), 1 = generated. Sampling: temp 0.7, top_p 0.8, top_k 20, seed 42.

#include "ggml-backend.h"
#include "ggml.h"
#include "llama.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Trace {
    std::string dir;
    std::vector<std::string> kinds;  // name prefixes to dump
    bool list = false;
    std::set<std::string> listed;
    int prompt = 0, phase = 0, step = 0;
    std::map<std::string, FILE *> bins;
    std::map<std::string, long> offsets;
    FILE * index = nullptr;
    std::vector<char> row;
};

static std::string base_name(const char * name, int * layer) {
    std::string s(name);
    auto dash = s.rfind('-');
    *layer = -1;
    if (dash != std::string::npos && dash + 1 < s.size() &&
        s.find_first_not_of("0123456789", dash + 1) == std::string::npos) {
        *layer = std::stoi(s.substr(dash + 1));
        return s.substr(0, dash);
    }
    return s;
}

static bool on_tensor(ggml_tensor * t, bool ask, void * ud) {
    auto * tr = (Trace *) ud;
    int layer;
    std::string kind = base_name(t->name, &layer);
    if (tr->list) {
        if (!ask && tr->listed.insert(kind).second) {
            printf("%-40s %-14s %-6s [%lld, %lld, %lld, %lld]\n", kind.c_str(), ggml_op_desc(t),
                   ggml_type_name(t->type), (long long) t->ne[0], (long long) t->ne[1],
                   (long long) t->ne[2], (long long) t->ne[3]);
        }
        return true;  // ask for everything so every tensor is reported once
    }
    bool wanted = false;
    for (auto & k : tr->kinds) wanted |= (kind == k);
    if (ask || !wanted) return wanted;

    // Copy row by row: the tensor may be a strided view (top-k is a view of an argsort).
    size_t row_bytes = ggml_row_size(t->type, t->ne[0]);
    FILE *& bin = tr->bins[kind];
    if (!bin) bin = fopen((tr->dir + "/" + kind + ".bin").c_str(), "wb");
    long start = tr->offsets[kind];
    bool host = t->buffer && ggml_backend_buffer_is_host(t->buffer);
    tr->row.resize(row_bytes);
    for (int64_t i3 = 0; i3 < t->ne[3]; i3++)
        for (int64_t i2 = 0; i2 < t->ne[2]; i2++)
            for (int64_t i1 = 0; i1 < t->ne[1]; i1++) {
                size_t off = i1 * t->nb[1] + i2 * t->nb[2] + i3 * t->nb[3];
                if (host) memcpy(tr->row.data(), (char *) t->data + off, row_bytes);
                else ggml_backend_tensor_get(t, tr->row.data(), off, row_bytes);
                fwrite(tr->row.data(), 1, row_bytes, bin);
            }
    long bytes = (long) (row_bytes * t->ne[1] * t->ne[2] * t->ne[3]);
    tr->offsets[kind] = start + bytes;
    fprintf(tr->index, "%s\t%d\t%d\t%d\t%d\t%lld\t%lld\t%lld\t%s\t%ld\t%ld\n", kind.c_str(), tr->prompt,
            tr->phase, tr->step, layer, (long long) t->ne[0], (long long) t->ne[1],
            (long long) (t->ne[2] * t->ne[3]), ggml_type_name(t->type), start, bytes);
    return true;
}

static std::string piece(const llama_vocab * vocab, llama_token id) {
    char buf[256];
    int n = llama_token_to_piece(vocab, id, buf, sizeof buf, 0, true);
    std::string s(buf, n > 0 ? n : 0), out;
    for (char c : s) out += c == '\n' ? std::string("\\n") : c == '\t' ? std::string("\\t") : std::string(1, c);
    return out;
}

int main(int argc, char ** argv) {
    std::string model_path, prompts_path, input_name;
    int n_gen = 128;
    Trace tr;
    tr.kinds = {"ffn_moe_topk", "ffn_moe_weights_norm", "ffn_moe_logits"};
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); };
        if (a == "-m") model_path = next();
        else if (a == "-p") prompts_path = next();
        else if (a == "-o") tr.dir = next();
        else if (a == "-n") n_gen = std::stoi(next());
        else if (a == "--input") input_name = next();
        else if (a == "--list") tr.list = true;
        else { fprintf(stderr, "unknown argument %s\n", a.c_str()); return 1; }
    }
    if (model_path.empty() || (!tr.list && (prompts_path.empty() || tr.dir.empty()))) {
        fprintf(stderr, "usage: %s -m model.gguf -p prompts.txt -o outdir [-n 128] [--input NAME] [--list]\n", argv[0]);
        return 1;
    }
    if (!input_name.empty()) tr.kinds.push_back(input_name);

    llama_backend_init();
    auto mp = llama_model_default_params();
    mp.n_gpu_layers = 0;                    // CPU: every traced tensor is in host memory
    mp.load_mode = LLAMA_LOAD_MODE_MMAP;    // the model is 5x the RAM
    mp.use_extra_bufts = false;             // no repack: it copies expert weights into swap
    llama_model * model = llama_model_load_from_file(model_path.c_str(), mp);
    if (!model) { fprintf(stderr, "failed to load model\n"); return 1; }
    const llama_vocab * vocab = llama_model_get_vocab(model);

    auto cp = llama_context_default_params();
    cp.n_ctx = 4096;
    cp.n_batch = cp.n_ubatch = 512;
    cp.n_threads = cp.n_threads_batch = 4;
    cp.cb_eval = on_tensor;
    cp.cb_eval_user_data = &tr;
    llama_context * ctx = llama_init_from_model(model, cp);
    if (!ctx) { fprintf(stderr, "failed to create context\n"); return 1; }

    std::vector<std::string> prompts;
    if (tr.list) prompts = {"Hi"};
    else {
        std::ifstream f(prompts_path);
        for (std::string line; std::getline(f, line);) {
            if (line.empty() || line[0] == '#') continue;
            std::string p;  // "\n" in the file means a newline
            for (size_t i = 0; i < line.size(); i++) {
                if (line[i] == '\\' && i + 1 < line.size() && line[i + 1] == 'n') { p += '\n'; i++; }
                else p += line[i];
            }
            prompts.push_back(p);
        }
        tr.index = fopen((tr.dir + "/index.tsv").c_str(), "w");
        fprintf(tr.index, "kind\tprompt\tphase\tstep\tlayer\tne0\tne1\tne2\ttype\toffset\tbytes\n");
    }
    FILE * toks = tr.list ? nullptr : fopen((tr.dir + "/tokens.tsv").c_str(), "w");
    if (toks) fprintf(toks, "prompt\tphase\tpos\tid\tpiece\n");

    auto sp = llama_sampler_chain_default_params();
    llama_sampler * smpl = llama_sampler_chain_init(sp);
    llama_sampler_chain_add(smpl, llama_sampler_init_top_k(20));
    llama_sampler_chain_add(smpl, llama_sampler_init_top_p(0.8f, 1));
    llama_sampler_chain_add(smpl, llama_sampler_init_temp(0.7f));
    llama_sampler_chain_add(smpl, llama_sampler_init_dist(42));

    for (size_t pi = 0; pi < prompts.size(); pi++) {
        llama_memory_clear(llama_get_memory(ctx), true);
        std::string text = "<|im_start|>user\n" + prompts[pi] +
                           "<|im_end|>\n<|im_start|>assistant\n<think>\n\n</think>\n\n";
        std::vector<llama_token> tokens(text.size() + 16);
        int n = llama_tokenize(vocab, text.c_str(), (int) text.size(), tokens.data(), (int) tokens.size(), false, true);
        tokens.resize(n);
        tr.prompt = (int) pi; tr.phase = 0; tr.step = 0;
        if (toks) for (int i = 0; i < n; i++) fprintf(toks, "%zu\t0\t%d\t%d\t%s\n", pi, i, tokens[i], piece(vocab, tokens[i]).c_str());
        if (llama_decode(ctx, llama_batch_get_one(tokens.data(), n)) != 0) { fprintf(stderr, "prompt decode failed\n"); return 1; }
        if (tr.list) break;
        fprintf(stderr, "prompt %zu: %d tokens, generating", pi, n);
        tr.phase = 1;
        for (int s = 0; s < n_gen; s++) {
            llama_token id = llama_sampler_sample(smpl, ctx, -1);
            if (llama_vocab_is_eog(vocab, id)) break;
            fprintf(toks, "%zu\t1\t%d\t%d\t%s\n", pi, n + s, id, piece(vocab, id).c_str());
            tr.step = s;
            if (llama_decode(ctx, llama_batch_get_one(&id, 1)) != 0) { fprintf(stderr, "decode failed\n"); return 1; }
            if (s % 16 == 0) fprintf(stderr, ".");
        }
        fprintf(stderr, "\n");
        fflush(tr.index); fflush(toks);
        for (auto & b : tr.bins) fflush(b.second);
    }

    for (auto & b : tr.bins) fclose(b.second);
    if (tr.index) fclose(tr.index);
    if (toks) fclose(toks);
    llama_sampler_free(smpl);
    llama_free(ctx);
    llama_model_free(model);
    return 0;
}
