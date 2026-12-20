// Split buttons, menu routing and feature pack toolbars.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxmenubutton.h>
#include <afxdropdowntoolbar.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct Frame : CWnd {
    int clicks = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_COMMAND && LOWORD(wp) == 312 && HIWORD(wp) == BN_CLICKED)
            ++clicks;
        return CWnd::WindowProc(message, wp, lp);
    }
};
struct Menu : CMFCMenuButton {
    int opens = 0;
    void OnShowMenu() override {
        CHECK(m_bClickOnMenu);
        ++opens;
    }
    void check(Frame& frame) {
        CHECK(!m_bRightArrow && m_bOSMenu && !m_bDefaultClick && !m_hMenu && !m_nMenuResult);
        CHECK(!m_bMenuIsActive && !m_bClickOnMenu && !m_bStayPressed);
        CHECK(Create(L"Menu", WS_VISIBLE | WS_CHILD, CRect(0, 0, 120, 26), &frame, 312));
        CHECK(SendMessage(WM_GETDLGCODE) == DLGC_WANTARROWS);
        SendMessage(WM_KEYDOWN, VK_SPACE);
        SendMessage(WM_KEYDOWN, VK_DOWN);
        MSG msg{m_hWnd, WM_KEYDOWN, VK_RETURN};
        CHECK(PreTranslateMessage(&msg));
        CHECK(opens == 3);
        m_bDefaultClick = TRUE;
        m_nMenuResult = 100;
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(4, 10));
        CHECK(!m_bClickOnMenu && m_nMenuResult == 0);
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(4, 10));
        CHECK(opens == 3 && frame.clicks == 1);
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(117, 10));
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(117, 10));
        CHECK(opens == 4 && frame.clicks == 1);
        CSize size = SizeToContent(FALSE);
        CRect bounds;
        GetWindowRect(&bounds);
        CHECK(bounds.Size() == size && size.cx > 10 && size.cy > 10);
        DestroyWindow();
    }
};

void CheckMenuButton(Frame& frame) {
    Menu probe;
    probe.check(frame);
    CMFCMenuButton button;
    CHECK(button.IsKindOf(RUNTIME_CLASS(CMFCMenuButton)));
    CHECK(button.Create(L"Direct", WS_VISIBLE | WS_CHILD, CRect(0, 0, 120, 26), &frame, 312));
    CHECK(button.SendMessage(WM_GETDLGCODE) == DLGC_WANTARROWS);
    button.m_hMenu = ::CreatePopupMenu();
    CHECK(button.m_hMenu && ::AppendMenuW(button.m_hMenu, MF_STRING, 101, L"&First"));
    button.m_bStayPressed = TRUE;
    CHECK(button.PostMessage(WM_CHAR, 'f'));
    UINT_PTR timer = ::SetTimer(nullptr, 0, 1000, [](HWND, UINT, UINT_PTR, DWORD) { ::EndMenu(); });
    button.SendMessage(WM_KEYDOWN, VK_DOWN);
    ::KillTimer(nullptr, timer);
    CHECK(button.m_nMenuResult == 101 && frame.clicks == 2);
    ::DestroyMenu(button.m_hMenu);
    button.m_hMenu = nullptr;
    button.DestroyWindow();
}
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&init));
    Frame frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
                         CRect(0, 0, 320, 200), nullptr, 0));
    CheckMenuButton(frame);
    std::puts("Feature pack menu tests passed");
}
