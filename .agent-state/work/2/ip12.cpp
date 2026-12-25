#include "ipm.h"
struct Msg : CWnd { LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SETTEXT) Log("bar.SetText('%s')", l ? Narrow((LPCWSTR)l).c_str() : "(null)"); else if (m != WM_GETTEXT && m != WM_GETTEXTLENGTH && m != WM_PAINT && m != WM_NCPAINT && m != WM_ERASEBKGND) Log("bar.%x(%d)", m, (int)w); return CWnd::WindowProc(m, w, l); } };
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS RECT r{}, b{3, 4, 5, 6};
        for (int x : {0, 1}) { s.item->barsResult = x; printf("bars %d\n", x); CALL(f->GetBorder(&r)); CALL(f->SetBorderSpace(&b)); CALL(f->GetBorder(&r)); CALL(f->SetBorderSpace(0)); if (d) CALL(d->GetBorder(&r)); ICALL(hook->OnDocActivate(FALSE)); ICALL(hook->OnDocActivate(TRUE)); } s.item->barsResult = -1;
        Msg* bar = new Msg; bar->Create(L"STATIC", L"init", WS_CHILD, CRect(0, 0, 10, 10), main, 77); if (s.f0) s.f0->messageBar = bar; if (s.f1) s.f1->messageBar = bar; if (s.c1) s.c1->messageBar = bar; trace.clear();
        CALL(f->SetStatusText(L"hello")); CALL(f->SetStatusText(0)); CALL(f->SetStatusText(L"")); CALL(f->SetStatusText(L"bye")); logFrames = false;
        main->SendMessage(WM_SETMESSAGESTRING, AFX_IDS_IDLEMESSAGE); Flush("idle"); main->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"zz"); Flush("zz"); main->SendMessage(WM_POPMESSAGESTRING, AFX_IDS_IDLEMESSAGE); Flush("pop"); CALL(f->SetStatusText(L"again")); main->SendMessage(WM_POPMESSAGESTRING, AFX_IDS_IDLEMESSAGE); Flush("pop");
        if (s.f0) s.f0->messageBar = 0; if (s.f1) s.f1->messageBar = 0; logFrames = true;
        if (doc) { CALL(((IOleInPlaceFrame*)d)->SetStatusText(L"doc")); CALL(((IOleInPlaceFrame*)d)->EnableModeless(0)); CALL(((IOleInPlaceFrame*)d)->EnableModeless(1)); CALL(((IOleInPlaceFrame*)d)->SetMenu(0,0,0)); OLEMENUGROUPWIDTHS w{}; HMENU h = CreateMenu(); CALL(((IOleInPlaceFrame*)d)->InsertMenus(h, &w)); CALL(((IOleInPlaceFrame*)d)->RemoveMenus(h)); MSG m{main->m_hWnd, WM_KEYDOWN, 'Z'}; CALL(((IOleInPlaceFrame*)d)->TranslateAccelerator(&m, 1)); }
        // exceptions
        logFrames = false; puts("-- later"); CComPtr<IOleInPlaceFrame> keep(f); CComPtr<IOleInPlaceUIWindow> keepd(d); hook->m_dwRef; printf("hook refs %ld\n", hook->m_dwRef); s.item->Close(); trace.clear(); printf("hook refs %ld\n", hook->m_dwRef); HWND w = 0; CALL(keep->GetWindow(&w)); printf("%d\n", w == main->m_hWnd); printf("  main hook %d\n", main->m_pNotifyHook != 0); 
    }, {0, 1});
    Done();
}
