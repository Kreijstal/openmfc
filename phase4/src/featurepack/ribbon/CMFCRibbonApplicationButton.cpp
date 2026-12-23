// CMFCRibbonApplicationButton — the application menu and its two image wells.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonMainPanel.h"
#include "detail/RibbonAccessible.h"
#include "detail/VirtualCall.h"

using openmfc::ribbon_bar::ApplicationButton;
namespace rs = openmfc::ribbon_side;

extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(CMFCRibbonButton*, int);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(CMFCRibbonButton*, long long);
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton*);
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonBaseElement__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonBaseElement*, long, VARIANT, VARIANT*);

namespace {
void AssignImage(CMFCToolBarImages& images, UINT resource) {
    images.Clear();
    if (!resource || !images.LoadStr(MAKEINTRESOURCEW(resource), nullptr, TRUE)) return;
    impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(&images);
    images.ConvertTo32Bits();
}

void AssignImage(CMFCToolBarImages& images, HBITMAP image) {
    images.Clear();
    if (image && images.AddImage(image, TRUE) >= 0)
        impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(&images);
}
} // namespace

void ApplicationButton::DrawImage(CDC* dc, RibbonImageType type, CRect bounds) {
    auto* bar = GetTopLevelRibbonBar();
    auto& images = bar && bar->m_bWindows7Look && windows7Image.IsValid() ? windows7Image : image;
    if (!images.DrawEx(dc, bounds, 0, 1, 1)) CMFCRibbonButton::DrawImage(dc, type, bounds);
}

bool ApplicationButton::ShowMenu() {
    auto* bar = GetTopLevelRibbonBar();
    if (!bar || !bar->m_pMainCategory || rs::State(this).bIsDisabled) return false;
    auto* panel = bar->m_pMainCategory->GetPanel(0);
    if (!panel) return false;
    if (rs::State(this).pPopupMenu) openmfc::detail::Virtual<104>(impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ)(this);
    if (panel->IsKindOf(impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ())) {
        auto* main = static_cast<openmfc::ribbon_bar::MainPanel*>(panel);
        main->application = this;
        main->Layout(nullptr, CRect(0, 0, 0, 0));
    }
    auto* popup = OpenMfcShowPanelPopup(panel, bar, this, rs::Rect(this));
    OpenMfcTrackButtonPopup(this, popup);
    return popup != nullptr;
}

// Symbol: ?CreateObject@CMFCRibbonApplicationButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonApplicationButton__SAPEAVCObject__XZ() {
    return new ApplicationButton;
}

// Symbol: ?DrawImage@CMFCRibbonApplicationButton@@MEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonApplicationButton__MEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    ApplicationButton* pThis, CDC* pDC, CMFCRibbonBaseElement::RibbonImageType type, CRect rect) {
    if (pThis) pThis->ApplicationButton::DrawImage(pDC, type, rect);
}

// Symbol: ?OnKey@CMFCRibbonApplicationButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonApplicationButton__MEAAHH_Z(
    void* pThis, int bIsMenuKey) {
    auto* button = static_cast<ApplicationButton*>(pThis);
    auto* bar = button ? button->GetTopLevelRibbonBar() : nullptr;
    if (!bar) return FALSE;
    if (!bar->m_nKeyboardNavLevel) {
        impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(bar);
        bar->m_nCurrKeyChar = 0;
    }
    if (!bar->m_pMainCategory) return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(button, bIsMenuKey);
    if (button->ShowMenu())
        ::PostMessageW(rs::State(button).pPopupMenu->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
    return FALSE;
}

// Symbol: ?OnLButtonDblClk@CMFCRibbonApplicationButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(
    void* pThis, long long /*point*/) {
    auto* button = static_cast<ApplicationButton*>(pThis);
    auto* bar = button ? button->GetTopLevelRibbonBar() : nullptr;
    if (bar && bar->GetSafeHwnd()) {
        if (HWND frame = ::GetParent(bar->GetSafeHwnd())) ::PostMessageW(frame, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
}

// Symbol: ?OnLButtonDown@CMFCRibbonApplicationButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    auto* button = static_cast<ApplicationButton*>(pThis);
    if (button && !button->ShowMenu()) impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(button, point);
}

// Symbol: ?SetACCData@CMFCRibbonApplicationButton@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonApplicationButton__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pWndParent, CAccessibilityData& data) {
    if (!pThis) return FALSE;
    auto* button = static_cast<ApplicationButton*>(pThis);
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(button, pWndParent, data);
    data.m_strAccName = button->GetText();
    if (data.m_strAccName.IsEmpty()) data.m_strAccName = L"Application menu";
    data.m_nAccRole = ROLE_SYSTEM_BUTTONMENU;
    data.m_bAccState = STATE_SYSTEM_HASPOPUP | STATE_SYSTEM_FOCUSABLE;
    return TRUE;
}

// Symbol: ?SetImage@CMFCRibbonApplicationButton@@QEAAXI@Z
extern "C" void MS_ABI impl__SetImage_CMFCRibbonApplicationButton__QEAAXI_Z(
    void* pThis, unsigned int resourceId) {
    if (pThis) AssignImage(static_cast<ApplicationButton*>(pThis)->image, resourceId);
}

// Symbol: ?SetImage@CMFCRibbonApplicationButton@@QEAAXPEAUHBITMAP__@@@Z
extern "C" void MS_ABI impl__SetImage_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(
    void* pThis, HBITMAP bitmap) {
    if (pThis) AssignImage(static_cast<ApplicationButton*>(pThis)->image, bitmap);
}

// Symbol: ?SetWindows7Image@CMFCRibbonApplicationButton@@QEAAXI@Z
extern "C" void MS_ABI impl__SetWindows7Image_CMFCRibbonApplicationButton__QEAAXI_Z(
    void* pThis, unsigned int resourceId) {
    if (pThis) AssignImage(static_cast<ApplicationButton*>(pThis)->windows7Image, resourceId);
}

// Symbol: ?SetWindows7Image@CMFCRibbonApplicationButton@@QEAAXPEAUHBITMAP__@@@Z
extern "C" void MS_ABI impl__SetWindows7Image_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(
    void* pThis, HBITMAP bitmap) {
    if (pThis) AssignImage(static_cast<ApplicationButton*>(pThis)->windows7Image, bitmap);
}

// Symbol: ?ShowMainMenu@CMFCRibbonApplicationButton@@IEAAHXZ
extern "C" int MS_ABI impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(
    void* pThis) {
    return pThis && static_cast<ApplicationButton*>(pThis)->ShowMenu();
}

// Symbol: ?accNavigate@CMFCRibbonApplicationButton@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonApplicationButton__MEAAJJUtagVARIANT__PEAU2__Z(
    void* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd) {
    if (!pThis || !pvarEnd || varStart.vt != VT_I4) return E_INVALIDARG;
    auto* button = static_cast<ApplicationButton*>(pThis);
    auto* bar = button->GetTopLevelRibbonBar();
    if (bar && (navDir == NAVDIR_NEXT || navDir == NAVDIR_RIGHT)) {
        ::VariantInit(pvarEnd);
        pvarEnd->pdispVal = OpenMfcTabsAccessible(bar);
        if (!pvarEnd->pdispVal) return S_FALSE;
        pvarEnd->vt = VT_DISPATCH;
        return S_OK;
    }
    return impl__accNavigate_CMFCRibbonBaseElement__UEAAJJUtagVARIANT__PEAU2__Z(button, navDir, varStart, pvarEnd);
}

// Symbol: ?get_accParent@CMFCRibbonApplicationButton@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonApplicationButton__MEAAJPEAPEAUIDispatch___Z(
    void* pThis, IDispatch** ppdispParent) {
    if (!pThis || !ppdispParent) return E_INVALIDARG;
    auto* bar = static_cast<ApplicationButton*>(pThis)->GetTopLevelRibbonBar();
    *ppdispParent = static_cast<IDispatch*>(impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(bar));
    return *ppdispParent ? S_OK : S_FALSE;
}

namespace openmfc::ribbon_bar {
HRESULT ApplicationButton::get_accParent(IDispatch** parent) {
    return impl__get_accParent_CMFCRibbonApplicationButton__MEAAJPEAPEAUIDispatch___Z(this, parent);
}

HRESULT ApplicationButton::accNavigate(long direction, VARIANT start, VARIANT* end) {
    return impl__accNavigate_CMFCRibbonApplicationButton__MEAAJJUtagVARIANT__PEAU2__Z(this, direction, start, end);
}

BOOL ApplicationButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCRibbonApplicationButton__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, data);
}

BOOL ApplicationButton::OnKey(BOOL menu) {
    return impl__OnKey_CMFCRibbonApplicationButton__MEAAHH_Z(this, menu);
}

void ApplicationButton::OnLButtonDown(CPoint point) {
    impl__OnLButtonDown_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(this, rs::PackPoint(point));
}

void ApplicationButton::OnLButtonDblClk(CPoint point) {
    impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(this, rs::PackPoint(point));
}
}
