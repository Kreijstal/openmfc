#include "fx.h"
#include <dwmapi.h>
#include <vector>
#include "hook.h"
void ShowBitmap(const char* n, HBITMAP b);
int depth = 0;
#define L(...) do { P("%*s", depth * 2, ""); P(__VA_ARGS__); } while (0)
HWND proxyWnd; HRESULT answer = S_OK;
HRESULT WINAPI SetThumb(HWND h, HBITMAP b, DWORD f) { L("DWM thumb wnd %d flags %x ", h == proxyWnd, f); ShowBitmap("", (HBITMAP)::CopyImage(b, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION)); return answer; }
HRESULT WINAPI SetLive(HWND h, HBITMAP b, POINT* p, DWORD f) { L("DWM live wnd %d flags %x pt %d,%d ", h == proxyWnd, f, p ? p->x : -999, p ? p->y : -999); ShowBitmap("", (HBITMAP)::CopyImage(b, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION)); return answer; }
HRESULT WINAPI Inval(HWND h) { L("DWM invalidate %d\n", h == proxyWnd); return answer; }
HRESULT WINAPI Attr(HWND h, DWORD a, const void* v, DWORD c) { L("DWM attr %d %u %u=%d\n", h == proxyWnd, a, c, *(int*)v); return answer; }
struct View : CWnd {
    COLORREF color = RGB(200, 100, 50); bool hscroll = false;
    void PostNcDestroy() override {}
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (m == WM_ERASEBKGND) return 1;
        if (m == WM_PRINT || m == WM_PRINTCLIENT) { L("view %s flags %x\n", m == WM_PRINT ? "print" : "printclient", (int)l); }
        if (m == WM_PAINT || m == WM_PRINTCLIENT) {
            PAINTSTRUCT ps; HDC dc = m == WM_PAINT ? ::BeginPaint(m_hWnd, &ps) : (HDC)w; if (m == WM_PAINT) L("view paint\n");
            CRect r; GetClientRect(r); CBrush b(color); ::FillRect(dc, r, b); r.DeflateRect(10, 10); CBrush g(RGB(0, 0, 255)); ::FillRect(dc, r, g);
            if (m == WM_PAINT) ::EndPaint(m_hWnd, &ps); return 0;
        }
        return CWnd::WindowProc(m, w, l);
    }
    void OnDrawIconicThumbnailOrLivePreview(CDC& dc, CRect r, CSize s, BOOL t, BOOL& a) override { L("view draw %d,%d %dx%d size %d,%d thumb %d alpha %d\n", r.left, r.top, r.Width(), r.Height(), s.cx, s.cy, t, a); ++depth; CWnd::OnDrawIconicThumbnailOrLivePreview(dc, r, s, t, a); --depth; L("alpha %d\n", a); }
};
struct Child : CMDIChildWndEx {
    int mode = 0;
    void PostNcDestroy() override {}
    HBITMAP OnGetIconicThumbnail(int w, int h) override { L("getthumb %d %d\n", w, h); if (mode == 1) return ::CreateBitmap(w, h, 1, 32, nullptr); return CMDIChildWndEx::OnGetIconicThumbnail(w, h); }
    HBITMAP OnGetIconicLivePreviewBitmap(BOOL a, CPoint& p) override { L("getlive %d %d,%d\n", a, p.x, p.y); if (mode == 1) { p = CPoint(3, 4); return ::CreateBitmap(50, 40, 1, 32, nullptr); } return CMDIChildWndEx::OnGetIconicLivePreviewBitmap(a, p); }
    BOOL OnTaskbarTabThumbnailStretch(HBITMAP d, const CRect& rd, HBITMAP s, const CRect& rs) override { BITMAP a{}, b{}; ::GetObject(d, sizeof a, &a); ::GetObject(s, sizeof b, &b); L("stretch dst %d,%d %dx%d (%dx%dx%d) src %d,%d %dx%d (%dx%dx%d)\n", rd.left, rd.top, rd.Width(), rd.Height(), a.bmWidth, a.bmHeight, a.bmBitsPixel, rs.left, rs.top, rs.Width(), rs.Height(), b.bmWidth, b.bmHeight, b.bmBitsPixel); BOOL r = mode == 2 ? FALSE : CMDIChildWndEx::OnTaskbarTabThumbnailStretch(d, rd, s, rs); L("= %d\n", r); return r; }
    CWnd* GetTaskbarPreviewWnd() override { CWnd* w = CMDIChildWndEx::GetTaskbarPreviewWnd(); L("previewwnd %d\n", w ? ::GetDlgCtrlID(*w) : 0); if (mode == 3) return nullptr; return w; }
    void OnPressTaskbarThmbnailCloseButton() override { L("closebutton\n"); if (mode != 9) CMDIChildWndEx::OnPressTaskbarThmbnailCloseButton(); }
    void OnTaskbarTabThumbnailActivate(UINT s, CWnd* o, BOOL m) override { L("activate %u %d %d\n", s, o != 0, m); CMDIChildWndEx::OnTaskbarTabThumbnailActivate(s, o, m); }
    int OnTaskbarTabThumbnailMouseActivate(CWnd* d, UINT h, UINT m) override { int r = CMDIChildWndEx::OnTaskbarTabThumbnailMouseActivate(d, h, m); L("mouseactivate %d %u %x = %d\n", d != 0, h, m, r); return r; }
    void ActivateTopLevelFrame() override { L("activatetop\n"); ++depth; CMDIChildWndEx::ActivateTopLevelFrame(); --depth; }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_CLOSE || m == WM_SYSCOMMAND || m == WM_PRINT || m == WM_MDIACTIVATE) { L("child %x %x\n", m, (int)w); if (m == WM_CLOSE || (m == WM_SYSCOMMAND && w == SC_CLOSE)) return 0; } return CMDIChildWndEx::WindowProc(m, w, l); }
};
struct Frame : CMDIFrameWndEx {
    void PostNcDestroy() override {}
    BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_PRINT || m == WM_PRINTCLIENT) L("frame print %x %x\n", m, (int)l); if (m == WM_SYSCOMMAND || m == AFX_WM_AFTER_TASKBAR_ACTIVATE) L("frame %s %x %d\n", m == WM_SYSCOMMAND ? "syscommand" : "after", (int)w, l != 0); return CMDIFrameWndEx::WindowProc(m, w, l); }
};
struct Proxy : CMDITabProxyWnd {
    void PostNcDestroy() override {}
    using CMDITabProxyWnd::OnSendIconicThumbnail; using CMDITabProxyWnd::OnSendIconicLivePreviewBitmap; using CMDITabProxyWnd::IsMDIChildActive;
};
void ShowBitmap(const char* n, HBITMAP b) {
    BITMAP m{}; if (!b) { L("%s null\n", n); return; }
    DIBSECTION ds{}; int k = ::GetObject(b, sizeof ds, &ds); m = ds.dsBm; L("%s %dx%dx%d dib %d h %d pixels", n, m.bmWidth, m.bmHeight, m.bmBitsPixel, k == sizeof ds, k == sizeof ds ? ds.dsBmih.biHeight : 0);
    BITMAPINFO bi{}; bi.bmiHeader = {40, m.bmWidth, -m.bmHeight, 1, 32, BI_RGB}; std::vector<DWORD> v(m.bmWidth * m.bmHeight); CClientDC dc(nullptr); ::GetDIBits(dc, b, 0, m.bmHeight, v.data(), &bi, 0);
    for (int y : {0, 5, (int)m.bmHeight / 2, (int)m.bmHeight - 5, (int)m.bmHeight - 1}) { P(" |"); for (int x : {0, 5, (int)m.bmWidth / 2, (int)m.bmWidth - 5, (int)m.bmWidth - 1}) P(" %08x", v[y * m.bmWidth + x]); }
    P("\n"); ::DeleteObject(b);
}
#include <vector>
int main() {
    Start(L"T1Test");
    Hook(L"dwmapi.dll", "DwmSetIconicThumbnail", SetThumb); Hook(L"dwmapi.dll", "DwmSetIconicLivePreviewBitmap", SetLive); Hook(L"dwmapi.dll", "DwmInvalidateIconicBitmaps", Inval); Hook(L"dwmapi.dll", "DwmSetWindowAttribute", Attr);
    Frame f; theApp.m_pMainWnd = &f;
    CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.GetSafeHmenu(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"F", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.GetSafeHmenu()); f.ShowWindow(SW_SHOW);
    Child c, c2; View v, v2; 
    c.Create(nullptr, L"Doc", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 310, 250), &f);
    v.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, 0, 0, 200, 150, c, (HMENU)AFX_IDW_PANE_FIRST);
    c2.Create(nullptr, L"Doc2", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(50, 50, 350, 290), &f);
    v2.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, 0, 0, 200, 150, c2, (HMENU)AFX_IDW_PANE_FIRST); v2.color = RGB(0, 255, 0);
    c.RecalcLayout(); c2.RecalcLayout(); PumpAll();
    P("== inactive\n");
    Proxy p; p.SetRelatedMDIChildFrame(&c); P("active %d\n", p.IsMDIChildActive());
    for (int mode : {0, 1, 2}) { answer = mode == 2 ? E_FAIL : S_OK; P("mode %d\n", mode); c.mode = mode; ShowBitmap("thumb", p.GetClientBitmap(100, 80, TRUE)); ShowBitmap("wide", p.GetClientBitmap(120, 20, TRUE)); ShowBitmap("live", p.GetClientBitmap(0, 0, FALSE)); ShowBitmap("live2", p.GetClientBitmap(100, 100, FALSE)); P("send thumb %d\n", p.OnSendIconicThumbnail(100, 80)); P("send live %d\n", p.OnSendIconicLivePreviewBitmap()); }
    answer = S_OK; c.mode = 0; P("== active\n"); f.MDIActivate(&c); PumpAll(); P("active %d\n", p.IsMDIChildActive());
    ShowBitmap("thumb", p.GetClientBitmap(100, 80, TRUE)); ShowBitmap("live", p.GetClientBitmap(0, 0, FALSE)); P("send thumb %d\n", p.OnSendIconicThumbnail(100, 80)); P("send live %d\n", p.OnSendIconicLivePreviewBitmap());
    P("== window\n"); f.MDIActivate(&c2); PumpAll();
    p.CreateEx(0, AfxRegisterWndClass(0), L"proxy", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr); proxyWnd = p;
    struct { UINT m; WPARAM w; LPARAM l; } msgs[] = {{WM_CLOSE, 0, 0}, {WM_SYSCOMMAND, SC_CLOSE, 0}, {WM_SYSCOMMAND, SC_MINIMIZE, 0}, {WM_SYSCOMMAND, SC_MAXIMIZE, 5}, {WM_SYSCOMMAND, SC_RESTORE, 0}, {WM_ACTIVATE, WA_ACTIVE, 0}, {WM_ACTIVATE, WA_CLICKACTIVE, (LPARAM)f.m_hWnd}, {WM_ACTIVATE, 0, 0}, {WM_MOUSEACTIVATE, (WPARAM)f.m_hWnd, MAKELPARAM(HTCLIENT, WM_LBUTTONDOWN)}, {WM_MOUSEACTIVATE, (WPARAM)f.m_hWnd, MAKELPARAM(HTCAPTION, WM_LBUTTONUP)}, {WM_DWMSENDICONICTHUMBNAIL, 0, MAKELPARAM(60, 90)}, {WM_DWMSENDICONICLIVEPREVIEWBITMAP, 0, 0}};
    for (auto& m : msgs) { P("[vis %d %d]", ::IsWindowVisible(p), ::GetActiveWindow() == p.m_hWnd); P("msg %x %x\n", m.m, m.m == WM_MOUSEACTIVATE ? 0 : (int)m.w); depth = 1; LRESULT r = p.SendMessage(m.m, m.w, m.l); PumpAll(); depth = 0; P(" [vis %d fg %d act %d enabled %d]", ::IsWindowVisible(p), ::GetForegroundWindow() == p.m_hWnd, ::GetActiveWindow() == p.m_hWnd, ::IsWindowEnabled(p)); P(" = %d active c %d iconic %d zoomed %d\n", (int)r, f.MDIGetActive() == &c, f.IsIconic(), f.IsZoomed()); if (f.IsIconic()) f.ShowWindow(SW_RESTORE); }
    f.ShowWindow(SW_MINIMIZE); P("min: active %d\n", p.IsMDIChildActive()); depth = 1; p.SendMessage(WM_ACTIVATE, WA_ACTIVE, 0); PumpAll(); depth = 0; P("iconic %d\n", f.IsIconic());
    p.DestroyWindow(); f.DestroyWindow();
    End();
}
