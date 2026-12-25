#include "ip.h"
#define CALL(x) do { HRESULT h_ = (x); Flush((std::string("  " #x " ") + Fmt("%08lx", h_)).c_str()); } while (0)
#define VCALL(x) do { x; Flush("  " #x); } while (0)
#define ICALL(x) do { int h_ = (int)(x); Flush((std::string("  " #x " ") + Fmt("%d", h_)).c_str()); } while (0)
int main(int, char**) {
    Init(); 
    for (int k = 0; k < 2; ++k) {
        printf("======== kind %d\n", k); Setup s(k); s.item->DoVerb(OLEIVERB_SHOW, s.view); trace.clear();
        CFrameWnd* main = mainFrame; CFrameWnd* doc = docFrame; Srv& v = s.srv; IOleInPlaceFrame* f = v.frame; IOleInPlaceUIWindow* d = v.doc; COleFrameHook* hook = main->m_pNotifyHook; COleFrameHook* dh = doc ? doc->m_pNotifyHook : 0;
        VCALL(main->RecalcLayout()); VCALL(main->RecalcLayout(FALSE)); if (doc) VCALL(doc->RecalcLayout());
        VCALL(hook->OnRecalcLayout()); if (dh) VCALL(dh->OnRecalcLayout());
        VCALL(main->SetWindowPos(0, 20, 20, 450, 350, SWP_NOZORDER)); VCALL(main->SetWindowPos(0, 30, 30, 450, 350, SWP_NOZORDER)); if (doc) VCALL(doc->SetWindowPos(0, 5, 5, 250, 150, SWP_NOZORDER)); 
        HWND w = 0; CALL(f->GetWindow(&w)); printf("%d\n", w == main->m_hWnd); if (d) { CALL(d->GetWindow(&w)); printf("%d\n", w == doc->m_hWnd); }
        RECT r{}; CALL(f->GetBorder(&r)); printf("%s\n", R(&r).c_str()); if (d) { CALL(d->GetBorder(&r)); printf("%s\n", R(&r).c_str()); }
        for (RECT b : {RECT{0, 0, 0, 0}, RECT{10, 5, 3, 2}, RECT{-5, 0, 0, 0}, RECT{1000, 0, 0, 0}, RECT{250, 0, 250, 0}}) { printf(" " ); CALL(f->RequestBorderSpace(&b)); CALL(f->SetBorderSpace(&b)); s.State("b"); if (d) { CALL(d->RequestBorderSpace(&b)); CALL(d->SetBorderSpace(&b)); printf("%s\n", R(docFrame->m_rectBorder).c_str()); } }
        RECT b{3, 4, 5, 6}; CALL(f->SetBorderSpace(&b)); CALL(f->SetBorderSpace(&b)); CALL(f->SetBorderSpace(0)); CALL(f->SetBorderSpace(0)); s.State("null"); CALL(f->RequestBorderSpace(0));
        int neg[] = {0, 1}; for (int n : neg) { if (s.f0) s.f0->negotiate = n; if (s.f1) s.f1->negotiate = n; if (s.c1) s.c1->negotiate = n; printf("negotiate %d\n", n); CALL(f->GetBorder(&r)); CALL(f->RequestBorderSpace(&b)); CALL(f->SetBorderSpace(&b)); CALL(f->SetBorderSpace(0)); if (d) { CALL(d->GetBorder(&r)); CALL(d->RequestBorderSpace(&b)); CALL(d->SetBorderSpace(&b)); CALL(d->SetBorderSpace(0)); } VCALL(hook->OnRecalcLayout()); } if (s.f0) s.f0->negotiate = -1; if (s.f1) s.f1->negotiate = -1; if (s.c1) s.c1->negotiate = -1;
        CALL(f->SetStatusText(L"hello")); CALL(f->SetStatusText(0)); CALL(f->SetStatusText(L""));
        for (int b2 : {0, 1}) { logFrames = false; if (b2) { if (s.f0) s.f0->status.Create(s.f0); if (s.f1) s.f1->status.Create(s.f1); UINT id[] = {ID_SEPARATOR}; (s.f0 ? s.f0->status : s.f1->status).SetIndicators(id, 1); } logFrames = true; } CStatusBar& sb = s.f0 ? s.f0->status : s.f1->status; auto text = [&] { CString t; sb.GetPaneText(0, t); printf("status '%s'\n", Narrow(t).c_str()); }; trace.clear();
        text(); CALL(f->SetStatusText(L"hello")); text(); CALL(f->SetStatusText(0)); text(); CALL(f->SetStatusText(L"xy")); text(); main->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"zz"); text(); trace.clear();
        ICALL(hook->OnUpdateFrameTitle()); if (dh) ICALL(dh->OnUpdateFrameTitle()); s.item->titleMode = 1; ICALL(hook->OnUpdateFrameTitle()); s.item->titleMode = -1;
        CString t; main->GetWindowText(t); printf("title %s\n", Narrow(t).c_str()); if (doc) { doc->GetWindowText(t); printf("doc title %s\n", Narrow(t).c_str()); }
        logFrames = false;
    }
    Done();
}
