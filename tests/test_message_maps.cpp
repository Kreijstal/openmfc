// Messages that reach a handler of the library through its message maps.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxpriv.h>
#include <afxcontrolbars.h>
#include <shlobj.h>
#include <cstdio>
#include <string>

namespace test {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string events;
bool Happened(const char* event) { return events.find(event) != std::string::npos; }

BOOL allowClose = TRUE;
class Document : public CDocument {
    DECLARE_DYNCREATE(Document)
public:
    ~Document() override { events += "~document "; }
    BOOL SaveModified() override { events += "save "; return allowClose; }
};
IMPLEMENT_DYNCREATE(Document, CDocument)

class View : public CView {
    DECLARE_DYNCREATE(View)
public:
    void OnDraw(CDC*) override {}
    void OnActivateView(BOOL activate, CView* view, CView* old) override {
        events += activate ? "view+ " : "view- ";
        CView::OnActivateView(activate, view, old);
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_HSCROLL) events += "hscroll ";
        return CView::WindowProc(message, wp, lp);
    }
};
IMPLEMENT_DYNCREATE(View, CView)

class Child : public CMDIChildWnd {
    DECLARE_DYNCREATE(Child)
public:
    ~Child() override { events += "~child "; }
};
IMPLEMENT_DYNCREATE(Child, CMDIChildWnd)

class Template : public CMultiDocTemplate {
public:
    using CMultiDocTemplate::CMultiDocTemplate;
    void LoadTemplate() override {}
    CFrameWnd* CreateNewFrame(CDocument* document, CFrameWnd* other) override {
        CCreateContext context;
        context.m_pCurrentDoc = document;
        context.m_pCurrentFrame = other;
        context.m_pNewViewClass = RUNTIME_CLASS(View);
        auto* frame = new Child;
        events += "frame ";
        return frame->Create(nullptr, L"child", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 99, 99),
            static_cast<CMDIFrameWnd*>(AfxGetMainWnd()), &context) ? frame : nullptr;
    }
    int Count() const {
        int count = 0;
        for (POSITION position = GetFirstDocPosition(); position; ++count) GetNextDoc(position);
        return count;
    }
};

class App : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
    using CWinAppEx::m_bSaveState;
    BOOL SaveAllModified() override { events += "saveall "; return CWinAppEx::SaveAllModified(); }
    CDocument* OpenDocumentFile(LPCTSTR path) override { events += "open:" + std::string(CStringA(path)) + " "; return nullptr; }
    void WinHelpInternal(DWORD_PTR data, UINT) override { help = data; }
    DWORD_PTR help = 0;
} app;

class Frame : public CMDIFrameWnd {
public:
    using CFrameWnd::m_nFlags;
    using CFrameWnd::m_nIDHelp;
    using CFrameWnd::m_nIDLastMessage;
    using CFrameWnd::m_nIDTracking;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_ACTIVATETOPLEVEL) events += "toplevel ";
        if (message == WM_COMMAND && LOWORD(wp) == ID_HELP) events += "help ";
        return CMDIFrameWnd::WindowProc(message, wp, lp);
    }
    // The frame has no menu for a client window yet. main creates the client.
    BOOL OnCreateClient(LPCREATESTRUCT, CCreateContext*) override { return TRUE; }
};

struct CommandUI : CCmdUI {
    int enabled = -1, checked = -1;
    void Enable(BOOL on) override { enabled = on; m_bEnableChanged = TRUE; }
    void SetCheck(int check) override { checked = check; }
    void SetText(LPCTSTR) override {}
    BOOL Ask(CCmdTarget& target, UINT id) {
        m_nID = id;
        m_nIndexMax = 1;
        enabled = checked = -1;
        return target.OnCmdMsg(id, CN_UPDATE_COMMAND_UI, this, nullptr);
    }
};

void CheckFrame(Frame& frame) {
    events.clear();
    frame.SendMessage(WM_ACTIVATE, WA_ACTIVE);
    CHECK(Happened("toplevel") && (frame.m_nFlags & WF_STAYACTIVE));
    frame.SendMessage(WM_ACTIVATE, WA_INACTIVE);
    CHECK(!(frame.m_nFlags & WF_STAYACTIVE));

    // The message line, also while a menu is open.
    CHECK(frame.SendMessage(WM_SETMESSAGESTRING, 0xe001) == 0 && frame.m_nIDLastMessage == 0xe001);
    CHECK(frame.SendMessage(WM_POPMESSAGESTRING, 0xe002) == 0xe001 && frame.m_nIDLastMessage == 0xe002);
    frame.m_nFlags |= WF_NOPOPMSG;
    CHECK(frame.SendMessage(WM_POPMESSAGESTRING, 0xe003) == 0 && frame.m_nIDLastMessage == 0xe002);
    frame.m_nFlags &= ~WF_NOPOPMSG;
    frame.m_nIDTracking = 0xe005;
    frame.SendMessage(WM_ENTERIDLE, MSGF_DIALOGBOX, reinterpret_cast<LPARAM>(frame.m_hWnd));
    CHECK(frame.m_nIDLastMessage == 0xe002);
    frame.SendMessage(WM_ENTERIDLE, MSGF_MENU, reinterpret_cast<LPARAM>(frame.m_hWnd));
    CHECK(frame.m_nIDLastMessage == 0xe005);

    // Help.
    frame.m_nIDHelp = 77;
    CHECK(frame.SendMessage(WM_HELPHITTEST) == HID_BASE_RESOURCE + 77);
    CHECK(frame.SendMessage(WM_COMMANDHELP, 0, 5) == TRUE && app.help == 5);
    events.clear();
    CHECK(frame.SendMessage(WM_HELP) == TRUE && Happened("help"));

    // Disabling the frame is a modal state that ends when it is enabled again.
    frame.SendMessage(WM_ENABLE, FALSE);
    CHECK(!frame.IsWindowEnabled() && (frame.m_nFlags & WF_MODALDISABLE) && frame.InModalState());
    frame.SendMessage(WM_ENABLE, TRUE);
    CHECK(frame.IsWindowEnabled() && !(frame.m_nFlags & WF_MODALDISABLE) && !frame.InModalState());

    const HGLOBAL files = ::GlobalAlloc(GHND, sizeof(DROPFILES) + 40);
    auto* drop = static_cast<DROPFILES*>(::GlobalLock(files));
    drop->pFiles = sizeof(DROPFILES);
    drop->fWide = TRUE;
    ::wcscpy_s(reinterpret_cast<wchar_t*>(drop + 1), 16, L"a.txt");
    ::wcscpy_s(reinterpret_cast<wchar_t*>(drop + 1) + 6, 10, L"b.txt");
    ::GlobalUnlock(files);
    events.clear();
    frame.SendMessage(WM_DROPFILES, reinterpret_cast<WPARAM>(files));
    CHECK(events == "open:a.txt open:b.txt ");
}

void CheckBars(Frame& frame) {
    CToolBar bar;
    CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, AFX_IDW_TOOLBAR));
    CommandUI ui;
    CHECK(ui.Ask(frame, AFX_IDW_TOOLBAR) && ui.checked == 1 && ui.enabled == -1);
    CHECK(frame.OnCmdMsg(AFX_IDW_TOOLBAR, CN_COMMAND, nullptr, nullptr) && !bar.IsVisible());
    CHECK(ui.Ask(frame, AFX_IDW_TOOLBAR) && ui.checked == 0);
    CHECK(!frame.OnCmdMsg(AFX_IDW_REBAR, CN_COMMAND, nullptr, nullptr));
    BYTE keys[256]{};
    for (int on = 0; on < 2; ++on) {
        keys[VK_CAPITAL] = keys[VK_NUMLOCK] = static_cast<BYTE>(on);
        ::SetKeyboardState(keys);
        CHECK(ui.Ask(frame, ID_INDICATOR_CAPS) && ui.enabled == on);
        CHECK(ui.Ask(frame, ID_INDICATOR_NUM) && ui.enabled == on);
    }
    // The borders lie outside the client area.
    bar.SetBarStyle(CBRS_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT);
    bar.SetBorders(6, 1, 3, 5);
    bar.SetWindowPos(nullptr, 0, 0, 220, 44, SWP_NOZORDER | SWP_FRAMECHANGED);
    CRect client;
    bar.GetClientRect(client);
    CHECK(client.Size() == CSize(209, 36));
    CToolBarCtrl control;
    CHECK(control.Create(WS_CHILD, CRect(0, 0, 100, 30), &frame, 77));
}

void CheckDocuments(Frame& frame, Template& type) {
    events.clear();
    CHECK(type.OpenDocumentFile(nullptr) && type.Count() == 1 && Happened("frame"));
    frame.MDIGetActive()->GetActiveView()->SetFocus();
    events.clear();
    frame.MDIGetActive()->SendMessage(WM_HSCROLL, SB_LINEDOWN);
    CHECK(events == "hscroll ");

    // Two windows on one document: only the last one closes it.
    CHECK(frame.OnCmdMsg(ID_WINDOW_NEW, CN_COMMAND, nullptr, nullptr) && type.Count() == 1);
    CHECK(frame.OnCmdMsg(ID_WINDOW_CASCADE, CN_COMMAND, nullptr, nullptr));
    events.clear();
    frame.MDIGetActive()->SendMessage(WM_CLOSE);
    CHECK(!Happened("save") && Happened("~child") && type.Count() == 1);
    allowClose = FALSE;
    frame.MDIGetActive()->SendMessage(WM_CLOSE);
    CHECK(Happened("save") && type.Count() == 1 && frame.MDIGetActive());
    allowClose = TRUE;
    events.clear();
    CHECK(frame.OnCmdMsg(ID_FILE_CLOSE, CN_COMMAND, nullptr, nullptr));
    CHECK(Happened("save") && Happened("~child") && Happened("~document") && type.Count() == 0);
    CHECK(!frame.MDIGetActive());

    // The exit command asks for every document first.
    type.OpenDocumentFile(nullptr);
    allowClose = FALSE;
    events.clear();
    CHECK(app.OnCmdMsg(ID_APP_EXIT, CN_COMMAND, nullptr, nullptr) && app.m_pMainWnd == &frame && type.Count() == 1);
    CHECK(Happened("save"));
    allowClose = TRUE;
    CHECK(app.OnCmdMsg(ID_APP_EXIT, CN_COMMAND, nullptr, nullptr) && !app.m_pMainWnd && type.Count() == 0);
}

// The map of an application class comes before that of the library.
class Grid : public CMFCPropertyGridCtrl {
public:
    int clicks = 0;
    CMFCPropertyGridProperty* selected = nullptr;
protected:
    void OnChangeSelection(CMFCPropertyGridProperty* property, CMFCPropertyGridProperty*) override { selected = property; }
    afx_msg void OnLButtonDown(UINT flags, CPoint point) {
        ++clicks;
        CMFCPropertyGridCtrl::OnLButtonDown(flags, point);
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Grid, CMFCPropertyGridCtrl)
    ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

class Splitter : public CSplitterWnd {
public:
    using CSplitterWnd::m_bTracking;
};

void CheckOverrides(CWnd& parent) {
    Grid grid;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 150), &parent, 600));
    auto* property = new CMFCPropertyGridProperty(L"Name", COleVariant(L"Value"));
    grid.AddProperty(property);
    grid.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(30, 28));   // the first row, below the header
    CHECK(grid.clicks == 1 && grid.selected == property);
    grid.SendMessage(WM_LBUTTONUP);
}

void CheckSplitter() {
    struct Host : CFrameWnd { void PostNcDestroy() override {} } host;
    CHECK(host.Create(nullptr, L"Split", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300)));
    Splitter splitter;
    CHECK(splitter.CreateStatic(&host, 1, 2));
    for (int i = 0; i < 2; ++i) CHECK(splitter.CreateView(0, i, RUNTIME_CLASS(View), CSize(100, 100), nullptr));
    splitter.MoveWindow(0, 0, 380, 200);
    CRect first;
    splitter.GetPane(0, 0)->GetWindowRect(first);
    splitter.ScreenToClient(first);
    const LPARAM bar = MAKELPARAM(first.right + 2, 50);   // the border of the pane is included
    splitter.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, bar);
    CHECK(splitter.m_bTracking);
    splitter.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(first.right + 42, 50));
    splitter.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(first.right + 42, 50));
    CRect moved;
    splitter.GetPane(0, 0)->GetWindowRect(moved);
    CHECK(!splitter.m_bTracking && moved.Width() == first.Width() + 39);
    host.DestroyWindow();
}
}
using namespace test;

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), SW_SHOW));
    app.SetRegistryKey(L"OpenMFC-MessageMaps");
    app.m_bSaveState = FALSE;
    app.InitApplication();
    CHECK(app.InitTooltipManager());
    auto* frame = new Frame;
    app.m_pMainWnd = frame;
    CHECK(frame->Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300)));
    CLIENTCREATESTRUCT client{nullptr, AFX_IDM_FIRST_MDICHILD};
    CHECK(frame->CreateClient(reinterpret_cast<LPCREATESTRUCT>(&client), nullptr));
    frame->ShowWindow(SW_SHOW);
    auto* type = new Template(1, RUNTIME_CLASS(Document), RUNTIME_CLASS(Child), RUNTIME_CLASS(View));
    app.AddDocTemplate(type);
    CheckFrame(*frame);
    CheckBars(*frame);
    CheckOverrides(*frame);
    CheckSplitter();
    CheckDocuments(*frame, *type);
    if (!failures) std::puts("Message map tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
