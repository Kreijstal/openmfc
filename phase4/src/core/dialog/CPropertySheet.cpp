
#define OPENMFC_APPCORE_IMPL

#include "openmfc/afxstat_.h"
#include "detail/DlgcoreSupport.h"
#include "openmfc/afxlayout.h"
#include "detail/WindowModalSupport.h"


#include <algorithm>
#include <cstddef>
#include <memory>
#include "detail/MessageMapEntries.h"
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" BOOL MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" int MS_ABI impl__AfxPropSheetCallback__YAHPEAUHWND____I_J_Z(HWND, UINT, LPARAM);
extern "C" void MS_ABI impl__AfxRegisterMFCCtrlClasses__YAXXZ();

extern "C" void MS_ABI impl__PreProcessPageTemplate_CPropertyPage__IEAAXAEAU_PROPSHEETPAGEW__H_Z(
    CPropertyPage* pThis, PROPSHEETPAGEW& psp, int bWizard);
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);    // core/runtime/CCmdTarget.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);          // core/window/CWnd.cpp
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();                  // core/app/Globals.cpp
extern "C" CPropertyPage* MS_ABI impl__GetActivePage_CPropertySheet__QEBAPEAVCPropertyPage__XZ(
    const CPropertySheet* pThis);                                                          // core/dialog/Thunks.cpp
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);                      // core/window/Thunks.cpp
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(
    CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);        // core/window/CWnd.cpp
extern "C" __int64 MS_ABI impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(
    CWnd* pWnd, HWND hWnd, unsigned int nMsg, unsigned __int64 wParam, __int64 lParam);

namespace openmfc::detail::dlgcore {
void AddPageToLayout(CPropertySheet& sheet, HWND page);      // for CPropertyPage.cpp
}

namespace {
constexpr UINT kWM_COMMANDHELP = 0x0365;
constexpr UINT kWM_KICKIDLE = 0x036a;
}

// Symbol: ??0CPropertySheet@@QEAA@IPEAVCWnd@@I@Z
extern "C" void* MS_ABI impl___0CPropertySheet__QEAA_IPEAVCWnd__I_Z(
    void* pThis, unsigned int nIDCaption, CWnd* pParentWnd, unsigned int iSelectPage) {
    return new(pThis) CPropertySheet(nIDCaption, pParentWnd, iSelectPage);
}
// Symbol: ??0CPropertySheet@@QEAA@IPEAVCWnd@@IPEAUHBITMAP__@@PEAUHPALETTE__@@1@Z
extern "C" void* MS_ABI impl___0CPropertySheet__QEAA_IPEAVCWnd__IPEAUHBITMAP____PEAUHPALETTE____1_Z(
    void* pThis, unsigned int nIDCaption, CWnd* pParentWnd, unsigned int iSelectPage,
    HBITMAP hbmWatermark, HPALETTE hpalWatermark, HBITMAP hbmHeader) {
    auto* sheet = new(pThis) CPropertySheet(nIDCaption, pParentWnd, iSelectPage);
    sheet->ConfigureWizard(hbmWatermark, hpalWatermark, hbmHeader);
    return sheet;
}
// Symbol: ??0CPropertySheet@@QEAA@PEB_WPEAVCWnd@@I@Z
extern "C" void* MS_ABI impl___0CPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(
    void* pThis, const wchar_t* pszCaption, CWnd* pParentWnd, unsigned int iSelectPage) {
    return new(pThis) CPropertySheet(pszCaption, pParentWnd, iSelectPage);
}
// Symbol: ??0CPropertySheet@@QEAA@PEB_WPEAVCWnd@@IPEAUHBITMAP__@@PEAUHPALETTE__@@2@Z
extern "C" void* MS_ABI impl___0CPropertySheet__QEAA_PEB_WPEAVCWnd__IPEAUHBITMAP____PEAUHPALETTE____2_Z(
    void* pThis, const wchar_t* pszCaption, CWnd* pParentWnd, unsigned int iSelectPage,
    HBITMAP hbmWatermark, HPALETTE hpalWatermark, HBITMAP hbmHeader) {
    auto* sheet = new(pThis) CPropertySheet(pszCaption, pParentWnd, iSelectPage);
    sheet->ConfigureWizard(hbmWatermark, hpalWatermark, hbmHeader);
    return sheet;
}
// Symbol: ?CommonConstruct@CPropertySheet@@QEAAXPEAVCWnd@@I@Z
extern "C" void MS_ABI impl__CommonConstruct_CPropertySheet__QEAAXPEAVCWnd__I_Z(
    CPropertySheet* pThis, CWnd* pParentWnd, UINT iSelectPage) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
}
// Symbol: ?CommonConstruct@CPropertySheet@@QEAAXPEAVCWnd@@IPEAUHBITMAP__@@PEAUHPALETTE__@@1@Z
extern "C" void MS_ABI impl__CommonConstruct_CPropertySheet__QEAAXPEAVCWnd__IPEAUHBITMAP____PEAUHPALETTE____1_Z(
    CPropertySheet* pThis, CWnd* pParentWnd, UINT iSelectPage, HBITMAP hbmWatermark, HPALETTE hpalWatermark, HBITMAP hbmHeader) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
    pThis->ConfigureWizard(hbmWatermark, hpalWatermark, hbmHeader);
}
// Symbol: ?Construct@CPropertySheet@@QEAAXIPEAVCWnd@@I@Z
extern "C" void MS_ABI impl__Construct_CPropertySheet__QEAAXIPEAVCWnd__I_Z(
    CPropertySheet* pThis, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
    pThis->m_strCaption.Empty();
    if (nIDCaption) pThis->m_strCaption.LoadString(nIDCaption);
    pThis->m_psh.pszCaption = pThis->m_strCaption.GetString();
}
// Symbol: ?Construct@CPropertySheet@@QEAAXIPEAVCWnd@@IPEAUHBITMAP__@@PEAUHPALETTE__@@1@Z
extern "C" void MS_ABI impl__Construct_CPropertySheet__QEAAXIPEAVCWnd__IPEAUHBITMAP____PEAUHPALETTE____1_Z(
    CPropertySheet* pThis, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage, HBITMAP hbmWatermark, HPALETTE hpalWatermark, HBITMAP hbmHeader) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
    pThis->m_strCaption.Empty();
    if (nIDCaption) pThis->m_strCaption.LoadString(nIDCaption);
    pThis->m_psh.pszCaption = pThis->m_strCaption.GetString();
    pThis->ConfigureWizard(hbmWatermark, hpalWatermark, hbmHeader);
}
// Symbol: ?Construct@CPropertySheet@@QEAAXPEB_WPEAVCWnd@@I@Z
extern "C" void MS_ABI impl__Construct_CPropertySheet__QEAAXPEB_WPEAVCWnd__I_Z(
    CPropertySheet* pThis, const wchar_t* pszCaption, CWnd* pParentWnd, UINT iSelectPage) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
    pThis->SetTitle(pszCaption);
}
// Symbol: ?Construct@CPropertySheet@@QEAAXPEB_WPEAVCWnd@@IPEAUHBITMAP__@@PEAUHPALETTE__@@2@Z
extern "C" void MS_ABI impl__Construct_CPropertySheet__QEAAXPEB_WPEAVCWnd__IPEAUHBITMAP____PEAUHPALETTE____2_Z(
    CPropertySheet* pThis, const wchar_t* pszCaption, CWnd* pParentWnd, UINT iSelectPage, HBITMAP hbmWatermark, HPALETTE hpalWatermark, HBITMAP hbmHeader) {
    pThis->CommonConstruct(pParentWnd, iSelectPage);
    pThis->SetTitle(pszCaption);
    pThis->ConfigureWizard(hbmWatermark, hpalWatermark, hbmHeader);
}
// Symbol: ?BuildPropPageArray@CPropertySheet@@UEAAXXZ
extern "C" void MS_ABI impl__BuildPropPageArray_CPropertySheet__UEAAXXZ(CPropertySheet* pThis) {
    pThis->CPropertySheet::BuildPropPageArray();
}
extern "C" int MS_ABI impl__ContinueModal_CPropertySheet__UEAAHXZ(CPropertySheet* pThis) {
    return pThis && (pThis->m_nFlags & openmfc::detail::wfContinueModal) &&
           pThis->m_hWnd && PropSheet_GetCurrentPageHwnd(pThis->m_hWnd);
}
// Symbol: ?EnableStackedTabs@CPropertySheet@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableStackedTabs_CPropertySheet__QEAAXH_Z(CPropertySheet* pThis, int bStacked) {
    if (!pThis) return;
    pThis->m_bStacked = bStacked;
    if (!pThis->GetSafeHwnd()) return;
    HWND tab = PropSheet_GetTabControl(pThis->GetSafeHwnd());
    if (!tab) return;
    LONG_PTR style = ::GetWindowLongPtrW(tab, GWL_STYLE);
    style = bStacked ? (style | TCS_MULTILINE) : (style & ~static_cast<LONG_PTR>(TCS_MULTILINE));
    ::SetWindowLongPtrW(tab, GWL_STYLE, style);
    ::SetWindowPos(tab, nullptr, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}
// Symbol: ?GetMessageMap@CPropertySheet@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CPropertySheet__MEBAPEBUAFX_MSGMAP__XZ(
    const CPropertySheet* pThis) {
    (void)pThis;
    return CPropertySheet::GetThisMessageMap();
}
// Symbol: ?GetRuntimeClass@CPropertySheet@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPropertySheet__UEBAPEAUCRuntimeClass__XZ(
    const CPropertySheet* pThis) {
    return CPropertySheet::GetThisClass();
}
// Symbol: ?GetThisClass@CPropertySheet@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPropertySheet__SAPEAUCRuntimeClass__XZ() {
    return CPropertySheet::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CPropertySheet@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CPropertySheet__KAPEBUAFX_MSGMAP__XZ() {
    return CPropertySheet::GetThisMessageMap();
}
// Symbol: ?HandleInitDialog@CPropertySheet@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__HandleInitDialog_CPropertySheet__IEAA_J_K_J_Z(
    CPropertySheet* pThis, WPARAM wParam, LPARAM lParam) {
    (void)wParam;
    (void)lParam;
    return pThis ? pThis->OnInitDialog() : FALSE;
}
// Symbol: ?OnClose@CPropertySheet@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CPropertySheet__IEAAXXZ(CPropertySheet* pThis) {
    pThis->m_nModalResult = IDCANCEL;
    if (pThis->m_bModeless) pThis->EndDialog(IDCANCEL);   // cancels later
    else pThis->Default();
}
// Symbol: ?OnCmdMsg@CPropertySheet@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CPropertySheet__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CPropertySheet* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (!pThis) return FALSE;
    if (impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
            pThis, nID, nCode, pExtra, pHandlerInfo)) {
        return TRUE;
    }
    if ((nCode != 0 /* CN_COMMAND */ && nCode != -1 /* CN_UPDATE_COMMAND_UI */) ||
        (nID & 0x8000) == 0 || nID >= 0xf000) {
        return FALSE;
    }
    CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pOwner != nullptr &&
        pOwner->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) {
        return TRUE;
    }
    CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    if (pThread != nullptr &&
        pThread->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) {
        return TRUE;
    }
    return FALSE;
}
// Symbol: ?OnCommand@CPropertySheet@@UEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CPropertySheet__UEAAH_K_J_Z(
    CPropertySheet* pThis, WPARAM wParam, LPARAM lParam) {
    // Let the common control process unhandled button commands. It must
    // validate the current page and notify each page before dismissing.
    if (!pThis) return FALSE;
    if (pThis->CWnd::OnCommand(wParam, lParam)) return TRUE;
    if (lParam && HIWORD(wParam) == BN_CLICKED) {
        HWND button = reinterpret_cast<HWND>(lParam);
        if (::SendMessageW(button, WM_GETDLGCODE, 0, 0) & (DLGC_BUTTON | DLGC_DEFPUSHBUTTON)) {
            const LONG_PTR type = ::GetWindowLongPtrW(button, GWL_STYLE) & BS_TYPEMASK;
            if (type == BS_PUSHBUTTON || type == BS_DEFPUSHBUTTON ||
                type == BS_USERBUTTON || type == BS_OWNERDRAW)
                pThis->m_nModalResult = LOWORD(wParam);
        }
    }
    return FALSE;
}
// Symbol: ?OnCommandHelp@CPropertySheet@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnCommandHelp_CPropertySheet__IEAA_J_K_J_Z(
    CPropertySheet* pThis, WPARAM wParam, LPARAM lParam) {
    if (!pThis) return 0;
    CPropertyPage* pPage = impl__GetActivePage_CPropertySheet__QEBAPEAVCPropertyPage__XZ(pThis);
    if (!pPage) return 0;
    return static_cast<LRESULT>(impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(
        pPage, pPage->m_hWnd, kWM_COMMANDHELP, wParam, lParam));
}
// Symbol: ?OnCtlColor@CPropertySheet@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CPropertySheet__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CPropertySheet* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    LRESULT result = 0;
    if (pWnd &&
        pWnd->SendChildNotifyLastMsg(&result)) return reinterpret_cast<HBRUSH>(result);
    return pThis ? reinterpret_cast<HBRUSH>(pThis->Default()) : nullptr;
}
// Symbol: ?OnGetMinMaxInfo@CPropertySheet@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CPropertySheet__IEAAXPEAUtagMINMAXINFO___Z(
    CPropertySheet* pThis, MINMAXINFO* lpMMI) {
    // Controls that follow the size of the sheet need at least the space of their template.
    if (pThis->IsDynamicLayoutEnabled()) lpMMI->ptMinTrackSize = {pThis->m_sizeMin.cx, pThis->m_sizeMin.cy};
    else pThis->Default();
}
// Symbol: ?OnKickIdle@CPropertySheet@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnKickIdle_CPropertySheet__IEAA_J_K_J_Z(
    CPropertySheet* pThis, WPARAM wParam, LPARAM lParam) {
    if (!pThis) return 0;
    CPropertyPage* pPage = impl__GetActivePage_CPropertySheet__QEBAPEAVCPropertyPage__XZ(pThis);
    if (pPage == nullptr) return 0;
    return ::SendMessage(pPage->m_hWnd, kWM_KICKIDLE, wParam, lParam);
}
// Symbol: ?OnNcCreate@CPropertySheet@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CPropertySheet__IEAAHPEAUtagCREATESTRUCTW___Z(
    CPropertySheet* pThis, CREATESTRUCTW* pCreateStruct) {
    (void)pCreateStruct;
    if (!pThis) return FALSE;
    (void)impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(pThis, WS_EX_CONTEXTHELP, 0, 0);
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}
// Symbol: ?OnSetDefID@CPropertySheet@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetDefID_CPropertySheet__IEAA_J_K_J_Z(
    CPropertySheet* pThis, WPARAM, LPARAM) {
    return pThis->Default();
}
// Symbol: ?OnSysCommand@CPropertySheet@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CPropertySheet__IEAAXI_J_Z(
    CPropertySheet* pThis, UINT nID, LPARAM) {
    if ((nID & 0xFFF0) == SC_CLOSE) {
        pThis->m_nModalResult = IDCANCEL;
        // The common control of Windows would cancel without WM_CLOSE.
        if (pThis->m_bModeless) {
            pThis->SendMessage(WM_CLOSE);
            return;
        }
    }
    pThis->Default();
}
// Symbol: ?PreTranslateMessage@CPropertySheet@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CPropertySheet__UEAAHPEAUtagMSG___Z(
    CPropertySheet* pThis, MSG* pMsg) {
    if (pThis->CWnd::PreTranslateMessage(pMsg)) return TRUE;
    // The common control changes the page with Ctrl+Tab and Ctrl+Page Up or Down.
    if (pMsg->message == WM_KEYDOWN && ::GetAsyncKeyState(VK_CONTROL) < 0 &&
        (pMsg->wParam == VK_TAB || pMsg->wParam == VK_PRIOR || pMsg->wParam == VK_NEXT) &&
        ::SendMessageW(pThis->m_hWnd, PSM_ISDIALOGMESSAGE, 0, reinterpret_cast<LPARAM>(pMsg))) return TRUE;
    if (pThis->PreTranslateInput(pMsg)) return TRUE;
    // The common control only forgets its page when the user closes a modeless sheet.
    if (pThis->m_bModeless && pThis->m_hWnd && !PropSheet_GetCurrentPageHwnd(pThis->m_hWnd)) {
        pThis->DestroyWindow();      // may delete the sheet
        return TRUE;
    }
    return FALSE;
}

OPENMFC_BEGIN_MESSAGE_MAP(CPropertySheet, CWnd)
    OPENMFC_EXPORTED_HANDLER(0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_CPropertySheet__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnNcCreate_CPropertySheet__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_INITDIALOG, 0, 0, 0, AfxSig_l_w_l, impl__HandleInitDialog_CPropertySheet__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x365, 0, 0, 0, AfxSig_l_w_l, impl__OnCommandHelp_CPropertySheet__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CPropertySheet__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CPropertySheet__IEAAXI_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x401, 0, 0, 0, AfxSig_l_w_l, impl__OnSetDefID_CPropertySheet__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x36a, 0, 0, 0, AfxSig_l_w_l, impl__OnKickIdle_CPropertySheet__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_GETMINMAXINFO, 0, 0, 0, AfxSig_v_v_s, impl__OnGetMinMaxInfo_CPropertySheet__IEAAXPEAUtagMINMAXINFO___Z)
END_MESSAGE_MAP()

CPropertySheet::CPropertySheet() { CommonConstruct(nullptr, 0); }
CPropertySheet::CPropertySheet(UINT caption, CWnd* parent, UINT select) {
    CommonConstruct(parent, select);
    if (caption) m_strCaption.LoadString(caption);
    m_psh.pszCaption = m_strCaption.GetString();
}
CPropertySheet::CPropertySheet(LPCWSTR caption, CWnd* parent, UINT select) {
    CommonConstruct(parent, select);
    SetTitle(caption);
}
CPropertySheet::~CPropertySheet() {
    if (m_hWnd) DestroyWindow();
    if (m_psh.dwFlags & PSH_PROPSHEETPAGE)
        delete[] reinterpret_cast<const BYTE*>(m_psh.ppsp);
}

void CPropertySheet::CommonConstruct(CWnd* parent, UINT select) {
    if (m_psh.dwFlags & PSH_PROPSHEETPAGE)
        delete[] reinterpret_cast<const BYTE*>(m_psh.ppsp);
    m_psh = {};
    m_psh.dwSize = sizeof(m_psh);
    m_psh.dwFlags = PSH_PROPSHEETPAGE;
    if (impl__AfxHelpEnabled__YAHXZ()) m_psh.dwFlags |= PSH_HASHELP;
    m_psh.nStartPage = select;
    m_pParentWnd = parent;
    m_bStacked = TRUE;
    m_bModeless = FALSE;
    m_sizeMin = {};
}

void CPropertySheet::ConfigureWizard(HBITMAP watermark, HPALETTE palette, HBITMAP header) {
    m_psh.dwFlags |= PSH_WIZARD97;
    if (watermark) {
        m_psh.dwFlags |= PSH_WATERMARK | PSH_USEHBMWATERMARK;
        m_psh.hbmWatermark = watermark;
    }
    if (palette) {
        m_psh.dwFlags |= PSH_USEHPLWATERMARK;
        m_psh.hplWatermark = palette;
    }
    if (header) {
        m_psh.dwFlags |= PSH_HEADER | PSH_USEHBMHEADER;
        m_psh.hbmHeader = header;
    }
}

namespace {
bool IsWizard(const PROPSHEETHEADERW& header) {
    return (header.dwFlags & (PSH_WIZARD | PSH_WIZARD97 | PSH_AEROWIZARD)) != 0;
}

// The Aero wizard needs the modal loop of the common control, which attaches
// the sheet through a callback.
struct PendingSheet {
    CPropertySheet* previous = g_pendingPropertySheet;
    explicit PendingSheet(CPropertySheet* sheet) { g_pendingPropertySheet = sheet; }
    ~PendingSheet() { g_pendingPropertySheet = previous; }
};

INT_PTR ShowAeroWizard(CPropertySheet& sheet, HWND owner) {
    sheet.BuildPropPageArray();
    auto& header = sheet.m_psh;
    header.dwFlags = (header.dwFlags | PSH_USECALLBACK) & ~PSH_MODELESS;
    header.pfnCallback = PropSheetCallback;
    header.hInstance = AfxGetInstanceHandle();
    header.hwndParent = owner;
    PendingSheet pending(&sheet);
    return ::PropertySheetW(&header);
}

// The sheet is attached before its first message, like any other window.
bool CreateSheet(CPropertySheet& sheet, HWND owner) {
    impl__AfxRegisterMFCCtrlClasses__YAXXZ();   // for the templates of the pages
    sheet.BuildPropPageArray();
    auto& header = sheet.m_psh;
    const DWORD modeless = sheet.m_bModeless ? 0 : PSH_MODELESS;    // a modal sheet runs a loop of its own
    header.dwFlags |= PSH_MODELESS;
    header.hInstance = AfxGetInstanceHandle();
    header.hwndParent = owner;
    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(&sheet);
    const INT_PTR window = ::PropertySheetW(&header);
    impl__AfxUnhookWindowCreate__YAHXZ();
    header.dwFlags &= ~modeless;
    return window != 0 && window != -1;
}
}

void CPropertySheet::BuildPropPageArray() {
    size_t bytes = 0;
    for (INT_PTR i = 0; i < m_pages.GetCount(); ++i) {
        auto* page = static_cast<CPropertyPage*>(m_pages[i]);
        if (!page || !page->m_pPSP) AfxThrowInvalidArgException();
        auto size = page->m_pPSP->dwSize;
        if (size < PROPSHEETPAGEW_V1_SIZE || bytes > SIZE_MAX - size) AfxThrowInvalidArgException();
        bytes += size;
    }
    // A page may append private bytes to PROPSHEETPAGE. Its dwSize, rather
    // than sizeof(PROPSHEETPAGE), is the stride to the next page.
    std::unique_ptr<BYTE[]> pages(bytes ? new BYTE[bytes] : nullptr);
    BYTE* output = pages.get();
    for (INT_PTR i = 0; i < m_pages.GetCount(); ++i) {
        auto* page = static_cast<CPropertyPage*>(m_pages[i]);
        auto size = page->m_pPSP->dwSize;
        std::memcpy(output, page->m_pPSP, size);
        page->PreProcessPageTemplate(*reinterpret_cast<PROPSHEETPAGEW*>(output), IsWizard(m_psh));
        output += size;
    }
    if (m_psh.dwFlags & PSH_PROPSHEETPAGE)
        delete[] reinterpret_cast<const BYTE*>(m_psh.ppsp);
    m_psh.dwFlags |= PSH_PROPSHEETPAGE;
    m_psh.nPages = static_cast<UINT>(m_pages.GetCount());
    m_psh.ppsp = reinterpret_cast<PROPSHEETPAGEW*>(pages.release());
}

int CPropertySheet::GetPageCount() const {
    if (m_hWnd) {
        HWND tab = PropSheet_GetTabControl(m_hWnd);
        if (tab) return TabCtrl_GetItemCount(tab);
    }
    return static_cast<int>(m_pages.GetCount());
}
CPropertyPage* CPropertySheet::GetPage(int index) const {
    if (index < 0 || index >= m_pages.GetCount()) return nullptr;
    return static_cast<CPropertyPage*>(m_pages[index]);
}
int CPropertySheet::GetPageIndex(CPropertyPage* page) const {
    for (INT_PTR i = 0; i < m_pages.GetCount(); ++i)
        if (m_pages[i] == page) return static_cast<int>(i);
    return -1;
}
CPropertyPage* CPropertySheet::GetActivePage() const {
    if (!m_hWnd) return GetPage(static_cast<int>(m_psh.nStartPage));
    HWND active = PropSheet_GetCurrentPageHwnd(m_hWnd);
    if (!active) return nullptr;
    for (INT_PTR i = 0; i < m_pages.GetCount(); ++i) {
        auto* page = static_cast<CPropertyPage*>(m_pages[i]);
        if (page && page->m_hWnd == active) return page;
    }
    return nullptr;
}
int CPropertySheet::GetActiveIndex() const {
    return m_hWnd ? GetPageIndex(GetActivePage()) : static_cast<int>(m_psh.nStartPage);
}
BOOL CPropertySheet::SetActivePage(int page) {
    if (m_hWnd) return PropSheet_SetCurSel(m_hWnd, nullptr, page);
    m_psh.nStartPage = static_cast<UINT>(page);
    return TRUE;
}
BOOL CPropertySheet::SetActivePage(CPropertyPage* page) {
    int index = GetPageIndex(page);
    return index >= 0 && SetActivePage(index);
}
void CPropertySheet::SetTitle(LPCWSTR text, UINT style) {
    m_strCaption = text ? text : L"";
    m_psh.pszCaption = m_strCaption.GetString();
    m_psh.dwFlags = (m_psh.dwFlags & ~PSH_PROPTITLE) | (style & PSH_PROPTITLE);
    if (m_hWnd) PropSheet_SetTitle(m_hWnd, style, m_psh.pszCaption);
}
void CPropertySheet::SetWizardMode() { m_psh.dwFlags |= PSH_WIZARD; }
void CPropertySheet::SetWizardButtons(DWORD flags) {
    if (m_hWnd) ::PostMessageW(m_hWnd, PSM_SETWIZBUTTONS, 0, flags);
}
void CPropertySheet::SetFinishText(LPCWSTR text) {
    if (m_hWnd) PropSheet_SetFinishText(m_hWnd, text);
}
void CPropertySheet::AddPage(CPropertyPage* page) {
    if (!page || !page->m_pPSP) AfxThrowInvalidArgException();
    if (m_hWnd) {
        const auto size = page->m_pPSP->dwSize;
        if (size < PROPSHEETPAGEW_V1_SIZE) AfxThrowInvalidArgException();
        std::unique_ptr<BYTE[]> copy(new BYTE[size]);
        std::memcpy(copy.get(), page->m_pPSP, size);
        auto* prepared = reinterpret_cast<PROPSHEETPAGEW*>(copy.get());
        page->PreProcessPageTemplate(*prepared, IsWizard(m_psh));
        HPROPSHEETPAGE handle = ::CreatePropertySheetPageW(prepared);
        if (!handle) return;
        if (!PropSheet_AddPage(m_hWnd, handle)) {
            ::DestroyPropertySheetPage(handle);
            return;
        }
    }
    m_pages.Add(page);
}
void CPropertySheet::RemovePage(CPropertyPage* page) {
    int index = GetPageIndex(page);
    if (index >= 0) RemovePage(index);
}
void CPropertySheet::RemovePage(int page) {
    if (page < 0 || page >= m_pages.GetCount()) return;
    if (m_hWnd) PropSheet_RemovePage(m_hWnd, page, nullptr);
    m_pages.RemoveAt(page);
}
void CPropertySheet::PressButton(int button) {
    if (button == PSBTN_FINISH) m_nModalResult = 0x3025; // ID_WIZFINISH
    if (m_hWnd) ::SendMessageW(m_hWnd, PSM_PRESSBUTTON, button, 0);
}
void CPropertySheet::EndDialog(int result) {
    if (!m_hWnd) return;
    CWnd::EndModalLoop(result);
    ::PostMessageW(m_hWnd, PSM_PRESSBUTTON, PSBTN_CANCEL, 0);
}
INT_PTR CPropertySheet::DoModal() {
    if (m_hWnd || m_pages.IsEmpty()) return -1;
    const HWND owner = m_pParentWnd ? m_pParentWnd->GetSafeHwnd() : ::GetActiveWindow();
    if (m_psh.dwFlags & PSH_AEROWIZARD) return ShowAeroWizard(*this, owner);

    const bool enable = owner && ::IsWindowEnabled(owner);
    if (enable) ::EnableWindow(owner, FALSE);
    m_nModalResult = 0;
    m_nFlags |= openmfc::detail::wfContinueModal;
    const DWORD flags = m_psh.dwFlags;
    INT_PTR result = -1;
    if (CreateSheet(*this, owner)) {
        result = m_nModalResult;
        if (ContinueModal()) {
            DWORD loop = openmfc::detail::mlfShowOnIdle;
            if (GetStyle() & DS_NOIDLEMSG) loop |= openmfc::detail::mlfNoIdleMessage;
            result = RunModalLoop(loop);
        }
    }
    m_nFlags &= ~openmfc::detail::wfContinueModal;
    m_psh.dwFlags = flags;
    if (enable && ::IsWindow(owner)) {
        ::EnableWindow(owner, TRUE);
        if (m_hWnd && ::GetActiveWindow() == m_hWnd) ::SetActiveWindow(owner);
    }
    if (m_hWnd) DestroyWindow();
    return result;
}
BOOL CPropertySheet::Create(CWnd* parent, DWORD style, DWORD exStyle) {
    if (style == 0xffffffff) {
        style = DS_MODALFRAME | DS_3DLOOK | DS_CONTEXTHELP | DS_SETFONT | WS_POPUP | WS_VISIBLE | WS_CAPTION;
        if (!IsWizard(m_psh)) style |= WS_SYSMENU;      // a wizard has a button to cancel
    }
    // AfxPropSheetCallback puts the styles into the template of the sheet.
    auto* state = AfxGetThreadState();
    state->m_dwPropStyle = style;
    state->m_dwPropExStyle = exStyle;
    m_bModeless = TRUE;
    m_psh.dwFlags |= PSH_USECALLBACK;
    m_psh.pfnCallback = impl__AfxPropSheetCallback__YAHPEAUHWND____I_J_Z;
    return CreateSheet(*this, parent ? parent->GetSafeHwnd() : nullptr);
}
namespace {
RECT ChildRect(HWND parent, HWND child) {
    RECT bounds{};
    ::GetWindowRect(child, &bounds);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&bounds), 2);
    return bounds;
}

LONG TemplateHeight(const DLGTEMPLATE* dialog) {
    // DLGTEMPLATEEX has 26 bytes before the font, the last of them the height.
    const auto* words = reinterpret_cast<const short*>(dialog);
    return words[1] == -1 ? words[12] : dialog->cy;
}

// The common control never makes the pages lower than its own default. The sheet
// is as high as the highest page needs.
void ShrinkToPages(CPropertySheet& sheet) {
    const HWND window = sheet.m_hWnd;
    RECT needed{};
    const auto* page = reinterpret_cast<const BYTE*>(sheet.m_psh.ppsp);
    for (UINT i = 0; i < sheet.m_psh.nPages; ++i) {
        const auto& data = *reinterpret_cast<const PROPSHEETPAGEW*>(page);
        if (!(data.dwFlags & PSP_DLGINDIRECT) || !data.pResource) return;
        needed.bottom = (std::max)(needed.bottom, TemplateHeight(data.pResource));
        page += data.dwSize;
    }
    ::MapDialogRect(window, &needed);

    const HWND tab = PropSheet_GetTabControl(window);
    if (!tab || !needed.bottom) return;
    const RECT tabs = ChildRect(window, tab);
    RECT area = tabs;
    TabCtrl_AdjustRect(tab, FALSE, &area);
    const LONG surplus = area.bottom - area.top - needed.bottom;
    if (surplus <= 0) return;

    const auto resize = [surplus](HWND target, const RECT& bounds) {
        ::SetWindowPos(target, nullptr, 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top - surplus,
                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    };
    for (HWND child = ::GetTopWindow(window); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        const RECT bounds = ChildRect(window, child);
        if (bounds.top >= tabs.bottom)          // the buttons
            ::SetWindowPos(child, nullptr, bounds.left, bounds.top - surplus, 0, 0,
                           SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    resize(tab, tabs);
    if (const HWND active = PropSheet_GetCurrentPageHwnd(window)) resize(active, ChildRect(window, active));
    RECT whole{};
    ::GetWindowRect(window, &whole);
    resize(window, whole);
}
}

namespace {
// In a sheet that the user can resize the buttons move with the lower right corner and
// everything else grows. The pages join in when they are shown.
void AddControls(CMFCDynamicLayout& layout, HWND sheet) {
    for (HWND child = ::GetTopWindow(sheet); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        if (layout.HasItem(child)) continue;
        wchar_t type[16]{};
        ::GetClassNameW(child, type, 16);
        if (::lstrcmpiW(type, L"Button") == 0)
            layout.AddItem(child, CMFCDynamicLayout::MoveHorizontalAndVertical(100, 100), CMFCDynamicLayout::SizeNone());
        else
            layout.AddItem(child, CMFCDynamicLayout::MoveNone(), CMFCDynamicLayout::SizeHorizontalAndVertical(100, 100));
    }
}
}

void openmfc::detail::dlgcore::AddPageToLayout(CPropertySheet& sheet, HWND page) {
    auto* layout = sheet.GetDynamicLayout();
    // The first page is shown before the sheet has its size, and OnInitDialog adds it.
    if (!layout || !layout->HasItem(PropSheet_GetTabControl(sheet.m_hWnd))) return;
    if (layout->HasItem(page) || !sheet.CanAddPageToDynamicLayout()) return;
    layout->AddItem(page, CMFCDynamicLayout::MoveNone(), CMFCDynamicLayout::SizeHorizontalAndVertical(100, 100));
}

BOOL CPropertySheet::OnInitDialog() {
    const BOOL result = static_cast<BOOL>(Default());
    if (!IsWizard(m_psh)) ShrinkToPages(*this);
    if (!m_bStacked) impl__EnableStackedTabs_CPropertySheet__QEAAXH_Z(this, FALSE);
    if (m_bModeless && !IsWizard(m_psh)) {
        // A modeless sheet has no buttons and ends above their place.
        RECT sheet{}, button{};
        ::GetWindowRect(m_hWnd, &sheet);
        if (const HWND ok = ::GetDlgItem(m_hWnd, IDOK)) {
            ::GetWindowRect(ok, &button);
            ::SetWindowPos(m_hWnd, nullptr, 0, 0, sheet.right - sheet.left, button.top - sheet.top,
                           SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        for (const int id : {IDOK, IDCANCEL, 0x3021 /* ID_APPLY_NOW */, IDHELP}) {
            if (const HWND control = ::GetDlgItem(m_hWnd, id)) {
                ::ShowWindow(control, SW_HIDE);
                ::EnableWindow(control, FALSE);
            }
        }
    }
    if (auto* layout = GetDynamicLayout()) {
        AddControls(*layout, m_hWnd);
        RECT bounds{};
        ::GetWindowRect(m_hWnd, &bounds);
        m_sizeMin = {bounds.right - bounds.left, bounds.bottom - bounds.top};
    }
    if (!(GetStyle() & WS_CHILD)) CenterWindow(nullptr);
    return result;
}
BOOL CPropertySheet::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    return impl__OnCmdMsg_CPropertySheet__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this, id, code, extra, info);
}
BOOL CPropertySheet::OnCommand(WPARAM wParam, LPARAM lParam) {
    return impl__OnCommand_CPropertySheet__UEAAH_K_J_Z(this, wParam, lParam);
}
BOOL CPropertySheet::ContinueModal() {
    return impl__ContinueModal_CPropertySheet__UEAAHXZ(this);
}
BOOL CPropertySheet::PreTranslateMessage(MSG* message) {
    return impl__PreTranslateMessage_CPropertySheet__UEAAHPEAUtagMSG___Z(this, message);
}
