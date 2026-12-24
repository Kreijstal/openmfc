#include "od.h"
AppT app;
struct V : CView { DECLARE_DYNCREATE(V) void OnDraw(CDC*) override {} };
IMPLEMENT_DYNCREATE(V, CView)
int asked = 0; struct D : CDocument { bool quiet = false; D() { m_bAutoDelete = FALSE; } ~D() {  } using CDocument::m_bEmbedded; BOOL SaveModified() override { ++asked; return TRUE; } void OnCloseDocument() override {  CDocument::OnCloseDocument(); } void OnFinalRelease() override { printf("  Final\n"); CDocument::OnFinalRelease(); } void DeleteContents() override {  } void PreCloseFrame(CFrameWnd*) override {  } void Serialize(CArchive& ar) override { printf("  Serialize doc%d flat%d %s\n", ar.m_pDocument == this, ar.m_bForceFlat, CStringA(ar.GetFile()->GetRuntimeClass()->m_lpszClassName).GetString()); char b[4]; printf("  read %d\n", ar.Read(b, 4)); } };
CFrameWnd* Frame(D& d, int views, DWORD style = WS_OVERLAPPEDWINDOW, CWnd* parent = nullptr) { auto* f = new CFrameWnd; f->Create(nullptr, L"frame", style, CRect(0, 0, 300, 200), parent); CCreateContext c; c.m_pCurrentDoc = &d; c.m_pNewViewClass = RUNTIME_CLASS(V); for (int i = 0; i < views; ++i) { auto* v = f->CreateView(&c, AFX_IDW_PANE_FIRST + i); if (!i) f->SetActiveView((CView*)v); } return f; }
int main() { Start(app);
  for (int vw = 1; vw < 2; ++vw) for (int frames = 2; frames <= 3; ++frames) for (int vis = 0; vis < (1 << frames); ++vis) { D d; std::vector<CFrameWnd*> f; for (int i = 0; i < frames; ++i) { f.push_back(Frame(d, vw)); if (vis >> i & 1) f[i]->ShowWindow(SW_SHOWNA); }  d.CDocument::UpdateFrameCounts();  printf("views%d frames%d vis%x:", vw, frames, vis); for (int k = 0; k <= frames; ++k) { asked = 0; d.CanCloseFrame(k < frames ? f[k] : nullptr); printf(" %d", asked); } printf("\n"); d.quiet = true; d.OnCloseDocument(); }
  Stop(); }
