#include "detail/CMFCDesktopAlertWndButtonSupport.h"

void CMFCDesktopAlertWndButton::OnFillBackground(CDC* dc, const CRect& rect) {
    if (!dc || !dc->GetSafeHdc()) return;
    ::FillRect(dc->m_hDC, rect, ::GetSysColorBrush(m_bIsCaptionButton ? COLOR_ACTIVECAPTION : COLOR_BTNFACE));
}

void CMFCDesktopAlertWndButton::OnDrawBorder(CDC* dc, CRect& rect, UINT state) {
    if (m_bHover || (state & ODS_SELECTED))
        CMFCVisualManager::GetInstance()->OnDrawPopupWindowButtonBorder(dc, rect, this);
}

void CMFCDesktopAlertWndButton::OnDraw(CDC* dc, const CRect& rect, UINT state) {
    if (!dc || !dc->GetSafeHdc()) return;
    HDC hdc = dc->m_hDC;
    int saved = ::SaveDC(hdc);
    COLORREF color = ::GetSysColor(m_bIsCaptionButton ? COLOR_CAPTIONTEXT : COLOR_BTNTEXT);
    if (state & ODS_DISABLED) color = ::GetSysColor(COLOR_GRAYTEXT);
    ::SelectObject(hdc, ::GetStockObject(DC_PEN));
    ::SetDCPenColor(hdc, color);
    const int x = (rect.left + rect.right) / 2 + !!(state & ODS_SELECTED);
    const int y = (rect.top + rect.bottom) / 2 + !!(state & ODS_SELECTED);
    if (m_bIsCloseButton) {
        for (int offset = 0; offset < 2; ++offset) {
            ::MoveToEx(hdc, x - 4 + offset, y - 3, nullptr);
            ::LineTo(hdc, x + 3 + offset, y + 4);
            ::MoveToEx(hdc, x + 2 + offset, y - 3, nullptr);
            ::LineTo(hdc, x - 5 + offset, y + 4);
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            ::MoveToEx(hdc, x - 3 + i, y - 1 + i, nullptr);
            ::LineTo(hdc, x + 4 - i, y - 1 + i);
        }
    }
    ::RestoreDC(hdc, saved);
}

// Symbol: ?OnFillBackground@CMFCDesktopAlertWndButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCDesktopAlertWndButton* self, CDC* dc, const CRect& rect) {
    self->CMFCDesktopAlertWndButton::OnFillBackground(dc, rect);
}
// Symbol: ?OnDrawBorder@CMFCDesktopAlertWndButton@@MEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEAVCRect__I_Z(
    CMFCDesktopAlertWndButton* self, CDC* dc, CRect& rect, UINT state) {
    self->CMFCDesktopAlertWndButton::OnDrawBorder(dc, rect, state);
}
// Symbol: ?OnDraw@CMFCDesktopAlertWndButton@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    CMFCDesktopAlertWndButton* self, CDC* dc, const CRect& rect, UINT state) {
    self->CMFCDesktopAlertWndButton::OnDraw(dc, rect, state);
}
