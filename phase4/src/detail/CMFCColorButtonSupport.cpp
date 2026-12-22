#define OPENMFC_APPCORE_IMPL
#include "CMFCColorButtonSupport.h"
#include <algorithm>
#include <vector>

namespace colors = openmfc::detail::colors;

void CMFCColorButton::RebuildPalette(CPalette* source) {
    if (!m_pPalette) m_pPalette = new CPalette();
    if (source && source != m_pPalette) colors::LoadColors(source, m_Colors);
    if (m_Colors.IsEmpty()) colors::LoadColors(nullptr, m_Colors);
    if (auto old = m_pPalette->Detach()) ::DeleteObject(old);
    const auto count = (std::min<INT_PTR>)(m_Colors.GetSize(), 256);
    if (!count) return;
    std::vector<BYTE> storage(sizeof(LOGPALETTE) + (count - 1) * sizeof(PALETTEENTRY));
    auto* palette = reinterpret_cast<LOGPALETTE*>(storage.data());
    palette->palVersion = 0x300;
    palette->palNumEntries = static_cast<WORD>(count);
    for (int i = 0; i < count; ++i) {
        const COLORREF color = m_Colors[i];
        palette->palPalEntry[i] = {GetRValue(color), GetGValue(color), GetBValue(color), 0};
    }
    m_pPalette->Attach(::CreatePalette(palette));
}

void CMFCColorButton::SetPalette(CPalette* palette) {
    if (!palette) m_Colors.RemoveAll();
    RebuildPalette(palette);
    colors::Invalidate(this);
}

void CMFCColorButton::SetDocumentColors(const wchar_t* label, const CMFCColorBar::List& colors) {
    m_strDocColorsText = label ? label : L"";
    colors::CopyList(colors, m_lstDocColors);
}

void CMFCColorButton::EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL) {
    m_strAutoColorText = label ? label : L"";
    m_ColorAutomatic = color;
    colors::Invalidate(this);
}

void CMFCColorButton::EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL) {
    m_strOtherText = label ? label : L"";
    m_bAltColorDlg = alternate;
}
