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
