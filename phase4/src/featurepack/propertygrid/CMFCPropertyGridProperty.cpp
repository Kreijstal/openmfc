// CMFCPropertyGridProperty — OpenMFC implementation.
// Sources: ctrlcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RetailControlDispatch.h"


#include "detail/RetailControlVftables.h"
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(CMFCPropertyGridProperty*);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*);
extern "C" void* OpenMFCControlVisualManager();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, unsigned long, unsigned long);
extern "C" void* MS_ABI impl___0CMFCToolBarComboBoxButton__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCToolBarComboBoxButton__UEAA_XZ(void*);
static BYTE* PropertyGlobals() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<int*>(data)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); *reinterpret_cast<int*>(data) = 1; }
    return data;
}
static COLORREF PropertyColor(size_t offset) { return *reinterpret_cast<COLORREF*>(PropertyGlobals() + offset); }
static HBRUSH PropertyBrush(size_t offset) { return *reinterpret_cast<HBRUSH*>(PropertyGlobals() + offset); }
static CString PropertyEditorText(CMFCPropertyGridProperty* property) {
    HWND edit = property->m_pWndInPlace->m_hWnd;
    int length = ::GetWindowTextLengthW(edit);
    std::wstring text(length + 1, L'\0'); ::GetWindowTextW(edit, &text[0], length + 1);
    return CString(text.c_str());
}
struct PropertyWaitCursor {
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    PropertyWaitCursor() { if (app) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(app); }
    ~PropertyWaitCursor() { if (app) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(app); }
};
// Retail CMFCPropertyGridProperty::Init, RVA 0xc0e80.
static void InitializeGridPropertyMembers(CMFCPropertyGridProperty* p) {
    InstallControlVft(p, g_retailVft_CMFCPropertyGridProperty);
    p->m_bEnabled = TRUE;
    p->m_bExpanded = !p->m_bIsValueList;
    p->m_pWndList = nullptr;
    p->m_pParent = nullptr;
    p->m_pWndInPlace = nullptr;
    p->m_pWndCombo = nullptr;
    p->m_pWndSpin = nullptr;
    p->m_bButtonIsFocused = p->m_bInPlaceEdit = p->m_bButtonIsDown = FALSE;
    p->m_bAllowEdit = TRUE;
    p->m_bNameIsTruncated = p->m_bValueIsTruncated = FALSE;
    p->m_Rect.SetRectEmpty();
    p->m_rectButton.SetRectEmpty();
    p->m_nMinValue = p->m_nMaxValue = 0;
    p->m_bIsModified = FALSE;
    p->m_bIsVisible = TRUE;
}

// Implementations this unit calls that are defined with their own class.
extern "C" int MS_ABI impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(CMFCPropertyGridProperty* pThis, int p0);
// ?IsSubItem@CMFCPropertyGridProperty@@IEBAHPEAV1@@Z -- defined in propertygrid/Thunks.cpp.
extern "C" int MS_ABI impl__IsSubItem_CMFCPropertyGridProperty__IEBAHPEAV1__Z(const CMFCPropertyGridProperty* pThis, void* pProp);
extern "C" void MS_ABI impl__AfxCheckError__YAXJ_Z(long);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
// ?AfxThrowMemoryException@@YAXXZ
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void* MS_ABI impl___0CMFCMaskedEdit__QEAA_XZ(void*);
extern "C" void MS_ABI impl__EnableMask_CMFCMaskedEdit__QEAAXPEB_W0_W0_Z(void*, const wchar_t*, const wchar_t*, wchar_t, const wchar_t*);
extern "C" void MS_ABI impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(void*, const wchar_t*);
// Window-object construction for CreateCombo / CreateInPlaceEdit / CreateSpinControl:
// detail/MemcoreSupport.cpp (??2@ / ??3@), core/window/CWndConstruction.cpp
// (??0CWnd@@ / ??1CWnd@@), featurepack/controls/CMFCSpinButtonCtrl.cpp.
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);
extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CWnd__UEAA_XZ(CWnd* pThis);
extern "C" void* MS_ABI impl___0CMFCSpinButtonCtrl__QEAA_XZ(void* pThis);
// Retail allocation sizes: CComboBox / CEdit are 0xe8 (= sizeof CWnd, CreateCombo
// RVA 0xc3810 / CreateInPlaceEdit RVA 0xc3590), CMFCSpinButtonCtrl 0x100
// (CreateSpinControl RVA 0xc3700).
constexpr std::size_t kPgWndObjectSize = 0xe8;
constexpr std::size_t kPgSpinObjectSize = 0x100;
static_assert(sizeof(CWnd) == kPgWndObjectSize, "OpenMFC CWnd must be retail's 0xe8 bytes");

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
// Retail mfc140u RVA 0xc4270.
// Symbol: ?GetNameTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new(pRet) CString(pThis ? pThis->CMFCPropertyGridProperty::GetNameTooltip() : CString());
}
// Retail mfc140u RVA 0xc4270.
// Symbol: ?GetValueTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new(pRet) CString();
}
// Retail mfc140u RVA 0xc11a0.
// Symbol: ?HasButton@CMFCPropertyGridProperty@@MEBAHXZ
extern "C" int MS_ABI impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ(CMFCPropertyGridProperty* pThis) {
    return (pThis->m_dwFlags & 3) != 0;
}
// Symbol: ?IsSelected@CMFCPropertyGridProperty@@UEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty* pThis) {
    const CMFCPropertyGridProperty* propState = FindPropertyGridPropertyState(pThis);
    const CMFCPropertyGridCtrl* ctrlState = propState && propState->m_pWndList ? FindPropertyGridCtrlState(propState->m_pWndList) : nullptr;
    return (ctrlState && ctrlState->m_pSel == pThis) ? TRUE : FALSE;
}
// Symbol: ?OnActivateByTab@CMFCPropertyGridProperty@@MEAAHXZ
extern "C" int MS_ABI impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ(CMFCPropertyGridProperty* pThis) {
    // Retail 0xc46f0.
    if (pThis->m_bInPlaceEdit) {
        if (!(pThis->m_dwFlags & 2)) return FALSE;
        pThis->m_bButtonIsFocused = !pThis->m_bButtonIsFocused;
        ::RedrawWindow(pThis->m_pWndList->m_hWnd, reinterpret_cast<RECT*>(&pThis->m_rectButton), nullptr, 0x105);
        return TRUE;
    }
    if (!pThis->m_bEnabled || !RetailControlCall<BOOL>(pThis->m_pWndList, 98, pThis, static_cast<POINT*>(nullptr))) return FALSE;
    CWnd* edit = pThis->m_pWndInPlace;
    if (edit && edit->IsKindOf(RUNTIME_CLASS(CEdit)) && ::IsWindow(edit->m_hWnd)) {
        ::SendMessageW(edit->m_hWnd, EM_SETSEL, 0, -1);
        ::SendMessageW(edit->m_hWnd, EM_SCROLLCARET, 0, 0);
    }
    return TRUE;
}
// Symbol: ?OnClickButton@CMFCPropertyGridProperty@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z(
    CMFCPropertyGridProperty* pThis, CPoint) {
    if (pThis) impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(pThis, TRUE);
}
// Retail mfc140u RVA 0xc3a10.
// Symbol: ?OnClickValue@CMFCPropertyGridProperty@@UEAAHIVCPoint@@@Z
extern "C" int MS_ABI impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(
    CMFCPropertyGridProperty* pThis, unsigned int message, CPoint point) {
    if (!pThis->m_pWndInPlace) return FALSE;
    CWnd* target = pThis->m_pWndInPlace;
    HWND owner = pThis->m_pWndList ? pThis->m_pWndList->m_hWnd : nullptr;
    if (pThis->m_pWndSpin) {
        RECT spin = {};
        ::GetClientRect(pThis->m_pWndSpin->m_hWnd, &spin);
        ::MapWindowPoints(pThis->m_pWndSpin->m_hWnd, owner, reinterpret_cast<POINT*>(&spin), 2);
        if (::PtInRect(&spin, point)) target = pThis->m_pWndSpin;
    }
    ::MapWindowPoints(owner, target->m_hWnd, reinterpret_cast<POINT*>(&point), 1);
    ::SendMessageW(target->m_hWnd, message, 0, MAKELPARAM(point.x, point.y));
    return TRUE;
}
// Symbol: ?OnDblClk@CMFCPropertyGridProperty@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z(
    CMFCPropertyGridProperty* pThis, CPoint) {
    // Retail 0xc3b70: cycling applies to an existing editor only.
    if (!pThis->m_pWndInPlace) return FALSE;
    if (pThis->m_lstOptions.size() > 1) {
        CString text = PropertyEditorText(pThis);
        auto current = std::find(pThis->m_lstOptions.begin(), pThis->m_lstOptions.end(), text);
        if (current == pThis->m_lstOptions.end()) return FALSE;
        if (++current == pThis->m_lstOptions.end()) current = pThis->m_lstOptions.begin();
        ::SetWindowTextW(pThis->m_pWndInPlace->m_hWnd, *current);
        RetailControlCall<BOOL>(pThis, 12);
        return TRUE;
    }
    if (!(pThis->m_dwFlags & 2)) return FALSE;
    PropertyWaitCursor wait;
    CString previous = RetailControlString(pThis, 11);
    RetailControlCall<void>(pThis, 17, CPoint(-1, -1));
    if (previous != RetailControlString(pThis, 11)) RetailControlCall<void>(pThis->m_pWndList, 95, pThis);
    return TRUE;
}
// Retail mfc140u RVA 0xc3100.
// Symbol: ?OnEdit@CMFCPropertyGridProperty@@UEAAHPEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(
    CMFCPropertyGridProperty* pThis, POINT*) {
    // Retail 0xc3100: derived properties supply each control through its retail slot.
    if (!RetailControlCall<BOOL>(pThis, 41)) return FALSE;
    pThis->m_pWndInPlace = nullptr;
    CRect editRect(0, 0, 0, 0), spinRect(0, 0, 0, 0);
    RetailControlCall<void>(pThis, 33, &editRect, &spinRect);
    BOOL defaultFormat = FALSE;
    pThis->m_pWndInPlace = RetailControlCall<CWnd*>(pThis, 14, editRect, &defaultFormat);
    if (!pThis->m_pWndInPlace) return FALSE;
    if (defaultFormat) {
        CString text = RetailControlString(pThis, 11);
        auto* editor = pThis->m_pWndInPlace;
        if (!::IsWindow(editor->m_hWnd) && !editor->m_pCtrlSite) AfxThrowInvalidArgException();
        if (editor->m_pCtrlSite) RetailControlCall<void>(editor->m_pCtrlSite, 36, text.GetString());
        else ::SetWindowTextW(editor->m_hWnd, text);
    }
    if (pThis->m_dwFlags & 1) {
        CRect comboRect = pThis->m_Rect;
        comboRect.left = editRect.left - 4;
        pThis->m_pWndCombo = RetailControlCall<CComboBox*>(pThis, 35, static_cast<CWnd*>(pThis->m_pWndList), comboRect);
        if (pThis->m_pWndCombo) {
            HWND combo = pThis->m_pWndCombo->m_hWnd;
            HFONT font = HFONT(::SendMessageW(pThis->m_pWndList->m_hWnd, WM_GETFONT, 0, 0));
            ::SendMessageW(combo, WM_SETFONT, WPARAM(font), TRUE);
            RECT bounds; ::GetWindowRect(combo, &bounds);
            ::MapWindowPoints(nullptr, pThis->m_pWndList->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);
            ::SetWindowPos(combo, nullptr, bounds.left, 2 * bounds.top - bounds.bottom + pThis->m_Rect.Height() + 1, -1, -1, 0x15);
            if (pThis->m_varValue.vt == VT_BOOL) {
                pThis->m_lstOptions.push_back(pThis->m_pWndList->m_strTrue);
                pThis->m_lstOptions.push_back(pThis->m_pWndList->m_strFalse);
            }
            for (const auto& option : pThis->m_lstOptions) ::SendMessageW(combo, CB_ADDSTRING, 0, LPARAM(option.GetString()));
        }
    }
    if (pThis->m_dwFlags & 4) pThis->m_pWndSpin = RetailControlCall<CSpinButtonCtrl*>(pThis, 15, spinRect);
    HFONT font = pThis->m_bIsModified && pThis->m_pWndList->m_bMarkModifiedProperties
        ? HFONT(pThis->m_pWndList->m_fontBold.m_hObject)
        : HFONT(::SendMessageW(pThis->m_pWndList->m_hWnd, WM_GETFONT, 0, 0));
    ::SendMessageW(pThis->m_pWndInPlace->m_hWnd, WM_SETFONT, WPARAM(font), TRUE);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis->m_pWndInPlace);
    if (!pThis->m_bAllowEdit) ::HideCaret(pThis->m_pWndInPlace->m_hWnd);
    pThis->m_bInPlaceEdit = TRUE;
    return TRUE;
}
// Symbol: ?PushChar@CMFCPropertyGridProperty@@UEAAHI@Z
extern "C" int MS_ABI impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z(
    CMFCPropertyGridProperty* pThis, unsigned int nChar) {
    // Retail 0xc3f00: typed text stays in editing; option/button actions finish it.
    bool textType = false;
    switch (pThis->m_varValue.vt) {
    case VT_BSTR: case VT_R4: case VT_R8: case VT_I2: case VT_I4: case VT_UI1:
    case VT_UI2: case VT_UI4: case VT_INT: case VT_UINT: textType = true; break;
    }
    bool valueListInput = pThis->m_bIsValueList && nChar != L'+' && nChar != L'-';
    if ((textType || valueListInput) && pThis->m_bEnabled && pThis->m_bAllowEdit) {
        ::SetWindowTextW(pThis->m_pWndInPlace->m_hWnd, L"");
        ::SendMessageW(pThis->m_pWndInPlace->m_hWnd, WM_CHAR, nChar, 0);
        return TRUE;
    }
    if (!pThis->m_bAllowEdit) {
        if (nChar == VK_SPACE) RetailControlCall<BOOL>(pThis, 19, CPoint(-1, -1));
        else if (pThis->m_lstOptions.size() > 1) {
            CString current = PropertyEditorText(pThis);
            auto found = std::find(pThis->m_lstOptions.begin(), pThis->m_lstOptions.end(), current);
            if (found == pThis->m_lstOptions.end()) return FALSE;
            auto start = found;
            do {
                if (++found == pThis->m_lstOptions.end()) found = pThis->m_lstOptions.begin();
                if (found == start) break;
                if (!found->IsEmpty() && towupper(found->GetString()[0]) == towupper(wchar_t(nChar))) {
                    ::SetWindowTextW(pThis->m_pWndInPlace->m_hWnd, *found);
                    RetailControlCall<BOOL>(pThis, 12);
                    break;
                }
            } while (true);
        }
    }
    RetailControlCall<BOOL>(pThis, 16);
    HWND owner = pThis->m_pWndList ? pThis->m_pWndList->m_hWnd : nullptr;
    if (::GetCapture() == owner) ::ReleaseCapture();
    return FALSE;
}
// Retail mfc140u RVA 0xc17f0.
// Symbol: ?EnableSpinControl@CMFCPropertyGridProperty@@QEAAXHHH@Z
extern "C" void MS_ABI impl__EnableSpinControl_CMFCPropertyGridProperty__QEAAXHHH_Z(
    CMFCPropertyGridProperty* pThis, int bEnable, int nMin, int nMax) {
    switch (pThis->m_varValue.vt) {
    case VT_I2: case VT_I4: case VT_UI2: case VT_UI4: case VT_INT: case VT_UINT: break;
    default: return;
    }
    pThis->m_nMinValue = nMin;
    pThis->m_nMaxValue = nMax;
    pThis->m_dwFlags = bEnable ? (pThis->m_dwFlags | 4) : (pThis->m_dwFlags & ~4u);
}
// Retail mfc140u RVA 0xc34b0.
// Symbol: ?AdjustInPlaceEditRect@CMFCPropertyGridProperty@@UEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(
    CMFCPropertyGridProperty* pThis, CRect* rectEdit, CRect* rectSpin) {
    auto* owner = pThis->m_pWndList;
    *rectEdit = pThis->m_Rect;
    rectEdit->DeflateRect(0, 2);
    int margin = owner->m_bMarkModifiedProperties && pThis->m_bIsModified ? owner->m_nBoldEditLeftMargin : owner->m_nEditLeftMargin;
    rectEdit->left = owner->m_rectList.left + owner->m_nLeftColumnWidth - margin + 5;
    if (RetailControlCall<BOOL>(pThis, 39)) {
        RetailControlCall<void>(pThis, 32);
        rectEdit->right = pThis->m_rectButton.left;
    }
    if (pThis->m_dwFlags & 4) {
        *rectSpin = pThis->m_Rect;
        rectSpin->right = rectEdit->right;
        rectSpin->left = rectSpin->right + rectSpin->top - rectSpin->bottom;
        ++rectSpin->top;
        rectEdit->right = rectSpin->left;
    } else rectSpin->SetRectEmpty();
}
// Retail mfc140u RVA 0xc3480.
// Symbol: ?AdjustButtonRect@CMFCPropertyGridProperty@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ(CMFCPropertyGridProperty* pThis) {
    pThis->m_rectButton = pThis->m_Rect;
    pThis->m_rectButton.left = pThis->m_rectButton.top + pThis->m_rectButton.right - pThis->m_rectButton.bottom + 3;
    ++pThis->m_rectButton.top;
}
// Symbol: ?OnDrawName@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    // Retail 0xc2070.
    auto* owner = pThis->m_pWndList;
    COLORREF oldColor = COLORREF(-1);
    bool group = pThis->m_bGroup && !pThis->m_bIsValueList;
    bool selected = RetailControlCall<BOOL>(pThis, 49);
    if (selected && !(owner->m_bVSDotNetLook && group)) {
        CRect fill = rect; ++fill.top;
        oldColor = RetailControlCall<COLORREF>(pDC, 14, PropertyColor(owner->m_bFocused ? 0x4c : 0x34));
        ::FillRect(pDC->m_hDC, reinterpret_cast<RECT*>(&fill), PropertyBrush(owner->m_bFocused ? 0xc0 : (owner->m_bControlBarColors ? 0x120 : 0xb0)));
    }
    if (owner->m_bVSDotNetLook && group) {
        COLORREF color = owner->m_clrGroupText;
        if (color == COLORREF(-1)) color = RetailControlCall<COLORREF>(OpenMFCControlVisualManager(), 102, owner);
        oldColor = RetailControlCall<COLORREF>(pDC, 14, color);
    }
    if (pThis->m_pParent && pThis->m_pParent->m_bIsValueList) rect.left += rect.Height();
    rect.DeflateRect(4, 0);
    int height = RetailControlCall<int>(pDC, 28, pThis->m_strName.GetString(), pThis->m_strName.GetLength(), &rect, UINT(0x8824));
    SIZE extent = {}; ::GetTextExtentPoint32W(pDC->m_hAttribDC, pThis->m_strName, pThis->m_strName.GetLength(), &extent);
    pThis->m_bNameIsTruncated = extent.cx > rect.Width();
    if (RetailControlCall<BOOL>(pThis, 49) && owner->m_bVSDotNetLook && group) {
        CRect focus = rect;
        focus.top = (rect.top + rect.bottom) / 2 - height / 2; focus.bottom = focus.top + height;
        focus.right = std::min<LONG>(rect.right, focus.left + extent.cx); focus.InflateRect(2, 0);
        COLORREF line = PropertyColor(owner->m_bControlBarColors ? 0x64 : 0x2c);
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, reinterpret_cast<RECT*>(&focus), line, line);
    }
    if (oldColor != COLORREF(-1)) RetailControlCall<COLORREF>(pDC, 14, oldColor);
}
// Symbol: ?OnDrawValue@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    // Retail 0xc2470.
    if ((pThis->m_bGroup && !pThis->m_bIsValueList) || !RetailControlCall<BOOL>(pThis, 41)) return;
    CFont* old = nullptr;
    if (pThis->m_bIsModified && pThis->m_pWndList->m_bMarkModifiedProperties)
        old = RetailControlCall<CFont*>(pDC, 12, &pThis->m_pWndList->m_fontBold);
    CString text = RetailControlString(pThis, 11);
    rect.DeflateRect(4, 0);
    RetailControlCall<int>(pDC, 28, text.GetString(), text.GetLength(), &rect, UINT(0x8824));
    SIZE extent = {}; ::GetTextExtentPoint32W(pDC->m_hAttribDC, text, text.GetLength(), &extent);
    pThis->m_bValueIsTruncated = extent.cx > rect.Width();
    if (old) RetailControlCall<CFont*>(pDC, 12, old);
}
// Retail mfc140u RVA 0xc2a10.
// Symbol: ?OnDrawDescription@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    HGDIOBJ oldFont = ::SelectObject(pDC->GetSafeHdc(), pThis->m_pWndList->m_fontBold.m_hObject);
    int height = RetailControlCall<int>(pDC, 28, pThis->m_strName.GetString(), pThis->m_strName.GetLength(), &rect, UINT(0x820));
    ::SelectObject(pDC->GetSafeHdc(), oldFont);
    rect.top += height + 2;
    RetailControlCall<int>(pDC, 28, pThis->m_strDescr.GetString(), pThis->m_strDescr.GetLength(), &rect, UINT(0x8810));
}
// Symbol: ?OnDrawButton@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    // Retail 0xc25b0: a temporary toolbar-combo button supplies manager context.
    alignas(void*) BYTE storage[0x150];
    void* button = impl___0CMFCToolBarComboBoxButton__QEAA_XZ(storage);
    struct Cleanup { void* value; ~Cleanup() { impl___1CMFCToolBarComboBoxButton__UEAA_XZ(value); } } cleanup{button};
    ::FillRect(pDC->m_hDC, reinterpret_cast<RECT*>(&rect), PropertyBrush(pThis->m_pWndList->m_bControlBarColors ? 0x120 : 0xb0));
    if (pThis->m_dwFlags & 1) {
        RetailControlCall<void>(OpenMFCControlVisualManager(), 29, pDC, rect, BOOL(!pThis->m_bEnabled), pThis->m_bButtonIsDown, pThis->m_bButtonIsDown, button);
    } else {
        RetailControlCall<int>(pDC, 28, L"...", 3, &rect, UINT(0x25));
        RetailControlCall<void>(OpenMFCControlVisualManager(), 36, pDC, button, rect, pThis->m_bButtonIsDown ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsRegular);
        if (pThis->m_bButtonIsFocused) { rect.DeflateRect(2, 2); ::DrawFocusRect(pDC->m_hDC, reinterpret_cast<RECT*>(&rect)); }
    }
}
// Symbol: ?OnDrawExpandBox@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    // Retail 0xc27b0: centered 9px glyph with optional image scaling.
    auto* owner = pThis->m_pWndList;
    int cx = (rect.left + rect.right) / 2, cy = (rect.top + rect.bottom) / 2;
    auto* global = PropertyGlobals();
    double scale = *reinterpret_cast<int*>(global + 0x2c0) ? *reinterpret_cast<double*>(global + 0x2b8) : 1.;
    int width = scale == 1. ? 9 : int(9. * scale + .5);
    width = std::min<int>(width, rect.Width());
    rect.SetRect(cx, cy, cx + 1, cy + 1); rect.InflateRect(width / 2, width / 2);
    if (pThis->m_bIsValueList) {
        HBRUSH brush = reinterpret_cast<HBRUSH>(owner->m_brBackground.m_hObject);
        ::FillRect(pDC->m_hDC, reinterpret_cast<RECT*>(&rect), brush ? brush : PropertyBrush(0x110));
    }
    COLORREF color = PropertyColor(owner->m_bVSDotNetLook ? (owner->m_bControlBarColors ? 0x74 : 0x34) : (owner->m_bControlBarColors ? 0x64 : 0x2c));
    RetailControlCall<void>(OpenMFCControlVisualManager(), 100, pDC, rect, BOOL(pThis->m_bExpanded && !pThis->m_lstSubItems.empty()), color);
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
    // Retail 0xc1540: recursive geometry, with expand/name/value classification.
    if (pThis->m_Rect.PtInRect(point)) {
        if (pClickArea) {
            if (pThis->m_bGroup && point.x < pThis->m_Rect.left + pThis->m_Rect.Height()) *pClickArea = 0;
            else *pClickArea = RetailControlCall<BOOL>(pThis, 41) && point.x > pThis->m_pWndList->m_rectList.left + pThis->m_pWndList->m_nLeftColumnWidth ? 2 : 1;
        }
        return pThis;
    }
    for (auto* child : pThis->m_lstSubItems)
        if (auto* hit = impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(child, point, pClickArea)) return hit;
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
    // Retail 0xc1cf0: value-list groups are terminals; ordinary groups recurse.
    if (pThis->m_bGroup && !pThis->m_bIsValueList) {
        pThis->m_Rect.SetRectEmpty();
        for (auto* child : pThis->m_lstSubItems) impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(child, pList);
        return;
    }
    auto position = pList->GetHeadPosition();
    while (position.pNode) {
        auto before = position;
        auto* existing = pList->GetNext(position);
        if (RetailControlCall<int>(pThis->m_pWndList, 111, existing, pThis) > 0) { pList->InsertBefore(before, pThis); return; }
    }
    pList->AddTail(pThis);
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
    : m_varValue(varValue), m_varValueOrig(varValue), m_dwData(dwData),
      m_bModified(FALSE), m_bEnabled(TRUE), m_bVisible(TRUE), m_bExpanded(FALSE) {
    m_strName = strName;
    if (lpszDescr) m_strDescr = lpszDescr;
    m_strEditMask = lpszEditMask ? lpszEditMask : L"";
    m_strEditTempl = lpszEditTemplate ? lpszEditTemplate : L"";
    m_strValidChars = lpszValidChars ? lpszValidChars : L"";
    m_bGroup = m_bIsValueList = FALSE;
    InitializeGridPropertyMembers(this);
    auto& state = EnsurePropertyGridPropertyState(this);
    AssignPropertyGridVariant(state.m_varValueOrig, m_varValue);
    m_dwFlags = m_varValue.vt == VT_BOOL ? 1 : 0;
    if (!m_bGroup && m_varValue.vt == VT_BOOL) m_bAllowEdit = FALSE;

}
CMFCPropertyGridProperty::CMFCPropertyGridProperty(const CString& strName, DWORD_PTR dwData, int nRowHeight)
    : m_strName(strName), m_dwData(dwData),
      m_bModified(FALSE), m_bEnabled(TRUE), m_bVisible(TRUE), m_bExpanded(FALSE) {
    m_bGroup = TRUE;
    m_bIsValueList = nRowHeight;
    InitializeGridPropertyMembers(this);
    auto& state = EnsurePropertyGridPropertyState(this);
    AssignPropertyGridVariant(state.m_varValueOrig, m_varValue);
    m_dwFlags = m_varValue.vt == VT_BOOL ? 1 : 0;
    if (!m_bGroup && m_varValue.vt == VT_BOOL) m_bAllowEdit = FALSE;

}
CMFCPropertyGridProperty::~CMFCPropertyGridProperty() {
    InstallControlVft(this, g_retailVft_CMFCPropertyGridProperty);
    DeletePropertyGridChildren(this);
    impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(this);
    RemovePropertyGridPropertyReferences(this);
}
const CString& CMFCPropertyGridProperty::GetName() const { return m_strName; }
const COleVariant& CMFCPropertyGridProperty::GetValue() const { return m_varValue; }
void CMFCPropertyGridProperty::SetValue(const COleVariant& varValue) {
    // Retail 0xc18c0: preserve the declared type and restart an active edit.
    if (m_varValue.vt != VT_EMPTY && m_varValue.vt != varValue.vt) return;
    BOOL editing = m_bInPlaceEdit;
    if (editing) RetailControlCall<BOOL>(this, 16);
    if (&varValue != &m_varValue) impl__AfxCheckError__YAXJ_Z(::VariantCopy(&m_varValue, const_cast<COleVariant*>(&varValue)));
    Redraw();
    if (editing) RetailControlCall<BOOL>(m_pWndList, 98, this, static_cast<POINT*>(nullptr));
}
BOOL CMFCPropertyGridProperty::IsModified() const { return m_bModified; }
void CMFCPropertyGridProperty::SetModified(BOOL bModified) {
    m_bModified = bModified;
    CMFCPropertyGridProperty* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->m_pWndList) {
        TouchPropertyGridCtrl(state->m_pWndList, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::IsEnabled() const { return m_bEnabled; }
void CMFCPropertyGridProperty::SetEnabled(BOOL bEnable) {
    m_bEnabled = bEnable;
    CMFCPropertyGridProperty* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->m_pWndList) {
        TouchPropertyGridCtrl(state->m_pWndList, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::IsVisible() const { return m_bVisible; }
void CMFCPropertyGridProperty::Show(BOOL bShow) {
    Show(bShow, TRUE);
}
void CMFCPropertyGridProperty::Show(BOOL bShow, BOOL bAdjustLayout) {
    // Retail 0xc4680.
    if (m_bIsVisible == bShow) return;
    m_bIsVisible = bShow;
    for (auto* child : m_lstSubItems) child->Show(bShow, FALSE);
    if (bAdjustLayout && m_pWndList && m_pWndList->m_hWnd) RetailControlCall<void>(m_pWndList, 94);
}
int CMFCPropertyGridProperty::AddSubItem(CMFCPropertyGridProperty* pProp) {
    if (!m_bGroup || !pProp) return FALSE;
    if (pProp->m_pWndList) {
        for (auto* root : pProp->m_pWndList->m_lstProps) {
            if (root == pProp || impl__IsSubItem_CMFCPropertyGridProperty__IEBAHPEAV1__Z(root, pProp)) return FALSE;
        }
    }
    pProp->m_pParent = this;
    m_lstSubItems.push_back(pProp);
    pProp->m_pWndList = m_pWndList;
    return TRUE;
}
int CMFCPropertyGridProperty::GetSubItemsCount() const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    return state ? static_cast<int>(state->m_lstSubItems.size()) : 0;
}
CMFCPropertyGridProperty* CMFCPropertyGridProperty::GetSubItem(int nIndex) const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->m_lstSubItems.size())) return nullptr;
    return state->m_lstSubItems[static_cast<size_t>(nIndex)];
}
void CMFCPropertyGridProperty::RemoveAllSubItems() {
    auto& state = EnsurePropertyGridPropertyState(this);
    CMFCPropertyGridCtrl* owner = state.m_pWndList;
    if (owner) {
        CMFCPropertyGridCtrl* ctrlState = FindMutablePropertyGridCtrlState(owner);
        if (ctrlState) {
            for (CMFCPropertyGridProperty* child : state.m_lstSubItems) {
                if (ctrlState->m_pSel == child || IsPropertyGridAncestorOf(child, ctrlState->m_pSel)) {
                    ctrlState->m_pSel = nullptr;
                    break;
                }
            }
        }
    }

    std::vector<CMFCPropertyGridProperty*> children = state.m_lstSubItems;
    state.m_lstSubItems.clear();
    for (CMFCPropertyGridProperty* child : children) {
        CMFCPropertyGridProperty* childState = FindMutablePropertyGridPropertyState(child);
        if (childState && childState->m_pParent == this) {
            childState->m_pParent = nullptr;
            SetPropertyGridOwnerRecursive(child, nullptr);
        }
        delete child;
    }
    TouchPropertyGridCtrl(owner, TRUE);
}
void CMFCPropertyGridProperty::Expand(BOOL bExpand) {
    // Retail 0xc1600: leaves cannot change expanded state.
    if (m_bExpanded == bExpand || m_lstSubItems.empty()) return;
    m_bExpanded = bExpand;
    if (m_pWndList && m_pWndList->m_hWnd) {
        RetailControlCall<void>(m_pWndList, 94);
        CRect affected = m_pWndList->m_rectList; affected.top = m_Rect.top;
        ::RedrawWindow(m_pWndList->m_hWnd, reinterpret_cast<RECT*>(&affected), nullptr, 0x105);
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
    CString option(lpszOption);
    if (bInsertUnique) {
        auto it = std::find(state.m_lstOptions.begin(), state.m_lstOptions.end(), option);
        if (it != state.m_lstOptions.end()) {
            return FALSE;
        }
    }
    state.m_lstOptions.push_back(option);
    state.m_dwFlags = 1;
    return TRUE;
}
const wchar_t* CMFCPropertyGridProperty::GetOption(int nIndex) const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->m_lstOptions.size())) return nullptr;
    return state->m_lstOptions[static_cast<size_t>(nIndex)].GetString();
}
int CMFCPropertyGridProperty::GetOptionCount() const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    return state ? static_cast<int>(state->m_lstOptions.size()) : 0;
}
void CMFCPropertyGridProperty::RemoveAllOptions() {
    auto& state = EnsurePropertyGridPropertyState(this);
    state.m_lstOptions.clear();
    state.m_dwFlags = 0;
}
void CMFCPropertyGridProperty::Enable(BOOL bEnable) {
    SetEnabled(bEnable);
}
int CMFCPropertyGridProperty::GetExpandedSubItems(BOOL bIncludeHidden) const {
    return CountExpandedPropertyGridSubItems(this, bIncludeHidden);
}
int CMFCPropertyGridProperty::GetHierarchyLevel() const {
    int level = 0;
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    while (state && state->m_pParent) {
        ++level;
        state = FindPropertyGridPropertyState(state->m_pParent);
    }
    return level;
}
BOOL CMFCPropertyGridProperty::IsParentExpanded() const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    while (state && state->m_pParent) {
        if (!state->m_pParent->IsExpanded()) return FALSE;
        state = FindPropertyGridPropertyState(state->m_pParent);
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
    // Retail 0xc1e50: fixed VARIANT formats, not VariantChangeType's formatting.
    CString result;
    if (m_bIsValueList) {
        bool first = true;
        for (auto* child : m_lstSubItems) {
            if (!first) { wchar_t separator[] = {m_pWndList->m_cListDelimeter, L' ', 0}; result += separator; }
            result += RetailControlString(child, 11); first = false;
        }
        return result;
    }
    wchar_t text[128] = {};
    switch (m_varValue.vt) {
    case VT_BSTR: return CString(m_varValue.bstrVal);
    case VT_I2: swprintf_s(text, L"%d", int(m_varValue.iVal)); break;
    case VT_I4: case VT_INT: swprintf_s(text, L"%ld", m_varValue.lVal); break;
    case VT_UI2: swprintf_s(text, L"%u", unsigned(m_varValue.uiVal)); break;
    case VT_UI4: case VT_UINT: swprintf_s(text, L"%u", m_varValue.ulVal); break;
    case VT_R4: swprintf_s(text, L"%f", double(m_varValue.fltVal)); break;
    case VT_R8: swprintf_s(text, L"%lf", m_varValue.dblVal); break;
    case VT_UI1: if (m_varValue.bVal) { text[0] = wchar_t(m_varValue.bVal); text[1] = 0; } break;
    case VT_BOOL: return m_pWndList ? (m_varValue.boolVal == VARIANT_TRUE ? m_pWndList->m_strTrue : m_pWndList->m_strFalse) : CString(m_varValue.boolVal == VARIANT_TRUE ? L"True" : L"False");
    default: return CString(L"*** error ***");
    }
    return CString(text);
}
CString CMFCPropertyGridProperty::GetNameTooltip() {
    return CString();
}
CString CMFCPropertyGridProperty::GetValueTooltip() {
    return CString();
}
BOOL CMFCPropertyGridProperty::IsValueChanged() const {
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(this);
    if (!state) return m_bModified;
    return !PropertyGridValuesEqual(m_varValue, state->m_varValueOrig);
}
// Retail 0xc16e0: SetValue and every child reset dispatch through retail slots.
void CMFCPropertyGridProperty::ResetOriginalValue() {
    m_bIsModified = FALSE;
    RetailControlCall<void>(this, 47, &m_varValueOrig);
    for (auto* child : m_lstSubItems) RetailControlCall<void>(child, 5);
}
void CMFCPropertyGridProperty::SetOriginalValue(const COleVariant& varValue) {
    // Retail 0xc1950: no modification-state or repaint side effects.
    if ((m_varValueOrig.vt == VT_EMPTY || m_varValueOrig.vt == varValue.vt) && &m_varValueOrig != &varValue)
        impl__AfxCheckError__YAXJ_Z(::VariantCopy(&m_varValueOrig, const_cast<COleVariant*>(&varValue)));
}
void CMFCPropertyGridProperty::SetName(const wchar_t* lpszName, BOOL bRedraw) {
    m_strName = lpszName ? lpszName : L"";
    CMFCPropertyGridProperty* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->m_pWndList && bRedraw) {
        TouchPropertyGridCtrl(state->m_pWndList, TRUE);
    }
}
void CMFCPropertyGridProperty::Redraw() {
    CMFCPropertyGridProperty* state = FindMutablePropertyGridPropertyState(this);
    if (state && state->m_pWndList) {
        TouchPropertyGridCtrl(state->m_pWndList, FALSE);
    }
}
BOOL CMFCPropertyGridProperty::RemoveSubItem(CMFCPropertyGridProperty*& pProp, BOOL bDelete) {
    // Retail 0xc1240: search descendants and preserve a detached caller pointer.
    for (auto it = m_lstSubItems.begin(); it != m_lstSubItems.end(); ++it) {
        if (*it != pProp) { if ((*it)->RemoveSubItem(pProp, bDelete)) return TRUE; continue; }
        m_lstSubItems.erase(it);
        if (m_pWndList && m_pWndList->m_pSel == pProp) m_pWndList->m_pSel = nullptr;
        if (bDelete) { if (pProp) RetailControlCall<void*>(pProp, 1, 1u); pProp = nullptr; }
        return TRUE;
    }
    return FALSE;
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
    // Retail 0xc43e0.
    BOOL modified = RetailControlCall<BOOL>(this, 43);
    if (m_bIsModified == modified && !m_bIsValueList) return;
    m_bIsModified = modified;
    if (m_pParent && m_pParent->m_bIsValueList) {
        m_pParent->m_bIsModified = modified;
        if (!modified) for (auto* sibling : m_pParent->m_lstSubItems) if (sibling->m_bIsModified) { m_pParent->m_bIsModified = TRUE; break; }
    }
    if (m_bIsValueList) for (auto* child : m_lstSubItems) if (child->m_bIsModified) { m_bIsModified = TRUE; break; }
    for (auto* child : m_lstSubItems) child->SetModifiedFlag();
    if (!m_pWndList || !m_pWndList->m_bMarkModifiedProperties) return;
    CRect old = m_Rect; RetailControlCall<void>(this, 29, &old);
    if (m_pWndInPlace && m_pWndInPlace->m_hWnd) {
        HFONT font = m_bIsModified ? HFONT(m_pWndList->m_fontBold.m_hObject) : HFONT(::SendMessageW(m_pWndList->m_hWnd, WM_GETFONT, 0, 0));
        ::SendMessageW(m_pWndInPlace->m_hWnd, WM_SETFONT, WPARAM(font), TRUE);
        RECT edit = {}; ::GetWindowRect(m_pWndInPlace->m_hWnd, &edit);
        ::MapWindowPoints(nullptr, m_pWndList->m_hWnd, reinterpret_cast<POINT*>(&edit), 2);
        int delta = m_bIsModified ? m_pWndList->m_nEditLeftMargin - m_pWndList->m_nBoldEditLeftMargin
            : m_pWndList->m_nBoldEditLeftMargin - m_pWndList->m_nEditLeftMargin;
        if (RetailControlCall<BOOL>(this, 39)) { RetailControlCall<void>(this, 32); edit.right = m_rectButton.left; }
        ::SetWindowPos(m_pWndInPlace->m_hWnd, nullptr, edit.left + delta, edit.top, edit.right - edit.left - delta, edit.bottom - edit.top, 0x14);
    }
    Redraw();
}
BOOL CMFCPropertyGridProperty::OnUpdateValue() {
    HWND edit = m_pWndInPlace->m_hWnd;
    int count = ::GetWindowTextLengthW(edit);
    std::wstring text(count + 1, L'\0'); ::GetWindowTextW(edit, &text[0], count + 1);
    CString value(text.c_str());
    CString previous = RetailControlString(this, 11);
    BOOL result = TRUE;
    if (m_bIsValueList) {
        std::wstring remaining(value.GetString());
        for (auto* child : m_lstSubItems) {
            if (remaining.empty()) break;
            size_t end = remaining.find(m_pWndList->m_cListDelimeter);
            CString part(remaining.substr(0, end).c_str()); part.Trim();
            remaining = end == std::wstring::npos ? L"" : remaining.substr(end + 1);
            RetailControlCall<BOOL>(child, 42, &part);
        }
    } else result = RetailControlCall<BOOL>(this, 42, &value);
    if (result && previous != value) RetailControlCall<void>(m_pWndList, 95, this);
    return result;
}
BOOL CMFCPropertyGridProperty::OnEndEdit() {
    m_bButtonIsFocused = m_bInPlaceEdit = FALSE;
    RetailControlCall<void>(this, 36);
    return TRUE;
}
void CMFCPropertyGridProperty::OnSelectCombo() {
    int index = int(::SendMessageW(m_pWndCombo->m_hWnd, CB_GETCURSEL, 0, 0));
    if (index < 0) return;
    int count = int(::SendMessageW(m_pWndCombo->m_hWnd, CB_GETLBTEXTLEN, index, 0));
    std::wstring text(count < 0 ? 1 : count + 1, L'\0');
    ::SendMessageW(m_pWndCombo->m_hWnd, CB_GETLBTEXT, index, LPARAM(&text[0]));
    ::SetWindowTextW(m_pWndInPlace->m_hWnd, text.c_str());
    RetailControlCall<BOOL>(this, 12);
}
void CMFCPropertyGridProperty::OnCloseCombo() {
    SetModified(RetailControlCall<int>(this, 43));
}
BOOL CMFCPropertyGridProperty::OnRotateListValue(BOOL bForward) {
    CMFCPropertyGridProperty* state = FindMutablePropertyGridPropertyState(this);
    if (!state || state->m_lstOptions.empty()) return FALSE;

    const CMFCPropertyGridCtrl* ctrlState = state->m_pWndList ? FindPropertyGridCtrlState(state->m_pWndList) : nullptr;
    const std::wstring current = PropertyGridVariantToString(m_varValue, ctrlState);
    auto it = std::find(state->m_lstOptions.begin(), state->m_lstOptions.end(), CString(current.c_str()));
    int index = it == state->m_lstOptions.end()
        ? 0
        : static_cast<int>(it - state->m_lstOptions.begin());
    if (bForward) {
        index = (index + 1) % static_cast<int>(state->m_lstOptions.size());
    } else {
        index = (index + static_cast<int>(state->m_lstOptions.size()) - 1) % static_cast<int>(state->m_lstOptions.size());
    }
    COleVariant value(state->m_lstOptions[static_cast<size_t>(index)].GetString());
    SetValue(value);
    return TRUE;
}

// === Moved from ManualThunks.cpp ===
//
// Retail layout this block refers to (read from the disassembly cited in each
// function; the OpenMFC CMFCPropertyGridProperty in include/openmfc/afxmfc.h
// does NOT have these members -- it keeps tree/owner data in the
// CMFCPropertyGridProperty side table from detail/MfccoreSupport.h):
//   +0x08 m_varValue (COleVariant, vt at +0x08, payload at +0x10)
//   +0x40 m_dwFlags        +0x44 m_Rect          +0x54 m_rectButton
//   +0x70 m_bGroup         +0x100 m_pWndInPlace  +0x108 m_pWndCombo
//   +0x110 m_pWndSpin      +0x118 m_pWndList     +0x120 m_pParent
//   +0x128 m_lstSubItems (CList; its head pointer at +0x130)

// Retail mfc140u RVA 0xc11b0.
// Symbol: ?AddSubItem@CMFCPropertyGridProperty@@QEAAHPEAV1@@Z
extern "C" int MS_ABI impl__AddSubItem_CMFCPropertyGridProperty__QEAAHPEAV1__Z(
    CMFCPropertyGridProperty* pThis, CMFCPropertyGridProperty* pProp) {
    return pThis->AddSubItem(pProp);
}

// Retail mfc140u RVA 0xc3810.
// Symbol: ?CreateCombo@CMFCPropertyGridProperty@@MEAAPEAVCComboBox@@PEAVCWnd@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CWnd* pWndParent, RECT* pRect) {
    (void)pThis;
    pRect->bottom = pRect->top + 400;
    void* pStorage = impl___2_YAPEAX_K_Z(kPgWndObjectSize);
    if (pStorage == nullptr) return nullptr;   // retail: operator new failure leaves NULL (then faults on its vptr)
    std::memset(pStorage, 0, kPgWndObjectSize);
    CComboBox* pWndCombo = static_cast<CComboBox*>(impl___0CWnd__QEAA_XZ(pStorage));
    InstallControlVft(pWndCombo, g_retailVft_CComboBox);
    if (!RetailControlCall<BOOL>(pWndCombo, 91, DWORD(0x40200403), pRect, pWndParent, UINT(3))) {
        RetailControlCall<void*>(pWndCombo, 1, 1u);
        return nullptr;
    }
    return pWndCombo;
}

// Retail mfc140u RVA 0xc3590.
// Symbol: ?CreateInPlaceEdit@CMFCPropertyGridProperty@@UEAAPEAVCWnd@@VCRect@@AEAH@Z
extern "C" void* MS_ABI impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectEdit, int* pbDefaultFormat) {
    switch (pThis->m_varValue.vt) {
    case VT_BSTR: case VT_R4: case VT_R8: case VT_UI1: case VT_I2: case VT_INT:
    case VT_UINT: case VT_I4: case VT_UI2: case VT_UI4: case VT_BOOL: break;
    default: if (!pThis->m_bIsValueList) return nullptr;
    }
    CEdit* edit;
    if (!pThis->m_strEditMask.IsEmpty() || !pThis->m_strEditTempl.IsEmpty() || !pThis->m_strValidChars.IsEmpty()) {
        edit = static_cast<CEdit*>(impl___0CMFCMaskedEdit__QEAA_XZ(impl___2_YAPEAX_K_Z(0x128)));
        *reinterpret_cast<void**>(reinterpret_cast<BYTE*>(edit) + 0x110) = nullptr;
        if (!pThis->m_strEditMask.IsEmpty() && !pThis->m_strEditTempl.IsEmpty())
            impl__EnableMask_CMFCMaskedEdit__QEAAXPEB_W0_W0_Z(edit, pThis->m_strEditMask, pThis->m_strEditTempl, L' ', nullptr);
        if (!pThis->m_strValidChars.IsEmpty()) impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(edit, pThis->m_strValidChars);
    } else {
        edit = static_cast<CEdit*>(impl___0CWnd__QEAA_XZ(impl___2_YAPEAX_K_Z(0xe8)));
        InstallControlVft(edit, g_retailVft_CEdit);
    }
    DWORD style = pThis->m_bEnabled && pThis->m_bAllowEdit ? 0x50000080 : 0x50000880;
    impl__Create_CEdit__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(edit, style, pRectEdit, pThis->m_pWndList, 3);
    *pbDefaultFormat = TRUE;
    return edit;
}

// Retail mfc140u RVA 0xc3700.
// Symbol: ?CreateSpinControl@CMFCPropertyGridProperty@@UEAAPEAVCSpinButtonCtrl@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectSpin) {
    void* pStorage = impl___2_YAPEAX_K_Z(kPgSpinObjectSize);
    if (pStorage == nullptr) return nullptr;
    std::memset(pStorage, 0, kPgSpinObjectSize);
    CSpinButtonCtrl* pWndSpin = static_cast<CSpinButtonCtrl*>(impl___0CMFCSpinButtonCtrl__QEAA_XZ(pStorage));
    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(pThis);
    CWnd* pWndList = state ? reinterpret_cast<CWnd*>(state->m_pWndList) : nullptr;
    if (!RetailControlCall<BOOL>(pWndSpin, 91, DWORD(0x500000a2), pRectSpin, pWndList, UINT(3))) {
        return nullptr;
    }
    const HWND hSpin = reinterpret_cast<CWnd*>(pWndSpin)->m_hWnd;
    ::SendMessageW(hSpin, UDM_SETBUDDY, WPARAM(pThis->m_pWndInPlace ? pThis->m_pWndInPlace->m_hWnd : nullptr), 0);
    const int nMin = state ? state->m_nMinValue : 0;
    const int nMax = state ? state->m_nMaxValue : 0;
    if (nMin != 0 || nMax != 0) {
        ::SendMessageW(hSpin, UDM_SETRANGE32, static_cast<WPARAM>(static_cast<INT_PTR>(nMin)),
                       static_cast<LPARAM>(nMax));
    }
    return pWndSpin;
}

// Retail mfc140u RVA 0xc42a0.
// Symbol: ?OnCtlColor@CMFCPropertyGridProperty@@MEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, unsigned int nCtlColor) {
    auto* owner = pThis->m_pWndList;
    if (owner->m_clrText != COLORREF(-1)) RetailControlCall<COLORREF>(pDC, 14, owner->m_clrText);
    if (owner->m_brBackground.m_hObject) {
        if (owner->m_clrBackground != COLORREF(-1)) RetailControlCall<COLORREF>(pDC, 13, owner->m_clrBackground);
        return reinterpret_cast<HBRUSH>(owner->m_brBackground.m_hObject);
    }
    switch (pThis->m_varValue.vt) {
    case VT_BSTR: case VT_BOOL: case VT_R4: case VT_R8: case VT_UI1:
    case VT_I2: case VT_I4: case VT_UI2: case VT_UI4: case VT_INT: case VT_UINT: break;
    default: return nullptr;
    }
    if (pThis->m_bEnabled && pThis->m_bAllowEdit) return nullptr;
    RetailControlCall<COLORREF>(pDC, 13, ::GetSysColor(COLOR_WINDOW));
    return ::GetSysColorBrush(COLOR_WINDOW);
}

// Retail mfc140u RVA 0xc10a0.
// Symbol: ?OnDestroyWindow@CMFCPropertyGridProperty@@MEAAXXZ
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(
    CMFCPropertyGridProperty* pThis) {
    // Retail 0xc10a0: DestroyWindow overrides can clear the owning member.
    auto release = [](CWnd*& window) {
        if (!window) return;
        RetailControlCall<BOOL>(window, 26);
        if (window) RetailControlCall<void*>(window, 1, 1u);
        window = nullptr;
    };
    CWnd* combo = pThis->m_pWndCombo;
    if (combo) {
        RetailControlCall<BOOL>(combo, 26);
        if (pThis->m_pWndCombo) RetailControlCall<void*>(pThis->m_pWndCombo, 1, 1u);
        pThis->m_pWndCombo = nullptr;
    }
    release(pThis->m_pWndInPlace);
    CWnd* spin = pThis->m_pWndSpin;
    if (spin) {
        RetailControlCall<BOOL>(spin, 26);
        if (pThis->m_pWndSpin) RetailControlCall<void*>(pThis->m_pWndSpin, 1, 1u);
        pThis->m_pWndSpin = nullptr;
    }
    if (pThis->m_varValue.vt == VT_BOOL) pThis->m_lstOptions.clear();
}

// Retail mfc140u RVA 0xc1a80.
// Symbol: ?Reposition@CMFCPropertyGridProperty@@IEAAXAEAH@Z
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(
    CMFCPropertyGridProperty* pThis, int* pY) {
    auto* owner = pThis->m_pWndList;
    CRect old = pThis->m_Rect;
    BOOL shown = pThis->m_bIsVisible && (pThis->IsParentExpanded() || owner->m_bAlphabeticMode);
    if (owner->m_bAlphabeticMode && pThis->m_pParent && pThis->m_pParent->m_bIsValueList && !pThis->IsParentExpanded()) shown = FALSE;
    if (shown) {
        int indent = owner->m_bAlphabeticMode ? (pThis->m_bIsValueList ? 0 : owner->m_nRowHeight) : pThis->GetHierarchyLevel() * owner->m_nRowHeight;
        pThis->m_Rect.SetRect(owner->m_rectList.left + indent, *pY, owner->m_rectList.right, *pY + owner->m_nRowHeight);
        if (!pThis->m_rectButton.IsRectEmpty()) {
            pThis->m_rectButton.top = pThis->m_Rect.top + 1;
            pThis->m_rectButton.bottom = pThis->m_Rect.bottom;
        }
        *pY += owner->m_nRowHeight;
        if (::IsWindow(owner->m_ToolTip.m_hWnd)) {
            RECT name = NativeRect(pThis->m_Rect);
            name.right = owner->m_rectList.left + owner->m_nLeftColumnWidth;
            auto addTool = [&](const RECT& rect) {
                TOOLINFOW tool = {sizeof(tool)};
                tool.hwnd = owner->m_hWnd;
                tool.uId = ++owner->m_nTooltipsCount;
                tool.rect = rect;
                tool.lpszText = LPSTR_TEXTCALLBACKW;
                ::SendMessageW(owner->m_ToolTip.m_hWnd, TTM_ADDTOOLW, 0, LPARAM(&tool));
            };
            addTool(name);
            if (!pThis->m_bGroup) { RECT value = NativeRect(pThis->m_Rect); value.left = name.right + 1; addTool(value); }
        }
    } else {
        pThis->m_Rect.SetRectEmpty(); pThis->m_rectButton.SetRectEmpty();
    }
    for (auto* child : pThis->m_lstSubItems) impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(child, pY);
    RetailControlCall<void>(pThis, 29, old);
}

// Retail mfc140u RVA 0xc0e60.
// Symbol: ?SetFlags@CMFCPropertyGridProperty@@IEAAXXZ
extern "C" void MS_ABI impl__SetFlags_CMFCPropertyGridProperty__IEAAXXZ(
    CMFCPropertyGridProperty* pThis) {
    pThis->m_dwFlags = pThis->m_varValue.vt == VT_BOOL ? 1 : 0;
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
// Deviations: (1) m_strTrue comes from the owning grid's CMFCPropertyGridCtrl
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
        const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(pThis);
        const CMFCPropertyGridCtrl* ctrlState =
            (state && state->m_pWndList) ? FindPropertyGridCtrlState(state->m_pWndList) : nullptr;
        const wchar_t* strTrue = ctrlState ? ctrlState->m_strTrue.GetString() : L"True";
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
