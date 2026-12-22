// CMFCOutlookBarTabCtrl — OpenMFC implementation.
#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCOutlookBarTabCtrlSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/DockingState.h"

#include <algorithm>
#include <memory>
#include <vector>
#include <windowsx.h>

using namespace openmfc::detail::outlook;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(const CMFCBaseTabCtrl*);
extern "C" CWnd* MS_ABI impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(
    const CMFCBaseTabCtrl*, int);
extern "C" void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
    void*, int, int, int);
extern "C" void MS_ABI impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(void*);
extern "C" void MS_ABI impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(void*);
extern "C" void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(
    CMFCToolBar*, SIZE, SIZE, int);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t*, const wchar_t*);

// Symbol: ?AddControl@CMFCOutlookBarTabCtrl@@QEAAXPEAVCWnd@@PEB_WHHK@Z
extern "C" void MS_ABI impl__AddControl_CMFCOutlookBarTabCtrl__QEAAXPEAVCWnd__PEB_WHHK_Z(
    void* pThis, void* pWnd, const wchar_t* lpszText, int image,
    int detachable, unsigned long dwStyle)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !pWnd) return;
    if (!tabs->InsertTab(static_cast<CWnd*>(pWnd), lpszText, -1, image, TRUE)) return;
    if (!detachable || tabs->Mode2003()) return;
    auto* page = tabs->GetTabWnd(tabs->GetTabsCount() - 1);
    if (!page || !page->IsKindOf(RUNTIME_CLASS(CDockablePane))) return;
    auto* pane = static_cast<CDockablePane*>(page);
    pane->m_pMiniFrameRTC = impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
    pane->m_dwStyle |= 0x40;
    pane->m_dwControlBarStyle = dwStyle;
    using namespace openmfc::docking_state;
    std::lock_guard<std::mutex> lock(PaneCoreStateMutex());
    PaneCoreStates()[pane].tabbedControlBarRTC = impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
}
// Retail (0x18009e5f0): `return *(int*)(+0x3c4) > 0;`.
// Symbol: ?CanShowFewerPageButtons@CMFCOutlookBarTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__CanShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(
    const void* pThis)
{
    if (pThis == nullptr)
        return FALSE;
    return static_cast<const OutlookBarTabCtrl*>(pThis)->m_nPageButtonsVisible > 0
               ? TRUE : FALSE;
}
// Retail (0x18009e5d0): `return *(int*)(+0x3c8) > *(int*)(+0x3c4);`.
// Symbol: ?CanShowMorePageButtons@CMFCOutlookBarTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__CanShowMorePageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(
    const void* pThis)
{
    if (pThis == nullptr)
        return FALSE;
    const OutlookBarTabCtrl* pTab = static_cast<const OutlookBarTabCtrl*>(pThis);
    return pTab->m_nPageButtonsTotal > pTab->m_nPageButtonsVisible ? TRUE : FALSE;
}
// Symbol: ?Create@CMFCOutlookBarTabCtrl@@UEAAHAEBVCRect@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z(
    void* pThis, const RECT& rect, CWnd* pParentWnd, unsigned int nID)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !pParentWnd || !tabs->CWnd::Create(nullptr, L"", 0x56000000, rect, pParentWnd, nID))
        return FALSE;
    tabs->m_bHighLightTabs = TRUE;
    tabs->Layout();
    return TRUE;
}
// Symbol: ?CreateObject@CMFCOutlookBarTabCtrl@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ(void)
{
    return new (std::nothrow) OutlookBarTabCtrl;
}
// Symbol: ?DrawTabButton@CMFCOutlookBarTabCtrl@@IEAAXAEAVCDC@@HH@Z
extern "C" void MS_ABI impl__DrawTabButton_CMFCOutlookBarTabCtrl__IEAAXAEAVCDC__HH_Z(
    void* pThis, void* pDC, int nIndex, int bHighlight)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (tabs && pDC) tabs->DrawTab(static_cast<CDC*>(pDC)->GetSafeHdc(), nIndex, bHighlight);
}
// Retail (0x18009daf0): `mov %ecx,0x320766(%rip); ret` -- stores bEnable into
// the class static m_bEnableAnimation (retail 0x1803be25c, modeled as
// impl__m_bEnableAnimation_CMFCOutlookBarTabCtrl__1HA in feature_static_data.cpp).
// Symbol: ?EnableAnimation@CMFCOutlookBarTabCtrl@@SAXH@Z
extern "C" void MS_ABI impl__EnableAnimation_CMFCOutlookBarTabCtrl__SAXH_Z(int bEnable)
{
    impl__m_bEnableAnimation_CMFCOutlookBarTabCtrl__1HA = bEnable;
}
// Symbol: ?EnableScrollButtons@CMFCOutlookBarTabCtrl@@QEAAXHHH@Z
extern "C" void MS_ABI impl__EnableScrollButtons_CMFCOutlookBarTabCtrl__QEAAXHHH_Z(
    void* pThis, int bEnable, int bShowUp, int bShowDown)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    const auto old = tabs->m_bEnableScrollButtons;
    tabs->m_bEnableScrollButtons = tabs->Mode2003() ? FALSE : bEnable;
    for (auto* button : {&tabs->m_up, &tabs->m_down}) {
        if (!button->m_hWnd) continue;
        const bool up = button == &tabs->m_up;
        ::ShowWindow(button->m_hWnd, tabs->m_bEnableScrollButtons ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (tabs->m_bEnableScrollButtons) {
            ::EnableWindow(button->m_hWnd, up ? bShowUp : bShowDown);
            impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
                button, up ? 0x18 : 0x0d, 0, 0);
        }
        ::RedrawWindow(button->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    }
    if (old != tabs->m_bEnableScrollButtons) tabs->Layout();
}
// Symbol: ?FindTargetWnd@CMFCOutlookBarTabCtrl@@UEAAPEAVCWnd@@AEBVCPoint@@@Z
extern "C" CWnd* MS_ABI impl__FindTargetWnd_CMFCOutlookBarTabCtrl__UEAAPEAVCWnd__AEBVCPoint___Z(
    void* pThis, const CPoint& point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || tabs->HitTab(point) >= 0) return nullptr;
    return CWnd::FromHandle(::GetParent(tabs->m_hWnd));
}
// Symbol: ?GetTabArea@CMFCOutlookBarTabCtrl@@UEBAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z(
    const void* pThis, CRect& rectTabArea, CRect& rectPaneArea)
{
    const auto* tabs = static_cast<const OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    rectTabArea.SetRectEmpty();
    rectPaneArea.SetRectEmpty();
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        const auto* tab = tabs->GetTabInfo(i);
        if (!tab) continue;
        const auto& rect = tab->m_rect;
        if (i == 0) rectTabArea = rect;
        else if (rect.top == rectTabArea.bottom) rectTabArea.bottom = rect.bottom;
        else if (rectPaneArea.IsRectEmpty()) rectPaneArea = rect;
        else rectPaneArea.bottom += rect.Height();
    }
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(tabs, rectTabArea);
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(tabs, rectPaneArea);
}
// Retail (0x18009da10):
//     if (nIndex == -1) nIndex = m_nTabToDetach@+0x1e0;
//     return nIndex;
// Symbol: ?GetTabNumberToDetach@CMFCOutlookBarTabCtrl@@MEBAHH@Z
extern "C" int MS_ABI impl__GetTabNumberToDetach_CMFCOutlookBarTabCtrl__MEBAHH_Z(
    const void* pThis, int nIndex)
{
    if (pThis == nullptr)
        return nIndex;
    if (nIndex == -1)
        return static_cast<const OutlookBarTabCtrl*>(pThis)->m_iPressed;
    return nIndex;
}
// Retail (0x18009deb0):
//     pParent = CWnd::FromHandlePermanent(GetParent(m_hWnd));
//     if (pParent && pParent->IsKindOf(&CMFCOutlookBar::class@0x1803b1328)
//         && *(int*)(pParent+0x550) != 0) return 1;
//     return 0;
// Symbol: ?IsMode2003@CMFCOutlookBarTabCtrl@@QEBAHXZ
extern "C" int MS_ABI impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(const void* pThis)
{
    if (pThis == nullptr)
        return FALSE;

    const OutlookBarTabCtrl* pTab = static_cast<const OutlookBarTabCtrl*>(pThis);
    void* pParent = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(
        ::GetParent(pTab->m_hWnd));
    if (pParent == nullptr)
        return FALSE;

    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(pParent),
            impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ()))
        return FALSE;

    return *reinterpret_cast<const int*>(static_cast<const char*>(pParent) + 0x550) != 0
               ? TRUE : FALSE;
}
// Symbol: ?IsPtInTabArea@CMFCOutlookBarTabCtrl@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__IsPtInTabArea_CMFCOutlookBarTabCtrl__UEBAHVCPoint___Z(
    const void* pThis, CPoint point)
{
    if (pThis == nullptr)
        return FALSE;

    CRect rectTabArea;
    CRect rectPaneArea;
    impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z(
        pThis, rectTabArea, rectPaneArea);

    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
        reinterpret_cast<const CWnd*>(pThis), rectTabArea);
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(
        reinterpret_cast<const CWnd*>(pThis), rectPaneArea);

    return (::PtInRect(rectTabArea, point) || ::PtInRect(rectPaneArea, point))
               ? TRUE : FALSE;
}
// Retail (0x18009df00): when IsMode2003() is set returns 0; otherwise
// forwards to CMFCBaseTabCtrl::IsTabDetachable (0x180016dd0).
// Symbol: ?IsTabDetachable@CMFCOutlookBarTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__IsTabDetachable_CMFCOutlookBarTabCtrl__UEBAHH_Z(
    const void* pThis, int nIndex)
{
    if (pThis == nullptr)
        return FALSE;
    if (impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(pThis))
        return FALSE;
    return impl__IsTabDetachable_CMFCBaseTabCtrl__UEBAHH_Z(
        static_cast<const CMFCBaseTabCtrl*>(pThis), nIndex);
}
// Retail (0x18009e120): CMFCBaseTabCtrl::OnCancelMode (0x180018190), then when
// the scroll-button capture flag +0x3cc is set, ReleaseCapture and clear it.
// Symbol: ?OnCancelMode@CMFCOutlookBarTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCOutlookBarTabCtrl__IEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;

    impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ(static_cast<CMFCBaseTabCtrl*>(pThis));

    OutlookBarTabCtrl* pTab = static_cast<OutlookBarTabCtrl*>(pThis);
    if (pTab->m_bScrollButtonPressed) {
        ::ReleaseCapture();
        pTab->m_bScrollButtonPressed = 0;
    }
}
// Retail (0x18009e600): `movl $0xffffffff,0x3c4(%rcx); ret` -- marks the
// page-button layout dirty.
// Symbol: ?OnChangeTabs@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnChangeTabs_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis)
{
    if (pThis == nullptr)
        return;
    static_cast<OutlookBarTabCtrl*>(pThis)->m_nPageButtonsVisible = -1;
}
// Symbol: ?OnCommand@CMFCOutlookBarTabCtrl@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCOutlookBarTabCtrl__MEAAH_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    return tabs && tabs->OutlookBarTabCtrl::OnCommand(wParam, lParam);
}
// Symbol: ?OnCreate@CMFCOutlookBarTabCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBarTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(tabs, lpCreateStruct) == -1)
        return -1;

    const RECT empty{};
    for (auto* button : {&tabs->m_up, &tabs->m_down}) {
        const bool up = button == &tabs->m_up;
        if (!button->m_hWnd && !button->Create(up ? L"\x25B2" : L"\x25BC", WS_CHILD, empty, tabs, UINT(-1)))
            return -1;
        impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
            button, up ? 0x18 : 0x0d, 0, 0);
    }
    auto& bar = tabs->m_toolbar;
    bar.m_bLargeIconsAreEnbaled = FALSE;
    if (!bar.m_hWnd && !bar.CreateEx(tabs, TBSTYLE_FLAT, 0x50402808, CRect(), 0xe800)) return -1;
    bar.m_bRouteCommandsViaFrame = FALSE;
    bar.m_dwStyle &= ~0x200000u;
    HDC dc = ::GetDC(tabs->m_hWnd);
    TEXTMETRICW tm{};
    if (dc) {
        ::GetTextMetricsW(dc, &tm);
        ::ReleaseDC(tabs->m_hWnd, dc);
    }
    tabs->m_nTabsHeight = (std::max)(16L, tm.tmHeight) + 8;
    return 0;
}
// Symbol: ?OnDragEnter@CMFCOutlookBarTabCtrl@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI
impl__OnDragEnter_CMFCOutlookBarTabCtrl__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    void* pThis, void* data, unsigned long flags, CPoint point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    return tabs ? tabs->OutlookBarTabCtrl::OnDragEnter(static_cast<COleDataObject*>(data), flags, point) : DROPEFFECT_NONE;
}
// Symbol: ?OnDragOver@CMFCOutlookBarTabCtrl@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI
impl__OnDragOver_CMFCOutlookBarTabCtrl__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    void* pThis, void* data, unsigned long flags, CPoint point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    return tabs ? tabs->OutlookBarTabCtrl::OnDragOver(static_cast<COleDataObject*>(data), flags, point) : DROPEFFECT_NONE;
}
// Retail (0x180003a60): `mov $0x1,%eax; ret` -- always returns TRUE.
// Symbol: ?OnEraseBkgnd@CMFCOutlookBarTabCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCOutlookBarTabCtrl__IEAAHPEAVCDC___Z(
    void* pThis, void* /*pDC*/)
{
    if (pThis == nullptr)
        return TRUE;
    return TRUE;
}
// Retail (0x18009df40): when the point hits the scroll-button rect at +0x3fc
// it sets the +0x3cc capture flag and calls SetCapture(m_hWnd); otherwise it
// forwards to CMFCBaseTabCtrl::OnLButtonDown (0x180017660).
// Symbol: ?OnLButtonDown@CMFCOutlookBarTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, CPoint point)
{
    if (pThis == nullptr)
        return;

    OutlookBarTabCtrl* pTab = static_cast<OutlookBarTabCtrl*>(pThis);
    if (::PtInRect(pTab->m_rcScrollButtons, point)) {
        pTab->m_bScrollButtonPressed = 1;
        ::SetCapture(pTab->m_hWnd);
    } else {
        impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
            static_cast<CMFCBaseTabCtrl*>(pThis), nFlags, point);
    }
}
// Retail (0x18009dfb0): when the +0x3cc capture flag is set, ReleaseCapture
// and clear it, then tail-calls CMFCBaseTabCtrl::OnLButtonUp (0x180017ae0).
// Symbol: ?OnLButtonUp@CMFCOutlookBarTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, CPoint point)
{
    if (pThis == nullptr)
        return;

    OutlookBarTabCtrl* pTab = static_cast<OutlookBarTabCtrl*>(pThis);
    if (pTab->m_bScrollButtonPressed) {
        ::ReleaseCapture();
        pTab->m_bScrollButtonPressed = 0;
    }

    impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(
        static_cast<CMFCBaseTabCtrl*>(pThis), nFlags, point);
}
// Symbol: ?OnMouseMove@CMFCOutlookBarTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, CPoint point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    if (!tabs->m_bScrollButtonPressed) {
        const int hit = tabs->HitTab(point);
        if (tabs->m_iHighlighted != hit) {
            tabs->m_iHighlighted = hit;
            ::InvalidateRect(tabs->m_hWnd, nullptr, FALSE);
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, tabs->m_hWnd};
            ::TrackMouseEvent(&track);
        }
        impl__OnMouseMove_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(tabs, nFlags, point);
        return;
    }
    if (!tabs->m_nTabsHeight || tabs->m_nPageButtonsVisible < 0) return;
    const int delta = (tabs->m_rcScrollButtons.top - point.y) / tabs->m_nTabsHeight;
    if (!delta) return;
    const int next = std::clamp(tabs->m_nPageButtonsVisible + delta, 0, tabs->VisibleCount());
    if (next != tabs->m_nPageButtonsVisible) {
        tabs->ChangePageCount(next);
        POINT cursor{point.x, (tabs->m_rcScrollButtons.top + tabs->m_rcScrollButtons.bottom) / 2};
        ::ClientToScreen(tabs->m_hWnd, &cursor);
        ::SetCursorPos(cursor.x, cursor.y);
    }
}
// Symbol: ?OnPaint@CMFCOutlookBarTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCOutlookBarTabCtrl__IEAAXXZ(void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !tabs->m_hWnd) return;
    PAINTSTRUCT ps{};
    HDC dc = ::BeginPaint(tabs->m_hWnd, &ps);
    if (dc) tabs->Paint(dc);
    ::EndPaint(tabs->m_hWnd, &ps);
}
// Retail (0x18009d950): GetCursorPos -> ScreenToClient(m_hWnd); when the
// point hits the scroll-button rect at +0x3fc it sets cursor resource 0x7f85
// (LoadCursorW(NULL, 0x7f85)) and returns TRUE; otherwise it hit-tests the
// tabs (vslot 0x440) and either sets the AFX_GLOBAL_DATA drag cursor
// (returning TRUE) or defers to the base CWnd handler (0x18028ac80).
// Symbol: ?OnSetCursor@CMFCOutlookBarTabCtrl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCOutlookBarTabCtrl__IEAAHPEAVCWnd__II_Z(
    void* pThis, void* /*pWnd*/, unsigned int /*nHitTest*/, unsigned int /*nMessage*/)
{
    if (pThis == nullptr)
        return FALSE;

    OutlookBarTabCtrl* pTab = static_cast<OutlookBarTabCtrl*>(pThis);
    POINT pt = {};
    ::GetCursorPos(&pt);
    if (pTab->m_hWnd != nullptr)
        ::ScreenToClient(pTab->m_hWnd, &pt);

    if (::PtInRect(pTab->m_rcScrollButtons, pt)) {
        ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(0x7f85)));
        return TRUE;
    }

    if (pTab->HitTab(CPoint(pt)) >= 0) {
        ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
        return TRUE;
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis)));
}
// Symbol: ?OnShowFewerPageButtons@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(
    void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (tabs) tabs->ChangePageCount(tabs->m_nPageButtonsVisible - 1);
}
// Symbol: ?OnShowMorePageButtons@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowMorePageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(
    void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (tabs) tabs->ChangePageCount(tabs->m_nPageButtonsVisible + 1);
}
// Symbol: ?OnShowOptions@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowOptions_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (tabs && OpenMfcShowOutlookOptions(tabs) == IDOK)
        tabs->ChangePageCount(tabs->m_nPageButtonsVisible);
}
// Symbol: ?OnSize@CMFCOutlookBarTabCtrl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCOutlookBarTabCtrl__IEAAXIHH_Z(
    void* pThis, unsigned int /*nType*/, int /*cx*/, int /*cy*/)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    static_cast<OutlookBarTabCtrl*>(pThis)->Layout();
}
// Retail (0x18009e790): `switch (uiCmd - 0xf200) { case 0: vslot 0x5c0;
// case 1: vslot 0x5c8; case 2: vslot 0x5e0; }` -- the virtuals dispatch to
// the Show-more / Show-fewer / Options handlers respectively.
// Symbol: ?OnToolbarCommand@CMFCOutlookBarTabCtrl@@IEAAXI@Z
extern "C" void MS_ABI impl__OnToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXI_Z(
    void* pThis, unsigned int uiCmd)
{
    if (pThis == nullptr)
        return;

    switch (uiCmd - 0xf200) {
    case 0:
        impl__OnShowMorePageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(pThis);
        break;
    case 1:
        impl__OnShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ(pThis);
        break;
    case 2:
        impl__OnShowOptions_CMFCOutlookBarTabCtrl__UEAAXXZ(pThis);
        break;
    default:
        break;
    }
}
// Symbol: ?RebuildToolBar@CMFCOutlookBarTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildToolBar_CMFCOutlookBarTabCtrl__IEAAXXZ(void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !tabs->Mode2003()) return;
    auto& bar = tabs->m_toolbar;
    bar.buttonTabs.Clear();
    std::vector<UINT> commands;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        auto* info = tabs->GetTabInfo(i);
        if (!info || !info->m_bVisible || !info->m_rect.IsRectEmpty()) continue;
        bar.buttonTabs.Add(static_cast<int>(commands.size()), i);
        commands.push_back(0xf203u + static_cast<UINT>(commands.size()));
    }
    if (!bar.SetButtons(commands.data(), static_cast<int>(commands.size()), TRUE)) return;
    bar.EnableCustomizeButton(TRUE, -1, CString(), FALSE);
    CSize size = tabs->m_toolbarImages.GetSafeHandle() ? tabs->m_sizeToolbarImage : tabs->GetImageSize();
    if (!size.cx || !size.cy) size = CSize(16, 16);
    impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(&bar, SIZE{size.cx + 10, size.cy + 14}, size, TRUE);
    HIMAGELIST images = tabs->m_toolbarImages.GetSafeHandle();
    if (!images) images = tabs->GetImageListHandle();
    if (bar.m_hWnd) ::SendMessageW(bar.m_hWnd, TB_SETIMAGELIST, 0, reinterpret_cast<LPARAM>(images));
    for (int i = 0; i < bar.GetCount(); ++i) {
        auto* button = bar.GetButton(i);
        const int tab = bar.buttonTabs.Lookup(i);
        auto* info = tabs->GetTabInfo(tab);
        if (!button || !info) continue;
        button->m_strText = info->m_strText;
        button->m_iImage = tabs->m_toolbarImages.GetSafeHandle() ? tab : static_cast<int>(info->m_uiIcon);
        button->m_bLocked = TRUE;
        button->m_pWndParent = &bar;
        if (bar.m_hWnd)
            ::SendMessageW(bar.m_hWnd, TB_CHANGEBITMAP, button->m_nID, button->m_iImage);
    }
    impl__OnUpdateCmdUI_CMFCOutlookBarToolBar__UEAAXPEAVCFrameWnd__H_Z(&bar, nullptr, FALSE);
    bar.AdjustLayout();
    if (bar.m_hWnd) ::InvalidateRect(bar.m_hWnd, nullptr, TRUE);
}
// Symbol: ?RecalcLayout@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis)
{
    if (pThis) static_cast<OutlookBarTabCtrl*>(pThis)->Layout();
}
// Symbol: ?SetActiveTab@CMFCOutlookBarTabCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(
    void* pThis, int nIndex)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || nIndex < 0 || nIndex >= tabs->GetTabsCount()) return FALSE;
    const int old = tabs->GetActiveTab();
    if (old == nIndex) return TRUE;
    auto* next = tabs->GetTabInfo(nIndex);
    if (!next || !next->m_bVisible) return FALSE;
    const HWND control = tabs->m_hWnd;
    tabs->OutlookBarTabCtrl::SetActiveTab(nIndex);
    if (!control || CWnd::FromHandlePermanent(control) != tabs) return TRUE;
    if (auto* page = tabs->GetTabWnd(nIndex)) {
        auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(control)));
        if (parent && parent->IsKindOf(impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ())
                && !tabs->Mode2003()) ::SetWindowTextW(parent->m_hWnd, next->m_strText);
        if (old >= 0 && page->m_hWnd) {
            if (page->IsKindOf(RUNTIME_CLASS(CView))) {
                if (auto* frame = page->GetParentFrame()) frame->SetActiveView(static_cast<CView*>(page));
            } else ::SetFocus(page->m_hWnd);
        }
    }
    return TRUE;
}
// Symbol: ?SetBorderSize@CMFCOutlookBarTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__SetBorderSize_CMFCOutlookBarTabCtrl__QEAAXH_Z(
    void* pThis, int nSize)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    tabs->m_nBorderSize = nSize;
    tabs->Layout();
}
// Retail (0x18009de80): stores nAlign at +0x3d8; when bRedraw is set and
// m_hWnd is valid it RedrawWindow's with flags 0x105.
// Symbol: ?SetPageButtonTextAlign@CMFCOutlookBarTabCtrl@@QEAAXIH@Z
extern "C" void MS_ABI impl__SetPageButtonTextAlign_CMFCOutlookBarTabCtrl__QEAAXIH_Z(
    void* pThis, unsigned int nAlign, int bRedraw)
{
    if (pThis == nullptr)
        return;

    OutlookBarTabCtrl* pTab = static_cast<OutlookBarTabCtrl*>(pThis);
    pTab->m_nPageButtonTextAlign = static_cast<int>(nAlign);

    if (bRedraw && pTab->m_hWnd != nullptr) {
        ::RedrawWindow(pTab->m_hWnd, nullptr, nullptr, 0x105);
    }
}
// Symbol: ?SetToolbarImageList@CMFCOutlookBarTabCtrl@@QEAAHIHK@Z
extern "C" int MS_ABI impl__SetToolbarImageList_CMFCOutlookBarTabCtrl__QEAAHIHK_Z(
    void* pThis, unsigned int uiBitmapResID, int cx, unsigned long nCols)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !tabs->Mode2003() || cx <= 0) return FALSE;
    auto resource = MAKEINTRESOURCEW(uiBitmapResID);
    auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(resource, RT_BITMAP);
    HBITMAP image = ::LoadBitmapW(module, resource);
    if (!image) return FALSE;
    BITMAP bm{};
    BOOL success = FALSE;
    if (::GetObjectW(image, sizeof(bm), &bm)) {
        const UINT depth = bm.bmBitsPixel >= 8 ? bm.bmBitsPixel : ILC_COLOR4;
        const UINT flags = depth | (nCols == CLR_NONE ? 0 : ILC_MASK);
        auto& list = tabs->m_toolbarImages;
        if (list.GetSafeHandle()) list.DeleteImageList();
        if (list.Create(cx, bm.bmHeight, flags, 0, 0)) {
            success = list.Add(image, static_cast<COLORREF>(nCols)) != -1;
            if (success) tabs->m_sizeToolbarImage = CSize(cx, bm.bmHeight);
        }
    }
    ::DeleteObject(image);
    if (success) tabs->Layout();
    return success;
}
// Symbol: ??0CMFCOutlookBarTabCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarTabCtrl__QEAA_XZ(void* pThis) {
    return pThis ? ::new(pThis) OutlookBarTabCtrl : nullptr;
}
// Symbol: ??1CMFCOutlookBarTabCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarTabCtrl__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<OutlookBarTabCtrl*>(pThis)->~OutlookBarTabCtrl();
}
// Symbol: ?OnUpdateToolbarCommand@CMFCOutlookBarTabCtrl@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXPEAVCCmdUI___Z(void* pThis, CCmdUI* ui) {
    if (!pThis || !ui) return;
    if (ui->m_nID == 0xf200) ui->Enable(impl__CanShowMorePageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(pThis));
    if (ui->m_nID == 0xf201) ui->Enable(impl__CanShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(pThis));
}

void OpenMfcRefreshOutlookTabs(CMFCBaseTabCtrl* tabs, bool changed) {
    if (!tabs->IsKindOf(impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ())) return;
    if (changed) impl__OnChangeTabs_CMFCOutlookBarTabCtrl__UEAAXXZ(tabs);
    static_cast<OutlookBarTabCtrl*>(tabs)->Layout();
}

BOOL OutlookBarTabCtrl::Mode2003() const {
    return impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(this);
}

int OutlookBarTabCtrl::VisibleCount() const {
    return impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(this);
}

int OutlookBarTabCtrl::HitTab(CPoint point) const {
    for (int i = 0; i < GetTabsCount(); ++i) {
        const auto* info = GetTabInfo(i);
        if (info && info->m_bVisible && ::PtInRect(info->m_rect, point)) return i;
    }
    return -1;
}

void OutlookBarTabCtrl::ChangePageCount(int count) {
    m_nPageButtonsVisible = count;
    m_bPageButtonsPainted = TRUE;
    Layout();
    m_bPageButtonsPainted = FALSE;
}

void OutlookBarTabCtrl::Layout() {
    if (!m_hWnd || m_nTabsHeight <= 0) return;
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    ::InflateRect(&bounds, -1 - m_nBorderSize, -1 - m_nBorderSize);
    const int count = VisibleCount();
    const int current = GetActiveTab();
    const bool modern = Mode2003() != FALSE;
    const bool showTabs = count > 1 || !m_bHideSingleTab;
    const int height = m_nTabsHeight;
    int y = bounds.top;
    m_rcPage = CRect(bounds);
    m_rcCaption.SetRectEmpty();
    m_rcScrollButtons.SetRectEmpty();
    int toolbarHeight = 0;
    if (modern) {
        const CSize size = m_toolbarImages.GetSafeHandle() ? m_sizeToolbarImage : GetImageSize();
        toolbarHeight = (size.cy > 0 ? size.cy : 16) + 12;
        if (m_nPageButtonsVisible < 0 || m_nPageButtonsVisible > count) m_nPageButtonsVisible = count;
        const int room = bounds.bottom - bounds.top - height - toolbarHeight;
        m_nPageButtonsTotal = (std::min)(count, (std::max)(0, room / (2 * height)));
        const int shown = (std::min)(m_nPageButtonsTotal, m_nPageButtonsVisible);
        y = bounds.bottom - toolbarHeight - shown * height;
        m_rcCaption = CRect(bounds.left, bounds.top + 3, bounds.right, bounds.top + height);
        m_rcScrollButtons = CRect(bounds.left, y - 8, bounds.right, y);
        m_rcPage.top = m_rcCaption.bottom;
        m_rcPage.bottom = m_rcScrollButtons.top;
    } else if (showTabs) {
        ++m_rcPage.top;
        --m_rcPage.bottom;
    }

    auto& state = EnsureTabCtrlState(this);
    int remaining = count;
    for (int i = 0; i < GetTabsCount(); ++i) {
        auto* tab = GetTabInfo(i);
        if (!tab) continue;
        auto& rect = tab->m_rect;
        rect.SetRectEmpty();
        if (tab->m_bVisible && showTabs) {
            --remaining;
            if (!modern || y < bounds.bottom - toolbarHeight)
                rect = CRect(bounds.left, y, bounds.right + 1, y + height);
            if (!modern && m_bEnableScrollButtons && (i == current || i == current + 1)) {
                rect.right -= height;
                HWND button = i == current ? m_up.m_hWnd : m_down.m_hWnd;
                ::SetWindowPos(button, nullptr, rect.right, rect.top, height, height, SWP_NOZORDER | SWP_NOACTIVATE);
            }
            if (!modern && i == current) {
                m_rcPage.top = rect.bottom;
                m_rcPage.bottom = bounds.bottom - remaining * height;
                y = m_rcPage.bottom + 1;
            } else y += height;
        }
        state.tabs[i].rect = rect;
    }

    if (!modern && m_bEnableScrollButtons && current == count - 1) {
        m_rcPage.bottom -= height;
        ::SetWindowPos(m_down.m_hWnd, nullptr, bounds.right - height + 1, bounds.bottom - height + 1,
                       height, height, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    state.page = m_rcPage;
    state.tabsHeight = height;
    for (int i = 0; i < GetTabsCount(); ++i) {
        auto* tab = GetTabInfo(i);
        if (!tab || !tab->m_pWnd || !tab->m_pWnd->m_hWnd) continue;
        HWND child = tab->m_pWnd->m_hWnd;
        if (tab->m_bVisible)
            ::SetWindowPos(child, nullptr, m_rcPage.left, m_rcPage.top, (std::max)(0, m_rcPage.Width()),
                           (std::max)(0, m_rcPage.Height()), SWP_NOZORDER | SWP_NOACTIVATE);
        ::ShowWindow(child, tab->m_bVisible && current == i ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    if (!count && !modern) ::ShowWindow(m_hWnd, SW_HIDE);
    else if (count && !(::GetWindowLongW(m_hWnd, GWL_STYLE) & WS_VISIBLE))
        ::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
    if (m_toolbar.m_hWnd) {
        ::ShowWindow(m_toolbar.m_hWnd, modern ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (modern) {
            ::SetWindowPos(m_toolbar.m_hWnd, nullptr, bounds.left, bounds.bottom - toolbarHeight,
                           bounds.right - bounds.left, toolbarHeight, SWP_NOZORDER | SWP_NOACTIVATE);
            impl__RebuildToolBar_CMFCOutlookBarTabCtrl__IEAAXXZ(this);
        }
    }
    ::InvalidateRect(m_hWnd, nullptr, FALSE);
}

void OutlookBarTabCtrl::DrawTab(HDC dc, int index, BOOL highlight) const {
    const auto* tab = GetTabInfo(index);
    if (!dc || !tab || !tab->m_bVisible || tab->m_rect.IsRectEmpty()) return;
    const auto old = ::SaveDC(dc);
    RECT bounds = *static_cast<const RECT*>(tab->m_rect);
    const bool selected = index == GetActiveTab();
    const bool pressed = m_iPressed == index && highlight;
    const int background = selected || pressed ? COLOR_HIGHLIGHT : highlight ? COLOR_3DLIGHT : COLOR_BTNFACE;
    const COLORREF face = tab->m_clrBack == CLR_NONE ? ::GetSysColor(background) : tab->m_clrBack;
    ::SetDCBrushColor(dc, face);
    ::FillRect(dc, &bounds, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
    ::DrawEdge(dc, &bounds, pressed ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT | BF_ADJUST | BF_SOFT);
    ::InflateRect(&bounds, -4, 0);
    if (pressed) ::OffsetRect(&bounds, 1, 1);

    const auto images = GetImageListHandle();
    int width = m_sizeImage.cx, height = m_sizeImage.cy;
    if (images) ::ImageList_GetIconSize(images, &width, &height);
    if (width <= 0 || height <= 0) width = height = 16;
    const int top = (bounds.top + bounds.bottom - height) / 2;
    if (tab->m_hIcon) {
        ::DrawIconEx(dc, bounds.left, top, tab->m_hIcon, width, height, 0, nullptr, DI_NORMAL);
        bounds.left += width + 5;
    } else if (images && tab->m_uiIcon != UINT(-1)) {
        ::ImageList_Draw(images, tab->m_uiIcon, dc, bounds.left, top, ILD_TRANSPARENT);
        bounds.left += width + 5;
    }
    if (!tab->m_bIconOnly) {
        ::SetBkMode(dc, TRANSPARENT);
        const auto color = selected || pressed ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT;
        ::SetTextColor(dc, tab->m_clrText == CLR_NONE ? ::GetSysColor(color) : tab->m_clrText);
        UINT align = Mode2003() ? DT_LEFT : m_nPageButtonTextAlign == TA_CENTER ? DT_CENTER :
                     m_nPageButtonTextAlign == TA_RIGHT ? DT_RIGHT : DT_LEFT;
        ::DrawTextW(dc, tab->m_strText, -1, &bounds, align | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    if (old) ::RestoreDC(dc, old);
}

void OutlookBarTabCtrl::Paint(HDC dc) const {
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    const int saved = ::SaveDC(dc);
    ::FillRect(dc, &bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    ::SelectObject(dc, ::GetStockObject(DEFAULT_GUI_FONT));
    for (int i = 0; i < GetTabsCount(); ++i) DrawTab(dc, i, i == m_iHighlighted);
    if (!m_rcCaption.IsRectEmpty()) {
        auto* tab = GetTabInfo(GetActiveTab());
        RECT caption = *static_cast<const RECT*>(m_rcCaption);
        ::FillRect(dc, &caption, ::GetSysColorBrush(COLOR_ACTIVECAPTION));
        ::InflateRect(&caption, -5, 0);
        ::SetBkMode(dc, TRANSPARENT);
        ::SetTextColor(dc, ::GetSysColor(COLOR_CAPTIONTEXT));
        if (tab) ::DrawTextW(dc, tab->m_strText, -1, &caption, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    if (!m_rcScrollButtons.IsRectEmpty()) {
        RECT splitter = *static_cast<const RECT*>(m_rcScrollButtons);
        ::DrawEdge(dc, &splitter, EDGE_RAISED, BF_TOP | BF_BOTTOM | BF_SOFT);
    }
    if (saved) ::RestoreDC(dc, saved);
}

DROPEFFECT OutlookBarTabCtrl::OnDragEnter(COleDataObject* data, DWORD keys, CPoint point) {
    return OnDragOver(data, keys, point);
}

DROPEFFECT OutlookBarTabCtrl::OnDragOver(COleDataObject* data, DWORD keys, CPoint point) {
    if (!data) return DROPEFFECT_NONE;
    std::unique_ptr<CMFCToolBarButton> button(CMFCToolBarButton::CreateFromOleData(data));
    if (!button || !button->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ()))
        return DROPEFFECT_NONE;
    int index = HitTab(point);
    if (index < 0) return DROPEFFECT_NONE;
    impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(this, index);
    return keys & MK_CONTROL ? DROPEFFECT_COPY : DROPEFFECT_MOVE;
}

BOOL OutlookBarTabCtrl::OnCommand(WPARAM wp, LPARAM lp) {
    const HWND from = reinterpret_cast<HWND>(lp);
    if (from && (from == m_up.m_hWnd || from == m_down.m_hWnd)) {
        auto* page = impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(this, GetActiveTab());
        if (page && page->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ())) {
            if (from == m_up.m_hWnd) impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(page);
            else impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(page);
        }
        if (!::IsWindowEnabled(from)) ::SetFocus(m_hWnd);
        return TRUE;
    }
    const auto command = LOWORD(wp);
    if (command >= 0xf200 && command <= 0xf202) {
        impl__OnToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXI_Z(this, command);
        return TRUE;
    }
    if (command >= 0xf203 && command - 0xf203 < m_toolbar.GetCount()) {
        return impl__OnSendCommand_CMFCOutlookBarToolBar__UEAAHPEBVCMFCToolBarButton___Z(
            &m_toolbar, m_toolbar.GetButton(command - 0xf203));
    }
    return impl__OnCommand_CWnd__MEAAH_K_J_Z(this, wp, lp);
}

LRESULT OutlookBarTabCtrl::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    const CPoint point(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
    switch (message) {
    case WM_CREATE:
        return impl__OnCreate_CMFCOutlookBarTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
            this, reinterpret_cast<CREATESTRUCTW*>(lp));
    case WM_ERASEBKGND:
        return TRUE;
    case WM_PAINT:
        impl__OnPaint_CMFCOutlookBarTabCtrl__IEAAXXZ(this);
        return 0;
    case WM_PRINTCLIENT:
        if (wp) Paint(reinterpret_cast<HDC>(wp));
        return 0;
    case WM_SIZE:
        impl__OnSize_CMFCOutlookBarTabCtrl__IEAAXIHH_Z(this, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp));
        return 0;
    case WM_CANCELMODE:
        impl__OnCancelMode_CMFCOutlookBarTabCtrl__IEAAXXZ(this);
        return 0;
    case WM_SETCURSOR:
        return impl__OnSetCursor_CMFCOutlookBarTabCtrl__IEAAHPEAVCWnd__II_Z(
            this, reinterpret_cast<void*>(wp), LOWORD(lp), HIWORD(lp));
    case WM_LBUTTONDOWN:
        impl__OnLButtonDown_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), point);
        return 0;
    case WM_LBUTTONUP:
        impl__OnLButtonUp_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), point);
        return 0;
    case WM_MOUSEMOVE:
        impl__OnMouseMove_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), point);
        return 0;
    case WM_MOUSELEAVE:
        m_iHighlighted = -1;
        ::InvalidateRect(m_hWnd, nullptr, FALSE);
        return 0;
    case WM_COMMAND:
        if (OnCommand(wp, lp)) return TRUE;
        return Default();
    }
    return CMFCBaseTabCtrl::WindowProc(message, wp, lp);
}
