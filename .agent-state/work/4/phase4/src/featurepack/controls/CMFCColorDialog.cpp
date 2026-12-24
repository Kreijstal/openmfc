#include "detail/CMFCColorDialogSupport.h"
#include "detail/DialogExMembers.h"
#include "detail/DlgcoreSupport.h"
#include <cwchar>
#include <new>
#include "detail/MessageMapEntries.h"

extern "C" BOOL MS_ABI impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z(CDialogEx*, MSG*);
extern "C" void MS_ABI impl__OnDestroy_CDialogEx__IEAAXXZ(CDialogEx*);
extern "C" void MS_ABI impl__OnSysColorChange_CDialogEx__IEAAXXZ(CDialogEx*);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCColorDialog, CDialogEx)
    ON_WM_DESTROY()
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_SETCURSOR()
    ON_COMMAND(0x4295, &CMFCColorDialog::OnColorSelect)
    OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &CMFCColorDialog::OnSysColorChange)
END_MESSAGE_MAP()

CMFCColorDialog::~CMFCColorDialog() {
    if (m_hWnd) DestroyWindow();
    ClearPages();
    if (m_pPalette && !m_bIsMyPalette) m_pPalette->Detach();
    delete m_pPalette;
    openmfc::detail::DestroyMembers(this);
}

void CMFCColorDialog::ClearPages() {
    if (m_pPropSheet && m_pPropSheet->m_hWnd) m_pPropSheet->DestroyWindow();
    delete m_pPropSheet;
    delete m_pColourSheetOne;
    delete m_pColourSheetTwo;
    m_pPropSheet = nullptr;
    m_pColourSheetOne = nullptr;
    m_pColourSheetTwo = nullptr;
}

void CMFCColorDialog::DoDataExchange(CDataExchange* exchange) {
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x4295, &m_btnColorSelect);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x424a, &m_wndStaticPlaceHolder);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x4116, &m_wndColors);
}

BOOL CMFCColorDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    RebuildPalette();
    m_wndColors.m_pPalette = m_pPalette;
    m_wndColors.m_nType = CMFCColorPickerCtrl::CURRENT;
    SetCurrentColor(m_CurrentColor);
    SetNewColor(m_NewColor);

    CRect rect;
    if (!::GetWindowRect(m_wndStaticPlaceHolder.m_hWnd, reinterpret_cast<RECT*>(&rect))) return TRUE;
    ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    ::ShowWindow(m_wndStaticPlaceHolder.m_hWnd, SW_HIDE);
    m_pColourSheetOne = new CMFCStandardColorsPropertyPage;
    m_pColourSheetTwo = new CMFCCustomColorsPropertyPage;
    m_pColourSheetOne->m_pDialog = this;
    m_pColourSheetTwo->m_pDialog = this;
    SetPageOne(GetRValue(m_NewColor), GetGValue(m_NewColor), GetBValue(m_NewColor));
    SetPageTwo(GetRValue(m_NewColor), GetGValue(m_NewColor), GetBValue(m_NewColor));
    m_pPropSheet = new CMFCColorPropertySheet(L"", this);
    m_pPropSheet->AddPage(m_pColourSheetOne);
    m_pPropSheet->AddPage(m_pColourSheetTwo);
    if (!m_pPropSheet->CreatePages(this, rect)) {
        m_pPropSheet = nullptr;   // it has deleted itself
        ClearPages();
        EndDialog(IDCANCEL);
    }
    return TRUE;
}

void CMFCColorDialog::OnDestroy() {
    StopPicker(FALSE);
    ClearPages();
    if (m_bIsMyPalette) {
        delete m_pPalette;
        m_pPalette = nullptr;
        m_wndColors.m_pPalette = nullptr;
    }
    impl__OnDestroy_CDialogEx__IEAAXXZ(this);
}

void CMFCColorDialog::OnSysColorChange() {
    impl__OnSysColorChange_CDialogEx__IEAAXXZ(this);
    if (m_bIsMyPalette && m_pPalette) {
        m_pPalette->DeleteObject();
        RebuildPalette();
    }
    if (m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

void CMFCColorDialog::OnColorSelect() {
    if (m_bPickerMode || !m_hWnd) return;
    ::SetCapture(m_hWnd);
    m_bPickerMode = ::GetCapture() == m_hWnd;
    if (m_bPickerMode) ::SetCursor(m_hcurPicker);
}

void CMFCColorDialog::StopPicker(BOOL accept) {
    if (!m_bPickerMode) return;
    m_bPickerMode = FALSE;
    if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    if (!accept) SetNewColor(m_CurrentColor);
    SetPageOne(GetRValue(m_NewColor), GetGValue(m_NewColor), GetBValue(m_NewColor));
    SetPageTwo(GetRValue(m_NewColor), GetGValue(m_NewColor), GetBValue(m_NewColor));
}

BOOL CMFCColorDialog::OnSetCursor(CWnd*, UINT, UINT) {
    if (!m_bPickerMode) return static_cast<BOOL>(impl__Default_CWnd__IEAA_JXZ(this));
    ::SetCursor(m_hcurPicker);
    return TRUE;
}

void CMFCColorDialog::OnMouseMove(UINT, CPoint point) {
    if (m_bPickerMode) {
        if (::GetCapture() != m_hWnd) {
            StopPicker(FALSE);
            return;
        }
        ::ClientToScreen(m_hWnd, reinterpret_cast<POINT*>(&point));
        if (HDC dc = ::GetDC(nullptr)) {
            COLORREF color = ::GetPixel(dc, point.x, point.y);
            ::ReleaseDC(nullptr, dc);
            if (color != CLR_INVALID) SetNewColor(color);
        }
    }
    impl__Default_CWnd__IEAA_JXZ(this);
}

void CMFCColorDialog::OnLButtonDown(UINT, CPoint) {
    StopPicker(TRUE);
    impl__Default_CWnd__IEAA_JXZ(this);
}

BOOL CMFCColorDialog::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    if (message->message == WM_KEYDOWN) {
        if (m_bPickerMode && (message->wParam == VK_ESCAPE || message->wParam == VK_RETURN)) {
            StopPicker(message->wParam == VK_RETURN);
            return TRUE;
        }
        if ((::GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
            (message->wParam == 'C' || message->wParam == VK_INSERT) && m_hWnd &&
            ::OpenClipboard(m_hWnd)) {
            wchar_t text[64];
            int len = swprintf(text, 64, L"RGB(%d, %d, %d)", GetRValue(m_NewColor),
                               GetGValue(m_NewColor), GetBValue(m_NewColor));
            SIZE_T bytes = (len + 1) * sizeof(wchar_t);
            if (HGLOBAL global = ::GlobalAlloc(GMEM_MOVEABLE, bytes)) {
                if (void* data = ::GlobalLock(global)) {
                    std::memcpy(data, text, bytes);
                    ::GlobalUnlock(global);
                    if (::EmptyClipboard() && ::SetClipboardData(CF_UNICODETEXT, global)) global = nullptr;
                }
                if (global) ::GlobalFree(global);
            }
            ::CloseClipboard();
        }
    }
    return impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z(this, message);
}

// SDK export adapters
// Symbol: ??1CMFCColorDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorDialog__UEAA_XZ(CMFCColorDialog* self) {
    self->CMFCColorDialog::~CMFCColorDialog();
}
// Symbol: ??0CMFCColorDialog@@QEAA@KKPEAVCWnd@@PEAUHPALETTE__@@@Z
extern "C" CMFCColorDialog* MS_ABI impl___0CMFCColorDialog__QEAA_KKPEAVCWnd__PEAUHPALETTE_____Z(
    CMFCColorDialog* self, COLORREF color, DWORD flags, CWnd* parent, HPALETTE palette) {
    return new (self) CMFCColorDialog(color, flags, parent, palette);
}
// Symbol: ?SetCurrentColor@CMFCColorDialog@@QEAAXK@Z
extern "C" void MS_ABI impl__SetCurrentColor_CMFCColorDialog__QEAAXK_Z(
    CMFCColorDialog* self, COLORREF color) {
    self->CMFCColorDialog::SetCurrentColor(color);
}
// Symbol: ?SetNewColor@CMFCColorDialog@@QEAAXK@Z
extern "C" void MS_ABI impl__SetNewColor_CMFCColorDialog__QEAAXK_Z(CMFCColorDialog* self, COLORREF color) {
    self->CMFCColorDialog::SetNewColor(color);
}
// Symbol: ?SetPageOne@CMFCColorDialog@@QEAAXEEE@Z
extern "C" void MS_ABI impl__SetPageOne_CMFCColorDialog__QEAAXEEE_Z(
    CMFCColorDialog* self, BYTE r, BYTE g, BYTE b) {
    self->CMFCColorDialog::SetPageOne(r, g, b);
}
// Symbol: ?SetPageTwo@CMFCColorDialog@@QEAAXEEE@Z
extern "C" void MS_ABI impl__SetPageTwo_CMFCColorDialog__QEAAXEEE_Z(
    CMFCColorDialog* self, BYTE r, BYTE g, BYTE b) {
    self->CMFCColorDialog::SetPageTwo(r, g, b);
}
// Symbol: ?RebuildPalette@CMFCColorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildPalette_CMFCColorDialog__IEAAXXZ(CMFCColorDialog* self) {
    self->CMFCColorDialog::RebuildPalette();
}
// Symbol: ?OnDestroy@CMFCColorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCColorDialog__IEAAXXZ(CMFCColorDialog* self) {
    self->CMFCColorDialog::OnDestroy();
}
// Symbol: ?OnSysColorChange@CMFCColorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCColorDialog__IEAAXXZ(CMFCColorDialog* self) {
    self->CMFCColorDialog::OnSysColorChange();
}
// Symbol: ?OnColorSelect@CMFCColorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnColorSelect_CMFCColorDialog__IEAAXXZ(CMFCColorDialog* self) {
    self->CMFCColorDialog::OnColorSelect();
}
// Symbol: ?OnMouseMove@CMFCColorDialog@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCColorDialog__IEAAXIVCPoint___Z(
    CMFCColorDialog* self, UINT flags, CPoint point) {
    self->CMFCColorDialog::OnMouseMove(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCColorDialog@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCColorDialog__IEAAXIVCPoint___Z(
    CMFCColorDialog* self, UINT flags, CPoint point) {
    self->CMFCColorDialog::OnLButtonDown(flags, point);
}
// Symbol: ?OnSetCursor@CMFCColorDialog@@IEAAHPEAVCWnd@@II@Z
extern "C" BOOL MS_ABI impl__OnSetCursor_CMFCColorDialog__IEAAHPEAVCWnd__II_Z(
    CMFCColorDialog* self, CWnd* wnd, UINT hit, UINT message) {
    return self->CMFCColorDialog::OnSetCursor(wnd, hit, message);
}
// Symbol: ?OnInitDialog@CMFCColorDialog@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCColorDialog__MEAAHXZ(CMFCColorDialog* self) {
    return self->CMFCColorDialog::OnInitDialog();
}
// Symbol: ?PreTranslateMessage@CMFCColorDialog@@UEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCColorDialog__UEAAHPEAUtagMSG___Z(
    CMFCColorDialog* self, MSG* message) {
    return self->CMFCColorDialog::PreTranslateMessage(message);
}
// Symbol: ?DoDataExchange@CMFCColorDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCColorDialog__MEAAXPEAVCDataExchange___Z(
    CMFCColorDialog* self, CDataExchange* exchange) {
    self->CMFCColorDialog::DoDataExchange(exchange);
}
