#include "detail/CMFCColorDialogSupport.h"
#include "detail/FeatureDialogTemplate.h"
#include <new>

extern CRuntimeClass classCMFCColorPropertySheet;
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CPropertySheet__UEAAHPEAUtagMSG___Z(CPropertySheet*, MSG*);

BEGIN_MESSAGE_MAP(CMFCColorPropertySheet, CWnd)
    ON_WM_SIZE()
END_MESSAGE_MAP()

namespace {
using openmfc::detail::FeatureDialogTemplate;
constexpr DWORD pageStyle = WS_CHILD | DS_CONTROL | DS_3DLOOK;
constexpr DWORD pickerStyle = BS_OWNERDRAW | BS_NOTIFY | WS_TABSTOP;

const DLGTEMPLATE* StandardTemplate() {
    static const auto data = [] {
        FeatureDialogTemplate d(L"Standard", 180, 145, pageStyle);
        d.Add(0x424e, L"BUTTON", L"", 4, 4, 172, 110, pickerStyle);
        d.Add(0x424c, L"BUTTON", L"", 4, 118, 172, 22, pickerStyle);
        return d;
    }();
    return data.Data();
}

const DLGTEMPLATE* CustomTemplate() {
    static const auto data = [] {
        FeatureDialogTemplate d(L"Custom", 180, 145, pageStyle);
        d.Add(0x4116, L"BUTTON", L"", 5, 6, 142, 84, pickerStyle);
        d.Add(0x424d, L"BUTTON", L"", 151, 6, 23, 84, pickerStyle);
        const wchar_t* labels[] = {L"&Red", L"&Green", L"&Blue", L"&Lum", L"&Sat", L"&Hue"};
        for (int i = 0; i < 6; ++i) {
            WORD x = i < 3 ? 5 : 93;
            WORD y = 95 + 16 * (i % 3);
            d.Add(0xffff, L"STATIC", labels[i], x, y + 2, 31, 10);
            d.Add(0x4244 + i, L"EDIT", L"", x + 34, y, 42, 13, WS_TABSTOP | ES_NUMBER, WS_EX_CLIENTEDGE);
            d.Add(0x4250 + i, UPDOWN_CLASSW, L"", x + 65, y, 11, 13,
                  UDS_ALIGNRIGHT | UDS_SETBUDDYINT | UDS_AUTOBUDDY | UDS_ARROWKEYS);
        }
        return d;
    }();
    return data.Data();
}

INT_PTR CALLBACK PageProc(HWND hwnd, UINT message, WPARAM, LPARAM lp) {
    if (message != WM_INITDIALOG) return FALSE;
    auto* page = reinterpret_cast<CPropertyPage*>(reinterpret_cast<PROPSHEETPAGEW*>(lp)->lParam);
    if (!page || !page->SubclassWindow(hwnd)) return FALSE;
    return page->OnInitDialog();
}
} // namespace

CRuntimeClass* CMFCColorPropertySheet::GetRuntimeClass() const {
    return &classCMFCColorPropertySheet;
}

BOOL CMFCColorPropertySheet::CreatePages(CWnd* parent, const CRect& bounds) {
    if (!parent || GetPageCount() != 2) return FALSE;
    PROPSHEETPAGEW pages[2]{};
    for (int i = 0; i < 2; ++i) {
        auto& p = pages[i];
        p.dwSize = sizeof(p);
        p.dwFlags = PSP_USETITLE;
        p.hInstance = AfxGetResourceHandle();
        p.pszTitle = i == 0 ? L"Standard" : L"Custom";
        p.pszTemplate = GetPage(i)->m_lpszTemplateName;
        if (!::FindResourceW(p.hInstance, p.pszTemplate, RT_DIALOG)) {
            p.dwFlags |= PSP_DLGINDIRECT;
            p.pResource = i == 0 ? StandardTemplate() : CustomTemplate();
        }
        p.lParam = reinterpret_cast<LPARAM>(GetPage(i));
        p.pfnDlgProc = PageProc;
    }
    PROPSHEETHEADERW header{};
    header.dwSize = sizeof(header);
    header.dwFlags = PSH_PROPSHEETPAGE | PSH_MODELESS | PSH_NOAPPLYNOW | PSH_NOCONTEXTHELP;
    header.hwndParent = parent->m_hWnd;
    header.hInstance = AfxGetInstanceHandle();
    header.nPages = 2;
    header.ppsp = pages;
    HWND hwnd = reinterpret_cast<HWND>(::PropertySheetW(&header));
    if (!::IsWindow(hwnd)) return FALSE;
    ::ShowWindow(hwnd, SW_HIDE);
    ::SetWindowLongPtrW(hwnd, GWL_STYLE, WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
    ::SetWindowLongPtrW(hwnd, GWL_EXSTYLE, WS_EX_CONTROLPARENT);
    ::SetParent(hwnd, parent->m_hWnd);
    ::SetWindowPos(hwnd, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
                   SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (!SubclassWindow(hwnd)) {
        ::DestroyWindow(hwnd);
        return FALSE;
    }
    OnInitDialog();
    ::ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    return TRUE;
}

BOOL CMFCColorPropertySheet::OnInitDialog() {
    BOOL result = CPropertySheet::OnInitDialog();
    if (m_hWnd) {
        for (int id : {IDOK, IDCANCEL, IDHELP}) {
            if (HWND button = ::GetDlgItem(m_hWnd, id)) ::ShowWindow(button, SW_HIDE);
        }
        ResizeControl();
    }
    return result;
}

BOOL CMFCColorPropertySheet::OnNotify(WPARAM wp, LPARAM lp, LRESULT* result) {
    if (lp && reinterpret_cast<NMHDR*>(lp)->code == TCN_SELCHANGE) ResizeControl();
    return CWnd::OnNotify(wp, lp, result);
}

BOOL CMFCColorPropertySheet::PreTranslateMessage(MSG* message) {
    if (message && m_hAccelTable && m_hWnd && ::TranslateAcceleratorW(m_hWnd, m_hAccelTable, message))
        return TRUE;
    return impl__PreTranslateMessage_CPropertySheet__UEAAHPEAUtagMSG___Z(this, message);
}

void CMFCColorPropertySheet::LoadAcceleratorTable(UINT id) {
    if (id) m_hAccelTable = ::LoadAcceleratorsW(AfxGetInstanceHandle(), MAKEINTRESOURCEW(id));
}

void CMFCColorPropertySheet::ResizeControl() {
    RECT rect{};
    if (!m_hWnd || !::GetClientRect(m_hWnd, &rect)) return;
    if (HWND tab = PropSheet_GetTabControl(m_hWnd)) {
        ::MoveWindow(tab, 0, 0, rect.right, rect.bottom, TRUE);
        TabCtrl_AdjustRect(tab, FALSE, &rect);
    }
    for (int i = 0; i < GetPageCount(); ++i) {
        auto* page = GetPage(i);
        if (page && page->m_hWnd)
            ::MoveWindow(page->m_hWnd, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
    }
}

void CMFCColorPropertySheet::OnSize(UINT, int, int) {
    impl__Default_CWnd__IEAA_JXZ(this);
    ResizeControl();
}

void CMFCColorPropertySheet::PostNcDestroy() {
    // The SDK CPropertySheet modeless flag occupies the first DWORD in the
    // retained tail. Embedded color sheets are owned by the color dialog.
    BOOL modeless;
    std::memcpy(&modeless, _propertysheet_padding, sizeof(modeless));
    if (modeless) delete this;
}

// SDK export adapters
// Symbol: ??1CMFCColorPropertySheet@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorPropertySheet__UEAA_XZ(CMFCColorPropertySheet* self) {
    self->CMFCColorPropertySheet::~CMFCColorPropertySheet();
}
// Symbol: ??0CMFCColorPropertySheet@@QEAA@IPEAVCWnd@@I@Z
extern "C" CMFCColorPropertySheet* MS_ABI impl___0CMFCColorPropertySheet__QEAA_IPEAVCWnd__I_Z(
    CMFCColorPropertySheet* self, UINT id, CWnd* parent, UINT selected) {
    return new (self) CMFCColorPropertySheet(id, parent, selected);
}
// Symbol: ??0CMFCColorPropertySheet@@QEAA@PEB_WPEAVCWnd@@I@Z
extern "C" CMFCColorPropertySheet* MS_ABI impl___0CMFCColorPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(
    CMFCColorPropertySheet* self, const wchar_t* id, CWnd* parent, UINT selected) {
    return new (self) CMFCColorPropertySheet(id, parent, selected);
}
// Symbol: ?OnNotify@CMFCColorPropertySheet@@MEAAH_K_JPEA_J@Z
extern "C" BOOL MS_ABI impl__OnNotify_CMFCColorPropertySheet__MEAAH_K_JPEA_J_Z(
    CMFCColorPropertySheet* self, WPARAM wp, LPARAM lp, LRESULT* result) {
    return self->CMFCColorPropertySheet::OnNotify(wp, lp, result);
}
// Symbol: ?PreTranslateMessage@CMFCColorPropertySheet@@MEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCColorPropertySheet__MEAAHPEAUtagMSG___Z(
    CMFCColorPropertySheet* self, MSG* message) {
    return self->CMFCColorPropertySheet::PreTranslateMessage(message);
}
// Symbol: ?OnInitDialog@CMFCColorPropertySheet@@UEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCColorPropertySheet__UEAAHXZ(CMFCColorPropertySheet* self) {
    return self->CMFCColorPropertySheet::OnInitDialog();
}
// Symbol: ?PostNcDestroy@CMFCColorPropertySheet@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CMFCColorPropertySheet__MEAAXXZ(CMFCColorPropertySheet* self) {
    self->CMFCColorPropertySheet::PostNcDestroy();
}
// Symbol: ?OnSize@CMFCColorPropertySheet@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCColorPropertySheet__IEAAXIHH_Z(
    CMFCColorPropertySheet* self, UINT type, int width, int height) {
    self->CMFCColorPropertySheet::OnSize(type, width, height);
}
// Symbol: ?LoadAcceleratorTable@CMFCColorPropertySheet@@QEAAXI@Z
extern "C" void MS_ABI impl__LoadAcceleratorTable_CMFCColorPropertySheet__QEAAXI_Z(
    CMFCColorPropertySheet* self, UINT id) {
    self->CMFCColorPropertySheet::LoadAcceleratorTable(id);
}
// Symbol: ?ResizeControl@CMFCColorPropertySheet@@IEAAXXZ
extern "C" void MS_ABI impl__ResizeControl_CMFCColorPropertySheet__IEAAXXZ(CMFCColorPropertySheet* self) {
    self->CMFCColorPropertySheet::ResizeControl();
}
