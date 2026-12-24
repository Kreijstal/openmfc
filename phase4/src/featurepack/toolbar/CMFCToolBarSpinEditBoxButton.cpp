// CMFCToolBarSpinEditBoxButton: an edit box with an up-down control in a toolbar.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "ToolBarControlMembers.h"

#include <climits>
#include <new>

// The inherited functions.
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarEditBoxButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarEditBoxButton* button, const CMFCToolBarButton* source);
extern "C" void MS_ABI impl__Serialize_CMFCToolBarEditBoxButton__UEAAXAEAVCArchive___Z(CMFCToolBarEditBoxButton* button, CArchive* archive);
extern "C" CEdit* MS_ABI impl__CreateEdit_CMFCToolBarEditBoxButton__UEAAPEAVCEdit__PEAVCWnd__AEBVCRect___Z(
    CMFCToolBarEditBoxButton* button, CWnd* parent, const RECT* bounds);
extern "C" void MS_ABI impl__OnMove_CMFCToolBarEditBoxButton__UEAAXXZ(CMFCToolBarEditBoxButton* button);
extern "C" void MS_ABI impl__GetEditBorder_CMFCToolBarEditBoxButton__UEAAXAEAVCRect___Z(CMFCToolBarEditBoxButton* button, RECT* border);
extern "C" int MS_ABI impl__OnUpdateToolTip_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCToolBarEditBoxButton* button, CWnd* parent, int index, CToolTipCtrl* toolTip, CString* text);
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarEditBoxButton* button, CWnd* parent, CAccessibilityData* data);

extern "C" void* MS_ABI impl___0CMFCSpinButtonCtrl__QEAA_XZ(void* control);
extern "C" void MS_ABI impl___1CMFCSpinButtonCtrl__UEAA_XZ(void* control);
extern "C" int MS_ABI impl__Create_CSpinButtonCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CSpinButtonCtrl* control, DWORD style, const RECT* bounds, CWnd* parent, UINT id);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSpinEditBoxButton__SAPEAUCRuntimeClass__XZ();

namespace {

namespace tables = openmfc::detail::tables;
using openmfc::detail::toolbar::MembersOf;

using SpinControl = openmfc::detail::toolbar::ControlPart<openmfc::detail::toolbar::SpinButtonCtrlMembers,
    impl___0CMFCSpinButtonCtrl__QEAA_XZ, impl___1CMFCSpinButtonCtrl__UEAA_XZ>;

class SpinEditBoxButton : public CMFCToolBarEditBoxButton {
public:
    SpinEditBoxButton() = default;
    SpinEditBoxButton(UINT id, int image, DWORD style, int width)
        : CMFCToolBarEditBoxButton(id, image, style, width) {}

    void ResetRange() {
        m_nMin = INT_MIN;
        m_nMax = INT_MAX;
    }
    CSpinButtonCtrl& Spin() { return m_wndSpin.Window(); }
    // Null while the control does not exist.
    HWND SpinWindow() { return Spin().GetSafeHwnd(); }
    HWND EditWindow() {
        const CEdit* edit = MembersOf(*this).m_pWndEdit;
        return edit ? edit->GetSafeHwnd() : nullptr;
    }
    // The control moves to the right end of the edit box, which gets narrower.
    void AttachSpin(HWND edit) {
        if (edit && SpinWindow()) ::SendMessageW(SpinWindow(), UDM_SETBUDDY, reinterpret_cast<WPARAM>(edit), 0);
    }
    void CreateSpin(CWnd* parent, const RECT& bounds, HWND edit);

private:
    SpinControl m_wndSpin;

public:
    int m_nMin = INT_MIN;
    int m_nMax = INT_MAX;
};

SpinEditBoxButton& Own(void* button) { return *static_cast<SpinEditBoxButton*>(button); }

void SpinEditBoxButton::CreateSpin(CWnd* parent, const RECT& bounds, HWND edit) {
    // The button has moved to another toolbar.
    if (SpinWindow()) Spin().DestroyWindow();
    constexpr DWORD style = WS_CHILD | WS_VISIBLE | UDS_ALIGNRIGHT | UDS_SETBUDDYINT | UDS_ARROWKEYS;
    if (!impl__Create_CSpinButtonCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(&Spin(), style, &bounds, parent, m_nID)) return;
    AttachSpin(edit);
    Spin().SetRange32(m_nMin, m_nMax);
}

}  // namespace

// Symbol: ??0CMFCToolBarSpinEditBoxButton@@QEAA@IHKH@Z
extern "C" void* MS_ABI impl___0CMFCToolBarSpinEditBoxButton__QEAA_IHKH_Z(
    void* pThis, unsigned int uiID, int iImage, unsigned long dwStyle, int iWidth) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CMFCToolBarSpinEditBoxButton);
    return ::new (pThis) SpinEditBoxButton(uiID, iImage, dwStyle, iWidth);
}

// Symbol: ??0CMFCToolBarSpinEditBoxButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarSpinEditBoxButton__QEAA_XZ(void* pThis) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CMFCToolBarSpinEditBoxButton);
    return ::new (pThis) SpinEditBoxButton;
}

// Symbol: ??1CMFCToolBarSpinEditBoxButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarSpinEditBoxButton__UEAA_XZ(void* pThis) {
    if (pThis) Own(pThis).SpinEditBoxButton::~SpinEditBoxButton();
}

// Symbol: ?CreateObject@CMFCToolBarSpinEditBoxButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCToolBarSpinEditBoxButton__SAPEAVCObject__XZ() {
    auto* button = new SpinEditBoxButton;
    const tables::InstallOnReturn installTable(button, tables::of::CMFCToolBarSpinEditBoxButton);
    return button;
}

// Symbol: ?Init@CMFCToolBarSpinEditBoxButton@@IEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCToolBarSpinEditBoxButton__IEAAXXZ(void* pThis) {
    Own(pThis).ResetRange();
}

// Symbol: ?SetRange@CMFCToolBarSpinEditBoxButton@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetRange_CMFCToolBarSpinEditBoxButton__QEAAXHH_Z(void* pThis, int nMin, int nMax) {
    SpinEditBoxButton& button = Own(pThis);
    button.m_nMin = nMin;
    button.m_nMax = nMax;
    button.Spin().SetRange32(nMin, nMax);
}

// Symbol: ?GetRange@CMFCToolBarSpinEditBoxButton@@QEAAXAEAH0@Z
extern "C" void MS_ABI impl__GetRange_CMFCToolBarSpinEditBoxButton__QEAAXAEAH0_Z(void* pThis, int* pnMin, int* pnMax) {
    *pnMin = Own(pThis).m_nMin;
    *pnMax = Own(pThis).m_nMax;
}

// Symbol: ?CopyFrom@CMFCToolBarSpinEditBoxButton@@MEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarSpinEditBoxButton__MEAAXAEBVCMFCToolBarButton___Z(
    void* pThis, const CMFCToolBarButton* pSrc) {
    SpinEditBoxButton& button = Own(pThis);
    impl__CopyFrom_CMFCToolBarEditBoxButton__UEAAXAEBVCMFCToolBarButton___Z(&button, pSrc);
    // Other edit boxes have no range.
    if (!pSrc->IsKindOf(impl__GetThisClass_CMFCToolBarSpinEditBoxButton__SAPEAUCRuntimeClass__XZ())) return;
    const auto& source = static_cast<const SpinEditBoxButton&>(*pSrc);
    button.m_nMin = source.m_nMin;
    button.m_nMax = source.m_nMax;
}

// Symbol: ?Serialize@CMFCToolBarSpinEditBoxButton@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarSpinEditBoxButton__MEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    SpinEditBoxButton& button = Own(pThis);
    impl__Serialize_CMFCToolBarEditBoxButton__UEAAXAEAVCArchive___Z(&button, ar);
    if (ar->IsLoading()) *ar >> button.m_nMin >> button.m_nMax;
    else *ar << button.m_nMin << button.m_nMax;
}

// Symbol: ?CreateEdit@CMFCToolBarSpinEditBoxButton@@MEAAPEAVCEdit@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" CEdit* MS_ABI impl__CreateEdit_CMFCToolBarSpinEditBoxButton__MEAAPEAVCEdit__PEAVCWnd__AEBVCRect___Z(
    void* pThis, CWnd* pWndParent, const RECT* pRect) {
    SpinEditBoxButton& button = Own(pThis);
    CEdit* edit = impl__CreateEdit_CMFCToolBarEditBoxButton__UEAAPEAVCEdit__PEAVCWnd__AEBVCRect___Z(&button, pWndParent, pRect);
    if (edit) button.CreateSpin(pWndParent, *pRect, edit->GetSafeHwnd());
    return edit;
}

// Symbol: ?OnMove@CMFCToolBarSpinEditBoxButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnMove_CMFCToolBarSpinEditBoxButton__MEAAXXZ(void* pThis) {
    SpinEditBoxButton& button = Own(pThis);
    impl__OnMove_CMFCToolBarEditBoxButton__UEAAXXZ(&button);
    button.AttachSpin(button.EditWindow());
}

// Symbol: ?GetEditBorder@CMFCToolBarSpinEditBoxButton@@MEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetEditBorder_CMFCToolBarSpinEditBoxButton__MEAAXAEAVCRect___Z(void* pThis, RECT* pRectBorder) {
    SpinEditBoxButton& button = Own(pThis);
    impl__GetEditBorder_CMFCToolBarEditBoxButton__UEAAXAEAVCRect___Z(&button, pRectBorder);
    const HWND spin = button.SpinWindow();
    if (!spin) return;
    RECT bounds{};
    ::GetWindowRect(spin, &bounds);
    ::MapWindowPoints(HWND_DESKTOP, ::GetParent(spin), reinterpret_cast<POINT*>(&bounds), 2);
    pRectBorder->right = bounds.right + 1;
}

// Symbol: ?OnShowEditbox@CMFCToolBarSpinEditBoxButton@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShowEditbox_CMFCToolBarSpinEditBoxButton__MEAAXH_Z(void* pThis, int bShow) {
    if (const HWND spin = Own(pThis).SpinWindow()) ::ShowWindow(spin, bShow ? SW_SHOWNOACTIVATE : SW_HIDE);
}

// Symbol: ?OnUpdateToolTip@CMFCToolBarSpinEditBoxButton@@MEAAHPEAVCWnd@@HAEAVCToolTipCtrl@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUpdateToolTip_CMFCToolBarSpinEditBoxButton__MEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, CWnd* pWndParent, int iButtonIndex, CToolTipCtrl* pWndToolTip, CString* pStr) {
    SpinEditBoxButton& button = Own(pThis);
    if (!impl__OnUpdateToolTip_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            &button, pWndParent, iButtonIndex, pWndToolTip, pStr))
        return FALSE;
    if (button.SpinWindow()) pWndToolTip->AddTool(&button.Spin(), *pStr);
    return TRUE;
}

// Symbol: ?SetACCData@CMFCToolBarSpinEditBoxButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarSpinEditBoxButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    SpinEditBoxButton& button = Own(pThis);
    if (!impl__SetACCData_CMFCToolBarEditBoxButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(&button, pParent, pData)) return FALSE;
    pData->m_strAccValue = button.m_strText;
    return TRUE;
}
