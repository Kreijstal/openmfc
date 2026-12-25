// CMFCMousePropertyPage — the commands of double clicks, a page of the customization sheet.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/MouseManager.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <memory>
#include <vector>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMousePropertyPage__SAPEAUCRuntimeClass__XZ();
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCMousePropertyPage__KAPEBUAFX_MSGMAP__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__FillAllCommandsList_CMFCToolBarsCustomizeDialog__UEBAXAEAVCListBox___Z(const void* sheet, CWnd* list);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* name, const wchar_t* type);
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void* exchange, int id, void* control);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* exchange, int id, void* text);

namespace {
// Identifiers of afxribbonres.h
enum : int {
    PageTemplate = 16135,         // IDD_AFXBARRES_PROPPAGE4
    CommandDescription = 16514,   // IDC_AFXBARRES_COMMAND_DESCRIPTION
    ViewList = 16631,             // IDC_AFXBARRES_LIST_VIEWS
    NothingButton = 16632,        // IDC_AFXBARRES_NO_DBLCLIICK
    CommandButton = 16633,        // IDC_AFXBARRES_USE_DBLCLIICK
    CommandList = 16634,          // IDC_AFXBARRES_LIST_OF_COMMANDS
};
constexpr int NoView = -1;

CMouseManager& Manager() {
    auto* manager = AfxMouseManager();
    if (!manager) AfxThrowInvalidArgException();
    return *manager;
}
}

// afxmousepropertypage.h
class CMFCMousePropertyPage : public CPropertyPage {
public:
    CMFCMousePropertyPage() : CPropertyPage(static_cast<UINT>(PageTemplate)) {}
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCMousePropertyPage__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCMousePropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;

    void EnableDblClkControls(BOOL enable);
    BOOL SelectCommand(UINT command);
    void OnNoDblcliick();
    void OnUseDblcliick();
    void OnSelchangeListOfCommands();
    void OnItemchangedListViews(NMHDR* header, LRESULT* result);

private:
    void FillViews();

    int m_iCurrViewId = NoView;
    CImageList m_ViewsImages;
    CListCtrl m_wndListOfViews;
    CListBox m_wndListOfCommands;
    CStatic m_wndCommandDescription;
    CString m_strCommandDescription;
};

void CMFCMousePropertyPage::DoDataExchange(CDataExchange* exchange) {
    CPropertyPage::DoDataExchange(exchange);
    const auto bind = [exchange](int id, CWnd& control) {
        impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, id, &control);
    };
    bind(ViewList, m_wndListOfViews);
    bind(CommandList, m_wndListOfCommands);
    bind(CommandDescription, m_wndCommandDescription);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        exchange, CommandDescription, &m_strCommandDescription);
}

BOOL CMFCMousePropertyPage::OnInitDialog() {
    CPropertyPage::OnInitDialog();
    CWnd* sheet = GetParent();
    if (!sheet || !sheet->IsKindOf(impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ()))
        AfxThrowInvalidArgException();
    // Programs override this function of the sheet.
    openmfc::detail::Virtual<97>(impl__FillAllCommandsList_CMFCToolBarsCustomizeDialog__UEBAXAEAVCListBox___Z)(
        static_cast<const void*>(sheet), static_cast<CWnd*>(&m_wndListOfCommands));
    FillViews();
    return TRUE;
}

void CMFCMousePropertyPage::FillViews() {
    struct View {
        CString name;
        int id;
        int image;
    };
    const auto& manager = Manager();
    const int width = ::GetSystemMetrics(SM_CXSMICON), height = ::GetSystemMetrics(SM_CYSMICON);
    m_ViewsImages.Create(width, height, ILC_COLOR32 | ILC_MASK, 0, 1);

    std::vector<View> views;
    CStringList names;
    manager.GetViewNames(names);
    while (!names.IsEmpty()) {
        const CString name = names.RemoveHead();
        View view{name, manager.GetViewIdByName(name.GetString()), -1};
        if (const UINT iconId = manager.GetViewIconId(view.id)) {
            const wchar_t* resource = MAKEINTRESOURCEW(LOWORD(iconId));
            const auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(resource, RT_GROUP_ICON);
            if (auto icon = static_cast<HICON>(::LoadImageW(module, resource, IMAGE_ICON, width, height, LR_DEFAULTCOLOR))) {
                view.image = m_ViewsImages.Add(icon);
                ::DestroyIcon(icon);
            }
        }
        views.push_back(view);
    }
    std::stable_sort(views.begin(), views.end(), [](const View& a, const View& b) { return a.name.Compare(b.name.GetString()) < 0; });

    const HWND list = m_wndListOfViews.GetSafeHwnd();
    ListView_SetImageList(list, m_ViewsImages.m_hImageList, LVSIL_SMALL);
    RECT client{};
    ::GetClientRect(list, &client);
    LVCOLUMNW column{};
    column.mask = LVCF_WIDTH | LVCF_FMT;
    column.fmt = LVCFMT_LEFT;
    column.cx = client.right;
    ::SendMessageW(list, LVM_INSERTCOLUMNW, 0, reinterpret_cast<LPARAM>(&column));
    for (size_t i = 0; i < views.size(); ++i) {
        LVITEMW item{};
        item.mask = LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE;
        item.iItem = static_cast<int>(i);
        item.pszText = const_cast<LPWSTR>(views[i].name.GetString());
        item.iImage = views[i].image;
        item.lParam = views[i].id;
        ::SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item));
    }
    // A vertical scroll bar may have made the list narrower.
    ::GetClientRect(list, &client);
    ListView_SetColumnWidth(list, 0, client.right);
    // The notification shows the command of the view.
    ListView_SetItemState(list, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

void CMFCMousePropertyPage::EnableDblClkControls(BOOL enable) {
    m_wndListOfCommands.EnableWindow(enable);
    m_wndCommandDescription.EnableWindow(enable);
    if (enable) return;
    m_wndListOfCommands.SetCurSel(-1);
    m_strCommandDescription.Empty();
    UpdateData(FALSE);
}

BOOL CMFCMousePropertyPage::SelectCommand(UINT command) {
    if (auto* frame = GetParentFrame()) frame->GetMessageString(command, m_strCommandDescription);
    UpdateData(FALSE);
    for (int i = 0; i < m_wndListOfCommands.GetCount(); ++i) {
        if (static_cast<UINT>(m_wndListOfCommands.GetItemData(i)) != command) continue;
        m_wndListOfCommands.SetCurSel(i);
        return TRUE;
    }
    return FALSE;
}

void CMFCMousePropertyPage::OnNoDblcliick() {
    EnableDblClkControls(FALSE);
    Manager().SetCommandForDblClk(m_iCurrViewId, 0);
}

// The view has no command until the user chooses one from the list.
void CMFCMousePropertyPage::OnUseDblcliick() {
    EnableDblClkControls(TRUE);
    Manager().SetCommandForDblClk(m_iCurrViewId, 0);
}

void CMFCMousePropertyPage::OnSelchangeListOfCommands() {
    if (m_iCurrViewId == NoView) return;
    const int selected = m_wndListOfCommands.GetCurSel();
    if (selected < 0) return;
    const UINT command = static_cast<UINT>(m_wndListOfCommands.GetItemData(selected));
    Manager().SetCommandForDblClk(m_iCurrViewId, command);
    SelectCommand(command);
}

void CMFCMousePropertyPage::OnItemchangedListViews(NMHDR* header, LRESULT* result) {
    if (!header || !result) AfxThrowInvalidArgException();
    *result = 0;
    if (reinterpret_cast<const NMLISTVIEW*>(header)->uChanged != LVIF_STATE) return;
    const HWND list = m_wndListOfViews.GetSafeHwnd();
    const int selected = ListView_GetNextItem(list, -1, LVNI_SELECTED);
    if (selected < 0) return;
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = selected;
    ::SendMessageW(list, LVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    m_iCurrViewId = static_cast<int>(item.lParam);

    const UINT command = Manager().GetViewDblClickCommand(m_iCurrViewId);
    CheckDlgButton(NothingButton, command ? BST_UNCHECKED : BST_CHECKED);
    CheckDlgButton(CommandButton, command ? BST_CHECKED : BST_UNCHECKED);
    EnableDblClkControls(command != 0);
    if (command) SelectCommand(command);
}

namespace {
CMFCMousePropertyPage& Page(void* object) {
    if (!object) AfxThrowInvalidArgException();
    return *static_cast<CMFCMousePropertyPage*>(object);
}
}

// Symbol: ??0CMFCMousePropertyPage@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCMousePropertyPage__QEAA_XZ(void* pThis) {
    return pThis ? ::new (pThis) CMFCMousePropertyPage : nullptr;
}

// Symbol: ??1CMFCMousePropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCMousePropertyPage__UEAA_XZ(void* pThis) {
    if (pThis) Page(pThis).CMFCMousePropertyPage::~CMFCMousePropertyPage();
}

// Symbol: ?CreateObject@CMFCMousePropertyPage@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCMousePropertyPage__SAPEAVCObject__XZ() {
    return static_cast<CObject*>(new CMFCMousePropertyPage);
}

// Symbol: ?DoDataExchange@CMFCMousePropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCMousePropertyPage__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    Page(pThis).CMFCMousePropertyPage::DoDataExchange(static_cast<CDataExchange*>(pDX));
}

// Symbol: ?EnableDblClkControls@CMFCMousePropertyPage@@IEAAXH@Z
extern "C" void MS_ABI impl__EnableDblClkControls_CMFCMousePropertyPage__IEAAXH_Z(void* pThis, int bEnable) {
    Page(pThis).EnableDblClkControls(bEnable);
}

// Symbol: ?OnNoDblcliick@CMFCMousePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnNoDblcliick_CMFCMousePropertyPage__IEAAXXZ(void* pThis) { Page(pThis).OnNoDblcliick(); }

// Symbol: ?OnUseDblcliick@CMFCMousePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnUseDblcliick_CMFCMousePropertyPage__IEAAXXZ(void* pThis) { Page(pThis).OnUseDblcliick(); }

// Symbol: ?OnSelchangeListOfCommands@CMFCMousePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeListOfCommands_CMFCMousePropertyPage__IEAAXXZ(void* pThis) {
    Page(pThis).OnSelchangeListOfCommands();
}

// Symbol: ?OnItemchangedListViews@CMFCMousePropertyPage@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnItemchangedListViews_CMFCMousePropertyPage__IEAAXPEAUtagNMHDR__PEA_J_Z(void* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    Page(pThis).OnItemchangedListViews(pNMHDR, pResult);
}

// Symbol: ?SelectCommand@CMFCMousePropertyPage@@IEAAHI@Z
extern "C" int MS_ABI impl__SelectCommand_CMFCMousePropertyPage__IEAAHI_Z(void* pThis, unsigned int uiCmd) {
    return Page(pThis).SelectCommand(uiCmd);
}

// Symbol: ?OnInitDialog@CMFCMousePropertyPage@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCMousePropertyPage__MEAAHXZ(void* pThis) {
    return Page(pThis).CMFCMousePropertyPage::OnInitDialog();
}
