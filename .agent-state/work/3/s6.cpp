#include "o3.h"
#include "hook.h"
CWinApp theApp; static const wchar_t*P,*C; static bool lg=false;
static HRESULT WINAPI Nm(LPWSTR f,int n,LPWSTR c,int nc,LPWSTR s,int ns){ if(lg)printf("  name %d %d %d\n",f?n:-1,c?nc:-1,s?ns:-1); if(f)lstrcpynW(f,P,n); if(c)lstrcpynW(c,C,nc); if(s)lstrcpynW(s,L"NormalSize",ns); return S_OK; }
static HRESULT WINAPI Dp(LPCWSTR f,LPCWSTR p,LPWSTR b,int n){ if(lg)printf("  doc %ls %ls\n",f,p); lstrcpynW(b,L"Luna",n); return S_OK; }
int main(){ Start(); HookFn(L"uxtheme","GetCurrentThemeName",(void*)Nm); HookFn(L"uxtheme","GetThemeDocumentationProperty",(void*)Dp); P=C=L"x"; M3 m; m.useOwn=false; lg=true;
 for(auto p:{L"C:\\W\\luna\\luna.msstyles",L"C:\\W\\Luna\\Luna.msstyles",L"C:\\W\\LUNA.MSSTYLES",L"luna.msstyles",L"C:\\W\\luna.theme",L"luna",L"C:\\W\\Luna\\luna",L"Luna.msstyles",L"C:/W/luna.msstyles"})for(auto c:{L"NormalColor",L"normalcolor",L"HomeStead",L"Metallic",L"x"}){ P=p;C=c; printf("%ls %ls -> %d\n",p,c,(int)m.GetStandardWindowsTheme()); }
 puts("END"); Quit(); }
