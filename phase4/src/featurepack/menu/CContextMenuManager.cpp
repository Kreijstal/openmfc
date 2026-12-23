// CContextMenuManager — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// Symbol: ??0CContextMenuManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CContextMenuManager__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CContextMenuManager);
    return new (pThis) CContextMenuManager(); }
// Symbol: ??1CContextMenuManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CContextMenuManager__UEAA_XZ(CContextMenuManager* pThis) { if (pThis) pThis->CContextMenuManager::~CContextMenuManager(); }
// Symbol: ?AddMenu@CContextMenuManager@@QEAAHII@Z
extern "C" int MS_ABI impl__AddMenu_CContextMenuManager__QEAAHII_Z(CContextMenuManager* pThis, unsigned int nameId, unsigned int menuId) { return pThis ? pThis->AddMenu(nameId, menuId) : FALSE; }
// Symbol: ?AddMenu@CContextMenuManager@@QEAAHPEB_WI@Z
extern "C" int MS_ABI impl__AddMenu_CContextMenuManager__QEAAHPEB_WI_Z(CContextMenuManager* pThis, const wchar_t* name, unsigned int menuId) { return pThis ? pThis->AddMenu(name, menuId) : FALSE; }
// Symbol: ?GetMenuById@CContextMenuManager@@QEBAPEAUHMENU__@@I@Z
extern "C" HMENU MS_ABI impl__GetMenuById_CContextMenuManager__QEBAPEAUHMENU____I_Z(const CContextMenuManager* pThis, unsigned int id) { return pThis ? pThis->GetMenuById(id) : nullptr; }
// Symbol: ?GetMenuByName@CContextMenuManager@@QEBAPEAUHMENU__@@PEB_WPEAI@Z
extern "C" HMENU MS_ABI impl__GetMenuByName_CContextMenuManager__QEBAPEAUHMENU____PEB_WPEAI_Z(const CContextMenuManager* pThis, const wchar_t* name, unsigned int* id) { return pThis ? pThis->GetMenuByName(name, id) : nullptr; }
// Symbol: ?GetMenuNames@CContextMenuManager@@QEBAXAEAVCStringList@@@Z
extern "C" void MS_ABI impl__GetMenuNames_CContextMenuManager__QEBAXAEAVCStringList___Z(const CContextMenuManager* pThis, CStringList* list) { if (pThis && list) pThis->GetMenuNames(*list); }
// Symbol: ?ShowPopupMenu@CContextMenuManager@@UEAAHIHHPEAVCWnd@@HH@Z
extern "C" int MS_ABI impl__ShowPopupMenu_CContextMenuManager__UEAAHIHHPEAVCWnd__HH_Z(CContextMenuManager* pThis, unsigned int id, int x, int y, CWnd* owner, int own, int right) { return pThis ? pThis->CContextMenuManager::ShowPopupMenu(id, x, y, owner, own, right) : FALSE; }
// Symbol: ?ShowPopupMenu@CContextMenuManager@@UEAAPEAVCMFCPopupMenu@@PEAUHMENU__@@HHPEAVCWnd@@HHH@Z
extern "C" CMFCPopupMenu* MS_ABI impl__ShowPopupMenu_CContextMenuManager__UEAAPEAVCMFCPopupMenu__PEAUHMENU____HHPEAVCWnd__HHH_Z(CContextMenuManager* pThis, HMENU menu, int x, int y, CWnd* owner, int own, int destroy, int right) { return pThis ? pThis->CContextMenuManager::ShowPopupMenu(menu, x, y, owner, own, destroy, right) : nullptr; }
// Symbol: ?TrackPopupMenu@CContextMenuManager@@UEAAIPEAUHMENU__@@HHPEAVCWnd@@H@Z
extern "C" unsigned int MS_ABI impl__TrackPopupMenu_CContextMenuManager__UEAAIPEAUHMENU____HHPEAVCWnd__H_Z(CContextMenuManager* pThis, HMENU menu, int x, int y, CWnd* owner, int right) { return pThis ? pThis->CContextMenuManager::TrackPopupMenu(menu, x, y, owner, right) : 0; }
// Symbol: ?ResetState@CContextMenuManager@@UEAAHXZ
extern "C" int MS_ABI impl__ResetState_CContextMenuManager__UEAAHXZ(CContextMenuManager* pThis) { return pThis ? pThis->CContextMenuManager::ResetState() : FALSE; }
// Symbol: ?CopyOriginalMenuItemsFromMenu@CContextMenuManager@@IEAAXIAEAVCMFCPopupMenuBar@@@Z
extern "C" void MS_ABI impl__CopyOriginalMenuItemsFromMenu_CContextMenuManager__IEAAXIAEAVCMFCPopupMenuBar___Z(
    CContextMenuManager* pThis,
    unsigned int uiMenuResId,
    CMFCPopupMenuBar& menuBar)
{
    if (pThis) pThis->CopyOriginalMenuItemsFromMenu(uiMenuResId, menuBar);
}
// Symbol: ?CopyOriginalMenuItemsToMenu@CContextMenuManager@@IEAAXIAEAVCMFCPopupMenuBar@@@Z
extern "C" void MS_ABI impl__CopyOriginalMenuItemsToMenu_CContextMenuManager__IEAAXIAEAVCMFCPopupMenuBar___Z(
    CContextMenuManager* pThis,
    unsigned int uiMenuResId,
    CMFCPopupMenuBar& menuBar)
{
    if (pThis) pThis->CopyOriginalMenuItemsToMenu(uiMenuResId, menuBar);
}
// Symbol: ?LoadState@CContextMenuManager@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CContextMenuManager__UEAAHPEB_W_Z(CContextMenuManager* pThis, const wchar_t* profile) { return pThis ? pThis->CContextMenuManager::LoadState(profile) : FALSE; }
// Symbol: ?SaveState@CContextMenuManager@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CContextMenuManager__UEAAHPEB_W_Z(CContextMenuManager* pThis, const wchar_t* profile) { return pThis ? pThis->CContextMenuManager::SaveState(profile) : FALSE; }

extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t*, const wchar_t*);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar*, const wchar_t*, int, UINT);
extern "C" void MS_ABI impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(
    CMFCToolBar*, const CObList*);
extern CRuntimeClass classCMFCPropertyPage;

openmfc::detail::TearOffMenuHandle openmfc::detail::mfccore::LoadContextMenu(UINT resource) {
    auto name = MAKEINTRESOURCEW(resource);
    auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, MAKEINTRESOURCEW(4));
    return openmfc::detail::TearOffMenuHandle(::LoadMenuW(module, name));
}

namespace {
void DeleteOriginals(CObList* items) {
    if (!items) return;
    while (!items->IsEmpty()) delete items->RemoveHead();
    delete items;
}

using Originals = std::unique_ptr<CObList, decltype(&DeleteOriginals)>;

// The menu hash holds a serialized toolbar. The manager separately retains
// copies of the original resource buttons for resource change detection.
Originals CopyOriginals(const CObList& source) {
    Originals items(new CObList, DeleteOriginals);
    for (auto pos = source.GetHeadPosition(); pos.pNode; ) {
        auto* button = static_cast<CMFCToolBarButton*>(source.GetNext(pos));
        if (!button || !button->IsKindOf(RUNTIME_CLASS(CMFCToolBarButton))) AfxThrowInvalidArgException();
        std::unique_ptr<CMFCToolBarButton> copy(CloneToolBarButton(*button));
        if (!copy) AfxThrowMemoryException();
        items->AddTail(copy.get());
        copy.release();
    }
    return items;
}
}

CContextMenuManager::CContextMenuManager() {
    if (CWinAppEx::m_pContextMenuManager) AfxThrowInvalidArgException();
    CWinAppEx::m_pContextMenuManager = this;
}

CContextMenuManager::~CContextMenuManager() {
    CContextMenuManager::ResetState();
    m_Menus.ForEach([](UINT, HMENU menu) { ::DestroyMenu(menu); });
    if (CWinAppEx::m_pContextMenuManager == this) CWinAppEx::m_pContextMenuManager = nullptr;
}

BOOL CContextMenuManager::AddMenu(UINT nameID, UINT menuID) {
    auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(nameID));
    CString name;
    if (!module || !name.LoadStringW(module, nameID)) AfxThrowInvalidArgException();
    return AddMenu(name, menuID);
}

BOOL CContextMenuManager::AddMenu(const wchar_t* name, UINT resource) {
    if (!name) AfxThrowInvalidArgException();
    auto menu = LoadContextMenu(resource);
    if (!menu || m_Menus.Lookup(resource)) return FALSE;
    openmfc::detail::SetupActiveTearOffMenus(menu.get());
    m_Menus.SetAt(resource, menu.get());
    try {
        m_MenuNames.SetAt(CString(name), menu.get());
    } catch (...) {
        m_Menus.Remove(resource);
        throw;
    }
    menu.release();
    return TRUE;
}

HMENU CContextMenuManager::GetMenuById(UINT resource) const {
    return m_Menus.Lookup(resource);
}

HMENU CContextMenuManager::GetMenuByName(const wchar_t* name, UINT* resource) const {
    if (!name) AfxThrowInvalidArgException();
    HMENU menu = m_MenuNames.Lookup(CString(name));
    if (menu && resource) {
        *resource = 0;
        m_Menus.ForEach([&](UINT id, HMENU root) {
            if (root == menu) *resource = id;
        });
    }
    return menu;
}

void CContextMenuManager::GetMenuNames(CStringList& names) const {
    names.RemoveAll();
    m_MenuNames.ForEach([&](const CString& name, HMENU) { names.AddTail(name); });
}

BOOL CContextMenuManager::ShowPopupMenu(UINT resource, int x, int y, CWnd* owner, BOOL own, BOOL right) {
    HMENU menu = GetMenuById(resource);
    if (!menu) return FALSE;
    menu = ::GetSubMenu(menu, 0);
    if (!menu) return FALSE;
    if (x == -1 && y == -1 && owner) {
        POINT origin{};
        ::ClientToScreen(owner->GetSafeHwnd(), &origin);
        x = origin.x + 5;
        y = origin.y + 5;
    }
    return ShowPopupMenu(menu, x, y, owner, own, TRUE, right) != nullptr;
}

CMFCPopupMenu* CContextMenuManager::ShowPopupMenu(HMENU menu, int x, int y, CWnd* owner,
                                                BOOL own, BOOL autoDestroy, BOOL right) {
    if (!own && owner && (owner->IsKindOf(RUNTIME_CLASS(CDialogEx)) ||
                          owner->IsKindOf(&classCMFCPropertyPage))) return nullptr;
    if (!menu) AfxThrowInvalidArgException();
    if (m_bTrackMode) own = TRUE;
    if (!own) {
        while (owner && (::GetWindowLongPtrW(owner->GetSafeHwnd(), GWL_STYLE) & WS_CHILD))
            owner = CWnd::FromHandle(::GetParent(owner->GetSafeHwnd()));
    }
    auto popup = std::make_unique<CMFCPopupMenu>();
    popup->m_bAutoDestroy = FALSE; // The manager retains its root menu and its submenus.
    popup->m_bTrackMode = m_bTrackMode;
    popup->m_bRightAlign = right;
    auto& state = g_popupMenuStates[popup.get()];
    state.preserveActive = m_bDontCloseActiveMenu != FALSE;
    state.contextMenu = true;
    if (m_bTrackMode) state.trackedCommand = &m_nLastCommandID;
    if (!popup->Create(owner, x, y, menu, FALSE, own)) return nullptr;
    state.deleteOnClose = autoDestroy != FALSE;
    return popup.release();
}

UINT CContextMenuManager::TrackPopupMenu(HMENU menu, int x, int y, CWnd* owner, BOOL right) {
    m_nLastCommandID = 0;
    auto* thread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    if (!thread) return 0;
    m_bTrackMode = TRUE;
    CMFCPopupMenu* popup;
    try {
        popup = ShowPopupMenu(menu, x, y, owner, FALSE, TRUE, right);
    } catch (...) {
        m_bTrackMode = FALSE;
        throw;
    }
    m_bTrackMode = FALSE;
    if (!popup) return 0;
    HWND window = popup->GetSafeHwnd();
    if (!window) {
        delete popup;
        return 0;
    }
    MSG msg{};
    LONG idle = 0;
    bool more = true;
    while (::IsWindow(window)) {
        while (more && !::PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE)) more = thread->OnIdle(idle++) != FALSE;
        const int result = ::GetMessageW(&msg, nullptr, 0, 0);
        if (result <= 0) {
            if (::IsWindow(window)) ::SendMessageW(window, WM_CLOSE, 0, 0);
            if (!result) ::PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        if (thread->IsIdleMessage(&msg)) {
            more = true;
            idle = 0;
        }
        if (thread->PreTranslateMessage(&msg)) continue;
        // The focus is not in the menu. A window that is neither a frame nor an extended dialog does not send it the keys.
        const auto* active = CMFCPopupMenu::GetSafeActivePopupMenu();
        const HWND menu = active ? active->GetSafeHwnd() : nullptr;
        if (msg.message == WM_KEYDOWN && menu && msg.hwnd != menu && !::IsChild(menu, msg.hwnd)) {
            ::SendMessageW(menu, WM_KEYDOWN, msg.wParam, msg.lParam);
        } else {
            ::TranslateMessage(&msg);
            ::DispatchMessageW(&msg);
        }
    }
    return m_nLastCommandID;
}

void CContextMenuManager::CopyOriginalMenuItemsFromMenu(UINT resource, CMFCPopupMenuBar& menuBar) {
    if (menuBar.m_OrigButtons.IsEmpty()) {
        DeleteOriginals(m_MenuOriginalItems.Remove(resource));
        return;
    }
    auto items = CopyOriginals(menuBar.m_OrigButtons);
    auto* old = m_MenuOriginalItems.Lookup(resource);
    m_MenuOriginalItems.SetAt(resource, items.get());
    items.release();
    DeleteOriginals(old);
}

void CContextMenuManager::CopyOriginalMenuItemsToMenu(UINT resource, CMFCPopupMenuBar& menuBar) {
    auto* source = m_MenuOriginalItems.Lookup(resource);
    if (!source || source->IsEmpty()) return;
    auto copies = CopyOriginals(*source);
    impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(&menuBar, copies.get());
    copies->RemoveAll();
}

BOOL CContextMenuManager::LoadState(const wchar_t* profile) {
    const CString path = SettingsPath(L"ContextMenuManager", profile);
    m_Menus.ForEach([&](UINT resource, HMENU root) {
        HMENU menu = ::GetSubMenu(root, 0);
        if (!menu) AfxThrowInvalidArgException();
        CMFCPopupMenuBar bar;
        bar.BuildOrigItems(resource);
        if (openmfc::detail::Virtual<141>(impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z)(&bar, path, 0, resource) && !bar.m_bResourceWasChanged)
            impl__afxMenuHash__3VCMenuHash__A.SaveMenuBar(menu, &bar);
        CopyOriginalMenuItemsFromMenu(resource, bar);
    });
    return TRUE;
}

BOOL CContextMenuManager::SaveState(const wchar_t* profile) {
    const CString path = SettingsPath(L"ContextMenuManager", profile);
    BOOL result = TRUE;
    m_Menus.ForEach([&](UINT resource, HMENU root) {
        if (!result) return;
        HMENU menu = ::GetSubMenu(root, 0);
        if (!menu) AfxThrowInvalidArgException();
        CMFCPopupMenuBar bar;
        if (impl__afxMenuHash__3VCMenuHash__A.LoadMenuBar(menu, &bar)) {
            CopyOriginalMenuItemsToMenu(resource, bar);
            result = openmfc::detail::Virtual<142>(impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z)(&bar, path, 0, resource);
        }
    });
    return result;
}

BOOL CContextMenuManager::ResetState() {
    m_Menus.ForEach([](UINT, HMENU root) {
        if (auto menu = ::GetSubMenu(root, 0)) impl__afxMenuHash__3VCMenuHash__A.RemoveMenu(menu);
    });
    m_MenuOriginalItems.ForEach([](UINT, CObList* items) { DeleteOriginals(items); });
    m_MenuOriginalItems.Clear();
    return TRUE;
}
