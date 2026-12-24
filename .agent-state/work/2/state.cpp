#include "sb.h"
CWinApp app;
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0);
  Bar b; b.log = true; b.Dump("ctor");
  P("borders %d %d %d %d gap %d style %lx ctl %lx\n", b.m_cxLeftBorder, b.m_cyTopBorder, b.m_cxRightBorder, b.m_cyBottomBorder, b.m_cxDefaultGap, b.m_dwStyle, b.m_dwControlBarStyle);
  P("font %d\n", b.GetCurrentFont() == (HFONT)afxGlobalData.fontRegular.GetSafeHandle());
  UINT ids[] = {0, 0xE701, 0xE702, 77, 0};
  Try("empty", [&] { P("si0 %d\n", b.SetIndicators(ids, 0)); }); b.Dump("si0");
  Try("nullids", [&] { P("si %d\n", b.SetIndicators(0, 2)); }); b.Dump("null");
  Try("neg", [&] { P("si %d\n", b.SetIndicators(ids, -1)); }); b.Dump("neg");
  Try("4", [&] { P("si %d\n", b.SetIndicators(ids, 5)); }); b.Dump("4");
  Try("2", [&] { P("si %d\n", b.SetIndicators(ids, 2)); }); b.Dump("2");
  for (int i : {0, 1, 2}) {
    char t[20]; sprintf(t, "#%d ", i); P("index %d\n", i);
#define T(n, ...) Try(n, [&] { __VA_ARGS__; })
    T("id", P("id %x\n", b.GetItemID(i)));
    T("rect", CRect r(1, 2, 3, 4); b.GetItemRect(i, &r); PR("rect", r));
    T("rect0", b.GetItemRect(i, 0));
    T("text", P("[%ls]\n", b.GetPaneText(i).GetString()));
    T("text2", CString s = L"old"; b.GetPaneText(i, s); P("[%ls]\n", s.GetString()));
    T("info", UINT a = 9, c = 9; int w = 9; b.GetPaneInfo(i, a, c, w); P("info %x %x %d\n", a, c, w));
    T("style", P("st %x\n", b.GetPaneStyle(i)));
    T("tip", P("tip [%ls]\n", b.GetTipText(i).GetString()));
    T("width", P("w %d\n", b.GetPaneWidth(i)));
    T("prog", P("pr %ld\n", b.GetPaneProgress(i)));
    T("setinfo", b.SetPaneInfo(i, 5, SBPS_POPOUT, 33); b.Dump("setinfo"));
    T("setinfo-", b.SetPaneInfo(i, 5, SBPS_STRETCH, -7); b.Dump("setinfo-"));
    T("setstyle", b.SetPaneStyle(i, SBPS_NOBORDERS | SBPS_DISABLED); b.Dump("setstyle"));
    T("setstyle0", b.SetPaneStyle(i, 0xffffffff); b.Dump("setstyle0"));
    T("settip", b.SetTipText(i, L"tip"); b.SetTipText(i, L"tipp"); b.Dump("settip"));
    T("settip0", b.SetTipText(i, 0); b.Dump("settip0"));
    T("settipe", b.SetTipText(i, L""); b.Dump("settipe"));
    T("settext", P("%d\n", b.SetPaneText(i, L"a")); P("%d\n", b.SetPaneText(i, L"a")); P("%d\n", b.SetPaneText(i, L"abc", FALSE)); b.Dump("settext"));
    T("settext0", P("%d\n", b.SetPaneText(i, 0)); P("%d\n", b.SetPaneText(i, 0)); b.Dump("settext0"));
    T("settexte", P("%d\n", b.SetPaneText(i, L"")); b.Dump("settexte"));
    T("setwidth", b.SetPaneWidth(i, 55); b.Dump("setwidth"));
    T("setwidth-", b.SetPaneWidth(i, -55); b.Dump("setwidth-"));
    T("tc", b.SetPaneTextColor(i, 0x123456); b.Dump("tc"));
    T("bc", b.SetPaneBackgroundColor(i, 0x654321); b.Dump("bc"));
    T("prb", b.EnablePaneProgressBar(i, 200, TRUE, 1, 2, 3); b.Dump("prb"));
    for (long v : {50L, 500L, -3L, 200L}) T("prs", b.SetPaneProgress(i, v); P("pr %ld\n", b.GetPaneProgress(i)));
    T("prb2", b.EnablePaneProgressBar(i, 10, FALSE); b.Dump("prb2"));
    T("prb3", b.EnablePaneProgressBar(i, 0); b.SetPaneProgress(i, 5); b.Dump("prb3"));
    T("prb-", b.EnablePaneProgressBar(i, -1); b.Dump("prb-"));
    for (long v : {50L, -3L}) T("prs-", b.SetPaneProgress(i, v); P("pr- %ld\n", b.GetPaneProgress(i)));
    T("prb-5", b.EnablePaneProgressBar(i, -5, 7); b.Dump("prb-5"));
    T("ic", b.SetPaneIcon(i, (HICON)LoadIcon(0, IDI_APPLICATION)); b.Dump("ic"));
    T("ic0", b.SetPaneIcon(i, (HICON)0); b.Dump("ic0"));
    T("ibad", b.SetPaneIcon(i, (HICON)0x1234567); b.Dump("ibad"));
    T("bm", HBITMAP h = CreateBitmap(20, 9, 1, 1, 0); b.SetPaneIcon(i, h); b.Dump("bm"); P("alive %d\n", GetObjectType(h) != 0));
    T("bm0", b.SetPaneIcon(i, (HBITMAP)0); b.Dump("bm0"));
    T("bmbad", b.SetPaneIcon(i, (HBITMAP)0x1234567); b.Dump("bmbad"));
    T("an", HIMAGELIST l = ImageList_Create(12, 10, ILC_COLOR32, 3, 1); HBITMAP h = CreateBitmap(36, 10, 1, 32, 0); ImageList_Add(l, h, 0); b.SetPaneAnimation(i, l); b.Dump("an"); P("own %d\n", b.m_nCount > i && i >= 0 && b.Data()[i].hImage == l); b.SetPaneAnimation(i, l, 100); b.Dump("an again");int cx = 0, cy = 0; b.SetPaneAnimation(i, 0); P("alive %d\n", ImageList_GetIconSize(l, &cx, &cy)); b.Dump("an0"));
    T("inv", b.InvalidatePaneContent(i));
    T("dbl", b.EnablePaneDoubleClick(i); b.Dump("dbl"));
  }
  for (UINT id : {0u, 5u, 0xE701u, 99u}) P("cti %x %d\n", id, b.CommandToIndex(id));
  T("calc", CSize s = b.CalcFixedLayout(1, 1); s = b.CalcFixedLayout(0, 0));
  T("ext", CRect r(1, 2, 3, 4); P("%d\n", b.GetExtendedArea(r)); PR("ext", r); b.SetDrawExtendedArea(); P("%d\n", b.GetExtendedArea(r)); PR("ext", r));
  T("hit", P("hit %d\n", b.HitTest(CPoint(0, 0)) != 0));
  T("si", P("si %d\n", b.SetIndicators(ids, 0)); b.Dump("si0"));
  { Bar c; for (int i : {0}) { T("e", P("id %x\n", c.GetItemID(i))); T("cti", P("%d\n", c.CommandToIndex(0))); T("set", P("%d\n", c.SetPaneText(0, L"x"))); T("hit", P("hit %d\n", c.HitTest(CPoint(0, 0)) != 0)); T("calc", c.CalcFixedLayout(0, 1)); } }
  TerminateProcess(GetCurrentProcess(), 0); }
