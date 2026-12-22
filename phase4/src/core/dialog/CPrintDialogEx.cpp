#define OPENMFC_APPCORE_IMPL
#include "detail/DlgcommonSupport.h"
#include "detail/Other12MsgmapSupport.h"

static_assert(sizeof(CPrintDialogEx) == 0x1d0);
static_assert(offsetof(CPrintDialogEx, m_pdex) == 0x140);
static_assert(offsetof(CPrintDialogEx, m_pUnkSite) == 0x1c8);

extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND, HWND*);
extern "C" void MS_ABI impl__DoEnableModeless_CWinApp__SAXH_Z(int);
extern "C" HWND MS_ABI impl__Detach_CWnd__QEAAPEAUHWND____XZ(CWnd*);

// Symbol: ??0CPrintDialogEx@@QEAA@KPEAVCWnd@@@Z
CPrintDialogEx::CPrintDialogEx(DWORD flags, CWnd* parent)
    : m_pdex{}, m_pUnkSite(nullptr) {
    m_pParentWnd = parent;
    m_pdex.lStructSize = sizeof(m_pdex);
    m_pdex.Flags = flags;
    m_pdex.nStartPage = START_PAGE_GENERAL;
}

CPrintDialogEx::~CPrintDialogEx() {
    if (m_pUnkSite) m_pUnkSite->Release();
}

const AFX_MSGMAP* CPrintDialogEx::GetMessageMap() const {
    return &classCPrintDialogEx_msgmap;
}

intptr_t CPrintDialogEx::DoModal() {
    m_pdex.hwndOwner = PreModal();
    m_pdex.lpCallback = static_cast<IPrintDialogCallback*>(this);
    const HRESULT hr = ::PrintDlgExW(&m_pdex);
    PostModal();
    return FAILED(hr) ? -1 : (m_pdex.dwResultAction == PD_RESULT_CANCEL ? IDCANCEL : IDOK);
}

int CPrintDialogEx::GetCopies() const { return (int)m_pdex.nCopies; }
int CPrintDialogEx::GetFromPage() const {
    return (m_pdex.nPageRanges > 0 && m_pdex.lpPageRanges) ? (int)m_pdex.lpPageRanges[0].nFromPage : 0;
}
int CPrintDialogEx::GetToPage() const {
    return (m_pdex.nPageRanges > 0 && m_pdex.lpPageRanges) ? (int)m_pdex.lpPageRanges[0].nToPage : 0;
}
// Symbol: ?GetDeviceName@CPrintDialogEx@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialogEx::GetDeviceName() const {
    CString str;
    if (m_pdex.hDevNames) {
        DEVNAMES* pDevNames = (DEVNAMES*)::GlobalLock(m_pdex.hDevNames);
        if (pDevNames) {
            str = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDeviceOffset;
            ::GlobalUnlock(m_pdex.hDevNames);
        }
    }
    return str;
}
// Symbol: ?GetDriverName@CPrintDialogEx@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialogEx::GetDriverName() const {
    CString str;
    if (m_pdex.hDevNames) {
        DEVNAMES* pDevNames = (DEVNAMES*)::GlobalLock(m_pdex.hDevNames);
        if (pDevNames) {
            str = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDriverOffset;
            ::GlobalUnlock(m_pdex.hDevNames);
        }
    }
    return str;
}
// Symbol: ?GetPortName@CPrintDialogEx@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialogEx::GetPortName() const {
    CString str;
    if (m_pdex.hDevNames) {
        DEVNAMES* pDevNames = (DEVNAMES*)::GlobalLock(m_pdex.hDevNames);
        if (pDevNames) {
            str = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wOutputOffset;
            ::GlobalUnlock(m_pdex.hDevNames);
        }
    }
    return str;
}
HDC CPrintDialogEx::GetPrinterDC() const { return m_pdex.hDC; }
HDC CPrintDialogEx::CreatePrinterDC() {
    if (m_pdex.hDC) {
        return m_pdex.hDC;
    }
    if (!m_pdex.hDevMode || !m_pdex.hDevNames) {
        return nullptr;
    }

    DEVMODEW* pDevMode = static_cast<DEVMODEW*>(::GlobalLock(m_pdex.hDevMode));
    DEVNAMES* pDevNames = static_cast<DEVNAMES*>(::GlobalLock(m_pdex.hDevNames));
    if (!pDevMode || !pDevNames) {
        if (pDevMode) ::GlobalUnlock(m_pdex.hDevMode);
        if (pDevNames) ::GlobalUnlock(m_pdex.hDevNames);
        return nullptr;
    }

    const wchar_t* pDriver = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDriverOffset;
    const wchar_t* pDevice = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDeviceOffset;
    const wchar_t* pOutput = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wOutputOffset;
    HDC hdc = ::CreateDCW(pDriver, pDevice, pOutput, pDevMode);

    ::GlobalUnlock(m_pdex.hDevNames);
    ::GlobalUnlock(m_pdex.hDevMode);

    m_pdex.hDC = hdc;
    return hdc;
}
int CPrintDialogEx::GetPortrait() const {
    if (m_pdex.hDevMode) {
        DEVMODEW* pDevMode = (DEVMODEW*)::GlobalLock(m_pdex.hDevMode);
        if (pDevMode) {
            int portrait = (pDevMode->dmOrientation == DMORIENT_PORTRAIT);
            ::GlobalUnlock(m_pdex.hDevMode);
            return portrait;
        }
    }
    return 1;
}
LPDEVMODEW CPrintDialogEx::GetDevMode() const {
    if (m_pdex.hDevMode) return (LPDEVMODEW)::GlobalLock(m_pdex.hDevMode);
    return nullptr;
}
void CPrintDialogEx::SetPageRange(int nMinPage, int nMaxPage, BOOL bPageRange) {
    m_pdex.nMinPage = nMinPage;
    m_pdex.nMaxPage = nMaxPage;
    if (bPageRange) m_pdex.Flags |= PD_PAGENUMS;
}

// Symbol: ?GetDefaults@CPrintDialogEx@@QEAAHXZ
BOOL CPrintDialogEx::GetDefaults() {
    m_pdex.Flags |= PD_RETURNDEFAULT;
    if (!m_hWnd) {
        m_pdex.hwndOwner = impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(
            m_pParentWnd ? m_pParentWnd->m_hWnd : nullptr, &m_hWndTop);
    }
    return SUCCEEDED(::PrintDlgExW(&m_pdex));
}

// Symbol: ?PreModal@CPrintDialogEx@@QEAAPEAUHWND__@@XZ
HWND CPrintDialogEx::PreModal() {
    if (AfxGetApp()) impl__DoEnableModeless_CWinApp__SAXH_Z(FALSE);
    return impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(
        m_pParentWnd ? m_pParentWnd->m_hWnd : nullptr, &m_hWndTop);
}

// Symbol: ?PostModal@CPrintDialogEx@@QEAAXXZ
void CPrintDialogEx::PostModal() {
    if (m_hWnd) impl__Detach_CWnd__QEAAPEAUHWND____XZ(this);
    if (::IsWindow(m_hWndTop)) ::EnableWindow(m_hWndTop, TRUE);
    m_hWndTop = nullptr;
    if (AfxGetApp()) impl__DoEnableModeless_CWinApp__SAXH_Z(TRUE);
}

// Symbol: ?DefWindowProcW@CPrintDialogEx@@UEAA_JI_K_J@Z
LRESULT CPrintDialogEx::DefWindowProcW(UINT, WPARAM, LPARAM) { return 0; }

// The dialog owns the lifetime of both embedded callback interfaces.
// Symbol: ?AddRef@CPrintDialogEx@@UEAAKXZ
ULONG STDMETHODCALLTYPE CPrintDialogEx::AddRef() { return 1; }
// Symbol: ?Release@CPrintDialogEx@@UEAAKXZ
ULONG STDMETHODCALLTYPE CPrintDialogEx::Release() { return 1; }
// Symbol: ?InitDone@CPrintDialogEx@@UEAAJXZ
HRESULT STDMETHODCALLTYPE CPrintDialogEx::InitDone() { return S_FALSE; }
// Symbol: ?SelectionChange@CPrintDialogEx@@UEAAJXZ
HRESULT STDMETHODCALLTYPE CPrintDialogEx::SelectionChange() { return S_FALSE; }

// Symbol: ?QueryInterface@CPrintDialogEx@@UEAAJAEBU_GUID@@PEAPEAX@Z
HRESULT STDMETHODCALLTYPE CPrintDialogEx::QueryInterface(REFIID iid, void** object) {
    if (!object) return E_POINTER;
    if (iid == IID_IUnknown || iid == IID_IPrintDialogCallback)
        *object = static_cast<IPrintDialogCallback*>(this);
    else if (iid == IID_IObjectWithSite)
        *object = static_cast<IObjectWithSite*>(this);
    else
        return E_NOINTERFACE;
    return S_OK;
}

// Symbol: ?SetSite@CPrintDialogEx@@UEAAJPEAUIUnknown@@@Z
HRESULT STDMETHODCALLTYPE CPrintDialogEx::SetSite(IUnknown* site) {
    if (site) site->AddRef();
    if (m_pUnkSite) m_pUnkSite->Release();
    m_pUnkSite = site;
    return S_OK;
}

// Symbol: ?GetSite@CPrintDialogEx@@UEAAJAEBU_GUID@@PEAPEAX@Z
HRESULT STDMETHODCALLTYPE CPrintDialogEx::GetSite(REFIID iid, void** site) {
    if (!site) return E_POINTER;
    if (m_pUnkSite) return m_pUnkSite->QueryInterface(iid, site);
    *site = nullptr;
    return E_FAIL;
}
