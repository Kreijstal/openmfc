// The window of a smart docking guide at a side of the frame.
#define OPENMFC_APPCORE_IMPL
#include "detail/Pane17MsgmapSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"
#include "featurepack/docking/SmartDockingLayered.h"
#include "detail/ClassTables.h"

#include <new>

extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT nClassStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon);

namespace {
using openmfc::detail::UpdateLayeredGuide;

constexpr COLORREF highlightedFrame = RGB(65, 112, 202);
constexpr COLORREF gripLines[]{RGB(198, 198, 198), RGB(206, 206, 206)};
constexpr BYTE normalOpacity = 192;
constexpr BYTE highlightedOpacity = 255;

class StandaloneGuideWnd : public CWnd {
public:
    const AFX_MSGMAP* GetMessageMap() const override {
        return &classCSmartDockingStandaloneGuideWnd_msgmap;
    }

    BOOL CreateAt(const RECT& rect, HBITMAP face, HRGN shape, CWnd* owner, BOOL defaultImage, BOOL vertical);
    BOOL Assign(HBITMAP face, BOOL redraw);
    void Highlight(BOOL highlight);
    void UpdateLayered();
    void OnPaint();
    void OnClose() {}   // The docking manager destroys the window.
    BOOL OnEraseBkgnd(CDC*) { return TRUE; }

    HBITMAP m_hbmpFace = nullptr;
    COLORREF m_clrFrame = CLR_INVALID;
    BOOL m_bIsDefaultImage = FALSE;
    BOOL m_bIsHighlighted = FALSE;
    BOOL m_bIsVert = FALSE;
};
static_assert(sizeof(StandaloneGuideWnd) == 256);

StandaloneGuideWnd& Guide(void* window) { return *static_cast<StandaloneGuideWnd*>(window); }

// The pictures of this theme are complete and have an alpha channel.
bool HasBlendedTheme() { return SdTheme() == 2; }   // AFX_SDT_VS2008

void FillArea(HDC dc, RECT area, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(dc, &area, brush);
    ::DeleteObject(brush);
}

BOOL StandaloneGuideWnd::CreateAt(const RECT& rect, HBITMAP face, HRGN shape, CWnd* owner, BOOL defaultImage, BOOL vertical) {
    m_hbmpFace = face;
    m_bIsDefaultImage = defaultImage;
    m_bIsVert = vertical;
    COLORREF background = ::GetSysColor(COLOR_BTNFACE);
    m_clrFrame = ::GetSysColor(COLOR_BTNSHADOW);
    SdGetBaseGuideColors(background, m_clrFrame);
    if (!CreateEx(0, impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(CS_OWNDC | CS_SAVEBITS, nullptr, nullptr, nullptr),
            L"", WS_POPUP, rect, owner, 0, nullptr)) return FALSE;
    ::SetWindowRgn(m_hWnd, shape, FALSE);
    return TRUE;
}

BOOL StandaloneGuideWnd::Assign(HBITMAP face, BOOL redraw) {
    if (face) m_hbmpFace = face;
    if (m_hWnd) ::InvalidateRect(m_hWnd, nullptr, redraw);
    return TRUE;
}

void StandaloneGuideWnd::Highlight(BOOL highlight) {
    m_bIsHighlighted = highlight;
    if (!m_hWnd) return;
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    UpdateLayered();
}

void StandaloneGuideWnd::UpdateLayered() {
    if (!m_hWnd || !HasBlendedTheme()) return;
    UpdateLayeredGuide(*this, m_bIsHighlighted ? highlightedOpacity : normalOpacity, [this](HDC dc, const RECT& client) {
        openmfc::detail::DrawGuideBitmap(dc, m_hbmpFace, client);
    });
}

void StandaloneGuideWnd::OnPaint() {
    CPaintDC dc(this);
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    openmfc::detail::DrawGuideBitmap(dc.m_hDC, m_hbmpFace, client);
    if (!m_bIsDefaultImage || HasBlendedTheme()) return;

    const HBRUSH frame = ::CreateSolidBrush(m_bIsHighlighted ? highlightedFrame : m_clrFrame);
    ::FrameRect(dc.m_hDC, &client, frame);
    ::DeleteObject(frame);
    // The edge of the little window in the picture.
    RECT line = client;
    ::InflateRect(&line, -1, -1);
    if (m_bIsVert) line.right = line.left + 1;
    else line.bottom = line.top + 1;
    for (COLORREF color : gripLines) {
        FillArea(dc.m_hDC, line, color);
        ::OffsetRect(&line, m_bIsVert ? 1 : 0, m_bIsVert ? 0 : 1);
    }
}
}

namespace openmfc::detail::pane17msgmap {
namespace {
using ThisClass = StandaloneGuideWnd;
const AFX_MSGMAP_ENTRY standaloneEntries[] = {
    ON_WM_PAINT()
    ON_WM_CLOSE()
    ON_WM_ERASEBKGND()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
} // namespace
const AFX_MSGMAP classCSmartDockingStandaloneGuideWnd_msgmap = {gbm_CSmartDockingStandaloneGuideWnd, standaloneEntries};
} // namespace openmfc::detail::pane17msgmap

// Symbol: ??0CSmartDockingStandaloneGuideWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuideWnd__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingStandaloneGuideWnd);
    return ::new (pThis) StandaloneGuideWnd;
}

// Symbol: ??1CSmartDockingStandaloneGuideWnd@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuideWnd__UEAA_XZ(void* pThis) {
    Guide(pThis).StandaloneGuideWnd::~StandaloneGuideWnd();
}

// Symbol: ?Assign@CSmartDockingStandaloneGuideWnd@@QEAAHPEAUHBITMAP__@@H@Z
extern "C" int MS_ABI impl__Assign_CSmartDockingStandaloneGuideWnd__QEAAHPEAUHBITMAP____H_Z(
    void* pThis, HBITMAP hbmpFace, int bRedraw) {
    return Guide(pThis).Assign(hbmpFace, bRedraw);
}

// Symbol: ?Create@CSmartDockingStandaloneGuideWnd@@QEAAHPEAUtagRECT@@PEAUHBITMAP__@@PEAUHRGN__@@PEAVCWnd@@HH@Z
extern "C" int MS_ABI impl__Create_CSmartDockingStandaloneGuideWnd__QEAAHPEAUtagRECT__PEAUHBITMAP____PEAUHRGN____PEAVCWnd__HH_Z(
    void* pThis, RECT* pWndRect, HBITMAP hbmpFace, HRGN hrgnShape, CWnd* pwndOwner,
    int bIsDefaultImage, int bIsVert) {
    return pWndRect && Guide(pThis).CreateAt(*pWndRect, hbmpFace, hrgnShape, pwndOwner, bIsDefaultImage, bIsVert);
}

// Symbol: ?Highlight@CSmartDockingStandaloneGuideWnd@@QEAAXH@Z
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuideWnd__QEAAXH_Z(void* pThis, int bSet) {
    Guide(pThis).Highlight(bSet);
}

// Symbol: ?OnClose@CSmartDockingStandaloneGuideWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CSmartDockingStandaloneGuideWnd__IEAAXXZ(void* pThis) {
    Guide(pThis).OnClose();
}

// Symbol: ?OnEraseBkgnd@CSmartDockingStandaloneGuideWnd@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CSmartDockingStandaloneGuideWnd__IEAAHPEAVCDC___Z(void* pThis, void* pDC) {
    return Guide(pThis).OnEraseBkgnd(static_cast<CDC*>(pDC));
}

// Symbol: ?OnPaint@CSmartDockingStandaloneGuideWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CSmartDockingStandaloneGuideWnd__IEAAXXZ(void* pThis) {
    Guide(pThis).OnPaint();
}

// Symbol: ?UpdateLayered@CSmartDockingStandaloneGuideWnd@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateLayered_CSmartDockingStandaloneGuideWnd__QEAAXXZ(void* pThis) {
    Guide(pThis).UpdateLayered();
}
