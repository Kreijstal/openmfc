#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>

namespace {
CWinApp app;
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
struct Doc : CDocument {
    Doc() { m_bAutoDelete = FALSE; }
    void check(CDocTemplate* type, INT_PTR views, BOOL dirty = FALSE) {
        CHECK(m_pDocTemplate == type && GetDocTemplate() == type);
        CHECK(m_viewList.GetCount() == views && m_bModified == dirty);
        CHECK(IsModified() == dirty);
    }
};
struct View : CView {
    void OnDraw(CDC*) override {}
};

struct Multi : CMultiDocTemplate {
    explicit Multi(UINT id) : CMultiDocTemplate(id, RUNTIME_CLASS(CDocument),
                                               RUNTIME_CLASS(CMDIChildWnd), RUNTIME_CLASS(CView)) {
        CHECK(m_nIDResource == id);
        CHECK(m_pDocClass == RUNTIME_CLASS(CDocument));
        CHECK(m_pFrameClass == RUNTIME_CLASS(CMDIChildWnd));
        CHECK(m_pViewClass == RUNTIME_CLASS(CView));
    }

    void checkList() {
        Doc a, b;
        CHECK(!GetFirstDocPosition() && m_docList.IsEmpty());
        AddDocument(&a);
        AddDocument(&b);
        CHECK(m_docList.GetCount() == 2 && m_docList.GetHead() == &a && m_docList.GetTail() == &b);
        POSITION pos = GetFirstDocPosition();
        CHECK(pos && GetNextDoc(pos) == &a);
        CHECK(pos && GetNextDoc(pos) == &b && !pos);
        a.check(this, 0);
        b.check(this, 0);
        View v1, v2;
        a.AddView(&v1);
        a.AddView(&v2);
        a.SetModifiedFlag();
        a.check(this, 2, TRUE);
        pos = a.GetFirstViewPosition();
        CHECK(pos && a.GetNextView(pos) == &v1);
        CHECK(pos && a.GetNextView(pos) == &v2 && !pos);
        a.RemoveView(&v1);
        CHECK(v1.GetDocument() == nullptr && v2.GetDocument() == &a);
        a.RemoveView(&v2);
        a.check(this, 0, TRUE);
        RemoveDocument(&a);
        a.check(nullptr, 0, TRUE);
        RemoveDocument(&b);
        CHECK(!GetFirstDocPosition() && m_docList.IsEmpty());
    }
};

struct Frame : CFrameWnd {
    Frame() { m_bAutoMenuEnable = FALSE; }
    void PostNcDestroy() override {}
};

HACCEL shortcut(WORD key, WORD cmd) {
    ACCEL entry{FVIRTKEY | FCONTROL, key, cmd};
    return CreateAcceleratorTableW(&entry, 1);
}

void checkKey(HACCEL table, WORD key, WORD cmd) {
    ACCEL entry{};
    CHECK(table && CopyAcceleratorTableW(table, &entry, 1) == 1);
    if (entry.key != key || entry.cmd != cmd)
        std::printf("expected %d / %d, received %d / %d\n", key, cmd, entry.key, entry.cmd);
    CHECK(entry.key == key && entry.cmd == cmd && (entry.fVirt & FCONTROL));
}

void shortcuts(Multi& type) {
    CKeyboardManager manager;
    CHECK(afxKeyboardManager == &manager);
    Frame frame;
    type.m_hAccelTable = shortcut('K', 2101);
    frame.m_hAccelTable = shortcut('A', 2102);
    CHECK(manager.UpdateAccelTable(&type, shortcut('L', 2103)));
    checkKey(type.m_hAccelTable, 'L', 2103);
    checkKey(frame.m_hAccelTable, 'A', 2102);
    WCHAR path[128]{};
    swprintf_s(path, L"Software\\OpenMFC_KeyboardTest_%lu_%lu\\", GetCurrentProcessId(), GetTickCount());
    CHECK(type.IsKindOf(RUNTIME_CLASS(CMultiDocTemplate)));
    POSITION pos = app.GetFirstDocTemplatePosition();
    CHECK(pos && app.GetNextDocTemplate(pos) == &type);
    CHECK(manager.SaveState(path, &frame));
    for (UINT id : {0u, 31245u}) {
        WCHAR section[180]{};
        swprintf_s(section, L"%sKeyboard-%u", path, id);
        ACCEL saved{};
        DWORD bytes = sizeof(saved);
        CHECK(RegGetValueW(HKEY_CURRENT_USER, section, L"Accelerators", RRF_RT_REG_BINARY,
                           nullptr, &saved, &bytes) == ERROR_SUCCESS);
        CHECK(bytes == sizeof(saved) && saved.key == (id ? 'L' : 'A'));
    }
    CHECK(manager.UpdateAccelTable(&type, shortcut('M', 2104)));
    CHECK(manager.UpdateAccelTable(nullptr, shortcut('B', 2105), &frame));
    checkKey(type.m_hAccelTable, 'M', 2104);
    checkKey(frame.m_hAccelTable, 'B', 2105);
    CHECK(manager.LoadState(path, &frame));
    checkKey(type.m_hAccelTable, 'L', 2103);
    checkKey(frame.m_hAccelTable, 'A', 2102);
    path[wcslen(path)-1] = 0;
    RegDeleteTreeW(HKEY_CURRENT_USER, path);
    if (frame.m_hAccelTable) DestroyAcceleratorTable(frame.m_hAccelTable);
    frame.m_hAccelTable = nullptr;
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0)) return 2;
    auto* type = new Multi(31245);
    app.AddDocTemplate(type);
    type->checkList();
    shortcuts(*type);
    CHECK(!afxKeyboardManager);
    return failures ? 1 : 0;
}
