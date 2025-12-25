#pragma once
#include <Windows.h>
#include <UIAutomation.h>
#include <sapi.h>
#include "ElementInfo.h"


// CLASS THAT CONTROLS OUR TTS OPTIONS //
class SpeechControl
{
public:
	int SpeechVolume = 100;
	int SpeechSpeed = 1;
	int SpeechVoice = 1;
	bool InitilizeVoice();
	void SpeakFocus(ElementInfo info);
	void ShutdownVoice();

	
private:
	SPVOICESTATUS status;
	ISpVoice* pVoice = NULL;
	ULONG ulSkipped;
};
