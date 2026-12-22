#include "detail/CMFCColorDialogSupport.h"
#include <new>
#include "detail/MessageMapEntries.h"

extern CRuntimeClass classCMFCStandardColorsPropertyPage;

OPENMFC_BEGIN_MESSAGE_MAP(CMFCStandardColorsPropertyPage, CPropertyPage)
    ON_WM_SIZE()
    ON_CONTROL(BN_CLICKED, 0x424e, &CMFCStandardColorsPropertyPage::OnHexColor)
    ON_CONTROL(BN_CLICKED, 0x424c, &CMFCStandardColorsPropertyPage::OnGreyscale)
    ON_CONTROL(BN_DOUBLECLICKED, 0x424c, &CMFCStandardColorsPropertyPage::OnDoubleClickedColor)
    ON_CONTROL(BN_DOUBLECLICKED, 0x424e, &CMFCStandardColorsPropertyPage::OnDoubleClickedColor)
END_MESSAGE_MAP()

CRuntimeClass* CMFCStandardColorsPropertyPage::GetRuntimeClass() const {
    return &classCMFCStandardColorsPropertyPage;
}

void CMFCStandardColorsPropertyPage::DoDataExchange(CDataExchange* exchange) {
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x424e, &m_hexpicker);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x424c, &m_hexpicker_greyscale);
}

BOOL CMFCStandardColorsPropertyPage::OnInitDialog() {
    CDialog::OnInitDialog();
    m_hexpicker.m_nType = CMFCColorPickerCtrl::HEX;
    m_hexpicker_greyscale.m_nType = CMFCColorPickerCtrl::HEX_GREYSCALE;
    m_hexpicker.m_pPalette = m_hexpicker_greyscale.m_pPalette = m_pDialog ? m_pDialog->m_pPalette : nullptr;
    RECT rc{};
    if (::GetWindowRect(m_hexpicker.m_hWnd, &rc)) {
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&rc), 2);
        m_nColorPickerOffset = rc.left;
    }
    return TRUE;
}

void CMFCStandardColorsPropertyPage::Select(COLORREF color, CMFCColorPickerCtrl& other) {
    impl__SetColor_CMFCColorPickerCtrl__QEAAXK_Z(&other, color);
    if (m_pDialog) {
        m_pDialog->SetNewColor(color);
        m_pDialog->SetPageTwo(GetRValue(color), GetGValue(color), GetBValue(color));
    }
}

void CMFCStandardColorsPropertyPage::OnGreyscale() {
    const auto& gray = m_hexpicker_greyscale;
    Select(impl__HLStoRGB_TWO_CDrawingManager__SAKNNN_Z(gray.m_dH, gray.m_dL, gray.m_dS), m_hexpicker);
}
void CMFCStandardColorsPropertyPage::OnHexColor() {
    Select(m_hexpicker.m_nColor, m_hexpicker_greyscale);
}
void CMFCStandardColorsPropertyPage::OnDoubleClickedColor() {
    if (m_pDialog) m_pDialog->EndDialog(IDOK);
}

void CMFCStandardColorsPropertyPage::OnSize(UINT, int width, int) {
    impl__Default_CWnd__IEAA_JXZ(this);
    AdjustControlWidth(&m_hexpicker, width);
    AdjustControlWidth(&m_hexpicker_greyscale, width);
}

void CMFCStandardColorsPropertyPage::AdjustControlWidth(CMFCColorPickerCtrl* control, int width) {
    RECT rect{};
    if (!control || !::GetWindowRect(control->m_hWnd, &rect)) return;
    ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    ::SetWindowPos(control->m_hWnd, nullptr, m_nColorPickerOffset, rect.top,
                   width - m_nColorPickerOffset * 2, rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);
}

// SDK export adapters
// Symbol: ??0CMFCStandardColorsPropertyPage@@QEAA@XZ
extern "C" CMFCStandardColorsPropertyPage* MS_ABI impl___0CMFCStandardColorsPropertyPage__QEAA_XZ(CMFCStandardColorsPropertyPage* self) {
    return new (self) CMFCStandardColorsPropertyPage();
}
// Symbol: ?CreateObject@CMFCStandardColorsPropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCStandardColorsPropertyPage__SAPEAVCObject__XZ() {
    return new CMFCStandardColorsPropertyPage();
}
// Symbol: ?DoDataExchange@CMFCStandardColorsPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCStandardColorsPropertyPage__MEAAXPEAVCDataExchange___Z(
    CMFCStandardColorsPropertyPage* self, CDataExchange* exchange) {
    self->CMFCStandardColorsPropertyPage::DoDataExchange(exchange);
}
// Symbol: ?OnInitDialog@CMFCStandardColorsPropertyPage@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCStandardColorsPropertyPage__MEAAHXZ(
    CMFCStandardColorsPropertyPage* self) {
    return self->CMFCStandardColorsPropertyPage::OnInitDialog();
}
// Symbol: ?OnDoubleClickedColor@CMFCStandardColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDoubleClickedColor_CMFCStandardColorsPropertyPage__IEAAXXZ(
    CMFCStandardColorsPropertyPage* self) {
    self->CMFCStandardColorsPropertyPage::OnDoubleClickedColor();
}
// Symbol: ?AdjustControlWidth@CMFCStandardColorsPropertyPage@@AEAAXPEAVCMFCColorPickerCtrl@@H@Z
extern "C" void MS_ABI impl__AdjustControlWidth_CMFCStandardColorsPropertyPage__AEAAXPEAVCMFCColorPickerCtrl__H_Z(
    CMFCStandardColorsPropertyPage* self, CMFCColorPickerCtrl* control, int width) {
    self->CMFCStandardColorsPropertyPage::AdjustControlWidth(control, width);
}
// Symbol: ?OnGreyscale@CMFCStandardColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnGreyscale_CMFCStandardColorsPropertyPage__IEAAXXZ(
    CMFCStandardColorsPropertyPage* self) {
    self->CMFCStandardColorsPropertyPage::OnGreyscale();
}
// Symbol: ?OnHexColor@CMFCStandardColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnHexColor_CMFCStandardColorsPropertyPage__IEAAXXZ(
    CMFCStandardColorsPropertyPage* self) {
    self->CMFCStandardColorsPropertyPage::OnHexColor();
}
// Symbol: ?OnSize@CMFCStandardColorsPropertyPage@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCStandardColorsPropertyPage__IEAAXIHH_Z(
    CMFCStandardColorsPropertyPage* self, UINT type, int width, int height) {
    self->CMFCStandardColorsPropertyPage::OnSize(type, width, height);
}
