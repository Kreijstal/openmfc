#include "dock.h"
extern "C" { }
struct V:CPaneDivider{ int AddPaneContainer(CPaneContainerManager&,BOOL)override{ return 1111;} int AddPaneContainer(CDockablePane*,CPaneContainerManager&,DWORD)override{return 2222;} };
int main(){ setvbuf(stdout,0,_IONBF,0); V v; void**t=*(void***)&v; void*a,*b; { int (V::*p)(CPaneContainerManager&,BOOL)=0; } for(int i=155;i<172;++i){ BYTE*c=(BYTE*)t[i]; int r=0; __try{ if(c[0]==0xE9)c+=5+*(int*)(c+1); for(int k=0;k<40;++k){ int x=*(int*)(c+k); if(x==1111||x==2222){r=x;break;} } }__except(1){} if(r)printf("%d %s\n",i,r==1111?"manager":"pane"); } Done(); }
