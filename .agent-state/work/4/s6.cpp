#include "sb.h"
#include "pix.h"
static LRESULT CALLBACK L2(HWND h,UINT m,WPARAM w,LPARAM l){ if(m==SB_SETTEXTW)printf("set %llx '%ls'\n",(long long)w,l?(wchar_t*)l:L"(null)"); return CallWindowProcW(gS2,h,m,w,l); }
struct D:SB{ void DrawItem(LPDRAWITEMSTRUCT d) override { printf("draw %d '%ls'\n",d->itemID,d->itemData?(wchar_t*)d->itemData:L"(null)"); } };
int main(){ CFrameWnd*f=Init(); f->ShowWindow(SW_SHOW); D s; s.Create(f); UINT ids[]={0,ID_INDICATOR_CAPS,ID_INDICATOR_NUM}; s.SetIndicators(ids,3); f->RecalcLayout(); Pump(); s.Hook(); s.m_pfnSuper=L2;
 for(UINT st:std::vector<UINT>{0x30105,SBPS_OWNERDRAW,SBPS_OWNERDRAW|SBPS_DISABLED,SBPS_OWNERDRAW|SBPS_POPOUT,0xffffffff,0x10000,0x20000,0x80,0x8000}){ printf("- %x\n",st); s.SetPaneStyle(1,st); s.SetPaneText(1,L"new"); s.SetPaneText(1,L"other"); s.Invalidate(); Pump(); }
 s.DestroyWindow(); END; }
