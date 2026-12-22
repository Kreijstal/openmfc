#include "detail/CMFCColorDialogSupport.h"
#include <new>
#include "detail/MessageMapEntries.h"

using namespace openmfc::detail::cmfccustomcolorspropertypage;
extern CRuntimeClass classCMFCCustomColorsPropertyPage;

OPENMFC_BEGIN_MESSAGE_MAP(CMFCCustomColorsPropertyPage, CPropertyPage)
    ON_CONTROL(BN_CLICKED, 0x4116, &CMFCCustomColorsPropertyPage::OnColour)
    ON_CONTROL(BN_CLICKED, 0x424d, &CMFCCustomColorsPropertyPage::OnLuminance)
    ON_CONTROL(BN_DOUBLECLICKED, 0x424d, &CMFCCustomColorsPropertyPage::OnDoubleClickedColor)
    ON_CONTROL(BN_DOUBLECLICKED, 0x4116, &CMFCCustomColorsPropertyPage::OnDoubleClickedColor)
    ON_CONTROL(EN_CHANGE, 0x4244, &CMFCCustomColorsPropertyPage::OnHLSChanged)
    ON_CONTROL(EN_CHANGE, 0x4245, &CMFCCustomColorsPropertyPage::OnHLSChanged)
    ON_CONTROL(EN_CHANGE, 0x4246, &CMFCCustomColorsPropertyPage::OnHLSChanged)
    ON_CONTROL(EN_CHANGE, 0x4247, &CMFCCustomColorsPropertyPage::OnRGBChanged)
    ON_CONTROL(EN_CHANGE, 0x4248, &CMFCCustomColorsPropertyPage::OnRGBChanged)
    ON_CONTROL(EN_CHANGE, 0x4249, &CMFCCustomColorsPropertyPage::OnRGBChanged)
END_MESSAGE_MAP()

CRuntimeClass* CMFCCustomColorsPropertyPage::GetRuntimeClass() const {
    return &classCMFCCustomColorsPropertyPage;
}

void CMFCCustomColorsPropertyPage::DoDataExchange(CDataExchange* exchange) {
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x424d, &m_luminance);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, 0x4116, &m_colour);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4244, &m_nR);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4245, &m_nG);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4246, &m_nB);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4247, &m_nL);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4248, &m_nS);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(exchange, 0x4249, &m_nH);
}

BOOL CMFCCustomColorsPropertyPage::OnInitDialog() {
    CDialog::OnInitDialog();
    m_colour.m_nType = CMFCColorPickerCtrl::PICKER;
    m_luminance.m_nType = CMFCColorPickerCtrl::LUMINANCE;
    m_luminance.m_nLumBarWidth = 14;
    m_colour.m_pPalette = m_luminance.m_pPalette = m_pDialog ? m_pDialog->m_pPalette : nullptr;
    for (int id = 0x4250; id <= 0x4255; ++id)
        ::SendDlgItemMessageW(m_hWnd, id, UDM_SETRANGE32, 0, 255);
    m_bInitialized = TRUE;
    return TRUE;
}

void CMFCCustomColorsPropertyPage::Change(double hue, double lum, double sat, COLORREF color, BOOL notify) {
    m_bUpdating = TRUE;
    m_nR = GetRValue(color);
    m_nG = GetGValue(color);
    m_nB = GetBValue(color);
    m_nH = ChannelToInt(hue);
    m_nL = ChannelToInt(lum);
    m_nS = ChannelToInt(sat);
    impl__SetHLS_CMFCColorPickerCtrl__QEAAXNNNH_Z(&m_colour, hue, lum, sat, TRUE);
    impl__SetHLS_CMFCColorPickerCtrl__QEAAXNNNH_Z(&m_luminance, hue, lum, sat, TRUE);
    if (m_hWnd) UpdateData(FALSE);
    if (notify && m_pDialog) {
        m_pDialog->SetNewColor(color);
        m_pDialog->SetPageOne(m_nR, m_nG, m_nB);
    }
    m_bUpdating = FALSE;
}

void CMFCCustomColorsPropertyPage::Setup(BYTE r, BYTE g, BYTE b) {
    double h, l, s;
    impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(RGB(r, g, b), &h, &s, &l);
    Change(h, l, s, RGB(r, g, b), FALSE);
}

void CMFCCustomColorsPropertyPage::OnColour() {
    double h = m_colour.m_dH, l = m_colour.m_dL, s = m_colour.m_dS;
    Change(h, l, s, HlsToRgb_Cmfccustomcolorspropertypage(h, l, s), TRUE);
}
void CMFCCustomColorsPropertyPage::OnLuminance() {
    double h = m_colour.m_dH, l = m_luminance.m_dL, s = m_colour.m_dS;
    Change(h, l, s, HlsToRgb_Cmfccustomcolorspropertypage(h, l, s), TRUE);
}
void CMFCCustomColorsPropertyPage::OnDoubleClickedColor() {
    if (m_pDialog) m_pDialog->EndDialog(IDOK);
}

namespace {
int Channel(int value) { return value < 0 ? 0 : value > 255 ? 255 : value; }
}

// The handler names identify the channels to recompute, not the source edits.
void CMFCCustomColorsPropertyPage::OnHLSChanged() {
    if (m_bUpdating || !m_bInitialized || !UpdateData(TRUE)) return;
    COLORREF color = RGB(Channel(m_nR), Channel(m_nG), Channel(m_nB));
    double h, l, s;
    impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(color, &h, &s, &l);
    Change(h, l, s, color, TRUE);
}

void CMFCCustomColorsPropertyPage::OnRGBChanged() {
    if (m_bUpdating || !m_bInitialized || !UpdateData(TRUE)) return;
    double h = Channel(m_nH) / 255.0, l = Channel(m_nL) / 255.0, s = Channel(m_nS) / 255.0;
    Change(h, l, s, HlsToRgb_Cmfccustomcolorspropertypage(h, l, s), TRUE);
}

// SDK export adapters
// Symbol: ??0CMFCCustomColorsPropertyPage@@QEAA@XZ
extern "C" CMFCCustomColorsPropertyPage* MS_ABI impl___0CMFCCustomColorsPropertyPage__QEAA_XZ(CMFCCustomColorsPropertyPage* self) {
    return new (self) CMFCCustomColorsPropertyPage();
}
// Symbol: ?CreateObject@CMFCCustomColorsPropertyPage@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCustomColorsPropertyPage__SAPEAVCObject__XZ() {
    return new CMFCCustomColorsPropertyPage();
}
// Symbol: ?DoDataExchange@CMFCCustomColorsPropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCCustomColorsPropertyPage__MEAAXPEAVCDataExchange___Z(
    CMFCCustomColorsPropertyPage* self, CDataExchange* exchange) {
    self->CMFCCustomColorsPropertyPage::DoDataExchange(exchange);
}
// Symbol: ?OnInitDialog@CMFCCustomColorsPropertyPage@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCCustomColorsPropertyPage__MEAAHXZ(
    CMFCCustomColorsPropertyPage* self) {
    return self->CMFCCustomColorsPropertyPage::OnInitDialog();
}
// Symbol: ?OnDoubleClickedColor@CMFCCustomColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDoubleClickedColor_CMFCCustomColorsPropertyPage__IEAAXXZ(
    CMFCCustomColorsPropertyPage* self) {
    self->CMFCCustomColorsPropertyPage::OnDoubleClickedColor();
}
// Symbol: ?Setup@CMFCCustomColorsPropertyPage@@QEAAXEEE@Z
extern "C" void MS_ABI impl__Setup_CMFCCustomColorsPropertyPage__QEAAXEEE_Z(
    CMFCCustomColorsPropertyPage* self, BYTE r, BYTE g, BYTE b) {
    self->CMFCCustomColorsPropertyPage::Setup(r, g, b);
}
// Symbol: ?OnHLSChanged@CMFCCustomColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnHLSChanged_CMFCCustomColorsPropertyPage__IEAAXXZ(
    CMFCCustomColorsPropertyPage* self) {
    self->CMFCCustomColorsPropertyPage::OnHLSChanged();
}
// Symbol: ?OnRGBChanged@CMFCCustomColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnRGBChanged_CMFCCustomColorsPropertyPage__IEAAXXZ(
    CMFCCustomColorsPropertyPage* self) {
    self->CMFCCustomColorsPropertyPage::OnRGBChanged();
}
// Symbol: ?OnColour@CMFCCustomColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnColour_CMFCCustomColorsPropertyPage__IEAAXXZ(
    CMFCCustomColorsPropertyPage* self) {
    self->CMFCCustomColorsPropertyPage::OnColour();
}
// Symbol: ?OnLuminance@CMFCCustomColorsPropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnLuminance_CMFCCustomColorsPropertyPage__IEAAXXZ(
    CMFCCustomColorsPropertyPage* self) {
    self->CMFCCustomColorsPropertyPage::OnLuminance();
}
