
#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"
#include "detail/WindowModalSupport.h"


#include <cstddef>
#include <memory>
#include "detail/MessageMapEntries.h"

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
    if (pThis) pThis->EndDialog(IDCANCEL);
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
    (void)lpMMI;   // retail reads lpMMI only in the omitted clamp; Default() takes no arguments
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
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
    CPropertySheet* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis && pThis->GetSafeHwnd()
        ? ::DefWindowProcW(pThis->GetSafeHwnd(), DM_SETDEFID, wParam, lParam)
        : 0;
}
// Symbol: ?OnSysCommand@CPropertySheet@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CPropertySheet__IEAAXI_J_Z(
    CPropertySheet* pThis, UINT nID, LPARAM lParam) {
    (void)lParam;
    if (pThis && ((nID & 0xFFF0) == SC_CLOSE)) {
        pThis->EndDialog(IDCANCEL);
    }
}
// Symbol: ?PreTranslateMessage@CPropertySheet@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CPropertySheet__UEAAHPEAUtagMSG___Z(
    CPropertySheet* pThis, MSG* pMsg) {
    if (pThis && pThis->m_hWnd && pMsg) {
        return ::IsDialogMessageW(pThis->m_hWnd, pMsg);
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

// A property sheet can be opened from another sheet's initialization handler.
struct PendingSheet {
    CPropertySheet* previous = g_pendingPropertySheet;
    explicit PendingSheet(CPropertySheet* sheet) { g_pendingPropertySheet = sheet; }
    ~PendingSheet() { g_pendingPropertySheet = previous; }
};

INT_PTR ShowSheet(CPropertySheet* sheet, bool modeless, CWnd* parent) {
    if (sheet->m_hWnd || sheet->m_pages.IsEmpty()) return -1;
    sheet->BuildPropPageArray();
    sheet->m_bModeless = modeless;
    auto& header = sheet->m_psh;
    header.dwFlags |= PSH_USECALLBACK;
    // MFC runs its own modal loop except for the Aero wizard, which
    // requires the common control's native modal loop.
    const bool nativeModal = !modeless && (header.dwFlags & PSH_AEROWIZARD);
    if (!nativeModal) header.dwFlags |= PSH_MODELESS;
    else header.dwFlags &= ~PSH_MODELESS;
    header.pfnCallback = PropSheetCallback;
    if (!header.hInstance) header.hInstance = AfxGetInstanceHandle();
    header.hwndParent = parent ? parent->GetSafeHwnd() : ::GetActiveWindow();
    INT_PTR result;
    {
        PendingSheet pending(sheet);
        result = ::PropertySheetW(&header);
    }
    if (!modeless) header.dwFlags &= ~PSH_MODELESS;
    if (!nativeModal && result != 0 && result != -1) {
        if (!sheet->m_hWnd) sheet->Attach(reinterpret_cast<HWND>(result));
        // At PSCB_INITIALIZED the common control can still be building
        // the first page. Client initialization may change or submit it.
        sheet->OnInitDialog();
    }
    return result;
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
    EndModalLoop(result);
    ::PostMessageW(m_hWnd, PSM_PRESSBUTTON, PSBTN_CANCEL, 0);
}
INT_PTR CPropertySheet::DoModal() {
    if (m_hWnd || m_pages.IsEmpty()) return -1;
    if (m_psh.dwFlags & PSH_AEROWIZARD) return ShowSheet(this, false, m_pParentWnd);
    struct ModalOwner {
        HWND owner;
        bool enable;
        explicit ModalOwner(HWND hwnd) : owner(hwnd), enable(hwnd && ::IsWindowEnabled(hwnd)) {
            if (enable) ::EnableWindow(owner, FALSE);
        }
        ~ModalOwner() {
            if (enable && ::IsWindow(owner)) {
                ::EnableWindow(owner, TRUE);
                ::SetActiveWindow(owner);
            }
        }
    } owner(m_pParentWnd ? m_pParentWnd->GetSafeHwnd() : ::GetActiveWindow());
    m_nModalResult = 0;
    m_nFlags |= openmfc::detail::wfContinueModal;
    INT_PTR created = ShowSheet(this, false, m_pParentWnd);
    INT_PTR result = m_nModalResult;
    if (created == 0 || created == -1) result = -1;
    else if (ContinueModal()) {
        DWORD flags = openmfc::detail::mlfShowOnIdle;
        if (GetStyle() & DS_NOIDLEMSG) flags |= openmfc::detail::mlfNoIdleMessage;
        result = RunModalLoop(flags);
    }
    m_nFlags &= ~(openmfc::detail::wfContinueModal | openmfc::detail::wfModalLoop);
    if (m_hWnd) DestroyWindow();
    return result;
}
BOOL CPropertySheet::Create(CWnd* parent, DWORD style, DWORD exStyle) {
    if (parent) m_pParentWnd = parent;
    INT_PTR result = ShowSheet(this, true, m_pParentWnd);
    if (result == 0 || result == -1) return FALSE;
    if (!m_hWnd) return FALSE;
    if (style != 0xffffffff) ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, style);
    if (exStyle) ::SetWindowLongPtrW(m_hWnd, GWL_EXSTYLE, exStyle);
    if (style != 0xffffffff || exStyle) {
        UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
        if (style != 0xffffffff) flags |= (style & WS_VISIBLE) ? SWP_SHOWWINDOW : SWP_HIDEWINDOW;
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0, flags);
    }
    return TRUE;
}
BOOL CPropertySheet::OnInitDialog() {
    RECT bounds{};
    if (m_hWnd && ::GetWindowRect(m_hWnd, &bounds)) {
        m_sizeMin = {bounds.right - bounds.left, bounds.bottom - bounds.top};
        impl__EnableStackedTabs_CPropertySheet__QEAAXH_Z(this, m_bStacked);
    }
    return TRUE;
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
