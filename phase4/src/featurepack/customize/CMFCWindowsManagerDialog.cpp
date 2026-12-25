// CMFCWindowsManagerDialog — the "Windows..." dialog of an MDI frame.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <vector>

#ifndef MS_ABI
  #ifdef __GNUC__
    #define MS_ABI __attribute__((ms_abi))
  #else
    #define MS_ABI
  #endif
#endif

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCWindowsManagerDialog__KAPEBUAFX_MSGMAP__XZ();
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void* exchange, int id, void* control);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" UINT impl__AFX_WM_WINDOW_HELP__3IA;

namespace {
// Identifiers of afxribbonres.h and afxres.h
enum : int {
    ActivateButton = 16920,        // IDC_AFXBARRES_ACTIVATE
    SaveButton = 16921,            // IDC_AFXBARRES_SAVE
    CloseButton = 16922,           // IDC_AFXBARRES_CLOSE
    WindowList = 16923,            // IDC_AFXBARRES_LIST
    TileHorizontalButton = 16924,  // IDC_AFXBARRES_TILEHORZ
    MinimizeButton = 16925,        // IDC_AFXBARRES_MINIMIZE
    CascadeButton = 16926,         // IDC_AFXBARRES_CASCADE
    DialogTemplate = 16927,        // IDD_AFXBARRES_WINDOWS_DLG
    TileVerticalButton = 16928,    // IDC_AFXBARRES_TILEVERT
    HelpButton = 0xE146,           // ID_HELP
};
constexpr int kMargin = 2;         // around the icon of a list item

CSize SmallIconSize() { return CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON)); }

HICON SmallIcon(HWND window) {
    for (const WPARAM kind : {ICON_SMALL, ICON_BIG})
        if (auto icon = reinterpret_cast<HICON>(::SendMessageW(window, WM_GETICON, kind, 0))) return icon;
    for (const int index : {GCLP_HICONSM, GCLP_HICON})
        if (auto icon = reinterpret_cast<HICON>(::GetClassLongPtrW(window, index))) return icon;
    return ::LoadIconW(nullptr, IDI_APPLICATION);
}

LRESULT Send(const CWnd& window, UINT message, WPARAM wParam = 0, LPARAM lParam = 0) {
    return ::SendMessageW(window.GetSafeHwnd(), message, wParam, lParam);
}

CMDIChildWndEx* DocumentWindow(HWND handle) {
    CWnd* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(handle));
    return window && window->IsKindOf(impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ())
        ? static_cast<CMDIChildWndEx*>(window) : nullptr;
}

CString Title(HWND window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window);
    ::GetWindowTextW(window, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();
    return text;
}

struct WaitCursor {
    WaitCursor() { Change(1); }
    ~WaitCursor() { Change(-1); }
    static void Change(int code) {
        if (CWinApp* app = AfxGetApp()) app->DoWaitCursor(code);
    }
};

bool CanClose(HWND window) {
    HMENU menu = ::GetSystemMenu(window, FALSE);
    MENUITEMINFOW info{sizeof(info), MIIM_STATE};
    return !menu || !::GetMenuItemInfoW(menu, SC_CLOSE, FALSE, &info) || !(info.fState & MFS_DISABLED);
}
}

// afxwindowsmanagerdialog.h
class CMFCWindowsManagerDialog : public CDialog {
public:
    explicit CMFCWindowsManagerDialog(CMDIFrameWndEx* frame, BOOL helpButton = FALSE)
        : CDialog(static_cast<UINT>(DialogTemplate), frame), m_pMDIFrame(frame), m_bHelpButton(helpButton) {}
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCWindowsManagerDialog__KAPEBUAFX_MSGMAP__XZ(); }
    void DoDataExchange(CDataExchange* exchange) override {
        CDialog::DoDataExchange(exchange);
        impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, WindowList, &m_wndList);
    }
    BOOL OnInitDialog() override;

    void MDIMessage(UINT message, WPARAM flag);
    void FillWindowList();
    void SelActive();
    void UpdateButtons();
    void OnActivate();
    void OnSave();
    void OnClose();
    void OnMinimize();
    void OnDrawItem(const DRAWITEMSTRUCT& item);
    void SendHelp();

private:
    std::vector<HWND> Windows(bool selectedOnly = true) const;
    void Refresh() {
        FillWindowList();
        SelActive();
        UpdateButtons();
    }
    HWND Client() const { return m_pMDIFrame ? m_pMDIFrame->m_hWndMDIClient : nullptr; }

    CListBox m_wndList;
    CMDIFrameWndEx* m_pMDIFrame;
    const BOOL m_bHelpButton;
    BOOL m_bMDIActions = TRUE;
    CList<HWND, HWND> m_lstCloseDisabled;
    CList<HWND, HWND> m_lstSaveDisabled;
};

BOOL CMFCWindowsManagerDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    // Windows on tabs cannot be arranged.
    if (m_pMDIFrame && (m_pMDIFrame->IsMDITabbedGroup() || m_pMDIFrame->AreMDITabs())) {
        m_bMDIActions = FALSE;
        for (const int id : {CascadeButton, TileHorizontalButton, TileVerticalButton, MinimizeButton})
            if (auto* button = GetDlgItem(id)) button->ShowWindow(SW_HIDE);
    }
    // CDialog hides the button when the program has no help commands.
    if (auto* button = GetDlgItem(HelpButton)) button->ShowWindow(m_bHelpButton ? SW_SHOW : SW_HIDE);
    Refresh();
    return TRUE;
}

std::vector<HWND> CMFCWindowsManagerDialog::Windows(bool selectedOnly) const {
    std::vector<HWND> windows;
    for (int i = 0; i < m_wndList.GetCount(); ++i)
        if (!selectedOnly || Send(m_wndList, LB_GETSEL, i) > 0) windows.push_back(reinterpret_cast<HWND>(m_wndList.GetItemData(i)));
    return windows;
}

void CMFCWindowsManagerDialog::FillWindowList() {
    m_wndList.ResetContent();
    m_lstCloseDisabled.RemoveAll();
    m_lstSaveDisabled.RemoveAll();
    CClientDC dc(&m_wndList);
    const HGDIOBJ previous = ::SelectObject(dc.m_hDC, reinterpret_cast<HFONT>(::SendMessageW(m_wndList.GetSafeHwnd(), WM_GETFONT, 0, 0)));
    int width = 0;
    for (HWND window = ::GetWindow(Client(), GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT)) {
        if (!DocumentWindow(window)) continue;
        const CString title = Title(window);
        const int index = m_wndList.AddString(title.GetString());
        if (index < 0) break;
        m_wndList.SetItemData(index, reinterpret_cast<uintptr_t>(window));
        if (!CanClose(window)) m_lstCloseDisabled.AddTail(window);
        SIZE size{};
        ::GetTextExtentPoint32W(dc.m_hDC, title.GetString(), title.GetLength(), &size);
        width = (std::max)(width, static_cast<int>(size.cx));
    }
    if (previous) ::SelectObject(dc.m_hDC, previous);
    Send(m_wndList, LB_SETHORIZONTALEXTENT, width + SmallIconSize().cx + 4 * kMargin);
}

// Selects the active window only.
void CMFCWindowsManagerDialog::SelActive() {
    const HWND active = Client() ? reinterpret_cast<HWND>(::SendMessageW(Client(), WM_MDIGETACTIVE, 0, 0)) : nullptr;
    const auto windows = Windows(false);
    for (size_t i = 0; i < windows.size(); ++i) Send(m_wndList, LB_SETSEL, windows[i] == active, static_cast<LPARAM>(i));
}

void CMFCWindowsManagerDialog::UpdateButtons() {
    const auto selected = Windows();
    const auto allowed = [&selected](const CList<HWND, HWND>& disabled) {
        return !selected.empty() && std::none_of(selected.begin(), selected.end(),
                                                 [&disabled](HWND window) { return disabled.Find(window).pNode != nullptr; });
    };
    const auto enable = [this](int id, BOOL on) {
        if (auto* button = GetDlgItem(id)) button->EnableWindow(on);
    };
    enable(ActivateButton, selected.size() == 1);
    enable(SaveButton, allowed(m_lstSaveDisabled));
    enable(CloseButton, allowed(m_lstCloseDisabled));
    enable(MinimizeButton, m_bMDIActions && !selected.empty());
    for (const int id : {CascadeButton, TileHorizontalButton, TileVerticalButton})
        enable(id, m_bMDIActions && selected.size() >= 2);
}

void CMFCWindowsManagerDialog::OnActivate() {
    const auto selected = Windows();
    if (selected.size() != 1 || !::IsWindow(selected[0])) return;
    if (::IsIconic(selected[0])) ::ShowWindow(selected[0], SW_RESTORE);
    ::SendMessageW(Client(), WM_MDIACTIVATE, reinterpret_cast<WPARAM>(selected[0]), 0);
    EndDialog(IDOK);
}

void CMFCWindowsManagerDialog::OnSave() {
    const WaitCursor wait;
    for (const HWND window : Windows()) {
        auto* child = DocumentWindow(window);   // an earlier document can have closed it
        if (auto* document = child ? child->GetActiveDocument() : nullptr) document->DoFileSave();
    }
    Refresh();
}

void CMFCWindowsManagerDialog::OnClose() {
    const WaitCursor wait;
    const auto selected = Windows();
    for (auto window = selected.rbegin(); window != selected.rend(); ++window) {
        ::SendMessageW(*window, WM_CLOSE, 0, 0);
        if (::IsWindow(*window)) break;   // the user wants to keep it
    }
    Refresh();
}

void CMFCWindowsManagerDialog::OnMinimize() {
    for (const HWND window : Windows())
        if (::IsWindow(window)) ::ShowWindow(window, SW_MINIMIZE);
    Refresh();
}

// Arranges the selected windows; the others become icons. The first one ends on top.
void CMFCWindowsManagerDialog::MDIMessage(UINT message, WPARAM flag) {
    const auto windows = Windows(false), selected = Windows();
    if (windows.empty()) return;
    for (auto window = windows.rbegin(); window != windows.rend(); ++window) {
        if (!::IsWindow(*window)) continue;
        const bool arrange = std::find(selected.begin(), selected.end(), *window) != selected.end();
        ::ShowWindow(*window, arrange ? SW_RESTORE : SW_MINIMIZE);
    }
    ::SendMessageW(Client(), message, flag, 0);
}

void CMFCWindowsManagerDialog::OnDrawItem(const DRAWITEMSTRUCT& item) {
    if (item.itemID == static_cast<UINT>(-1)) return;
    const auto window = reinterpret_cast<HWND>(item.itemData);
    const bool selected = (item.itemState & ODS_SELECTED) != 0;
    RECT rect = item.rcItem;
    ::FillRect(item.hDC, &rect, ::GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));

    const CSize icon = SmallIconSize();
    if (::IsWindow(window))
        ::DrawIconEx(item.hDC, rect.left + kMargin, rect.top + (rect.bottom - rect.top - icon.cy) / 2, SmallIcon(window),
                     icon.cx, icon.cy, 0, nullptr, DI_NORMAL);
    rect.left += icon.cx + 2 * kMargin;

    std::vector<wchar_t> text(static_cast<size_t>((std::max)(Send(m_wndList, LB_GETTEXTLEN, item.itemID), LRESULT(0))) + 1);
    Send(m_wndList, LB_GETTEXT, item.itemID, reinterpret_cast<LPARAM>(text.data()));
    const COLORREF color = ::SetTextColor(item.hDC, ::GetSysColor(selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
    const int mode = ::SetBkMode(item.hDC, TRANSPARENT);
    ::DrawTextW(item.hDC, text.data(), -1, &rect, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    ::SetBkMode(item.hDC, mode);
    ::SetTextColor(item.hDC, color);
}

void CMFCWindowsManagerDialog::SendHelp() {
    if (m_pMDIFrame) ::SendMessageW(m_pMDIFrame->GetSafeHwnd(), impl__AFX_WM_WINDOW_HELP__3IA, 0, reinterpret_cast<LPARAM>(this));
}

void OpenMfcShowWindowsDialog(CMDIFrameWndEx* frame, BOOL help) {
    CMFCWindowsManagerDialog(frame, help).DoModal();
}

namespace {
CMFCWindowsManagerDialog& Dialog(void* object) {
    if (!object) AfxThrowInvalidArgException();
    return *static_cast<CMFCWindowsManagerDialog*>(object);
}
}

// Symbol: ??0CMFCWindowsManagerDialog@@QEAA@PEAVCMDIFrameWndEx@@H@Z
extern "C" void* MS_ABI impl___0CMFCWindowsManagerDialog__QEAA_PEAVCMDIFrameWndEx__H_Z(
    void* pThis, CMDIFrameWndEx* pMDIFrame, int bHelpButton) {
    return pThis ? ::new (pThis) CMFCWindowsManagerDialog(pMDIFrame, bHelpButton) : nullptr;
}

// Symbol: ?DoDataExchange@CMFCWindowsManagerDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCWindowsManagerDialog__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    Dialog(pThis).CMFCWindowsManagerDialog::DoDataExchange(static_cast<CDataExchange*>(pDX));
}

// Symbol: ?FillWindowList@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__FillWindowList_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).FillWindowList(); }

// Symbol: ?MDIMessage@CMFCWindowsManagerDialog@@IEAAXI_K@Z
extern "C" void MS_ABI impl__MDIMessage_CMFCWindowsManagerDialog__IEAAXI_K_Z(void* pThis, unsigned int uMsg, unsigned __int64 flag) {
    Dialog(pThis).MDIMessage(uMsg, flag);
}

// Symbol: ?OnActivate@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnActivate_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).OnActivate(); }

// Symbol: ?OnCascade@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnCascade_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).MDIMessage(WM_MDICASCADE, 0); }

// Symbol: ?OnClose@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).OnClose(); }

// Symbol: ?OnDrawItem@CMFCWindowsManagerDialog@@IEAAXHPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__OnDrawItem_CMFCWindowsManagerDialog__IEAAXHPEAUtagDRAWITEMSTRUCT___Z(void* pThis, int, DRAWITEMSTRUCT* lpDIS) {
    if (!lpDIS) AfxThrowInvalidArgException();
    Dialog(pThis).OnDrawItem(*lpDIS);
}

// Symbol: ?OnHelpInfo@CMFCWindowsManagerDialog@@IEAAHPEAUtagHELPINFO@@@Z
extern "C" int MS_ABI impl__OnHelpInfo_CMFCWindowsManagerDialog__IEAAHPEAUtagHELPINFO___Z(void* pThis, HELPINFO*) {
    Dialog(pThis).SendHelp();
    return FALSE;
}

// Symbol: ?OnInitDialog@CMFCWindowsManagerDialog@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCWindowsManagerDialog__MEAAHXZ(void* pThis) {
    return Dialog(pThis).CMFCWindowsManagerDialog::OnInitDialog();
}

// Symbol: ?OnMinimize@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnMinimize_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).OnMinimize(); }

// Symbol: ?OnSave@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSave_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).OnSave(); }

// Symbol: ?OnSelchangeList@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeList_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).UpdateButtons(); }

// Symbol: ?OnTilehorz@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnTilehorz_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) {
    Dialog(pThis).MDIMessage(WM_MDITILE, MDITILE_HORIZONTAL);
}

// Symbol: ?OnTilevert@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnTilevert_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) {
    Dialog(pThis).MDIMessage(WM_MDITILE, MDITILE_VERTICAL);
}

// Symbol: ?OnWindowHelp@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnWindowHelp_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).SendHelp(); }

// Symbol: ?SelActive@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__SelActive_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).SelActive(); }

// Symbol: ?UpdateButtons@CMFCWindowsManagerDialog@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateButtons_CMFCWindowsManagerDialog__IEAAXXZ(void* pThis) { Dialog(pThis).UpdateButtons(); }
