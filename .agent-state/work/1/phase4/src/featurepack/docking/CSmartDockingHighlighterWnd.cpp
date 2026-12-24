// The shade over the place where a pane is going to be docked.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"
#include "detail/ClassTables.h"

#include <algorithm>
#include <new>

extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT nClassStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon);
extern "C" int impl__m_bTabsAlwaysTop_CTabbedPane__2HA;

namespace {
constexpr BYTE shadeOpacity = 100;
constexpr COLORREF defaultShade = RGB(47, 103, 190);

template<class Value>
Value GlobalValue(size_t offset) {
    SdEnsureGlobalData();
    return *reinterpret_cast<const Value*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + offset);
}
COLORREF ActiveCaptionColor() { return GlobalValue<COLORREF>(136); }   // AFX_GLOBAL_DATA::clrActiveCaption
bool CanBlend() { return GlobalValue<int>(648) > 8; }                  // AFX_GLOBAL_DATA::m_nBitsPerPixel

template<class Change>
COLORREF ForEachChannel(COLORREF color, Change change) {
    return RGB(change(GetRValue(color)), change(GetGValue(color)), change(GetBValue(color)));
}

class HighlighterWnd : public CWnd {
public:
    void CreateFor(CWnd* owner);
    void ShowAt(const CRect& rect);
    void ShowTabbedAt(const CRect& rect, const CRect& tab);
    void Hide();
    void Paint();

private:
    void ShowWindowAt(const CRect& window);

public:
    CWnd* m_pWndOwner = nullptr;
    CWnd* m_pDockingWnd = nullptr;
    CRect m_rectLast{0, 0, 0, 0};
    CRect m_rectTab{0, 0, 0, 0};       // in the window, as the caller gives it
    BOOL m_bTabbed = FALSE;
    BOOL m_bShown = FALSE;
    BOOL m_bUseThemeColorInShading = FALSE;
};
static_assert(sizeof(HighlighterWnd) == 296);

HighlighterWnd& Highlighter(void* window) { return *static_cast<HighlighterWnd*>(window); }

void HighlighterWnd::CreateFor(CWnd* owner) {
    m_pWndOwner = owner;
    m_bUseThemeColorInShading = SdParams().m_bUseThemeColorInShading;
    const bool blend = CanBlend();
    const RECT nowhere{};
    const wchar_t* type = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(0, nullptr, nullptr, nullptr);
    if (CreateEx(blend ? WS_EX_LAYERED : 0, type, L"", WS_POPUP, nowhere, owner, 0, nullptr) && blend)
        ::SetLayeredWindowAttributes(m_hWnd, 0, shadeOpacity, LWA_ALPHA);
}

void HighlighterWnd::Hide() {
    if (!m_bShown) return;
    if (m_hWnd) ::ShowWindow(m_hWnd, SW_HIDE);
    m_bShown = FALSE;
    m_rectLast.SetRectEmpty();
    m_rectTab.SetRectEmpty();
}

void HighlighterWnd::ShowWindowAt(const CRect& window) {
    m_bShown = TRUE;
    if (!m_hWnd) return;
    ::SetWindowPos(m_hWnd, HWND_TOP, window.left, window.top, window.Width(), window.Height(),
        SWP_NOREDRAW | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

void HighlighterWnd::ShowAt(const CRect& rect) {
    if (m_bShown && !m_bTabbed && ::EqualRect(m_rectLast, rect)) return;
    Hide();
    if (m_bTabbed && m_hWnd) ::SetWindowRgn(m_hWnd, nullptr, FALSE);
    m_bTabbed = FALSE;
    m_rectLast = rect;
    ShowWindowAt(rect);
}

void HighlighterWnd::ShowTabbedAt(const CRect& rect, const CRect& tab) {
    if (m_bShown && m_bTabbed && ::EqualRect(m_rectLast, rect) && ::EqualRect(m_rectTab, tab)) return;
    Hide();
    m_rectLast = rect;
    m_rectTab = tab;
    m_bTabbed = TRUE;

    // The window has the place of the pane and a strip for the tab. The region
    // leaves of the strip only the tab.
    const bool above = impl__m_bTabsAlwaysTop_CTabbedPane__2HA != FALSE;
    const int strip = tab.Height();
    const int top = above ? strip : 0;
    // With tabs at the top the size of the tab stands for its far corner, as in
    // Microsoft's library.
    const HRGN tabArea = above ? ::CreateRectRgn(tab.left, 0, tab.Width(), strip) : ::CreateRectRgnIndirect(tab);
    const HRGN shape = ::CreateRectRgn(0, top, rect.Width(), top + rect.Height());
    ::CombineRgn(shape, shape, tabArea, RGN_OR);
    ::DeleteObject(tabArea);
    if (!m_hWnd || !::SetWindowRgn(m_hWnd, shape, FALSE)) ::DeleteObject(shape);

    ShowWindowAt(CRect(CPoint(rect.left, above ? tab.top : rect.top), CSize(rect.Width(), rect.Height() + strip)));
}

void HighlighterWnd::Paint() {
    CPaintDC dc(this);
    COLORREF shade = m_bUseThemeColorInShading ? ActiveCaptionColor() : defaultShade;
    if (CanBlend()) shade = ForEachChannel(shade, [](int value) { return (std::min)(255, value * 105 / 100); });
    else shade = ForEachChannel(shade, [](int value) { return (255 - value) / 2; });
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    const HBRUSH brush = ::CreateSolidBrush(shade);
    ::FillRect(dc.m_hDC, &client, brush);
    ::DeleteObject(brush);
}
}

// Symbol: ??0CSmartDockingHighlighterWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingHighlighterWnd__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingHighlighterWnd);
    return ::new (pThis) HighlighterWnd;
}
// Symbol: ??1CSmartDockingHighlighterWnd@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingHighlighterWnd__UEAA_XZ(void* pThis) {
    Highlighter(pThis).HighlighterWnd::~HighlighterWnd();
}

// Symbol: ?Create@CSmartDockingHighlighterWnd@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__Create_CSmartDockingHighlighterWnd__QEAAXPEAVCWnd___Z(
    void* pThis, CWnd* pwndOwner) {
    Highlighter(pThis).CreateFor(pwndOwner);
}

// Symbol: ?Hide@CSmartDockingHighlighterWnd@@QEAAXXZ
extern "C" void MS_ABI impl__Hide_CSmartDockingHighlighterWnd__QEAAXXZ(void* pThis) {
    Highlighter(pThis).Hide();
}

// Symbol: ?OnClose@CSmartDockingHighlighterWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CSmartDockingHighlighterWnd__IEAAXXZ(void*) {
    // The docking manager destroys the window.
}

// Symbol: ?OnEraseBkgnd@CSmartDockingHighlighterWnd@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CSmartDockingHighlighterWnd__IEAAHPEAVCDC___Z(
    void*, CDC*) {
    return TRUE;
}

// Symbol: ?OnPaint@CSmartDockingHighlighterWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CSmartDockingHighlighterWnd__IEAAXXZ(void* pThis) {
    Highlighter(pThis).Paint();
}

// Symbol: ?ShowAt@CSmartDockingHighlighterWnd@@QEAAXVCRect@@@Z
extern "C" void MS_ABI impl__ShowAt_CSmartDockingHighlighterWnd__QEAAXVCRect___Z(
    void* pThis, const RECT* pRect) {
    Highlighter(pThis).ShowAt(CRect(*pRect));
}

// Symbol: ?ShowTabbedAt@CSmartDockingHighlighterWnd@@QEAAXVCRect@@0@Z
extern "C" void MS_ABI impl__ShowTabbedAt_CSmartDockingHighlighterWnd__QEAAXVCRect__0_Z(
    void* pThis, const RECT* pRect, const RECT* pRectTab) {
    Highlighter(pThis).ShowTabbedAt(CRect(*pRect), CRect(*pRectTab));
}
