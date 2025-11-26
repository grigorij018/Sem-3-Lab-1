#include "App.h"

wxIMPLEMENT_APP(App);

bool App::OnInit() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    MainFrame* mainFrame = new MainFrame("Анализатор последовательностей - Лабораторная работа #1");
    mainFrame->Show(true);
    
    return true;
}