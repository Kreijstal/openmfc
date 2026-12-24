#include "pc.h"
void App::Main() {
    SETUP
    CSize z; g_log = false;
    auto T = [&](const char* n, Cont* c) { printf("## %s\n", n); TRY(c->GetMinSize(z)); TRY(c->GetMinSizeLeft(z)); TRY(c->GetMinSizeRight(z)); };
    T("m000", MakeCont("X", &m, 0, 0, 0)); T("0a00", MakeCont("X", 0, a, 0, 0)); T("0ab0", MakeCont("X", 0, a, b, 0)); T("0abs", MakeCont("X", 0, a, b, s)); T("m00s", MakeCont("X", &m, 0, 0, s)); T("000s", MakeCont("X", 0, 0, 0, s));
    a->ShowWindow(SW_HIDE); T("hidden a", MakeCont("X", &m, a, 0, 0)); T("hidden a b", MakeCont("X", &m, a, b, 0)); b->ShowWindow(SW_HIDE); T("hidden both", MakeCont("X", &m, a, b, 0));
    x = MakeCont("X", &m, 0, 0, 0); x->SetPaneContainer(MakeCont("Y", &m, 0, 0, 0), TRUE); T("empty child", x);
}
