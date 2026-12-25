#include "do.h"
void mkpd(CPrintInfo&pi){ DEVNAMES*n; HGLOBAL h=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,200); n=(DEVNAMES*)GlobalLock(h); wchar_t*w=(wchar_t*)n; n->wDriverOffset=4; wcscpy(w+4,L"drv"); n->wDeviceOffset=10; wcscpy(w+10,L"dev"); n->wOutputOffset=16; wcscpy(w+16,L"port"); GlobalUnlock(h); HGLOBAL m=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,sizeof(DEVMODE)); DEVMODE*d=(DEVMODE*)GlobalLock(m); d->dmSize=sizeof *d; wcscpy(d->dmDeviceName,L"dev"); GlobalUnlock(m); pi.m_pPD->m_pd.hDevNames=h; pi.m_pPD->m_pd.hDevMode=m; }
void d(CPrintInfo&p,const char*w){ PRINTDLG&q=p.m_pPD->m_pd; P("%s docobj %d fl %lx min %u max %u from %u to %u cur %u cont %d prev %d dir %d\n",w,p.m_bDocObject,q.Flags,q.nMinPage,q.nMaxPage,q.nFromPage,q.nToPage,p.m_nCurPage,p.m_bContinuePrinting,p.m_bPreview,p.m_bDirect); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); CWinApp app; app.m_pszAppName=_tcsdup(L"App"); AfxOleInit(); D*pd=new D; D&doc=*pd; doc.m_bAutoDelete=FALSE; CFrameWnd*fw=new CFrameWnd; fw->Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); Vw v; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(5,6,105,86),fw,3); doc.AddView(&v);
 struct Pl:COleClientItem{ Pl(COleDocument*d):COleClientItem(d){} void set(FObj*o,int st,CView*v){m_lpObject=o;m_nItemType=OT_EMBEDDED;m_nItemState=(ItemState)st;m_pView=v;o->r++;} void un(){m_lpObject=0;m_nItemState=emptyState;m_pView=0;} };
 FObj p0,o,o2; p0.shortt=0; Pl pl(&doc); pl.set(&p0,0,0); It i(&doc),i2(&doc); i.set(&o); i2.set(&o2); o.cmd=o2.cmd=true; CPrintInfo p; mkpd(p); HRESULT h;
 auto go=[&](const char*n){ P("== %s\n",n); h=7; X(h=COleDocObjectItem::DoDefaultPrinting(&v,&p)); P("  %lx\n",h); };
 o.pages=1; o2.log=false; go("two items first logs"); o2.log=true; o.log=false; go("two items second logs"); i2.st(COleClientItem::activeUIState); i2.vw(&v); go("second active second logs"); o.log=true; o2.log=false; go("second active first logs"); i2.st(1); i2.vw(0);
 for(DWORD f:{0,1,2,3,4,7}){ o.qflags=f; char b[30]; sprintf(b,"flags %lu",f); go(b);} o.qflags=3; o.hq=E_FAIL; go("query fails"); o.hq=S_OK; o.hexec=E_ABORT; go("exec fails"); o.hexec=S_FALSE; go("exec S_FALSE"); o.hexec=S_OK; o.cmd=false; go("first no target"); 
 X(h=COleDocObjectItem::DoDefaultPrinting(&v,0)); P("null info %lx\n",h);
 // ActivateMe etc
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
