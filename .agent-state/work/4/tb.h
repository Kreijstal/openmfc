#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>
#include <afxdisp.h>
#include <cstdio>
#include <vector>
#include <string>
#include <map>
static int gDepth=0; static bool gLog=false;
static void P(const char*f,...){ if(!gLog)return; printf("%*s",gDepth*2,""); va_list a; va_start(a,f); vprintf(f,a); va_end(a); puts(""); }
static const char* MsgName(UINT m){ static char b[32];
#define N(x) case x: return #x;
switch(m){N(TB_ADDBITMAP)N(TB_INSERTBUTTONW)N(TB_INSERTBUTTONA)N(TB_DELETEBUTTON)N(TB_GETBUTTON)N(TB_BUTTONCOUNT)N(TB_GETITEMRECT)N(TB_REPLACEBITMAP)N(TB_SETMAXTEXTROWS)N(TB_GETTEXTROWS)N(TB_SETEXTENDEDSTYLE)N(TB_GETEXTENDEDSTYLE)N(TB_SETBUTTONSIZE)N(TB_SETBITMAPSIZE)N(TB_BUTTONSTRUCTSIZE)N(TB_AUTOSIZE)N(TB_ADDSTRINGW)N(TB_SETIMAGELIST)N(TB_SETHOTIMAGELIST)N(TB_SETDISABLEDIMAGELIST)N(TB_GETBUTTONTEXTW)N(TB_COMMANDTOINDEX)N(TB_HITTEST)N(TB_SETSTYLE)N(TB_SETBUTTONINFOW)N(TB_GETBUTTONINFOW)N(TB_SETSTATE)N(TB_GETSTATE)N(TB_GETBUTTONSIZE)N(TB_GETSTYLE)N(TB_SETROWS)N(TB_GETIMAGELIST)N(TB_ISBUTTONENABLED)N(TB_ENABLEBUTTON)N(TB_CHECKBUTTON)N(TB_ADDBUTTONSA)N(TB_ADDBUTTONSW)N(TB_SETPARENT)N(WM_LBUTTONDOWN)N(WM_LBUTTONUP)
N(WM_NCCREATE)N(WM_CREATE)N(WM_NCCALCSIZE)N(WM_NCPAINT)N(WM_PAINT)N(WM_ERASEBKGND)N(WM_SIZE)N(WM_MOVE)N(WM_WINDOWPOSCHANGING)N(WM_WINDOWPOSCHANGED)N(WM_NCHITTEST)N(WM_STYLECHANGING)N(WM_STYLECHANGED)N(WM_SETFONT)N(WM_GETFONT)N(WM_SETREDRAW)N(WM_SETTEXT)N(WM_GETTEXT)N(WM_GETTEXTLENGTH)N(WM_SHOWWINDOW)N(WM_PARENTNOTIFY)N(WM_DESTROY)N(WM_NCDESTROY)N(WM_NOTIFYFORMAT)N(WM_SYSCOLORCHANGE)N(WM_SETTINGCHANGE)N(WM_QUERYUISTATE)N(WM_GETOBJECT)
case WM_USER+3: return "TB_CHECKBUTTONx";}
#undef N
if(m>=0xC000){ wchar_t t[64]=L""; GetClipboardFormatNameW(m,t,64); static char c[80]; sprintf(c,"reg:%ls",t); return c;}
sprintf(b,m>=WM_USER&&m<0x8000?"WM_USER+%u":"0x%x",m>=WM_USER&&m<0x8000?m-WM_USER:m); return b; }
static void Btn(const TBBUTTON&b){ P("  btn img %d id %d state %x style %x data %d str %lld res %d",b.iBitmap,b.idCommand,b.fsState,b.fsStyle,(int)b.dwData,(long long)b.iString>0xffff||b.iString<-1?-99ll:(long long)b.iString,b.bReserved[0]|b.bReserved[1]<<8); }
static WNDPROC gSuper;
static void Args(UINT m,WPARAM w,LPARAM l){
 const char*n=MsgName(m);
 if((n[0]=='T'&&n[1]=='B')||n[0]=='S'&&n[1]=='B'){ if(m==TB_INSERTBUTTONW||m==TB_INSERTBUTTONA||m==TB_ADDBITMAP||m==TB_REPLACEBITMAP||m==TB_GETITEMRECT||m==TB_GETBUTTON||m==TB_ADDSTRINGW||m==TB_GETBUTTONTEXTW||m==TB_ADDBUTTONSA||m==TB_ADDBUTTONSW) P("%s %lld ptr",n,(long long)w); else P("%s %llx %llx",n,(long long)w,(long long)l); if(m==TB_INSERTBUTTONW||m==TB_INSERTBUTTONA)Btn(*(TBBUTTON*)l);
 if(m==TB_ADDBUTTONSA||m==TB_ADDBUTTONSW)Btn(*(TBBUTTON*)l); if(m==TB_ADDBITMAP){TBADDBITMAP*a=(TBADDBITMAP*)l;P("  inst %d id %d",a->hInst!=0,a->nID!=0);} if(m==TB_REPLACEBITMAP){TBREPLACEBITMAP*a=(TBREPLACEBITMAP*)l;P("  old %d %d new %d %d differ %d n %d",a->hInstOld!=0,a->nIDOld!=0,a->hInstNew!=0,a->nIDNew!=0,a->nIDOld!=a->nIDNew,a->nButtons);} if(m==TB_ADDSTRINGW){const wchar_t*s=(wchar_t*)l; if(!w){P("  str '%ls' second %d",s,s[wcslen(s)+1]);}}}
 else if(m==WM_WINDOWPOSCHANGING||m==WM_WINDOWPOSCHANGED){WINDOWPOS*p=(WINDOWPOS*)l;P("%s %d %d %d %d %x",n,p->x,p->y,p->cx,p->cy,p->flags);}
 else if(m==WM_NCCALCSIZE){RECT r=*(RECT*)l;P("%s %d in %d %d %d %d",n,(int)w,r.left,r.top,r.right,r.bottom);}
 else if(m==WM_STYLECHANGING||m==WM_STYLECHANGED){STYLESTRUCT*s=(STYLESTRUCT*)l;P("%s %d %x %x",n,(int)w,s->styleOld,s->styleNew);}
 else if(m==WM_SIZE||m==WM_USER+8)P("%s %d %x",n,(int)w,(int)l);
 else P("%s",n);
}
static LRESULT CALLBACK SuperLog(HWND h,UINT m,WPARAM w,LPARAM l){ Args(m,w,l); gDepth++; if(m==WM_GETMINMAXINFO)return 0; LRESULT r=CallWindowProcW(gSuper,h,m,w,l); gDepth--; if(m==TB_GETBUTTON&&r)Btn(*(TBBUTTON*)l); if(m>=WM_USER)P("-> %lld",(long long)(r>0xffffffffll||r<-0xffffffffll?-99:r)); return r; }
struct TB:CToolBar{ using CWnd::m_pfnSuper;
 using CToolBar::m_sizeButton; using CToolBar::m_sizeImage; using CToolBar::m_hRsrcImageWell; using CToolBar::m_hInstImageWell; using CToolBar::m_hbmImageWell; using CToolBar::m_bDelayedButtonLayout; using CToolBar::m_pStringMap;
 using CToolBar::CalcLayout; using CToolBar::CalcSize; using CToolBar::WrapToolBar; using CToolBar::SizeToolBar; using CToolBar::Layout; using CToolBar::OnSetSizeHelper;
 void Hook(){ if(m_pfnSuper==SuperLog)return; gSuper=m_pfnSuper; m_pfnSuper=SuperLog; }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(gLog&&m==WM_NCCREATE)Hook(); P("> %s",MsgName(m)); gDepth++; LRESULT r=CToolBar::WindowProc(m,w,l); gDepth--; return r; }
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l) override { P("def: %s",m_pfnSuper==SuperLog?"":MsgName(m)); return CToolBar::DefWindowProc(m,w,l); }
 CSize CalcFixedLayout(BOOL a,BOOL b) override { P("CalcFixedLayout %d %d",a,b); gDepth++; CSize s=CToolBar::CalcFixedLayout(a,b); gDepth--; P("= %d %d",s.cx,s.cy); return s; }
 CSize CalcDynamicLayout(int a,DWORD b) override { P("CalcDynamicLayout %d %x",a,b); gDepth++; CSize s=CToolBar::CalcDynamicLayout(a,b); gDepth--; P("= %d %d",s.cx,s.cy); return s; }
 void CalcInsideRect(CRect&r,BOOL h) const override { P("CalcInsideRect %d %d %d %d h%d",r.left,r.top,r.right,r.bottom,h); CToolBar::CalcInsideRect(r,h); P("= %d %d %d %d",r.left,r.top,r.right,r.bottom); }
 void DoPaint(CDC*d) override {P("DoPaint");CToolBar::DoPaint(d);} void DrawBorders(CDC*d,CRect&r) override{P("DrawBorders %d %d %d %d",r.left,r.top,r.right,r.bottom);CToolBar::DrawBorders(d,r);} void DrawGripper(CDC*d,const CRect&r) override{P("DrawGripper");CToolBar::DrawGripper(d,r);} void DrawNCGripper(CDC*d,const CRect&r) override{P("DrawNCGripper %d %d %d %d",r.left,r.top,r.right,r.bottom);CToolBar::DrawNCGripper(d,r);}
 BOOL IsVisible() const override {P("IsVisible");return CToolBar::IsVisible();}
 void OnBarStyleChange(DWORD a,DWORD b) override{P("OnBarStyleChange %x %x",a,b);gDepth++;CToolBar::OnBarStyleChange(a,b);gDepth--;}
 void GetItemRect(int i,LPRECT r) const override{P("GetItemRect %d",i);gDepth++;CToolBar::GetItemRect(i,r);gDepth--;P("= %d %d %d %d",r->left,r->top,r->right,r->bottom);}
 void State(const char*t=""){ printf("[%s] btn %d,%d img %d,%d delayed %d count %d mru %d bmp %d rsrc %d map %d style %x wstyle %x\n",t,m_sizeButton.cx,m_sizeButton.cy,m_sizeImage.cx,m_sizeImage.cy,m_bDelayedButtonLayout,m_hWnd?(int)::CallWindowProcW(m_pfnSuper==SuperLog?gSuper:m_pfnSuper,m_hWnd,TB_BUTTONCOUNT,0,0):-1,m_nMRUWidth,m_hbmImageWell!=0,m_hRsrcImageWell!=0,m_pStringMap!=0,m_dwStyle,m_hWnd?::GetWindowLong(m_hWnd,GWL_STYLE):0); }
};
static void Upd(CWnd&w){ CRect r(0,0,0,0); BOOL b=w.GetUpdateRect(&r); printf("update %d: %d %d %d %d\n",b,r.left,r.top,r.right,r.bottom); ::ValidateRect(w,0); MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);} ::ValidateRect(w,0); }
struct Quiet{ bool o; Quiet():o(gLog){gLog=false;} ~Quiet(){gLog=o;} };
static HBITMAP Bmp(int w,int h,int bpp=4){ HDC s=GetDC(0),d=CreateCompatibleDC(s); HBITMAP b=CreateCompatibleBitmap(s,w,h); HGDIOBJ o=SelectObject(d,b); for(int x=0;x<w;++x)for(int y=0;y<h;++y)SetPixel(d,x,y,(x/3+y/3)%2?RGB(192,192,192):RGB((x*7)&255,y*9&255,128)); SelectObject(d,o); DeleteDC(d); ReleaseDC(0,s); return b; }
#define TRY(x) do{ try{ x; }catch(CException*e){ printf("exception %s in %s\n",(const char*)CStringA(e->GetRuntimeClass()->m_lpszClassName),#x); e->Delete(); } }while(0)
static CWinApp app;
static CFrameWnd* Init(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),SW_SHOW); AfxOleInit(); CFrameWnd*f=new CFrameWnd; f->Create(0,L"frame",WS_OVERLAPPEDWINDOW,CRect(10,10,610,410)); app.m_pMainWnd=f; return f; }
#define END TerminateProcess(GetCurrentProcess(),0)
// makes the common controls claim another version
static int gMaj,gMin,gAsked; static HRESULT CALLBACK FakeVersion(DLLVERSIONINFO*v){ ++gAsked; v->dwMajorVersion=gMaj; v->dwMinorVersion=gMin; v->dwBuildNumber=9; v->dwPlatformID=1; return S_OK; }
static void Claim(int a,int b){ gMaj=a;gMin=b; HMODULE h=LoadLibraryW(L"comctl32"); BYTE*p=(BYTE*)GetProcAddress(h,"DllGetVersion"); DWORD o; VirtualProtect(p,16,PAGE_EXECUTE_READWRITE,&o); p[0]=0x48;p[1]=0xb8; void*f=(void*)FakeVersion; memcpy(p+2,&f,8); p[10]=0xff;p[11]=0xe0; }
