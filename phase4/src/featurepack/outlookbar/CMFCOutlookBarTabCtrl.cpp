// CMFCOutlookBarTabCtrl — OpenMFC implementation.
#define OPENMFC_APPCORE_IMPL

#include "OutlookBar.h"
#include "detail/CMFCOutlookBarTabCtrlSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/DockingState.h"

#include <algorithm>
#include <memory>
#include <vector>
#include <windowsx.h>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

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

extern "C" void MS_ABI impl__RecalcLayout_CMFCOutlookBarTabCtrl__UEAAXXZ(void*);
extern "C" void* MS_ABI impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(void*);

namespace {
// Commands of the menu that the last toolbar button opens
constexpr UINT showMoreButtons = 0xf200;
constexpr UINT showFewerButtons = 0xf201;
constexpr UINT showOptions = 0xf202;

// First command of the toolbar buttons, one for each page without a page button
constexpr UINT firstPageCommand = 0xf203;

int CaptionHeight() { return TextHeight() + 5; }

// Adds an icon, an image of a list or an empty image.
void AddToolbarImage(CMFCToolBarImages& images, SIZE size, HICON icon, HIMAGELIST list, int index) {
    HICON copy = nullptr;
    if (!icon && list && index >= 0) copy = ::ImageList_GetIcon(list, index, ILD_NORMAL);
    if (!icon && !copy) {
        const std::vector<BYTE> transparent((size.cx + 15) / 16 * 2 * size.cy, 0xff), black(transparent.size());
        copy = ::CreateIcon(AfxGetInstanceHandle(), size.cx, size.cy, 1, 1, transparent.data(), black.data());
    }
    images.AddIcon(icon ? icon : copy, FALSE);
    if (copy) ::DestroyIcon(copy);
}

void Recalculate(OutlookBarTabCtrl& tabs) {
    openmfc::detail::Virtual<99>(impl__RecalcLayout_CMFCOutlookBarTabCtrl__UEAAXXZ)(static_cast<void*>(&tabs));
}

// Ends dragging the splitter above the page buttons.
void StopTracking(OutlookBarTabCtrl& tabs) {
    if (!tabs.m_bScrollButtonPressed) return;
    ::ReleaseCapture();
    tabs.m_bScrollButtonPressed = FALSE;
}
}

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
// Symbol: ?CanShowFewerPageButtons@CMFCOutlookBarTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__CanShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(
    const void* pThis)
{
    return pThis && static_cast<const OutlookBarTabCtrl*>(pThis)->m_nPageButtonsVisible > 0;
}
// Symbol: ?CanShowMorePageButtons@CMFCOutlookBarTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__CanShowMorePageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ(
    const void* pThis)
{
    const auto* tabs = static_cast<const OutlookBarTabCtrl*>(pThis);
    return tabs && tabs->m_nPageButtonsVisible < tabs->m_nPageButtonsTotal;
}
// Symbol: ?Create@CMFCOutlookBarTabCtrl@@UEAAHAEBVCRect@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z(
    void* pThis, const RECT& rect, CWnd* pParentWnd, unsigned int nID)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs || !pParentWnd || !tabs->CWnd::Create(nullptr, L"", 0x56000000, rect, pParentWnd, nID))
        return FALSE;
    tabs->m_bHighLightTabs = TRUE;
    Recalculate(*tabs);
    return TRUE;
}
// Symbol: ?CreateObject@CMFCOutlookBarTabCtrl@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ(void)
{
    auto* tabs = new (std::nothrow) OutlookBarTabCtrl;
    const openmfc::detail::tables::InstallOnReturn installTable(tabs, openmfc::detail::tables::of::CMFCOutlookBarTabCtrl);
    return tabs;
}
// Symbol: ?DrawTabButton@CMFCOutlookBarTabCtrl@@IEAAXAEAVCDC@@HH@Z
extern "C" void MS_ABI impl__DrawTabButton_CMFCOutlookBarTabCtrl__IEAAXAEAVCDC__HH_Z(
    void* pThis, void* pDC, int nIndex, int bHighlight)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (tabs && pDC) tabs->DrawTab(static_cast<CDC*>(pDC)->GetSafeHdc(), nIndex, bHighlight);
}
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
    if (old != tabs->m_bEnableScrollButtons) Recalculate(*tabs);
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
// Symbol: ?GetTabNumberToDetach@CMFCOutlookBarTabCtrl@@MEBAHH@Z
extern "C" int MS_ABI impl__GetTabNumberToDetach_CMFCOutlookBarTabCtrl__MEBAHH_Z(
    const void* pThis, int nIndex)
{
    return nIndex == -1 && pThis ? static_cast<const OutlookBarTabCtrl*>(pThis)->m_iPressed : nIndex;
}
// Symbol: ?IsMode2003@CMFCOutlookBarTabCtrl@@QEBAHXZ
extern "C" int MS_ABI impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(const void* pThis)
{
    const auto* tabs = static_cast<const CWnd*>(pThis);
    if (!tabs || !tabs->m_hWnd) return FALSE;
    const auto* parent = static_cast<const CWnd*>(CWnd::FromHandlePermanent(::GetParent(tabs->m_hWnd)));
    return parent && parent->IsKindOf(impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ()) &&
           static_cast<const OutlookBar*>(parent)->IsMode2003();
}
// Symbol: ?IsPtInTabArea@CMFCOutlookBarTabCtrl@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__IsPtInTabArea_CMFCOutlookBarTabCtrl__UEBAHVCPoint___Z(
    const void* pThis, CPoint point)
{
    if (!pThis) return FALSE;
    CRect top, bottom;
    openmfc::detail::Virtual<92>(impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z)(pThis, top, bottom);
    return ::PtInRect(top, point) || ::PtInRect(bottom, point);
}
// Symbol: ?IsTabDetachable@CMFCOutlookBarTabCtrl@@UEBAHH@Z
extern "C" int MS_ABI impl__IsTabDetachable_CMFCOutlookBarTabCtrl__UEBAHH_Z(
    const void* pThis, int nIndex)
{
    const auto* tabs = static_cast<const OutlookBarTabCtrl*>(pThis);
    return tabs && !tabs->Mode2003() && impl__IsTabDetachable_CMFCBaseTabCtrl__UEBAHH_Z(tabs, nIndex);
}
// Symbol: ?OnCancelMode@CMFCOutlookBarTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCOutlookBarTabCtrl__IEAAXXZ(void* pThis)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ(tabs);
    StopTracking(*tabs);
}
// Symbol: ?OnChangeTabs@CMFCOutlookBarTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnChangeTabs_CMFCOutlookBarTabCtrl__UEAAXXZ(void* pThis)
{
    // The next layout shows a button for every page again.
    if (pThis) static_cast<OutlookBarTabCtrl*>(pThis)->m_nPageButtonsVisible = -1;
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
    bar.SetPaneStyle(bar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_BORDER_ANY));
    tabs->m_nTabsHeight = (std::max)(CaptionHeight(), static_cast<int>(tabs->GetImageSize().cy) + 7);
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
// Symbol: ?OnEraseBkgnd@CMFCOutlookBarTabCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCOutlookBarTabCtrl__IEAAHPEAVCDC___Z(
    void* pThis, void* /*pDC*/)
{
    (void)pThis;
    return TRUE;
}
// Symbol: ?OnLButtonDown@CMFCOutlookBarTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, CPoint point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    if (!::PtInRect(tabs->m_rcScrollButtons, point)) {
        impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(tabs, nFlags, point);
        return;
    }
    tabs->m_bScrollButtonPressed = TRUE;
    ::SetCapture(tabs->m_hWnd);
}
// Symbol: ?OnLButtonUp@CMFCOutlookBarTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, CPoint point)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    StopTracking(*tabs);
    impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(tabs, nFlags, point);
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
// Symbol: ?OnSetCursor@CMFCOutlookBarTabCtrl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCOutlookBarTabCtrl__IEAAHPEAVCWnd__II_Z(
    void* pThis, void* /*pWnd*/, unsigned int /*nHitTest*/, unsigned int /*nMessage*/)
{
    auto* tabs = static_cast<CMFCBaseTabCtrl*>(pThis);
    if (!tabs) return FALSE;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    ::ScreenToClient(tabs->m_hWnd, &cursor);
    CPoint point(cursor);
    if (::PtInRect(static_cast<OutlookBarTabCtrl*>(tabs)->m_rcScrollButtons, point)) {
        ::SetCursor(::LoadCursorW(nullptr, IDC_SIZENS));
        return TRUE;
    }
    if (tabs->GetTabFromPoint(point) >= 0) {
        ::SetCursor(static_cast<HCURSOR>(impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(
            impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)));
        return TRUE;
    }
    return static_cast<BOOL>(impl__Default_CWnd__IEAA_JXZ(tabs));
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
    if (pThis) OpenMfcShowOutlookOptions(static_cast<CMFCBaseTabCtrl*>(pThis));
}
// Symbol: ?OnSize@CMFCOutlookBarTabCtrl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCOutlookBarTabCtrl__IEAAXIHH_Z(
    void* pThis, unsigned int /*nType*/, int /*cx*/, int /*cy*/)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    Recalculate(*static_cast<OutlookBarTabCtrl*>(pThis));
}
// Symbol: ?OnToolbarCommand@CMFCOutlookBarTabCtrl@@IEAAXI@Z
extern "C" void MS_ABI impl__OnToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXI_Z(
    void* pThis, unsigned int uiCmd)
{
    if (!pThis) return;
    switch (uiCmd) {
    case showMoreButtons:
        openmfc::detail::Virtual<184>(impl__OnShowMorePageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ)(pThis);
        break;
    case showFewerButtons:
        openmfc::detail::Virtual<185>(impl__OnShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEAAXXZ)(pThis);
        break;
    case showOptions:
        openmfc::detail::Virtual<188>(impl__OnShowOptions_CMFCOutlookBarTabCtrl__UEAAXXZ)(pThis);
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
        commands.push_back(firstPageCommand + static_cast<UINT>(commands.size()));
    }
    if (!bar.SetButtons(commands.data(), static_cast<int>(commands.size()), TRUE)) return;
    bar.EnableCustomizeButton(TRUE, -1, L"Toolbar Options", FALSE);
    const HIMAGELIST toolbarImages = tabs->m_toolbarImages.GetSafeHandle();
    const HIMAGELIST images = toolbarImages ? toolbarImages : tabs->GetImageListHandle();
    CSize size = toolbarImages ? tabs->m_sizeToolbarImage : tabs->GetImageSize();
    if (!size.cx || !size.cy) size = CSize(16, 16);
    impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(&bar, SIZE{size.cx + 6, size.cy + 14}, size, TRUE);
    if (bar.m_hWnd) ::SendMessageW(bar.m_hWnd, TB_SETIMAGELIST, 0, reinterpret_cast<LPARAM>(images));

    // The toolbar has a copy of each image in the order of its buttons. The
    // window draws from the image list of the tabs.
    bar.m_ImagesLocked.Clear();
    bar.m_ImagesLocked.SetImageSize(size);
    for (int i = 0; i < static_cast<int>(commands.size()); ++i) {
        auto* button = bar.GetButton(i);
        const auto* info = tabs->GetTabInfo(bar.buttonTabs.Lookup(i));
        if (!button || !info) continue;
        const int image = images && info->m_uiIcon != UINT(-1) ? static_cast<int>(info->m_uiIcon) : I_IMAGENONE;
        AddToolbarImage(bar.m_ImagesLocked, size, toolbarImages ? nullptr : info->m_hIcon, images, image);
        button->m_strText = info->m_strText;
        button->m_iImage = i;
        button->m_bLocked = TRUE;
        button->m_pWndParent = &bar;
        if (bar.m_hWnd) ::SendMessageW(bar.m_hWnd, TB_CHANGEBITMAP, button->m_nID, image);
    }
    openmfc::detail::Virtual<147>(impl__OnUpdateCmdUI_CMFCOutlookBarToolBar__UEAAXPEAVCFrameWnd__H_Z)(&bar, nullptr, FALSE);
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
    Recalculate(*tabs);
}
// Symbol: ?SetPageButtonTextAlign@CMFCOutlookBarTabCtrl@@QEAAXIH@Z
extern "C" void MS_ABI impl__SetPageButtonTextAlign_CMFCOutlookBarTabCtrl__QEAAXIH_Z(
    void* pThis, unsigned int nAlign, int bRedraw)
{
    auto* tabs = static_cast<OutlookBarTabCtrl*>(pThis);
    if (!tabs) return;
    tabs->m_nPageButtonTextAlign = nAlign;
    if (bRedraw && tabs->m_hWnd) ::RedrawWindow(tabs->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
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
    if (success) Recalculate(*tabs);
    return success;
}
// Symbol: ??0CMFCOutlookBarTabCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarTabCtrl__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCOutlookBarTabCtrl);
    return pThis ? ::new(pThis) OutlookBarTabCtrl : nullptr;
}
// Symbol: ??1CMFCOutlookBarTabCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarTabCtrl__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<OutlookBarTabCtrl*>(pThis)->OutlookBarTabCtrl::~OutlookBarTabCtrl();
}
// Symbol: ?OnUpdateToolbarCommand@CMFCOutlookBarTabCtrl@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXPEAVCCmdUI___Z(void* pThis, CCmdUI* ui) {
    if (!pThis || !ui) return;
    if (ui->m_nID == showMoreButtons) ui->Enable(openmfc::detail::Virtual<186>(impl__CanShowMorePageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ)(pThis));
    if (ui->m_nID == showFewerButtons) ui->Enable(openmfc::detail::Virtual<187>(impl__CanShowFewerPageButtons_CMFCOutlookBarTabCtrl__UEBAHXZ)(pThis));
}

void OpenMfcRefreshOutlookTabs(CMFCBaseTabCtrl* tabs, bool changed) {
    if (!tabs->IsKindOf(impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ())) return;
    if (changed) openmfc::detail::Virtual<157>(impl__OnChangeTabs_CMFCOutlookBarTabCtrl__UEAAXXZ)(tabs);
    Recalculate(*static_cast<OutlookBarTabCtrl*>(tabs));
}

BOOL OutlookBarTabCtrl::Mode2003() const {
    return impl__IsMode2003_CMFCOutlookBarTabCtrl__QEBAHXZ(this);
}

int OutlookBarTabCtrl::VisibleCount() const {
    return openmfc::detail::Virtual<107>(impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ)(this);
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
    Recalculate(*this);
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
        toolbarHeight = (size.cy > 0 ? size.cy : 16) + static_cast<int>(12 * ImageScale());
        if (m_nPageButtonsVisible < 0 || m_nPageButtonsVisible > count) m_nPageButtonsVisible = count;
        const int room = bounds.bottom - bounds.top - height - toolbarHeight;
        m_nPageButtonsTotal = (std::min)(count, (std::max)(0, room / (2 * height)));
        const int shown = (std::min)(m_nPageButtonsTotal, m_nPageButtonsVisible);
        y = bounds.bottom - toolbarHeight - shown * height;
        m_rcCaption = CRect(bounds.left, bounds.top + 3, bounds.right, bounds.top + 3 + CaptionHeight());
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
    openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z)(this, index);
    return keys & MK_CONTROL ? DROPEFFECT_COPY : DROPEFFECT_MOVE;
}

BOOL OutlookBarTabCtrl::OnCommand(WPARAM wp, LPARAM lp) {
    const HWND from = reinterpret_cast<HWND>(lp);
    if (from && (from == m_up.m_hWnd || from == m_down.m_hWnd)) {
        auto* page = openmfc::detail::Virtual<111>(impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z)(this, GetActiveTab());
        if (page && page->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ())) {
            if (from == m_up.m_hWnd) impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(page);
            else impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(page);
        }
        if (!::IsWindowEnabled(from)) ::SetFocus(m_hWnd);
        return TRUE;
    }
    const auto command = LOWORD(wp);
    if (from && from == m_toolbar.m_hWnd && command >= firstPageCommand && command - firstPageCommand < m_toolbar.GetCount()) {
        return openmfc::detail::Virtual<252>(impl__OnSendCommand_CMFCOutlookBarToolBar__UEAAHPEBVCMFCToolBarButton___Z)(
            &m_toolbar, m_toolbar.GetButton(command - firstPageCommand));
    }
    return impl__OnCommand_CWnd__MEAAH_K_J_Z(this, wp, lp);
}

LRESULT OutlookBarTabCtrl::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_PRINTCLIENT) {
        if (wp) Paint(reinterpret_cast<HDC>(wp));
        return 0;
    }
    if (message == WM_MOUSELEAVE) {
        m_iHighlighted = -1;
        ::InvalidateRect(m_hWnd, nullptr, FALSE);
        return 0;
    }
    return CMFCBaseTabCtrl::WindowProc(message, wp, lp);
}
