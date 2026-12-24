#include "tbmake.h"
static std::vector<TBBUTTON> d; static bool on;
static LRESULT CALLBACK Cnt(HWND h,UINT m,WPARAM w,LPARAM l){ if(on&&m==TB_GETEXTENDEDSTYLE){ putchar(' '); for(auto&b:d)putchar(b.fsState&TBSTATE_WRAP?'|':'.'); } return CallWindowProcW(gSuper,h,m,w,l); }
int main(){ CFrameWnd*f=Init(); TB t; t.CreateEx(f); gSuper=t.m_pfnSuper; t.m_pfnSuper=Cnt;
 for(const char*s:{"ssbb","bbcbbcbb","bbccbbsb"}) for(int w:{0,30,50,75,100,120,130,170,900}){ d=Make(s); printf("%.8s %d:",s,w); on=true; t.SizeToolBar(d.data(),d.size(),w,0); on=false; printf(" => ");for(auto&b:d)putchar(b.fsState&TBSTATE_WRAP?'|':'.'); CSize z=t.CalcSize(d.data(),d.size()); printf(" %d %d\n",z.cx,z.cy); }
 END; }
