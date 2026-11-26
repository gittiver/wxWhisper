//
// Created by Gulliver on 14.11.26.
//

#ifndef WX_WHISPER_INFERENCEPROCESS_HPP
#define WX_WHISPER_INFERENCEPROCESS_HPP
#include <memory>
#include <wx/process.h>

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
