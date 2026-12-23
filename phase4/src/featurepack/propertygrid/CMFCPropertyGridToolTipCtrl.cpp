// CMFCPropertyGridToolTipCtrl — OpenMFC implementation.
// The window that shows the whole text over a cell of the grid.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "CMFCPropertyGridMembers.h"

#include <cstring>
#include <cwchar>
#include <new>

using namespace openmfc::detail::propertygrid;

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CWnd__UEAA_XZ(void* pThis);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    unsigned int nClassStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);
extern "C" void* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(void* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void* pThis, void* pDC);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(
    void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int nAngle);

// The registered name of the window class.
extern "C" CString impl__m_strClassName_CMFCPropertyGridToolTipCtrl__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;

namespace {
constexpr int DefaultTextMargin = 10;
constexpr UINT DefaultToolTip = 1;      // AFX_TOOLTIP_TYPE_DEFAULT

ToolTipMembers& Members(void* object) { return *static_cast<ToolTipMembers*>(object); }
CWnd* Window(void* object) { return static_cast<CWnd*>(object); }

HFONT TextFont(const ToolTipMembers& me) {
    return me.m_hFont ? me.m_hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}

bool HasLines(const CString& text) { return std::wcschr(text.GetString(), L'\n') != nullptr; }

UINT TextFormat(const CString& text) {
    return DT_NOPREFIX | (HasLines(text) ? DT_LEFT : DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
} // namespace

// Symbol: ??0CMFCPropertyGridToolTipCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCPropertyGridToolTipCtrl__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CMFCPropertyGridToolTipCtrl);
    impl___0CWnd__QEAA_XZ(pThis);
    auto& me = Members(pThis);
    new (&me.m_strText) CString;
    new (&me.m_rectLast) CRect(0, 0, 0, 0);
    me.m_nTextMargin = DefaultTextMargin;
    me.m_hFont = nullptr;
    me.m_pWndParent = nullptr;
    return pThis;
}

// Symbol: ??1CMFCPropertyGridToolTipCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(void* pThis) {
    Members(pThis).m_strText.~CString();
    impl___1CWnd__UEAA_XZ(pThis);
}

// Symbol: ?Create@CMFCPropertyGridToolTipCtrl@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__Create_CMFCPropertyGridToolTipCtrl__UEAAHPEAVCWnd___Z(void* pThis, CWnd* pWndParent) {
    auto& me = Members(pThis);
    auto& name = impl__m_strClassName_CMFCPropertyGridToolTipCtrl__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
    if (name.IsEmpty())
        name = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            CS_SAVEBITS, ::LoadCursorW(nullptr, IDC_ARROW), ::GetSysColorBrush(COLOR_BTNFACE), nullptr);
    me.m_pWndParent = pWndParent;
    return Window(pThis)->CreateEx(0, name, L"", WS_POPUP, 0, 0, 0, 0,
                                   pWndParent ? pWndParent->m_hWnd : nullptr, nullptr);
}

// Symbol: ?Hide@CMFCPropertyGridToolTipCtrl@@QEAAXXZ
extern "C" void MS_ABI impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(void* pThis) {
    const HWND window = Window(pThis)->m_hWnd;
    if (window && ::IsWindowVisible(window)) ::ShowWindow(window, SW_HIDE);
}

// Symbol: ?Deactivate@CMFCPropertyGridToolTipCtrl@@QEAAXXZ
extern "C" void MS_ABI impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(void* pThis) {
    Members(pThis).m_strText.Empty();
    Members(pThis).m_rectLast.SetRectEmpty();
    impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(pThis);
}

// Symbol: ?Track@CMFCPropertyGridToolTipCtrl@@QEAAXVCRect@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__Track_CMFCPropertyGridToolTipCtrl__QEAAXVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, RECT* pRect, const CString* pStrText) {
    auto& me = Members(pThis);
    const HWND window = Window(pThis)->m_hWnd;
    if (!window) return;
    const CRect rect(*pRect);
    if (::EqualRect(rect, me.m_rectLast) && *pStrText == me.m_strText) return;
    me.m_rectLast = rect;
    me.m_strText = *pStrText;

    // The window begins at the cell and is as wide as the text. It is higher for more than one line.
    CRect text(0, 0, 0, 0);
    const HDC dc = ::GetDC(window);
    const HGDIOBJ oldFont = ::SelectObject(dc, TextFont(me));
    const bool lines = HasLines(me.m_strText);
    ::DrawTextW(dc, me.m_strText, -1, text, DT_NOPREFIX | DT_CALCRECT | (lines ? 0 : DT_SINGLELINE));
    ::SelectObject(dc, oldFont);
    ::ReleaseDC(window, dc);
    const int width = text.Width() + 2 * me.m_nTextMargin;
    const int height = lines ? text.Height() + 2 * me.m_nTextMargin : rect.Height();
    int x = rect.left;
    MONITORINFO monitor{sizeof(monitor)};
    POINT corner{rect.left, rect.top};
    if (::GetMonitorInfoW(::MonitorFromPoint(corner, MONITOR_DEFAULTTONEAREST), &monitor) &&
        x + width > monitor.rcWork.right) x = monitor.rcWork.right - width;
    ::SetWindowPos(window, nullptr, x, rect.top, width, height, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    ::ShowWindow(window, SW_SHOWNOACTIVATE);
    ::InvalidateRect(window, nullptr, TRUE);
    ::UpdateWindow(window);
}

// Symbol: ?PreTranslateMessage@CMFCPropertyGridToolTipCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPropertyGridToolTipCtrl__UEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    CWnd* parent = Members(pThis).m_pWndParent;
    const HWND window = Window(pThis)->m_hWnd;
    if (pMsg->message < WM_MOUSEFIRST || pMsg->message > WM_MOUSELAST || !parent || !parent->m_hWnd)
        return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(Window(pThis), pMsg);
    // The mouse belongs to the cell below.
    POINT point{static_cast<short>(LOWORD(pMsg->lParam)), static_cast<short>(HIWORD(pMsg->lParam))};
    ::MapWindowPoints(window, parent->m_hWnd, &point, 1);
    if (pMsg->message != WM_MOUSEMOVE) impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(pThis);
    ::SendMessageW(parent->m_hWnd, pMsg->message, pMsg->wParam, MAKELPARAM(point.x, point.y));
    return TRUE;
}

// Symbol: ?OnEraseBkgnd@CMFCPropertyGridToolTipCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCPropertyGridToolTipCtrl__IEAAHPEAVCDC___Z(void*, CDC*) {
    return TRUE;
}

// Symbol: ?OnPaint@CMFCPropertyGridToolTipCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCPropertyGridToolTipCtrl__IEAAXXZ(void* pThis) {
    auto& me = Members(pThis);
    alignas(16) unsigned char storage[sizeof(CPaintDC)];
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(storage, Window(pThis));
    CDC* target = reinterpret_cast<CDC*>(storage);
    const HDC dc = target->GetSafeHdc();
    CRect client;
    ::GetClientRect(Window(pThis)->m_hWnd, client);

    CMFCToolTipInfo look;
    CMFCVisualManager::GetInstance()->GetToolTipInfo(look, DefaultToolTip);
    if (look.m_clrFill == CLR_INVALID) {
        ::FillRect(dc, client, ::GetSysColorBrush(COLOR_INFOBK));
    } else if (look.m_clrFillGradient == CLR_INVALID) {
        const HBRUSH brush = ::CreateSolidBrush(look.m_clrFill);
        ::FillRect(dc, client, brush);
        ::DeleteObject(brush);
    } else {
        alignas(16) unsigned char manager[64];
        impl___0CDrawingManager__QEAA_AEAVCDC___Z(manager, target);
        CRect area = client;
        impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(manager, &area, look.m_clrFillGradient, look.m_clrFill,
                                                                look.m_nGradientAngle == -1 ? 90 : look.m_nGradientAngle);
        impl___1CDrawingManager__UEAA_XZ(manager);
    }
    const COLORREF text = look.m_clrText == CLR_INVALID ? ::GetSysColor(COLOR_INFOTEXT) : look.m_clrText;
    const COLORREF border = look.m_clrBorder == CLR_INVALID ? ::GetSysColor(COLOR_INFOTEXT) : look.m_clrBorder;
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(target, client, border, border);

    const HGDIOBJ oldFont = ::SelectObject(dc, TextFont(me));
    ::SetBkMode(dc, TRANSPARENT);
    const COLORREF oldText = ::SetTextColor(dc, text);
    if (HasLines(me.m_strText)) client.DeflateRect(me.m_nTextMargin, me.m_nTextMargin);
    ::DrawTextW(dc, me.m_strText, -1, client, TextFormat(me.m_strText));
    ::SetTextColor(dc, oldText);
    ::SelectObject(dc, oldFont);
    impl___1CPaintDC__UEAA_XZ(storage);
}

// Symbol: ?OnSetFont@CMFCPropertyGridToolTipCtrl@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCPropertyGridToolTipCtrl__IEAAXPEAVCFont__H_Z(void* pThis, CFont* pFont, int bRedraw) {
    Members(pThis).m_hFont = pFont ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    const HWND window = Window(pThis)->m_hWnd;
    if (bRedraw && window) {
        ::InvalidateRect(window, nullptr, TRUE);
        ::UpdateWindow(window);
    }
}

// Symbol: ?m_strClassName@CMFCPropertyGridToolTipCtrl@@1V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@A
extern "C" CString impl__m_strClassName_CMFCPropertyGridToolTipCtrl__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A{};
