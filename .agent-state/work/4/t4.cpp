#include "tbmake.h"
static int gExt; static LRESULT CALLBACK Cnt(HWND h,UINT m,WPARAM w,LPARAM l){ if(m==TB_GETEXTENDEDSTYLE)++gExt; else if(m>=WM_USER) printf("[%s]",MsgName(m)); return CallWindowProcW(gSuper,h,m,w,l); }
int main(){ CFrameWnd*f=Init(); TB t; t.CreateEx(f); gSuper=t.m_pfnSuper; t.m_pfnSuper=Cnt;
 { auto d=Make("bbDbCb"); t.CalcSize(d.data(),6); printf("calc %d\n",gExt); gExt=0; t.WrapToolBar(d.data(),6,60); printf("wrap %d\n",gExt); gExt=0; }
 for(const char*s:{"ssbb","bbbbbbb","bbbbbbssbb","bbbsbbsbbbsb","bbs","CbcScHS","sbbbbs"}) for(int v=0;v<2;++v) { std::string p; for(int w=0;w<250;w++){ auto d=Make(s); gExt=0; t.SizeToolBar(d.data(),d.size(),w,v); int e=gExt; CSize z=t.CalcSize(d.data(),d.size()); std::string q; for(auto&b:d)q+=(b.fsState&TBSTATE_WRAP?'|':'.'); q+=" "+std::to_string(z.cx)+" "+std::to_string(z.cy)+" calls "+std::to_string(e); if(q!=p) printf("%-9s v%d %d: %s\n",s,v,w,q.c_str()); p=q; } }
 END; }
