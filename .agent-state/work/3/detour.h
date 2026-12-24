// replaces a system function for a while (first bytes are patched)
struct Detour { BYTE* at; BYTE old[14]; void* to; Detour(const wchar_t*d,const char*n,void*t):to(t){ at=(BYTE*)GetProcAddress(LoadLibraryW(d),n); memcpy(old,at,14); Set(true);} void Set(bool b){ DWORD o; VirtualProtect(at,14,PAGE_EXECUTE_READWRITE,&o); BYTE j[14]={0xff,0x25,0,0,0,0}; memcpy(j+6,&to,8); memcpy(at,b?j:old,14); VirtualProtect(at,14,o,&o);} };
#define ORIG(d,call) (d->Set(false), [&]{ auto r__=call; d->Set(true); return r__; }())
