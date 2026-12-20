#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <cstdio>
#include <cstring>

namespace {
CWinApp app;
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Document : COleDocument {
    explicit Document(bool compound) {
        m_bAutoDelete = FALSE;
        CHECK(m_dwNextItemNumber == 1 && m_docItemList.IsEmpty());
        CHECK(m_bRemember && m_bSameAsLoad && !m_lpRootStg);
        if (!compound) return;
        m_bCompoundFile = TRUE;
        ILockBytes* backing = nullptr;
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
        CHECK(ApplyPrintDevice(&dialog));
        CHECK(m_ptd && m_ptd->tdDriverNameOffset == sizeof(DVTARGETDEVICE));
        if (m_ptd) {
            auto* start = reinterpret_cast<const BYTE*>(m_ptd);
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdDriverNameOffset), L"Driver"));
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdDeviceNameOffset), L"Printer"));
            CHECK(!wcscmp(reinterpret_cast<LPCWSTR>(start + m_ptd->tdPortNameOffset), L"Port"));
            auto* copy = reinterpret_cast<const DEVMODEW*>(start + m_ptd->tdExtDevmodeOffset);
            CHECK(copy->dmOrientation == DMORIENT_LANDSCAPE && copy->dmDriverExtra == 2);
            CHECK(*reinterpret_cast<const WORD*>(copy + 1) == 0x55aa);
            CHECK(item.SetPrintDevice(m_ptd));
        }
        CHECK(item.SetPrintDevice(&dialog));
        CHECK(item.SetPrintDevice(static_cast<const DVTARGETDEVICE*>(nullptr)));
        CHECK(ApplyPrintDevice(static_cast<const PRINTDLGW*>(nullptr)) && !m_ptd);
        CHECK(!GlobalFree(dialog.hDevNames));
        CHECK(!GlobalFree(dialog.hDevMode));
    }

    void checkList(COleClientItem* item) {
        CHECK(m_docItemList.GetCount() == (item ? 1 : 0));
        POSITION pos = GetStartPosition();
        if (item) {
            CHECK(pos && GetNextClientItem(pos) == item);
            CHECK(m_docItemList.GetHead() == item);
        }
        CHECK(pos == nullptr);
    }
};

struct Item : COleClientItem {
    explicit Item(Document* doc) : COleClientItem(doc) {}

    void create(bool compound) {
        CHECK(!m_dwItemNumber && !m_lpStorage && !m_lpObject && !m_lpViewObject);
        m_dwItemNumber = 42;
        GetItemStorage();
        CHECK(m_lpStorage && (!!m_lpLockBytes != compound));
        if (compound && m_lpStorage) {
            STATSTG stat{};
            CHECK(SUCCEEDED(m_lpStorage->Stat(&stat, STATFLAG_DEFAULT)));
            CHECK(stat.pwcsName && !wcscmp(stat.pwcsName, L"Embedding 42"));
            CoTaskMemFree(stat.pwcsName);
        }
        CHECK(SUCCEEDED(OleCreateDefaultHandler(CLSID_StaticDib, nullptr, IID_PPV_ARGS(&m_lpObject))));
        IPersistStorage* persist = nullptr;
        CHECK(m_lpObject && SUCCEEDED(m_lpObject->QueryInterface(IID_PPV_ARGS(&persist))));
        if (!persist) return;
        CHECK(SUCCEEDED(persist->InitNew(m_lpStorage)));
        CHECK(SUCCEEDED(OleSave(persist, m_lpStorage, TRUE)));
        CHECK(SUCCEEDED(persist->SaveCompleted(nullptr)));
        persist->Release();
        CHECK(FinishCreate(S_OK));
        CHECK(m_lpViewObject && m_nItemState == 1 && m_nItemType == 2);
    }

    void descriptor() {
        STGMEDIUM medium{};
        POINT offset{12,34};
        SIZE size{36,45};
        GetObjectDescriptorData(&offset, &size, &medium);
        CHECK(medium.tymed == TYMED_HGLOBAL && medium.hGlobal);
        if (!medium.hGlobal) return;
        auto* data = static_cast<OBJECTDESCRIPTOR*>(GlobalLock(medium.hGlobal));
        CHECK(data && data->cbSize <= GlobalSize(medium.hGlobal));
        if (data) {
            CHECK(data->clsid == CLSID_StaticDib && data->dwDrawAspect == DVASPECT_CONTENT);
            HDC dc = GetDC(nullptr);
            CHECK(data->pointl.x == MulDiv(offset.x, 2540, GetDeviceCaps(dc, LOGPIXELSX)));
            CHECK(data->pointl.y == MulDiv(offset.y, 2540, GetDeviceCaps(dc, LOGPIXELSY)));
            CHECK(data->sizel.cx == MulDiv(size.cx, 2540, GetDeviceCaps(dc, LOGPIXELSX)));
            CHECK(data->sizel.cy == MulDiv(size.cy, 2540, GetDeviceCaps(dc, LOGPIXELSY)));
            ReleaseDC(nullptr, dc);
            CHECK(data->dwFullUserTypeName == sizeof(*data));
            CHECK(data->dwSrcOfCopy > data->dwFullUserTypeName && data->dwSrcOfCopy < data->cbSize);
            if (data->dwSrcOfCopy && data->dwSrcOfCopy < data->cbSize) {
                auto* base = reinterpret_cast<BYTE*>(data);
                CHECK(!wcscmp(reinterpret_cast<WCHAR*>(base + data->dwFullUserTypeName),
                              reinterpret_cast<WCHAR*>(base + data->dwSrcOfCopy)));
            }
            GlobalUnlock(medium.hGlobal);
        }
        ReleaseStgMedium(&medium);
    }

    void clipboard() {
        COleDataSource source;
        POINT offset{17, 7};
        SIZE size{10, 30};
        GetClipboardData(&source, FALSE, &offset, &size);
        auto* data = static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject));
        CHECK(data);
        if (!data) return;
        FORMATETC format{static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Object Descriptor")),
                         nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium{};
        CHECK(data->GetData(&format, &medium) == S_OK && medium.tymed == TYMED_HGLOBAL);
        if (medium.tymed == TYMED_HGLOBAL) {
            auto* descriptor = static_cast<OBJECTDESCRIPTOR*>(GlobalLock(medium.hGlobal));
            CHECK(descriptor && descriptor->clsid == CLSID_StaticDib);
            CHECK(descriptor && descriptor->pointl.x > descriptor->pointl.y);
            CHECK(descriptor && descriptor->sizel.cy > descriptor->sizel.cx);
            GlobalUnlock(medium.hGlobal);
            ReleaseStgMedium(&medium);
        }
        format.cfFormat = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Embedded Object"));
        format.tymed = TYMED_ISTORAGE;
        CHECK(data->QueryGetData(&format) == S_OK);
    }

    void checkCommit(bool compound) {
        CHECK(!!m_bNeedCommit == compound);
        IStorage* previous = m_lpStorage;
        CommitItem(TRUE);
        CHECK(!m_bNeedCommit && !m_lpNewStorage && m_lpStorage == previous);
    }

    void saveAs(Document& doc, BOOL success) {
        IStorage* previous = m_lpStorage;
        doc.startSaveAs();
        CMemFile file;
        CArchive output(&file, CArchive::store);
        output.m_bForceFlat = FALSE;
        WriteItem(output);
        output.Close();
        CHECK(m_bNeedCommit && m_lpNewStorage && m_lpStorage == previous);
        IStorage* pending = m_lpNewStorage;
        CommitItem(success);
        CHECK(!m_bNeedCommit && !m_lpNewStorage);
        CHECK(m_lpStorage == (success ? pending : previous));
    }

    void checkLoaded() {
        CHECK(m_dwItemNumber == 42 && m_nDrawAspect == DVASPECT_CONTENT);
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
        CHECK(sink && site && client);
        if (!sink || !site || !client) return;
        FORMATETC format{CF_TEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium{};
        sink->OnDataChange(&format, &medium);
        CHECK(dataCalls == 1 && seenFormat == &format && seenMedium == &medium);
        GetDocument()->SetModifiedFlag(FALSE);
        sink->OnViewChange(DVASPECT_ICON, -1);
        CHECK(code == OLE_CHANGED && param == DVASPECT_ICON && GetDocument()->IsModified());
        GetDocument()->SetModifiedFlag(FALSE);
        sink->OnSave();
        CHECK(code == OLE_SAVED && param == 0 && GetDocument()->IsModified());
        sink->OnClose();
        CHECK(code == OLE_CLOSED && param == 0);
        CHECK(client->OnShowWindow(TRUE) == S_OK && GetItemState() == openState);
        CHECK(code == OLE_CHANGED_STATE && param == openState);
        int before = changes;
        CHECK(client->OnShowWindow(TRUE) == S_OK && changes == before);
        CHECK(client->OnShowWindow(FALSE) == S_OK && GetItemState() == loadedState);
        CHECK(code == OLE_CHANGED_STATE && param == loadedState);
        CHECK(site->OnInPlaceActivate() == S_OK && GetItemState() == activeState);
        CHECK(code == OLE_CHANGED_STATE && param == activeState);
        CHECK(site->OnUIActivate() == S_OK && activated == 1);
        CHECK(site->OnUIDeactivate(TRUE) == S_OK && deactivated == 1);
        CHECK(site->OnInPlaceDeactivate() == S_OK && GetItemState() == loadedState);
        CHECK(code == OLE_CHANGED_STATE && param == loadedState);
        CMemFile file;
        CArchive output(&file, CArchive::store);
        Serialize(output);
        output.Close();
        CHECK(written == 1);
    }
};

void registryIcon() {
    // Limit the temporary class registration to this process.
    WCHAR path[128];
    swprintf_s(path, L"Software\\OpenMfcIconTest-%lu", GetCurrentProcessId());
    HKEY temporary = nullptr;
    DWORD created = 0;
    CHECK(RegCreateKeyExW(HKEY_CURRENT_USER, path, 0, nullptr, REG_OPTION_VOLATILE,
                         KEY_ALL_ACCESS, nullptr, &temporary, &created) == ERROR_SUCCESS);
    if (!temporary) return;
    if (created != REG_CREATED_NEW_KEY) {
        RegCloseKey(temporary);
        CHECK(false);
        return;
    }
    const auto status = RegOverridePredefKey(HKEY_CLASSES_ROOT, temporary);
    CHECK(status == ERROR_SUCCESS);
    if (status == ERROR_SUCCESS) {
        CLSID id{};
        CHECK(SUCCEEDED(CoCreateGuid(&id)));
        WCHAR guid[40], subkey[100], location[MAX_PATH];
        StringFromGUID2(id, guid, _countof(guid));
        swprintf_s(subkey, L"CLSID\\%s\\DefaultIcon", guid);
        HKEY key = nullptr;
        CHECK(RegCreateKeyExW(temporary, subkey, 0, nullptr, REG_OPTION_VOLATILE, KEY_WRITE,
                             nullptr, &key, nullptr) == ERROR_SUCCESS);
        if (key) {
            GetSystemDirectoryW(location, MAX_PATH);
            wcscat_s(location, L"\\shell32.dll,0");
            CHECK(RegSetValueExW(key, nullptr, 0, REG_SZ, reinterpret_cast<BYTE*>(location),
                                DWORD((wcslen(location) + 1) * sizeof(WCHAR))) == ERROR_SUCCESS);
            RegCloseKey(key);
            HICON icon = COleClientItem::GetIconFromRegistry(id);
            CHECK(icon != nullptr);
            if (icon) DestroyIcon(icon);
        }
        CHECK(RegOverridePredefKey(HKEY_CLASSES_ROOT, nullptr) == ERROR_SUCCESS);
    }
    RegCloseKey(temporary);
    CHECK(RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
}

void roundTrip(bool compound, bool forceFlat) {
    Document doc(compound);
    CMemFile file;
    const bool external = compound && !forceFlat;
    {
        Item item(&doc);
        doc.checkList(&item);
        item.create(compound);
        item.descriptor();
        CArchive output(&file, CArchive::store);
        output.m_bForceFlat = forceFlat;
        item.Serialize(output);
        output.Close();
        item.checkCommit(external);
    }
    doc.checkList(nullptr);
    file.SeekToBegin();
    const BYTE header[] = {0,1,0,0,42,0,0,0,1,0,0,0,0,0,1,0,0,0};
    BYTE actual[sizeof(header)]{};
    CHECK(file.Read(actual, sizeof(actual)) == sizeof(header));
    CHECK(!std::memcmp(actual, header, sizeof(header)));
    if (external) {
        CHECK(file.GetLength() == sizeof(header));
    } else {
        DWORD length = 0;
        CHECK(file.Read(&length, sizeof(length)) == sizeof(length));
        CHECK(length && file.GetLength() == sizeof(header) + sizeof(length) + length);
        ULONGLONG signature = 0;
        CHECK(file.Read(&signature, sizeof(signature)) == sizeof(signature));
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

int main() {
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr)))
        return 2;
    registryIcon();
    for (int i = 0; i < 4; ++i) {
        try {
            if (i == 3) {
                Document doc(true);
                ObservedItem item(&doc);
                item.create(true);
                CHECK(item.storageCalls == 1);
                item.checkNotifications();
                doc.printDevice(item);
                item.clipboard();
                item.saveAs(doc, FALSE);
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
