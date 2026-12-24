#include "ebx.h"
#include "draw.h"
struct BB:Bar{ int paints=0; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m==WM_PAINT){ CRect r; GetUpdateRect(r); paints++; P("  bar paint %s",R(r)); } return Bar::WindowProc(m,w,l);} };
struct EC : CEdit { LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m==WM_WINDOWPOSCHANGING){auto*p=(WINDOWPOS*)l; P("   edit wpos %d,%d,%d,%d fl %x",p->x,p->y,p->cx,p->cy,p->flags);} if(m==WM_SETFONT)P("   setfont %d %d",(HFONT)w==(HFONT)afxGlobalData.fontRegular.m_hObject,(int)l); if(m==WM_ENABLE)P("   enable %d",(int)w); if(m==WM_SHOWWINDOW)P("   showwindow %d",(int)w); if(m==WM_SETTEXT)P("   settext"); if(m==WM_DESTROY)P("   destroy"); if(m==WM_PAINT)P("   edit paint"); return CEdit::WindowProc(m,w,l);} ~EC(){P("   ~edit");} };
struct B2 : B { using B::B; int mode=1; CEdit* CreateEdit(CWnd* p,const CRect& r) override { P("  create"); if(!mode) return nullptr; auto* e=new EC; if(mode==1) e->Create(m_dwStyle|WS_CHILD,r,p,m_nID); return e; } };
int main(){
  Frame* f=Start(); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); 
  BB bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  B2& a=*new B2(5,0,ES_AUTOHSCROLL,90); a.m_strContents=L"text"; a.m_nStyle=TBBS_DISABLED; bar.InsertButton(&a); a.D("disabled ins"); a.SetStyle(0); P("layout"); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();
  P("--ops"); P("onmove");a.OnMove(); P("onsize");a.OnSize(90); P("show0");a.OnShow(0); P("show0 again"); a.OnShow(0); P("move hid"); a.OnMove(); P("show1");a.OnShow(1);P("show1 again");a.OnShow(1); P("fonts");a.OnGlobalFontsChanged(); P("dis");a.SetStyle(TBBS_DISABLED);P("dis2");a.SetStyle(TBBS_DISABLED);P("en");a.SetStyle(0);
  { CClientDC dc(&bar); P("calc v"); a.OnCalculateSize(&dc,CSize(23,22),0); P("calc h"); a.OnCalculateSize(&dc,CSize(23,22),1);  }
  P("editheight"); a.m_pWndEdit->SetWindowPos(0,0,0,30,40,SWP_NOMOVE); a.OnMove();
  P("fonts big"); a.OnGlobalFontsChanged();
  a.m_bHorz=0; P("show1 vert"); a.OnShow(0); a.OnShow(1); a.D("sv"); a.m_bHorz=1;a.OnShow(1);
  Pump();
  P("hot"); a.SetHotEdit(1); P("pump"); Pump(); a.SetHotEdit(1);Pump(); P("off"); a.SetHotEdit(0); P("pump"); Pump();
  P("showfalse"); a.OnShow(0); P("hot hidden"); a.SetHotEdit(1);Pump(); a.OnShow(1); a.SetHotEdit(0); Pump();
  P("reparent same"); a.OnChangeParentWnd(&bar); P("reparent f"); a.OnChangeParentWnd(f); P("null edit"); a.mode=0; a.OnChangeParentWnd(&bar); P("wnd %d",a.m_pWndEdit!=0); Try("",[&]{a.OnMove();a.OnShow(1);a.SetStyle(0);}); P("nowindow edit"); a.mode=2; Try("",[&]{a.OnChangeParentWnd(&bar);}); P("wnd %d",a.m_pWndEdit!=0); Try("",[&]{a.OnShow(1);a.OnMove();a.SetStyle(0);P("click %d",a.OnClick(&bar,0));a.SetContents(L"qq"); a.OnGlobalFontsChanged();}); a.mode=1; Try("",[&]{a.OnChangeParentWnd(&bar);}); a.D("back"); a.m_nStyle=TBBS_DISABLED; a.m_bHorz=0; a.m_bIsHidden=1; a.OnChangeParentWnd(f); a.D("dis vert hid"); a.m_nStyle=0;a.m_bHorz=1;a.m_bIsHidden=0; a.OnChangeParentWnd(&bar); bar.AdjustLayout();
  { a.m_strText=L"Label"; CToolTipCtrl t; t.Create(f); CString s=L"Tip"; a.OnShow(0); int r=a.OnUpdateToolTip(&bar,3,t,s); P("tip hid %d %d",r,t.GetToolCount()); a.OnShow(1);}
  Pump(); P("--draw"); VM::log=true; 
  auto Draw=[&](B& b,const char* t,CRect rc=CRect(10,5,100,45),int cust=0,int hl=0,int bord=1,int gray=1){ P("draw %s h%d below%d txt%d cust%d hl%d b%d g%d",t,b.m_bHorz,b.m_bTextBelow,b.m_bText,cust,hl,bord,gray); Emf([&](CDC* d){ b.OnDraw(d,rc,nullptr,b.m_bHorz,cust,hl,bord,gray); }); };
  B n(9,-1,ES_AUTOHSCROLL,90); n.m_strText=L"Label"; n.m_strContents=L"con";
  for(B* p:{(B*)&a,&n}) { P("== %s",p==&n?"nowin":"win"); B& b=*p; b.m_sizeText=CSize(30,16);
    for(int tb=0;tb<2;tb++) for(int h=1;h>=0;h--) { b.m_bTextBelow=tb; b.m_bHorz=h; Draw(b,"plain"); if(h){ Draw(b,"cust",CRect(10,5,100,45),1); Draw(b,"hl",CRect(10,5,100,45),0,1); Draw(b,"nob gray0",CRect(10,5,100,45),0,1,0,0);} }
    b.m_bTextBelow=1; b.m_bHorz=1; b.m_nStyle=TBBS_DISABLED; Draw(b,"dis"); Draw(b,"dis cust",CRect(10,5,100,45),1);Draw(b,"dis g0",CRect(10,5,100,45),0,1,1,0); b.m_nStyle=TBBS_PRESSED|TBBS_CHECKED; Draw(b,"pressed"); b.m_nStyle=0;
    b.m_bIsHotEdit=1; Draw(b,"hot"); b.m_bIsHotEdit=0; B::SetFlatMode(FALSE); Draw(b,"unflat"); b.m_bIsHotEdit=1; Draw(b,"unflat hot"); b.m_bIsHotEdit=0; b.m_nStyle=TBBS_DISABLED;Draw(b,"unflat dis");b.m_nStyle=0; B::SetFlatMode(TRUE); b.m_bText=1; b.m_bTextBelow=0; Draw(b,"text"); b.m_bTextBelow=1; b.m_strText=L"";Draw(b,"empty"); b.m_strText=L"A && &B\nC"; Draw(b,"amp"); b.m_strText=L"Label"; }
  a.OnShow(0); Draw(a,"hidden"); a.m_bIsHidden=1; Draw(a,"hidden flag"); a.m_bIsHidden=0; a.OnShow(1); a.m_pWndEdit->EnableWindow(0); Draw(a,"wnd disabled"); a.m_pWndEdit->EnableWindow(1); a.m_pWndEdit->SetFocus(); a.m_bIsHotEdit=0; Draw(a,"focus"); f->SetFocus();
  for(B* p:{(B*)&a,&n}) for(int sel=0;sel<2;sel++) for(CRect rc:{CRect(10,5,300,27),CRect(10,5,60,15),CRect(0,0,200,50)}) { P("list %s sel%d %s",p==&n?"nowin":"win",sel,R(rc)); Emf([&](CDC* d){ P("  -> %d",p->OnDrawOnCustomizeList(d,rc,sel)); }); }
  n.m_strText=L""; Emf([&](CDC* d){ P("empty  -> %d",n.OnDrawOnCustomizeList(d,CRect(0,0,200,22),0)); }); n.m_strTextCustom=L"custom"; n.m_iWidth=30; Emf([&](CDC* d){ P("custom  -> %d",n.OnDrawOnCustomizeList(d,CRect(0,0,200,22),0)); });
  P("destroy"); VM::log=false; delete new B2(7,1); { B2* d=new B2(7,0); bar.InsertButton(d); bar.RemoveButton(1);} 
  Done();
}
