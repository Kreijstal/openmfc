#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) {f->M(" "); WR(" f",h);} else puts(" dead"); }
void Dump(CMemFile& m){ UINT n=(UINT)m.GetLength(); BYTE*b=m.Detach(); for(UINT i=0;i<n;++i) printf("%02x%s",b[i],i%4==3?" ":""); printf(" len %d\n",n); m.Attach(b,n); }
int main(){ MakeMain(); SetCursorPos(1200,900); PaneX*p; QUIET(p=MakePane(101)); g_log=true; F* f=MkP(p); HWND h=*f; f->ShowWindow(SW_SHOWNOACTIVATE); f->M("start");
 #define SAVE(m) { CArchive ar(&m,CArchive::store); TRY(f->Serialize(ar)); ar.Close(); Dump(m); }
 CMemFile m1; SAVE(m1); f->SetRollUpTimer(); f->OnCheckRollState(); f->Pin(TRUE); CMemFile m2; SAVE(m2); f->ShowWindow(SW_HIDE); CMemFile m3; SAVE(m3); { F*g=Mk(); CMemFile m; CArchive ar(&m,CArchive::store); g->Serialize(ar); ar.Close(); Dump(m); g->DestroyWindow(); }
 QUIET(p->DestroyWindow());
 for(CMemFile*m:{&m1,&m2,&m3}) for(int st=0;st<3;++st) { printf("== load st%d\n",st); PaneX*q; QUIET(q=MakePane(101); if(st) g_main->DockPane(q); if(st==2) q->RV(TRUE)); m->SeekToBegin(); CArchive ar(m,CArchive::load); F*g=new F; f=g; F::m_pParentWndForSerialize=g_main; QUIET(g->Serialize(ar)); h=g->m_hWnd; printf("recentvis %d\n",q->GetRecentVisibleState());
   ST("setdockstate", g->SetDockState(&g_main->DM())); if(IsWindow(h)){ g->R("s"); g->Btns(); CString s; g->GetWindowText(s); printf("[%ls] pane %d vis%d\n",(LPCTSTR)s,g->GetPane()==q,q->GetStyle()>>28&1); ST("delayshow", g_main->DM().ShowDelayShowMiniFrames(TRUE)); QUIET(g->DestroyWindow()); } }
 { puts("== toolbar"); CMFCToolBar*t=new CMFCToolBar; t->Create(g_main,AFX_DEFAULT_TOOLBAR_STYLE,101); t->SetWindowText(L"Tools"); t->EnableDocking(CBRS_ALIGN_ANY); g_main->DockPane(t); m2.SeekToBegin(); CArchive ar(&m2,CArchive::load); F*g=new F; f=g; QUIET(g->Serialize(ar)); h=g->m_hWnd; ST("setdockstate", g->SetDockState(&g_main->DM())); if(IsWindow(h)){ g->R("s"); g->Btns(); CRect r; t->GetWindowRect(r); printf("tb %dx%d par%d vis%d\n",r.Width(),r.Height(),t->GetParent()==g,t->GetStyle()>>28&1); } }
 QUIET(p=MakePane(150)); F*g=MkP(p); f=g; h=*g; puts("== saving"); ST("save", printf("%d\n",g->SaveState(L"Sec",7))); ST("load", printf("%d\n",g->LoadState(L"Sec",7))); ST("save def", printf("%d\n",g->SaveState(0,-1)));
 puts("== delay"); g->ShowWindow(SW_HIDE); g->SetDelayShow(TRUE); ST("dm show", g_main->DM().ShowDelayShowMiniFrames(TRUE)); g->SetDelayShow(TRUE); g->ShowWindow(SW_SHOWNA); ST("dm hide",g_main->DM().ShowDelayShowMiniFrames(FALSE)); 
 END; }
