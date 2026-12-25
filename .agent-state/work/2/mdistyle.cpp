// Style changes of the MDI frame while a child is destroyed.
#include <afxwin.h>
#include <cstdio>
#include <initializer_list>
class Frame : public CMDIFrameWnd {
public:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_STYLECHANGING || message == WM_STYLECHANGED) {
            const auto* change = reinterpret_cast<const STYLESTRUCT*>(lParam);
            printf("%s %d %08lx -> %08lx\n", message == WM_STYLECHANGING ? "changing" : "changed", int(wParam), change->styleOld, change->styleNew);
        }
        return CMDIFrameWnd::WindowProc(message, wParam, lParam);
    }
    void OnUpdateFrameTitle(BOOL add) override { printf("title %d style %08lx\n", add, GetStyle()); CMDIFrameWnd::OnUpdateFrameTitle(add); }
};
class Child : public CMDIChildWnd { void PostNcDestroy() override {} };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0);
    for (DWORD extra : {DWORD(0), DWORD(FWS_ADDTOTITLE), DWORD(FWS_ADDTOTITLE | FWS_PREFIXTITLE)}) {
        auto* frame = new Frame;
        const HMENU menu = ::CreateMenu();
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(::CreatePopupMenu()), L"Window");
        frame->Create(nullptr, L"f", WS_OVERLAPPEDWINDOW | extra);
        ::SetMenu(*frame, menu);
        CREATESTRUCTW cs{}; frame->CreateClient(&cs, nullptr);
        Child child;
        child.Create(nullptr, L"c", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 99, 99), frame);
        printf("## %lx\n", extra);
        printf("destroyed %d\n", child.DestroyWindow());
        printf("style %08lx\n", frame->GetStyle());
        frame->DestroyWindow();
    }
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
