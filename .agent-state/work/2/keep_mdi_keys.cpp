// CMDIFrameWnd::PreTranslateMessage: the accelerators of the active child,
// then those of the frame, then the keys of Windows for child windows.
#include <afxwin.h>
#include <afxext.h>
#include <cstdio>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

UINT frameCommand = 0, childCommand = 0;

struct Child final : CMDIChildWnd {
    HACCEL special = nullptr;
    HACCEL GetDefaultAccelerator() override { return special ? special : CMDIChildWnd::GetDefaultAccelerator(); }
    BOOL OnCommand(WPARAM wParam, LPARAM lParam) override { childCommand = LOWORD(wParam); return CMDIChildWnd::OnCommand(wParam, lParam); }
};

struct Main final : CMDIFrameWnd {
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        if (!create.hMenu) {
            create.hMenu = ::CreateMenu();
            ::AppendMenu(create.hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(::CreatePopupMenu()), L"Window");
        }
        return CMDIFrameWnd::PreCreateWindow(create);
    }
    BOOL OnCommand(WPARAM wParam, LPARAM lParam) override { frameCommand = LOWORD(wParam); return CMDIFrameWnd::OnCommand(wParam, lParam); }
};

HACCEL MakeAccelerators(WORD key, WORD command) {
    ACCEL entry = {FVIRTKEY, key, command};
    return ::CreateAcceleratorTable(&entry, 1);
}

void SetControlKey(bool down) {
    BYTE keys[256];
    CHECK(::GetKeyboardState(keys));
    keys[VK_CONTROL] = down ? 0x80 : 0;
    CHECK(::SetKeyboardState(keys));
}

BOOL Send(CWnd* frame, UINT message, WPARAM key) {
    frameCommand = childCommand = 0;
    MSG entry = {frame->m_hWnd, message, key, 1};
    const BOOL result = frame->PreTranslateMessage(&entry);
    for (MSG next; ::PeekMessage(&next, nullptr, WM_SYSCOMMAND, WM_SYSCOMMAND, PM_REMOVE);) ::DispatchMessage(&next);
    return result;
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    Main* frame = new Main;
    CHECK(frame->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400)));
    app.m_pMainWnd = frame;
    Child* first = new Child;
    Child* second = new Child;
    const DWORD style = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW;
    CHECK(first->Create(nullptr, L"First", style, CRect(0, 0, 200, 100), frame));
    CHECK(second->Create(nullptr, L"Second", style, CRect(50, 50, 250, 150), frame));
    CHECK(frame->MDIGetActive() == second);

    frame->m_hAccelTable = MakeAccelerators(VK_F8, 700);
    first->m_hAccelTable = MakeAccelerators(VK_F9, 701);
    second->m_hAccelTable = MakeAccelerators(VK_F9, 702);
    CHECK(Send(frame, WM_KEYDOWN, VK_F8) && frameCommand == 700);
    CHECK(Send(frame, WM_KEYDOWN, VK_F9) && frameCommand == 702 && childCommand == 702);
    // Also from the child: the frame gets the command.
    CHECK(Send(first, WM_KEYDOWN, VK_F9) && frameCommand == 701);
    CHECK(!Send(first, WM_KEYDOWN, VK_F8) && !frameCommand);
    second->special = MakeAccelerators(VK_F7, 703);
    CHECK(Send(frame, WM_KEYDOWN, VK_F7) && frameCommand == 703 && !Send(frame, WM_KEYDOWN, VK_F9));
    CHECK(!Send(frame, WM_KEYDOWN, 'A') && !Send(frame, WM_MOUSEMOVE, 0) && !frameCommand);

    SetControlKey(true);
    CHECK(Send(frame, WM_KEYDOWN, VK_F6) && frame->MDIGetActive() == first);
    CHECK(Send(frame, WM_KEYDOWN, VK_F6) && frame->MDIGetActive() == second);
    CHECK(!Send(frame, WM_KEYUP, VK_F6));
    SetControlKey(false);
    CHECK(!Send(frame, WM_KEYDOWN, VK_F6) && frame->MDIGetActive() == second);

    app.m_pMainWnd = nullptr;
    frame->DestroyWindow();
    std::printf(failures ? "MDI keys: %d failures\n" : "MDI keys: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
