#pragma once
#include <Windows.h>
#include <UIAutomation.h>

class FocusEventHandler :
    public IUIAutomationFocusChangedEventHandler //TELLS WINDOWS THIS IS THE MOTHOD IT CAN CALL
{
public:
    FocusEventHandler(HWND hwnd);
    HWND hwnd;
    // IUnknown (COM plumbing)
    ULONG STDMETHODCALLTYPE AddRef();
    ULONG STDMETHODCALLTYPE Release();
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv);

    // THIS is the signal you receive //THE METHOD THAT WINDOWS CAN CALL
    HRESULT STDMETHODCALLTYPE HandleFocusChangedEvent(
        IUIAutomationElement* sender    
    );

private:
    LONG refCount;
};