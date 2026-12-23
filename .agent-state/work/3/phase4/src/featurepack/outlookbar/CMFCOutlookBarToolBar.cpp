// CMFCOutlookBarToolBar — OpenMFC implementation.
#include "detail/OutlookToolbar.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <new>

using namespace openmfc::detail::outlook;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar*, const CMFCToolBarButton*);
extern "C" void MS_ABI impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z(CMFCToolBar*, int, unsigned);
extern "C" int MS_ABI impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(void*, int);
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;
// CMFCToolBar::OnCustomizeMode (global_mfc-feature-3_impl.cpp).
extern "C" void MS_ABI impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z(CMFCToolBar* pThis, int bCustomize);
// CWnd::EnableWindow (wincore.cpp).
extern "C" int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable);
// CMFCToolBar::UpdateTooltips (global_mfc-feature-5_impl.cpp).
extern "C" void MS_ABI impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(CMFCToolBar* pThis);
// Existing toolbar/global-data thunks used by OnSetCursor.
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, long long point);
extern "C" int MS_ABI impl__OnSetCursor_CMFCToolBar__IEAAHPEAVCWnd__II_Z(
    CMFCToolBar* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void* MS_ABI impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(void* pThis);

CRuntimeClass* OutlookToolbar::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBarToolBar__SAPEAUCRuntimeClass__XZ();
}

void OutlookToolbar::AdjustLayout() {
    auto image = m_bLargeIconsAreEnbaled ? m_sizeCurImageLocked : m_sizeImageLocked;
    if (!image.cx && !image.cy) image = CSize(16, 16);
    const auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    BOOL scaleImages = FALSE;
    double scale = 1.0;
    std::memcpy(&scaleImages, data + 0x2c0, sizeof(scaleImages));
    if (scaleImages) std::memcpy(&scale, data + 0x2b8, sizeof(scale));
    const int width = (std::max)(3, static_cast<int>((image.cx + 10) * scale + 0.5));
    const int height = static_cast<int>((image.cy + 14) * scale + 0.5);
    const int customize = m_pCustomizeBtn ? (std::max)(width, 19) : 0;
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    int x = bounds.right - customize + 2;
    if (m_pCustomizeBtn) {
        m_pCustomizeBtn->m_rect = CRect(x, -1, x + customize, height);
        m_pCustomizeBtn->OnMove();
    }
    int pageCount = GetCount();
    if (pageCount && GetButton(pageCount - 1) == m_pCustomizeBtn) --pageCount;
    const int hide = pageCount - (x - bounds.left) / (width - 2);
    for (int i = pageCount - 1; i >= 0; --i) {
        auto* button = GetButton(i);
        if (!button) continue;
        if (i < hide) button->m_rect.SetRectEmpty();
        else {
            x -= width - 2;
            button->m_rect = CRect(x, -1, x + width, height);
        }
        button->OnMove();
    }
    impl__UpdateTooltips_CMFCToolBar__IEAAXXZ(this);
}

// Symbol: ?AdjustLocations@CMFCOutlookBarToolBar@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCOutlookBarToolBar__UEAAXXZ(void* pThis)
{
    if (pThis) static_cast<OutlookToolbar*>(pThis)->AdjustLayout();
}
// Symbol: ?OnCustomizeMode@CMFCOutlookBarToolBar@@UEAAXH@Z
extern "C" void MS_ABI impl__OnCustomizeMode_CMFCOutlookBarToolBar__UEAAXH_Z(
    void* pThis, int bCustomize)
{
    auto* bar = static_cast<CMFCToolBar*>(pThis);
    if (!bar) return;
    // The buttons belong to the pages and cannot be customized.
    impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z(bar, bCustomize);
    impl__EnableWindow_CWnd__QEAAHH_Z(bar, !bCustomize);
}
// The toolbar has no non-client area.
// Symbol: ?OnNcCalcSize@CMFCOutlookBarToolBar@@QEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCOutlookBarToolBar__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
    (void)pThis; (void)bCalcValidRects; (void)lpncsp;
}
// Symbol: ?OnNcPaint@CMFCOutlookBarToolBar@@QEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCOutlookBarToolBar__QEAAXXZ(void* pThis)
{
    (void)pThis;
}
// Symbol: ?OnSendCommand@CMFCOutlookBarToolBar@@UEAAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSendCommand_CMFCOutlookBarToolBar__UEAAHPEBVCMFCToolBarButton___Z(
    void* pThis, const CMFCToolBarButton* pButton)
{
    auto* bar = static_cast<OutlookToolbar*>(pThis);
    if (!bar || !bar->tabs || !pButton) return FALSE;
    const int button = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(bar, pButton);
    if (button < 0) return FALSE;
    const int tab = bar->buttonTabs.Lookup(button);
    if (tab < 0 || tab == bar->tabs->GetActiveTab()) return FALSE;
    if (openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z)(bar->tabs, tab)) {
        if (auto* frame = bar->tabs->GetParentFrame())
            ::SendMessageW(frame->m_hWnd, impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA, tab,
                           reinterpret_cast<LPARAM>(bar->tabs));
    }
    return TRUE;
}
// Symbol: ?OnSetCursor@CMFCOutlookBarToolBar@@QEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCOutlookBarToolBar__QEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message)
{
    auto* bar = static_cast<CMFCToolBar*>(pThis);
    if (!bar) return FALSE;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    ::ScreenToClient(bar->m_hWnd, &cursor);
    if (bar->HitTest(CPoint(cursor)) < 0) return impl__OnSetCursor_CMFCToolBar__IEAAHPEAVCWnd__II_Z(bar, pWnd, nHitTest, message);
    ::SetCursor(static_cast<HCURSOR>(impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(
        impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)));
    return TRUE;
}
// Symbol: ?OnUpdateCmdUI@CMFCOutlookBarToolBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCOutlookBarToolBar__UEAAXPEAVCFrameWnd__H_Z(
    void* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler)
{
    (void)pTarget;
    (void)bDisableIfNoHndler;
    auto* bar = static_cast<OutlookToolbar*>(pThis);
    if (!bar || !bar->tabs) return;
    for (int i = 0; i < bar->GetCount(); ++i) {
        const int tab = bar->buttonTabs.Lookup(i);
        auto* button = bar->GetButton(i);
        if (!button || tab < 0) continue;
        UINT style = (button->m_nStyle & ~0x110000u) | 2;
        if (tab == bar->tabs->GetActiveTab()) style |= 0x10000u;
        openmfc::detail::Virtual<223>(impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z)(bar, i, style);
    }
}
// Symbol: ?OnUserToolTip@CMFCOutlookBarToolBar@@UEBAHPEAVCMFCToolBarButton@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUserToolTip_CMFCOutlookBarToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, CMFCToolBarButton* pButton, CString* pString)
{
    (void)pThis;
    if (!pButton || !pString) return FALSE;
    *pString = pButton->m_strText;
    return TRUE;
}
// Symbol: ??0CMFCOutlookBarToolBar@@QEAA@PEAVCMFCOutlookBarTabCtrl@@@Z
extern "C" void* MS_ABI impl___0CMFCOutlookBarToolBar__QEAA_PEAVCMFCOutlookBarTabCtrl___Z(void* pThis, void* pTabCtrl) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCOutlookBarToolBar);
    return pThis ? ::new(pThis) OutlookToolbar(static_cast<CMFCBaseTabCtrl*>(pTabCtrl)) : nullptr;
}

LRESULT OutlookToolbar::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
    case WM_SIZE:
        AdjustLayout();
        break;
    }
    return CMFCToolBar::WindowProc(message, wp, lp);
}
