// Opening files through the application: the best type, documents that are open already,
// other spellings, links, one document per program, and the commands of the Explorer.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <shlobj.h>
#include <cstdio>
#include <string>

#define CHECK(condition) do { ++checks; if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

namespace document_opening {
int checks, failures, alive;
std::string events;

void Log(const char* text, int number) {
    char buffer[60];
    sprintf_s(buffer, "%s%d ", text, number);
    events += buffer;
}

struct Application : CWinAppEx {
    using CWinApp::OnFileNew;
    using CWinApp::OnFileOpen;
    using CWinAppEx::SetRegistryKey;
    UINT message = 0;
    int DoMessageBox(LPCTSTR, UINT, UINT prompt) override {
        message = prompt;
        return IDOK;
    }
    void AddToRecentFileList(LPCTSTR) override { events += "recent "; }
};

class Document : public CDocument {
    DECLARE_DYNCREATE(Document)
public:
    Document() : number(++last) { ++alive; }
    ~Document() override { --alive; }
    BOOL OnNewDocument() override {
        Log("new", number);
        return CDocument::OnNewDocument();
    }
    BOOL OnOpenDocument(LPCTSTR path) override {
        Log("open", number);
        if (IsModified()) events += "modified ";
        if (damaged) SetModifiedFlag();
        return ::GetFileAttributes(path) != INVALID_FILE_ATTRIBUTES;
    }
    BOOL SaveModified() override { return maySave; }
    int number;
    BOOL maySave = TRUE, damaged = FALSE;
    static int last;
};
int Document::last;
IMPLEMENT_DYNCREATE(Document, CDocument)

class View : public CView {
    DECLARE_DYNCREATE(View)
public:
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(View, CView)

class Child : public CMDIChildWndEx {
    DECLARE_DYNCREATE(Child)
public:
    void ActivateFrame(int show) override {
        events += "child ";
        CMDIChildWndEx::ActivateFrame(show);
    }
};
IMPLEMENT_DYNCREATE(Child, CMDIChildWndEx)

class SingleFrame : public CFrameWnd {
    DECLARE_DYNCREATE(SingleFrame)
public:
    BOOL LoadFrame(UINT, DWORD style, CWnd* parent, CCreateContext* context) override {
        return Create(nullptr, L"single", style, CRect(0, 0, 300, 200), parent, nullptr, 0, context);
    }
    void ActivateFrame(int show) override {
        events += "frame ";
        CFrameWnd::ActivateFrame(show);
    }
};
IMPLEMENT_DYNCREATE(SingleFrame, CFrameWnd)

struct MainFrame : CMDIFrameWndEx {
    void ActivateFrame(int show) override {
        events += "main ";
        CMDIFrameWndEx::ActivateFrame(show);
    }
};

template<class Base>
struct Type : Base {
    Type(LPCWSTR typeName, LPCWSTR typeExtension, CRuntimeClass* frame)
        : Base(500, RUNTIME_CLASS(Document), frame, RUNTIME_CLASS(View)), name(typeName), extension(typeExtension) { ++count; }
    ~Type() override { --count; }
    void LoadTemplate() override {}
    BOOL GetDocString(CString& text, CDocTemplate::DocStringIndex index) const override {
        text = index == CDocTemplate::filterExt ? extension : index == CDocTemplate::fileNewName || index == CDocTemplate::docName ? name : L"";
        return !text.IsEmpty();
    }
    LPCWSTR name, extension;
    static int count;
};
template<class Base> int Type<Base>::count;

struct Manager : CDocManager {
    BOOL DoPromptFileName(CString& path, UINT title, DWORD flags, BOOL open, CDocTemplate* type) override {
        asked = title == AFX_IDS_OPENFILE && open && !type && (flags & OFN_FILEMUSTEXIST);
        path = answer;
        return !answer.IsEmpty();
    }
    CString answer;
    BOOL asked = FALSE;
};

struct TestFolder {
    CString path;
    TestFolder() {
        wchar_t temporary[MAX_PATH], complete[MAX_PATH];
        ::GetTempPath(MAX_PATH, temporary);
        if (!::GetLongPathName(temporary, complete, MAX_PATH)) wcscpy_s(complete, temporary);
        path.Format(L"%sopening%u", complete, ::GetCurrentProcessId());
        ::CreateDirectory(path, nullptr);
        ::CreateDirectory(path + L"\\sub", nullptr);
        for (LPCWSTR name : names) {
            const HANDLE file = ::CreateFile(path + L"\\" + name, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
            CHECK(file != INVALID_HANDLE_VALUE);
            ::CloseHandle(file);
        }
    }
    ~TestFolder() {
        for (LPCWSTR name : names) ::DeleteFile(path + L"\\" + name);
        ::DeleteFile(path + L"\\link.lnk");
        ::RemoveDirectory(path + L"\\sub");
        ::RemoveDirectory(path);
    }
    CString operator()(LPCWSTR name) const { return path + L"\\" + name; }
    BOOL Link() const {
        IShellLinkW* link = nullptr;
        if (FAILED(::CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, reinterpret_cast<void**>(&link)))) return FALSE;
        link->SetPath((*this)(L"First file.one"));
        IPersistFile* file = nullptr;
        link->QueryInterface(IID_IPersistFile, reinterpret_cast<void**>(&file));
        const HRESULT saved = file->Save((*this)(L"link.lnk"), TRUE);
        file->Release();
        link->Release();
        return SUCCEEDED(saved);
    }
    static constexpr LPCWSTR names[] = {L"First file.one", L"second.two", L"third.xyz"};
};
constexpr LPCWSTR TestFolder::names[];

template<class Function>
bool Throws(Function function) {
    try {
        function();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return true;
    }
    return false;
}
}
using namespace document_opening;

Application application;

static int Number(CDocument* document) { return document ? static_cast<Document*>(document)->number : 0; }
static int Open(const CString& path) {
    events.clear();
    application.message = 0;
    return Number(application.OpenDocumentFile(path));
}

static VOID CALLBACK ChooseSecondType(HWND, UINT, UINT_PTR timer, DWORD) {
    const HWND dialog = ::GetActiveWindow();
    const HWND list = dialog ? ::GetDlgItem(dialog, AFX_IDC_LISTBOX) : nullptr;
    if (!list) return;
    ::KillTimer(nullptr, timer);
    CHECK(::SendMessage(list, LB_GETCOUNT, 0, 0) == 2 && ::SendMessage(list, LB_GETCURSEL, 0, 0) == 0);
    ::SendMessage(list, LB_SETCURSEL, 1, 0);
    ::SendMessage(::GetDlgItem(dialog, IDOK), BM_CLICK, 0, 0);
}

static void CheckSeveralDocuments(const TestFolder& folder) {
    CHECK(Throws([&folder] { application.OpenDocumentFile(folder(L"second.two")); }));
    CHECK(!application.GetFirstDocTemplatePosition() && application.SaveAllModified());
    auto* manager = new Manager;
    application.m_pDocManager = manager;
    CHECK(!Open(folder(L"second.two")) && application.message == AFX_IDP_FAILED_TO_OPEN_DOC);
    application.OnFileNew();
    CHECK(application.message == AFX_IDP_FAILED_TO_CREATE_DOC);

    auto* frame = new MainFrame;
    CMenu menu, windows;
    menu.CreateMenu();
    windows.CreatePopupMenu();
    windows.AppendMenu(MF_STRING, ID_WINDOW_CASCADE, L"Cascade");
    menu.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.Detach()), L"Window");
    frame->m_hMenuDefault = menu.Detach();
    CHECK(frame->Create(nullptr, L"several", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
    application.m_pMainWnd = frame;
    application.m_nCmdShow = SW_SHOW;
    frame->ShowWindow(SW_SHOW);
    using MultiType = Type<CMultiDocTemplate>;
    application.AddDocTemplate(new MultiType(L"One", L".one", RUNTIME_CLASS(Child)));
    application.AddDocTemplate(new MultiType(L"Two", L".two", RUNTIME_CLASS(Child)));

    const int first = Open(folder(L"First file.one"));
    CHECK(first && events == "open1 recent child " && application.GetOpenDocumentCount() == 1);
    const int second = Open(folder(L"second.two"));
    CHECK(second == 2 && application.GetOpenDocumentCount() == 2);
    POSITION position = application.GetFirstDocTemplatePosition();
    CDocTemplate* one = application.GetNextDocTemplate(position);
    CDocTemplate* two = application.GetNextDocTemplate(position);
    CHECK(!position && manager->GetBestTemplate(folder(L"new.TWO")) == two && manager->GetBestTemplate(folder(L"new.zzz")) == one);

    // The document is open already, whatever the path looks like.
    const CString spellings[] = {folder(L"First file.one"), folder(L"FIRST FILE.ONE"), folder(L"sub\\..\\First file.one"),
                                 folder.path + L"/First file.one", L"\"" + folder(L"First file.one") + L"\"", L"First file.one"};
    ::SetCurrentDirectory(folder.path);
    for (const CString& path : spellings) {
        CHECK(Open(folder(L"second.two")) == second);
        CHECK(Open(path) == first && events == "child main " && application.GetOpenDocumentCount() == 2);
        const CFrameWnd* active = frame->MDIGetActive();
        CHECK(active && Number(const_cast<CFrameWnd*>(active)->GetActiveDocument()) == first);
    }
    CHECK(folder.Link());
    CHECK(Open(folder(L"link.lnk")) == first);
    ::SetCurrentDirectory(L"C:\\");

    events.clear();
    CHECK(Number(application.OpenDocumentFile(folder(L"third.xyz"), FALSE)) == 3 && events == "open3 child ");
    CHECK(!Open(folder(L"missing.two")) && !Open(L"") && !Open(CString(L'a', 400)) && application.GetOpenDocumentCount() == 3);
    CHECK(Throws([] { application.OpenDocumentFile(static_cast<LPCTSTR>(nullptr)); }));

    manager->answer = folder(L"second.two");
    events.clear();
    application.OnFileOpen();
    CHECK(manager->asked && events == "child main ");
    manager->answer.Empty();
    events.clear();
    application.OnFileOpen();
    CHECK(events.empty());

    ::SetTimer(nullptr, 0, 50, ChooseSecondType);
    application.OnFileNew();
    POSITION documents = two->GetFirstDocPosition();
    two->GetNextDoc(documents);
    CHECK(documents && !static_cast<CDocument*>(two->GetNextDoc(documents))->GetPathName().GetLength());

    CString command = L"[open(\"" + folder(L"First file.one") + L"\")]";
    events.clear();
    CHECK(application.OnDDECommand(command.GetBuffer()) && events == "child main ");
    for (LPCWSTR text : {L"[close(\"x\")]", L"x", L"", L"[printto(\"x\")]", L"[OPEN(\"x\")]"}) {
        command = text;
        CHECK(!application.OnDDECommand(command.GetBuffer()));
    }

    application.CloseAllDocuments(FALSE);
    CHECK(!alive && !application.GetOpenDocumentCount() && MultiType::count == 2);
std::printf("before %d auto %d %d\n",MultiType::count,one->m_bAutoDelete,two->m_bAutoDelete);    delete manager;
    application.m_pDocManager = nullptr;
std::printf("count %d\n",MultiType::count);     CHECK(MultiType::count == 0);
    frame->DestroyWindow();
    application.m_pMainWnd = nullptr;
}

static void CheckOneDocument(const TestFolder& folder) {
    auto* type = new Type<CSingleDocTemplate>(L"Single", L".one", RUNTIME_CLASS(SingleFrame));
    application.AddDocTemplate(type);
    application.OnFileNew();
    POSITION position = type->GetFirstDocPosition();
    auto* document = position ? static_cast<Document*>(type->GetNextDoc(position)) : nullptr;
    CHECK(document && application.m_pMainWnd && application.m_pMainWnd->IsWindowVisible());
    if (!document) return;
    const int number = document->number;
    const auto Name = [document] { return CString(::PathFindFileName(document->GetPathName())); };
    CHECK(Open(folder(L"First file.one")) == number && Name() == L"First file.one" && events.find("frame ") != std::string::npos);
    CHECK(Open(folder(L"first file.ONE")) == number && events == "frame ");

    // A file that cannot be opened leaves the document as it was.
    document->SetModifiedFlag();
    CHECK(!Open(folder(L"missing.one")) && events.find("modified") == std::string::npos && Name() == L"First file.one" && document->IsModified());
    document->maySave = FALSE;
    CHECK(!Open(folder(L"second.two")) && events.empty() && document->IsModified());
    document->maySave = TRUE;
    CHECK(Open(folder(L"second.two")) == number && Name() == L"second.two" && !document->IsModified());
    document->damaged = TRUE;
    CHECK(!Open(folder(L"missing.one")) && document->GetPathName().IsEmpty() && !document->IsModified());
    application.m_pMainWnd->DestroyWindow();
    application.m_pMainWnd = nullptr;
    CHECK(!alive);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    application.SetRegistryKey(L"OpenMFC document opening test");
    CHECK(AfxOleInit() && SUCCEEDED(::CoInitialize(nullptr)));
    {
        TestFolder folder;
        CheckSeveralDocuments(folder);
        CheckOneDocument(folder);
    }
    ::RegDeleteTree(HKEY_CURRENT_USER, L"Software\\OpenMFC document opening test");
    std::printf("opening documents: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
