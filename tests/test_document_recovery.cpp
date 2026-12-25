// What a document tells the data recovery handler of the application.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxdatarecovery.h>
#include <cstdio>
#include <string>
#include <utility>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string history;
void Log(const char* text) { history += std::string(text) + ";"; }
#define CHECK_LOG(expected) do { const std::string found = std::exchange(history, std::string()); \
    if (found != (expected)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, found.c_str()); } } while (0)

struct Handler : CDataRecoveryHandler {
    BOOL idle = FALSE, shutdown = FALSE;
    Handler() : CDataRecoveryHandler(AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS, 60000) {}
    BOOL GetSaveDocumentInfoOnIdle() const override { return idle; }
    BOOL GetShutdownByRestartManager() const override { return shutdown; }
    BOOL AutosaveDocumentInfo(CDocument*, BOOL modified) override { Log(modified ? "autosave" : "autosave only"); return TRUE; }
    BOOL CreateDocumentInfo(CDocument*) override { Log("create"); return TRUE; }
    BOOL UpdateDocumentInfo(CDocument*) override { Log("update"); return TRUE; }
    BOOL RemoveDocumentInfo(CDocument*) override { Log("remove"); return TRUE; }
};

struct Application : CWinApp {
    CDataRecoveryHandler* handler = nullptr;
    CDataRecoveryHandler* GetDataRecoveryHandler() override { return handler; }
} app;

struct Document : CDocument {
    BOOL saves = TRUE;
    Document() { m_bAutoDelete = FALSE; }
    BOOL OnSaveDocument(LPCTSTR) override { return saves; }
};

struct View : CView {
    void OnDraw(CDC*) override {}
    void OnUpdate(CView*, LPARAM, CObject*) override { Log("view"); }
};

void TestHandler(Handler& handler) {
    Document document;
    CHECK(document.OnNewDocument());
    CHECK_LOG("create;");
    document.OnIdle();
    CHECK_LOG("");
    handler.idle = TRUE;
    document.OnIdle();
    CHECK_LOG("autosave;");

    CHECK(document.DoSave(L"C:\\first.txt"));
    CHECK_LOG("update;");
    CHECK(document.DoSave(L"C:\\copy.txt", FALSE));
    CHECK_LOG("");
    document.saves = FALSE;
    CHECK(!document.DoSave(L"C:\\first.txt"));
    CHECK_LOG("");

    // The events are for the handler, not for the views.
    View view;
    document.AddView(&view);
    document.OnDocumentEvent(CDocument::onAfterOpenDocument);
    CHECK_LOG("create;");
    document.RemoveView(&view);

    // The restart manager wants no questions, and opens the document again.
    document.SetModifiedFlag(TRUE);
    handler.shutdown = TRUE;
    CHECK(document.SaveModified() && document.IsModified());
    document.OnCloseDocument();
    CHECK_LOG("");
    handler.shutdown = FALSE;
    document.OnCloseDocument();
    CHECK_LOG("remove;");
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 2;
    Handler handler;
    app.handler = &handler;
    TestHandler(handler);
    app.handler = nullptr;   // the usual application has none
    Document document;
    CHECK(document.OnNewDocument());
    document.OnIdle();
    document.OnCloseDocument();
    CHECK_LOG("");
    if (!failures) std::puts("Document recovery checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
