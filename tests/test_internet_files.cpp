// Verify the x64 WinINet wrappers from a client compiled against the MFC SDK.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxinet.h>
#include <cstdio>

namespace {
int failures;
void Check(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::fprintf(stderr, "FAILED %s\n", message);
    }
}
constexpr DWORD_PTR context = 0x1122334455667788ULL;

struct File : CInternetFile {
    File() : CInternetFile(nullptr, nullptr, L"/news", L"example.org", context, TRUE) {}

    void Test() {
        Check(m_strFileName == L"/news" && m_strServerName == L"example.org" &&
              GetContext() == context && m_bReadMode && !m_hFile, "internet file construction");
        Check(!m_pbReadBuffer && !m_pbWriteBuffer && !m_nReadBufferBytes &&
              !m_nReadBufferPos && !m_nWriteBufferPos, "empty buffers");
        Check(SetReadBufferSize(16) && m_nReadBufferSize == 16 &&
              m_nReadBufferPos == 16 && m_pbReadBuffer, "initial read buffer");
        Check(!SetReadBufferSize(8) && m_nReadBufferSize == 16, "reject shrinking past position");
        Check(SetWriteBufferSize(16) && m_nWriteBufferSize == 16 &&
              m_pbWriteBuffer && !m_nWriteBufferPos, "initial write buffer");
        memcpy(m_pbWriteBuffer, "1234", 4);
        m_nWriteBufferPos = 4;
        Check(SetWriteBufferSize(32) && m_nWriteBufferSize == 32 &&
              m_nWriteBufferPos == 4 && !memcmp(m_pbWriteBuffer, "1234", 4), "preserve pending output");
        m_nWriteBufferPos = 0;
        Check(SetWriteBufferSize(0) && !m_pbWriteBuffer, "release write buffer");
        try {
            WriteString(L"x");
            Check(false, "write to read-only file must throw");
        } catch (CInternetException* error) {
            Check(error->m_dwContext == context && error->m_dwError == ERROR_INVALID_HANDLE,
                  "read-only exception context");
            error->Delete();
        }
        try {
            Seek(0, CFile::begin);
            Check(false, "buffered seek must throw");
        } catch (CInternetException* error) {
            Check(error->m_dwContext == context && error->m_dwError == ERROR_INVALID_HANDLE,
                  "buffered seek context");
            error->Delete();
        }
        try {
            SetLength(100);
            Check(false, "unsupported set length must throw");
        } catch (CNotSupportedException* error) {
            error->Delete();
        }
        m_hFile = InternetOpenW(L"OpenMFC client", INTERNET_OPEN_TYPE_DIRECT, nullptr, nullptr, 0);
        Check(m_hFile != nullptr, "WinINet handle");
        Close();
        Check(!m_pbWriteBuffer && !m_pbReadBuffer, "close releases buffers");
        Close();
    }
};

struct Http : CHttpFile {
    Http() : CHttpFile(nullptr, nullptr, L"news", L"example.org", L"POST", context) {}
    void Test() {
        Check(GetContext() == context && m_strFileName == L"news" &&
              m_strServerName == L"example.org" && m_bReadMode, "HTTP base fields");
        Check(GetObjectW() == L"news" && GetVerb() == L"POST" &&
              GetFileURL() == L"http://", "HTTP string return slots");
        m_hConnection = reinterpret_cast<HINTERNET>(1);
        Check(GetFileURL() == L"http://example.org/news", "URL with inserted slash");
        m_strObject = L"/other";
        Check(GetFileURL() == L"http://example.org/other", "URL with supplied slash");
        m_hConnection = nullptr;
    }
};

struct Gopher : CGopherFile {
    Gopher(const wchar_t* name) : CGopherFile(nullptr, nullptr, name, 5 * sizeof(wchar_t), context) {}
    void Test() {
        const wchar_t* name = m_Locator;
        Check(name && name[0] == L'a' && name[1] == L'b' && name[2] == 0 &&
              name[3] == L'c' && name[4] == L'd', "counted Gopher locator copy");
        Check(GetContext() == context && m_bReadMode && m_strServerName.IsEmpty(),
              "Gopher base fields");
        try {
            Write("a", 1);
            Check(false, "Gopher write must throw");
        } catch (CNotSupportedException* error) {
            error->Delete();
        }
    }
};
}

int main() {
    static_assert(sizeof(File) == 128 && sizeof(Http) == 144 && sizeof(Gopher) == 152);
    File().Test();
    Http().Test();
    wchar_t buffer[] = { L'a', L'b', 0, L'c', L'd' };
    Gopher gopher(buffer);
    buffer[0] = L'z';
    gopher.Test();
    auto locator = CGopherConnection::CreateLocator(L"folder");
    Check(wcsncmp(locator, L"fol", 3) == 0, "locator return slot");
    if (failures) return 1;
    std::puts("Internet file tests passed");
}
