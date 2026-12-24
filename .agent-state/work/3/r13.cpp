#include "rb.h"
template<class B,int K> class LV:public B{ public: void FillReBarPane(CDC*d,CBasePane*b,CRect r)override{ if(gLog)P("  vm%d.fillrebar %hs %d %d %d %d\n",K,b->GetRuntimeClass()->m_lpszClassName,r.left,r.top,r.right,r.bottom); B::FillReBarPane(d,b,r);} void OnDrawBarGripper(CDC*d,CRect r,BOOL h,CBasePane*b)override{ if(gLog)P("  vm%d.gripper %hs\n",K,b->GetRuntimeClass()->m_lpszClassName); B::OnDrawBarGripper(d,r,h,b);} };
class V1:public LV<CMFCVisualManager,1>{DECLARE_DYNCREATE(V1)}; IMPLEMENT_DYNCREATE(V1,CMFCVisualManager)
class V2:public LV<CMFCVisualManagerOfficeXP,2>{DECLARE_DYNCREATE(V2)}; IMPLEMENT_DYNCREATE(V2,CMFCVisualManagerOfficeXP)
class V3:public LV<CMFCVisualManagerOffice2003,3>{DECLARE_DYNCREATE(V3)}; IMPLEMENT_DYNCREATE(V3,CMFCVisualManagerOffice2003)
struct Vis:CMFCToolBar{ };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 RB&r=*new RB; r.Create(f); TB&t=*new TB; t.Mk(f); r.AddBar(&t); CMFCStatusBar&s=*new CMFCStatusBar; s.Create(f); static UINT id[]={0}; s.SetIndicators(id,1); r.AddBar(&s); f->DockPane(&r); TB&u=*new TB; u.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,3,950); u.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&u); TB&w=*new TB; w.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,3,951); w.SetWindowPos(0,0,150,100,30,SWP_NOZORDER); f->RecalcLayout(); Pump();
 for(CRuntimeClass*c:{RUNTIME_CLASS(V1),RUNTIME_CLASS(V2),RUNTIME_CLASS(V3)}){ CMFCVisualManager::SetDefaultManager(c); Pump(); P("== %hs\n",c->m_lpszClassName); CClientDC d(&t); auto*m=CMFCVisualManager::GetInstance(); gLog=true; for(CBasePane*b:{(CBasePane*)&r,(CBasePane*)&t,(CBasePane*)&s,(CBasePane*)&u}){ m->OnFillBarBackground(&d,b,CRect(0,0,10,10),CRect(1,1,5,5),FALSE); } P("nc rebar tb\n"); t.SendMessage(WM_NCPAINT,1); P("nc docked tb\n"); u.SendMessage(WM_NCPAINT,1); P("nc loose tb\n"); w.SendMessage(WM_NCPAINT,1); gLog=false; }
 END; }
