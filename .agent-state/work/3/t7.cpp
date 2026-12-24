#include "tt.h"
struct G:AFX_GLOBAL_DATA{ using AFX_GLOBAL_DATA::m_dblRibbonImageScale; };
struct RBt:CMFCRibbonButton{ CSize sl{32,32},ss{16,16}; RBt():CMFCRibbonButton(5,L"rib",0,0){} CSize GetImageSize(RibbonImageType t)const override{ if(gLog)P("  rb.GetImageSize %d\n",t); return t==RibbonImageLarge?sl:ss;} void DrawImage(CDC*d,RibbonImageType t,CRect r)override{ if(gLog)P("  rb.DrawImage %d rect %d %d %d %d\n",t,r.left,r.top,r.right,r.bottom);} };
struct Tb:CMFCToolBar{ int hit=0; int HitTest(CPoint p)override{ return hit;} using CMFCToolBar::m_ImagesLocked; using CMFCToolBar::m_bLocked; using CMFCToolBar::m_bLargeIconsAreEnbaled; using CMFCToolBar::m_MenuImagesLocked; using CMFCToolBar::m_pUserImages; using CMFCToolBar::m_MenuImages; using CMFCToolBar::m_LargeImages; using CMFCToolBar::m_Images; using CMFCToolBar::m_ColdImages; using CMFCToolBar::m_bMenuMode;};
struct Mb:CMFCMenuBar{ int HitTest(CPoint)override{return 0;} };
static void Add(CMFCToolBarImages&im,CSize s,int n){ im.SetImageSize(s); void*p; BITMAPINFO i{}; i.bmiHeader.biSize=40;i.bmiHeader.biWidth=s.cx*n;i.bmiHeader.biHeight=s.cy;i.bmiHeader.biPlanes=1;i.bmiHeader.biBitCount=24; HBITMAP b=CreateDIBSection(0,&i,0,&p,0,0); im.AddImage(b); DeleteObject(b); }
static const char*Who(CMFCToolBarImages*p,Tb*tb){ return !p?"none":p==&Tb::m_Images?"shared":p==Tb::m_pUserImages?"user":p==&Tb::m_MenuImages?"menu":tb&&p==&tb->m_ImagesLocked?"locked":tb&&p==&tb->m_MenuImagesLocked?"menulocked":"other"; }
static void Go(const char*n,Tip&t,Tb*tb){ t.GetHotButton(); CSize s=t.CMFCToolTipCtrl::GetIconSize(); P("%s: images %s hot %d icon %d %d fix %d",n,Who(t.m_pToolBarImages,tb),t.m_pHotButton!=0,s.cx,s.cy,t.GetFixedWidth()); t.m_sizeImage=s; Meta(" draw",[&](CDC&d){ BOOL b=t.CMFCToolTipCtrl::OnDrawIcon(&d,CRect(10,10,10+s.cx,10+s.cy)); P("  drew %d\n",b);}); }
int main(){ BEGIN
 { Tip t; t.Create(f); t.SetFixedWidth(100,220); RBt b; t.SetHotRibbonButton(&b); Mem(t); gLog=true; CSize s=t.CMFCToolTipCtrl::GetIconSize(); P("icon %d %d type %d\n",s.cx,s.cy,t.m_nRibbonImageType); t.OnDrawIcon(0,CRect(1,2,33,34)); t.SetDescription(L"desc"); Track(t,*f,L"rib"); WR("rib",t); Mem(t); Untrack(t,*f); Mem(t); gLog=false; 
   for(CSize z:{CSize(0,0),CSize(16,16),CSize(48,40),CSize(20,0)}){ b.sl=z; t.SetHotRibbonButton(&b); t.m_nRibbonImageType=7; CSize s=t.CMFCToolTipCtrl::GetIconSize(); P("large %d %d -> %d %d type %d\n",z.cx,z.cy,s.cx,s.cy,t.m_nRibbonImageType); } b.ss=CSize(0,0); b.sl=CSize(0,0); { CSize s=t.CMFCToolTipCtrl::GetIconSize(); P("none -> %d %d type %d draw %d\n",s.cx,s.cy,t.m_nRibbonImageType,t.CMFCToolTipCtrl::OnDrawIcon(0,CRect(0,0,1,1))); } t.SetHotRibbonButton(0); Mem(t); t.DestroyWindow(); }
 Add(Tb::m_Images,CSize(16,15),4); static CMFCToolBarImages us; Add(us,CSize(16,15),4); static Tb tb; tb.Create(f); for(int i=0;i<3;++i)tb.InsertButton(CMFCToolBarButton(1000+i,i,L"b")); Tip t; t.Create(&tb); t.SetFixedWidth(1,2);
 Go("plain",t,&tb); CMFCToolBar::SetUserImages(&us); { CMFCToolBarButton u(0,1,L"u",TRUE); u.m_nID=77; tb.InsertButton(u); tb.hit=3; Go("user",t,&tb); } tb.hit=0; tb.GetButton(0)->m_bImage=FALSE; Go("m_bImage off",t,&tb); tb.GetButton(0)->m_bImage=TRUE; tb.GetButton(0)->m_bText=TRUE; Go("text on",t,&tb); tb.GetButton(0)->SetImage(9); Go("bad image",t,&tb); tb.GetButton(0)->SetImage(0);
 tb.EnableLargeIcons(TRUE); Go("largeicons",t,&tb); tb.EnableLargeIcons(FALSE);
 { G*g=(G*)GetGlobalData(); double o=g->m_dblRibbonImageScale; g->m_dblRibbonImageScale=2; g->EnableRibbonImageScale(TRUE); Go("scale2",t,&tb); g->m_dblRibbonImageScale=1.5; Go("scale1.5",t,&tb); g->m_dblRibbonImageScale=o; }
 tb.GetButton(0)->Show(FALSE); Go("hidden",t,&tb); tb.GetButton(0)->Show(TRUE); 
 { Add(tb.m_ImagesLocked,CSize(20,21),3); tb.m_bLocked=TRUE; Go("locked",t,&tb); Add(tb.m_MenuImagesLocked,CSize(12,13),3); Go("locked+menu",t,&tb); tb.m_bLocked=FALSE; }
 { Add(Tb::m_MenuImages,CSize(12,12),4); Go("menuimages",t,&tb); Mb&mb=*new Mb; mb.Create(f); mb.InsertButton(CMFCToolBarButton(1001,1,L"b")); Tip m; m.Create(&mb); Go("menubar",m,0); }
 { CMFCToolBarEditBoxButton e(1005,2); tb.InsertButton(e); tb.hit=tb.GetCount()-1; Go("edit",t,&tb); }
 { Tip n; n.Create(f); Go("frame owner",n,0); Tip z; Go("nocreate",z,0); }
 CMFCToolBar::SetCustomizeMode(TRUE); Go("customize",t,&tb); CMFCToolBar::SetCustomizeMode(FALSE);
 tb.DestroyWindow(); Go("dead owner",t,&tb);
 END; }
