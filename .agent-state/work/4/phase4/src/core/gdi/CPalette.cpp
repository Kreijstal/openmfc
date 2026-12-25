// CPalette: a logical palette. Programs have these functions inline from afxwin1.inl.

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"

CPalette::CPalette() : CGdiObject() {
}
CPalette::~CPalette() {
}
int CPalette::CreatePalette(const LOGPALETTE* lpLogPalette) {
    if (!lpLogPalette) return FALSE;
    DeleteObject();
    return Attach(::CreatePalette(lpLogPalette));
}
int CPalette::CreateHalftonePalette(CDC* pDC) {
    if (!pDC || !pDC->m_hDC) return FALSE;
    DeleteObject();
    return Attach(::CreateHalftonePalette(pDC->m_hDC));
}
int CPalette::GetEntryCount() const {
    WORD count = 0;
    ::GetObjectW(m_hObject, sizeof(count), &count);
    return count;
}
unsigned int CPalette::GetPaletteEntries(unsigned int nStartIndex, unsigned int nNumEntries,
                                          PALETTEENTRY* lpPaletteColors) const {
    return ::GetPaletteEntries(static_cast<HPALETTE>(m_hObject), nStartIndex, nNumEntries, lpPaletteColors);
}
unsigned int CPalette::SetPaletteEntries(unsigned int nStartIndex, unsigned int nNumEntries,
                                          PALETTEENTRY* lpPaletteColors) {
    return ::SetPaletteEntries(static_cast<HPALETTE>(m_hObject), nStartIndex, nNumEntries, lpPaletteColors);
}
void CPalette::AnimatePalette(unsigned int nStartIndex, unsigned int nNumEntries,
                              PALETTEENTRY* lpPaletteColors) {
    ::AnimatePalette(static_cast<HPALETTE>(m_hObject), nStartIndex, nNumEntries, lpPaletteColors);
}
int CPalette::ResizePalette(unsigned int nNumEntries) {
    return ::ResizePalette(static_cast<HPALETTE>(m_hObject), nNumEntries);
}
unsigned int CPalette::GetNearestPaletteIndex(unsigned long crColor) const {
    return ::GetNearestPaletteIndex(static_cast<HPALETTE>(m_hObject), crColor);
}
// Symbol: ?GetRuntimeClass@CPalette@@UEBAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetRuntimeClass_CPalette__UEBAPEAUCRuntimeClass__XZ(void* /*pThis*/) {
    return &CPalette::classCPalette;
}
// Symbol: ?GetThisClass@CPalette@@SAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetThisClass_CPalette__SAPEAUCRuntimeClass__XZ() {
    return &CPalette::classCPalette;
}
