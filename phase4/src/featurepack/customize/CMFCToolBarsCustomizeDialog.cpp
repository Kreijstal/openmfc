// CMFCToolBarsCustomizeDialog — the modeless sheet that customizes toolbars, menus,
// keys, mouse and tools of a frame window. It owns one button for every command of
// every category, and a further list with all commands.
#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCImageEditorSupport.h"
#include "detail/CMFCToolBarsListPropertyPage.h"
#include "detail/CPlexSupport.h"
#include "detail/ClassTables.h"
#include "detail/FrameImplSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/SdkVirtualCall.h"
#include "detail/ToolsPropertyPage.h"
#include "detail/VirtualCall.h"

#include <cstddef>
#include <cstring>
#include <cwchar>
#include <memory>
#include <new>

extern "C" void MS_ABI impl__OnClose_CPropertySheet__IEAAXXZ(CPropertySheet*);
extern "C" LRESULT MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, unsigned __int64, unsigned __int64);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
extern "C" UINT MS_ABI impl____HashKey_PEB_W__YAIPEB_W_Z(const wchar_t*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" BOOL MS_ABI impl__SetCustomizeMode_CMFCToolBar__SAHH_Z(BOOL);
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXIII_Z(CMFCButton*, UINT, UINT, UINT);
extern "C" int MS_ABI impl__GetMenuStringW_CMenu__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__I_Z(const CMenu*, UINT, CString&, UINT);
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp*);
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(const CWinApp*, void**);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ();

extern "C" void* MS_ABI impl___0CMFCToolBarsCommandsPropertyPage__QEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCToolBarsKeyboardPropertyPage__QEAA_PEAVCFrameWnd__H_Z(void*, void*, int);
extern "C" void* MS_ABI impl___0CMFCToolBarsMenuPropertyPage__QEAA_PEAVCFrameWnd__H_Z(void*, void*, int);
extern "C" void* MS_ABI impl___0CMFCMousePropertyPage__QEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCToolBarsToolsPropertyPage__QEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCToolBarsOptionsPropertyPage__QEAA_H_Z(void*, int);
extern "C" void MS_ABI impl__SetAllCategory_CMFCToolBarsCommandsPropertyPage__QEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl__SetAllCategory_CMFCToolBarsKeyboardPropertyPage__QEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl__SetUserCategory_CMFCToolBarsCommandsPropertyPage__QEAAXPEB_W_Z(void*, const wchar_t*);

extern "C" UINT impl__AFX_WM_CUSTOMIZEHELP__3IA;
extern "C" UINT impl__AFX_WM_CUSTOMIZETOOLBAR__3IA;
extern "C" void* impl__afxKeyboardManager__3PEAVCKeyboardManager__EA;
extern "C" CList<UINT, UINT> impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A;
extern "C" void* OpenMfcGetAfxMouseManager();

// The sheet that has a window, or null.
extern "C" void* OpenMFC_g_pWndCustomize = nullptr;

namespace {
using openmfc::detail::customize::UserTools;

enum : UINT {
    // AFX_CUSTOMIZE_ flags
    FlagTextLabels = 0x02, FlagNoHelp = 0x08, FlagContextHelp = 0x10, FlagNoTools = 0x20, FlagMenuAmpersands = 0x40,
    // strings and bitmaps of the library
    IdsCaption = 16103, IdsClose = 16105, IdsAllCommands = 16110, IdsNewMenu = 16014,
    IdbHelp = 16131, IdbHelp32 = 17067
};
constexpr UINT SubmenuId = UINT(-1);
constexpr UINT ToolbarResource = 241;
constexpr int SheetMargin = 8;

CString ResourceText(UINT id) {
    CString text;
    if (!text.LoadStringW(id)) AfxThrowInvalidArgException();
    return text;
}

// The map of the public headers from the name of a category to its buttons.
class CategoryMap : public CObject {
public:
    ~CategoryMap() override {
        delete[] m_table;
        if (m_blocks) impl__FreeDataChain_CPlex__QEAAXXZ(m_blocks);
    }

    CObList* Find(const wchar_t* name) const {
        Entry* const* link = m_table ? Link(name) : nullptr;
        return link && *link ? (*link)->buttons : nullptr;
    }

    // The name must be new.
    void Add(const wchar_t* name, CObList* buttons) {
        if (!m_table) m_table = new Entry*[m_tableSize]();
        if (!m_free) Grow();
        Entry* entry = m_free;
        m_free = entry->next;
        ::new (entry) Entry{name, buttons, nullptr, impl____HashKey_PEB_W__YAIPEB_W_Z(name)};
        Entry*& bucket = m_table[entry->hash % m_tableSize];
        entry->next = bucket;
        bucket = entry;
        ++m_count;
    }

    void Remove(const wchar_t* name) {
        Entry** link = m_table ? Link(name) : nullptr;
        if (!link || !*link) return;
        Entry* entry = *link;
        *link = entry->next;
        Release(entry);
    }

    void Clear() {
        ForEach([this](CObList* buttons) {
            while (!buttons->IsEmpty()) delete buttons->RemoveHead();
            delete buttons;
        });
        for (UINT i = 0; m_table && i < m_tableSize; ++i) {
            while (Entry* entry = m_table[i]) {
                m_table[i] = entry->next;
                Release(entry);
            }
        }
    }

    template<class Visitor>
    void ForEach(Visitor visit) const {
        for (UINT i = 0; m_table && i < m_tableSize; ++i)
            for (Entry* entry = m_table[i]; entry; entry = entry->next) visit(entry->buttons);
    }

private:
    struct Entry {
        CString name;
        CObList* buttons;
        Entry* next;
        UINT hash;
    };
    static_assert(sizeof(Entry) == 32);

    // The pointer that refers to the entry, or the null pointer at the end of its bucket.
    Entry** Link(const wchar_t* name) const {
        const UINT hash = impl____HashKey_PEB_W__YAIPEB_W_Z(name);
        Entry** link = &m_table[hash % m_tableSize];
        while (*link && ((*link)->hash != hash || std::wcscmp((*link)->name.GetString(), name))) link = &(*link)->next;
        return link;
    }
    void Grow() {
        CPlex* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m_blocks, m_blockSize, sizeof(Entry));
        auto* entries = static_cast<Entry*>(block->data());
        for (INT_PTR i = m_blockSize; i--; m_free = &entries[i]) entries[i].next = m_free;
    }
    void Release(Entry* entry) {
        entry->~Entry();
        entry->next = m_free;
        m_free = entry;
        --m_count;
    }

    Entry** m_table = nullptr;
    UINT m_tableSize = 17;
    INT_PTR m_count = 0;
    Entry* m_free = nullptr;
    CPlex* m_blocks = nullptr;
    INT_PTR m_blockSize = 10;
};
static_assert(sizeof(CategoryMap) == 56);

CMFCToolBarButton* NextButton(const CObList& buttons, CObList::POSITION& position) {
    return static_cast<CMFCToolBarButton*>(buttons.GetNext(position));
}

// A property page that only its exported constructor can build.
template<class Constructor, class... Arguments>
CPropertyPage* NewPage(std::size_t size, Constructor construct, Arguments... arguments) {
    void* memory = std::memset(::operator new(size), 0, size);
    try {
        return static_cast<CPropertyPage*>(construct(memory, arguments...));
    } catch (...) {
        ::operator delete(memory);
        throw;
    }
}

void* FrameState(CFrameWnd* frame) {
    return openmfc::detail::FindTearOffFrameImpl(frame);
}

HMENU DefaultMenu(CFrameWnd* frame) {
    if (HMENU menu = frame->m_retailPrefix.m_hMenuDefault) return menu;
    void* state = FrameState(frame);
    CMFCMenuBar* bar = state ? openmfc::detail::frame::GetMenuBar(state) : nullptr;
    return bar ? openmfc::detail::frame::DefaultMenu(bar) : nullptr;
}

// The windows of a frame that stay usable during customization.
bool HoldsToolbars(const CWnd& window) {
    return window.IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ||
        window.IsKindOf(impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ()) ||
        window.IsKindOf(impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ()) ||
        window.IsKindOf(impl__GetThisClass_CDockBar__SAPEAUCRuntimeClass__XZ()) ||
        window.IsKindOf(impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ());
}

// "Save as type\tCtrl+S" becomes "SaveAsType"; the first letter stays as it is.
CString JoinWords(const CString& text) {
    CString joined;
    bool wordStart = false;
    for (const wchar_t* at = text.GetString(); *at && *at != L'\t'; ++at) {
        if (*at == L' ') {
            wordStart = true;
            continue;
        }
        wchar_t letter[] = {*at, 0};
        if (wordStart) ::CharUpperW(letter);
        joined += letter;
        wordStart = false;
    }
    return joined;
}

CString CommandTip(UINT id) {
    CString text;
    if (!text.LoadStringW(id)) return CString();
    const int line = text.Find(L'\n');
    return line < 0 ? CString() : text.Mid(line + 1);
}

int HelpBitmap() {
    HDC screen = ::GetDC(nullptr);
    const int depth = ::GetDeviceCaps(screen, BITSPIXEL) * ::GetDeviceCaps(screen, PLANES);
    ::ReleaseDC(nullptr, screen);
    return depth > 8 ? IdbHelp32 : IdbHelp;
}

struct WaitCursor {
    WaitCursor() { Change(1); }
    ~WaitCursor() { Change(-1); }
    static void Change(int code) {
        if (CWinApp* app = AfxGetApp()) app->DoWaitCursor(code);
    }
};

// Members in the order of the public header. The complete virtual table comes from
// ClassTableData.cpp, so virtual functions of the class are exports and not declared here.
class CustomizeSheet : public CPropertySheet {
public:
    using PageClasses = CList<CRuntimeClass*, CRuntimeClass*>;

    CustomizeSheet(CFrameWnd* frame, BOOL fromMenus, UINT flags, const PageClasses* pages);
    ~CustomizeSheet() override;

    void AddButton(const wchar_t* category, const CMFCToolBarButton& button, int before = -1);
    int RemoveButton(const wchar_t* category, UINT id);
    void ReplaceButton(UINT id, const CMFCToolBarButton& button);
    BOOL AddToolBar(const wchar_t* category, UINT resource);
    void AddMenuCommands(const CMenu* menu, BOOL popups, const wchar_t* category = nullptr, const wchar_t* path = nullptr);
    void AddUserTools(const wchar_t* category);
    void AddFrameMenus();
    BOOL RenameCategory(const wchar_t* from, const wchar_t* to);

    template<class Visitor>
    void ForEachCategory(BOOL withEmpty, Visitor visit) const;

    void SetFrameMode(BOOL customize);
    void SendHelp();
    bool AcceptTools();
    void ShowHelpButton(CWnd& standard, int top);

    CategoryMap m_ButtonsByCategory;
    CStringList m_strCategoriesList;
    CPropertyPage* m_pCustomizePage = nullptr;
    CMFCToolBarsListPropertyPage* m_pToolbarsPage = nullptr;
    CPropertyPage* m_pKeyboardPage = nullptr;
    CPropertyPage* m_pMenuPage = nullptr;
    CPropertyPage* m_pMousePage = nullptr;
    CPropertyPage* m_pOptionsPage = nullptr;
    CPropertyPage* m_pToolsPage = nullptr;
    CList<CPropertyPage*, CPropertyPage*> m_listCustomPages;
    CString m_strAllCommands;
    CFrameWnd* m_pParentFrame;
    BOOL m_bAutoSetFromMenus;
    UINT m_uiFlags;
    BOOL m_bSaveMenuAmps;
    CMFCButton m_btnHelp;
    UINT m_nPaneMenuEntryID = 0;

private:
    // Leaves a complete object, so that the destructor cleans up when adding pages fails.
    CustomizeSheet(CFrameWnd* frame, BOOL fromMenus, UINT flags);
    void AddPages(const PageClasses* custom);
    CString CommandText(const CMFCToolBarButton& button) const;
};
static_assert(offsetof(CustomizeSheet, m_ButtonsByCategory) == 0x190);
static_assert(offsetof(CustomizeSheet, m_strCategoriesList) == 0x1c8);
static_assert(offsetof(CustomizeSheet, m_pCustomizePage) == 0x200);
static_assert(offsetof(CustomizeSheet, m_pToolsPage) == 0x230);
static_assert(offsetof(CustomizeSheet, m_listCustomPages) == 0x238);
static_assert(offsetof(CustomizeSheet, m_strAllCommands) == 0x270);
static_assert(offsetof(CustomizeSheet, m_uiFlags) == 0x284);
static_assert(offsetof(CustomizeSheet, m_btnHelp) == 0x290);
static_assert(offsetof(CustomizeSheet, m_nPaneMenuEntryID) == 0xdb0);
static_assert(sizeof(CustomizeSheet) == 0xdb8);

CustomizeSheet::CustomizeSheet(CFrameWnd* frame, BOOL fromMenus, UINT flags)
    : CPropertySheet(L"", frame), m_strAllCommands(ResourceText(IdsAllCommands)), m_pParentFrame(frame),
      m_bAutoSetFromMenus(fromMenus), m_uiFlags(flags), m_bSaveMenuAmps((flags & FlagMenuAmpersands) != 0) {}

CustomizeSheet::CustomizeSheet(CFrameWnd* frame, BOOL fromMenus, UINT flags, const PageClasses* pages)
    : CustomizeSheet(frame, fromMenus, flags) {
    if (!frame) AfxThrowInvalidArgException();
    if (void* state = FrameState(frame)) m_nPaneMenuEntryID = openmfc::detail::frame::GetPaneMenuID(state);
    AddPages(pages);
    SetTitle(ResourceText(IdsCaption).GetString());
    if (fromMenus) AddFrameMenus();
    const CString newMenu = ResourceText(IdsNewMenu);
    AddButton(newMenu.GetString(), CMFCToolBarMenuButton(0, nullptr, -1, newMenu.GetString()));
}

CustomizeSheet::~CustomizeSheet() {
    m_ButtonsByCategory.Clear();
    CPropertyPage* pages[] = {m_pCustomizePage, m_pToolbarsPage, m_pKeyboardPage, m_pMenuPage,
                              m_pMousePage, m_pOptionsPage, m_pToolsPage};
    for (CPropertyPage* page : pages) delete page;
    while (!m_listCustomPages.IsEmpty()) delete m_listCustomPages.RemoveHead();
}

void CustomizeSheet::AddPages(const PageClasses* custom) {
    void* state = FrameState(m_pParentFrame);
    m_pCustomizePage = NewPage(0x350, impl___0CMFCToolBarsCommandsPropertyPage__QEAA_XZ);
    m_pToolbarsPage = new CMFCToolBarsListPropertyPage(m_pParentFrame);
    m_pKeyboardPage = NewPage(0x9f8, impl___0CMFCToolBarsKeyboardPropertyPage__QEAA_PEAVCFrameWnd__H_Z,
                              m_pParentFrame, m_bAutoSetFromMenus);
    m_pMenuPage = NewPage(0xac0, impl___0CMFCToolBarsMenuPropertyPage__QEAA_PEAVCFrameWnd__H_Z,
                          m_pParentFrame, m_bAutoSetFromMenus);
    m_pMousePage = NewPage(0x430, impl___0CMFCMousePropertyPage__QEAA_XZ);
    m_pOptionsPage = NewPage(0x7c8, impl___0CMFCToolBarsOptionsPropertyPage__QEAA_H_Z,
                             state && openmfc::detail::frame::GetMenuBar(state) != nullptr);
    if (!(m_uiFlags & FlagNoTools))
        m_pToolsPage = NewPage(sizeof(openmfc::detail::customize::ToolsPage), impl___0CMFCToolBarsToolsPropertyPage__QEAA_XZ);
    impl__SetAllCategory_CMFCToolBarsCommandsPropertyPage__QEAAXPEB_W_Z(m_pCustomizePage, m_strAllCommands.GetString());
    impl__SetAllCategory_CMFCToolBarsKeyboardPropertyPage__QEAAXPEB_W_Z(m_pKeyboardPage, m_strAllCommands.GetString());

    AddPage(m_pCustomizePage);
    AddPage(m_pToolbarsPage);
    if (m_pToolsPage && UserTools()) AddPage(m_pToolsPage);
    if (impl__afxKeyboardManager__3PEAVCKeyboardManager__EA && m_pParentFrame->m_hAccelTable) AddPage(m_pKeyboardPage);
    if (CWinAppEx::m_pContextMenuManager) AddPage(m_pMenuPage);
    if (OpenMfcGetAfxMouseManager()) AddPage(m_pMousePage);
    if (custom) {
        for (auto position = custom->GetHeadPosition(); position.pNode;) {
            CRuntimeClass* type = custom->GetNext(position);
            std::unique_ptr<CObject> page(type ? type->CreateObject() : nullptr);
            if (!page || !page->IsKindOf(RUNTIME_CLASS(CPropertyPage))) AfxThrowInvalidArgException();
            m_listCustomPages.AddTail(static_cast<CPropertyPage*>(page.get()));
            AddPage(static_cast<CPropertyPage*>(page.release()));
        }
    }
    AddPage(m_pOptionsPage);
}

// The name of a command in the lists. Empty if there is nothing to show.
CString CustomizeSheet::CommandText(const CMFCToolBarButton& button) const {
    const auto* tools = UserTools();
    CString text = button.m_strText;
    if (tools && tools->IsUserToolCmd(button.m_nID)) {
        const CUserTool* tool = tools->FindTool(button.m_nID);
        if (!tool) return CString();
        text = tool->m_strLabel;
    }
    text.TrimLeft();
    text.TrimRight();
    if (text.IsEmpty()) return CommandTip(button.m_nID);
    const int shortcut = text.Find(L'\t');
    if (shortcut >= 0) text = text.Left(shortcut);
    if (!m_bSaveMenuAmps) text.Remove(L'&');
    return text;
}

void CustomizeSheet::AddButton(const wchar_t* category, const CMFCToolBarButton& button, int before) {
    if (!category) AfxThrowInvalidArgException();
    const UINT id = button.m_nID;
    const auto* tools = UserTools();
    // CMFCToolBarButton::IsEditable does not know about the entry for the user tools.
    if (!button.IsEditable() || (tools && tools->GetToolsEntryCmd() == id)) return;
    if (impl__m_lstUnpermittedCommands_CMFCToolBar__1V__CList_II__A.Find(id).pNode) return;
    if (id && id == m_nPaneMenuEntryID) return;

    CObList* buttons = m_ButtonsByCategory.Find(category);
    if (buttons) {
        for (auto position = buttons->GetHeadPosition(); position.pNode;) {
            const auto* other = NextButton(*buttons, position);
            // Submenus share an ID.
            if (other->m_nID == id && (id != SubmenuId || other->m_strText == button.m_strText)) return;
        }
    }
    const CString text = CommandText(button);
    if (text.IsEmpty()) return;

    if (!buttons) {
        auto created = std::make_unique<CObList>();
        m_ButtonsByCategory.Add(category, created.get());
        buttons = created.release();
        if (m_strAllCommands != category) m_strCategoriesList.AddTail(category);
    }
    std::unique_ptr<CObject> object(button.GetRuntimeClass()->CreateObject());
    if (!object) AfxThrowInvalidArgException();
    auto* copy = static_cast<CMFCToolBarButton*>(object.get());
    copy->CopyFrom(button);
    copy->m_strText = text;
    if (tools && tools->IsUserToolCmd(id)) copy->SetImage(0);
    const auto position = before >= 0 ? buttons->FindIndex(before) : CObList::POSITION();
    if (position.pNode) buttons->InsertBefore(position, copy);
    else buttons->AddTail(copy);
    object.release();

    if (m_strAllCommands != category) AddButton(m_strAllCommands.GetString(), button);
    copy->OnAddToCustomizePage();
}

int CustomizeSheet::RemoveButton(const wchar_t* category, UINT id) {
    if (!category) AfxThrowInvalidArgException();
    CObList* buttons = m_ButtonsByCategory.Find(category);
    if (!buttons) return -1;
    int index = 0;
    for (auto position = buttons->GetHeadPosition(); position.pNode; ++index) {
        const auto current = position;
        auto* button = NextButton(*buttons, position);
        if (button->m_nID != id) continue;
        buttons->RemoveAt(current);
        delete button;
        return index;
    }
    return -1;
}

void CustomizeSheet::ReplaceButton(UINT id, const CMFCToolBarButton& button) {
    m_ButtonsByCategory.ForEach([&](CObList* buttons) {
        for (auto position = buttons->GetHeadPosition(); position.pNode;) {
            const auto current = position;
            auto* old = NextButton(*buttons, position);
            if (old->m_nID != id) continue;
            std::unique_ptr<CObject> object(button.GetRuntimeClass()->CreateObject());
            if (!object) AfxThrowInvalidArgException();
            auto* copy = static_cast<CMFCToolBarButton*>(object.get());
            copy->CopyFrom(button);
            if (copy->m_strText.IsEmpty()) copy->m_strText = old->m_strText;
            buttons->SetAt(current, object.release());
            delete old;
        }
    });
}

BOOL CustomizeSheet::AddToolBar(const wchar_t* category, UINT resource) {
    struct Data {
        WORD version, width, height, count;
        WORD items[1];
    };
    const wchar_t* name = MAKEINTRESOURCEW(resource);
    const wchar_t* type = MAKEINTRESOURCEW(ToolbarResource);
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, type);
    HRSRC found = ::FindResourceW(module, name, type);
    HGLOBAL loaded = found ? ::LoadResource(module, found) : nullptr;
    const auto* data = loaded ? static_cast<const Data*>(::LockResource(loaded)) : nullptr;
    const DWORD size = data ? ::SizeofResource(module, found) : 0;
    if (size < offsetof(Data, items)) return FALSE;
    const DWORD available = (size - offsetof(Data, items)) / sizeof(WORD);
    for (DWORD i = 0; i < data->count && i < available; ++i)
        if (data->items[i]) AddButton(category, CMFCToolBarButton(data->items[i], -1));
    return TRUE;
}

// Without automatic categories, the commands of submenus only join the list of all commands.
void CustomizeSheet::AddMenuCommands(const CMenu* menu, BOOL popups, const wchar_t* category, const wchar_t* path) {
    if (!menu) AfxThrowInvalidArgException();
    const auto* tools = UserTools();
    const int count = ::GetMenuItemCount(menu->m_hMenu);
    for (int i = 0; i < count; ++i) {
        const UINT id = ::GetMenuItemID(menu->m_hMenu, i);
        CString text;
        impl__GetMenuStringW_CMenu__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__I_Z(menu, i, text, MF_BYPOSITION);
        if (id == SubmenuId) {
            const HMENU handle = ::GetSubMenu(menu->m_hMenu, i);
            if (!handle) continue;
            const CMenu* submenu = CMenu::FromHandle(handle);
            if (!m_bAutoSetFromMenus) {
                AddMenuCommands(submenu, FALSE);
                continue;
            }
            const UINT tearOff = openmfc::detail::DecodeTearOffTitle(text);
            CString plain = text;
            plain.Remove(L'&');
            const CString& name = m_bSaveMenuAmps ? text : plain;
            const CString target = category ? category : plain.GetString();
            if (popups) {
                CMFCToolBarMenuButton button(SubmenuId, handle, -1, name.GetString());
                button.SetTearOff(tearOff);
                AddButton(target.GetString(), button);
            }
            const CString below = CString(path ? path : L"") + name;
            AddMenuCommands(submenu, popups, target.GetString(), below.GetString());
        } else if (tools && tools->GetToolsEntryCmd() == id) {
            if (category) AddUserTools(category);
        } else if (id) {
            if (!m_bSaveMenuAmps) text.Remove(L'&');
            CMFCToolBarButton button(id, -1, text.GetString());
            if (path) button.m_strTextCustom = JoinWords(path + text);
            AddButton(category ? category : m_strAllCommands.GetString(), button);
        }
    }
}

void CustomizeSheet::AddUserTools(const wchar_t* category) {
    if (!category) AfxThrowInvalidArgException();
    const auto* tools = UserTools();
    if (!tools) return;
    const CObList& items = tools->GetUserTools();
    for (auto position = items.GetHeadPosition(); position.pNode;) {
        const auto* tool = static_cast<const CUserTool*>(items.GetNext(position));
        AddButton(category, CMFCToolBarButton(tool->GetCommandId(), 0, tool->m_strLabel.GetString()));
    }
}

void CustomizeSheet::AddFrameMenus() {
    if (CWinApp* app = AfxGetApp()) {
        for (void* position = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app); position;) {
            CDocTemplate* item = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(app, &position);
            if (!item || !item->IsKindOf(RUNTIME_CLASS(CMultiDocTemplate))) continue;
            HMENU menu = static_cast<CMultiDocTemplate*>(item)->m_hMenuShared;
            if (menu) AddMenuCommands(CMenu::FromHandle(menu), FALSE);
        }
    }
    if (HMENU menu = DefaultMenu(m_pParentFrame)) AddMenuCommands(CMenu::FromHandle(menu), FALSE);
}

BOOL CustomizeSheet::RenameCategory(const wchar_t* from, const wchar_t* to) {
    if (!from || !to) AfxThrowInvalidArgException();
    const auto position = m_strCategoriesList.Find(from);
    CObList* buttons = m_ButtonsByCategory.Find(from);
    if (!position.pNode || !buttons || m_ButtonsByCategory.Find(to)) return FALSE;
    const CString name = to;
    m_ButtonsByCategory.Add(name.GetString(), buttons);
    m_ButtonsByCategory.Remove(from);
    m_strCategoriesList.SetAt(position, name);
    return TRUE;
}

// Visits the categories in the order of their creation, and all commands at the end.
template<class Visitor>
void CustomizeSheet::ForEachCategory(BOOL withEmpty, Visitor visit) const {
    const auto offer = [&](const CString& name) {
        CObList* buttons = m_ButtonsByCategory.Find(name.GetString());
        if (!buttons) return;
        bool commands = withEmpty != FALSE;
        for (auto position = buttons->GetHeadPosition(); !commands && position.pNode;) {
            const UINT id = NextButton(*buttons, position)->m_nID;
            commands = id && id != SubmenuId;
        }
        if (commands) visit(name, buttons);
    };
    for (auto position = m_strCategoriesList.GetHeadPosition(); position.pNode;) offer(m_strCategoriesList.GetNext(position));
    if (CObList* buttons = m_ButtonsByCategory.Find(m_strAllCommands.GetString())) visit(m_strAllCommands, buttons);
}

void CustomizeSheet::SetFrameMode(BOOL customize) {
    const WaitCursor wait;
    if (HWND frame = m_pParentFrame->m_hWnd) {
        for (HWND child = ::GetWindow(frame, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT))
            if (!HoldsToolbars(*CWnd::FromHandle(child))) ::EnableWindow(child, !customize);
    }
    impl__SetCustomizeMode_CMFCToolBar__SAHH_Z(customize);
    if (m_pParentFrame->m_hWnd) ::SendMessageW(m_pParentFrame->m_hWnd, impl__AFX_WM_CUSTOMIZETOOLBAR__3IA, customize, 0);
}

void CustomizeSheet::SendHelp() {
    if (m_pParentFrame->m_hWnd)
        ::SendMessageW(m_pParentFrame->m_hWnd, impl__AFX_WM_CUSTOMIZEHELP__3IA, GetActiveIndex(), reinterpret_cast<LPARAM>(this));
}

// Asks the program whether the sheet may close with the tools as they are.
bool CustomizeSheet::AcceptTools() {
    constexpr std::size_t CheckToolsValidity = 101;
    const auto* tools = UserTools();
    if (!tools || !m_pToolsPage) return true;
    if (openmfc::detail::sdk::CallVirtual<BOOL>(this, CheckToolsValidity, &tools->GetUserTools())) return true;
    if (GetActivePage() != m_pToolsPage) SetActivePage(m_pToolsPage);
    return false;
}

void CustomizeSheet::ShowHelpButton(CWnd& standard, int top) {
    m_btnHelp.SubclassWindow(standard.m_hWnd);
    ::ShowWindow(m_btnHelp.m_hWnd, SW_SHOW);
    ::EnableWindow(m_btnHelp.m_hWnd, TRUE);
    ::SetWindowTextW(m_btnHelp.m_hWnd, L"");
    impl__SetImage_CMFCButton__QEAAXIII_Z(&m_btnHelp, HelpBitmap(), 0, 0);
    const CSize size = m_btnHelp.SizeToContent(TRUE);
    ::SetWindowPos(m_btnHelp.m_hWnd, nullptr, SheetMargin, top, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
}

CustomizeSheet* Self(void* sheet) { return static_cast<CustomizeSheet*>(sheet); }
const CustomizeSheet* Self(const void* sheet) { return static_cast<const CustomizeSheet*>(sheet); }
const CMFCToolBarButton& Button(const void* button) { return *static_cast<const CMFCToolBarButton*>(button); }
} // namespace

// Symbol: ??0CMFCToolBarsCustomizeDialog@@QEAA@PEAVCFrameWnd@@HIPEAV?$CList@PEAUCRuntimeClass@@PEAU1@@@@Z
extern "C" void* MS_ABI impl___0CMFCToolBarsCustomizeDialog__QEAA_PEAVCFrameWnd__HIPEAV__CList_PEAUCRuntimeClass__PEAU1____Z(
    void* pThis, CFrameWnd* pWndParentFrame, int bAutoSetFromMenus, unsigned int uiFlags, void* plistCustomPages) {
    const openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CMFCToolBarsCustomizeDialog);
    return ::new (pThis) CustomizeSheet(pWndParentFrame, bAutoSetFromMenus, uiFlags,
                                        static_cast<const CustomizeSheet::PageClasses*>(plistCustomPages));
}

// Symbol: ??1CMFCToolBarsCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarsCustomizeDialog__UEAA_XZ(void* pThis) {
    Self(pThis)->CustomizeSheet::~CustomizeSheet();
}

// Categories and their buttons

// Symbol: ?AddButton@CMFCToolBarsCustomizeDialog@@QEAAXIAEBVCMFCToolBarButton@@H@Z
extern "C" void MS_ABI impl__AddButton_CMFCToolBarsCustomizeDialog__QEAAXIAEBVCMFCToolBarButton__H_Z(
    void* pThis, unsigned int uiCategoryId, const void* pButton, int iInsertBefore) {
    Self(pThis)->AddButton(ResourceText(uiCategoryId).GetString(), Button(pButton), iInsertBefore);
}

// Symbol: ?AddButton@CMFCToolBarsCustomizeDialog@@QEAAXPEB_WAEBVCMFCToolBarButton@@H@Z
extern "C" void MS_ABI impl__AddButton_CMFCToolBarsCustomizeDialog__QEAAXPEB_WAEBVCMFCToolBarButton__H_Z(
    void* pThis, const wchar_t* lpszCategory, const void* pButtonArg, int iInsertBefore) {
    Self(pThis)->AddButton(lpszCategory, Button(pButtonArg), iInsertBefore);
}

// Symbol: ?RemoveButton@CMFCToolBarsCustomizeDialog@@QEAAHII@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBarsCustomizeDialog__QEAAHII_Z(void* pThis, unsigned int uiCategoryId, unsigned int uiCmdId) {
    return Self(pThis)->RemoveButton(ResourceText(uiCategoryId).GetString(), uiCmdId);
}

// Symbol: ?RemoveButton@CMFCToolBarsCustomizeDialog@@QEAAHPEB_WI@Z
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBarsCustomizeDialog__QEAAHPEB_WI_Z(void* pThis, const wchar_t* lpszCategory, unsigned int uiCmdId) {
    return Self(pThis)->RemoveButton(lpszCategory, uiCmdId);
}

// Symbol: ?ReplaceButton@CMFCToolBarsCustomizeDialog@@QEAAXIAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__ReplaceButton_CMFCToolBarsCustomizeDialog__QEAAXIAEBVCMFCToolBarButton___Z(void* pThis, unsigned int uiCmd, const void* pButtonArg) {
    Self(pThis)->ReplaceButton(uiCmd, Button(pButtonArg));
}

// Symbol: ?RenameCategory@CMFCToolBarsCustomizeDialog@@QEAAHPEB_W0@Z
extern "C" int MS_ABI impl__RenameCategory_CMFCToolBarsCustomizeDialog__QEAAHPEB_W0_Z(void* pThis, const wchar_t* lpszCategoryOld, const wchar_t* lpszCategoryNew) {
    return Self(pThis)->RenameCategory(lpszCategoryOld, lpszCategoryNew);
}

// Symbol: ?SetUserCategory@CMFCToolBarsCustomizeDialog@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SetUserCategory_CMFCToolBarsCustomizeDialog__QEAAHPEB_W_Z(void* pThis, const wchar_t* lpszCategory) {
    if (!lpszCategory) AfxThrowInvalidArgException();
    auto* sheet = Self(pThis);
    if (!sheet->m_ButtonsByCategory.Find(lpszCategory)) return FALSE;
    impl__SetUserCategory_CMFCToolBarsCommandsPropertyPage__QEAAXPEB_W_Z(sheet->m_pCustomizePage, lpszCategory);
    return TRUE;
}

// The window

// Symbol: ?OnCreate@CMFCToolBarsCustomizeDialog@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW*) {
    auto* sheet = Self(pThis);
    if (impl__Default_CWnd__IEAA_JXZ(sheet) == -1) return -1;
    if (sheet->m_uiFlags & FlagContextHelp) CWnd::ModifyStyleEx(sheet->m_hWnd, 0, WS_EX_CONTEXTHELP, 0);
    OpenMFC_g_pWndCustomize = sheet;
    return 0;
}

// Symbol: ?PostNcDestroy@CMFCToolBarsCustomizeDialog@@UEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CMFCToolBarsCustomizeDialog__UEAAXXZ(void* pThis) {
    auto* sheet = Self(pThis);
    sheet->CPropertySheet::PostNcDestroy();
    OpenMFC_g_pWndCustomize = nullptr;
    sheet->SetFrameMode(FALSE);
    delete sheet;
}

// Symbol: ?Create@CMFCToolBarsCustomizeDialog@@UEAAHXZ
extern "C" int MS_ABI impl__Create_CMFCToolBarsCustomizeDialog__UEAAHXZ(void* pThis) {
    auto* sheet = Self(pThis);
    if (!sheet->CPropertySheet::Create(sheet->m_pParentFrame)) return FALSE;
    sheet->SetFrameMode(TRUE);
    return TRUE;
}

// A modeless sheet hides its standard buttons and the space below the pages. Bring both
// back: Cancel as the Close button at the right, and Help as a small button at the left.
// Symbol: ?OnInitDialog@CMFCToolBarsCustomizeDialog@@UEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCToolBarsCustomizeDialog__UEAAHXZ(void* pThis) {
    auto* sheet = Self(pThis);
    const BOOL result = sheet->CPropertySheet::OnInitDialog();
    CWnd* ok = sheet->GetDlgItem(IDOK);
    CWnd* close = sheet->GetDlgItem(IDCANCEL);
    CWnd* help = sheet->GetDlgItem(IDHELP);
    if (!close) return result;

    RECT button, window, client;
    ::GetWindowRect(close->m_hWnd, &button);
    ::MapWindowPoints(nullptr, sheet->m_hWnd, reinterpret_cast<POINT*>(&button), 2);
    ::GetWindowRect(sheet->m_hWnd, &window);
    ::GetClientRect(sheet->m_hWnd, &client);

    ::ShowWindow(close->m_hWnd, SW_SHOW);
    ::EnableWindow(close->m_hWnd, TRUE);
    ::SetWindowPos(sheet->m_hWnd, nullptr, 0, 0, window.right - window.left,
                   window.bottom - window.top + button.bottom - button.top + 2 * SheetMargin,
                   SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    ::SetWindowPos(close->m_hWnd, nullptr, client.right - (button.right - button.left) - SheetMargin, button.top + SheetMargin / 2, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (ok) CWnd::ModifyStyle(ok->m_hWnd, BS_DEFPUSHBUTTON, 0, 0);
    CWnd::ModifyStyle(close->m_hWnd, 0, BS_DEFPUSHBUTTON, 0);
    ::SetWindowTextW(close->m_hWnd, ResourceText(IdsClose).GetString());
    if (help && !(sheet->m_uiFlags & FlagNoHelp)) sheet->ShowHelpButton(*help, button.top);
    return result;
}

// Symbol: ?OnClose@CMFCToolBarsCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMFCToolBarsCustomizeDialog__IEAAXXZ(void* pThis) {
    auto* sheet = Self(pThis);
    if (sheet->AcceptTools()) impl__OnClose_CPropertySheet__IEAAXXZ(sheet);
}

// Symbol: ?OnCommand@CMFCToolBarsCustomizeDialog@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCToolBarsCustomizeDialog__MEAAH_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto* sheet = Self(pThis);
    switch (LOWORD(wParam)) {
    case IDHELP:
        sheet->SendHelp();
        return TRUE;
    case IDCANCEL:
        if (sheet->AcceptTools()) static_cast<CWnd*>(sheet)->DestroyWindow();
        return TRUE;
    }
    return sheet->CPropertySheet::OnCommand(wParam, lParam);
}

// Symbol: ?OnHelpInfo@CMFCToolBarsCustomizeDialog@@IEAAHPEAUtagHELPINFO@@@Z
extern "C" int MS_ABI impl__OnHelpInfo_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagHELPINFO___Z(void* pThis, HELPINFO*) {
    Self(pThis)->SendHelp();
    return TRUE;
}

// Symbol: ?SetFrameCustMode@CMFCToolBarsCustomizeDialog@@IEAAXH@Z
extern "C" void MS_ABI impl__SetFrameCustMode_CMFCToolBarsCustomizeDialog__IEAAXH_Z(void* pThis, int bCustMode) {
    Self(pThis)->SetFrameMode(bCustMode);
}

// Symbol: ?ShowToolBar@CMFCToolBarsCustomizeDialog@@IEAAXPEAVCMFCToolBar@@H@Z
extern "C" void MS_ABI impl__ShowToolBar_CMFCToolBarsCustomizeDialog__IEAAXPEAVCMFCToolBar__H_Z(void* pThis, void* pToolBar, int bShow) {
    Self(pThis)->m_pToolbarsPage->ShowToolBar(static_cast<CMFCToolBar*>(pToolBar), bShow);
}

// Symbol: ?EnableUserDefinedToolbars@CMFCToolBarsCustomizeDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableUserDefinedToolbars_CMFCToolBarsCustomizeDialog__QEAAXH_Z(void* pThis, int bEnable) {
    Self(pThis)->m_pToolbarsPage->m_bUserDefinedToolbars = bEnable;
}

// Commands of menus, toolbars and tools

// Symbol: ?AddToolBar@CMFCToolBarsCustomizeDialog@@QEAAHII@Z
extern "C" int MS_ABI impl__AddToolBar_CMFCToolBarsCustomizeDialog__QEAAHII_Z(void* pThis, unsigned int uiCategoryId, unsigned int uiToolbarResId) {
    return Self(pThis)->AddToolBar(ResourceText(uiCategoryId).GetString(), uiToolbarResId);
}

// Symbol: ?AddToolBar@CMFCToolBarsCustomizeDialog@@QEAAHPEB_WI@Z
extern "C" int MS_ABI impl__AddToolBar_CMFCToolBarsCustomizeDialog__QEAAHPEB_WI_Z(void* pThis, const wchar_t* lpszCategory, unsigned int uiToolbarResId) {
    return Self(pThis)->AddToolBar(lpszCategory, uiToolbarResId);
}

// Symbol: ?AddMenu@CMFCToolBarsCustomizeDialog@@QEAAHI@Z
extern "C" int MS_ABI impl__AddMenu_CMFCToolBarsCustomizeDialog__QEAAHI_Z(void* pThis, unsigned int uiMenuResId) {
    CMenu menu;
    if (!menu.LoadMenu(uiMenuResId)) return FALSE;
    Self(pThis)->AddMenuCommands(&menu, FALSE);
    return TRUE;
}

// Symbol: ?AddMenuCommands@CMFCToolBarsCustomizeDialog@@QEAAXPEBVCMenu@@HPEB_W1@Z
extern "C" void MS_ABI impl__AddMenuCommands_CMFCToolBarsCustomizeDialog__QEAAXPEBVCMenu__HPEB_W1_Z(
    void* pThis, const CMenu* pMenu, int bPopup, const wchar_t* lpszCategory, const wchar_t* lpszMenuPath) {
    Self(pThis)->AddMenuCommands(pMenu, bPopup, lpszCategory, lpszMenuPath);
}

// Symbol: ?AddUserTools@CMFCToolBarsCustomizeDialog@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__AddUserTools_CMFCToolBarsCustomizeDialog__IEAAXPEB_W_Z(void* pThis, const wchar_t* lpszCategory) {
    Self(pThis)->AddUserTools(lpszCategory);
}

// Symbol: ?SetupFromMenus@CMFCToolBarsCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__SetupFromMenus_CMFCToolBarsCustomizeDialog__IEAAXXZ(void* pThis) {
    Self(pThis)->AddFrameMenus();
}

// Contents for the pages

// Symbol: ?FillCategoriesComboBox@CMFCToolBarsCustomizeDialog@@QEBAXAEAVCComboBox@@H@Z
extern "C" void MS_ABI impl__FillCategoriesComboBox_CMFCToolBarsCustomizeDialog__QEBAXAEAVCComboBox__H_Z(const void* pThis, CWnd* pWndCategory, int bAddEmpty) {
    Self(pThis)->ForEachCategory(bAddEmpty, [&](const CString& name, CObList* buttons) {
        const LRESULT item = ::SendMessageW(pWndCategory->m_hWnd, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.GetString()));
        ::SendMessageW(pWndCategory->m_hWnd, CB_SETITEMDATA, item, reinterpret_cast<LPARAM>(buttons));
    });
}

// Symbol: ?FillCategoriesListBox@CMFCToolBarsCustomizeDialog@@QEBAXAEAVCListBox@@H@Z
extern "C" void MS_ABI impl__FillCategoriesListBox_CMFCToolBarsCustomizeDialog__QEBAXAEAVCListBox__H_Z(const void* pThis, CWnd* pWndCategory, int bAddEmpty) {
    Self(pThis)->ForEachCategory(bAddEmpty, [&](const CString& name, CObList* buttons) {
        const LRESULT item = ::SendMessageW(pWndCategory->m_hWnd, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.GetString()));
        ::SendMessageW(pWndCategory->m_hWnd, LB_SETITEMDATA, item, reinterpret_cast<LPARAM>(buttons));
    });
}

// Symbol: ?FillAllCommandsList@CMFCToolBarsCustomizeDialog@@UEBAXAEAVCListBox@@@Z
extern "C" void MS_ABI impl__FillAllCommandsList_CMFCToolBarsCustomizeDialog__UEBAXAEAVCListBox___Z(const void* pThis, CWnd* pWndListOfCommands) {
    const HWND list = pWndListOfCommands->m_hWnd;
    ::SendMessageW(list, LB_RESETCONTENT, 0, 0);
    const auto* sheet = Self(pThis);
    const CObList* buttons = sheet->m_ButtonsByCategory.Find(sheet->m_strAllCommands.GetString());
    if (!buttons) return;
    for (auto position = buttons->GetHeadPosition(); position.pNode;) {
        const auto* button = NextButton(*buttons, position);
        const CString& name = button->m_strTextCustom.IsEmpty() ? button->m_strText : button->m_strTextCustom;
        const LRESULT item = ::SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.GetString()));
        ::SendMessageW(list, LB_SETITEMDATA, item, button->m_nID);
    }
}

// Symbol: ?GetCommandName@CMFCToolBarsCustomizeDialog@@QEBAPEB_WI@Z
extern "C" const wchar_t* MS_ABI impl__GetCommandName_CMFCToolBarsCustomizeDialog__QEBAPEB_WI_Z(const void* pThis, unsigned int uiCmd) {
    const auto* sheet = Self(pThis);
    const CObList* buttons = sheet->m_ButtonsByCategory.Find(sheet->m_strAllCommands.GetString());
    if (!buttons) return nullptr;
    for (auto position = buttons->GetHeadPosition(); position.pNode;) {
        const auto* button = NextButton(*buttons, position);
        if (button->m_nID == uiCmd) return button->m_strText.GetString();
    }
    return nullptr;
}

// Symbol: ?GetCountInCategory@CMFCToolBarsCustomizeDialog@@QEBAHPEB_WAEBVCObList@@@Z
extern "C" int MS_ABI impl__GetCountInCategory_CMFCToolBarsCustomizeDialog__QEBAHPEB_WAEBVCObList___Z(const void*, const wchar_t* lpszItemName, const CObList* pListCommands) {
    int count = 0;
    for (auto position = pListCommands->GetHeadPosition(); position.pNode;)
        count += NextButton(*pListCommands, position)->m_strText == lpszItemName;
    return count;
}

// Symbol: ?OnEditToolbarMenuImage@CMFCToolBarsCustomizeDialog@@UEAAHPEAVCWnd@@AEAVCBitmap@@H@Z
extern "C" int MS_ABI impl__OnEditToolbarMenuImage_CMFCToolBarsCustomizeDialog__UEAAHPEAVCWnd__AEAVCBitmap__H_Z(
    void*, CWnd* parent, CBitmap* bitmap, int bits) {
    CMFCImageEditorDialog editor(bitmap, parent, bits);
    return editor.DoModal() == IDOK;
}

// Edits an image for the toolbar code, which has no sheet when only the properties of a button are open.
BOOL OpenMfcEditToolbarImage(CWnd* parent, CBitmap& bitmap, int bits) {
    return openmfc::detail::Virtual<105>(impl__OnEditToolbarMenuImage_CMFCToolBarsCustomizeDialog__UEAAHPEAVCWnd__AEAVCBitmap__H_Z)(
        OpenMFC_g_pWndCustomize, parent, &bitmap, bits);
}

BOOL OpenMfcCustomizeTextLabels(CWnd* sheet) {
    return sheet && sheet->IsKindOf(impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ()) &&
        (Self(sheet)->m_uiFlags & FlagTextLabels) != 0;
}
UINT OpenMfcCustomizeFlags(CWnd* sheet) {
    return sheet && sheet->IsKindOf(impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ())
        ? Self(sheet)->m_uiFlags : 0;
}
