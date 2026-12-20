// CMFCRibbonEdit — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include <commctrl.h>

namespace rs = openmfc::ribbon_side;
CRichEditCtrl* OpenMfcCreateRibbonEditControl(CMFCRibbonEdit*, CWnd*, DWORD);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(
    const CMFCRibbonBaseElement*);

namespace {
// The exported constructors reserve the edit fields used by the SDK inline
// accessors. Combo boxes provide their own subclass and manage their own HWND.
struct RibbonEdit final : CMFCRibbonEdit {
    BYTE beforeWidth[0x270 - sizeof(CMFCRibbonEdit)]{};
    int width;
    int floatWidth;
    int minimum = 0;
    int maximum = 0;
    int align = ES_LEFT;
    BYTE beforeSpin[8]{};
    BOOL hasSpin = FALSE;
    BOOL focused = FALSE;
    BOOL notify = TRUE;
    CString text;
    CRichEditCtrl* control = nullptr;
    CWnd* spin = nullptr;

    RibbonEdit(UINT id, int editWidth, LPCWSTR label, int image)
        : CMFCRibbonEdit(id, editWidth, label, image), width(editWidth), floatWidth(editWidth) {}
    ~RibbonEdit() override { Destroy(); }
    void Destroy() {
        if (spin && spin->GetSafeHwnd()) {
            ::DestroyWindow(spin->GetSafeHwnd());
            spin->m_hWnd = nullptr;
        }
        delete spin;
        spin = nullptr;
        delete control;
        control = nullptr;
    }
    HWND Window() const { return control ? control->GetSafeHwnd() : nullptr; }
};
static_assert(offsetof(RibbonEdit, width) == 0x270);
static_assert(offsetof(RibbonEdit, focused) == 0x290);
static_assert(offsetof(RibbonEdit, text) == 0x298);
static_assert(offsetof(RibbonEdit, control) == 0x2a0);
static_assert(sizeof(RibbonEdit) == 0x2b0);

RibbonEdit* Edit(void* element) {
    if (!element || !rs::IsOwnObject(element)) return nullptr;
    return dynamic_cast<RibbonEdit*>(static_cast<CMFCRibbonEdit*>(element));
}
} // namespace

CMFCRibbonEdit* OpenMfcMakeRibbonEdit(void* storage, UINT id, int width, LPCWSTR label, int image) {
    return storage ? new (storage) RibbonEdit(id, width, label, image)
                   : new (std::nothrow) RibbonEdit(id, width, label, image);
}

void OpenMfcRibbonEditChanged(CMFCRibbonEdit* owner, const CString& value) {
    if (auto* edit = Edit(owner)) edit->text = value;
    else if (rs::IsKindOf(owner, "CMFCRibbonComboBox"))
        static_cast<CMFCRibbonComboBox*>(owner)->m_editText = value;
}

void OpenMfcRibbonEditNotify(CMFCRibbonEdit* owner, bool accept) {
    if (auto* edit = Edit(owner)) {
        const bool send = accept && edit->notify;
        edit->notify = TRUE;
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
    if (pRet) *pRet = CSize((edit && edit->width > 0 ? edit->width : 80) + text.cx, std::max(22, text.cy + 6));
    return pRet;
}
// Symbol: ?GetIntermediateSize@CMFCRibbonEdit@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonEdit* pThis, CSize* pRet, CDC* pDC)
{
    auto* edit = Edit(pThis);
    const auto text = MeasureRibbonText(pThis, pDC);
    if (pRet) *pRet = CSize((edit && edit->width > 0 ? edit->width : 120) + text.cx, std::max(22, text.cy + 6));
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
    box.left = (std::max)(box.left, box.right - (edit->width > 0 ? edit->width : 120));
    bounds.right = box.left;
    ::DrawTextW(dc, label.GetString(), label.GetLength(), &bounds, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::FrameRect(dc, &box, ::GetSysColorBrush(edit->focused ? COLOR_HIGHLIGHT : COLOR_BTNSHADOW));
    if (!edit->Window()) {
        ::InflateRect(&box, -2, -2);
        ::DrawTextW(dc, edit->text.GetString(), edit->text.GetLength(), &box, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    }
}
// Symbol: ?OnEnable@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCRibbonEdit__UEAAXH_Z(CMFCRibbonEdit* pThis, int bEnable)
{
    if (!pThis) return;
    rs::State(pThis).bIsDisabled = !bEnable;
    if (auto* edit = Edit(pThis)) {
        if (edit->Window()) ::EnableWindow(edit->Window(), bEnable);
        if (edit->spin) ::EnableWindow(edit->spin->GetSafeHwnd(), bEnable);
    }
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_ribbonElementsEnabled[pThis] = bEnable != FALSE;
}
CMFCRibbonEdit::CMFCRibbonEdit() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonEdit::~CMFCRibbonEdit() {}
// Symbol: ?CommonInit@CMFCRibbonEdit@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonEdit__IEAAXXZ(void* pThis)
{
    if (auto* edit = Edit(pThis)) {
        edit->hasSpin = edit->focused = FALSE;
        edit->notify = TRUE;
        edit->minimum = edit->maximum = 0;
        edit->align = ES_LEFT;
    }
}

// Symbol: ?CopyFrom@CMFCRibbonEdit@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonEdit__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource)
{
    auto* edit = Edit(pThis);
    auto* source = Edit(const_cast<CMFCRibbonBaseElement*>(pSource));
    if (!edit || !source || edit == source) return;
    edit->Destroy();
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(edit, *source);
    edit->width = source->width;
    edit->floatWidth = source->floatWidth;
    edit->minimum = source->minimum;
    edit->maximum = source->maximum;
    edit->align = source->align;
    edit->hasSpin = source->hasSpin;
    edit->text = source->text;
}

// Symbol: ?CreateEdit@CMFCRibbonEdit@@UEAAPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@K@Z
extern "C" void* MS_ABI impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z(
    void* pThis, CWnd* pWndParent, unsigned long dwEditStyle)
{
    auto* edit = Edit(pThis);
    if (!edit || !pWndParent || !pWndParent->GetSafeHwnd()) return nullptr;
    if (edit->Window()) return edit->control;
    edit->Destroy();
    edit->control = OpenMfcCreateRibbonEditControl(edit, pWndParent, dwEditStyle | edit->align);
    if (edit->Window()) ::SetWindowTextW(edit->Window(), edit->text);
    return edit->control;
}

// Symbol: ?CreateSpinButton@CMFCRibbonEdit@@IEAAHPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@@Z
extern "C" int MS_ABI impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
    void* pThis, void* pWndEdit, CWnd* pWndParent)
{
    auto* edit = Edit(pThis);
    if (!edit || !edit->hasSpin || !pWndEdit || !pWndParent || !pWndParent->GetSafeHwnd()) return FALSE;
    if (edit->spin) return TRUE;
    auto spin = std::make_unique<CWnd>();
    spin->m_hWnd = ::CreateWindowExW(0, UPDOWN_CLASSW, nullptr, WS_CHILD | WS_VISIBLE | UDS_ALIGNRIGHT |
        UDS_SETBUDDYINT | UDS_ARROWKEYS, 0, 0, 0, 0, pWndParent->GetSafeHwnd(), nullptr, nullptr, nullptr);
    if (!spin->m_hWnd) return FALSE;
    ::SendMessageW(spin->m_hWnd, UDM_SETBUDDY, reinterpret_cast<WPARAM>(static_cast<CWnd*>(pWndEdit)->GetSafeHwnd()), 0);
    ::SendMessageW(spin->m_hWnd, UDM_SETRANGE32, edit->minimum, edit->maximum);
    edit->spin = spin.release();
    return TRUE;
}

// Symbol: ?DestroyCtrl@CMFCRibbonEdit@@UEAAXXZ
extern "C" void MS_ABI impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(void* pThis)
{
    if (auto* edit = Edit(pThis)) edit->Destroy();
}

// Symbol: ?EnableSpinButtons@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableSpinButtons_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nMin, int nMax)
{
    if (auto* edit = Edit(pThis)) {
        edit->hasSpin = TRUE;
        edit->minimum = nMin;
        edit->maximum = nMax;
        if (edit->spin) ::SendMessageW(edit->spin->GetSafeHwnd(), UDM_SETRANGE32, nMin, nMax);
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
    impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z(static_cast<CMFCRibbonEdit*>(pThis), pDC);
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
    rs::State(pThis).bIsHighlighted = bHighlight;
    if (auto* edit = Edit(pThis); edit && edit->Window()) ::InvalidateRect(edit->Window(), nullptr, TRUE);
}

// Symbol: ?OnKey@CMFCRibbonEdit@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(void* pThis, int bIsMenuKey)
{
    auto* edit = Edit(pThis);
    if (!edit || !edit->Window() || rs::State(edit).bIsDisabled) return FALSE;
    ::SetFocus(edit->Window());
    ::SendMessageW(edit->Window(), EM_SETSEL, 0, -1);
    return TRUE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point)
{
    if (!pThis || rs::State(pThis).bIsDisabled) return;
    rs::State(pThis).bIsPressed = TRUE;
    if (auto* edit = Edit(pThis); edit && edit->Window()) ::SetFocus(edit->Window());
}

// Symbol: ?OnLButtonUp@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point)
{
    if (pThis) rs::State(pThis).bIsPressed = FALSE;
}

// Symbol: ?OnRTLChanged@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bIsRTL)
{
    if (auto* edit = Edit(pThis); edit && edit->Window()) {
        auto style = ::GetWindowLongPtrW(edit->Window(), GWL_EXSTYLE);
        ::SetWindowLongPtrW(edit->Window(), GWL_EXSTYLE, bIsRTL ? style | WS_EX_RTLREADING : style & ~WS_EX_RTLREADING);
        impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(edit);
    }
}

// Symbol: ?OnSetFocus@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bSet)
{
    if (!pThis) return;
    rs::State(pThis).bIsFocused = bSet;
    if (auto* edit = Edit(pThis)) {
        edit->focused = bSet;
        if (bSet) edit->notify = TRUE;
    }
}

// Symbol: ?OnShow@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bShow)
{
    if (!pThis) return;
    rs::State(pThis).bIsVisible = bShow;
    if (auto* edit = Edit(pThis)) {
        const int show = bShow ? SW_SHOWNOACTIVATE : SW_HIDE;
        if (edit->Window()) ::ShowWindow(edit->Window(), show);
        if (edit->spin) ::ShowWindow(edit->spin->GetSafeHwnd(), show);
    }
}

// Symbol: ?PreLMouseDown@CMFCRibbonEdit@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__PreLMouseDown_CMFCRibbonEdit__UEAAHVCPoint___Z(
    void* pThis, long long point)
{
    auto* edit = Edit(pThis);
    if (!edit || !edit->Window() || rs::State(edit).bIsDisabled) return FALSE;
    ::SetFocus(edit->Window());
    return ::GetFocus() == edit->Window();
}

// Symbol: ?Redraw@CMFCRibbonEdit@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void* pThis)
{
    if (!pThis) return;
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(static_cast<CMFCRibbonBaseElement*>(pThis));
    if (auto* edit = Edit(pThis)) {
        if (edit->Window()) ::InvalidateRect(edit->Window(), nullptr, TRUE);
        if (edit->spin) ::InvalidateRect(edit->spin->GetSafeHwnd(), nullptr, TRUE);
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
        if (edit->Window()) ::ShowWindow(edit->Window(), SW_HIDE);
        if (edit->spin) ::ShowWindow(edit->spin->GetSafeHwnd(), SW_HIDE);
        return;
    }
    auto* parent = impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(edit);
    if (!parent || !parent->GetSafeHwnd()) return;
    if (!edit->Window()) impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z(
        edit, parent, WS_TABSTOP | ES_AUTOHSCROLL);
    if (!edit->Window()) return;
    const auto left = (std::max)(bounds.left, bounds.right - (edit->width > 0 ? edit->width : 120));
    ::SetWindowPos(edit->Window(), nullptr, left + 2, bounds.top + 2,
                   (std::max)(0L, bounds.right - left - 4), (std::max)(0L, bounds.bottom - bounds.top - 4),
                   SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (edit->hasSpin) impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
        edit, edit->control, parent);
}

// Symbol: ?SetACCData@CMFCRibbonEdit@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonEdit__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData)
{
    auto* element = static_cast<CMFCRibbonEdit*>(pThis);
    if (!element || !pData || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        element, pParent, *pData)) return FALSE;
    pData->m_nAccRole = 0x2a; // ROLE_SYSTEM_TEXT
    if (auto* edit = Edit(element)) pData->m_strAccValue = edit->text;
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
        edit->text = strText ? strText->GetString() : L"";
        if (edit->Window()) ::SetWindowTextW(edit->Window(), edit->text);
    } else if (rs::IsKindOf(element, "CMFCRibbonComboBox")) {
        static_cast<CMFCRibbonComboBox*>(element)->SetEditText(strText ? strText->GetString() : nullptr);
    }
}

// Symbol: ?SetTextAlign@CMFCRibbonEdit@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTextAlign_CMFCRibbonEdit__QEAAXH_Z(
    void* pThis, int nAlign)
{
    if (auto* edit = Edit(pThis)) edit->align = nAlign;
}

// Symbol: ?SetWidth@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetWidth_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nWidth, int bInFloatyMode)
{
    if (auto* edit = Edit(pThis); edit && !edit->Window()) {
        if (bInFloatyMode) edit->floatWidth = nWidth;
        else edit->width = nWidth;
    }
}

namespace openmfc::ribbon_info {
void SetEdit(CMFCRibbonEdit& edit, const RI_XElementEdit& info) {
    if (auto* control = dynamic_cast<RibbonEdit*>(&edit)) {
        control->width = info.m_nWidth;
        control->floatWidth = info.m_nWidthFloaty;
        control->hasSpin = info.m_bHasSpinButtons;
        control->minimum = info.m_nMin;
        control->maximum = info.m_nMax;
        control->text = info.m_strValue;
        if (control->Window()) ::SetWindowTextW(control->Window(), control->text);
    }
}

void GetEdit(const CMFCRibbonEdit& edit, RI_XElementEdit& info) {
    if (const auto* control = dynamic_cast<const RibbonEdit*>(&edit)) {
        info.m_nWidth = control->width;
        info.m_nWidthFloaty = control->floatWidth;
        info.m_bHasSpinButtons = control->hasSpin;
        info.m_nMin = control->minimum;
        info.m_nMax = control->maximum;
        info.m_strValue = control->text;
    }
}
} // namespace openmfc::ribbon_info
