//
// Created by Gulliver on 30.11.26.
//

#include <wx/button.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/stattext.h>

#include "SettingsDialog.hpp"

// ----------------------------------------------------------------------------
// SettingsDialog implementation
// ----------------------------------------------------------------------------

wxBEGIN_EVENT_TABLE(SettingsDialog, wxDialog)
    EVT_BUTTON(wxID_ABOUT, SettingsDialog::OnAbout)
    EVT_BUTTON(wxID_OK, SettingsDialog::OnOK)
    EVT_BUTTON(wxID_EXIT, SettingsDialog::OnExit)
    EVT_CLOSE(SettingsDialog::OnCloseWindow)
wxEND_EVENT_TABLE()

SettingsDialog::SettingsDialog(const wxString& title)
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

void SettingsDialog::OnAbout(wxCommandEvent& WXUNUSED(event))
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

void SettingsDialog::OnOK(wxCommandEvent& WXUNUSED(event))
{
    Show(false);
}

void SettingsDialog::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close(true);
}

void SettingsDialog::OnCloseWindow(wxCloseEvent& WXUNUSED(event))
{
    Destroy();
}
