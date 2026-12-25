#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarnamedialog.h>
#include <afxtoolbarbuttoncustomizedialog.h>
#include <cstdio>
#include <atlimage.h>
#include <afxwindowsmanagerdialog.h>
#include <afxribboncustomizedialog.h>
#include <initializer_list>
struct App: CWinAppEx{} app; using CustDlg=CMFCToolBarsCustomizeDialog;
static void Tree(HWND w,int d){ for(HWND c=GetWindow(w,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){ wchar_t n[80],t[60]; GetClassNameW(c,n,80); GetWindowTextW(c,t,60); printf("%*s%d %ls st %08x ex %x %s len %d\n",d*2,"",(int)GetDlgCtrlID(c),n,(int)GetWindowLongW(c,GWL_STYLE),(int)GetWindowLongW(c,GWL_EXSTYLE),t[0]?"text":"-",(int)wcslen(t)); if(d>1||wcscmp(n,L"#32770")==0) Tree(c,d+1);} }
static int shot; static void Win(const char*n,HWND w){ { RECT r; GetWindowRect(w,&r); HDC s=GetDC(0); CImage im; im.Create(r.right-r.left,r.bottom-r.top,24); RedrawWindow(w,0,0,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN); BitBlt(im.GetDC(),0,0,r.right-r.left,r.bottom-r.top,s,r.left,r.top,SRCCOPY); im.ReleaseDC(); CString f; f.Format(L"shot%02d.png",shot++); im.Save(f); ReleaseDC(0,s);} return;  RECT r; GetWindowRect(w,&r); printf("== %s st %08x ex %x\n",n,(int)GetWindowLongW(w,GWL_STYLE),(int)GetWindowLongW(w,GWL_EXSTYLE)); Tree(w,1); }
struct Fr:CFrameWndEx{ CMFCMenuBar mb; CMFCToolBar tb; void PostNcDestroy() override{} };
static LRESULT CALLBACK Hook(int c,WPARAM w,LPARAM l){ if(c==HCBT_ACTIVATE){ PostMessage((HWND)w,WM_APP+77,0,0);} return CallNextHookEx(0,c,w,l); }
static const char*cur; static VOID CALLBACK Tm(HWND,UINT,UINT_PTR id,DWORD){ KillTimer(0,id); HWND w=GetForegroundWindow(); w=GetActiveWindow(); if(w){ Win(cur,w); PostMessage(w,WM_COMMAND,IDCANCEL,0);} }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxOleInit(); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); struct A:CWinAppEx{using CWinAppEx::SetRegistryKey;}; ((A&)app).SetRegistryKey(L"MouseProbe"); InitCommonControls();
 app.InitContextMenuManager(); app.InitKeyboardManager(); app.InitTooltipManager(); app.EnableUserTools(500,501,510); app.GetMouseManager()->AddView(1,L"One",0);
 Fr f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); CMenu m; m.CreateMenu(); CMenu sub; sub.CreatePopupMenu(); sub.AppendMenu(0,100,L"Hundred"); m.AppendMenu(MF_POPUP,(UINT_PTR)sub.m_hMenu,L"File"); f.mb.Create(&f); f.mb.CreateFromMenu(m,TRUE); f.tb.Create(&f); f.tb.InsertButton(CMFCToolBarButton(100,0,L"Hundred")); ACCEL ac{FVIRTKEY,VK_F5,100}; f.m_hAccelTable=CreateAcceleratorTable(&ac,1); app.m_pMainWnd=&f; f.ShowWindow(SW_SHOW);
 try{ auto*d=new CustDlg(&f,TRUE,0x57,0); d->EnableUserDefinedToolbars(); d->Create(); printf("pages %d\n",d->GetPageCount()); for(int i=0;i<d->GetPageCount();++i){ d->SetActivePage(i); printf("%s\n",d->GetPage(i)->GetRuntimeClass()->m_lpszClassName); Win("page",d->GetPage(i)->m_hWnd); } HWND h=d->m_hWnd; printf("== sheet st %08x ex %x\n",(int)GetWindowLongW(h,GWL_STYLE),(int)GetWindowLongW(h,GWL_EXSTYLE)); for(HWND c=GetWindow(h,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)) printf("%d st %x\n",GetDlgCtrlID(c),(int)GetWindowLongW(c,GWL_STYLE)); d->DestroyWindow(); }catch(CException*e){ printf("%s\n",e->GetRuntimeClass()->m_lpszClassName); }
 auto modal=[&](const char*n,auto*d){ cur=n; SetTimer(0,0,300,Tm); try{ printf("-> %d\n",(int)d->DoModal()); }catch(CException*e){ printf("%s %s\n",n,e->GetRuntimeClass()->m_lpszClassName);} };
 { CMFCKeyMapDialog d(&f,TRUE); modal("keymap",&d);} { struct R:CFrameWndEx{ CMFCRibbonBar rb; void PostNcDestroy() override{} }; static R rf; rf.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); rf.rb.Create(&rf); auto*c=rf.rb.AddCategory(L"Home",0,0); auto*p=c->AddPanel(L"P"); p->Add(new CMFCRibbonButton(200,L"Two")); CMFCRibbonCustomizeDialog rd(&rf,&rf.rb); modal("rc",&rd); }
 { CMFCWindowsManagerDialog wd((CMDIFrameWndEx*)&f,TRUE); }
 { CMFCImageEditorDialog* d; CBitmap b; CClientDC dc(0); b.CreateCompatibleBitmap(&dc,16,16); d=new CMFCImageEditorDialog(&b,&f); modal("image editor",d); }
 { CMFCColorDialog d; modal("color",&d);} 
 TerminateProcess(GetCurrentProcess(),0); }
