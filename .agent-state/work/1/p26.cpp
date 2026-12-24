#include "dock.h"
App app;
struct FrameM : CFrameWndEx { using CFrameWndEx::m_dockManager; CDockingManager* M() { return GetDockingManager(); } };
static FrameM* f; static void All(const char* t) { puts(t); for (UINT id : {0xe81bu, 0xe81cu, 0xe81du, 0xe81eu}) if (auto* s = (CDockSite*)f->GetDlgItem(id)) Dump(s, id == 0xe81b ? "T" : id == 0xe81c ? "L" : id == 0xe81d ? "R" : "B"); }
int main() { Start(); f = new FrameM; g_frame = f; f->Create(NULL, L"t", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 600, 400)); app.m_pMainWnd = f; f->EnableDocking(CBRS_ALIGN_ANY); std::vector<Bar*> b; for (int i = 0; i < 5; ++i) { auto* q = new Bar; q->Make(f, 100 + i, 80 + 20 * i, 20 + 2 * i); b.push_back(q); }
  f->DockPane(b[0]); f->DockPane(b[1], AFX_IDW_DOCKBAR_LEFT); f->DockPane(b[2]); f->DockPane(b[3], AFX_IDW_DOCKBAR_BOTTOM); f->DockPane(b[4]); f->RecalcLayout(); All("docked");
  auto* s = (CDockSite*)f->GetDlgItem(0xe81b); s->MovePane(b[4], 0, CPoint(200, -20)); f->RecalcLayout(); All("moved"); f->ShowPane(b[2], 0, 0, 0); f->RecalcLayout(); All("hidden");
  printf("save %d\n", f->M()->SaveState(L"Software\\OpenMFC dock probes\\p26", 7)); f->ShowPane(b[2], 1, 0, 0); s->MovePane(b[4], 0, CPoint(-150, 0)); f->DockPane(b[1]); f->RecalcLayout(); All("changed");
  printf("load %d\n", f->M()->LoadState(L"Software\\OpenMFC dock probes\\p26", 7)); f->M()->SetDockState(); f->RecalcLayout(); All("restored"); f->SetWindowPos(0, 0, 0, 250, 300, SWP_NOMOVE | SWP_NOZORDER); f->RecalcLayout(); All("small"); f->SetWindowPos(0, 0, 0, 700, 300, SWP_NOMOVE | SWP_NOZORDER); f->RecalcLayout(); All("large"); DONE; }
