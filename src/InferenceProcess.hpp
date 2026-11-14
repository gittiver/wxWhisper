//
// Created by Gulliver on 14.11.26.
//

#ifndef WX_WHISPER_INFERENCEPROCESS_HPP
#define WX_WHISPER_INFERENCEPROCESS_HPP
#include <memory>
#include <wx/process.h>

class LlamaServeProcess : public wxProcess {
public:
  LlamaServeProcess() = default;
  ~LlamaServeProcess() override = default;

  void OnTerminate(int pid, int status) override;
};

class InferenceProcess {
  public:
  InferenceProcess()=default;
  ~InferenceProcess()=default;

  void start();
  void stop();
  void OnTerminate(int pid, int status);
private:
  LlamaServeProcess process{};
};


#endif //WX_WHISPER_INFERENCEPROCESS_HPP
