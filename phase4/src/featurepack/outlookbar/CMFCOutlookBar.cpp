// CMFCOutlookBar — OpenMFC implementation.
#define OPENMFC_APPCORE_IMPL

#include "OutlookBar.h"
#include "detail/CMFCOutlookBarTabCtrlSupport.h"
#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/ClassTables.h"
#include "detail/DockingState.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <memory>
#include <mutex>
#include <new>

using namespace openmfc::detail::outlook;
namespace tables = openmfc::detail::tables;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCOutlookBar__KAPEBUAFX_MSGMAP__XZ();
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ();
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ();
extern "C" int MS_ABI impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z(void*, CWnd*, unsigned long, unsigned int, unsigned long);
extern "C" int MS_ABI impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z(void*, const RECT&, CWnd*, unsigned int);
extern "C" void MS_ABI impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(CMFCToolBar*, int);
extern "C" int MS_ABI impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
    CDockablePane*, const wchar_t*, CWnd*, const RECT&, int, UINT, DWORD, DWORD, DWORD, CCreateContext*);
extern "C" int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(CDockablePane*, CREATESTRUCTW*);
extern "C" int MS_ABI impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(CDockablePane*, CPoint, int);
extern "C" int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane*, CWnd*, int, int, int);
extern "C" int MS_ABI impl__LoadState_CBaseTabbedPane__MEAAHPEB_WHI_Z(CBaseTabbedPane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__SaveState_CBaseTabbedPane__MEAAHPEB_WHI_Z(CBaseTabbedPane*, const wchar_t*, int, UINT);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd*, CString*);
extern "C" void MS_ABI impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(CBasePane*, int);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(CDockingManager*, CBasePane*, int, int, int);
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
    CGlobalUtils*, CWnd*);
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString*, const wchar_t*, const wchar_t*);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void*, int, int);

namespace {

// Custom pages have IDs from a range that all outlook bars of a program share.
constexpr UINT firstPageID = 0xf000;
constexpr UINT pageCount = 100;
constexpr UINT noPageID = 0xffff;
constexpr UINT tabControlID = 101;
bool pageIDUsed[pageCount];

bool IsPageID(UINT id) { return id >= firstPageID && id < firstPageID + pageCount; }

// Values of afxbasepane.h and afxpane.h
constexpr DWORD canFloat = 0x1;                // AFX_CBRS_FLOAT
constexpr DWORD canResize = 0x4;               // AFX_CBRS_RESIZE
constexpr DWORD regularTabs = 0x20;            // AFX_CBRS_REGULAR_TABS
constexpr DWORD pageStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_HIDE_INPLACE;   // AFX_DEFAULT_TOOLBAR_STYLE
constexpr auto changeNothing = static_cast<AFX_CS_STATUS>(0);     // CS_NOTHING
constexpr auto delayedDockToTab = static_cast<AFX_CS_STATUS>(3);  // CS_DELAY_DOCK_TO_TAB

constexpr wchar_t barsSection[] = L"MFCOutlookBars";
constexpr wchar_t customPagesValue[] = L"MFCOutlookCustomPages";

struct TabOptions : CMFCBaseTabCtrl {
    static void WrapPages(CMFCBaseTabCtrl& tabs, CRuntimeClass* wrapper) {
        tabs.*(&TabOptions::m_bEnableWrapping) = TRUE;
        tabs.*(&TabOptions::m_pDockingBarWrapperRTC) = wrapper;
    }
};

class SettingsStore {
public:
    explicit SettingsStore(bool readOnly)
        : m_store(static_cast<CSettingsStore*>(
              impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(m_holder, FALSE, readOnly))) {}
    ~SettingsStore() { delete static_cast<CObject*>(m_holder[0]); }
    SettingsStore(const SettingsStore&) = delete;
    SettingsStore& operator=(const SettingsStore&) = delete;
    CSettingsStore* operator->() const { return m_store; }

private:
    void* m_holder[2]{};   // CSettingsStoreSP
    CSettingsStore* m_store;
};

OutlookBar* Bar(void* object) { return static_cast<OutlookBar*>(object); }
const OutlookBar* Bar(const void* object) { return static_cast<const OutlookBar*>(object); }

} // namespace

namespace openmfc::detail::outlook {

OutlookBar::OutlookBar() {
    m_bSetCaptionTextToTabName = TRUE;
    m_dwEnabledAlignment = CBRS_ALIGN_ANY;
}

// Closing the window does not delete the custom pages.
OutlookBar::~OutlookBar() {
    while (!m_lstCustomPages.IsEmpty()) delete static_cast<CObject*>(m_lstCustomPages.RemoveHead());
}

CRuntimeClass* OutlookBar::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
}

const AFX_MSGMAP* OutlookBar::GetMessageMap() const {
    return impl__GetThisMessageMap_CMFCOutlookBar__KAPEBUAFX_MSGMAP__XZ();
}

// The tab control is laid out for one mode, so an existing bar keeps its mode.
void OutlookBar::SetMode2003(BOOL mode2003) {
    if (!m_hWnd) m_bMode2003 = mode2003;
}

void OutlookBar::SetButtonsFont(CFont* font, BOOL redraw) {
    m_pFontButtons = font;
    if (redraw) RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW | RDW_ALLCHILDREN);
}

CMFCBaseTabCtrl* OutlookBar::UnderlyingTabs() {
    auto* tabs = GetUnderlyingWindow();
    return tabs && tabs->IsKindOf(impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ()) ? tabs : nullptr;
}

BOOL OutlookBar::CreateBar(LPCWSTR caption, CWnd* parent, const RECT& rect, UINT id, DWORD style,
                           DWORD controlBarStyle, CCreateContext* context) {
    m_strBarName = caption;
    if (!impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
            this, caption, parent, rect, FALSE, id, style, regularTabs, controlBarStyle & ~canFloat, context))
        return FALSE;
    // Panes find the docking manager to leave through their frame.
    if (!m_pDockSite) m_pDockSite = reinterpret_cast<CDockSite*>(static_cast<CWnd*>(GetParentFrame()));
    auto* manager = impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
        reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A), GetDockSiteFrameWnd());
    if (manager) impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager, this, TRUE, FALSE, FALSE);
    if (controlBarStyle & canResize) {
        EnableDocking(CBRS_ALIGN_ANY);
        if (manager) impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(this, FALSE);
        // Docking does not show a hidden bar.
        if (!(style & WS_VISIBLE) && ::GetWindowLongW(m_hWnd, GWL_STYLE) & WS_VISIBLE) ShowPane(FALSE, FALSE, FALSE);
    }
    return TRUE;
}

int OutlookBar::OnCreate(CREATESTRUCTW* create) {
    if (impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(this, create) == -1) return -1;
    {
        using namespace openmfc::docking_state;
        std::lock_guard<std::mutex> lock(PaneCoreStateMutex());
        PaneCoreStates()[this].tabbedControlBarRTC = impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
    }
    auto* tabs = static_cast<CMFCBaseTabCtrl*>(impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ());
    if (!tabs) return -1;
    m_pTabWnd = static_cast<CMFCTabCtrl*>(tabs);
    CRect client;
    GetClientRect(client);
    if (!openmfc::detail::Virtual<189>(impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z)(
            tabs, *static_cast<const RECT*>(client), this, tabControlID))
        return -1;
    TabOptions::WrapPages(*tabs, impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ());
    tabs->HideSingleTab(CanFloat());
    return 0;
}

void OutlookBar::OnPaint() {
    CPaintDC dc(this);
    CRect client;
    GetClientRect(client);
    CMFCVisualManager::GetInstance()->OnFillBarBackground(&dc, this, client, client, FALSE);
}

UINT OutlookBar::FindAvailablePageID() {
    const auto* unused = std::find(std::begin(pageIDUsed), std::end(pageIDUsed), false);
    return unused == std::end(pageIDUsed) ? noPageID : firstPageID + static_cast<UINT>(unused - pageIDUsed);
}

CMFCOutlookBarPane* OutlookBar::NewPage(CMFCBaseTabCtrl& tabs, UINT id, DWORD controlBarStyle) {
    auto* page = static_cast<CMFCOutlookBarPane*>(impl__CreateObject_CMFCOutlookBarPane__SAPEAVCObject__XZ());
    if (!page) return nullptr;
    if (!impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z(page, &tabs, pageStyle, id, controlBarStyle)) {
        delete static_cast<CObject*>(page);
        return nullptr;
    }
    page->m_hWndOwner = m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd);
    pageIDUsed[id - firstPageID] = true;
    m_lstCustomPages.AddTail(page);
    return page;
}

CMFCOutlookBarPane* OutlookBar::CreateCustomPage(LPCWSTR name, BOOL activate, DWORD enabledDocking, BOOL textLabels) {
    if (m_bMode2003) return nullptr;
    auto* tabs = UnderlyingTabs();
    const UINT id = FindAvailablePageID();
    if (!tabs || id == noPageID) return nullptr;
    auto* page = NewPage(*tabs, id, canFloat);
    if (!page) return nullptr;
    impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(page, textLabels);
    page->EnableDocking(enabledDocking);
    tabs->AddTab(page, name, UINT(-1), TRUE);
    if (activate) tabs->SetActiveTab(tabs->GetTabsNum() - 1);
    return page;
}

BOOL OutlookBar::RemoveCustomPage(UINT index, CMFCBaseTabCtrl* target) {
    if (m_bMode2003 || !UnderlyingTabs() || !target) return FALSE;
    auto* page = target->GetTabWndNoWrapper(static_cast<int>(index));
    if (!page || !page->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ())) return FALSE;
    const auto position = m_lstCustomPages.Find(page);
    if (position == nullptr) return FALSE;
    const UINT id = ::GetDlgCtrlID(page->m_hWnd);
    if (IsPageID(id)) pageIDUsed[id - firstPageID] = false;
    m_lstCustomPages.RemoveAt(position);

    auto* wrapper = target->GetTabWnd(static_cast<int>(index));
    const HWND window = wrapper ? wrapper->m_hWnd : nullptr;
    target->RemoveTab(static_cast<int>(index), TRUE);
    if (window && ::IsWindow(window)) ::DestroyWindow(window);
    delete static_cast<CObject*>(page);
    return TRUE;
}

// A bar that floats takes every page that a docking pane takes. The others
// exchange pages among themselves.
BOOL OutlookBar::CanAcceptPane(const CBasePane* pane) const {
    if (m_bMode2003 || !pane) return FALSE;
    if (CanFloat()) return CBaseTabbedPane::CanAcceptPane(pane);
    return pane->IsKindOf(impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ()) ||
           pane->IsKindOf(impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ()) ||
           pane->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ());
}

// The last page stays in the bar.
BOOL OutlookBar::FloatTab(CWnd* page, int index, AFX_DOCK_METHOD method, BOOL hide) {
    const auto* tabs = GetUnderlyingWindow();
    if (!tabs || tabs->GetTabsNum() <= 1) return FALSE;
    return impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(this, page, index, method, hide);
}

// Pages can be dropped anywhere on a bar that does not float.
void OutlookBar::GetTabArea(CRect& top, CRect& bottom) const {
    top.SetRectEmpty();
    bottom.SetRectEmpty();
    if (!CanFloat()) ::GetWindowRect(m_hWnd, top);
    else if (m_pTabWnd) static_cast<const CMFCBaseTabCtrl*>(m_pTabWnd)->GetTabArea(top, bottom);
}

AFX_CS_STATUS OutlookBar::GetDockingStatus(CPoint point, int sensitivity) {
    // An empty bar attracts every page.
    const auto* tabs = static_cast<const CMFCBaseTabCtrl*>(m_pTabWnd);
    if (tabs && !tabs->GetVisibleTabsNum()) return delayedDockToTab;
    const int hit = HitTest(point, TRUE);
    CRect top, bottom;
    GetTabArea(top, bottom);
    const int margin = (std::max)(sensitivity, 0);
    if (!top.IsRectEmpty()) top.bottom += margin;
    if (!bottom.IsRectEmpty()) bottom.top -= margin;
    if (hit == HTCAPTION || ::PtInRect(top, point) || ::PtInRect(bottom, point)) return delayedDockToTab;
    const auto status = static_cast<AFX_CS_STATUS>(
        impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(this, point, sensitivity));
    return CanFloat() ? status : changeNothing;
}

CString OutlookBar::StateKey(LPCWSTR profile, int index, UINT id) const {
    alignas(CString) char raw[sizeof(CString)];
    auto& section = *impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        reinterpret_cast<CString*>(raw), barsSection, profile);
    if (index == -1) index = ::GetDlgCtrlID(m_hWnd);
    CString key;
    if (id == UINT(-1)) key.Format(L"%sMFCOutlookBar-%d", section.GetString(), index);
    else key.Format(L"%sMFCOutlookBar-%d%x", section.GetString(), index, id);
    section.~CString();
    return key;
}

// The saved value has the number of custom pages, the ID and the title of each
// page and the number of page buttons.
BOOL OutlookBar::SaveState(LPCWSTR profile, int index, UINT id) {
    impl__SaveState_CBaseTabbedPane__MEAAHPEB_WHI_Z(this, profile, index, id);
    auto* tabs = static_cast<OutlookBarTabCtrl*>(UnderlyingTabs());
    if (!tabs) return FALSE;

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        archive << static_cast<int>(m_lstCustomPages.GetCount());
        for (auto position = m_lstCustomPages.GetHeadPosition(); position != nullptr;) {
            auto* page = static_cast<CMFCToolBar*>(m_lstCustomPages.GetNext(position));
            const UINT pageID = ::GetDlgCtrlID(page->m_hWnd);
            CString title;
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(page, &title);
            archive << pageID << title;
            page->SaveState(profile, -1, pageID);
        }
        archive << tabs->m_nPageButtonsVisible;
    }
    const auto size = static_cast<UINT>(file.GetLength());
    const std::unique_ptr<BYTE, decltype(&std::free)> bytes(file.Detach(), &std::free);
    SettingsStore store(false);
    return store->CreateKey(StateKey(profile, index, id)) && store->Write(customPagesValue, bytes.get(), size);
}

BOOL OutlookBar::LoadState(LPCWSTR profile, int index, UINT id) {
    impl__LoadState_CBaseTabbedPane__MEAAHPEB_WHI_Z(this, profile, index, id);
    SettingsStore store(true);
    BYTE* saved = nullptr;
    UINT size = 0;
    if (!store->Open(StateKey(profile, index, id)) || !store->Read(customPagesValue, &saved, &size)) return FALSE;
    const std::unique_ptr<BYTE[]> bytes(saved);
    auto* tabs = static_cast<OutlookBarTabCtrl*>(UnderlyingTabs());
    if (!tabs) return FALSE;

    try {
        CMemFile file(saved, size);
        CArchive archive(&file, CArchive::load);
        int count = 0;
        archive >> count;
        for (int i = 0; i < count; ++i) {
            UINT pageID = 0;
            CString title;
            archive >> pageID >> title;
            auto* page = IsPageID(pageID) ? NewPage(*tabs, pageID, 0) : nullptr;
            if (!page) continue;
            page->LoadState(profile, -1, pageID);
            static_cast<CMFCBaseTabCtrl*>(tabs)->AddTab(page, title, UINT(-1), TRUE);
        }
        archive >> tabs->m_nPageButtonsVisible;
    } catch (CArchiveException* error) {
        // The pages up to the damage stay.
        error->Delete();
    }
    return TRUE;
}

} // namespace openmfc::detail::outlook

// Symbol: ?SetMode2003@CMFCOutlookBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetMode2003_CMFCOutlookBar__QEAAXH_Z(void* pThis, int bMode2003)
{
    if (pThis) Bar(pThis)->SetMode2003(bMode2003);
}
// Symbol: ?FindAvailablePageID@CMFCOutlookBar@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__FindAvailablePageID_CMFCOutlookBar__IEAAIXZ(
    void* /*pThis*/) { return OutlookBar::FindAvailablePageID(); }

// Symbol: ??0CMFCOutlookBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBar__QEAA_XZ(void* pThis) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CMFCOutlookBar);
    return pThis ? ::new(pThis) OutlookBar : nullptr;
}
// Symbol: ??1CMFCOutlookBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBar__UEAA_XZ(void* pThis) {
    if (pThis) Bar(pThis)->OutlookBar::~OutlookBar();
}

// Symbol: ?CanAcceptPane@CMFCOutlookBar@@UEBAHPEBVCBasePane@@@Z
extern "C" int MS_ABI impl__CanAcceptPane_CMFCOutlookBar__UEBAHPEBVCBasePane___Z(
    const void* pThis, const void* pPane) {
    return pThis && Bar(pThis)->OutlookBar::CanAcceptPane(static_cast<const CBasePane*>(pPane));
}

// Symbol: ?Create@CMFCOutlookBar@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@IKKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBar__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__IKKPEAUCCreateContext___Z(
    void* pThis, const wchar_t* caption, void* pParentWnd, const RECT* pRect,
    unsigned int nID, unsigned long dwStyle, unsigned long dwControlBarStyle,
    void* pContext) {
    return pThis && pRect && Bar(pThis)->CreateBar(caption, static_cast<CWnd*>(pParentWnd), *pRect, nID, dwStyle,
                                                   dwControlBarStyle, static_cast<CCreateContext*>(pContext));
}

// Symbol: ?CreateCustomPage@CMFCOutlookBar@@QEAAPEAVCMFCOutlookBarPane@@PEB_WHKH@Z
extern "C" void* MS_ABI impl__CreateCustomPage_CMFCOutlookBar__QEAAPEAVCMFCOutlookBarPane__PEB_WHKH_Z(
    void* pThis, const wchar_t* pageName, int bActivatePage,
    unsigned long dwEnabledDocking, int bEnableTextLabels) {
    return pThis ? Bar(pThis)->CreateCustomPage(pageName, bActivatePage, dwEnabledDocking, bEnableTextLabels) : nullptr;
}

// Symbol: ?CreateObject@CMFCOutlookBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBar__SAPEAVCObject__XZ() {
    auto* bar = new (std::nothrow) OutlookBar;
    const tables::InstallOnReturn installTable(bar, tables::of::CMFCOutlookBar);
    return bar;
}

// Symbol: ?OnPaint@CMFCOutlookBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCOutlookBar__IEAAXXZ(void* pThis) {
    if (pThis) Bar(pThis)->OnPaint();
}

// Symbol: ?FloatTab@CMFCOutlookBar@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CMFCOutlookBar__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    void* pThis, void* pWnd, int nTabID, int dockMethod, int bHide) {
    return pThis && Bar(pThis)->OutlookBar::FloatTab(static_cast<CWnd*>(pWnd), nTabID,
                                                     static_cast<AFX_DOCK_METHOD>(dockMethod), bHide);
}

// Symbol: ?GetTabArea@CMFCOutlookBar@@UEBAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__GetTabArea_CMFCOutlookBar__UEBAXAEAVCRect__0_Z(
    const void* pThis, CRect& rectTabAreaTop, CRect& rectTabAreaBottom) {
    if (pThis) Bar(pThis)->OutlookBar::GetTabArea(rectTabAreaTop, rectTabAreaBottom);
}

// Symbol: ?GetDockingStatus@CMFCOutlookBar@@UEAA?AW4AFX_CS_STATUS@@VCPoint@@H@Z
extern "C" int MS_ABI impl__GetDockingStatus_CMFCOutlookBar__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(
    void* pThis, CPoint point, int nSensitivity) {
    return pThis ? Bar(pThis)->OutlookBar::GetDockingStatus(point, nSensitivity) : changeNothing;
}

// Symbol: ?LoadState@CMFCOutlookBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCOutlookBar__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* profileName, int nIndex, unsigned int uiID) {
    return pThis && Bar(pThis)->OutlookBar::LoadState(profileName, nIndex, uiID);
}

// Symbol: ?OnCreate@CMFCOutlookBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* pCreateStruct) {
    return pThis ? Bar(pThis)->OnCreate(pCreateStruct) : -1;
}

// Symbol: ?RemoveCustomPage@CMFCOutlookBar@@QEAAHIPEAVCMFCOutlookBarTabCtrl@@@Z
extern "C" int MS_ABI impl__RemoveCustomPage_CMFCOutlookBar__QEAAHIPEAVCMFCOutlookBarTabCtrl___Z(
    void* pThis, unsigned int uiPage, void* pTargetWnd) {
    return pThis && Bar(pThis)->RemoveCustomPage(uiPage, static_cast<CMFCBaseTabCtrl*>(pTargetWnd));
}

// Symbol: ?SaveState@CMFCOutlookBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCOutlookBar__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* profileName, int nIndex, unsigned int uiID) {
    return pThis && Bar(pThis)->OutlookBar::SaveState(profileName, nIndex, uiID);
}

// Symbol: ?SetButtonsFont@CMFCOutlookBar@@QEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__SetButtonsFont_CMFCOutlookBar__QEAAXPEAVCFont__H_Z(
    void* pThis, CFont* pFont, int bRedraw) {
    if (pThis) Bar(pThis)->SetButtonsFont(pFont, bRedraw);
}
