// CMDIClientAreaWnd: the MDI client window of a feature pack frame. It shows
// the documents either behind one tab control that belongs to the frame ("MDI
// tabs") or in several tab groups with splitters between them.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MDIClientSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/FrameImplSupport.h"
#include "detail/ClassTables.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"
#include "featurepack/tabs/TabLayout.h"

#include <windowsx.h>
#undef SubclassWindow

#include <algorithm>
#include <memory>
#include <unordered_map>
#include <vector>

extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString*, const wchar_t*, const wchar_t*);
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(CDockingManager*, UINT, int);
extern "C" void MS_ABI impl__SetAutoColors_CMFCBaseTabCtrl__QEAAXAEBV__CArray_KK___Z(
    CMFCBaseTabCtrl*, const CArray<COLORREF, COLORREF>&);
extern "C" void MS_ABI impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(CMFCBaseTabCtrl*, BOOL);
extern "C" int MS_ABI impl__ModifyTabStyle_CMFCTabCtrl__QEAAHW4Style_1__Z(CMFCTabCtrl*, int);
extern "C" void MS_ABI impl__HideNoTabs_CMFCTabCtrl__QEAAXH_Z(CMFCTabCtrl*, int);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" void MS_ABI impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
    CDC*, const RECT*, SIZE, const RECT*, SIZE, CBrush*, CBrush*);
extern "C" void MS_ABI impl__SetTaskbarTabOrder_CMDIChildWndEx__QEAAXPEAV1__Z(CMDIChildWndEx*, CMDIChildWndEx*);
extern "C" void MS_ABI impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(CMFCRibbonBar*, CWnd*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" UINT impl__AFX_WM_ON_MOVETOTABGROUP__3IA;
extern "C" std::uint32_t impl__m_dwExcludeStyle_CMDIChildWndEx__2KA;
extern "C" int impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA;

// The one virtual function of the class that other classes do not have.
extern "C" void* MS_ABI impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z(void* pThis, void* pTabGroup);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMDIClientAreaWnd__MEBAPEBUAFX_MSGMAP__XZ(const void*);

namespace {
namespace tables = openmfc::detail::tables;
using openmfc::detail::Virtual;
using openmfc::detail::tabs::TabAccess;

constexpr wchar_t profileSection[] = L"MDIClientArea";
constexpr wchar_t profileValue[] = L"MDITabsState";

template<class Window>
Window* Permanent(HWND window) {
    auto* object = window ? static_cast<CWnd*>(CWnd::FromHandlePermanent(window)) : nullptr;
    return object && object->IsKindOf(Window::GetThisClass()) ? static_cast<Window*>(object) : nullptr;
}

// Members of a document window that its class declaration keeps as reserved
// space, in the order of the public header.
struct ChildAccess : CMDIChildWndEx {
    struct Members {
        CMFCTabCtrl* relatedGroup;
        BOOL toBeDestroyed, wasMaximized, minimized;
        CRect original;     // the placement outside of tab groups
    };
    static Members& Of(CMDIChildWndEx& child) {
        static_assert(sizeof(Members) <= sizeof(_mdichildwndex_padding));
        return *reinterpret_cast<Members*>(child.*(&ChildAccess::_mdichildwndex_padding));
    }
    static CMFCTabCtrl*& RelatedGroup(CMDIChildWndEx& child) { return Of(child).relatedGroup; }
};

// The popup that lists the open documents is the first reserved member of the frame.
struct FrameAccess : CMDIFrameWndEx {
    static HMENU& WindowMenu(CMDIFrameWndEx& frame) {
        return *reinterpret_cast<HMENU*>(frame.*(&FrameAccess::_mdiframewndex_padding));
    }
};

// The documents belong to the client area, so the control neither sizes, hides
// nor destroys them.
struct DocumentTabs : CMFCTabCtrl {
    static void Prepare(CMFCTabCtrl& control) {
        auto& tabs = static_cast<DocumentTabs&>(control);
        tabs.m_bAutoSizeWindow = FALSE;
        tabs.m_bHideInactiveWnd = FALSE;
        tabs.m_bAutoDestroyWindow = FALSE;
        tabs.m_bTransparent = TRUE;
        tabs.m_bTopEdge = TRUE;
        tabs.m_bLabelNoPrefix = TRUE;
        tabs.m_bActivateTabOnRightClick = TRUE;
        tabs.m_bActivateLastVisibleTab = TRUE;
        tabs.SetMDITab(TRUE);
        TabAccess::Of(tabs).Frame().activeTabBold = TRUE;
    }
    static void ActivateLastActive(CMFCTabCtrl& tabs, BOOL enable) {
        static_cast<DocumentTabs&>(tabs).m_bActivateLastActiveTab = enable;
    }
    static BOOL AutoColor(const CMFCTabCtrl& tabs) {
        const auto* state = openmfc::detail::mfccore::FindTabCtrlState(&tabs);
        return state && state->autoColor;
    }
    static BOOL SwapEnabled(const CMFCTabCtrl& tabs) { return static_cast<const DocumentTabs&>(tabs).m_bEnableTabSwap; }
    static CArray<COLORREF, COLORREF>& AutoColors(CMFCTabCtrl& tabs) { return static_cast<DocumentTabs&>(tabs).m_arAutoColors; }
};

// Icons already loaded into an image list, with their positions.
using IconMap = openmfc::detail::MenuMap<HMENU, HANDLE>;

bool CreateImages(CImageList& images) {
    const CSize size = openmfc::detail::tabs::Global().sizeSmallIcon;
    return images.GetSafeHandle() || images.Create(size.cx, size.cy, ILC_COLOR32 | ILC_MASK, 0, 1);
}

int IconPosition(CImageList& images, IconMap& loaded, HICON icon) {
    if (!icon) return -1;
    int position = -1;
    loaded.ForEach([&](HMENU key, HANDLE value) {
        if (reinterpret_cast<HICON>(key) == icon) position = static_cast<int>(reinterpret_cast<INT_PTR>(value));
    });
    if (position >= 0) return position;
    if (!CreateImages(images)) return -1;
    position = ::ImageList_ReplaceIcon(images.GetSafeHandle(), -1, icon);
    if (position >= 0)
        loaded.SetAt(reinterpret_cast<HMENU>(icon), reinterpret_cast<HANDLE>(static_cast<INT_PTR>(position)));
    return position;
}

// The image list of one tab group.
struct GroupImages : CImageList {
    IconMap loaded;
};

class RedrawLock {
public:
    explicit RedrawLock(HWND window) : m_window(impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA ? nullptr : window) {
        if (m_window) ::SendMessageW(m_window, WM_SETREDRAW, FALSE, 0);
    }
    ~RedrawLock() {
        if (!::IsWindow(m_window)) return;
        ::SendMessageW(m_window, WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(m_window, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE | RDW_ALLCHILDREN);
    }
    RedrawLock(const RedrawLock&) = delete;
    RedrawLock& operator=(const RedrawLock&) = delete;

private:
    HWND m_window;
};

// The tabs do not follow the documents while these are opened or closed.
class UpdateLock {
public:
    explicit UpdateLock(BOOL& locked) : m_locked(locked), m_previous(locked) { m_locked = TRUE; }
    ~UpdateLock() { m_locked = m_previous; }
    UpdateLock(const UpdateLock&) = delete;
    UpdateLock& operator=(const UpdateLock&) = delete;

private:
    BOOL& m_locked;
    const BOOL m_previous;
};

CRect WindowBounds(HWND window) {
    CRect bounds;
    ::GetWindowRect(window, bounds);
    return bounds;
}

CRect ToScreen(HWND window, CRect bounds) {
    ::MapWindowPoints(window, HWND_DESKTOP, reinterpret_cast<POINT*>(static_cast<RECT*>(bounds)), 2);
    return bounds;
}

CPoint ToScreen(HWND window, CPoint point) {
    ::ClientToScreen(window, reinterpret_cast<POINT*>(&point));
    return point;
}

void Notify(CWnd* window, UINT message, HWND from, HWND to) {
    if (window && window->GetSafeHwnd())
        ::SendMessageW(window->m_hWnd, message, reinterpret_cast<WPARAM>(from), reinterpret_cast<LPARAM>(to));
}

// The members are those of the public header, in its order.
class ClientArea : public CWnd {
public:
    enum Alignment { noAlignment, sideBySide, stacked };

    ClientArea();
    ~ClientArea() override;
    static ClientArea& Of(void* object) { return *static_cast<ClientArea*>(object); }

    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetMessageMap_CMDIClientAreaWnd__MEBAPEBUAFX_MSGMAP__XZ(this);
    }

    CMFCTabCtrl m_wndTab;
    BOOL m_bTabIsVisible = FALSE;
    BOOL m_bTabIsEnabled = FALSE;
    BOOL m_bLastActiveTab = FALSE;
    CImageList m_TabIcons;
    IconMap m_mapIcons;
    CMDITabInfo m_mdiTabParams;
    CObList m_lstTabbedGroups;
    openmfc::detail::MenuMap<HMENU, HANDLE> m_mapTabIcons;   // tab group -> its images
    BOOL m_bIsMDITabbedGroup = FALSE;
    BOOL m_bNewVericalGroup = FALSE;
    BOOL m_bDisableUpdateTabs = FALSE;
    CObList m_lstRemovedTabbedGroups;
    int m_nResizeMargin = 40;
    int m_nNewGroupMargin = 40;
    int m_nTotalResizeRest = 0;
    CRect m_rectNewTabGroup{0, 0, 0, 0};
    CStringList m_lstLoadedTabDocuments;
    Alignment m_groupAlignment = noAlignment;
    BOOL m_bInsideDragComplete = FALSE;

    // Windows around this one
    CFrameWnd* Frame() const { return Permanent<CFrameWnd>(::GetParent(m_hWnd)); }
    CMDIFrameWndEx* FrameEx() const { return Permanent<CMDIFrameWndEx>(::GetParent(m_hWnd)); }
    HWND ActiveWindow() const { return reinterpret_cast<HWND>(::SendMessageW(m_hWnd, WM_MDIGETACTIVE, 0, 0)); }
    CMDIChildWndEx* ActiveDocument() const { return Permanent<CMDIChildWndEx>(ActiveWindow()); }
    std::vector<CMDIChildWndEx*> Documents() const;
    bool IsDocument(HWND window) const { return ::IsWindow(window) && ::GetParent(window) == m_hWnd; }
    void Activate(HWND document);
    void LayOutFrame();

    // Tab groups
    std::vector<CMFCTabCtrl*> Groups() const;
    bool HasGroup(const CMFCTabCtrl* group) const;
    CMFCTabCtrl* FirstGroup() const;
    CMFCTabCtrl* NextGroup(const CMFCTabCtrl* group) const;
    CMFCTabCtrl* PreviousGroup(const CMFCTabCtrl* group) const;
    CMFCTabCtrl* GroupOf(HWND document, int& index) const;
    CMFCTabCtrl* GroupOfActiveDocument() const;
    CMFCTabCtrl* ActiveGroup() const;
    CMFCTabCtrl* GroupAt(CPoint screen) const;
    void MarkActiveGroup(CMFCTabCtrl* active);
    DWORD AllowedItems() const;

    CMFCTabCtrl* MakeTabControl(CMFCTabCtrl* tabs);
    CMFCTabCtrl* InsertGroup(CMFCTabCtrl* after, CRect screen, bool besides);
    void RemoveGroup(CMFCTabCtrl* group, bool layOut);
    void CloseDocuments(CMFCTabCtrl* tabs);
    bool MoveDocument(CMFCTabCtrl* from, CMFCTabCtrl* to, int index);
    void MoveToNewGroup(CMFCTabCtrl* from, CMFCTabCtrl* after, CRect screen, bool besides);
    void NewGroup(bool besides, int lost = 0);
    void MoveToNextGroup(bool next);

    // Layout
    void LayOutGroups(const CRect& bounds, bool newGroup = false);
    void FitDocuments(CMFCTabCtrl* tabs);
    void UpdateSplitters();

    // Settings
    void ApplySettings(CMFCTabCtrl* tabs);
    void EnableTabs(bool enable, const CMDITabInfo& settings);
    void EnableGroups(bool enable, const CMDITabInfo& settings);
    void ShowDocumentCaptions(bool show);

    // Tabs
    void UpdateTabs(bool revealActive);
    HWND UpdatePlainTabs();
    HWND UpdateGroups();
    void ForgetDocuments(CMFCTabCtrl* tabs, HWND closing = nullptr);
    int IconOf(CMFCTabCtrl* tabs, CMDIChildWndEx& document);
    void AddDocument(CMFCTabCtrl* tabs, CMDIChildWndEx& document);
    void RefreshTab(CMFCTabCtrl* tabs, int index, CMDIChildWndEx& document);
    void SelectDocument(HWND document);
    bool SelectAdjacent(bool previous);

    // Dragging a tab
    void ShowNewGroup(const CRect& screen);
    LRESULT DragTab(CPoint point);
    void DropTab(CPoint point);
    void CancelDrag() { ShowNewGroup(CRect(0, 0, 0, 0)); }

    // Saved state
    void SerializeState(CArchive& archive);
    void SerializeGroup(CArchive& archive, CMFCTabCtrl* tabs, bool group);
    void SerializeDocuments(CArchive& archive);
    void SaveDocumentName(CArchive& archive, CMDIChildWndEx* document);
    CMDIChildWndEx* OpenDocument(const CString& name, CObject* state, int paneId, bool tabbed);
};

ClientArea::ClientArea() {
    m_mdiTabParams.m_nTabBorderSize = CMFCVisualManager::GetInstance()->GetMDITabsBordersSize();
    CreateImages(m_TabIcons);
}

ClientArea::~ClientArea() {
    m_mapTabIcons.ForEach([](HMENU, HANDLE images) { delete static_cast<GroupImages*>(images); });
    m_mapTabIcons.Clear();
    for (CObList* list : {&m_lstTabbedGroups, &m_lstRemovedTabbedGroups})
        while (!list->IsEmpty()) delete list->RemoveHead();
}

std::vector<CMDIChildWndEx*> ClientArea::Documents() const {
    std::vector<CMDIChildWndEx*> documents;
    for (HWND window = ::GetWindow(m_hWnd, GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT))
        if (auto* document = Permanent<CMDIChildWndEx>(window)) documents.push_back(document);
    return documents;
}

void ClientArea::Activate(HWND document) {
    if (IsDocument(document) && ActiveWindow() != document)
        ::SendMessageW(m_hWnd, WM_MDIACTIVATE, reinterpret_cast<WPARAM>(document), 0);
}

void ClientArea::LayOutFrame() {
    auto* frame = Frame();
    if (frame && frame->GetSafeHwnd()) frame->RecalcLayout(TRUE);
}

// ---------------------------------------------------------------------------
// Tab groups
// ---------------------------------------------------------------------------
std::vector<CMFCTabCtrl*> ClientArea::Groups() const {
    std::vector<CMFCTabCtrl*> groups;
    for (auto position = m_lstTabbedGroups.GetHeadPosition(); position != nullptr;)
        groups.push_back(static_cast<CMFCTabCtrl*>(m_lstTabbedGroups.GetNext(position)));
    return groups;
}

bool ClientArea::HasGroup(const CMFCTabCtrl* group) const {
    return group && m_lstTabbedGroups.Find(const_cast<CMFCTabCtrl*>(group)) != nullptr;
}

CMFCTabCtrl* ClientArea::FirstGroup() const {
    return m_lstTabbedGroups.IsEmpty() ? nullptr : static_cast<CMFCTabCtrl*>(m_lstTabbedGroups.GetHead());
}

CMFCTabCtrl* ClientArea::NextGroup(const CMFCTabCtrl* group) const {
    const auto groups = Groups();
    const auto found = std::find(groups.begin(), groups.end(), group);
    return found == groups.end() || found + 1 == groups.end() ? nullptr : found[1];
}

CMFCTabCtrl* ClientArea::PreviousGroup(const CMFCTabCtrl* group) const {
    const auto groups = Groups();
    const auto found = std::find(groups.begin(), groups.end(), group);
    return found == groups.end() || found == groups.begin() ? nullptr : found[-1];
}

CMFCTabCtrl* ClientArea::GroupOf(HWND document, int& index) const {
    if (!IsDocument(document)) return nullptr;
    for (auto* group : Groups()) {
        index = group->GetTabFromHwnd(document);
        if (index >= 0) return group;
    }
    return nullptr;
}

CMFCTabCtrl* ClientArea::GroupOfActiveDocument() const {
    int index = -1;
    return GroupOf(ActiveWindow(), index);
}

CMFCTabCtrl* ClientArea::ActiveGroup() const {
    for (auto* group : Groups())
        if (TabAccess::Of(*group).Documents().activeInGroup) return group;
    return nullptr;
}

CMFCTabCtrl* ClientArea::GroupAt(CPoint screen) const {
    for (auto* group : Groups())
        if (::PtInRect(WindowBounds(group->GetSafeHwnd()), screen)) return group;
    return nullptr;
}

void ClientArea::MarkActiveGroup(CMFCTabCtrl* active) {
    for (auto* group : Groups()) {
        auto& flag = TabAccess::Of(*group).Documents().activeInGroup;
        const BOOL wanted = group == active;
        if (!flag == !wanted) continue;
        flag = wanted;
        if (group->GetSafeHwnd()) ::InvalidateRect(group->m_hWnd, nullptr, TRUE);
    }
}

// What the context menu of a tab can offer. Existing groups fix the direction
// of a new one.
DWORD ClientArea::AllowedItems() const {
    enum : DWORD { newVerticalGroup = 1, newHorizontalGroup = 2, movePrevious = 4, moveNext = 8, dock = 0x10 };
    const auto* group = GroupOfActiveDocument();
    if (!group) return 0;
    DWORD items = 0;
    if (group->GetTabsNum() > 1) {
        if (m_groupAlignment != stacked) items |= newVerticalGroup;
        if (m_groupAlignment != sideBySide) items |= newHorizontalGroup;
    }
    if (PreviousGroup(group)) items |= movePrevious;
    if (NextGroup(group)) items |= moveNext;
    const auto* document = ActiveDocument();
    if (document && document->GetTabbedPane()) items |= dock;
    return items;
}

// The control of the MDI tabs belongs to the frame, those of groups to this window.
CMFCTabCtrl* ClientArea::MakeTabControl(CMFCTabCtrl* tabs) {
    CWnd* parent = tabs == &m_wndTab ? static_cast<CWnd*>(CWnd::FromHandle(::GetParent(m_hWnd))) : this;
    std::unique_ptr<CMFCTabCtrl> created;
    if (!tabs) {
        if (m_mdiTabParams.m_bReuseRemovedTabGroups && !m_lstRemovedTabbedGroups.IsEmpty()) {
            tabs = static_cast<CMFCTabCtrl*>(m_lstRemovedTabbedGroups.RemoveTail());
        } else {
            created.reset(new CMFCTabCtrl);
            tabs = created.get();
        }
    }
    if (tabs->GetSafeHwnd()) {
        ::ShowWindow(tabs->m_hWnd, SW_SHOW);
    } else if (!tabs->CreateTabs(m_mdiTabParams.m_style, RECT{}, parent, UINT(-1),
                   m_mdiTabParams.m_tabLocation, m_mdiTabParams.m_bTabCloseButton)) {
        return nullptr;
    }
    created.release();
    if (tabs != &m_wndTab && !m_mapTabIcons.Lookup(reinterpret_cast<HMENU>(tabs)))
        m_mapTabIcons.SetAt(reinterpret_cast<HMENU>(tabs), static_cast<CImageList*>(new GroupImages));
    ApplySettings(tabs);
    return tabs;
}

CMFCTabCtrl* ClientArea::InsertGroup(CMFCTabCtrl* after, CRect screen, bool besides) {
    auto* group = static_cast<CMFCTabCtrl*>(
        Virtual<91>(impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z)(static_cast<void*>(this), nullptr));
    if (!group) return nullptr;
    CRect bounds = screen;
    ScreenToClient(bounds);
    const auto position = after ? m_lstTabbedGroups.Find(after) : nullptr;
    if (position != nullptr) {
        // The other direction is that of the neighbour.
        CRect neighbour = WindowBounds(after->GetSafeHwnd());
        ScreenToClient(neighbour);
        if (besides) bounds.top = neighbour.top, bounds.bottom = neighbour.bottom;
        else bounds.left = neighbour.left, bounds.right = neighbour.right;
        m_lstTabbedGroups.InsertAfter(position, group);
        m_groupAlignment = besides ? sideBySide : stacked;
    } else {
        m_lstTabbedGroups.AddTail(group);
    }
    ::SetWindowPos(group->GetSafeHwnd(), nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
        SWP_NOACTIVATE | SWP_NOZORDER);
    UpdateSplitters();
    return group;
}

// The control stays until this window goes: it can be in the middle of a
// message. Its place goes to the group before it, or to the next one.
void ClientArea::RemoveGroup(CMFCTabCtrl* group, bool layOut) {
    const auto position = group ? m_lstTabbedGroups.Find(group) : nullptr;
    if (position == nullptr) return;
    auto* heir = PreviousGroup(group);
    if (!heir) heir = NextGroup(group);
    m_lstTabbedGroups.RemoveAt(position);
    m_lstRemovedTabbedGroups.AddTail(group);
    if (auto* images = static_cast<CImageList*>(m_mapTabIcons.Remove(reinterpret_cast<HMENU>(group)))) {
        group->ResetImageList();
        delete static_cast<GroupImages*>(images);
    }
    TabAccess::Of(*group).Documents().activeInGroup = FALSE;
    CRect bounds = WindowBounds(group->GetSafeHwnd());
    ::ShowWindow(group->GetSafeHwnd(), SW_HIDE);
    if (heir) {
        bounds.UnionRect(bounds, WindowBounds(heir->GetSafeHwnd()));
        ScreenToClient(bounds);
        ::SetWindowPos(heir->GetSafeHwnd(), nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
            SWP_NOACTIVATE | SWP_NOZORDER);
    }
    if (m_lstTabbedGroups.GetCount() < 2) m_groupAlignment = noAlignment;
    UpdateSplitters();
    if (HasGroup(heir)) FitDocuments(heir);
    if (layOut) LayOutFrame();
}

// Each group but the last one can be resized at its far edge.
void ClientArea::UpdateSplitters() {
    const auto groups = Groups();
    for (auto* group : groups) {
        auto mode = CMFCTabCtrl::RESIZE_NO;
        if (group != groups.back()) mode = m_groupAlignment == stacked ? CMFCTabCtrl::RESIZE_HORIZ : CMFCTabCtrl::RESIZE_VERT;
        if (HasGroup(group) && group->GetResizeMode() != mode) group->SetResizeMode(mode);
    }
}

void ClientArea::CloseDocuments(CMFCTabCtrl* tabs) {
    if (!tabs) return;
    std::vector<HWND> documents;
    for (int index = 0; index < tabs->GetTabsNum(); ++index)
        if (const auto* page = tabs->GetTabWnd(index)) documents.push_back(page->GetSafeHwnd());
    for (HWND document : documents)
        if (::IsWindow(document)) ::SendMessageW(document, WM_CLOSE, 0, 0);
}

bool ClientArea::MoveDocument(CMFCTabCtrl* from, CMFCTabCtrl* to, int index) {
    if (!from || !to) return false;
    if (index == -1) index = from->GetActiveTab();
    auto* page = index >= 0 && index < from->GetTabsNum() ? from->GetTabWnd(index) : nullptr;
    auto* document = page ? Permanent<CMDIChildWndEx>(page->GetSafeHwnd()) : nullptr;
    if (!document) return false;
    const HWND window = document->m_hWnd;
    const HWND source = from->m_hWnd;
    const HWND target = to->m_hWnd;
    CString label;
    from->GetTabLabel(index, label);
    from->RemoveTab(index);
    if (!IsDocument(window) || !HasGroup(to)) return true;
    to->AddTab(document, label.GetString(), UINT(-1), FALSE);
    to->SetTabIcon(to->GetTabsNum() - 1, IconOf(to, *document));
    ChildAccess::RelatedGroup(*document) = to;
    if (!from->GetTabsNum()) RemoveGroup(from, false);
    if (HasGroup(to)) FitDocuments(to);
    SelectDocument(window);
    UpdateTabs(false);
    Notify(Frame(), impl__AFX_WM_ON_MOVETOTABGROUP__3IA, source, target);
    return true;
}

// The new group takes the given part of the group before it.
void ClientArea::MoveToNewGroup(CMFCTabCtrl* from, CMFCTabCtrl* after, CRect screen, bool besides) {
    CRect rest = WindowBounds(after->GetSafeHwnd());
    if (besides) rest.right = screen.left;
    else rest.bottom = screen.top;
    ScreenToClient(rest);
    auto* group = InsertGroup(after, screen, besides);
    if (!group) return;
    ::SetWindowPos(after->GetSafeHwnd(), nullptr, rest.left, rest.top, rest.Width(), rest.Height(),
        SWP_NOACTIVATE | SWP_NOZORDER);
    if (!m_mdiTabParams.m_bTabIcons) {    // groups with icons keep the exact halves
        CRect client = WindowBounds(m_hWnd);
        client.OffsetRect(-client.left, -client.top);
        LayOutGroups(client, true);
    }
    MoveDocument(from, group, -1);
}

void ClientArea::NewGroup(bool besides, int lost) {
    auto* group = GroupOfActiveDocument();
    if (!group) return;
    if (m_groupAlignment != noAlignment) besides = m_groupAlignment == sideBySide;
    CRect part = WindowBounds(group->GetSafeHwnd());
    if (besides) part.left += part.Width() / 2, part.right -= lost;
    else part.top += part.Height() / 2, part.bottom -= lost;
    MoveToNewGroup(group, group, part, besides);
}

void ClientArea::MoveToNextGroup(bool next) {
    auto* group = GroupOfActiveDocument();
    if (auto* target = next ? NextGroup(group) : PreviousGroup(group)) MoveDocument(group, target, -1);
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

// The groups share the space in whole per cent, rounded up, and keep a minimum
// size. The last one takes the rest. Groups before the first one to lay out keep
// their size.
void ClientArea::LayOutGroups(const CRect& bounds, bool newGroup) {
    const auto groups = Groups();
    if (groups.empty() || m_bDisableUpdateTabs) return;
    const bool below = m_groupAlignment == stacked;
    const int available = below ? bounds.Height() : bounds.Width();
    std::vector<int> sizes;
    int sum = 0;
    for (auto* group : groups) {
        const CRect current = WindowBounds(group->GetSafeHwnd());
        sizes.push_back(below ? current.Height() : current.Width());
        sum += sizes.back();
        if (newGroup) sizes.back() = (std::max)(sizes.back(), m_nResizeMargin);
    }
    int offset = 0;
    for (std::size_t i = 0; i < groups.size(); ++i) {
        int size = available - offset;
        if (i + 1 < groups.size()) {
            const int percent = sum > 0 ? static_cast<int>((100LL * sizes[i] + sum - 1) / sum) : 100 / static_cast<int>(groups.size());
            size = static_cast<int>(static_cast<long long>(available) * percent / 100);
        }
        if (groups.size() > 1) size = (std::max)(size, m_nResizeMargin);
        const CRect place = below ? CRect(0, offset, bounds.Width(), offset + size) : CRect(offset, 0, offset + size, bounds.Height());
        offset += size;
        if (!HasGroup(groups[i])) continue;
        const HWND window = groups[i]->GetSafeHwnd();
        CRect current = WindowBounds(window);
        ScreenToClient(current);
        if (::EqualRect(current, place)) groups[i]->RecalcLayout();    // its tabs can have a new height
        else ::SetWindowPos(window, nullptr, place.left, place.top, place.Width(), place.Height(), SWP_NOACTIVATE | SWP_NOZORDER);
    }
    for (auto* group : groups)
        if (HasGroup(group)) FitDocuments(group);
}

void ClientArea::FitDocuments(CMFCTabCtrl* tabs) {
    if (!tabs || !tabs->GetSafeHwnd()) return;
    CRect page = ToScreen(tabs->m_hWnd, TabAccess::Of(*tabs).Strip().page);
    ScreenToClient(page);
    std::vector<HWND> documents;
    for (int index = 0; index < tabs->GetTabsNum(); ++index)
        if (const auto* window = tabs->GetTabWnd(index)) documents.push_back(window->GetSafeHwnd());
    constexpr UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
    for (HWND document : documents) {
        if (!IsDocument(document)) continue;
        ::SetWindowPos(document, nullptr, page.left, page.top, page.Width(), page.Height(), flags);
        // A page can be smaller than the minimum size of a window.
        const CRect fitted = IsDocument(document) ? WindowBounds(document) : page;
        if (fitted.Width() != page.Width() || fitted.Height() != page.Height())
            ::SetWindowPos(document, nullptr, page.left, page.top, page.Width(), page.Height(), flags | SWP_NOSENDCHANGING);
    }
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------
void ClientArea::ApplySettings(CMFCTabCtrl* tabs) {
    if (!tabs) return;
    const CMDITabInfo settings = m_mdiTabParams;
    DocumentTabs::Prepare(*tabs);
    DocumentTabs::ActivateLastActive(*tabs, m_bLastActiveTab);
    impl__HideNoTabs_CMFCTabCtrl__QEAAXH_Z(tabs, TRUE);
    tabs->SetLocation(settings.m_tabLocation);
    impl__ModifyTabStyle_CMFCTabCtrl__QEAAHW4Style_1__Z(tabs, settings.m_style);
    static_cast<CMFCBaseTabCtrl*>(tabs)->SetTabBorderSize(settings.m_nTabBorderSize, FALSE);
    tabs->SetFlatFrame(settings.m_bFlatFrame, FALSE);
    tabs->EnableTabSwap(settings.m_bEnableTabSwap);
    tabs->EnableCustomToolTips(settings.m_bTabCustomTooltips);
    impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(tabs, settings.m_bAutoColor);
    tabs->EnableTabDocumentsMenu(settings.m_bDocumentMenu);
    tabs->EnableActiveTabCloseButton(settings.m_bActiveTabCloseButton);
    tabs->SetCloseButton(settings.m_bTabCloseButton);
    if (settings.m_bTabIcons) return;
    tabs->ResetImageList();
    CImageList* images = &m_TabIcons;
    IconMap* loaded = &m_mapIcons;
    if (tabs != &m_wndTab) {
        images = static_cast<CImageList*>(m_mapTabIcons.Lookup(reinterpret_cast<HMENU>(tabs)));
        loaded = images ? &static_cast<GroupImages*>(images)->loaded : nullptr;
    }
    if (!loaded) return;
    images->DeleteImageList();
    loaded->Clear();
    if (tabs == &m_wndTab) CreateImages(m_TabIcons);
}

// In groups, documents have no caption and fill their page. The class of a
// document places those without a system menu itself.
void ClientArea::ShowDocumentCaptions(bool show) {
    const LONG_PTR styles = impl__m_dwExcludeStyle_CMDIChildWndEx__2KA | WS_SYSMENU;
    std::vector<HWND> windows;
    for (auto* document : Documents()) windows.push_back(document->m_hWnd);
    for (HWND window : windows) {
        auto* document = IsDocument(window) ? Permanent<CMDIChildWndEx>(window) : nullptr;
        if (!document) continue;
        const LONG_PTR style = ::GetWindowLongPtrW(window, GWL_STYLE);
        const LONG_PTR wanted = show ? style | styles : style & ~styles;
        if (style == wanted) continue;
        auto& original = ChildAccess::Of(*document).original;
        CRect place(0, 0, 0, 0);
        if (show) {
            place = original;
        } else {
            WINDOWPLACEMENT placement{sizeof placement};
            original = (style & WS_SYSMENU) && ::GetWindowPlacement(window, &placement) ? CRect(placement.rcNormalPosition) : place;
            if (::IsZoomed(window) || ::IsIconic(window))
                ::SendMessageW(m_hWnd, WM_MDIRESTORE, reinterpret_cast<WPARAM>(window), 0);
        }
        ::SetWindowLongPtrW(window, GWL_STYLE, wanted);
        ::SetWindowPos(window, nullptr, place.left, place.top, place.Width(), place.Height(),
            (place.IsRectEmpty() ? SWP_NOMOVE | SWP_NOSIZE : 0) | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

void ClientArea::EnableTabs(bool enable, const CMDITabInfo& settings) {
    if (m_bIsMDITabbedGroup) EnableGroups(false, settings);
    m_mdiTabParams = settings;
    m_bTabIsEnabled = m_bTabIsVisible = enable;
    if (!m_wndTab.GetSafeHwnd()) return;
    ApplySettings(&m_wndTab);
    ::ShowWindow(m_wndTab.m_hWnd, enable ? SW_SHOWNOACTIVATE : SW_HIDE);
    UpdateTabs(false);
    LayOutFrame();
}

void ClientArea::EnableGroups(bool enable, const CMDITabInfo& settings) {
    m_mdiTabParams = settings;
    const bool changed = !m_bIsMDITabbedGroup == enable;
    if (enable) {
        m_bTabIsEnabled = FALSE;
        if (m_wndTab.GetSafeHwnd()) ::ShowWindow(m_wndTab.m_hWnd, SW_HIDE);
    }
    m_bIsMDITabbedGroup = m_bTabIsVisible = enable;
    if (!m_hWnd) return;
    if (enable) for (auto* group : Groups()) if (HasGroup(group)) ApplySettings(group);
    for (auto* group : Groups()) ::ShowWindow(group->GetSafeHwnd(), enable ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (changed) {
        ModifyStyleEx(m_hWnd, enable ? WS_EX_CLIENTEDGE : 0, enable ? 0 : WS_EX_CLIENTEDGE, SWP_FRAMECHANGED);
        ShowDocumentCaptions(!enable);
    }
    UpdateTabs(false);
    LayOutFrame();
}

// ---------------------------------------------------------------------------
// Tabs
// ---------------------------------------------------------------------------
void ClientArea::UpdateTabs(bool revealActive) {
    if (!m_hWnd || m_bDisableUpdateTabs || (!m_bIsMDITabbedGroup && !m_bTabIsEnabled)) return;
    HWND selected = nullptr;
    const int height = m_wndTab.GetTabsHeight();
    {
        const UpdateLock lock(m_bDisableUpdateTabs);    // activating a document updates the tabs, too
        selected = m_bIsMDITabbedGroup ? UpdateGroups() : UpdatePlainTabs();
    }
    if (m_bIsMDITabbedGroup) {
        for (auto* group : Groups()) {
            if (!HasGroup(group)) continue;
            group->RecalcLayout();
            FitDocuments(group);
        }
    } else if (m_wndTab.GetTabsHeight() != height || !m_wndTab.GetTabsNum()) {
        LayOutFrame();
    }
    SelectDocument(selected);
    if (!revealActive) return;
    int index = -1;
    auto* tabs = m_bIsMDITabbedGroup ? GroupOf(ActiveWindow(), index) : &m_wndTab;
    if (tabs && tabs->GetSafeHwnd()) tabs->EnsureVisible(tabs->GetActiveTab());
}

// Remove the tabs of documents that are closed, hidden or do not want a tab.
void ClientArea::ForgetDocuments(CMFCTabCtrl* tabs, HWND closing) {
    for (int index = tabs->GetTabsNum() - 1; index >= 0; --index) {
        if (index >= tabs->GetTabsNum()) continue;
        const auto* page = tabs->GetTabWnd(index);
        const HWND window = page ? page->GetSafeHwnd() : nullptr;
        auto* document = window && window != closing && IsDocument(window) ? Permanent<CMDIChildWndEx>(window) : nullptr;
        if (document && ((::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE) && document->CanShowOnMDITabs())) continue;
        tabs->RemoveTab(index);
    }
}

int ClientArea::IconOf(CMFCTabCtrl* tabs, CMDIChildWndEx& document) {
    if (!m_mdiTabParams.m_bTabIcons) return -1;
    CImageList* images = &m_TabIcons;
    IconMap* loaded = &m_mapIcons;
    if (tabs != &m_wndTab) {
        images = static_cast<CImageList*>(m_mapTabIcons.Lookup(reinterpret_cast<HMENU>(tabs)));
        if (!images) return -1;
        loaded = &static_cast<GroupImages*>(images)->loaded;
    }
    const int position = IconPosition(*images, *loaded, document.GetFrameIcon());
    if (images->GetSafeHandle() && tabs->GetImageListHandle() != images->GetSafeHandle())
        tabs->SetImageList(images->GetSafeHandle());
    return position;
}

void ClientArea::AddDocument(CMFCTabCtrl* tabs, CMDIChildWndEx& document) {
    const CString text = document.GetFrameText();
    tabs->AddTab(&document, text.GetString(), IconOf(tabs, document), FALSE);
}

void ClientArea::RefreshTab(CMFCTabCtrl* tabs, int index, CMDIChildWndEx& document) {
    const CString text = document.GetFrameText();
    CString label;
    tabs->GetTabLabel(index, label);
    if (text != label) tabs->SetTabLabel(index, text);
    const UINT icon = static_cast<UINT>(IconOf(tabs, document));
    if (tabs->GetTabIcon(index) != icon && (m_mdiTabParams.m_bTabIcons || tabs == &m_wndTab)) tabs->SetTabIcon(index, icon);
}

// These two return the document to select.
HWND ClientArea::UpdatePlainTabs() {
    if (!m_wndTab.GetSafeHwnd()) return nullptr;
    ForgetDocuments(&m_wndTab);
    HWND selected = nullptr;
    for (auto* document : Documents()) {
        const HWND window = document->m_hWnd;
        const int index = m_wndTab.GetTabFromHwnd(window);
        if (index >= 0) {
            RefreshTab(&m_wndTab, index, *document);
        } else if (::IsWindowVisible(window) && document->CanShowOnMDITabs()) {
            AddDocument(&m_wndTab, *document);
            // The first tab next to others wins, whatever document is active.
            if (!selected && m_wndTab.GetTabsNum() > 1) selected = window;
        }
    }
    return selected;
}

// A document has the group that it was once added to as its related group. It
// does not come back when its tab has been removed.
HWND ClientArea::UpdateGroups() {
    ShowDocumentCaptions(false);
    for (auto* group : Groups()) {
        if (!HasGroup(group)) continue;
        const bool used = group->GetTabsNum() > 0;
        ForgetDocuments(group);
        if (used && HasGroup(group) && !group->GetTabsNum()) RemoveGroup(group, false);
    }
    const HWND active = ActiveWindow();
    HWND selected = nullptr;
    for (auto* document : Documents()) {
        const HWND window = document->m_hWnd;
        int index = -1;
        if (auto* group = GroupOf(window, index)) {
            RefreshTab(group, index, *document);
        } else if (!ChildAccess::RelatedGroup(*document) && ::IsWindowVisible(window) && document->CanShowOnMDITabs()) {
            auto* target = ActiveGroup();
            if (!target) target = FirstGroup();
            if (!target) target = InsertGroup(nullptr, WindowBounds(m_hWnd), true);
            if (!target) break;
            AddDocument(target, *document);
            ChildAccess::RelatedGroup(*document) = target;
            if (window == active) selected = window;
        }
    }
    return selected;
}

void ClientArea::SelectDocument(HWND document) {
    if (!m_bIsMDITabbedGroup) {
        const int index = m_bTabIsEnabled && IsDocument(document) ? m_wndTab.GetTabFromHwnd(document) : -1;
        if (index < 0) return;
        if (index != m_wndTab.GetActiveTab()) m_wndTab.SetActiveTab(index);
        Activate(document);
        return;
    }
    int index = -1;
    auto* group = GroupOf(document, index);
    if (!group) return;
    MarkActiveGroup(group);
    if (index != group->GetActiveTab()) group->SetActiveTab(index);
    Activate(document);
}

// Ctrl+Tab follows the tabs, from one group into the next.
bool ClientArea::SelectAdjacent(bool previous) {
    CMFCTabCtrl* tabs = nullptr;
    if (m_bIsMDITabbedGroup) {
        tabs = ActiveGroup();
        if (!tabs) tabs = FirstGroup();
    } else if (m_bTabIsEnabled) {
        tabs = &m_wndTab;
    }
    if (!tabs || !tabs->GetTabsNum()) return false;
    int index = tabs->GetActiveTab() + (previous ? -1 : 1);
    if (index < 0 || index >= tabs->GetTabsNum()) {
        const auto groups = Groups();
        const auto found = std::find(groups.begin(), groups.end(), tabs);
        if (m_bIsMDITabbedGroup && found != groups.end()) {
            const std::size_t position = found - groups.begin();
            tabs = groups[(position + (previous ? groups.size() - 1 : 1)) % groups.size()];
        }
        index = previous ? tabs->GetTabsNum() - 1 : 0;
    }
    const auto* page = tabs->GetTabWnd(index);
    const HWND window = page ? page->GetSafeHwnd() : nullptr;
    if (!IsDocument(window)) return false;
    if (index != tabs->GetActiveTab()) tabs->SetActiveTab(index);
    Activate(window);
    return true;
}

// ---------------------------------------------------------------------------
// Dragging a tab
// ---------------------------------------------------------------------------
void DrawGroupOutline(const RECT* next, const RECT* previous) {
    constexpr SIZE width{4, 4};
    const CRect none(0, 0, 0, 0);
    CWindowDC desktop(nullptr);
    impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
        &desktop, next ? next : none, width, previous, width, nullptr, nullptr);
}

void ClientArea::ShowNewGroup(const CRect& screen) {
    if (::EqualRect(screen, m_rectNewTabGroup)) return;
    const CRect previous = m_rectNewTabGroup;
    m_rectNewTabGroup = screen;
    DrawGroupOutline(screen.IsRectEmpty() ? nullptr : static_cast<const RECT*>(screen),
        previous.IsRectEmpty() ? nullptr : static_cast<const RECT*>(previous));
}

// The tabs of a group, and its page, on the screen.
CRect PageOf(const CMFCTabCtrl& tabs) { return ToScreen(tabs.m_hWnd, TabAccess::Of(tabs).Strip().page); }

CRect TabStrip(const CMFCTabCtrl& tabs) {
    CRect strip;
    tabs.GetTabsRect(strip);
    return ToScreen(tabs.m_hWnd, strip);
}

// A tab goes into the group whose tabs are under the cursor. At the far edge of
// a group it opens a new one. Elsewhere a menu will ask.
LRESULT ClientArea::DragTab(CPoint point) {
    auto* source = GroupOfActiveDocument();
    if (!source || (source->GetTabsNum() < 2 && m_lstTabbedGroups.GetCount() < 2)) return FALSE;
    point = ToScreen(source->m_hWnd, point);
    if (::PtInRect(TabStrip(*source), point)) {
        CancelDrag();
        ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
        return FALSE;
    }
    CRect client;
    GetClientRect(client);
    const auto& global = openmfc::detail::tabs::Global();
    if (!::PtInRect(ToScreen(m_hWnd, client), point)) {
        CancelDrag();
        ::SetCursor(global.hcurNoMoveTab);
        return TRUE;
    }
    CRect outline(0, 0, 0, 0);
    m_bNewVericalGroup = m_groupAlignment == sideBySide;
    if (auto* target = GroupAt(point)) {
        const CRect bounds = WindowBounds(target->m_hWnd);
        const int fromRight = bounds.right - point.x;
        const int fromBottom = bounds.bottom - point.y;
        const bool atRight = m_groupAlignment != stacked && fromRight <= m_nNewGroupMargin;
        const bool atBottom = m_groupAlignment != sideBySide && fromBottom <= m_nNewGroupMargin;
        if ((target != source || source->GetTabsNum() > 1) && (atRight || atBottom)) {
            m_bNewVericalGroup = atRight && (!atBottom || fromRight < fromBottom);
            outline = bounds;
            if (m_bNewVericalGroup) outline.left = outline.right - bounds.Width() / 2;
            else outline.top = outline.bottom - bounds.Height() / 2;
        } else if (target != source && ::PtInRect(TabStrip(*target), point)) {
            outline = PageOf(*target);
        }
    }
    ShowNewGroup(outline);
    ::SetCursor(global.hcurMoveTab);
    return TRUE;
}

void ClientArea::DropTab(CPoint point) {
    auto* source = GroupOfActiveDocument();
    const CRect outline = m_rectNewTabGroup;
    const bool besides = m_bNewVericalGroup != FALSE;
    CancelDrag();
    if (!source) return;
    point = ToScreen(source->m_hWnd, point);
    auto* target = GroupAt(point);
    if (!outline.IsRectEmpty() && target) {
        if (::EqualRect(outline, PageOf(*target))) MoveDocument(source, target, -1);
        else MoveToNewGroup(source, target, outline, besides);
        return;
    }
    CRect client;
    GetClientRect(client);
    if (!::PtInRect(ToScreen(m_hWnd, client), point)) return;
    auto* frame = FrameEx();
    const HWND window = target ? target->m_hWnd : nullptr;
    if (!frame || frame->OnShowMDITabContextMenu(point, AllowedItems(), TRUE) || !HasGroup(source)) return;
    if (target && target != source && HasGroup(target) && target->m_hWnd == window) MoveDocument(source, target, -1);
    else if (source->GetTabsNum() > 1) NewGroup(true, 1);    // this half is one pixel smaller
}

// ---------------------------------------------------------------------------
// Saved state
// ---------------------------------------------------------------------------
void ClientArea::SaveDocumentName(CArchive& archive, CMDIChildWndEx* document) {
    CObject* state = nullptr;
    const wchar_t* name = document ? document->GetDocumentName(&state) : nullptr;
    archive << CString(name ? name : L"") << BOOL(state != nullptr);
    if (state) archive.WriteObject(state);
}

int PaneIdOf(const CMDIChildWndEx* document) {
    const auto* pane = document ? document->GetTabbedPane() : nullptr;
    return pane ? ::GetDlgCtrlID(pane->GetSafeHwnd()) : -1;
}

void WriteBounds(CArchive& archive, const RECT& bounds) {
    archive << bounds.left << bounds.top << bounds.right << bounds.bottom;
}

RECT ReadBounds(CArchive& archive) {
    RECT bounds{};
    archive >> bounds.left >> bounds.top >> bounds.right >> bounds.bottom;
    return bounds;
}

int ReadCount(CArchive& archive) {
    int count = 0;
    archive >> count;
    if (count < 0) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    return count;
}

std::unique_ptr<CObject> ReadState(CArchive& archive) {
    BOOL present = FALSE;
    archive >> present;
    return std::unique_ptr<CObject>(present ? archive.ReadObject(nullptr) : nullptr);
}

// A document that is already open gets another window.
CMDIChildWndEx* ClientArea::OpenDocument(const CString& name, CObject* state, int paneId, bool tabbed) {
    auto* frame = FrameEx();
    if (!frame) return nullptr;
    if (paneId != -1) {
        auto* manager = openmfc::detail::mfccore::DockingManagerForMdiFrame(frame);
        auto* pane = manager ? Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(manager, paneId, TRUE) : nullptr;
        return pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) ?
            frame->ControlBarToTabbedDocument(static_cast<CDockablePane*>(pane)) : nullptr;
    }
    if (name.IsEmpty() && !state) return nullptr;
    if (!tabbed || m_lstLoadedTabDocuments.Find(name) != nullptr) return frame->CreateNewWindow(name, state);
    m_lstLoadedTabDocuments.AddTail(name);
    return frame->CreateDocumentWindow(name, state);
}

void ClientArea::SerializeGroup(CArchive& archive, CMFCTabCtrl* tabs, bool group) {
    if (!tabs) return;
    auto& activeInGroup = TabAccess::Of(*tabs).Documents().activeInGroup;
    if (archive.IsStoring()) {
        const int count = tabs->GetTabsNum();
        archive << count << tabs->GetActiveTab() << activeInGroup;
        for (int index = 0; index < count; ++index) {
            const auto* page = tabs->GetTabWnd(index);
            auto* document = page ? Permanent<CMDIChildWndEx>(page->GetSafeHwnd()) : nullptr;
            SaveDocumentName(archive, document);
            CString label;
            tabs->GetTabLabel(index, label);
            archive << label << int(tabs->GetResizeMode()) << tabs->GetTabBkColor(index) << PaneIdOf(document);
        }
        auto& colors = DocumentTabs::AutoColors(*tabs);
        archive << DocumentTabs::AutoColor(*tabs) << int(colors.GetSize());
        for (INT_PTR index = 0; index < colors.GetSize(); ++index) archive << colors[index];
        archive << TabAccess::Of(*tabs).Documents().menu << DocumentTabs::SwapEnabled(*tabs) << tabs->GetTabBorderSize();
        WriteBounds(archive, *static_cast<const RECT*>(WindowBounds(tabs->GetSafeHwnd())));
        return;
    }

    const int count = ReadCount(archive);
    int activeTab = -1;
    BOOL active = FALSE;
    archive >> activeTab >> active;
    HWND selected = nullptr;
    for (int index = 0; index < count; ++index) {
        CString name, label;
        archive >> name;
        const auto state = ReadState(archive);
        int mode = 0, paneId = -1;
        COLORREF color = COLORREF(-1);
        archive >> label >> mode >> color >> paneId;
        auto* document = OpenDocument(name, state.get(), paneId, true);
        if (!document || !document->GetSafeHwnd()) continue;
        if (tabs->GetTabFromHwnd(document->m_hWnd) < 0)
            tabs->AddTab(document, label.GetString(), IconOf(tabs, *document), FALSE);
        tabs->SetTabBkColor(tabs->GetTabFromHwnd(document->m_hWnd), color);
        if (group) ChildAccess::RelatedGroup(*document) = tabs;
        if (index == activeTab) selected = document->m_hWnd;
    }
    BOOL autoColor = FALSE, menu = FALSE, swap = TRUE;
    int border = -1;
    archive >> autoColor;
    CArray<COLORREF, COLORREF> colors;
    for (int left = ReadCount(archive); left > 0; --left) {
        COLORREF color = 0;
        archive >> color;
        colors.Add(color);
    }
    archive >> menu >> swap >> border;
    CRect bounds = ReadBounds(archive);
    impl__SetAutoColors_CMFCBaseTabCtrl__QEAAXAEBV__CArray_KK___Z(tabs, colors);
    impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(tabs, autoColor);
    tabs->EnableTabDocumentsMenu(menu);
    tabs->EnableTabSwap(swap);
    if (border >= 0 && count) static_cast<CMFCBaseTabCtrl*>(tabs)->SetTabBorderSize(border, FALSE);
    if (group) {
        ScreenToClient(bounds);
        ::SetWindowPos(tabs->GetSafeHwnd(), nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
            SWP_NOACTIVATE | SWP_NOZORDER);
        if (active) MarkActiveGroup(tabs);
    }
    const int index = selected ? tabs->GetTabFromHwnd(selected) : -1;
    if (index >= 0 && index != tabs->GetActiveTab()) tabs->SetActiveTab(index);
}

void ClientArea::SerializeDocuments(CArchive& archive) {
    if (archive.IsStoring()) {
        // From the bottom to the top, so that they come back in this order.
        auto documents = Documents();
        std::reverse(documents.begin(), documents.end());
        documents.erase(std::remove_if(documents.begin(), documents.end(), [](CMDIChildWndEx* document) {
            CObject* state = nullptr;
            const wchar_t* name = document->GetDocumentName(&state);
            return !name || !*name;
        }), documents.end());
        archive << int(documents.size());
        const HWND active = ActiveWindow();
        for (auto* document : documents) {
            SaveDocumentName(archive, document);
            WINDOWPLACEMENT place{sizeof place};
            ::GetWindowPlacement(document->m_hWnd, &place);
            archive << place.flags << place.length;
            for (LONG value : {place.ptMaxPosition.x, place.ptMaxPosition.y, place.ptMinPosition.x, place.ptMinPosition.y})
                archive << value;
            WriteBounds(archive, place.rcNormalPosition);
            archive << place.showCmd;
            archive << BOOL(document->m_hWnd == active) << PaneIdOf(document);
        }
        return;
    }
    HWND selected = nullptr;
    for (int left = ReadCount(archive); left > 0; --left) {
        CString name;
        archive >> name;
        const auto state = ReadState(archive);
        WINDOWPLACEMENT place{};
        BOOL active = FALSE;
        int paneId = -1;
        archive >> place.flags >> place.length >> place.ptMaxPosition.x >> place.ptMaxPosition.y >>
            place.ptMinPosition.x >> place.ptMinPosition.y;
        place.length = sizeof place;
        place.rcNormalPosition = ReadBounds(archive);
        archive >> place.showCmd >> active >> paneId;
        auto* document = OpenDocument(name, state.get(), paneId, false);
        const HWND window = document ? document->GetSafeHwnd() : nullptr;
        if (!window) continue;
        ::SetWindowPlacement(window, &place);
        if (active) selected = window;
    }
    Activate(selected);
}

void ClientArea::SerializeState(CArchive& archive) {
    if (archive.IsStoring()) {
        m_mdiTabParams.Serialize(archive);
        archive << m_bTabIsEnabled << m_bIsMDITabbedGroup << m_bTabIsVisible << int(m_groupAlignment)
                << m_nResizeMargin << m_nNewGroupMargin;
        if (m_bTabIsEnabled) {
            SerializeGroup(archive, &m_wndTab, false);
        } else if (m_bIsMDITabbedGroup) {
            const auto groups = Groups();
            archive << int(groups.size());
            for (auto* group : groups) SerializeGroup(archive, group, false);
        } else {
            SerializeDocuments(archive);
        }
        return;
    }

    CMDITabInfo settings = m_mdiTabParams;
    settings.Serialize(archive);
    BOOL tabs = FALSE, groups = FALSE, visible = FALSE;
    int alignment = noAlignment;
    int resizeMargin = 0, newGroupMargin = 0;
    archive >> tabs >> groups >> visible >> alignment >> resizeMargin >> newGroupMargin;
    std::vector<HWND> open;
    for (auto* document : Documents()) open.push_back(document->m_hWnd);
    for (HWND window : open)
        if (IsDocument(window)) ::SendMessageW(window, WM_CLOSE, 0, 0);
    if (!::IsWindow(m_hWnd)) return;
    m_lstLoadedTabDocuments.RemoveAll();
    if (tabs) EnableTabs(true, settings);
    else if (groups) EnableGroups(true, settings);
    else if (m_bIsMDITabbedGroup) EnableGroups(false, settings);
    else if (m_bTabIsEnabled) EnableTabs(false, settings);
    m_mdiTabParams = settings;
    m_bTabIsVisible = visible;
    m_nResizeMargin = resizeMargin;
    m_nNewGroupMargin = newGroupMargin;
    {
        const UpdateLock lock(m_bDisableUpdateTabs);
        if (tabs) {
            SerializeGroup(archive, &m_wndTab, false);
        } else if (groups) {
            m_groupAlignment = alignment == stacked ? stacked : sideBySide;
            const auto finish = [this] {
                for (auto* group : Groups()) if (HasGroup(group) && !group->GetTabsNum()) RemoveGroup(group, false);
                if (m_lstTabbedGroups.GetCount() < 2) m_groupAlignment = noAlignment;
                UpdateSplitters();
            };
            try {
                for (int left = ReadCount(archive); left > 0; --left) {
                    auto* group = InsertGroup(nullptr, WindowBounds(m_hWnd), true);
                    if (!group) AfxThrowMemoryException();
                    SerializeGroup(archive, group, true);
                }
            } catch (...) {
                finish();
                throw;
            }
            finish();
        } else {
            SerializeDocuments(archive);
        }
    }
    auto* active = tabs ? &m_wndTab : ActiveGroup();
    const auto* page = active ? active->GetTabWnd(active->GetActiveTab()) : nullptr;
    if (page) Activate(page->GetSafeHwnd());
    UpdateTabs(false);
    LayOutFrame();
}

CString ProfileKey(const wchar_t* profile, UINT id) {
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* path = impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        reinterpret_cast<CString*>(storage), profileSection, profile);
    CString key;
    key.Format(L"%s%s-%d", path->GetString(), profileSection, static_cast<int>(id));
    path->~CString();
    return key;
}

// The next document that has a tab in the taskbar, through all groups.
CMDIChildWndEx* NextOnTaskbar(const ClientArea& area, CMFCTabCtrl* tabs, int index) {
    for (; tabs; tabs = area.m_bIsMDITabbedGroup ? area.NextGroup(tabs) : nullptr, index = 0) {
        for (; index < tabs->GetTabsNum(); ++index) {
            const auto* page = index < 0 ? nullptr : tabs->GetTabWnd(index);
            auto* document = page ? Permanent<CMDIChildWndEx>(page->GetSafeHwnd()) : nullptr;
            if (document && openmfc::detail::mdi::TaskbarWindow(document)) return document;
        }
    }
    return nullptr;
}
}

// Symbol: ??0CMDIClientAreaWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMDIClientAreaWnd__QEAA_XZ(void* pThis) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CMDIClientAreaWnd);
    return pThis ? ::new (pThis) ClientArea : nullptr;
}

// Symbol: ??1CMDIClientAreaWnd@@UEAA@XZ
extern "C" void MS_ABI impl___1CMDIClientAreaWnd__UEAA_XZ(void* pThis) {
    if (pThis) ClientArea::Of(pThis).ClientArea::~ClientArea();
}
// Symbol: ?GetThisClass@CMDIClientAreaWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIClientAreaWnd__SAPEAUCRuntimeClass__XZ() {
    return &g_cmdiClientAreaRuntimeClass;
}
// Symbol: ?GetRuntimeClass@CMDIClientAreaWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIClientAreaWnd__UEBAPEAUCRuntimeClass__XZ(void* pThis) {
    return pThis ? &g_cmdiClientAreaRuntimeClass : nullptr;
}
// Symbol: ?OnUpdateTabs@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateTabs_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (pThis) ClientArea::Of(pThis).UpdateTabs(false);
    return 0;
}

void* openmfc::detail::mdi::CreateClientArea() {
    void* storage = ::operator new(sizeof(ClientArea));
    return impl___0CMDIClientAreaWnd__QEAA_XZ(storage);
}

void openmfc::detail::mdi::DeleteClientArea(void* area) {
    if (!area) return;
    impl___1CMDIClientAreaWnd__UEAA_XZ(area);
    ::operator delete(area);
}

bool openmfc::detail::mdi::AttachClientArea(void* area, HWND window) {
    if (!area) return false;
    auto& client = ClientArea::Of(area);
    if (client.m_hWnd) return client.m_hWnd == window;
    return ::IsWindow(window) && client.SubclassWindow(window);
}

int openmfc::detail::mdi::TabMode(void* area) {
    if (!area) return 0;
    const auto& client = ClientArea::Of(area);
    return client.m_bTabIsEnabled ? 1 : client.m_bIsMDITabbedGroup ? 2 : 0;
}

CMFCTabCtrl& openmfc::detail::mdi::Tabs(void* area) {
    return ClientArea::Of(area).m_wndTab;
}

const CObList& openmfc::detail::mdi::Groups(void* area) {
    static const CObList none;
    return area ? ClientArea::Of(area).m_lstTabbedGroups : none;
}

void openmfc::detail::mdi::SetTabsVisible(void* area, bool visible) {
    if (!area) return;
    auto& client = ClientArea::Of(area);
    client.m_bTabIsVisible = visible;
    const int command = visible ? SW_SHOWNOACTIVATE : SW_HIDE;
    if (client.m_bTabIsEnabled) ::ShowWindow(client.m_wndTab.GetSafeHwnd(), command);
    else if (client.m_bIsMDITabbedGroup) for (auto* group : client.Groups()) ::ShowWindow(group->GetSafeHwnd(), command);
}

// Symbol: ?UpdateTabs@CMDIClientAreaWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(void* pThis, int visible) {
    if (pThis) ClientArea::Of(pThis).UpdateTabs(visible != FALSE);
}

// Symbol: ?SetTaskbarTabOrder@CMDIClientAreaWnd@@QEAAXXZ
extern "C" void MS_ABI impl__SetTaskbarTabOrder_CMDIClientAreaWnd__QEAAXXZ(void* pThis) {
    if (!pThis) return;
    const auto& client = ClientArea::Of(pThis);
    auto* tabs = client.m_bIsMDITabbedGroup ? client.FirstGroup() :
        client.m_bTabIsEnabled ? const_cast<CMFCTabCtrl*>(&client.m_wndTab) : nullptr;
    std::vector<CMDIChildWndEx*> documents;
    for (; tabs; tabs = client.m_bIsMDITabbedGroup ? client.NextGroup(tabs) : nullptr)
        for (int index = 0; index < tabs->GetTabsNum(); ++index)
            if (const auto* page = tabs->GetTabWnd(index))
                if (auto* document = Permanent<CMDIChildWndEx>(page->GetSafeHwnd())) documents.push_back(document);
    CMDIChildWndEx* next = nullptr;
    for (auto document = documents.rbegin(); document != documents.rend(); ++document) {
        if (!openmfc::detail::mdi::TaskbarWindow(*document)) continue;
        impl__SetTaskbarTabOrder_CMDIChildWndEx__QEAAXPEAV1__Z(*document, next);
        next = *document;
    }
}
// Symbol: ?AdjustMDIChildren@CMDIClientAreaWnd@@AEAAXPEAVCMFCTabCtrl@@@Z
extern "C" void MS_ABI impl__AdjustMDIChildren_CMDIClientAreaWnd__AEAAXPEAVCMFCTabCtrl___Z(void* pThis, void* pTabGroup) {
    if (pThis) ClientArea::Of(pThis).FitDocuments(static_cast<CMFCTabCtrl*>(pTabGroup));
}

// Symbol: ?ApplyParams@CMDIClientAreaWnd@@AEAAXPEAVCMFCTabCtrl@@@Z
extern "C" void MS_ABI impl__ApplyParams_CMDIClientAreaWnd__AEAAXPEAVCMFCTabCtrl___Z(void* pThis, void* pTabGroup) {
    if (pThis) ClientArea::Of(pThis).ApplySettings(static_cast<CMFCTabCtrl*>(pTabGroup));
}

// The frame asks for the bounds of its client window. MDI tabs take all of
// them and leave their page to the window.
// Symbol: ?CalcWindowRect@CMDIClientAreaWnd@@MEAAXPEAUtagRECT@@I@Z
extern "C" void MS_ABI impl__CalcWindowRect_CMDIClientAreaWnd__MEAAXPEAUtagRECT__I_Z(
    void* pThis, RECT* bounds, unsigned int adjustType) {
    if (!pThis || !bounds) return;
    auto& client = ClientArea::Of(pThis);
    if (client.m_bIsMDITabbedGroup) {
        client.LayOutGroups(*bounds);
    } else if (client.m_bTabIsEnabled && client.m_wndTab.GetSafeHwnd()) {
        if (!client.m_bTabIsVisible) return;
        const CRect place(*bounds);
        const CRect screen = WindowBounds(client.m_wndTab.m_hWnd);
        if (screen.Width() == place.Width() && screen.Height() == place.Height()) client.m_wndTab.RecalcLayout();
        ::SetWindowPos(client.m_wndTab.m_hWnd, HWND_BOTTOM, place.left, place.top, place.Width(), place.Height(), SWP_NOACTIVATE);
        if (!client.m_wndTab.GetTabsNum()) return;
        CRect page = TabAccess::Of(client.m_wndTab).Strip().page;
        page.OffsetRect(place.TopLeft());
        ::CopyRect(bounds, page);
    } else {
        client.CWnd::CalcWindowRect(bounds, adjustType);
    }
}

// Symbol: ?CalcWindowRectForMDITabbedGroups@CMDIClientAreaWnd@@QEAAXPEAUtagRECT@@I@Z
extern "C" void MS_ABI impl__CalcWindowRectForMDITabbedGroups_CMDIClientAreaWnd__QEAAXPEAUtagRECT__I_Z(
    void* pThis, RECT* bounds, unsigned int) {
    if (pThis && bounds) ClientArea::Of(pThis).LayOutGroups(*bounds);
}

// Symbol: ?CloseAllWindows@CMDIClientAreaWnd@@QEAAXPEAVCMFCTabCtrl@@@Z
extern "C" void MS_ABI impl__CloseAllWindows_CMDIClientAreaWnd__QEAAXPEAVCMFCTabCtrl___Z(void* pThis, void* pTabGroup) {
    if (pThis) ClientArea::Of(pThis).CloseDocuments(static_cast<CMFCTabCtrl*>(pTabGroup));
}

// Symbol: ?CreateNewTabGroup@CMDIClientAreaWnd@@AEAAPEAVCMFCTabCtrl@@PEAV2@VCRect@@H@Z
extern "C" void* MS_ABI impl__CreateNewTabGroup_CMDIClientAreaWnd__AEAAPEAVCMFCTabCtrl__PEAV2_VCRect__H_Z(void* pThis, void* pTabGroup, const RECT* pRect, int bVertical) {
    return pThis && pRect ?
        ClientArea::Of(pThis).InsertGroup(static_cast<CMFCTabCtrl*>(pTabGroup), *pRect, bVertical != FALSE) : nullptr;
}

// Symbol: ?CreateTabGroup@CMDIClientAreaWnd@@UEAAPEAVCMFCTabCtrl@@PEAV2@@Z
extern "C" void* MS_ABI impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z(void* pThis, void* pTabGroup) {
    return pThis ? ClientArea::Of(pThis).MakeTabControl(static_cast<CMFCTabCtrl*>(pTabGroup)) : nullptr;
}

// Symbol: ?DrawNewGroupRect@CMDIClientAreaWnd@@AEAAXPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__DrawNewGroupRect_CMDIClientAreaWnd__AEAAXPEBUtagRECT__0_Z(void* pThis, const RECT* pRectNew, const RECT* pRectOld) {
    if (pThis && (pRectNew || pRectOld)) DrawGroupOutline(pRectNew, pRectOld);
}

// Symbol: ?EnableMDITabbedGroups@CMDIClientAreaWnd@@QEAAXHAEBVCMDITabInfo@@@Z
extern "C" void MS_ABI impl__EnableMDITabbedGroups_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(
    void* pThis, int enable, const void* params) {
    if (pThis && params) ClientArea::Of(pThis).EnableGroups(enable != FALSE, *static_cast<const CMDITabInfo*>(params));
}

// Symbol: ?EnableMDITabs@CMDIClientAreaWnd@@QEAAXHAEBVCMDITabInfo@@@Z
extern "C" void MS_ABI impl__EnableMDITabs_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(
    void* pThis, int enable, const void* params) {
    if (pThis && params) ClientArea::Of(pThis).EnableTabs(enable != FALSE, *static_cast<const CMDITabInfo*>(params));
}

// Symbol: ?EnableMDITabsLastActiveActivation@CMDIClientAreaWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableMDITabsLastActiveActivation_CMDIClientAreaWnd__QEAAXH_Z(void* pThis, int bLastActiveTab) {
    if (!pThis) return;
    auto& client = ClientArea::Of(pThis);
    client.m_bLastActiveTab = bLastActiveTab;
    DocumentTabs::ActivateLastActive(client.m_wndTab, bLastActiveTab);
    for (auto* group : client.Groups()) DocumentTabs::ActivateLastActive(*group, bLastActiveTab);
}

// Symbol: ?FindActiveTabWnd@CMDIClientAreaWnd@@QEAAPEAVCMFCTabCtrl@@XZ
extern "C" void* MS_ABI impl__FindActiveTabWnd_CMDIClientAreaWnd__QEAAPEAVCMFCTabCtrl__XZ(void* pThis) {
    return pThis ? ClientArea::Of(pThis).ActiveGroup() : nullptr;
}

// Symbol: ?FindActiveTabWndByActiveChild@CMDIClientAreaWnd@@QEAAPEAVCMFCTabCtrl@@XZ
extern "C" void* MS_ABI impl__FindActiveTabWndByActiveChild_CMDIClientAreaWnd__QEAAPEAVCMFCTabCtrl__XZ(void* pThis) {
    return pThis ? ClientArea::Of(pThis).GroupOfActiveDocument() : nullptr;
}

// Symbol: ?FindNextRegisteredWithTaskbarMDIChild@CMDIClientAreaWnd@@QEAAPEAVCMDIChildWndEx@@PEAV2@@Z
extern "C" void* MS_ABI impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAV2__Z(void* pThis, void* pMDIChild) {
    if (!pThis || !pMDIChild) return nullptr;
    auto& client = ClientArea::Of(pThis);
    const HWND window = static_cast<CMDIChildWndEx*>(pMDIChild)->GetSafeHwnd();
    int index = -1;
    CMFCTabCtrl* tabs = nullptr;
    if (client.m_bIsMDITabbedGroup) {
        tabs = client.GroupOf(window, index);
    } else if (client.m_bTabIsEnabled && window) {
        index = client.m_wndTab.GetTabFromHwnd(window);
        tabs = index >= 0 ? &client.m_wndTab : nullptr;
    }
    return NextOnTaskbar(client, tabs, index + 1);
}

// Symbol: ?FindNextRegisteredWithTaskbarMDIChild@CMDIClientAreaWnd@@QEAAPEAVCMDIChildWndEx@@PEAVCMFCTabCtrl@@H@Z
extern "C" void* MS_ABI impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAVCMFCTabCtrl__H_Z(void* pThis, void* pTabGroup, int nStartFrom) {
    return pThis ? NextOnTaskbar(ClientArea::Of(pThis), static_cast<CMFCTabCtrl*>(pTabGroup), nStartFrom) : nullptr;
}

// Symbol: ?FindTabWndByChild@CMDIClientAreaWnd@@QEAAPEAVCMFCTabCtrl@@PEAUHWND__@@AEAH@Z
extern "C" void* MS_ABI impl__FindTabWndByChild_CMDIClientAreaWnd__QEAAPEAVCMFCTabCtrl__PEAUHWND____AEAH_Z(void* pThis, HWND hWnd, int* pnTabIndex) {
    int unused = -1;
    return pThis ? ClientArea::Of(pThis).GroupOf(hWnd, pnTabIndex ? *pnTabIndex : unused) : nullptr;
}

// Symbol: ?GetFirstTabWnd@CMDIClientAreaWnd@@QEAAPEAVCMFCTabCtrl@@XZ
extern "C" void* MS_ABI impl__GetFirstTabWnd_CMDIClientAreaWnd__QEAAPEAVCMFCTabCtrl__XZ(void* pThis) {
    return pThis ? ClientArea::Of(pThis).FirstGroup() : nullptr;
}

// Symbol: ?GetMDITabsContextMenuAllowedItems@CMDIClientAreaWnd@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetMDITabsContextMenuAllowedItems_CMDIClientAreaWnd__QEAAKXZ(void* pThis) {
    return pThis ? ClientArea::Of(pThis).AllowedItems() : 0;
}

// Symbol: ?GetNextTabWnd@CMDIClientAreaWnd@@AEAAPEAVCMFCTabCtrl@@PEAV2@H@Z
extern "C" void* MS_ABI impl__GetNextTabWnd_CMDIClientAreaWnd__AEAAPEAVCMFCTabCtrl__PEAV2_H_Z(void* pThis, void* pTabGroup, int bWithoutAsserts) {
    return pThis ? ClientArea::Of(pThis).NextGroup(static_cast<CMFCTabCtrl*>(pTabGroup)) : nullptr;
}

// Symbol: ?IsKeepClientEdge@CMDIClientAreaWnd@@AEAAHXZ
extern "C" int MS_ABI impl__IsKeepClientEdge_CMDIClientAreaWnd__AEAAHXZ(void* pThis) {
    return pThis && !ClientArea::Of(pThis).m_bIsMDITabbedGroup;
}

// Symbol: ?IsMemberOfMDITabGroup@CMDIClientAreaWnd@@QEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__IsMemberOfMDITabGroup_CMDIClientAreaWnd__QEAAHPEAVCWnd___Z(void* pThis, void* pWnd) {
    return pThis && pWnd && ClientArea::Of(pThis).m_lstTabbedGroups.Find(static_cast<CWnd*>(pWnd)) != nullptr;
}

// Symbol: ?MDITabMoveToNextGroup@CMDIClientAreaWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__MDITabMoveToNextGroup_CMDIClientAreaWnd__QEAAXH_Z(void* pThis, int bNext) {
    if (pThis) ClientArea::Of(pThis).MoveToNextGroup(bNext != FALSE);
}

// Symbol: ?MDITabNewGroup@CMDIClientAreaWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__MDITabNewGroup_CMDIClientAreaWnd__QEAAXH_Z(void* pThis, int bVertical) {
    if (pThis) ClientArea::Of(pThis).NewGroup(bVertical != FALSE);
}

// Symbol: ?MoveWindowToTabGroup@CMDIClientAreaWnd@@QEAAHPEAVCMFCTabCtrl@@0H@Z
extern "C" int MS_ABI impl__MoveWindowToTabGroup_CMDIClientAreaWnd__QEAAHPEAVCMFCTabCtrl__0H_Z(
    void* pThis, void* pFrom, void* pTo, int index) {
    return pThis && ClientArea::Of(pThis).MoveDocument(static_cast<CMFCTabCtrl*>(pFrom), static_cast<CMFCTabCtrl*>(pTo), index);
}

// Symbol: ?OnActiveTabChanged@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnActiveTabChanged_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    auto& client = ClientArea::Of(pThis);
    auto* group = reinterpret_cast<CMFCTabCtrl*>(lParam);
    const int index = static_cast<int>(wParam);
    if (!client.m_bIsMDITabbedGroup || !client.HasGroup(group) || index < 0 || index >= group->GetTabsNum()) return 0;
    const auto* page = group->GetTabWnd(index);
    if (page && client.ActiveWindow() == page->GetSafeHwnd()) client.MarkActiveGroup(group);
    return 0;
}

// Symbol: ?OnCancelTabMove@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnCancelTabMove_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64, __int64) {
    if (pThis) ClientArea::Of(pThis).CancelDrag();
    return 0;
}

// The splitter of a group has a new place.
// Symbol: ?OnDragComplete@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnDragComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis || !lParam) return FALSE;
    auto& client = ClientArea::Of(pThis);
    auto* group = reinterpret_cast<CMFCTabCtrl*>(wParam);
    auto* next = client.NextGroup(group);
    if (!next || client.m_bInsideDragComplete) return FALSE;
    client.m_bInsideDragComplete = TRUE;
    CRect bounds(*reinterpret_cast<const RECT*>(lParam));
    // Only the size of the group is new, not its position.
    const CRect current = WindowBounds(group->GetSafeHwnd());
    CRect rest = WindowBounds(next->GetSafeHwnd());
    if (client.m_groupAlignment == ClientArea::stacked) rest.top = bounds.bottom;
    else rest.left = bounds.right;
    bounds.OffsetRect(current.left - bounds.left, current.top - bounds.top);
    for (auto [tabs, place] : {std::pair{group, bounds}, std::pair{next, rest}}) {
        client.ScreenToClient(place);
        ::SetWindowPos(tabs->GetSafeHwnd(), nullptr, place.left, place.top, (std::max)(0, place.Width()),
            (std::max)(0, place.Height()), SWP_NOACTIVATE | SWP_NOZORDER);
        if (client.HasGroup(tabs)) client.FitDocuments(tabs);
    }
    client.m_bInsideDragComplete = FALSE;
    return TRUE;
}

// Visible documents in groups cover the window. Otherwise the frame, then the
// visual manager, may paint the background before the system does.
// Symbol: ?OnEraseBkgnd@CMDIClientAreaWnd@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMDIClientAreaWnd__IEAAHPEAVCDC___Z(void* pThis, void* pDC) {
    if (!pThis) return FALSE;
    auto& client = ClientArea::Of(pThis);
    if (client.m_bIsMDITabbedGroup && ::IsWindowVisible(client.ActiveWindow())) return TRUE;
    auto* dc = static_cast<CDC*>(pDC);
    auto* frame = client.FrameEx();
    if (dc && frame && frame->OnEraseMDIClientBackground(dc)) return TRUE;
    CRect bounds;
    client.GetClientRect(bounds);
    if (dc && CMFCVisualManager::GetInstance()->OnEraseMDIClientArea(dc, bounds)) return TRUE;
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(&client));
}

// The splitter can go as far as both groups keep their minimum size.
// Symbol: ?OnGetDragBounds@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetDragBounds_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis || !lParam) return FALSE;
    const auto& client = ClientArea::Of(pThis);
    const auto* group = reinterpret_cast<CMFCTabCtrl*>(wParam);
    const auto* next = client.NextGroup(group);
    if (!next) return FALSE;
    CRect bounds = WindowBounds(group->GetSafeHwnd());
    bounds.UnionRect(bounds, WindowBounds(next->GetSafeHwnd()));
    if (client.m_groupAlignment == ClientArea::stacked) bounds.DeflateRect(0, client.m_nResizeMargin);
    else bounds.DeflateRect(client.m_nResizeMargin, 0);
    ::CopyRect(reinterpret_cast<RECT*>(lParam), bounds);
    return TRUE;
}

// Symbol: ?OnMDIDestroy@CMDIClientAreaWnd@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnMDIDestroy_CMDIClientAreaWnd__IEAAXPEAVCWnd___Z(void* pThis, void* pWnd) {
    if (!pThis) return;
    auto& client = ClientArea::Of(pThis);
    const RedrawLock lock(client.m_hWnd);
    const UpdateLock updateLock(client.m_bDisableUpdateTabs);
    const HWND window = pWnd ? static_cast<CWnd*>(pWnd)->GetSafeHwnd() : nullptr;
    // Without its tab, the document is not selected again on the way.
    if (client.m_bIsMDITabbedGroup) {
        int index = -1;
        if (auto* group = client.GroupOf(window, index)) {
            group->RemoveTab(index);
            if (client.HasGroup(group) && !group->GetTabsNum()) client.RemoveGroup(group, false);
        }
    } else if (client.m_bTabIsEnabled && window) {
        const int index = client.m_wndTab.GetTabFromHwnd(window);
        if (index >= 0) client.m_wndTab.RemoveTab(index);
        if (!client.m_wndTab.GetTabsNum()) client.LayOutFrame();
    }
    impl__Default_CWnd__IEAA_JXZ(&client);
}

// Symbol: ?OnMDINext@CMDIClientAreaWnd@@IEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnMDINext_CMDIClientAreaWnd__IEAAXPEAVCWnd__H_Z(void* pThis, void* pWnd, int previous) {
    if (!pThis) return;
    auto& client = ClientArea::Of(pThis);
    if (!client.SelectAdjacent(previous != FALSE)) impl__Default_CWnd__IEAA_JXZ(&client);
}

namespace {
// A bar of the frame, which can be inside a dock site.
template<class Bar>
Bar* FrameBar(HWND parent, HWND client) {
    for (HWND window = ::GetWindow(parent, GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT)) {
        if (window == client) continue;
        if (auto* bar = Permanent<Bar>(window)) return bar;
        const auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (object && object->IsKindOf(impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ()))
            if (auto* bar = FrameBar<Bar>(window, client)) return bar;
    }
    return nullptr;
}
}

// Documents in groups always fill their page.
extern "C" LRESULT OpenMfcMaximizeDocument(void* object, WPARAM window, LPARAM) {
    auto& client = ClientArea::Of(object);
    if (!client.m_bIsMDITabbedGroup) return impl__Default_CWnd__IEAA_JXZ(&client);
    ::SendMessageW(client.m_hWnd, WM_MDIACTIVATE, window, 0);
    return 0;
}

// The menu bar and the ribbon show data about the active document, so they
// follow a refresh of the window menu.
// Symbol: ?OnMDIRefreshMenu@CMDIClientAreaWnd@@IEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__OnMDIRefreshMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____XZ(void* pThis) {
    if (!pThis) return nullptr;
    auto& client = ClientArea::Of(pThis);
    const auto result = reinterpret_cast<HMENU>(impl__Default_CWnd__IEAA_JXZ(&client));
    auto* frame = client.FrameEx();
    if (!frame) return result;
    if (auto* bar = FrameBar<CMFCMenuBar>(frame->m_hWnd, client.m_hWnd))
        FrameAccess::WindowMenu(*frame) = reinterpret_cast<HMENU>(frame->GetWindowMenuPopup(bar->m_hDefaultMenu));
    if (auto* ribbon = FrameBar<CMFCRibbonBar>(frame->m_hWnd, client.m_hWnd))
        impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(ribbon, client.ActiveDocument());
    return result;
}

// A menu bar takes over the menu of the frame. The list of windows still goes
// into the given popup.
// Symbol: ?OnMDISetMenu@CMDIClientAreaWnd@@IEAAPEAUHMENU__@@PEAU2@0@Z
extern "C" HMENU MS_ABI impl__OnMDISetMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____PEAU2_0_Z(void* pThis, HMENU hmenuFrame, HMENU hmenuWindow) {
    if (!pThis) return nullptr;
    auto& client = ClientArea::Of(pThis);
    auto* frame = client.FrameEx();
    if (!frame || !frame->OnSetMenu(hmenuFrame))
        return reinterpret_cast<HMENU>(impl__Default_CWnd__IEAA_JXZ(&client));
    client.CWnd::DefWindowProcW(WM_MDISETMENU, 0, reinterpret_cast<LPARAM>(hmenuWindow));
    return nullptr;
}

// Symbol: ?OnMoveTabComplete@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnMoveTabComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wp, __int64 lp) {
    if (pThis) ClientArea::Of(pThis).DropTab(CPoint(GET_X_LPARAM(lp), GET_Y_LPARAM(lp)));
    return 0;
}

// Tab groups have their own frame.
// Symbol: ?OnStyleChanging@CMDIClientAreaWnd@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanging_CMDIClientAreaWnd__IEAAXHPEAUtagSTYLESTRUCT___Z(void* pThis, int nStyleType, STYLESTRUCT* lpss) {
    if (!pThis) return;
    if (nStyleType == GWL_EXSTYLE && lpss && !impl__IsKeepClientEdge_CMDIClientAreaWnd__AEAAHXZ(pThis))
        lpss->styleNew &= ~WS_EX_CLIENTEDGE;
    impl__Default_CWnd__IEAA_JXZ(&ClientArea::Of(pThis));
}

// Symbol: ?OnTabGroupMouseMove@CMDIClientAreaWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnTabGroupMouseMove_CMDIClientAreaWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64, __int64 lp) {
    return pThis ? ClientArea::Of(pThis).DragTab(CPoint(GET_X_LPARAM(lp), GET_Y_LPARAM(lp))) : FALSE;
}

// Symbol: ?PreSubclassWindow@CMDIClientAreaWnd@@MEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CMDIClientAreaWnd__MEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto& client = ClientArea::Of(pThis);
    client.CWnd::PreSubclassWindow();
    if (client.m_wndTab.GetSafeHwnd()) return;
    Virtual<91>(impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z)(pThis, static_cast<void*>(&client.m_wndTab));
    if (client.m_wndTab.GetSafeHwnd()) ::ShowWindow(client.m_wndTab.m_hWnd, SW_HIDE);
}

// Symbol: ?RemoveTabGroup@CMDIClientAreaWnd@@QEAAXPEAVCMFCTabCtrl@@H@Z
extern "C" void MS_ABI impl__RemoveTabGroup_CMDIClientAreaWnd__QEAAXPEAVCMFCTabCtrl__H_Z(void* pThis, void* pTabGroup, int bRecalcLayout) {
    if (pThis) ClientArea::Of(pThis).RemoveGroup(static_cast<CMFCTabCtrl*>(pTabGroup), bRecalcLayout != FALSE);
}

// Symbol: ?SaveState@CMDIClientAreaWnd@@QEAAHPEB_WI@Z
extern "C" int MS_ABI impl__SaveState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(void* pThis, const wchar_t* profile, unsigned int id) {
    if (!pThis || !ClientArea::Of(pThis).GetSafeHwnd()) return FALSE;
    try {
        CMemFile file;
        {
            CArchive archive(&file, CArchive::store);
            static_cast<CObject*>(&ClientArea::Of(pThis))->Serialize(archive);
            archive.Close();
        }
        const auto size = static_cast<UINT>(file.GetLength());
        std::unique_ptr<BYTE, decltype(&free)> data(file.Detach(), &free);
        CSettingsStore store;
        return data && store.CreateKey(ProfileKey(profile, id)) && store.Write(profileValue, data.get(), size);
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}

// Symbol: ?LoadState@CMDIClientAreaWnd@@QEAAHPEB_WI@Z
extern "C" int MS_ABI impl__LoadState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(void* pThis, const wchar_t* profile, unsigned int id) {
    if (!pThis || !ClientArea::Of(pThis).GetSafeHwnd()) return FALSE;
    CSettingsStore store(FALSE, TRUE);
    BYTE* bytes = nullptr;
    UINT size = 0;
    if (!store.Open(ProfileKey(profile, id)) || !store.Read(profileValue, &bytes, &size)) return FALSE;
    const std::unique_ptr<BYTE[]> data(bytes);
    try {
        CMemFile file(data.get(), size);
        CArchive archive(&file, CArchive::load);
        static_cast<CObject*>(&ClientArea::Of(pThis))->Serialize(archive);
        return TRUE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}

// Symbol: ?Serialize@CMDIClientAreaWnd@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMDIClientAreaWnd__UEAAXAEAVCArchive___Z(void* pThis, void* archive) {
    if (pThis && archive) ClientArea::Of(pThis).SerializeState(*static_cast<CArchive*>(archive));
}

// Symbol: ?SerializeOpenChildren@CMDIClientAreaWnd@@AEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeOpenChildren_CMDIClientAreaWnd__AEAAXAEAVCArchive___Z(void* pThis, void* archive) {
    if (pThis && archive) ClientArea::Of(pThis).SerializeDocuments(*static_cast<CArchive*>(archive));
}

// Symbol: ?SerializeTabGroup@CMDIClientAreaWnd@@AEAAXAEAVCArchive@@PEAVCMFCTabCtrl@@H@Z
extern "C" void MS_ABI impl__SerializeTabGroup_CMDIClientAreaWnd__AEAAXAEAVCArchive__PEAVCMFCTabCtrl__H_Z(
    void* pThis, void* archive, void* tabGroup, int related) {
    if (pThis && archive)
        ClientArea::Of(pThis).SerializeGroup(*static_cast<CArchive*>(archive), static_cast<CMFCTabCtrl*>(tabGroup), related != FALSE);
}

// Symbol: ?SetActiveTab@CMDIClientAreaWnd@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__SetActiveTab_CMDIClientAreaWnd__QEAAXPEAUHWND_____Z(void* pThis, HWND hWnd) {
    if (pThis) ClientArea::Of(pThis).SelectDocument(hWnd);
}

// Symbol: ?TabWndFromPoint@CMDIClientAreaWnd@@AEAAPEAVCMFCTabCtrl@@VCPoint@@@Z
extern "C" void* MS_ABI impl__TabWndFromPoint_CMDIClientAreaWnd__AEAAPEAVCMFCTabCtrl__VCPoint___Z(void* pThis, POINT pt) {
    return pThis ? ClientArea::Of(pThis).GroupAt(CPoint(pt.x, pt.y)) : nullptr;
}

// Symbol: ?UpdateMDITabbedGroups@CMDIClientAreaWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__UpdateMDITabbedGroups_CMDIClientAreaWnd__QEAAXH_Z(void* pThis, int visible) {
    if (pThis && ClientArea::Of(pThis).m_bIsMDITabbedGroup) {
        ClientArea::Of(pThis).UpdateTabs(visible != FALSE);
        ClientArea::Of(pThis).LayOutFrame();
    }
}
