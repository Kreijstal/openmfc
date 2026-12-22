#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarsListPropertyPage.h"
#include "detail/CMFCToolBarNameDialog.h"
#include "detail/FeatureDialogTemplate.h"
#include "detail/SdkVirtual.h"
#include "detail/MessageMapEntries.h"

#define MS_ABI AFXAPI

extern CRuntimeClass classCMFCColorBar;
extern CRuntimeClass classCMFCDropDownToolBar;
extern BOOL OpenMfcCustomizeTextLabels(CWnd*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarsListPropertyPage__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(void*, int, int*);
extern "C" UINT impl__AFX_WM_CREATETOOLBAR__3IA;
extern "C" UINT impl__AFX_WM_DELETETOOLBAR__3IA;
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd*, CString*);
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" BOOL MS_ABI impl__CanBeRestored_CMFCToolBar__UEBAHXZ(const CMFCToolBar*);
extern "C" BOOL MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar*);
extern "C" BOOL MS_ABI impl__IsUserDefined_CMFCToolBar__QEBAHXZ(const CMFCToolBar*);
extern "C" void MS_ABI impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(CMFCToolBar*, BOOL);
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane*, BOOL, BOOL, BOOL);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(const CBasePane*, BOOL);
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" void MS_ABI impl__ClearAllCmdImages_CCommandManager__QEAAXXZ(void*);
extern "C" void MS_ABI impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(void*, UINT, int, BOOL);
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(UINT, wchar_t*, UINT);
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*, UINT, UINT);

namespace {
using openmfc::detail::sdk::Callback;
constexpr WORD ToolbarsPage = 16105;
constexpr WORD ToolbarList = 16611;
constexpr WORD TextLabels = 16612;
constexpr WORD ResetToolbar = 16613;
constexpr WORD ResetAll = 16614;
constexpr WORD NewToolbar = 16615;
constexpr WORD RenameToolbar = 16616;
constexpr WORD DeleteToolbar = 16617;
constexpr WORD CheckChanged = 40;

const openmfc::detail::FeatureDialogTemplate& PageTemplate() {
    static const auto form = [] {
        openmfc::detail::FeatureDialogTemplate dialog(
            L"Toolbars", 236, 152, WS_CHILD | WS_CAPTION | DS_CONTROL);
        dialog.Add(WORD(-1), L"STATIC", L"&Toolbars", 7, 7, 145, 10);
        dialog.Add(ToolbarList, L"LISTBOX", L"", 7, 18, 147, 108, WS_TABSTOP | WS_VSCROLL |
                   LBS_HASSTRINGS | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED, WS_EX_CLIENTEDGE);
        dialog.Add(TextLabels, L"BUTTON", L"Show text &labels", 7, 131, 147, 14,
                   BS_AUTOCHECKBOX | WS_TABSTOP);
        dialog.Add(NewToolbar, L"BUTTON", L"&New...", 161, 18, 68, 15, WS_TABSTOP);
        dialog.Add(RenameToolbar, L"BUTTON", L"R&ename...", 161, 37, 68, 15, WS_TABSTOP);
        dialog.Add(DeleteToolbar, L"BUTTON", L"&Delete", 161, 56, 68, 15, WS_TABSTOP);
        dialog.Add(ResetToolbar, L"BUTTON", L"&Reset", 161, 79, 68, 15, WS_TABSTOP);
        dialog.Add(ResetAll, L"BUTTON", L"Reset &All", 161, 98, 68, 15, WS_TABSTOP);
        return dialog;
    }();
    return form;
}

CString Title(const CMFCToolBar* toolbar) {
    CString text;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        toolbar, &text);
    return text;
}

bool Confirm(UINT id, const wchar_t* fallback, const CMFCToolBar* toolbar = nullptr) {
    wchar_t buffer[512];
    const auto* prompt = impl__AfxLoadString__YAHIPEA_WI_Z(id, buffer, _countof(buffer)) ? buffer : fallback;
    CString text;
    if (toolbar) text.Format(prompt, Title(toolbar).GetString());
    else text = prompt;
    return impl__AfxMessageBox__YAHPEB_WII_Z(text.GetString(), MB_YESNO | MB_ICONQUESTION, 0) == IDYES;
}

BOOL CanBeClosed(const CMFCToolBar* toolbar) { return !toolbar->m_bPermament; }
BOOL IsFloating(const CMFCToolBar* toolbar) { return toolbar->m_bFloating; }
BOOL AllowChangeTextLabels(const CMFCToolBar*) { return TRUE; }
BOOL AllowShowOnList(const CMFCToolBar* toolbar) {
    return !toolbar->IsKindOf(CMFCPopupMenuBar::GetThisClass()) || toolbar->IsKindOf(&classCMFCColorBar);
}
BOOL CanRestore(CMFCToolBar* toolbar) {
    return Callback(toolbar, 0x718, &impl__CanBeRestored_CMFCToolBar__UEBAHXZ)(toolbar);
}
void Restore(CMFCToolBar* toolbar) {
    Callback(toolbar, 0x720, &impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(toolbar);
}
}

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarsListPropertyPage, CPropertyPage)
    ON_CONTROL(LBN_SELCHANGE, ToolbarList, &CMFCToolBarsListPropertyPage::OnSelchangeToolbarList)
    ON_CONTROL(LBN_DBLCLK, ToolbarList, &CMFCToolBarsListPropertyPage::OnDblClkToolBarList)
    ON_COMMAND(TextLabels, &CMFCToolBarsListPropertyPage::OnTextLabels)
    ON_COMMAND(ResetToolbar, &CMFCToolBarsListPropertyPage::OnResetToolbar)
    ON_COMMAND(ResetAll, &CMFCToolBarsListPropertyPage::OnResetAllToolbars)
    ON_COMMAND(NewToolbar, &CMFCToolBarsListPropertyPage::OnNewToolbar)
    ON_COMMAND(RenameToolbar, &CMFCToolBarsListPropertyPage::OnRenameToolbar)
    ON_COMMAND(DeleteToolbar, &CMFCToolBarsListPropertyPage::OnDeleteToolbar)
END_MESSAGE_MAP()

CMFCToolBarsListPropertyPage::CMFCToolBarsListPropertyPage(CFrameWnd* parent)
    : CPropertyPage(ToolbarsPage), m_pParentFrame(parent) {
    if (!::FindResourceW(AfxGetResourceHandle(), MAKEINTRESOURCEW(ToolbarsPage), RT_DIALOG)) {
        auto& page = GetPSP();
        page.dwFlags |= PSP_DLGINDIRECT | PSP_USETITLE;
        page.pResource = PageTemplate().Data();
        page.pszTitle = L"Toolbars";
    }
}

CRuntimeClass* CMFCToolBarsListPropertyPage::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCToolBarsListPropertyPage__SAPEAUCRuntimeClass__XZ();
}

void CMFCToolBarsListPropertyPage::DoDataExchange(CDataExchange* exchange) {
    CPropertyPage::DoDataExchange(exchange);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, TextLabels, &m_wndTextLabels);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, RenameToolbar, &m_bntRenameToolbar);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, NewToolbar, &m_btnNewToolbar);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, DeleteToolbar, &m_btnDelete);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, ResetToolbar, &m_btnReset);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, ToolbarList, &m_wndToolbarList);
    impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(exchange, TextLabels, &m_bTextLabels);
}

BOOL CMFCToolBarsListPropertyPage::OnInitDialog() {
    CDialog::OnInitDialog();
    if (!m_bUserDefinedToolbars) {
        ::EnableWindow(m_btnNewToolbar.m_hWnd, FALSE);
        m_btnNewToolbar.ShowWindow(SW_HIDE);
        m_btnDelete.ShowWindow(SW_HIDE);
        m_bntRenameToolbar.ShowWindow(SW_HIDE);
    }
    const auto& toolbars = *impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    for (auto pos = toolbars.GetHeadPosition(); pos != nullptr;) {
        auto* toolbar = static_cast<CMFCToolBar*>(toolbars.GetNext(pos));
        if (!toolbar || !CWnd::FromHandlePermanent(toolbar->m_hWnd) ||
            toolbar->IsKindOf(&classCMFCDropDownToolBar) || !m_pParentFrame ||
            toolbar->GetTopLevelFrame() != m_pParentFrame->GetTopLevelFrame() ||
            !Callback(toolbar, 0x7f0, &AllowShowOnList)(toolbar) || toolbar->m_bMasked) continue;
        CString title = Title(toolbar);
        if (title.IsEmpty()) {
            wchar_t buffer[256];
            title = impl__AfxLoadString__YAHIPEA_WI_Z(16104, buffer, _countof(buffer)) ? buffer : L"Untitled";
        }
        const int index = m_wndToolbarList.AddString(title.GetString());
        if (index < 0) continue;
        m_wndToolbarList.SetItemDataPtr(index, toolbar);
        if (toolbar->GetStyle() & WS_VISIBLE) m_wndToolbarList.SetCheck(index, 1);
        m_wndToolbarList.EnableCheck(index, Callback(toolbar, 0x3a0, &CanBeClosed)(toolbar));
    }
    if (!OpenMfcCustomizeTextLabels(GetParent())) m_wndTextLabels.ShowWindow(SW_HIDE);
    if (m_wndToolbarList.GetCount() > 0) {
        m_wndToolbarList.SetCurSel(0);
        OnSelchangeToolbarList();
    }
    return TRUE;
}

CMFCToolBar* CMFCToolBarsListPropertyPage::ToolbarAt(int index) const {
    if (index < 0 || index >= m_wndToolbarList.GetCount()) return nullptr;
    return static_cast<CMFCToolBar*>(m_wndToolbarList.GetItemDataPtr(index));
}

BOOL CMFCToolBarsListPropertyPage::OnCommand(WPARAM wp, LPARAM lp) {
    if (LOWORD(wp) == ToolbarList && HIWORD(wp) == CheckChanged) {
        const int index = m_wndToolbarList.GetCurSel();
        if (auto* toolbar = ToolbarAt(index)) {
            const BOOL show = m_wndToolbarList.GetCheck(index);
            if (Callback(toolbar, 0x3a0, &CanBeClosed)(toolbar))
                Callback(toolbar, 0x458, &impl__ShowPane_CBasePane__UEAAXHHH_Z)(toolbar, show, FALSE, TRUE);
            else if (!show) {
                m_wndToolbarList.SetCheck(index, 1);
                ::MessageBeep(UINT(-1));
            }
        }
    }
    return CWnd::OnCommand(wp, lp);
}

void CMFCToolBarsListPropertyPage::OnDblClkToolBarList() {
    const int index = m_wndToolbarList.GetCurSel();
    if (auto* toolbar = ToolbarAt(index)) {
        if (Callback(toolbar, 0x3a0, &CanBeClosed)(toolbar))
            m_wndToolbarList.SetCheck(index, !m_wndToolbarList.GetCheck(index));
        else ::MessageBeep(UINT(-1));
    }
    OnSelchangeToolbarList();
}

void CMFCToolBarsListPropertyPage::OnSelchangeToolbarList() {
    auto* toolbar = m_pSelectedToolbar = ToolbarAt(m_wndToolbarList.GetCurSel());
    const BOOL userBar = toolbar && impl__IsUserDefined_CMFCToolBar__QEBAHXZ(toolbar);
    ::EnableWindow(m_btnReset.m_hWnd, toolbar && CanRestore(toolbar));
    ::EnableWindow(m_btnDelete.m_hWnd, userBar);
    ::EnableWindow(m_bntRenameToolbar.m_hWnd, userBar);
    ::EnableWindow(m_wndTextLabels.m_hWnd, toolbar && Callback(toolbar, 0x700, &AllowChangeTextLabels)(toolbar));
    if (toolbar) {
        m_bTextLabels = toolbar->m_bTextLabels;
        UpdateData(FALSE);
    }
}

void CMFCToolBarsListPropertyPage::SelectToolbar(CMFCToolBar& toolbar, const CString& title, BOOL visible) {
    const int index = m_wndToolbarList.AddString(title.GetString());
    if (index >= 0) {
        m_wndToolbarList.SetItemDataPtr(index, &toolbar);
        if (visible) m_wndToolbarList.SetCheck(index, 1);
        m_wndToolbarList.SetCurSel(index);
        ::SendMessageW(m_wndToolbarList.m_hWnd, LB_SETTOPINDEX, index, 0);
    }
    OnSelchangeToolbarList();
}

void CMFCToolBarsListPropertyPage::OnNewToolbar() {
    CMFCToolBarNameDialog dialog(this);
    if (dialog.DoModal() != IDOK) return;
    auto* frame = GetParentFrame();
    if (!frame) {
        ::MessageBeep(MB_ICONASTERISK);
        return;
    }
    auto* toolbar = reinterpret_cast<CMFCToolBar*>(::SendMessageW(
        frame->m_hWnd, impl__AFX_WM_CREATETOOLBAR__3IA, 0,
        reinterpret_cast<LPARAM>(dialog.m_strToolbarName.GetString())));
    if (toolbar) SelectToolbar(*toolbar, dialog.m_strToolbarName, TRUE);
}

void CMFCToolBarsListPropertyPage::OnRenameToolbar() {
    auto* toolbar = m_pSelectedToolbar;
    if (!toolbar) return;
    CMFCToolBarNameDialog dialog(this);
    dialog.m_strToolbarName = Title(toolbar);
    if (dialog.DoModal() != IDOK) return;
    const auto& title = dialog.m_strToolbarName;
    ::SetWindowTextW(toolbar->m_hWnd, title.GetString());
    if (Callback(toolbar, 0x2f0, &IsFloating)(toolbar)) {
        auto* mini = static_cast<CWnd*>(Callback(toolbar, 0x460,
            &impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(toolbar, FALSE));
        if (mini) {
            ::SetWindowTextW(mini->m_hWnd, title.GetString());
            ::RedrawWindow(mini->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME);
        }
    }
    m_wndToolbarList.DeleteString(m_wndToolbarList.GetCurSel());
    SelectToolbar(*toolbar, title, (toolbar->GetStyle() & WS_VISIBLE) != 0);
}

void CMFCToolBarsListPropertyPage::OnResetAllToolbars() {
    if (!Confirm(16112, L"Reset all toolbars?")) return;
    auto* manager = impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
    impl__ClearAllCmdImages_CCommandManager__QEAAXXZ(manager);
    impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.ForEach([manager](int command, int image) {
        impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(manager, command, image, FALSE);
    });
    for (int i = 0; i < m_wndToolbarList.GetCount(); ++i)
        if (auto* toolbar = ToolbarAt(i); toolbar && CanRestore(toolbar)) Restore(toolbar);
}

void CMFCToolBarsListPropertyPage::OnResetToolbar() {
    if (m_pSelectedToolbar && Confirm(16111, L"Reset the %s toolbar?", m_pSelectedToolbar))
        Restore(m_pSelectedToolbar);
}

void CMFCToolBarsListPropertyPage::OnDeleteToolbar() {
    if (!m_pSelectedToolbar) return;
    auto* frame = GetParentFrame();
    if (!frame) {
        ::MessageBeep(MB_ICONASTERISK);
        return;
    }
    if (!Confirm(16109, L"Delete the %s toolbar?", m_pSelectedToolbar)) return;
    if (!::SendMessageW(frame->m_hWnd, impl__AFX_WM_DELETETOOLBAR__3IA, 0,
                        reinterpret_cast<LPARAM>(m_pSelectedToolbar))) {
        ::MessageBeep(MB_ICONASTERISK);
        return;
    }
    m_wndToolbarList.DeleteString(m_wndToolbarList.GetCurSel());
    m_wndToolbarList.SetCurSel(0);
    OnSelchangeToolbarList();
}

void CMFCToolBarsListPropertyPage::OnTextLabels() {
    if (UpdateData(TRUE) && m_pSelectedToolbar)
        impl__EnableTextLabels_CMFCToolBar__QEAAXH_Z(m_pSelectedToolbar, m_bTextLabels);
}

void CMFCToolBarsListPropertyPage::ShowToolBar(CMFCToolBar* toolbar, BOOL show) {
    if (!m_wndToolbarList.m_hWnd) return;
    for (int i = 0; i < m_wndToolbarList.GetCount(); ++i) {
        if (ToolbarAt(i) != toolbar) continue;
        m_wndToolbarList.SetCheck(i, show);
        break;
    }
}

// SDK export adapters
// Symbol: ??1CMFCToolBarsListPropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarsListPropertyPage__UEAA_XZ(CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::~CMFCToolBarsListPropertyPage();
}
// Symbol: ?CreateObject@CMFCToolBarsListPropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarsListPropertyPage__SAPEAVCObject__XZ() {
    return new CMFCToolBarsListPropertyPage();
}
// Symbol: ??0CMFCToolBarsListPropertyPage@@QEAA@PEAVCFrameWnd@@@Z
extern "C" CMFCToolBarsListPropertyPage* MS_ABI impl___0CMFCToolBarsListPropertyPage__QEAA_PEAVCFrameWnd___Z(
    CMFCToolBarsListPropertyPage* self, CFrameWnd* parent) {
    return new (self) CMFCToolBarsListPropertyPage(parent);
}
// Symbol: ?DoDataExchange@CMFCToolBarsListPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCToolBarsListPropertyPage__MEAAXPEAVCDataExchange___Z(
    CMFCToolBarsListPropertyPage* self, CDataExchange* exchange) {
    self->CMFCToolBarsListPropertyPage::DoDataExchange(exchange);
}
// Symbol: ?OnCommand@CMFCToolBarsListPropertyPage@@MEAAH_K_J@Z
extern "C" BOOL MS_ABI impl__OnCommand_CMFCToolBarsListPropertyPage__MEAAH_K_J_Z(
    CMFCToolBarsListPropertyPage* self, WPARAM wp, LPARAM lp) {
    return self->CMFCToolBarsListPropertyPage::OnCommand(wp, lp);
}
// Symbol: ?OnInitDialog@CMFCToolBarsListPropertyPage@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCToolBarsListPropertyPage__MEAAHXZ(
    CMFCToolBarsListPropertyPage* self) {
    return self->CMFCToolBarsListPropertyPage::OnInitDialog();
}
// Symbol: ?OnDblClkToolBarList@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDblClkToolBarList_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnDblClkToolBarList();
}
// Symbol: ?OnSelchangeToolbarList@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeToolbarList_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnSelchangeToolbarList();
}
// Symbol: ?OnNewToolbar@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnNewToolbar_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnNewToolbar();
}
// Symbol: ?OnRenameToolbar@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnRenameToolbar_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnRenameToolbar();
}
// Symbol: ?OnResetAllToolbars@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetAllToolbars_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnResetAllToolbars();
}
// Symbol: ?OnResetToolbar@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetToolbar_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnResetToolbar();
}
// Symbol: ?OnDeleteToolbar@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDeleteToolbar_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnDeleteToolbar();
}
// Symbol: ?OnTextLabels@CMFCToolBarsListPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnTextLabels_CMFCToolBarsListPropertyPage__IEAAXXZ(
    CMFCToolBarsListPropertyPage* self) {
    self->CMFCToolBarsListPropertyPage::OnTextLabels();
}
// Symbol: ?ShowToolBar@CMFCToolBarsListPropertyPage@@QEAAXPEAVCMFCToolBar@@H@Z
extern "C" void MS_ABI impl__ShowToolBar_CMFCToolBarsListPropertyPage__QEAAXPEAVCMFCToolBar__H_Z(
    CMFCToolBarsListPropertyPage* self, CMFCToolBar* toolbar, BOOL show) {
    self->CMFCToolBarsListPropertyPage::ShowToolBar(toolbar, show);
}
