#pragma once
#include "OutlookToolbar.h"
#include <cstddef>
#include <cstdint>
#include <new>

#ifndef MS_ABI
#define MS_ABI
#endif

extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" int MS_ABI impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
    CWnd* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName,
    DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID,
    CCreateContext* pContext);
extern "C" void* MS_ABI impl___0CMFCOutlookBarTabCtrl__QEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__OnCommand_CWnd__MEAAH_K_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" int MS_ABI impl__IsTabDetachable_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int nIndex);
extern "C" int MS_ABI impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCBaseTabCtrl* pThis, CREATESTRUCTW* lpCreateStruct);
extern "C" void MS_ABI impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ(CMFCBaseTabCtrl* pThis);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnMouseMove_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
    CMFCBaseTabCtrl* pThis, unsigned int nFlags, CPoint point);
// Class static defined in feature_static_data.cpp (retail 0x1803be25c).
extern "C" std::int32_t impl__m_bEnableAnimation_CMFCOutlookBarTabCtrl__1HA;
// Sibling exports defined later in this file (used before their definitions).
extern "C" int MS_ABI impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(const void* pThis);
extern "C" void MS_ABI impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z(
    const void* pThis, CRect& rectTabArea, CRect& rectPaneArea);
extern "C" void MS_ABI impl__OnShowMorePageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnShowOptions_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis);



extern "C" int MS_ABI impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(void*, int);
extern "C" void MS_ABI impl__RebuildToolBar_CMFCOutlookBarTabCtrl__IEAAXXZ(void*);
extern "C" int MS_ABI impl__OnSendCommand_CMFCOutlookBarToolBar__UEAAHPEBVCMFCToolBarButton___Z(
    void*, const CMFCToolBarButton*);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCOutlookBarToolBar__UEAAXPEAVCFrameWnd__H_Z(
    void*, CFrameWnd*, int);
INT_PTR OpenMfcShowOutlookOptions(CMFCBaseTabCtrl* parent);

namespace openmfc::detail::outlook {

// The headers expose only the leading part of CMFCButton. The two scroll
// buttons have a full CMFCButton image in CMFCOutlookBarTabCtrl.
struct ScrollButton final : CMFCButton {
    ScrollButton();
    BYTE storage[0x144 - sizeof(CMFCButton)]{};
    UINT autoRepeat = 100;
    BYTE tail[0xb20 - 0x148]{};
};
static_assert(offsetof(ScrollButton, autoRepeat) == 0x144);
static_assert(sizeof(ScrollButton) == 0xb20);

struct OutlookBarTabCtrl final : CMFCBaseTabCtrl {
    OutlookBarTabCtrl();
    CRuntimeClass* GetRuntimeClass() const override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    DROPEFFECT OnDragEnter(COleDataObject*, DWORD, CPoint) override;
    DROPEFFECT OnDragOver(COleDataObject*, DWORD, CPoint) override;
    void Layout();
    void ChangePageCount(int count);
    void DrawTab(HDC dc, int index, BOOL highlight) const;
    void Paint(HDC dc) const;
    int HitTab(CPoint point) const;
    int VisibleCount() const;
    BOOL Mode2003() const;
    using CMFCBaseTabCtrl::m_bHighLightTabs;
    using CMFCBaseTabCtrl::m_nTabsHeight;
    using CMFCBaseTabCtrl::m_iPressed;
    using CMFCBaseTabCtrl::m_iHighlighted;

    int m_nBorderSize = 0;
    int m_nPageButtonsVisible = -1;
    int m_nPageButtonsTotal = 0;
    BOOL m_bScrollButtonPressed = FALSE;
    BOOL m_bPageButtonsPainted = FALSE;
    BOOL m_bEnableScrollButtons = FALSE;
    UINT m_nPageButtonTextAlign = 6;
    CRect m_rcPage{};
    CRect m_rcCaption{};
    CRect m_rcScrollButtons{};
    CSize m_sizeToolbarImage{};
    CImageList m_toolbarImages;
    OutlookToolbar m_toolbar;
    ScrollButton m_up;
    ScrollButton m_down;
};
static_assert(offsetof(OutlookBarTabCtrl, m_nBorderSize) == 0x3c0);
static_assert(offsetof(OutlookBarTabCtrl, m_rcScrollButtons) == 0x3fc);
static_assert(offsetof(OutlookBarTabCtrl, m_toolbarImages) == 0x418);
static_assert(offsetof(OutlookBarTabCtrl, m_toolbar) == 0x428);
static_assert(offsetof(OutlookBarTabCtrl, m_up) == 0x17b8);
static_assert(offsetof(OutlookBarTabCtrl, m_down) == 0x22d8);
static_assert(sizeof(OutlookBarTabCtrl) == 0x2df8);

} // namespace openmfc::detail::outlook
