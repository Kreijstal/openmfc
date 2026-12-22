#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxglobalutils.h>
#include <cstdio>
#include <initializer_list>
CWinAppEx app;
struct U : CGlobalUtils { using CGlobalUtils::GetSystemBorders; };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 for(int i:{5,6,7,8,32,33,45,46,92,31,30,51,53,4}) printf("@metric %d = %d\n",i,GetSystemMetrics(i));
 U u; const DWORD bits[]={WS_BORDER,WS_DLGFRAME,WS_THICKFRAME,WS_SYSMENU,WS_MINIMIZEBOX,WS_MAXIMIZEBOX,WS_MAXIMIZE,WS_CHILD,WS_POPUP}; int last=-1;
 for(int m=0;m<512;++m){ DWORD s=0; for(int b=0;b<9;++b) if(m>>b&1) s|=bits[b]; CSize z=u.GetSystemBorders(s); int v=z.cx*100+z.cy; if(v!=last||(s&~(DWORD)WS_CAPTION)==0) printf("@b %08lx=%d,%d\n",s,z.cx,z.cy); last=v; }
 printf("@dwm %d\n",GetGlobalData()->IsDwmCompositionEnabled()); }
