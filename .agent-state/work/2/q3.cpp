#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703}; Bar b; b.Create(f); b.SetIndicators(ids, 1);
  auto fl = (DWORD(WINAPI*)(HIMAGELIST))GetProcAddress(GetModuleHandle(L"comctl32"), "ImageList_GetFlags"); 
  auto info = [&](const char* t, HIMAGELIST l) { IMAGEINFO ii = {}; ImageList_GetImageInfo(l, 0, &ii); BITMAP q = {}, m = {}; GetObject(ii.hbmImage, sizeof q, &q); GetObject(ii.hbmMask, sizeof m, &m); P("%s: %d bpp %dx%d bits %d mask %d %dx%d flags %lx bk %lx n %d\n", t, q.bmBitsPixel, q.bmWidth, q.bmHeight, q.bmBits != 0, ii.hbmMask != 0, m.bmWidth, m.bmHeight, fl ? fl(l) : 0xdead, ImageList_GetBkColor(l), ImageList_GetImageCount(l)); };
  b.SetPaneIcon(0, LoadIcon(0, IDI_APPLICATION)); info("icon", b.Data()[0].hImage); CBitmap bm; bm.CreateBitmap(9, 7, 1, 1, 0); b.SetPaneIcon(0, bm); info("bmp", b.Data()[0].hImage); 
  for (UINT flg : {(UINT)ILC_COLOR32, (UINT)(ILC_COLOR32 | ILC_MASK), (UINT)(ILC_COLOR24 | ILC_MASK), (UINT)ILC_COLOR8, (UINT)ILC_COLORDDB, 0u, (UINT)ILC_MASK, (UINT)ILC_COLOR16}) for (COLORREF bk : {CLR_NONE, (COLORREF)0xff}) { char t[40]; HIMAGELIST l = ImageList_Create(9, 7, flg, 5, 3); CBitmap c; c.CreateBitmap(18, 7, 1, 32, 0); ImageList_Add(l, c, 0); ImageList_SetBkColor(l, bk); sprintf(t, "src %x", flg); info(t, l); b.SetPaneAnimation(0, l); info(" copy", b.Data()[0].hImage); }
  for (UINT flg : {0u, (UINT)ILC_MASK, (UINT)(ILC_COLORDDB | ILC_MASK), (UINT)(ILC_COLOR32 | ILC_MASK), (UINT)(ILC_COLOR24 | ILC_MASK)}) { HIMAGELIST l = ImageList_Create(32, 32, flg, 1, 0); ImageList_AddIcon(l, LoadIcon(0, IDI_APPLICATION)); info("mine", l); }
  TerminateProcess(GetCurrentProcess(), 0); }
