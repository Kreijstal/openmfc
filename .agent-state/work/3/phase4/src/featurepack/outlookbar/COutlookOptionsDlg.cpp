// COutlookOptionsDlg, the "Navigation Pane Options" dialog of an outlook bar:
// a list with the pages, in which the user hides, shows and moves them.
#define OPENMFC_APPCORE_IMPL

#include "OutlookBar.h"
#include "detail/CMFCOutlookBarTabCtrlSupport.h"
#include "detail/CMFCToolBarsListCheckBox.h"
#include "detail/FeatureDialogTemplate.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <new>
#include <vector>

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_COutlookOptionsDlg__KAPEBUAFX_MSGMAP__XZ();
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd*, int);
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd*, unsigned long, unsigned long, unsigned int);
extern "C" int MS_ABI impl__SetTabsOrder_CMFCBaseTabCtrl__QEAAHAEBV__CArray_HH___Z(CMFCBaseTabCtrl*, const CArray<int, int>&);
extern "C" void MS_ABI impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(CBaseTabbedPane*);

namespace {

// IDs of afxribbonres.h
constexpr UINT optionsDialog = 17004;   // IDD_AFXBARRES_OUTLOOKBAR_OPTIONS
constexpr int resetButton = 16613;      // IDC_AFXBARRES_RESET
constexpr int pageList = 16923;         // IDC_AFXBARRES_LIST
constexpr int moveUpButton = 17025;     // IDC_AFXBARRES_MOVEUP
constexpr int moveDownButton = 17026;   // IDC_AFXBARRES_MOVEDOWN

// Used when the program does not have the dialog among its resources.
const openmfc::detail::FeatureDialogTemplate& OptionsTemplate() {
    static const auto form = [] {
        openmfc::detail::FeatureDialogTemplate dialog(L"Navigation Pane Options", 215, 137, WS_POPUP | WS_CAPTION | DS_MODALFRAME);
        dialog.Add(WORD(-1), L"STATIC", L"Display &buttons in this order", 7, 7, 160, 8);
        dialog.Add(pageList, L"LISTBOX", L"", 12, 21, 135, 87,
                   LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_USETABSTOPS | LBS_NOINTEGRALHEIGHT |
                   WS_BORDER | WS_VSCROLL | WS_TABSTOP);
        dialog.Add(moveUpButton, L"BUTTON", L"Move &Up", 158, 20, 50, 14, WS_TABSTOP);
        dialog.Add(moveDownButton, L"BUTTON", L"Move &Down", 158, 40, 50, 14, WS_TABSTOP);
        dialog.Add(resetButton, L"BUTTON", L"&Reset", 158, 60, 50, 14, WS_TABSTOP);
        dialog.Add(IDOK, L"BUTTON", L"OK", 102, 115, 50, 15, BS_DEFPUSHBUTTON | WS_TABSTOP);
        dialog.Add(IDCANCEL, L"BUTTON", L"Cancel", 158, 115, 50, 15, WS_TABSTOP);
        return dialog;
    }();
    return form;
}

struct TabbedPaneOrder : CBaseTabbedPane {
    // The IDs of the tabs in the order that they had at first.
    static const CArray<int, int>& Default(CBaseTabbedPane& pane) {
        static_assert(sizeof(pane.*(&TabbedPaneOrder::_defaultTabOrderStorage)) == sizeof(CArray<int, int>));
        auto& order = reinterpret_cast<const CArray<int, int>&>(pane.*(&TabbedPaneOrder::_defaultTabOrderStorage));
        if (order.GetSize() == 0) impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(&pane);
        return order;
    }
};

class OptionsDialog final : public CDialog {
public:
    explicit OptionsDialog(CMFCBaseTabCtrl* tabs) : CDialog(optionsDialog, tabs), m_tabs(tabs) {
        OptionsTemplate().Fallback(*this);
    }
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_COutlookOptionsDlg__KAPEBUAFX_MSGMAP__XZ();
    }
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void OnOK() override;

    void OnSelchange();
    void OnDblclkList();
    void OnReset();
    void MoveItem(BOOL up);

private:
    CBaseTabbedPane* ParentBar() const;
    void Select(int item) {
        m_list.SetCurSel(item);
        OnSelchange();
    }
    int InsertItem(int position, LPCWSTR text, int tab, BOOL checked);
    void AppendTab(int tab, BOOL checked);

    CButton m_moveUp;
    CButton m_moveDown;
    CButton m_reset;
    CMFCToolBarsListCheckBox m_list;
    CMFCBaseTabCtrl* m_tabs;
};

OptionsDialog* Dialog(void* object) { return static_cast<OptionsDialog*>(object); }

void OptionsDialog::DoDataExchange(CDataExchange* exchange) {
    CDialog::DoDataExchange(exchange);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, moveUpButton, &m_moveUp);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, moveDownButton, &m_moveDown);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, resetButton, &m_reset);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, pageList, &m_list);
}

// Only a bar knows a default order.
CBaseTabbedPane* OptionsDialog::ParentBar() const {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_tabs->m_hWnd)));
    return parent && parent->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)) ? static_cast<CBaseTabbedPane*>(parent) : nullptr;
}

int OptionsDialog::InsertItem(int position, LPCWSTR text, int tab, BOOL checked) {
    const int item = m_list.InsertString(position, text);
    if (item >= 0) {
        m_list.SetItemData(item, tab);
        m_list.SetCheck(item, checked);
    }
    return item;
}

void OptionsDialog::AppendTab(int tab, BOOL checked) {
    CString label;
    m_tabs->GetTabLabel(tab, label);
    InsertItem(-1, label, tab, checked);
}

BOOL OptionsDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    const auto* mainWindow = AfxGetMainWnd();
    if (mainWindow && mainWindow->m_hWnd && ::GetWindowLongW(mainWindow->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL)
        impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(this, 0, WS_EX_LAYOUTRTL, 0);

    for (int tab = 0; tab < m_tabs->GetTabsNum(); ++tab) AppendTab(tab, m_tabs->IsTabVisible(tab));
    impl__EnableWindow_CWnd__QEAAHH_Z(&m_reset, ParentBar() != nullptr);
    Select(0);
    return TRUE;
}

void OptionsDialog::OnSelchange() {
    const int selected = m_list.GetCurSel();
    impl__EnableWindow_CWnd__QEAAHH_Z(&m_moveUp, selected > 0);
    impl__EnableWindow_CWnd__QEAAHH_Z(&m_moveDown, selected >= 0 && selected < m_list.GetCount() - 1);
}

void OptionsDialog::OnDblclkList() {
    const int selected = m_list.GetCurSel();
    if (selected >= 0) m_list.SetCheck(selected, !m_list.GetCheck(selected));
}

void OptionsDialog::MoveItem(BOOL up) {
    const int from = m_list.GetCurSel();
    const int to = up ? from - 1 : from + 1;
    if (from < 0 || to < 0 || to >= m_list.GetCount()) return;
    std::vector<wchar_t> text(m_list.GetTextLen(from) + 1);
    m_list.GetText(from, text.data());
    const int tab = static_cast<int>(m_list.GetItemData(from));
    const int checked = m_list.GetCheck(from);
    m_list.DeleteString(from);
    Select(InsertItem(to, text.data(), tab, checked));
}

// Lists all pages as visible, in the default order. Pages that are newer than
// that order follow.
void OptionsDialog::OnReset() {
    auto* bar = ParentBar();
    if (!bar) return;
    const auto& ids = TabbedPaneOrder::Default(*bar);
    std::vector<int> order;
    for (int i = 0; i < ids.GetSize(); ++i) {
        const int tab = m_tabs->GetTabByID(ids[i]);
        if (tab >= 0) order.push_back(tab);
    }
    for (int tab = 0; tab < m_tabs->GetTabsNum(); ++tab)
        if (std::find(order.begin(), order.end(), tab) == order.end()) order.push_back(tab);

    m_list.ResetContent();
    for (int tab : order) AppendTab(tab, TRUE);
    Select(0);
}

void OptionsDialog::OnOK() {
    CArray<int, int> order;
    for (int item = 0; item < m_list.GetCount(); ++item) {
        const int tab = static_cast<int>(m_list.GetItemData(item));
        const BOOL show = m_list.GetCheck(item) != 0;
        order.Add(tab);
        if ((m_tabs->IsTabVisible(tab) != FALSE) != (show != FALSE)) m_tabs->ShowTab(tab, show, FALSE, FALSE);
    }
    impl__SetTabsOrder_CMFCBaseTabCtrl__QEAAHAEBV__CArray_HH___Z(m_tabs, order);
    m_tabs->RecalcLayout();
    CDialog::OnOK();
}

} // namespace

// Symbol: ??0COutlookOptionsDlg@@QEAA@AEAVCMFCOutlookBarTabCtrl@@@Z
extern "C" void* MS_ABI impl___0COutlookOptionsDlg__QEAA_AEAVCMFCOutlookBarTabCtrl___Z(void* pThis, void* pTabCtrl) {
    return pThis ? ::new(pThis) OptionsDialog(static_cast<CMFCBaseTabCtrl*>(pTabCtrl)) : nullptr;
}

// Symbol: ?DoDataExchange@COutlookOptionsDlg@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_COutlookOptionsDlg__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    if (pThis) Dialog(pThis)->OptionsDialog::DoDataExchange(static_cast<CDataExchange*>(pDX));
}

// Symbol: ?MoveItem@COutlookOptionsDlg@@IEAAXH@Z
extern "C" void MS_ABI impl__MoveItem_COutlookOptionsDlg__IEAAXH_Z(void* pThis, int bMoveUp) {
    if (pThis) Dialog(pThis)->MoveItem(bMoveUp);
}

// Symbol: ?OnDblclkList@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnDblclkList_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->OnDblclkList();
}

// Symbol: ?OnInitDialog@COutlookOptionsDlg@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_COutlookOptionsDlg__MEAAHXZ(void* pThis) {
    return pThis && Dialog(pThis)->OptionsDialog::OnInitDialog();
}

// Symbol: ?OnMoveDown@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnMoveDown_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->MoveItem(FALSE);
}

// Symbol: ?OnMoveUp@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnMoveUp_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->MoveItem(TRUE);
}

// Symbol: ?OnOK@COutlookOptionsDlg@@MEAAXXZ
extern "C" void MS_ABI impl__OnOK_COutlookOptionsDlg__MEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->OptionsDialog::OnOK();
}

// Symbol: ?OnReset@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnReset_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->OnReset();
}

// Symbol: ?OnSelchange@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis) Dialog(pThis)->OnSelchange();
}

INT_PTR OpenMfcShowOutlookOptions(CMFCBaseTabCtrl* parent) {
    OptionsDialog dialog(parent);
    return dialog.DoModal();
}
