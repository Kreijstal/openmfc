// CPropertyPage — OpenMFC implementation.
// Sources: dlgcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"


#include "detail/RegcoreSupport.h"
#include "openmfc/afxole.h"
#include "detail/MessageMapEntries.h"
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" BOOL MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd*, LONGLONG*);
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);

extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    LPCWSTR name, LPCWSTR type);
extern "C" void MS_ABI impl__AfxThrowResourceException__YAXXZ();

namespace openmfc::detail::dlgcore {
HGLOBAL PageTemplateWithSystemFont(const DLGTEMPLATE* dialog);
void AddPageToLayout(CPropertySheet& sheet, HWND page);
}

extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" UINT CALLBACK impl__AfxPropPageCallback__YAIPEAUHWND____IPEAU_PROPSHEETPAGEW___Z(HWND, UINT, PROPSHEETPAGEW*);

extern "C" HBRUSH MS_ABI impl__OnCtlColor_CPropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CPropertyPage* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor);
OPENMFC_BEGIN_MESSAGE_MAP(CPropertyPage, CDialog)
    OPENMFC_EXPORTED_HANDLER(0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_CPropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z)
END_MESSAGE_MAP()

CPropertyPage::CPropertyPage() : CPropertyPage(static_cast<LPCWSTR>(nullptr), 0) {}
CPropertyPage::CPropertyPage(UINT id, UINT caption, DWORD size)
    : CPropertyPage(MAKEINTRESOURCEW(id), caption, 0, 0, size) {}
CPropertyPage::CPropertyPage(LPCWSTR name, UINT caption, DWORD size)
    : CPropertyPage(name, caption, 0, 0, size) {}
CPropertyPage::CPropertyPage(UINT id, UINT caption, UINT title, UINT subtitle, DWORD size)
    : CPropertyPage(MAKEINTRESOURCEW(id), caption, title, subtitle, size) {}
CPropertyPage::CPropertyPage(LPCWSTR name, UINT caption, UINT title, UINT subtitle, DWORD size) {
    AllocPSP(size);
    CommonConstruct(name, caption, title, subtitle);
}

CPropertyPage::~CPropertyPage() {
    if (m_hWnd) DestroyWindow();
    Cleanup();
    if (m_hDialogTemplate) ::GlobalFree(m_hDialogTemplate);
    delete[] reinterpret_cast<BYTE*>(m_pPSP);
}

void CPropertyPage::AllocPSP(DWORD size) {
    if (!size) size = sizeof(PROPSHEETPAGEW);
    // Older common controls accept the smaller V1 and V2 page structures.
    const auto bytes = size > sizeof(PROPSHEETPAGEW) ? size : sizeof(PROPSHEETPAGEW);
    auto* page = reinterpret_cast<PROPSHEETPAGEW*>(new BYTE[bytes]{});
    page->dwSize = size;
    delete[] reinterpret_cast<BYTE*>(m_pPSP);
    m_pPSP = page;
}

void CPropertyPage::CommonConstruct(LPCWSTR name, UINT caption, UINT title, UINT subtitle) {
    Cleanup();
    m_lpszTemplateName = name;
    m_nIDHelp = IS_INTRESOURCE(name) ? LOWORD(reinterpret_cast<UINT_PTR>(name)) : 0;
    m_bFirstSetActive = TRUE;
    if (!m_pPSP) AllocPSP(0);
    auto& psp = *m_pPSP;
    const DWORD size = psp.dwSize;
    psp = {};
    psp.dwSize = size;
    psp.dwFlags = PSP_USECALLBACK;
    if (impl__AfxHelpEnabled__YAHXZ()) psp.dwFlags |= PSP_HASHELP;
    psp.hInstance = name ? impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_DIALOG) : nullptr;
    psp.pszTemplate = name;
    psp.pfnDlgProc = impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z;
    psp.pfnCallback = impl__AfxPropPageCallback__YAIPEAUHWND____IPEAU_PROPSHEETPAGEW___Z;
    psp.lParam = reinterpret_cast<LPARAM>(this);
    m_strCaption.Empty();
    m_strHeaderTitle.Empty();
    m_strHeaderSubTitle.Empty();
    if (caption) {
        m_strCaption.LoadString(caption);
        psp.dwFlags |= PSP_USETITLE;
        psp.pszTitle = m_strCaption.GetString();
    }
    if (title) {
        m_strHeaderTitle.LoadString(title);
        psp.dwFlags |= PSP_USEHEADERTITLE;
        psp.pszHeaderTitle = m_strHeaderTitle.GetString();
    }
    if (subtitle) {
        m_strHeaderSubTitle.LoadString(subtitle);
        psp.dwFlags |= PSP_USEHEADERSUBTITLE;
        psp.pszHeaderSubTitle = m_strHeaderSubTitle.GetString();
    }
}

void CPropertyPage::Cleanup() {
    auto* info = m_pOccDialogInfo;
    m_pOccDialogInfo = nullptr;
    if (!info) return;
    if (auto* manager = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager)
        manager->PostCreateDialog(info);
    delete info;
}

const DLGTEMPLATE* CPropertyPage::InitDialogInfo(const DLGTEMPLATE* source) {
    Cleanup();
    auto* manager = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager;
    if (!manager || !source) return source;
    m_pOccDialogInfo = new _AFX_OCC_DIALOG_INFO{};
    return manager->PreCreateDialog(m_pOccDialogInfo, source);
}

void CPropertyPage::PreProcessPageTemplate(PROPSHEETPAGEW& page, BOOL) {
    const DLGTEMPLATE* source = nullptr;
    if (page.dwFlags & PSP_DLGINDIRECT) {
        source = page.pResource;
    } else if (page.pszTemplate) {
        auto module = page.hInstance ? page.hInstance : AfxGetInstanceHandle();
        HRSRC res = ::FindResourceW(module, page.pszTemplate, RT_DIALOG);
        if (res) source = static_cast<const DLGTEMPLATE*>(::LockResource(::LoadResource(module, res)));
    }
    if (!source) {
        impl__AfxThrowResourceException__YAXXZ();
        return;
    }
    const auto* prepared = InitDialogInfo(source);
    if (!prepared) {
        impl__AfxThrowResourceException__YAXXZ();
        return;
    }
    if (const HGLOBAL copy = PageTemplateWithSystemFont(prepared)) {
        if (m_hDialogTemplate) ::GlobalFree(m_hDialogTemplate);
        m_hDialogTemplate = copy;
        prepared = static_cast<const DLGTEMPLATE*>(::LockResource(copy));
    }
    page.dwFlags |= PSP_DLGINDIRECT;
    page.pResource = prepared;
}

LRESULT CPropertyPage::MapWizardResult(LRESULT value) {
    if (value == 0 || value == -1) return value;
    auto* sheet = GetParentSheet();
    if (!sheet || !(sheet->m_psh.dwFlags & PSH_PROPSHEETPAGE)) return value;
    auto* page = sheet->m_psh.ppsp;
    for (UINT i = 0; page && i < sheet->m_psh.nPages; ++i) {
        auto* original = reinterpret_cast<CPropertyPage*>(page->lParam);
        if (original && sheet->GetPageIndex(original) >= 0 &&
            reinterpret_cast<LRESULT>(original->GetPSP().pszTemplate) == value)
            return reinterpret_cast<LRESULT>(page->pszTemplate);
        page = reinterpret_cast<const PROPSHEETPAGEW*>(
            reinterpret_cast<const BYTE*>(page) + page->dwSize);
    }
    return value;
}

BOOL CPropertyPage::PreTranslateMessage(MSG* message) {
    return CDialog::PreTranslateMessage(message);
}

BOOL CPropertyPage::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* result) {
    if (!lParam || !result) return FALSE;
    auto* header = reinterpret_cast<NMHDR*>(lParam);
    switch (header->code) {
    case PSN_SETACTIVE:
        *result = OnSetActive() ? 0 : -1;
        if (auto* sheet = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_hWnd)));
            *result == 0 && sheet && sheet->IsKindOf(CPropertySheet::GetThisClass()))
            AddPageToLayout(*static_cast<CPropertySheet*>(sheet), m_hWnd);
        break;
    case PSN_KILLACTIVE: *result = !OnKillActive(); break;
    case PSN_APPLY: *result = OnApply() ? PSNRET_NOERROR : PSNRET_INVALID; break;
    case PSN_RESET: OnReset(); *result = 0; break;
    case PSN_QUERYCANCEL: *result = !OnQueryCancel(); break;
    case PSN_WIZBACK: *result = MapWizardResult(OnWizardBack()); break;
    case PSN_WIZNEXT: *result = MapWizardResult(OnWizardNext()); break;
    case PSN_WIZFINISH: *result = reinterpret_cast<LRESULT>(OnWizardFinishEx()); break;
    default: return CDialog::OnNotify(wParam, lParam, result);
    }
    return TRUE;
}

BOOL CPropertyPage::OnSetActive() {
    if (m_bFirstSetActive) m_bFirstSetActive = FALSE;
    else UpdateData(FALSE);
    return TRUE;
}
BOOL CPropertyPage::OnKillActive() { return UpdateData(TRUE); }
void CPropertyPage::OnOK() {}
void CPropertyPage::OnCancel() {}
BOOL CPropertyPage::OnApply() { OnOK(); return TRUE; }
void CPropertyPage::OnReset() { OnCancel(); }
BOOL CPropertyPage::OnQueryCancel() { return TRUE; }
LRESULT CPropertyPage::OnWizardBack() { return 0; }
LRESULT CPropertyPage::OnWizardNext() { return 0; }
BOOL CPropertyPage::OnWizardFinish() {
    if (!UpdateData(TRUE)) return FALSE;
    auto* sheet = GetParentSheet();
    if (sheet && sheet->m_hWnd && sheet->m_bModeless &&
        (sheet->m_psh.dwFlags & (PSH_WIZARD | PSH_WIZARD97)))
        ::PostMessageW(sheet->m_hWnd, WM_NULL, 0, 0);
    return TRUE;
}
HWND CPropertyPage::OnWizardFinishEx() {
    return reinterpret_cast<HWND>(static_cast<INT_PTR>(!OnWizardFinish()));
}

void CPropertyPage::SetModified(BOOL changed) {
    auto* sheet = GetParentSheet();
    if (sheet && sheet->m_hWnd)
        ::SendMessageW(sheet->m_hWnd, changed ? PSM_CHANGED : PSM_UNCHANGED, reinterpret_cast<WPARAM>(m_hWnd), 0);
}
int CPropertyPage::QuerySiblings(WPARAM wParam, LPARAM lParam) {
    auto* sheet = GetParentSheet();
    return sheet && sheet->m_hWnd
        ? static_cast<int>(::SendMessageW(sheet->m_hWnd, PSM_QUERYSIBLINGS, wParam, lParam)) : 0;
}
void CPropertyPage::CancelToClose() {
    auto* sheet = GetParentSheet();
    if (sheet && sheet->m_hWnd) ::SendMessageW(sheet->m_hWnd, PSM_CANCELTOCLOSE, 0, 0);
}
CPropertySheet* CPropertyPage::GetParentSheet() {
    if (!m_hWnd) return nullptr;
    HWND parent = ::GetParent(m_hWnd);
    auto* sheet = static_cast<CWnd*>(CWnd::FromHandlePermanent(parent));
    return sheet && sheet->IsKindOf(RUNTIME_CLASS(CPropertySheet))
        ? static_cast<CPropertySheet*>(sheet) : nullptr;
}

extern "C" void MS_ABI impl__CommonConstruct_CPropertyPage__IEAAXPEB_WI_Z(
    CPropertyPage* pThis, const wchar_t* lpszTemplateName, UINT nIDCaption) {
    pThis->CommonConstruct(lpszTemplateName, nIDCaption);
}
extern "C" void MS_ABI impl__CommonConstruct_CPropertyPage__IEAAXPEB_WIII_Z(
    CPropertyPage* pThis, const wchar_t* lpszTemplateName, UINT nIDCaption, UINT nIDHeaderTitle, UINT nIDHeaderSubTitle) {
    pThis->CommonConstruct(lpszTemplateName, nIDCaption, nIDHeaderTitle, nIDHeaderSubTitle);
}
extern "C" void MS_ABI impl__Construct_CPropertyPage__QEAAXII_Z(
    CPropertyPage* pThis, UINT nIDTemplate, UINT nIDCaption) {
    pThis->CommonConstruct(MAKEINTRESOURCEW(nIDTemplate), nIDCaption);
}
extern "C" void MS_ABI impl__Construct_CPropertyPage__QEAAXIIII_Z(
    CPropertyPage* pThis, UINT nIDTemplate, UINT nIDCaption, UINT nIDHeaderTitle, UINT nIDHeaderSubTitle) {
    pThis->CommonConstruct(MAKEINTRESOURCEW(nIDTemplate), nIDCaption, nIDHeaderTitle, nIDHeaderSubTitle);
}
extern "C" void MS_ABI impl__Construct_CPropertyPage__QEAAXPEB_WI_Z(
    CPropertyPage* pThis, const wchar_t* lpszTemplateName, UINT nIDCaption) {
    pThis->CommonConstruct(lpszTemplateName, nIDCaption);
}
extern "C" void MS_ABI impl__Construct_CPropertyPage__QEAAXPEB_WIII_Z(
    CPropertyPage* pThis, const wchar_t* lpszTemplateName, UINT nIDCaption, UINT nIDHeaderTitle, UINT nIDHeaderSubTitle) {
    pThis->CommonConstruct(lpszTemplateName, nIDCaption, nIDHeaderTitle, nIDHeaderSubTitle);
}
extern "C" void MS_ABI impl__Cleanup_CPropertyPage__IEAAXXZ(CPropertyPage* pThis) {
    pThis->CPropertyPage::Cleanup();
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CPropertyPage__MEBAPEBUAFX_MSGMAP__XZ(
    const CPropertyPage* pThis) {
    return pThis->CPropertyPage::GetMessageMap();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPropertyPage__UEBAPEAUCRuntimeClass__XZ(
    const CPropertyPage* pThis) {
    return CPropertyPage::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPropertyPage__SAPEAUCRuntimeClass__XZ() {
    return CPropertyPage::GetThisClass();
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CPropertyPage__KAPEBUAFX_MSGMAP__XZ() {
    return CPropertyPage::GetThisMessageMap();
}
extern "C" void MS_ABI impl__AllocPSP_CPropertyPage__IEAAXK_Z(CPropertyPage* pThis, DWORD dwSize) {
    pThis->CPropertyPage::AllocPSP(dwSize);
}
extern "C" void MS_ABI impl__EndDialog_CPropertyPage__QEAAXH_Z(CPropertyPage* pThis, int nEndID) {
    CPropertySheet* pSheet = pThis ? pThis->GetParentSheet() : nullptr;
    if (pSheet) {
        pSheet->EndDialog(nEndID);
    } else if (pThis && pThis->m_hWnd) {
        ::EndDialog(pThis->m_hWnd, nEndID);
    }
}
extern "C" const DLGTEMPLATE* MS_ABI impl__InitDialogInfo_CPropertyPage__IEAAPEBUDLGTEMPLATE__PEBU2__Z(
    CPropertyPage* pThis, const DLGTEMPLATE* pTemplate) {
    return pThis->CPropertyPage::InitDialogInfo(pTemplate);
}
extern "C" int MS_ABI impl__IsButtonEnabled_CPropertyPage__IEAAHH_Z(CPropertyPage* pThis, int nButton) {
    CPropertySheet* pSheet = pThis ? pThis->GetParentSheet() : nullptr;
    HWND hButton = pSheet && pSheet->m_hWnd ? ::GetDlgItem(pSheet->m_hWnd, nButton) : nullptr;
    return hButton ? ::IsWindowEnabled(hButton) : FALSE;
}
extern "C" LRESULT MS_ABI impl__MapWizardResult_CPropertyPage__IEAA_J_J_Z(CPropertyPage* pThis, LRESULT result) {
    return pThis->CPropertyPage::MapWizardResult(result);
}
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CPropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CPropertyPage* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    (void)pDC;
    (void)nCtlColor;
    LONGLONG result = 0;
    if (pWnd && impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(pWnd, &result))
        return reinterpret_cast<HBRUSH>(result);
    return reinterpret_cast<HBRUSH>(impl__Default_CWnd__IEAA_JXZ(pThis));
}
extern "C" int MS_ABI impl__OnNotify_CPropertyPage__MEAAH_K_JPEA_J_Z(
    CPropertyPage* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult) {
    return pThis->CPropertyPage::OnNotify(wParam, lParam, pResult);
}
extern "C" HWND MS_ABI impl__OnWizardFinishEx_CPropertyPage__UEAAPEAUHWND____XZ(CPropertyPage* pThis) {
    return pThis->CPropertyPage::OnWizardFinishEx();
}
extern "C" PROPSHEETPAGEW& MS_ABI impl__GetPSP_CPropertyPage__QEAAAEAU_PROPSHEETPAGEW__XZ(CPropertyPage* pThis) {
    return pThis->CPropertyPage::GetPSP();
}
extern "C" const PROPSHEETPAGEW& MS_ABI impl__GetPSP_CPropertyPage__QEBAAEBU_PROPSHEETPAGEW__XZ(const CPropertyPage* pThis) {
    return pThis->CPropertyPage::GetPSP();
}
extern "C" void MS_ABI impl__PreProcessPageTemplate_CPropertyPage__IEAAXAEAU_PROPSHEETPAGEW__H_Z(
    CPropertyPage* pThis, PROPSHEETPAGEW& psp, int bWizard) {
    pThis->CPropertyPage::PreProcessPageTemplate(psp, bWizard);
}
extern "C" int MS_ABI impl__PreTranslateMessage_CPropertyPage__MEAAHPEAUtagMSG___Z(
    CPropertyPage* pThis, MSG* pMsg) {
    return pThis->CPropertyPage::PreTranslateMessage(pMsg);
}
