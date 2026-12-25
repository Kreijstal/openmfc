// CDC — OpenMFC implementation.
// Sources: gdicore.cpp, manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include <cstdlib>
#include <new>

// A member function that returns an object by value receives the storage for it
// after the object, whereas a plain function would receive it first.

namespace {
// A CDC can have one DC for the output and another one that answers questions about the state, for
// example with a metafile. State has to change in both; the previous value is the one of the latter.
template<class Result, class Call>
Result OnBoth(CDC* dc, Result none, Call call) {
    Result result = none;
    if (dc->m_hDC != dc->m_hAttribDC) result = call(dc->m_hDC);
    if (dc->m_hAttribDC) result = call(dc->m_hAttribDC);
    return result;
}

// Lines and curves are drawn on the output only, but both DCs have their end as current position.
int DrawnTo(CDC* dc, BOOL drawn) {
    POINT end{};
    if (drawn && dc->m_hAttribDC && dc->m_hAttribDC != dc->m_hDC && ::GetCurrentPositionEx(dc->m_hDC, &end))
        ::MoveToEx(dc->m_hAttribDC, end.x, end.y, nullptr);
    return drawn;
}
}

// CDC default constructor
// Native construction and destruction are in CDCMessageSupport.cpp.
// CDC::DeleteDC
// Symbol: ?DeleteDC@CDC@@QEAAHXZ
extern "C" int MS_ABI impl__DeleteDC_CDC__QEAAHXZ(CDC* pThis) {
    if (!pThis || !pThis->m_hDC) return FALSE;
    return ::DeleteDC(pThis->Detach());
}
// CDC::SaveDC
// Symbol: ?SaveDC@CDC@@QEAAHXZ
extern "C" int MS_ABI impl__SaveDC_CDC__QEAAHXZ(CDC* pThis) {
    if (!pThis || !pThis->m_hDC) return 0;
    return ::SaveDC(pThis->m_hDC);
}
// CDC::RestoreDC
// Symbol: ?RestoreDC@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__RestoreDC_CDC__QEAAHH_Z(CDC* pThis, int nSavedDC) {
    if (!pThis || !pThis->m_hDC) return FALSE;
    return ::RestoreDC(pThis->m_hDC, nSavedDC);
}
// CDC::MoveTo (returns CPoint)
// Symbol: ?MoveTo@CDC@@QEAA?AVCPoint@@HH@Z
// Ordinal: 8501
extern "C" CPoint* MS_ABI impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(CDC* pThis, CPoint* storage, int x, int y) {
    POINT previous{};
    OnBoth<BOOL>(pThis, FALSE, [&](HDC dc) { return ::MoveToEx(dc, x, y, &previous); });
    return new (storage) CPoint(previous);
}
// CDC::LineTo
// Symbol: ?LineTo@CDC@@QEAAHHH@Z
// Ordinal: 8063
extern "C" int MS_ABI impl__LineTo_CDC__QEAAHHH_Z(CDC* pThis, int x, int y) {
    // A Windows metafile cannot tell its position, but it is known here.
    if (pThis->m_hAttribDC && pThis->m_hDC != pThis->m_hAttribDC) ::MoveToEx(pThis->m_hAttribDC, x, y, nullptr);
    return ::LineTo(pThis->m_hDC, x, y);
}
// CDC::SetBkMode
// Symbol: ?SetBkMode@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC* pThis, int nBkMode) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetBkMode(dc, nBkMode); });
}
// CDC::PatBlt
// Symbol: ?PatBlt@CDC@@QEAAHHHHHK@Z
extern "C" int MS_ABI impl__PatBlt_CDC__QEAAHHHHHK_Z(
    CDC* pThis, int x, int y, int nWidth, int nHeight, unsigned long dwRop) {
    if (!pThis || !pThis->m_hDC) return FALSE;
    return ::PatBlt(pThis->m_hDC, x, y, nWidth, nHeight, dwRop);
}
// CDC::SelectClipRgn
// Symbol: ?SelectClipRgn@CDC@@QEAAHPEAVCRgn@@@Z
extern "C" int MS_ABI impl__SelectClipRgn_CDC__QEAAHPEAVCRgn___Z(CDC* pThis, CRgn* pRgn) {
    HRGN hRgn = pRgn ? (HRGN)pRgn->GetSafeHandle() : nullptr;
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::SelectClipRgn(dc, hRgn); });
}
// CDC::SelectClipRgn (mode)
// Symbol: ?SelectClipRgn@CDC@@QEAAHPEAVCRgn@@H@Z
extern "C" int MS_ABI impl__SelectClipRgn_CDC__QEAAHPEAVCRgn__H_Z(CDC* pThis, CRgn* pRgn, int nMode) {
    HRGN hRgn = pRgn ? (HRGN)pRgn->GetSafeHandle() : nullptr;
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::ExtSelectClipRgn(dc, hRgn, nMode); });
}
// CDC::ExcludeClipRect
// Symbol: ?ExcludeClipRect@CDC@@QEAAHHHHH@Z
extern "C" int MS_ABI impl__ExcludeClipRect_CDC__QEAAHHHHH_Z(CDC* pThis, int x1, int y1, int x2, int y2) {
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::ExcludeClipRect(dc, x1, y1, x2, y2); });
}
// CDC::ExcludeClipRect (RECT)
// Symbol: ?ExcludeClipRect@CDC@@QEAAHPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__ExcludeClipRect_CDC__QEAAHPEBUtagRECT___Z(CDC* pThis, const RECT* lpRect) {
    if (!lpRect) return ERROR;
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::ExcludeClipRect(dc, lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); });
}
// CDC::IntersectClipRect
// Symbol: ?IntersectClipRect@CDC@@QEAAHHHHH@Z
extern "C" int MS_ABI impl__IntersectClipRect_CDC__QEAAHHHHH_Z(CDC* pThis, int x1, int y1, int x2, int y2) {
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::IntersectClipRect(dc, x1, y1, x2, y2); });
}
// CDC::IntersectClipRect (RECT)
// Symbol: ?IntersectClipRect@CDC@@QEAAHPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__IntersectClipRect_CDC__QEAAHPEBUtagRECT___Z(CDC* pThis, const RECT* lpRect) {
    if (!lpRect) return ERROR;
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::IntersectClipRect(dc, lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); });
}
// CDC::OffsetClipRgn
// Symbol: ?OffsetClipRgn@CDC@@QEAAHHH@Z
extern "C" int MS_ABI impl__OffsetClipRgn_CDC__QEAAHHH_Z(CDC* pThis, int x, int y) {
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::OffsetClipRgn(dc, x, y); });
}
// CDC::OffsetClipRgn (SIZE)
// Symbol: ?OffsetClipRgn@CDC@@QEAAHUtagSIZE@@@Z
extern "C" int MS_ABI impl__OffsetClipRgn_CDC__QEAAHUtagSIZE___Z(CDC* pThis, SIZE size) {
    return impl__OffsetClipRgn_CDC__QEAAHHH_Z(pThis, size.cx, size.cy);
}
// CDC::FillSolidRect
// Symbol: ?FillSolidRect@CDC@@QEAAXHHHHK@Z
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXHHHHK_Z(
    CDC* pThis, int x, int y, int cx, int cy, unsigned long clr) {
    if (!pThis || !pThis->m_hDC) return;
    RECT rc = {x, y, x + cx, y + cy};
    ::SetBkColor(pThis->m_hDC, clr);
    ::ExtTextOutW(pThis->m_hDC, 0, 0, ETO_OPAQUE, &rc, nullptr, 0, nullptr);
}
// CDC::FillSolidRect (RECT)
// Symbol: ?FillSolidRect@CDC@@QEAAXPEBUtagRECT@@K@Z
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clr) {
    if (!lpRect) return;
    impl__FillSolidRect_CDC__QEAAXHHHHK_Z(
        pThis,
        lpRect->left,
        lpRect->top,
        lpRect->right - lpRect->left,
        lpRect->bottom - lpRect->top,
        clr);
}
// CDC::FromHandle
// Symbol: ?FromHandle@CDC@@SAPEAV1@PEAUHDC__@@@Z
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC hDC) {
    return GetTempDC(hDC);
}
// CDC::DeleteTempMap
// Symbol: ?DeleteTempMap@CDC@@SAXXZ
extern "C" void MS_ABI impl__DeleteTempMap_CDC__SAXXZ() {
    DeleteTempDCMap();
}
namespace {
// Sizes are converted with the extents alone: the origins do not matter and a size has no sign.
struct Extents {
    SIZE window{}, viewport{};
    explicit Extents(HDC dc) {
        ::GetWindowExtEx(dc, &window);
        ::GetViewportExtEx(dc, &viewport);
    }
};

// Modes with a physical unit have a fixed ratio to HIMETRIC. For the others the logical resolution counts.
bool HasPhysicalUnit(int mode) { return mode > MM_TEXT && mode < MM_ISOTROPIC; }

// Converts while the DC is in HIMETRIC mode. Returns false for a mode without a physical unit.
template<class Convert>
bool InHimetricMode(const CDC* dc, Convert convert) {
    const int mode = ::GetMapMode(dc->m_hAttribDC);
    if (!HasPhysicalUnit(mode)) return false;
    CDC* const changed = const_cast<CDC*>(dc);
    changed->SetMapMode(MM_HIMETRIC);
    convert();
    changed->SetMapMode(mode);
    return true;
}
}

// CDC::DPtoLP (SIZE)
// Symbol: ?DPtoLP@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__DPtoLP_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    if (!lpSize) return;
    const Extents extents(pThis->m_hAttribDC);
    lpSize->cx = ::MulDiv(lpSize->cx, std::abs(extents.window.cx), std::abs(extents.viewport.cx));
    lpSize->cy = ::MulDiv(lpSize->cy, std::abs(extents.window.cy), std::abs(extents.viewport.cy));
}
// CDC::LPtoDP (SIZE)
// Symbol: ?LPtoDP@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__LPtoDP_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    if (!lpSize) return;
    const Extents extents(pThis->m_hAttribDC);
    lpSize->cx = ::MulDiv(lpSize->cx, std::abs(extents.viewport.cx), std::abs(extents.window.cx));
    lpSize->cy = ::MulDiv(lpSize->cy, std::abs(extents.viewport.cy), std::abs(extents.window.cy));
}
// CDC::SaveDC (virtual override, UEAA)
// CDC::ScaleWindowExt (virtual, UEAA)
// CDC::SetPolyFillMode
// Symbol: ?SetPolyFillMode@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetPolyFillMode_CDC__QEAAHH_Z(CDC* pThis, int nPolyFillMode) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetPolyFillMode(dc, nPolyFillMode); });
}
// CDC::SetROP2
// Symbol: ?SetROP2@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetROP2_CDC__QEAAHH_Z(CDC* pThis, int nDrawMode) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetROP2(dc, nDrawMode); });
}
// CDC::SetStretchBltMode
// Symbol: ?SetStretchBltMode@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetStretchBltMode_CDC__QEAAHH_Z(CDC* pThis, int nStretchMode) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetStretchBltMode(dc, nStretchMode); });
}
// CDC::SetTextAlign
// Symbol: ?SetTextAlign@CDC@@QEAAII@Z
extern "C" unsigned int MS_ABI impl__SetTextAlign_CDC__QEAAII_Z(CDC* pThis, unsigned int nFlags) {
    const UINT previous = OnBoth<UINT>(pThis, GDI_ERROR, [&](HDC dc) { return ::SetTextAlign(dc, nFlags); });
    return pThis->m_hAttribDC ? previous : GDI_ERROR;
}
// CDC::SetTextCharacterExtra
// Symbol: ?SetTextCharacterExtra@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetTextCharacterExtra_CDC__QEAAHH_Z(CDC* pThis, int nCharExtra) {
    return OnBoth<int>(pThis, 0x80000000, [&](HDC dc) { return ::SetTextCharacterExtra(dc, nCharExtra); });
}
// CDC::SetTextJustification
// Symbol: ?SetTextJustification@CDC@@QEAAHHH@Z
extern "C" int MS_ABI impl__SetTextJustification_CDC__QEAAHHH_Z(CDC* pThis, int nBreakExtra, int nBreakCount) {
    return OnBoth<int>(pThis, FALSE, [&](HDC dc) { return ::SetTextJustification(dc, nBreakExtra, nBreakCount); });
}
// CDC::SetArcDirection
// Symbol: ?SetArcDirection@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetArcDirection_CDC__QEAAHH_Z(CDC* pThis, int nArcDirection) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetArcDirection(dc, nArcDirection); });
}
// CDC::SetGraphicsMode
// Symbol: ?SetGraphicsMode@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SetGraphicsMode_CDC__QEAAHH_Z(CDC* pThis, int nGraphicsMode) {
    return OnBoth<int>(pThis, 0, [&](HDC dc) { return ::SetGraphicsMode(dc, nGraphicsMode); });
}
// CDC::GetLayout
// Symbol: ?GetLayout@CDC@@QEBAKXZ
extern "C" unsigned long MS_ABI impl__GetLayout_CDC__QEBAKXZ(const CDC* pThis) {
    if (!pThis || !pThis->m_hDC) return GDI_ERROR;
    return ::GetLayout(pThis->m_hDC);
}
// CDC::SetLayout
// Symbol: ?SetLayout@CDC@@QEAAKK@Z
extern "C" unsigned long MS_ABI impl__SetLayout_CDC__QEAAKK_Z(CDC* pThis, unsigned long dwLayout) {
    if (!pThis || !pThis->m_hDC) return GDI_ERROR;
    return ::SetLayout(pThis->m_hDC, dwLayout);
}
// CDC::SetColorAdjustment
// Symbol: ?SetColorAdjustment@CDC@@QEAAHPEBUtagCOLORADJUSTMENT@@@Z
extern "C" int MS_ABI impl__SetColorAdjustment_CDC__QEAAHPEBUtagCOLORADJUSTMENT___Z(
    CDC* pThis, const COLORADJUSTMENT* lpColorAdjust) {
    if (!lpColorAdjust) return FALSE;
    return OnBoth<int>(pThis, FALSE, [&](HDC dc) { return ::SetColorAdjustment(dc, lpColorAdjust); });
}
// CDC::SetWorldTransform
// Symbol: ?SetWorldTransform@CDC@@QEAAHPEBUtagXFORM@@@Z
extern "C" int MS_ABI impl__SetWorldTransform_CDC__QEAAHPEBUtagXFORM___Z(CDC* pThis, const XFORM* pXForm) {
    if (!pXForm) return FALSE;
    return OnBoth<int>(pThis, FALSE, [&](HDC dc) { return ::SetWorldTransform(dc, pXForm); });
}
// CDC::ModifyWorldTransform
// Symbol: ?ModifyWorldTransform@CDC@@QEAAHPEBUtagXFORM@@K@Z
extern "C" int MS_ABI impl__ModifyWorldTransform_CDC__QEAAHPEBUtagXFORM__K_Z(
    CDC* pThis, const XFORM* pXForm, unsigned long iMode) {
    return OnBoth<int>(pThis, FALSE, [&](HDC dc) { return ::ModifyWorldTransform(dc, pXForm, iMode); });
}
// CDC::SetMapperFlags
// Symbol: ?SetMapperFlags@CDC@@QEAAKK@Z
extern "C" unsigned long MS_ABI impl__SetMapperFlags_CDC__QEAAKK_Z(CDC* pThis, unsigned long dwFlag) {
    return OnBoth<unsigned long>(pThis, GDI_ERROR, [&](HDC dc) { return ::SetMapperFlags(dc, dwFlag); });
}
// CDC::GetClipBox (virtual, UEBA)
// Symbol: ?SelectObject@CDC@@QEAAPEAVCPen@@PEAV2@@Z
extern "C" CPen* MS_ABI impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(CDC* pThis, CPen* pPen) {
    if (!pPen) return nullptr;
    HGDIOBJ hOld = OnBoth<HGDIOBJ>(pThis, nullptr, [&](HDC dc) { return ::SelectObject(dc, pPen->GetSafeHandle()); });
    if (!hOld) return nullptr;
    // Return a temporary wrapper for the old object
    CGdiObject* pOld = GetTempGdiObject(hOld);
    return (CPen*)pOld;
}
// CDC::SelectObject(CBrush*)
// Symbol: ?SelectObject@CDC@@QEAAPEAVCBrush@@PEAV2@@Z
extern "C" CBrush* MS_ABI impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z(CDC* pThis, CBrush* pBrush) {
    if (!pBrush) return nullptr;
    HGDIOBJ hOld = OnBoth<HGDIOBJ>(pThis, nullptr, [&](HDC dc) { return ::SelectObject(dc, pBrush->GetSafeHandle()); });
    if (!hOld) return nullptr;
    CGdiObject* pOld = GetTempGdiObject(hOld);
    return (CBrush*)pOld;
}
// CDC::SelectObject(CFont*) (virtual, UEAA)
// Symbol: ?SelectObject@CDC@@QEAAHPEAVCRgn@@@Z
extern "C" int MS_ABI impl__SelectObject_CDC__QEAAHPEAVCRgn___Z(CDC* pThis, CRgn* pRgn) {
    if (!pRgn) return ERROR;
    HRGN hRgn = (HRGN)pRgn->GetSafeHandle();
    return OnBoth<int>(pThis, ERROR, [&](HDC dc) { return ::SelectClipRgn(dc, hRgn); });
}
// CDC::SelectPalette
// Symbol: ?SelectPalette@CDC@@QEAAPEAVCPalette@@PEAV2@H@Z
extern "C" CPalette* MS_ABI impl__SelectPalette_CDC__QEAAPEAVCPalette__PEAV2_H_Z(
    CDC* pThis, CPalette* pPalette, int bForceBackground) {
    if (!pThis || !pThis->m_hDC || !pPalette) return nullptr;
    HPALETTE hOld = ::SelectPalette(pThis->m_hDC,
                                    (HPALETTE)pPalette->GetSafeHandle(),
                                    bForceBackground);
    if (!hOld) return nullptr;
    // Wrap in a temporary CGdiObject cast to CPalette*
    CGdiObject* pOld = GetTempGdiObject((HGDIOBJ)hOld);
    return (CPalette*)pOld;
}
// CDC::SelectStockObject (virtual, UEAA)
// Symbol: ?SelectGdiObject@CDC@@KAPEAVCGdiObject@@PEAUHDC__@@PEAX@Z
extern "C" CGdiObject* MS_ABI impl__SelectGdiObject_CDC__KAPEAVCGdiObject__PEAUHDC____PEAX_Z(
    HDC hDC, HGDIOBJ hObj) {
    if (!hDC || !hObj) return nullptr;
    HGDIOBJ hOld = ::SelectObject(hDC, hObj);
    return GetTempGdiObject(hOld);
}
// CDC::SelectClipPath
// Symbol: ?SelectClipPath@CDC@@QEAAHH@Z
extern "C" int MS_ABI impl__SelectClipPath_CDC__QEAAHH_Z(CDC* pThis, int nMode) {
    if (!pThis || !pThis->m_hDC) return FALSE;
    if (!::SelectClipPath(pThis->m_hDC, nMode) || !pThis->m_hAttribDC) return FALSE;
    if (pThis->m_hAttribDC == pThis->m_hDC) return TRUE;
    // The path exists in the output DC only.
    const HRGN region = ::CreateRectRgn(0, 0, 0, 0);
    const BOOL clipped = ::GetClipRgn(pThis->m_hDC, region) > 0 && ::SelectClipRgn(pThis->m_hAttribDC, region) != ERROR;
    ::DeleteObject(region);
    return clipped;
}
// CDC::SetAttribDC (virtual, UEAA)
// Symbol: ?ArcTo@CDC@@QEAAHHHHHHHHH@Z
extern "C" int MS_ABI impl__ArcTo_CDC__QEAAHHHHHHHHH_Z(
    CDC* pThis, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4) {
    if (!pThis || !pThis->m_hDC) return FALSE;
    return DrawnTo(pThis, ::ArcTo(pThis->m_hDC, x1, y1, x2, y2, x3, y3, x4, y4));
}
// CDC::PolylineTo
// Symbol: ?PolylineTo@CDC@@QEAAHPEBUtagPOINT@@H@Z
extern "C" int MS_ABI impl__PolylineTo_CDC__QEAAHPEBUtagPOINT__H_Z(
    CDC* pThis, const POINT* lpPoints, int nCount) {
    if (!pThis || !pThis->m_hDC || !lpPoints) return FALSE;
    return DrawnTo(pThis, ::PolylineTo(pThis->m_hDC, lpPoints, (DWORD)nCount));
}
// CDC::PolyBezierTo
// Symbol: ?PolyBezierTo@CDC@@QEAAHPEBUtagPOINT@@H@Z
extern "C" int MS_ABI impl__PolyBezierTo_CDC__QEAAHPEBUtagPOINT__H_Z(
    CDC* pThis, const POINT* lpPoints, int nCount) {
    if (!pThis || !pThis->m_hDC || !lpPoints) return FALSE;
    return DrawnTo(pThis, ::PolyBezierTo(pThis->m_hDC, lpPoints, (DWORD)nCount));
}
// CDC::PolyDraw
// Symbol: ?PolyDraw@CDC@@QEAAHPEBUtagPOINT@@PEBEH@Z
extern "C" int MS_ABI impl__PolyDraw_CDC__QEAAHPEBUtagPOINT__PEBEH_Z(
    CDC* pThis, const POINT* lpPoints, const BYTE* lpTypes, int nCount) {
    if (!pThis || !pThis->m_hDC || !lpPoints) return FALSE;
    return DrawnTo(pThis, ::PolyDraw(pThis->m_hDC, lpPoints, lpTypes, nCount));
}
// CDC::PlayMetaFile
// Symbol: ?PlayMetaFile@CDC@@QEAAHPEAUHMETAFILE__@@@Z
extern "C" int MS_ABI impl__PlayMetaFile_CDC__QEAAHPEAUHMETAFILE_____Z(CDC* pThis, HMETAFILE hMF) {
    if (!pThis || !pThis->m_hDC || !hMF) return FALSE;
    return ::PlayMetaFile(pThis->m_hDC, hMF);
}
// CDC::StartDocW
// Symbol: ?StartDocW@CDC@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__StartDocW_CDC__QEAAHPEB_W_Z(CDC* pThis, const wchar_t* lpszDocName) {
    if (!pThis || !pThis->m_hDC) return SP_ERROR;
    DOCINFOW di = {};
    di.cbSize = sizeof(di);
    di.lpszDocName = lpszDocName;
    return ::StartDocW(pThis->m_hDC, &di);
}
// CDC::Draw3dRect (int coords)
// Symbol: ?Draw3dRect@CDC@@QEAAXHHHHKK@Z
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXHHHHKK_Z(
    CDC* pThis, int x, int y, int cx, int cy,
    unsigned long clrTopLeft, unsigned long clrBottomRight) {
    if (!pThis || !pThis->m_hDC) return;
    RECT rc = {x, y, x + cx, y + cy};
    // Top and left edges
    RECT rcEdge = {rc.left, rc.top, rc.right - 1, rc.top + 1};
    ::SetBkColor(pThis->m_hDC, clrTopLeft);
    ::ExtTextOutW(pThis->m_hDC, 0, 0, ETO_OPAQUE, &rcEdge, nullptr, 0, nullptr);
    rcEdge = {rc.left, rc.top, rc.left + 1, rc.bottom - 1};
    ::ExtTextOutW(pThis->m_hDC, 0, 0, ETO_OPAQUE, &rcEdge, nullptr, 0, nullptr);
    // Bottom and right edges
    rcEdge = {rc.left, rc.bottom - 1, rc.right, rc.bottom};
    ::SetBkColor(pThis->m_hDC, clrBottomRight);
    ::ExtTextOutW(pThis->m_hDC, 0, 0, ETO_OPAQUE, &rcEdge, nullptr, 0, nullptr);
    rcEdge = {rc.right - 1, rc.top, rc.right, rc.bottom};
    ::ExtTextOutW(pThis->m_hDC, 0, 0, ETO_OPAQUE, &rcEdge, nullptr, 0, nullptr);
}
// CDC::Draw3dRect (RECT)
// Symbol: ?Draw3dRect@CDC@@QEAAXPEBUtagRECT@@KK@Z
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(
    CDC* pThis, const RECT* lpRect,
    unsigned long clrTopLeft, unsigned long clrBottomRight) {
    if (!lpRect) return;
    impl__Draw3dRect_CDC__QEAAXHHHHKK_Z(
        pThis,
        lpRect->left, lpRect->top,
        lpRect->right - lpRect->left,
        lpRect->bottom - lpRect->top,
        clrTopLeft, clrBottomRight);
}
namespace {
struct HalftoneBrush {
    HBRUSH handle = nullptr;

    HalftoneBrush() {
        WORD rows[8] = {0x5555, 0xaaaa, 0x5555, 0xaaaa, 0x5555, 0xaaaa, 0x5555, 0xaaaa};
        if (HBITMAP pattern = ::CreateBitmap(8, 8, 1, 1, rows)) {
            handle = ::CreatePatternBrush(pattern);
            ::DeleteObject(pattern);
        }
    }
    ~HalftoneBrush() {
        if (handle) ::DeleteObject(handle);
    }
};

HRGN DragBorder(const RECT& bounds, SIZE size) {
    HRGN outer = ::CreateRectRgnIndirect(&bounds);
    if (!outer) return nullptr;
    RECT inside = bounds;
    ::InflateRect(&inside, -size.cx, -size.cy);
    if (::IntersectRect(&inside, &inside, &bounds)) {
        HRGN inner = ::CreateRectRgnIndirect(&inside);
        if (!inner) {
            ::DeleteObject(outer);
            return nullptr;
        }
        ::CombineRgn(outer, outer, inner, RGN_DIFF);
        ::DeleteObject(inner);
    }
    return outer;
}

void InvertDragBorder(HDC dc, HRGN border, HGDIOBJ brush) {
    if (!border || !brush) return;
    int saved = ::SaveDC(dc);
    if (!saved) return;
    RECT area{};
    if (::GetRgnBox(border, &area) > NULLREGION &&
        ::ExtSelectClipRgn(dc, border, RGN_AND) > NULLREGION) {
        ::SelectObject(dc, brush);
        ::PatBlt(dc, area.left, area.top, area.right - area.left, area.bottom - area.top, PATINVERT);
    }
    ::RestoreDC(dc, saved);
}
}

// Symbol: ?GetHalftoneBrush@CDC@@SAPEAVCBrush@@XZ
extern "C" CBrush* MS_ABI impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ() {
    static HalftoneBrush brush;
    return brush.handle ? static_cast<CBrush*>(GetTempGdiObject(brush.handle)) : nullptr;
}

// Symbol: ?DrawDragRect@CDC@@QEAAXPEBUtagRECT@@UtagSIZE@@01PEAVCBrush@@2@Z
extern "C" void MS_ABI impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
    CDC* self, const RECT* bounds, SIZE size, const RECT* previous, SIZE previousSize,
    CBrush* brush, CBrush* previousBrush) {
    if (!self || !self->m_hDC || !bounds) return;
    if (!brush) brush = impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
    if (!brush) return;
    if (!previousBrush) previousBrush = brush;
    HRGN current = DragBorder(*bounds, size);
    HRGN last = previous ? DragBorder(*previous, previousSize) : nullptr;
    if (last) {
        // With identical brushes the shared pixels cancel, so invert only
        // the symmetric difference to avoid flicker during motion.
        if (current && previousBrush->GetSafeHandle() == brush->GetSafeHandle())
            ::CombineRgn(current, current, last, RGN_XOR);
        else
            InvertDragBorder(self->m_hDC, last, previousBrush->GetSafeHandle());
        ::DeleteObject(last);
    }
    if (current) {
        InvertDragBorder(self->m_hDC, current, brush->GetSafeHandle());
        ::DeleteObject(current);
    }
}

// CDC::DPtoHIMETRIC
// Symbol: ?DPtoHIMETRIC@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__DPtoHIMETRIC_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    if (!lpSize || InHimetricMode(pThis, [&] { impl__DPtoLP_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize); })) return;
    lpSize->cx = ::MulDiv(lpSize->cx, 2540, ::GetDeviceCaps(pThis->m_hAttribDC, LOGPIXELSX));
    lpSize->cy = ::MulDiv(lpSize->cy, 2540, ::GetDeviceCaps(pThis->m_hAttribDC, LOGPIXELSY));
}
// CDC::LPtoHIMETRIC
// Symbol: ?LPtoHIMETRIC@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__LPtoHIMETRIC_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    impl__LPtoDP_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize);
    impl__DPtoHIMETRIC_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize);
}
// CDC::HIMETRICtoDP
// Symbol: ?HIMETRICtoDP@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__HIMETRICtoDP_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    if (!lpSize || InHimetricMode(pThis, [&] { impl__LPtoDP_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize); })) return;
    lpSize->cx = ::MulDiv(lpSize->cx, ::GetDeviceCaps(pThis->m_hAttribDC, LOGPIXELSX), 2540);
    lpSize->cy = ::MulDiv(lpSize->cy, ::GetDeviceCaps(pThis->m_hAttribDC, LOGPIXELSY), 2540);
}
// CDC::HIMETRICtoLP
// Symbol: ?HIMETRICtoLP@CDC@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__HIMETRICtoLP_CDC__QEBAXPEAUtagSIZE___Z(const CDC* pThis, SIZE* lpSize) {
    impl__HIMETRICtoDP_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize);
    impl__DPtoLP_CDC__QEBAXPEAUtagSIZE___Z(pThis, lpSize);
}
// CDC::CreateObject (static) - runtime allocation
// Symbol: ?CreateObject@CDC@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CDC__SAPEAVCObject__XZ() {
    return new CDC();
}
// Symbol: ?GetRuntimeClass@CDC@@UEBAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetRuntimeClass_CDC__UEBAPEAUCRuntimeClass__XZ(void* pThis) {
    (void)pThis;
    return &CDC::classCDC;
}
// Symbol: ?GetThisClass@CDC@@SAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetThisClass_CDC__SAPEAUCRuntimeClass__XZ() {
    return &CDC::classCDC;
}
