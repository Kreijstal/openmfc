#define ITEMBASE COleDocObjectItem
#define DOCITEM
#include "ipm.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; Item* it = s.item; Flush("rest");
        auto pop = [](std::vector<HMENU> subs) { HMENU m = CreatePopupMenu(); for (HMENU h : subs) if (h) AppendMenuW(m, MF_POPUP, (UINT_PTR)h, L"p"); else AppendMenuW(m, MF_STRING, 21, L"s"); return m; };
        HMENU c = pop({0}), s1 = pop({0, pop({0})}), s2 = pop({0}); CMenu help; help.Attach(pop({c, s1, 0, s2})); CMenu bar; bar.CreateMenu(); bar.AppendMenu(MF_STRING, 5, L"x"); bar.AppendMenu(MF_POPUP, (UINT_PTR)help.m_hMenu, L"Help"); CMenu* saved = it->m_pHelpPopupMenu; it->m_pHelpPopupMenu = &help;
        for (HMENU x : {help.m_hMenu, bar.m_hMenu, c, s1}) for (int fl : {0x10, 0xffff, 0}) for (int id : {0, 1, 2, 3, 9, (int)(UINT_PTR)help.m_hMenu & 0xffff}) for (int pre : {0, 1}) { it->InHelp() = pre; int r = hook->OnMenuSelect(id, fl, x); printf("%s %x %d pre%d -> %d in%d %s\n", x == help.m_hMenu ? "help" : x == bar.m_hMenu ? "bar" : x == c ? "own" : "srv", fl, id > 9 ? 100 : id, pre, r, it->InHelp(), trace.c_str()); trace.clear(); }
        // no window, no menu
        it->m_pHelpPopupMenu = 0; for (int pre : {0, 1}) { it->InHelp() = pre; ICALL(hook->OnMenuSelect(1, 0x10, 0)); ICALL(hook->OnMenuSelect(1, 0x10, bar)); ICALL(hook->OnMenuSelect(1, 0, bar)); ICALL(hook->OnInitMenuPopup(&bar, 0, 0)); }
        it->InHelp() = 1; HWND w = v.wnd; v.wnd = 0; ICALL(hook->OnMenuSelect(1, 0, bar)); ICALL(hook->OnInitMenuPopup(&bar, 0, 0)); v.wnd = w; ICALL(hook->OnInitMenuPopup(0, 0, 0)); it->InHelp() = 1; VCALL(hook->OnInitMenu(0)); printf("in %d\n", it->InHelp()); it->m_pHelpPopupMenu = saved;
        SendMessage(main->m_hWnd, WM_INITMENU, (WPARAM)bar.m_hMenu, 0); printf("x\n");
    }, {0});
    Done();
}
