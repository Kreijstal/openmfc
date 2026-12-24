#include "tb.h"
#undef MsgName
static const char* SM(UINT m){
#define N(x) case x: return #x;
switch(m){N(SB_SETTEXTW)N(SB_SETTEXTA)N(SB_GETTEXTW)N(SB_GETTEXTLENGTHW)N(SB_SETPARTS)N(SB_GETPARTS)N(SB_GETBORDERS)N(SB_SETMINHEIGHT)N(SB_SIMPLE)N(SB_GETRECT)N(SB_ISSIMPLE)}
#undef N
return MsgName(m);}
static WNDPROC gS2;
static LRESULT CALLBACK SbLog(HWND h,UINT m,WPARAM w,LPARAM l){ if(m==SB_SETTEXTW)P("SB_SETTEXTW part %x flags %x '%ls'",(int)w&0xff,(int)w&~0xff,(w&SBT_OWNERDRAW)||!l?L"(null)":(wchar_t*)l); else if(m==SB_SETPARTS){ gLog?printf("%*sSB_SETPARTS %d:",gDepth*2,"",(int)w):0; if(gLog){for(int i=0;i<(int)w;++i)printf(" %d",((int*)l)[i]);puts("");} } else if(m==WM_SETTEXT)P("WM_SETTEXT '%ls'",l?(wchar_t*)l:L"(null)"); else if(m==SB_GETRECT||m==SB_GETBORDERS)P("%s %d",SM(m),(int)w); else if(m>=WM_USER&&m<0x500)P("%s %llx %llx",SM(m),(long long)w,(long long)l); else Args(m,w,l);
 gDepth++; LRESULT r=CallWindowProcW(gS2,h,m,w,l); gDepth--; if(m>=WM_USER)P("-> %lld",(long long)r); return r; }
struct SB:CStatusBar{ using CWnd::m_pfnSuper; using CStatusBar::m_nMinHeight; using CStatusBar::UpdateAllPanes; using CStatusBar::OnSetText;
 void Hook(){ if(m_pfnSuper==SbLog)return; gS2=m_pfnSuper; m_pfnSuper=SbLog; }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(gLog&&m==WM_NCCREATE)Hook(); P("> %s",SM(m)); gDepth++; LRESULT r=CStatusBar::WindowProc(m,w,l); gDepth--; return r; }
 CSize CalcFixedLayout(BOOL a,BOOL b) override { P("CalcFixedLayout %d %d",a,b); gDepth++; CSize s=CStatusBar::CalcFixedLayout(a,b); gDepth--; P("= %d %d",s.cx,s.cy); return s; }
 void CalcInsideRect(CRect&r,BOOL h) const override { P("CalcInsideRect %d %d %d %d h%d",r.left,r.top,r.right,r.bottom,h); gDepth++; CStatusBar::CalcInsideRect(r,h); gDepth--; P("= %d %d %d %d",r.left,r.top,r.right,r.bottom); }
 void DoPaint(CDC*d) override {P("DoPaint");CStatusBar::DoPaint(d);} void DrawBorders(CDC*d,CRect&r) override{P("DrawBorders %d %d %d %d",r.left,r.top,r.right,r.bottom);CStatusBar::DrawBorders(d,r);} void DrawNCGripper(CDC*d,const CRect&r) override{P("DrawNCGripper %d %d %d %d",r.left,r.top,r.right,r.bottom);CStatusBar::DrawNCGripper(d,r);}
 BOOL IsVisible() const override {P("IsVisible");return CStatusBar::IsVisible();}
 void DrawItem(LPDRAWITEMSTRUCT d) override { P("DrawItem type %d id %d item %d action %d state %d rect %d %d %d %d data %lld hwnd %d",d->CtlType,d->CtlID,d->itemID,d->itemAction,d->itemState,d->rcItem.left,d->rcItem.top,d->rcItem.right,d->rcItem.bottom,(long long)d->itemData,d->hwndItem==m_hWnd); CStatusBar::DrawItem(d); }
 void OnBarStyleChange(DWORD a,DWORD b) override{P("OnBarStyleChange %x %x",a,b);gDepth++;CStatusBar::OnBarStyleChange(a,b);gDepth--;}
 BOOL PreCreateWindow(CREATESTRUCT&c) override { DWORD s=c.style; BOOL b=CStatusBar::PreCreateWindow(c); P("PreCreateWindow %x -> %x class %ls ret %d bar %x",s,c.style,c.lpszClass?c.lpszClass:L"null",b,m_dwStyle); return b; }
 BOOL CreateEx(CWnd*p,DWORD c,DWORD s,UINT id) override { P("CreateEx %x %x %d",c,s,id); return CStatusBar::CreateEx(p,c,s,id); }
 void State(const char*t=""){ printf("[%s] count %d min %d style %x wstyle %x borders %d %d %d %d gap %d data %d\n",t,GetCount(),m_nMinHeight,m_dwStyle,m_hWnd?::GetWindowLong(m_hWnd,GWL_STYLE):0,m_cxLeftBorder,m_cyTopBorder,m_cxRightBorder,m_cyBottomBorder,m_cxDefaultGap,m_pData!=0); }
 void Panes(){ Quiet q; for(int i=0;i<GetCount();++i){ UINT a,b;int c; GetPaneInfo(i,a,b,c); CRect r; GetItemRect(i,&r); CString s; GetPaneText(i,s); printf("  pane %d id %u style %x width %d rect %d %d %d %d '%ls'\n",i,a,b,c,r.left,r.top,r.right,r.bottom,(const wchar_t*)s);} int p[32]; int n=::CallWindowProcW(m_pfnSuper,m_hWnd,SB_GETPARTS,32,(LPARAM)p); printf("  parts %d:",n); for(int i=0;i<n;++i)printf(" %d",p[i]); puts(""); }
};
