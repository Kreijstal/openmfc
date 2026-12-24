// CMFCTabCtrl — OpenMFC implementation.
// Sources: global_mfc-feature-8_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include <windowsx.h>
#include "detail/Mfc07MsgmapSupport.h"

#include <windows.h>

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include "detail/VirtualCall.h"
#include "TabLayout.h"

using openmfc::detail::tabs::Global;
using openmfc::detail::tabs::MembersAt;
using openmfc::detail::tabs::TabAccess;

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

//------------------------------------------------------------------------------
// Base-class message handlers / helpers defined in sibling translation units.
//------------------------------------------------------------------------------
extern "C" int MS_ABI impl__OnCommand_CWnd__MEAAH_K_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(
    CWnd* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" CWnd* MS_ABI impl__GetActiveWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__XZ(
    const CMFCBaseTabCtrl* pThis);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSettingChange_CWnd__IEAAXIPEB_W_Z(
    CWnd* pThis, unsigned int uFlags, const wchar_t* lpszSection);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCBaseTabCtrl__IEAAXXZ(
    CMFCBaseTabCtrl* pThis);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCBaseTabCtrl__UEAAHPEAUtagMSG___Z(
    CMFCBaseTabCtrl* pThis, MSG* pMsg);
extern "C" int MS_ABI impl__SetImageList_CMFCBaseTabCtrl__UEAAHIHK_Z(
    CMFCBaseTabCtrl* pThis, unsigned int nBitmapID, int cx, unsigned long clrTransparent);
extern "C" int MS_ABI impl__SetImageList_CMFCBaseTabCtrl__UEAAHPEAU_IMAGELIST___Z(
    CMFCBaseTabCtrl* pThis, HIMAGELIST hImageList);
extern "C" int MS_ABI impl__GetTabFromPoint_CMFCBaseTabCtrl__UEBAHAEAVCPoint___Z(const CMFCBaseTabCtrl*, CPoint&);
extern "C" UINT impl__AFX_WM_CHANGING_ACTIVE_TAB__3IA;
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;
extern "C" UINT impl__AFX_WM_ON_DRAGCOMPLETE__3IA;                       // core/runtime/Globals.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);  // core/window/CWnd.cpp
extern "C" int MS_ABI impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(const CMFCBaseTabCtrl* pThis);
extern "C" void MS_ABI impl__SwapTabs_CMFCBaseTabCtrl__UEAAXHH_Z(CMFCBaseTabCtrl* pThis, int iTab1, int iTab2);
extern "C" BOOL MS_ABI impl__GetScrollInfo_CWnd__QEAAHHPEAUtagSCROLLINFO__I_Z(
    CWnd* self, int bar, SCROLLINFO* info, UINT mask);                    // core/window/CWndScrolling.cpp
extern "C" void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
    void* pThis, int nImageId, int nState, int nStateDisabled);           // featurepack/controls/CMFCButton.cpp
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
    CToolTipCtrl** ppToolTip, CWnd* parent, unsigned int type);           // featurepack/customize/CTooltipManager.cpp
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(
    CToolTipCtrl** ppToolTip);                                            // featurepack/customize/CTooltipManager.cpp
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, const wchar_t* lpszText, const RECT* lpRectTool,
    unsigned __int64 nIDTool);                                            // core/controls/Thunks.cpp
extern "C" unsigned int MS_ABI impl__TrackPopupMenu_CContextMenuManager__UEAAIPEAUHMENU____HHPEAVCWnd__H_Z(
    CContextMenuManager* pThis, HMENU hMenu, int x, int y, CWnd* pWndOwner, int bRightAlign);  // featurepack/menu/CContextMenuManager.cpp
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" UINT impl__AFX_WM_ON_HSCROLL__3IA;
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern "C" UINT impl__AFX_WM_GETDRAGBOUNDS__3IA;
extern "C" UINT impl__AFX_WM_ON_TABGROUPMOUSEMOVE__3IA;
extern "C" UINT impl__AFX_WM_ON_CANCELTABMOVE__3IA;
extern "C" UINT impl__AFX_WM_ON_MOVETABCOMPLETE__3IA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);                     // detail/MemcoreSupport.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();        // detail/MfcExceptionsSupport.cpp

extern "C" CSize* impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(CMFCButton*, int);
extern "C" void impl__OnDrawBorder_CMFCTabButton__EEAAXPEAVCDC__AEAVCRect__I_Z(CMFCButton*, CDC*, CRect*, UINT);
extern "C" void impl__OnFillBackground_CMFCTabButton__EEAAXPEAVCDC__AEBVCRect___Z(CMFCButton*, CDC*, const CRect*);

// Exports of this file used before their definitions.
extern "C" void impl__ReposButtons_CMFCTabCtrl__IEAAXVCPoint__VCSize__HH_Z(CMFCTabCtrl*, CPoint, CSize, int, int);
extern "C" void MS_ABI impl__DrawResizeDragRect_CMFCTabCtrl__MEAAXAEAVCRect__0_Z(
    CMFCTabCtrl* pThis, CRect& rectNew, CRect& rectLast);
extern "C" void MS_ABI impl__HideActiveWindowHorzScrollBar_CMFCTabCtrl__QEAAXXZ(CMFCTabCtrl* pThis);
extern "C" void MS_ABI impl__AdjustTabs_CMFCTabCtrl__MEAAXXZ(CMFCTabCtrl* pThis);
extern "C" int MS_ABI impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(CMFCTabCtrl* pThis, int iTab);
extern "C" int MS_ABI impl__SynchronizeScrollBar_CMFCTabCtrl__QEAAHPEAUtagSCROLLINFO___Z(
    CMFCTabCtrl* pThis, SCROLLINFO* pScrollInfo);
extern "C" void MS_ABI impl__UpdateScrollButtonsState_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis);

//=============================================================================
// Symbol: ?DrawResizeDragRect@CMFCTabCtrl@@MEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__DrawResizeDragRect_CMFCTabCtrl__MEAAXAEAVCRect__0_Z(
    CMFCTabCtrl* pThis, CRect& next, CRect& previous)
{
    if (pThis) pThis->CMFCTabCtrl::DrawResizeDragRect(next, previous);
}
// Symbol: ?EnableActiveTabCloseButton@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableActiveTabCloseButton_CMFCTabCtrl__QEAAXH_Z(
    CMFCTabCtrl* pThis, BOOL enable)
{
    if (pThis) pThis->EnableActiveTabCloseButton(enable);
}
// Symbol: ?EnableInPlaceEdit@CMFCTabCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__EnableInPlaceEdit_CMFCTabCtrl__UEAAXH_Z(CMFCTabCtrl* pThis, BOOL enable)
{
    if (pThis) pThis->CMFCTabCtrl::EnableInPlaceEdit(enable);
}
// Symbol: ?EnableTabDocumentsMenu@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTabDocumentsMenu_CMFCTabCtrl__QEAAXH_Z(
    CMFCTabCtrl* pThis, BOOL enable)
{
    if (pThis) pThis->EnableTabDocumentsMenu(enable);
}
// Symbol: ?EnsureVisible@CMFCTabCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__EnsureVisible_CMFCTabCtrl__UEAAHH_Z(CMFCTabCtrl* pThis, int index)
{
    return pThis && pThis->CMFCTabCtrl::EnsureVisible(index);
}
// Symbol: ?FindTargetWnd@CMFCTabCtrl@@MEAAPEAVCWnd@@AEBVCPoint@@@Z
extern "C" CWnd* MS_ABI impl__FindTargetWnd_CMFCTabCtrl__MEAAPEAVCWnd__AEBVCPoint___Z(
    CMFCTabCtrl* pThis, const CPoint& point)
{
    const auto* state = pThis ? FindTabCtrlState(pThis) : nullptr;
    if (!state || !pThis->m_hWnd || point.y < state->strip.Height()) return nullptr;
    if (std::any_of(state->tabs.begin(), state->tabs.end(),
            [&point](const TabEntry& tab) { return tab.visible && ::PtInRect(tab.rect, point); }))
        return nullptr;
    const HWND parent = ::GetParent(pThis->m_hWnd);
    return parent ? CWnd::FromHandle(parent) : nullptr;
}
// Symbol: ?GetTabFromPoint@CMFCTabCtrl@@UEBAHAEAVCPoint@@@Z
extern "C" int MS_ABI impl__GetTabFromPoint_CMFCTabCtrl__UEBAHAEAVCPoint___Z(
    const CMFCTabCtrl* pThis, CPoint& point)
{
    // Tabs that are scrolled out are not hit.
    if (!pThis || !::PtInRect(TabAccess::Of(*pThis).Strip().tabs, point)) return -1;
    return impl__GetTabFromPoint_CMFCBaseTabCtrl__UEBAHAEAVCPoint___Z(pThis, point);
}
// Symbol: ?HideActiveWindowHorzScrollBar@CMFCTabCtrl@@QEAAXXZ
extern "C" void MS_ABI impl__HideActiveWindowHorzScrollBar_CMFCTabCtrl__QEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) pThis->HideActiveWindowHorzScrollBar();
}
// Symbol: ?HideNoTabs@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__HideNoTabs_CMFCTabCtrl__QEAAXH_Z(
    CMFCTabCtrl* pThis, int bHide)
{
    if (!pThis) return;
    auto& hide = TabAccess::Of(*pThis).Frame().hideNoTabs;
    if (hide == bHide) return;
    hide = EnsureTabCtrlState(pThis).hideNoTabs = bHide;
    pThis->RecalcLayout();
}
// Symbol: ?HideSingleTab@CMFCTabCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__HideSingleTab_CMFCTabCtrl__UEAAXH_Z(
    CMFCTabCtrl* pThis, int bHide)
{
    if (pThis) pThis->CMFCBaseTabCtrl::HideSingleTab(bHide);
}
extern "C" CRuntimeClass* impl__GetThisClass_CMDIClientAreaWnd__SAPEAUCRuntimeClass__XZ();
extern "C" int impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCBaseTabCtrl*, CREATESTRUCTW*);
extern "C" void impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);

// Symbol: ?IsMDITabGroup@CMFCTabCtrl@@UEBAHXZ
extern "C" int MS_ABI impl__IsMDITabGroup_CMFCTabCtrl__UEBAHXZ(
    const CMFCTabCtrl* pThis)
{
    if (!pThis || !pThis->m_hWnd) return FALSE;
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pThis->m_hWnd)));
    return parent && parent->IsKindOf(impl__GetThisClass_CMDIClientAreaWnd__SAPEAUCRuntimeClass__XZ());
}
// Symbol: ?IsPtInTabArea@CMFCTabCtrl@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__IsPtInTabArea_CMFCTabCtrl__UEBAHVCPoint___Z(
    const CMFCTabCtrl* pThis, CPoint point)
{
    const auto* state = pThis ? FindTabCtrlState(pThis) : nullptr;
    return state && ::PtInRect(state->strip, point);
}
namespace {
constexpr UINT tabTooltipType = 0x0004;

void SetTabStyleFlags(CMFCTabCtrl& tabs, int style, bool creating) {
    auto& access = TabAccess::Of(tabs);
    const bool sharedScroll = style == CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL;
    access.m_bFlat = style == CMFCTabCtrl::STYLE_FLAT || (creating && sharedScroll);
    access.m_bIsOneNoteStyle = style == CMFCTabCtrl::STYLE_3D_ONENOTE;
    access.m_bIsVS2005Style = style == CMFCTabCtrl::STYLE_3D_VS2005;
    access.m_bLeftRightRounded = style == CMFCTabCtrl::STYLE_3D_ROUNDED || style == CMFCTabCtrl::STYLE_3D_ROUNDED_SCROLL;
    access.m_bHighLightTabs = access.m_bIsOneNoteStyle;
    if (creating) {
        access.m_bSharedScroll = sharedScroll;
        access.m_bScroll = access.m_bFlat || access.Slanted() ||
            style == CMFCTabCtrl::STYLE_3D_SCROLLED || style == CMFCTabCtrl::STYLE_3D_ROUNDED_SCROLL;
    }
}
}

// Symbol: ?ModifyTabStyle@CMFCTabCtrl@@QEAAHW4Style@1@@Z
extern "C" int MS_ABI impl__ModifyTabStyle_CMFCTabCtrl__QEAAHW4Style_1__Z(
    CMFCTabCtrl* pThis, int style)
{
    if (!pThis) return FALSE;
    SetTabStyleFlags(*pThis, style, false);
    static_cast<CMFCBaseTabCtrl*>(pThis)->SetTabsHeight();
    impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(pThis);
    return TRUE;
}
// Symbol: ?MoveTab@CMFCTabCtrl@@UEAAXHH@Z
extern "C" void MS_ABI impl__MoveTab_CMFCTabCtrl__UEAAXHH_Z(CMFCTabCtrl* pThis, int from, int to)
{
    if (pThis) pThis->CMFCTabCtrl::MoveTab(from, to);
}
// Symbol: ?OnCancelMode@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) pThis->OnCancelMode();
}
// Symbol: ?OnCommand@CMFCTabCtrl@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCTabCtrl__MEAAH_K_J_Z(
    CMFCTabCtrl* pThis, unsigned long long wParam, long long lParam)
{
    if (!pThis) return FALSE;
    if (lParam && pThis->HandleTabCommand(reinterpret_cast<HWND>(lParam))) return TRUE;
    return impl__OnCommand_CWnd__MEAAH_K_J_Z(pThis, wParam, lParam);
}
// Symbol: ?OnCreate@CMFCTabCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCTabCtrl* pThis, CREATESTRUCTW* create)
{
    if (!pThis || impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, create) == -1)
        return -1;
    return pThis->InitializeTabControls() ? 0 : -1;
}
// Symbol: ?OnDestroy@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis)
{
    if (!pThis) return;
    pThis->DestroyTabControls();
    pThis->DestroyTabWindow();
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnDragEnter@CMFCTabCtrl@@UEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI
impl__OnDragEnter_CMFCTabCtrl__UEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCTabCtrl* pThis, COleDataObject* data, unsigned long keys, CPoint point)
{
    return pThis ? pThis->CMFCTabCtrl::OnDragEnter(data, keys, point) : DROPEFFECT_NONE;
}
// Symbol: ?OnDragOver@CMFCTabCtrl@@UEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI
impl__OnDragOver_CMFCTabCtrl__UEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCTabCtrl*, COleDataObject*, unsigned long, CPoint)
{
    return DROPEFFECT_NONE;   // the tabs take nothing by themselves
}
// Symbol: ?OnDraw@CMFCTabCtrl@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCTabCtrl__UEAAXPEAVCDC___Z(
    CMFCTabCtrl* pThis, CDC* pDC)
{
    if (pThis) pThis->DrawTabs(pDC);
}
// Symbol: ?OnEraseBkgnd@CMFCTabCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCTabCtrl__IEAAHPEAVCDC___Z(CMFCTabCtrl*, CDC*)
{
    return TRUE;   // OnPaint draws everything
}
// Symbol: ?OnHScroll@CMFCTabCtrl@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnHScroll_CMFCTabCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCTabCtrl* pThis, UINT code, UINT position, CScrollBar* source)
{
    if (pThis) pThis->OnHScroll(code, position, source);
}
// Symbol: ?OnLButtonDblClk@CMFCTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCTabCtrl__IEAAXIVCPoint___Z(
    CMFCTabCtrl* pThis, UINT flags, CPoint point)
{
    if (pThis) pThis->OnLButtonDblClk(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCTabCtrl__IEAAXIVCPoint___Z(
    CMFCTabCtrl* pThis, UINT flags, CPoint point)
{
    if (pThis) pThis->OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCTabCtrl__IEAAXIVCPoint___Z(
    CMFCTabCtrl* pThis, UINT flags, CPoint point)
{
    if (pThis) pThis->OnLButtonUp(flags, point);
}
// Symbol: ?OnMouseMove@CMFCTabCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCTabCtrl__IEAAXIVCPoint___Z(
    CMFCTabCtrl* pThis, UINT flags, CPoint point)
{
    if (pThis) pThis->OnMouseMove(flags, point);
}
// Symbol: ?OnNotify@CMFCTabCtrl@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CMFCTabCtrl__MEAAH_K_JPEA_J_Z(
    CMFCTabCtrl* pThis, unsigned long long wParam, long long lParam, long long* result)
{
    return pThis && pThis->CMFCTabCtrl::OnNotify(wParam, lParam, result);
}
// Symbol: ?OnPaint@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) pThis->OnPaint();
}
namespace {
constexpr int textMargin = 4;      // on both sides of a label
constexpr int imageMargin = 4;
constexpr int splitterWidth = 5;
constexpr int gripWidth = 5;
constexpr int buttonGap = 3;

// The visual manager draws the buttons of the tab control.
struct StripButton : CMFCButton {
    void OnFillBackground(CDC* dc, const CRect& bounds) override {
        impl__OnFillBackground_CMFCTabButton__EEAAXPEAVCDC__AEBVCRect___Z(this, dc, &bounds);
    }
    void OnDrawBorder(CDC* dc, CRect& bounds, UINT state) override {
        impl__OnDrawBorder_CMFCTabButton__EEAAXPEAVCDC__AEAVCRect__I_Z(this, dc, &bounds, state);
    }
};

// Images and states of CMenuImages.
enum StandardImage { ArrowDownLarge = 13, ArrowRightLarge = 14, ArrowLeftLarge = 17, ArrowFirst, ArrowLast,
    ArrowRightTab3d, ArrowLeftTab3d, ArrowRightDisabledTab3d, ArrowLeftDisabledTab3d,
    ArrowDownBold = 33, CloseImage = 5 };
enum ImageState { ImageBlack = 0, ImageWhite = 4 };

void SetImage(CMFCButton& button, int image, int state, int disabled = 0) {
    if (button.m_hWnd)
        impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(&button, image, state, disabled);
}

CSize ButtonImageSize() {
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return size;
}

// Strings of the library.
constexpr UINT closeText = 16032;
constexpr UINT scrollLeftText = 16034;
constexpr UINT scrollRightText = 16035;

std::wstring TabText(UINT resource, const wchar_t* fallback) {
    CString text;
    return text.LoadString(resource) ? text.GetString() : fallback;
}
}

CMFCTabCtrl::CMFCTabCtrl() {
    static_assert(sizeof(StripButton) == sizeof(m_buttons[0]));
    for (auto& button : m_buttons) {
        button.~TabButton();
        new(&button) StripButton;
    }
}

CMFCTabCtrl::~CMFCTabCtrl() {
    if (m_hWnd) DestroyWindow();
}

const AFX_MSGMAP* AFXAPI CMFCTabCtrl::GetThisMessageMap() {
    return &openmfc::detail::mfc07msgmap::classCMFCTabCtrl_msgmap;
}

const AFX_MSGMAP* CMFCTabCtrl::GetMessageMap() const {
    return GetThisMessageMap();
}

BOOL CMFCTabCtrl::CreateTabs(int style, const RECT& rect, CWnd* parent, UINT id, int location, BOOL closeButton) {
    if (m_hWnd || !parent || !parent->GetSafeHwnd()) return FALSE;
    SetLocation(location);
    if (!CMFCBaseTabCtrl::Create(WS_VISIBLE | WS_CLIPSIBLINGS, rect, parent, id)) return FALSE;
    SetTabStyleFlags(*this, style, true);
    m_tabCloseButton = closeButton;
    static_cast<CMFCBaseTabCtrl*>(this)->SetTabsHeight();
    if (!InitializeTabControls()) {
        DestroyWindow();
        return FALSE;
    }
    EnsureTabCtrlState(this).liveLayout = true;
    TabAccess::Of(*this).SizeScrollBar();
    RecalcLayout();
    return TRUE;
}

CScrollBar* CMFCTabCtrl::GetScrollBar() {
    return m_bSharedScroll ? &m_wndScrollWnd : nullptr;
}

void CMFCTabCtrl::HideActiveWindowHorzScrollBar() {
    if (!GetScrollBar()) return;
    const auto* active = GetActiveWnd();
    const HWND window = active ? active->GetSafeHwnd() : nullptr;
    if (!window) return;
    ::ShowScrollBar(window, SB_HORZ, FALSE);
    if (::IsWindow(window)) CWnd::ModifyStyle(window, WS_HSCROLL, 0, SWP_FRAMECHANGED);
}

BOOL CMFCTabCtrl::SynchronizeScrollBar(SCROLLINFO* info) {
    auto* scrollbar = GetScrollBar();
    if (!scrollbar) return FALSE;
    const HWND bar = scrollbar->GetSafeHwnd();
    if (!bar) return TRUE;
    const HWND control = m_hWnd;
    auto* active = GetTabWnd(GetActiveTab());
    SCROLLINFO scroll{sizeof(scroll), SIF_ALL};
    if (info) {
        scroll = *info;
        scroll.cbSize = sizeof(scroll);
    } else if (!active || !active->GetSafeHwnd() ||
        !active->GetScrollInfo(SB_HORZ, &scroll, SIF_ALL) ||
        LONGLONG(scroll.nMin) + scroll.nPage >= scroll.nMax) {
        if (CWnd::FromHandlePermanent(control) == this)
            ::EnableScrollBar(bar, SB_CTL, ESB_DISABLE_BOTH);
        return TRUE;
    }
    if (CWnd::FromHandlePermanent(control) != this) return TRUE;
    ::EnableScrollBar(bar, SB_CTL, ESB_ENABLE_BOTH);
    ::SetScrollInfo(bar, SB_CTL, &scroll, TRUE);
    if (CWnd::FromHandlePermanent(control) == this) HideActiveWindowHorzScrollBar();
    return TRUE;
}

void CMFCTabCtrl::AdjustWndScroll() {
    const auto* scrollbar = GetScrollBar();
    const auto* state = FindTabCtrlState(this);
    if (!scrollbar || !scrollbar->GetSafeHwnd() || !state) return;
    const CRect bounds = state->sharedScrollbarBounds;
    ::SetWindowPos(scrollbar->GetSafeHwnd(), nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
        SWP_NOACTIVATE | SWP_NOZORDER);
}

void CMFCTabCtrl::OnHScroll(UINT code, UINT position, CScrollBar* source) {
    const auto* scrollbar = GetScrollBar();
    if (!scrollbar || !source || !source->GetSafeHwnd() ||
        source->GetSafeHwnd() != scrollbar->GetSafeHwnd()) {
        if (!source || !source->SendChildNotifyLastMsg(nullptr)) Default();
        return;
    }
    const HWND control = m_hWnd;
    const HWND bar = scrollbar->GetSafeHwnd();
    auto* active = GetTabWnd(GetActiveTab());
    const HWND window = active ? active->GetSafeHwnd() : nullptr;
    if (!window) return;
    auto& state = EnsureTabCtrlState(this);
    if (state.forwardingSharedScroll) return;
    state.forwardingSharedScroll = true;
    if (code == SB_THUMBPOSITION || code == SB_THUMBTRACK) {
        wchar_t className[32]{};
        if (::GetClassNameW(window, className, ARRAYSIZE(className)) && _wcsicmp(className, WC_LISTVIEWW) == 0) {
            const int current = active->GetScrollPos(SB_HORZ);
            if (CWnd::FromHandlePermanent(control) != this) return;
            ::SendMessageW(window, LVM_SCROLL, static_cast<int>(position) - current, 0);
        }
    }
    const WPARAM params = MAKEWPARAM(code, position);
    if (CWnd::FromHandlePermanent(control) != this) return;
    if (::IsWindow(window)) ::SendMessageW(window, WM_HSCROLL, params, 0);
    if (CWnd::FromHandlePermanent(control) != this) return;
    state.forwardingSharedScroll = false;
    if (active == GetTabWnd(GetActiveTab()) && ::IsWindow(window)) {
        const int current = active->GetScrollPos(SB_HORZ);
        if (CWnd::FromHandlePermanent(control) != this) return;
        ::SetScrollPos(bar, SB_CTL, current, TRUE);
        HideActiveWindowHorzScrollBar();
    }
    if (CWnd::FromHandlePermanent(control) == this) {
        const HWND parent = ::GetParent(control);
        if (parent) ::SendMessageW(parent, impl__AFX_WM_ON_HSCROLL__3IA, params, 0);
    }
}

void CMFCTabCtrl::SetCloseButton(BOOL enable) {
    m_tabCloseButton = enable;
    RecalcLayout();
}

void CMFCTabCtrl::EnableActiveTabCloseButton(BOOL enable) {
    m_activeTabCloseButton = enable;
    RecalcLayout();
    if (m_hWnd && m_iActiveTab >= 0) EnsureVisible(m_iActiveTab);
}

void CMFCTabCtrl::SetFlatFrame(BOOL flat, BOOL repaint) {
    if (m_flatFrame == flat) return;
    m_flatFrame = flat;
    if (repaint && m_hWnd) {
        ::InvalidateRect(m_hWnd, nullptr, FALSE);
        ::UpdateWindow(m_hWnd);
    }
}

bool CMFCTabCtrl::PressTabCloseButton(CPoint point) {
    const auto* current = FindTabCtrlState(this);
    if (!current) return false;
    const CRect bounds = m_closeButtonRect;
    if (!::PtInRect(bounds, point)) return false;
    const HWND control = m_hWnd;
    const int id = current->tabs[current->activeTab].id;
    ::SetCapture(control);
    if (CWnd::FromHandlePermanent(control) != this || ::GetCapture() != control) return true;
    auto& state = EnsureTabCtrlState(this);
    state.closePressedTabId = id;
    state.closeButtonHot = true;
    m_closeButtonPressed = m_closeButtonHighlighted = m_activeTabCloseButton;
    openmfc::detail::tabs::RepaintNow(control);
    return true;
}

// The button keeps the mouse while the cursor is over it, so that it sees the
// cursor leave. A click that leaves the button is given up.
void CMFCTabCtrl::TrackTabCloseButton(CPoint point) {
    const auto* current = FindTabCtrlState(this);
    if (!current) return;
    const bool hot = ::PtInRect(m_closeButtonRect, point) != FALSE;
    if (current->closeButtonHot == hot) return;
    if (!hot) {
        CancelTabCloseButton();
        return;
    }
    EnsureTabCtrlState(this).closeButtonHot = true;
    m_closeButtonHighlighted = m_activeTabCloseButton;
    const HWND control = m_hWnd;
    ::SetCapture(control);
    openmfc::detail::tabs::RepaintNow(control);
    openmfc::detail::tabs::RepaintNow(control);
}

void CMFCTabCtrl::CancelTabCloseButton() {
    const auto* current = FindTabCtrlState(this);
    if (!current || (current->closePressedTabId == -1 && !current->closeButtonHot)) return;
    auto& state = EnsureTabCtrlState(this);
    state.closePressedTabId = -1;
    state.closeButtonHot = false;
    m_closeButtonHighlighted = m_closeButtonPressed = FALSE;
    const HWND control = m_hWnd;
    if (::GetCapture() == control) ::ReleaseCapture();
    if (CWnd::FromHandlePermanent(control) != this) return;
    openmfc::detail::tabs::RepaintNow(control);
    openmfc::detail::tabs::RepaintNow(control);
}

static void ForgetDraggedTab();

void CMFCTabCtrl::OnCancelMode() {
    const HWND control = m_hWnd;
    MembersAt<BOOL>(_mfctabctrl_splitter_prefix) = FALSE;
    CancelTabCloseButton();
    if (CWnd::FromHandlePermanent(control) != this) return;
    StopResize(TRUE);
    if (CWnd::FromHandlePermanent(control) != this) return;
    if (openmfc::detail::Virtual<190>(impl__IsMDITabGroup_CMFCTabCtrl__UEBAHXZ)(this)) {
        ForgetDraggedTab();
        ::SendMessageW(::GetParent(control), impl__AFX_WM_ON_CANCELTABMOVE__3IA, 0, 0);
        if (CWnd::FromHandlePermanent(control) != this) return;
    }
    CMFCBaseTabCtrl::OnCancelMode();
}

void CMFCTabCtrl::SetResizeMode(ResizeMode mode) {
    const HWND control = m_hWnd;
    if (m_resizeMode != mode && m_resizing) {
        StopResize(TRUE);
        if (CWnd::FromHandlePermanent(control) != this) return;
    }
    m_resizeMode = mode;
    RecalcLayout();
}

void CMFCTabCtrl::DrawResizeDragRect(const CRect& next, const CRect& previous) {
    if (::EqualRect(next, previous)) return;
    const HDC screen = ::GetDC(nullptr);
    if (!screen) return;
    // Drawing the same focus rectangle twice erases it without repainting the pane.
    if (!previous.IsRectEmpty()) ::DrawFocusRect(screen, previous);
    if (!next.IsRectEmpty()) ::DrawFocusRect(screen, next);
    ::ReleaseDC(nullptr, screen);
}

bool CMFCTabCtrl::StartResize(CPoint point) {
    if (!::PtInRect(m_resizeGrip, point)) return false;
    const HWND control = m_hWnd;
    const HWND parent = ::GetParent(control);
    const ResizeMode mode = m_resizeMode;
    CRect bounds{};
    const auto accepted = parent && ::SendMessageW(parent, impl__AFX_WM_GETDRAGBOUNDS__3IA,
        reinterpret_cast<WPARAM>(this), reinterpret_cast<LPARAM>(static_cast<RECT*>(bounds)));
    if (CWnd::FromHandlePermanent(control) != this) return true;
    if (!accepted || bounds.IsRectEmpty() || m_resizeMode != mode ||
        !::PtInRect(m_resizeGrip, point)) return false;

    CRect drag = m_resizeGrip;
    ::MapWindowPoints(control, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(drag)), 2);
    if (mode == RESIZE_VERT ? bounds.Width() < drag.Width() : bounds.Height() < drag.Height())
        return false;
    ::SetCapture(control);
    if (CWnd::FromHandlePermanent(control) != this || ::GetCapture() != control) return true;
    m_resizeBounds = bounds;
    m_resizeDrag = drag;
    m_resizing = TRUE;
    DrawResizeDragRect(drag, CRect{});
    return true;
}

void CMFCTabCtrl::OnMouseMove(UINT flags, CPoint point) {
    if (MembersAt<BOOL>(_mfctabctrl_splitter_prefix)) {
        auto& strip = TabAccess::Of(*this).Strip();
        const int least = 2 * ::GetSystemMetrics(SM_CXHSCROLL);
        const int most = strip.scrollBarRight - strip.tabs.left - splitterWidth;
        strip.scrollBarWidth = (std::max)(least, (std::min)(int(strip.scrollBarRight - point.x), most));
        RecalcLayout();
        return;
    }
    POINT screen = point;
    if (!m_resizing) {
        const HWND control = m_hWnd;
        TrackTabCloseButton(point);
        if (CWnd::FromHandlePermanent(control) == this && !TabAccess::Of(*this).DragOutside(flags, point) &&
            CWnd::FromHandlePermanent(control) == this) HandleTabMouse(WM_MOUSEMOVE, flags, point);
        return;
    }
    if (!::ClientToScreen(m_hWnd, &screen)) return;
    CRect next = m_resizeDrag;
    if (m_resizeMode == RESIZE_VERT) {
        const int width = next.Width();
        next.left = (std::clamp)(static_cast<int>(screen.x) - width / 2, m_resizeBounds.left, m_resizeBounds.right - width);
        next.right = next.left + width;
    } else {
        const int height = next.Height();
        next.top = (std::clamp)(static_cast<int>(screen.y) - height / 2, m_resizeBounds.top, m_resizeBounds.bottom - height);
        next.bottom = next.top + height;
    }
    DrawResizeDragRect(next, m_resizeDrag);
    m_resizeDrag = next;
}

void CMFCTabCtrl::OnLButtonUp(UINT flags, CPoint point) {
    if (auto& tracking = MembersAt<BOOL>(_mfctabctrl_splitter_prefix)) {
        tracking = FALSE;
        ::ReleaseCapture();
        return;
    }
    if (m_resizing) {
        StopResize(FALSE);
        return;
    }
    const auto* state = FindTabCtrlState(this);
    if (!state || state->closePressedTabId == -1) {
        const HWND control = m_hWnd;
        const bool pressed = m_iPressed >= 0;
        auto& access = TabAccess::Of(*this);
        if (access.DraggingInGroups() && !::PtInRect(access.Strip().tabs, point)) {
            access.DropOutside(point);
            if (CWnd::FromHandlePermanent(control) != this) return;
        }
        HandleTabMouse(WM_LBUTTONUP, flags, point);
        if (!pressed && CWnd::FromHandlePermanent(control) == this && TabAccess::Of(*this).Overlapping())
            openmfc::detail::tabs::RepaintNow(control);
        return;
    }
    const CRect bounds = m_closeButtonRect;
    HWND target = nullptr;
    if (::PtInRect(bounds, point) && state->tabs[state->activeTab].id == state->closePressedTabId) {
        if (const auto* page = GetTabWnd(state->activeTab)) target = page->GetSafeHwnd();
    }
    const HWND control = m_hWnd;
    CancelTabCloseButton();
    if (target && CWnd::FromHandlePermanent(control) == this && ::IsWindow(target))
        ::SendMessageW(target, WM_CLOSE, 0, 0);
}

void CMFCTabCtrl::StopResize(BOOL cancel) {
    if (!m_resizing) return;
    const HWND control = m_hWnd;
    RECT proposed{};
    const BOOL notify = !cancel && ::GetWindowRect(control, &proposed);
    if (m_resizeMode == RESIZE_VERT) proposed.right = m_resizeDrag.right;
    else proposed.bottom = m_resizeDrag.bottom;
    DrawResizeDragRect(CRect{}, m_resizeDrag);
    m_resizing = FALSE;
    m_resizeDrag.SetRectEmpty();
    m_resizeBounds.SetRectEmpty();
    if (::GetCapture() == control) ::ReleaseCapture();

    if (notify && CWnd::FromHandlePermanent(control) == this) {
        if (const HWND parent = ::GetParent(control))
            ::SendMessageW(parent, impl__AFX_WM_ON_DRAGCOMPLETE__3IA,
                reinterpret_cast<WPARAM>(this), reinterpret_cast<LPARAM>(&proposed));
    }
}

BOOL CMFCTabCtrl::SetResizeCursor() {
    bool horizontal = m_resizeMode == RESIZE_VERT;
    if (!m_resizing) {
        POINT cursor{};
        if (!::GetCursorPos(&cursor) || !::ScreenToClient(m_hWnd, &cursor)) return FALSE;
        if (::PtInRect(TabAccess::Of(*this).Strip().splitter, cursor)) horizontal = true;
        else if (!::PtInRect(m_resizeGrip, cursor)) return FALSE;
    }
    ::SetCursor(::LoadCursorW(nullptr, horizontal ? IDC_SIZEWE : IDC_SIZENS));
    return TRUE;
}

LRESULT CMFCTabCtrl::OnUpdateToolTips(WPARAM types, LPARAM) {
    if (types & tabTooltipType) {
        const HWND control = m_hWnd;
        DestroyTabTooltips();
        if (CWnd::FromHandlePermanent(control) == this) RefreshTabs();
    }
    return 0;
}

extern "C" int impl__OnCreate_CMFCTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCTabCtrl*, CREATESTRUCTW*);
extern "C" int impl__OnSetCursor_CMFCTabCtrl__IEAAHPEAVCWnd__II_Z(CMFCTabCtrl*, CWnd*, UINT, UINT);
extern "C" void impl__OnSetFocus_CMFCTabCtrl__IEAAXPEAVCWnd___Z(CMFCTabCtrl*, CWnd*);
extern "C" void impl__OnSettingChange_CMFCTabCtrl__IEAAXIPEB_W_Z(CMFCTabCtrl*, UINT, const wchar_t*);
extern "C" void impl__OnSysColorChange_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" void impl__OnDestroy_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" void impl__OnHScroll_CMFCTabCtrl__IEAAXIIPEAVCScrollBar___Z(CMFCTabCtrl*, UINT, UINT, CScrollBar*);
extern "C" void impl__OnWindowPosChanged_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(CMFCTabCtrl*, WINDOWPOS*);
extern "C" void impl__OnWindowPosChanging_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(CMFCTabCtrl*, WINDOWPOS*);

// Passes the messages without an entry in the message map to their handlers.
// Only the controls that the library creates get here.
LRESULT CMFCTabCtrl::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    if (message && message == impl__AFX_WM_UPDATETOOLTIPS__3IA &&
        !openmfc::detail::tabs::MapHandles(GetMessageMap(), 0xC000)) return OnUpdateToolTips(wParam, lParam);
    const CPoint point(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
    const auto window = [](WPARAM handle) { return CWnd::FromHandle(reinterpret_cast<HWND>(handle)); };
    const auto missing = [&] { return !openmfc::detail::tabs::MapHandles(GetMessageMap(), message); };
    switch (message) {
    case WM_CREATE:
        if (missing()) return impl__OnCreate_CMFCTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(lParam));
        break;
    case WM_DESTROY:
        if (missing()) return impl__OnDestroy_CMFCTabCtrl__IEAAXXZ(this), 0;
        break;
    case WM_MOUSEMOVE:
        if (missing()) return OnMouseMove(static_cast<UINT>(wParam), point), 0;
        break;
    case WM_LBUTTONUP:
        if (missing()) return OnLButtonUp(static_cast<UINT>(wParam), point), 0;
        break;
    case WM_CANCELMODE:
        if (missing()) return OnCancelMode(), 0;
        break;
    case WM_ERASEBKGND:
        if (missing()) return TRUE;   // OnPaint draws everything
        break;
    case WM_SETCURSOR:
        if (missing()) return impl__OnSetCursor_CMFCTabCtrl__IEAAHPEAVCWnd__II_Z(this, window(wParam), LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_HSCROLL:
        if (missing()) {
            impl__OnHScroll_CMFCTabCtrl__IEAAXIIPEAVCScrollBar___Z(this, LOWORD(wParam), HIWORD(wParam),
                reinterpret_cast<CScrollBar*>(window(static_cast<WPARAM>(lParam))));
            return 0;
        }
        break;
    case WM_SETFOCUS:
        if (missing()) return impl__OnSetFocus_CMFCTabCtrl__IEAAXPEAVCWnd___Z(this, window(wParam)), 0;
        break;
    case WM_SETTINGCHANGE:
        if (missing()) return impl__OnSettingChange_CMFCTabCtrl__IEAAXIPEB_W_Z(this, static_cast<UINT>(wParam), reinterpret_cast<const wchar_t*>(lParam)), 0;
        break;
    case WM_SYSCOLORCHANGE:
        if (missing()) return impl__OnSysColorChange_CMFCTabCtrl__IEAAXXZ(this), 0;
        break;
    case WM_WINDOWPOSCHANGING:
        if (missing()) return impl__OnWindowPosChanging_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(this, reinterpret_cast<WINDOWPOS*>(lParam)), 0;
        break;
    case WM_WINDOWPOSCHANGED:
        if (missing()) return impl__OnWindowPosChanged_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(this, reinterpret_cast<WINDOWPOS*>(lParam)), 0;
        break;
    }
    return CMFCBaseTabCtrl::WindowProc(message, wParam, lParam);
}

namespace {
UINT_PTR TabTooltipId(const TabEntry& tab) {
    return static_cast<UINT_PTR>(tab.id) + 1;
}

bool CreateTabTooltip(CMFCTabCtrl& tabs, CToolTipCtrl*& target) {
    const HWND owner = tabs.m_hWnd;
    CToolTipCtrl* created = nullptr;
    if (!CTooltipManager::CreateToolTip(created, &tabs, tabTooltipType)) return false;
    if (CWnd::FromHandlePermanent(owner) != &tabs) {
        CTooltipManager::DeleteToolTip(created);
        return false;
    }
    target = created;
    return true;
}

void UpdateLabelTooltips(CMFCTabCtrl& tabs, TabCtrlState& state, const std::vector<int>& fullWidths,
                         CToolTipCtrl*& labelTooltip) {
    const HWND owner = tabs.m_hWnd;
    std::vector<UINT_PTR> updated;
    for (size_t i = 0; i < state.tabs.size(); ++i) {
        const auto& tab = state.tabs[i];
        if (!tab.visible || tab.rect.IsRectEmpty()) continue;
        if (!tabs.UsesCustomToolTips() && (tab.label.empty() ||
            (!tab.iconOnly && !tab.tooltipAlways && tab.rect.Width() >= fullWidths[i]))) continue;
        CRect bounds = tab.rect;
        if (static_cast<int>(i) == state.activeTab) {
            const auto close = tabs.GetTabCloseButton();
            if (!close.IsRectEmpty()) bounds.right = close.left;
        }
        if (bounds.IsRectEmpty()) continue;
        if (!labelTooltip) {
            if (!CreateTabTooltip(tabs, labelTooltip)) return;
            state.labelTooltips = labelTooltip->GetSafeHwnd();
            if (::SendMessageW(state.labelTooltips, TTM_GETMAXTIPWIDTH, 0, 0) < 0)
                labelTooltip->SetMaxTipWidth(600);
        }
        TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
        tool.hwnd = owner;
        tool.uId = TabTooltipId(tab);
        tool.uFlags = TTF_SUBCLASS;
        tool.lpszText = LPSTR_TEXTCALLBACKW;
        tool.rect = *static_cast<const RECT*>(bounds);
        const bool existing = std::find(state.labelTooltipIds.begin(), state.labelTooltipIds.end(),
            tool.uId) != state.labelTooltipIds.end();
        const UINT message = existing ? TTM_NEWTOOLRECTW : TTM_ADDTOOLW;
        const auto result = ::SendMessageW(state.labelTooltips, message, 0, reinterpret_cast<LPARAM>(&tool));
        if (existing || result) updated.push_back(tool.uId);
    }

    for (UINT_PTR id : state.labelTooltipIds) {
        if (std::find(updated.begin(), updated.end(), id) != updated.end()) continue;
        TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
        tool.hwnd = owner;
        tool.uId = id;
        ::SendMessageW(state.labelTooltips, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    state.labelTooltipIds = std::move(updated);
}

void UpdateCloseTooltip(CMFCTabCtrl& tabs, CToolTipCtrl*& closeTooltip) {
    const CRect bounds = tabs.GetTabCloseButton();
    if (!closeTooltip && (bounds.IsRectEmpty() || !CreateTabTooltip(tabs, closeTooltip))) return;
    TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
    tool.hwnd = tabs.m_hWnd;
    tool.uId = 1;
    tool.rect = *static_cast<const RECT*>(bounds);
    tool.uFlags = TTF_SUBCLASS;
    tool.lpszText = LPSTR_TEXTCALLBACKW;
    const HWND tooltip = closeTooltip->GetSafeHwnd();
    const bool exists = ::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0) != 0;
    if (bounds.IsRectEmpty() && !exists) return;
    const UINT message = bounds.IsRectEmpty() ? TTM_DELTOOLW : exists ? TTM_NEWTOOLRECTW : TTM_ADDTOOLW;
    ::SendMessageW(tooltip, message, 0, reinterpret_cast<LPARAM>(&tool));
}

}

int TabAccess::Overlap() const {
    if (Slanted()) return m_nTabsHeight - 5;
    return m_bFlat || m_bLeftRightRounded ? m_nTabsHeight / 2 : 0;
}

int TabAccess::ImageWidth(int index) const {
    const auto* tab = GetTabInfo(index);
    return tab && (tab->m_uiIcon != UINT(-1) || tab->m_hIcon) ? m_sizeImage.cx : 0;
}

void TabAccess::MeasureTabs(CDC& dc) {
    auto& regular = Global().fontRegular;
    auto& bold = Global().fontBold;
    const bool boldActiveOnly = Frame().activeTabBold && !Slanted();
    auto& state = EnsureTabCtrlState(this);
    state.tabNaturalWidths.assign(m_iTabsNum, 0);
    const HGDIOBJ old = ::SelectObject(dc.m_hDC, bold.m_hObject);
    for (int i = 0; i < m_iTabsNum; ++i) {
        auto* tab = GetTabInfo(i);
        if (!tab->m_bVisible) continue;
        const bool active = i == m_iActiveTab;
        int width = 2 * textMargin + imageMargin + ImageWidth(i);
        if (!tab->m_bIconOnly) {
            // Only the tabs behind the active one lose the room for bold text.
            ::SelectObject(dc.m_hDC, boldActiveOnly && i > m_iActiveTab ? regular.m_hObject : bold.m_hObject);
            SIZE text{};
            ::GetTextExtentPoint32W(dc.m_hDC, tab->m_strText.GetString(), tab->m_strText.GetLength(), &text);
            width += text.cx;
        }
        if (m_bIsOneNoteStyle) width += m_nTabsHeight + 2 * textMargin;
        else if (m_bIsVS2005Style) width += m_nTabsHeight;
        else if (m_bLeftRightRounded) width += m_nTabsHeight / 2;
        if (m_activeTabCloseButton && active) width += m_nTabsHeight - 2;
        state.tabNaturalWidths[i] = width;
    }
    ::SelectObject(dc.m_hDC, old);
}

// Every tab gets its whole width. Tabs that do not fit are scrolled out, or
// left to the menu of documents.
void TabAccess::PlaceTabsInFullWidth(CDC&) {
    auto& strip = Strip();
    auto& state = EnsureTabCtrlState(this);
    const int slope = m_nTabsHeight / 2;
    const int step = 1 - Overlap();
    int x = strip.tabs.left - strip.offset;
    int total = slope;
    for (const int i : DisplayedTabIndices(state)) {
        auto& entry = state.tabs[i];
        if (!entry.visible) continue;
        int width = state.tabNaturalWidths[i];
        if (m_bScroll && strip.tabMaxWidth > 0) width = (std::min)(width, strip.tabMaxWidth);
        if (m_bFlat) width += slope;
        if (Documents().menu && x + width - (m_bFlat ? slope : 0) > strip.tabs.right) {
            state.tabNaturalWidths[i] = 0;
            Documents().hidden = TRUE;
            continue;
        }
        entry.rect.SetRect(x, strip.tabs.top, x + width, strip.tabs.bottom);
        if (m_location == LOCATION_TOP) entry.rect.top += 2;
        else entry.rect.bottom -= 2;
        x += width + step;
        total += width + (i > 0 || m_bFlat ? step : 1);
    }
    strip.totalWidth = total;
}

// Without scrolling the tabs share the strip: the narrow ones keep their
// width, the others divide the rest.
void TabAccess::PlaceTabsInAvailableWidth() {
    auto& strip = Strip();
    auto& state = EnsureTabCtrlState(this);
    const int slope = m_bLeftRightRounded ? m_nTabsHeight / 2 : 0;
    const int count = GetVisibleTabsNum();
    CRect client;
    ::GetClientRect(m_hWnd, client);
    if (m_resizeMode == RESIZE_VERT) client.right -= gripWidth + 1;

    const auto needed = [&](int i) { return state.tabNaturalWidths[i] + (slope ? 0 : 1); };
    int share = (strip.tabs.Width() - (slope ? m_nTabsHeight / 3 : 0)) / count;
    int spare = 0;
    int narrow = 0;
    int widestImage = 0;
    for (int i = 0; i < m_iTabsNum; ++i) {
        if (!state.tabs[i].visible) continue;
        widestImage = (std::max)(widestImage, ImageWidth(i));
        if (needed(i) >= share) continue;
        spare += share - needed(i);
        ++narrow;
    }
    const int gap = spare > 0 ? 1 : 0;
    if (narrow && narrow < count) share += spare / (count - narrow);
    int common = share - 1;
    if (slope) common = (std::max)(common, widestImage + slope - 1);
    else if (common < widestImage + imageMargin) common = client.Width() / count;

    int x = strip.tabs.left;
    int total = 0;
    for (const int i : DisplayedTabIndices(state)) {
        auto& entry = state.tabs[i];
        if (!entry.visible) continue;
        int width = common;
        const int natural = needed(i) - 1;
        if (natural <= common || entry.iconOnly)
            width = (std::min)(common, entry.iconOnly ? natural - imageMargin - slope : natural);
        entry.rect.SetRect(x, strip.tabs.top, x + width + slope, strip.tabs.bottom);
        if (m_location == LOCATION_TOP && !m_bFlat) entry.rect.top += 2;
        else entry.rect.bottom -= 2;
        x += width + gap;
        total += state.tabNaturalWidths[i] + 1 - (i > 0 && !m_bFlat ? Overlap() : 0);
    }
    strip.totalWidth = total;
}

// The button is a square at the end of the active tab.
RECT openmfc::detail::mfccore::TabCloseButtonBounds(const TabCtrlState& state) {
    if (!state.activeCloseButton || state.activeTab < 0 ||
        state.activeTab >= static_cast<int>(state.tabs.size())) return RECT{};
    const auto& tab = state.tabs[state.activeTab];
    if (!tab.visible || tab.rect.IsRectEmpty()) return RECT{};
    CRect close = tab.rect;
    const bool top = state.location == CMFCBaseTabCtrl::LOCATION_TOP;
    close.top += top ? 3 : 1;
    close.bottom -= top ? 1 : 3;
    close.right -= 2;
    close.left = close.right - close.Height();
    return *static_cast<const RECT*>(close);
}

void TabAccess::PlaceCloseButton() {
    const auto* active = GetTabInfo(m_iActiveTab);
    const CRect close(TabCloseButtonBounds(*FindTabCtrlState(this)));
    auto& state = EnsureTabCtrlState(this);
    if (!::EqualRect(close, m_closeButtonRect)) state.closeButtonHot = false;
    m_closeButtonRect = close;
    m_closeButtonHighlighted = !close.IsRectEmpty() && state.closeButtonHot;
    m_closeButtonPressed = !close.IsRectEmpty() && state.closePressedTabId == active->m_iTabID;
}

void TabAccess::PlaceTabs() {
    if (!m_hWnd) return;
    SyncTabInfo();
    const int visible = GetVisibleTabsNum();
    auto& state = EnsureTabCtrlState(this);
    if (!visible) {
        for (auto& entry : state.tabs) entry.rect.SetRectEmpty();
        SyncTabInfo();
        return;
    }
    if (visible == 1 && m_bHideSingleTab) {
        if (m_bSharedScroll) for (auto& entry : state.tabs) entry.rect.SetRectEmpty();
        SyncTabInfo();
        return;
    }
    for (auto& entry : state.tabs) entry.rect.SetRectEmpty();
    Documents().hidden = FALSE;
    CClientDC dc(this);
    MeasureTabs(dc);
    int needed = 0;
    for (int i = 0; i < m_iTabsNum; ++i)
        if (state.tabs[i].visible) needed += state.tabNaturalWidths[i] + 1 - (m_bFlat ? 0 : Overlap());
    if (m_bScroll || Documents().menu || needed < Strip().tabs.Width()) PlaceTabsInFullWidth(dc);
    else PlaceTabsInAvailableWidth();
    SyncTabInfo();
    PlaceCloseButton();
}

void TabAccess::ScrollTabs() {
    auto& strip = Strip();
    auto& state = EnsureTabCtrlState(this);
    if (!m_bScroll || m_iTabsNum == 0) {
        strip.offset = strip.offsetMax = state.maxTabScroll = 0;
        return;
    }
    strip.offsetMax = state.maxTabScroll = (std::max)(0, strip.totalWidth - strip.tabs.Width());
    if (!Overlapping() && strip.offset > strip.offsetMax) {
        strip.offset = strip.offsetMax;
        AdjustTabs();
        RepaintNow(m_hWnd);
    }
    ShowScrollRange();
}

void TabAccess::ShowScrollRange() {
    if (!m_bScroll || m_bFlat || !m_buttons[0].m_hWnd) return;
    const auto& strip = Strip();
    BOOL left = strip.offset > 0;
    BOOL right = strip.offset < strip.offsetMax;
    if (Overlapping()) {
        left = strip.firstVisible > 0;
        const CMFCTabInfo* last = nullptr;
        if (!GetVisibleTabsNum()) return;
        for (int i = m_iTabsNum - 1; i >= 0 && !last; --i)
            if (GetTabInfo(i)->m_bVisible) last = GetTabInfo(i);
        right = last && last->m_rect.right > strip.tabs.right;
    }
    if (Documents().menu) right = TRUE;
    m_buttons[0].EnableWindow(left);
    m_buttons[1].EnableWindow(right);
}

BOOL TabAccess::Reveal(int index) {
    if (index < 0 || index >= m_iTabsNum) return FALSE;
    auto& strip = Strip();
    if (!m_hWnd || !m_bScroll || strip.tabs.Width() <= 0) return TRUE;
    const CRect tab = GetTabInfo(index)->m_rect;
    if (Documents().menu) {
        if (index > 0 && tab.IsRectEmpty()) CMFCBaseTabCtrl::MoveTab(index, 0);
        return TRUE;
    }

    const bool before = tab.left < strip.tabs.left;
    const bool after = tab.right > strip.tabs.right;
    if (!before && !after) return TRUE;
    if (Overlapping()) {
        if (tab.IsRectEmpty()) return TRUE;
        // The first tab moves on until the tabs up to this one fit.
        const auto& widths = EnsureTabCtrlState(this).tabNaturalWidths;
        const auto advance = [&](int i) { return GetTabInfo(i)->m_bVisible ? widths[i] - (m_nTabsHeight - 5) : 0; };
        int width = 0;
        for (int i = 0; i <= index; ++i) width += advance(i);
        strip.offset = strip.firstVisible = 0;
        while (strip.firstVisible < index && width > strip.tabs.Width()) {
            const int hidden = advance(strip.firstVisible++);
            width -= hidden;
            strip.offset += hidden;
        }
    } else {
        if (!before && tab.Width() > strip.tabs.Width()) return TRUE;
        strip.offset = (std::max)(0, strip.offset + int(before ? tab.left - strip.tabs.left : tab.right - strip.tabs.right));
    }
    AdjustTabs();
    AdjustTabsScroll();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    return TRUE;
}

// The scroll bar gets half of the control when there is room for both.
void TabAccess::SizeScrollBar() {
    CRect client;
    ::GetClientRect(m_hWnd, client);
    const int border = GetTabBorderSize();
    const int buttons = 4 * (ButtonImageSize().cx + 4 + buttonGap) + 2;
    const int least = 2 * ::GetSystemMetrics(SM_CXHSCROLL);
    const int room = client.Width() - 2 * (border > 0 ? border + 1 : 1) - buttons;
    Strip().scrollBarWidth = room <= least ? 0 : room / 2 > least ? room / 2 : room;
}

void TabAccess::LayOut() {
    if (!m_hWnd) return;
    auto& strip = Strip();
    auto& state = EnsureTabCtrlState(this);
    state.closeButton = m_tabCloseButton;
    state.activeCloseButton = m_activeTabCloseButton;

    CRect client;
    ::GetClientRect(m_hWnd, client);
    strip.clip = client;
    m_resizeGrip.SetRectEmpty();
    if (m_resizeMode == RESIZE_VERT) {
        m_resizeGrip = client;
        m_resizeGrip.left = client.right - gripWidth;
        client.right = m_resizeGrip.left - 1;
    } else if (m_resizeMode == RESIZE_HORIZ) {
        m_resizeGrip = client;
        m_resizeGrip.top = client.bottom - gripWidth;
        client.bottom = m_resizeGrip.top - 1;
    }

    const int height = GetTabsHeight();
    const int border = GetTabBorderSize();
    const bool top = m_location == LOCATION_TOP;
    const int inset = border > 0 ? border + 1 : 0;
    auto& tabs = strip.tabs;
    auto& page = strip.page;

    // The strip of the tabs.
    const int lift = m_bFlat ? (std::max)(0, border - 1) : 0;
    tabs = client;
    if (top) {
        tabs.top += lift;
        tabs.bottom = tabs.top + height;
    } else {
        tabs.bottom -= lift;
        tabs.top = tabs.bottom - height;
    }
    tabs.left += m_bFlat ? 3 : 2;
    tabs.right -= m_bFlat ? 3 : 2;

    // The pages get the rest inside of the border.
    page = client;
    if (inset) {
        page.DeflateRect(inset, inset);
        if (m_resizeMode == RESIZE_VERT) page.right = m_resizeGrip.left;
        if (m_resizeMode == RESIZE_HORIZ && top) page.bottom = m_resizeGrip.top;
    } else if (m_bFlat) {
        page.left += 1;
        if (top) page.bottom -= 1;
        else page.top += 1;
    }
    if (top) page.top = tabs.bottom + border;
    else page.bottom = m_bFlat ? tabs.top : tabs.top - border;

    // Buttons.
    int shown = m_lstButtons.GetCount();
    if (shown && Documents().menu) --shown;
    if (shown && (!m_tabCloseButton || m_activeTabCloseButton)) --shown;
    const bool noStrip = height <= 0 || (m_bSharedScroll && (m_bHideSingleTab || Frame().hideNoTabs) &&
        GetVisibleTabsNum() <= (m_bHideSingleTab ? 1 : 0));
    const CSize image = ButtonImageSize();
    if (m_bFlat) {
        CSize size(image.cx + 4, image.cy + 4);
        const int step = size.cx + buttonGap;
        CPoint first(client.left + (inset ? inset : 1), tabs.top + (tabs.Height() - size.cy) / 2);
        if (!noStrip) {
            const CRect all(client.left + inset, tabs.top, client.right - inset, tabs.bottom);
            tabs.left += shown * step;
            if (client.Height() < height + border) {
                tabs.left = tabs.right = 0;
                size.cy = 0;
                first.y = tabs.top;
            } else if (tabs.right < tabs.left) {
                tabs = all;
            }
        }
        impl__ReposButtons_CMFCTabCtrl__IEAAXVCPoint__VCSize__HH_Z(this, first, size, noStrip, buttonGap);
    } else if (m_bScroll) {
        const int side = (std::min)(image.cx + 6, height - 4);
        if (noStrip) shown = 0;
        tabs.right -= shown * (side + buttonGap);
        if (Overlapping() && !Documents().menu) {
            tabs.left += side;
            tabs.right += side;
        }
        impl__ReposButtons_CMFCTabCtrl__IEAAXVCPoint__VCSize__HH_Z(this, CPoint(tabs.right + 1, tabs.CenterPoint().y - side / 2), CSize(side, side), noStrip, buttonGap);
    }

    // The scroll bar that belongs to the active page.
    auto& bar = state.sharedScrollbarBounds;
    bar.SetRectEmpty();
    strip.splitter.SetRectEmpty();
    strip.scrollBarRight = tabs.right - ::GetSystemMetrics(SM_CXVSCROLL);
    if (m_bSharedScroll && noStrip) {
        bar = tabs;
        bar.bottom -= 2;
    } else if (m_bSharedScroll && strip.scrollBarWidth > 0) {
        bar.SetRect(strip.scrollBarRight - strip.scrollBarWidth, tabs.top + 1, strip.scrollBarRight, tabs.bottom - 2);
        strip.splitter.SetRect(bar.left - splitterWidth, tabs.top + 2, bar.left, tabs.bottom - 2);
        tabs.right = strip.splitter.left;
    }
    state.sharedScrollSplitter = strip.splitter;
    state.strip = tabs;
    state.page = page;
}

void TabAccess::ShowPage(int index, bool show) const {
    const auto* page = GetTabWnd(index);
    const HWND window = page ? page->GetSafeHwnd() : nullptr;
    if (window && (show || m_bHideInactiveWnd)) ::ShowWindow(window, show ? SW_SHOW : SW_HIDE);
}

// The page of a document tab is an MDI child window, which its client activates.
void TabAccess::ActivateDocument() {
    const auto* page = m_bIsMDITab ? GetTabWnd(m_iActiveTab) : nullptr;
    const HWND document = page ? page->GetSafeHwnd() : nullptr;
    const HWND client = document ? ::GetParent(document) : nullptr;
    if (client && reinterpret_cast<HWND>(::SendMessageW(client, WM_MDIGETACTIVE, 0, 0)) != document)
        ::SendMessageW(client, WM_MDIACTIVATE, reinterpret_cast<WPARAM>(document), 0);
}

// The control whose dragged document tab is over other parts of the groups.
static thread_local HWND draggedOutside = nullptr;

bool TabAccess::DraggingInGroups() const {
    return m_bReadyToDetach && ::GetCapture() == m_hWnd &&
        openmfc::detail::Virtual<190>(impl__IsMDITabGroup_CMFCTabCtrl__UEBAHXZ)(this);
}

static void ForgetDraggedTab() { draggedOutside = nullptr; }

// The window of the groups decides about a tab that is not over itself. It
// leaves moves among the own tabs to this control.
bool TabAccess::DragOutside(UINT flags, CPoint point) {
    if (!(flags & MK_LBUTTON) || !DraggingInGroups()) return false;
    if (draggedOutside != m_hWnd && abs(point.x - m_ptHot.x) < ::GetSystemMetrics(SM_CXDRAG) &&
        abs(point.y - m_ptHot.y) < ::GetSystemMetrics(SM_CYDRAG)) return false;
    const HWND control = m_hWnd;
    const bool taken = ::SendMessageW(::GetParent(control), impl__AFX_WM_ON_TABGROUPMOUSEMOVE__3IA, flags, MAKELPARAM(point.x, point.y)) != 0;
    if (CWnd::FromHandlePermanent(control) != this) return true;
    draggedOutside = taken ? control : nullptr;
    return taken;
}

void TabAccess::DropOutside(CPoint point) {
    const HWND control = m_hWnd;
    draggedOutside = nullptr;
    m_bReadyToDetach = FALSE;
    ::ReleaseCapture();
    if (CWnd::FromHandlePermanent(control) == this)
        ::SendMessageW(::GetParent(control), impl__AFX_WM_ON_MOVETABCOMPLETE__3IA, reinterpret_cast<WPARAM>(this), MAKELPARAM(point.x, point.y));
}

void TabAccess::SelectActive(int index) {
    m_iActiveTab = index;
    EnsureTabCtrlState(this).activeTab = index;
}

BOOL TabAccess::Command(HWND source) {
    auto& strip = Strip();
    if (!source) return FALSE;
    if (source == m_buttons[1].m_hWnd && Documents().menu) {
        RECT rect{};
        ::GetWindowRect(source, &rect);
        OnShowTabDocumentsMenu(CPoint(rect.left, rect.bottom));
        return TRUE;
    }
    if (source == m_buttons[4].m_hWnd) {
        if (auto* page = GetActiveWnd()) ::SendMessageW(page->GetSafeHwnd(), WM_CLOSE, 0, 0);
        return TRUE;
    }
    if (source == m_buttons[2].m_hWnd) {
        strip.offset = strip.firstVisible = 0;
    } else if (source == m_buttons[3].m_hWnd) {
        strip.offset = strip.offsetMax;
    } else if (source == m_buttons[0].m_hWnd || source == m_buttons[1].m_hWnd) {
        const bool left = source == m_buttons[0].m_hWnd;
        if (Overlapping()) {
            const auto& widths = EnsureTabCtrlState(this).tabNaturalWidths;
            if (left && strip.firstVisible > 0)
                strip.offset -= (std::max)(0, widths[--strip.firstVisible] - (m_nTabsHeight - 6));
            else if (!left && strip.firstVisible < m_iTabsNum)
                strip.offset += (std::max)(0, widths[strip.firstVisible++] - (m_nTabsHeight - 5));
            strip.offset = (std::max)(0, strip.offset);
        } else {
            constexpr int distance = 20;
            strip.offset = (std::clamp)(strip.offset + (left ? -distance : distance), 0, strip.offsetMax);
        }
    } else {
        return FALSE;
    }
    AdjustTabs();
    AdjustTabsScroll();
    ::InvalidateRect(m_hWnd, nullptr, FALSE);
    return TRUE;
}

void CMFCTabCtrl::RecalcLayout() {
    if (!m_hWnd) return;
    auto& access = TabAccess::Of(*this);
    const HWND control = m_hWnd;
    SyncTabInfo();
    access.LayOut();
    AdjustWndScroll();
    AdjustTabs();
    if (!m_iTabsNum) AdjustTabs();
    AdjustTabsScroll();
    if (CWnd::FromHandlePermanent(control) != this) return;
    auto& state = EnsureTabCtrlState(this);
    UpdateLabelTooltips(*this, state, state.tabNaturalWidths, m_labelTooltip);
    if (CWnd::FromHandlePermanent(control) != this) return;
    UpdateCloseTooltip(*this, m_closeTooltip);
    const CRect page = access.Strip().page;
    std::vector<HWND> windows;
    for (const auto& tab : state.tabs)
        if (tab.window && tab.window->GetSafeHwnd()) windows.push_back(tab.window->GetSafeHwnd());
    for (const HWND window : windows) {
        if (::GetParent(window) != control) continue;
        ::SetWindowPos(window, nullptr, page.left, page.top, page.Width(), page.Height(),
            SWP_NOACTIVATE | SWP_NOZORDER | (m_bAutoSizeWindow ? 0 : SWP_NOSIZE));
        if (CWnd::FromHandlePermanent(control) != this) return;
    }
    SynchronizeScrollBar();
    if (CWnd::FromHandlePermanent(control) != this) return;
    ::RedrawWindow(control, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
    if (CWnd::FromHandlePermanent(control) == this) PositionTabEditor();
}

BOOL CMFCTabCtrl::ActivateTab(int index) {
    auto& access = TabAccess::Of(*this);
    if (index < 0 || index >= m_iTabsNum) return FALSE;
    if (m_iActiveTab == index) return TRUE;
    const HWND control = m_hWnd;
    const int id = GetTabInfo(index)->m_iTabID;
    if (FireChangingActiveTab(index)) return FALSE;
    if (control && CWnd::FromHandlePermanent(control) != this) return FALSE;
    if (index >= m_iTabsNum || GetTabInfo(index)->m_iTabID != id) return FALSE;

    const auto* old = GetTabWnd(m_iActiveTab);
    const HWND focus = ::GetFocus();
    const bool moveFocus = focus && old && old->GetSafeHwnd() &&
        (focus == old->GetSafeHwnd() || ::IsChild(old->GetSafeHwnd(), focus));
    if (GetTabWnd(m_iActiveTab) != GetTabWnd(index)) access.ShowPage(m_iActiveTab, false);
    access.SelectActive(index);
    access.ShowPage(index, true);
    access.ActivateDocument();
    if (control && CWnd::FromHandlePermanent(control) != this) return FALSE;
    if (moveFocus) if (auto* page = GetTabWnd(index)) ::SetFocus(page->GetSafeHwnd());

    if (control) {
        // The active tab can be wider than the others.
        EnsureVisible(index);
        if (m_activeTabCloseButton || access.Frame().activeTabBold) RecalcLayout();
        if (CWnd::FromHandlePermanent(control) != this) return FALSE;
        SynchronizeScrollBar();
        ::RedrawWindow(control, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
        if (CWnd::FromHandlePermanent(control) != this) return FALSE;
    }
    FireChangeActiveTab(m_iActiveTab);
    return TRUE;
}

void CMFCTabCtrl::ActivateMDITab(int index) {
    if (index == -1) index = GetActiveTab();
    const auto* page = GetTabWnd(index);
    const HWND child = page ? page->GetSafeHwnd() : nullptr;
    const HWND client = ::GetParent(child);
    auto* frame = client ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(client))) : nullptr;
    if (!m_hWnd || !child || !frame || !frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWnd)) ||
        static_cast<CMDIFrameWnd*>(frame)->m_hWndMDIClient != client) return;
    const HWND control = m_hWnd;
    if (!ActivateTab(index) || CWnd::FromHandlePermanent(control) != this ||
        ::GetParent(child) != client || GetTabWnd(GetActiveTab()) != CWnd::FromHandlePermanent(child)) return;
    if (reinterpret_cast<HWND>(::SendMessageW(client, WM_MDIGETACTIVE, 0, 0)) != child)
        ::SendMessageW(client, WM_MDIACTIVATE, reinterpret_cast<WPARAM>(child), 0);
    if (::GetParent(child) == client) ::SetFocus(child);
}

BOOL CMFCTabCtrl::EnsureVisible(int index) {
    return TabAccess::Of(*this).Reveal(index);
}

void CMFCTabCtrl::MoveTab(int from, int to) {
    CMFCBaseTabCtrl::MoveTab(from, to);
    if (TabAccess::Of(*this).Overlapping() && m_bScroll) EnsureVisible(m_iActiveTab);
}

void CMFCTabCtrl::SwapTabs(int first, int second) {
    CMFCBaseTabCtrl::SwapTabs(first, second);
}

namespace openmfc::detail::tabs {
struct FrameColors {
    COLORREF dark{}, black{}, highlight{}, face{}, darkShadow{}, light{};
    CBrush* brushFace = nullptr;
    CBrush* brushBlack = nullptr;
};
}

namespace {
using openmfc::detail::tabs::FrameColors;

void Fill(HDC dc, int left, int top, int right, int bottom) {
    ::PatBlt(dc, left, top, right - left, bottom - top, PATCOPY);
}

void FillSolid(HDC dc, const RECT& rect, COLORREF color) {
    ::SetBkColor(dc, color);
    ::ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &rect, nullptr, 0, nullptr);
}

void Edge(HDC dc, const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
    const int right = rect.right, bottom = rect.bottom;
    FillSolid(dc, RECT{rect.left, rect.top, right - 1, rect.top + 1}, topLeft);
    FillSolid(dc, RECT{rect.left, rect.top, rect.left + 1, bottom - 1}, topLeft);
    FillSolid(dc, RECT{right, rect.top, right - 1, bottom}, bottomRight);
    FillSolid(dc, RECT{rect.left, bottom, right, bottom - 1}, bottomRight);
}

void Line(HDC dc, int fromX, int fromY, int toX, int toY) {
    ::MoveToEx(dc, fromX, fromY, nullptr);
    ::LineTo(dc, toX, toY);
}

struct Pen {
    explicit Pen(COLORREF color) : handle(::CreatePen(PS_SOLID, 1, color)) {}
    ~Pen() { ::DeleteObject(handle); }
    Pen(const Pen&) = delete;
    Pen& operator=(const Pen&) = delete;
    HPEN handle;
};

HPEN PenHandle(const Pen& pen) { return pen.handle; }
HBRUSH BrushHandle(const CBrush* brush) { return brush ? static_cast<HBRUSH>(brush->m_hObject) : nullptr; }
}

void TabAccess::PaintFrame(CDC* dc, const FrameColors& colors) {
    const HDC handle = dc->GetSafeHdc();
    const auto& strip = Strip();
    CRect client;
    ::GetClientRect(m_hWnd, client);
    const bool top = m_location == LOCATION_TOP;
    const int border = GetTabBorderSize();
    // The frame ends at the tabs.
    CRect frame = client;
    if (border <= 0) {
        if (top) frame.top = strip.tabs.bottom;
        else frame.bottom = strip.tabs.top;
        if (m_bFlat) ::SelectObject(handle, BrushHandle(colors.brushBlack));
        Fill(handle, frame.left, frame.top, frame.left + 1, frame.bottom + 1);
        Fill(handle, frame.right - 1, frame.top, frame.right, frame.bottom + 1);
        Fill(handle, frame.left, frame.top, frame.right, frame.top + 1);
        Fill(handle, frame.left, frame.bottom, frame.right, frame.bottom + 1);
        ::SelectObject(handle, BrushHandle(colors.brushFace));
        return;
    }
    if (top) frame.top = m_bFlat ? strip.tabs.bottom - 1 : strip.tabs.bottom;
    else frame.bottom = m_bFlat ? strip.tabs.top + 1 : strip.tabs.top;
    const CRect outer = m_bFlat ? client : frame;
    const Pen black(colors.black);
    const Pen highlight(colors.highlight);
    const HGDIOBJ oldPen = ::SelectObject(handle, PenHandle(black));

    if (m_drawFrame) {
        CRect inner = outer;
        inner.DeflateRect(1, 1);
        if (!m_flatFrame) {
            Edge(handle, outer, colors.highlight, colors.darkShadow);
            Edge(handle, inner, colors.light, colors.dark);
            inner.DeflateRect(1, 1);
        }
        const int right = m_flatFrame ? border + 1 : border;
        Fill(handle, inner.left, inner.top, inner.left + border, inner.bottom);
        Fill(handle, inner.left, inner.top, inner.right, inner.top + border);
        Fill(handle, inner.right - right, inner.top, inner.right, inner.bottom);
        Fill(handle, inner.left, inner.bottom - border, inner.right, inner.bottom);
        if (top) Fill(handle, inner.left, inner.top, inner.right, strip.page.top);
        else Fill(handle, inner.left, strip.page.bottom, inner.right, inner.bottom);
        if (!m_flatFrame) frame = inner;
    }
    const int line = top ? frame.top : frame.bottom - 1;
    if (m_bFlat) {
        const int inset = border + (m_flatFrame || !m_drawFrame ? 1 : 2);
        const int edge = top ? strip.tabs.bottom : strip.tabs.top;
        Line(handle, client.left + inset, edge, client.right - inset, edge);
    }
    if (m_drawFrame && !m_flatFrame) {
        Edge(handle, frame, colors.darkShadow, colors.highlight);
    } else {
        Edge(handle, frame, colors.face, colors.face);
        if (m_drawFrame) Edge(handle, frame, colors.dark, colors.dark);
        if (!m_bIsOneNoteStyle) {
            ::SelectObject(handle, PenHandle(top ? highlight : black));
            Line(handle, frame.left, line, m_drawFrame ? frame.right - 1 : frame.right - border - 1, line);
        }
    }
    ::SelectObject(handle, oldPen);
}

void TabAccess::PaintTabs(CDC* dc, const FrameColors& colors) {
    const HDC handle = dc->GetSafeHdc();
    const auto& strip = Strip();
    const int border = GetTabBorderSize();
    const Pen black(colors.black);
    const Pen active(GetActiveTabColor());
    const HBRUSH activeBrush = ::CreateSolidBrush(GetActiveTabColor());
    const HGDIOBJ oldPen = ::GetCurrentObject(handle, OBJ_PEN);
    const HGDIOBJ oldBrush = ::GetCurrentObject(handle, OBJ_BRUSH);
    const auto& global = Global();
    const HGDIOBJ oldFont = ::SelectObject(handle, global.fontRegular.m_hObject);
    const int oldMode = ::SetBkMode(handle, TRANSPARENT);
    const COLORREF oldText = ::SetTextColor(handle, global.clrBtnText);

    CRect area = strip.tabs;
    area.InflateRect(1, border);
    const HRGN clip = ::CreateRectRgnIndirect(area);
    const auto draw = [&](int index, bool isActive) {
        auto* tab = GetTabInfo(index);
        if (!tab || !tab->m_bVisible) return;
        m_iCurTab = index;
        ::SelectClipRgn(handle, clip);
        if (m_bFlat) {
            ::SelectObject(handle, PenHandle(black));
            DrawFlatTab(dc, tab, isActive);
        } else {
            Draw3DTab(dc, tab, isActive);
        }
    };
    for (int i = m_iTabsNum - 1; i >= 0; --i) if (i != m_iActiveTab) draw(i, false);
    if (auto* tab = GetTabInfo(m_iActiveTab)) {
        if (m_bFlat || Frame().activeTabBold) ::SelectObject(handle, global.fontBold.m_hObject);
        if (m_bFlat) {
            ::SelectObject(handle, activeBrush);
            ::SetTextColor(handle, GetActiveTabTextColor());
        }
        draw(m_iActiveTab, true);
        if (m_bFlat && tab->m_bVisible && !tab->m_rect.IsRectEmpty()) {
            // The active tab is open to the page.
            ::SelectObject(handle, PenHandle(active));
            const int y = m_location == LOCATION_TOP ? strip.tabs.bottom : strip.tabs.top;
            Line(handle, tab->m_rect.left + 1, y, tab->m_rect.right, y);
        }
    }
    ::SelectClipRgn(handle, nullptr);
    ::DeleteObject(clip);
    ::SelectObject(handle, oldPen);
    ::SelectObject(handle, oldBrush);
    ::DeleteObject(activeBrush);
    ::SelectObject(handle, oldFont);
    ::SetTextColor(handle, oldText);
    ::SetBkMode(handle, oldMode);
}

void TabAccess::Paint(CDC* dc) {
    const HDC handle = dc ? dc->GetSafeHdc() : nullptr;
    if (!handle || !m_hWnd) return;
    auto& strip = Strip();
    auto* visual = CMFCVisualManager::GetInstance();
    FrameColors colors;
    visual->GetTabFrameColors(this, colors.dark, colors.black, colors.highlight, colors.face, colors.darkShadow,
        colors.light, colors.brushFace, colors.brushBlack);
    const Pen dark(colors.dark);
    const int saved = ::SaveDC(handle);
    ::SelectObject(handle, BrushHandle(colors.brushFace));
    ::SelectObject(handle, PenHandle(dark));

    CRect client;
    ::GetClientRect(m_hWnd, client);
    ::GetClipBox(handle, strip.clip);
    ::ExcludeClipRect(handle, strip.page.left, strip.page.top, strip.page.right, strip.page.bottom);
    CRect area = client;
    if (m_location == LOCATION_TOP) area.bottom = strip.tabs.bottom;
    else area.top = strip.tabs.top;
    if (!visual->OnEraseTabsFrame(dc, client, this) && !m_drawFrame && GetTabBorderSize() > 0)
        Fill(handle, client.left, client.top, client.right, client.bottom);
    visual->OnEraseTabsArea(dc, area, this);
    PaintFrame(dc, colors);
    if (GetTabsHeight() > 0) PaintTabs(dc, colors);

    if (m_bFlat && strip.offset > 0) {
        ::SelectObject(handle, PenHandle(dark));
        Line(handle, strip.tabs.left - 1, strip.tabs.top + 1, strip.tabs.left - 1, strip.tabs.bottom - 2);
    }
    if (!strip.splitter.IsRectEmpty()) {
        CRect splitter = strip.splitter;
        ::SelectObject(handle, BrushHandle(colors.brushFace));
        Fill(handle, splitter.left, splitter.top, splitter.right, splitter.bottom);
        Edge(handle, splitter, colors.darkShadow, colors.dark);
        splitter.DeflateRect(1, 1);
        Edge(handle, splitter, colors.highlight, colors.dark);
    }
    if (m_resizeMode != RESIZE_NO) {
        CPen pen;
        pen.Attach(dark.handle);
        visual->OnDrawTabResizeBar(dc, this, m_resizeMode == RESIZE_VERT, m_resizeGrip, colors.brushFace, &pen);
        pen.Detach();
    }
    if (saved) ::RestoreDC(handle, saved);
}

void CMFCTabCtrl::DrawTabs(CDC* dc) {
    TabAccess::Of(*this).Paint(dc);
}

void CMFCTabCtrl::OnPaint() {
    CPaintDC paint(this);
    CRect client;
    ::GetClientRect(m_hWnd, client);
    CDC memory;
    const HBITMAP bitmap = ::CreateCompatibleBitmap(paint.m_hDC, client.Width(), client.Height());
    if (!bitmap || !memory.Attach(::CreateCompatibleDC(paint.m_hDC))) {
        if (bitmap) ::DeleteObject(bitmap);
        OnDraw(&paint);
        return;
    }
    // Drawing the whole control at once avoids flicker.
    const HGDIOBJ old = ::SelectObject(memory.m_hDC, bitmap);
    ::BitBlt(memory.m_hDC, 0, 0, client.Width(), client.Height(), paint.m_hDC, 0, 0, SRCCOPY);
    OnDraw(&memory);
    ::BitBlt(paint.m_hDC, 0, 0, client.Width(), client.Height(), memory.m_hDC, 0, 0, SRCCOPY);
    ::SelectObject(memory.m_hDC, old);
    ::DeleteObject(bitmap);
}

namespace {
void SelectTabAndFocus(CMFCTabCtrl& tabs, int index) {
    const HWND control = tabs.m_hWnd;
    if (!tabs.ActivateTab(index) || CWnd::FromHandlePermanent(control) != &tabs) return;
    auto* page = tabs.GetTabWnd(tabs.GetActiveTab());
    if (page && ::IsWindowVisible(page->GetSafeHwnd())) ::SetFocus(page->GetSafeHwnd());
}
}

void CMFCTabCtrl::OnLButtonDown(UINT flags, CPoint point) {
    if (m_pInPlaceEdit) {
        HandleTabMouse(WM_LBUTTONDOWN, flags, point);
        return;
    }
    if (::PtInRect(TabAccess::Of(*this).Strip().splitter, point)) {
        MembersAt<BOOL>(_mfctabctrl_splitter_prefix) = TRUE;
        ::SetCapture(m_hWnd);
        return;
    }
    if (StartResize(point) || PressTabCloseButton(point)) return;
    const HWND control = m_hWnd;
    HandleTabMouse(WM_LBUTTONDOWN, flags, point);
    // A click on the active tab returns to its document, too.
    if (m_bIsMDITab && CWnd::FromHandlePermanent(control) == this && ::GetCapture() == control) ActivateMDITab();
}

void CMFCTabCtrl::SetTabMaxWidth(int width) {
    TabAccess::Of(*this).Strip().tabMaxWidth = width;
    RecalcLayout();
}

void CMFCTabCtrl::SetActiveTabBoldFont(BOOL bold) {
    TabAccess::Of(*this).Frame().activeTabBold = bold;
    RecalcLayout();
}

BOOL CMFCTabCtrl::OnNotify(WPARAM id, LPARAM notification, LRESULT* result) {
    if (OnNeedTipText(static_cast<UINT>(id), reinterpret_cast<NMHDR*>(notification), result))
        return TRUE;
    return CWnd::OnNotify(id, notification, result);
}

void CMFCTabCtrl::EnableInPlaceEdit(BOOL enable) {
    if (m_bFlat) CMFCBaseTabCtrl::EnableInPlaceEdit(enable);
}

void CMFCTabCtrl::OnLButtonDblClk(UINT flags, CPoint point) {
    if (::PtInRect(m_resizeGrip, point)) return;
    if (::PtInRect(m_closeButtonRect, point)) return;
    if (auto* target = openmfc::detail::Virtual<149>(impl__FindTargetWnd_CMFCTabCtrl__MEAAPEAVCWnd__AEBVCPoint___Z)(this, point)) {
        POINT mapped{point.x, point.y};
        ::MapWindowPoints(m_hWnd, target->m_hWnd, &mapped, 1);
        ::SendMessageW(target->m_hWnd, WM_LBUTTONDBLCLK, flags, MAKELPARAM(mapped.x, mapped.y));
        return;
    }
    CMFCBaseTabCtrl::OnLButtonDblClk(flags, point);
}

void CMFCTabCtrl::OnSize(UINT, int, int) {
    Default();
    const auto* state = FindTabCtrlState(this);
    if (!state || !state->liveLayout) return;
    auto& access = TabAccess::Of(*this);
    const HWND control = m_hWnd;
    access.SizeScrollBar();
    if (access.Overlapping()) access.Strip().offset = access.Strip().firstVisible = 0;
    RecalcLayout();
    if (CWnd::FromHandlePermanent(control) == this && access.Overlapping() && m_iActiveTab >= 0)
        EnsureVisible(m_iActiveTab);
}
void CMFCTabCtrl::EnableTabSwap(BOOL bEnable) {
    m_bEnableTabSwap = EnsureTabCtrlState(this).tabSwapEnabled = bEnable != FALSE;
}
void CMFCTabCtrl::SetTabBorderSize(int nTabBorderSize) {
    CMFCBaseTabCtrl::SetTabBorderSize(nTabBorderSize, TRUE);
}
void CMFCTabCtrl::SetTabsHeight(int nTabHeight) {
    if (nTabHeight > 0) m_nTabsHeight = nTabHeight;
    else CMFCBaseTabCtrl::SetTabsHeight();
    RecalcLayout();
}

// Symbol: ?ActivateMDITab@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__ActivateMDITab_CMFCTabCtrl__QEAAXH_Z(CMFCTabCtrl* pThis, int index)
{
    if (pThis) pThis->ActivateMDITab(index);
}

// Symbol: ?AdjustTabs@CMFCTabCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustTabs_CMFCTabCtrl__MEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) TabAccess::Of(*pThis).PlaceTabs();
}

// Symbol: ?AdjustTabsScroll@CMFCTabCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustTabsScroll_CMFCTabCtrl__MEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) TabAccess::Of(*pThis).ScrollTabs();
}

// Symbol: ?AdjustWndScroll@CMFCTabCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustWndScroll_CMFCTabCtrl__MEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) pThis->CMFCTabCtrl::AdjustWndScroll();
}
// Symbol: ?Create@CMFCTabCtrl@@QEAAHW4Style@1@AEBUtagRECT@@PEAVCWnd@@IW4Location@CMFCBaseTabCtrl@@H@Z
extern "C" int MS_ABI impl__Create_CMFCTabCtrl__QEAAHW4Style_1_AEBUtagRECT__PEAVCWnd__IW4Location_CMFCBaseTabCtrl__H_Z(
    CMFCTabCtrl* pThis, int style, const RECT* pRect, CWnd* pParentWnd,
    unsigned int nID, int location, int bCloseBtn)
{
    return pThis && pRect && pThis->CreateTabs(style, *pRect, pParentWnd, nID, location, bCloseBtn);
}

// Symbol: ?Draw3DTab@CMFCTabCtrl@@MEAAXPEAVCDC@@PEAVCMFCTabInfo@@H@Z
extern "C" void MS_ABI impl__Draw3DTab_CMFCTabCtrl__MEAAXPEAVCDC__PEAVCMFCTabInfo__H_Z(
    CMFCTabCtrl* pThis, CDC* pDC, void* pTabInfo, int bActive)
{
    if (!pThis || !pDC || !pTabInfo) return;
    auto& tabs = TabAccess::Of(*pThis);
    const CRect bounds = static_cast<CMFCTabInfo*>(pTabInfo)->m_rect;
    if (bounds.IsRectEmpty() || (tabs.Overlapping() && bounds.left < tabs.Strip().tabs.left)) return;
    CMFCVisualManager::GetInstance()->OnDrawTab(pDC, bounds, tabs.m_iCurTab, bActive, pThis);
}

// Symbol: ?DrawFlatTab@CMFCTabCtrl@@MEAAXPEAVCDC@@PEAVCMFCTabInfo@@H@Z
extern "C" void MS_ABI impl__DrawFlatTab_CMFCTabCtrl__MEAAXPEAVCDC__PEAVCMFCTabInfo__H_Z(
    CMFCTabCtrl* pThis, CDC* pDC, void* pTabInfo, int bActive)
{
    if (!pThis || !pDC || !pTabInfo) return;
    const CRect bounds = static_cast<CMFCTabInfo*>(pTabInfo)->m_rect;
    CMFCVisualManager::GetInstance()->OnDrawTab(pDC, bounds, TabAccess::Of(*pThis).m_iCurTab, bActive, pThis);
}

// Symbol: ?OnSetCursor@CMFCTabCtrl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCTabCtrl__IEAAHPEAVCWnd__II_Z(
    CMFCTabCtrl* pThis, CWnd*, UINT, UINT)
{
    return pThis && (pThis->SetResizeCursor() || impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Symbol: ?OnSetFocus@CMFCTabCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCTabCtrl__IEAAXPEAVCWnd___Z(
    CMFCTabCtrl* pThis, CWnd* pOldWnd)
{
    if (!pThis) return;
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);
    if (auto* page = pThis->GetActiveWnd()) ::SetFocus(page->GetSafeHwnd());
}

// Symbol: ?OnSettingChange@CMFCTabCtrl@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCTabCtrl__IEAAXIPEB_W_Z(
    CMFCTabCtrl* pThis, unsigned int uFlags, const wchar_t* lpszSection)
{
    if (!pThis) return;
    impl__OnSettingChange_CWnd__IEAAXIPEB_W_Z(pThis, uFlags, lpszSection);
    if (pThis->IsFlatTab()) pThis->RefreshTabs();
}

namespace {
// The members of CMap<UINT, UINT, HICON, HICON>, in the order of afxtempl.h.
struct DocumentIconAssociation {
    UINT command;
    HICON icon;
    DocumentIconAssociation* next;
    UINT hash;
};

struct DocumentIconMap {
    void* vtable = nullptr;
    DocumentIconAssociation** buckets = nullptr;
    UINT bucketCount = 17;
    INT_PTR count = 0;
    DocumentIconAssociation* freeList = nullptr;
    void* blocks = nullptr;
    INT_PTR blockSize = 10;
};

UINT DocumentIconHash(UINT command) {
    const auto key = static_cast<LONG>(command);
    const auto hash = 16807L * (key % 127773L) - 2836L * (key / 127773L);
    return static_cast<UINT>(hash < 0 ? hash + 2147483647L : hash);
}

struct DocumentMenuEntry {
    UINT command;
    int tabId;
    std::wstring label;
    HWND window;
    HICON icon = nullptr;
};

HBITMAP DocumentMenuBitmap(HICON icon) {
    const int width = ::GetSystemMetrics(SM_CXSMICON);
    const int height = ::GetSystemMetrics(SM_CYSMICON);
    if (width <= 0 || height <= 0) return nullptr;
    std::vector<DWORD> onBlack(static_cast<size_t>(width) * height);
    BITMAPINFO format{};
    format.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format.bmiHeader.biWidth = width;
    format.bmiHeader.biHeight = -height;
    format.bmiHeader.biPlanes = 1;
    format.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(nullptr, &format, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return nullptr;
    const HDC dc = ::CreateCompatibleDC(nullptr);
    if (!dc) {
        ::DeleteObject(bitmap);
        return nullptr;
    }
    const HGDIOBJ old = ::SelectObject(dc, bitmap);
    auto* pixels = static_cast<DWORD*>(bits);
    std::fill_n(pixels, onBlack.size(), 0);
    const BOOL drewBlack = ::DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
    ::GdiFlush();
    std::copy_n(pixels, onBlack.size(), onBlack.begin());
    std::fill_n(pixels, onBlack.size(), 0x00ffffff);
    const BOOL drewWhite = ::DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
    ::GdiFlush();
    // The difference between the two backgrounds gives the transparency for
    // both alpha-channel icons and older icons with a separate AND mask.
    for (size_t i = 0; i < onBlack.size(); ++i) {
        const int background = static_cast<int>(pixels[i] & 0xff) - static_cast<int>(onBlack[i] & 0xff);
        const DWORD alpha = static_cast<DWORD>(255 - (std::clamp)(background, 0, 255));
        pixels[i] = (alpha << 24) | (onBlack[i] & 0x00ffffff);
    }
    ::SelectObject(dc, old);
    ::DeleteDC(dc);
    if (drewBlack && drewWhite) return bitmap;
    ::DeleteObject(bitmap);
    return nullptr;
}

CContextMenuManager* DocumentContextMenuManager() {
    struct AppAccess : CWinAppEx { using CWinAppEx::m_pContextMenuManager; };
    auto* app = AfxGetApp();
    return app && app->IsKindOf(impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ())
        ? static_cast<AppAccess*>(static_cast<CWinAppEx*>(app))->m_pContextMenuManager : nullptr;
}

std::wstring DocumentMenuLabel(const std::wstring& label) {
    std::wstring text;
    for (std::size_t i = 0; i < label.size(); ++i) {
        text += label[i];
        if (label[i] != L'&') continue;
        text += L'&';
        if (i + 1 < label.size() && label[i + 1] == L'&') ++i;
    }
    return text;
}
}

// Symbol: ?m_mapDocIcons@CMFCTabCtrl@@1V?$CMap@IIPEAUHICON__@@PEAU1@@@A
extern "C" DocumentIconMap impl__m_mapDocIcons_CMFCTabCtrl__1V__CMap_IIPEAUHICON____PEAU1___A{};

namespace {
class DocumentMenuIcons {
public:
    explicit DocumentMenuIcons(const std::vector<DocumentMenuEntry>& entries)
        : m_associations(entries.size()) {
        for (size_t i = 0; i < entries.size(); ++i) {
            const auto& entry = entries[i];
            if (!entry.icon) continue;
            const UINT hash = DocumentIconHash(entry.command);
            auto*& bucket = m_buckets[hash % ARRAYSIZE(m_buckets)];
            m_associations[i] = {entry.command, entry.icon, bucket, hash};
            bucket = &m_associations[i];
            ++m_map.count;
        }
        m_map.buckets = m_buckets;
        m_previous = s_active;
        s_active = &m_map;
        ::AcquireSRWLockExclusive(&s_exportLock);
        m_previousExport = s_lastExport;
        s_lastExport = this;
        impl__m_mapDocIcons_CMFCTabCtrl__1V__CMap_IIPEAUHICON____PEAU1___A = m_map;
        ::ReleaseSRWLockExclusive(&s_exportLock);
    }

    ~DocumentMenuIcons() {
        s_active = m_previous;
        ::AcquireSRWLockExclusive(&s_exportLock);
        auto** entry = &s_lastExport;
        while (*entry != this) entry = &(*entry)->m_previousExport;
        *entry = m_previousExport;
        impl__m_mapDocIcons_CMFCTabCtrl__1V__CMap_IIPEAUHICON____PEAU1___A =
            s_lastExport ? s_lastExport->m_map : DocumentIconMap{};
        ::ReleaseSRWLockExclusive(&s_exportLock);
    }

    static const DocumentIconMap* Active() { return s_active; }

private:
    static inline thread_local const DocumentIconMap* s_active = nullptr;
    static inline SRWLOCK s_exportLock = SRWLOCK_INIT;
    static inline DocumentMenuIcons* s_lastExport = nullptr;
    const DocumentIconMap* m_previous = nullptr;
    DocumentMenuIcons* m_previousExport = nullptr;
    DocumentIconMap m_map;
    DocumentIconAssociation* m_buckets[17]{};
    std::vector<DocumentIconAssociation> m_associations;
};
}

void CMFCTabCtrl::EnableTabDocumentsMenu(BOOL enable) {
    auto& access = TabAccess::Of(*this);
    access.Documents().menu = EnsureTabCtrlState(this).documentsMenu = enable;
    if (!m_hWnd) return;
    auto& strip = access.Strip();
    // Flat tabs keep the arrow that belongs to the state before the layout.
    if (m_bFlat) impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(this);
    if (enable) {
        RecalcLayout();
        strip.offset = strip.firstVisible = 0;
    } else {
        strip.offset = strip.firstVisible = 0;
        RecalcLayout();
    }
    if (!m_bFlat) impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(this);
    if (m_iActiveTab >= 0) EnsureVisible(m_iActiveTab);
}

HICON CMFCTabCtrl::GetDocumentIcon(UINT command) {
    const auto* map = DocumentMenuIcons::Active();
    if (!map) return nullptr;
    const UINT hash = DocumentIconHash(command);
    for (auto* entry = map->buckets[hash % map->bucketCount]; entry; entry = entry->next) {
        if (entry->command == command) return entry->icon;
    }
    return nullptr;
}

// Symbol: ?GetDocumentIcon@CMFCTabCtrl@@SAPEAUHICON__@@I@Z
extern "C" HICON MS_ABI impl__GetDocumentIcon_CMFCTabCtrl__SAPEAUHICON____I_Z(UINT command) {
    return CMFCTabCtrl::GetDocumentIcon(command);
}

void CMFCTabCtrl::OnShowTabDocumentsMenu(CPoint point) {
    const HWND control = m_hWnd;
    auto* manager = DocumentContextMenuManager();
    const auto* state = FindTabCtrlState(this);
    if (!control || !manager || !state) return;

    std::vector<DocumentMenuEntry> entries;
    for (size_t i = 0; i < state->tabs.size(); ++i) {
        const auto& tab = state->tabs[i];
        if (!tab.visible || tab.temporary || !tab.window || !tab.window->m_hWnd) continue;
        entries.push_back({UINT(-100) - static_cast<UINT>(i), tab.id, DocumentMenuLabel(tab.label),
            tab.window->m_hWnd, tab.windowIcon});
    }
    if (entries.empty()) return;
    std::stable_sort(entries.begin(), entries.end(), [](const auto& left, const auto& right) {
        return _wcsicmp(left.label.c_str(), right.label.c_str()) < 0;
    });

    using MenuBitmap = std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&::DeleteObject)>;
    std::vector<MenuBitmap> bitmaps;
    bitmaps.reserve(entries.size());
    CMenu menu;
    if (!menu.CreatePopupMenu()) return;
    for (auto& item : entries) {
        if (!item.icon && ::IsWindow(item.window)) {
            item.icon = reinterpret_cast<HICON>(::SendMessageW(item.window, WM_GETICON, ICON_SMALL, 0));
            if (!item.icon) item.icon = reinterpret_cast<HICON>(::GetClassLongPtrW(item.window, GCLP_HICONSM));
        }
        if (!menu.AppendMenu(MF_STRING, item.command, item.label.c_str()) || !item.icon) continue;
        MenuBitmap bitmap(DocumentMenuBitmap(item.icon), &::DeleteObject);
        if (!bitmap) continue;
        MENUITEMINFOW information{sizeof(MENUITEMINFOW)};
        information.fMask = MIIM_BITMAP;
        information.hbmpItem = bitmap.get();
        if (::SetMenuItemInfoW(menu.m_hMenu, item.command, FALSE, &information))
            bitmaps.push_back(std::move(bitmap));
    }
    if (CWnd::FromHandlePermanent(control) != this) return;

    manager = DocumentContextMenuManager();
    if (!manager) return;
    UINT command;
    {
        const DocumentMenuIcons icons(entries);
        command = manager->TrackPopupMenu(menu.m_hMenu, point.x, point.y, this, FALSE);
    }
    if (CWnd::FromHandlePermanent(control) != this) return;
    const auto selected = std::find_if(entries.begin(), entries.end(), [command](const auto& entry) {
        return entry.command == command;
    });
    state = FindTabCtrlState(this);
    if (selected == entries.end() || !state) return;
    const auto tab = std::find_if(state->tabs.begin(), state->tabs.end(), [&selected](const auto& candidate) {
        return candidate.id == selected->tabId && candidate.window && candidate.window->m_hWnd == selected->window;
    });
    if (tab != state->tabs.end()) SelectTabAndFocus(*this, static_cast<int>(tab - state->tabs.begin()));
}

// Symbol: ?OnShowTabDocumentsMenu@CMFCTabCtrl@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnShowTabDocumentsMenu_CMFCTabCtrl__UEAAXVCPoint___Z(
    CMFCTabCtrl* pThis, CPoint point) {
    if (pThis) pThis->CMFCTabCtrl::OnShowTabDocumentsMenu(point);
}

// Symbol: ?OnSize@CMFCTabCtrl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCTabCtrl__IEAAXIHH_Z(
    CMFCTabCtrl* pThis, unsigned int nType, int cx, int cy)
{
    if (pThis) pThis->OnSize(nType, cx, cy);
}

// Symbol: ?OnSysColorChange@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis)
{
    if (!pThis) return;
    impl__OnSysColorChange_CMFCBaseTabCtrl__IEAAXXZ(pThis);
    if (pThis->m_hWnd) impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(pThis);
}

// Symbol: ?OnUpdateToolTips@CMFCTabCtrl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CMFCTabCtrl__IEAA_J_K_J_Z(
    CMFCTabCtrl* pThis, WPARAM types, LPARAM param)
{
    return pThis ? pThis->OnUpdateToolTips(types, param) : 0;
}

// Symbol: ?OnWindowPosChanged@CMFCTabCtrl@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCTabCtrl* pThis, WINDOWPOS* pWndPos)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->MarkTabPositionChanged();
    if (pWndPos && openmfc::detail::Virtual<190>(impl__IsMDITabGroup_CMFCTabCtrl__UEBAHXZ)(pThis)) pWndPos->hwndInsertAfter = HWND_BOTTOM;
}

// Symbol: ?OnWindowPosChanging@CMFCTabCtrl@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCTabCtrl* pThis, WINDOWPOS* pWndPos)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pWndPos && openmfc::detail::Virtual<190>(impl__IsMDITabGroup_CMFCTabCtrl__UEBAHXZ)(pThis)) pWndPos->hwndInsertAfter = HWND_BOTTOM;
}

// Symbol: ?PreTranslateMessage@CMFCTabCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCTabCtrl__UEAAHPEAUtagMSG___Z(
    CMFCTabCtrl* pThis, MSG* pMsg)
{
    return pThis && pThis->CMFCTabCtrl::PreTranslateMessage(pMsg);
}

// Symbol: ?RecalcLayout@CMFCTabCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCTabCtrl__UEAAXXZ(CMFCTabCtrl* pThis)
{
    if (pThis) pThis->CMFCTabCtrl::RecalcLayout();
}

// Symbol: ?ReposButtons@CMFCTabCtrl@@IEAAXVCPoint@@VCSize@@HH@Z
extern "C" void MS_ABI impl__ReposButtons_CMFCTabCtrl__IEAAXVCPoint__VCSize__HH_Z(
    CMFCTabCtrl* pThis, CPoint pt, CSize sizeButton, int bHide, int nButtonMargin)
{
    if (!pThis) return;
    auto& tabs = TabAccess::Of(*pThis);
    auto& list = tabs.m_lstButtons;
    bool first = true;
    for (auto position = list.GetHeadPosition(); position != nullptr; first = false) {
        const HWND window = list.GetNext(position);
        const bool close = window == tabs.m_buttons[4].m_hWnd;
        CRect bounds;
        if (!bHide && !(first && tabs.Documents().menu) &&
            !(close && (!tabs.m_tabCloseButton || tabs.m_activeTabCloseButton))) {
            bounds = CRect(pt.x, pt.y, pt.x + sizeButton.cx, pt.y + sizeButton.cy);
            // Overlapping tabs lie between the first button and the others.
            if (first && tabs.Overlapping() && !tabs.m_bFlat)
                bounds.OffsetRect(tabs.Strip().tabs.left - sizeButton.cx - 1 - pt.x, 0);
            else
                pt.x += sizeButton.cx + nButtonMargin;
        }
        ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
            SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Symbol: ?SetActiveTab@CMFCTabCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(
    CMFCTabCtrl* pThis, int iTab)
{
    return pThis && pThis->ActivateTab(iTab);
}

// Symbol: ?SetActiveTabBoldFont@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__SetActiveTabBoldFont_CMFCTabCtrl__QEAAXH_Z(CMFCTabCtrl* pThis, BOOL enable)
{
    if (!pThis) return;
    pThis->SetActiveTabBoldFont(enable);
}

// Symbol: ?SetDrawFrame@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDrawFrame_CMFCTabCtrl__QEAAXH_Z(
    CMFCTabCtrl* pThis, BOOL draw)
{
    if (pThis) pThis->SetDrawFrame(draw);
}

// Symbol: ?SetImageList@CMFCTabCtrl@@UEAAHIHK@Z
extern "C" int MS_ABI impl__SetImageList_CMFCTabCtrl__UEAAHIHK_Z(
    CMFCTabCtrl* pThis, unsigned int nBitmapID, int cx, unsigned long clrTransparent)
{
    if (!pThis) return FALSE;
    return impl__SetImageList_CMFCBaseTabCtrl__UEAAHIHK_Z(
        static_cast<CMFCBaseTabCtrl*>(pThis), nBitmapID, cx, clrTransparent);
}

// Symbol: ?SetImageList@CMFCTabCtrl@@UEAAHPEAU_IMAGELIST@@@Z
extern "C" int MS_ABI impl__SetImageList_CMFCTabCtrl__UEAAHPEAU_IMAGELIST___Z(
    CMFCTabCtrl* pThis, HIMAGELIST hImageList)
{
    if (!pThis) return FALSE;
    return impl__SetImageList_CMFCBaseTabCtrl__UEAAHPEAU_IMAGELIST___Z(
        static_cast<CMFCBaseTabCtrl*>(pThis), hImageList);
}

// Symbol: ?SetResizeMode@CMFCTabCtrl@@QEAAXW4ResizeMode@1@@Z
extern "C" void MS_ABI impl__SetResizeMode_CMFCTabCtrl__QEAAXW4ResizeMode_1__Z(
    CMFCTabCtrl* pThis, int mode)
{
    if (pThis) pThis->SetResizeMode(static_cast<CMFCTabCtrl::ResizeMode>(mode));
}

// Symbol: ?SetScrollButtons@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl* pThis)
{
    if (!pThis) return;
    auto& tabs = TabAccess::Of(*pThis);
    auto& left = tabs.m_buttons[0];
    auto& right = tabs.m_buttons[1];
    if (!left.m_hWnd) return;
    const int state = tabs.Overlapping() ? ImageBlack : ImageWhite;
    const bool documents = tabs.Documents().menu != FALSE;
    constexpr int repeat = 50;
    SetImage(left, ArrowLeftTab3d, state, ArrowLeftDisabledTab3d);
    impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(&left, documents || tabs.Overlapping() ? 0 : repeat);
    if (documents) SetImage(right, tabs.Documents().hidden ? ArrowDownBold : ArrowDownLarge, state, ArrowDownLarge);
    else SetImage(right, ArrowRightTab3d, state, ArrowRightDisabledTab3d);
    impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(&right, documents || tabs.Overlapping() ? 0 : repeat);
    right.SetTooltip(documents ? L"Active Files" : TabText(scrollRightText, L"Scroll Right").c_str());
    SetImage(tabs.m_buttons[4], CloseImage, state);
}

// Symbol: ?SetTabMaxWidth@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTabMaxWidth_CMFCTabCtrl__QEAAXH_Z(CMFCTabCtrl* pThis, int width)
{
    if (pThis) pThis->SetTabMaxWidth(width);
}

// Symbol: ?StopResize@CMFCTabCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__StopResize_CMFCTabCtrl__QEAAXH_Z(CMFCTabCtrl* pThis, BOOL cancel)
{
    if (pThis) pThis->StopResize(cancel);
}

// Symbol: ?SwapTabs@CMFCTabCtrl@@UEAAXHH@Z
extern "C" void MS_ABI impl__SwapTabs_CMFCTabCtrl__UEAAXHH_Z(CMFCTabCtrl* pThis, int first, int second)
{
    if (pThis) pThis->CMFCTabCtrl::SwapTabs(first, second);
}

// Symbol: ?SynchronizeScrollBar@CMFCTabCtrl@@QEAAHPEAUtagSCROLLINFO@@@Z
extern "C" int MS_ABI impl__SynchronizeScrollBar_CMFCTabCtrl__QEAAHPEAUtagSCROLLINFO___Z(
    CMFCTabCtrl* pThis, SCROLLINFO* info)
{
    return pThis && pThis->SynchronizeScrollBar(info);
}
// Symbol: ?UpdateScrollButtonsState@CMFCTabCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateScrollButtonsState_CMFCTabCtrl__IEAAXXZ(
    CMFCTabCtrl* pThis)
{
    if (pThis) TabAccess::Of(*pThis).ShowScrollRange();
}

BOOL CMFCTabCtrl::InitializeTabControls() {
    if (!m_hWnd) return FALSE;
    const RECT empty{};
    if (m_bSharedScroll && !m_wndScrollWnd.m_hWnd &&
        !m_wndScrollWnd.Create(WS_CHILD | WS_VISIBLE | SBS_HORZ | WS_DISABLED, empty, this, UINT(-1))) return FALSE;
    if (!m_bScroll || !m_lstButtons.IsEmpty()) return TRUE;

    enum { Left, Right, First, Last, Close };
    struct { int button; int image; int repeat; UINT text; const wchar_t* fallback; } const buttons[] = {
        {First, ArrowFirst, 0, 0, nullptr},
        {Left, ArrowLeftLarge, 50, scrollLeftText, L"Scroll Left"},
        {Right, ArrowRightLarge, 50, scrollRightText, L"Scroll Right"},
        {Last, ArrowLast, 0, 0, nullptr},
        {Close, CloseImage, 0, closeText, L"Close"},
    };
    for (const auto& item : buttons) {
        if (!m_bFlat && (item.button == First || item.button == Last)) continue;
        auto& button = m_buttons[item.button];
        if (!button.Create(L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, empty, this, UINT(-1))) {
            DestroyTabControls();
            return FALSE;
        }
        m_lstButtons.AddTail(button.GetSafeHwnd());
        button.m_bDrawFocus = FALSE;
        button.m_nFlatStyle = 1;
        SetImage(button, item.image, ImageBlack);
        impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(&button, item.repeat);
        if (!m_bFlat && item.fallback) button.SetTooltip(TabText(item.text, item.fallback).c_str());
    }
    if (!m_bFlat) impl__SetScrollButtons_CMFCTabCtrl__IEAAXXZ(this);
    return TRUE;
}

void CMFCTabCtrl::DestroyTabControls() {
    m_lstButtons.RemoveAll();
    for (auto& button : m_buttons) if (button.m_hWnd) button.DestroyWindow();
    if (m_wndScrollWnd.m_hWnd) m_wndScrollWnd.DestroyWindow();
}

BOOL CMFCTabCtrl::HandleTabCommand(HWND source) {
    return TabAccess::Of(*this).Command(source);
}

BOOL CMFCTabCtrl::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    if (m_pInPlaceEdit) return CMFCBaseTabCtrl::PreTranslateMessage(message);
    if (message->message == WM_KEYDOWN && message->wParam == VK_TAB && ::GetKeyState(VK_CONTROL) < 0) {
        const int count = GetTabsCount();
        const int step = ::GetKeyState(VK_SHIFT) < 0 ? -1 : 1;
        int index = GetActiveTab();
        for (int n = 0; n < count; ++n) {
            index = (index + step + count) % count;
            const auto* tab = GetTabInfo(index);
            if (tab && tab->m_bVisible) {
                SelectTabAndFocus(*this, index);
                return TRUE;
            }
        }
    }
    if (message->message >= WM_MOUSEFIRST && message->message <= WM_MOUSELAST) {
        for (auto* tooltip : {m_labelTooltip, m_closeTooltip}) {
            if (tooltip && tooltip->GetSafeHwnd())
                ::SendMessageW(tooltip->m_hWnd, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(message));
        }
    }
    return CMFCBaseTabCtrl::PreTranslateMessage(message);
}

// ---- functions that the public header defines inline ---------------------------
int CMFCTabCtrl::GetTabsHeight() const {
    if (!m_bSharedScroll) {
        const int visible = GetVisibleTabsNum();
        if ((m_bHideSingleTab && visible <= 1) || (TabAccess::Of(*this).Frame().hideNoTabs && !visible)) return 0;
    }
    return m_nTabsHeight;
}
void CMFCTabCtrl::GetTabsRect(CRect& rect) const {
    rect = TabAccess::Of(*this).Strip().tabs;
}
void CMFCTabCtrl::GetTabArea(CRect& top, CRect& bottom) const {
    top.SetRectEmpty();
    bottom.SetRectEmpty();
    GetTabsRect(GetLocation() == LOCATION_TOP ? top : bottom);
}
int CMFCTabCtrl::GetFirstVisibleTabNum() const {
    return m_arTabIndices.GetSize() == m_arTabs.GetSize() && m_arTabIndices.GetSize() > 0
        ? m_arTabIndices[0] : TabAccess::Of(*this).Strip().firstVisible;
}
