// Ribbon quick access customization. Stage changes in the page lists until
// the user accepts them, keeping the ribbon unchanged when cancelled.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonCommandList.h"
#include "detail/ClassTables.h"
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCRibbonCustomizePropertyPage__KAPEBUAFX_MSGMAP__XZ();

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCustomizePropertyPage__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CDialogImpl__IEAA_AEAVCWnd___Z(void*, void*);
extern "C" void MS_ABI impl___1CDialogImpl__MEAA_XZ(void*);
extern "C" void MS_ABI impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(void*, int, int*);
extern "C" void MS_ABI impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(void*, int, int*);
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*, CUIntList&);
extern "C" void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*, CUIntList&);
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
    void*, CMFCRibbonBar*, const CUIntList&, LPCWSTR);

namespace {
struct CustomCategory final : CObject {
    CString name;
    CUIntList ids;

    CustomCategory(LPCWSTR label, const CUIntList& commands) : name(label) {
        ids.AddTail(UINT{0});
        for (auto pos = commands.GetHeadPosition(); pos.pNode;)
            ids.AddTail(commands.GetNext(pos));
    }
};
static_assert(sizeof(CustomCategory) == 0x48);

struct CustomizePage final : CPropertyPage {
    alignas(8) BYTE dialogImpl[16]{};
    void* pageGroup = nullptr;
    int icon = -1;
    int selectedIcon = -1;
    HTREEITEM treeNode = nullptr;
    CButton addButton;
    CButton removeButton;
    CComboBox categories;
    CMFCButton upButton;
    CMFCButton downButton;
    CMFCRibbonCommandsListBox available;
    CMFCRibbonCommandsListBox toolbar;
    int category = -1;
    BOOL bottom;
    CMFCRibbonBar* ribbon;
    CList<CustomCategory*, CustomCategory*> custom;

    explicit CustomizePage(CMFCRibbonBar* bar)
        : CPropertyPage(0x42b2), available(bar, TRUE, FALSE, FALSE),
          toolbar(bar, TRUE, TRUE, FALSE), bottom(bar && !bar->m_bQuickAccessToolbarOnTop), ribbon(bar) {
        impl___0CDialogImpl__IEAA_AEAVCWnd___Z(dialogImpl, this);
    }
    ~CustomizePage() override {
        while (!custom.IsEmpty()) delete custom.RemoveHead();
        impl___1CDialogImpl__MEAA_XZ(dialogImpl);
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonCustomizePropertyPage__SAPEAUCRuntimeClass__XZ();
    }
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCRibbonCustomizePropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
    void DoDataExchange(CDataExchange* dx) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override;
    void UpdateButtons();
    void ChooseCategory();
    void Add();
    void Move(int step);
    void Remove();
    void Reset();
};
static_assert(offsetof(CustomizePage, dialogImpl) == 0x158);
static_assert(offsetof(CustomizePage, addButton) == 0x180);
static_assert(offsetof(CustomizePage, upButton) == 0x438);
static_assert(offsetof(CustomizePage, available) == 0x1a78);
static_assert(offsetof(CustomizePage, toolbar) == 0x1b80);
static_assert(offsetof(CustomizePage, category) == 0x1c88);
static_assert(offsetof(CustomizePage, ribbon) == 0x1c90);
static_assert(offsetof(CustomizePage, custom) == 0x1c98);
static_assert(sizeof(CustomizePage) == 0x1cd0);

void CustomizePage::DoDataExchange(CDataExchange* dx) {
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x42b3, &addButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x4106, &removeButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x4101, &available);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x40d9, &categories);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x42b5, &toolbar);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x4281, &upButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, 0x4282, &downButton);
    impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(dx, 0x40d9, &category);
    impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(dx, 0x42b6, &bottom);
}

BOOL CustomizePage::OnInitDialog() {
    if (!ribbon) return FALSE;
    OpenMfcBindRibbonControl(m_hWnd, addButton, 0x42b3);
    OpenMfcBindRibbonControl(m_hWnd, removeButton, 0x4106);
    OpenMfcBindRibbonControl(m_hWnd, available, 0x4101);
    OpenMfcBindRibbonControl(m_hWnd, categories, 0x40d9);
    OpenMfcBindRibbonControl(m_hWnd, toolbar, 0x42b5);
    OpenMfcBindRibbonControl(m_hWnd, upButton, 0x4281);
    OpenMfcBindRibbonControl(m_hWnd, downButton, 0x4282);
    if (!categories.m_hWnd || !toolbar.m_hWnd || !available.m_hWnd) return FALSE;
    ::CheckDlgButton(m_hWnd, 0x42b6, bottom ? BST_CHECKED : BST_UNCHECKED);
    ::SendMessageW(categories.m_hWnd, CB_RESETCONTENT, 0, 0);
    auto append = [&](const CString& name, void* data) {
        auto index = ::SendMessageW(categories.m_hWnd, CB_ADDSTRING, 0,
                                    reinterpret_cast<LPARAM>(name.GetString()));
        if (index >= 0)
            ::SendMessageW(categories.m_hWnd, CB_SETITEMDATA, index, reinterpret_cast<LPARAM>(data));
    };
    for (auto pos = custom.GetHeadPosition(); pos.pNode;) {
        auto* group = custom.GetNext(pos);
        append(group->name, group);
    }
    if (!custom.IsEmpty()) append(CString(L"----------------"), nullptr);
    if (ribbon->m_pMainCategory) append(ribbon->m_pMainCategory->GetName(), ribbon->m_pMainCategory);
    for (int i = 0; i < ribbon->GetCategoryCount(); ++i) {
        auto* group = ribbon->GetCategory(i);
        if (group) append(group->GetName(), group);
    }
    ::SendMessageW(categories.m_hWnd, CB_SETCURSEL, 0, 0);
    CUIntList ids;
    impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(ribbon->m_QAToolbar, ids);
    toolbar.Fill(ids);
    ChooseCategory();
    return TRUE;
}

BOOL CustomizePage::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    if (!info) {
        if (id == 0x40d9 && code == CBN_SELENDOK) {
            ChooseCategory();
            return TRUE;
        }
        if ((id == 0x4101 || id == 0x42b5) && code == LBN_SELCHANGE) {
            UpdateButtons();
            return TRUE;
        }
        if (code == BN_CLICKED || code == LBN_DBLCLK) {
            switch (id) {
            case 0x4101:
            case 0x42b3: Add(); return TRUE;
            case 0x42b5:
            case 0x4106: Remove(); return TRUE;
            case 0x4281: Move(-1); return TRUE;
            case 0x4282: Move(1); return TRUE;
            }
        }
    }
    return CPropertyPage::OnCmdMsg(id, code, extra, info);
}

void CustomizePage::UpdateButtons() {
    auto* choice = available.Selected();
    auto id = choice ? choice->GetID() : 0;
    const bool allow = choice && (!id ||
        impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(&toolbar, id) < 0);
    ::EnableWindow(addButton.m_hWnd, allow);
    const auto index = ::SendMessageW(toolbar.m_hWnd, LB_GETCURSEL, 0, 0);
    const auto count = ::SendMessageW(toolbar.m_hWnd, LB_GETCOUNT, 0, 0);
    ::EnableWindow(upButton.m_hWnd, index > 0);
    ::EnableWindow(downButton.m_hWnd, index >= 0 && index + 1 < count);
    ::EnableWindow(removeButton.m_hWnd, index >= 0);
}

void CustomizePage::ChooseCategory() {
    HWND combo = categories.m_hWnd;
    category = static_cast<int>(::SendMessageW(combo, CB_GETCURSEL, 0, 0));
    const auto count = ::SendMessageW(combo, CB_GETCOUNT, 0, 0);
    while (category >= 0 && category < count) {
        const auto data = ::SendMessageW(combo, CB_GETITEMDATA, category, 0);
        if (data == CB_ERR) break;
        if (!data) {
            if (++category == count) break;
            ::SendMessageW(combo, CB_SETCURSEL, category, 0);
            continue;
        }
        for (auto pos = custom.GetHeadPosition(); pos.pNode;) {
            auto* group = custom.GetNext(pos);
            if (reinterpret_cast<LPARAM>(group) == data) {
                available.Fill(group->ids);
                UpdateButtons();
                return;
            }
        }
        available.Fill(reinterpret_cast<CMFCRibbonCategory*>(data));
        break;
    }
    UpdateButtons();
}

void CustomizePage::Add() {
    auto* selected = available.Selected();
    if (!selected) return;
    if (!selected->GetID()) selected = toolbar.m_pSeparator;
    impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(
        &toolbar, selected, TRUE, FALSE);
    UpdateButtons();
}

void CustomizePage::Move(int step) {
    auto list = toolbar.m_hWnd;
    const auto index = ::SendMessageW(list, LB_GETCURSEL, 0, 0);
    const auto next = index + step;
    if (index < 0 || next < 0 || next >= ::SendMessageW(list, LB_GETCOUNT, 0, 0)) return;
    auto* item = toolbar.At(static_cast<int>(index));
    if (!item) return;
    const auto length = ::SendMessageW(list, LB_GETTEXTLEN, index, 0);
    if (length == LB_ERR) return;
    std::vector<wchar_t> text(static_cast<size_t>(length) + 1);
    ::SendMessageW(list, LB_GETTEXT, index, reinterpret_cast<LPARAM>(text.data()));
    ::SendMessageW(list, LB_DELETESTRING, index, 0);
    auto inserted = ::SendMessageW(list, LB_INSERTSTRING, next, reinterpret_cast<LPARAM>(text.data()));
    if (inserted >= 0) {
        ::SendMessageW(list, LB_SETITEMDATA, inserted, reinterpret_cast<LPARAM>(item));
        ::SendMessageW(list, LB_SETCURSEL, inserted, 0);
    }
    UpdateButtons();
}

void CustomizePage::Remove() {
    auto list = toolbar.m_hWnd;
    auto index = ::SendMessageW(list, LB_GETCURSEL, 0, 0);
    if (index < 0) return;
    auto count = ::SendMessageW(list, LB_DELETESTRING, index, 0);
    if (count > 0) ::SendMessageW(list, LB_SETCURSEL, std::min(index, count - 1), 0);
    UpdateButtons();
}

void CustomizePage::Reset() {
    if (!ribbon) return;
    CUIntList ids;
    impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(ribbon->m_QAToolbar, ids);
    toolbar.Fill(ids);
    UpdateButtons();
}

void CustomizePage::OnOK() {
    if (!ribbon || !toolbar.m_hWnd) return;
    if (::GetDlgItem(m_hWnd, 0x42b6)) bottom = ::IsDlgButtonChecked(m_hWnd, 0x42b6) == BST_CHECKED;
    CUIntList ids;
    const auto count = ::SendMessageW(toolbar.m_hWnd, LB_GETCOUNT, 0, 0);
    for (int i = 0; i < count; ++i)
        if (auto* item = toolbar.At(i)) ids.AddTail(item->GetID());
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
        ribbon->m_QAToolbar, ribbon, ids, nullptr);
    ribbon->SetQuickAccessToolbarOnTop(!bottom);
    CPropertyPage::OnOK();
}
} // namespace

CPropertyPage* OpenMfcNewRibbonCustomizePage(CMFCRibbonBar* ribbon) {
    return new CustomizePage(ribbon);
}

// Symbol: ??0CMFCRibbonCustomizePropertyPage@@QEAA@PEAVCMFCRibbonBar@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizePropertyPage__QEAA_PEAVCMFCRibbonBar___Z(
    void* place, CMFCRibbonBar* ribbon) {
    const openmfc::detail::tables::InstallOnReturn installTable(place, openmfc::detail::tables::of::CMFCRibbonCustomizePropertyPage);
    return new (place) CustomizePage(ribbon);
}

// Symbol: ??1CMFCRibbonCustomizePropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCustomizePropertyPage__UEAA_XZ(
    CustomizePage* self) {
    if (self) self->CustomizePage::~CustomizePage();
}

// Symbol: ?AddCustomCategory@CMFCRibbonCustomizePropertyPage@@QEAAXPEB_WAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__AddCustomCategory_CMFCRibbonCustomizePropertyPage__QEAAXPEB_WAEBV__CList_II___Z(
    CustomizePage* self, LPCWSTR caption, const CUIntList& commands) {
    if (!self || !caption || self->GetSafeHwnd()) return;
    auto group = std::make_unique<CustomCategory>(caption, commands);
    self->custom.AddTail(group.get());
    group.release();
}

// Symbol: ?CreateObject@CMFCRibbonCustomizePropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCustomizePropertyPage__SAPEAVCObject__XZ() {
    return new (std::nothrow) CustomizePage(nullptr);
}

// Symbol: ?DoDataExchange@CMFCRibbonCustomizePropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCRibbonCustomizePropertyPage__MEAAXPEAVCDataExchange___Z(
    CustomizePage* self, CDataExchange* dx) {
    if (self && dx) self->CustomizePage::DoDataExchange(dx);
}

// Symbol: ?MoveItem@CMFCRibbonCustomizePropertyPage@@IEAAXH@Z
extern "C" void MS_ABI impl__MoveItem_CMFCRibbonCustomizePropertyPage__IEAAXH_Z(
    CustomizePage* self, int up) {
    if (self) self->Move(up ? -1 : 1);
}

// Symbol: ?OnAdd@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->Add();
}

// Symbol: ?OnCustomizeKeyboard@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self && self->ribbon) OpenMfcCustomizeRibbonKeyboard(self->ribbon, self);
}

// Symbol: ?OnDown@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->Move(1);
}

// Symbol: ?OnInitDialog@CMFCRibbonCustomizePropertyPage@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCRibbonCustomizePropertyPage__MEAAHXZ(
    CustomizePage* self) {
    return self && self->CustomizePage::OnInitDialog();
}

// Symbol: ?OnOK@CMFCRibbonCustomizePropertyPage@@UEAAXXZ
extern "C" void MS_ABI impl__OnOK_CMFCRibbonCustomizePropertyPage__UEAAXXZ(
    CustomizePage* self) {
    if (self) self->CustomizePage::OnOK();
}

// Symbol: ?OnRemove@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->Remove();
}

// Symbol: ?OnSelchangeCommandsList@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->UpdateButtons();
}

// Symbol: ?OnSelchangeQATCommands@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->UpdateButtons();
}

// Symbol: ?OnSelendokCategoryCombo@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->ChooseCategory();
}

// Symbol: ?OnToolbarReset@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->Reset();
}

// Symbol: ?OnUp@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    CustomizePage* self) {
    if (self) self->Move(-1);
}
