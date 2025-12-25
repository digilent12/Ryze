#include <sapi.h>
#include <iostream>
#include <Windows.h>
#include <UIAutomation.h>
#include "ElementInfo.h"
#include "SpeechControl.h"



bool SpeechControl::InitilizeVoice() {
	
	std::cout << "VOICE STARTED!\n";
	HRESULT hr = CoCreateInstance(
		CLSID_SpVoice,
		nullptr,
		CLSCTX_INPROC_SERVER,
		IID_ISpVoice,
		(void**)&pVoice
	);

	return SUCCEEDED(hr);

}


void SpeechControl::SpeakFocus(ElementInfo info) {

	if (!pVoice) {
		std::wcout << "pVOice is NULL]\n";
		return;
	}
	pVoice->Speak(info.spoken.c_str(), SPF_ASYNC | SPF_PURGEBEFORESPEAK, nullptr);
}


void SpeechControl::ShutdownVoice() {
	if (pVoice) {
		pVoice->Release();
		pVoice = NULL;	
	}
}



