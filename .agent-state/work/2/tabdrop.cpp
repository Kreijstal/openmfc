// The drop target of a tab control when OLE is not initialized.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
struct Target : CMFCTabDropTarget { using CMFCTabDropTarget::m_pOwner; using COleDropTarget::m_hWnd; };
struct Tabs : CMFCTabCtrl { using CMFCTabCtrl::m_DropTarget; };
static CWinAppEx app;
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0);
    for (int pass = 0; pass < 2; ++pass) {
        if (pass) printf("OleInitialize %lx\n", ::OleInitialize(nullptr));
        CWnd parent;
        parent.CreateEx(0, L"static", L"p", WS_POPUP, CRect(0, 0, 200, 200), nullptr, 0);
        Tabs tabs;
        printf("create %d\n", tabs.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 100, 100), &parent, 1));
        auto& own = static_cast<Target&>(static_cast<CMFCTabDropTarget&>(tabs.m_DropTarget));
        printf("own: owner %d window %d\n", own.m_pOwner == &tabs, own.m_hWnd == tabs.m_hWnd);
        Target other;
        printf("register again %d", other.Register(&tabs));
        printf(" owner %d window %d\n", other.m_pOwner == &tabs, other.m_hWnd == tabs.m_hWnd);
        other.Revoke();
        tabs.DestroyWindow();
        parent.DestroyWindow();
    }
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
