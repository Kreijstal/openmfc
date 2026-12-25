#include "ipm.h"
int main(int, char**) {
    Init(); { Setup s(1); CFrameWnd* main = mainFrame; logFrames = false; 
        COleFrameHook* h = new COleFrameHook(main, s.item); printf("srv %ld\n", s.srv.refs); IOleInPlaceFrame* f; h->ExternalQueryInterface(&IID_IOleInPlaceFrame, (void**)&f); f->SetActiveObject(&s.srv, L"x"); printf("srv %ld\n", s.srv.refs); f->Release(); h->InternalRelease(); printf("srv %ld\n", s.srv.refs); 
        h = new COleFrameHook(main, s.item); h->ExternalQueryInterface(&IID_IOleInPlaceFrame, (void**)&f); f->SetActiveObject(&s.srv, L"x"); f->SetActiveObject(0, 0); printf("srv %ld\n", s.srv.refs); main->m_pNotifyHook = (COleFrameHook*)0; f->Release(); h->InternalRelease(); printf("srv %ld\n", s.srv.refs); 
        h = new COleFrameHook(main, s.item); COleFrameHook* h2 = new COleFrameHook(main, s.item); printf("second %d\n", main->m_pNotifyHook == h2); h->InternalRelease(); printf("first gone %d\n", main->m_pNotifyHook == h2); main->m_pNotifyHook = 0; h2->InternalRelease(); }
    Kinds([](Setup& s) { VARS auto st = [&](const char* w) { printf("   %s: main %s doc %s\n", w, main->m_pNotifyHook == hook ? "hook" : main->m_pNotifyHook ? "other" : "none", !doc ? "-" : doc->m_pNotifyHook == dh ? "hook" : doc->m_pNotifyHook ? "other" : "none"); };
        st("start"); ICALL(hook->OnDocActivate(FALSE)); st("off"); ICALL(hook->OnDocActivate(FALSE)); st("off again"); VCALL(hook->OnActivate(TRUE)); ICALL(hook->OnDocActivate(TRUE)); st("on");
        if (dh) { ICALL(dh->OnDocActivate(FALSE)); st("doc off"); VCALL(hook->OnRecalcLayout()); VCALL(main->RecalcLayout()); ICALL(dh->OnDocActivate(TRUE)); st("doc on"); ICALL(d->SetActiveObject(0, 0)); ICALL(dh->OnDocActivate(FALSE)); st("doc without object off"); main->m_pNotifyHook = 0; doc->m_pNotifyHook = 0; ICALL(dh->OnDocActivate(TRUE)); st("doc without object on"); ICALL(d->SetActiveObject(&v, L"n")); ICALL(dh->OnDocActivate(TRUE)); st("on"); }
        main->m_pNotifyHook = 0; ICALL(hook->OnDocActivate(TRUE)); st("main on");
        v.hook = [&](const char* w) { st(w); }; hook->OnDocActivate(FALSE); hook->OnDocActivate(TRUE); trace.clear(); v.hook = nullptr; v.activateHr = E_FAIL; ICALL(hook->OnDocActivate(FALSE)); st("fail off"); ICALL(hook->OnDocActivate(TRUE)); v.activateHr = S_OK;
        if (doc) { // a second child
            logFrames = false; CMDIChildWnd* c2 = new CMDIChildWnd; c2->Create(0, L"Second", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(50, 50, 200, 200), (CMDIFrameWnd*)main); logFrames = true; Flush("second created"); st("second active"); printf("menu %s\n", MenuText(::GetMenu(main->m_hWnd)).c_str());
            ((CMDIFrameWnd*)main)->MDIActivate(doc); Flush("back"); st("back"); printf("menu %s\n", MenuText(::GetMenu(main->m_hWnd)).c_str()); ((CMDIFrameWnd*)main)->MDIActivate(c2); Flush("second"); c2->DestroyWindow(); Flush("second destroyed"); st("end"); CString t; main->GetWindowText(t); printf("%s\n", Narrow(t).c_str()); }
    }, {0, 1, 3});
    Done();
}
