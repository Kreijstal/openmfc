#include "dock.h"
static void Show(MF*f,std::initializer_list<Pane*> ps){ printf("  [%s] first=%s pane=%s count=%d vis=%d cap=%ls\n",WR(f).c_str(),W(f->GetFirstVisiblePane()).c_str(),W(f->GetPane()).c_str(),f->GetPaneCount(),f->GetVisiblePaneCount(),(LPCWSTR)f->GetCaptionText()); for(auto*p:ps) printf("  %s %s parent=%s grip=%d\n",p->n,WR(p).c_str(),H(::GetParent(p->m_hWnd)).c_str(),p->Grip()); }
int main(){ Start(); Frame&fr=*new Frame; fr.Open(); fr.EnableDocking(CBRS_ALIGN_ANY); fr.Hook();
 Pane a("a"),b("b"),c("c"),d("d"); for(auto*p:{&a,&b,&c,&d}){ p->Make(&fr,100+(p-&a)); p->EnableDocking(CBRS_ALIGN_ANY); p->SetMiniFrameRTC(RUNTIME_CLASS(MF)); }
 { Quiet q; fr.DockPane(&a); fr.DockPane(&b);fr.DockPane(&c); fr.DockPane(&d); Pump(); }
 puts("float a"); a.FloatPane(CRect(300,200,500,400)); MF*f=MF::last; Pump(); Show(f,{&a});
 puts("add b"); BOOL r=b.DockToWindow(&a,CBRS_ALIGN_BOTTOM); printf("%d\n",r); Pump(); Show(f,{&a,&b});
 puts("float c"); c.FloatPane(CRect(500,100,650,280)); MF*g=MF::last; Pump(); Show(g,{&c});
 puts("AddPane d"); { d.SetParent(f); f->AddPane(&d);} Pump(); Show(f,{&a,&b,&d});
 puts("hide b"); b.ShowPane(FALSE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&d});
 puts("hide a"); a.ShowPane(FALSE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&d});
 puts("show b"); b.ShowPane(TRUE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&d});
 puts("show a"); a.ShowPane(TRUE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&d});
 puts("size"); f->SetWindowPos(0,0,0,300,350,SWP_NOMOVE|SWP_NOZORDER); Pump(); Show(f,{&a,&b,&d});
 puts("minmax"); MINMAXINFO m{}; f->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("%ld %ld max %ld\n",m.ptMinTrackSize.x,m.ptMinTrackSize.y,m.ptMaxTrackSize.x);
 puts("remove d"); f->RemovePane(&d); Pump(); Show(f,{&a,&b,&d});
 puts("remove d again"); f->RemovePane(&d); Pump();
 puts("dblclick"); f->OnDockToRecentPos(); Pump(); printf("%d %s %s\n",MF::count,WR(&a).c_str(),WR(&b).c_str());
 puts("close g"); g->SendMessage(WM_CLOSE); Pump(); printf("%s\n",WR(&c).c_str());
 Done(); }
