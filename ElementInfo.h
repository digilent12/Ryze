#pragma once

#ifndef ELEMENTINFO_H_
#define ELEMENTINFO_H_

#include <string>

struct ElementInfo {

	std::wstring name;
	std::wstring control;
	std::wstring toggleState;
	std::wstring value; 
	std::wstring pattern;
	std::wstring role;
	
	std::wstring event;
	std::wstring eventTimestamp;

	int runtimeID[2];

	bool hasName = false;
	bool hasToggle = false;
	bool hasValue = false;
	bool clickable = false;
	bool IsEnabled = false;
	bool hasText = false;
	bool hasSelection = false;

	std::wstring spoken;

	bool operator==(const ElementInfo& other) const {
		return spoken == other.spoken;
	}

	bool operator!=(const ElementInfo& other) const {
		return !(*this == other);
	}
};
	




#endif