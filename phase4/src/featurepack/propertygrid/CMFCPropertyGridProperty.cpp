// CMFCPropertyGridProperty — OpenMFC implementation.
// Sources: ctrlcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include <algorithm>
#include <vector>
#include "detail/VirtualCall.h"


// Implementations this unit calls that are defined with their own class.
extern "C" int MS_ABI impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(CMFCPropertyGridProperty* pThis, int p0);
// ?IsSubItem@CMFCPropertyGridProperty@@IEBAHPEAV1@@Z -- defined in propertygrid/Thunks.cpp.
extern "C" int MS_ABI impl__IsSubItem_CMFCPropertyGridProperty__IEBAHPEAV1__Z(const CMFCPropertyGridProperty* pThis, void* pProp);
// ?AfxThrowMemoryException@@YAXXZ
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" int MS_ABI impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CMFCPropertyGridProperty*, const CString*);
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(const CMFCPropertyGridCtrl*, CMFCPropertyGridProperty*);
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(CMFCPropertyGridProperty*);
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(CMFCPropertyGridProperty*, CRect*, CRect*);
extern "C" void MS_ABI impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ(CMFCPropertyGridProperty*);
extern "C" void* MS_ABI impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z(CMFCPropertyGridProperty*, const RECT*, int*);
extern "C" void* MS_ABI impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z(CMFCPropertyGridProperty*, CWnd*, RECT*);
extern "C" void* MS_ABI impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z(CMFCPropertyGridProperty*, const RECT*);
extern "C" int MS_ABI impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(void*);
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridFileProperty__UEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridFontProperty__UEAAXVCPoint___Z(void*, long long);
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridColorProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(void*, CString*);
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridFontProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(void*, CString*);
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void*, COLORREF);
void DestroyGridColorMembers(CMFCPropertyGridProperty*);
void CloseGridColorPopup(CMFCPropertyGridProperty*);
void DestroyGridFileMembers(CMFCPropertyGridProperty*);
void AddGridTools(CMFCPropertyGridCtrl*, const CRect&);

namespace {
// Local transcriptions of the retail COleVariant assignment operators that
// CMFCPropertyGridProperty::TextToVar calls.  They are transcribed here rather
// than routed through the in-tree impl___4COleVariant__* thunks because those
// thunks (detail/OlecoreSupport.cpp) always reset the VARIANT to the new type,
// while retail preserves VT_BOOL (and VT_ERROR for the long overload) -- and
// TextToVar's VT_BOOL branch depends on exactly that.

// ??4COleVariant@@QEAAAEBV0@F@Z, RVA 0x26de90 (mfc140u): VT_I2 -> store iVal;
// VT_BOOL -> store (n ? VARIANT_TRUE : VARIANT_FALSE) keeping VT_BOOL
// (neg/sbb); otherwise VariantClear (OLEAUT32 #9), vt = VT_I2, store iVal.
inline void PgVarAssignShort(VARIANT& v, short n) {
    if (v.vt != VT_I2) {
        if (v.vt == VT_BOOL) {
            v.boolVal = n ? VARIANT_TRUE : VARIANT_FALSE;
            return;
        }
        ::VariantClear(&v);
        v.vt = VT_I2;
    }
    v.iVal = n;
}
// ??4COleVariant@@QEAAAEBV0@J@Z, RVA 0x26dee0 (mfc140u): VT_I4 or VT_ERROR ->
// store the 32-bit value in place; VT_BOOL -> store (n ? VARIANT_TRUE :
// VARIANT_FALSE); otherwise VariantClear, vt = VT_I4, store lVal.
inline void PgVarAssignLong(VARIANT& v, long n) {
    if (v.vt == VT_I4 || v.vt == VT_ERROR) {
        v.lVal = n;
        return;
    }
    if (v.vt == VT_BOOL) {
        v.boolVal = n ? VARIANT_TRUE : VARIANT_FALSE;
        return;
    }
    ::VariantClear(&v);
    v.vt = VT_I4;
    v.lVal = n;
}
// ??4COleVariant@@QEAAAEBV0@M@Z, RVA 0x26e010 (mfc140u).
inline void PgVarAssignFloat(VARIANT& v, float f) {
    if (v.vt != VT_R4) {
        ::VariantClear(&v);
        v.vt = VT_R4;
    }
    v.fltVal = f;
}
// ??4COleVariant@@QEAAAEBV0@N@Z, RVA 0x26e050 (mfc140u).
inline void PgVarAssignDouble(VARIANT& v, double d) {
    if (v.vt != VT_R8) {
        ::VariantClear(&v);
        v.vt = VT_R8;
    }
    v.dblVal = d;
}
// ??4COleVariant@@QEAAAEBV0@E@Z, RVA 0x26de50 (mfc140u).
inline void PgVarAssignByte(VARIANT& v, BYTE b) {
    if (v.vt != VT_UI1) {
        ::VariantClear(&v);
        v.vt = VT_UI1;
    }
    v.bVal = b;
}
// ??4COleVariant@@QEAAAEBV0@QEB_W@Z, RVA 0x26dcd0 (mfc140u), non-NULL source
// path: VariantClear, vt = VT_BSTR, then it builds a temporary CString from the
// LPCWSTR (so the length is the NUL-terminated length) and stores
// SysAllocStringLen (OLEAUT32 #4) of it.  When that returns NULL, the call at
// 0x26ddf6 goes to CSimpleStringT::ThrowMemoryException (RVA 0x3160 mfc140u),
// which AtlThrows E_OUTOFMEMORY; the AtlThrow helper at 0x333c maps that
// HRESULT to AfxThrowMemoryException (RVA 0x2276c0 mfc140u).
inline void PgVarAssignString(VARIANT& v, const wchar_t* psz) {
    ::VariantClear(&v);
    v.vt = VT_BSTR;
    BSTR bstr = ::SysAllocStringLen(psz, static_cast<UINT>(wcslen(psz)));
    if (bstr == nullptr) impl__AfxThrowMemoryException__YAXXZ();
    v.bstrVal = bstr;
}

// Retail CStringT::TrimLeft (RVA 0x127f0 mfc140u) skips leading characters for
// which iswspace (CRT import) is non-zero; TrimRight (RVA 0x12750 mfc140u) scans
// to the terminating NUL and cuts at the start of the final run of iswspace
// characters.  OpenMFC's inline CString::TrimLeft/TrimRight only strip
// space/tab/CR/LF, so TextToVar uses these on the NUL-terminated text instead.
// Every consumer in TextToVar (IsEmpty test, swscanf, wcscmp) stops at the first
// NUL, so working on the NUL-terminated prefix gives the same results.
inline std::wstring PgTrimRight(const wchar_t* p) {
    const wchar_t* end = p;
    const wchar_t* runStart = nullptr;
    for (; *end; ++end) {
        if (iswspace(*end)) {
            if (!runStart) runStart = end;
        } else {
            runStart = nullptr;
        }
    }
    return std::wstring(p, runStart ? runStart : end);
}
inline std::wstring PgTrimBoth(const wchar_t* p) {
    while (*p && iswspace(*p)) ++p;
    return PgTrimRight(p);
}

// Release the handles only after clearing the owning state. DestroyWindow
// sends synchronous focus and command notifications back to the grid.
// Losing the focus ends an edit. The control still uses its data after it has
// told this to the grid, so its window stays until it has handled the message.
using EditorWindow = decltype(PropertyGridPropertyState::edit);
thread_local std::vector<HWND> t_busyEditors;
thread_local std::vector<EditorWindow> t_closedEditors;

bool IsBusyEditor(HWND hwnd) {
    return std::find(t_busyEditors.begin(), t_busyEditors.end(), hwnd) != t_busyEditors.end();
}

LRESULT HandleEditorMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    t_busyEditors.push_back(hwnd);
    const LRESULT result = ::DefSubclassProc(hwnd, message, wParam, lParam);
    t_busyEditors.pop_back();
    if (!IsBusyEditor(hwnd)) {
        const auto closed = std::find_if(t_closedEditors.begin(), t_closedEditors.end(),
            [hwnd](const EditorWindow& editor) { return editor->m_hWnd == hwnd; });
        if (closed != t_closedEditors.end()) {
            const EditorWindow editor = std::move(*closed);
            t_closedEditors.erase(closed);
        }
    }
    return result;
}

LRESULT CALLBACK GridComboProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR) {
    if (message != WM_NCDESTROY) return HandleEditorMessage(hwnd, message, wParam, lParam);
    ::RemoveWindowSubclass(hwnd, GridComboProc, id);
    return ::DefSubclassProc(hwnd, message, wParam, lParam);
}

void CloseEditor(EditorWindow editor) {
    if (!editor || !IsBusyEditor(editor->m_hWnd)) return;
    ::ShowWindow(editor->m_hWnd, SW_HIDE);
    t_closedEditors.push_back(std::move(editor));
}

void CloseEditors(PropertyGridPropertyState& item) {
    auto combo = std::move(item.combo);
    auto edit = std::move(item.edit);
    auto spin = std::move(item.spin);
    item.buttonDown = false;
    CloseEditor(std::move(combo));
    CloseEditor(std::move(edit));
    spin.reset();
}

bool IsEditableType(VARTYPE type) {
    switch (type) {
    case VT_BSTR: case VT_R4: case VT_R8: case VT_UI1: case VT_I2: case VT_INT:
    case VT_UINT: case VT_I4: case VT_UI2: case VT_UI4: case VT_BOOL:
        return true;
    default:
        return false;
    }
}

LRESULT CALLBACK GridEditorProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam,
                                UINT_PTR id, DWORD_PTR data) {
    auto* prop = reinterpret_cast<CMFCPropertyGridProperty*>(data);
    const auto* item = FindPropertyGridPropertyState(prop);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(hwnd, GridEditorProc, id);
        return ::DefSubclassProc(hwnd, message, wParam, lParam);
    }
    if (item && item->owner) {
        if (message == WM_CHAR && wParam >= L' ' && !item->validChars.empty() &&
            item->validChars.find(static_cast<wchar_t>(wParam)) == std::wstring::npos) return 0;
        if (message == WM_SETTEXT && lParam && !item->validChars.empty()) {
            const auto* text = reinterpret_cast<const wchar_t*>(lParam);
            if (std::wcsspn(text, item->validChars.c_str()) != std::wcslen(text) &&
                prop->CMFCPropertyGridProperty::FormatProperty().Compare(text) != 0) return FALSE;
        }
        if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN) {
            MSG msg{hwnd, message, wParam, lParam};
            if (item->owner->CMFCPropertyGridCtrl::PreTranslateMessage(&msg)) return 0;
        }
    }
    return HandleEditorMessage(hwnd, message, wParam, lParam);
}

bool AssignText(CMFCPropertyGridProperty* prop, const CString& text) {
    PropertyGridVariantValue before;
    before.Assign(prop->GetValue());
    if (!openmfc::detail::Virtual<42>(impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z)(prop, &text))
        return false;
    if (!PropertyGridValuesEqual(before.value, prop->GetValue())) {
        const auto* item = FindPropertyGridPropertyState(prop);
        if (item && item->owner)
            openmfc::detail::Virtual<95>(impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z)(item->owner, prop);
        else
            impl__SetModifiedFlag_CMFCPropertyGridProperty__IEAAXXZ(prop);
    }
    return true;
}
} // namespace

// Symbol: ?Show@CMFCPropertyGridProperty@@QEAAXHH@Z
extern "C" void MS_ABI impl__Show_CMFCPropertyGridProperty__QEAAXHH_Z(
    CMFCPropertyGridProperty* pThis, int bShow, int bAdjustLayout) {
    if (!pThis) {
        return;
    }

    pThis->Show(bShow ? TRUE : FALSE, bAdjustLayout ? TRUE : FALSE);
}
// Symbol: ?FormatProperty@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new(pRet) CString(pThis ? pThis->CMFCPropertyGridProperty::FormatProperty() : CString());
}
// Symbol: ?GetNameTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new(pRet) CString(pThis ? pThis->CMFCPropertyGridProperty::GetNameTooltip() : CString());
}
// Symbol: ?GetValueTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new(pRet) CString(pThis ? pThis->CMFCPropertyGridProperty::GetValueTooltip() : CString());
}
// Symbol: ?HasButton@CMFCPropertyGridProperty@@MEBAHXZ
extern "C" int MS_ABI impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ(CMFCPropertyGridProperty* pThis) {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(pThis);
    return state && state->HasButton();
}
// Symbol: ?IsSelected@CMFCPropertyGridProperty@@UEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty* pThis) {
    const PropertyGridPropertyState* propState = FindPropertyGridPropertyState(pThis);
    const PropertyGridCtrlState* ctrlState = propState && propState->owner ? FindPropertyGridCtrlState(propState->owner) : nullptr;
    return (ctrlState && ctrlState->current == pThis) ? TRUE : FALSE;
}
// Symbol: ?OnActivateByTab@CMFCPropertyGridProperty@@MEAAHXZ
extern "C" int MS_ABI impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ(CMFCPropertyGridProperty* pThis) {
    PropertyGridPropertyState* propState = FindMutablePropertyGridPropertyState(pThis);
    if (!pThis || !propState || !propState->owner || !pThis->IsEnabled() || !pThis->IsVisible()) return FALSE;
    propState->owner->SetCurSel(pThis, TRUE);
    return TRUE;
}
// Symbol: ?OnClickButton@CMFCPropertyGridProperty@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z(
    CMFCPropertyGridProperty* pThis, CPoint point) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pThis->IsEnabled() || item->buttonDown) return;
    if (item->combo) {
        HWND combo = item->combo->m_hWnd;
        ::SetFocus(combo);
        ::SendMessageW(combo, CB_SHOWDROPDOWN, TRUE, 0);
        return;
    }
    const auto kind = item->kind;
    long long packed;
    static_assert(sizeof(packed) == sizeof(point));
    std::memcpy(&packed, &point, sizeof(point));
    if (kind == PropertyGridKind::Color) {
        impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z(pThis, packed);
    } else if (kind == PropertyGridKind::File || kind == PropertyGridKind::Font) {
        item->buttonDown = true;
        if (kind == PropertyGridKind::File)
            impl__OnClickButton_CMFCPropertyGridFileProperty__UEAAXVCPoint___Z(pThis, packed);
        else
            impl__OnClickButton_CMFCPropertyGridFontProperty__UEAAXVCPoint___Z(pThis, packed);
        if (auto* live = FindMutablePropertyGridPropertyState(pThis)) {
            live->buttonDown = false;
            if (live->edit) ::SetFocus(live->edit->m_hWnd);
        }
    } else {
        openmfc::detail::Virtual<45>(impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z)(pThis, TRUE);
    }
}
// Symbol: ?OnClickValue@CMFCPropertyGridProperty@@UEAAHIVCPoint@@@Z
extern "C" int MS_ABI impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(
    CMFCPropertyGridProperty* pThis, unsigned int, CPoint) {
    if (!pThis || !pThis->IsEnabled()) return FALSE;
    PropertyGridPropertyState* propState = FindMutablePropertyGridPropertyState(pThis);
    if (propState && propState->owner) propState->owner->SetCurSel(pThis, TRUE);
    return TRUE;
}
// Symbol: ?OnDblClk@CMFCPropertyGridProperty@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z(
    CMFCPropertyGridProperty* pThis, CPoint) {
    if (!pThis) return FALSE;
    if (pThis->GetSubItemsCount() > 0) {
        pThis->Expand(!pThis->IsExpanded());
        return TRUE;
    }
    return openmfc::detail::Virtual<45>(impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z)(pThis, TRUE);
}
// Symbol: ?OnEdit@CMFCPropertyGridProperty@@UEAAHPEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(
    CMFCPropertyGridProperty* pThis, POINT* click) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pThis->IsEnabled() || !pThis->IsVisible() ||
        item->kind == PropertyGridKind::Group || item->endingEdit) return FALSE;
    auto* owner = item->owner;
    if (!::IsWindow(owner->m_hWnd)) return FALSE;
    owner->SetCurSel(pThis, TRUE);
    item = FindMutablePropertyGridPropertyState(pThis);
    auto* layout = FindPropertyGridCtrlState(owner);
    if (!item || item->owner != owner || !layout || layout->current != pThis) return FALSE;
    const auto& grid = *layout;
    if (item->edit) return ::IsWindow(item->edit->m_hWnd);

    CRect edit, spin;
    openmfc::detail::Virtual<33>(impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z)(pThis, &edit, &spin);
    if (edit.IsRectEmpty()) return FALSE;
    BOOL format = FALSE;
    item->edit.reset(static_cast<CWnd*>(
        openmfc::detail::Virtual<14>(impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z)(pThis, edit, &format)));
    if (!item->edit) return FALSE;
    HWND hwnd = item->edit->m_hWnd;
    HFONT font = grid.hFont ? grid.hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    if (grid.bMarkModifiedProperties && pThis->IsModified() && grid.hFontBold) font = grid.hFontBold;
    ::SendMessageW(hwnd, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    const CString value = pThis->CMFCPropertyGridProperty::FormatProperty();
    if (format) ::SetWindowTextW(hwnd, value);
    if (item->kind == PropertyGridKind::Color) ::SendMessageW(hwnd, EM_SETLIMITTEXT, 6, 0);
    ::SetWindowSubclass(hwnd, GridEditorProc, 1, reinterpret_cast<DWORD_PTR>(pThis));

    if (item->hasList && item->kind == PropertyGridKind::Value) {
        RECT comboRect = NativeRect(edit);
        comboRect.right = item->row.right;
        item->combo.reset(static_cast<CWnd*>(
            openmfc::detail::Virtual<35>(impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z)(pThis, owner, &comboRect)));
        if (!item->combo) { CloseEditors(*item); return FALSE; }
        HWND combo = item->combo->m_hWnd;
        ::SetWindowSubclass(combo, GridComboProc, 1, 0);
        ::SendMessageW(combo, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
        if (pThis->GetValue().vt == VT_BOOL) item->options = {grid.boolTrue, grid.boolFalse};
        for (const auto& opt : item->options)
            ::SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(opt.c_str()));
        item->selectedOption = static_cast<int>(::SendMessageW(
            combo, CB_FINDSTRINGEXACT, -1, reinterpret_cast<LPARAM>(value.GetString())));
        ::SendMessageW(combo, CB_SETCURSEL, item->selectedOption, 0);
    }
    if (!spin.IsRectEmpty()) {
        item->spin.reset(static_cast<CWnd*>(
            openmfc::detail::Virtual<15>(impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z)(pThis, spin)));
        if (!item->spin) { CloseEditors(*item); return FALSE; }
        ::SendMessageW(item->spin->m_hWnd, UDM_SETPOS32, 0, _wtoi(value.GetString()));
        ::SetWindowTextW(hwnd, value);
    }
    ::SetFocus(hwnd);
    if (!click) ::SendMessageW(hwnd, EM_SETSEL, 0, -1);
    else if (edit.PtInRect(CPoint(click->x, click->y))) {
        const LRESULT pos = ::SendMessageW(hwnd, EM_CHARFROMPOS, 0,
            MAKELPARAM(click->x - edit.left, click->y - edit.top));
        ::SendMessageW(hwnd, EM_SETSEL, LOWORD(pos), LOWORD(pos));
    }
    return TRUE;
}
// Symbol: ?PushChar@CMFCPropertyGridProperty@@UEAAHI@Z
extern "C" int MS_ABI impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z(
    CMFCPropertyGridProperty* pThis, unsigned int nChar) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item || !pThis->IsEnabled()) return FALSE;
    if (item->hasList && (nChar == VK_SPACE || nChar == VK_RETURN))
        return openmfc::detail::Virtual<45>(impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z)(pThis, TRUE);
    if (!item->edit || nChar < L' ') return FALSE;
    ::SendMessageW(item->edit->m_hWnd, WM_CHAR, nChar, 1);
    return TRUE;
}
// Symbol: ?EnableSpinControl@CMFCPropertyGridProperty@@QEAAXHHH@Z
extern "C" void MS_ABI impl__EnableSpinControl_CMFCPropertyGridProperty__QEAAXHHH_Z(
    CMFCPropertyGridProperty* pThis, int bEnable, int nMin, int nMax) {
    if (!pThis) return;
    PropertyGridPropertyState& state = EnsurePropertyGridPropertyState(pThis);
    state.spinEnabled = bEnable ? TRUE : FALSE;
    state.spinMin = nMin;
    state.spinMax = nMax;
    TouchPropertyGridCtrl(state.owner, FALSE);
}
// Symbol: ?AdjustInPlaceEditRect@CMFCPropertyGridProperty@@UEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(
    CMFCPropertyGridProperty* pThis, CRect* rectEdit, CRect* rectSpin) {
    if (!rectEdit || !rectSpin) return;
    rectEdit->SetRectEmpty();
    rectSpin->SetRectEmpty();
    const auto* item = FindPropertyGridPropertyState(pThis);
    if (!item || !item->owner || item->row.IsRectEmpty()) return;
    const auto& grid = EnsurePropertyGridCtrlState(item->owner);
    openmfc::detail::Virtual<32>(impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ)(pThis);
    *rectEdit = item->row;
    rectEdit->left = grid.listRect.left + grid.nLeftColumnWidth + 4;
    if (item->kind == PropertyGridKind::Color) rectEdit->left += item->row.Height();
    if (!item->button.IsRectEmpty()) rectEdit->right = item->button.left;
    if (item->spinEnabled && item->kind != PropertyGridKind::Color) {
        *rectSpin = *rectEdit;
        rectSpin->left = std::max(rectEdit->left, rectEdit->right - ::GetSystemMetrics(SM_CXVSCROLL));
        rectEdit->right = rectSpin->left;
    }
    --rectEdit->right;
    ++rectEdit->top;
    --rectEdit->bottom;
}
// Symbol: ?AdjustButtonRect@CMFCPropertyGridProperty@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ(CMFCPropertyGridProperty* pThis) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item) return;
    item->button.SetRectEmpty();
    if (item->HasButton() && !item->row.IsRectEmpty()) {
        item->button = item->row;
        item->button.left = std::max(item->row.left, item->row.right - item->row.Height());
    }
}
// Symbol: ?OnDrawName@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    RECT nativeRect = NativeRect(rect);
    ::DrawTextW(pDC->GetSafeHdc(), pThis->GetName(), -1, &nativeRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}
// Symbol: ?OnDrawValue@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    CString value = pThis->CMFCPropertyGridProperty::FormatProperty();
    RECT nativeRect = NativeRect(rect);
    ::DrawTextW(pDC->GetSafeHdc(), value, -1, &nativeRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}
// Symbol: ?OnDrawDescription@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    CString text = pThis->GetNameTooltip();
    RECT nativeRect = NativeRect(rect);
    ::DrawTextW(pDC->GetSafeHdc(), text, -1, &nativeRect, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
}
// Symbol: ?OnDrawButton@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty*, CDC* pDC, CRect rect) {
    if (!pDC || !pDC->GetSafeHdc()) return;
    RECT nativeRect = NativeRect(rect);
    ::DrawFrameControl(pDC->GetSafeHdc(), &nativeRect, DFC_BUTTON, DFCS_BUTTONPUSH);
}
// Symbol: ?OnDrawExpandBox@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || !pDC->GetSafeHdc() || pThis->GetSubItemsCount() <= 0) return;
    RECT nativeRect = NativeRect(rect);
    ::DrawFrameControl(pDC->GetSafeHdc(), &nativeRect, DFC_BUTTON,
                       pThis->IsExpanded() ? DFCS_BUTTONPUSH : (DFCS_BUTTONPUSH | DFCS_PUSHED));
    const int midX = (rect.left + rect.right) / 2;
    const int midY = (rect.top + rect.bottom) / 2;
    ::MoveToEx(pDC->GetSafeHdc(), rect.left + 3, midY, nullptr);
    ::LineTo(pDC->GetSafeHdc(), rect.right - 3, midY);
    if (!pThis->IsExpanded()) {
        ::MoveToEx(pDC->GetSafeHdc(), midX, rect.top + 3, nullptr);
        ::LineTo(pDC->GetSafeHdc(), midX, rect.bottom - 3);
    }
}
// Symbol: ?OnSetCursor@CMFCPropertyGridProperty@@UEBAHXZ
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty* pThis) {
    if (!pThis || !pThis->IsEnabled()) return FALSE;
    ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_ARROW)));
    return TRUE;
}
// Symbol: ?HitTest@CMFCPropertyGridProperty@@QEAAPEAV1@VCPoint@@PEAW4ClickArea@1@@Z
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(
    CMFCPropertyGridProperty* pThis, CPoint point, int* pClickArea) {
    const auto* item = FindPropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pThis->IsVisible()) return nullptr;
    const auto& grid = EnsurePropertyGridCtrlState(item->owner);
    if (item->row.PtInRect(point)) {
        const bool group = item->kind == PropertyGridKind::Group || !item->subItems.empty();
        if (pClickArea) {
            if (group && point.x < item->row.left + grid.nRowHeight) *pClickArea = 0;
            else if (point.x < grid.listRect.left + grid.nLeftColumnWidth ||
                     (group && grid.groupNameFullWidth)) *pClickArea = 1;
            else *pClickArea = 2;
        }
        return pThis;
    }
    if (pThis->IsExpanded() || grid.alphabeticMode) {
        for (auto* child : item->subItems) {
            auto* hit = impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(child, point, pClickArea);
            if (hit) return hit;
        }
    }
    return nullptr;
}
// Symbol: ?Init@CMFCPropertyGridProperty@@IEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty* pThis) {
    if (!pThis) return;
    EnsurePropertyGridPropertyState(pThis);
    pThis->SetModified(FALSE);
}
// Symbol: ?AddTerminalProp@CMFCPropertyGridProperty@@IEAAXAEAV?$CList@PEAVCMFCPropertyGridProperty@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(
    CMFCPropertyGridProperty* pThis, CList<CMFCPropertyGridProperty*, CMFCPropertyGridProperty*>* pList) {
    if (!pThis || !pList) return;

    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(pThis);
    if (!state || state->subItems.empty()) {
        pList->AddTail(pThis);
        return;
    }

    for (CMFCPropertyGridProperty* child : state->subItems) {
        impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(child, pList);
    }
}
// Symbol: ??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBVCOleVariant@@PEB_W_K222@Z
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, const COleVariant* varValue,
    const wchar_t* lpszDescr, DWORD_PTR dwData, const wchar_t* lpszEditMask,
    const wchar_t* lpszEditTemplate, const wchar_t* lpszValidChars)
{
    return new(pThis) CMFCPropertyGridProperty(*strName, *varValue, lpszDescr, dwData,
                                                lpszEditMask, lpszEditTemplate, lpszValidChars);
}
// Symbol: ??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, DWORD_PTR dwData, int nRowHeight)
{
    return new(pThis) CMFCPropertyGridProperty(*strName, dwData, nRowHeight);
}
CMFCPropertyGridProperty::CMFCPropertyGridProperty(const CString& strName, const COleVariant& varValue,
                                                     const wchar_t* lpszDescr, DWORD_PTR dwData,
                                                     const wchar_t* lpszEditMask,
                                                     const wchar_t* lpszEditTemplate,
                                                     const wchar_t* lpszValidChars)
    : m_dwData(dwData),
      m_bModified(FALSE), m_bEnabled(TRUE), m_bVisible(TRUE), m_bExpanded(FALSE) {
    // COleVariant's implicit copy would alias the caller's BSTR or SAFEARRAY.
    AssignPropertyGridVariant(m_varValue, varValue);
    m_strName = strName;
    if (lpszDescr) m_strDescr = lpszDescr;
    (void)lpszEditMask; (void)lpszEditTemplate;
    memset(_propgridproperty_padding, 0, sizeof(_propgridproperty_padding));
    auto& state = EnsurePropertyGridPropertyState(this);
    state.hasList = m_varValue.vt == VT_BOOL;
    if (lpszValidChars) state.validChars = lpszValidChars;
    state.originalValue.Assign(m_varValue);
    state.hasOriginalValue = TRUE;
}
CMFCPropertyGridProperty::CMFCPropertyGridProperty(const CString& strName, DWORD_PTR dwData, int nRowHeight)
    : m_strName(strName), m_dwData(dwData),
      m_bModified(FALSE), m_bEnabled(TRUE), m_bVisible(TRUE), m_bExpanded(TRUE) {
    (void)nRowHeight;
    memset(_propgridproperty_padding, 0, sizeof(_propgridproperty_padding));
    auto& state = EnsurePropertyGridPropertyState(this);
    state.kind = PropertyGridKind::Group;
    state.originalValue.Assign(m_varValue);
    state.hasOriginalValue = TRUE;
}
CMFCPropertyGridProperty::~CMFCPropertyGridProperty() {
    if (auto* item = FindMutablePropertyGridPropertyState(this)) {
        CloseEditors(*item);
        if (item->kind == PropertyGridKind::Color) DestroyGridColorMembers(this);
        if (item->kind == PropertyGridKind::File) DestroyGridFileMembers(this);
    }
    DeletePropertyGridChildren(this);
    RemovePropertyGridPropertyReferences(this);
}
const CString& CMFCPropertyGridProperty::GetName() const { return m_strName; }
const COleVariant& CMFCPropertyGridProperty::GetValue() const { return m_varValue; }
void CMFCPropertyGridProperty::SetValue(const COleVariant& varValue) {
    if (&varValue == &m_varValue) return;
    AssignPropertyGridVariant(m_varValue, varValue);
    m_bModified = IsValueChanged();
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state) {
        if (state->kind == PropertyGridKind::Value) state->hasList = m_varValue.vt == VT_BOOL || !state->options.empty();
        if (state->edit) ::SetWindowTextW(state->edit->m_hWnd, FormatProperty());
        TouchPropertyGridCtrl(state->owner, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::IsModified() const { return m_bModified; }
void CMFCPropertyGridProperty::SetModified(BOOL bModified) {
    m_bModified = bModified;
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->owner) {
        TouchPropertyGridCtrl(state->owner, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::IsEnabled() const { return m_bEnabled; }
void CMFCPropertyGridProperty::SetEnabled(BOOL bEnable) {
    m_bEnabled = bEnable;
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (!bEnable && state && state->edit) CMFCPropertyGridProperty::OnEndEdit();
    if (state && state->owner) {
        TouchPropertyGridCtrl(state->owner, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::IsVisible() const { return m_bVisible; }
void CMFCPropertyGridProperty::Show(BOOL bShow) {
    m_bVisible = bShow;
    const auto* item = FindPropertyGridPropertyState(this);
    if (!bShow && item && item->edit) CMFCPropertyGridProperty::OnEndEdit();
}
void CMFCPropertyGridProperty::Show(BOOL bShow, BOOL bAdjustLayout) {
    Show(bShow);
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->owner) {
        TouchPropertyGridCtrl(state->owner, bAdjustLayout);
    }
}
int CMFCPropertyGridProperty::AddSubItem(CMFCPropertyGridProperty* pProp) {
    if (!pProp || pProp == this) return -1;
    if (IsPropertyGridAncestorOf(pProp, this)) return -1;

    auto& parentState = EnsurePropertyGridPropertyState(this);
    auto& subItems = parentState.subItems;
    auto it = std::find(subItems.begin(), subItems.end(), pProp);
    if (it != subItems.end()) return static_cast<int>(it - subItems.begin());

    DetachPropertyFromParent(pProp);
    DetachPropertyFromGrid(pProp);
    EnsurePropertyGridPropertyState(pProp).parent = this;
    SetPropertyGridOwnerRecursive(pProp, parentState.owner);

    subItems.push_back(pProp);
    TouchPropertyGridCtrl(parentState.owner, TRUE);
    return static_cast<int>(subItems.size() - 1);
}
int CMFCPropertyGridProperty::GetSubItemsCount() const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    return state ? static_cast<int>(state->subItems.size()) : 0;
}
CMFCPropertyGridProperty* CMFCPropertyGridProperty::GetSubItem(int nIndex) const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->subItems.size())) return nullptr;
    return state->subItems[static_cast<size_t>(nIndex)];
}
void CMFCPropertyGridProperty::RemoveAllSubItems() {
    auto& state = EnsurePropertyGridPropertyState(this);
    CMFCPropertyGridCtrl* owner = state.owner;
    if (owner) {
        PropertyGridCtrlState* ctrlState = FindMutablePropertyGridCtrlState(owner);
        if (ctrlState) {
            for (CMFCPropertyGridProperty* child : state.subItems) {
                if (ctrlState->current == child || IsPropertyGridAncestorOf(child, ctrlState->current)) {
                    ctrlState->current = nullptr;
                    break;
                }
            }
        }
    }

    std::vector<CMFCPropertyGridProperty*> children = state.subItems;
    state.subItems.clear();
    for (CMFCPropertyGridProperty* child : children) {
        PropertyGridPropertyState* childState = FindMutablePropertyGridPropertyState(child);
        if (childState && childState->parent == this) {
            childState->parent = nullptr;
            SetPropertyGridOwnerRecursive(child, nullptr);
        }
        delete child;
    }
    TouchPropertyGridCtrl(owner, TRUE);
}
void CMFCPropertyGridProperty::Expand(BOOL bExpand) {
    m_bExpanded = bExpand;
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->owner) {
        TouchPropertyGridCtrl(state->owner, TRUE);
    }
}
BOOL CMFCPropertyGridProperty::IsExpanded() const { return m_bExpanded; }
void CMFCPropertyGridProperty::SetData(DWORD_PTR dwData) {
    m_dwData = dwData;
}
DWORD_PTR CMFCPropertyGridProperty::GetData() const { return m_dwData; }
BOOL CMFCPropertyGridProperty::AddOption(const wchar_t* lpszOption, BOOL bInsertUnique) {
    if (!lpszOption) return FALSE;
    auto& state = EnsurePropertyGridPropertyState(this);
    std::wstring option(lpszOption);
    if (bInsertUnique) {
        auto it = std::find(state.options.begin(), state.options.end(), option);
        if (it != state.options.end()) {
            return TRUE;
        }
    }
    state.hasList = true;
    state.options.push_back(std::move(option));
    openmfc::detail::Virtual<32>(impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ)(this);
    if (state.selectedOption < 0) {
        state.selectedOption = 0;
    }
    TouchPropertyGridCtrl(state.owner, FALSE);
    return TRUE;
}
const wchar_t* CMFCPropertyGridProperty::GetOption(int nIndex) const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->options.size())) return nullptr;
    return state->options[static_cast<size_t>(nIndex)].c_str();
}
int CMFCPropertyGridProperty::GetOptionCount() const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    return state ? static_cast<int>(state->options.size()) : 0;
}
void CMFCPropertyGridProperty::RemoveAllOptions() {
    auto& state = EnsurePropertyGridPropertyState(this);
    state.options.clear();
    state.hasList = m_varValue.vt == VT_BOOL;
    openmfc::detail::Virtual<32>(impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ)(this);
    state.selectedOption = -1;
    TouchPropertyGridCtrl(state.owner, FALSE);
}
void CMFCPropertyGridProperty::Enable(BOOL bEnable) {
    SetEnabled(bEnable);
}
int CMFCPropertyGridProperty::GetExpandedSubItems(BOOL bIncludeHidden) const {
    return CountExpandedPropertyGridSubItems(this, bIncludeHidden);
}
int CMFCPropertyGridProperty::GetHierarchyLevel() const {
    int level = 0;
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    while (state && state->parent) {
        ++level;
        state = FindPropertyGridPropertyState(state->parent);
    }
    return level;
}
BOOL CMFCPropertyGridProperty::IsParentExpanded() const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    while (state && state->parent) {
        if (!state->parent->IsExpanded()) return FALSE;
        state = FindPropertyGridPropertyState(state->parent);
    }
    return TRUE;
}
BOOL CMFCPropertyGridProperty::IsSubItem(CMFCPropertyGridProperty* pProp) const {
    return IsPropertyGridAncestorOf(this, pProp);
}
BOOL CMFCPropertyGridProperty::IsSubItem(void* pProp) const {
    return IsSubItem(static_cast<CMFCPropertyGridProperty*>(pProp));
}
CMFCPropertyGridProperty* CMFCPropertyGridProperty::FindSubItemByData(DWORD_PTR dwData) const {
    return FindPropertyGridSubItemByData(const_cast<CMFCPropertyGridProperty*>(this), dwData);
}
CString CMFCPropertyGridProperty::FormatProperty() {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    const PropertyGridCtrlState* ctrlState = (state && state->owner) ? FindPropertyGridCtrlState(state->owner) : nullptr;
    if (state && (state->kind == PropertyGridKind::Color || state->kind == PropertyGridKind::Font)) {
        alignas(CString) unsigned char storage[sizeof(CString)];
        auto* result = reinterpret_cast<CString*>(storage);
        if (state->kind == PropertyGridKind::Color)
            impl__FormatProperty_CMFCPropertyGridColorProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(this, result);
        else
            impl__FormatProperty_CMFCPropertyGridFontProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(this, result);
        CString text = *result;
        result->~CString();
        return text;
    }
    return CString(PropertyGridVariantToString(m_varValue, ctrlState).c_str());
}
CString CMFCPropertyGridProperty::GetNameTooltip() {
    return m_strName;
}
CString CMFCPropertyGridProperty::GetValueTooltip() {
    return FormatProperty();
}
BOOL CMFCPropertyGridProperty::IsValueChanged() const {
    const PropertyGridPropertyState* state = FindPropertyGridPropertyState(this);
    if (!state || !state->hasOriginalValue) return m_bModified;
    return !PropertyGridValuesEqual(m_varValue, state->originalValue.value);
}
void CMFCPropertyGridProperty::ResetOriginalValue() {
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->hasOriginalValue) {
        if (state->kind == PropertyGridKind::Color)
            impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(this, state->originalValue.value.lVal);
        else {
            AssignPropertyGridVariant(m_varValue, state->originalValue.value);
            if (state->edit) ::SetWindowTextW(state->edit->m_hWnd, CMFCPropertyGridProperty::FormatProperty());
        }
        PropertyGridPropertyState* updatedState = FindMutablePropertyGridPropertyState(this);
        if (updatedState && updatedState->owner) {
            TouchPropertyGridCtrl(updatedState->owner, FALSE);
        }
    }
    SetModified(FALSE);
}
void CMFCPropertyGridProperty::SetOriginalValue(const COleVariant& varValue) {
    auto& state = EnsurePropertyGridPropertyState(this);
    state.originalValue.Assign(varValue);
    state.hasOriginalValue = TRUE;
    m_bModified = IsValueChanged();
    TouchPropertyGridCtrl(state.owner, FALSE);
}
void CMFCPropertyGridProperty::SetName(const wchar_t* lpszName, BOOL bRedraw) {
    m_strName = lpszName ? lpszName : L"";
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->owner && bRedraw) {
        TouchPropertyGridCtrl(state->owner, TRUE);
    }
}
void CMFCPropertyGridProperty::Redraw() {
    PropertyGridPropertyState* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->owner) {
        TouchPropertyGridCtrl(state->owner, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::RemoveSubItem(CMFCPropertyGridProperty*& pProp, BOOL bDelete) {
    if (!pProp) return FALSE;
    auto& state = EnsurePropertyGridPropertyState(this);
    auto it = std::find(state.subItems.begin(), state.subItems.end(), pProp);
    if (it == state.subItems.end()) return FALSE;

    CMFCPropertyGridProperty* removed = *it;
    state.subItems.erase(it);
    PropertyGridPropertyState* childState = FindMutablePropertyGridPropertyState(removed);
    if (childState && childState->parent == this) {
        childState->parent = nullptr;
        SetPropertyGridOwnerRecursive(removed, nullptr);
    }
    if (bDelete) {
        delete removed;
    }
    pProp = nullptr;
    TouchPropertyGridCtrl(state.owner, TRUE);
    return TRUE;
}
BOOL CMFCPropertyGridProperty::RemoveSubItem(void*& pProp, BOOL bDelete) {
    CMFCPropertyGridProperty* typed = static_cast<CMFCPropertyGridProperty*>(pProp);
    BOOL result = RemoveSubItem(typed, bDelete);
    pProp = typed;
    return result;
}
void CMFCPropertyGridProperty::ExpandDeep(BOOL bExpand) {
    ExpandPropertyRecursive(this, bExpand);
}
void CMFCPropertyGridProperty::SetOwnerList(CMFCPropertyGridCtrl* pWndList) {
    SetPropertyGridOwnerRecursive(this, pWndList);
}
void CMFCPropertyGridProperty::SetModifiedFlag() {
    SetModified(IsValueChanged());
}
BOOL CMFCPropertyGridProperty::OnUpdateValue() {
    auto* item = FindMutablePropertyGridPropertyState(this);
    if (!item || !item->edit || !::IsWindow(item->edit->m_hWnd)) return FALSE;
    if (item->kind == PropertyGridKind::Color)
        return impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(this);
    HWND edit = item->edit->m_hWnd;
    CString text;
    const int length = ::GetWindowTextLengthW(edit);
    text.ReleaseBuffer(::GetWindowTextW(edit, text.GetBuffer(length), length + 1));
    if (text == CMFCPropertyGridProperty::FormatProperty()) return TRUE;
    return AssignText(this, text);
}
BOOL CMFCPropertyGridProperty::OnEndEdit() {
    openmfc::detail::Virtual<36>(impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ)(this);
    SetModified(IsValueChanged());
    return TRUE;
}
void CMFCPropertyGridProperty::OnSelectCombo() {
    auto* item = FindMutablePropertyGridPropertyState(this);
    if (!item || item->options.empty()) return;
    const int index = item->combo
        ? static_cast<int>(::SendMessageW(item->combo->m_hWnd, CB_GETCURSEL, 0, 0))
        : item->selectedOption;
    if (index < 0 || index >= static_cast<int>(item->options.size())) return;
    item->selectedOption = index;
    CString text(item->options[index].c_str());
    if (item->edit) ::SetWindowTextW(item->edit->m_hWnd, text);
    AssignText(this, text);
}
void CMFCPropertyGridProperty::OnCloseCombo() {
    const auto* item = FindPropertyGridPropertyState(this);
    if (item && item->edit && !item->endingEdit) ::SetFocus(item->edit->m_hWnd);
}
BOOL CMFCPropertyGridProperty::OnRotateListValue(BOOL bForward) {
    auto* item = FindMutablePropertyGridPropertyState(this);
    if (!item || !IsEnabled()) return FALSE;
    if (item->options.empty()) {
        if (m_varValue.vt != VT_BOOL) return FALSE;
        const auto* grid = FindPropertyGridCtrlState(item->owner);
        const bool wasTrue = m_varValue.boolVal != VARIANT_FALSE;
        const auto* text = wasTrue ? (grid ? grid->boolFalse.c_str() : L"False")
                                  : (grid ? grid->boolTrue.c_str() : L"True");
        return AssignText(this, CString(text));
    }
    const std::wstring current = CMFCPropertyGridProperty::FormatProperty().GetString();
    const auto it = std::find(item->options.begin(), item->options.end(), current);
    const int count = static_cast<int>(item->options.size());
    const int index = it == item->options.end() ? (bForward ? 0 : count - 1)
        : (static_cast<int>(it - item->options.begin()) + (bForward ? 1 : count - 1)) % count;
    item->selectedOption = index;
    if (item->combo) ::SendMessageW(item->combo->m_hWnd, CB_SETCURSEL, index, 0);
    CMFCPropertyGridProperty::OnSelectCombo();
    return TRUE;
}

// === Moved from ManualThunks.cpp ===
//
// Retail layout this block refers to (read from the disassembly cited in each
// function; the OpenMFC CMFCPropertyGridProperty in include/openmfc/afxmfc.h
// does NOT have these members -- it keeps tree/owner data in the
// PropertyGridPropertyState side table from detail/MfccoreSupport.h):
//   +0x08 m_varValue (COleVariant, vt at +0x08, payload at +0x10)
//   +0x40 m_dwFlags        +0x44 m_Rect          +0x54 m_rectButton
//   +0x70 m_bGroup         +0x100 m_pWndInPlace  +0x108 m_pWndCombo
//   +0x110 m_pWndSpin      +0x118 m_pWndList     +0x120 m_pParent
//   +0x128 m_lstSubItems (CList; its head pointer at +0x130)

// Symbol: ?AddSubItem@CMFCPropertyGridProperty@@QEAAHPEAV1@@Z
// Transcribed from retail RVA 0xc11b0 (mfc140u):
//   if (!m_bGroup /*+0x70*/) return FALSE;
//   if (pProp->m_pWndList /*+0x118 of pProp, not this*/ != NULL)
//       for each pListProp in pProp->m_pWndList->m_lstProps (head at +0x610):
//           if (pListProp == pProp || pListProp->IsSubItem(pProp)) return FALSE;
//   pProp->m_pParent = this;            // +0x120
//   m_lstSubItems.AddTail(pProp);       // +0x128
//   pProp->m_pWndList = m_pWndList;     // +0x118, the direct child only
//   return TRUE;
// The parent/list/owner stores land in the side table.
extern "C" int MS_ABI impl__AddSubItem_CMFCPropertyGridProperty__QEAAHPEAV1__Z(
    CMFCPropertyGridProperty* pThis, CMFCPropertyGridProperty* pProp) {
    auto* parent = FindMutablePropertyGridPropertyState(pThis);
    auto* child = FindMutablePropertyGridPropertyState(pProp);
    if (!parent || !child || parent->kind != PropertyGridKind::Group || child->owner || child->parent)
        return FALSE;
    return pThis->AddSubItem(pProp) >= 0;
}

// Symbol: ?CreateCombo@CMFCPropertyGridProperty@@MEAAPEAVCComboBox@@PEAVCWnd@@VCRect@@@Z
// The list is created hidden. CB_SHOWDROPDOWN opens it over the edit.
extern "C" void* MS_ABI impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CWnd* pWndParent, RECT* pRect) {
    if (!pRect || !pWndParent) return nullptr;
    auto combo = std::make_unique<CComboBox>();
    pRect->bottom = pRect->top + 400;
    if (!combo->Create(WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_NOINTEGRALHEIGHT,
                       *pRect, pWndParent, 3)) return nullptr;
    return combo.release();
}

// Symbol: ?CreateInPlaceEdit@CMFCPropertyGridProperty@@UEAAPEAVCWnd@@VCRect@@AEAH@Z
extern "C" void* MS_ABI impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectEdit, int* pbDefaultFormat) {
    const auto* item = FindPropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pRectEdit || !pbDefaultFormat || !IsEditableType(pThis->GetValue().vt))
        return nullptr;
    auto edit = std::make_unique<CEdit>();
    DWORD style = WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL;
    if (!pThis->IsEnabled() || item->kind == PropertyGridKind::Font) style |= ES_READONLY;
    if (!edit->Create(style, *pRectEdit, item->owner, 3)) return nullptr;
    *pbDefaultFormat = TRUE;
    return edit.release();
}

// Symbol: ?CreateSpinControl@CMFCPropertyGridProperty@@UEAAPEAVCSpinButtonCtrl@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectSpin) {
    const auto* item = FindPropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pRectSpin) return nullptr;
    // Keep room for the CMFCSpinButtonCtrl hover and tracking flags.
    struct GridSpin final : CSpinButtonCtrl { BOOL flags[5]{}; };
    static_assert(sizeof(GridSpin) == 0x100);
    auto spin = std::make_unique<GridSpin>();
    if (!spin->Create(WS_CHILD | WS_VISIBLE | UDS_ARROWKEYS | UDS_SETBUDDYINT | UDS_NOTHOUSANDS,
                      *pRectSpin, item->owner, 3)) return nullptr;
    if (item->edit) ::SendMessageW(spin->m_hWnd, UDM_SETBUDDY, reinterpret_cast<WPARAM>(item->edit->m_hWnd), 0);
    if (item->spinMin || item->spinMax) spin->SetRange32(item->spinMin, item->spinMax);
    return spin.release();
}

// Symbol: ?OnCtlColor@CMFCPropertyGridProperty@@MEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, unsigned int nCtlColor) {
    const auto* item = FindPropertyGridPropertyState(pThis);
    if (!item || !pDC || !pDC->GetSafeHdc()) return nullptr;
    const auto* grid = FindPropertyGridCtrlState(item->owner);
    HDC dc = pDC->GetSafeHdc();
    if (grid) {
        if (grid->customColors[1] != CLR_NONE) ::SetTextColor(dc, grid->customColors[1]);
        if (grid->customColors[0] != CLR_NONE) ::SetBkColor(dc, grid->customColors[0]);
        if (grid->backgroundBrush) return grid->backgroundBrush;
    }
    if (IsEditableType(pThis->GetValue().vt) && (!pThis->IsEnabled() || item->kind == PropertyGridKind::Font)) {
        ::SetBkColor(dc, ::GetSysColor(COLOR_BTNFACE));
        return ::GetSysColorBrush(COLOR_BTNFACE);
    }
    if (grid && grid->customColors[1] != CLR_NONE) return ::GetSysColorBrush(COLOR_WINDOW);
    return nullptr;
}

// Symbol: ?OnDestroyWindow@CMFCPropertyGridProperty@@MEAAXXZ
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(
    CMFCPropertyGridProperty* pThis) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item) return;
    if (item->kind == PropertyGridKind::Color) CloseGridColorPopup(pThis);
    CloseEditors(*item);
    if (pThis->GetValue().vt == VT_BOOL) {
        item->options.clear();
        item->selectedOption = -1;
    }
}

// Symbol: ?Reposition@CMFCPropertyGridProperty@@IEAAXAEAH@Z
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(
    CMFCPropertyGridProperty* pThis, int* pY) {
    auto* item = FindMutablePropertyGridPropertyState(pThis);
    if (!item || !item->owner || !pY) return;
    const auto& grid = EnsurePropertyGridCtrlState(item->owner);
    bool visible = pThis->IsVisible();
    for (auto* parent = item->parent; parent && visible; ) {
        visible = parent->IsVisible() && (grid.alphabeticMode || parent->IsExpanded());
        const auto* ancestor = FindPropertyGridPropertyState(parent);
        parent = ancestor ? ancestor->parent : nullptr;
    }
    const bool terminal = item->kind != PropertyGridKind::Group && item->subItems.empty();
    if (visible && (!grid.alphabeticMode || terminal)) {
        const int indent = grid.alphabeticMode ? 0 : pThis->GetHierarchyLevel() * grid.nRowHeight;
        item->row.SetRect(grid.listRect.left + indent, *pY, grid.listRect.right, *pY + grid.nRowHeight);
        *pY += grid.nRowHeight;
        openmfc::detail::Virtual<32>(impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ)(pThis);
        AddGridTools(item->owner, item->row);
        if (item->edit) {
            CRect edit, spin;
            openmfc::detail::Virtual<33>(impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z)(pThis, &edit, &spin);
            ::MoveWindow(item->edit->m_hWnd, edit.left, edit.top, edit.Width(), edit.Height(), TRUE);
            if (item->spin) ::MoveWindow(item->spin->m_hWnd, spin.left, spin.top, spin.Width(), spin.Height(), TRUE);
            if (item->combo) ::MoveWindow(item->combo->m_hWnd, edit.left, edit.top, item->row.right - edit.left, 400, FALSE);
        }
    } else {
        item->row.SetRectEmpty();
        item->button.SetRectEmpty();
        if (item->edit) pThis->CMFCPropertyGridProperty::OnEndEdit();
    }
    for (auto* child : item->subItems) impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(child, pY);
}

// Symbol: ?SetFlags@CMFCPropertyGridProperty@@IEAAXXZ
extern "C" void MS_ABI impl__SetFlags_CMFCPropertyGridProperty__IEAAXXZ(
    CMFCPropertyGridProperty* pThis) {
    if (!pThis) return;
    EnsurePropertyGridPropertyState(pThis).hasList = pThis->GetValue().vt == VT_BOOL;
    openmfc::detail::Virtual<32>(impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ)(pThis);
}

// Symbol: ?TextToVar@CMFCPropertyGridProperty@@MEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
// Transcribed from retail RVA 0xc2d70 (mfc140u; not in the RVA symbol map,
// resolved through the mfc140u export table by ordinal).  It copies strText
// (CloneData) and switches on m_varValue.vt, assigning in place (no SetValue,
// no redraw):
//   VT_BSTR            m_varValue = (LPCTSTR)str
//   VT_R8              d = 0; str.TrimLeft(); str.TrimRight();
//                      if (!str.IsEmpty()) swscanf_s(str, L"%lf", &d); m_varValue = d
//   VT_R4              same with float and L"%f"
//   VT_I2              m_varValue = (short)_wtoi(str)
//   VT_BOOL            str.TrimRight();
//                      m_varValue = (short)(wcscmp(str, m_pWndList->m_strTrue) == 0)
//                      (operator=(short) keeps VT_BOOL and stores 0 / -1)
//   VT_UI1             m_varValue = str.IsEmpty() ? 0 : low byte of str[0]
//   VT_UI2             m_varValue.uiVal = (USHORT)_wtoi(str)          (vt unchanged)
//   VT_UI4, VT_UINT    m_varValue.ulVal = wcstoul(strText, NULL, 10)  (original text)
//   VT_I4, VT_INT      m_varValue = _wtol(str)
//   anything else      return FALSE
// then TRUE.  IAT slots resolved with iatu.py: _wtoi, _wtol, wcstoul, wcscmp;
// the scanf helper at 0xcc448 (mfc140u) forwards to __stdio_common_vswscanf
// with the secure-CRT option bit, i.e. swscanf_s.
// m_pWndList->m_strTrue is the CString at m_pWndList +0x560 (retail AtlThrows
// E_FAIL if its buffer pointer were NULL, which a live CString never is).
// The trims use the iswspace-based PgTrimBoth/PgTrimRight helpers above, which
// match retail's TrimLeft (0x127f0) and TrimRight (0x12750); OpenMFC's inline
// CString trims strip only space/tab/CR/LF.
// Deviations: (1) m_strTrue comes from the owning grid's PropertyGridCtrlState
// boolTrue (set by SetBoolLabels, default L"True"); with no owner the default
// L"True" is used, where retail would fault dereferencing a NULL m_pWndList;
// (2) swscanf is used in place of swscanf_s -- identical for %f / %lf, which
// take no buffer-size argument; (3) NULL pThis/strText return FALSE where
// retail would fault.
extern "C" int MS_ABI impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCPropertyGridProperty* pThis, const CString* pstrText) {
    if (!pThis || !pstrText) return FALSE;

    CString str = *pstrText;
    const wchar_t* psz = static_cast<const wchar_t*>(str);
    // m_varValue itself (retail assigns the member in place).
    VARIANT& var = const_cast<COleVariant&>(pThis->GetValue());

    switch (var.vt) {
    case VT_BSTR:
        PgVarAssignString(var, psz);
        break;
    case VT_R8: {
        double d = 0.0;
        const std::wstring trimmed = PgTrimBoth(psz);
        if (!trimmed.empty()) {
            swscanf(trimmed.c_str(), L"%lf", &d);
        }
        PgVarAssignDouble(var, d);
        break;
    }
    case VT_R4: {
        float f = 0.0f;
        const std::wstring trimmed = PgTrimBoth(psz);
        if (!trimmed.empty()) {
            swscanf(trimmed.c_str(), L"%f", &f);
        }
        PgVarAssignFloat(var, f);
        break;
    }
    case VT_I2:
        PgVarAssignShort(var, static_cast<short>(_wtoi(str)));
        break;
    case VT_BOOL: {
        const std::wstring trimmed = PgTrimRight(psz);
        const PropertyGridPropertyState* state = FindPropertyGridPropertyState(pThis);
        const PropertyGridCtrlState* ctrlState =
            (state && state->owner) ? FindPropertyGridCtrlState(state->owner) : nullptr;
        const wchar_t* strTrue = ctrlState ? ctrlState->boolTrue.c_str() : L"True";
        PgVarAssignShort(var, static_cast<short>(wcscmp(trimmed.c_str(), strTrue) == 0));
        break;
    }
    case VT_UI1:
        PgVarAssignByte(var, str.IsEmpty() ? static_cast<BYTE>(0) : static_cast<BYTE>(str[0]));
        break;
    case VT_UI2:
        var.uiVal = static_cast<USHORT>(_wtoi(str));
        break;
    case VT_UI4:
    case VT_UINT:
        var.ulVal = wcstoul(static_cast<const wchar_t*>(*pstrText), nullptr, 10);
        break;
    case VT_I4:
    case VT_INT:
        PgVarAssignLong(var, _wtol(str));
        break;
    default:
        return FALSE;
    }
    return TRUE;
}
