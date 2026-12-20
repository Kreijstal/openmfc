#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <atlcom.h>
#include <atlctl.h>
#include <algorithm>
using std::min;
#include <atlhandlerimpl.h>
#include <cstdio>

namespace {
CWinApp app;
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct View : CView {
    void OnDraw(CDC*) override {}
};

struct Document : CDocument {
    int changes = 0;
    int drawn = 0;
    int loaded = 0;
    Document() { m_bAutoDelete = FALSE; }
    void OnChangedViewList() override { ++changes; }
    HRESULT OnLoadDocumentFromStream(IStream* stream, DWORD mode) override {
        CHECK(stream && mode == STGM_READWRITE);
        ++loaded;
        return S_FALSE;
    }
    void OnDrawThumbnail(CDC& dc, LPRECT rect) override {
        ++drawn;
        CHECK(rect && rect->right > rect->left && rect->bottom > rect->top);
        if (rect) dc.FillSolidRect(rect, RGB(30, 45, 93));
    }
    int siteChanges = 0, colors = 0, unloaded = 0;
    BOOL OnCreatePreviewFrame() override { return TRUE; }
    void OnRichPreviewSiteChanged() override { ++siteChanges; }
    void OnRichPreviewBackColorChanged() override { ++colors; }
    void OnRichPreviewTextColorChanged() override { ++colors; }
    void OnUnloadHandler() override { ++unloaded; }
    HRESULT OnPreviewHandlerQueryFocus(HWND* window) override {
        if (window) *window = m_hWndHost;
        return window ? S_OK : E_POINTER;
    }
    void testInterfaces() {
        CComPtr<IPreviewHandler> preview;
        CComPtr<IPreviewHandlerVisuals> visuals;
        CComPtr<IObjectWithSite> site;
        CComPtr<IOleWindow> window;
        CComPtr<IInitializeWithStream> initializer;
        CHECK(ExternalQueryInterface(&IID_IPreviewHandler, reinterpret_cast<void**>(&preview)) == S_OK);
        if (!preview) return;
        CHECK(preview->QueryInterface(IID_PPV_ARGS(&visuals)) == S_OK);
        CHECK(preview->QueryInterface(IID_PPV_ARGS(&window)) == S_OK);
        CHECK(preview->QueryInterface(IID_PPV_ARGS(&site)) == S_OK);
        CHECK(preview->QueryInterface(IID_PPV_ARGS(&initializer)) == S_OK);
        if (!visuals || !site || !window || !initializer) return;
        CHECK(visuals->SetBackgroundColor(RGB(10,20,30)) == S_OK);
        CHECK(visuals->SetTextColor(RGB(60,70,80)) == S_OK);
        CHECK(colors == 2);
        CHECK(m_clrRichPreviewBackColor == RGB(10,20,30) && m_clrRichPreviewTextColor == RGB(60,70,80));
        CComPtr<IStream> stream;
        CHECK(SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)));
        CHECK(site->SetSite(stream) == S_OK);
        CComPtr<IStream> found;
        CHECK(site->GetSite(IID_PPV_ARGS(&found)) == S_OK && found == stream);
        CHECK(site->SetSite(nullptr) == S_OK && siteChanges == 2);
        HWND host = GetDesktopWindow(), actual = nullptr;
        CRect rectangle(2, 4, 101, 133);
        CHECK(preview->SetWindow(host, &rectangle) == S_OK);
        CHECK(window->GetWindow(&actual) == S_OK && actual == host);
        CHECK(window->ContextSensitiveHelp(TRUE) == E_NOTIMPL);
        CHECK(preview->QueryFocus(&actual) == S_OK && actual == host);
        CHECK(initializer->Initialize(stream, STGM_READWRITE) == S_OK);
        CHECK(m_pStream && m_bPreviewHandlerMode && IsSearchAndOrganizeHandler());
        CHECK(preview->DoPreview() == S_FALSE && loaded == 2);
        CHECK(!m_pStream);
        SetModifiedFlag(TRUE);
        CHECK(preview->Unload() == S_OK);
        CHECK(!IsModified() && unloaded == 1 && !m_hWndHost && m_rectHost.IsRectEmpty());
    }

    void testHooks() {
        View view;
        AddView(&view);
        CHECK(changes == 1 && view.GetDocument() == this);
        RemoveView(&view);
        CHECK(changes == 2 && !view.GetDocument());
        IStream* stream = nullptr;
        CHECK(SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)));
        if (stream) {
            CHECK(LoadDocumentFromStream(stream, STGM_READWRITE) == S_FALSE);
            CHECK(loaded == 1);
            stream->Release();
        }
        HBITMAP image = nullptr;
        WTS_ALPHATYPE alpha = WTSAT_UNKNOWN;
        CHECK(GetThumbnail(64, &image, &alpha));
        CHECK(drawn == 1 && image);
        if (image) {
            BITMAP bitmap{};
            CHECK(GetObject(image, sizeof(bitmap), &bitmap) == sizeof(bitmap));
            CHECK(bitmap.bmWidth == 64 && bitmap.bmHeight == 64);
            DeleteObject(image);
        }
    }

    void testChunks() {
        const PROPERTYKEY a = {{0x12ab4785, 0x7d09, 0x4000, {0, 0, 0, 0, 0, 0, 0, 1}}, 14};
        const PROPERTYKEY b = {a.fmtid, 19};
        auto* left = new ATL::CFilterChunkValueImpl;
        auto* right = new ATL::CFilterChunkValueImpl;
        CHECK(!SetChunkValue(left));
        CHECK(SUCCEEDED(left->SetIntValue(a, 123)));
        CHECK(SUCCEEDED(right->SetIntValue(b, 456)));
        CHECK(SetChunkValue(left) && SetChunkValue(right));
        CHECK(m_lstChunks.GetCount() == 2);
        POSITION pos = FindChunk(a.fmtid, a.pid);
        CHECK(pos && m_lstChunks.GetAt(pos) == left);
        CHECK(!FindChunk(a.fmtid, 99));
        ATL::IFilterChunkValue* value = nullptr;
        BeginReadChunks();
        CHECK(ReadNextChunkValue(&value) && value == left);
        CHECK(ReadNextChunkValue(&value) && value == right);
        CHECK(!ReadNextChunkValue(&value));
        RemoveChunk(b.fmtid, b.pid);
        CHECK(!FindChunk(b.fmtid, b.pid) && m_lstChunks.GetCount() == 1);
        ClearChunkList();
        CHECK(m_lstChunks.IsEmpty() && !m_posReadChunk);
    }
};
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    {
        Document doc;
        doc.testHooks();
        doc.testChunks();
        doc.testInterfaces();
    }
    OleUninitialize();
    return failures ? 1 : 0;
}
