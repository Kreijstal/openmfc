#include "ctl.h"
#include "ctlimpl.h"
static USHORT repl = 0; static void Keys(DISPID id, DISPPARAMS* p) { if (id == DISPID_KEYDOWN || id == DISPID_KEYUP || id == DISPID_KEYPRESS) *p->rgvarg[p->cArgs - 1].piVal = repl; }
static EvSink ev;
struct Few : Ctl { DECLARE_EVENT_MAP() friend struct T; };
BEGIN_EVENT_MAP(Few, COleControl) EVENT_STOCK_CLICK() END_EVENT_MAP()
struct FewUp : Ctl { DECLARE_EVENT_MAP() friend struct T; };
BEGIN_EVENT_MAP(FewUp, COleControl) EVENT_STOCK_MOUSEMOVE() EVENT_STOCK_KEYDOWN() END_EVENT_MAP()
static Ctl* MkC(Ctl* c, HWND host, Site* s, int mode) { DWORD ck; if (s) c->m_xOleObject.SetClientSite(s); CComPtr<IConnectionPoint> p; CComQIPtr<IConnectionPointContainer> q(c->GetInterface(&IID_IUnknown)); q->FindConnectionPoint(EVID, &p); p->Advise(&ev, &ck); RECT r{20, 30, 120, 130}; if (mode) c->m_xOleObject.DoVerb(mode == 1 ? OLEIVERB_INPLACEACTIVATE : OLEIVERB_UIACTIVATE, nullptr, s, 0, host, &r); return c; }
void T::Run() {
    HWND host = Host(); 
    for (int v = 0; v < 6; ++v) { static const char* nm[] = {"windowed ui", "windowed ip", "windowless ui", "windowless ip", "few", "fewup"}; SEC(nm[v]); Site s; s.window = s.frame.window = s.doc.window = host; quiet = true; Ctl* c = v == 4 ? new Few : v == 5 ? new FewUp : new Ctl; if (v == 4 || v == 5) c->InitStockEventMask(); if (v == 2 || v == 3) c->flags = COleControl::windowlessActivate; MkC(c, host, &s, v == 1 || v == 3 || v == 5 ? 1 : 2); quiet = false; c->logmsg = true; SHOW(c->GetStockEventMask());
        auto send = [&](UINT m, WPARAM w, LPARAM l) { Log("> %x %llx %llx", m, (long long)w, (long long)l); LRESULT r = 0; HRESULT h = 0; if (c->m_bInPlaceSiteWndless) { h = c->m_xOleInPlaceObject.OnWindowMessage(m, w, l, &r); Log("< %lx %llx btn%d dbl%d", h, h == S_OK ? (long long)r : -1, c->m_iButtonState, c->m_iDblClkState); } else { r = c->m_hWnd ? ::SendMessageW(c->m_hWnd, m, w, l) : -1; Log("< %llx btn%d dbl%d cap%d foc%d", (long long)r, c->m_iButtonState, c->m_iDblClkState, ::GetCapture() == c->m_hWnd && c->m_hWnd, ::GetFocus() == c->m_hWnd); } };
        LPARAM p = c->m_bInPlaceSiteWndless ? MAKELPARAM(30, 40) : MAKELPARAM(20, 28);
        for (UINT b : {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN}) { send(b, MK_LBUTTON, p); send(b + 1, 0, p); send(b, MK_LBUTTON, p); send(b + 1, 0, p); send(b + 2, MK_LBUTTON, p); send(b + 1, 0, p); }
        send(WM_LBUTTONDOWN, MK_LBUTTON, p); send(WM_RBUTTONDOWN, MK_LBUTTON | MK_RBUTTON, p); send(WM_LBUTTONUP, MK_RBUTTON, MAKELPARAM(200, 200)); send(WM_RBUTTONUP, 0, p); send(WM_LBUTTONUP, 0, p); send(WM_LBUTTONDOWN, MK_LBUTTON, p); send(WM_CANCELMODE, 0, 0); send(WM_LBUTTONUP, 0, p);
        send(WM_MOUSEMOVE, MK_LBUTTON, p); send(WM_MOUSEMOVE, 0, MAKELPARAM(200, 200)); send(WM_MOUSEMOVE, MK_SHIFT | MK_CONTROL | MK_RBUTTON | MK_MBUTTON, p);
        for (UINT k : {WM_KEYDOWN, WM_KEYUP, WM_CHAR, WM_SYSKEYDOWN, WM_SYSKEYUP}) { send(k, 66, 0x20001); ev.hook = Keys; repl = 70; send(k, 66, 1); repl = 0; send(k, 66, 1); ev.hook = nullptr; }
        send(WM_GETDLGCODE, 0, 0); send(WM_SETFOCUS, 0, 0); send(WM_KILLFOCUS, 0, 0); send(WM_SETTEXT, 0, (LPARAM)L"new"); Log("'%ls'", c->InternalGetText().GetString()); { WCHAR b[30] = L""; send(WM_GETTEXT, 30, (LPARAM)b); Log("'%ls'", b); }
        send(WM_ERASEBKGND, 0, 0); send(WM_MOUSEACTIVATE, (WPARAM)host, MAKELPARAM(HTCLIENT, WM_LBUTTONDOWN)); send(WM_SETCURSOR, (WPARAM)c->m_hWnd, MAKELPARAM(HTCLIENT, WM_MOUSEMOVE)); { RECT r; if (c->m_hWnd) { ::GetWindowRect(c->m_hWnd, &r); for (POINT q : {POINT{0, 0}, POINT{1, 1}, POINT{10, 10}, POINT{50, 1}, POINT{105, 65}}) send(WM_NCHITTEST, 0, MAKELPARAM(r.left + q.x, r.top + q.y)); } }
        send(WM_ENTERIDLE, MSGF_MENU, 0); send(WM_SETFONT, 0, 0); send(WM_USER + 5, 1, 2); send(0x362, AFX_IDS_IDLEMESSAGE, 0); send(0x362, 0, (LPARAM)L"txt"); send(WM_MENUSELECT, MAKELONG(100, 0), 0); send(WM_MENUSELECT, MAKELONG(0, 0xFFFF), 0); send(WM_SIZE, 0, MAKELONG(33, 44)); send(WM_MOVE, 0, 0); send(WM_SHOWWINDOW, 1, 0); send(WM_HELP, 0, 0); if (c->m_bInPlaceSiteWndless) { HDC dc = ::GetDC(host); send(WM_PAINT, (WPARAM)dc, 0); send(WM_PAINT, (WPARAM)dc, 0); ::ReleaseDC(host, dc); } else send(WM_PAINT, 0, 0); c->Props(); c->Show();
        quiet = true; c->m_xOleInPlaceObject.InPlaceDeactivate(); c->DestroyWindow(); c->ExternalRelease(); quiet = false; }
}
