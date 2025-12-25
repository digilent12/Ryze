
#include "HiddenWindow.h"
#include <iostream>
#include <Windows.h>
#include <UIAutomation.h>
#include "ElementInfo.h"
#include "UIAutomationHelpers.h"
#include "SpeechControl.h" 


HiddenWindow::HiddenWindow(IUIAutomation* automation, SpeechControl* speech)
    : automation(automation), speech(speech) {}


bool HiddenWindow::Create() {
    WNDCLASS wc = {};
    wc.lpfnWndProc = HiddenWindow::HiddenWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"HiddenMessageWindow";

    if (!RegisterClass(&wc)) {
        DWORD err = GetLastError();
        if (err != ERROR_CLASS_ALREADY_EXISTS) {
            std::cout << "RegisterClass failed: " << err << "\n";
            return false;
        }
        // else: class already registered → OK
    }

    hwnd = CreateWindowEx(
        0,
        wc.lpszClassName,
        L"",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        nullptr,
        wc.hInstance,
        nullptr
    );

    

    if (!hwnd) {
        std::cout << "CreateWindowEx failed: " << GetLastError() << "\n";
        return false;
    }

    SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)this);
    return true;
}


void HiddenWindow::RunMessageLoop() {
    std::cout << "----------- Message Loop Started ----------\n";
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}


LRESULT CALLBACK HiddenWindow::HiddenWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

    auto self = reinterpret_cast<HiddenWindow*>(
        GetWindowLongPtr(hwnd, GWLP_USERDATA)
    );


    
    switch (msg) {
    case WM_FOCUS_CHANGED: {
        if (!self) return 0;

        ElementInfo eInfo;
        auto element = GetFocusedElement(self->automation);
        if (!element) return 0;

        // COMPARE ELEMENT AND ELEMENT EVENT TO PREVIOUS
        SAFEARRAY* runtime = nullptr;
        SAFEARRAYBOUND bound;


        HRESULT hr = element->GetRuntimeId(&runtime);
        if (FAILED(hr) || !runtime) {
            return;
        }

        

        int HUGEP *runData;
        hr = SafeArrayAccessData(runtime, (void HUGEP**)&runData);
        if (FAILED(hr || !runData)) {
            SafeArrayDestroy(runtime);
            return;
        }

        BOOL focusDup = FALSE;
        if (self->lastFocusedElement) {
            self->automation->CompareElements(element, self->lastFocusedElement, &focusDup);
        }

        if (!focusDup) {

            if (self->lastFocusedElement) {
                self->lastFocusedElement->Release();
            }
            self->lastFocusedElement = element;
            self->lastFocusedElement->AddRef();


            auto info = GetElementInfo(element);
            std::wcout << info.spoken;
            element->Release();


            self->speech->SpeakFocus(info);
        } 

       
        return 0;
    }


    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);

}


HWND HiddenWindow::GetHwnd() const {
    return hwnd;
}
