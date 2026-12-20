#include "CMFCColorDialogSupport.h"
#include "detail/FeatureDialogTemplate.h"

namespace {
const openmfc::detail::FeatureDialogTemplate& ColorTemplate() {
    static const auto data = [] {
        openmfc::detail::FeatureDialogTemplate d(L"Colors", 262, 185);
        d.Add(0x424a, L"STATIC", L"", 6, 6, 189, 172);
        d.Add(IDOK, L"BUTTON", L"OK", 201, 7, 54, 15, BS_DEFPUSHBUTTON | WS_TABSTOP);
        d.Add(IDCANCEL, L"BUTTON", L"Cancel", 201, 25, 54, 15, WS_TABSTOP);
        d.Add(0x4295, L"BUTTON", L"&Pick color", 201, 49, 54, 16, WS_TABSTOP);
        d.Add(0xffff, L"STATIC", L"New", 201, 85, 54, 10, SS_CENTER);
        d.Add(0x4116, L"BUTTON", L"", 201, 96, 54, 64, BS_OWNERDRAW);
        d.Add(0xffff, L"STATIC", L"Current", 201, 161, 54, 10, SS_CENTER);
        return d;
    }();
    return data;
}
} // namespace

CMFCColorDialog::CMFCColorDialog(COLORREF initial, DWORD, CWnd* parent, HPALETTE palette)
    : CDialogEx(0x4241u, parent), m_CurrentColor(initial), m_NewColor(initial) {
    ColorTemplate().Fallback(*this);
    if (palette) {
        m_pPalette = new CPalette;
        m_pPalette->Attach(palette);
    }
    m_hcurPicker = ::LoadCursorW(nullptr, IDC_CROSS);
}

void CMFCColorDialog::RebuildPalette() {
    if (m_pPalette && m_pPalette->GetSafeHandle()) return;
    if (!m_pPalette) m_pPalette = new CPalette;
    m_bIsMyPalette = TRUE;
    HDC dc = ::GetDC(m_hWnd);
    if (dc) {
        HPALETTE palette = ::CreateHalftonePalette(dc);
        if (palette) m_pPalette->Attach(palette);
        ::ReleaseDC(m_hWnd, dc);
    }
    m_wndColors.m_pPalette = m_pPalette;
}

void CMFCColorDialog::SetCurrentColor(COLORREF color) {
    m_CurrentColor = color;
    m_wndColors.m_nOriginalColor = color;
    if (m_wndColors.m_hWnd) ::InvalidateRect(m_wndColors.m_hWnd, nullptr, FALSE);
}

void CMFCColorDialog::SetNewColor(COLORREF color) {
    m_NewColor = color;
    impl__SetColor_CMFCColorPickerCtrl__QEAAXK_Z(&m_wndColors, color);
}

void CMFCColorDialog::SetPageOne(BYTE r, BYTE g, BYTE b) {
    if (m_pColourSheetOne) {
        impl__SetColor_CMFCColorPickerCtrl__QEAAXK_Z(&m_pColourSheetOne->m_hexpicker, RGB(r, g, b));
        impl__SetColor_CMFCColorPickerCtrl__QEAAXK_Z(&m_pColourSheetOne->m_hexpicker_greyscale, RGB(r, g, b));
    }
}

void CMFCColorDialog::SetPageTwo(BYTE r, BYTE g, BYTE b) {
    if (m_pColourSheetTwo) m_pColourSheetTwo->Setup(r, g, b);
}
