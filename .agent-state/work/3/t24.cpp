#define LOGL 0
#include "logged.h"
unsigned g_s = 7; int rnd(int n) { g_s = g_s * 1103515245 + 12345; return (int)((g_s >> 8) % (unsigned)n); }
void Run() {
    F = new Frame(1200, 900); F->ShowWindow(SW_SHOW);
    Pane* p[7]; const char* nm[] = {"a", "b", "c", "d", "e", "f", "g"}; for (int i = 0; i < 7; i++) p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 100, 100));
    DWORD A[] = {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM};
    for (int seed = 26; seed <= 110; seed++) { g_s = seed * 977 + 5; Man* m = new Man; m->Create(F, nullptr); for (auto q : p) { q->CWnd::ShowWindow(SW_SHOW); q->CWnd::MoveWindow(0, 0, 400, 400); } P("seed %d\n", seed); std::map<Pane*, CPaneContainer*> held;
        for (int step = 0; step < 40; step++) { Pane *q = p[rnd(7)], *t = p[rnd(7)]; BOOL l; bool in = m->m_lstControlBars.Find(q) != nullptr; int op = rnd(9), r = -1;
            switch (op) {
            case 0: case 1: case 2: if (!in) { if (m->IsEmpty()) { m->AddPane(q); r = 9; } else r = m->InsertPane(q, t, A[rnd(4)]); } break;
            case 3: if (in && !held[q]) { if (rnd(2)) { held[q] = m->Man::FindPaneContainer(q, l); held[q]->AddRef(); } r = m->RemovePaneFromPaneContainer(q); } break;
            case 4: if (in) { bool v = rnd(2); q->CWnd::ShowWindow(v ? SW_SHOW : SW_HIDE); r = m->OnShowPane(q, v); } break;
            case 5: m->ReleaseEmptyPaneContainers(); r = 8; break;
            case 6: if (held[q]) { r = held[q]->Release(); held[q] = nullptr; } break;
            case 7: if (in && m->m_lstControlBars.Find(t) == nullptr) r = m->ReplacePane(q, t); break;
            case 8: if (rnd(3) == 0) { CMemFile f; { CArchive ar(&f, CArchive::store); m->Serialize(ar); } r = 0; f.SeekToBegin(); DWORD v; while (f.Read(&v, 4) == 4) r = 0; } break; }
            if (r == -1) continue;
            std::string s; for (POSITION k = m->m_lstControlBars.GetHeadPosition(); k;) s += N(m->m_lstControlBars.GetNext(k)); CObList a, b; m->AddPanesToList(&a, &b);
            P("%d %s%s r%d list %s tree %s nodes %d refs %d vis %d sl %d/%d first %s root %d\n", op, N(q), N(t), r, s.c_str(), CN(m->m_pRootContainer).c_str(), m->GetNodeCount(), m->GetTotalRefCount(), m->GetVisiblePaneCount(), (int)m->m_lstSliders.GetCount(), (int)b.GetCount(), N(m->GetFirstVisiblePane()), m->IsRootPaneContainerVisible()); }
        m->HideAll(); for (auto& h : held) if (h.second) h.second->Release(); delete m; }
}
