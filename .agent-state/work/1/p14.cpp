#include "dock.h"
#include <cstddef>
App app;
namespace X9 { struct F2 : CFrameWndEx { void RecalcLayout(BOOL n) override { L("frame RecalcLayout %d", n); In i; CFrameWndEx::RecalcLayout(n); } void AdjustDockingLayout(HDWP h) override { L("frame AdjustDockingLayout"); In i; CFrameWndEx::AdjustDockingLayout(h); } CDockingManager& M() { return m_dockManager; } }; } using X9::F2;
#define ON(...) (puts("# " #__VA_ARGS__), g_log = true, (void)(__VA_ARGS__), g_log = false)
void D(LogSite** s) { const char* n[] = {"T", "L", "B", "R"}; for (int i = 0; i < 4; ++i) if (s[i]) Dump(s[i], n[i]); }
int main() { Start(); printf("%d\n", (int)offsetof(AFX_GLOBAL_DATA, m_nAutoHideToolBarSpacing)); auto* f = new F2; g_frame = f; g_names[f] = "frame"; f->Create(NULL, L"t", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 600, 400)); app.m_pMainWnd = f;
  LogSite* s[4] = {}; DWORD al[] = {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_RIGHT}; const char* nm[] = {"T", "L", "B", "R"};
  for (int i = 0; i < 4; ++i) { AFX_DOCKSITE_INFO in; in.m_dwBarAlignment = al[i]; in.pDockBarRTC = RUNTIME_CLASS(LogSite); g_log = true; f->M().AddDockSite(in, (CDockSite**)&s[i]); g_log = false; if (s[i]) g_names[s[i]] = nm[i]; } D(s);
  Bar b[6]; for (int i = 0; i < 6; ++i) { b[i].Make(f, 100 + i, 80 + i * 10, 20 + i * 2, WS_CHILD | WS_VISIBLE | CBRS_TOP); b[i].EnableDocking(CBRS_ALIGN_ANY); }
  ON(f->DockPane(&b[0])); D(s); ON(f->DockPane(&b[1], AFX_IDW_DOCKBAR_LEFT)); D(s); ON(f->DockPane(&b[2], AFX_IDW_DOCKBAR_BOTTOM)); ON(f->DockPaneLeftOf(&b[3], &b[0])); D(s);
  ON(f->MoveWindow(0, 0, 500, 350)); D(s); ON(f->MoveWindow(0, 0, 150, 350)); D(s); ON(f->MoveWindow(0, 0, 600, 400)); D(s);
  ON(f->ShowPane(&b[0], FALSE, FALSE, FALSE)); D(s); ON(f->ShowPane(&b[3], FALSE, FALSE, FALSE)); D(s); ON(f->ShowPane(&b[3], TRUE, FALSE, FALSE)); D(s);
  ON(b[2].DestroyWindow()); D(s); ON(f->RecalcLayout(TRUE)); D(s); ON(f->DockPane(&b[4], AFX_IDW_DOCKBAR_RIGHT)); D(s); ON(b[4].UndockPane(FALSE)); D(s);
  DONE; }
