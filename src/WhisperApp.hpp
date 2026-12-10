#ifndef WX_WHISPER_APP_HPP
#define WX_WHISPER_APP_HPP

#include <wx/cmdproc.h>
#include <wx/menu.h>
#include <wx/image.h>
#include <wx/cmdline.h>
#include <wx/process.h>
#include <wx/msgdlg.h>
#include <wx/taskbar.h>
#include <wx/artprov.h>
#include <wx/sizer.h>
#include <wx/button.h>
#include <wx/app.h>
#include <wx/config.h>
#include <wx/utils.h>

#include "SettingsDialog.hpp"
#include "LlamaProcess.hpp"
#include "WhisperProcess.hpp"
#include "WhisperConfiguration.hpp"

class MyTaskBarIcon;

class wxWhisperApp : public wxApp {
public:
  wxWhisperApp() = default;

  ~wxWhisperApp() override = default;

  bool OnInit() override;

  void OnIdle();

  int OnExit() override;

private:
  void OnEndProcess(wxProcessEvent &event);
  void OnAbout(wxCommandEvent&);

  friend class MyTaskBarIcon;
  MyTaskBarIcon *m_taskBarIcon{nullptr};
#if defined(__WXOSX__) && wxOSX_USE_COCOA
  MyTaskBarIcon *m_dockIcon{nullptr};
#endif
  SettingsDialog *gs_dialog{nullptr};
  bool is_whisper_record_running{false};
  WhisperConfiguration config;
  LlamaProcess process{{""}};
  WhisperProcess whisper_subprocess{this};
  WhisperProcess whisper_record_subprocess{this};

  wxDECLARE_EVENT_TABLE();
};

DECLARE_APP(wxWhisperApp)

#endif // WX_WHISPER_APP_HPP
