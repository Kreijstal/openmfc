// command line printing
#include "pp.h"
struct A:CWinApp{ using CWinApp::m_pCmdInfo; } app;
struct V:CView{ void PostNcDestroy()override{} void OnDraw(CDC*dc)override{ puts(" draw"); }
 BOOL OnPreparePrinting(CPrintInfo*i)override{ auto&pd=i->m_pPD->m_pd; printf(" prepare direct %d prev %d hdc %d mode %d names %d flags %lx\n",i->m_bDirect,i->m_bPreview,pd.hDC!=0,pd.hDevMode!=0,pd.hDevNames!=0,pd.Flags); if(pd.hDevMode){DEVMODE*d=(DEVMODE*)GlobalLock(pd.hDevMode); printf("  %ls\n",d->dmDeviceName);} i->SetMaxPage(1); pd.nToPage=1; if(!pd.hDC) printer=pd.hDC=::CreateDCW(L"DISPLAY",0,0,0); return TRUE; }
 DECLARE_DYNCREATE(V) DECLARE_MESSAGE_MAP() };
IMPLEMENT_DYNCREATE(V,CView)
BEGIN_MESSAGE_MAP(V,CView) ON_COMMAND(ID_FILE_PRINT,&CView::OnFilePrint) ON_COMMAND(ID_FILE_PRINT_DIRECT,&CView::OnFilePrint) END_MESSAGE_MAP()
HDC (WINAPI*oldCDC)(LPCWSTR,LPCWSTR,LPCWSTR,const DEVMODEW*); HDC WINAPI CDCW(LPCWSTR a,LPCWSTR b,LPCWSTR c,const DEVMODEW*d){ printf("   CreateDC %ls %ls %ls %d\n",a,b,c,d!=0); if(a&&!wcscmp(a,L"DISPLAY"))return oldCDC(a,b,c,d); return printer=oldCDC(L"DISPLAY",0,0,0); }
int main(int argc,char**){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); Hook(); ReplaceImport("CreateDCW",(void*)CDCW,(void**)&oldCDC); struct D:CDocument{} doc; doc.m_bAutoDelete=FALSE;
 CFrameWnd f; f.Create(0,L"frame title",WS_OVERLAPPEDWINDOW,CRect(10,10,810,610)); app.m_pMainWnd=&f; V v; CCreateContext c; c.m_pCurrentDoc=&doc; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(0,0,10,10),&f,AFX_IDW_PANE_FIRST,&c); f.SetActiveView(&v); doc.SetTitle(L"title"); if(argc>1) f.ShowWindow(SW_SHOW);
 CCommandLineInfo ci; for(int k=0;k<5;++k){ app.m_pCmdInfo=k<3?&ci:0; ci.m_nShellCommand=k==0?CCommandLineInfo::FilePrint:k==1?CCommandLineInfo::FilePrintTo:CCommandLineInfo::FileOpen; ci.m_strPrinterName=L"prn"; ci.m_strDriverName=L"drv"; ci.m_strPortName=L"port"; printf("-- %d\n",k); v.SendMessage(WM_COMMAND,k<3?ID_FILE_PRINT_DIRECT:k==3?ID_FILE_PRINT:ID_FILE_PRINT_DIRECT); printf(" info left %d\n",app.m_pCmdInfo!=0);} app.m_pCmdInfo=0;
 TerminateProcess(GetCurrentProcess(),0); }
