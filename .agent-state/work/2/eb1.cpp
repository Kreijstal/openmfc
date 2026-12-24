#include "ebx.h"
int main(){
  Frame* f=Start();
  P("textheight %d vert %d",afxGlobalData.GetTextHeight(),afxGlobalData.GetTextHeight(FALSE));
  { B a; a.D("def"); B b(5,3); b.D("id"); B c(5,3,ES_NUMBER|WS_BORDER,33); c.D("st"); B d(6,1,0,-4); d.D("neg"); c.m_uiMenuResID=9;c.m_iWidth=2;c.m_strContents=L"x";c.m_bHorz=0;c.m_bIsHotEdit=1;c.m_bChangingText=1;c.Initialize(); c.D("reinit");
    c.log=true; c.OnMove(); c.OnSize(70); c.D("size nowin"); c.OnSize(3); c.D("size3"); c.OnShow(FALSE);c.OnShow(TRUE); c.SetStyle(TBBS_DISABLED); c.D("style"); c.SetContents(L"hello"); c.D("cont"); Try("hot",[&]{c.SetHotEdit(1);}); c.D("hot"); c.m_bIsHotEdit=0; Try("fonts",[&]{c.OnGlobalFontsChanged();}); Try("inv",[&]{P("inv %s",R(c.GetInvalidateRect()));}); CRect r(1,2,3,4); Try("border",[&]{c.GetEditBorder(r);}); P("border %s",R(r)); 
    Try("notify",[&]{P("notify %d",c.NotifyCommand(EN_UPDATE));P("notify %d",c.NotifyCommand(EN_CHANGE));P("notify %d",c.NotifyCommand(0));}); P("click %d",c.OnClick(f,TRUE)); P("hothb %d",c.HaveHotBorder());
    c.m_bText=TRUE;c.m_bTextBelow=1;c.m_strText=L"Label"; B e; e.log=true; e.CopyFrom(c); e.D("copy"); B e2; c.m_rect=CRect(1,2,3,4);c.m_sizeText=CSize(5,6);c.m_uiMenuResID=77;c.m_bIsHotEdit=1;c.m_bHorz=0; c.m_bIsHidden=1;c.m_bVisible=0; e2.CopyFrom(c); e2.D("copy2");
    CMFCToolBarButton nb(7,2); (void)nb; e.OnAddToCustomizePage(); e.D("addcust");
  }
  { B x(5,0); CClientDC dc(f); for(int h=0;h<2;h++) for(int t=0;t<4;t++) for(int w: {0,60,150}) { B x(5,0,ES_AUTOHSCROLL,w); x.log=0; x.m_bText=t&1; x.m_bTextBelow=t&2; x.m_strText=L"Label text"; SIZE s=x.OnCalculateSize(&dc,CSize(23,22),h); P("calc h%d t%d w%d -> %d,%d",h,t,w,s.cx,s.cy); x.D("  "); } }
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  B& a=*new B(5,0,ES_AUTOHSCROLL,90); a.m_strContents=L"text"; a.log=true;
  P("insert"); bar.InsertButton(&a); a.D("ins"); P("adjust"); bar.AdjustLayout(); a.D("adj");
  f->DockPane(&bar); f->RecalcLayout(); a.D("dock"); Pump(); a.D("pump");
  for(int w:{60,1,0,-5,120}) { P("onsize %d",w); a.OnSize(w); a.D("sz"); }
  P("calc small"); { CClientDC dc(&bar); for(int h=1;h>=0;h--) for(CSize s:{CSize(23,22),CSize(23,10),CSize(23,40),CSize(0,0)}) { SIZE z=a.OnCalculateSize(&dc,s,h); P("-> %d,%d",z.cx,z.cy); a.D(" c"); } 
    a.m_bText=1;a.m_strText=L"Label"; SIZE z=a.OnCalculateSize(&dc,CSize(23,22),1); P("text -> %d,%d",z.cx,z.cy); a.D("tx"); a.m_bTextBelow=1; z=a.OnCalculateSize(&dc,CSize(23,22),1); P("below -> %d,%d",z.cx,z.cy); a.D("tb");a.OnCalculateSize(&dc,CSize(23,22),0);a.D("tbv"); a.OnCalculateSize(&dc,CSize(23,22),1);}
  a.m_rect=CRect(10,5,100,60); P("move"); a.OnMove(); a.D("mv"); a.m_bTextBelow=0; a.OnMove(); a.D("mv2"); a.m_rect=CRect(10,5,40,15); a.OnMove(); a.D("mv3");
  a.m_bText=0; a.m_rect=CRect(10,5,100,27); a.OnMove(); a.D("mv4");
  P("show0"); a.OnShow(FALSE); a.D("s0"); P("mv hidden"); a.OnMove(); a.D("mh"); { CClientDC dc(&bar); P("calc hidden"); a.OnCalculateSize(&dc,CSize(23,22),1); a.D("ch"); a.m_bIsHidden=1; a.OnCalculateSize(&dc,CSize(23,22),1); a.D("ch1"); a.m_bIsHidden=0; a.m_bVisible=0; a.OnCalculateSize(&dc,CSize(23,22),1); a.D("chv");a.m_bVisible=1; }
  P("show1"); a.OnShow(TRUE); a.D("s1"); a.m_bIsHidden=1;a.OnShow(TRUE); a.D("s1hid"); a.m_bIsHidden=0;
  P("inv %s",R(a.GetInvalidateRect())); a.m_bText=1; a.m_strText=L"Label"; a.m_bTextBelow=1; a.m_sizeText=CSize(40,13); P("inv tb %s",R(a.GetInvalidateRect())); a.m_bHorz=0; P("inv tbv %s",R(a.GetInvalidateRect())); a.m_bHorz=1; a.m_sizeText=CSize(200,13); P("inv wide %s",R(a.GetInvalidateRect())); a.m_bTextBelow=0; P("inv t %s",R(a.GetInvalidateRect())); a.m_bText=0; 
  CRect r(1,2,3,4); a.GetEditBorder(r); P("border %s",R(r)); a.OnShow(FALSE); a.GetEditBorder(r); P("border hid %s",R(r)); P("inv hid %s",R(a.GetInvalidateRect())); a.OnShow(TRUE);
  P("contents"); a.SetContents(L"abc"); a.D("c"); a.SetContents(L"abc"); a.m_pWndEdit->SetWindowText(L"typed"); a.D("typed"); 
  for(UINT s:{UINT(TBBS_DISABLED),0u,UINT(TBBS_CHECKED),UINT(TBBS_BREAK|TBBS_DISABLED),0u}){ P("setstyle"); a.SetStyle(s); a.D("st"); }
  P("hot"); a.SetHotEdit(1); a.D("h1"); P("hot again"); a.SetHotEdit(1); a.SetHotEdit(5); a.D("h5"); a.SetHotEdit(0); a.D("h0");
  P("fonts"); a.OnGlobalFontsChanged(); a.D("f");
  for(int n: {EN_UPDATE,EN_CHANGE,EN_SETFOCUS,EN_KILLFOCUS,EN_MAXTEXT,EN_ERRSPACE,0,BN_CLICKED+1}) { a.m_strContents=L"old"; a.NotifyCommand(n); a.D("n"); }
  a.m_bChangingText=1; a.m_strContents=L"old"; a.NotifyCommand(EN_UPDATE); a.D("nch"); a.m_bChangingText=0;
  P("click"); P("%d",a.OnClick(&bar,TRUE)); P("focus %d",::GetFocus()==a.m_pWndEdit->m_hWnd); a.OnShow(FALSE); P("click hid %d",a.OnClick(&bar,FALSE)); a.OnShow(TRUE); a.D("cl");
  P("parent null"); a.OnChangeParentWnd(nullptr); a.D("pn"); P("parent bar"); a.OnChangeParentWnd(&bar); a.D("pb"); a.OnChangeParentWnd(&bar); a.D("pb2");
  Done();
}
