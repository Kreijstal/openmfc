#pragma once
#include "openmfc/afxwin.h"
#include <vector>

// The feature-pack resources normally live in a separate language DLL. Use
// indirect dialog templates when the host does not supply the named resource.
namespace openmfc::detail {
class FeatureDialogTemplate {
public:
    FeatureDialogTemplate(const wchar_t* title, WORD width, WORD height,
                          DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_CENTER) {
        Append(style | DS_SETFONT);
        Append(0);
        words.insert(words.end(), {0, 0, 0, width, height, 0, 0});
        String(title);
        words.push_back(9);
        String(L"Segoe UI");
    }
    void Add(WORD id, const wchar_t* type, const wchar_t* label,
             WORD x, WORD y, WORD width, WORD height, DWORD style = 0, DWORD exStyle = 0) {
        if (words.size() % 2) words.push_back(0);
        ++words[4];
        Append(style | WS_CHILD | WS_VISIBLE);
        Append(exStyle);
        words.insert(words.end(), {x, y, width, height, id});
        String(type);
        String(label);
        words.push_back(0);
    }
    const DLGTEMPLATE* Data() const { return reinterpret_cast<const DLGTEMPLATE*>(words.data()); }
    void Fallback(CDialog& dialog) const {
        if (dialog.m_lpszTemplateName && ::FindResourceW(AfxGetResourceHandle(), dialog.m_lpszTemplateName, RT_DIALOG))
            return;
        dialog.m_lpszTemplateName = nullptr;
        dialog.InitModalIndirect(Data(), dialog.m_pParentWnd);
    }
private:
    std::vector<WORD> words;
    void Append(DWORD value) { words.insert(words.end(), {LOWORD(value), HIWORD(value)}); }
    void String(const wchar_t* str) {
        while (*str) words.push_back(*str++);
        words.push_back(0);
    }
};
} // namespace openmfc::detail
