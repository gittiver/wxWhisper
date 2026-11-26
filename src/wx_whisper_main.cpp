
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
#include <wx/stattext.h>
#include <wx/app.h>
#include <wx/config.h>
#include <wx/process.h>
#include <wx/utils.h> 

#include "LlamaProcess.hpp"
#include "WhisperProcess.hpp"

namespace {
  class MyTaskBarIcon : public wxTaskBarIcon {
  public:
      enum {
          PU_EXIT = wxID_HIGHEST + 1,
          PU_WHISPER_PROCESS,
          PU_OPEN_LLAMA_IN_BROWSER,
          PU_CHECKMARK,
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
    void OnSettings(wxCommandEvent&);
    void OnOpenLlamaInBrowser(wxCommandEvent&);
    void OnMenuCheckmark(wxCommandEvent& );

    void OnMenuUICheckmark(wxUpdateUIEvent &event);

    wxDECLARE_EVENT_TABLE();
  };
}

class MyDialog: public wxDialog
{
public:
  MyDialog(const wxString& title);
  virtual ~MyDialog() = default;

protected:
  void OnAbout(wxCommandEvent& event);
  void OnOK(wxCommandEvent& event);
  void OnExit(wxCommandEvent& event);
  void OnCloseWindow(wxCloseEvent& event);

  wxDECLARE_EVENT_TABLE();
};
class wxWhisperApp : public wxApp {
public:
  wxWhisperApp() = default;
  ~wxWhisperApp() override = default;

  bool OnInit() override;
  void OnIdle();
  int OnExit() override;

private:
  void OnEndProcess(wxProcessEvent& event);

  friend class MyTaskBarIcon;
  friend class MyDialog;
  MyTaskBarIcon* m_taskBarIcon{nullptr};
#if defined(__WXOSX__) && wxOSX_USE_COCOA
  MyTaskBarIcon* m_dockIcon{nullptr};
#endif
  MyDialog* gs_dialog{nullptr};
  bool check{true};
  LlamaProcess process{{""}};
  WhisperProcess whisper_subprocess{this};

  wxDECLARE_EVENT_TABLE();
};
DECLARE_APP(wxWhisperApp)

wxBEGIN_EVENT_TABLE(wxWhisperApp, wxApp)
EVT_END_PROCESS(MyTaskBarIcon::PU_WHISPER_PROCESS,wxWhisperApp::OnEndProcess)
wxEND_EVENT_TABLE()


wxBEGIN_EVENT_TABLE(MyTaskBarIcon, wxTaskBarIcon)
EVT_MENU(PU_EXIT, MyTaskBarIcon::OnMenuExit)
EVT_MENU(PU_SETTINGS, MyTaskBarIcon::OnSettings)
EVT_MENU(PU_OPEN_LLAMA_IN_BROWSER, MyTaskBarIcon::OnOpenLlamaInBrowser)
EVT_MENU(PU_CHECKMARK,MyTaskBarIcon::OnMenuCheckmark)
EVT_UPDATE_UI(PU_CHECKMARK,MyTaskBarIcon::OnMenuUICheckmark)
wxEND_EVENT_TABLE()

wxMenu *MyTaskBarIcon::CreatePopupMenu() {
  auto *menu = new wxMenu;
  menu->Append(PU_SETTINGS, "Settings");
  menu->AppendSeparator();
  menu->Append(PU_OPEN_LLAMA_IN_BROWSER, "Open Llama in default Browser");
  //menu->AppendSeparator();
  menu->AppendCheckItem(PU_CHECKMARK, "Test &check mark");
  menu->AppendSeparator();
  //wxMenu *submenu = new wxMenu;
  //submenu->Append(PU_SUB1, "One submenu");
  //submenu->AppendSeparator();
  //submenu->Append(PU_SUB2, "Another submenu");
  //menu->Append(PU_SUBMAIN, "Submenu", submenu);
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
  wxGetApp().gs_dialog->Close(true);
  wxExit();
}
void MyTaskBarIcon::OnSettings(wxCommandEvent &) {
  wxGetApp().gs_dialog->Show(true);
}

void MyTaskBarIcon::OnOpenLlamaInBrowser(wxCommandEvent&)
{
    wxLaunchDefaultBrowser("https://localhost:9931");
}
void MyTaskBarIcon::OnMenuCheckmark(wxCommandEvent& )
{
  wxGetApp().check = !wxGetApp().check;
  if (!wxGetApp().check) {
    wxGetApp().process.stop();
  } else {
    wxGetApp().process.start();
  }
}

void MyTaskBarIcon::OnMenuUICheckmark(wxUpdateUIEvent &event)
{
  event.Check(wxGetApp().check);
}

// ----------------------------------------------------------------------------
// MyDialog implementation
// ----------------------------------------------------------------------------

wxBEGIN_EVENT_TABLE(MyDialog, wxDialog)
    EVT_BUTTON(wxID_ABOUT, MyDialog::OnAbout)
    EVT_BUTTON(wxID_OK, MyDialog::OnOK)
    EVT_BUTTON(wxID_EXIT, MyDialog::OnExit)
    EVT_CLOSE(MyDialog::OnCloseWindow)
wxEND_EVENT_TABLE()

MyDialog::MyDialog(const wxString& title)
        : wxDialog(nullptr, wxID_ANY, title)
{
    wxSizer * const sizerTop = new wxBoxSizer(wxVERTICAL);

    wxSizerFlags flags;
    flags.DoubleBorder();

    sizerTop->Add(new wxStaticText
                      (
                        this,
                        wxID_ANY,
                        "Press 'Hide me' to hide this window, Exit to quit."
                      ), flags);

    sizerTop->Add(new wxStaticText
                      (
                        this,
                        wxID_ANY,
                        "Double-click on the taskbar icon to show me again."
                      ), flags);

    sizerTop->AddStretchSpacer()->SetMinSize(200, 50);

    wxSizer * const sizerBtns = new wxBoxSizer(wxHORIZONTAL);
    sizerBtns->Add(new wxButton(this, wxID_ABOUT, "&About"), flags);
    sizerBtns->Add(new wxButton(this, wxID_OK, "&Hide"), flags);
    sizerBtns->Add(new wxButton(this, wxID_EXIT, "E&xit"), flags);

    sizerTop->Add(sizerBtns, flags.Align(wxALIGN_CENTER_HORIZONTAL));
    SetSizerAndFit(sizerTop);
    Centre();
}

void MyDialog::OnAbout(wxCommandEvent& WXUNUSED(event))
{
    constexpr const char * const title = "About wxLlama";
    constexpr const char * const message
        = "wxLlama llama in the tray, run local inference from llama.cpp\n"
          "\n"
          "(C) 2026 Frank Landgraf";

#if defined(__WXMSW__) && wxUSE_TASKBARICON_BALLOONS
    wxGetApp().m_taskBarIcon->ShowBalloon(title, message, 15000,
                               wxICON_INFORMATION,
                               wxBitmapBundle::FromSVGFile("info.svg", wxSize(64, 64))
    );
#else // !__WXMSW__
    wxMessageBox(message, title, wxICON_INFORMATION|wxOK, this);
#endif // __WXMSW__/!__WXMSW__
}

void MyDialog::OnOK(wxCommandEvent& WXUNUSED(event))
{
    Show(false);
}

void MyDialog::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close(true);
}

void MyDialog::OnCloseWindow(wxCloseEvent& WXUNUSED(event))
{
    Destroy();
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
//#if defined(__WXMSW__) && defined(wxUSE_CONFIG_NATIVE)
      auto cfg = wxConfig::Get(); 
//#else
//    auto cfg = new wxFileConfig("wxWhisper","wxWhisper");
//#endif
    cfg->Write("/llama.cpp/executable","/opt/local/bin/llama");
    cfg->Write("/llama.cpp/param/command","serve");
    cfg->Flush();
    wxConfig::Set(cfg);   // defaults to ~/.config/wxWhisper.conf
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
  gs_dialog = new MyDialog("wxTaskBarIcon Test Dialog");

  gs_dialog->Show(false);
  std::vector<std::string> cmd {
    wxConfig::Get()->Read("/llama.cpp/executable").ToStdString(),
    wxConfig::Get()->Read("/llama.cpp/param/command").ToStdString()
  };
  process.set_cmd(cmd);
  process.start();
  whisper_subprocess.start();
  return success;
}

int wxWhisperApp::OnExit() {
  process.stop();
  whisper_subprocess.stop();
  return 0;
}

void wxWhisperApp::OnEndProcess(wxProcessEvent& event) {
  wxLogInfo("end process");
}
