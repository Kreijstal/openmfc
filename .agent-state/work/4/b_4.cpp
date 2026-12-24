#include "btn.h"
#include <afxdatarecovery.h>
struct AX:CWinAppEx{ AX():CWinAppEx(FALSE){} };
struct MF:CMDIFrameWndEx{ MF(){} void Go(){Create(0,_T("m"),WS_OVERLAPPEDWINDOW,CRect(0,0,600,400));} virtual BOOL OnCreateClient(LPCREATESTRUCT s,CCreateContext*){return CreateClient(s,0);} };
struct CH:CMDIChildWndEx{ virtual void GetMessageString(UINT id,CString&s)const{ s=_T("child ");s.AppendFormat(_T("%u"),id);} };
int main(){ setvbuf(stdout,0,_IONBF,0); 
 AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); ACCEL ac[]={{FCONTROL|FVIRTKEY,'X',500},{FVIRTKEY,VK_F5,502}},ad[]={{FALT|FVIRTKEY,'Z',500}};
 for(int k=1;k<2;k++){ CFrameWnd*f=k?(CFrameWnd*)new MF:new Fr; theApp.m_pMainWnd=f; if(k)((MF*)f)->Go(); puts("go"); f->ShowWindow(SW_SHOW);  f->m_hAccelTable=CreateAcceleratorTable(ac,2); TB*t=Bar((Fr*)f); t->InsertButton(B(500,0,_T("A"))); f->RecalcLayout();
  for(int s=k;s<=k;s++){ if(s){CH*c=new CH; int q=c->Create(0,_T("c"),WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW,CFrameWnd::rectDefault,(CMDIFrameWnd*)f);printf("child %d active %d\n",q,((CMDIFrameWnd*)f)->MDIGetActive()==c); c->m_hAccelTable=CreateAcceleratorTable(ad,1);} puts("made");for(int b2:{1}){CString x; int r=CKeyboardManager::FindDefaultAccelerator(500,x,f,b2); printf("k%d def%d %d '%S'\n",k,b2,r,(LPCWSTR)x);}
  for(int id:{500,502,57601}){ CAccessibilityData d; B b(id,1,_T("q")); b.SetACCData(t,d); printf("k%d s%d id%d keys '%S' name'%S' desc'%S' help'%S'\n",k,s,id,(LPCWSTR)d.m_strAccKeys,(LPCWSTR)d.m_strAccName,(LPCWSTR)d.m_strDescription,(LPCWSTR)d.m_strAccHelp); } } }
 DONE }
