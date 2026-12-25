#include "occ.h"
CWinApp app;
struct S:COleControlSite{ const char*w; S(COleControlContainer*c,const char*n):COleControlSite(c),w(n){printf("  +%s\n",w);} ~S(){printf("  -%s\n",w);} };
static bool ns,on; static COleControlSite *a,*b;
struct Mg:COccManager{ COleControlSite* CreateSite(COleControlContainer*c)override{ puts("  CreateSite1"); return a=ns?nullptr:new S(c,"mgr");} using COccManager::CreateSite; } mg;
struct FF:IControlSiteFactory{ COleControlSite*CreateSite(COleControlContainer*c,const CControlCreationInfo&i)override{ printf("  factory\n"); return b=on?new S(c,"fac"):nullptr; } } ff;
struct Fr:CWnd{ using CWnd::m_pCtrlCont; };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer(&mg); Fr f; f.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW,0,0,300,300,0,0); f.m_pCtrlCont=new COleControlContainer(&f);
 for(int reg=0;reg<2;reg++){ if(reg) AfxRegisterSiteFactory(&ff); for(int o=0;o<=reg;o++) for(int n=0;n<2;n++) for(int hk=0;hk<3;hk++){ on=o; ns=n; a=b=nullptr; CControlCreationInfo ci; ci.m_hk=(CControlCreationInfo::HandleKind)hk; ci.m_nHandle=0; ci.m_clsid=Cls(0); printf("reg %d on %d ns %d hk %d managed %d\n",reg,on,ns,hk,ci.IsManaged()); auto*q=mg.COccManager::CreateSite(f.m_pCtrlCont,ci); printf(" -> %s\n",!q?"null":q==a?"mgr":q==b?"fac":"other"); delete q; } }
 END; }
