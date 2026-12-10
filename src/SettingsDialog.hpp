//
// Created by Gulliver on 30.11.26.
//

#ifndef WX_WHISPER_SETTINGSDIALOG_HPP
#define WX_WHISPER_SETTINGSDIALOG_HPP

#include<wx/dialog.h>

class SettingsDialog : public wxDialog
{
public:
  SettingsDialog(const wxString& title);
  virtual ~SettingsDialog() = default;

protected:
  void OnAbout(wxCommandEvent& event);
  void OnOK(wxCommandEvent& event);
  void OnExit(wxCommandEvent& event);
  void OnCloseWindow(wxCloseEvent& event);

  wxDECLARE_EVENT_TABLE();
};


#endif //WX_WHISPER_SETTINGSDIALOG_HPP
