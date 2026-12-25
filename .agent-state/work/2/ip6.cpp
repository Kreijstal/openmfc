#include "ipm.h"
std::string SBar; 
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false;
        MSG m{}; auto pre = [&](UINT msg, WPARAM w, HWND h) { m = MSG{h, msg, w, 1}; };
        puts("-- accel"); if (s.f0) s.f0->logPre = 1; if (s.f1) s.f1->logPre = 1; if (s.c1) s.c1->logPre = 1;
        BYTE keys[256]; GetKeyboardState(keys); keys[VK_CONTROL] = 0x80; SetKeyboardState(keys); auto tab = [](char c, int id) { ACCEL a{FCONTROL | FVIRTKEY, (WORD)c, (WORD)id}; return CreateAcceleratorTable(&a, 1); }; main->m_hAccelTable = tab('W', 500); if (doc) doc->m_hAccelTable = tab('E', 600);
        for (HRESULT h : {S_FALSE, S_OK, E_FAIL}) for (char c : {'Q', 'W', 'E', 'Z'}) for (HWND w : {main->m_hWnd, v.wnd}) { v.accel = h; for (UINT t : {WM_KEYDOWN, WM_MOUSEMOVE}) { if (t == WM_MOUSEMOVE && c != 'Q') continue; pre(t, c, w); int r = f->TranslateAccelerator(&m, 777); Flush(Fmt("  %c %x %d hr%lx -> %x", c, t, w == v.wnd, h, r).c_str()); } }
        keys[VK_CONTROL] = 0; SetKeyboardState(keys);
    }, {0, 1});
    Done();
}
