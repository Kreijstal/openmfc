// CMFCToolBar command images and menu visibility preferences.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/SettingsStore.h"
#include "detail/ClassTables.h"

namespace {
// The SDK's inline IsMenuItemWithoutImage and GetMenuUserImage methods
// access the last two collections directly.
struct CommandManager {
    virtual ~CommandManager() = default;
    openmfc::detail::ButtonIndexMap standard, user, defaults;
    CList<UINT, UINT> hidden;
    openmfc::detail::ButtonIndexMap menuImages;

    void Clear() {
        standard.Clear();
        user.Clear();
        hidden.RemoveAll();
        menuImages.Clear();
    }
};

static_assert(sizeof(CommandManager) == 0x120);
static_assert(offsetof(CommandManager, standard) == 0x08);
static_assert(offsetof(CommandManager, user) == 0x40);
static_assert(offsetof(CommandManager, defaults) == 0x78);
static_assert(offsetof(CommandManager, hidden) == 0xb0);
static_assert(offsetof(CommandManager, menuImages) == 0xe8);

CString CommandKey(const wchar_t* profile) {
    auto key = SettingsPath(L"ToolBars", profile);
    key += L"CommandManager";
    return key;
}
}

// Symbol: ?GetCmdMgr@@YAPEAVCCommandManager@@XZ
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ() {
    static CommandManager manager;
    return &manager;
}

BOOL OpenMfcMenuItemWithoutImage(UINT command) {
    auto* manager = static_cast<CommandManager*>(impl__GetCmdMgr__YAPEAVCCommandManager__XZ());
    return manager->hidden.Find(command).pNode != nullptr;
}

// Symbol: ??0CCommandManager@@IEAA@XZ
extern "C" void* MS_ABI impl___0CCommandManager__IEAA_XZ(void* storage) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CCommandManager);
    return storage ? new (storage) CommandManager : nullptr;
}
// Symbol: ??1CCommandManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CCommandManager__UEAA_XZ(CommandManager* self) {
    if (self) self->CommandManager::~CommandManager();
}
// Symbol: ?CleanUp@CCommandManager@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CCommandManager__QEAAXXZ(CommandManager* self) {
    if (self) self->Clear();
}
// Symbol: ?ClearAllCmdImages@CCommandManager@@QEAAXXZ
extern "C" void MS_ABI impl__ClearAllCmdImages_CCommandManager__QEAAXXZ(CommandManager* self) {
    if (self) self->Clear();
}
// Symbol: ?ClearCmdImage@CCommandManager@@QEAAXI@Z
extern "C" void MS_ABI impl__ClearCmdImage_CCommandManager__QEAAXI_Z(CommandManager* self, UINT id) {
    if (self) self->user.Remove(id);
}
// Symbol: ?ClearUserCmdImages@CCommandManager@@QEAAXXZ
extern "C" void MS_ABI impl__ClearUserCmdImages_CCommandManager__QEAAXXZ(CommandManager* self) {
    if (self) self->user.Clear();
}
// Symbol: ?EnableMenuItemImage@CCommandManager@@QEAAXIHH@Z
extern "C" void MS_ABI impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(
    CommandManager* self, UINT id, BOOL enable, int image) {
    if (!self) return;
    auto pos = self->hidden.Find(id);
    if (enable) {
        if (pos.pNode) self->hidden.RemoveAt(pos);
        if (image >= 0) self->menuImages.Add(id, image);
        else self->menuImages.Remove(id);
    } else {
        self->menuImages.Remove(id);
        if (!pos.pNode) self->hidden.AddTail(id);
    }
}
// Symbol: ?GetCmdImage@CCommandManager@@QEBAHIH@Z
extern "C" int MS_ABI impl__GetCmdImage_CCommandManager__QEBAHIH_Z(
    const CommandManager* self, UINT id, BOOL user) {
    return self ? (user ? self->user : self->standard).Lookup(id) : -1;
}
// Symbol: ?LoadState@CCommandManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CCommandManager__QEAAHPEB_W_Z(CommandManager* self, LPCWSTR profile) {
    CSettingsStore store(FALSE, TRUE);
    if (!self || !store.Open(CommandKey(profile))) return FALSE;
    self->hidden.RemoveAll();
    return store.Read(L"CommandsWithoutImages", self->hidden) && store.Read(L"MenuUserImages", self->menuImages);
}
// Symbol: ?SaveState@CCommandManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CCommandManager__QEAAHPEB_W_Z(CommandManager* self, LPCWSTR profile) {
    CSettingsStore store;
    return self && store.CreateKey(CommandKey(profile)) && store.Write(L"CommandsWithoutImages", self->hidden) &&
           store.Write(L"MenuUserImages", self->menuImages);
}
// Symbol: ?SetCmdImage@CCommandManager@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(
    CommandManager* self, UINT id, int image, BOOL user) {
    if (!self || !id || id == UINT(-1)) return;
    auto& other = user ? self->standard : self->user;
    if (other.Lookup(id) < 0) (user ? self->user : self->standard).Add(id, image);
}
