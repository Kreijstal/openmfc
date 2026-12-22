#pragma once

#include "detail/RibbonElementSideState.h"

int OpenMfcAddRibbonCommand(void* commandsListBox, CMFCRibbonBaseElement* item);

namespace openmfc::ribbon_side {

// Commands in a customization list use the list's label and selection colours.
// Their ribbon rectangles are independent of their location in this list.
inline void DrawListItem(CMFCRibbonBaseElement* item, CDC* dc, const CString* text,
                         int textOffset, const CRect* rect, BOOL selected, BOOL highlighted) {
    if (!item || !dc || !dc->GetSafeHdc() || !rect || rect->IsRectEmpty()) return;
    HDC hdc = dc->GetSafeHdc();
    const int saved = ::SaveDC(hdc);
    const auto& flags = State(item);
    const int textColor = selected ? COLOR_HIGHLIGHTTEXT : flags.bIsDisabled ? COLOR_GRAYTEXT : COLOR_WINDOWTEXT;
    RECT bounds{rect->left, rect->top, rect->right, rect->bottom};
    ::FillRect(hdc, &bounds, ::GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));
    if (highlighted && !selected) ::FrameRect(hdc, &bounds, ::GetSysColorBrush(COLOR_HIGHLIGHT));
    if (textOffset > 0) {
        CRect icon(*rect);
        icon.right = std::min<LONG>(icon.right, icon.left + textOffset);
        const auto size = item->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
        if (size.cx && size.cy) {
            const auto center = icon.CenterPoint();
            icon = CRect(CPoint(center.x - size.cx / 2, center.y - size.cy / 2), size);
            item->DrawImage(dc, CMFCRibbonBaseElement::RibbonImageSmall, icon);
        }
        bounds.left += textOffset;
    }
    const auto title = text && !text->IsEmpty() ? *text : item->GetText();
    bounds.left += 3;
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(textColor));
    ::DrawTextW(hdc, title.GetString(), title.GetLength(), &bounds,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (saved) ::RestoreDC(hdc, saved);
}

} // namespace openmfc::ribbon_side
