#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxribboncustomizedialog.h>
#include <afxwindowsmanagerdialog.h>
#include <cstdio>
#include <atlimage.h>
#include <initializer_list>
struct App: CWinAppEx{} app;
static void Tree(HWND w,int d){ for(HWND c=GetWindow(w,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){ wchar_t n[80],t[60]; GetClassNameW(c,n,80); GetWindowTextW(c,t,60); printf("%*s%d %ls st %08x ex %x %s len %d\n",d*2,"",(int)GetDlgCtrlID(c),n,(int)GetWindowLongW(c,GWL_STYLE),(int)GetWindowLongW(c,GWL_EXSTYLE),t[0]?"text":"-",(int)wcslen(t)); if(d>1||wcscmp(n,L"#32770")==0) Tree(c,d+1);} }
static int shot; static void Win(const char*n,HWND w){ for(int i=0;i<60;++i){ MSG m; while(PeekMessage(&m,0,WM_PAINT,WM_PAINT,PM_REMOVE)) DispatchMessage(&m); Sleep(10);} { RECT r; GetWindowRect(w,&r); HDC s=GetDC(0); CImage im; im.Create(r.right-r.left,r.bottom-r.top,24); RedrawWindow(w,0,0,RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW|RDW_ALLCHILDREN); BitBlt(im.GetDC(),0,0,r.right-r.left,r.bottom-r.top,s,r.left,r.top,SRCCOPY); im.ReleaseDC(); CString f; f.Format(L"shot%02d.png",shot++); im.Save(f); ReleaseDC(0,s);} printf("%s\n",n); return;  printf("== %s st %08x ex %x\n",n,(int)GetWindowLongW(w,GWL_STYLE),(int)GetWindowLongW(w,GWL_EXSTYLE)); Tree(w,1); }
static const char*cur; static VOID CALLBACK Tm(HWND,UINT,UINT_PTR id,DWORD){ KillTimer(0,id); HWND w=GetActiveWindow(); if(w){ Win(cur,w); PostMessage(w,WM_COMMAND,IDCANCEL,0);} }
template<class D> void modal(const char*n,D&d){ cur=n; SetTimer(0,0,400,Tm); try{ printf("-> %d\n",(int)d.DoModal()); }catch(CException*e){ printf("%s %s\n",n,e->GetRuntimeClass()->m_lpszClassName);} }
struct Fr:CFrameWndEx{ CMFCRibbonBar rb; void PostNcDestroy() override{} };
struct Md:CMDIFrameWndEx{ CMFCMenuBar mb; void PostNcDestroy() override{} };
struct Ch:CMDIChildWndEx{ DECLARE_DYNCREATE(Ch) }; IMPLEMENT_DYNCREATE(Ch,CMDIChildWndEx)
struct Doc:CDocument{ DECLARE_DYNCREATE(Doc) }; IMPLEMENT_DYNCREATE(Doc,CDocument)
struct Vw:CView{ DECLARE_DYNCREATE(Vw) void OnDraw(CDC*)override{} }; IMPLEMENT_DYNCREATE(Vw,CView)
struct T:CMultiDocTemplate{ LPCWSTR n; T(LPCWSTR n):CMultiDocTemplate(100,RUNTIME_CLASS(Doc),RUNTIME_CLASS(Ch),RUNTIME_CLASS(Vw)),n(n){} BOOL GetDocString(CString&s,DocStringIndex i) const override{ s=i==regFileTypeId||i==fileNewName||i==docName?n:L""; return !s.IsEmpty(); } void LoadTemplate() override{} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxOleInit(); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); struct A:CWinAppEx{using CWinAppEx::SetRegistryKey;using CWinApp::OnFileNew;}; ((A&)app).SetRegistryKey(L"MouseProbe"); app.InitTooltipManager(); app.InitKeyboardManager(); app.InitContextMenuManager();
 { static Fr f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); app.m_pMainWnd=&f; f.rb.Create(&f); auto*c=f.rb.AddCategory(L"Home",0,0); auto*p=c->AddPanel(L"P"); p->Add(new CMFCRibbonButton(200,L"Two")); f.rb.RecalcLayout(); f.ShowWindow(SW_SHOW); cur="ribbon customize";  printf("%d\n",(int)f.SendMessage(AFX_WM_ON_RIBBON_CUSTOMIZE,0,0)); { struct D:CMFCRibbonCustomizeDialog{ D(CWnd*w):CMFCRibbonCustomizeDialog(w,&f.rb){} } d(&f); SetTimer(0,0,400,[](HWND,UINT,UINT_PTR i,DWORD){KillTimer(0,i); HWND w=GetActiveWindow(); HWND pg=FindWindowEx(w,0,L"#32770",0); SetTimer(0,0,400,[](HWND,UINT,UINT_PTR i,DWORD){KillTimer(0,i); HWND w=GetActiveWindow(); Win("ribbon keys",w); PostMessage(w,WM_COMMAND,IDOK,0); PostMessage(w,WM_COMMAND,IDCANCEL,0); SetTimer(0,0,300,Tm);}); SendMessage(pg,WM_COMMAND,17079,(LPARAM)GetDlgItem(pg,17079));}); cur="rc"; d.DoModal();}  cur="ribbon"; }
 { static Md f; { CMenu mm,mw; mm.CreateMenu(); mw.CreatePopupMenu(); mw.AppendMenu(0,ID_WINDOW_CASCADE,L"C"); mm.AppendMenu(MF_POPUP,(UINT_PTR)mw.Detach(),L"W"); f.m_hMenuDefault=mm.Detach(); } f.Create(0,L"m",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); app.m_pMainWnd=&f; f.ShowWindow(SW_SHOW); if(!f.m_hWndMDIClient) printf("no client\n"); for(auto*n:{L"First",L"Second",L"Third"}){ auto*c=new Ch; c->Create(0,n,WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW,CMDIChildWndEx::rectDefault,&f); } CMFCWindowsManagerDialog d(&f,TRUE); modal("windows",d); 
 app.AddDocTemplate(new T(L"Alpha")); app.AddDocTemplate(new T(L"Beta")); cur="newtype"; SetTimer(0,0,400,Tm); ((A&)app).OnFileNew(); printf("done\n"); }
 TerminateProcess(GetCurrentProcess(),0); }
