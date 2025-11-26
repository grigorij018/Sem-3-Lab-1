#include "MainFrame.h"
#include <wx/sizer.h>
#include <wx/statline.h>
#include <wx/msgdlg.h>
#include <wx/filedlg.h>
#include <wx/tokenzr.h>
#include <wx/datetime.h>
#include <cstdlib>
#include <ctime>
#include <functional>

enum {
    ID_BrowseFile = 1001,
    ID_AnalyzeSubstrings,
    ID_SourceTypeRadio,
    ID_StatsBrowseFile,
    ID_CalculateStats,
    ID_StatsSourceTypeRadio,
    ID_SearchBrowseFile,
    ID_Search,
    ID_SearchSourceTypeRadio,
    ID_SearchDataTypeRadio,
    ID_SearchTypeRadio
};

wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
    EVT_BUTTON(ID_BrowseFile, MainFrame::OnBrowseFile)
    EVT_BUTTON(ID_AnalyzeSubstrings, MainFrame::OnAnalyzeSubstrings)
    EVT_RADIOBOX(ID_SourceTypeRadio, MainFrame::OnSourceTypeChanged)
    EVT_BUTTON(ID_StatsBrowseFile, MainFrame::OnStatsBrowseFile)
    EVT_BUTTON(ID_CalculateStats, MainFrame::OnCalculateStats)
    EVT_RADIOBOX(ID_StatsSourceTypeRadio, MainFrame::OnStatsSourceTypeChanged)
    EVT_BUTTON(ID_SearchBrowseFile, MainFrame::OnSearchBrowseFile)
    EVT_BUTTON(ID_Search, MainFrame::OnSearch)
    EVT_RADIOBOX(ID_SearchSourceTypeRadio, MainFrame::OnSearchSourceTypeChanged)
    EVT_RADIOBOX(ID_SearchDataTypeRadio, MainFrame::OnSearchDataTypeChanged)
wxEND_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(1000, 700)) {

    std::srand(std::time(nullptr));

    notebook = new wxNotebook(this, wxID_ANY);
    
    notebook->AddPage(CreateSubstringFrequencyPanel(notebook), "Частота подстрок (#10)");
    notebook->AddPage(CreateStreamStatsPanel(notebook), "Статистика потока (#4)");
    notebook->AddPage(CreateSequenceSearchPanel(notebook), "Поиск в последовательностях (#5)");
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    mainSizer->Add(notebook, 1, wxEXPAND | wxALL, 5);
    SetSizer(mainSizer);
    
    Centre();
}

wxPanel* MainFrame::CreateSubstringFrequencyPanel(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent);

    wxStaticBox* configBox = new wxStaticBox(panel, wxID_ANY, "Конфигурация анализа");
    wxStaticBoxSizer* configSizer = new wxStaticBoxSizer(configBox, wxVERTICAL);
    
    wxFlexGridSizer* inputSizer = new wxFlexGridSizer(2, 5, 5);
    inputSizer->AddGrowableCol(1);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Длина подстроки:"), 0, wxALIGN_CENTER_VERTICAL);
    substringLengthText = new wxTextCtrl(panel, wxID_ANY, "2");
    inputSizer->Add(substringLengthText, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Макс. элементов:"), 0, wxALIGN_CENTER_VERTICAL);
    maxElementsText = new wxTextCtrl(panel, wxID_ANY, "1000");
    inputSizer->Add(maxElementsText, 1, wxEXPAND);
    
    wxArrayString sourceChoices;
    sourceChoices.Add("Сгенерированные символы");
    sourceChoices.Add("Файл");
    sourceChoices.Add("Ручной ввод");
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Источник данных:"), 0, wxALIGN_CENTER_VERTICAL);
    sourceTypeRadio = new wxRadioBox(panel, ID_SourceTypeRadio, "", wxDefaultPosition, wxDefaultSize, sourceChoices, 1);
    inputSizer->Add(sourceTypeRadio, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Путь к файлу:"), 0, wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* fileSizer = new wxBoxSizer(wxHORIZONTAL);
    filePathText = new wxTextCtrl(panel, wxID_ANY);
    filePathText->Enable(false);
    browseButton = new wxButton(panel, ID_BrowseFile, "Обзор...");
    browseButton->Enable(false);
    fileSizer->Add(filePathText, 1, wxEXPAND);
    fileSizer->Add(browseButton, 0, wxLEFT, 5);
    inputSizer->Add(fileSizer, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Текст для анализа:"), 0, wxALIGN_TOP);
    manualInputText = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
    manualInputText->SetMinSize(wxSize(-1, 100));
    manualInputText->Enable(false);
    inputSizer->Add(manualInputText, 1, wxEXPAND);
    
    configSizer->Add(inputSizer, 1, wxEXPAND | wxALL, 5);
    
    analyzeButton = new wxButton(panel, ID_AnalyzeSubstrings, "Анализировать частоту подстрок");
    configSizer->Add(analyzeButton, 0, wxEXPAND | wxTOP, 5);

    resultsGrid = new wxGrid(panel, wxID_ANY);
    resultsGrid->CreateGrid(0, 2);
    resultsGrid->SetColLabelValue(0, "Подстрока");
    resultsGrid->SetColLabelValue(1, "Частота");
    resultsGrid->AutoSizeColumns();

    logText = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    logText->SetMinSize(wxSize(-1, 100));

    wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);
    panelSizer->Add(configSizer, 0, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Результаты:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(resultsGrid, 1, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Лог выполнения:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(logText, 1, wxEXPAND | wxALL, 5);
    
    panel->SetSizer(panelSizer);
    return panel;
}

wxPanel* MainFrame::CreateStreamStatsPanel(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent);

    wxStaticBox* configBox = new wxStaticBox(panel, wxID_ANY, "Конфигурация статистики");
    wxStaticBoxSizer* configSizer = new wxStaticBoxSizer(configBox, wxVERTICAL);
    
    wxFlexGridSizer* inputSizer = new wxFlexGridSizer(2, 5, 5);
    inputSizer->AddGrowableCol(1);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Макс. элементов:"), 0, wxALIGN_CENTER_VERTICAL);
    statsMaxElementsText = new wxTextCtrl(panel, wxID_ANY, "1000");
    inputSizer->Add(statsMaxElementsText, 1, wxEXPAND);
    
    wxArrayString statsSourceChoices;
    statsSourceChoices.Add("Сгенерированные числа");
    statsSourceChoices.Add("Файл");
    statsSourceChoices.Add("Ручной ввод");
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Источник данных:"), 0, wxALIGN_CENTER_VERTICAL);
    statsSourceTypeRadio = new wxRadioBox(panel, ID_StatsSourceTypeRadio, "", wxDefaultPosition, wxDefaultSize, statsSourceChoices, 1);
    inputSizer->Add(statsSourceTypeRadio, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Путь к файлу:"), 0, wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* statsFileSizer = new wxBoxSizer(wxHORIZONTAL);
    statsFilePathText = new wxTextCtrl(panel, wxID_ANY);
    statsFilePathText->Enable(false);
    statsBrowseButton = new wxButton(panel, ID_StatsBrowseFile, "Обзор...");
    statsBrowseButton->Enable(false);
    statsFileSizer->Add(statsFilePathText, 1, wxEXPAND);
    statsFileSizer->Add(statsBrowseButton, 0, wxLEFT, 5);
    inputSizer->Add(statsFileSizer, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Числа для анализа:"), 0, wxALIGN_TOP);
    statsManualInputText = new wxTextCtrl(panel, wxID_ANY, "1 2 3 4 5", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
    statsManualInputText->SetMinSize(wxSize(-1, 100));
    statsManualInputText->Enable(false);
    inputSizer->Add(statsManualInputText, 1, wxEXPAND);
    
    configSizer->Add(inputSizer, 1, wxEXPAND | wxALL, 5);
    
    calculateStatsButton = new wxButton(panel, ID_CalculateStats, "Вычислить статистику");
    configSizer->Add(calculateStatsButton, 0, wxEXPAND | wxTOP, 5);

    statsResultsGrid = new wxGrid(panel, wxID_ANY);
    statsResultsGrid->CreateGrid(0, 2);
    statsResultsGrid->SetColLabelValue(0, "Параметр");
    statsResultsGrid->SetColLabelValue(1, "Значение");

    statsLogText = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    statsLogText->SetMinSize(wxSize(-1, 100));

    wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);
    panelSizer->Add(configSizer, 0, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Результаты:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(statsResultsGrid, 1, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Лог выполнения:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(statsLogText, 1, wxEXPAND | wxALL, 5);
    
    panel->SetSizer(panelSizer);
    return panel;
}

wxPanel* MainFrame::CreateSequenceSearchPanel(wxWindow* parent) {
    wxPanel* panel = new wxPanel(parent);

    wxStaticBox* configBox = new wxStaticBox(panel, wxID_ANY, "Конфигурация поиска");
    wxStaticBoxSizer* configSizer = new wxStaticBoxSizer(configBox, wxVERTICAL);
    
    wxFlexGridSizer* inputSizer = new wxFlexGridSizer(2, 5, 5);
    inputSizer->AddGrowableCol(1);

    wxArrayString dataTypeChoices;
    dataTypeChoices.Add("Целые числа");
    dataTypeChoices.Add("Символы");
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Тип данных:"), 0, wxALIGN_CENTER_VERTICAL);
    searchDataTypeRadio = new wxRadioBox(panel, ID_SearchDataTypeRadio, "", wxDefaultPosition, wxDefaultSize, dataTypeChoices, 1);
    inputSizer->Add(searchDataTypeRadio, 1, wxEXPAND);

    wxArrayString searchTypeChoices;
    searchTypeChoices.Add("Поиск значения");
    searchTypeChoices.Add("Поиск подпоследовательности");
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Тип поиска:"), 0, wxALIGN_CENTER_VERTICAL);
    searchTypeRadio = new wxRadioBox(panel, ID_SearchTypeRadio, "", wxDefaultPosition, wxDefaultSize, searchTypeChoices, 1);
    inputSizer->Add(searchTypeRadio, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Значение для поиска:"), 0, wxALIGN_CENTER_VERTICAL);
    searchValueText = new wxTextCtrl(panel, wxID_ANY, "5");
    inputSizer->Add(searchValueText, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Подпоследовательность:"), 0, wxALIGN_CENTER_VERTICAL);
    searchSubsequenceText = new wxTextCtrl(panel, wxID_ANY, "1,2,3");
    inputSizer->Add(searchSubsequenceText, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Макс. элементов:"), 0, wxALIGN_CENTER_VERTICAL);
    searchMaxElementsText = new wxTextCtrl(panel, wxID_ANY, "1000");
    inputSizer->Add(searchMaxElementsText, 1, wxEXPAND);
    
    wxArrayString searchSourceChoices;
    searchSourceChoices.Add("Сгенерированные данные");
    searchSourceChoices.Add("Файл");
    searchSourceChoices.Add("Ручной ввод");
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Источник данных:"), 0, wxALIGN_CENTER_VERTICAL);
    searchSourceTypeRadio = new wxRadioBox(panel, ID_SearchSourceTypeRadio, "", wxDefaultPosition, wxDefaultSize, searchSourceChoices, 1);
    inputSizer->Add(searchSourceTypeRadio, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Путь к файлу:"), 0, wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* searchFileSizer = new wxBoxSizer(wxHORIZONTAL);
    searchFilePathText = new wxTextCtrl(panel, wxID_ANY);
    searchFilePathText->Enable(false);
    searchBrowseButton = new wxButton(panel, ID_SearchBrowseFile, "Обзор...");
    searchBrowseButton->Enable(false);
    searchFileSizer->Add(searchFilePathText, 1, wxEXPAND);
    searchFileSizer->Add(searchBrowseButton, 0, wxLEFT, 5);
    inputSizer->Add(searchFileSizer, 1, wxEXPAND);
    
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, "Данные для поиска:"), 0, wxALIGN_TOP);
    searchManualInputText = new wxTextCtrl(panel, wxID_ANY, "1 2 3 4 5 3 6 3", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
    searchManualInputText->SetMinSize(wxSize(-1, 100));
    searchManualInputText->Enable(false);
    inputSizer->Add(searchManualInputText, 1, wxEXPAND);
    
    caseSensitiveCheck = new wxCheckBox(panel, wxID_ANY, "Учитывать регистр (для символов)");
    caseSensitiveCheck->SetValue(true);
    inputSizer->Add(new wxStaticText(panel, wxID_ANY, ""), 0);
    inputSizer->Add(caseSensitiveCheck, 1, wxEXPAND);
    
    configSizer->Add(inputSizer, 1, wxEXPAND | wxALL, 5);
    
    searchButton = new wxButton(panel, ID_Search, "Выполнить поиск");
    configSizer->Add(searchButton, 0, wxEXPAND | wxTOP, 5);
    
    searchResultsGrid = new wxGrid(panel, wxID_ANY);
    searchResultsGrid->CreateGrid(0, 2);
    searchResultsGrid->SetColLabelValue(0, "Позиция");
    searchResultsGrid->SetColLabelValue(1, "Значение");
    
    searchLogText = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    searchLogText->SetMinSize(wxSize(-1, 100));
    
    wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);
    panelSizer->Add(configSizer, 0, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Результаты поиска:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(searchResultsGrid, 1, wxEXPAND | wxALL, 5);
    panelSizer->Add(new wxStaticText(panel, wxID_ANY, "Лог выполнения:"), 0, wxTOP | wxLEFT, 5);
    panelSizer->Add(searchLogText, 1, wxEXPAND | wxALL, 5);
    
    panel->SetSizer(panelSizer);
    return panel;
}

void MainFrame::OnBrowseFile(wxCommandEvent& event) {
    wxFileDialog openFileDialog(this, "Выберите файл для анализа", "", "",
                               "Text files (*.txt)|*.txt|All files (*.*)|*.*", 
                               wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    
    if (openFileDialog.ShowModal() == wxID_CANCEL) return;
    
    filePathText->SetValue(openFileDialog.GetPath());
}

void MainFrame::OnAnalyzeSubstrings(wxCommandEvent& event) {
    try {
        LogMessage(logText, "Начинаем анализ частоты подстрок...");
        
        long substringLength, maxElements;
        if (!substringLengthText->GetValue().ToLong(&substringLength) || substringLength <= 0) {
            LogMessage(logText, "Ошибка: длина подстроки должна быть положительным числом", true);
            return;
        }
        if (!maxElementsText->GetValue().ToLong(&maxElements) || maxElements <= 0) {
            LogMessage(logText, "Ошибка: максимальное количество элементов должно быть положительным числом", true);
            return;
        }
        
        frequencyAnalyzer = StringFrequencyAnalyzer(substringLength);
        
        int sourceType = sourceTypeRadio->GetSelection();
        
        if (sourceType == 0) {
            std::function<char(Sequence<char>*)> randomCharRule = [](Sequence<char>* context) -> char {
                return 'a' + (std::rand() % 26);
            };
            
            LazySequence<char> charSeq(randomCharRule, new ArraySequence<char>());
            frequencyAnalyzer.AnalyzeFromLazySequence(&charSeq, maxElements);
            LogMessage(logText, "Анализ сгенерированных символов завершен");
            
        } else if (sourceType == 1) {
            wxString filePath = filePathText->GetValue();
            if (filePath.empty()) {
                LogMessage(logText, "Ошибка: выберите файл", true);
                return;
            }
            
            ReadOnlyStream<char> fileStream(filePath.ToStdString());
            frequencyAnalyzer.AnalyzeFromStream(&fileStream, maxElements);
            LogMessage(logText, wxString::Format("Анализ файла %s завершен", filePath));
            
        } else if (sourceType == 2) {
            wxString text = manualInputText->GetValue();
            if (text.empty()) {
                LogMessage(logText, "Ошибка: введите текст для анализа", true);
                return;
            }

            std::vector<char> chars(text.begin(), text.end());
            LazySequence<char> manualSeq(chars.data(), chars.size());
            frequencyAnalyzer.AnalyzeFromLazySequence(&manualSeq, maxElements);
            LogMessage(logText, "Анализ ручного ввода завершен");
        }

        auto topResults = frequencyAnalyzer.GetTopFrequencies(20);
        UpdateFrequencyResults(topResults);
        
        LogMessage(logText, wxString::Format("Анализ завершен. Найдено %d уникальных подстрок", 
                                           (int)frequencyAnalyzer.GetAllFrequencies().size()));
        
    } catch (const std::exception& e) {
        LogMessage(logText, wxString::Format("Ошибка: %s", e.what()), true);
    }
}

void MainFrame::OnSourceTypeChanged(wxCommandEvent& event) {
    int selection = sourceTypeRadio->GetSelection();
    filePathText->Enable(selection == 1);
    browseButton->Enable(selection == 1);
    manualInputText->Enable(selection == 2);
}

void MainFrame::OnStatsBrowseFile(wxCommandEvent& event) {
    wxFileDialog openFileDialog(this, "Выберите файл с числами", "", "",
                               "Binary files (*.bin)|*.bin|Text files (*.txt)|*.txt|All files (*.*)|*.*", 
                               wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    
    if (openFileDialog.ShowModal() == wxID_CANCEL) return;
    
    statsFilePathText->SetValue(openFileDialog.GetPath());
}

void MainFrame::OnCalculateStats(wxCommandEvent& event) {
    try {
        LogMessage(statsLogText, "Вычисляем статистику потока...");
        
        long maxElements;
        if (!statsMaxElementsText->GetValue().ToLong(&maxElements) || maxElements <= 0) {
            LogMessage(statsLogText, "Ошибка: максимальное количество элементов должно быть положительным числом", true);
            return;
        }
        
        streamStats = StreamStatistics<int>();
        
        int sourceType = statsSourceTypeRadio->GetSelection();
        
        if (sourceType == 0) {
            std::function<int(Sequence<int>*)> randomNumberRule = [](Sequence<int>* context) -> int {
                return std::rand() % 100;
            };
            
            LazySequence<int> numberSeq(randomNumberRule, new ArraySequence<int>());
            streamStats.AnalyzeFromLazySequence(&numberSeq, maxElements);
            LogMessage(statsLogText, "Анализ сгенерированных чисел завершен");
            
        } else if (sourceType == 1) {
            wxString filePath = statsFilePathText->GetValue();
            if (filePath.empty()) {
                LogMessage(statsLogText, "Ошибка: выберите файл", true);
                return;
            }
            
            ReadOnlyStream<int> fileStream(filePath.ToStdString());
            streamStats.AnalyzeFromStream(&fileStream, maxElements);
            LogMessage(statsLogText, wxString::Format("Анализ файла %s завершен", filePath));
            
        } else if (sourceType == 2) {
            wxString text = statsManualInputText->GetValue();
            if (text.empty()) {
                LogMessage(statsLogText, "Ошибка: введите числа для анализа", true);
                return;
            }

            std::vector<int> numbers;
            wxStringTokenizer tokenizer(text, " ,;\t\n");
            while (tokenizer.HasMoreTokens()) {
                long value;
                if (tokenizer.GetNextToken().ToLong(&value)) {
                    numbers.push_back(value);
                }
            }
            
            if (numbers.empty()) {
                LogMessage(statsLogText, "Ошибка: не найдено чисел для анализа", true);
                return;
            }
            
            LazySequence<int> manualSeq(numbers.data(), numbers.size());
            streamStats.AnalyzeFromLazySequence(&manualSeq, maxElements);
            LogMessage(statsLogText, "Анализ ручного ввода завершен");
        }

        UpdateStatsResults(streamStats);
        
        LogMessage(statsLogText, wxString::Format("Статистика вычислена. Обработано %d элементов", 
                                                streamStats.GetCount()));
        
    } catch (const std::exception& e) {
        LogMessage(statsLogText, wxString::Format("Ошибка: %s", e.what()), true);
    }
}

void MainFrame::OnStatsSourceTypeChanged(wxCommandEvent& event) {
    int selection = statsSourceTypeRadio->GetSelection();
    statsFilePathText->Enable(selection == 1);
    statsBrowseButton->Enable(selection == 1);
    statsManualInputText->Enable(selection == 2);
}

void MainFrame::OnSearchBrowseFile(wxCommandEvent& event) {
    wxFileDialog openFileDialog(this, "Выберите файл для поиска", "", "",
                               "Binary files (*.bin)|*.bin|Text files (*.txt)|*.txt|All files (*.*)|*.*", 
                               wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    
    if (openFileDialog.ShowModal() == wxID_CANCEL) return;
    
    searchFilePathText->SetValue(openFileDialog.GetPath());
}

void MainFrame::OnSearch(wxCommandEvent& event) {
    try {
        LogMessage(searchLogText, "Выполняем поиск в последовательности...");
        
        long maxElements;
        if (!searchMaxElementsText->GetValue().ToLong(&maxElements) || maxElements <= 0) {
            LogMessage(searchLogText, "Ошибка: максимальное количество элементов должно быть положительным числом", true);
            return;
        }
        
        int dataType = searchDataTypeRadio->GetSelection();
        int searchType = searchTypeRadio->GetSelection();
        int sourceType = searchSourceTypeRadio->GetSelection();
        
        if (dataType == 0) {
            intSearch = SequenceSearch<int>();
            intSearch.SetCaseSensitive(caseSensitiveCheck->GetValue());
            
            if (searchType == 0) {
                long searchValue;
                if (!searchValueText->GetValue().ToLong(&searchValue)) {
                    LogMessage(searchLogText, "Ошибка: введите корректное значение для поиска", true);
                    return;
                }
                
                if (sourceType == 0) {
                    std::function<int(Sequence<int>*)> randomRule = [](Sequence<int>* context) -> int {
                        return std::rand() % 50;
                    };
                    LazySequence<int> seq(randomRule, new ArraySequence<int>());
                    intSearch.SearchInLazySequence(&seq, searchValue, maxElements);
                    
                } else if (sourceType == 1) {
                    wxString filePath = searchFilePathText->GetValue();
                    if (filePath.empty()) {
                        LogMessage(searchLogText, "Ошибка: выберите файл", true);
                        return;
                    }
                    ReadOnlyStream<int> stream(filePath.ToStdString());
                    intSearch.SearchInStream(&stream, searchValue, maxElements);
                    
                } else if (sourceType == 2) {
                    wxString text = searchManualInputText->GetValue();
                    std::vector<int> numbers;
                    wxStringTokenizer tokenizer(text, " ,;\t\n");
                    while (tokenizer.HasMoreTokens()) {
                        long value;
                        if (tokenizer.GetNextToken().ToLong(&value)) {
                            numbers.push_back(value);
                        }
                    }
                    if (numbers.empty()) {
                        LogMessage(searchLogText, "Ошибка: не найдено чисел для поиска", true);
                        return;
                    }
                    LazySequence<int> seq(numbers.data(), numbers.size());
                    intSearch.SearchInLazySequence(&seq, searchValue, maxElements);
                }
                
            } else {
                wxString subsequenceText = searchSubsequenceText->GetValue();
                std::vector<int> subsequence;
                wxStringTokenizer tokenizer(subsequenceText, " ,;\t\n");
                while (tokenizer.HasMoreTokens()) {
                    long value;
                    if (tokenizer.GetNextToken().ToLong(&value)) {
                        subsequence.push_back(value);
                    }
                }
                
                if (subsequence.empty()) {
                    LogMessage(searchLogText, "Ошибка: введите подпоследовательность", true);
                    return;
                }
                
                if (sourceType == 0) {
                    std::function<int(Sequence<int>*)> randomRule = [](Sequence<int>* context) -> int {
                        return std::rand() % 50;
                    };
                    LazySequence<int> seq(randomRule, new ArraySequence<int>());
                    intSearch.SearchSubsequence(&seq, subsequence, maxElements);
                } else if (sourceType == 1) {
                    LogMessage(searchLogText, "Поиск подпоследовательности в файлах пока не реализован", true);
                    return;
                } else if (sourceType == 2) {
                    wxString text = searchManualInputText->GetValue();
                    std::vector<int> numbers;
                    wxStringTokenizer tokenizer(text, " ,;\t\n");
                    while (tokenizer.HasMoreTokens()) {
                        long value;
                        if (tokenizer.GetNextToken().ToLong(&value)) {
                            numbers.push_back(value);
                        }
                    }
                    if (numbers.empty()) {
                        LogMessage(searchLogText, "Ошибка: не найдено чисел для поиска", true);
                        return;
                    }
                    LazySequence<int> seq(numbers.data(), numbers.size());
                    intSearch.SearchSubsequence(&seq, subsequence, maxElements);
                }
            }
            
            UpdateSearchResults(intSearch);
            LogMessage(searchLogText, wxString::Format("Поиск завершен. Найдено %d вхождений", intSearch.GetOccurrences()));
            
        } else {
            charSearch = SequenceSearch<char>();
            charSearch.SetCaseSensitive(caseSensitiveCheck->GetValue());
            
            if (searchType == 0) {
                wxString searchValueStr = searchValueText->GetValue();
                if (searchValueStr.empty()) {
                    LogMessage(searchLogText, "Ошибка: введите символ для поиска", true);
                    return;
                }
                char searchValue = searchValueStr[0];
                
                if (sourceType == 0) {
                    std::function<char(Sequence<char>*)> randomRule = [](Sequence<char>* context) -> char {
                        return 'a' + (std::rand() % 26);
                    };
                    LazySequence<char> seq(randomRule, new ArraySequence<char>());
                    charSearch.SearchInLazySequence(&seq, searchValue, maxElements);
                    
                } else if (sourceType == 1) {
                    wxString filePath = searchFilePathText->GetValue();
                    if (filePath.empty()) {
                        LogMessage(searchLogText, "Ошибка: выберите файл", true);
                        return;
                    }
                    ReadOnlyStream<char> stream(filePath.ToStdString());
                    charSearch.SearchInStream(&stream, searchValue, maxElements);
                    
                } else if (sourceType == 2) {
                    wxString text = searchManualInputText->GetValue();
                    if (text.empty()) {
                        LogMessage(searchLogText, "Ошибка: введите текст для поиска", true);
                        return;
                    }
                    std::vector<char> chars(text.begin(), text.end());
                    LazySequence<char> seq(chars.data(), chars.size());
                    charSearch.SearchInLazySequence(&seq, searchValue, maxElements);
                }
                
            } else {
                wxString subsequenceText = searchSubsequenceText->GetValue();
                std::vector<char> subsequence(subsequenceText.begin(), subsequenceText.end());
                
                if (subsequence.empty()) {
                    LogMessage(searchLogText, "Ошибка: введите подпоследовательность", true);
                    return;
                }
                
                if (sourceType == 0) {
                    std::function<char(Sequence<char>*)> randomRule = [](Sequence<char>* context) -> char {
                        return 'a' + (std::rand() % 26);
                    };
                    LazySequence<char> seq(randomRule, new ArraySequence<char>());
                    charSearch.SearchSubsequence(&seq, subsequence, maxElements);
                } else if (sourceType == 1) {
                    LogMessage(searchLogText, "Поиск подпоследовательности в файлах пока не реализован", true);
                    return;
                } else if (sourceType == 2) {
                    wxString text = searchManualInputText->GetValue();
                    if (text.empty()) {
                        LogMessage(searchLogText, "Ошибка: введите текст для поиска", true);
                        return;
                    }
                    std::vector<char> chars(text.begin(), text.end());
                    LazySequence<char> seq(chars.data(), chars.size());
                    charSearch.SearchSubsequence(&seq, subsequence, maxElements);
                }
            }
            
            searchResultsGrid->DeleteRows(0, searchResultsGrid->GetNumberRows());
            const auto& positions = charSearch.GetPositions();
            for (size_t i = 0; i < positions.size(); i++) {
                searchResultsGrid->AppendRows();
                searchResultsGrid->SetCellValue(i, 0, wxString::Format("%d", positions[i]));
                searchResultsGrid->SetCellValue(i, 1, wxString::Format("%c", charSearch.GetSearchValue()));
            }
            searchResultsGrid->AutoSizeColumns();
            
            LogMessage(searchLogText, wxString::Format("Поиск завершен. Найдено %d вхождений", charSearch.GetOccurrences()));
        }
        
    } catch (const std::exception& e) {
        LogMessage(searchLogText, wxString::Format("Ошибка: %s", e.what()), true);
    }
}

void MainFrame::OnSearchSourceTypeChanged(wxCommandEvent& event) {
    int selection = searchSourceTypeRadio->GetSelection();
    searchFilePathText->Enable(selection == 1);
    searchBrowseButton->Enable(selection == 1);
    searchManualInputText->Enable(selection == 2);
}

void MainFrame::OnSearchDataTypeChanged(wxCommandEvent& event) {
    int selection = searchDataTypeRadio->GetSelection();
    caseSensitiveCheck->Enable(selection == 1);
}

void MainFrame::UpdateFrequencyResults(const std::vector<std::pair<std::string, int>>& results) {
    resultsGrid->DeleteRows(0, resultsGrid->GetNumberRows());
    
    for (size_t i = 0; i < results.size(); i++) {
        resultsGrid->AppendRows();
        resultsGrid->SetCellValue(i, 0, results[i].first);
        resultsGrid->SetCellValue(i, 1, wxString::Format("%d", results[i].second));
    }
    
    resultsGrid->AutoSizeColumns();
}

void MainFrame::UpdateStatsResults(const StreamStatistics<int>& stats) {
    statsResultsGrid->DeleteRows(0, statsResultsGrid->GetNumberRows());
    
    int row = 0;
    statsResultsGrid->AppendRows(8);
    
    statsResultsGrid->SetCellValue(row, 0, "Количество элементов");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%d", stats.GetCount()));
    
    statsResultsGrid->SetCellValue(row, 0, "Сумма");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%d", stats.GetSum()));
    
    statsResultsGrid->SetCellValue(row, 0, "Среднее значение");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%.2f", stats.GetMean()));
    
    statsResultsGrid->SetCellValue(row, 0, "Минимальное значение");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%d", stats.GetMin()));
    
    statsResultsGrid->SetCellValue(row, 0, "Максимальное значение");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%d", stats.GetMax()));
    
    statsResultsGrid->SetCellValue(row, 0, "Стандартное отклонение");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%.2f", stats.GetStandardDeviation()));
    
    statsResultsGrid->SetCellValue(row, 0, "Медиана");
    statsResultsGrid->SetCellValue(row++, 1, wxString::Format("%.2f", stats.GetMedian()));
    
    statsResultsGrid->SetCellValue(row, 0, "Мода");
    statsResultsGrid->SetCellValue(row, 1, wxString::Format("%d", stats.GetMode()));
    
    statsResultsGrid->AutoSizeColumns();
}

void MainFrame::UpdateSearchResults(const SequenceSearch<int>& search) {
    searchResultsGrid->DeleteRows(0, searchResultsGrid->GetNumberRows());
    
    const auto& positions = search.GetPositions();
    for (size_t i = 0; i < positions.size(); i++) {
        searchResultsGrid->AppendRows();
        searchResultsGrid->SetCellValue(i, 0, wxString::Format("%d", positions[i]));
        searchResultsGrid->SetCellValue(i, 1, wxString::Format("%d", search.GetSearchValue()));
    }
    
    searchResultsGrid->AutoSizeColumns();
}

void MainFrame::LogMessage(wxTextCtrl* logCtrl, const wxString& message, bool isError) {
    wxString timestamp = wxDateTime::Now().Format("%H:%M:%S");
    wxString logEntry = wxString::Format("[%s] %s\n", timestamp, message);
    
    if (isError) {
        logEntry = wxString::Format("[%s] ОШИБКА: %s\n", timestamp, message);
    }
    
    logCtrl->AppendText(logEntry);
}