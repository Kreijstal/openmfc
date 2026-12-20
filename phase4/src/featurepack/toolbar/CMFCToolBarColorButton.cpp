#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCColorBarSupport.h"

void CMFCToolBarColorButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages*, BOOL,
                                   BOOL, BOOL hot, BOOL drawBorder, BOOL grayDisabled) {
    if (!dc || bounds.IsRectEmpty()) return;
    const auto hdc = dc->GetSafeHdc();
    const int saved = ::SaveDC(hdc);
    const bool disabled = grayDisabled && (m_nStyle & 0x40000);
    CRect rect = bounds;
    ::FillRect(hdc, rect, ::GetSysColorBrush(m_label ? COLOR_3DLIGHT :
        hot && !disabled ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
    if (drawBorder && (m_selected || hot) && !m_label)
        ::DrawEdge(hdc, rect, m_selected ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT);
    rect.DeflateRect(3, 3);
    if (m_automatic || m_label || m_other) {
        if (m_automatic) {
            CRect box(rect.left, rect.top, rect.left + rect.Height(), rect.bottom);
            openmfc::detail::colors::DrawSwatch(hdc, box, m_color);
            rect.left = box.right + 4;
        }
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, ::GetSysColor(disabled ? COLOR_GRAYTEXT : hot && !m_label ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT));
        ::DrawTextW(hdc, m_strText.GetString(), m_strText.GetLength(), rect,
                    DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS);
    } else {
        openmfc::detail::colors::DrawSwatch(hdc, rect, disabled ? ::GetSysColor(COLOR_BTNFACE) : m_color);
    }
    ::RestoreDC(hdc, saved);
}

// Symbol: ?CreateObject@CMFCToolBarColorButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarColorButton__SAPEAVCObject__XZ() {
    return new CMFCToolBarColorButton();
}
// Symbol: ?OnDraw@CMFCToolBarColorButton@@MEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarColorButton__MEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarColorButton* self, CDC* dc, const CRect* rect, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL grayDisabled) {
    if (self && rect) self->CMFCToolBarColorButton::OnDraw(dc, *rect, images, horizontal, customize, hot, border, grayDisabled);
}
