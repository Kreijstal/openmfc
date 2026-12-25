#include "ipm.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS auto members = [&] { s.f0 ? s.f0->Members() : s.f1->Members(); }; auto cleanup = [&] { MSG m; for (int i = 0; i < 50 && ::PeekMessage(&m, 0, 0, 0, PM_REMOVE); ++i) DispatchMessage(&m); };
        puts("-- docactivate"); 
        ICALL(hook->OnDocActivate(FALSE)); ICALL(hook->OnDocActivate(TRUE)); RECT b{10, 5, 0, 0}; f->SetBorderSpace(&b); if (d) d->SetBorderSpace(&b); trace.clear(); ICALL(hook->OnDocActivate(FALSE)); s.State("after"); ICALL(hook->OnDocActivate(TRUE)); s.State("after");
        logFrames = false;
        puts("-- modeless");
        VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); VCALL(hook->OnEnableModeless(TRUE)); VCALL(hook->OnEnableModeless(TRUE)); 
        if (dh) { VCALL(dh->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(FALSE)); VCALL(dh->OnEnableModeless(TRUE)); VCALL(hook->OnEnableModeless(TRUE)); ICALL(dh->DoEnableModeless(FALSE)); ICALL(hook->DoEnableModeless(FALSE)); ICALL(dh->DoEnableModeless(TRUE)); ICALL(hook->DoEnableModeless(TRUE));  }
        VCALL(AfxGetApp()->EnableModeless(FALSE)); VCALL(AfxGetApp()->EnableModeless(TRUE));
        VCALL(main->BeginModalState()); VCALL(main->EndModalState());
        v.hook = [&](const char* w) { if (!strncmp(w, "Modeless", 8)) v.frame->EnableModeless(w[9] == '1'); }; VCALL(AfxGetApp()->EnableModeless(FALSE)); VCALL(AfxGetApp()->EnableModeless(TRUE)); VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); v.hook = nullptr; 
        v.modeless = E_FAIL; VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); v.modeless = S_OK;
        puts("-- help"); printf("can %d\n", main->CanEnterHelpMode()); 
        ICALL(hook->OnContextHelp(TRUE)); members(); ICALL(hook->OnContextHelp(FALSE)); if (dh) { ICALL(dh->OnContextHelp(TRUE)); ICALL(dh->OnContextHelp(FALSE)); }
        v.help = E_FAIL; ICALL(hook->OnContextHelp(TRUE)); ICALL(hook->OnContextHelp(FALSE)); v.help = S_OK;
        CALL(f->ContextSensitiveHelp(TRUE)); members(); MSG m; while (PeekMessage(&m, 0, WM_COMMAND, WM_COMMAND, PM_REMOVE)) printf("msg command %x %d\n", (int)m.wParam, m.hwnd == main->m_hWnd); trace.clear();
        CALL(f->ContextSensitiveHelp(TRUE)); CALL(f->ContextSensitiveHelp(FALSE)); members(); 
        main->m_bHelpMode = 1; CALL(f->ContextSensitiveHelp(TRUE)); members(); CALL(f->ContextSensitiveHelp(FALSE)); members(); main->m_bHelpMode = 0; trace.clear();
        if (d) { CALL(d->ContextSensitiveHelp(TRUE)); s.f1->Members(); while (PeekMessage(&m, 0, WM_COMMAND, WM_COMMAND, PM_REMOVE)) printf("msg command %x %d\n", (int)m.wParam, m.hwnd == main->m_hWnd); CALL(d->ContextSensitiveHelp(FALSE)); s.f1->Members(); }
        v.help = E_FAIL; CALL(f->ContextSensitiveHelp(TRUE)); members(); CALL(f->ContextSensitiveHelp(FALSE)); v.help = S_OK; while (PeekMessage(&m, 0, WM_COMMAND, WM_COMMAND, PM_REMOVE)) printf("msg command %x %d\n", (int)m.wParam, m.hwnd == main->m_hWnd); trace.clear();
    }, {0, 1});
    Done();
}
