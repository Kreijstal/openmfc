#include "o3.h"
CWinApp theApp;
int main(){ Start(); int f[][2]={{0,0},{25,0},{0,25},{45,45},{10,60},{50,50},{30,0}}; for(int h=0;h<2;++h)for(auto&q:f)for(int n:{10,20,21}){ Can c; CDrawingManager d(c); CRect r(0,0,h?5:n,h?n:5); d.FillGradient(r,RGB(0,0,0),RGB(200,100,0),h,q[0],q[1]); printf("horz%d flat %d %d n%d:",h,q[0],q[1],n); for(int i=0;i<n;++i)printf(" %d",GetRValue(h?c.At(1,n-1-i):c.At(i,1))); puts(""); } Quit(); }
