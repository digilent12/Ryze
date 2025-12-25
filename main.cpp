#include <Windows.h>
#include <UIAutomation.h>
#include <iostream>
#include "ElementInfo.h"
#include "UIAutomationHelpers.h"
#include "EventHandler.h"
#include "SpeechControl.h"
#include "HiddenWindow.h"

//When this program links, pull in the COM runtimeand UI Automation.
#pragma comment(lib, "Ole32.lib")
#pragma comment(lib, "Uiautomationcore.lib")


int main() {
    // 1. Initialize COM
    HRESULT hr;
    hr = CoInitialize(nullptr);
    if (FAILED(hr)) {
        std::cout << "CoInitialize failed\n";
        return 1;
    }

    // 2. Create UI Automation object
    IUIAutomation* automation = nullptr;
    hr = CoCreateInstance(
        CLSID_CUIAutomation,
        nullptr,
        CLSCTX_INPROC_SERVER,
        IID_IUIAutomation,
        (void**)&automation
    );

    if (FAILED(hr) || !automation) {
        std::cout << "Failed to create UIAutomation\n";
        CoUninitialize();
        return 1;
    }

    SpeechControl speech;
    speech.InitilizeVoice();


    HiddenWindow window(automation, &speech);
    window.Create();
   // PostMessage(window.GetHwnd(), WM_FOCUS_CHANGED, 0, 0);


    //Create New Focus Event Handler
    FocusEventHandler* handler = new FocusEventHandler(window.GetHwnd());
    hr = automation->AddFocusChangedEventHandler(nullptr,handler);

    if (FAILED(hr)) {
        std::cout << "Failed to register focus handler\n";
        handler->Release();
        automation->Release();
        CoUninitialize();
        return 1;
    }

    

    std::cout << "Listening for focus changes...\n";

    window.RunMessageLoop();
   


    automation->RemoveFocusChangedEventHandler(handler);
    handler->Release();
    speech.ShutdownVoice();
    automation->Release();
    CoUninitialize();
    return 0;
}


