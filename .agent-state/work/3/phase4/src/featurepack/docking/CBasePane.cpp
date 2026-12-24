// CBasePane: the base class of all dockable windows.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/MfccoreSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <cstring>
#include <mutex>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ();
extern "C" {
extern int impl__m_bMultiThreaded_CBasePane__2HA;
extern unsigned int impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A;
extern unsigned int impl__AFX_WM_TOOLBARMENU__3IA;
extern unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* data);
void MS_ABI impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(void* data);

CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
CSettingsStore& MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* owner, int admin, int readOnly);
CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* result, const wchar_t* postfix, const wchar_t* profile);

void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* window, CString* text);
void MS_ABI impl__OnResizePane_CDockingPanesRow__UEAAXPEAVCBasePane___Z(void* row, CBasePane* pane);
int MS_ABI impl__ShowTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z(CBaseTabbedPane* group, CWnd* pane, int show, int delay, int activate);
void MS_ABI impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(CDockingManager* manager, CPoint point);
int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* manager, CBasePane* pane, int tail, int autoHide, int insertForOuterEdge);
int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* manager, CBasePane* pane, CBasePane* target, int after);
void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* manager, CBasePane* pane, int destroy, int adjustLayout, int autoHide, CBasePane* replacement);
void MS_ABI impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CDockingManager* manager, CBasePane* pane, unsigned int dockBarId, const RECT* bounds);
void MS_ABI impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CMDIChildWndEx* frame, CBasePane* pane, unsigned int dockBarId, const RECT* bounds);
void MS_ABI impl__AdjustDockingLayout_COleIPFrameWndEx__UEAAXPEAX_Z(void* frame, void* positions);
}

namespace {
using openmfc::detail::Virtual;
using openmfc::detail::mfccore::DockingManagerForFrame;

constexpr DWORD canFloat = 0x1, canAutoHide = 0x2, canResize = 0x4, canClose = 0x8;   // AFX_CBRS_*

template<class Class> Class* As(CWnd* window) {
    return window && window->IsKindOf(RUNTIME_CLASS(Class)) ? static_cast<Class*>(window) : nullptr;
}

CWnd* ParentOf(HWND window) {
    return static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(window)));
}

CWnd* DockSiteFrame(const CBasePane* pane) { return reinterpret_cast<CWnd*>(pane->m_pDockSite); }

bool HasVisibleStyle(const CBasePane* pane) {
    return pane->m_hWnd && (pane->GetStyle() & WS_VISIBLE);
}

// The global data of the user interface, which the first user initializes.
BYTE* GlobalData() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    BOOL& initialized = *reinterpret_cast<BOOL*>(data);
    if (!initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        initialized = TRUE;
    }
    return data;
}

bool AccessibilitySupported() {
    constexpr size_t enableAccessibility = 632;   // AFX_GLOBAL_DATA::m_bEnableAccessibility
    return *reinterpret_cast<const BOOL*>(GlobalData() + enableAccessibility) != FALSE;
}

// The tab control with this pane or with the adapter around it.
CMFCBaseTabCtrl* TabControl(const CBasePane* pane, HWND& tab) {
    tab = pane->m_hWnd;
    if (!tab) return nullptr;
    CWnd* parent = ParentOf(tab);
    if (parent && parent->IsKindOf(impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ())) {
        tab = parent->m_hWnd;
        parent = ParentOf(tab);
    }
    return As<CMFCBaseTabCtrl>(parent);
}

CBaseTabbedPane* ParentTabbedPane(const CBasePane* pane) {
    if (!pane->IsTabbed()) return nullptr;
    return As<CBaseTabbedPane>(ParentOf(::GetParent(pane->m_hWnd)));
}

void ShowTabOf(CBasePane* pane, BOOL show, BOOL delay, BOOL activate) {
    HWND tab;
    if (auto* group = ParentTabbedPane(pane)) {
        Virtual<243>(impl__ShowTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z)(group, pane, show, delay, activate);
    } else if (auto* tabs = TabControl(pane, tab)) {
        const int index = tabs->GetTabFromHwnd(tab);
        if (index >= 0) tabs->ShowTab(index, show, !delay, activate);
    }
}

void AdjustFrameLayout(CWnd* window, HDWP positions) {
    if (auto* frame = As<CFrameWndEx>(window)) frame->AdjustDockingLayout(positions);
    else if (auto* mdiFrame = As<CMDIFrameWndEx>(window)) mdiFrame->AdjustDockingLayout(positions);
    else if (auto* child = As<CMDIChildWndEx>(window)) child->AdjustDockingLayout(positions);
    else if (auto* container = As<COleCntrFrameWndEx>(window)) container->AdjustDockingLayout(positions);
    else if (window && DockingManagerForFrame(window))   // both kinds of in-place frames
        Virtual<123>(impl__AdjustDockingLayout_COleIPFrameWndEx__UEAAXPEAX_Z)(static_cast<void*>(window), positions);
}

// The section of the application's settings with the state of a pane.
CString StateSection(const CBasePane* pane, LPCWSTR profile, int index, UINT id) {
    CString path;
    path.~CString();
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &path, L"BasePanes", profile);
    if (index == -1) index = pane->GetDlgCtrlID();
    CString section;
    if (id == UINT(-1)) section.Format(L"%sBasePane-%d", path.GetString(), index);
    else section.Format(L"%sBasePane-%d%x", path.GetString(), index, id);
    return section;
}

// Has the layout of CSettingsStoreSP.
struct StoreOwner {
    CSettingsStore* store = nullptr;
    DWORD_PTR userData = 0;

    ~StoreOwner() { delete store; }
    CSettingsStore& Create(BOOL readOnly) {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(this, FALSE, readOnly);
    }
};

constexpr LPCWSTR visibleValue = L"IsVisible";

// A child id of 0 is the pane itself. The program describes its other
// children in OnSetAccData.
bool IsSelf(const VARIANT* child) { return child->vt == VT_I4 && child->lVal == CHILDID_SELF; }
bool IsChild(const VARIANT* child) { return child->vt == VT_I4 && child->lVal != CHILDID_SELF; }

HRESULT ReturnText(const CString& text, BSTR* result) {
    if (!result) return E_INVALIDARG;
    *result = text.AllocSysString();
    return S_OK;
}

HRESULT ReturnWindowText(const CBasePane* pane, BSTR* result) {
    CString text;
    if (pane->m_hWnd) impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pane, &text);
    return ReturnText(text, result);
}

HRESULT ReturnChildText(CBasePane* pane, const VARIANT* child, CString CAccessibilityData::*member, BSTR* result) {
    pane->OnSetAccData(child->lVal);
    const CString& text = pane->m_AccData.*member;
    return text.IsEmpty() ? S_FALSE : ReturnText(text, result);
}

HRESULT ReturnNumber(LONG number, VARIANT* result) {
    result->vt = VT_I4;
    result->lVal = number;
    return S_OK;
}
}  // namespace

CBasePane::CBasePane()
    : m_bVisible(FALSE), m_bRecentVisibleState(FALSE), m_bIsRestoredFromRegistry(FALSE), m_bIsDlgControl(FALSE),
      m_bIsMDITabbed(FALSE), m_bEnableIDChecking(TRUE), m_dwEnabledAlignment(0), m_dwStyle(0),
      m_dwControlBarStyle(0), m_pDockSite(nullptr), m_rectBar(0, 0, 0, 0), m_pParentDockBar(nullptr),
      m_pDockBarRow(nullptr), m_dockMode(0), m_lpszBarTemplateName(nullptr), m_sizeDialog(0, 0) {
    EnableActiveAccessibility();
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    PaneCoreState& state = g_paneCoreState_Mfccore[this];
    state.canFloat = FALSE;
    state.canAutoHide = FALSE;
    state.hasGripper = FALSE;
}

CBasePane::~CBasePane() {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore.erase(this);
}

BOOL CBasePane::CanAcceptPane(const CBasePane*) const { return FALSE; }
BOOL CBasePane::CanAutoHide() const { return m_dwControlBarStyle & canAutoHide; }
BOOL CBasePane::CanBeAttached() const { return FALSE; }
BOOL CBasePane::CanBeClosed() const { return m_dwControlBarStyle & canClose; }
BOOL CBasePane::CanBeDocked() const { return TRUE; }
BOOL CBasePane::CanBeFloating() const { return CanFloat(); }
BOOL CBasePane::CanBeResized() const { return m_dwControlBarStyle & canResize; }

BOOL CBasePane::CanFloat() const {
    if (IsTabbed()) {
        HWND tab;
        auto* tabs = TabControl(this, tab);
        const int index = tabs ? tabs->GetTabFromHwnd(tab) : -1;
        if (index >= 0 && !tabs->IsTabDetachable(index)) return FALSE;
    }
    return m_dwControlBarStyle & canFloat;
}

BOOL CBasePane::DoesAllowSiblingBars() const { return TRUE; }

BOOL CBasePane::HasGripper() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.hasGripper : FALSE;
}

BOOL CBasePane::IsAccessibilityCompatible() { return TRUE; }

void CBasePane::SetPaneAlignment(DWORD dwAlignment) {
    m_dwStyle = (m_dwStyle & ~CBRS_ALIGN_ANY) | dwAlignment;
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore[this].alignment = dwAlignment;
}

// The frame edge where the docking manager put the pane, 0 when it has none.
DWORD CBasePane::GetPaneAlignment() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.alignment : 0;
}

void* CBasePane::SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra) {
    {
        // The docking manager restores this position.
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        CRect& rect = g_paneCoreState_Mfccore[this].recentRect;
        if (!(nFlags & SWP_NOMOVE)) rect.OffsetRect(x - rect.left, y - rect.top);
        if (!(nFlags & SWP_NOSIZE)) {
            rect.right = rect.left + std::max(0, cx);
            rect.bottom = rect.top + std::max(0, cy);
        }
    }
    if (!m_hWnd) return pExtra;
    const HWND after = pWndInsertAfter ? pWndInsertAfter->m_hWnd : nullptr;
    if (pExtra) return ::DeferWindowPos(static_cast<HDWP>(pExtra), m_hWnd, after, x, y, cx, cy, nFlags);
    ::SetWindowPos(m_hWnd, after, x, y, cx, cy, nFlags);
    return nullptr;
}

CSize CBasePane::CalcFixedLayout(BOOL bStretch, BOOL bHorz) {
    constexpr int unlimited = 32767;
    return CSize(bStretch && bHorz ? unlimited : 0, bStretch && !bHorz ? unlimited : 0);
}

void CBasePane::RecalcLayout() {}

// Symbol: ?CreateEx@CBasePane@@UEAAHKPEB_W0KAEBUtagRECT@@PEAVCWnd@@IKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CBasePane* pThis, unsigned long dwStyleEx, const wchar_t* lpszClassName, const wchar_t* lpszWindowName, unsigned long dwStyle,
    const RECT& rect, CWnd* pParentWnd, unsigned int nID, DWORD controlBarStyle, CCreateContext* pContext) {
    if (!pParentWnd) return FALSE;
    pThis->SetPaneStyle(pThis->GetPaneStyle() | dwStyle);
    pThis->m_dwControlBarStyle = controlBarStyle;
    if (!pThis->CWnd::CreateEx(dwStyleEx, lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext))
        return FALSE;
    pThis->m_hWndOwner = pParentWnd->GetSafeHwnd();
    pThis->m_bIsDlgControl = pParentWnd->IsKindOf(RUNTIME_CLASS(CDialog));
    pThis->m_pDockSite = reinterpret_cast<CDockSite*>(pThis->GetParentFrame());
    return TRUE;
}

namespace {
// A pane in a rebar is shown and hidden together with its band.
void ShowBandOf(const CBasePane& pane, BOOL show) {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane.m_hWnd)));
    if (!parent || !parent->IsKindOf(impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ())) return;
    const HWND rebar = parent->m_hWnd;
    const int count = static_cast<int>(::SendMessageW(rebar, RB_GETBANDCOUNT, 0, 0));
    for (int i = 0; i < count; ++i) {
        REBARBANDINFOW band{};
        band.cbSize = REBARBANDINFOW_V6_SIZE;
        band.fMask = RBBIM_CHILD;
        if (!::SendMessageW(rebar, RB_GETBANDINFOW, i, reinterpret_cast<LPARAM>(&band)) || band.hwndChild != pane.m_hWnd) continue;
        ::SendMessageW(rebar, RB_SHOWBAND, i, show);
        return;
    }
}
}

// Symbol: ?ShowPane@CBasePane@@UEAAXHHH@Z
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane* pThis, int bShow, int bDelay, int bActivate) {
    const int command = bShow ? SW_SHOWNA : SW_HIDE;
    const bool floating = pThis->IsFloating();
    if (pThis->IsTabbed()) {
        ShowTabOf(pThis, bShow, bDelay, bActivate);
        return;
    }
    if (!pThis->m_hWnd) return;
    ::ShowWindow(pThis->m_hWnd, command);
    if (!floating) {
        if (bDelay) return;
        ShowBandOf(*pThis, bShow);
        // The rows of a dock site close the gap of a hidden bar.
        if (pThis->m_pDockBarRow) openmfc::detail::mfccore::RelayoutBarOwner(*pThis);
        pThis->AdjustDockingLayout(nullptr);
    } else if (!bShow || !bDelay) {
        // The mini frame, or an adapter inside of it.
        ::ShowWindow(::GetParent(pThis->m_hWnd), command);
    }
}

// Symbol: ?GetRuntimeClass@CBasePane@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CBasePane__UEBAPEAUCRuntimeClass__XZ(const CBasePane*) {
    return CBasePane::GetThisClass();
}

// Symbol: ?GetThisClass@CBasePane@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ() {
    return CBasePane::GetThisClass();
}

// Symbol: ?accHitTest@CBasePane@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CBasePane__UEAAJJJPEAUtagVARIANT___Z(
    CBasePane* pThis, long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild) return E_INVALIDARG;
    const LONG point = MAKELPARAM(xLeft, yTop);
    pThis->OnSetAccData(point);
    return ReturnNumber(pThis->m_AccData.m_nAccHit ? point : CHILDID_SELF, pvarChild);
}

// Symbol: ?accLocation@CBasePane@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z(
    CBasePane* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight,
    const VARIANT* pvarChild)
{
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    CRect bounds(0, 0, 0, 0);
    if (IsSelf(pvarChild)) {
        if (pThis->m_hWnd) pThis->GetWindowRect(bounds);
    } else if (IsChild(pvarChild)) {
        pThis->OnSetAccData(pvarChild->lVal);
        bounds = pThis->m_AccData.m_rectAccLocation;
    } else {
        return S_OK;
    }
    *pxLeft = bounds.left;
    *pyTop = bounds.top;
    *pcxWidth = bounds.Width();
    *pcyHeight = bounds.Height();
    return S_OK;
}

// Symbol: ?accSelect@CBasePane@@UEAAJJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z(
    CBasePane* pThis, long flagsSelect, const VARIANT* pvarChild)
{
    // Only the standard object of the window can select, once a client asked for it.
    return pThis->m_pStdObject ? pThis->m_pStdObject->accSelect(flagsSelect, *pvarChild) : E_INVALIDARG;
}

// Symbol: ?AddPane@CBasePane@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddPane_CBasePane__QEAAXPEAV1__Z(CBasePane* pThis, CBasePane* pBar)
{
    CDockingManager* manager = DockingManagerForFrame(pThis->GetDockSiteFrameWnd());
    if (manager) impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager, pBar, TRUE, FALSE, FALSE);
}

// Symbol: ?AdjustDockingLayout@CBasePane@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z(CBasePane* pThis, void* hdwp)
{
    if (CPaneFrameWnd* frame = pThis->GetParentMiniFrame(FALSE)) frame->OnPaneRecalcLayout();
    else AdjustFrameLayout(pThis->GetDockSiteFrameWnd(), static_cast<HDWP>(hdwp));
}

// Symbol: ?CopyState@CBasePane@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__CopyState_CBasePane__UEAAXPEAV1__Z(CBasePane* pThis, CBasePane* pOrgBar)
{
    if (!pOrgBar) return;
    pThis->m_dwEnabledAlignment = pOrgBar->GetEnabledAlignment();
    pThis->m_bRecentVisibleState = pOrgBar->GetRecentVisibleState();
    pThis->m_bIsRestoredFromRegistry = pOrgBar->IsRestoredFromRegistry();
    pThis->m_bIsDlgControl = pOrgBar->m_bIsDlgControl;
    pThis->m_pDockSite = reinterpret_cast<CDockSite*>(pOrgBar->GetDockSiteFrameWnd());
    pThis->m_dwStyle = pOrgBar->GetPaneStyle();
    pThis->m_dwControlBarStyle = pOrgBar->GetControlBarStyle();
    pThis->m_rectBar = pOrgBar->m_rectBar;
}

// Symbol: ?DockPaneUsingRTTI@CBasePane@@QEAAXH@Z
extern "C" void MS_ABI impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(CBasePane* pThis, int bUseDockSite)
{
    CWnd* frame = bUseDockSite ? DockSiteFrame(pThis) : pThis->GetParentFrame();
    if (auto* child = As<CMDIChildWndEx>(frame))
        impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(child, pThis, 0, nullptr);
    else if (CDockingManager* manager = DockingManagerForFrame(frame))
        impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(manager, pThis, 0, nullptr);
}

// Symbol: ?DoPaint@CBasePane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z(CBasePane* pThis, CDC* pDC)
{
    if (!pDC) return;
    CRect client, clip;
    pThis->GetClientRect(client);
    pDC->GetClipBox(clip);
    CMFCVisualManager::GetInstance()->OnFillBarBackground(pDC, pThis, client, clip);
}

// Symbol: ?get_accChild@CBasePane@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CBasePane__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CBasePane* pThis, const VARIANT* pvarChild, IDispatch** ppdispChild)
{
    // Clients depend on the failure for a result that starts as null.
    if (!ppdispChild || !*ppdispChild || IsSelf(pvarChild)) return E_INVALIDARG;
    *ppdispChild = nullptr;
    return S_OK;
}

// Symbol: ?get_accChildCount@CBasePane@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CBasePane__UEAAJPEAJ_Z(
    CBasePane* pThis, long* pcountChildren)
{
    if (!pcountChildren) return E_INVALIDARG;
    *pcountChildren = 0;
    return S_OK;
}

// Symbol: ?get_accDefaultAction@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszDefaultAction)
{
    if (IsSelf(pvarChild)) return S_FALSE;
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strAccDefAction, pszDefaultAction);
}

// Symbol: ?get_accDescription@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszDescription)
{
    if (IsSelf(pvarChild)) return ReturnWindowText(pThis, pszDescription);
    if (!IsChild(pvarChild)) return S_FALSE;
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strDescription, pszDescription);
}

// Symbol: ?get_accFocus@CBasePane@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z(
    CBasePane* pThis, VARIANT* pvarChild)
{ return pvarChild ? DISP_E_MEMBERNOTFOUND : E_INVALIDARG; }

// Symbol: ?get_accHelp@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszHelp)
{
    if (!pszHelp) return E_INVALIDARG;
    if (IsSelf(pvarChild)) return ReturnText(L"ControlPane", pszHelp);
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strAccHelp, pszHelp);
}

// Symbol: ?get_accHelpTopic@CBasePane@@UEAAJPEAPEA_WUtagVARIANT@@PEAJ@Z
extern "C" long MS_ABI impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z(
    CBasePane* pThis, BSTR* pszHelpFile, const VARIANT* pvarChild, long* pidTopic)
{
    // The message map calls this function for WM_ERASEBKGND too. It must not use its arguments.
    return S_FALSE;
}

// Symbol: ?get_accKeyboardShortcut@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszKeyboardShortcut)
{
    if (!pszKeyboardShortcut) return E_INVALIDARG;
    if (IsSelf(pvarChild)) return ReturnText(CString(), pszKeyboardShortcut);
    if (!IsChild(pvarChild)) return S_FALSE;
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strAccKeys, pszKeyboardShortcut);
}

// Symbol: ?get_accName@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszName)
{
    if (IsSelf(pvarChild)) return ReturnWindowText(pThis, pszName);
    if (!IsChild(pvarChild)) return S_OK;
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strAccName, pszName);
}

// Symbol: ?get_accParent@CBasePane@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z(
    CBasePane* pThis, IDispatch** ppdispParent)
{
    const HWND parent = ppdispParent && pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    if (!parent) return E_INVALIDARG;
    return ::AccessibleObjectFromWindow(parent, OBJID_CLIENT, __uuidof(IAccessible), reinterpret_cast<void**>(ppdispParent));
}

// Symbol: ?get_accRole@CBasePane@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z(
    CBasePane* pThis, const VARIANT* pvarChild, VARIANT* pvarRole)
{
    if (!pvarRole) return E_INVALIDARG;
    if (IsSelf(pvarChild)) return ReturnNumber(ROLE_SYSTEM_CLIENT, pvarRole);
    if (!IsChild(pvarChild)) return ReturnNumber(ROLE_SYSTEM_PUSHBUTTON, pvarRole);
    pThis->OnSetAccData(pvarChild->lVal);
    return ReturnNumber(pThis->m_AccData.m_nAccRole, pvarRole);
}

// Symbol: ?get_accSelection@CBasePane@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z(
    CBasePane* pThis, VARIANT* pvarChildren)
{ return pvarChildren ? DISP_E_MEMBERNOTFOUND : E_INVALIDARG; }

// Symbol: ?get_accState@CBasePane@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z(
    CBasePane* pThis, const VARIANT* pvarChild, VARIANT* pvarState)
{
    if (!pvarState) return E_INVALIDARG;
    if (IsSelf(pvarChild)) return ReturnNumber(STATE_SYSTEM_DEFAULT, pvarState);
    if (!IsChild(pvarChild)) return S_FALSE;
    pThis->OnSetAccData(pvarChild->lVal);
    return ReturnNumber(pThis->m_AccData.m_bAccState, pvarState);
}

// Symbol: ?get_accValue@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszValue)
{
    if (!IsChild(pvarChild)) return S_FALSE;
    return ReturnChildText(pThis, pvarChild, &CAccessibilityData::m_strAccValue, pszValue);
}

// Symbol: ?GetCurrentAlignment@CBasePane@@UEBAKXZ
extern "C" unsigned long MS_ABI impl__GetCurrentAlignment_CBasePane__UEBAKXZ(const CBasePane* pThis)
{ return pThis->m_dwStyle & CBRS_ALIGN_ANY; }

// Symbol: ?GetDockingMode@CBasePane@@UEBA?AW4AFX_DOCK_TYPE@@XZ
extern "C" int MS_ABI impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ(const CBasePane* pThis)
{
    if (pThis->m_dockMode) return pThis->m_dockMode;
    constexpr int standard = 2;   // DT_STANDARD, until the program calls CDockingManager::SetDockingMode
    const int global = static_cast<int>(impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A);
    return global ? global : standard;
}

// Symbol: ?GetDockSiteFrameWnd@CBasePane@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ(const CBasePane* pThis)
{ return DockSiteFrame(pThis); }

// Symbol: ?GetParentMiniFrame@CBasePane@@UEBAPEAVCPaneFrameWnd@@H@Z
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
    const CBasePane* pThis, int bNoAssert)
{
    if (!pThis->m_hWnd) return nullptr;
    for (HWND window = ::GetParent(pThis->m_hWnd); window; window = ::GetParent(window)) {
        if (auto* frame = As<CPaneFrameWnd>(static_cast<CWnd*>(CWnd::FromHandlePermanent(window)))) return frame;
    }
    return nullptr;
}

// Symbol: ?GetParentTabbedPane@CBasePane@@QEBAPEAVCBaseTabbedPane@@XZ
extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(
    const CBasePane* pThis)
{ return ParentTabbedPane(pThis); }

// Symbol: ?GetParentTabWnd@CBasePane@@QEBAPEAVCMFCBaseTabCtrl@@AEAPEAUHWND__@@@Z
extern "C" void* MS_ABI impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(
    const CBasePane* pThis, HWND* phWndTab)
{ return TabControl(pThis, *phWndTab); }

// Symbol: ?HandleInitDialog@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis->ExecuteDlgInit(pThis->m_lpszBarTemplateName)) return FALSE;
    pThis->UpdateData(FALSE);
    return TRUE;
}

// Symbol: ?InsertPane@CBasePane@@QEAAHPEAV1@0H@Z
extern "C" int MS_ABI impl__InsertPane_CBasePane__QEAAHPEAV1_0H_Z(
    CBasePane* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter)
{
    if (auto* mini = pThis->GetParentMiniFrame(FALSE)) {
        if (mini->IsKindOf(CMultiPaneFrameWnd::GetThisClass()))
            return static_cast<CMultiPaneFrameWnd*>(mini)->InsertPane(pControlBar, pTarget, bAfter);
    }
    CWnd* frame = pThis->GetDockSiteFrameWnd();
    if (!frame) return TRUE;
    CDockingManager* manager = DockingManagerForFrame(frame);
    return manager && impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(manager, pControlBar, pTarget, bAfter);
}

// Symbol: ?IsDocked@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis)
{ return pThis->GetParentMiniFrame(FALSE) == nullptr; }

// Symbol: ?IsPointNearDockSite@CBasePane@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CBasePane__QEBAHVCPoint__AEAKAEAH_Z(
    const CBasePane* pane, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    if (!pane) return FALSE;
    auto* frame = pane->GetDockSiteFrameWnd();
    if (!frame) return TRUE;
    const auto* manager = DockingManagerForFrame(frame);
    return manager && impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
        manager, point, alignment, outerEdge);
}

// Symbol: ?IsMDITabbed@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsMDITabbed_CBasePane__UEBAHXZ(const CBasePane* pThis)
{ return pThis->m_bIsMDITabbed; }

// Symbol: ?IsTabbed@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsTabbed_CBasePane__UEBAHXZ(const CBasePane* pThis)
{ return pThis->m_hWnd && As<CMFCBaseTabCtrl>(ParentOf(pThis->m_hWnd)); }

// Symbol: ?IsVisible@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsVisible_CBasePane__UEBAHXZ(const CBasePane* pThis)
{
    if (pThis->IsTabbed()) {
        // Only the active pane of a group has a visible window. The others have a visible tab.
        HWND tab;
        if (auto* tabs = TabControl(pThis, tab)) {
            const int index = tabs->GetTabFromHwnd(tab);
            return index >= 0 && tabs->IsWindowVisible() && tabs->IsTabVisible(index);
        }
    }
    return HasVisibleStyle(pThis);
}

// Symbol: ?LoadState@CBasePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    StoreOwner owner;
    CSettingsStore& store = owner.Create(TRUE);
    if (!store.Open(StateSection(pThis, lpszProfileName, nIndex, uiID))) return FALSE;
    store.Read(visibleValue, pThis->m_bRecentVisibleState);
    pThis->m_bIsRestoredFromRegistry = TRUE;
    return TRUE;
}

// Symbol: ?MoveWindow@CBasePane@@UEAAPEAXAEBVCRect@@HPEAX@Z
extern "C" void* MS_ABI impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z(
    CBasePane* pThis, const RECT* lpRect, int bRepaint, void* hdwp)
{
    if (!pThis->m_hWnd) return hdwp;
    const CRect bounds(*lpRect);
    if (hdwp) {
        return ::DeferWindowPos(static_cast<HDWP>(hdwp), pThis->m_hWnd, nullptr, bounds.left, bounds.top, bounds.Width(),
                                bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE | (bRepaint ? 0 : SWP_NOREDRAW));
    }
    ::MoveWindow(pThis->m_hWnd, bounds.left, bounds.top, bounds.Width(), bounds.Height(), bRepaint);
    return nullptr;
}

// Symbol: ?OnEraseBkgnd@CBasePane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CBasePane__IEAAHPEAVCDC___Z(CBasePane* pThis, CDC* pDC)
{ return TRUE; }

// Symbol: ?OnGetObject@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetObject_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!AccessibilitySupported() || !pThis->IsAccessibilityCompatible()) return 0;
    return pThis->CWnd::OnGetObject(wParam, lParam);
}

// Symbol: ?OnHelpHitTest@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam)
{
    constexpr UINT commands = 0x10000, controls = 0x50000;   // HID_BASE_COMMAND, HID_BASE_CONTROL
    const INT_PTR hit = pThis->OnToolHitTest(CPoint(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))), nullptr);
    if (hit != -1) return commands + static_cast<UINT>(hit);
    const UINT id = pThis->GetDlgCtrlID();
    return id ? controls + id : 0;
}

// Symbol: ?OnIdleUpdateCmdUI@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64)
{
    if (HasVisibleStyle(pThis)) {
        if (CFrameWnd* frame = pThis->GetParentFrame()) pThis->OnUpdateCmdUI(frame, static_cast<BOOL>(wParam));
    }
    return 0;
}

// Symbol: ?OnPaint@CBasePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CBasePane__IEAAXXZ(CBasePane* pThis)
{
    CPaintDC dc(pThis);
    pThis->DoPaint(&dc);
}

// Symbol: ?OnPaneContextMenu@CBasePane@@UEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z(
    CBasePane* pThis, CWnd* pParentFrame, long long point)
{
    if (!pParentFrame) return;
    const CPoint position(static_cast<int>(point), static_cast<int>(point >> 32));
    ::SendMessageW(pParentFrame->m_hWnd, impl__AFX_WM_TOOLBARMENU__3IA, reinterpret_cast<WPARAM>(pThis->m_hWnd),
                   MAKELPARAM(position.x, position.y));
    if (CDockingManager* manager = CGlobalUtils().GetDockingManager(pParentFrame))
        impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(manager, position);
}

// Symbol: ?OnPrintClient@CBasePane@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CBasePane__IEAA_JPEAVCDC__I_Z(
    CBasePane* pThis, CDC* pDC, unsigned int nFlags)
{
    if (nFlags & PRF_CLIENT) pThis->DoPaint(pDC);
    return 0;
}

// Symbol: ?OnSetAccData@CBasePane@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CBasePane__UEAAHJ_Z(CBasePane* pThis, long lVal)
{ return TRUE; }

// Symbol: ?OnSetIcon@CBasePane@@IEAAPEAUHICON__@@HPEAU2@@Z
extern "C" HICON MS_ABI impl__OnSetIcon_CBasePane__IEAAPEAUHICON____HPEAU2__Z(
    CBasePane* pThis, int nType, HICON hIcon)
{
    const auto previous = reinterpret_cast<HICON>(pThis->Default());
    if (pThis->IsTabbed()) {
        HWND tab;
        auto* tabs = TabControl(pThis, tab);
        const int index = tabs ? tabs->GetTabFromHwnd(tab) : -1;
        if (index >= 0) tabs->SetTabHicon(index, reinterpret_cast<HICON>(::SendMessageW(pThis->m_hWnd, WM_GETICON, ICON_SMALL, 0)));
    }
    return previous;
}

// Symbol: ?OnSettingChange@CBasePane@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(
    CBasePane* pThis, unsigned int nFlags, const wchar_t* lpszSection)
{
    pThis->CWnd::OnSettingChange(nFlags, lpszSection);
    impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(GlobalData());
}

// Symbol: ?OnSize@CBasePane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(
    CBasePane* pThis, unsigned int nType, int cx, int cy)
{
    pThis->Default();
    if (pThis->m_pDockBarRow)
        Virtual<23>(impl__OnResizePane_CDockingPanesRow__UEAAXPEAVCBasePane___Z)(static_cast<void*>(pThis->m_pDockBarRow), pThis);
}

// Symbol: ?PaneFromPoint@CBasePane@@QEBAPEAV1@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CBasePane__QEBAPEAV1_VCPoint__H_NPEAUCRuntimeClass___Z(
    const CBasePane* pane, long long packedPoint, int sensitivity, bool exact, CRuntimeClass* filter) {
    if (!pane) return nullptr;
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(pane->GetDockSiteFrameWnd());
    if (!manager) manager = utils.GetDockingManager(pane->GetParentFrame());
    CPoint point;
    std::memcpy(&point, &packedPoint, sizeof(point));
    return Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        manager, point, sensitivity, exact, filter, FALSE, nullptr);
}

// Symbol: ?PreTranslateMessage@CBasePane@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(
    CBasePane* pThis, MSG* pMsg)
{
    if (!pThis->m_hWnd) return FALSE;
    if (pThis->CWnd::PreTranslateMessage(pMsg)) return TRUE;
    // In help mode the main loop sees the keys and clicks.
    const CFrameWnd* top = pThis->GetTopLevelFrame();
    if (top && top->m_retailMiddle.m_bHelpMode) return FALSE;
    for (CFrameWnd* frame = pThis->GetParentFrame(); frame; frame = frame->GetParentFrame()) {
        if (frame->PreTranslateMessage(pMsg)) return TRUE;
    }
    const UINT message = pMsg->message;
    const bool input = (message >= WM_KEYFIRST && message <= WM_KEYLAST) ||
                       (message >= WM_MOUSEFIRST && message <= WM_MBUTTONDBLCLK);
    return input && pThis->IsDialogMessageW(pMsg);
}

// Symbol: ?RemovePaneFromDockManager@CBasePane@@QEAAXPEAV1@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CBasePane__QEAAXPEAV1_HHH0_Z(
    CBasePane* pThis, CBasePane* pBar, int bDestroy, int bAdjustLayout,
    int bAutoHide, CBasePane* pBarReplacement)
{
    if (CDockingManager* manager = DockingManagerForFrame(pThis->GetDockSiteFrameWnd())) {
        impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
            manager, pBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
    }
}

// Symbol: ?SaveState@CBasePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID)
{
    StoreOwner owner;
    CSettingsStore& store = owner.Create(FALSE);
    if (store.CreateKey(StateSection(pThis, lpszProfileName, nIndex, uiID)))
        store.Write(visibleValue, static_cast<int>(pThis->IsVisible()));
    return TRUE;
}

// Symbol: ?Serialize@CBasePane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(
    CBasePane* pThis, CArchive& archive)
{
    if (archive.IsStoring()) {
        archive << static_cast<DWORD>(pThis->m_dwStyle & CBRS_ALIGN_ANY) << static_cast<int>(pThis->IsVisible());
    } else {
        DWORD alignment = 0;
        archive >> alignment >> pThis->m_bRecentVisibleState;
        pThis->m_dwStyle |= alignment;
    }
}

namespace {
struct PaneAccess : CBasePane {
    using CBasePane::OnWndMsg;
};

// The owner gets the notifications of the controls that the pane does not handle.
LRESULT Dispatch(CBasePane& pane, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message != WM_COMMAND && message != WM_NOTIFY) return pane.CWnd::WindowProc(message, wParam, lParam);
    LRESULT result = 0;
    if (static_cast<PaneAccess&>(pane).OnWndMsg(message, wParam, lParam, &result)) return result;
    const HWND owner = pane.m_hWndOwner ? pane.m_hWndOwner : ::GetParent(pane.m_hWnd);
    return owner ? ::SendMessageW(owner, message, wParam, lParam) : 0;
}
}

// Symbol: ?WindowProc@CBasePane@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(
    CBasePane* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam)
{
    if (!impl__m_bMultiThreaded_CBasePane__2HA) return Dispatch(*pThis, message, wParam, lParam);
    static std::recursive_mutex windowProcedures;
    std::lock_guard<std::recursive_mutex> lock(windowProcedures);
    return Dispatch(*pThis, message, wParam, lParam);
}
