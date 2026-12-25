#include "ipm.h"
#define T(x) do { try { HRESULT h_ = (x); printf("  " #x " %08lx\n", h_); } catch (CException* e) { printf("  " #x " THROWS %s\n", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } } while (0)
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; RECT r{}, b{1, 2, 3, 4}; OLEMENUGROUPWIDTHS w{}; MSG k{main->m_hWnd, WM_KEYDOWN, 'Z'}; HMENU raw = CreateMenu();
        for (int t : {1, 2, 3}) { throwKind = t; printf("throw %d\n", t); T(f->GetBorder(&r)); T(f->RequestBorderSpace(&b)); T(f->SetBorderSpace(&b)); T(f->SetActiveObject(&v, L"n")); T(f->InsertMenus(raw, &w)); T(f->RemoveMenus(raw)); T(f->SetMenu(0, 0, 0)); T(f->EnableModeless(0)); T(f->TranslateAccelerator(&k, 1)); T(f->ContextSensitiveHelp(0)); T((hook->OnDocActivate(FALSE))); throwKind = 0; }
        trace.clear();
    }, {0});
    Done();
}
