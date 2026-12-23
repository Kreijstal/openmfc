// Probe: what happens to the list of a property when it loses the focus.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxpropertygridctrl.h>
#include <cstdio>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}

#define CHECK_(x) (void)0
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)
namespace { CWinAppEx app; }
struct Prop:CMFCPropertyGridProperty{ using CMFCPropertyGridProperty::CMFCPropertyGridProperty; CComboBox*Combo(){return m_pWndCombo;} BOOL OnEditKillFocus()override{ std::puts("  OnEditKillFocus"); return CMFCPropertyGridProperty::OnEditKillFocus(); } BOOL OnKillFocus(CWnd*w)override{ std::puts("  OnKillFocus"); return CMFCPropertyGridProperty::OnKillFocus(w);} BOOL OnEndEdit()override{ std::puts("  OnEndEdit"); return CMFCPropertyGridProperty::OnEndEdit();} void OnDestroyWindow()override{ std::puts("  OnDestroyWindow"); CMFCPropertyGridProperty::OnDestroyWindow();} };
struct Grid:CMFCPropertyGridCtrl{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_COMMAND) std::printf("  command %d code %d\n",LOWORD(w),HIWORD(w)); if(m==WM_KILLFOCUS||m==WM_SETFOCUS) std::printf("  grid %s\n",m==WM_KILLFOCUS?"killfocus":"setfocus"); return CMFCPropertyGridCtrl::WindowProc(m,w,l); } };
int main(){ std::setvbuf(stdout,nullptr,_IONBF,0); if(!AfxWinInit(::GetModuleHandle(nullptr),nullptr,::GetCommandLine(),0)) return 9; static CWnd host; host.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(0,0,400,300),nullptr,0); static CButton other; other.Create(L"b",WS_CHILD|WS_VISIBLE,CRect(0,220,50,240),&host,9); static Grid grid; std::printf("create %d\n",grid.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,300,200),&host,5)); Prop*b=new Prop(L"Flag",COleVariant((short)0,VT_BOOL)); grid.AddProperty(b); host.SetForegroundWindow(); 
 for(int way=0;way<3;++way){ grid.SetCurSel(b); std::printf("way %d edit %d\n",way,grid.EditItem(b,nullptr)); HWND combo=b->Combo()?b->Combo()->m_hWnd:nullptr; if(way==1&&combo) ::SendMessageW(combo,CB_SHOWDROPDOWN,TRUE,0); ::SetFocus(combo); std::printf(" combo %d focus %d\n",combo!=nullptr,::GetFocus()==combo); ::SetFocus(way==2?other.m_hWnd:host.m_hWnd); std::printf(" after: combo alive %d in place %d focus host %d\n",::IsWindow(combo),b->IsInPlaceEditing(),::GetFocus()==host.m_hWnd); MSG m; while(::PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) ::DispatchMessageW(&m); std::printf(" idle: combo alive %d in place %d\n",::IsWindow(combo),b->IsInPlaceEditing()); grid.EndEditItem(FALSE); }
 std::puts("combo focus passed"); ::TerminateProcess(::GetCurrentProcess(),0); }
