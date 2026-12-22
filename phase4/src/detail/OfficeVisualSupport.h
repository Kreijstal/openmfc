#pragma once
// Ribbon state read by the Office 2003 and Office 2007 painters.
#include "detail/RibbonBarElements.h"
#include "detail/RibbonCategoryLayout.h"

namespace openmfc::office_visual {
struct ElementLook {
    CRect rect;
    bool hot = false, pressed = false, disabled = false, checked = false;
    bool dropped = false, focused = false, quickAccess = false;
};

// Layout and input state of the ribbon normally live in the element table. An
// element that no OpenMFC ribbon has laid out can still carry them in its SDK
// members: those exist where a client compiled the class, and in the classes
// that are declared with their full layout, such as status bar panes.
inline ElementLook Look(const CMFCRibbonBaseElement* element, bool fullLayout = false) {
    namespace rs = openmfc::ribbon_side;
    ElementLook look;
    if (!element) return look;
    const bool own = rs::IsOwnObject(element);
    {
        std::lock_guard<std::recursive_mutex> lock(rs::Mutex());
        const auto* state = rs::Find(element);
        if ((own && !fullLayout) || (state && !rs::RectIsEmpty(state->rect))) {
            if (!state) return look;
            look.rect = CRect(state->rect);
            look.hot = state->bIsHighlighted != FALSE;
            look.pressed = state->bIsPressed != FALSE;
            look.disabled = state->bIsDisabled != FALSE;
            look.checked = state->bIsChecked != FALSE;
            look.dropped = state->bIsDroppedDown != FALSE;
            look.focused = state->bIsFocused != FALSE;
            look.quickAccess = state->bQuickAccessMode != FALSE;
            return look;
        }
    }
    const auto* bytes = reinterpret_cast<const BYTE*>(element);
    const auto field = [&](size_t offset) { return *reinterpret_cast<const BOOL*>(bytes + offset) != FALSE; };
    const auto flag = [&](unsigned slot, size_t offset) {
        return own ? field(offset) : rs::VSlot<rs::BoolGetterFn>(element, slot)(element) != FALSE;
    };
    look.rect = CRect(*reinterpret_cast<const RECT*>(bytes + 0xc8));
    look.hot = flag(rs::kSlotIsHighlighted, 0x13c);
    look.focused = flag(rs::kSlotIsFocused, 0x140);
    look.pressed = flag(rs::kSlotIsPressed, 0x144);
    look.disabled = flag(rs::kSlotIsDisabled, 0x148);
    look.checked = flag(rs::kSlotIsChecked, 0x14c);
    look.dropped = flag(rs::kSlotIsDroppedDown, 0x154);
    look.quickAccess = field(0x138);
    return look;
}

// 0 is AFX_CategoryColor_None; the seven colours start at 1.
inline int CategoryColor(const CMFCRibbonCategory* category) {
    const int color = category ? OpenMfcCategoryContext(category).color : 0;
    return color >= 1 && color <= 7 ? color : 0;
}

inline CMFCRibbonBar* ElementBar(const CMFCRibbonBaseElement* element) {
    if (!element) return nullptr;
    if (const auto* state = openmfc::ribbon_side::Find(element); state && state->pRibbonBar) return state->pRibbonBar;
    if (auto* category = element->GetParentCategory())
        if (auto* bar = category->GetParentRibbonBar()) return bar;
    return element->GetTopLevelRibbonBar();
}

// Arrows of CMenuImages, for builds without the menu image strip. The numbers
// are CMenuImages::IMAGES_IDS values of the SDK.
enum MenuGlyph { ArrowDown = 0, ArrowRight = 1, ArrowUp = 7, ArrowShowAll = 8, ArrowLeft = 9,
                 ArrowDownLarge = 13, ArrowRightLarge = 14, ArrowLeftLarge = 17 };

inline void DrawArrow(HDC dc, int glyph, const CRect& rect, COLORREF color) {
    CPoint origin(rect.left + (rect.Width() - 9 + 1) / 2, rect.top + (rect.Height() - 9 + 1) / 2);
    HBRUSH brush = ::CreateSolidBrush(color);
    const auto bar = [&](int x, int y, int cx, int cy) {
        const RECT area = {origin.x + x, origin.y + y, origin.x + x + cx, origin.y + y + cy};
        ::FillRect(dc, &area, brush);
    };
    // A triangle is a stack of bars, each two pixels shorter than the last.
    const auto triangle = [&](int length, int first, int along, int step, bool upright) {
        for (int size = length, i = 0; size > 0; size -= 2, ++i) {
            if (upright) bar(along + i * step, first + i, 1, size);
            else bar(first + i, along + i * step, size, 1);
        }
    };
    switch (glyph) {
    case ArrowDown: triangle(5, 2, 3, 1, false); break;
    case ArrowUp: triangle(5, 2, 5, -1, false); break;
    case ArrowRight: triangle(5, 2, 3, 1, true); break;
    case ArrowLeft: triangle(5, 2, 6, -1, true); break;
    case ArrowDownLarge: triangle(9, 0, 3, 1, false); break;
    case ArrowRightLarge: triangle(7, 1, 3, 1, true); break;
    case ArrowLeftLarge: triangle(7, 1, 5, -1, true); break;
    case ArrowShowAll:
        // Two chevrons pointing down.
        for (int y : {1, 5})
            for (int i = 0; i < 3; ++i) {
                bar(3 + i, y + i, 1, 2);
                if (i < 2) bar(7 - i, y + i, 1, 2);
            }
        break;
    default: break;
    }
    ::DeleteObject(brush);
}
} // namespace openmfc::office_visual
