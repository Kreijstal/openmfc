#define NOPOS
#include "h.h"
BEGIN
  g_log=0; Frame f; f.Make(); FP p("p"); p.Make(&f,100); srand(9); auto k=[&](int a,int b){ return a+rand()%(b-a+1); };
  for(int i=0;i<1500;++i){ int hi=i<250?4:30; p.SetMinSize(CSize(k(0,hi),k(0,hi))); { CRect q(k(-9,9),k(-9,9),0,0); f.ClientToScreen(q); q.right=q.left+k(0,40); q.bottom=q.top+k(0,40); f.ScreenToClient(q); p.CWnd::MoveWindow(q);} CRect w0; p.GetWindowRect(w0); CRect a(k(-9,9),k(-9,9),0,0); a.right=a.left+k(-5,hi+3); a.bottom=a.top+k(-5,hi+3); if(k(0,3)==0) a.right=w0.right; if(k(0,3)==0) a.bottom=w0.bottom; if(k(0,4)==0) a.left=w0.left; HDWP h=0; CSize s=p.MovePane(a,0,h); CRect w1; p.GetWindowRect(w1); CSize m=p.m_sizeMin; printf("min %ld,%ld was %ld-%ld %ld-%ld to %ld-%ld %ld-%ld -> %ld-%ld %ld-%ld ret %ld %ld\n",m.cx,m.cy,w0.left,w0.right,w0.top,w0.bottom,a.left,a.right,a.top,a.bottom,w1.left,w1.right,w1.top,w1.bottom,s.cx,s.cy); }
  END; }
