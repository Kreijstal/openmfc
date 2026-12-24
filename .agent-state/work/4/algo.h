#define max(a,b) ((a)>(b)?(a):(b))
static CSize gBtn(23,22);
static int W_(const TBBUTTON&b){ return b.fsStyle&TBSTYLE_SEP? b.iBitmap: gBtn.cx; }
static CSize Meas(const TBBUTTON*v,int n){ CPoint c(0,0); CSize m(0,0); for(int i=0;i<n;++i){ auto&b=v[i]; if(b.fsState&TBSTATE_HIDDEN)continue; bool sep=b.fsStyle&TBSTYLE_SEP; bool wrap=b.fsState&TBSTATE_WRAP;
  if(sep){ if(wrap)c.y+=gBtn.cy+b.iBitmap; else c.x+=b.iBitmap; m.cx=max(m.cx,c.x); m.cy=max(m.cy,c.y);} else { c.x+=gBtn.cx; m.cx=max(m.cx,c.x); m.cy=max(m.cy,c.y+gBtn.cy); if(wrap)c.y+=gBtn.cy; }
  if(wrap)c.x=0; } return m; }
static int Wrap_(TBBUTTON*v,int n,int w){ int rows=1; int x=0; int start=0; for(int i=0;i<n;++i){ v[i].fsState&=~TBSTATE_WRAP; if(v[i].fsState&TBSTATE_HIDDEN)continue; bool sep=v[i].fsStyle&TBSTYLE_SEP; int dx=W_(v[i]);

  if(x+dx>w){ int at=-1; if(sep&&!v[i].idCommand)at=i; else { for(int j=i-1;j>=start&&at<0;--j) if((v[j].fsStyle&TBSTYLE_SEP)&&!v[j].idCommand&&!(v[j].fsState&TBSTATE_HIDDEN))at=j; for(int j=i-1;j>=start&&at<0;--j) if(!(v[j].fsStyle&TBSTYLE_SEP)&&!(v[j].fsState&TBSTATE_HIDDEN))at=j; }
    if(at>=0){ v[at].fsState|=TBSTATE_WRAP; ++rows; start=at+1; i=at; x=0; continue; } }
  x+=dx; } return rows; }
static void Size_(TBBUTTON*v,int n,int len,BOOL vert){ if(!n)return; 
  if(!vert){ int rows=Wrap_(v,n,len); (void)rows; }
  Wrap_(v,n,0); CSize lo=Meas(v,n); Wrap_(v,n,32767); CSize hi=Meas(v,n); int target=len;
  if(!vert){ if(len<lo.cx){ Wrap_(v,n,lo.cx); return; } if(len>=hi.cx){ return;} Wrap_(v,n,len); target=Meas(v,n).cy; }
  else { if(len<hi.cy)return; if(len>lo.cy){ Wrap_(v,n,lo.cx); return; } }
  int a=lo.cx,b=hi.cx; while(a<b){ int m=(a+b)/2; Wrap_(v,n,m); CSize s=Meas(v,n); if(vert&&s.cy==target)return; if(s.cy>target)a=m+1; else b=m; } Wrap_(v,n,a); }
