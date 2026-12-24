// Replaces system functions in this process, so that a probe chooses the colours of the system and of the theme.
#pragma once
inline void HookFn(const wchar_t*dll,const char*fn,void*to){ BYTE*p=(BYTE*)GetProcAddress(GetModuleHandleW(dll),fn); if(!p){ printf("no %s\n",fn); return; } DWORD o; VirtualProtect(p,16,PAGE_EXECUTE_READWRITE,&o); p[0]=0x48;p[1]=0xb8; memcpy(p+2,&to,8); p[10]=0xff;p[11]=0xe0; FlushInstructionCache(GetCurrentProcess(),p,16); }
inline COLORREF inSys[64], inTheme[64]; inline std::map<int,COLORREF> inHint; inline bool logCalls=false; inline std::map<HTHEME,std::string> hn;
inline DWORD WINAPI hSys(int i){ if(logCalls)printf("  sys %d\n",i); return inSys[i&63]; }
inline COLORREF WINAPI hTheme(HTHEME h,int i){ if(logCalls)printf("  themesys %s %d\n",hn[h].c_str(),i); return h?inTheme[i&63]:inSys[i&63]; }
inline HRESULT WINAPI hColor(HTHEME h,int p,int s,int prop,COLORREF*c){ if(logCalls)printf("  themecolor %s %d %d %d\n",hn[h].c_str(),p,s,prop); if(!h||getenv("FAIL"))return E_HANDLE; int k=p*100000+s*10000+prop; if(!inHint.count(k))inHint[k]=RGB(rand(),rand(),rand()); *c=inHint[k]; return S_OK; }
inline void Hooks(){ HookFn(L"user32",("GetSysColor"),(void*)hSys); HookFn(L"uxtheme","GetThemeSysColor",(void*)hTheme); HookFn(L"uxtheme","GetThemeColor",(void*)hColor); }
