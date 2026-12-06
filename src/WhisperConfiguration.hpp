//
// Created by Gulliver on 30.11.26.
//

#ifndef WX_WHISPER_WHISPERCONFIGURATION_HPP
#define WX_WHISPER_WHISPERCONFIGURATION_HPP

#include <map>
#include <wx/confbase.h>
#include "LlamaProcess.hpp"
#include "WhisperProcess.hpp"

struct WhisperConfiguration {
  enum ProcessTypes {
    LLAMA_SUBPROCESS,
    WHISPER_SUBPROCESS,
    WHISPER_RECORD_SUBPROCESS,
  //  LLAMA_REMOTE
  };

  bool first_run{true};
  bool llama_run_on_startup;
  bool whisper_run_on_startup;
  bool whisper_record_run_on_startup;
  LlamaOptions llama_options;
  WhisperProcess::config whisper_options;
  WhisperProcess::config whisper_record_options;

  void to(wxConfigBase& config);
  void from(const wxConfigBase& config);

};


#endif //WX_WHISPER_WHISPERCONFIGURATION_HPP
