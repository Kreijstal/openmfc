// CMFCRibbonEdit — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include <utility>
#include "detail/CbarcoreSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include <commctrl.h>
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
CRichEditCtrl* OpenMfcCreateRibbonEditControl(CMFCRibbonEdit*, CWnd*, DWORD);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(
    const CMFCRibbonBaseElement*);

namespace {
// Combo boxes are edits too, but they manage their own window.
CMFCRibbonEdit* Edit(void* element) {
    auto* edit = static_cast<CMFCRibbonEdit*>(element);
    return edit && !rs::IsKindOf(edit, "CMFCRibbonComboBox") ? edit : nullptr;
}
HWND Window(const CMFCRibbonEdit* edit) { return edit->m_editWindow ? edit->m_editWindow->GetSafeHwnd() : nullptr; }
void Destroy(CMFCRibbonEdit* edit) {
    delete std::exchange(edit->m_spinWindow, nullptr);
    delete std::exchange(edit->m_editWindow, nullptr);
}
} // namespace

CMFCRibbonEdit* OpenMfcMakeRibbonEdit(void* storage, UINT id, int width, LPCWSTR label, int image) {
    return storage ? new (storage) CMFCRibbonEdit(id, width, label, image)
                   : new (std::nothrow) CMFCRibbonEdit(id, width, label, image);
}

void OpenMfcRibbonEditChanged(CMFCRibbonEdit* owner, const CString& value) {
    if (auto* edit = Edit(owner)) edit->m_editText = value;
    else if (rs::IsKindOf(owner, "CMFCRibbonComboBox"))
        static_cast<CMFCRibbonComboBox*>(owner)->m_editText = value;
}

void OpenMfcRibbonEditNotify(CMFCRibbonEdit* owner, bool accept) {
    if (auto* edit = Edit(owner)) {
        const bool send = accept && edit->m_bNotifyCommand;
        edit->m_bNotifyCommand = TRUE;
        if (!send) return;
    } else if (!accept) return;
    auto* bar = owner ? owner->GetTopLevelRibbonBar() : nullptr;
    if (bar && bar->GetSafeHwnd() && owner->GetID())
        ::SendMessageW(::GetParent(bar->GetSafeHwnd()), WM_COMMAND, MAKEWPARAM(owner->GetID(), 0), 0);
}

extern "C" void MS_ABI impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(void*);


// Symbol: ?GetCompactSize@CMFCRibbonEdit@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonEdit* pThis, CSize* pRet, CDC* pDC)
{
    auto* edit = Edit(pThis);
    const auto text = MeasureRibbonText(pThis, pDC);
    if (pRet) *pRet = CSize((edit && edit->m_editWidth > 0 ? edit->m_editWidth : 80) + text.cx, std::max(22, text.cy + 6));
    return pRet;
}
// Symbol: ?GetIntermediateSize@CMFCRibbonEdit@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonEdit* pThis, CSize* pRet, CDC* pDC)
{
    auto* edit = Edit(pThis);
    const auto text = MeasureRibbonText(pThis, pDC);
    if (pRet) *pRet = CSize((edit && edit->m_editWidth > 0 ? edit->m_editWidth : 120) + text.cx, std::max(22, text.cy + 6));
    return pRet;
}
// Symbol: ?OnDraw@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z(CMFCRibbonEdit* pThis, CDC* pDC)
{
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    auto* edit = Edit(pThis);
    RECT bounds = rs::Rect(pThis);
    if (!edit || ::IsRectEmpty(&bounds)) return;
    HDC dc = pDC->GetSafeHdc();
    const auto label = pThis->GetText();
    RECT box = bounds;
    box.left = (std::max)(box.left, box.right - (edit->m_editWidth > 0 ? edit->m_editWidth : 120));
    bounds.right = box.left;
    ::DrawTextW(dc, label.GetString(), label.GetLength(), &bounds, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::FrameRect(dc, &box, ::GetSysColorBrush(edit->m_bIsEditFocused ? COLOR_HIGHLIGHT : COLOR_BTNSHADOW));
    if (!Window(edit)) {
        ::InflateRect(&box, -2, -2);
        ::DrawTextW(dc, edit->m_editText.GetString(), edit->m_editText.GetLength(), &box, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    }
}
// Symbol: ?OnEnable@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCRibbonEdit__UEAAXH_Z(CMFCRibbonEdit* pThis, int bEnable)
{
    if (!pThis) return;
    rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsDisabled = !bEnable;
    if (auto* edit = Edit(pThis)) {
        if (Window(edit)) ::EnableWindow(Window(edit), bEnable);
        if (edit->m_spinWindow) ::EnableWindow(edit->m_spinWindow->GetSafeHwnd(), bEnable);
    }
}
CMFCRibbonEdit::CMFCRibbonEdit() : CMFCRibbonEdit(0, 0, nullptr, -1) {}
CMFCRibbonEdit::CMFCRibbonEdit(UINT id, int width, const wchar_t* text, int image)
    : CMFCRibbonButton(id, text, image, -1), m_editWidth(width), m_nWidthFloaty(width) {
    m_szMargin = CSize(2, 3);
    m_bForceDrawBorder = TRUE;
}
CMFCRibbonEdit::~CMFCRibbonEdit() { Destroy(this); }
// Symbol: ?CommonInit@CMFCRibbonEdit@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonEdit__IEAAXXZ(void* pThis)
{
    if (auto* edit = Edit(pThis)) {
        edit->m_bHasSpinButtons = edit->m_bIsEditFocused = FALSE;
        edit->m_bNotifyCommand = TRUE;
        edit->m_nMin = edit->m_nMax = INT_MAX;
        edit->m_nAlign = ES_LEFT;
    }
}

// Symbol: ?CopyFrom@CMFCRibbonEdit@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonEdit__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource)
{
    auto* edit = Edit(pThis);
    auto* source = Edit(const_cast<CMFCRibbonBaseElement*>(pSource));
    if (!edit || !source || edit == source) return;
    Destroy(edit);
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(edit, *source);
    edit->m_editWidth = source->m_editWidth;
    edit->m_nWidthFloaty = source->m_nWidthFloaty;
    edit->m_nMin = source->m_nMin;
    edit->m_nMax = source->m_nMax;
    edit->m_nAlign = source->m_nAlign;
    edit->m_bHasSpinButtons = source->m_bHasSpinButtons;
    edit->m_editText = source->m_editText;
}

// Symbol: ?CreateEdit@CMFCRibbonEdit@@UEAAPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@K@Z
extern "C" void* MS_ABI impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z(
    void* pThis, CWnd* pWndParent, unsigned long dwEditStyle)
{
    auto* edit = Edit(pThis);
    if (!edit || !pWndParent || !pWndParent->GetSafeHwnd()) return nullptr;
    if (Window(edit)) return edit->m_editWindow;
    Destroy(edit);
    edit->m_editWindow = OpenMfcCreateRibbonEditControl(edit, pWndParent, dwEditStyle | edit->m_nAlign);
    if (Window(edit)) ::SetWindowTextW(Window(edit), edit->m_editText);
    return edit->m_editWindow;
}

CWnd* OpenMfcCreateRibbonSpinButton(CMFCRibbonEdit*, CWnd*, CWnd*, int, int);

// Symbol: ?CreateSpinButton@CMFCRibbonEdit@@IEAAHPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@@Z
extern "C" int MS_ABI impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
    void* pThis, void* pWndEdit, CWnd* pWndParent) {
    auto* edit = Edit(pThis);
    if (!edit || !edit->m_bHasSpinButtons) return FALSE;
    if (edit->m_spinWindow && edit->m_spinWindow->GetSafeHwnd()) return TRUE;
    delete edit->m_spinWindow;
    edit->m_spinWindow = OpenMfcCreateRibbonSpinButton(
        edit, static_cast<CWnd*>(pWndEdit), pWndParent, edit->m_nMin, edit->m_nMax);
    return edit->m_spinWindow != nullptr;
}

// Symbol: ?DestroyCtrl@CMFCRibbonEdit@@UEAAXXZ
extern "C" void MS_ABI impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(void* pThis)
{
    if (auto* edit = Edit(pThis)) Destroy(edit);
}

// Symbol: ?EnableSpinButtons@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableSpinButtons_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nMin, int nMax)
{
    if (auto* edit = Edit(pThis)) {
        edit->m_bHasSpinButtons = TRUE;
        edit->m_nMin = nMin;
        edit->m_nMax = nMax;
        if (edit->m_spinWindow) ::SendMessageW(edit->m_spinWindow->GetSafeHwnd(), UDM_SETRANGE32, nMin, nMax);
    }
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(pThis);
}

// Symbol: ?OnDrawLabelAndImage@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawLabelAndImage_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z)(static_cast<CMFCRibbonEdit*>(pThis), pDC);
}

// Symbol: ?OnDrawOnList@CMFCRibbonEdit@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonEdit__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, const CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bIsHighlighted)
{
    if (!pDC || !pDC->GetSafeHdc() || !rect || !strText) return;
    RECT bounds{rect->left + nTextOffset, rect->top, rect->right, rect->bottom};
    HDC dc = pDC->GetSafeHdc();
    const bool hot = bIsSelected || bIsHighlighted;
    const auto previous = ::SetTextColor(dc, ::GetSysColor(hot ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
    const auto mode = ::SetBkMode(dc, TRANSPARENT);
    ::DrawTextW(dc, strText->GetString(), strText->GetLength(), &bounds, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::SetBkMode(dc, mode);
    ::SetTextColor(dc, previous);
}

// Symbol: ?OnHighlight@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bHighlight)
{
    if (!pThis) return;
    rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsHighlighted = bHighlight;
    if (auto* edit = Edit(pThis); edit && Window(edit)) ::InvalidateRect(Window(edit), nullptr, TRUE);
}

// Symbol: ?OnKey@CMFCRibbonEdit@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(void* pThis, int bIsMenuKey)
{
    auto* edit = Edit(pThis);
    if (!edit || !Window(edit) || rs::State(edit).bIsDisabled) return FALSE;
    ::SetFocus(Window(edit));
    ::SendMessageW(Window(edit), EM_SETSEL, 0, -1);
    return TRUE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point)
{
    if (!pThis || rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsDisabled) return;
    rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsPressed = TRUE;
    if (auto* edit = Edit(pThis); edit && Window(edit)) ::SetFocus(Window(edit));
}

// Symbol: ?OnLButtonUp@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point)
{
    if (pThis) rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsPressed = FALSE;
}

// Symbol: ?OnRTLChanged@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bIsRTL)
{
    if (auto* edit = Edit(pThis); edit && Window(edit)) {
        auto style = ::GetWindowLongPtrW(Window(edit), GWL_EXSTYLE);
        ::SetWindowLongPtrW(Window(edit), GWL_EXSTYLE, bIsRTL ? style | WS_EX_RTLREADING : style & ~WS_EX_RTLREADING);
        impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(edit);
    }
}

// Symbol: ?OnSetFocus@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bSet)
{
    if (!pThis) return;
    rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsFocused = bSet;
    if (auto* edit = Edit(pThis)) {
        edit->m_bIsEditFocused = bSet;
        if (bSet) edit->m_bNotifyCommand = TRUE;
    }
}

// Symbol: ?OnShow@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bShow)
{
    if (!pThis) return;
    rs::State(static_cast<CMFCRibbonEdit*>(pThis)).bIsVisible = bShow;
    if (auto* edit = Edit(pThis)) {
        const int show = bShow ? SW_SHOWNOACTIVATE : SW_HIDE;
        if (Window(edit)) ::ShowWindow(Window(edit), show);
        if (edit->m_spinWindow) ::ShowWindow(edit->m_spinWindow->GetSafeHwnd(), show);
    }
}

// Symbol: ?PreLMouseDown@CMFCRibbonEdit@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__PreLMouseDown_CMFCRibbonEdit__UEAAHVCPoint___Z(
    void* pThis, long long point)
{
    auto* edit = Edit(pThis);
    if (!edit || !Window(edit) || rs::State(edit).bIsDisabled) return FALSE;
    ::SetFocus(Window(edit));
    return ::GetFocus() == Window(edit);
}

// Symbol: ?Redraw@CMFCRibbonEdit@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void* pThis)
{
    if (!pThis) return;
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(static_cast<CMFCRibbonBaseElement*>(pThis));
    if (auto* edit = Edit(pThis)) {
        if (Window(edit)) ::InvalidateRect(Window(edit), nullptr, TRUE);
        if (edit->m_spinWindow) ::InvalidateRect(edit->m_spinWindow->GetSafeHwnd(), nullptr, TRUE);
    }
}

// Symbol: ?RepositionRibbonEditCtrl@CMFCRibbonEdit@@IEAAXXZ
extern "C" void MS_ABI impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(
    void* pThis)
{
    auto* edit = Edit(pThis);
    if (!edit) return;
    const RECT bounds = rs::Rect(edit);
    if (::IsRectEmpty(&bounds)) {
        if (Window(edit)) ::ShowWindow(Window(edit), SW_HIDE);
        if (edit->m_spinWindow) ::ShowWindow(edit->m_spinWindow->GetSafeHwnd(), SW_HIDE);
        return;
    }
    auto* parent = openmfc::detail::Virtual<43>(impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)(edit);
    if (!parent || !parent->GetSafeHwnd()) return;
    if (!Window(edit)) openmfc::detail::Virtual<167>(impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z)(
        edit, parent, WS_TABSTOP | ES_AUTOHSCROLL);
    if (!Window(edit)) return;
    const auto left = (std::max)(bounds.left, bounds.right - (edit->m_editWidth > 0 ? edit->m_editWidth : 120));
    ::SetWindowPos(Window(edit), nullptr, left + 2, bounds.top + 2,
                   (std::max)(0L, bounds.right - left - 4), (std::max)(0L, bounds.bottom - bounds.top - 4),
                   SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (edit->m_bHasSpinButtons) impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
        edit, edit->m_editWindow, parent);
}

// Symbol: ?SetACCData@CMFCRibbonEdit@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonEdit__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData)
{
    auto* element = static_cast<CMFCRibbonEdit*>(pThis);
    if (!element || !pData || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        element, pParent, *pData)) return FALSE;
    pData->m_nAccRole = 0x2a; // ROLE_SYSTEM_TEXT
    if (auto* edit = Edit(element)) pData->m_strAccValue = edit->m_editText;
    else if (rs::IsKindOf(element, "CMFCRibbonComboBox"))
        pData->m_strAccValue = static_cast<CMFCRibbonComboBox*>(element)->GetEditText();
    return TRUE;
}

// Symbol: ?SetEditText@CMFCRibbonEdit@@QEAAXV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, const CString* strText)
{
    auto* element = static_cast<CMFCRibbonEdit*>(pThis);
    if (auto* edit = Edit(pThis)) {
        edit->m_editText = strText ? strText->GetString() : L"";
        if (Window(edit)) ::SetWindowTextW(Window(edit), edit->m_editText);
    } else if (rs::IsKindOf(element, "CMFCRibbonComboBox")) {
        static_cast<CMFCRibbonComboBox*>(element)->SetEditText(strText ? strText->GetString() : nullptr);
    }
}

// Symbol: ?SetTextAlign@CMFCRibbonEdit@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTextAlign_CMFCRibbonEdit__QEAAXH_Z(
    void* pThis, int nAlign)
{
    if (auto* edit = Edit(pThis)) edit->m_nAlign = nAlign;
}

// Symbol: ?SetWidth@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetWidth_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nWidth, int bInFloatyMode)
{
    if (auto* edit = Edit(pThis); edit && !Window(edit)) {
        if (bInFloatyMode) edit->m_nWidthFloaty = nWidth;
        else edit->m_editWidth = nWidth;
    }
}

namespace openmfc::ribbon_info {
void SetEdit(CMFCRibbonEdit& edit, const RI_XElementEdit& info) {
    edit.m_editWidth = info.m_nWidth;
    edit.m_nWidthFloaty = info.m_nWidthFloaty;
    edit.m_bHasSpinButtons = info.m_bHasSpinButtons;
    edit.m_nMin = info.m_nMin;
    edit.m_nMax = info.m_nMax;
    edit.m_editText = info.m_strValue;
    if (Window(&edit)) ::SetWindowTextW(Window(&edit), edit.m_editText);
}

void GetEdit(const CMFCRibbonEdit& edit, RI_XElementEdit& info) {
    info.m_nWidth = edit.m_editWidth;
    info.m_nWidthFloaty = edit.m_nWidthFloaty;
    info.m_bHasSpinButtons = edit.m_bHasSpinButtons;
    info.m_nMin = edit.m_nMin;
    info.m_nMax = edit.m_nMax;
    info.m_strValue = edit.m_editText;
}
} // namespace openmfc::ribbon_info
