// Both arrays are read by inline SDK accessors and by the toolbar at +0x670.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"

struct CMFCRibbonQuickAccessToolBarDefaultState {
    CArray<UINT, UINT> commands;
    CArray<BOOL, BOOL> visible;
};
static_assert(sizeof(CMFCRibbonQuickAccessToolBarDefaultState) == 0x50);
static_assert(offsetof(CMFCRibbonQuickAccessToolBarDefaultState, visible) == 0x28);

// Symbol: ??0CMFCRibbonQuickAccessToolBarDefaultState@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonQuickAccessToolBarDefaultState__QEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCRibbonQuickAccessToolBarDefaultState : nullptr;
}

// Symbol: ?AddCommand@CMFCRibbonQuickAccessToolBarDefaultState@@QEAAXIH@Z
extern "C" void MS_ABI impl__AddCommand_CMFCRibbonQuickAccessToolBarDefaultState__QEAAXIH_Z(
    CMFCRibbonQuickAccessToolBarDefaultState* state, UINT command, int visible) {
    if (!state) return;
    state->commands.Add(command);
    try {
        state->visible.Add(visible);
    } catch (...) {
        state->commands.RemoveAt(state->commands.GetUpperBound());
        throw;
    }
}

// Symbol: ?RemoveAll@CMFCRibbonQuickAccessToolBarDefaultState@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonQuickAccessToolBarDefaultState__QEAAXXZ(
    CMFCRibbonQuickAccessToolBarDefaultState* state) {
    if (!state) return;
    state->commands.RemoveAll();
    state->visible.RemoveAll();
}

// Symbol: ?CopyFrom@CMFCRibbonQuickAccessToolBarDefaultState@@QEAAXAEBV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonQuickAccessToolBarDefaultState__QEAAXAEBV1__Z(
    CMFCRibbonQuickAccessToolBarDefaultState* state, const CMFCRibbonQuickAccessToolBarDefaultState& source) {
    if (!state || state == &source) return;
    state->commands.Copy(source.commands);
    state->visible.Copy(source.visible);
}
