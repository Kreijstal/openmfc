#include "detail/FrameVirtualCall.h"
#include "detail/FrameNativeCollections.h"
#include "detail/FrameFamilyVtables.h"
// CContextMenuManager — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

extern "C" unsigned char impl__afxMenuHash__3VCMenuHash__A[128];
extern "C" int MS_ABI impl__RemoveMenu_CMenuHash__QEAAHPEAUHMENU_____Z(CMenuHash*, HMENU);
extern "C" void MS_ABI impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(CMFCToolBar*, const CObList*);
namespace {
void DeleteOriginals(CObList& list) { while (!list.IsEmpty()) delete list.RemoveHead(); }
void CloneOriginals(const CObList& from, CObList& to) {
    auto position = from.GetHeadPosition();
    while (position != CObList::POSITION(nullptr)) {
        CObject* source = from.GetNext(position);
        auto* runtime = openmfc::detail::FrameSlotCall<0, CRuntimeClass*>(source);
        if (!runtime) AfxThrowInvalidArgException();
        CObject* clone = runtime->CreateObject();
        openmfc::detail::FrameSlotCall<0x38>(clone, source);
        to.AddTail(clone);
    }
}
void ClearContextOriginals(CContextMenuManager& manager) {
    openmfc::detail::FrameMap<UINT, CObList*> originals(manager.m_MenuOriginalItems);
    originals.Each([](UINT, CObList* list) { if (list) { DeleteOriginals(*list); delete list; } });
    originals.Clear();
}
}
extern "C" void OpenMfcRibbonResetContextMenuCloseGuard() {
    if(auto* manager=openmfc::detail::g_pContextMenuManager) manager->m_bDontCloseActiveMenu=FALSE;
}
// Symbol: ??0CContextMenuManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CContextMenuManager__QEAA_XZ(void* pThis) {
    auto* manager=new(pThis) CContextMenuManager;
    // Retail 0x2f640 initializes the public inline guard at +0xb8.
    *reinterpret_cast<BOOL*>(static_cast<char*>(pThis)+0xb8)=FALSE;
    return manager;
}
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
    // Retail 0x30b90 replaces the button snapshot, retaining both HMENU maps.
    openmfc::detail::FrameMap<UINT, CObList*> originals(pThis->m_MenuOriginalItems);
    CObList* list = nullptr;
    if (auto* entry = originals.Find(uiMenuResId)) { list = *entry; DeleteOriginals(*list); }
    if (menuBar.m_OrigButtons.IsEmpty()) {
        if (list) { originals.Remove(uiMenuResId); delete list; }
        return;
    }
    if (!list) originals[uiMenuResId] = list = new CObList;
    CloneOriginals(menuBar.m_OrigButtons, *list);
}
// Symbol: ?CopyOriginalMenuItemsToMenu@CContextMenuManager@@IEAAXIAEAVCMFCPopupMenuBar@@@Z
extern "C" void MS_ABI impl__CopyOriginalMenuItemsToMenu_CContextMenuManager__IEAAXIAEAVCMFCPopupMenuBar___Z(
    CContextMenuManager* pThis,
    unsigned int uiMenuResId,
    CMFCPopupMenuBar& menuBar)
{
    // Retail 0x30a70 transfers cloned buttons through SetOrigButtons.
    auto* entry = openmfc::detail::FrameMap<UINT, CObList*>(pThis->m_MenuOriginalItems).Find(uiMenuResId);
    if (!entry || (*entry)->IsEmpty()) return;
    CObList clones;
    CloneOriginals(**entry, clones);
    impl__SetOrigButtons_CMFCToolBar__QEAAXAEBVCObList___Z(&menuBar, &clones);
}
// Symbol: ?LoadState@CContextMenuManager@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CContextMenuManager__UEAAHPEB_W_Z(CContextMenuManager* pThis, const wchar_t* profile) { return pThis ? pThis->CContextMenuManager::LoadState(profile) : FALSE; }
// Symbol: ?SaveState@CContextMenuManager@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CContextMenuManager__UEAAHPEB_W_Z(CContextMenuManager* pThis, const wchar_t* profile) { return pThis ? pThis->CContextMenuManager::SaveState(profile) : FALSE; }
namespace {
void ClearContextMenus(CContextMenuManager& manager) {
    openmfc::detail::FrameMap<UINT, HMENU> menus(manager.m_Menus);
    menus.Each([](UINT, HMENU menu) { if (menu) ::DestroyMenu(menu); });
    menus.Clear();
    openmfc::detail::FrameMap<CString, HMENU>(manager.m_MenuNames).Clear();
    openmfc::detail::FrameMap<UINT, CObList*> originals(manager.m_MenuOriginalItems);
    originals.Each([](UINT, CObList* list) {
        if (!list) return;
        while (!list->IsEmpty()) delete list->RemoveHead();
        delete list;
    });
    originals.Clear();
}
}
CContextMenuManager::CContextMenuManager() {
    // Retail 0x2f640 constructs three maps, then enforces the singleton.
    openmfc::detail::InitFrameMap<UINT, HMENU>(m_Menus);
    openmfc::detail::InitFrameMap<CString, HMENU>(m_MenuNames);
    openmfc::detail::InitFrameMap<UINT, CObList*>(m_MenuOriginalItems);
    m_nLastCommandID = 0;
    m_bTrackMode = m_bDontCloseActiveMenu = FALSE;
    if (openmfc::detail::g_pContextMenuManager) AfxThrowInvalidArgException();
    openmfc::detail::g_pContextMenuManager = this;
    openmfc::detail::InstallRetailVft(this, g_retailVft_CContextMenuManager);
}
CContextMenuManager::~CContextMenuManager() {
    openmfc::detail::InstallRetailVft(this, g_retailVft_CContextMenuManager);
    ClearContextMenus(*this);
    openmfc::detail::g_pContextMenuManager = nullptr;
}
BOOL CContextMenuManager::AddMenu(UINT nameId, UINT menuId) {
    CString name;
    if (!name.LoadString(nameId)) return FALSE;
    return AddMenu(name, menuId);
}
BOOL CContextMenuManager::AddMenu(const wchar_t* name, UINT id) {
    HMENU owned = nullptr;
    HMENU menu = LoadMenuResource(id, &owned);
    if (!menu) return FALSE;
    // Keep ownership in m_Menus: retail stores the complete loaded menu.
    HMENU stored = owned ? owned : menu;
    auto menus = openmfc::detail::FrameMap<UINT, HMENU>(m_Menus);
    if (menus.Find(id)) { ::DestroyMenu(stored); return FALSE; }
    menus[id] = stored;
    auto names = openmfc::detail::FrameMap<CString, HMENU>(m_MenuNames);
    if (name) names[CString(name)] = stored;
    return TRUE;
}
HMENU CContextMenuManager::GetMenuById(UINT id) const {
    auto* menu = openmfc::detail::FrameMap<UINT, HMENU>(const_cast<unsigned char*>(m_Menus)).Find(id);
    return menu ? *menu : nullptr;
}
HMENU CContextMenuManager::GetMenuByName(const wchar_t* name, UINT* id) const {
    auto* menu = openmfc::detail::FrameMap<CString, HMENU>(const_cast<unsigned char*>(m_MenuNames)).Find(CString(name ? name : L""));
    if (!menu) return nullptr;
    if (id) openmfc::detail::FrameMap<UINT, HMENU>(const_cast<unsigned char*>(m_Menus)).Each([&](UINT key, HMENU value) { if (value == *menu) *id = key; });
    return *menu;
}
void CContextMenuManager::GetMenuNames(CStringList& names) const {
    names.RemoveAll();
    openmfc::detail::FrameMap<CString, HMENU>(const_cast<unsigned char*>(m_MenuNames)).Each([&](const CString& name, HMENU) { names.AddTail(name); });
}
BOOL CContextMenuManager::ShowPopupMenu(UINT uiMenuResId, int x, int y, CWnd* pWndOwner, BOOL bOwnMessage, BOOL bRightAlign) {
    // Retail 0x2fd45: the registered resource owns a root menu.
    HMENU root = GetMenuById(uiMenuResId);
    HMENU popup = root ? ::GetSubMenu(root, 0) : nullptr;
    if (!popup) return FALSE;
    return openmfc::detail::FrameSlotCall<0x28, CMFCPopupMenu*>(this, popup, x, y, pWndOwner, bOwnMessage, TRUE, bRightAlign) != nullptr;
}
CMFCPopupMenu* CContextMenuManager::ShowPopupMenu(HMENU hmenuPopup, int x, int y, CWnd* pWndOwner, BOOL, BOOL bAutoDestroy, BOOL) {
    (void)bAutoDestroy;
    if (!hmenuPopup) return nullptr;
    CMFCPopupMenu* pPopup = new CMFCPopupMenu();
    if (!pPopup->Create(pWndOwner, x, y, hmenuPopup, FALSE, FALSE)) {
        delete pPopup;
        return nullptr;
    }
    CMFCPopupMenu::ActivatePopupMenu(nullptr, pPopup);
    return pPopup;
}
UINT CContextMenuManager::TrackPopupMenu(HMENU hmenuPopup, int x, int y, CWnd* pWndOwner, BOOL) {
    if (!hmenuPopup) return 0;
    return static_cast<UINT>(::TrackPopupMenu(hmenuPopup, TPM_RETURNCMD, x, y, 0, pWndOwner ? pWndOwner->GetSafeHwnd() : nullptr, nullptr));
}
BOOL CContextMenuManager::LoadState(const wchar_t*) { return TRUE; }
BOOL CContextMenuManager::SaveState(const wchar_t*) { return TRUE; }
BOOL CContextMenuManager::ResetState() {
    // Retail 0x308c0 invalidates cached bars and original items only.
    openmfc::detail::FrameMap<UINT, HMENU>(m_Menus).Each([](UINT, HMENU menu) {
        HMENU popup = ::GetSubMenu(menu, 0);
        if (!popup) AfxThrowInvalidArgException();
        impl__RemoveMenu_CMenuHash__QEAAHPEAUHMENU_____Z(reinterpret_cast<CMenuHash*>(impl__afxMenuHash__3VCMenuHash__A), popup);
    });
    ClearContextOriginals(*this);
    return TRUE;
}
