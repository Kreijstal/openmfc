// Desktop alert creation, layout, link delivery and self-owned window lifetime.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxdesktopalertwnd.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct Owner : CWnd {
    int closed = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_ON_CLOSEPOPUPWINDOW) {
            CHECK(!wp && lp && ::IsWindow(reinterpret_cast<CMFCDesktopAlertWnd*>(lp)->m_hWnd));
            ++closed;
        }
        return CWnd::WindowProc(message, wp, lp);
    }
};
int destroyed = 0;
struct Alert : CMFCDesktopAlertWnd {
    int links = 0;
    int before = 0;
    ~Alert() override { ++destroyed; }
    BOOL OnBeforeShow(CPoint& point) override {
        ++before;
        CHECK(point == CPoint(55, 43));
        return TRUE;
    }
    BOOL OnClickLinkButton(UINT id) override {
        CHECK(id == 412);
        ++links;
        return TRUE;
    }
    void check(Owner& frame, BOOL compact) {
        CHECK(GetAutoCloseTime() == 3000 && GetTransparency() == 255);
        CHECK(GetLastPos() == CPoint(-1, -1) && HasSmallCaption());
        CHECK(GetAnimationType() == CMFCPopupMenu::NO_ANIMATION && GetAnimationSpeed() == 30);
        SetAnimationSpeed(1);
        CHECK(GetAnimationSpeed() == 2);
        SetAnimationSpeed(250);
        CHECK(GetAnimationSpeed() == 2);
        SetAutoCloseTime(0);
        SetSmallCaption(compact);
        CMFCDesktopAlertWndInfo info;
        info.m_strText = L"Hello";
        info.m_strURL = L"Click me";
        info.m_nURLCmdID = 412;
        CHECK(CMFCDesktopAlertWnd::Create(&frame, info, nullptr, CPoint(55, 43)));
        CHECK(before == 1 && m_pWndOwner == &frame && m_pWndDlg);
        CHECK(m_bAnimationIsDone && m_btnClose.GetSafeHwnd());
        CHECK(m_btnClose.IsCloseButton() && !!m_btnClose.IsCaptionButton() == !compact);
        CHECK(!m_btnMenu.GetSafeHwnd());
        CHECK(GetLastPos() == CPoint(55, 43));
        CHECK(GetDialogSize() == CSize(0, 0));
        auto size = m_pWndDlg->GetDlgSize();
        CHECK(size.cx > 20 && size.cy > 20);
        CHECK(GetCaptionRect().Height() == GetCaptionHeight());
        if (compact) CHECK(GetCaptionHeight() == 7 && m_FinalSize.cx > size.cx + 2);
        else CHECK(GetCaptionHeight() >= ::GetSystemMetrics(SM_CYSMCAPTION) && m_FinalSize.cx == size.cx + 2);
        CHECK(m_FinalSize.cy == size.cy + 2 + GetCaptionHeight());
        HWND link = ::GetDlgItem(m_pWndDlg->m_hWnd, 412);
        CHECK(link && ::IsWindowVisible(link));
        m_pWndDlg->SendMessage(WM_COMMAND, MAKEWPARAM(412, BN_CLICKED), reinterpret_cast<LPARAM>(link));
        CHECK(links == 1);
        StartWindowMove();
        CHECK(m_bMoving && ::GetCapture() == m_hWnd);
        SendMessage(WM_CANCELMODE);
        CHECK(!m_bMoving && ::GetCapture() != m_hWnd);
    }
    void close() {
        HWND hwnd = m_hWnd;
        CHECK(ProcessCommand(m_btnClose.m_hWnd));
        CHECK(!::IsWindow(hwnd));
    }
    void animate(Owner& frame) {
        SetAnimationType(CMFCPopupMenu::FADE);
        SetAnimationSpeed(2);
        SetAutoCloseTime(0);
        CMFCDesktopAlertWndInfo info;
        info.m_strText = L"Animated";
        CHECK(Create(&frame, info, nullptr, CPoint(55, 43)));
        for (int step = 0; step < 20 && !m_bAnimationIsDone; ++step) {
            ::UpdateWindow(m_hWnd);
            SendMessage(WM_TIMER, 0xec0f);
        }
        CHECK(m_bAnimationIsDone && ::IsWindowVisible(m_pWndDlg->m_hWnd));
    }
};
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&init));
    Owner frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
                         CRect(0, 0, 320, 200), nullptr, 0));
    CObject* factory = RUNTIME_CLASS(CMFCDesktopAlertDialog)->CreateObject();
    CHECK(factory && factory->IsKindOf(RUNTIME_CLASS(CMFCDesktopAlertDialog)));
    delete factory;
    for (int compact = 0; compact < 2; ++compact) {
        auto* alert = new Alert;
        alert->check(frame, compact);
        alert->close();
        CHECK(frame.closed == compact + 1 && destroyed == compact + 1);
    }
    auto* animated = new Alert;
    animated->animate(frame);
    animated->SendMessage(WM_CLOSE);
    CHECK(frame.closed == 3 && destroyed == 3);
    std::puts("Feature pack alert tests passed");
}
