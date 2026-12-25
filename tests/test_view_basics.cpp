// The life of a view, its scroll functions, and activation of the top parent.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <cstdio>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

int views = 0;
struct Own : CScrollView {
    Own() { ++views; }
    ~Own() override { --views; }
    void OnDraw(CDC*) override {}
};
struct Document : CDocument {
    Document() { m_bAutoDelete = FALSE; }
};
struct Frame : CFrameWnd {
    void PostNcDestroy() override {}
};
struct Window : CWnd {
    void PostNcDestroy() override {}
    using CWnd::ActivateTopParent;
};

// A view deletes itself with its window, however the program made it.
void TestView(Frame& frame) {
    Document document;
    CCreateContext context;
    context.m_pCurrentDoc = &document;
    auto* view = new Own;
    CHECK(view->Create(nullptr, nullptr, WS_CHILD, CRect(0, 0, 100, 100), &frame, 77, &context));
    POSITION first = document.GetFirstViewPosition();
    CHECK(first && document.GetNextView(first) == view);

    CHECK(!view->CView::OnScroll(MAKEWORD(SB_LINEDOWN, SB_LINEDOWN), 0, TRUE));
    view->SetScrollSizes(MM_TEXT, CSize(1000, 2000));
    view->ScrollToPosition(CPoint(33, 44));
    CHECK(view->GetDeviceScrollPosition() == CPoint(33, 44));
    view->DestroyWindow();
    CHECK(!views && !document.GetFirstViewPosition());
}

void TestModalState(Frame& frame) {
    struct Access : CWnd { using CWnd::BeginModalState; using CWnd::EndModalState; };
    Window window;
    CHECK(window.Create(nullptr, nullptr, WS_CHILD, CRect(0, 0, 9, 9), &frame, 78));
    window.CWnd::BeginModalState();
    CHECK(!window.IsWindowEnabled());
    window.CWnd::EndModalState();
    CHECK(window.IsWindowEnabled());
    window.DestroyWindow();
}

// Only inside this process, because other programs may refuse to give up the foreground.
void TestActivation(Frame& frame) {
    Window popup, child, inner;
    LPCTSTR type = AfxRegisterWndClass(0);
    CHECK(popup.CreateEx(0, type, L"popup", WS_POPUP | WS_VISIBLE, 0, 0, 50, 50, frame.m_hWnd, nullptr));
    CHECK(child.Create(type, L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 20), &frame, 79));
    CHECK(inner.Create(type, L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 20), &popup, 80));
    ::SetForegroundWindow(popup.m_hWnd);
    if (::GetForegroundWindow() == popup.m_hWnd) {
        // An active popup stays in front of its owner.
        popup.ActivateTopParent();
        CHECK(::GetForegroundWindow() == popup.m_hWnd);
        inner.ActivateTopParent();
        CHECK(::GetForegroundWindow() == popup.m_hWnd);
        child.ActivateTopParent();
        CHECK(::GetForegroundWindow() == frame.m_hWnd);
        inner.ActivateTopParent();
        CHECK(::GetForegroundWindow() == frame.m_hWnd);
    }
    inner.DestroyWindow();
    child.DestroyWindow();
    popup.DestroyWindow();
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 2;
    Frame frame;
    CHECK(frame.Create(nullptr, L"view basics", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200)));
    frame.ShowWindow(SW_SHOW);
    TestView(frame);
    TestModalState(frame);
    TestActivation(frame);
    frame.DestroyWindow();
    if (!failures) std::puts("View checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
