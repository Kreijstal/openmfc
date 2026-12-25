#include <afxwin.h>
#include <afxext.h>
#include <cstdio>
#include <initializer_list>
#include "printer.h"
struct App: CWinApp{ using CWinApp::UpdatePrinterSelection; using CWinApp::m_hDevMode; using CWinApp::m_hDevNames; } app;
static CString Names(HGLOBAL h){ if(!h) return L"null"; auto*n=(DEVNAMES*)GlobalLock(h); if(!n) return L"unlockable"; LPCWSTR b=(LPCWSTR)n; CString s; s.Format(L"[%s|%s|%s|def %d|flags %x]",b+n->wDriverOffset,b+n->wDeviceOffset,b+n->wOutputOffset,n->wDefault,GlobalFlags(h)&0xff00); GlobalUnlock(h); return s; }
static CString Mode(HGLOBAL h){ if(!h) return L"null"; auto*d=(DEVMODE*)GlobalLock(h); if(!d) return L"unlockable"; CString s; s.Format(L"[%s size %d paper %d orient %d copies %d]",d->dmDeviceName,d->dmSize==sizeof(DEVMODE),d->dmPaperSize,d->dmOrientation,d->dmCopies); GlobalUnlock(h); return s; }
static void St(const char*n){ printf("%-34s names %ls mode %ls\n",n,(LPCWSTR)Names(app.m_hDevNames),(LPCWSTR)Mode(app.m_hDevMode)); }
static void Def(const char*n){ PRINTDLG pd; memset(&pd,0,sizeof pd); pd.lStructSize=sizeof pd; pd.hDevMode=(HGLOBAL)1; pd.hDevNames=(HGLOBAL)2; BOOL b=app.GetPrinterDeviceDefaults(&pd); printf("defaults %d same %d%d nm %p ",b,pd.hDevMode==app.m_hDevMode,pd.hDevNames==app.m_hDevNames,app.m_hDevMode?0:pd.hDevMode); St(n); }
static void DC1(const char*n){ CDC d; BOOL b=app.CreatePrinterDC(d); printf("createdc %d dc %d tech %d w %d ",b,d.m_hDC!=0,d.m_hDC?d.GetDeviceCaps(TECHNOLOGY):-1,d.m_hDC?d.GetDeviceCaps(HORZRES):-1); St(n); }
struct V:CView{ using CView::DoPreparePrinting; void OnDraw(CDC*)override{} };
static void Orient(int o,int copies){ auto*d=(DEVMODE*)GlobalLock(app.m_hDevMode); d->dmOrientation=o; d->dmCopies=copies; d->dmFields|=DM_ORIENTATION|DM_COPIES; GlobalUnlock(app.m_hDevMode); }
static VOID CALLBACK Cl(HWND,UINT,UINT_PTR,DWORD){ HWND w=FindWindow(L"#32770",0); if(w){ wchar_t t[80]; GetWindowText(w,t,80); printf("{dialog %s}",t[0]?"titled":"-"); PostMessage(w,WM_COMMAND,IDCANCEL,0); PostMessage(w,WM_COMMAND,IDOK,0);} }
int main(){  setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); Remove(L"Probe A"); Remove(L"Probe B");
 SetTimer(0,0,300,Cl); puts("-- no printer"); St("start"); Def("none"); app.UpdatePrinterSelection(FALSE); St("update F"); app.UpdatePrinterSelection(TRUE); St("update T"); DC1("none"); app.DevModeChange((LPTSTR)L"Probe A"); St("devmodechange"); app.DevModeChange(0); St("devmodechange null");
 { V v; CPrintInfo pi; pi.m_bPreview=TRUE; printf("prepare preview %d dc %d\n",v.DoPreparePrinting(&pi),pi.m_pPD->m_pd.hDC!=0); }
 puts("-- A"); Install(L"Probe A"); Install(L"Probe B"); SetDefaultPrinterW(L"Probe A"); Def("A default"); HGLOBAL m=app.m_hDevMode; Def("again"); printf("same handle %d\n",m==app.m_hDevMode); DC1("A");
 Orient(2,3); St("orient changed"); Def("keeps?"); DC1("landscape");
 SetDefaultPrinterW(L"Probe B"); Def("default now B"); app.UpdatePrinterSelection(FALSE); St("update F"); app.UpdatePrinterSelection(TRUE); St("update T");
 SetDefaultPrinterW(L"Probe A"); St("default A, nothing called"); app.DevModeChange((LPTSTR)L"Probe B"); St("change B"); app.DevModeChange((LPTSTR)L"Other"); St("change other"); app.UpdatePrinterSelection(FALSE); St("update F"); Orient(2,1); app.DevModeChange((LPTSTR)L"Probe A"); St("change A"); app.DevModeChange((LPTSTR)L"probe a"); St("change lower"); 
 { CPrintDialog d(FALSE); printf("getdefaults %d ",d.GetDefaults()); CString s=d.GetDeviceName(); printf("%ls\n",(LPCWSTR)s); app.SelectPrinter(d.m_pd.hDevNames,d.m_pd.hDevMode); St("select"); Def("after select"); app.UpdatePrinterSelection(FALSE); St("update F after select"); }
 { DEVNAMES*n; HGLOBAL h=GlobalAlloc(GHND,200); n=(DEVNAMES*)GlobalLock(h); wchar_t*b=(wchar_t*)n; n->wDriverOffset=20; wcscpy(b+20,L"winspool"); n->wDeviceOffset=40; wcscpy(b+40,L"Probe B"); n->wOutputOffset=60; wcscpy(b+60,L"LPT1:"); n->wDefault=0; GlobalUnlock(h); HGLOBAL oldm=app.m_hDevMode; app.SelectPrinter(h,0,FALSE); St("select B nomode"); printf("old mode valid %d\n",GlobalFlags(oldm)!=GMEM_INVALID_HANDLE); Def("chosen B, default A"); DC1("chosen B"); app.UpdatePrinterSelection(FALSE); St("update F"); SetDefaultPrinterW(L"Probe B"); app.UpdatePrinterSelection(FALSE); St("default B, update F"); app.UpdatePrinterSelection(TRUE); St("update T"); 
  app.SelectPrinter(0,0); St("select null"); Def("after null"); }
 { V v; CPrintInfo pi; pi.m_bPreview=TRUE; printf("prepare preview %d dc %d\n",v.DoPreparePrinting(&pi),pi.m_pPD->m_pd.hDC!=0); if(pi.m_pPD->m_pd.hDC) DeleteDC(pi.m_pPD->m_pd.hDC); }
 Orient(2,1); app.DevModeChange((LPTSTR)L"PROBE B"); St("change upper"); app.SelectPrinter(0,0); DC1("null, default B");
 { HGLOBAL on=app.m_hDevNames,om=app.m_hDevMode; app.SelectPrinter(on,om); printf("same handles valid %d%d\n",GlobalFlags(on)!=GMEM_INVALID_HANDLE,GlobalFlags(om)!=GMEM_INVALID_HANDLE); HGLOBAL nm=GlobalAlloc(GHND,sizeof(DEVMODE)); app.SelectPrinter(on,nm); printf("names valid %d\n",GlobalFlags(on)!=GMEM_INVALID_HANDLE); app.UpdatePrinterSelection(TRUE); }
 { struct D:CPrintDialog{ int rc; D(int rc,BOOL s):CPrintDialog(s),rc(rc){} INT_PTR DoModal() override{ printf("domodal mode same %d names same %d nulls %d%d flags %x ",m_pd.hDevMode==app.m_hDevMode,m_pd.hDevNames==app.m_hDevNames,m_pd.hDevMode==0,m_pd.hDevNames==0,(int)m_pd.Flags); if(rc>10){ m_pd.hDevMode=(HGLOBAL)GlobalAlloc(GHND,sizeof(DEVMODE)); rc-=10; } return rc; } };
  for(int rc:{1,2,11,12}) for(int s:{0,1}){ D d(rc,s); d.m_pd.hDevMode=0; HGLOBAL old=app.m_hDevMode; int r=(int)app.DoPrintDialog(&d); printf("-> %d app has dialog's %d%d old kept %d | ",r,app.m_hDevMode==d.m_pd.hDevMode,app.m_hDevNames==d.m_pd.hDevNames,app.m_hDevMode==old); St("dodlg"); if(rc>10) app.UpdatePrinterSelection(TRUE); }
  app.SelectPrinter(0,0); D d(2,FALSE); app.DoPrintDialog(&d); St("dlg after null"); }
 app.UpdatePrinterSelection(TRUE); Remove(L"Probe B"); Remove(L"Probe A"); Def("removed"); DC1("removed"); app.UpdatePrinterSelection(FALSE); St("update F"); app.UpdatePrinterSelection(TRUE); St("update T"); 
 TerminateProcess(GetCurrentProcess(),0); }
