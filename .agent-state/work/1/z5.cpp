#include "pc.h"
#ifndef SEED
#define SEED 9
#endif
static unsigned g_seed; static int Rn(int n) { g_seed = g_seed * 1103515245 + 12345; return int((g_seed >> 16) & 0x7fff) % n; }
void App::Main() {
    g_names[g_frame] = "FRAME"; Mgr& m = *MakeMgr("M"); CPaneDivider* def = new CPaneDivider(TRUE, g_frame); def->CreateEx(0, WS_CHILD | CPaneDivider::SS_VERT, CRect(820, 10, 824, 210), g_frame, 77, 0); m.m_pDefaultSlider = def;
    std::vector<Pane*> panes; std::vector<Div*> divs; static char nm[40][8];
    for (int i = 0; i < 8; ++i) { sprintf(nm[i], "P%d", i); panes.push_back(MakePane(nm[i], 100 + i, CRect(0, 0, 50, 50))); }
    for (int i = 0; i < 16; ++i) { sprintf(nm[i + 10], "D%d", i); divs.push_back(MakeDiv(nm[i + 10], 200 + i, CRect(0, 0, 4, 50), i & 1 ? CPaneDivider::SS_HORZ : CPaneDivider::SS_VERT)); }
    for (int it = 0; it < 700; ++it) {
        g_seed = SEED * 100000 + it * 7919; Rn(5); g_log = false; size_t np = 0; int nd[2] = { 0, 1 }, nc = 0; std::vector<Cont*> all; bool shown = Rn(3) != 0;
        auto Build = [&](auto& self, int depth, CRect rc) -> Cont* {
            bool hz = Rn(2) != 0; Div* d = 0; int side = 2 + Rn(3) % 3; if (nd[hz] < 16) { d = divs[nd[hz]]; nd[hz] += 2; }
            sprintf(nm[27 + nc], "C%d", nc); Cont* c = MakeCont(nm[27 + nc++], &m, 0, 0, d); all.push_back(c); int th = d ? (Rn(3) ? 4 : Rn(10)) : 0;
            int len = hz ? rc.Height() : rc.Width(), cut = len > th + 2 ? 1 + Rn(len - th - 1) : 1; CRect a = rc, b = rc, s = rc; if (hz) { a.bottom = a.top + cut; s.top = a.bottom; s.bottom = b.top = s.top + th; } else { a.right = a.left + cut; s.left = a.right; s.right = b.left = s.left + th; }
            if (d) { d->m_nWidth = th; ::SetWindowPos(d->m_hWnd, 0, s.left, s.top, s.Width(), s.Height(), SWP_NOZORDER | (Rn(shown ? 12 : 4) ? SWP_SHOWWINDOW : SWP_HIDEWINDOW)); }
            for (int k = 0; k < 2; ++k) { CRect q = k ? b : a; int what = Rn(9); if (what < 3 && depth < 2 && nc < 7) c->SetPaneContainer(self(self, depth + 1, q), !k); else if (what < 8 && np < 8) { Pane* p = panes[np++]; p->mn = CSize(Rn(2) ? 1 : Rn(120), Rn(2) ? 1 : Rn(120)); p->m_nLastPercent = Rn(100); ::SetWindowPos(p->m_hWnd, 0, q.left, q.top, q.Width(), q.Height(), SWP_NOZORDER | (Rn(shown ? 12 : 3) ? SWP_SHOWWINDOW : SWP_HIDEWINDOW)); c->SetPane(p, !k); } }
            return c; };
        def->SetAutoHideMode(Rn(6) == 0); CPaneContainer::m_bMaintainPercentage = Rn(6) == 0; CPaneContainer::m_bRetainInternalSliderPosition = Rn(6) == 0;
        Cont* root = MakeCont("ROOT", &m, 0, 0, 0); m.m_pRootContainer = root; Cont* top = Build(Build, 0, CRect(20 + Rn(50), 20 + Rn(50), 200 + Rn(500), 200 + Rn(400))); root->SetPaneContainer(top, TRUE);
        Cont* c = all[Rn((int)all.size())]; int op = 9 + Rn(7), n = Rn(2) ? Rn(60) - 30 : Rn(600) - 300, f = Rn(8); HDWP h = 0; Pane* p = panes[Rn(8)]; CRect rc; CSize z;
        CRect big(Rn(60), Rn(60), 60 + Rn(700), 60 + Rn(600)); bool defer = Rn(2); if (defer) h = ::BeginDeferWindowPos(8);
        printf("#### %d op %d on %s n %d f %d big %s p %s auto %d m %d r %d\n", it, op, N(c), n, f, R0(big).c_str(), N(p), def->IsAutoHideMode(), CPaneContainer::m_bMaintainPercentage, CPaneContainer::m_bRetainInternalSliderPosition);
        Rn(4); puts("before"); Tree(top); puts("after");
        TRY(c->GetWindowRect(rc, f & 1); c->GetMinSize(z); printf("%s %d,%d", R(rc).c_str(), (int)z.cx, (int)z.cy)); TRY(c->GetMinSizeLeft(z); printf("%d,%d", (int)z.cx, (int)z.cy); c->GetMinSizeRight(z); printf(" %d,%d\n", (int)z.cx, (int)z.cy));
        TRY(z = c->CalcAvailableSpace(CSize(n, -n * 2), f & 1); printf("space %d,%d vis %d %d %d %d e %d %d %d n %d\n", (int)z.cx, (int)z.cy, c->IsVisible(), c->IsLeftPartEmpty(TRUE), c->IsRightPartEmpty(TRUE), c->IsPaneDividerHorz(), c->IsEmpty(), c->IsLeftPartEmpty(), c->IsRightPartEmpty(), c->GetNodeCount()));
        if (c->m_pSlider) TRY(printf("ps %d %d\n", c->CalcAvailablePaneSpace(n, c->m_pBarLeftTop, c->m_pLeftContainer, f & 1), c->CalcAvailablePaneSpace(n, c->m_pBarRightBottom, c->m_pRightContainer, f & 1)));
        #define OP(k, ...) if (op == k) { TRY(__VA_ARGS__); }
        OP(0, c->Resize(big, h)) OP(1, c->Resize(big, h, TRUE)) OP(2, c->Move(big.TopLeft())) OP(3, printf("%d\n", c->StretchPaneContainer(n, f & 1, (f >> 1) & 1, f >> 2, h))) OP(4, printf("%d\n", c->StretchPaneContainer(n, f & 1, (f >> 1) & 1, f >> 2, h)))
        OP(5, printf("%d\n", c->m_pSlider ? c->OnMoveInternalPaneDivider(n, h) : 0)) OP(6, c->ResizePartOfPaneContainer(n, f & 1, h)) OP(7, c->CalculateRecentSize()) OP(8, c->CheckPaneDividerVisibility())
        Pane* fr = 0; if (np < 8) fr = panes[7]; if (fr) ::SetWindowPos(fr->m_hWnd, 0, 700, 500, 40, 50, SWP_NOZORDER | SWP_SHOWWINDOW);
        OP(9, if (fr) printf("%s\n", N(c->AddPane(fr)))) OP(10, if (fr) printf("%s\n", N(root->AddPane(fr)))) OP(11, top->RemovePane(p)) OP(12, top->RemovePane(p)) OP(13, c->OnShowPane(p, FALSE)) OP(14, top->OnShowPane(p, f & 1)) OP(15, top->RemovePane(p); top->CheckPaneDividerVisibility(); top->Resize(big, h))
        if (h) ::EndDeferWindowPos(h);
        Tree(root);
        for (Div* d : divs) if (!::IsWindow(d->m_hWnd)) { puts("divider gone"); return; }
    }
}
