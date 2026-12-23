// CFont — OpenMFC implementation.
// Sources: gdicore.cpp, manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL

#include <cstdlib>
#include "detail/GdicoreSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

CFont::CFont() = default;

extern "C" int MS_ABI impl__CreatePointFontIndirect_CFont__QEAAHPEBUtagLOGFONTW__PEAVCDC___Z(CFont*, const LOGFONTW*, CDC*);
// CFont::CreatePointFont
// Symbol: ?CreatePointFont@CFont@@QEAAHHPEB_WPEAVCDC@@@Z
extern "C" int MS_ABI impl__CreatePointFont_CFont__QEAAHHPEB_WPEAVCDC___Z(
    CFont* pThis, int nPointSize, const wchar_t* lpszFaceName, CDC* pDC) {
    if (!pThis) return FALSE;
    LOGFONTW lf = {};
    lf.lfCharSet = DEFAULT_CHARSET;   // symbol fonts are found by name
    lf.lfHeight = nPointSize;
    if (lpszFaceName) wcsncpy(lf.lfFaceName, lpszFaceName, LF_FACESIZE - 1);
    return impl__CreatePointFontIndirect_CFont__QEAAHPEBUtagLOGFONTW__PEAVCDC___Z(pThis, &lf, pDC);
}
// CFont::CreatePointFontIndirect
// Symbol: ?CreatePointFontIndirect@CFont@@QEAAHPEBUtagLOGFONTW@@PEAVCDC@@@Z
extern "C" int MS_ABI impl__CreatePointFontIndirect_CFont__QEAAHPEBUtagLOGFONTW__PEAVCDC___Z(
    CFont* pThis, const LOGFONTW* lpLogFont, CDC* pDC) {
    if (!pThis || !lpLogFont) return FALSE;

    LOGFONTW lf = *lpLogFont;
    const bool screen = !pDC || !pDC->m_hAttribDC;
    const HDC dc = screen ? ::GetDC(nullptr) : static_cast<HDC>(pDC->m_hAttribDC);
    // Tenths of a point become the logical units of the device context.
    POINT size{0, ::MulDiv(::GetDeviceCaps(dc, LOGPIXELSY), lf.lfHeight, 720)}, origin{};
    ::DPtoLP(dc, &size, 1);
    ::DPtoLP(dc, &origin, 1);
    lf.lfHeight = -std::abs(size.y - origin.y);
    if (screen) ::ReleaseDC(nullptr, dc);

    pThis->DeleteObject();
    return pThis->Attach(::CreateFontIndirectW(&lf));
}
// Symbol: ?GetRuntimeClass@CFont@@UEBAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetRuntimeClass_CFont__UEBAPEAUCRuntimeClass__XZ(
    void* pThis) {
    (void)pThis;
    return &CFont::classCFont;
}
// Symbol: ?GetThisClass@CFont@@SAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetThisClass_CFont__SAPEAUCRuntimeClass__XZ() {
    return &CFont::classCFont;
}
