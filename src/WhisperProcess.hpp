//
// Created by Gulliver on 21.11.26.
//

#ifndef WX_WHISPER_WHISPERPROCESS_HPP
#define WX_WHISPER_WHISPERPROCESS_HPP

#include <cstdint>
#include <wx/process.h>
#include <wx/config.h>

class WhisperProcess {
public:
  struct config {
    static constexpr const char* const TOPIC="whisper";
    static constexpr const char* const EXECUTABLE="executable";
    static constexpr const char* const ARGUMENTS="arguments";
    static constexpr const char* const HOST="host";
    static constexpr const char* const PORT="port";

    std::string executable{};
    std::string host{};
    uint16_t port{};
    std::string arguments{};

    static const config DEFAULT;
    static config from(wxConfigBase* config);
  };


  WhisperProcess(wxEvtHandler *parent):
  m_parent(parent) {
    cfg = WhisperProcess::config::from(wxConfig::Get());
  };
  ~WhisperProcess() {
    if (process != nullptr) {
      stop();
    }
  };

  void start();
  void stop();
private:
  config cfg;
  wxEvtHandler* m_parent;
  wxProcess* process{nullptr};

};


#endif //WX_WHISPER_WHISPERPROCESS_HPP
