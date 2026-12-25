#include "ipm.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS
        logFrames = false;
        puts("-- activation");
        VCALL(hook->OnActivate(FALSE)); VCALL(hook->OnActivate(TRUE)); VCALL(hook->OnActivate(5)); if (dh) { VCALL(dh->OnActivate(FALSE)); VCALL(dh->OnActivate(TRUE)); }
        ICALL(hook->OnDocActivate(FALSE)); ICALL(hook->OnDocActivate(TRUE)); if (dh) { ICALL(dh->OnDocActivate(FALSE)); ICALL(dh->OnDocActivate(TRUE)); }
        ::EnableWindow(main->m_hWnd, FALSE); trace.clear(); VCALL(hook->OnActivate(TRUE)); VCALL(hook->OnActivate(FALSE)); ICALL(hook->OnDocActivate(TRUE)); ICALL(hook->OnDocActivate(FALSE)); if (dh) { ICALL(dh->OnDocActivate(TRUE)); ICALL(dh->OnDocActivate(FALSE)); VCALL(dh->OnActivate(TRUE)); } ::EnableWindow(main->m_hWnd, TRUE); trace.clear();
        v.activateHr = E_FAIL; ICALL(hook->OnDocActivate(TRUE)); if (dh) ICALL(dh->OnDocActivate(TRUE)); v.activateHr = S_OK;
        VCALL(main->SendMessage(WM_ACTIVATE, WA_INACTIVE, 0)); VCALL(main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0)); VCALL(main->SendMessage(WM_ACTIVATE, WA_CLICKACTIVE, 0));
        if (doc) { ICALL(d->SetActiveObject(0, 0)); ICALL(dh->OnDocActivate(FALSE)); ICALL(dh->OnDocActivate(TRUE)); VCALL(dh->OnActivate(TRUE)); ICALL(d->SetActiveObject(&v, L"X")); }
        puts("-- modeless");
        ICALL(f->EnableModeless(FALSE)); ICALL(f->EnableModeless(FALSE)); ICALL(f->EnableModeless(TRUE)); ICALL(f->EnableModeless(TRUE)); ICALL(f->EnableModeless(TRUE)); ICALL(f->EnableModeless(FALSE)); ICALL(f->EnableModeless(TRUE));
        VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); if (dh) { VCALL(dh->OnEnableModeless(FALSE)); VCALL(dh->OnEnableModeless(TRUE)); ICALL(dh->DoEnableModeless(FALSE)); ICALL(dh->DoEnableModeless(TRUE)); }
        ICALL(hook->DoEnableModeless(FALSE)); ICALL(hook->DoEnableModeless(TRUE)); v.modeless = E_FAIL; ICALL(hook->DoEnableModeless(FALSE)); ICALL(hook->DoEnableModeless(TRUE)); v.modeless = S_FALSE; ICALL(hook->DoEnableModeless(TRUE)); v.modeless = S_OK;
        VCALL(AfxGetApp()->EnableModeless(FALSE)); VCALL(AfxGetApp()->EnableModeless(TRUE));
        VCALL(main->BeginModalState()); VCALL(main->EndModalState());
        v.hook = [&](const char* w) { if (!strncmp(w, "Modeless", 8)) v.frame->EnableModeless(w[9] == '1'); }; VCALL(AfxGetApp()->EnableModeless(FALSE)); VCALL(AfxGetApp()->EnableModeless(TRUE)); VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); v.hook = nullptr; 
        puts("-- help");
        ICALL(hook->DoContextSensitiveHelp(TRUE)); ICALL(hook->DoContextSensitiveHelp(FALSE)); if (dh) ICALL(dh->DoContextSensitiveHelp(TRUE));
        v.help = E_FAIL; ICALL(hook->DoContextSensitiveHelp(TRUE)); v.help = S_FALSE; ICALL(hook->DoContextSensitiveHelp(TRUE)); v.help = E_NOTIMPL; ICALL(hook->DoContextSensitiveHelp(TRUE)); v.help = S_OK;
        ICALL(hook->OnContextHelp(TRUE)); s.f0 ? s.f0->Members() : s.f1->Members(); ICALL(hook->OnContextHelp(TRUE)); ICALL(hook->OnContextHelp(FALSE)); ICALL(hook->OnContextHelp(FALSE));  if (dh) { ICALL(dh->OnContextHelp(TRUE)); ICALL(dh->OnContextHelp(FALSE)); }
        s.f0 ? s.f0->Members() : s.f1->Members();
        CALL(f->ContextSensitiveHelp(TRUE)); s.f0 ? s.f0->Members() : s.f1->Members(); CALL(f->ContextSensitiveHelp(TRUE)); CALL(f->ContextSensitiveHelp(FALSE)); CALL(f->ContextSensitiveHelp(FALSE)); s.f0 ? s.f0->Members() : s.f1->Members(); if (d) { CALL(d->ContextSensitiveHelp(TRUE)); s.f1->Members(); CALL(d->ContextSensitiveHelp(FALSE)); s.f1->Members(); }
        puts("-- can enter"); printf("%d\n", main->CanEnterHelpMode());
    }, {0, 1});
    Done();
}
