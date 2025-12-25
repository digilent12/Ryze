
#pragma once
#include <Windows.h>
#include <UIAutomation.h>

constexpr UINT WM_FOCUS_CHANGED(WM_APP + 1);

//MAIN THREAD MESSAGE PUMP



class SpeechControl;

class HiddenWindow{
public:

    HiddenWindow(IUIAutomation* automation, SpeechControl* speech);

    bool Create();
    void RunMessageLoop();
    HWND GetHwnd() const;
    

    
private:
    HWND hwnd = nullptr;
    IUIAutomation* automation = nullptr;
    IUIAutomationElement* lastFocusedElement = nullptr;
    IUIAutomationElement* lastFocusedElementType = nullptr;
    SpeechControl* speech = nullptr;

    static LRESULT CALLBACK HiddenWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};