
#pragma once

#include <string>
#include <Windows.h>

// Forward declarations to avoid dragging Windows headers everywhere
struct IUIAutomation;
struct IUIAutomationElement;

// Your domain data
#include "ElementInfo.h"

// Translate UIA control type IDs into human-readable strings
std::wstring ControlTypeToString(int controlType);

// Get the currently focused UI element
// Caller owns the returned pointer and must Release() it
IUIAutomationElement* GetFocusedElement(IUIAutomation* automation);

// Extract meaningful, owned information from a UI element
// Does NOT retain COM pointers
ElementInfo GetElementInfo(IUIAutomationElement* element);

ElementInfo DataNormalization(ElementInfo info);

ElementInfo HeuristicInterpretation(ElementInfo info);

//BOOL FocusDuplicationCheck(IUIAutomationElement* element, IUIAutomation* automation);
