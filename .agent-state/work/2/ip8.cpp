#define ITEMBASE COleDocObjectItem
#define DOCITEM
#include "ipm.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; Item* it = s.item; Flush("rest");
        printf("shared %s\nframe %s helpmenu %d inhelp %d widths %ld %ld %ld\n", MenuText(v.shared).c_str(), MenuText(GetMenu(main->m_hWnd)).c_str(), it->m_pHelpPopupMenu != 0, it->InHelp(), v.widths.width[0], v.widths.width[2], v.widths.width[4]);
        if (it->m_pHelpPopupMenu) printf("help '%s'\n", MenuText(it->m_pHelpPopupMenu->m_hMenu).c_str());
        CMenu help; help.CreatePopupMenu(); help.AppendMenu(MF_STRING, 11, L"own"); CMenu sub; sub.CreatePopupMenu(); sub.AppendMenu(MF_STRING, 12, L"server"); HMENU subsub = CreatePopupMenu(); AppendMenu(subsub, MF_STRING, 13, L"deep"); sub.AppendMenu(MF_POPUP, (UINT_PTR)subsub, L"more"); help.AppendMenu(MF_POPUP, (UINT_PTR)sub.m_hMenu, L"sub"); CMenu other; other.CreatePopupMenu(); other.AppendMenu(MF_STRING, 14, L"q"); CMenu bar; bar.CreateMenu(); 
        CMenu* saved = it->m_pHelpPopupMenu;
        for (int mode = 0; mode < 3; ++mode) { it->m_pHelpPopupMenu = mode == 0 ? saved : mode == 1 ? &help : &sub; printf("--- mode %d\n", mode); it->InHelp() = FALSE;
            auto st = [&] { printf("     in %d\n", it->InHelp()); };
            for (int pre : {0, 1}) { printf(" pre %d\n", pre);
              for (CMenu* x : {&help, &sub, &other, CMenu::FromHandle(subsub)}) for (int sys : {0, 1}) { it->InHelp() = pre; printf("  menu %d sys%d: ", x == &help ? 0 : x == &sub ? 1 : x == &other ? 2 : 3, sys); ICALL(hook->OnInitMenuPopup(x, 1, sys)); st(); }
              for (HMENU x : {help.m_hMenu, sub.m_hMenu, other.m_hMenu, subsub, (HMENU)0}) for (UINT fl : {0u, (UINT)MF_POPUP, 0xffffu, (UINT)MF_SYSMENU}) { it->InHelp() = pre; printf("  select %d %x: ", x == help.m_hMenu ? 0 : x == sub.m_hMenu ? 1 : x == other.m_hMenu ? 2 : x ? 3 : 4, fl); ICALL(hook->OnMenuSelect(1, fl, x)); st(); }
              it->InHelp() = pre; VCALL(hook->OnInitMenu(&bar)); st(); if (dh) { it->InHelp() = pre; ICALL(dh->OnInitMenuPopup(&sub, 1, 0)); st(); ICALL(dh->OnMenuSelect(1, 0, sub)); st(); VCALL(dh->OnInitMenu(&bar)); st(); } }
        }
        it->m_pHelpPopupMenu = saved;
    }, {0, 1});
    Done();
}
