// Independent x64 client for saving and opening documents, for toolbars with
// images of their own, for splitters whose views and drawing are overridden,
// for form views and for controls that show what the program gave them.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>

#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <string>
#include <vector>

// Named because the runtime class macros need external linkage.
namespace document_saving {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); std::exit(1); } } while (0)

std::string events;
int answer = IDYES;
UINT question = 0;
CString prompted, chosen;
int failure = 0;

bool Took(const char* expected) {
    const bool same = events == expected;
    if (!same) std::printf("  expected %s\n  got      %s\n", expected, events.c_str());
    events.clear();
    return same;
}

struct App : CWinApp {
    int DoMessageBox(LPCTSTR, UINT, UINT id) override {
        events += "ask ";
        question = id;
        return answer;
    }
    void AddToRecentFileList(LPCTSTR) override { events += "recent "; }
} app;

struct Manager : CDocManager {
    BOOL DoPromptFileName(CString& name, UINT title, DWORD, BOOL open, CDocTemplate*) override {
        CHECK(!open);
        events += title == AFX_IDS_SAVEFILE ? "prompt " : "promptcopy ";
        prompted = name;
        if (chosen.IsEmpty()) return FALSE;
        name = chosen;
        return TRUE;
    }
};

struct Document : CDocument {
    DECLARE_DYNCREATE(Document)
public:
    int value = 7;
    BOOL OnSaveDocument(LPCTSTR path) override { events += "save "; return CDocument::OnSaveDocument(path); }
    void DeleteContents() override { events += "clear "; CDocument::DeleteContents(); }
    void ReportSaveLoadException(LPCTSTR path, CException* error, BOOL saving, UINT prompt) override {
        events += saving ? "saveerror " : "openerror ";
        CDocument::ReportSaveLoadException(path, error, saving, prompt);
    }
    void OnDocumentEvent(DocumentEvent event) override { events += "event" + std::to_string(event) + " "; }
    void Serialize(CArchive& archive) override {
        CHECK(archive.m_pDocument == this);
        if (failure == 1) AfxThrowUserException();
        if (failure == 2) AfxThrowFileException(CFileException::diskFull);
        if (archive.IsStoring()) archive << value;
        else archive >> value;
    }
};
IMPLEMENT_DYNCREATE(Document, CDocument)

struct Template : CSingleDocTemplate {
    using CSingleDocTemplate::CSingleDocTemplate;
    BOOL GetDocString(CString& text, enum DocStringIndex index) const override {
        if (index != filterExt) return FALSE;
        text = L".omf";
        return TRUE;
    }
};

std::string Read(const CString& path) {
    std::string text;
    CFile file;
    if (!file.Open(path, CFile::modeRead)) return "none";
    text.resize(static_cast<size_t>(file.GetLength()));
    file.Read(&text[0], static_cast<UINT>(text.size()));
    return text;
}

void Write(const CString& path, const char* text) {
    CFile file(path, CFile::modeCreate | CFile::modeWrite);
    file.Write(text, static_cast<UINT>(strlen(text)));
}

void CheckDocuments() {
    delete app.m_pDocManager;
    app.m_pDocManager = new Manager;
    auto* type = new Template(0, RUNTIME_CLASS(Document), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView));
    app.AddDocTemplate(type);
    auto& document = *static_cast<Document*>(type->CreateNewDocument());
    document.m_bAutoDelete = FALSE;
    wchar_t directory[MAX_PATH], buffer[MAX_PATH];
    CHECK(::GetTempPath(MAX_PATH, directory) && ::GetTempFileName(directory, L"omf", 0, buffer));
    const CString path = buffer, other = path + L"2";
    ::DeleteFile(path);
    events.clear();

    CHECK(document.OnNewDocument() && Took("clear event0 ") && document.SaveModified() && Took(""));
    document.SetTitle(L"Plan: one");
    document.SetModifiedFlag(TRUE);
    // The user decides. Without a name the program asks for one.
    answer = IDCANCEL;
    CHECK(!document.SaveModified() && Took("ask ") && question == AFX_IDP_ASK_TO_SAVE);
    answer = IDNO;
    CHECK(document.SaveModified() && Took("ask ") && document.IsModified());
    answer = IDYES;
    CHECK(!document.SaveModified() && Took("ask prompt ") && prompted == L"Plan.omf" && document.IsModified());
    chosen = path;
    CHECK(document.SaveModified() && Took("ask prompt save recent event2 "));
    CHECK(!document.IsModified() && document.GetPathName() == path && Read(path) == std::string("\7\0\0\0", 4));
    // The name is known now.
    document.value = 8;
    document.SetModifiedFlag(TRUE);
    CHECK(document.DoFileSave() && Took("save recent event2 ") && Read(path)[0] == 8);
    // A copy leaves the document at its file.
    chosen = other;
    CHECK(document.DoSave(nullptr, FALSE) && Took("promptcopy save ") && prompted == path);
    CHECK(document.GetPathName() == path && Read(other)[0] == 8);

    // The old contents survive an error. A canceled save says nothing.
    Write(path, "old");
    failure = 1;
    CHECK(!document.OnSaveDocument(path) && Took("save saveerror ") && Read(path) == "old");
    failure = 2;
    CHECK(!document.OnSaveDocument(path) && Took("save saveerror ask ") && Read(path) == "old");
    CHECK(question == AFX_IDP_FILE_NONE + CFileException::diskFull);
    // Nothing is left of a new file.
    ::DeleteFile(other);
    CHECK(!document.DoSave(nullptr) && Took("prompt save saveerror ask ") && Read(other) == "none");
    failure = 0;
    // A file that cannot be written needs another name.
    ::SetFileAttributes(path, FILE_ATTRIBUTE_READONLY);
    chosen.Empty();
    CHECK(!document.DoFileSave() && Took("prompt "));
    CHECK(!document.OnSaveDocument(path) && Took("save saveerror ask ") && Read(path) == "old");
    ::SetFileAttributes(path, FILE_ATTRIBUTE_NORMAL);

    document.value = 5;
    CHECK(document.OnSaveDocument(path) && Took("save "));
    document.value = 0;
    CHECK(document.OnOpenDocument(path) && Took("clear ") && document.value == 5 && !document.IsModified());
    CHECK(!document.OnOpenDocument(other) && Took("openerror ask ") && question == AFX_IDP_FILE_NONE + CFileException::fileNotFound && document.value == 5);
    failure = 2;
    CHECK(!document.OnOpenDocument(path) && Took("clear clear openerror ask "));
    failure = 0;
    ::DeleteFile(path);
}

struct Pane : CView {
    DECLARE_DYNCREATE(Pane)
public:
    static int created, destroyed;
    CSplitterWnd inner;
    BOOL Create(LPCTSTR cls, LPCTSTR title, DWORD style, const RECT& rect, CWnd* parent, UINT id, CCreateContext* context) override {
        ++created;
        return CView::Create(cls, title, style, rect, parent, id, context);
    }
    BOOL DestroyWindow() override { ++destroyed; return CView::DestroyWindow(); }
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(Pane, CView)
int Pane::created = 0, Pane::destroyed = 0;

struct Splitter : CSplitterWnd {
    int drawn = 0;
    void OnDrawSplitter(CDC* dc, ESplitType type, const CRect& rect) override {
        ++drawn;
        CSplitterWnd::OnDrawSplitter(dc, type, rect);
    }
};

void CheckFrames() {
    struct Frame : CFrameWnd { void PostNcDestroy() override {} } frame;
    CHECK(frame.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
    app.m_pMainWnd = &frame;
    // The views of a splitter can have a Create of their own.
    Splitter splitter;
    CCreateContext context;
    CHECK(splitter.CreateStatic(&frame, 1, 2, WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL));
    CHECK(splitter.CreateView(0, 0, RUNTIME_CLASS(Pane), CSize(200, 100), &context));
    CHECK(splitter.CreateView(0, 1, RUNTIME_CLASS(Pane), CSize(200, 100), &context) && Pane::created == 2);
    splitter.MoveWindow(0, 0, 500, 300);
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    splitter.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    CHECK(splitter.drawn >= 3);
    CRect bar;
    splitter.GetDlgItem(AFX_IDW_VSCROLL_FIRST)->GetWindowRect(bar);
    CHECK(bar.Width() == ::GetSystemMetrics(SM_CXVSCROLL));
    splitter.DeleteView(0, 1);
    CHECK(Pane::destroyed == 1);

    // A dock bar is as wide as its bars.
    CToolBar tools;
    CHECK(tools.CreateEx(&frame, TBSTYLE_FLAT));
    tools.EnableDocking(CBRS_ALIGN_ANY);
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockControlBar(&tools);
    auto* dock = static_cast<CControlBar*>(tools.GetParent());
    CHECK(!dock->m_cxLeftBorder && !dock->m_cyTopBorder && !dock->m_cxRightBorder && !dock->m_cyBottomBorder);

    // The control receives the images and the font.
    CImageList images;
    CHECK(images.Create(20, 18, ILC_COLOR32, 3, 1));
    CBitmap bitmap;
    CClientDC dc(&frame);
    CHECK(bitmap.CreateCompatibleBitmap(&dc, 60, 18));
    CHECK(images.Add(&bitmap, static_cast<CBitmap*>(nullptr)) == 0);
    CToolBarCtrl& control = tools.GetToolBarCtrl();
    CHECK(!control.SetImageList(&images) && control.GetImageList() && control.GetImageList()->GetImageCount() == 3);
    CHECK(!control.SetDisabledImageList(&images) && control.GetDisabledImageList());
    CFont font;
    CHECK(font.CreatePointFont(120, L"Arial"));
    tools.SetFont(&font);
    CHECK(reinterpret_cast<HFONT>(tools.SendMessage(WM_GETFONT)) == static_cast<HFONT>(font));
    // The height goes to the borders, not to the buttons.
    tools.SetSizes(CSize(24, 22), CSize(16, 15));
    tools.SetBarStyle(CBRS_ALIGN_TOP);
    tools.SetHeight(31);
    CHECK(tools.m_cyTopBorder == 5 && tools.m_cyBottomBorder == 4);
    tools.SetHeight(20);
    CHECK(tools.m_cyTopBorder == 0 && tools.m_cyBottomBorder == -2);
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

void CheckControls() {
    struct Window : CWnd { void PostNcDestroy() override {} } window;
    CHECK(window.CreateEx(0, AfxRegisterWndClass(0), L"Window", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300), nullptr, 0));
    // A combo box keeps text that its list does not have.
    CComboBox combo;
    CListBox list;
    CHECK(combo.Create(WS_CHILD | CBS_DROPDOWN, CRect(0, 0, 100, 100), &window, 1));
    CHECK(list.Create(WS_CHILD, CRect(0, 0, 100, 100), &window, 2));
    for (auto text : {L"first", L"second"}) { combo.AddString(text); list.AddString(text); }
    CDataExchange load(&window, FALSE), save(&window, TRUE);
    CString other = L"other", second = L"second", result;
    DDX_CBString(&load, 1, second);
    DDX_CBString(&save, 1, result);
    CHECK(combo.GetCurSel() == 1 && result == second);
    DDX_CBStringExact(&load, 1, other);
    DDX_CBStringExact(&save, 1, result);
    CHECK(result == other);
    combo.SetWindowText(L"typed");
    DDX_CBString(&save, 1, result);
    CHECK(result == L"typed");
    DDX_LBString(&load, 2, second);
    DDX_LBString(&load, 2, other);
    CHECK(list.GetCurSel() == 1);

    // The header of a list can have an object of its own.
    CListCtrl columns;
    CHECK(columns.Create(WS_CHILD | LVS_REPORT, CRect(0, 0, 200, 100), &window, 3));
    columns.InsertColumn(0, L"Name", LVCFMT_LEFT, 50);
    CHECK(columns.GetHeaderCtrl() && columns.GetHeaderCtrl()->GetItemCount() == 1);
    CHeaderCtrl header;
    CHECK(header.SubclassWindow(ListView_GetHeader(columns.m_hWnd)) && columns.GetHeaderCtrl() == &header);

    // Every value reaches the control.
    CTabCtrl tabs;
    CHECK(tabs.Create(WS_CHILD, CRect(0, 0, 200, 100), &window, 4));
    CHECK(tabs.InsertItem(0, L"one") == 0 && tabs.InsertItem(1, L"two") == 1 && tabs.InsertItem(1, L"between") == 1);
    TCITEM tab{};
    wchar_t label[20] = {};
    tab.mask = TCIF_TEXT;
    tab.pszText = label;
    tab.cchTextMax = 20;
    CHECK(tabs.GetItem(1, &tab) && !wcscmp(label, L"between"));
    CSliderCtrl slider;
    CHECK(slider.Create(WS_CHILD, CRect(0, 0, 100, 20), &window, 5));
    slider.SetRange(-70000, 100000);
    CHECK(slider.GetRangeMin() == -70000 && slider.GetRangeMax() == 100000);
    CHotKeyCtrl keys;
    CHECK(keys.Create(WS_CHILD, CRect(0, 0, 100, 20), &window, 6));
    keys.SetHotKey('K', HOTKEYF_CONTROL);
    WORD key = 0, modifiers = 0;
    keys.GetHotKey(key, modifiers);
    CHECK(key == 'K' && modifiers == HOTKEYF_CONTROL);

    // Fonts are found by name, and their size is in logical units.
    CFont font;
    LOGFONT description{};
    CHECK(font.CreatePointFont(60, L"Marlett") && font.GetLogFont(&description));
    CHECK(description.lfCharSet == DEFAULT_CHARSET && CFont::FromHandle(font) == &font);
    CClientDC dc(&window);
    dc.SetMapMode(MM_TWIPS);
    CFont twips;
    CHECK(twips.CreatePointFont(120, L"Arial", &dc) && twips.GetLogFont(&description));
    CHECK(description.lfHeight <= -235 && description.lfHeight >= -245);
    CHECK(window.DestroyWindow());
}

// A dialog template with one edit box.
std::vector<WORD> FormTemplate() {
    std::vector<WORD> words;
    const auto dword = [&](DWORD value) { words.push_back(LOWORD(value)); words.push_back(HIWORD(value)); };
    dword(WS_CHILD | WS_BORDER);
    dword(0);
    for (WORD value : {1, 0, 0, 100, 60, 0, 0, 0}) words.push_back(value);
    dword(WS_CHILD | WS_VISIBLE | WS_TABSTOP);
    dword(0);
    for (WORD value : {5, 5, 40, 12, 501, 0xffff, 0x81, 0, 0}) words.push_back(value);
    return words;
}

struct Form : CFormView {
    DECLARE_DYNCREATE(Form)
public:
    Form() : CFormView(100U) {}
    CEdit edit;
    int updates = 0;
    void DoDataExchange(CDataExchange* exchange) override { DDX_Control(exchange, 501, edit); }
    void OnInitialUpdate() override { ++updates; CFormView::OnInitialUpdate(); }
};
IMPLEMENT_DYNCREATE(Form, CFormView)

void CheckFormView() {
    wchar_t directory[MAX_PATH], name[MAX_PATH], source[MAX_PATH];
    CHECK(::GetTempPath(MAX_PATH, directory) && ::GetTempFileName(directory, L"omf", 0, name));
    CHECK(::GetSystemDirectory(source, MAX_PATH) && ::CopyFile(source + CString(L"\\version.dll"), name, FALSE));
    ::SetFileAttributes(name, FILE_ATTRIBUTE_NORMAL);
    auto words = FormTemplate();
    HANDLE update = ::BeginUpdateResource(name, TRUE);
    CHECK(update && ::UpdateResource(update, RT_DIALOG, MAKEINTRESOURCE(100), 0, words.data(), static_cast<DWORD>(words.size() * 2)));
    CHECK(::EndUpdateResource(update, FALSE));
    HMODULE module = ::LoadLibraryEx(name, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    CHECK(module);
    HINSTANCE previous = AfxGetResourceHandle();
    AfxSetResourceHandle(module);

    struct Frame : CFrameWnd { void PostNcDestroy() override {} } frame;
    Document document;
    document.m_bAutoDelete = FALSE;
    CCreateContext context;
    context.m_pCurrentDoc = &document;
    context.m_pNewViewClass = RUNTIME_CLASS(Form);
    CHECK(frame.Create(nullptr, L"Form", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300), nullptr, nullptr, 0, &context));
    auto* form = static_cast<Form*>(frame.GetDlgItem(AFX_IDW_PANE_FIRST));
    CHECK(form->IsKindOf(RUNTIME_CLASS(Form)) && form->GetDocument() == &document);
    CHECK(form->GetTotalSize().cx > 100 && (form->GetStyle() & WS_VISIBLE));
    CHECK(form->GetExStyle() & WS_EX_CLIENTEDGE);
    CHECK(!form->updates);
    frame.InitialUpdateFrame(&document, TRUE);
    CHECK(form->updates == 1 && form->edit.m_hWnd && frame.GetActiveView() == form);
    CHECK(frame.DestroyWindow());
    AfxSetResourceHandle(previous);
    ::FreeLibrary(module);
    ::DeleteFile(name);
}
}

int main() {
    using namespace document_saving;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CheckDocuments();
    CheckFrames();
    CheckControls();
    CheckFormView();
    std::puts("Document saving tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
