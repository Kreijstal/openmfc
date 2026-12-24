#include "ctl.h"
#include "ctlimpl.h"
static void Win(Ctl* c, HWND host) { if (!c->m_hWnd) { Log("no window"); return; } HWND p = ::GetParent(c->m_hWnd); RECT r, cr; ::GetWindowRect(c->m_hWnd, &r); ::MapWindowPoints(nullptr, host, (POINT*)&r, 2); ::GetClientRect(c->m_hWnd, &cr); WCHAR cn[64], pn[64]; ::GetClassNameW(c->m_hWnd, cn, 64); ::GetClassNameW(p, pn, 64); if (!wcsncmp(cn, L"Afx:", 4)) wcscpy_s(cn, L"Afx:"); RECT pr; ::GetWindowRect(p, &pr); ::MapWindowPoints(nullptr, host, (POINT*)&pr, 2); 
    Log("win %ls style%lx ex%lx rect %s client %s vis%d en%d id%d parent %ls%s %s foc%d", cn, GetWindowLongW(c->m_hWnd, GWL_STYLE), GetWindowLongW(c->m_hWnd, GWL_EXSTYLE), RS(&r), RS(&cr), ::IsWindowVisible(c->m_hWnd), ::IsWindowEnabled(c->m_hWnd), (::GetDlgCtrlID(c->m_hWnd) == (int)(INT_PTR)c), pn, p == host ? "(host)" : "", RS(&pr), ::GetFocus() == c->m_hWnd); HRGN g = CreateRectRgn(0, 0, 0, 0); RECT a{}, b{}; int x = ::GetWindowRgn(c->m_hWnd, g); if (x) GetRgnBox(g, &a); int y = p == host ? 0 : ::GetWindowRgn(p, g); if (y) GetRgnBox(g, &b); DeleteObject(g); WCHAR t[40] = L""; ::GetWindowTextW(c->m_hWnd, t, 40); Log("rgn %d %s parent %d %s pstyle%lx,%lx '%ls'", x, RS(&a), y, RS(&b), p == host ? 0 : GetWindowLongW(p, GWL_STYLE), p == host ? 0 : GetWindowLongW(p, GWL_EXSTYLE), t); }
void T::Run() {
    HWND host = Host(); Site site; site.window = site.frame.window = site.doc.window = host; site.logq = true;
    MSG click{host, WM_LBUTTONDOWN, MK_LBUTTON, 0}; click.pt = {77, 88};
    for (int v = 0; v < 14; ++v) {
        static const char* names[] = {"basic", "border+3d", "ex", "ex noredraw request refused", "windowless", "windowless refused", "can refused", "ui refused", "uidead", "ambients", "no doc", "menus", "simple/autoclip", "activate fails"};
        SEC(names[v]); auto* c = new Ctl; Site s2; Site& s = s2; s.window = s.frame.window = s.doc.window = host; s.logq = v < 7; s.logamb = v == 9 || v == 0;
        if (v == 1) { c->m_sAppearance = 1; c->m_sBorderStyle = 1; c->m_bEnabled = 0; c->m_strText = L"cap"; }
        if (v == 2 || v == 3) c->flags = COleControl::noFlickerActivate; if (v == 3) { s.noredraw = TRUE; s.request = S_FALSE; }
        if (v == 4 || v == 5) c->flags = COleControl::windowlessActivate; if (v == 5) s.canwl = S_FALSE;
        if (v == 6) s.can = S_FALSE; if (v == 7) s.ui = E_FAIL; if (v == 8) s.Amb(DISPID_AMBIENT_UIDEAD, CComVariant(true));
        if (v == 9) { s.Amb(DISPID_AMBIENT_SHOWGRABHANDLES, CComVariant(false)); s.Amb(DISPID_AMBIENT_SHOWHATCHING, CComVariant(false)); }
        if (v == 10) { s.nodoc = true; s.Amb(DISPID_AMBIENT_SHOWHATCHING, CComVariant(false)); }
        if (v == 11) { HMENU m = CreateMenu(); AppendMenuW(m, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"C1"); AppendMenuW(m, MF_SEPARATOR, 0, nullptr); AppendMenuW(m, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"C2"); AppendMenuW(m, MF_SEPARATOR, 0, nullptr); AppendMenuW(m, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"C3"); c->ipmenu = m; }
        if (v == 12) { s.Amb(DISPID_AMBIENT_AUTOCLIP, CComVariant(true)); s.Amb(DISPID_AMBIENT_MESSAGEREFLECT, CComVariant(true)); s.simple = true; c->EnableSimpleFrame(); }
        if (v == 13) s.activate = E_FAIL;
        c->deep = true; HR(c->m_xOleObject.SetClientSite(&s)); c->Show();
        IOleObject* o = &c->m_xOleObject; RECT r{20, 30, 120, 130};
        HR(o->DoVerb(OLEIVERB_INPLACEACTIVATE, nullptr, &s, 0, host, &r)); c->Show(); Win(c, host);
        HR(o->DoVerb(OLEIVERB_UIACTIVATE, &click, &s, 0, host, &r)); c->Show(); Win(c, host); if (c->m_pRectTracker) { Log("tracker style%x rect %s min %d,%d handle%d clip %s", c->m_pRectTracker->m_nStyle, RS(&c->m_pRectTracker->m_rect), c->m_pRectTracker->m_sizeMin.cx, c->m_pRectTracker->m_sizeMin.cy, c->m_pRectTracker->m_nHandleSize, RS(&c->m_pRectTracker->m_rectClip)); }
        if (c->m_bInPlaceActive || v == 6) { RECT p2{40, 50, 90, 80}, c2{45, 0, 80, 70}; HR(c->m_xOleInPlaceObject.SetObjectRects(&p2, &c2)); c->Show(); Win(c, host); HR(c->m_xOleInPlaceObject.SetObjectRects(&p2, nullptr)); c->Show(); Win(c, host); { RECT cr; c->GetClientRect(&cr); Log("client %s", RS(&cr)); long x, y; c->GetClientOffset(&x, &y); Log("offs %ld,%ld", x, y); }
            RECT q{0, 0, 60, 70}; SHOW(c->SetRectInContainer(&q)); SHOW(c->GetRectInContainer(&q)); Log("%s", RS(&q)); SHOW(c->SetControlSize(31, 41)); c->Show(); HWND w = nullptr; HR(c->m_xOleInPlaceObject.GetWindow(&w)); SHOW(w == c->m_hWnd && w); w = nullptr; HR(c->m_xOleInPlaceActiveObject.GetWindow(&w)); SHOW(w != 0); SHOW(c->GetHwnd() != 0); HR(c->m_xOleInPlaceActiveObject.OnFrameWindowActivate(1)); HR(c->m_xOleInPlaceActiveObject.OnDocWindowActivate(FALSE)); HR(c->m_xOleInPlaceActiveObject.OnDocWindowActivate(TRUE)); IDropTarget* dt = (IDropTarget*)1; HR(c->m_xOleInPlaceObject.GetDropTarget(&dt)); SHOW(dt); }
        HR(c->m_xOleInPlaceObject.UIDeactivate()); c->Show(); Win(c, host); HR(c->m_xOleInPlaceObject.UIDeactivate()); HR(c->m_xOleInPlaceObject.InPlaceDeactivate()); c->Show(); Win(c, host); HR(c->m_xOleInPlaceObject.InPlaceDeactivate());
        SEC("again"); HR(o->DoVerb(OLEIVERB_SHOW, nullptr, &s, 0, host, nullptr)); c->Show(); HR(o->DoVerb(OLEIVERB_HIDE, nullptr, &s, 0, host, &r)); c->Show(); HR(o->DoVerb(OLEIVERB_PRIMARY, nullptr, &s, 0, host, &r)); c->Show(); c->SetModifiedFlag(); HR(o->Close(OLECLOSE_SAVEIFDIRTY)); c->Show(); HR(o->Close(OLECLOSE_NOSAVE));
        HR(o->DoVerb(OLEIVERB_UIACTIVATE, nullptr, &s, 0, host, &r)); quiet = true; c->m_xOleInPlaceObject.InPlaceDeactivate(); quiet = false; c->DestroyWindow(); if (v & 1) HR(o->SetClientSite(nullptr)); c->ExternalRelease(); SHOW(s.refs); SHOW(s.frame.refs); SHOW(s.doc.refs); SHOW(::GetWindow(host, GW_CHILD) != nullptr);
    }
    SHOW(Ctl::count);
}
