// Command frequency tracking used by recently-used menu filtering.
#include "detail/CMFCCmdUsageCountSupport.h"
#include <new>
#include "detail/ClassTables.h"

using openmfc::detail::CommandUsageCount;
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;

// Symbol: ??0CMFCCmdUsageCount@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCCmdUsageCount__QEAA_XZ(void* storage) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCCmdUsageCount);
    return storage ? new (storage) CommandUsageCount : nullptr;
}
// Symbol: ??1CMFCCmdUsageCount@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCCmdUsageCount__UEAA_XZ(CommandUsageCount* self) {
    if (self) self->CommandUsageCount::~CommandUsageCount();
}
bool CommandUsageCount::Trackable(UINT id) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) return false;
    // The final comparison in mfc140u 0x232e0 is signed, allowing user
    // commands with the high bit set while excluding the system ranges.
    if (id - 0xe120u > 0xedfu && id - 1u > 0xe10eu && id - 0xf1f0u > 0xffff0e0eu) return false;
    if (static_cast<int>(id) >= 0xff00 || id - 0xe210u <= 0xfu) return false;
    auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    return !tools || id != tools->GetToolsEntryCmd();
}
// Symbol: ?AddCmd@CMFCCmdUsageCount@@QEAAXI@Z
extern "C" void MS_ABI impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(CommandUsageCount* self, UINT id) {
    if (!self || !CommandUsageCount::Trackable(id)) return;
    self->counts.Add(id, static_cast<UINT>(self->counts.Lookup(id, 0)) + 1u);
    ++self->total;
}
// Symbol: ?GetCount@CMFCCmdUsageCount@@QEBAII@Z
extern "C" UINT MS_ABI impl__GetCount_CMFCCmdUsageCount__QEBAII_Z(const CommandUsageCount* self, UINT id) {
    return self ? self->counts.Lookup(id, 0) : 0;
}
// Symbol: ?HasEnoughInformation@CMFCCmdUsageCount@@QEBAHXZ
extern "C" BOOL MS_ABI impl__HasEnoughInformation_CMFCCmdUsageCount__QEBAHXZ(const CommandUsageCount* self) {
    return self && self->total >= impl__m_nStartCount_CMFCCmdUsageCount__1IA;
}
// Symbol: ?IsFrequentlyUsedCmd@CMFCCmdUsageCount@@QEBAHI@Z
extern "C" BOOL MS_ABI impl__IsFrequentlyUsedCmd_CMFCCmdUsageCount__QEBAHI_Z(
    const CommandUsageCount* self, UINT id) {
    if (!self || !self->total) return FALSE;
    const auto count = static_cast<UINT>(self->counts.Lookup(id, 0));
    const auto minimum = impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA;
    return minimum ? count * 100u / self->total > minimum : count != 0;
}
// Symbol: ?Reset@CMFCCmdUsageCount@@QEAAXXZ
extern "C" void MS_ABI impl__Reset_CMFCCmdUsageCount__QEAAXXZ(CommandUsageCount* self) {
    if (self) self->Reset();
}
// Symbol: ?Serialize@CMFCCmdUsageCount@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCCmdUsageCount__UEAAXAEAVCArchive___Z(
    CommandUsageCount* self, CArchive* archive) {
    if (self && archive) self->CommandUsageCount::Serialize(*archive);
}
// Symbol: ?SetOptions@CMFCCmdUsageCount@@SAHII@Z
extern "C" BOOL MS_ABI impl__SetOptions_CMFCCmdUsageCount__SAHII_Z(UINT start, UINT minimum) {
    if (minimum >= 100) return FALSE;
    impl__m_nStartCount_CMFCCmdUsageCount__1IA = start;
    impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA = minimum;
    return TRUE;
}
