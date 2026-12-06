//
// Created by Gulliver on 14.11.26.
//

#ifndef WX_WHISPER_INFERENCEPROCESS_HPP
#define WX_WHISPER_INFERENCEPROCESS_HPP

#include <wx/process.h>

/*===================================================================*/
/*  llama_options.hpp  –  C++ representation of llama.cpp arguments  */
/*===================================================================*/

#ifndef LLAMA_OPTIONS_HPP
#define LLAMA_OPTIONS_HPP

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>      // std::quoted
#include <utility>      // std::pair

// ------------------------------------------------------------------
//  LlamaOptions – a container for all command‑line arguments
// ------------------------------------------------------------------
struct LlamaOptions
{
    std::string executable{};
    std::string command{};
  /* ----------------------------------------------------------------
     *  Mandatory argument
     * ---------------------------------------------------------------- */
    /** Path to the quantised GGML model file.  Must be set before
        generating the command line. */
    std::string model{""};

    /* ----------------------------------------------------------------
     *  Optional arguments – default values are the same as those used by
     *  the vanilla `llama.cpp` binary.
     * ---------------------------------------------------------------- */

    /* Prompt (overrides the model prompt). */
    std::string prompt{""};

    /* Number of tokens to predict.  Default: 128. */
    int n_predict{128};

    /* Number of threads to use (0 → use hardware concurrency). */
    int threads{0};

    /* Number of layers to offload to GPU (0 → no offloading). */
    int n_gpu_layers{0};

    /* Size of the context window.  Default: 512. */
    int ctx_size{512};

    /* Batch size for generation.  Default: 512. */
    int batch_size{512};

    /* Random seed (0 → use current time). */
    int seed{0};

    /* Sampling temperature (1.0 → deterministic). */
    double temperature{1.0};

    /* Top‑k sampling limit.  Default: 40. */
    int top_k{40};

    /* Top‑p (nucleus) sampling limit.  Default: 0.9. */
    double top_p{0.9};

    /* Penalty for repeating tokens.  Default: 1.0. */
    double repeat_penalty{1.0};

    /* Number of tokens to consider for the repeat penalty.  Default: 64. */
    int repeat_last_n{64};

    /* Frequency penalty for tokens.  Default: 0.0. */
    double freq_penalty{0.0};

    /* Preserve the prompt when streaming.  Default: false. */
    bool preserve_prompt{false};

    /* Suppress non‑essential output.  Default: false. */
    bool quiet{false};

    /* ----------------------------------------------------------------
     *  LoRA adapter options
     * ---------------------------------------------------------------- */
    /** Path to a LoRA adapter file. */
    std::string lora_path{""};

    /** Base model path for LoRA (if different from the main model). */
    std::string lora_base{""};

    /** LoRA rank (default 8). */
    int lora_r{8};

    /** LoRA alpha (default 16). */
    int lora_alpha{16};

    /** LoRA dropout probability (default 0.0). */
    double lora_dropout{0.0};

    /** LoRA target modules (comma‑separated). */
    std::string lora_target{""};

    /** Optional name for the LoRA adapter. */
    std::string lora_name{""};

    /** Merge LoRA weights into the base model in‑place.  Default: false. */
    bool lora_merge{false};

    /* ----------------------------------------------------------------
     *  Logit bias options
     * ---------------------------------------------------------------- */
    /** Path to a file containing logit bias key/value pairs. */
    std::string logit_bias_path{""};

    /** Explicit key=value pairs to bias logits. */
    std::vector<std::pair<std::string,std::string>> logit_bias{};

    /* ----------------------------------------------------------------
     *  Network / HTTP server options
     * ---------------------------------------------------------------- */
    /** Host/IP address to bind the HTTP server to. */
    std::string host{""};

    /** Port number for the HTTP server. */
    int port{0};

    /** Enable the HTTP server (listens on all interfaces). */
    bool listen{false};

    /** Run the server in local mode (no authentication). */
    bool local{false};

    /** Disable the HTTP interface. */
    bool no_http{false};

    /** Disable the libcurl HTTP backend (use libwebsockets only). */
    bool no_curl{false};

    /** Disable streaming responses over HTTP. */
    bool no_streaming{false};

    /** Disable the terminal UI. */
    bool no_tui{false};

    /** Disable memory‑mapped file loading. */
    bool no_mmap{false};

    /** Build a command line string that reproduces the current options.
        Flags are omitted when the value equals the default. */
    std::string toCommandLine(const std::string& executable) const;
};

#endif /* LLAMA_OPTIONS_HPP */

class LlamaProcess {
  public:
  explicit LlamaProcess(const std::vector<std::string>& cmd)
    : m_cmd(cmd) {
  }

  ~LlamaProcess() {
    if (process != nullptr) {
      stop();
    }
  };

  void set_cmd(const std::vector<std::string>& cmd) { m_cmd = cmd; }


  void start();
  void stop();
private:
  std::vector<std::string> m_cmd{};
  wxProcess* process{nullptr};
};


#endif //WX_WHISPER_INFERENCEPROCESS_HPP
