#pragma once

#include "detail/MfccoreSupport.h"

namespace openmfc::detail::customize {
class ToolsPage;

class ToolsList : public CVSListBox {
public:
    explicit ToolsList(ToolsPage* owner) : page(owner) {}
    void OnSelectionChanged() override;
    BOOL OnBeforeRemoveItem(int index) override;
    void OnAfterAddItem(int index) override;
    void OnAfterRenameItem(int index) override;
    void OnAfterMoveItemDown(int index) override;
    void OnAfterMoveItemUp(int index) override;

    ToolsPage* page;
private:
    CUserTool* ToolAt(int index) const;
};

class ToolsPage : public CPropertyPage {
public:
    ToolsPage();
    void DoDataExchange(CDataExchange* dx) override;
    BOOL OnInitDialog() override;
    BOOL OnKillActive() override;
    void OnOK() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    CUserTool* CreateNewTool();
    void EnableControls();
    void OnBrowseCommand();
    void OnArgumentsOptions();
    void OnInitialDirectoryOptions();
    void OnUpdateTool();
    void ChangeTool(CUserTool* selected);

    CMFCMenuButton initialDirButton;
    CMFCMenuButton argumentsButton;
    CEdit argumentsEdit;
    CEdit initialDirEdit;
    CEdit commandEdit;
    CButton browseButton;
    ToolsList list;
    CString command;
    CString arguments;
    CString initialDir;
    CUserTool* selection = nullptr;
    CPropertySheet* sheet = nullptr;
    CMenu argumentsMenu;
    CMenu initialDirMenu;
};

static_assert(sizeof(ToolsList) == 0x350 && offsetof(ToolsList, page) == 0x348);
static_assert(offsetof(ToolsPage, initialDirButton) == 0x158);
static_assert(offsetof(ToolsPage, argumentsEdit) == 0x17e8);
static_assert(offsetof(ToolsPage, browseButton) == 0x1aa0);
static_assert(offsetof(ToolsPage, list) == 0x1b88);
static_assert(offsetof(ToolsPage, command) == 0x1ed8);
static_assert(offsetof(ToolsPage, selection) == 0x1ef0);
static_assert(offsetof(ToolsPage, sheet) == 0x1ef8);
static_assert(sizeof(ToolsPage) == 0x1f20);

CUserToolsManager* UserTools();
}
