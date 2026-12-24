#include "pc.h"
struct Def : Div { using CPaneDivider::m_bDefaultDivider; };
void App::Main() {
    SETUP
    CPaneDivider* d = new CPaneDivider(TRUE, g_frame); d->CreateEx(0, WS_CHILD | WS_VISIBLE | CPaneDivider::SS_VERT, CRect(420, 10, 424, 210), g_frame, 77, 0); m.m_pDefaultSlider = d;
    a->mn = CSize(20, 25); b->mn = CSize(30, 35); e->mn = CSize(40, 45); f->mn = CSize(50, 55); HDWP h = 0; CRect rc; CSize z;
    for (int mode = 0; mode < 2; ++mode) for (int hid = 0; hid < 4; ++hid) { d->SetAutoHideMode(mode); printf("#### mode %d hidden %d\n", mode, hid);
        for (int k = 0; k < 2; ++k) { x = Full(l, r); g_log = false; if (hid & 1) a->ShowWindow(SW_HIDE); if (hid & 2) b->ShowWindow(SW_HIDE); if (k) { s->ShowWindow(SW_HIDE); s2->ShowWindow(SW_HIDE); } Cont* c = k ? x : l;
            printf("vis %d lpe %d %d\n", c->IsVisible(), c->IsLeftPartEmpty(TRUE), c->IsRightPartEmpty(TRUE)); c->GetWindowRect(rc); printf("rect %s", R(rc).c_str()); c->GetWindowRect(rc, TRUE); printf(" %s\n", R(rc).c_str());
            c->GetMinSize(z); printf("min %d,%d", (int)z.cx, (int)z.cy); c->GetMinSizeLeft(z); printf(" L %d,%d", (int)z.cx, (int)z.cy); c->GetMinSizeRight(z); printf(" R %d,%d\n", (int)z.cx, (int)z.cy);
            z = c->CalcAvailableSpace(CSize(-500, -500), TRUE); printf("space %d,%d\n", (int)z.cx, (int)z.cy); z = c->CalcAvailableSpace(CSize(-150, -150), TRUE); printf("space %d,%d\n", (int)z.cx, (int)z.cy); g_log = true;
            c->Resize(CRect(10, 10, 460, 160), h, FALSE); Tree(c); Place(); if (hid & 1) a->ShowWindow(SW_HIDE); if (hid & 2) b->ShowWindow(SW_HIDE); c->CheckPaneDividerVisibility(); g_log = false; c->CalculateRecentSize(); Tree(c); c->Move(CPoint(20, 20)); Tree(c); g_log = true; } }
    d->SetAutoHideMode(FALSE);
}
