// What an ordinary application relies on: its main frame sees its own creation,
// controls draw themselves, and commands take the documented route.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcoll.h>
#include <afxcontrolbars.h>
#include <afxdlgs.h>
#include <afxmt.h>
#include <cstdio>
#include <string>
#include <vector>

namespace test {
int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #condition); } } while (0)
std::string events;
bool Happened(const char* event) { return events.find(event) != std::string::npos; }

class View : public CView {
    DECLARE_DYNCREATE(View)
public:
    void OnDraw(CDC*) override {}
    using CView::CalcWindowRect;
};
IMPLEMENT_DYNCREATE(View, CView)

class Frame : public CFrameWnd {
public:
    using CFrameWnd::m_strTitle;
    bool refuseClient = false;
    CWnd* attached = nullptr;
    ~Frame() override { events += "~frame "; }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override {
        events += "pre ";
        CHECK(!cs.lpszClass);
        if (!CFrameWnd::PreCreateWindow(cs)) return FALSE;
        CHECK(cs.lpszClass && (cs.dwExStyle & WS_EX_CLIENTEDGE));
        WNDCLASS wc{};
        wc.lpfnWndProc = ::DefWindowProc;
        wc.hInstance = AfxGetInstanceHandle();
        wc.lpszClassName = L"OwnFrameClass";
        CHECK(AfxRegisterClass(&wc));
        cs.lpszClass = wc.lpszClassName;
        return TRUE;
    }
    BOOL OnCreateClient(LPCREATESTRUCT cs, CCreateContext* context) override {
        events += "client ";
        attached = CWnd::FromHandlePermanent(m_hWnd);
        return !refuseClient && CFrameWnd::OnCreateClient(cs, context);
    }
protected:
    afx_msg int OnCreate(LPCREATESTRUCT cs) {
        events += "create ";
        return CFrameWnd::OnCreate(cs);
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Frame, CFrameWnd)
    ON_WM_CREATE()
END_MESSAGE_MAP()

void CheckFrameCreation() {
    auto* frame = new Frame;
    CCreateContext context;
    context.m_pNewViewClass = RUNTIME_CLASS(View);
    events.clear();
    CHECK(frame->Create(nullptr, L"Own title", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200), nullptr, nullptr, 0, &context));
    CHECK(events == "pre create client " && frame->attached == frame);
    CHECK(frame->m_strTitle == L"Own title");
    WCHAR name[100]{};
    ::GetClassName(frame->m_hWnd, name, 100);
    CHECK(!::wcscmp(name, L"OwnFrameClass"));
    // The view fills the frame and brings the edge.
    CWnd* view = frame->GetDescendantWindow(AFX_IDW_PANE_FIRST, TRUE);
    CHECK(view && view->IsKindOf(RUNTIME_CLASS(View)) && (view->GetExStyle() & WS_EX_CLIENTEDGE));
    CHECK(!(frame->GetExStyle() & WS_EX_CLIENTEDGE));
    CRect client, pane;
    frame->GetClientRect(client);
    view->GetWindowRect(pane);
    CHECK(client.Size() == pane.Size());
    events.clear();
    frame->DestroyWindow();
    CHECK(events == "~frame ");

    // A frame without its client window or menu is not created and deletes itself.
    frame = new Frame;
    frame->refuseClient = true;
    events.clear();
    CHECK(!frame->Create(nullptr, L"No client"));
    CHECK(events == "pre create client ~frame ");
    frame = new Frame;
    events.clear();
    CHECK(!frame->Create(nullptr, L"No menu", WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, nullptr, MAKEINTRESOURCE(12345)));
    CHECK(events == "~frame ");
}

struct Button : CButton {
    void DrawItem(LPDRAWITEMSTRUCT) override { events += "button "; }
};
struct Tab : CTabCtrl {
    void DrawItem(LPDRAWITEMSTRUCT) override { events += "tab "; }
};
struct Static : CStatic {
    void DrawItem(LPDRAWITEMSTRUCT) override { events += "static "; }
};
struct StatusBar : CStatusBarCtrl {
    void DrawItem(LPDRAWITEMSTRUCT) override { events += "status "; }
};
struct DrawnList : CListCtrl {
    void DrawItem(LPDRAWITEMSTRUCT) override { events += "drawnlist "; }
};
class List : public CListCtrl {
    afx_msg void OnCustomDraw(NMHDR* header, LRESULT* result) {
        const auto stage = reinterpret_cast<NMLVCUSTOMDRAW*>(header)->nmcd.dwDrawStage;
        events += stage == CDDS_PREPAINT ? "paint " : "item ";
        *result = stage == CDDS_PREPAINT ? CDRF_NOTIFYITEMDRAW : CDRF_SKIPDEFAULT;
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(List, CListCtrl)
    ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &List::OnCustomDraw)
END_MESSAGE_MAP()
class Edit : public CEdit {
public:
    BOOL handled = FALSE;
private:
    afx_msg HBRUSH CtlColor(CDC*, UINT type) {
        events += type == CTLCOLOR_EDIT ? "color " : "wrong ";
        return nullptr;
    }
    afx_msg BOOL OnUpdate() {
        events += "update ";
        return handled;
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Edit, CEdit)
    ON_WM_CTLCOLOR_REFLECT()
    ON_CONTROL_REFLECT_EX(EN_UPDATE, &Edit::OnUpdate)
END_MESSAGE_MAP()

struct Parent : CWnd {
    bool disabled = false;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code == CN_UPDATE_COMMAND_UI) {
            events += "ask ";
            if (disabled) static_cast<CCmdUI*>(extra)->Enable(FALSE);
            return TRUE;
        }
        if (id == 500) events += "command" + std::to_string(code) + " ";
        if (id == 6) events += "parent ";
        return CWnd::OnCmdMsg(id, code, extra, info);
    }
};

void Repaint(CWnd& window) {
    events.clear();
    window.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
}

void CheckControls(Parent& parent) {
    constexpr DWORD style = WS_CHILD | WS_VISIBLE;
    Button button;
    CHECK(button.Create(L"b", style | BS_OWNERDRAW, CRect(0, 0, 50, 20), &parent, 1));
    Repaint(button);
    CHECK(Happened("button"));
    Tab tab;
    CHECK(tab.Create(style | TCS_OWNERDRAWFIXED, CRect(60, 0, 200, 60), &parent, 2) && tab.InsertItem(0, L"t") == 0);
    Repaint(tab);
    CHECK(Happened("tab"));
    Static label;
    CHECK(label.Create(L"s", style | SS_OWNERDRAW, CRect(0, 30, 50, 50), &parent, 3));
    Repaint(label);
    CHECK(Happened("static"));
    StatusBar status;
    CHECK(status.Create(style, CRect(0, 0, 0, 0), &parent, 4) && status.SetText(L"", 0, SBT_OWNERDRAW));
    Repaint(status);
    CHECK(Happened("status"));
    List list;
    CHECK(list.Create(style | LVS_REPORT, CRect(0, 70, 100, 140), &parent, 5));
    list.InsertColumn(0, L"c", 0, 80);
    list.InsertItem(0, L"x");
    Repaint(list);
    CHECK(events == "paint item ");
    DrawnList drawn;
    CHECK(drawn.Create(style | LVS_REPORT | LVS_OWNERDRAWFIXED, CRect(110, 70, 200, 140), &parent, 7));
    drawn.InsertColumn(0, L"c", 0, 80);
    drawn.InsertItem(0, L"x");
    Repaint(drawn);
    CHECK(Happened("drawnlist"));

    // A notification goes to the control first and may stop there.
    Edit edit;
    CHECK(edit.Create(style, CRect(0, 150, 100, 170), &parent, 6));
    Repaint(edit);
    CHECK(Happened("color") && !Happened("wrong"));
    events.clear();
    edit.SetWindowText(L"a");
    CHECK(Happened("update parent"));
    edit.handled = TRUE;
    events.clear();
    parent.SendMessage(WM_COMMAND, MAKEWPARAM(6, EN_UPDATE), reinterpret_cast<LPARAM>(edit.m_hWnd));
    CHECK(Happened("update") && !Happened("parent"));
}

void CheckCommands(Parent& parent) {
    events.clear();
    CHECK(!parent.SendMessage(WM_COMMAND, 500));
    CHECK(events == "ask command0 ");
    events.clear();
    parent.SendMessage(WM_COMMAND, MAKEWPARAM(500, 1));   // from an accelerator
    CHECK(events == "ask command0 ");
    parent.disabled = true;
    events.clear();
    CHECK(parent.SendMessage(WM_COMMAND, 500) && events == "ask ");
    parent.disabled = false;
}

// Functions that return an object by value take the storage after the object.
void CheckDrawing(CWnd& window) {
    CClientDC dc(&window);
    dc.MoveTo(10, 20);
    CHECK(dc.MoveTo(CPoint(30, 40)) == CPoint(10, 20));
    CHECK(dc.GetCurrentPosition() == CPoint(30, 40));
    CHECK(dc.LineTo(30, 60) && dc.GetCurrentPosition() == CPoint(30, 60));
    dc.SetMapMode(MM_ANISOTROPIC);
    dc.SetWindowExt(100, 50);
    CHECK(dc.SetWindowExt(CSize(7, 8)) == CSize(100, 50));
}

void CheckGeometry(CWnd& parent) {
    CWnd window;
    CHECK(window.CreateEx(WS_EX_CLIENTEDGE, AfxRegisterWndClass(0), nullptr, WS_CHILD, CRect(0, 0, 9, 9), &parent, 90));
    CRect rect(10, 10, 210, 110);
    window.CalcWindowRect(rect, CWnd::adjustBorder);
    CHECK(rect == CRect(10, 10, 210, 110));
    window.CalcWindowRect(rect, CWnd::adjustOutside);
    CHECK(rect == CRect(8, 8, 212, 112));
    CHECK(CString(AfxRegisterWndClass(3)).Left(4) == L"Afx:");
}

// A dialog template may name the controls of the library.
void CheckControlClasses(CWnd& parent) {
    struct Dialog : CDialog {} dialog;
    struct { DLGTEMPLATE header; WORD empty[3]; } shape{{WS_POPUP, 0, 0, 0, 0, 50, 50}, {}};
    CHECK(dialog.CreateIndirect(&shape.header, &parent));
    for (const wchar_t* name : {L"MFCLink", L"MFCButton", L"MFCColorButton", L"MFCMaskedEdit", L"MFCPropertyGrid"}) {
        const HWND control = ::CreateWindow(name, L"", WS_CHILD, 0, 0, 10, 10, dialog.m_hWnd, nullptr, AfxGetInstanceHandle(), nullptr);
        CHECK(control);
        ::DestroyWindow(control);
    }
    dialog.DestroyWindow();
}

// The inline functions of the headers read the fields of the collections.
void CheckCollections() {
    CStringArray strings;
    CHECK(strings.Add(L"b") == 0 && strings.Add(CString(L"a")) == 1);
    strings.InsertAt(1, L"c", 2);
    strings.SetAtGrow(6, L"z");
    CHECK(strings.GetSize() == 7 && strings[0] == L"b" && strings[2] == L"c" && strings[3] == L"a");
    CHECK(strings.GetData()[5].IsEmpty() && strings.GetAt(6) == L"z");
    CStringArray copy;
    copy.Copy(strings);
    CHECK(copy.Append(strings) == 7 && copy.GetSize() == 14 && copy[13] == L"z");
    copy.InsertAt(1, &strings);
    CHECK(copy.GetSize() == 21 && copy[1] == L"b" && copy[8] == L"c");
    copy.RemoveAt(0, 8);
    copy.FreeExtra();
    CHECK(copy.GetSize() == 13 && copy[0] == L"c");
    strings.RemoveAll();
    CHECK(strings.IsEmpty() && !strings.GetData());

    CMapStringToString map;
    CString name, value;
    for (int i = 0; i < 40; ++i) {
        name.Format(L"key%d", i);
        value.Format(L"%d", i);
        map[name] = value;
    }
    map.SetAt(L"key7", L"seven");
    CHECK(map.GetCount() == 40 && map.Lookup(L"key7", value) && value == L"seven" && !map.Lookup(L"key40", value));
    CHECK(map.PLookup(L"key9")->value == L"9" && map.RemoveKey(L"key9") && !map.PLookup(L"key9"));
    int sum = 0, pairs = 0;
    for (POSITION position = map.GetStartPosition(); position;) {
        map.GetNextAssoc(position, name, value);
        sum += _wtoi(value);
    }
    for (auto* pair = map.PGetFirstAssoc(); pair; pair = map.PGetNextAssoc(pair)) ++pairs;
    CHECK(sum == 780 - 7 - 9 && pairs == 39);
    map.RemoveAll();
    CHECK(map.IsEmpty() && !map.GetStartPosition());

    CMapStringToOb objects;
    CObject* found = nullptr;
    objects[L"app"] = AfxGetApp();
    CHECK(objects.Lookup(L"app", found) && found == AfxGetApp() && objects.GetCount() == 1);
}

// Objects of the application have the size of the public headers.
template<class T> struct Guarded {
    T object;
    DWORD guard = 0x12345678;
    template<class... Arguments> explicit Guarded(Arguments... arguments) : object(arguments...) {}
    bool Intact() const { return guard == 0x12345678; }
};

void CheckSynchronization() {
    Guarded<CEvent> manual(FALSE, TRUE), automatic;
    CHECK(manual.Intact() && automatic.Intact() && !manual.object.Lock(0));
    CHECK(manual.object.SetEvent() && manual.object.Lock(0) && manual.object.Lock(0));
    Guarded<CMutex> mutex;
    CHECK(mutex.Intact() && mutex.object.Lock(0) && mutex.object.Unlock());
    Guarded<CSemaphore> semaphore(1, 2);
    CHECK(semaphore.Intact() && semaphore.object.Lock(0) && !semaphore.object.Lock(0));
    Guarded<CCriticalSection> section;
    CHECK(section.Intact() && section.object.Lock() && section.object.Unlock());
    CSyncObject* all[] = {&manual.object, &automatic.object};
    Guarded<CMultiLock> lock(static_cast<CSyncObject**>(all), 2);
    CHECK(lock.Intact() && lock.object.Lock(0, FALSE) == WAIT_OBJECT_0);
    CHECK(lock.object.IsLocked(0) && !lock.object.IsLocked(1) && lock.object.Unlock());
}

const UINT findMessage = ::RegisterWindowMessage(FINDMSGSTRING);
struct Owner : CWnd {
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message != findMessage) return CWnd::WindowProc(message, wp, lp);
        auto* dialog = CFindReplaceDialog::GetNotifier(lp);
        if (dialog->FindNext()) events += "find:" + std::string(CStringA(dialog->GetFindString())) + " ";
        if (dialog->IsTerminating()) events += "end ";
        return 0;
    }
};
template<class Base> struct Accepted : Base {
    using Base::Base;
    BOOL OnInitDialog() override {
        const BOOL result = Base::OnInitDialog();
        if (CWnd::FromHandlePermanent(this->m_hWnd) == this) events += "init ";
        this->PostMessage(WM_COMMAND, IDOK);
        return result;
    }
};
struct Find : CFindReplaceDialog {
    ~Find() override { events += "~find "; }
};

void CheckCommonDialogs() {
    Owner owner;
    CHECK(owner.CreateEx(0, AfxRegisterWndClass(0), L"", WS_POPUP | WS_VISIBLE, CRect(0, 0, 100, 100), nullptr, 0));
    events.clear();
    Accepted<CColorDialog> color(RGB(1, 2, 3), CC_FULLOPEN, &owner);
    CHECK(color.m_cc.rgbResult == RGB(1, 2, 3) && color.m_cc.Flags == (CC_FULLOPEN | CC_ENABLEHOOK | CC_RGBINIT));
    CHECK(color.DoModal() == IDOK && color.GetColor() == RGB(1, 2, 3) && events == "init ");

    LOGFONT initial{};
    initial.lfHeight = -20;
    initial.lfWeight = FW_BOLD;
    ::wcscpy_s(initial.lfFaceName, L"Tahoma");
    events.clear();
    Accepted<CFontDialog> font(&initial, CF_SCREENFONTS, nullptr, &owner);
    CHECK(font.m_cf.lpLogFont == &initial && font.DoModal() == IDOK && events == "init ");
    CHECK(font.GetFaceName() == L"Tahoma" && font.IsBold() && !font.IsItalic() && font.GetSize() == 150);
    CPageSetupDialog page(PSD_MARGINS, &owner);
    page.m_psd.rtMargin = {1, 2, 3, 4};
    page.m_psd.ptPaperSize = {5, 6};
    CRect margins;
    page.GetMargins(margins, nullptr);
    CHECK(margins == CRect(1, 2, 3, 4) && page.GetPaperSize() == CSize(5, 6));

    // A modeless dialog that deletes itself.
    auto* find = new Find;
    events.clear();
    CHECK(find->Create(TRUE, L"abc", nullptr, FR_DOWN | FR_MATCHCASE, &owner));
    CHECK(CWnd::FromHandlePermanent(find->m_hWnd) == find);
    find->SendMessage(WM_COMMAND, IDOK);
    find->SendMessage(WM_COMMAND, IDCANCEL);
    CHECK(events == "find:abc end ~find ");
}

// The sheet and its pages are attached before their first message.
struct Page : CPropertyPage {
    explicit Page(LPCDLGTEMPLATE shape) {
        m_psp.dwFlags |= PSP_DLGINDIRECT;
        m_psp.pResource = shape;
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_CREATE) events += "page ";
        return CPropertyPage::WindowProc(message, wp, lp);
    }
    BOOL OnSetActive() override { events += "active "; return CPropertyPage::OnSetActive(); }
    void OnOK() override { events += "ok "; }
    void OnCancel() override { events += "cancel "; }
};
struct Sheet : CPropertySheet {
    using CPropertySheet::CPropertySheet;
    UINT command = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_CREATE) events += "sheet ";
        return CPropertySheet::WindowProc(message, wp, lp);
    }
    BOOL OnInitDialog() override {
        const BOOL result = CPropertySheet::OnInitDialog();
        if (command) PostMessage(WM_COMMAND, command, reinterpret_cast<LPARAM>(::GetDlgItem(m_hWnd, command)));
        return result;
    }
};

// A form whose handler reads all fields when one changes.
struct Form : CWnd {
    int first = 4, second = -1, changes = 0;
    void DoDataExchange(CDataExchange* exchange) override {
        DDX_Text(exchange, 1, first);
        DDX_Text(exchange, 2, second);
    }
    afx_msg void OnChange() { ++changes; UpdateData(); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Form, CWnd)
    ON_EN_CHANGE(1, &Form::OnChange)
    ON_EN_CHANGE(2, &Form::OnChange)
END_MESSAGE_MAP()

void CheckDataExchange(CWnd& parent) {
    Form form;
    CHECK(form.Create(nullptr, L"Form", WS_CHILD, CRect(0, 0, 90, 90), &parent, 77));
    CEdit fields[2];
    for (int i = 0; i < 2; ++i) CHECK(fields[i].Create(WS_CHILD, CRect(0, 0, 40, 20), &form, i + 1));
    // The handlers wait until all fields are filled.
    CHECK(form.UpdateData(FALSE) && !form.changes && form.first == 4 && form.second == -1);
    CString text;
    fields[1].GetWindowText(text);
    CHECK(text == L"-1");
    fields[1].SetWindowText(L"12");
    CHECK(form.changes == 1 && form.first == 4 && form.second == 12);
    form.DestroyWindow();
}

bool offersHelp = false;

void CheckPropertySheets(CWnd& parent) {
    // The Help button depends on a handler for ID_HELP.
    for (bool help : {false, true}) {
        offersHelp = help;
        CPropertySheet sheet(L"Help", &parent);
        CPropertyPage page;
        CHECK(((sheet.m_psh.dwFlags & PSH_HASHELP) != 0) == help && ((page.m_psp.dwFlags & PSP_HASHELP) != 0) == help);
    }
    offersHelp = false;
    struct { DLGTEMPLATE header; WORD menu, type; WCHAR title[4]; } shape{{WS_CHILD | WS_CAPTION, 0, 0, 0, 0, 150, 80}, 0, 0, L"One"};
    for (const UINT command : {IDOK, IDCANCEL}) {
        Page page(&shape.header);
        Sheet sheet(L"Modal", &parent);
        sheet.command = command;
        sheet.AddPage(&page);
        events.clear();
        CHECK(sheet.DoModal() == command);
        CHECK(events == (command == IDOK ? "sheet page active ok " : "sheet page active cancel "));
        CHECK(!sheet.m_hWnd && !page.m_hWnd && parent.IsWindowEnabled());
    }
    // A modeless sheet has no buttons.
    Page page(&shape.header);
    Sheet sheet(L"Modeless", &parent);
    sheet.AddPage(&page);
    CHECK(sheet.Create(&parent) && sheet.IsWindowVisible() && sheet.GetActivePage() == &page);
    for (const int id : {IDOK, IDCANCEL}) CHECK(!sheet.GetDlgItem(id)->IsWindowVisible());
    CHECK(sheet.DestroyWindow() && !page.m_hWnd);
}

// A dialog wraps the library controls that have settings in its template. An
// object that DDX_Control assigns to such a control takes over the settings.
struct Link : CMFCLinkCtrl { using CMFCLinkCtrl::m_strURL; };
struct Settings : CDialog {
    Link link;
    CMFCButton button;
    void DoDataExchange(CDataExchange* exchange) override {
        CDialog::DoDataExchange(exchange);
        if (link.m_hWnd) return;
        CWnd* wrapper = CWnd::FromHandlePermanent(::GetDlgItem(m_hWnd, 10));
        CHECK(wrapper && wrapper != &link && wrapper->IsKindOf(RUNTIME_CLASS(CMFCLinkCtrl)));
        DDX_Control(exchange, 10, link);
        DDX_Control(exchange, 11, button);
    }
    BOOL OnInitDialog() override {
        // The settings of the template, in the form of a DLGINIT resource.
        const char url[] = "<MFCLink_Url>http://example.test/</MFCLink_Url>";
        const char style[] = "<MFCButton_Style>6</MFCButton_Style>";
        std::vector<BYTE> data;
        const auto add = [&](WORD id, const char* text) {
            const WORD head[] = {id, 0x37c, static_cast<WORD>(std::strlen(text)), 0};
            data.insert(data.end(), reinterpret_cast<const BYTE*>(head), reinterpret_cast<const BYTE*>(head + 4));
            data.insert(data.end(), text, text + std::strlen(text));
        };
        CreateWindowExW(0, L"MFCLink", L"Link", WS_CHILD, 0, 0, 50, 20, m_hWnd, reinterpret_cast<HMENU>(10), nullptr, nullptr);
        CreateWindowExW(0, L"MFCButton", L"Button", WS_CHILD, 0, 30, 50, 20, m_hWnd, reinterpret_cast<HMENU>(11), nullptr, nullptr);
        add(10, url);
        add(11, style);
        data.insert(data.end(), 2, 0);
        CHECK(ExecuteDlgInit(data.data()));
        return CDialog::OnInitDialog();
    }
};

void CheckControlSettings(CWnd& parent) {
    struct { DLGTEMPLATE header; WORD menu, type, title; } shape{{WS_POPUP, 0, 0, 0, 0, 100, 60}, 0, 0, 0};
    Settings dialog;
    CHECK(dialog.CreateIndirect(&shape.header, &parent));
    CHECK(dialog.link.m_hWnd && dialog.link.m_strURL == L"http://example.test/");
    CHECK(dialog.button.m_hWnd && dialog.button.m_nFlatStyle == CMFCButton::BUTTONSTYLE_NOBORDERS);
    CHECK(dialog.DestroyWindow() && !dialog.link.m_hWnd);
}

// Exceptions explain themselves with the texts of the library.
void CheckMessages() {
    wchar_t text[200]{};
    try {
        AfxThrowMemoryException();
    } catch (CException* error) {
        CHECK(error->GetErrorMessage(text, 200) && *text);
        error->Delete();
    }
    CFileException missing(CFileException::fileNotFound, -1, L"missing.txt");
    CHECK(missing.GetErrorMessage(text, 200) && std::wcsstr(text, L"missing.txt"));
}

// The message loop offers a message to the window and its parents, runs the
// idle processing, and ends with the main window.
struct Filter : CEdit {
    BOOL PreTranslateMessage(MSG* message) override {
        if (message->message == WM_KEYDOWN) events += "edit ";
        return CEdit::PreTranslateMessage(message);
    }
};
struct Main : CFrameWnd {
    BOOL PreTranslateMessage(MSG* message) override {
        if (message->message != WM_KEYDOWN) return CFrameWnd::PreTranslateMessage(message);
        events += "frame ";
        return TRUE;   // it does not reach the edit control
    }
};
struct App : CWinApp {
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        return (offersHelp && id == ID_HELP && info) || CWinApp::OnCmdMsg(id, code, extra, info);
    }
    int idle = 0;
    BOOL OnIdle(LONG count) override {
        CWinApp::OnIdle(count);
        if (++idle == 3) m_pMainWnd->PostMessage(WM_CLOSE);
        return idle < 3;
    }
} app;

void CheckMessageLoop() {
    AfxGetModuleState()->m_bDLL = FALSE;   // as AfxInitialize does in an application
    auto* frame = new Main;
    CHECK(frame->Create(nullptr, L"Main"));
    app.m_pMainWnd = frame;
    Filter edit;
    CHECK(edit.Create(WS_CHILD, CRect(0, 0, 50, 20), frame, 1));
    edit.PostMessage(WM_KEYDOWN, 'A', 1);
    events.clear();
    CHECK(app.Run() == 0);
    CHECK(events == "edit frame " && app.idle == 3 && !app.m_pMainWnd);
}
}
using namespace test;

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), SW_SHOW));
    CheckFrameCreation();
    Parent parent;
    CHECK(parent.CreateEx(0, AfxRegisterWndClass(0), L"", WS_POPUP | WS_VISIBLE, CRect(0, 0, 300, 250), nullptr, 0));
    CheckControls(parent);
    CheckCommands(parent);
    CheckDrawing(parent);
    CheckGeometry(parent);
    CheckControlClasses(parent);
    CheckCollections();
    CheckSynchronization();
    CheckCommonDialogs();
    CheckPropertySheets(parent);
    CheckDataExchange(parent);
    CheckControlSettings(parent);
    CheckMessages();
    parent.DestroyWindow();
    CheckMessageLoop();
    if (!failures) std::puts("Application basics passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
