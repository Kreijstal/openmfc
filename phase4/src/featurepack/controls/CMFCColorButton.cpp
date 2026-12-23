#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCColorButtonSupport.h"
#include <memory>
#include <uxtheme.h>
#include <vssym32.h>
#include "detail/MessageMapEntries.h"

namespace colors = openmfc::detail::colors;

extern "C" int impl__m_bWinXPTheme_CMFCButton__1HA;
extern "C" BOOL impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char*, CString*, int);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void*, const wchar_t*, int*);
extern "C" int MS_ABI impl__ReadInt_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void*, const CString*, int*);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCColorButton, CMFCButton)
    ON_MESSAGE(0x37c, &CMFCColorButton::OnInitControl)
    ON_MESSAGE(WM_GETDLGCODE, &CMFCColorButton::OnGetDlgCode)
    OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &CMFCColorButton::OnSysColorChange)
    ON_WM_LBUTTONDOWN()
    ON_WM_KEYDOWN()
    ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CMFCColorButton::~CMFCColorButton() {
    if (m_pPopup) m_pPopup->Close();
    delete m_pPalette;
}

void CMFCColorButton::SetColor(COLORREF color) {
    m_Color = color;
    if (m_hWnd) {
        ::InvalidateRect(m_hWnd, nullptr, TRUE);
        ::UpdateWindow(m_hWnd);
    }
}

void CMFCColorButton::UpdateColor(COLORREF color) {
    SetColor(color);
    if (m_hWnd && ::GetParent(m_hWnd))
        ::SendMessageW(::GetParent(m_hWnd), WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(m_hWnd), BN_CLICKED),
                       reinterpret_cast<LPARAM>(m_hWnd));
}

BOOL CMFCColorButton::IsDrawXPTheme() const {
    if (m_bDontUseWinXPTheme || !impl__m_bWinXPTheme_CMFCButton__1HA || !::IsAppThemed()) return FALSE;
    auto* manager = CMFCVisualManager::GetInstance();
    return manager && manager->IsKindOf(CMFCVisualManagerWindows::GetThisClass());
}

void CMFCColorButton::OnSysColorChange() {
    RebuildPalette(nullptr);
    colors::Invalidate(this);
}

LRESULT CMFCColorButton::OnGetDlgCode(WPARAM, LPARAM) { return DLGC_WANTARROWS; }

void CMFCColorButton::OnMouseMove(UINT flags, CPoint point) {
    if (m_pPopup) return;
    const auto flat = m_nFlatStyle;
    if (IsDrawXPTheme()) m_nFlatStyle = 2;
    CMFCButton::OnMouseMove(flags, point);
    m_nFlatStyle = flat;
}

void CMFCColorButton::OnLButtonDown(UINT, CPoint) {
    if (m_hWnd) ::SetFocus(m_hWnd);
    OnShowColorPopup();
}

void CMFCColorButton::OnKeyDown(UINT key, UINT, UINT) {
    if (key == VK_SPACE || key == VK_DOWN) OnShowColorPopup();
    else Default();
}

void CMFCColorButton::OnShowColorPopup() {
    if (m_pPopup) {
        m_pPopup->Close();
        return;
    }
    if (!m_hWnd || !::IsWindowEnabled(m_hWnd) ||
        (impl__m_bCustomizeMode_CMFCToolBar__1HA && !m_bEnabledInCustomizeMode)) return;
    if (m_Colors.IsEmpty()) RebuildPalette(nullptr);
    if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    m_bCaptured = FALSE;
    CRect bounds;
    ::GetWindowRect(m_hWnd, bounds);
    auto popup = std::make_unique<CMFCColorPopupMenu>(*this);
    if (!popup->Open(*this, CPoint(bounds.left, bounds.bottom))) return;
    m_pPopup = popup.release();
    m_bPushed = m_bHighlighted = TRUE;
    colors::Invalidate(this);
    if (m_bAutoSetFocus) ::SetFocus(m_pPopup->m_wndColorBar.GetSafeHwnd());
}

CSize CMFCColorButton::SizeToContent(BOOL calcOnly) {
    auto size = CMFCButton::SizeToContent(TRUE);
    size.cx += 9;
    if (!calcOnly && m_hWnd) ::SetWindowPos(m_hWnd, nullptr, 0, 0, size.cx, size.cy,
                                          SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    return size;
}

void CMFCColorButton::OnFillBackground(CDC* dc, const CRect& rect) {
    if (IsDrawXPTheme()) ::FillRect(dc->GetSafeHdc(), rect, ::GetSysColorBrush(COLOR_WINDOW));
    else CMFCButton::OnFillBackground(dc, rect);
}

void CMFCColorButton::OnDrawBorder(CDC* dc, CRect& rect, UINT state) {
    if (IsDrawXPTheme()) {
        auto theme = ::OpenThemeData(m_hWnd, L"COMBOBOX");
        if (theme) {
            const int part = state & ODS_DISABLED ? CBB_DISABLED : m_bHighlighted ? CBB_HOT : CBB_NORMAL;
            ::DrawThemeBackground(theme, dc->GetSafeHdc(), CP_BORDER, part, rect, nullptr);
            ::CloseThemeData(theme);
            rect.DeflateRect(2, 2);
            return;
        }
    }
    CMFCButton::OnDrawBorder(dc, rect, state);
}

void CMFCColorButton::OnDraw(CDC* dc, const CRect& rect, UINT state) {
    if (!dc || rect.IsRectEmpty()) return;
    auto hdc = dc->GetSafeHdc();
    int saved = ::SaveDC(hdc);
    CRect arrow = rect;
    arrow.left = (std::max)(arrow.left, arrow.right - 17);
    const bool disabled = (state & ODS_DISABLED) != 0;
    ::DrawFrameControl(hdc, arrow, DFC_SCROLL, DFCS_SCROLLDOWN | (disabled ? DFCS_INACTIVE : 0) |
                        (m_bPushed ? DFCS_PUSHED : 0) | (m_nFlatStyle ? DFCS_FLAT : 0));
    CRect swatch = rect;
    swatch.right = arrow.left;
    swatch.DeflateRect(3, 3);
    const auto color = m_Color == CLR_INVALID ? m_ColorAutomatic : m_Color;
    if (m_Color == CLR_INVALID && !m_strAutoColorText.IsEmpty()) {
        CRect label = swatch;
        swatch.right = (std::min)(swatch.right, swatch.left + swatch.Height());
        label.left = swatch.right + 4;
        SelectFont(dc);
        OnDrawText(dc, label, m_strAutoColorText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS, state);
    }
    if (!m_pPalette) RebuildPalette(nullptr);
    if (m_pPalette && m_pPalette->GetSafeHandle()) {
        ::SelectPalette(hdc, static_cast<HPALETTE>(m_pPalette->GetSafeHandle()), FALSE);
        ::RealizePalette(hdc);
    }
    colors::DrawSwatch(hdc, swatch, disabled ? ::GetSysColor(COLOR_BTNFACE) : color);
    ::RestoreDC(hdc, saved);
}

void CMFCColorButton::OnDrawFocusRect(CDC* dc, const CRect& rect) {
    CRect focus = rect;
    focus.right -= 17;
    CMFCButton::OnDrawFocusRect(dc, focus);
}

LRESULT CMFCColorButton::OnInitControl(WPARAM size, LPARAM data) {
    if (!data || size > INT_MAX) return 0;
    CString xml;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(data), &xml, static_cast<int>(size));
    alignas(CTagManager) BYTE properties[sizeof(CTagManager)]{};
    impl___0CTagManager__QEAA_PEB_W_Z(properties, xml.GetString());
    const std::unique_ptr<void, decltype(&impl___1CTagManager__UEAA_XZ)> release(properties, impl___1CTagManager__UEAA_XZ);
    int value;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCColorButton_EnableOtherButton", &value))
        EnableOtherButton(value ? L"Other" : nullptr, TRUE, value);
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCColorButton_EnableAutomaticButton", &value))
        EnableAutomaticButton(value ? L"Automatic" : nullptr, 0, value);
    CString columns(L"MFCColorButton_ColumnsCount");
    if (impl__ReadInt_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
            properties, &columns, &value) && value > 0) m_nColumns = value;
    return 0;
}

// SDK export adapters
// Symbol: ??0CMFCColorButton@@QEAA@XZ
extern "C" CMFCColorButton* MS_ABI impl___0CMFCColorButton__QEAA_XZ(CMFCColorButton* self) {
    return new (self) CMFCColorButton();
}
// Symbol: ??1CMFCColorButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorButton__UEAA_XZ(CMFCColorButton* self) {
    self->CMFCColorButton::~CMFCColorButton();
}
// Symbol: ?EnableAutomaticButton@CMFCColorButton@@QEAAXPEB_WKH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCColorButton__QEAAXPEB_WKH_Z(
    CMFCColorButton* self, const wchar_t* label, COLORREF color, BOOL enable) {
    self->CMFCColorButton::EnableAutomaticButton(label, color, enable);
}
// Symbol: ?EnableOtherButton@CMFCColorButton@@QEAAXPEB_WHH@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCColorButton__QEAAXPEB_WHH_Z(
    CMFCColorButton* self, const wchar_t* label, BOOL alternate, BOOL enable) {
    self->CMFCColorButton::EnableOtherButton(label, alternate, enable);
}
// Symbol: ?SetColor@CMFCColorButton@@QEAAXK@Z
extern "C" void MS_ABI impl__SetColor_CMFCColorButton__QEAAXK_Z(CMFCColorButton* self, COLORREF color) {
    self->CMFCColorButton::SetColor(color);
}
// Symbol: ?SetPalette@CMFCColorButton@@QEAAXPEAVCPalette@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCColorButton__QEAAXPEAVCPalette___Z(
    CMFCColorButton* self, CPalette* palette) {
    self->CMFCColorButton::SetPalette(palette);
}
// Symbol: ?RebuildPalette@CMFCColorButton@@IEAAXPEAVCPalette@@@Z
extern "C" void MS_ABI impl__RebuildPalette_CMFCColorButton__IEAAXPEAVCPalette___Z(
    CMFCColorButton* self, CPalette* palette) {
    self->CMFCColorButton::RebuildPalette(palette);
}
// Symbol: ?SetDocumentColors@CMFCColorButton@@QEAAXPEB_WAEAV?$CList@KK@@@Z
extern "C" void MS_ABI impl__SetDocumentColors_CMFCColorButton__QEAAXPEB_WAEAV__CList_KK___Z(
    CMFCColorButton* self, const wchar_t* label, const CMFCColorBar::List& colors) {
    self->CMFCColorButton::SetDocumentColors(label, colors);
}
// Symbol: ?IsDrawXPTheme@CMFCColorButton@@IEBAHXZ
extern "C" BOOL MS_ABI impl__IsDrawXPTheme_CMFCColorButton__IEBAHXZ(CMFCColorButton* self) {
    return self->CMFCColorButton::IsDrawXPTheme();
}
// Symbol: ?OnGetDlgCode@CMFCColorButton@@IEAAIXZ
extern "C" UINT MS_ABI impl__OnGetDlgCode_CMFCColorButton__IEAAIXZ(CMFCColorButton* self) {
    return static_cast<UINT>(self->OnGetDlgCode(0, 0));
}
// Symbol: ?OnSysColorChange@CMFCColorButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCColorButton__IEAAXXZ(CMFCColorButton* self) {
    self->CMFCColorButton::OnSysColorChange();
}
// Symbol: ?OnMouseMove@CMFCColorButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCColorButton__IEAAXIVCPoint___Z(
    CMFCColorButton* self, UINT flags, CPoint point) {
    self->CMFCColorButton::OnMouseMove(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCColorButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCColorButton__IEAAXIVCPoint___Z(
    CMFCColorButton* self, UINT flags, CPoint point) {
    self->CMFCColorButton::OnLButtonDown(flags, point);
}
// Symbol: ?OnKeyDown@CMFCColorButton@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCColorButton__IEAAXIII_Z(
    CMFCColorButton* self, UINT key, UINT count, UINT flags) {
    self->CMFCColorButton::OnKeyDown(key, count, flags);
}
// Symbol: ?OnShowColorPopup@CMFCColorButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowColorPopup_CMFCColorButton__MEAAXXZ(CMFCColorButton* self) {
    self->CMFCColorButton::OnShowColorPopup();
}
// Symbol: ?OnDraw@CMFCColorButton@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCColorButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    CMFCColorButton* self, CDC* dc, const CRect& rect, UINT state) {
    self->CMFCColorButton::OnDraw(dc, rect, state);
}
// Symbol: ?OnDrawBorder@CMFCColorButton@@MEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCColorButton__MEAAXPEAVCDC__AEAVCRect__I_Z(
    CMFCColorButton* self, CDC* dc, CRect& rect, UINT state) {
    self->CMFCColorButton::OnDrawBorder(dc, rect, state);
}
// Symbol: ?OnFillBackground@CMFCColorButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCColorButton__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCColorButton* self, CDC* dc, const CRect& rect) {
    self->CMFCColorButton::OnFillBackground(dc, rect);
}
// Symbol: ?OnDrawFocusRect@CMFCColorButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawFocusRect_CMFCColorButton__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCColorButton* self, CDC* dc, const CRect& rect) {
    self->CMFCColorButton::OnDrawFocusRect(dc, rect);
}
// Symbol: ?OnInitControl@CMFCColorButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnInitControl_CMFCColorButton__IEAA_J_K_J_Z(
    CMFCColorButton* self, WPARAM size, LPARAM data) {
    return self->CMFCColorButton::OnInitControl(size, data);
}
// Symbol: ?SizeToContent@CMFCColorButton@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCColorButton__UEAA_AVCSize__H_Z(
    CMFCColorButton* self, CSize* out, BOOL calcOnly) {
    if (out) *out = self->CMFCColorButton::SizeToContent(calcOnly);
    return out;
}
// Symbol: ?UpdateColor@CMFCColorButton@@MEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCColorButton__MEAAXK_Z(CMFCColorButton* self, COLORREF color) {
    self->CMFCColorButton::UpdateColor(color);
}
