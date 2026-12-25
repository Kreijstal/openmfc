#include "ipm.h"
int main(int, char**) {
    Init();
    auto tab = [](char c, int id) { ACCEL a{FCONTROL | FVIRTKEY, (WORD)c, (WORD)id}; return CreateAcceleratorTable(&a, 1); };
    for (int k : {0, 1, 3}) { printf("==== %d\n", k); Setup s(k); HACCEL r = tab('R', 700), w = tab('W', 500), e = tab('E', 600); s.item->contextAccel = r; CFrameWnd* main = mainFrame; CFrameWnd* doc = docFrame; main->m_hAccelTable = w; if (doc) doc->m_hAccelTable = e; logFrames = false; if (s.f0) s.f0->logPre = 1; if (s.f1) s.f1->logPre = 1; if (s.c1) s.c1->logPre = 1; if (s.f3) s.f3->logPre = 1; if (s.c3) s.c3->logPre = 1;
        auto which = [&](HACCEL h) { return h == r ? 'R' : h == w ? 'W' : h == e ? 'E' : h == s.templ->m_hAccelInPlace ? 'Q' : h ? '?' : '0'; };
        BYTE keys[256]; GetKeyboardState(keys); keys[VK_CONTROL] = 0x80; SetKeyboardState(keys); s.srv.accel = S_FALSE;
        auto run = [&](const char* what) { printf("-- %s: main %c doc %c member %c\n", what, which(main->GetDefaultAccelerator()), doc ? which(doc->GetDefaultAccelerator()) : '-', which(main->m_hAccelTable)); trace.clear(); for (char c : {'Q', 'W', 'E', 'R'}) { MSG m{main->m_hWnd, WM_KEYDOWN, (WPARAM)c, 1}; int x = main->PreTranslateMessage(&m); Flush(Fmt(" %c %d", c, x).c_str()); } };
        run("before"); s.item->DoVerb(OLEIVERB_SHOW, s.view); trace.clear(); run("active"); s.item->DeactivateUI(); trace.clear(); run("ui off"); s.item->Close(); trace.clear(); keys[VK_CONTROL] = 0; SetKeyboardState(keys); }
    Done();
}
