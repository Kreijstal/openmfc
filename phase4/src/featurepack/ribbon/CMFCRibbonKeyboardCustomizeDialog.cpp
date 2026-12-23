// Ribbon keyboard customization.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonCommandList.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCRibbonKeyboardCustomizeDialog__KAPEBUAFX_MSGMAP__XZ();

extern "C" void* MS_ABI impl___0CMFCAcceleratorKeyAssignCtrl__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(void*);
extern "C" void MS_ABI impl__ResetKey_CMFCAcceleratorKeyAssignCtrl__QEAAXXZ(void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* MS_ABI impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(void*, LPACCEL);
extern "C" void MS_ABI impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const void*, CString*);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void*, int, void*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar*, UINT, int, int);
extern "C" CString* MS_ABI impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement*, CString*);
extern "C" void* impl__afxKeyboardManager__3PEAVCKeyboardManager__EA;
extern "C" unsigned int impl__AFX_WM_RESETKEYBOARD__3IA;
extern "C" int MS_ABI impl__UpdateAccelTable_CKeyboardManager__QEAAHPEAVCMultiDocTemplate__PEAUHACCEL____PEAVCFrameWnd___Z(
    void*, CMultiDocTemplate*, HACCEL, CFrameWnd*);

extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp*);
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(
    const CWinApp*, void**);

namespace {
constexpr int kIdcAssignedToTitle = 0x4090;
constexpr int kIdcNewShortcutKey = 0x4104;
constexpr int kIdcViewType = 0x4102;
constexpr int kIdcViewIcon = 0x408e;
constexpr int kIdcRemove = 0x4106;
constexpr int kIdcCurrentKeysList = 0x4103;
constexpr int kIdcCommandsList = 0x4101;
constexpr int kIdcCategory = 0x40d9;
constexpr int kIdcAssign = 0x4105;
constexpr int kIdcCommandDescription = 0x4082;
constexpr int kIdcAssignedTo = 0x408f;

struct ShortcutEdit {
    alignas(8) BYTE storage[0x110]{};
    ShortcutEdit() { impl___0CMFCAcceleratorKeyAssignCtrl__QEAA_XZ(storage); }
    ~ShortcutEdit() { impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(storage); }
    CWnd& Window() { return *reinterpret_cast<CWnd*>(storage); }
    ACCEL Key() const {
        ACCEL value{};
        std::memcpy(&value, storage + 0xec, sizeof(value));
        return value;
    }
    void Reset() { impl__ResetKey_CMFCAcceleratorKeyAssignCtrl__QEAAXXZ(storage); }
};

struct KeyboardDialog final : CDialog {
    BYTE dialogEx[0x170 - sizeof(CDialog)]{};
    CString description;
    CString assigned;
    CStatic assignedLabel;
    CStatic viewIcon;
    CButton remove;
    CButton assign;
    CListBox keys;
    CListBox categories;
    CComboBox views;
    ShortcutEdit shortcut;
    CMFCRibbonCommandsListBox commands;
    HACCEL table = nullptr;
    LPACCEL entries = nullptr;
    LPACCEL selection = nullptr;
    int count = 0;
    BOOL autoSet = FALSE;
    CFrameWnd* frame;
    CMFCRibbonBar* ribbon;
    CMultiDocTemplate* selectedTemplate = nullptr;
    CMFCRibbonBaseElement* selectedCommand = nullptr;

    KeyboardDialog(CMFCRibbonBar* bar, CWnd* owner)
        : CDialog(0x42b4, owner), commands(bar, FALSE, FALSE, TRUE),
          frame(bar ? bar->GetParentFrame() : nullptr), ribbon(bar) {}
    ~KeyboardDialog() override;
    void DoDataExchange(CDataExchange* dx) override;
    BOOL OnInitDialog() override;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override;
    void ChangeView();
    void ChangeCategory();
    void ChangeCommand();
    void ChangeSelection();
    void UpdateShortcut();
    void AddKey(LPACCEL entry);
    void Assign();
    void Remove();
    void Reset();
    bool Replace(std::unique_ptr<ACCEL[]> data, int size);
    CMFCRibbonBaseElement* Find(UINT id) const {
        return ribbon ? impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
            ribbon, id, FALSE, TRUE) : nullptr;
    }
    int Match(const ACCEL& key) const {
        constexpr BYTE mask = FVIRTKEY | FCONTROL | FSHIFT | FALT;
        for (int i = 0; i < count; ++i)
            if (entries[i].key == key.key && !((entries[i].fVirt ^ key.fVirt) & mask)) return i;
        return -1;
    }
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCRibbonKeyboardCustomizeDialog__KAPEBUAFX_MSGMAP__XZ(); }
};
static_assert(offsetof(KeyboardDialog, description) == 0x170);
static_assert(offsetof(KeyboardDialog, keys) == 0x520);
static_assert(offsetof(KeyboardDialog, shortcut) == 0x7d8);
static_assert(offsetof(KeyboardDialog, commands) == 0x8e8);
static_assert(offsetof(KeyboardDialog, table) == 0x9f0);
static_assert(offsetof(KeyboardDialog, entries) == 0x9f8);
static_assert(offsetof(KeyboardDialog, count) == 0xa08);
static_assert(offsetof(KeyboardDialog, frame) == 0xa10);
static_assert(offsetof(KeyboardDialog, selectedCommand) == 0xa28);
static_assert(sizeof(KeyboardDialog) == 0xa30);

// Keep the opening key map available for reset even when the frame uses
// dynamically built accelerators without a resource ID.
using ViewKeys = std::unordered_map<CMultiDocTemplate*, std::vector<ACCEL>>;
thread_local std::unordered_map<const KeyboardDialog*, ViewKeys> initialKeys;

KeyboardDialog::~KeyboardDialog() {
    initialKeys.erase(this);
    delete[] entries;
}

void KeyboardDialog::DoDataExchange(CDataExchange* dx) {
    auto bind = [&](int id, CWnd& control) {
        impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(dx, id, &control);
    };
    bind(kIdcAssignedToTitle, assignedLabel);
    bind(kIdcNewShortcutKey, shortcut.Window());
    bind(kIdcViewType, views);
    bind(kIdcViewIcon, viewIcon);
    bind(kIdcRemove, remove);
    bind(kIdcCurrentKeysList, keys);
    bind(kIdcCommandsList, commands);
    bind(kIdcCategory, categories);
    bind(kIdcAssign, assign);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        dx, kIdcCommandDescription, &description);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        dx, kIdcAssignedTo, &assigned);
}

BOOL KeyboardDialog::OnInitDialog() {
    if (!ribbon) return FALSE;
    OpenMfcBindRibbonControl(m_hWnd, assignedLabel, kIdcAssignedToTitle);
    OpenMfcBindRibbonControl(m_hWnd, shortcut.Window(), kIdcNewShortcutKey);
    OpenMfcBindRibbonControl(m_hWnd, views, kIdcViewType);
    OpenMfcBindRibbonControl(m_hWnd, viewIcon, kIdcViewIcon);
    OpenMfcBindRibbonControl(m_hWnd, remove, kIdcRemove);
    OpenMfcBindRibbonControl(m_hWnd, keys, kIdcCurrentKeysList);
    OpenMfcBindRibbonControl(m_hWnd, commands, kIdcCommandsList);
    OpenMfcBindRibbonControl(m_hWnd, categories, kIdcCategory);
    OpenMfcBindRibbonControl(m_hWnd, assign, kIdcAssign);
    if (!categories.m_hWnd || !commands.m_hWnd || !keys.m_hWnd) return FALSE;
    ::SendMessageW(categories.m_hWnd, LB_RESETCONTENT, 0, 0);
    auto append = [&](CMFCRibbonCategory* category) {
        if (!category) return;
        auto name = category->GetName();
        int index = static_cast<int>(::SendMessageW(categories.m_hWnd, LB_ADDSTRING, 0,
            reinterpret_cast<LPARAM>(name.GetString())));
        if (index >= 0)
            ::SendMessageW(categories.m_hWnd, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(category));
    };
    append(ribbon->m_pMainCategory);
    for (int i = 0; i < ribbon->GetCategoryCount(); ++i) append(ribbon->GetCategory(i));
    ::SendMessageW(categories.m_hWnd, LB_SETCURSEL, 0, 0);
    ::SendMessageW(views.m_hWnd, CB_RESETCONTENT, 0, 0);
    ::SendMessageW(views.m_hWnd, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Default"));
    if (const auto* app = AfxGetApp()) {
        auto position = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app);
        while (position) {
            auto* doc = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(
                app, &position);
            if (!doc || !doc->IsKindOf(CMultiDocTemplate::GetThisClass())) continue;
            auto* view = static_cast<CMultiDocTemplate*>(doc);
            if (!view->m_hAccelTable) continue;
            CString caption;
            if (!view->GetDocString(caption, 1) || caption.IsEmpty()) continue;
            auto index = ::SendMessageW(views.m_hWnd, CB_ADDSTRING, 0,
                                        reinterpret_cast<LPARAM>(caption.GetString()));
            if (index >= 0)
                ::SendMessageW(views.m_hWnd, CB_SETITEMDATA, index, reinterpret_cast<LPARAM>(view));
        }
    }
    ::SendMessageW(views.m_hWnd, CB_SETCURSEL, 0, 0);
    ChangeView();
    ChangeCategory();
    return TRUE;
}

BOOL KeyboardDialog::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    if (!info) {
        if (id == kIdcAssign && code == BN_CLICKED) { Assign(); return TRUE; }
        if (id == kIdcRemove && code == BN_CLICKED) { Remove(); return TRUE; }
        if (id == kIdcViewType && code == CBN_SELCHANGE) { ChangeView(); return TRUE; }
        if (id == kIdcNewShortcutKey && code == EN_UPDATE) { UpdateShortcut(); return TRUE; }
        if (code == LBN_SELCHANGE) {
            switch (id) {
            case kIdcCategory: ChangeCategory(); return TRUE;
            case kIdcCommandsList: ChangeCommand(); return TRUE;
            case kIdcCurrentKeysList: ChangeSelection(); return TRUE;
            }
        }
    }
    return CDialog::OnCmdMsg(id, code, extra, info);
}

void KeyboardDialog::ChangeView() {
    selectedTemplate = nullptr;
    table = frame ? frame->m_hAccelTable : nullptr;
    const auto index = ::SendMessageW(views.m_hWnd, CB_GETCURSEL, 0, 0);
    if (index != CB_ERR && views.m_hWnd) {
        auto data = ::SendMessageW(views.m_hWnd, CB_GETITEMDATA, index, 0);
        if (data != CB_ERR) selectedTemplate = reinterpret_cast<CMultiDocTemplate*>(data);
    }
    if (selectedTemplate) table = selectedTemplate->m_hAccelTable;
    int size = table ? ::CopyAcceleratorTableW(table, nullptr, 0) : 0;
    auto buffer = size ? std::make_unique<ACCEL[]>(size) : nullptr;
    if (size) size = ::CopyAcceleratorTableW(table, buffer.get(), size);
    delete[] entries;
    entries = buffer.release();
    count = size;
    auto initial = initialKeys[this].try_emplace(selectedTemplate);
    if (initial.second && count) initial.first->second.assign(entries, entries + count);
    if (selectedTemplate && selectedTemplate->m_nIDResource) {
        HICON icon = ::LoadIconW(AfxGetResourceHandle(), MAKEINTRESOURCEW(selectedTemplate->m_nIDResource));
        ::SendMessageW(viewIcon.m_hWnd, STM_SETICON, reinterpret_cast<WPARAM>(icon), 0);
    } else if (frame && frame->m_hWnd) {
        const auto icon = ::SendMessageW(frame->m_hWnd, WM_GETICON, ICON_SMALL, 0);
        ::SendMessageW(viewIcon.m_hWnd, STM_SETICON, icon, 0);
    }
    ChangeCommand();
}

void KeyboardDialog::ChangeCategory() {
    auto index = ::SendMessageW(categories.m_hWnd, LB_GETCURSEL, 0, 0);
    auto data = index == LB_ERR ? LB_ERR : ::SendMessageW(categories.m_hWnd, LB_GETITEMDATA, index, 0);
    commands.Fill(data == LB_ERR ? nullptr : reinterpret_cast<CMFCRibbonCategory*>(data));
    ChangeCommand();
}

void KeyboardDialog::ChangeCommand() {
    selectedCommand = commands.Selected();
    description.Empty();
    if (selectedCommand) {
        alignas(CString) BYTE storage[sizeof(CString)];
        CString* text = openmfc::detail::Virtual<51>(impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
            selectedCommand, reinterpret_cast<CString*>(storage));
        description = *text;
        text->~CString();
    }
    ::SetDlgItemTextW(m_hWnd, kIdcCommandDescription, description.GetString());
    ::SendMessageW(keys.m_hWnd, LB_RESETCONTENT, 0, 0);
    selection = nullptr;
    ::EnableWindow(remove.m_hWnd, FALSE);
    if (selectedCommand) {
        const auto id = selectedCommand->GetID();
        for (int i = 0; i < count; ++i)
            if (entries[i].cmd == id) AddKey(&entries[i]);
    }
    UpdateShortcut();
}

void KeyboardDialog::ChangeSelection() {
    const auto index = ::SendMessageW(keys.m_hWnd, LB_GETCURSEL, 0, 0);
    auto data = index == LB_ERR ? LB_ERR : ::SendMessageW(keys.m_hWnd, LB_GETITEMDATA, index, 0);
    selection = data == LB_ERR ? nullptr : reinterpret_cast<LPACCEL>(data);
    ::EnableWindow(remove.m_hWnd, selection != nullptr);
}

void KeyboardDialog::UpdateShortcut() {
    const ACCEL key = shortcut.Key();
    const int match = key.key ? Match(key) : -1;
    assigned.Empty();
    if (match >= 0) {
        auto* button = Find(entries[match].cmd);
        assigned = button ? button->GetText() : CString(L"Unknown command");
    } else if (key.key) {
        assigned = L"Unassigned";
    }
    ::SetDlgItemTextW(m_hWnd, kIdcAssignedTo, assigned.GetString());
    ::ShowWindow(assignedLabel.m_hWnd, key.key ? SW_SHOWNOACTIVATE : SW_HIDE);
    ::EnableWindow(assign.m_hWnd, selectedCommand && selectedCommand->GetID() && key.key && match == -1);
}

void KeyboardDialog::AddKey(LPACCEL entry) {
    if (!entry) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    struct { void* vfptr; LPACCEL accel; } helper{};
    impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(&helper, entry);
    CString caption;
    impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        &helper, &caption);
    auto index = ::SendMessageW(keys.m_hWnd, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(caption.GetString()));
    if (index >= 0) ::SendMessageW(keys.m_hWnd, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(entry));
}

bool KeyboardDialog::Replace(std::unique_ptr<ACCEL[]> data, int size) {
    if (frame || selectedTemplate) {
        auto& current = selectedTemplate ? selectedTemplate->m_hAccelTable : frame->m_hAccelTable;
        // The manager updates all open document frames that share this table.
        // A table with an inert entry lets it replace the last shortcut too.
        ACCEL empty{};
        HACCEL replacement = size ? ::CreateAcceleratorTableW(data.get(), size)
                                  : current ? ::CreateAcceleratorTableW(&empty, 1) : nullptr;
        if ((size || current) && !replacement) return false;
        if (current) {
            if (!impl__UpdateAccelTable_CKeyboardManager__QEAAHPEAVCMultiDocTemplate__PEAUHACCEL____PEAVCFrameWnd___Z(
                    impl__afxKeyboardManager__3PEAVCKeyboardManager__EA, selectedTemplate, replacement,
                    selectedTemplate ? nullptr : frame)) {
                ::DestroyAcceleratorTable(replacement);
                return false;
            }
        } else {
            current = replacement;
        }
        table = replacement;
    }
    selection = nullptr;
    delete[] entries;
    entries = data.release();
    count = size;
    shortcut.Reset();
    ChangeCommand();
    return true;
}

void KeyboardDialog::Assign() {
    auto key = shortcut.Key();
    if (!selectedCommand || !key.key || Match(key) >= 0) return;
    const auto id = selectedCommand->GetID();
    if (!id || id > 0xffff) return;
    key.cmd = static_cast<WORD>(id);
    auto data = std::make_unique<ACCEL[]>(count + 1);
    if (count) std::copy_n(entries, count, data.get());
    data[count] = key;
    if (Replace(std::move(data), count + 1)) ::SetFocus(commands.m_hWnd);
}

void KeyboardDialog::Remove() {
    if (!selection || !entries || count <= 0) return;
    auto data = count > 1 ? std::make_unique<ACCEL[]>(count - 1) : nullptr;
    int kept = 0;
    for (int i = 0; i < count; ++i) {
        if (&entries[i] == selection) continue;
        if (kept == count - 1) return;
        data[kept++] = entries[i];
    }
    if (Replace(std::move(data), kept)) ::SetFocus(commands.m_hWnd);
}

void KeyboardDialog::Reset() {
    if (auto* manager = static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA))
        manager->ResetAll();
    if (auto it = initialKeys.find(this); it != initialKeys.end()) {
        auto* active = selectedTemplate;
        for (const auto& view : it->second) {
            selectedTemplate = view.first;
            auto size = static_cast<int>(view.second.size());
            auto data = size ? std::make_unique<ACCEL[]>(size) : nullptr;
            if (size) std::copy(view.second.begin(), view.second.end(), data.get());
            Replace(std::move(data), size);
        }
        selectedTemplate = active;
        ChangeView();
    }
    if (frame && frame->m_hWnd && impl__AFX_WM_RESETKEYBOARD__3IA)
        ::SendMessageW(frame->m_hWnd, impl__AFX_WM_RESETKEYBOARD__3IA, 0, 0);
}
} // namespace

INT_PTR OpenMfcCustomizeRibbonKeyboard(CMFCRibbonBar* ribbon, CWnd* owner) {
    KeyboardDialog dialog(ribbon, owner);
    return dialog.DoModal();
}

// Symbol: ??0CMFCRibbonKeyboardCustomizeDialog@@QEAA@PEAVCMFCRibbonBar@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonKeyboardCustomizeDialog__QEAA_PEAVCMFCRibbonBar__PEAVCWnd___Z(
    void* place, CMFCRibbonBar* ribbon, CWnd* owner) {
    const openmfc::detail::tables::InstallOnReturn installTable(place, openmfc::detail::tables::of::CMFCRibbonKeyboardCustomizeDialog);
    return new (place) KeyboardDialog(ribbon, owner);
}

// Symbol: ??1CMFCRibbonKeyboardCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(
    KeyboardDialog* self) {
    if (self) self->KeyboardDialog::~KeyboardDialog();
}

// Symbol: ?AddKeyEntry@CMFCRibbonKeyboardCustomizeDialog@@IEAAXPEAUtagACCEL@@@Z
extern "C" void MS_ABI impl__AddKeyEntry_CMFCRibbonKeyboardCustomizeDialog__IEAAXPEAUtagACCEL___Z(
    KeyboardDialog* self, LPACCEL entry) {
    if (self) self->AddKey(entry);
}

// Symbol: ?DoDataExchange@CMFCRibbonKeyboardCustomizeDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCRibbonKeyboardCustomizeDialog__MEAAXPEAVCDataExchange___Z(
    KeyboardDialog* self, CDataExchange* dx) {
    if (self && dx) self->KeyboardDialog::DoDataExchange(dx);
}

// Symbol: ?OnAssign@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->Assign();
}

// Symbol: ?OnInitDialog@CMFCRibbonKeyboardCustomizeDialog@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCRibbonKeyboardCustomizeDialog__MEAAHXZ(
    KeyboardDialog* self) {
    return self && self->KeyboardDialog::OnInitDialog();
}

// Symbol: ?OnRemove@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->Remove();
}

// Symbol: ?OnResetAll@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->Reset();
}

// Symbol: ?OnSelchangeCategory@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->ChangeCategory();
}

// Symbol: ?OnSelchangeCommandsList@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->ChangeCommand();
}

// Symbol: ?OnSelchangeCurrentKeysList@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->ChangeSelection();
}

// Symbol: ?OnSelchangeViewType@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->ChangeView();
}

// Symbol: ?OnUpdateNewShortcutKey@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    KeyboardDialog* self) {
    if (self) self->UpdateShortcut();
}
