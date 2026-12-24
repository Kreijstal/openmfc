// shared by the preview probes
#include <afxwin.h>
#include <afxext.h>
#include <afxpriv.h>
#include <afxcontrolbars.h>
#include <afxpreviewviewex.h>
#include <initializer_list>
#include <string>
#include <vector>
#include <cstdio>
#include <cstring>
bool ReplaceImport(const char* name, void* replacement, void** old=nullptr) {
    MEMORY_BASIC_INFORMATION memory{}; ::VirtualQuery(RUNTIME_CLASS(CView), &memory, sizeof(memory));
    auto* base = (BYTE*)memory.AllocationBase; auto* h = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    auto& d = h->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT]; bool found=false;
    for (auto* l = (IMAGE_IMPORT_DESCRIPTOR*)(base + d.VirtualAddress); l->Name; ++l) { auto* n=(IMAGE_THUNK_DATA*)(base+l->OriginalFirstThunk); auto* s=(IMAGE_THUNK_DATA*)(base+l->FirstThunk);
        for (; n->u1.AddressOfData; ++n,++s) { if (n->u1.Ordinal & IMAGE_ORDINAL_FLAG) continue; if (strcmp(((IMAGE_IMPORT_BY_NAME*)(base+n->u1.AddressOfData))->Name, name)) continue; DWORD o; VirtualProtect(&s->u1.Function,8,PAGE_READWRITE,&o); if(old)*old=(void*)s->u1.Function; s->u1.Function=(ULONGLONG)replacement; found=true; } }
    return found; }
HDC printer;
int WINAPI PCaps(HDC dc,int i){ if(dc==printer) switch(i){case HORZRES:return 2400;case VERTRES:return 3120;case LOGPIXELSX:case LOGPIXELSY:return 300;case PHYSICALWIDTH:return 2550;case PHYSICALHEIGHT:return 3300;case PHYSICALOFFSETX:return 75;case PHYSICALOFFSETY:return 90;case TECHNOLOGY:return DT_RASPRINTER;} return ::GetDeviceCaps(dc,i);} 
int WINAPI PEsc(HDC dc,int e,int c,LPCSTR in,LPVOID out){ if(dc!=printer||(e!=GETPHYSPAGESIZE&&e!=GETPRINTINGOFFSET)) return ::Escape(dc,e,c,in,out); *(POINT*)out=e==GETPHYSPAGESIZE?POINT{2550,3300}:POINT{75,90}; return 1; }
int failStart=0, failPage=0, failEnd=99; 
int WINAPI PStart(HDC dc,const DOCINFOW*d){ printf("   StartDoc %d %ls out %ls type %ls %lx\n",dc==printer,d->lpszDocName,d->lpszOutput,d->lpszDatatype,d->fwType); return failStart==0x7000?0:failStart?failStart:1; }
int WINAPI PStartP(HDC){ puts("   StartPage"); return failPage==0x7000?0:failPage?failPage:1; } int WINAPI PEndP(HDC){ puts("   EndPage"); return failEnd==99?1:failEnd; } int WINAPI PEnd(HDC){ puts("   EndDoc"); return 1; } int WINAPI PAbort(HDC){ puts("   AbortDoc"); return 1; }
ABORTPROC gAbort; int WINAPI PSetAbort(HDC,ABORTPROC p){ gAbort=p; puts("   SetAbortProc"); return 1; }
BOOL WINAPI PDelDC(HDC dc){ if(dc==printer) puts("   DeleteDC printer"); return ::DeleteDC(dc); }
void Hook(){ ReplaceImport("GetDeviceCaps",(void*)PCaps); ReplaceImport("Escape",(void*)PEsc); ReplaceImport("StartDocW",(void*)PStart); ReplaceImport("StartPage",(void*)PStartP); ReplaceImport("EndPage",(void*)PEndP); ReplaceImport("EndDoc",(void*)PEnd); ReplaceImport("AbortDoc",(void*)PAbort); ReplaceImport("SetAbortProc",(void*)PSetAbort); ReplaceImport("DeleteDC",(void*)PDelDC); }
void Tree(HWND w,int depth=0){ WCHAR c[80],t[80]; GetClassNameW(w,c,80); GetWindowTextW(w,t,80); std::wstring cls=c; if(cls.compare(0,4,L"Afx:")==0) cls=L"Afx:"; CRect r; GetWindowRect(w,&r); if(depth) MapWindowPoints(0,GetParent(w),(POINT*)&r,2); CWnd*o=CWnd::FromHandlePermanent(w);
 printf("%*s[%ls] '%ls' id %x st %08x ex %x vis %d en %d rect %d %d %d %d %hs\n",depth*2+2,"",cls.c_str(),t,depth?GetDlgCtrlID(w):0,GetWindowLongW(w,GWL_STYLE),GetWindowLongW(w,GWL_EXSTYLE),IsWindowVisible(w),IsWindowEnabled(w),depth?r.left:0,depth?r.top:0,depth?r.right:r.Width(),depth?r.bottom:r.Height(),o?o->GetRuntimeClass()->m_lpszClassName:"-");
 std::vector<HWND> k; for(HWND h=GetWindow(w,GW_CHILD);h;h=GetWindow(h,GW_HWNDNEXT)) k.push_back(h); for(HWND h:k) Tree(h,depth+1); }
void Pump(){ MSG m; for(int i=0;i<200&&PeekMessage(&m,0,0,0,PM_NOREMOVE);++i) { if(m.message==WM_QUIT){PeekMessage(&m,0,0,0,PM_REMOVE);continue;} AfxGetThread()->PumpMessage(); } LONG n=0; while(AfxGetThread()->OnIdle(n++)&&n<20); while(PeekMessage(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);} }
