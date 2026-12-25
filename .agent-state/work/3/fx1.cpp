#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxoleipframewndex.h>
#include <afxoledocipframewndex.h>
#include <afxolecntrframewndex.h>
#include <stdio.h>
struct I:CFrameImpl{ using CFrameImpl::m_pFrame; using CFrameImpl::m_pDockManager; using CFrameImpl::m_listUserDefinedToolbars; using CFrameImpl::SetMenuBar; using CFrameImpl::m_uiControlbarsMenuEntryID; };
template<class B> struct T:B{ void d(const char*n){ I&i=(I&)this->m_Impl; printf("%s size %d impl ok frame %d dock %d mgr parent %d help %d last %d hmw %d menubar %d id %u bars %d tear %d ribbon %d\n",n,(int)sizeof(B),i.m_pFrame==this,i.m_pDockManager==&this->m_dockManager,this->m_dockManager.GetRuntimeClass()==RUNTIME_CLASS(CDockingManager),this->m_bContextHelp,this->m_hwndLastTopLevelFrame!=0,this->m_hmenuWindow!=0,this->IsMenuBarAvailable(),this->GetDefaultResId(),(int)i.m_listUserDefinedToolbars.GetCount(),(int)this->GetTearOffBars().GetCount(),0); 
 CMFCMenuBar&mb=*new CMFCMenuBar; i.SetMenuBar(&mb); printf(" set %d get %d\n",this->IsMenuBarAvailable(),this->GetMenuBar()==&mb); } };
struct C:COleCntrFrameWndEx{ C():COleCntrFrameWndEx(0){} void d(){ printf("cntr size %d mgr %d\n",(int)sizeof(COleCntrFrameWndEx),GetDockingManager()==&m_dockManager&&m_dockManager.GetRuntimeClass()==RUNTIME_CLASS(CDockingManager)); } };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); CWinAppEx a; AfxOleInit(); T<COleIPFrameWndEx>*x=new T<COleIPFrameWndEx>; x->d("ip"); T<COleDocIPFrameWndEx>*y=new T<COleDocIPFrameWndEx>; y->d("doc"); (new C)->d(); fflush(stdout); printf("done\n"); TerminateProcess(GetCurrentProcess(),0);}
