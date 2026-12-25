#include "ipm.h"
std::string SBar; 
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false;
        MSG m{main->m_hWnd, WM_KEYDOWN, 'Q', 1}; auto pre = [&](UINT msg, WPARAM w, HWND h) { m = MSG{h, msg, w, 1}; };
        puts("-- pretranslate"); for (UINT t : {WM_KEYDOWN, WM_KEYUP, WM_CHAR, WM_SYSKEYDOWN, WM_DEADCHAR, WM_KEYLAST, WM_KEYFIRST - 1, WM_KEYLAST + 1, WM_MOUSEMOVE, WM_LBUTTONDOWN, WM_COMMAND, WM_NCLBUTTONDOWN, WM_TIMER, WM_MOUSEWHEEL}) { pre(t, 'Q', main->m_hWnd); int r = hook->OnPreTranslateMessage(&m); Flush(Fmt("  %x -> %d", t, r).c_str()); }
        for (HRESULT h : {S_OK, S_FALSE, E_FAIL, E_NOTIMPL, (HRESULT)2}) { v.accel = h; pre(WM_KEYDOWN, 'Q', main->m_hWnd); int r = hook->OnPreTranslateMessage(&m); Flush(Fmt("  hr %08lx -> %d", h, r).c_str()); }
        if (dh) { v.accel = S_OK; ICALL(dh->OnPreTranslateMessage(&m)); } v.accel = S_FALSE; ICALL(main->PreTranslateMessage(&m)); if (doc) ICALL(doc->PreTranslateMessage(&m)); ICALL(s.view->PreTranslateMessage(&m)); pre(WM_KEYDOWN, 'Q', v.wnd); ICALL(AfxGetApp()->PreTranslateMessage(&m)); pre(WM_KEYDOWN, 'Q', main->m_hWnd); ICALL(AfxGetApp()->PreTranslateMessage(&m));
        puts("-- menus"); CMenu* mm = main->GetMenu(); CMenu sh; sh.Attach(v.shared); 
        for (CMenu* x : {mm, &sh, (CMenu*)0}) { printf("menu %d\n", x == mm ? 1 : x ? 2 : 0); VCALL(hook->OnInitMenu(x)); if (dh) VCALL(dh->OnInitMenu(x)); }
        CMenu pop; pop.CreatePopupMenu(); CMenu* sub[] = {sh.GetSubMenu(0), sh.GetSubMenu(1), &pop, 0}; for (int i = 0; i < 4; ++i) { if (sub[i]) { ICALL(hook->OnInitMenuPopup(sub[i], 1, 0)); ICALL(hook->OnInitMenuPopup(sub[i], 1, 1)); if (dh) ICALL(dh->OnInitMenuPopup(sub[i], 1, 0)); } }
        for (UINT fl : {0u, (UINT)MF_POPUP, 0xffffu, (UINT)MF_SYSMENU, UINT(MF_POPUP | MF_SYSMENU)}) { ICALL(hook->OnMenuSelect(901, fl, 0)); ICALL(hook->OnMenuSelect(1, fl, sh.m_hMenu)); ICALL(hook->OnMenuSelect(1, fl, sub[1]->m_hMenu)); if (dh) ICALL(dh->OnMenuSelect(1, fl, sh.m_hMenu)); }
        VCALL(main->SendMessage(WM_INITMENU, (WPARAM)sh.m_hMenu)); VCALL(main->SendMessage(WM_INITMENUPOPUP, (WPARAM)sub[1]->m_hMenu, 1)); VCALL(main->SendMessage(WM_MENUSELECT, MAKEWPARAM(901, 0), (LPARAM)sub[1]->m_hMenu)); if (!doc) VCALL(main->SendMessage(WM_COMMAND, 901, 0)); sh.Detach();
        puts("-- palette"); Setup::Pump(); Flush("pumped"); printf("item window %d\n", s.item->GetInPlaceWindow() && s.item->GetInPlaceWindow()->m_hWnd == v.wnd); hook->OnPaletteChanged(main); hook->OnQueryNewPalette(); Setup::Pump(); Flush("palette pumped"); VCALL(hook->OnPaletteChanged(main)); VCALL(hook->OnPaletteChanged(0)); { CWnd* w = CWnd::FromHandle(v.wnd); VCALL(hook->OnPaletteChanged(w)); } VCALL(hook->OnPaletteChanged(s.view)); ICALL(hook->OnQueryNewPalette()); if (dh) { VCALL(dh->OnPaletteChanged(main)); ICALL(dh->OnQueryNewPalette()); }
        VCALL(main->SendMessage(WM_PALETTECHANGED, (WPARAM)main->m_hWnd)); VCALL(main->SendMessage(WM_QUERYNEWPALETTE));
    }, {0, 1});
    Done();
}
