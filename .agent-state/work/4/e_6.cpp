#include "ed.h"
static HWND H[9]; static const char*N[9]={"e","e2","c1","c2","bar","frame","btnF","btnT","btnT0"};
static const char*Foc(){HWND h=GetFocus(); for(int i=0;i<9;i++)if(H[i]&&H[i]==h)return N[i]; return h?"?":"null";}
int main(){ START AfxOleInit(); Fr*f=new FL; theApp.m_pMainWnd=f; f->ShowWindow(SW_SHOW); TL*t=new TL; t->Create(f,WS_CHILD|WS_VISIBLE|CBRS_TOP,77); 
 HWND bT0=CreateWindowW(L"BUTTON",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,5,5,t->m_hWnd,(HMENU)901,0,0);
 CBB c(500,CBS_DROPDOWN|WS_CHILD|WS_VISIBLE); t->InsertButton(c); CBB c2(502,CBS_DROPDOWN|WS_CHILD|WS_VISIBLE); t->InsertButton(c2); f->RecalcLayout(); CBB*b=(CBB*)t->GetButton(0),*b2=(CBB*)t->GetButton(1); ED*e=(ED*)b->m_pWndEdit,*e2=(ED*)b2->m_pWndEdit;
 HWND bF=CreateWindowW(L"BUTTON",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,5,5,f->m_hWnd,(HMENU)902,0,0); HWND bT=CreateWindowW(L"BUTTON",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,5,5,t->m_hWnd,(HMENU)903,0,0);
 HWND hh[]={e->m_hWnd,e2->m_hWnd,b->m_pWndCombo->m_hWnd,b2->m_pWndCombo->m_hWnd,t->m_hWnd,f->m_hWnd,bF,bT,bT0}; memcpy(H,hh,sizeof hh);
 printf("combo style %x parent of edit bar %d combo %d\n",GetWindowLong(H[2],GWL_STYLE),GetParent(H[0])==H[4],GetParent(H[0])==H[2]);
 for(int mode=0;mode<5;mode++){ if(mode==1)::ShowWindow(bT0,SW_HIDE); if(mode==2)::ShowWindow(bT,SW_HIDE); if(mode==3)e2->ModifyStyle(0,WS_TABSTOP); if(mode==4)e->ModifyStyle(0,WS_TABSTOP);
  for(int sh=0;sh<2;sh++)for(int w=0;w<2;w++){ ED*x=w?e2:e; x->SetFocus(); BYTE ks[256]={}; ks[VK_SHIFT]=sh?0x80:0; SetKeyboardState(ks); MSG m{x->m_hWnd,WM_KEYDOWN,VK_TAB,1}; int r=x->PreTranslateMessage(&m); printf("mode %d shift%d from %s -> r%d %s\n",mode,sh,w?"e2":"e",r,Foc()); ks[VK_SHIFT]=0; SetKeyboardState(ks);} }
 { CDialog*dp=0; } 
 DONE }
