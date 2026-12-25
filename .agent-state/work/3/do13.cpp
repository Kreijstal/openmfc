#include "do.h"
void mkpd(CPrintInfo&pi){ DEVNAMES*n; HGLOBAL h=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,200); n=(DEVNAMES*)GlobalLock(h); wchar_t*w=(wchar_t*)n; n->wDriverOffset=4; wcscpy(w+4,L"drv"); n->wDeviceOffset=10; wcscpy(w+10,L"dev"); n->wOutputOffset=16; wcscpy(w+16,L"port"); GlobalUnlock(h); HGLOBAL m=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,sizeof(DEVMODE)); DEVMODE*d=(DEVMODE*)GlobalLock(m); d->dmSize=sizeof *d; wcscpy(d->dmDeviceName,L"dev"); GlobalUnlock(m); pi.m_pPD->m_pd.hDevNames=h; pi.m_pPD->m_pd.hDevMode=m; }
void d(CPrintInfo&p,const char*w){ PRINTDLG&q=p.m_pPD->m_pd; P("%s docobj %d fl %lx min %u max %u from %u to %u cur %u cont %d prev %d dir %d\n",w,p.m_bDocObject,q.Flags,q.nMinPage,q.nMaxPage,q.nFromPage,q.nToPage,p.m_nCurPage,p.m_bContinuePrinting,p.m_bPreview,p.m_bDirect); }
struct CI:It{ CI(COleDocument*d):It(d){} DECLARE_OLECMD_MAP() DECLARE_MESSAGE_MAP() void h(){P("  [handler]\n");} void u(CCmdUI*c){P("  [updater]\n");c->Enable(1);} };
BEGIN_OLECMD_MAP(CI,It)
 ON_OLECMD(NULL,OLECMDID_PRINT,ID_FILE_PRINT)
 ON_OLECMD(&IID_IUnknown,77,1000)
 ON_OLECMD(NULL,OLECMDID_COPY,ID_EDIT_COPY)
 ON_OLECMD(NULL,OLECMDID_CUT,1002)
END_OLECMD_MAP()
BEGIN_MESSAGE_MAP(CI,It)
 ON_COMMAND(1001,&CI::h)
 ON_COMMAND(1002,&CI::h)
 ON_UPDATE_COMMAND_UI(1002,&CI::u)
END_MESSAGE_MAP()
struct UI:CCmdUI{ void Enable(BOOL b){P("  {enable %d}",b);m_bEnableChanged=TRUE;} void SetCheck(int c){P("  {check %d}",c);} void SetText(LPCTSTR t){P("  {text '%ls'}",t);} void SetRadio(BOOL b){P("  {radio %d}",b);} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); CWinApp app; app.m_pszAppName=_tcsdup(L"App"); AfxOleInit(); D*pd=new D; D&doc=*pd; doc.m_bAutoDelete=FALSE; CFrameWnd*fw=new CFrameWnd; fw->Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); Vw v; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(5,6,105,86),fw,3); doc.AddView(&v);
 FObj o; CI i(&doc); i.set(&o); o.cmd=true; int r;
 i.av(&o.v); o.v.r=9; for(int act:{0,1,2,3}) for(UINT id:{(UINT)ID_FILE_PRINT,1000u,1001u,1002u,1234u}){ i.vw(act?&v:0); i.st(act==1?COleClientItem::activeUIState:act==2?COleClientItem::activeState:act==3?COleClientItem::openState:1); P("== act %d id %x\n",act,id); r=7; X(r=i.cmd(id,CN_COMMAND,0,0)); P("  command %d\n",r); AFX_CMDHANDLERINFO hi={(CCmdTarget*)5,0}; X(r=i.cmd(id,CN_COMMAND,0,&hi)); P("  info %d tgt %d pmf %d\n",r,hi.pTarget==&i?1:hi.pTarget==(CCmdTarget*)5?5:hi.pTarget!=0,hi.pmf!=0); X(r=i.cmd(id,7,0,0)); P("  code7 %d\n",r); for(DWORD f:{0ul,1ul,2ul,3ul,5ul,7ul,9ul,11ul,15ul}){ o.qflags=f; UI u; u.m_nID=id; u.m_bContinueRouting=0; u.m_bEnableChanged=0; X(r=i.cmd(id,CN_UPDATE_COMMAND_UI,&u,0)); P("  ui f%lu %d cont %d ec %d\n",f,r,u.m_bContinueRouting,u.m_bEnableChanged);} o.qflags=3; }
 P("fails\n"); i.vw(&v); i.st(COleClientItem::activeUIState); o.hq=E_FAIL; { UI u; u.m_nID=ID_FILE_PRINT;u.m_bContinueRouting=0; X(r=i.cmd(ID_FILE_PRINT,CN_UPDATE_COMMAND_UI,&u,0)); P(" %d\n",r);} o.hexec=E_FAIL; X(r=i.cmd(ID_FILE_PRINT,CN_COMMAND,0,0)); P(" %d\n",r); o.hexec=OLECMDERR_E_NOTSUPPORTED; X(r=i.cmd(ID_FILE_PRINT,CN_COMMAND,0,0)); P(" %d\n",r); o.hq=S_OK;o.hexec=S_OK; o.cmd=false; { UI u; u.m_nID=ID_FILE_PRINT;u.m_bContinueRouting=0; X(r=i.cmd(ID_FILE_PRINT,CN_UPDATE_COMMAND_UI,&u,0)); P(" %d\n",r);} X(r=i.cmd(ID_FILE_PRINT,CN_COMMAND,0,0)); P(" %d\n",r);
 { It j(&doc); X(r=j.cmd(ID_FILE_PRINT,CN_COMMAND,0,0)); P("plain empty %d\n",r); }
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
