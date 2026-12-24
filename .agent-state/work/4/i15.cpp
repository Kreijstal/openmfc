#include "img.h"
int main(){ START { I a,b; Reset(a,4,1); Reset(b,24,2); D("b",b,1); a.AddImage(b,1); D("a",a,1);} {I a,b; Reset(a,24,1,4,4); Reset(b,24,1,4,2); a.AddImage(b,0); D("short",a,1); a.Clear(); Reset(a,24,1,4,2); Reset(b,24,1,4,4); a.AddImage(b,0); D("tall",a,1);  }
 for(int d:{4,24,32})for(int s:{1,4,24,32})for(int hh:{2,4}){ I a; Reset(a,d,1,4,3); a.AddImage(Mk(4,hh,s),TRUE); printf("%d<-%d h%d",d,s,hh); D("",a);}
 DONE }
