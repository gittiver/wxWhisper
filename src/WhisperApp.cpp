#include "WhisperApp.hpp"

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

class MyTaskBarIcon : public wxTaskBarIcon {
public:
  enum {
    PU_EXIT = wxID_HIGHEST + 1,
    PU_WHISPER_PROCESS,
    PU_OPEN_LLAMA_IN_BROWSER,
    PU_OPEN_WHISPER_IN_BROWSER,
    PU_RECORD_FROM_MIC,

    PU_SETTINGS,
  };

#if defined(__WXOSX__) && wxOSX_USE_COCOA
  MyTaskBarIcon(wxTaskBarIconType iconType = wxTBI_DEFAULT_TYPE)
    : wxTaskBarIcon(iconType)
#else
  MyTaskBarIcon()
#endif
  {
  }

protected:
  wxMenu *CreatePopupMenu() override;

  void OnMenuExit(wxCommandEvent &);

  void OnSettings(wxCommandEvent &);

  void OnOpenLlamaInBrowser(wxCommandEvent &);

  void OnOpenWhisperInBrowser(wxCommandEvent &);

  void OnMenuRecordFromMic(wxCommandEvent &);

  void OnMenuUIRecordFromMic(wxUpdateUIEvent &);

  wxDECLARE_EVENT_TABLE();
};



wxBEGIN_EVENT_TABLE(wxWhisperApp, wxApp)
  EVT_END_PROCESS(MyTaskBarIcon::PU_WHISPER_PROCESS, wxWhisperApp::OnEndProcess)
  EVT_BUTTON(wxID_ABOUT, wxWhisperApp::OnAbout)

wxEND_EVENT_TABLE()


wxBEGIN_EVENT_TABLE(MyTaskBarIcon, wxTaskBarIcon)
  EVT_MENU(PU_EXIT, MyTaskBarIcon::OnMenuExit)
  EVT_MENU(PU_SETTINGS, MyTaskBarIcon::OnSettings)
  EVT_MENU(PU_OPEN_LLAMA_IN_BROWSER, MyTaskBarIcon::OnOpenLlamaInBrowser)
  EVT_MENU(PU_OPEN_WHISPER_IN_BROWSER, MyTaskBarIcon::OnOpenWhisperInBrowser)

  EVT_MENU(PU_RECORD_FROM_MIC, MyTaskBarIcon::OnMenuRecordFromMic)
  EVT_UPDATE_UI(PU_RECORD_FROM_MIC, MyTaskBarIcon::OnMenuUIRecordFromMic)
wxEND_EVENT_TABLE()

wxMenu *MyTaskBarIcon::CreatePopupMenu() {
  auto *menu = new wxMenu;
  menu->Append(PU_SETTINGS, "Settings");
  menu->AppendSeparator();
  menu->Append(PU_OPEN_LLAMA_IN_BROWSER, "Open Llama in default Browser");
  menu->Append(PU_OPEN_WHISPER_IN_BROWSER, "Transcribe Audio File");
  menu->AppendCheckItem(PU_RECORD_FROM_MIC, "Transcribe Micro Recording");
  menu->AppendSeparator();
  /* OSX has built-in quit menu for the dock menu, but not for the status item */
#ifdef __WXOSX__
  if (OSXIsStatusItem())
#endif
  {
    menu->AppendSeparator();
    menu->Append(PU_EXIT, "E&xit");
  }
  return menu;
}

void MyTaskBarIcon::OnMenuExit(wxCommandEvent &) {
  wxExit();
}

void MyTaskBarIcon::OnSettings(wxCommandEvent &) {
  wxGetApp().gs_dialog->Show(true);
}

void MyTaskBarIcon::OnOpenLlamaInBrowser(wxCommandEvent &) {
  wxLaunchDefaultBrowser("https://localhost:9931");
}

void MyTaskBarIcon::OnOpenWhisperInBrowser(wxCommandEvent &) {
  wxLaunchDefaultBrowser("https://localhost:8080");
}

void MyTaskBarIcon::OnMenuRecordFromMic(wxCommandEvent &event) {
  wxGetApp().is_whisper_record_running = !wxGetApp().is_whisper_record_running;
  if (!wxGetApp().is_whisper_record_running) {
    wxGetApp().whisper_record_subprocess.stop();
  } else {
    wxGetApp().whisper_record_subprocess.start();
  }
}

void MyTaskBarIcon::OnMenuUIRecordFromMic(wxUpdateUIEvent &event) {
  event.Check(wxGetApp().is_whisper_record_running);
}

IMPLEMENT_APP(wxWhisperApp)

bool wxWhisperApp::OnInit() {
  bool success = true;
  ::wxInitAllImageHandlers();

  if (!wxApp::OnInit()) {
    success = false;
  } else if (!wxTaskBarIcon::IsAvailable()) {
    wxMessageBox
    (
      "There appears to be no system tray support in your current environment. This sample may not behave as expected.",
      "Warning",
      wxOK | wxICON_EXCLAMATION
    );
  } else {
#if defined(__WXMSW__) && defined(wxUSE_CONFIG_NATIVE)
    auto cfg = wxConfig::Get();
#else
    auto cfg = new wxFileConfig("wxWhisper", "wxWhisper");
#endif
    wxConfig::Set(cfg); // defaults to ~/.config/wxWhisper.conf

    config.from(*cfg);

    if (config.first_run) {
      // TBD
      config.to(*cfg);
      cfg->Flush();
    }

    m_taskBarIcon = new MyTaskBarIcon();

    // we should be able to show up to 128 characters on Windows
    if (!m_taskBarIcon->SetIcon(wxArtProvider::GetBitmapBundle(wxART_WX_LOGO, wxART_OTHER, wxSize(32, 32)),
                                "wxWhisper\n"
                                "\n"
                                "\n"
                                ".")) {
      wxLogError("Could not set icon.");
    }

#if defined(__WXOSX__) && wxOSX_USE_COCOA
    m_dockIcon = new MyTaskBarIcon(wxTBI_DOCK);
    if (!m_dockIcon->SetIcon(wxArtProvider::GetBitmapBundle(wxART_WX_LOGO, wxART_OTHER, wxSize(32, 32)))) {
      wxLogError("Could not set icon.");
    }
#endif
  }

  // Create the main window
  gs_dialog = new SettingsDialog("wxWhisper Settings");
  gs_dialog->Show(false);

  if (config.llama_run_on_startup) {
    std::vector<std::string> cmd = {config.llama_options.executable, "serve"};
    process.set_cmd(cmd);
    process.start();
  }

  if (config.whisper_run_on_startup) {
    //  whisper_subprocess.start();
  }

  if (config.whisper_record_run_on_startup) {
    whisper_record_subprocess.start();
  }

  return success;
}

void wxWhisperApp::OnIdle()
{
}

int wxWhisperApp::OnExit() {
  process.stop();
  whisper_subprocess.stop();
  whisper_record_subprocess.stop();
  gs_dialog->Close(true);
  m_taskBarIcon->Destroy();

  return 0;
}

void wxWhisperApp::OnEndProcess(wxProcessEvent &event) {
  wxLogInfo("end process");
}

void wxWhisperApp::OnAbout(wxCommandEvent& WXUNUSED(event))
{
    constexpr const char* const title = "About wxLlama";
    constexpr const char* const message
        = "wxLlama llama in the tray, run local inference from llama.cpp\n"
        "\n"
        "(C) 2026 Frank Landgraf";

#if defined(__WXMSW__) && wxUSE_TASKBARICON_BALLOONS
    m_taskBarIcon->ShowBalloon(title, message, 15000,
        wxICON_INFORMATION,
        wxBitmapBundle::FromSVGFile("info.svg", wxSize(64, 64))
    );
#else // !__WXMSW__
    wxMessageBox(message, title, wxICON_INFORMATION | wxOK, GetTopWindow());
#endif // __WXMSW__/!__WXMSW__
}
