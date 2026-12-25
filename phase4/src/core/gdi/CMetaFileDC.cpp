// CMetaFileDC: records into a metafile (m_hDC) and answers questions about text, clipping and the
// viewport from a second DC (m_hAttribDC), because a metafile has no device behind it.

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
#include <cwchar>
#include <new>

extern "C" void MS_ABI impl__AdjustCP_CMetaFileDC__IEAAXH_Z(CMetaFileDC* pThis, int cx);

namespace {

// The DC with the current viewport. It is not recorded, unless there is only the metafile.
HDC ViewportDC(const CMetaFileDC* dc) {
    return dc->m_hAttribDC ? dc->m_hAttribDC : dc->m_hDC;
}

// Text output has to move the current position of the attribute DC as well.
bool TextMovesPosition(const CMetaFileDC* dc) {
    return dc->m_hAttribDC && (::GetTextAlign(dc->m_hAttribDC) & TA_UPDATECP);
}

int Overhang(const CMetaFileDC* dc) {
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(dc->m_hAttribDC, &metrics);
    return metrics.tmOverhang;
}

int TextWidth(const CMetaFileDC* dc, const wchar_t* text, int count) {
    SIZE extent{};
    ::GetTextExtentPoint32W(dc->m_hAttribDC, text, count, &extent);
    return extent.cx;
}

// Escapes that ask for or change a state of the device, in contrast to those that print something.
bool ConcernsDeviceState(int escape) {
    switch (escape) {
    case NEXTBAND: case SETCOLORTABLE: case GETCOLORTABLE: case FLUSHOUTPUT: case DRAFTMODE: case QUERYESCSUPPORT:
    case GETPHYSPAGESIZE: case GETPRINTINGOFFSET: case GETSCALINGFACTOR:
    case GETPENWIDTH: case SETCOPYCOUNT: case SELECTPAPERSOURCE:
    case GETTECHNOLOGY: case SETLINECAP: case SETLINEJOIN: case SETMITERLIMIT: case BANDINFO:
    case GETVECTORPENSIZE: case GETVECTORBRUSHSIZE: case ENABLEDUPLEX:
    case GETSETPAPERBINS: case GETSETPRINTORIENT: case ENUMPAPERBINS: case SETDIBSCALING:
    case ENUMPAPERMETRICS: case GETSETPAPERMETRICS:
    case GETEXTENDEDTEXTMETRICS: case GETEXTENTTABLE: case GETPAIRKERNTABLE: case GETTRACKKERNTABLE:
    case ENABLERELATIVEWIDTHS: case ENABLEPAIRKERNING: case SETKERNTRACK: case SETALLJUSTVALUES: case SETCHARSET:
    case SET_BACKGROUND_COLOR: case SET_SCREEN_ANGLE: case SET_SPREAD:
        return true;
    }
    return false;
}

// Tab stops as TabbedTextOut has them: none for stops at regular distances of the font, one for
// stops at this distance, or a list, after which the regular distances follow.
class TabStops {
public:
    TabStops(HDC dc, const int* stops, int count, int origin) : origin_(origin) {
        if (stops && count > 1) {
            stops_ = stops;
            count_ = count;
        } else if (stops && count == 1) {
            distance_ = *stops ? *stops : 1;
            return;
        } else if (stops && count < 0) {
            distance_ = 0;
            return;
        }
        // Windows has its own idea of the average width of a character.
        distance_ = LOWORD(::GetTabbedTextExtentW(dc, L"\t", 1, 0, nullptr));
    }
    int After(int x) const {
        for (int i = 0; i < count_; ++i)
            if (x < origin_ + stops_[i]) return origin_ + stops_[i];
        return distance_ ? origin_ + ((x - origin_) / distance_ + 1) * distance_ : x;
    }

private:
    const int* stops_ = nullptr;
    int count_ = 0;
    int distance_ = 0;
    int origin_;
};

// The metafile cannot say how much space the text takes, therefore DrawText for the attribute DC
// measures it. Text at the current position has one line.
template<class Draw>
int DrawFormatted(CMetaFileDC* dc, const wchar_t* text, RECT* rect, UINT format, Draw draw) {
    if (!text || !rect) AfxThrowInvalidArgException();
    RECT measured = *rect;
    const int height = draw(dc->m_hDC, rect, format);
    if ((format & DT_CALCRECT) || !TextMovesPosition(dc)) return height;
    const int measuredHeight = draw(dc->m_hAttribDC, &measured, format | DT_SINGLELINE | DT_CALCRECT);
    impl__AdjustCP_CMetaFileDC__IEAAXH_Z(dc, measured.right - measured.left);
    return measuredHeight;
}

} // namespace

CMetaFileDC::CMetaFileDC() : CDC() {
}
CMetaFileDC::~CMetaFileDC() {
    // Only a Windows metafile is discarded. Another DC in this object belongs to somebody else.
    if (m_hDC) ::DeleteMetaFile(::CloseMetaFile(Detach()));
}
int CMetaFileDC::Create(const wchar_t* lpszFilename) {
    return Attach(::CreateMetaFileW(lpszFilename));
}
int CMetaFileDC::CreateEnhanced(void* pDC, const wchar_t* lpszFilename,
                                 const RECT* lpBounds, const wchar_t* lpszDescription) {
    const CDC* reference = static_cast<const CDC*>(pDC);
    return Attach(::CreateEnhMetaFileW(reference ? reference->GetSafeHdc() : nullptr, lpszFilename, lpBounds, lpszDescription));
}
void* CMetaFileDC::Close() {
    return ::CloseMetaFile(Detach());
}
void* CMetaFileDC::CloseEnhanced() {
    return ::CloseEnhMetaFile(Detach());
}
// Symbol: ?AdjustCP@CMetaFileDC@@IEAAXH@Z
extern "C" void MS_ABI impl__AdjustCP_CMetaFileDC__IEAAXH_Z(CMetaFileDC* pThis, int cx) {
    const HDC dc = pThis->m_hAttribDC;
    const UINT alignment = ::GetTextAlign(dc) & (TA_LEFT | TA_CENTER | TA_RIGHT);
    if (alignment == TA_CENTER) return;
    POINT position{};
    ::GetCurrentPositionEx(dc, &position);
    ::MoveToEx(dc, alignment == TA_RIGHT ? position.x - cx : position.x + cx, position.y, nullptr);
}

// Symbol: ?DrawTextExW@CMetaFileDC@@UEAAHPEA_WHPEAUtagRECT@@IPEAUtagDRAWTEXTPARAMS@@@Z
extern "C" int MS_ABI impl__DrawTextExW_CMetaFileDC__UEAAHPEA_WHPEAUtagRECT__IPEAUtagDRAWTEXTPARAMS___Z(
    CMetaFileDC* pThis, wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat,
    DRAWTEXTPARAMS* lpDTParams) {
    return DrawFormatted(pThis, lpszString, lpRect, nFormat, [&](HDC dc, RECT* rect, UINT format) {
        return ::DrawTextExW(dc, lpszString, nCount, rect, format, lpDTParams);
    });
}

// Symbol: ?DrawTextW@CMetaFileDC@@UEAAHPEB_WHPEAUtagRECT@@I@Z
extern "C" int MS_ABI impl__DrawTextW_CMetaFileDC__UEAAHPEB_WHPEAUtagRECT__I_Z(
    CMetaFileDC* pThis, const wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat) {
    return DrawFormatted(pThis, lpszString, lpRect, nFormat, [&](HDC dc, RECT* rect, UINT format) {
        return ::DrawTextW(dc, lpszString, nCount, rect, format);
    });
}

// Symbol: ?Escape@CMetaFileDC@@UEAAHHHPEBDPEAX@Z
extern "C" int MS_ABI impl__Escape_CMetaFileDC__UEAAHHHPEBDPEAX_Z(
    CMetaFileDC* pThis, int nEscape, int nCount, const char* lpszInData, void* lpOutData) {
    const int result = ::Escape(pThis->m_hDC, nEscape, nCount, lpszInData, lpOutData);
    if (!pThis->m_hAttribDC || !ConcernsDeviceState(nEscape)) return result;
    return ::Escape(pThis->m_hAttribDC, nEscape, nCount, lpszInData, lpOutData);
}

// Symbol: ?ExtTextOutW@CMetaFileDC@@UEAAHHHIPEBUtagRECT@@PEB_WIPEAH@Z
extern "C" int MS_ABI impl__ExtTextOutW_CMetaFileDC__UEAAHHHIPEBUtagRECT__PEB_WIPEAH_Z(
    CMetaFileDC* pThis, int x, int y, unsigned int nOptions, const RECT* lpRect,
    const wchar_t* lpszString, unsigned int nCount, int* lpDxWidths) {
    if (!lpszString) AfxThrowInvalidArgException();
    if (!::ExtTextOutW(pThis->m_hDC, x, y, nOptions, lpRect, lpszString, nCount, lpDxWidths)) return FALSE;
    if (nCount && TextMovesPosition(pThis)) {
        if (!lpDxWidths) AfxThrowInvalidArgException();
        int width = 0;
        for (unsigned int i = 0; i < nCount; ++i) width += lpDxWidths[i];
        impl__AdjustCP_CMetaFileDC__IEAAXH_Z(pThis, width);
    }
    return TRUE;
}

// Symbol: ?GetClipBox@CMetaFileDC@@UEBAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__GetClipBox_CMetaFileDC__UEBAHPEAUtagRECT___Z(
    const CMetaFileDC* pThis, RECT* lpRect) {
    return ::GetClipBox(pThis->m_hAttribDC, lpRect);
}

// Symbol: ?OffsetViewportOrg@CMetaFileDC@@UEAA?AVCPoint@@HH@Z
extern "C" CPoint* MS_ABI impl__OffsetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z(
    CMetaFileDC* pThis, CPoint* pRet, int nWidth, int nHeight) {
    POINT previous{};
    ::OffsetViewportOrgEx(ViewportDC(pThis), nWidth, nHeight, &previous);
    return new (pRet) CPoint(previous);
}

// Symbol: ?PtVisible@CMetaFileDC@@UEBAHHH@Z
extern "C" int MS_ABI impl__PtVisible_CMetaFileDC__UEBAHHH_Z(const CMetaFileDC* pThis, int x, int y) {
    return ::PtVisible(pThis->m_hAttribDC, x, y);
}

// Symbol: ?RectVisible@CMetaFileDC@@UEBAHPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__RectVisible_CMetaFileDC__UEBAHPEBUtagRECT___Z(
    const CMetaFileDC* /*pThis*/, const RECT* /*lpRect*/) {
    return TRUE;        // the metafile may be played anywhere
}

// Symbol: ?ReleaseOutputDC@CMetaFileDC@@MEAAXXZ
extern "C" void MS_ABI impl__ReleaseOutputDC_CMetaFileDC__MEAAXXZ(CMetaFileDC* /*pThis*/) {
    // The metafile stays until Close.
}

// Symbol: ?ScaleViewportExt@CMetaFileDC@@UEAA?AVCSize@@HHHH@Z
extern "C" CSize* MS_ABI impl__ScaleViewportExt_CMetaFileDC__UEAA_AVCSize__HHHH_Z(
    CMetaFileDC* pThis, CSize* pRet, int xNum, int xDenom, int yNum, int yDenom) {
    SIZE previous{};
    ::ScaleViewportExtEx(ViewportDC(pThis), xNum, xDenom, yNum, yDenom, &previous);
    return new (pRet) CSize(previous);
}

// Symbol: ?SetAttribDC@CMetaFileDC@@UEAAXPEAUHDC__@@@Z
extern "C" void MS_ABI impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(CMetaFileDC* pThis, HDC hDC) {
    // Attach offers the metafile itself, which is no use.
    if (hDC != pThis->m_hDC) pThis->CDC::SetAttribDC(hDC);
}

// Symbol: ?SetOutputDC@CMetaFileDC@@MEAAXPEAUHDC__@@@Z
extern "C" void MS_ABI impl__SetOutputDC_CMetaFileDC__MEAAXPEAUHDC_____Z(CMetaFileDC* /*pThis*/, HDC /*hDC*/) {
    // The metafile stays until Close.
}

// Symbol: ?SetViewportExt@CMetaFileDC@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__SetViewportExt_CMetaFileDC__UEAA_AVCSize__HH_Z(
    CMetaFileDC* pThis, CSize* pRet, int x, int y) {
    SIZE previous{};
    ::SetViewportExtEx(ViewportDC(pThis), x, y, &previous);
    return new (pRet) CSize(previous);
}

// Symbol: ?SetViewportOrg@CMetaFileDC@@UEAA?AVCPoint@@HH@Z
extern "C" CPoint* MS_ABI impl__SetViewportOrg_CMetaFileDC__UEAA_AVCPoint__HH_Z(
    CMetaFileDC* pThis, CPoint* pRet, int x, int y) {
    POINT previous{};
    ::SetViewportOrgEx(ViewportDC(pThis), x, y, &previous);
    return new (pRet) CPoint(previous);
}

// Symbol: ?TabbedTextOutW@CMetaFileDC@@UEAA?AVCSize@@HHPEB_WHHPEAHH@Z
extern "C" CSize* MS_ABI impl__TabbedTextOutW_CMetaFileDC__UEAA_AVCSize__HHPEB_WHHPEAHH_Z(
    CMetaFileDC* pThis, CSize* pRet, int x, int y, const wchar_t* lpszString, int nCount,
    int nTabPositions, int* lpnTabStopPositions, int nTabOrigin) {
    if (!lpszString || !pThis->m_hAttribDC) AfxThrowInvalidArgException();
    if (nCount < 0) nCount = static_cast<int>(std::wcslen(lpszString));
    if (!nCount) return new (pRet) CSize(0, 0);

    const TabStops stops(pThis->m_hAttribDC, lpnTabStopPositions, nTabPositions, nTabOrigin);
    const wchar_t* const end = lpszString + nCount;
    int position = x;
    for (const wchar_t* part = lpszString; part < end; ++part) {
        const wchar_t* const start = part;
        while (part < end && *part != L'\t') ++part;
        const int length = static_cast<int>(part - start);
        ::TextOutW(pThis->m_hDC, position, y, start, length);
        position += TextWidth(pThis, start, length);
        if (part < end) position = stops.After(position);
    }
    if (TextMovesPosition(pThis)) impl__AdjustCP_CMetaFileDC__IEAAXH_Z(pThis, position - x - Overhang(pThis));
    return new (pRet) CSize(position - x, 0);
}

// Symbol: ?TextOutW@CMetaFileDC@@UEAAHHHPEB_WH@Z
extern "C" int MS_ABI impl__TextOutW_CMetaFileDC__UEAAHHHPEB_WH_Z(
    CMetaFileDC* pThis, int x, int y, const wchar_t* lpszString, int nCount) {
    if (!lpszString) AfxThrowInvalidArgException();
    if (!::TextOutW(pThis->m_hDC, x, y, lpszString, nCount)) return FALSE;
    if (TextMovesPosition(pThis))
        impl__AdjustCP_CMetaFileDC__IEAAXH_Z(pThis, TextWidth(pThis, lpszString, nCount) - Overhang(pThis));
    return TRUE;
}
