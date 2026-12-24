#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
int main(int, char** v) { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM));
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703, 77};
  Bar b; b.Create(f); b.SetIndicators(ids, 3); b.Mv(0, 0, 200, 22); b.SetPaneWidth(0, 30); b.SetPaneText(0, L"A long text that is too long for the pane"); b.SetPaneStyle(2, SBPS_DISABLED | SBPS_POPOUT); 
  static CString last;
  auto draw = [&](const char* t) { P("** %s\n", t); vmlog = b.log = true; Meta([&](CDC* d) { for (int i = 0; i < b.m_nCount; ++i) { CString s, x; auto& p = b.Data()[i]; if (i == 1 || !strcmp(t, "plain") || !strcmp(t, "ownerdraw") || !strcmp(t, "font")) b.OnDrawPane(d, &p); } }); vmlog = b.log = false; P("hash %x\n", Hash(200, 22, [&](CDC* d) { b.DoPaint(d); })); };
  vmlog = b.log = true; Meta([&](CDC* d) { b.DoPaint(d); d->IntersectClipRect(10, 5, 20, 15); b.DoPaint(d); });
  draw("plain"); b.SetPaneBackgroundColor(1, 0x3344ff); b.SetPaneTextColor(1, 0x112233); b.SetPaneTextColor(2, 0x445566); draw("colors");
  b.SetPaneIcon(1, LoadIcon(0, IDI_APPLICATION)); draw("icon"); b.SetPaneStyle(1, SBPS_DISABLED); draw("icon disabled"); b.SetPaneText(1, 0); draw("icon no text"); { CBitmap bm; bm.CreateBitmap(20, 9, 1, 1, 0); b.SetPaneIcon(1, bm); } draw("bmp"); b.SetPaneWidth(1, 0); draw("only image"); b.SetPaneIcon(1, (HICON)0); draw("image gone"); 
  b.SetPaneWidth(1, 60); b.SetPaneText(1, L"text"); b.EnablePaneProgressBar(1, 50); b.SetPaneProgress(1, 20); draw("progress"); b.EnablePaneProgressBar(1, 50, TRUE, 0xff, 0xff00, 0xff0000); b.SetPaneProgress(1, 20); draw("progress colours"); b.EnablePaneProgressBar(1, 50, TRUE, 0xff); b.SetPaneProgress(1, 0); draw("progress 0"); b.EnablePaneProgressBar(1, 0); draw("progress total 0"); b.EnablePaneProgressBar(1, -5); draw("progress -5");
  { CBitmap bm; bm.CreateBitmap(20, 9, 1, 1, 0); b.SetPaneIcon(1, bm); } b.EnablePaneProgressBar(1, 50); draw("progress icon"); b.EnablePaneProgressBar(1, -1);
  b.SetDrawExtendedArea(); draw("ext"); b.SetPaneStyle(0, SBPS_NOBORDERS | SBPS_OWNERDRAW); draw("ownerdraw"); b.Mv(0, 0, 60, 22); draw("narrow"); b.Mv(0, 0, 200, 3); draw("low");
  { CMFCStatusBarPaneInfo pi; pi.rect = CRect(10, 3, 80, 18); pi.nID = 5; pi.lpszText = L"direct"; b.stop = false; Meta([&](CDC* d) { vmlog = true; b.OnDrawPane(d, &pi); pi.rect.right = 9; b.OnDrawPane(d, &pi); }); } Try("null", [&] { b.OnDrawPane(0, 0); }); Try("null2", [&] { CMFCStatusBarPaneInfo pi; b.OnDrawPane(0, &pi); }); Try("null3", [&] { CClientDC d(0); b.OnDrawPane(&d, 0); }); Try("dopaint", [&] { b.DoPaint(0); });
  CFont n; n.CreatePointFont(120, L"Tahoma"); b.SendMessage(WM_SETFONT, (WPARAM)n.m_hObject, 0); b.Mv(0, 0, 200, 22); draw("font"); b.ModifyStyleEx(0, WS_EX_LAYOUTRTL); draw("rtl");
  Bar z; z.Create(f); z.Mv(0, 0, 100, 20); z.log = true; Meta([&](CDC* d) { vmlog = true; z.DoPaint(d); });
  TerminateProcess(GetCurrentProcess(), 0); }
