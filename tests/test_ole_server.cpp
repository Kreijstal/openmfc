#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxdocob.h>
#include <atlcom.h>
#include <cstdio>
#include <cstring>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Document : COleServerDoc {
    Document() { m_bAutoDelete = FALSE; }
    COleServerItem* item = nullptr;
    unsigned requests = 0;
    COleServerItem* OnGetEmbeddedItem() override { ++requests; return item; }
};
struct Item : COleServerItem {
    Item(Document& doc) : COleServerItem(&doc, FALSE) {}
    using COleServerItem::GetDataSource;
    using COleServerItem::IsBlank;
    int shows = 0, hides = 0, opens = 0, renders = 0, saves = 0, updates = 0;
    bool withExtent = false;
    bool accepted = false;
    BOOL OnGetExtent(DVASPECT aspect, CSize& size) override {
        if (!withExtent) return COleServerItem::OnGetExtent(aspect, size);
        size = CSize(50, 60);
        return aspect == DVASPECT_CONTENT;
    }
    BOOL OnSetData(FORMATETC* fmt, STGMEDIUM* medium, BOOL release) override {
        accepted = fmt->cfFormat == CF_UNICODETEXT && medium->tymed == TYMED_HGLOBAL && !release;
        return accepted;
    }
    BOOL OnDraw(CDC* dc, CSize& size) override {
        ++renders;
        size = CSize(1100, 900);
        return dc->Rectangle(0,0,500,500);
    }
    void OnShow() override { ++shows; }
    void OnHide() override { ++hides; }
    void OnOpen() override { ++opens; }
    void OnSaveEmbedding(IStorage* stg) override {
        ++saves;
        CComPtr<IStream> stream;
        CHECK(stg->CreateStream(L"Test", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream) == S_OK);
        if (stream) CHECK(stream->Write("value", 6, nullptr) == S_OK);
    }
    BOOL OnQueryUpdateItems() override { return updates == 0; }
    void OnUpdateItems() override { ++updates; }
    BOOL OnRenderGlobalData(FORMATETC* fmt, HGLOBAL* value) override {
        if (fmt->cfFormat != CF_UNICODETEXT) return FALSE;
        if (!*value) *value = GlobalAlloc(GHND, 20);
        auto* p = GlobalLock(*value);
        memcpy(p, L"rendered", 18);
        GlobalUnlock(*value);
        return TRUE;
    }
};

struct Observer : IAdviseSink {
    ULONG refs = 1;
    unsigned saved = 0, closed = 0, changed = 0, renamed = 0;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IAdviseSink) return E_NOINTERFACE;
        *out = this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    void STDMETHODCALLTYPE OnDataChange(FORMATETC*, STGMEDIUM*) override { ++changed; }
    void STDMETHODCALLTYPE OnViewChange(DWORD, LONG) override {}
    void STDMETHODCALLTYPE OnRename(IMoniker*) override { ++renamed; }
    void STDMETHODCALLTYPE OnSave() override { ++saved; }
    void STDMETHODCALLTYPE OnClose() override { ++closed; }
};

void advise(Item& item, IOleObject* object, IDataObject* data) {
    Observer sink;
    DWORD oleCookie = 0, dataCookie = 0;
    FORMATETC fmt{CF_UNICODETEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    CHECK(object->Advise(&sink, &oleCookie) == S_OK && oleCookie);
    CHECK(data->DAdvise(&fmt, ADVF_NODATA, &sink, &dataCookie) == S_OK && dataCookie);
    CHECK(item.m_lpOleAdviseHolder && item.m_lpDataAdviseHolder);
    item.NotifyChanged();
    item.NotifyClient(OLE_SAVED, 0);
    item.NotifyClient(OLE_CLOSED, 0);
    CHECK(sink.changed == 1 && sink.saved == 1 && sink.closed == 1);
    CHECK(object->Unadvise(oleCookie) == S_OK);
    CHECK(data->DUnadvise(dataCookie) == S_OK);
    item.NotifyChanged();
    item.NotifyClient(OLE_SAVED, 0);
    CHECK(sink.changed == 1 && sink.saved == 1 && sink.refs == 1);
}

void render(Item& item, IOleObject* object, IDataObject* data) {
    FORMATETC fmt{CF_UNICODETEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    FORMATETC mf{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
    CHECK(data->QueryGetData(&fmt) == DV_E_FORMATETC);
    CHECK(data->QueryGetData(&mf) == S_OK);
    item.GetDataSource()->DelayRenderData(CF_UNICODETEXT, &fmt);
    STGMEDIUM medium{};
    CHECK(data->GetData(&fmt, &medium) == S_OK && medium.tymed == TYMED_HGLOBAL);
    if (medium.hGlobal) {
        auto* text = static_cast<LPCWSTR>(GlobalLock(medium.hGlobal));
        CHECK(text && !wcscmp(text, L"rendered"));
        GlobalUnlock(medium.hGlobal);
    }
    ReleaseStgMedium(&medium);
    medium = {};
    medium.tymed = TYMED_HGLOBAL;
    medium.hGlobal = GlobalAlloc(GHND, 20);
    const auto original = medium.hGlobal;
    CHECK(data->GetDataHere(&fmt, &medium) == S_OK && medium.hGlobal == original);
    item.GetDataSource()->DelaySetData(CF_UNICODETEXT, &fmt);
    CHECK(data->SetData(&fmt, &medium, FALSE) == S_OK && item.accepted);
    ReleaseStgMedium(&medium);
    medium = {};
    CHECK(data->GetData(&mf, &medium) == S_OK && medium.tymed == TYMED_MFPICT);
    CHECK(item.renders == 1);
    if (medium.hMetaFilePict) {
        auto* picture = static_cast<METAFILEPICT*>(GlobalLock(medium.hMetaFilePict));
        CHECK(picture && picture->hMF && GetMetaFileBitsEx(picture->hMF, 0, nullptr));
        CHECK(picture && picture->mm == MM_ANISOTROPIC && picture->xExt == 1100 && picture->yExt == 900);
        GlobalUnlock(medium.hMetaFilePict);
    }
    ReleaseStgMedium(&medium);
    medium = {};
    item.GetEmbedSourceData(&medium);
    CHECK(medium.tymed == TYMED_ISTORAGE && medium.pstg && item.saves == 1);
    if (medium.pstg) {
        CComPtr<IStream> stream;
        CHECK(medium.pstg->OpenStream(L"Test", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK);
        char bytes[6]{};
        CHECK(stream && stream->Read(bytes, sizeof(bytes), nullptr) == S_OK && !memcmp(bytes, "value", 6));
    }
    ReleaseStgMedium(&medium);
    medium = {};
    POINT offset{2,3};
    SIZE extent{40,60};
    item.GetObjectDescriptorData(&offset, &extent, &medium);
    CHECK(medium.tymed == TYMED_HGLOBAL && medium.hGlobal);
    if (medium.hGlobal) {
        auto* descriptor = static_cast<OBJECTDESCRIPTOR*>(GlobalLock(medium.hGlobal));
        CHECK(descriptor && descriptor->cbSize <= GlobalSize(medium.hGlobal));
        CHECK(descriptor && descriptor->dwDrawAspect == DVASPECT_CONTENT && descriptor->sizel.cx > 40);
        GlobalUnlock(medium.hGlobal);
    }
    ReleaseStgMedium(&medium);
    medium = {};
    CHECK(!item.GetLinkSourceData(&medium));
    CComPtr<IDataObject> clipboard;
    CHECK(object->GetClipboardData(0, &clipboard) == S_OK && clipboard);
    if (clipboard) {
        CHECK(clipboard->QueryGetData(&fmt) == S_OK);
        FORMATETC embed{static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Embed Source")),
                         nullptr, DVASPECT_CONTENT, -1, TYMED_ISTORAGE};
        CHECK(clipboard->QueryGetData(&embed) == S_OK);
        CHECK(item.saves == 2);
    }
}

struct ActiveItem : CDocObjectServerItem {
    ActiveItem(Document& doc, bool& deleted) : CDocObjectServerItem(&doc, TRUE), destroyed(deleted) {}
    ~ActiveItem() override { destroyed = true; }
    bool& destroyed;
    int shows = 0;
    BOOL OnDraw(CDC*, CSize&) override { return FALSE; }
    void OnShow() override { ++shows; }
};

void autoDelete() {
    Document doc;
    bool deleted = false;
    auto* active = new ActiveItem(doc, deleted);
    auto* object = active->GetOleObject();
    CHECK(object && object->AddRef() == 1);
    if (!object) return;
    CHECK(object->DoVerb(OLEIVERB_SHOW, nullptr, nullptr, -1, nullptr, nullptr) == S_OK);
    CHECK(active->shows == 1 && !deleted);
    CHECK(object->Release() == 0 && deleted);
    CHECK(!doc.GetStartPosition());
}

void run() {
    Document doc;
    Item item(doc);
    doc.item = &item;
    POSITION pos = doc.GetStartPosition();
    CHECK(pos && doc.GetNextServerItem(pos) == &item && !pos);
    CHECK(item.GetDocument() == &doc && item.GetItemName().IsEmpty());
    CHECK(item.m_sizeExtent == CSize(0,0) && !item.m_bNeedUnlock && !item.m_bAutoDelete);
    CHECK(item.IsBlank() && item.IsLinkedItem() && !item.IsConnected());
    COleDataSource* source = item.GetDataSource();
    auto* data = item.GetDataObject();
    auto* object = item.GetOleObject();
    CHECK(source && data && object);
    if (!source || !data || !object) return;
    CHECK(reinterpret_cast<BYTE*>(source) - reinterpret_cast<BYTE*>(&item) == 0x70);
    CHECK(reinterpret_cast<BYTE*>(object) - reinterpret_cast<BYTE*>(&item) == 0xd0);
    CHECK(reinterpret_cast<BYTE*>(data) - reinterpret_cast<BYTE*>(&item) == 0xd8);
    IOleObject* copy = nullptr;
    CHECK(data->QueryInterface(IID_PPV_ARGS(&copy)) == S_OK && copy == object);
    CHECK(item.IsConnected());
    if (copy) CHECK(copy->Release() == 0);
    CHECK(!item.IsConnected());
    CHECK(doc.GetEmbeddedItem() == &item && !item.IsLinkedItem());
    CHECK(doc.GetEmbeddedItem() == &item && doc.requests == 1);
    CHECK(item.IsConnected());
    CHECK(object->AddRef() == 2 && object->Release() == 1);
    CSize size(33,44);
    CHECK(!item.OnGetExtent(DVASPECT_CONTENT, size) && size == CSize(0,0));
    CHECK(item.OnSetExtent(DVASPECT_CONTENT, CSize(22,16)));
    CHECK(!item.OnSetExtent(DVASPECT_ICON, CSize(51,49)) && item.m_sizeExtent == CSize(22,16));
    CHECK(object->GetExtent(DVASPECT_CONTENT, &size) == E_INVALIDARG);
    CHECK(object->SetExtent(DVASPECT_CONTENT, &size) == E_FAIL);
    item.withExtent = true;
    CHECK(object->GetExtent(DVASPECT_CONTENT, &size) == S_OK && size == CSize(50,60));
    CHECK(object->IsUpToDate() == S_FALSE);
    CHECK(object->Update() == S_OK && item.updates == 1 && object->IsUpToDate() == S_OK);
    CHECK(object->DoVerb(OLEIVERB_SHOW, nullptr, nullptr, -1, nullptr, nullptr) == S_OK && item.shows == 1);
    CHECK(object->DoVerb(OLEIVERB_OPEN, nullptr, nullptr, -1, nullptr, nullptr) == S_OK && item.opens == 1);
    CHECK(object->DoVerb(OLEIVERB_HIDE, nullptr, nullptr, -1, nullptr, nullptr) == S_OK && item.hides == 1);
    CHECK(object->DoVerb(-100, nullptr, nullptr, -1, nullptr, nullptr) == E_NOTIMPL);
    render(item, object, data);
    advise(item, object, data);
}
}

int main() {
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    try {
        run();
        autoDelete();
    } catch (CException* error) {
        std::printf("Server exception %s\n", error->GetRuntimeClass()->m_lpszClassName);
        error->Delete();
        ++failures;
    }
    OleUninitialize();
    if (!failures) std::puts("OLE server items, callbacks and presentations passed");
    return failures ? 1 : 0;
}
