// CMFCToolBarsToolsPropertyPage — Customize dialog's Tools page.
#define OPENMFC_APPCORE_IMPL

#include "detail/ToolsPropertyPage.h"
#include "detail/ClassTables.h"

extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, int, void*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*, UINT, UINT);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ();
extern "C" IMAGE_DOS_HEADER __ImageBase;

using namespace openmfc::detail::customize;

namespace {
constexpr int commandList = 0x4219;
constexpr int commandField = 0x421a;
constexpr int commandBrowse = 0x421b;
constexpr int argumentsField = 0x421c;
constexpr int initialDirField = 0x421d;
constexpr int argumentsOptions = 0x425d;
constexpr int initialDirOptions = 0x4265;

// The SDK customization sheet extends CPropertySheet with callbacks at
// slots 98..101. Our local base sheet has the default (empty/TRUE) handlers.
void* const* SheetCallbacks(CPropertySheet* sheet) {
    if (!sheet) return nullptr;
    auto* table = *reinterpret_cast<void* const* const*>(sheet);
    const auto* base = reinterpret_cast<const BYTE*>(&__ImageBase);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + __ImageBase.e_lfanew);
    const auto* address = reinterpret_cast<const BYTE*>(table);
    return address >= base && address < base + nt->OptionalHeader.SizeOfImage ? nullptr : table;
}

void InsertOption(int id, CEdit& target, bool requireText) {
    if (!id) return;
    auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(id));
    const wchar_t* text = nullptr;
    const int count = module ? ::LoadStringW(module, id, reinterpret_cast<LPWSTR>(&text), 0) : 0;
    if (!count && requireText) AfxThrowInvalidArgException();
    for (int i = 0; i < count; ++i) ::SendMessageW(target.m_hWnd, WM_CHAR, text[i], 0);
}
}

CUserToolsManager* openmfc::detail::customize::UserTools() {
    return static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
}

static void BindMenu(CMFCMenuButton& button, CMenu& menu, UINT id) {
    button.m_bRightArrow = TRUE;
    button.m_hMenu = nullptr;
    if (!id) {
        ::ShowWindow(button.m_hWnd, SW_HIDE);
        return;
    }
    const auto* name = MAKEINTRESOURCEW(id);
    const auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, MAKEINTRESOURCEW(4));
    if (menu.m_hMenu) menu.DestroyMenu();
    if (auto handle = ::LoadMenuW(module, name)) {
        if (menu.Attach(handle)) button.m_hMenu = ::GetSubMenu(handle, 0);
        else ::DestroyMenu(handle);
    }
}

ToolsPage::ToolsPage() : CPropertyPage(0x4220), list(this) {}

BEGIN_MESSAGE_MAP(ToolsPage, CPropertyPage)
    ON_CONTROL(BN_CLICKED, commandBrowse, &ToolsPage::OnBrowseCommand)
    ON_CONTROL(BN_CLICKED, argumentsOptions, &ToolsPage::OnArgumentsOptions)
    ON_CONTROL(BN_CLICKED, initialDirOptions, &ToolsPage::OnInitialDirectoryOptions)
    ON_CONTROL(EN_UPDATE, argumentsField, &ToolsPage::OnUpdateTool)
    ON_CONTROL(EN_UPDATE, commandField, &ToolsPage::OnUpdateTool)
    ON_CONTROL(EN_UPDATE, initialDirField, &ToolsPage::OnUpdateTool)
END_MESSAGE_MAP()

void ToolsPage::DoDataExchange(CDataExchange* dx) {
    auto bind = [dx](int id, CWnd* control) {
        impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, id, control);
    };
    auto text = [dx](int id, CString& value) {
        impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(dx, id, &value);
    };
    bind(initialDirOptions, &initialDirButton);
    bind(argumentsOptions, &argumentsButton);
    bind(argumentsField, &argumentsEdit);
    bind(initialDirField, &initialDirEdit);
    bind(commandField, &commandEdit);
    bind(commandBrowse, &browseButton);
    bind(commandList, &list);
    text(commandField, command);
    text(argumentsField, arguments);
    text(initialDirField, initialDir);
}

BOOL ToolsPage::OnInitDialog() {
    CDialog::OnInitDialog();
    auto* tools = UserTools();
    if (!sheet) {
        auto* parent = GetParent();
        if (parent && parent->IsKindOf(impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ()))
            sheet = static_cast<CPropertySheet*>(parent);
    }
    if (!tools || !sheet) AfxThrowInvalidArgException();

    list.SetStandardButtons(0xf);
    if (auto* callbacks = SheetCallbacks(sheet))
        reinterpret_cast<void (MS_ABI*)(CPropertySheet*)>(callbacks[98])(sheet);
    const auto& items = tools->GetUserTools();
    for (auto pos = items.GetHeadPosition(); pos.pNode; ) {
        auto* tool = static_cast<CUserTool*>(items.GetNext(pos));
        list.AddItem(tool->m_strLabel, reinterpret_cast<DWORD_PTR>(tool));
    }
    BindMenu(initialDirButton, initialDirMenu, tools->m_uiInitialDirMenuID);
    BindMenu(argumentsButton, argumentsMenu, tools->m_uiArgumentsMenuID);
    EnableControls();
    return TRUE;
}

BOOL ToolsPage::OnKillActive() {
    auto* tools = UserTools();
    auto* callbacks = SheetCallbacks(sheet);
    if (tools && callbacks) {
        using Validate = BOOL (MS_ABI*)(CPropertySheet*, const CObList&);
        if (!reinterpret_cast<Validate>(callbacks[101])(sheet, tools->GetUserTools())) return FALSE;
    }
    return UpdateData(TRUE);
}
void ToolsPage::OnOK() { OnUpdateTool(); }

CUserTool* ToolsPage::CreateNewTool() {
    auto* tools = UserTools();
    if (!tools) return nullptr;
    const auto capacity = static_cast<INT_PTR>(tools->m_uiCmdLast - tools->m_uiCmdFirst) + 1;
    if (tools->GetUserTools().GetCount() != capacity) return tools->CreateNewTool();
    CString message;
    if (impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(0x3e98))
        message.Format(0x3e98, static_cast<int>(capacity));
    else message.Format(L"You can define up to %d tools.", static_cast<int>(capacity));
    impl__AfxMessageBox__YAHPEB_WII_Z(message.GetString(), MB_OK, 0);
    return nullptr;
}

void ToolsPage::EnableControls() {
    const BOOL enable = list.GetSelItem() >= 0;
    CWnd* controls[] = {&commandEdit, &argumentsEdit, &initialDirEdit, &browseButton,
                        &initialDirButton, &argumentsButton};
    for (auto* control : controls) ::EnableWindow(control->GetSafeHwnd(), enable);
}

void ToolsPage::ChangeTool(CUserTool* selected) {
    command = selected ? selected->GetCommand() : CString();
    arguments = selected ? selected->m_strArguments : CString();
    initialDir = selected ? selected->m_strInitialDirectory : CString();
    using Change = void (MS_ABI*)(CPropertySheet*, CUserTool*);
    if (auto* callbacks = SheetCallbacks(sheet)) reinterpret_cast<Change>(callbacks[99])(sheet, selection);
    selection = selected;
    UpdateData(FALSE);
    EnableControls();
    if (auto* callbacks = SheetCallbacks(sheet)) reinterpret_cast<Change>(callbacks[100])(sheet, selection);
}

void ToolsPage::OnUpdateTool() {
    UpdateData(TRUE);
    const int index = list.GetSelItem();
    auto* tool = index >= 0 ? reinterpret_cast<CUserTool*>(list.GetItemData(index)) : nullptr;
    if (!tool) {
        command.Empty();
        arguments.Empty();
        initialDir.Empty();
        UpdateData(FALSE);
    } else {
        tool->SetCommand(command.GetString());
        tool->m_strArguments = arguments;
        tool->m_strInitialDirectory = initialDir;
    }
    EnableControls();
}

void ToolsPage::OnBrowseCommand() {
    auto* tools = UserTools();
    if (!tools) return;
    CFileDialog dialog(TRUE, tools->m_strDefExt.GetString(), nullptr, 0, tools->m_strFilter.GetString(), this);
    if (dialog.DoModal() == IDOK) {
        command = dialog.GetPathName();
        UpdateData(FALSE);
        OnUpdateTool();
    }
}

void ToolsPage::OnArgumentsOptions() { InsertOption(argumentsButton.m_nMenuResult, argumentsEdit, true); }
void ToolsPage::OnInitialDirectoryOptions() { InsertOption(initialDirButton.m_nMenuResult, initialDirEdit, false); }

// Symbol: ??0CMFCToolBarsToolsPropertyPage@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarsToolsPropertyPage__QEAA_XZ(void* self) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CMFCToolBarsToolsPropertyPage);
    return self ? new (self) ToolsPage : nullptr;
}
// Symbol: ??1CMFCToolBarsToolsPropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarsToolsPropertyPage__UEAA_XZ(ToolsPage* self) {
    if (self) self->ToolsPage::~ToolsPage();
}
// Symbol: ?GetMessageMap@CMFCToolBarsToolsPropertyPage@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCToolBarsToolsPropertyPage__MEBAPEBUAFX_MSGMAP__XZ(const ToolsPage*) {
    return ToolsPage::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CMFCToolBarsToolsPropertyPage@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCToolBarsToolsPropertyPage__KAPEBUAFX_MSGMAP__XZ() {
    return ToolsPage::GetThisMessageMap();
}
// Symbol: ?CreateNewTool@CMFCToolBarsToolsPropertyPage@@IEAAPEAVCUserTool@@XZ
extern "C" CUserTool* MS_ABI impl__CreateNewTool_CMFCToolBarsToolsPropertyPage__IEAAPEAVCUserTool__XZ(ToolsPage* self) {
    return self ? self->CreateNewTool() : nullptr;
}
// Symbol: ?DoDataExchange@CMFCToolBarsToolsPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarsToolsPropertyPage__MEAAXPEAVCDataExchange___Z(
    ToolsPage* self, CDataExchange* dx) {
    if (self) self->ToolsPage::DoDataExchange(dx);
}
// Symbol: ?EnableControls@CMFCToolBarsToolsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__EnableControls_CMFCToolBarsToolsPropertyPage__IEAAXXZ(ToolsPage* self) {
    if (self) self->EnableControls();
}
// Symbol: ?OnArgumentsOptions@CMFCToolBarsToolsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnArgumentsOptions_CMFCToolBarsToolsPropertyPage__IEAAXXZ(ToolsPage* self) {
    if (self) self->OnArgumentsOptions();
}
// Symbol: ?OnBrowseCommand@CMFCToolBarsToolsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnBrowseCommand_CMFCToolBarsToolsPropertyPage__IEAAXXZ(ToolsPage* self) {
    if (self) self->OnBrowseCommand();
}
// Symbol: ?OnInitDialog@CMFCToolBarsToolsPropertyPage@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCToolBarsToolsPropertyPage__MEAAHXZ(ToolsPage* self) {
    return self && self->ToolsPage::OnInitDialog();
}
// Symbol: ?OnInitialDirectoryOptions@CMFCToolBarsToolsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnInitialDirectoryOptions_CMFCToolBarsToolsPropertyPage__IEAAXXZ(ToolsPage* self) {
    if (self) self->OnInitialDirectoryOptions();
}
// Symbol: ?OnKillActive@CMFCToolBarsToolsPropertyPage@@UEAAHXZ
extern "C" int MS_ABI impl__OnKillActive_CMFCToolBarsToolsPropertyPage__UEAAHXZ(ToolsPage* self) {
    return self && self->ToolsPage::OnKillActive();
}
// Symbol: ?OnOK@CMFCToolBarsToolsPropertyPage@@UEAAXXZ
extern "C" void MS_ABI impl__OnOK_CMFCToolBarsToolsPropertyPage__UEAAXXZ(ToolsPage* self) {
    if (self) self->ToolsPage::OnOK();
}
// Symbol: ?OnUpdateTool@CMFCToolBarsToolsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnUpdateTool_CMFCToolBarsToolsPropertyPage__IEAAXXZ(ToolsPage* self) {
    if (self) self->OnUpdateTool();
}
