#include "rb.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); 
 { RB r; P("ctor size %u bandinfo %u style %lx\n",(unsigned)sizeof(CMFCReBar),r.m_nReBarBandInfoSize,r.m_dwStyle); }
 for(DWORD st:{(DWORD)0,(DWORD)CBRS_TOP,(DWORD)CBRS_BOTTOM,(DWORD)CBRS_LEFT,(DWORD)CBRS_RIGHT,(DWORD)CBRS_TOP|CBRS_HIDE_INPLACE,(DWORD)CBRS_TOP|CBRS_BORDER_ANY,(DWORD)CBRS_TOP|CBRS_TOOLTIPS|CBRS_FLYBY|CBRS_GRIPPER|WS_BORDER}) for(DWORD c:{(DWORD)RBS_BANDBORDERS,(DWORD)0}){ RB r; gLog=true; BOOL ok=r.Create(f,c,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|st,AFX_IDW_REBAR); gLog=false; P("create st %lx c %lx = %d ",st,c,ok); Style("",r); wchar_t cn[50]; GetClassName(r.m_hWnd,cn,50); if(st==0&&c)P("class %ls\n",cn); r.DestroyWindow(); }
 { RB r; P("toolwin style: "); BOOL ok=r.Create(f,RBS_BANDBORDERS,WS_VISIBLE|CBRS_TOP,1234); P("%d\n",ok); if(r.m_hWnd){Style("noWS_CHILD",r); r.DestroyWindow();} }
 { RB r; gLog=true; r.Create(f,RBS_AUTOSIZE|RBS_BANDBORDERS|RBS_VERTICALGRIPPER|RBS_DBLCLKTOGGLE); gLog=false; Style("a",r); for(int b=0;b<2;++b)for(int h=0;h<2;++h){ CSize s=r.CalcFixedLayout(b,h); P("calc %d %d -> %d %d\n",b,h,s.cx,s.cy);} for(DWORD a:{(DWORD)CBRS_ALIGN_LEFT,(DWORD)CBRS_ALIGN_TOP,(DWORD)CBRS_ALIGN_RIGHT,(DWORD)CBRS_ALIGN_BOTTOM,(DWORD)CBRS_ALIGN_ANY,(DWORD)0}){ P("align %lx\n",a); r.SetPaneAlignment(a); Style(" ",r); P("  hz %d\n",r.IsHorizontal()); } P("&ctrl==this %d canfloat %d kind %d\n",(void*)&r.GetReBarCtrl()==(void*)&r,r.CanFloat(),r.IsKindOf(RUNTIME_CLASS(CPane)));
  P("addnull:"); try{ P("%d\n",r.AddBar(0)); }catch(CException*e){ P("exc %hs\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
  CEdit e1; P("nohwnd: "); try{ P("%d\n",r.AddBar(&e1)); }catch(CException*e){ P("exc %hs\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
  r.DestroyWindow(); }
 try{ RB r; P("null parent "); P("%d\n",r.Create(0)); }catch(CException*e){ P("exc %hs\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
 END; }
