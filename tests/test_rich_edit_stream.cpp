// CRichEditView::Stream: formats, the position in the archive and errors of the file.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxrich.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}


namespace {
CWinApp app;
int failures = 0;
#define CHECK_(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

enum class Fault { None, File, Memory, User };

struct Storage : CFile {
    std::vector<BYTE> data;
    size_t position = 0;
    Fault fault = Fault::None;

    void Fail() {
        if (fault == Fault::File) AfxThrowFileException(CFileException::diskFull);
        if (fault == Fault::Memory) AfxThrowMemoryException();
        if (fault == Fault::User) AfxThrowUserException();
    }
    void Write(const void* buffer, UINT count) override {
        Fail();
        const auto* bytes = static_cast<const BYTE*>(buffer);
        data.insert(data.end(), bytes, bytes + count);
    }
    UINT Read(void* buffer, UINT count) override {
        Fail();
        const UINT found = (std::min)(count, static_cast<UINT>(data.size() - position));
        if (found) std::memcpy(buffer, data.data() + position, found);
        position += found;
        return found;
    }
    void Flush() override {}
    void Close() override {}
};

struct Document : CRichEditDoc {
    CRichEditCntrItem* CreateClientItem(REOBJECT*) const override { return nullptr; }
};

struct View : CRichEditView {
    void PostNcDestroy() override {}
    CString Text() {
        CString text;
        GetWindowText(text);
        return text;
    }
};

// Returns the cause of the file exception, or -1 without an exception.
int Transfer(View& view, Storage& file, UINT mode, BOOL selection = FALSE) {
    CArchive archive(&file, mode | CArchive::bNoFlushOnDelete);
    int cause = -1;
    try {
        view.Stream(archive, selection);
        archive.Close();
    } catch (CFileException* error) {
        cause = error->m_cause;
        error->Delete();
        archive.Abort();
    }
    return cause;
}

void TestStream(CFrameWnd& frame) {
    Document document;
    document.m_bAutoDelete = FALSE;       // it is not on the heap
    View view;
    CCreateContext context;
    context.m_pCurrentDoc = &document;
    CHECK(view.Create(nullptr, nullptr, WS_CHILD, CRect(0, 0, 200, 100), &frame, AFX_IDW_PANE_FIRST, &context));
    CString sample;
    for (int i = 0; i < 900; ++i) sample += L"abcdefghij";

    for (BOOL rich : {FALSE, TRUE}) {
        document.m_bRTF = rich;
        view.SetWindowText(sample);
        Storage file;
        CHECK(Transfer(view, file, CArchive::store) == -1);
        CHECK(rich ? file.data.size() > 9000 && !std::memcmp(file.data.data(), "{\\rtf", 5) : file.data.size() == 9000);
        view.SetWindowText(L"old");
        CHECK(Transfer(view, file, CArchive::load) == -1);
        CHECK(view.Text().Left(9000) == sample);

        // Data that was stored before comes first.
        Storage mixed;
        CArchive archive(&mixed, CArchive::store);
        archive << static_cast<int>(0x01020304);
        view.Stream(archive, FALSE);
        archive << static_cast<BYTE>('!');
        archive.Close();
        CHECK(mixed.data.size() == file.data.size() + 5);
        CHECK(mixed.data[0] == 4 && mixed.data[4] == file.data[0] && mixed.data.back() == '!');

        const struct { Fault fault; int cause; } cases[] = {
            {Fault::File, CFileException::diskFull},
            {Fault::Memory, CFileException::genericException},
            {Fault::User, CFileException::genericException},
        };
        for (const auto& test : cases) {
            view.SetWindowText(L"text");
            Storage broken;
            broken.fault = test.fault;
            CHECK(Transfer(view, broken, CArchive::store) == test.cause);
            CHECK(Transfer(view, broken, CArchive::load) == test.cause);
        }
    }
    view.DestroyWindow();
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    struct Frame : CFrameWnd { void PostNcDestroy() override {} } frame;
    CHECK(frame.Create(nullptr, L"rich edit stream", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200)));
    TestStream(frame);
    frame.DestroyWindow();
    if (!failures) std::puts("Rich edit stream checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
