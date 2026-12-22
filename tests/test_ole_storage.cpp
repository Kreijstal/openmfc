#include "ole_test_control.h"
#include <cstring>
#include <initializer_list>

static LONG WINAPI Report(EXCEPTION_POINTERS* e) {
    printf("@exception %lx at %p address %p\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress, (void*)e->ExceptionRecord->ExceptionInformation[1]);
    void* frames[40]; const int n = CaptureStackBackTrace(0, 40, frames, nullptr);
    for (int i = 0; i < n; ++i) { HMODULE m = nullptr; wchar_t name[MAX_PATH]{}; GetModuleHandleExW(6, (LPCWSTR)frames[i], &m); GetModuleFileNameW(m, name, MAX_PATH); printf("@  %ls+%llx\n", wcsrchr(name, 92) ? wcsrchr(name, 92) + 1 : name, (unsigned long long)((BYTE*)frames[i] - (BYTE*)m)); }
    return EXCEPTION_CONTINUE_SEARCH;
}
namespace {

// Two classes without a server. The default handler of OLE works for them.
const CLSID kObjectClass = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x3a, 0x01}};
const CLSID kOtherClass = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x3a, 0x02}};

struct RegisteredClass {
    HKEY root = HKEY_CURRENT_USER;
    wchar_t key[80] = L"Software\\Classes\\CLSID\\";
    RegisteredClass(const CLSID& id, const wchar_t* name) {
        ::StringFromGUID2(id, key + wcslen(key), 40);
        printf("@21 ");
        CHECK(::RegSetValueW(root, key, REG_SZ, name, 0) == ERROR_SUCCESS);
        LPOLESTR type = nullptr;
        if (SUCCEEDED(::OleRegGetUserType(id, USERCLASSTYPE_FULL, &type))) {
            ::CoTaskMemFree(type);
            return;
        }
        // Not every system merges the classes of the user with the common ones.
        ::RegDeleteTreeW(root, key);
        root = HKEY_LOCAL_MACHINE;
        printf("@30 ");
        CHECK(::RegSetValueW(root, key, REG_SZ, name, 0) == ERROR_SUCCESS);
    }
    ~RegisteredClass() { ::RegDeleteTreeW(root, key); }
};


struct Document : COleDocument {
    explicit Document(bool compound) {
        m_bAutoDelete = FALSE;
        printf("@39 ");
        CHECK(m_dwNextItemNumber == 1 && m_docItemList.IsEmpty());
        printf("@40 ");
        CHECK(m_bRemember && m_bSameAsLoad && !m_lpRootStg);
        if (!compound) return;
        m_bCompoundFile = TRUE;
        ILockBytes* backing = nullptr;
        printf("@44 ");
        CHECK(SUCCEEDED(CreateILockBytesOnHGlobal(nullptr, TRUE, &backing)));
        if (backing) {
            CHECK(SUCCEEDED(StgCreateDocfileOnILockBytes(backing,
                STGM_READWRITE | STGM_CREATE | STGM_SHARE_EXCLUSIVE, 0, &m_lpRootStg)));
            backing->Release();
        }
    }

    void startSaveAs() {
        m_bSameAsLoad = FALSE;
        m_lpRootStg->Release();
        m_lpRootStg = nullptr;
        printf("@56 ");
        CHECK(SUCCEEDED(StgCreateDocfile(nullptr, STGM_DELETEONRELEASE | STGM_CREATE |
                STGM_SHARE_EXCLUSIVE | STGM_READWRITE, 0, &m_lpRootStg)));
    }

    void printDevice(COleClientItem& item) {
        PRINTDLGW dialog{};
        dialog.lStructSize = sizeof(dialog);
        static const WCHAR devices[] = L"Driver\0Printer\0Port\0";
        dialog.hDevNames = GlobalAlloc(GHND, sizeof(DEVNAMES) + sizeof(devices));
        dialog.hDevMode = GlobalAlloc(GHND, sizeof(DEVMODEW) + 2);
        auto* names = static_cast<DEVNAMES*>(GlobalLock(dialog.hDevNames));
        names->wDriverOffset = sizeof(DEVNAMES) / sizeof(WCHAR);
        names->wDeviceOffset = names->wDriverOffset + 7;
        names->wOutputOffset = names->wDeviceOffset + 8;
        std::memcpy(names + 1, devices, sizeof(devices));
        GlobalUnlock(dialog.hDevNames);
        auto* mode = static_cast<DEVMODEW*>(GlobalLock(dialog.hDevMode));
        mode->dmSize = sizeof(DEVMODEW);
        mode->dmDriverExtra = 2;
        mode->dmOrientation = DMORIENT_LANDSCAPE;
        *reinterpret_cast<WORD*>(mode + 1) = 0x55aa;
        GlobalUnlock(dialog.hDevMode);
        printf("@78 ");
        CHECK(ApplyPrintDevice(&dialog));
        printf("@79 ");
        CHECK(m_ptd && m_ptd->tdDriverNameOffset == sizeof(DVTARGETDEVICE));
        if (m_ptd) {
            auto* start = reinterpret_cast<const BYTE*>(m_ptd);
            printf("@82 ");
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdDriverNameOffset), L"Driver"));
            printf("@83 ");
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdDeviceNameOffset), L"Printer"));
            printf("@84 ");
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdPortNameOffset), L"Port"));
            auto* copy = reinterpret_cast<const DEVMODEW*>(start + m_ptd->tdExtDevmodeOffset);
            printf("@86 ");
            CHECK(copy->dmOrientation == DMORIENT_LANDSCAPE && copy->dmDriverExtra == 2);
            printf("@87 ");
            CHECK(*reinterpret_cast<const WORD*>(copy + 1) == 0x55aa);
            printf("@88 ");
            CHECK(item.SetPrintDevice(m_ptd));
        }
        printf("@90 ");
        CHECK(item.SetPrintDevice(&dialog));
        printf("@91 ");
        CHECK(item.SetPrintDevice(static_cast<const DVTARGETDEVICE*>(nullptr)));
        printf("@92 ");
        CHECK(ApplyPrintDevice(static_cast<const PRINTDLGW*>(nullptr)) && !m_ptd);
        printf("@93 ");
        CHECK(!GlobalFree(dialog.hDevNames));
        printf("@94 ");
        CHECK(!GlobalFree(dialog.hDevMode));
    }

    void checkList(COleClientItem* item) {
        printf("@98 ");
        CHECK(m_docItemList.GetCount() == (item ? 1 : 0));
        POSITION pos = GetStartPosition();
        if (item) {
            CHECK(pos && GetNextClientItem(pos) == item);
            printf("@102 ");
            CHECK(m_docItemList.GetHead() == item);
        }
        printf("@104 ");
        CHECK(pos == nullptr);
    }
};

struct Item : COleClientItem {
    explicit Item(Document* doc) : COleClientItem(doc) {}

    void create(bool compound) {
        printf("@112 ");
        CHECK(!m_dwItemNumber && !m_lpStorage && !m_lpObject && !m_lpViewObject);
        m_dwItemNumber = 42;
        GetItemStorage();
        printf("@115 ");
        CHECK(m_lpStorage && (!!m_lpLockBytes != compound));
        if (compound && m_lpStorage) {
            STATSTG stat{};
            printf("@118 ");
            CHECK(SUCCEEDED(m_lpStorage->Stat(&stat, STATFLAG_DEFAULT)));
            printf("@119 ");
            CHECK(stat.pwcsName && !wcscmp(stat.pwcsName, L"Embedding 42"));
            CoTaskMemFree(stat.pwcsName);
        }
        printf("@122 ");
        CHECK(SUCCEEDED(OleCreateDefaultHandler(kObjectClass, nullptr, IID_PPV_ARGS(&m_lpObject))));
        IPersistStorage* persist = nullptr;
        printf("@124 ");
        CHECK(m_lpObject && SUCCEEDED(m_lpObject->QueryInterface(IID_PPV_ARGS(&persist))));
        if (!persist) return;
        CHECK(SUCCEEDED(persist->InitNew(m_lpStorage)));
        printf("@127 ");
        CHECK(SUCCEEDED(OleSave(persist, m_lpStorage, TRUE)));
        printf("@128 ");
        CHECK(SUCCEEDED(persist->SaveCompleted(nullptr)));
        persist->Release();
        printf("@130 ");
        CHECK(FinishCreate(S_OK));
        printf("@131 ");
        CHECK(m_lpViewObject && m_nItemState == 1 && m_nItemType == OT_EMBEDDED);
    }

    void descriptor() {
        STGMEDIUM medium{};
        POINT offset{12,34};
        SIZE size{36,45};
        GetObjectDescriptorData(&offset, &size, &medium);
        printf("@139 ");
        CHECK(medium.tymed == TYMED_HGLOBAL && medium.hGlobal);
        if (!medium.hGlobal) return;
        auto* data = static_cast<OBJECTDESCRIPTOR*>(GlobalLock(medium.hGlobal));
        printf("@142 ");
        CHECK(data && data->cbSize <= GlobalSize(medium.hGlobal));
        if (data) {
            CHECK(data->clsid == kObjectClass && data->dwDrawAspect == DVASPECT_CONTENT);
            HDC dc = GetDC(nullptr);
            printf("@146 ");
            CHECK(data->pointl.x == MulDiv(offset.x, 2540, GetDeviceCaps(dc, LOGPIXELSX)));
            printf("@147 ");
            CHECK(data->pointl.y == MulDiv(offset.y, 2540, GetDeviceCaps(dc, LOGPIXELSY)));
            printf("@148 ");
            CHECK(data->sizel.cx == MulDiv(size.cx, 2540, GetDeviceCaps(dc, LOGPIXELSX)));
            printf("@149 ");
            CHECK(data->sizel.cy == MulDiv(size.cy, 2540, GetDeviceCaps(dc, LOGPIXELSY)));
            ReleaseDC(nullptr, dc);
            printf("@151 ");
            CHECK(data->dwFullUserTypeName == sizeof(*data));
            printf("@152 ");
            CHECK(data->dwSrcOfCopy > data->dwFullUserTypeName && data->dwSrcOfCopy < data->cbSize);
            if (data->dwSrcOfCopy && data->dwSrcOfCopy < data->cbSize) {
                auto* base = reinterpret_cast<BYTE*>(data);
                printf("@155 ");
                CHECK(!wcscmp(reinterpret_cast<WCHAR*>(base + data->dwFullUserTypeName),
                              reinterpret_cast<WCHAR*>(base + data->dwSrcOfCopy)));
            }
            GlobalUnlock(medium.hGlobal);
        }
        printf("@160 ");
        ReleaseStgMedium(&medium);
    }

    void clipboard() {
        COleDataSource source;
        POINT offset{17, 7};
        SIZE size{10, 30};
        GetClipboardData(&source, FALSE, &offset, &size);
        auto* data = static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject));
        printf("@169 ");
        CHECK(data);
        if (!data) return;
        FORMATETC format{static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Object Descriptor")),
                         nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium{};
        printf("@174 ");
        CHECK(data->GetData(&format, &medium) == S_OK && medium.tymed == TYMED_HGLOBAL);
        if (medium.tymed == TYMED_HGLOBAL) {
            auto* descriptor = static_cast<OBJECTDESCRIPTOR*>(GlobalLock(medium.hGlobal));
            printf("@177 ");
            CHECK(descriptor && descriptor->clsid == kObjectClass);
            printf("@178 ");
            CHECK(descriptor && descriptor->pointl.x > descriptor->pointl.y);
            printf("@179 ");
            CHECK(descriptor && descriptor->sizel.cy > descriptor->sizel.cx);
            GlobalUnlock(medium.hGlobal);
            printf("@181 ");
            ReleaseStgMedium(&medium);
        }
        format.cfFormat = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Embedded Object"));
        format.tymed = TYMED_ISTORAGE;
        CHECK(data->QueryGetData(&format) == S_OK);
    }

    void checkCommit(bool compound) {
        printf("@189 ");
        CHECK(!!m_bNeedCommit == compound);
        IStorage* previous = m_lpStorage;
        CommitItem(TRUE);
        printf("@192 ");
        CHECK(!m_bNeedCommit && !m_lpNewStorage && m_lpStorage == previous);
    }

    void saveAs(Document& doc, BOOL success) {
        IStorage* previous = m_lpStorage;
        printf("@197 ");
        doc.startSaveAs();
        CMemFile file;
        CArchive output(&file, CArchive::store);
        output.m_bForceFlat = FALSE;
        WriteItem(output);
        output.Close();
        printf("@203 ");
        CHECK(m_bNeedCommit && m_lpNewStorage && m_lpStorage == previous);
        IStorage* pending = m_lpNewStorage;
        CommitItem(success);
        printf("@206 ");
        CHECK(!m_bNeedCommit && !m_lpNewStorage);
        printf("@207 ");
        CHECK(m_lpStorage == (success ? pending : previous));
    }

    void closeAndConvert() {
        auto* object = m_lpObject;
        auto* storage = m_lpStorage;
        printf("@213 ");
        CHECK(!IsModified());
        printf("@214 ");
        Close(OLECLOSE_NOSAVE);
        printf("@215 ");
        CHECK(m_lpObject == object && m_lpStorage == storage && GetItemState() == loadedState);
        printf("@216 ");
        CHECK(Reload());
        printf("@217 ");
        CHECK(m_lpObject && m_lpStorage == storage && GetItemState() == loadedState);
        printf("@218 ");
        CHECK(SetIconicMetafile(nullptr) && m_nDrawAspect == DVASPECT_CONTENT);
        STGMEDIUM medium{};
        medium.tymed = TYMED_MFPICT;
        medium.hMetaFilePict = OleMetafilePictFromIconAndLabel(
            LoadIcon(nullptr, IDI_APPLICATION), L"Image", nullptr, 0);
        printf("@223 ");
        CHECK(medium.hMetaFilePict && SetIconicMetafile(medium.hMetaFilePict));
        printf("@224 ");
        CHECK(m_nDrawAspect == DVASPECT_CONTENT);
        printf("@225 ");
        ReleaseStgMedium(&medium);
        printf("@226 ");
        SetDrawAspect(DVASPECT_ICON);
        medium = {};
        medium.tymed = TYMED_MFPICT;
        medium.hMetaFilePict = GetIconicMetafile();
        printf("@230 ");
        CHECK(medium.hMetaFilePict && m_nDrawAspect == DVASPECT_ICON && IsModified());
        if (medium.hMetaFilePict) {
            auto* picture = static_cast<METAFILEPICT*>(GlobalLock(medium.hMetaFilePict));
            printf("@233 ");
            CHECK(picture && picture->hMF && GetMetaFileBitsEx(picture->hMF, 0, nullptr));
            GlobalUnlock(medium.hMetaFilePict);
            printf("@235 ");
            ReleaseStgMedium(&medium);
        }
        printf("@237 ");
        SetDrawAspect(DVASPECT_CONTENT);
        printf("@238 ");
        CHECK(ConvertTo(kOtherClass));
        CLSID converted{};
        printf("@240 ");
        CHECK(m_lpStorage == storage && SUCCEEDED(ReadClassStg(storage, &converted)));
        printf("@241 ");
        CHECK(converted == kOtherClass && GetItemState() == loadedState);
    }

    void freezeBitmap() {
        auto* original = m_lpStorage;
        IOleCache* cache = nullptr;
        printf("@247 ");
        CHECK(SUCCEEDED(m_lpObject->QueryInterface(IID_PPV_ARGS(&cache))));
        if (!cache) return;
        FORMATETC format{CF_DIB, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        DWORD connection = 0;
        printf("@251 ");
        CHECK(SUCCEEDED(cache->Cache(&format, ADVF_NODATA, &connection)));
        STGMEDIUM data{};
        data.tymed = TYMED_HGLOBAL;
        data.hGlobal = GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER) + 16);
        auto* header = static_cast<BITMAPINFOHEADER*>(GlobalLock(data.hGlobal));
        header->biSize = sizeof(*header);
        header->biWidth = header->biHeight = 2;
        header->biPlanes = 1;
        header->biBitCount = 32;
        header->biCompression = BI_RGB;
        header->biSizeImage = 16;
        GlobalUnlock(data.hGlobal);
        printf("@263 ");
        CHECK(cache->SetData(&format, &data, FALSE) == S_OK);
        printf("@264 ");
        ReleaseStgMedium(&data);
        cache->Release();
        printf("@266 ");
        CHECK(FreezeLink());
        printf("@267 ");
        CHECK(m_lpStorage && original != m_lpStorage && GetItemState() == loadedState);
        printf("@268 ");
        CHECK(m_nItemType == OT_STATIC && m_dwItemNumber && m_dwItemNumber != 42);
        printf("@269 ");
        CHECK(GetDocument()->IsModified());
    }

    mutable SCODE reported = S_OK;
    BOOL ReportError(SCODE error) const override {
        reported = error;
        return TRUE;
    }

    void serverCallbacks() {
        COleDataSource empty;
        Control server;
        server.provider = empty.GetInterface(&IID_IDataObject);
        auto* object = m_lpObject;
        auto* storage = m_lpStorage;
        m_lpObject = &server;
        MSG message{};
        printf("@286 ");
        CHECK(DoVerb(OLEIVERB_SHOW, nullptr, &message));
        printf("@287 ");
        CHECK(server.verbMessage == &message && server.verbIndex == -1);
        printf("@288 ");
        CHECK(!m_bLinkUnavail && GetItemState() == loadedState && m_scLast == S_OK);
        server.verbResult = E_FAIL;
        printf("@290 ");
        CHECK(!DoVerb(OLEIVERB_SHOW, nullptr));
        printf("@291 ");
        CHECK(m_bLinkUnavail && GetItemState() == loadedState && m_scLast == E_FAIL);
        printf("@292 ");
        CHECK(reported == E_FAIL);
        server.verbResult = S_OK;
        Activate(OLEIVERB_SHOW, nullptr);
        printf("@295 ");
        CHECK(!m_bLinkUnavail && m_scLast == S_OK);
        // An empty data source cannot be rendered as a static object.
        printf("@297 ");
        CHECK(!FreezeLink());
        printf("@298 ");
        CHECK(m_lpObject == &server && m_lpStorage == storage);
        printf("@299 ");
        CHECK(m_scLast == S_OK && m_dwItemNumber == 1);
        m_lpObject = object;
        printf("@301 ");
        CHECK(server.refs == 1);
    }

    void checkLoaded() {
        printf("@305 ");
        CHECK(m_dwItemNumber == 42 && m_nDrawAspect == DVASPECT_CONTENT);
        printf("@306 ");
        CHECK(m_lpStorage && m_lpObject && m_lpViewObject && m_nItemState == 1);
    }
};

struct ObservedItem : Item {
    using Item::Item;
    int dataCalls = 0, changes = 0, activated = 0, deactivated = 0;
    int storageCalls = 0, written = 0, committed = 0;
    OLE_NOTIFICATION code = OLE_CHANGED;
    DWORD param = 0;
    FORMATETC* seenFormat = nullptr;
    STGMEDIUM* seenMedium = nullptr;

    void OnDataChange(FORMATETC* format, STGMEDIUM* medium) override {
        ++dataCalls;
        seenFormat = format;
        seenMedium = medium;
    }
    void OnChange(OLE_NOTIFICATION value, DWORD detail) override {
        ++changes;
        code = value;
        param = detail;
        COleClientItem::OnChange(value, detail);
    }
    void OnActivateUI() override { ++activated; }
    void OnDeactivateUI(BOOL canUndo) override { deactivated = canUndo ? 1 : -1; }
    void GetItemStorage() override {
        ++storageCalls;
        COleClientItem::GetItemStorage();
    }
    void WriteItem(CArchive& archive) override {
        ++written;
        COleClientItem::WriteItem(archive);
    }
    void CommitItem(BOOL success) override {
        ++committed;
        COleClientItem::CommitItem(success);
    }

    void checkNotifications() {
        auto* sink = static_cast<IAdviseSink*>(GetInterface(&IID_IAdviseSink));
        auto* site = static_cast<IOleInPlaceSite*>(GetInterface(&IID_IOleInPlaceSite));
        auto* client = GetClientSite();
        printf("@349 ");
        CHECK(sink && site && client);
        if (!sink || !site || !client) return;
        FORMATETC format{CF_TEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium{};
        sink->OnDataChange(&format, &medium);
        printf("@354 ");
        CHECK(dataCalls == 1 && seenFormat == &format && seenMedium == &medium);
        GetDocument()->SetModifiedFlag(FALSE);
        sink->OnViewChange(DVASPECT_ICON, -1);
        printf("@357 ");
        CHECK(code == OLE_CHANGED && param == DVASPECT_ICON && GetDocument()->IsModified());
        GetDocument()->SetModifiedFlag(FALSE);
        sink->OnSave();
        printf("@360 ");
        CHECK(code == OLE_SAVED && param == 0 && GetDocument()->IsModified());
        sink->OnClose();
        printf("@362 ");
        CHECK(code == OLE_CLOSED && param == 0);
        printf("@363 ");
        CHECK(client->OnShowWindow(TRUE) == S_OK && GetItemState() == openState);
        printf("@364 ");
        CHECK(code == OLE_CHANGED_STATE && param == openState);
        int before = changes;
        printf("@366 ");
        CHECK(client->OnShowWindow(TRUE) == S_OK && changes == before);
        printf("@367 ");
        CHECK(client->OnShowWindow(FALSE) == S_OK && GetItemState() == loadedState);
        printf("@368 ");
        CHECK(code == OLE_CHANGED_STATE && param == loadedState);
        printf("@369 ");
        CHECK(site->OnInPlaceActivate() == S_OK && GetItemState() == activeState);
        printf("@370 ");
        CHECK(code == OLE_CHANGED_STATE && param == activeState);
        printf("@371 ");
        CHECK(site->OnUIActivate() == S_OK && activated == 1);
        printf("@372 ");
        CHECK(site->OnUIDeactivate(TRUE) == S_OK && deactivated == 1);
        printf("@373 ");
        CHECK(site->OnInPlaceDeactivate() == S_OK && GetItemState() == loadedState);
        printf("@374 ");
        CHECK(code == OLE_CHANGED_STATE && param == loadedState);
        CMemFile file;
        CArchive output(&file, CArchive::store);
        Serialize(output);
        output.Close();
        printf("@379 ");
        CHECK(written == 1);
    }
};

void registryIcon() {
    // Limit the temporary class registration to this process.
    WCHAR path[128];
    swprintf_s(path, L"Software\\OpenMfcIconTest-%lu", GetCurrentProcessId());
    HKEY temporary = nullptr;
    DWORD created = 0;
    printf("@389 ");
    CHECK(RegCreateKeyExW(HKEY_CURRENT_USER, path, 0, nullptr, REG_OPTION_VOLATILE,
                         KEY_ALL_ACCESS, nullptr, &temporary, &created) == ERROR_SUCCESS);
    if (!temporary) return;
    if (created != REG_CREATED_NEW_KEY) {
        RegCloseKey(temporary);
        printf("@394 ");
        CHECK(false);
        return;
    }
    const auto status = RegOverridePredefKey(HKEY_CLASSES_ROOT, temporary);
    printf("@398 ");
    CHECK(status == ERROR_SUCCESS);
    if (status == ERROR_SUCCESS) {
        CLSID id{};
        printf("@401 ");
        CHECK(SUCCEEDED(CoCreateGuid(&id)));
        WCHAR guid[40], subkey[100], location[MAX_PATH];
        StringFromGUID2(id, guid, _countof(guid));
        swprintf_s(subkey, L"CLSID\\%s\\DefaultIcon", guid);
        HKEY key = nullptr;
        printf("@406 ");
        CHECK(RegCreateKeyExW(temporary, subkey, 0, nullptr, REG_OPTION_VOLATILE, KEY_WRITE,
                             nullptr, &key, nullptr) == ERROR_SUCCESS);
        if (key) {
            GetSystemDirectoryW(location, MAX_PATH);
            wcscat_s(location, L"\\shell32.dll,0");
            printf("@411 ");
            CHECK(RegSetValueExW(key, nullptr, 0, REG_SZ, reinterpret_cast<BYTE*>(location),
                                DWORD((wcslen(location) + 1) * sizeof(WCHAR))) == ERROR_SUCCESS);
            RegCloseKey(key);
            HICON icon = COleClientItem::GetIconFromRegistry(id);
            printf("@415 ");
            CHECK(icon != nullptr);
            if (icon) DestroyIcon(icon);
        }
        printf("@418 ");
        CHECK(RegOverridePredefKey(HKEY_CLASSES_ROOT, nullptr) == ERROR_SUCCESS);
    }
    RegCloseKey(temporary);
    printf("@421 ");
    CHECK(RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
}

void roundTrip(bool compound, bool forceFlat) {
    Document doc(compound);
    CMemFile file;
    const bool external = compound && !forceFlat;
    {
        Item item(&doc);
        printf("@430 ");
        doc.checkList(&item);
        printf("@431 ");
        item.create(compound);
        printf("@432 ");
        item.descriptor();
        CArchive output(&file, CArchive::store);
        output.m_bForceFlat = forceFlat;
        printf("@435 ");
        item.Serialize(output);
        output.Close();
        printf("@437 ");
        item.checkCommit(external);
    }
    printf("@439 ");
    doc.checkList(nullptr);
    file.SeekToBegin();
    const BYTE header[] = {0,1,0,0,42,0,0,0,1,0,0,0,0,0,1,0,0,0};
    BYTE actual[sizeof(header)]{};
    printf("@443 ");
    CHECK(file.Read(actual, sizeof(actual)) == sizeof(header));
    printf("@444 ");
    CHECK(!std::memcmp(actual, header, sizeof(header)));
    if (external) {
        CHECK(file.GetLength() == sizeof(header));
    } else {
        DWORD length = 0;
        printf("@449 ");
        CHECK(file.Read(&length, sizeof(length)) == sizeof(length));
        printf("@450 ");
        CHECK(length && file.GetLength() == sizeof(header) + sizeof(length) + length);
        ULONGLONG signature = 0;
        printf("@452 ");
        CHECK(file.Read(&signature, sizeof(signature)) == sizeof(signature));
        printf("@453 ");
        CHECK(signature == 0xe11ab1a1e011cfd0ULL);
    }
    if (forceFlat) return;
    file.SeekToBegin();
    CArchive input(&file, CArchive::load);
    input.m_bForceFlat = FALSE;
    Item copy(&doc);
    copy.Serialize(input);
    copy.checkLoaded();
}
}

int main() { SetUnhandledExceptionFilter(Report);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    printf("@469 ");
    registryIcon();
    printf("@470 ");
    const RegisteredClass object(kObjectClass, L"OpenMFC test object");
    printf("@471 ");
    const RegisteredClass other(kOtherClass, L"OpenMFC other test object");
    {
        Document doc(false);
        Item image(&doc);
        printf("@475 ");
        image.create(false);
        printf("@476 ");
        image.closeAndConvert();
    }
    {
        Document doc(false);
        Item refused(&doc);
        printf("@481 ");
        refused.create(false);
        printf("@482 ");
        refused.serverCallbacks();
    }
    for (bool compound : {false, true}) {
        Document doc(compound);
        Item bitmap(&doc);
        printf("@487 ");
        bitmap.create(compound);
        printf("@488 ");
        bitmap.freezeBitmap();
    }
    for (int i = 0; i < 4; ++i) {
        try {
            if (i == 3) {
                Document doc(true);
                ObservedItem item(&doc);
                printf("@495 ");
                item.create(true);
                printf("@496 ");
                CHECK(item.storageCalls == 1);
                printf("@497 ");
                item.checkNotifications();
                printf("@498 ");
                doc.printDevice(item);
                printf("@499 ");
                item.clipboard();
                printf("@500 ");
                item.saveAs(doc, FALSE);
                printf("@501 ");
                item.saveAs(doc, TRUE);
            } else {
                roundTrip(i != 0, i == 2);
            }
        } catch (CException* error) {
            std::printf("FAIL case %d: %s\n", i, error->GetRuntimeClass()->m_lpszClassName);
            error->Delete();
            ++failures;
        }
    }
    OleUninitialize();
    return failures ? 1 : 0;
}
