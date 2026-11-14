//
// Created by Gulliver on 14.11.26.
//

#include "InferenceProcess.hpp"

#include <wx/log.h>
#include <wx/process.h>

void LlamaServeProcess::OnTerminate(int pid, int status) {
  wxLogInfo("process terminated");
}

void InferenceProcess::start() {
  auto pid = wxExecute("/opt/local/bin/llama serve",wxEXEC_ASYNC,&process);
  if (!pid) {
    wxLogError("process not found");
  } else {

  }
}

void InferenceProcess::stop() {
  auto error = wxProcess::Kill(process.GetPid());
  if (error!=wxKILL_OK) {
    wxLogError("process kill failed");
  }
}

