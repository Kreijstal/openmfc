#include "rebarlog.h"
template<class F> void Try(const char*n,F f){ try{ printf("%s ",n); printf("%d\n",(int)f()); }catch(CException*e){ printf("threw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
struct UF:Frame{ BOOL OnCmdMsg(UINT id,int code,void*x,AFX_CMDHANDLERINFO*h)override{ if(code==CN_UPDATE_COMMAND_UI){ printf(" ui %u\n",id); if(id==900){((CCmdUI*)x)->Enable(FALSE); return TRUE;} } return Frame::OnCmdMsg(id,code,x,h); } };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); logon=false;
 UF f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); app.m_pMainWnd=&f; 
 Bar b; b.Create(&f); CButton x,y; x.Create(L"x",WS_CHILD|WS_VISIBLE,CRect(0,0,20,20),&b,900); y.Create(L"y",WS_CHILD|WS_VISIBLE,CRect(0,0,20,20),&b,901); b.AddBar(&x); b.AddBar(&y);
 for(int d=0;d<2;++d){ b.OnUpdateCmdUI(&f,d); printf("dis %d x %d y %d\n",d,x.IsWindowEnabled(),y.IsWindowEnabled()); }
 Try("null add",[&]{return b.AddBar(nullptr,L"q");}); Try("null add2",[&]{return b.AddBar(nullptr,(COLORREF)1,(COLORREF)2);}); CWnd none; Try("no window",[&]{return b.AddBar(&none);}); printf("bands %d\n",b.GetReBarCtrl().GetBandCount());
 { CBitmap e; Try("empty bitmap",[&]{return b.AddBar(&x,L"a",&e);}); }
 Bar c; Try("null parent",[&]{return c.Create(nullptr);}); 
 TerminateProcess(GetCurrentProcess(),0); }
