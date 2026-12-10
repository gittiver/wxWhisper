//
// Created by Gulliver on 21.11.26.
//

#include <wx/log.h>
#include "WhisperProcess.hpp"

const WhisperProcess::config WhisperProcess::config::DEFAULT{
  .executable = "/opt/local/bin/whisper-server"
};


WhisperProcess::config WhisperProcess::config::from(wxConfigBase* config) {
  WhisperProcess::config rval;
  config->SetPath(WhisperProcess::config::TOPIC);
  rval.executable = config->Read(WhisperProcess::config::EXECUTABLE,WhisperProcess::config::DEFAULT.executable);
  rval.host = config->Read(WhisperProcess::config::HOST,WhisperProcess::config::DEFAULT.host);
  rval.port = config->ReadLong(WhisperProcess::config::PORT,WhisperProcess::config::DEFAULT.port);
  rval.arguments = config->Read(WhisperProcess::config::ARGUMENTS,WhisperProcess::config::DEFAULT.arguments);
  return rval;
}

void WhisperProcess::start() {
  this->process = new wxProcess(m_parent);
  std::string exec_cmd{};
  exec_cmd.append(cfg.executable).append(" ");
  if (!cfg.host.empty()) {
    exec_cmd.append("--host ").append(cfg.host).append(" ");
  }
  if (cfg.port !=0) {
    exec_cmd.append("--port ").append(std::to_string(cfg.port)).append(" ");
  }

  if (!cfg.arguments.empty()) {
    exec_cmd.append(cfg.arguments);
  }

  auto pid = wxExecute(exec_cmd, wxEXEC_ASYNC, process);
  if (!pid) {
    wxLogError("cmd not found, no process created");
    delete this->process;
    this->process = nullptr;
  } else {
  }
}

void WhisperProcess::stop() {
  if (this->process != nullptr) {
    auto error = wxProcess::Kill(process->GetPid());
    if (error != wxKILL_OK) {
      wxLogError("process kill failed");
    }
  }
}
