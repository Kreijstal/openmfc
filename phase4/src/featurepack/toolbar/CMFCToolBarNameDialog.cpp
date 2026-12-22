#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarNameDialog.h"
#include "detail/FeatureDialogTemplate.h"
#include "detail/MessageMapEntries.h"

#define MS_ABI AFXAPI

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void*, int, void*);

namespace {
constexpr WORD NameDialog = 16130;
constexpr WORD ToolbarName = 16516;
const openmfc::detail::FeatureDialogTemplate& NameTemplate() {
    static const auto form = [] {
        openmfc::detail::FeatureDialogTemplate dialog(L"Toolbar Name", 188, 69);
        dialog.Add(WORD(-1), L"STATIC", L"&Toolbar name", 7, 7, 173, 10);
        dialog.Add(ToolbarName, L"EDIT", L"", 7, 20, 173, 14,
                   WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE);
        dialog.Add(IDOK, L"BUTTON", L"OK", 76, 46, 50, 15, WS_TABSTOP | BS_DEFPUSHBUTTON);
        dialog.Add(IDCANCEL, L"BUTTON", L"Cancel", 130, 46, 50, 15, WS_TABSTOP);
        return dialog;
    }();
    return form;
}
}

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarNameDialog, CDialog)
    ON_CONTROL(EN_UPDATE, ToolbarName, &CMFCToolBarNameDialog::OnUpdateToolbarName)
END_MESSAGE_MAP()

CMFCToolBarNameDialog::CMFCToolBarNameDialog(CWnd* parent) : CDialog(NameDialog, parent) {
    NameTemplate().Fallback(*this);
}

void CMFCToolBarNameDialog::DoDataExchange(CDataExchange* exchange) {
    CDialog::DoDataExchange(exchange);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, IDOK, &m_btnOk);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        exchange, ToolbarName, &m_strToolbarName);
}

BOOL CMFCToolBarNameDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    if (auto* main = AfxGetMainWnd(); main && (::GetWindowLongW(main->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL))
        CWnd::ModifyStyleEx(m_hWnd, 0, WS_EX_LAYOUTRTL, 0);
    ::EnableWindow(m_btnOk.m_hWnd, !m_strToolbarName.IsEmpty());
    return TRUE;
}

void CMFCToolBarNameDialog::OnUpdateToolbarName() {
    if (UpdateData(TRUE)) ::EnableWindow(m_btnOk.m_hWnd, !m_strToolbarName.IsEmpty());
}

// SDK export adapters
// Symbol: ??0CMFCToolBarNameDialog@@QEAA@PEAVCWnd@@@Z
extern "C" CMFCToolBarNameDialog* MS_ABI impl___0CMFCToolBarNameDialog__QEAA_PEAVCWnd___Z(
    CMFCToolBarNameDialog* self, CWnd* parent) {
    return new (self) CMFCToolBarNameDialog(parent);
}
// Symbol: ?DoDataExchange@CMFCToolBarNameDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarNameDialog__MEAAXPEAVCDataExchange___Z(
    CMFCToolBarNameDialog* self, CDataExchange* exchange) {
    self->CMFCToolBarNameDialog::DoDataExchange(exchange);
}
// Symbol: ?OnInitDialog@CMFCToolBarNameDialog@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCToolBarNameDialog__MEAAHXZ(CMFCToolBarNameDialog* self) {
    return self->CMFCToolBarNameDialog::OnInitDialog();
}
// Symbol: ?OnUpdateToolbarName@CMFCToolBarNameDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnUpdateToolbarName_CMFCToolBarNameDialog__IEAAXXZ(CMFCToolBarNameDialog* self) {
    self->CMFCToolBarNameDialog::OnUpdateToolbarName();
}
