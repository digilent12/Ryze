#include "ElementInfo.h"
#include "UIAutomationHelpers.h"
#include <Windows.h>
#include <UIAutomation.h>
#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>



IUIAutomationElement* GetFocusedElement(IUIAutomation* automation) {
    IUIAutomationElement* element = nullptr;
    HRESULT hr = automation->GetFocusedElement(&element);
    if (SUCCEEDED(hr)) {
        return element;
    }
    return nullptr;
}

ElementInfo GetElementInfo(IUIAutomationElement* element) {
  
    ElementInfo info;
    BSTR nameBSTR = nullptr;
    VARIANT var;

    //|----------------------|//
    //|-----NAME/CONTROL-----|//
    //|----------------------|//

    HRESULT hr;
    hr = element->get_CurrentName(&nameBSTR);
    if (SUCCEEDED(hr) && nameBSTR) {
        info.name = nameBSTR;
        SysFreeString(nameBSTR);
    }

    CONTROLTYPEID controlType;
    hr = element->get_CurrentControlType(&controlType);

    if (SUCCEEDED(hr) && controlType) {
        info.control = ControlTypeToString(controlType);
    }



    //|----------------------|//
    //|-------PATTERNS-------|//
    //|----------------------|//


    //VALUE
    IUIAutomationValuePattern* valuePattern = nullptr;

    hr = element->GetCurrentPattern(UIA_ValuePatternId, reinterpret_cast<IUnknown**>(&valuePattern));
    if (SUCCEEDED(hr) && valuePattern) {
        info.hasValue = true;
        valuePattern->Release();
    }
   

    //INVOKE
    IUIAutomationInvokePattern* invokePattern = nullptr;

    hr = element->GetCurrentPattern(UIA_InvokePatternId, reinterpret_cast<IUnknown**>(&invokePattern));
    if (SUCCEEDED(hr) && invokePattern) {
        info.clickable = true;
        invokePattern->Release();
    }
   


    //TOGGLE
    IUIAutomationTogglePattern* togglePattern = nullptr;

    hr = element->GetCurrentPattern(UIA_TogglePatternId, reinterpret_cast<IUnknown**>(&togglePattern));
    if (SUCCEEDED(hr) && togglePattern) {
        info.hasToggle = true;
        togglePattern->Release();
    }



    //TEXT
    IUIAutomationTextPattern* textPattern = nullptr;

    hr = element->GetCurrentPattern(UIA_TextPatternId, reinterpret_cast<IUnknown**>(&textPattern));
    if (SUCCEEDED(hr) && textPattern) {
        info.hasText = true;
        textPattern->Release();
    }
 


    //SELECTION
    IUIAutomationSelectionPattern* selectionPattern = nullptr;

    hr = element->GetCurrentPattern(UIA_SelectionPatternId, reinterpret_cast<IUnknown**>(&selectionPattern));
    if (SUCCEEDED(hr) && selectionPattern) {
        info.hasSelection = true;
        selectionPattern->Release();
    }
    



    //|----------------------|//
    //|----PropertyValues----|//
    //|----------------------|//

    if (info.hasValue) {
        VariantInit(&var); // CREATES CLEAN VARIANT
        hr = element->GetCurrentPropertyValue(UIA_ValueValuePropertyId, &var);
        if (SUCCEEDED(hr) && var.vt == VT_BSTR) {
            info.value = var.bstrVal;
        }
        VariantClear(&var); // CLEARS THE VARIANT
    }
    
    

    VariantInit(&var);
    //GETTING ISENABLED
    hr = element->GetCurrentPropertyValue(UIA_IsEnabledPropertyId, &var);
    if (SUCCEEDED(hr) && var.vt == VT_BOOL) {
        info.IsEnabled = (var.boolVal == VARIANT_TRUE);
    }
    VariantClear(&var);



    //|----------------------|//
    //|-------NEXT FUNC------|//
    //|----------------------|//
    auto normalized = DataNormalization(info);
    auto interpreted = HeuristicInterpretation(normalized);
    return interpreted;
}


ElementInfo DataNormalization(ElementInfo info) {
    //Normalize Data
    transform(info.name.begin(), info.name.end(), info.name.begin(), ::tolower);
    return info;

}

ElementInfo HeuristicInterpretation(ElementInfo info) {
    std::wstring tempWord;
    std::wstring RuleFile;
    std::wifstream ElementRules;

   
    //|----------------------|//
    //|-------FILTERING------|//
    //|----------------------|//


    if (info.hasValue) {
        info.role = L"Edit_Field";
    }
    else if (info.clickable) {
        info.role = L"Button";
    }

    if (info.role == L"") {
        info.role = info.control;
    }


    //|----------------------|//
    //|-----FILTER RULES-----|//
    //|----------------------|//
    RuleFile = info.role + L"_Rules.txt";
    std::wcout << RuleFile << '\n';
    ElementRules.open(RuleFile);
    if (ElementRules.is_open()) {
        while (std::getline(ElementRules, tempWord)) {
            if (tempWord == info.name) {
                info.role = L"";
            }
        }
        ElementRules.close();
    }


    //|----------------------|//
    //|---SPOKEN CREATION----|//
    //|----------------------|//


    if (info.control == L"Unknown") {
        info.control = L"";
    }
    if (info.name == L"Unknown") {
        info.name = L"";
    }
    if (!info.control.empty() && !info.name.empty()) {
        info.spoken = info.name + L": " + info.role;
    }
    else if (info.control.empty() && !info.name.empty()) {
        info.spoken = info.name;
    }
    else if (!info.control.empty() && info.name.empty()) {
        info.spoken = info.role;
    }

    else {
        info.spoken = info.name;
    }
    
    std::wofstream debugOutputSave("debug_output_save.txt", std::ios::app);
    if (debugOutputSave.is_open()) {
        debugOutputSave << L"\n[FOCUS] " << info.role << L" " << info.name << L"\n";
        debugOutputSave << L"runtimeId: " << info.runtimeID << L"\n";
        debugOutputSave << L"event: " << info.event << L"\n";
        debugOutputSave << L"speech: " << info.spoken << L"\n";
        debugOutputSave.close();
    }
    else {
        std::wcerr << L"Error: Unable to open";
    }



    return info;
}

/*
BOOL FocusDuplicationCheck(IUIAutomationElement* element, IUIAutomation* automation) {
    static IUIAutomationElement* lastElement = nullptr;
    if (!lastElement) {
        lastElement = element;
        lastElement->AddRef();
        return TRUE;
    }

    BOOL same = FALSE;
    automation->CompareElements(element, lastElement, &same);

    if (!same) {
        lastElement->Release();
        lastElement = element;
        lastElement->AddRef();
        return TRUE;
    }
    
    return FALSE;
}

*/

std::wstring ControlTypeToString(int controlType) {
    switch (controlType) {
    case UIA_ButtonControlTypeId:
        return L"Button";
    case UIA_EditControlTypeId:
        return L"Edit_field";
    case UIA_TextControlTypeId:
        return L"Text";
    case UIA_WindowControlTypeId:
        return L"Window";
    case UIA_MenuItemControlTypeId:
        return L"Menu_Item";
    case UIA_TabControlTypeId:
        return L"Tab";
    case UIA_ListItemControlTypeId:
        return L"List_Item";
    case UIA_CheckBoxControlTypeId:
        return L"Check_Box";
    case UIA_ComboBoxControlTypeId:
        return L"Combo_Box";
    case UIA_CalendarControlTypeId:
        return L"Calender";
    case UIA_DataGridControlTypeId:
        return L"Data_Grid";
    case UIA_DataItemControlTypeId:
        return L"Data_Item";
    case UIA_DocumentControlTypeId:
        return L"Document";
    case UIA_GroupControlTypeId:
        return L"Group";
    case UIA_HeaderControlTypeId:
        return L"Header";
    case UIA_HeaderItemControlTypeId:
        return L"Header Item";
    case UIA_HyperlinkControlTypeId:
        return L"Hyperlink";
    case UIA_ImageControlTypeId:
        return L"Image";
    case UIA_ListControlTypeId:
        return L"List";
    case UIA_MenuBarControlTypeId:
        return L"Menu Bar";
    case UIA_PaneControlTypeId:
        return L"Pane";
    case UIA_ProgressBarControlTypeId:
        return L"Progress_Bar";
    case UIA_RadioButtonControlTypeId:
        return L"Radio_Button";
    case UIA_ScrollBarControlTypeId:
        return L"Scroll_Bar";
    case UIA_SemanticZoomControlTypeId:
        return L"Semantic_Zoom";
    case UIA_SeparatorControlTypeId:
        return L"Separator";
    case UIA_SliderControlTypeId:
        return L"Slider";
    case UIA_SpinnerControlTypeId:
        return L"Spinner";
    case UIA_SplitButtonControlTypeId:
        return L"Split_Button";
    case UIA_StatusBarControlTypeId:
        return L"Status_Bar";
    case UIA_TabItemControlTypeId:
        return L"Tab_Item";
    case UIA_TableControlTypeId:
        return L"Table";
    case UIA_ThumbControlTypeId:
        return L"Thumb";
    case UIA_TitleBarControlTypeId:
        return L"Title_Bar";
    case UIA_ToolBarControlTypeId:
        return L"Tool_Bar";
    case UIA_ToolTipControlTypeId:
        return L"Tool_Tip";
    case UIA_TreeControlTypeId:
        return L"Tree";
    case UIA_TreeItemControlTypeId:
        return L"Tree_Item";
    default:
        return L"Unknown";
    }
}