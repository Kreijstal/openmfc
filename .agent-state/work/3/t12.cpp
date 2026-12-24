#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Bytes(CMemFile& f) { std::vector<BYTE> b((size_t)f.GetLength()); f.SeekToBegin(); f.Read(b.data(), (UINT)b.size()); P("%d bytes\n", (int)b.size()); for (size_t i = 0; i < b.size(); i++) P("%02x%s", b[i], i % 32 == 31 ? "\n" : i % 4 == 3 ? " " : ""); P("\n"); }
void Save(Man* m, CMemFile& f) { CArchive ar(&f, CArchive::store); m->Serialize(ar); ar.Close(); }
void Load(Man* m, CMemFile& f, int pad = 1) { if (pad) { f.SeekToEnd(); for (int i = 0; i < 40; i++) { DWORD v = 0x7700 + i; f.Write(&v, 4); } } f.SeekToBegin(); CArchive ar(&f, CArchive::load); try { m->Serialize(ar); } catch (CArchiveException* e) { P("cause %d\n", e->m_cause); e->Delete(); } TR(DWORD v; ar >> v; P("next %x\n", v)); ar.Abort(); }
Man* MgrOf(Pane* p) { CPaneDivider* d = p->Def(); return d ? (Man*)((Div*)d)->m_pContainerManager : nullptr; }
void Run() {
    CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(LM); g_log = 0; F = new Frame; F->EnableDocking(CBRS_ALIGN_ANY); F->ShowWindow(SW_SHOW); Flush();
    struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; void PostNcDestroy() override {} }; MF& mf = *new MF; P("mini %d\n", mf.Create(L"x", WS_POPUP, CRect(300, 300, 600, 600), F)); g_names[&mf] = "mf";
    Pane* p[6]; const char* nm[] = {"a", "b", "c", "d", "e", "f"}; for (int i = 0; i < 6; i++) { p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 120 + 10 * i, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    auto [a, b, c, d, e, f] = p; F->DockPane(a); b->DockToWindow(a, CBRS_ALIGN_BOTTOM); c->DockToWindow(a, CBRS_ALIGN_RIGHT); CDockablePane* tw = d->AttachToTabWnd(c, DM_SHOW, TRUE, nullptr); g_names[tw] = "tab"; P("tab id %d\n", tw->GetDlgCtrlID());
    Man* m = MgrOf(a); Tree("real", m, 1); CMemFile fl; g_log = 2; Save(m, fl); Bytes(fl); P("find tabbed 202: %s, 203: %s 0 %s %d\n", N(m->FindTabbedPane(202)), N(m->FindTabbedPane(203)), N(m->FindTabbedPane(0)), N(m->FindTabbedPane(200))[0]);
    { LM* n = new LM; g_names[n] = "n"; n->Create(&mf, nullptr, RUNTIME_CLASS(LC)); Load(n, fl, 0); Tree("loaded", n, 1); P("find tabbed 202: %s, 203: %s\n", N(n->FindTabbedPane(202)), N(n->FindTabbedPane(203))); 
      n->ReleaseEmptyPaneContainers(); Tree("rel", n, 1); }
    // ids the tree does not contain, twice, tab ids
    { LM* n = new LM; g_names[n] = "n"; n->Create(&mf, nullptr, RUNTIME_CLASS(LC)); CMemFile q; DWORD v[] = {200, 0, 0, 0, 0, 4, 200, 201, 200, 202}; q.Write(v, sizeof v); Load(n, q, 0); Tree("odd ids", n, 1); }
}
