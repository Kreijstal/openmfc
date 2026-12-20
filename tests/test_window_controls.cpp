// Exercise SDK CWnd subclassing, DDX, gesture storage and descendant dispatch.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct Control : CWnd {
    int subclassed = 0;
    int changes = 0;
    int colors = 0;
    int scrolled = 0;
    void PreSubclassWindow() override {
        CHECK(m_hWnd && CWnd::FromHandlePermanent(m_hWnd) == this);
        ++subclassed;
        CWnd::PreSubclassWindow();
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_DEVMODECHANGE) {
            CHECK(wp == 0 && lp && wcscmp(reinterpret_cast<const wchar_t*>(lp), L"Printer") == 0);
            ++changes;
        }
        if (message == WM_SYSCOLORCHANGE) ++colors;
        return CWnd::WindowProc(message, wp, lp);
    }
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override {
        if (message == WM_HSCROLL || message == WM_VSCROLL) {
            ++scrolled;
            return TRUE;
        }
        return CWnd::OnChildNotify(message, wp, lp, result);
    }
};

struct Exchange : CWnd {
    Control child;
    void DoDataExchange(CDataExchange* data) override {
        DDX_Control(data, 532, child);
    }
};

void gestures(CWnd& window) {
    CGestureConfig config;
    CHECK(config.IsZoomEnabled() && !config.IsRotateEnabled());
    CHECK(config.IsPanVerticalEnabled() && !config.IsPanHorizontalEnabled());
    CHECK(config.IsPressAndTapEnabled() && config.IsTwoFingerTapEnabled());
    config.EnablePan(TRUE, GC_PAN_WITH_SINGLE_FINGER_HORIZONTALLY);
    CHECK(!config.IsPanVerticalEnabled() && config.IsPanHorizontalEnabled());
    config.EnableZoom(FALSE);
    CHECK(!config.IsZoomEnabled());
    // Gesture registration is optional on older systems and Wine.
    if (window.GetGestureConfig(&config)) {
        config.EnableRotate(TRUE);
        CHECK(window.SetGestureConfig(&config));
        CGestureConfig saved;
        CHECK(window.GetGestureConfig(&saved));
        CHECK(saved.IsRotateEnabled());
    }
}

void noSite(CWnd& wnd) {
    long value = 0x112233;
    wnd.GetProperty(7, VT_I4, &value);
    CHECK(value == 0x112233);
    wnd.SetProperty(7, VT_I4, 33L);
    wnd.InvokeHelper(7, DISPATCH_METHOD, VT_I4, &value, nullptr);
    CHECK(value == 0x112233);
}
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    Exchange frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP, CRect(0, 0, 320, 140), nullptr, 0));
    HWND child = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 100, 40,
                                 frame.m_hWnd, reinterpret_cast<HMENU>(532), nullptr, nullptr);
    CHECK(child && frame.UpdateData(FALSE));
    CHECK(frame.child.m_hWnd == child && frame.child.subclassed == 1);
    CHECK(frame.UpdateData(TRUE) && frame.UpdateData(FALSE) && frame.child.subclassed == 1);
    HWND nested = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 10, 10,
                                  child, nullptr, nullptr, nullptr);
    Control zero;
    CHECK(nested && zero.SubclassDlgItem(0, &frame.child));
    CHECK(zero.m_hWnd == nested && zero.subclassed == 1);
    frame.SendMessage(WM_DEVMODECHANGE, 0, reinterpret_cast<LPARAM>(L"Printer"));
    CHECK(frame.child.changes == 1 && zero.changes == 1);
    frame.SendMessage(WM_SYSCOLORCHANGE);
    CHECK(frame.child.colors == 1 && zero.colors == 1);
    frame.SendMessage(WM_HSCROLL, 0, reinterpret_cast<LPARAM>(child));
    frame.SendMessage(WM_VSCROLL, 0, reinterpret_cast<LPARAM>(child));
    CHECK(frame.child.scrolled == 2);
    gestures(frame);
    noSite(frame);
    CHECK(zero.UnsubclassWindow() == nested && !zero.GetSafeHwnd());
    CHECK(!CWnd::FromHandlePermanent(nested));
    CHECK(frame.DestroyWindow());
    std::puts("Window control tests passed");
}
