#include "logged.h"
Frame* H;
Man* MgrOf(Pane* p) { CPaneDivider* d = p->Def(); return d ? (Man*)((Div*)d)->m_pContainerManager : nullptr; }
void Nm(Pane* p) { auto m = MgrOf(p); if (m && !g_names.count(m)) { static int n; char b[20]; sprintf(b, "%d", ++n); g_names[m] = b; } if (auto f = p->GetParentMiniFrame()) if (!g_names.count(f)) { static int n; char b[20]; sprintf(b, "mini%d", ++n); g_names[f] = b; } }
#define T(t, p) do { Nm(p); if (MgrOf(p)) Tree(t, MgrOf(p)); else P("-- %s: no divider, parent %s %s\n", t, N(p->GetParent()), WR(p).c_str()); } while (0)
void MiniTree(const char* t, CWnd* mini) { struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; }; if (mini && mini->IsKindOf(RUNTIME_CLASS(CMultiPaneFrameWnd))) Tree(t, &((MF*)mini)->m_barContainerManager); else P("%s no multi\n", t); }
void Run() {
    CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(LM); 
    H = new Frame; H->EnableDocking(CBRS_ALIGN_ANY); H->ShowWindow(SW_SHOW); Flush();
    Pane* p[8]; const char* nm[] = {"a", "b", "c", "d", "e", "f", "g", "h"}; for (int i = 0; i < 8; i++) { p[i] = Mk(nm[i], H, 200 + i, CRect(0, 0, 120 + 10 * i, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    g_log = 2; auto [a, b, c, d, e, f, g, h] = p;
    P("= dock a left\n"); H->DockPane(a); T("a", a);
    P("= dock b to a\n"); P("%d\n", b->DockToWindow(a, CBRS_ALIGN_BOTTOM)); T("b", b);
    P("= dock c\n"); c->DockToWindow(a, CBRS_ALIGN_RIGHT); T("c", c);
    P("= attach d to c\n"); CDockablePane* tw = nullptr; tw = d->AttachToTabWnd(c, DM_SHOW, TRUE, nullptr); if (tw) g_names[tw] = "tab"; T("d", c);
    P("= hide b\n"); b->ShowPane(FALSE, FALSE, FALSE); T("b", b); P("= show b\n"); b->ShowPane(TRUE, FALSE, FALSE); T("b", b);
    P("= resize frame\n"); H->SetWindowPos(0, 0, 0, 800, 600, SWP_NOMOVE | SWP_NOZORDER); T("b", b);
    P("= float b\n"); b->FloatPane(CRect(500, 100, 700, 300), DM_SHOW); T("a", a); T("b", b); Nm(b); MiniTree("mini", b->GetParentMiniFrame());
    P("= dock e to b in mini\n"); e->DockToWindow(b, CBRS_ALIGN_RIGHT); MiniTree("mini", b->GetParentMiniFrame()); Nm(e);
    P("= mini dock recent (b)\n"); P("%d\n", b->DockToRecentPos()); T("a", a); MiniTree("mini", e->GetParentMiniFrame());
    P("= f floats, g into f, whole dock left\n"); f->FloatPane(CRect(500, 100, 700, 300), DM_SHOW); g->DockToWindow(f, CBRS_ALIGN_TOP); auto mf = (CMultiPaneFrameWnd*)f->GetParentMiniFrame(); MiniTree("mini", mf);
    struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; };
    P("= DockPaneContainer to a\n"); P("%d\n", a->DockPaneContainer(((MF*)mf)->m_barContainerManager, CBRS_ALIGN_TOP, DM_STANDARD)); T("a", a); MiniTree("mini", mf);
}
