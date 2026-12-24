#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>
#include <cstdio>
#include <string>
CWinApp app; bool lg=true;
#define LOG(...) do{ if(lg){printf(__VA_ARGS__);puts("");} }while(0)
struct RB:COleResizeBar{ using COleResizeBar::m_tracker;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_GETICON||m==WM_QUERYAFXWNDPROC)return COleResizeBar::WindowProc(m,w,l); LOG("bar %x %llx %llx",m,(m==WM_ERASEBKGND||m==WM_NCPAINT||m==WM_SETCURSOR)?0ull:(unsigned long long)w,(l>0xffffffffll||l<-0x7fffffffll||m==WM_SETCURSOR)?0ll:(long long)l); LRESULT r=COleResizeBar::WindowProc(m,w,l); if(m!=WM_CREATE)LOG(" bar %x = %lld",m,(long long)r); return r; }
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m!=WM_GETICON&&m!=WM_QUERYAFXWNDPROC)LOG(" def %x",m); return COleResizeBar::DefWindowProc(m,w,l); }
 BOOL PreCreateWindow(CREATESTRUCT&c)override{ LOG("pre class %ls style %lx ex %lx rect %d,%d,%d,%d id %d name %ls",c.lpszClass&&(ULONG_PTR)c.lpszClass>65535?c.lpszClass:L"-",c.style,c.dwExStyle,c.x,c.y,c.cx,c.cy,(int)(INT_PTR)c.hMenu,c.lpszName?c.lpszName:L"NULL"); BOOL r=COleResizeBar::PreCreateWindow(c); LOG("pre= %d style %lx",r,c.style); if(c.lpszClass&&(ULONG_PTR)c.lpszClass>65535){ WNDCLASSW k; if(GetClassInfoW(AfxGetInstanceHandle(),c.lpszClass,&k))LOG("class style %x cursor %d brush %d icon %d",k.style,k.hCursor==LoadCursor(0,IDC_ARROW)?1:k.hCursor!=0,(int)(k.hbrBackground==0?0:(ULONG_PTR)k.hbrBackground<100?(int)(ULONG_PTR)k.hbrBackground:999),k.hIcon!=0);} return r; }
 CSize CalcFixedLayout(BOOL s,BOOL h)override{ CSize z=COleResizeBar::CalcFixedLayout(s,h); LOG("fixed %d %d = %d,%d",s,h,z.cx,z.cy); return z; }
 DWORD RecalcDelayShow(AFX_SIZEPARENTPARAMS*p)override{ DWORD r=COleResizeBar::RecalcDelayShow(p); LOG("delay %lx",r); return r; }
 void DoPaint(CDC*d)override{ LOG("dopaint"); COleResizeBar::DoPaint(d);} void DrawBorders(CDC*d,CRect&r)override{LOG("borders");COleResizeBar::DrawBorders(d,r);}
 void P(const char*n){ CRectTracker&t=m_tracker; printf("%s: style %x rect %d,%d,%d,%d min %d,%d handle %d | bar %lx borders %d %d %d %d site %d\n",n,t.m_nStyle,t.m_rect.left,t.m_rect.top,t.m_rect.right,t.m_rect.bottom,t.m_sizeMin.cx,t.m_sizeMin.cy,t.m_nHandleSize,m_dwStyle,m_cxLeftBorder,m_cyTopBorder,m_cxRightBorder,m_cyBottomBorder,m_pDockSite!=0); }
};
struct Fr:COleIPFrameWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==0x369){ RECT*r=(RECT*)l; printf("SIZECHILD %d %d,%d,%d,%d\n",(int)w,r->left,r->top,r->right,r->bottom); return 0; } if(m==WM_LBUTTONDOWN||m==WM_SETCURSOR||m==WM_PARENTNOTIFY)LOG("frame %x",m); return COleIPFrameWnd::WindowProc(m,w,l);} };
struct Ow:CWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==0x369){ RECT*r=(RECT*)l; printf("own SIZECHILD %d %d,%d,%d,%d\n",(int)w,r->left,r->top,r->right,r->bottom); return 5; } if(m==WM_LBUTTONDOWN||m==WM_SETCURSOR)LOG("own %x",m); return CWnd::WindowProc(m,w,l);} };
static int step; static HWND tb;
LRESULT CALLBACK Mh(int c,WPARAM w,LPARAM l){ return CallNextHookEx(0,c,w,l); }
void Bits(CWnd&w){ CRect r; w.GetClientRect(&r); CClientDC d(&w); std::string s; unsigned h=0; for(int y=0;y<r.bottom;++y)for(int x=0;x<r.right;++x)h=h*31+d.GetPixel(x,y); printf("bits %08x size %d,%d corner %lx %lx %lx %lx\n",h,r.right,r.bottom,d.GetPixel(0,0),d.GetPixel(2,2),d.GetPixel(r.right/2,1),d.GetPixel(r.right/2,r.bottom/2)); }
void Drag(CWnd&b,CPoint a,CPoint to,int esc){ CPoint s=a,e=to; b.ClientToScreen(&s); b.ClientToScreen(&e); SetCursorPos(s.x,s.y); b.PostMessage(WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM((s.x+e.x)/2-s.x+a.x,(s.y+e.y)/2-s.y+a.y)); b.PostMessage(WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM(to.x,to.y)); if(esc==1)b.PostMessage(WM_KEYDOWN,VK_ESCAPE,0); else if(esc==2)b.PostMessage(WM_RBUTTONDOWN,0,0); b.PostMessage(WM_LBUTTONUP,0,MAKELPARAM(to.x,to.y)); printf("drag %d,%d -> %d,%d esc %d\n",a.x,a.y,to.x,to.y,esc); LRESULT r=b.SendMessage(WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(a.x,a.y)); printf("r %lld capture %d\n",(long long)r,GetCapture()!=0); MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE))if(m.message!=WM_PAINT)DispatchMessage(&m); }

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
void Map(CWnd&w,CRect r){ CClientDC d(&w); for(int y=r.top;y<r.bottom;++y){ for(int x=r.left;x<r.right;++x){ COLORREF c=d.GetPixel(x,y); putchar(c==0?'#':c==0xffffff?'.':c==CLR_INVALID?'!':c==0xff?'R':c==GetSysColor(COLOR_BTNFACE)?'f':'?'); } puts(""); } }
CFrameWnd*T; Ow*P; RB*B; int shots; 
void Shot(){ HDC s=GetDC(0); CRect r; T->GetWindowRect(&r); r.InflateRect(20,20); std::string x; int n=0; for(int y=r.top;y<r.bottom;y+=1)for(int X=r.left;X<r.right;X+=1){} HDC m=CreateCompatibleDC(s); BITMAPINFO bi{{sizeof(BITMAPINFOHEADER),r.Width(),-r.Height(),1,32}}; void*b; HBITMAP h=CreateDIBSection(s,&bi,0,&b,0,0); SelectObject(m,h); BitBlt(m,0,0,r.Width(),r.Height(),s,r.left,r.top,SRCCOPY); static std::string last; std::string now((char*)b,r.Width()*r.Height()*4); if(last.size()==now.size()){ CRect d(9999,9999,-1,-1); int cnt=0; unsigned hsh=0; for(int y=0;y<r.Height();++y)for(int X=0;X<r.Width();++X){ int k=(y*r.Width()+X)*4; if(memcmp(&now[k],&last[k],3)){ ++cnt; hsh=hsh*31+k; d.left=min(d.left,X);d.top=min(d.top,y);d.right=max(d.right,X);d.bottom=max(d.bottom,y);} } printf(" shot changed %d in %d,%d,%d,%d hash %x\n",cnt,d.left,d.top,d.right,d.bottom,hsh); } last=now; DeleteDC(m); DeleteObject(h); ReleaseDC(0,s); }
LRESULT CALLBACK Gm(int c,WPARAM w,LPARAM l){ MSG*m=(MSG*)l; if(c==HC_ACTION&&w==PM_REMOVE&&m->message==WM_MOUSEMOVE&&GetCapture()){ CWnd*q=CWnd::GetCapture(); printf("move %d,%d capture %d\n",(short)LOWORD(m->lParam),(short)HIWORD(m->lParam),q==B); Shot(); } return CallNextHookEx(0,c,w,l); }

int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); lg=false;
 CFrameWnd top; T=&top; top.Create(0,L"t",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(101,100,600,450)); app.m_pMainWnd=&top; Ow p; P=&p; p.CreateEx(0,AfxRegisterWndClass(0,0,CreateSolidBrush(0xff)),L"p",WS_CHILD|WS_VISIBLE,CRect(40,40,310,210),&top,5); RB b; B=&b; b.Create(&p); 
 for(int o:{0,1,2,3,50,51}){ b.SetWindowPos(0,o,o/2,40,30,SWP_NOZORDER); p.RedrawWindow(0,0,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW); CPoint s(0,0); b.ClientToScreen(&s); printf("pos %d screen %d,%d\n",o,s.x,s.y); Map(b,CRect(0,0,40,4)); if(0){ CClientDC d(&b); CPoint org=d.GetBrushOrg(); d.PatBlt(0,0,40,30,WHITENESS); b.m_tracker.Draw(&d); CPoint o2=d.GetBrushOrg(); printf("direct org %d,%d after %d,%d\n",org.x,org.y,o2.x,o2.y); } Map(b,CRect(0,0,40,4)); if(0){ CWindowDC d(&b); d.PatBlt(0,0,40,30,WHITENESS); CRectTracker t(CRect(4,4,36,26),0x15); t.Draw(&d); } puts("own"); Map(b,CRect(0,0,40,4)); }
