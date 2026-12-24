#include "vm.h"
CWinApp app;
struct Frame : CFrameWndEx { void X() {} };
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0);
  CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 77};
  { Bar b; b.log = true; Try("noparent", [&] { P("%d\n", b.Create(0)); }); b.Dump("noparent"); }
  for (DWORD ctl : {0ul}) for (DWORD st : {(DWORD)(WS_CHILD | WS_VISIBLE | CBRS_BOTTOM), (DWORD)(WS_CHILD | WS_VISIBLE | CBRS_TOP), (DWORD)WS_CHILD, (DWORD)(WS_CHILD | CBRS_BOTTOM | CBRS_TOOLTIPS | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | WS_BORDER | WS_CLIPSIBLINGS), 0ul}) {
    Bar b; b.log = true; P("---- ctl %lx st %lx\n", ctl, st); BOOL r = 0; Try("create", [&] { r = b.CreateEx(f, ctl, st, 0x1234); }); if (!r) b.Dump("fail"); P("= %d\n", r); if (!r) continue;
    b.Dump("made"); CRect w; b.GetWindowRect(w); f->ScreenToClient(w); CRect c; b.GetClientRect(c); PR("win", w); PR("cl", c);
    P("style %lx ex %lx cls %lx id %x bar %lx ctl %lx pane %lx dlg %d tip %d\n", b.GetStyle(), b.GetExStyle(), GetClassLong(b, GCL_STYLE), b.GetDlgCtrlID(), b.m_dwStyle, b.m_dwControlBarStyle, b.CBasePane::GetPaneStyle(), b.m_bIsDlgControl, (b.m_nFlags & WF_TOOLTIPS) != 0);
    wchar_t cn[200]; GetClassName(b, cn, 200); P("class %.30ls brush %d\n", cn, (int)GetClassLongPtr(b, GCLP_HBRBACKGROUND)); P("cursor %d class afx %d\n", GetClassLongPtr(b, GCLP_HCURSOR) == (LONG_PTR)LoadCursor(0, IDC_ARROW), wcsncmp(cn, L"Afx", 3) == 0);
    P("font %d\n", b.GetFont() ? b.GetFont()->GetSafeHandle() == afxGlobalData.fontRegular.GetSafeHandle() : -1);
    P("si %d\n", b.SetIndicators(ids, 4)); b.Dump("ind"); b.GetClientRect(c); PR("cl", c);
    b.Mv(0, 100, 300, 20); b.Dump("moved"); b.Mv(0, 100, 30, 5); b.Dump("tiny"); b.DestroyWindow(); b.Dump("destroyed"); }
  { Bar b; b.log = true; P("Create %d\n", b.Create(f)); P("style %lx pane %lx ctl %lx id %x\n", b.GetStyle(), b.CBasePane::GetPaneStyle(), b.m_dwControlBarStyle, b.GetDlgCtrlID()); b.Dump("c"); P("again %d\n", b.SetIndicators(ids, 0)); b.Dump("again");
    P("extd %d\n", 0); CRect r(1,2,3,4); P("%d\n", b.GetExtendedArea(r)); b.SetIndicators(ids, 4); b.Mv(0, 0, 300, 30); for (DWORD z : {(DWORD)WS_MAXIMIZE, 0ul}) { f->ModifyStyle(WS_MAXIMIZE, z); b.Mv(0, 0, 300 + (int)(z != 0), 30); b.Dump("max"); } b.SetDrawExtendedArea(); b.SendMessage(WM_SIZE); b.Dump("ext"); CRect e; P("%d\n", b.GetExtendedArea(e)); PR("e", e); for (int i = 0; i < 4; ++i) { b.SetPaneStyle(i, SBPS_NOBORDERS); P("%d %d\n", i, b.GetExtendedArea(e)); PR("e", e);} b.DestroyWindow(); }
  TerminateProcess(GetCurrentProcess(), 0); }
