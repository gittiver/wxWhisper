//
// Created by Gulliver on 30.11.26.
//

#include "WhisperConfiguration.hpp"
std::string to_string(WhisperConfiguration::ProcessTypes pt) {
switch (pt) {
  case WhisperConfiguration::LLAMA_SUBPROCESS:
    return "Llama_subprocess";
case WhisperConfiguration::WHISPER_SUBPROCESS:
    return "Whisper_subprocess";
case WhisperConfiguration::WHISPER_RECORD_SUBPROCESS:
    return "Whisper_record_subprocess";
}
return "";
}

void WhisperConfiguration::to(wxConfigBase& cfg) {
  cfg.SetPath("/"+ to_string(WhisperConfiguration::LLAMA_SUBPROCESS));
  cfg.Write("run_on_startup", llama_run_on_startup);
  cfg.Write("executable", wxString::FromUTF8(llama_options.executable));

  cfg.SetPath("/"+ to_string(WhisperConfiguration::WHISPER_SUBPROCESS));
  cfg.Write("run_on_startup", whisper_run_on_startup);
  cfg.Write("executable", wxString::FromUTF8(whisper_options.executable));

  cfg.SetPath("/"+ to_string(WhisperConfiguration::WHISPER_RECORD_SUBPROCESS));
  cfg.Write("run_on_startup", whisper_record_run_on_startup);
  cfg.Write("executable", wxString::FromUTF8(whisper_record_options.executable));

}

void WhisperConfiguration::from(const wxConfigBase& cfg) {
  first_run = cfg.ReadBool("/first_run",true);
  llama_run_on_startup = cfg.ReadBool("/" + to_string(WhisperConfiguration::LLAMA_SUBPROCESS)+"/run_on_startup",false);
  llama_options.executable = cfg.Read("/" + to_string(WhisperConfiguration::LLAMA_SUBPROCESS)+"/executable","llama.cpp");

  whisper_run_on_startup = cfg.ReadBool("/" + to_string(WhisperConfiguration::WHISPER_SUBPROCESS)+"/run_on_startup",false);
  whisper_options.executable = cfg.Read("/" + to_string(WhisperConfiguration::WHISPER_SUBPROCESS)+"/executable","whisper.cpp");

  whisper_record_run_on_startup = cfg.ReadBool("/" + to_string(WhisperConfiguration::WHISPER_RECORD_SUBPROCESS)+"/run_on_startup",false);
  whisper_record_options.executable = cfg.Read("/" + to_string(WhisperConfiguration::WHISPER_RECORD_SUBPROCESS)+"/executable","whisper.cpp");
}
