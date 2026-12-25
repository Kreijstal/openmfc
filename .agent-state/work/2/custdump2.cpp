#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarnamedialog.h>
#include <afxtoolbarbuttoncustomizedialog.h>
#include <cstdio>
#include <initializer_list>
struct App: CWinAppEx{} app; using CustDlg=CMFCToolBarsCustomizeDialog;
static void Tree(HWND w,int d){ for(HWND c=GetWindow(w,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){ wchar_t n[80],t[60]; GetClassNameW(c,n,80); GetWindowTextW(c,t,60); printf("%*s%d %ls st %08x ex %x %s len %d\n",d*2,"",(int)GetDlgCtrlID(c),n,(int)GetWindowLongW(c,GWL_STYLE),(int)GetWindowLongW(c,GWL_EXSTYLE),t[0]?"text":"-",(int)wcslen(t)); if(d>1||wcscmp(n,L"#32770")==0) Tree(c,d+1);} }
static void Win(const char*n,HWND w){ RECT r; GetWindowRect(w,&r); printf("== %s st %08x ex %x\n",n,(int)GetWindowLongW(w,GWL_STYLE),(int)GetWindowLongW(w,GWL_EXSTYLE)); Tree(w,1); }
struct Fr:CFrameWndEx{ CMFCMenuBar mb; CMFCToolBar tb; void PostNcDestroy() override{} };
static LRESULT CALLBACK Hook(int c,WPARAM w,LPARAM l){ if(c==HCBT_ACTIVATE){ PostMessage((HWND)w,WM_APP+77,0,0);} return CallNextHookEx(0,c,w,l); }
static const char*cur; static VOID CALLBACK Tm(HWND,UINT,UINT_PTR id,DWORD){ KillTimer(0,id); HWND w=GetForegroundWindow(); w=GetActiveWindow(); if(w){ Win(cur,w); PostMessage(w,WM_COMMAND,IDCANCEL,0);} }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxOleInit(); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); struct A:CWinAppEx{using CWinAppEx::SetRegistryKey;}; ((A&)app).SetRegistryKey(L"MouseProbe"); InitCommonControls();
 app.InitContextMenuManager(); app.InitKeyboardManager(); app.InitTooltipManager(); printf("tools %d\n",app.EnableUserTools(500,501,510)); app.GetMouseManager()->AddView(1,L"One",0);
 Fr f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); CMenu m; m.CreateMenu(); CMenu sub; sub.CreatePopupMenu(); sub.AppendMenu(0,100,L"Hundred"); m.AppendMenu(MF_POPUP,(UINT_PTR)sub.m_hMenu,L"File"); f.mb.Create(&f); f.mb.CreateFromMenu(m,TRUE); f.tb.Create(&f); f.tb.InsertButton(CMFCToolBarButton(100,0,L"Hundred")); ACCEL ac{FVIRTKEY,VK_F5,100}; f.m_hAccelTable=CreateAcceleratorTable(&ac,1); app.m_pMainWnd=&f; f.ShowWindow(SW_SHOW);
 try{ auto*d=new CustDlg(&f,TRUE,0,0); d->Create(); printf("um %p pages %d\n",(void*)app.GetUserToolsManager(),d->GetPageCount()); for(int i=0;i<d->GetPageCount();++i) if(printf("%s\n",d->GetPage(i)->GetRuntimeClass()->m_lpszClassName),i==2){ d->SetActivePage(i); Win("tools",d->GetPage(i)->m_hWnd); } d->DestroyWindow(); }catch(CException*e){ printf("%s\n",e->GetRuntimeClass()->m_lpszClassName); }
 auto modal=[&](const char*n,CDialog*d){ cur=n; SetTimer(0,0,300,Tm); try{ printf("-> %d\n",(int)d->DoModal()); }catch(CException*e){ printf("%s %s\n",n,e->GetRuntimeClass()->m_lpszClassName);} };
 { CMFCToolBarNameDialog d(&f); modal("name",&d); }
 { CMFCToolBarImages im; CMFCToolBarButton bt(100,0,L"Hundred"); CMFCToolBarImages*ui=new CMFCToolBarImages; CBitmap b; b.CreateBitmap(16,16,1,32,0); ui->SetImageSize(CSize(16,16)); ui->AddImage(b); CMFCToolBar::SetUserImages(ui); CMFCToolBarButtonCustomizeDialog d(&bt,ui,&f); modal("button props",&d); }
 { CMFCColorDialog d; struct S:CMFCColorDialog{using CMFCColorDialog::m_pPropSheet;}; static CPropertySheet*ps; cur="color2"; SetTimer(0,0,300,[](HWND,UINT,UINT_PTR id,DWORD){ KillTimer(0,id); HWND w=GetActiveWindow(); HWND sh=0; for(HWND c=GetWindow(w,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){ wchar_t n[80]; GetClassNameW(c,n,80); if(!wcscmp(n,L"#32770")) sh=c; } if(sh) SendMessage(sh,PSM_SETCURSEL,1,0); Win("color page 2",w); PostMessage(w,WM_COMMAND,IDCANCEL,0); }); d.DoModal(); }
 TerminateProcess(GetCurrentProcess(),0); }
