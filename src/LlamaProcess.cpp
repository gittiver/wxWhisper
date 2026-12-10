//
// Created by Gulliver on 14.11.26.
//

#include "LlamaProcess.hpp"

#include <wx/log.h>
#include <wx/process.h>

class LlamaSubProcess : public wxProcess {
public:
  LlamaSubProcess(LlamaProcess *parent) : parent(parent) {
  };

  ~LlamaSubProcess() override = default;

  void OnTerminate(int pid, int status) override;

private:
  LlamaProcess *parent;
};

void LlamaSubProcess::OnTerminate(int pid, int status) {
  wxLogInfo("process terminated");
  if (parent) {
    // TBD
    wxLogInfo("parent notified");
  }
}

/* ------------------------------------------------------------------ */
/*  constexpr instance with all default values                        */
/* ------------------------------------------------------------------ */
inline constexpr LlamaOptions default_llama_options{
  "",
  "serve",
  /* model */ "",

  /* prompt */ "",

  /* n_predict */ 128,
  /* threads */ 0,
  /* n_gpu_layers */ 0,
  /* ctx_size */ 512,
  /* batch_size */ 512,
  /* seed */ 0,
  /* temperature */ 1.0,
  /* top_k */ 40,
  /* top_p */ 0.9,
  /* repeat_penalty */ 1.0,
  /* repeat_last_n */ 64,
  /* freq_penalty */ 0.0,
  /* preserve_prompt */ false,
  /* quiet */ false,

  /* lora_path */ "",
  /* lora_base */ "",
  /* lora_r */ 8,
  /* lora_alpha */ 16,
  /* lora_dropout */ 0.0,
  /* lora_target */ "",
  /* lora_name */ "",
  /* lora_merge */ false,

  /* logit_bias_path */ "",
  /* logit_bias */ {},

  /* host */ "",
  /* port */ 0,
  /* listen */ false,
  /* local */ false,
  /* no_http */ false,
  /* no_curl */ false,
  /* no_streaming */ false,
  /* no_tui */ false,
  /* no_mmap */ false
};

std::string LlamaOptions::toCommandLine(const std::string &executable) const {
  if (model.empty())
    throw std::runtime_error("model path is required");

  std::ostringstream cmd;
  cmd << executable;

  /* Mandatory model path */
  cmd << " --model " << std::quoted(model);

  /* Prompt (if not empty) */
  if (!prompt.empty())
    cmd << " --prompt " << std::quoted(prompt);

  /* Integer / double options – only emit if different from defaults */
  auto add_if_diff = [&](auto value, auto default_value, const char *flag) {
    if (value != default_value)
      cmd << " " << flag << " " << value;
  };

  add_if_diff(n_predict, 128, "--n_predict");
  add_if_diff(threads, 0, "--threads");
  add_if_diff(n_gpu_layers, 0, "--n_gpu_layers");
  add_if_diff(ctx_size, 512, "--ctx_size");
  add_if_diff(batch_size, 512, "--batch_size");
  add_if_diff(seed, 0, "--seed");

  add_if_diff(temperature, 1.0, "--temperature");
  add_if_diff(top_k, 40, "--top_k");
  add_if_diff(top_p, 0.9, "--top_p");
  add_if_diff(repeat_penalty, 1.0, "--repeat_penalty");
  add_if_diff(repeat_last_n, 64, "--repeat_last_n");
  add_if_diff(freq_penalty, 0.0, "--freq_penalty");

  /* Boolean flags – emit only when true */
  auto add_flag = [&](bool flag, const char *name) {
    if (flag)
      cmd << " " << name;
  };

  add_flag(preserve_prompt, "--preserve_prompt");
  add_flag(quiet, "--quiet");

  /* LoRA options */
  if (!lora_path.empty())
    cmd << " --lora " << std::quoted(lora_path);
  if (!lora_base.empty())
    cmd << " --lora_base " << std::quoted(lora_base);
  add_if_diff(lora_r, 8, "--lora_r");
  add_if_diff(lora_alpha, 16, "--lora_alpha");
  add_if_diff(lora_dropout, 0.0, "--lora_dropout");
  if (!lora_target.empty())
    cmd << " --lora_target " << std::quoted(lora_target);
  if (!lora_name.empty())
    cmd << " --lora_name " << std::quoted(lora_name);
  add_flag(lora_merge, "--lora_merge");

  /* Logit bias */
  if (!logit_bias_path.empty())
    cmd << " --logit_bias_path " << std::quoted(logit_bias_path);

  for (const auto &kv: logit_bias)
    cmd << " --logit_bias " << std::quoted(kv.first + "=" + kv.second);

  /* Network / HTTP server options */
  if (!host.empty())
    cmd << " --host " << std::quoted(host);
  if (port != 0)
    cmd << " --port " << port;
  add_flag(listen, "--listen");
  add_flag(local, "--local");
  add_flag(no_http, "--no-http");
  add_flag(no_curl, "--no-curl");
  add_flag(no_streaming, "--no-streaming");
  add_flag(no_tui, "--no-tui");
  add_flag(no_mmap, "--no-mmap");

  return cmd.str();
}

void LlamaProcess::start() {
  this->process = new LlamaSubProcess(this);
  std::string exec_cmd{};
  for (auto arg: this->m_cmd) {
    exec_cmd.append(arg).append(" ");
  }
  auto pid = wxExecute(exec_cmd, wxEXEC_ASYNC, process);
  if (!pid) {
    wxLogError("cmd not found, no process created");
    delete this->process;
    this->process = nullptr;
  } else {
  }
}

void LlamaProcess::stop() {
  if (this->process != nullptr) {
    auto error = wxProcess::Kill(process->GetPid());
    if (error != wxKILL_OK) {
      wxLogError("process kill failed");
    }
  }
}
