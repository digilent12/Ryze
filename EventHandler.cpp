#include "EventHandler.h"
#include "SpeechControl.h"
#include "UIAutomationHelpers.h"

#include <iostream>



//Constructor
FocusEventHandler::FocusEventHandler(HWND hwnd)
    : hwnd(hwnd), refCount(1)
    
{
}

// ---------- COM boilerplate ----------
ULONG STDMETHODCALLTYPE FocusEventHandler::AddRef() {
    return InterlockedIncrement(&refCount);
}

ULONG STDMETHODCALLTYPE FocusEventHandler::Release() {
    ULONG count = InterlockedDecrement(&refCount);
    if (count == 0) delete this;
    return count;
}

HRESULT STDMETHODCALLTYPE FocusEventHandler::QueryInterface(
    REFIID riid, void** ppv)
{
    if (riid == __uuidof(IUnknown) ||
        riid == __uuidof(IUIAutomationFocusChangedEventHandler))
    {
        *ppv = static_cast<IUIAutomationFocusChangedEventHandler*>(this);
        AddRef();
        return S_OK;
    }

    *ppv = nullptr;
    return E_NOINTERFACE;
}
// ------------------------------------


//  THIS IS WHAT WINDOWS CALLS 
HRESULT STDMETHODCALLTYPE FocusEventHandler::HandleFocusChangedEvent(
    IUIAutomationElement* sender)
{
    if (!sender) return S_OK;
    
    //std::wcout << L"Focus changed to: " << info.spoken << std::endl;
    #define WM_FOCUS_CHANGED (WM_APP + 1)
    PostMessage(hwnd, WM_FOCUS_CHANGED, 0, 0);


    


    

    return S_OK;
}
