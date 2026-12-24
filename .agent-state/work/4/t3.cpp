#include "tbmake.h"
int main(){ CFrameWnd*f=Init(); TB t; t.CreateEx(f);
 for(const char*s:{"","bbbbbbb","bbsbbsbb","bbbsbbbb","bCb","CC","bbcbbcbb","bwbwb","ssss"}) for(int v=0;v<2;++v) { std::string p; for(int w=-30;w<240;w++){ auto d=Make(s); t.SizeToolBar(d.data(),d.size(),w,v); CSize z=t.CalcSize(d.data(),d.size()); std::string q; for(auto&b:d)q+=(b.fsState&TBSTATE_WRAP?'|':'.'); q+=" "+std::to_string(z.cx)+" "+std::to_string(z.cy); if(q!=p) printf("%-9s v%d %d: %s\n",s,v,w,q.c_str()); p=q; } }
 END; }
