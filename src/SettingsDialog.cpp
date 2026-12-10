//
// Created by Gulliver on 30.11.26.
//

#include <wx/app.h>
#include <wx/button.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/taskbar.h>

#include "WhisperApp.hpp"
#include "SettingsDialog.hpp"

// ----------------------------------------------------------------------------
// SettingsDialog implementation
// ----------------------------------------------------------------------------

wxBEGIN_EVENT_TABLE(SettingsDialog, wxDialog)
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
