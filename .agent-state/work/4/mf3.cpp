#include "mf.h"
// Replaces the Windows function Escape in this process to see which DC a call names.
static HDC gOut=(HDC)0x111,gAt=(HDC)0x222; static char lg[256]; static int retOut,retAt;
int WINAPI MyEscape(HDC h,int e,int c,LPCSTR in,LPVOID o){ sprintf(lg+strlen(lg),"%s ",h==gOut?"out":h==gAt?"attr":h?"?":"null"); return h==gOut?retOut:retAt; }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 BYTE*p=(BYTE*)GetProcAddress(GetModuleHandleW(L"gdi32"),"Escape"); DWORD old; VirtualProtect(p,16,PAGE_EXECUTE_READWRITE,&old); p[0]=0x48;p[1]=0xb8; *(void**)(p+2)=(void*)&MyEscape; p[10]=0xff;p[11]=0xe0;
 M m;
 for(int mode=0;mode<4;++mode){ m.m_hDC=mode==3?0:gOut; m.m_hAttribDC=mode==1?0:mode==2?gOut:gAt; printf("== mode %d\n",mode); char last[300]=""; int from=0; for(int e=-5;e<70000;++e){ char cur[300]=""; int n=0; for(int r1:{-1,0,1,5})for(int r2:{-2,0,1,7}){ lg[0]=0; retOut=r1;retAt=r2; int r=m.Escape(e,0,0,0); if(!n++)strcpy(cur,lg); sprintf(cur+strlen(cur),"%d,",r); } if(strcmp(cur,last)){ if(last[0])printf("%d..%d: %s\n",from,e-1,last); strcpy(last,cur); from=e; } } printf("%d..: %s\n",from,last); }
 m.m_hDC=0;m.m_hAttribDC=0; END; }
