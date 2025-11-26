#ifndef APP_H
#define APP_H

#include <wx/wx.h>
#include "MainFrame.h"

class App : public wxApp {
public:
    virtual bool OnInit();
};

wxDECLARE_APP(App);

#endif