#ifndef MAIN_FRAME_H
#define MAIN_FRAME_H

#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/grid.h>
#include <wx/textctrl.h>
#include <wx/button.h>
#include <wx/radiobox.h>
#include <wx/filedlg.h>
#include <wx/statbox.h>
#include "StringFrequencyAnalyzer.h"
#include "StreamStatistics.h"
#include "SequenceSearch.h"

class MainFrame : public wxFrame {
private:
    wxNotebook* notebook;
    
    
    StringFrequencyAnalyzer frequencyAnalyzer;
    StreamStatistics<int> streamStats;
    SequenceSearch<int> intSearch;
    SequenceSearch<char> charSearch;
    
    wxTextCtrl* substringLengthText;
    wxTextCtrl* maxElementsText;
    wxRadioBox* sourceTypeRadio;
    wxTextCtrl* filePathText;
    wxButton* browseButton;
    wxTextCtrl* manualInputText;
    wxButton* analyzeButton;
    wxGrid* resultsGrid;
    wxTextCtrl* logText;

    wxTextCtrl* statsMaxElementsText;
    wxRadioBox* statsSourceTypeRadio;
    wxTextCtrl* statsFilePathText;
    wxButton* statsBrowseButton;
    wxTextCtrl* statsManualInputText;
    wxButton* calculateStatsButton;
    wxGrid* statsResultsGrid;
    wxTextCtrl* statsLogText;

    wxRadioBox* searchDataTypeRadio;
    wxTextCtrl* searchValueText;
    wxTextCtrl* searchSubsequenceText;
    wxRadioBox* searchTypeRadio;
    wxTextCtrl* searchMaxElementsText;
    wxRadioBox* searchSourceTypeRadio;
    wxTextCtrl* searchFilePathText;
    wxButton* searchBrowseButton;
    wxTextCtrl* searchManualInputText;
    wxCheckBox* caseSensitiveCheck;
    wxButton* searchButton;
    wxGrid* searchResultsGrid;
    wxTextCtrl* searchLogText;

public:
    MainFrame(const wxString& title);
    
    wxPanel* CreateSubstringFrequencyPanel(wxWindow* parent);
    wxPanel* CreateStreamStatsPanel(wxWindow* parent);
    wxPanel* CreateSequenceSearchPanel(wxWindow* parent);
    
    void OnBrowseFile(wxCommandEvent& event);
    void OnAnalyzeSubstrings(wxCommandEvent& event);
    void OnSourceTypeChanged(wxCommandEvent& event);

    void OnStatsBrowseFile(wxCommandEvent& event);
    void OnCalculateStats(wxCommandEvent& event);
    void OnStatsSourceTypeChanged(wxCommandEvent& event);

    void OnSearchBrowseFile(wxCommandEvent& event);
    void OnSearch(wxCommandEvent& event);
    void OnSearchSourceTypeChanged(wxCommandEvent& event);
    void OnSearchDataTypeChanged(wxCommandEvent& event);

    void UpdateFrequencyResults(const std::vector<std::pair<std::string, int>>& results);
    void UpdateStatsResults(const StreamStatistics<int>& stats);
    void UpdateSearchResults(const SequenceSearch<int>& search);
    void UpdateSearchResults(const SequenceSearch<char>& search);
    void LogMessage(wxTextCtrl* logCtrl, const wxString& message, bool isError = false);
    
    wxDECLARE_EVENT_TABLE();
};

#endif