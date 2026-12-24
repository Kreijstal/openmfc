#include "tbmake.h"
#include "algo.h"
static std::string Show(std::vector<TBBUTTON>&d){ std::string q; for(auto&b:d)q+=(b.fsState&TBSTATE_WRAP?'|':'.'); return q; }
int main(){ CFrameWnd*f=Init(); TB t; t.CreateEx(f); srand(77); int bad[4]={};
 for(int it=0;it<60000;++it){ if(it%500==0){gBtn=CSize(rand()%50+1,rand()%50+1); t.SetSizes(gBtn,CSize(1,1));} char s[16]; int n=rand()%13; const char*set=it%3==0?"bbbs":it%3==1?"bbbbssccShHXCwWE":"bbbbsc"; for(int i=0;i<n;++i)s[i]=set[rand()%strlen(set)]; s[n]=0; auto o=Make(s); 
  { CSize a=t.CalcSize(o.data(),n),b=Meas(o.data(),n); if(a!=b&&bad[0]++<10)printf("size %s: %d %d mine %d %d\n",s,a.cx,a.cy,b.cx,b.cy); }
  int w=rand()%600-5; { auto d=o,e=o; int a=t.WrapToolBar(d.data(),n,w),b=Wrap_(e.data(),n,w); if((a!=b||Show(d)!=Show(e))&&bad[1]++<20)printf("wrap %s %d: %d %s mine %d %s\n",s,w,a,Show(d).c_str(),b,Show(e).c_str()); }
  for(int v=0;v<2;++v){ auto d=o,e=o; t.SizeToolBar(d.data(),n,w,v); Size_(e.data(),n,w,v); if(Show(d)!=Show(e)&&bad[2+v]++<20){CSize a=Meas(d.data(),n),b=Meas(e.data(),n); printf("sizetb v%d %s %d: %s %d %d mine %s %d %d\n",v,s,w,Show(d).c_str(),a.cx,a.cy,Show(e).c_str(),b.cx,b.cy);} }
 } printf("bad %d %d %d %d\n",bad[0],bad[1],bad[2],bad[3]); END; }
