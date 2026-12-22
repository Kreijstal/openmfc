// CVSToolsListBox — synchronize inline list items with their owning manager.
#define OPENMFC_APPCORE_IMPL

#include "detail/ToolsPropertyPage.h"

using namespace openmfc::detail::customize;

CUserTool* ToolsList::ToolAt(int index) const {
    return index >= 0 ? reinterpret_cast<CUserTool*>(GetItemData(index)) : nullptr;
}

void ToolsList::OnAfterAddItem(int index) {
    auto* tool = page ? page->CreateNewTool() : nullptr;
    if (!tool) {
        RemoveItem(index);
        return;
    }
    tool->m_strLabel = GetItemText(index);
    SetItemData(index, reinterpret_cast<DWORD_PTR>(tool));
    OnSelectionChanged();
}

void ToolsList::OnAfterMoveItemDown(int index) {
    if (auto* tools = UserTools()) tools->MoveToolDown(ToolAt(index));
}

void ToolsList::OnAfterMoveItemUp(int index) {
    if (auto* tools = UserTools()) tools->MoveToolUp(ToolAt(index));
}

void ToolsList::OnAfterRenameItem(int index) {
    if (auto* tool = ToolAt(index)) tool->m_strLabel = GetItemText(index);
}

BOOL ToolsList::OnBeforeRemoveItem(int index) {
    if (auto* tools = UserTools()) tools->RemoveTool(ToolAt(index));
    if (page) page->selection = nullptr;
    return TRUE;
}

void ToolsList::OnSelectionChanged() {
    if (page) page->ChangeTool(ToolAt(GetSelItem()));
}

// Symbol: ?OnAfterAddItem@CVSToolsListBox@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAfterAddItem_CVSToolsListBox__UEAAXH_Z(ToolsList* self, int index) {
    if (self) self->ToolsList::OnAfterAddItem(index);
}
// Symbol: ?OnAfterMoveItemDown@CVSToolsListBox@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAfterMoveItemDown_CVSToolsListBox__UEAAXH_Z(ToolsList* self, int index) {
    if (self) self->ToolsList::OnAfterMoveItemDown(index);
}
// Symbol: ?OnAfterMoveItemUp@CVSToolsListBox@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAfterMoveItemUp_CVSToolsListBox__UEAAXH_Z(ToolsList* self, int index) {
    if (self) self->ToolsList::OnAfterMoveItemUp(index);
}
// Symbol: ?OnAfterRenameItem@CVSToolsListBox@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAfterRenameItem_CVSToolsListBox__UEAAXH_Z(ToolsList* self, int index) {
    if (self) self->ToolsList::OnAfterRenameItem(index);
}
// Symbol: ?OnBeforeRemoveItem@CVSToolsListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__OnBeforeRemoveItem_CVSToolsListBox__UEAAHH_Z(ToolsList* self, int index) {
    return !self || self->ToolsList::OnBeforeRemoveItem(index);
}
// Symbol: ?OnSelectionChanged@CVSToolsListBox@@UEAAXXZ
extern "C" void MS_ABI impl__OnSelectionChanged_CVSToolsListBox__UEAAXXZ(ToolsList* self) {
    if (self) self->ToolsList::OnSelectionChanged();
}
