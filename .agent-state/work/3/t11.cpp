#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Bytes(CMemFile& f) { std::vector<BYTE> b((size_t)f.GetLength()); f.SeekToBegin(); f.Read(b.data(), (UINT)b.size()); P("%d bytes\n", (int)b.size()); for (size_t i = 0; i < b.size(); i++) P("%02x%s", b[i], i % 32 == 31 ? "\n" : i % 4 == 3 ? " " : ""); P("\n"); }
void Save(Man* m, CMemFile& f) { CArchive ar(&f, CArchive::store); m->Serialize(ar); ar.Close(); }
void Load(Man* m, CMemFile& f, int pad = 1) { if (pad) { f.SeekToEnd(); for (int i = 0; i < 40; i++) { DWORD v = 0x7700 + i; f.Write(&v, 4); } } f.SeekToBegin(); CArchive ar(&f, CArchive::load); try { m->Serialize(ar); } catch (CArchiveException* e) { P("cause %d\n", e->m_cause); e->Delete(); } TR(DWORD v; ar >> v; P("next %x\n", v)); ar.Abort(); }
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div); g_log = 2;
    { Fx x = New("empty"); CMemFile f; g_log = 2; Save(x.m, f); Bytes(f); Fx y = New("load", false, F, "n"); g_log = 2; Load(y.m, f); Tree("loaded", y.m, 1); }
    { Fx x = New("one"); x.m->AddPane(x.a); CMemFile f; g_log = 2; Save(x.m, f); Bytes(f); Fx y = New("load", false, F, "n"); g_log = 2; Load(y.m, f); Tree("loaded", y.m, 1); }
    { Fx x = New("three"); Fill(x); ((Cont*)x.m->m_pRootContainer)->SetRecentPercent(37); CMemFile f; g_log = 2; Save(x.m, f); Tree("saved", x.m, 1); Bytes(f); Fx y = New("load", false, F, "n"); g_log = 2; Load(y.m, f); Tree("loaded", y.m, 1);
      P("id a %d: %d\n", x.a->GetDlgCtrlID(), y.m->m_pRootContainer->SetUpByID(x.a->GetDlgCtrlID(), y.a)); P("id b %d\n", y.m->m_pRootContainer->SetUpByID(x.b->GetDlgCtrlID(), y.b)); P("id again %d\n", y.m->m_pRootContainer->SetUpByID(x.b->GetDlgCtrlID(), y.b)); P("id other %d\n", y.m->m_pRootContainer->SetUpByID(9999, y.c)); Tree("set up", y.m, 1);
      CMemFile f2; Save(y.m, f2); Bytes(f2); y.m->ReleaseEmptyPaneContainers(); Tree("release", y.m, 1); }
    { Fx x = New("hidden, gaps"); Fill(x); x.b->CWnd::ShowWindow(SW_HIDE); x.m->OnShowPane(x.b, FALSE); x.m->RemovePaneFromPaneContainer(x.c); CMemFile f; g_log = 2; Save(x.m, f); Tree("saved", x.m, 1); Bytes(f); Fx y = New("load", true, F, "n"); g_log = 2; Load(y.m, f); Tree("loaded", y.m, 1); CMemFile f2; Save(y.m, f2); Bytes(f2); }
    { Fx x = New("load over a tree"); Fill(x); CMemFile f; Save(x.m, f); g_log = 2; Load(x.m, f); Tree("loaded", x.m, 1); }
    { Fx x = New("truncated"); Fill(x); CMemFile f; Save(x.m, f); f.SetLength(f.GetLength() - 6); Fx y = New("load", false, F, "n"); g_log = 2; Load(y.m, f, 0); Tree("loaded", y.m, 1); }
    P("#### bars\n"); F->EnableDocking(CBRS_ALIGN_ANY); struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; void PostNcDestroy() override {} }; MF& mf = *new MF; P("mini %d\n", mf.Create(L"x", WS_POPUP, CRect(300, 300, 600, 600), F)); g_names[&mf] = "mf";
    { Fx x = New("known ids", true); Fill(x); CMemFile f; Save(x.m, f); for (Pane* p : {x.a, x.b, x.c}) { p->EnableDocking(CBRS_ALIGN_ANY); F->AddPane(p); }
      for (int k = 0; k < 4; k++) { CWnd* site = k & 1 ? (CWnd*)&mf : F; bool def = k & 2; LM* m = new LM; g_names[m] = "n"; Div* d = 0; if (def) { d = new Div(TRUE, site); d->Create(WS_CHILD | WS_VISIBLE | 2, CRect(400, 0, 404, 300), site, 999); g_names[d] = "newdef"; } g_log = 2; m->Create(site, d, RUNTIME_CLASS(LC)); Load(m, f, 0); Tree(def ? "def" : "no def", m, 1); P("defs %s %s\n", N(x.a->Def()), N(x.b->Def())); P("parent %s\n", N(x.a->GetParent())); } }
}
