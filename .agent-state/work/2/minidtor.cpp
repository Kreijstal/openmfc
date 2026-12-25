// The window of a mini frame in its destructor. Microsoft's DLL deletes the
// object again there and crashes; ours does not.
#include <afxwin.h>
#include <cstdio>
static LRESULT CALLBACK Watch(int code, WPARAM wParam, LPARAM lParam) {
    const auto* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
    if (message->message == WM_DESTROY || message->message == WM_NCDESTROY || message->message == WM_CLOSE) printf("  message %x\n", message->message);
    return ::CallNextHookEx(nullptr, code, wParam, lParam);
}
class Mini : public CMiniFrameWnd { void PostNcDestroy() override { printf("  PostNcDestroy\n"); } public: ~Mini() { printf("  ~Mini\n"); } };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0);
    ::SetWindowsHookExW(WH_CALLWNDPROC, Watch, nullptr, ::GetCurrentThreadId());
    {
        Mini never;
        printf("no window\n");
    }
    HWND window;
    {
        Mini mini;
        mini.Create(nullptr, L"m", WS_POPUP | WS_CAPTION | MFS_MOVEFRAME, CRect(0, 0, 99, 99));
        window = mini;
        printf("window %d\n", window != nullptr);
    }
    printf("left %d\n", ::IsWindow(window));
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
