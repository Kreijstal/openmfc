#include "openmfc/afxmfc.h"
#include "detail/StringMapSupport.h"

#include <new>
#include <propsys.h>
#include <propvarutil.h>
#include <shobjidl.h>
#include <utility>

namespace {
// Owns one reference and has the size of a pointer, as the members of the public class.
template<class Interface>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    void Reset() {
        if (auto* pointer = Detach()) pointer->Release();
    }
    Interface* Detach() { return std::exchange(m_pointer, nullptr); }
    Interface* Get() const { return m_pointer; }
    Interface* operator->() const { return m_pointer; }
    explicit operator bool() const { return m_pointer != nullptr; }
    // For the result of a function. The pointer is empty before.
    Interface** operator&() { return &m_pointer; }

private:
    Interface* m_pointer = nullptr;
};

template<class Interface>
bool Create(const CLSID& type, ComPtr<Interface>& object) {
    return SUCCEEDED(::CoCreateInstance(type, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&object)));
}

// PKEY_Title and PKEY_AppUserModel_IsDestListSeparator of propkey.h.
constexpr PROPERTYKEY TitleKey = {{0xf29f85e0, 0x4ff9, 0x1068, {0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9}}, 2};
constexpr PROPERTYKEY SeparatorKey = {{0x9f4c2855, 0x9f79, 0x4b39, {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}}, 6};

// The map of the public headers from the name of a category to its destinations.
// It owns the collections.
class CategoryMap : public CObject {
public:
    struct CAssoc {
        CString key;
        IObjectCollection* value;
        CAssoc* pNext;
        UINT nHashValue;
    };
    using POSITION = struct __POSITION*;

    ~CategoryMap() override { openmfc::detail::StringMap<CategoryMap>::RemoveAll(*this); }

    CAssoc** m_pHashTable = nullptr;
    UINT m_nHashTableSize = 17;
    INT_PTR m_nCount = 0;
    CAssoc* m_pFreeList = nullptr;
    CPlex* m_pBlocks = nullptr;
    INT_PTR m_nBlockSize = 10;
};
using Categories = openmfc::detail::StringMap<CategoryMap>;

// Stores a value that the shell reads from a link in a jump list.
HRESULT SetLinkProperty(IShellLinkW* link, const PROPERTYKEY& key, const PROPVARIANT& value) {
    ComPtr<IPropertyStore> store;
    HRESULT result = link->QueryInterface(IID_PPV_ARGS(&store));
    if (SUCCEEDED(result)) result = store->SetValue(key, value);
    if (SUCCEEDED(result)) result = store->Commit();
    return result;
}

UINT CountOf(IObjectArray* array) {
    UINT count = 0;
    return array && SUCCEEDED(array->GetCount(&count)) ? count : 0;
}
}

// The order of the members is the one of the public header.
class CJumpList {
public:
    explicit CJumpList(BOOL autoCommit) : m_bAutoCommit(autoCommit) {}
    ~CJumpList();

    BOOL InitializeList();
    UINT GetMaxSlots() const { return m_nMaxSlots; }
    BOOL AddDestination(const wchar_t* category, const wchar_t* path);
    BOOL AddDestination(const wchar_t* category, IUnknown* destination);
    BOOL AddKnownCategory(KNOWNDESTCATEGORY category);
    BOOL AddTask(const wchar_t* program, const wchar_t* arguments, const wchar_t* title, const wchar_t* iconFile, int icon);
    BOOL AddTask(IShellLinkW* link);
    BOOL AddTasks(IObjectArray* links);
    BOOL AddTaskSeparator();
    void ClearAllDestinations();
    void ClearAll();
    BOOL CommitList();

    IObjectCollection* CheckRemovedItems(IObjectCollection* destinations);
    void ReleaseObjectArray(IObjectArray* array, BOOL keepArray);
    IObjectCollection* GetObjectCollection(const wchar_t* category);

private:
    CString m_strAppID;
    BOOL m_bInitialized = FALSE;
    BOOL m_bIsSupported = FALSE;
    UINT m_nMaxSlots = 0;
    BOOL m_bAutoCommit;
    ComPtr<IObjectArray> m_removedItemsPtr;
    ComPtr<ICustomDestinationList> m_destListPtr;
    ComPtr<IObjectCollection> m_tasksPtr;
    CategoryMap m_mapDestinations;
};
static_assert(sizeof(CJumpList) == 104);

CJumpList::~CJumpList() {
    if (m_bAutoCommit && m_bIsSupported) CommitList();
    ClearAll();
}

BOOL CJumpList::InitializeList() {
    if (m_bInitialized) return TRUE;
    m_bIsSupported = TRUE;
    if (!m_destListPtr && !Create(__uuidof(DestinationList), m_destListPtr))
        return FALSE;
    if (!m_tasksPtr && !Create(__uuidof(EnumerableObjectCollection), m_tasksPtr))
        return FALSE;

    const auto* app = AfxGetApp();
    const wchar_t* id = !m_strAppID.IsEmpty() ? m_strAppID.GetString() : app ? app->m_pszAppID : nullptr;
    if (id && *id) m_destListPtr->SetAppID(id);
    m_bInitialized = SUCCEEDED(m_destListPtr->BeginList(&m_nMaxSlots, IID_PPV_ARGS(&m_removedItemsPtr)));
    return m_bInitialized;
}

// The collection of a category, which begins to exist with the first request.
IObjectCollection* CJumpList::GetObjectCollection(const wchar_t* category) {
    if (!category || !m_bIsSupported) return nullptr;
    UINT bucket, hash;
    if (const auto* entry = Categories::Find(m_mapDestinations, category, bucket, hash)) return entry->value;
    ComPtr<IObjectCollection> collection;
    if (!Create(__uuidof(EnumerableObjectCollection), collection))
        return nullptr;
    auto* entry = Categories::FindOrAdd(m_mapDestinations, category);
    entry->value = collection.Detach();
    return entry->value;
}

BOOL CJumpList::AddDestination(const wchar_t* category, const wchar_t* path) {
    IObjectCollection* collection = path ? GetObjectCollection(category) : nullptr;
    ComPtr<IShellItem> item;
    return collection && SUCCEEDED(::SHCreateItemFromParsingName(path, nullptr, IID_PPV_ARGS(&item))) &&
           SUCCEEDED(collection->AddObject(item.Get()));
}

BOOL CJumpList::AddDestination(const wchar_t* category, IUnknown* destination) {
    IObjectCollection* collection = destination ? GetObjectCollection(category) : nullptr;
    return collection && SUCCEEDED(collection->AddObject(destination));
}

BOOL CJumpList::AddKnownCategory(KNOWNDESTCATEGORY category) {
    return InitializeList() && SUCCEEDED(m_destListPtr->AppendKnownCategory(category));
}

BOOL CJumpList::AddTask(IShellLinkW* link) {
    return link && m_bIsSupported && InitializeList() && SUCCEEDED(m_tasksPtr->AddObject(link));
}

BOOL CJumpList::AddTask(const wchar_t* program, const wchar_t* arguments, const wchar_t* title, const wchar_t* iconFile, int icon) {
    if (!InitializeList() || !program || !title) return FALSE;
    ComPtr<IShellLinkW> link;
    if (!Create(__uuidof(ShellLink), link)) return FALSE;
    link->SetPath(program);
    link->SetArguments(arguments);
    link->SetIconLocation(iconFile, icon);
    PROPVARIANT name;
    if (FAILED(::InitPropVariantFromString(title, &name))) return FALSE;
    const HRESULT result = SetLinkProperty(link.Get(), TitleKey, name);
    ::PropVariantClear(&name);
    return SUCCEEDED(result) && AddTask(link.Get());
}

BOOL CJumpList::AddTasks(IObjectArray* links) {
    return InitializeList() && links && SUCCEEDED(m_tasksPtr->AddFromArray(links));
}

BOOL CJumpList::AddTaskSeparator() {
    if (!InitializeList()) return FALSE;
    ComPtr<IShellLinkW> link;
    if (!Create(__uuidof(ShellLink), link)) return FALSE;
    PROPVARIANT separator;
    ::InitPropVariantFromBoolean(TRUE, &separator);
    return SUCCEEDED(SetLinkProperty(link.Get(), SeparatorKey, separator)) && AddTask(link.Get());
}

// The destinations that the shell will accept, after the user removed some from
// the list. Programs know this result: an item is compared with the removed item
// at the same position only, once for each removed item, and links are left out.
// Returns the same collection if there is nothing to check, and else a new one
// in its place.
IObjectCollection* CJumpList::CheckRemovedItems(IObjectCollection* destinations) {
    if (!destinations) return nullptr;
    const UINT removedCount = CountOf(m_removedItemsPtr.Get());
    if (!removedCount) return destinations;
    const UINT count = CountOf(destinations);
    if (!count) return destinations;
    ComPtr<IObjectCollection> accepted;
    if (!Create(__uuidof(EnumerableObjectCollection), accepted))
        return destinations;
    for (UINT i = 0; i < count; ++i) {
        ComPtr<IShellItem> item;
        if (FAILED(destinations->GetAt(i, IID_PPV_ARGS(&item)))) continue;
        for (UINT repeat = 0; repeat < removedCount; ++repeat) {
            ComPtr<IShellItem> removed;
            if (FAILED(m_removedItemsPtr->GetAt(i, IID_PPV_ARGS(&removed)))) break;
            int order = 0;
            item->Compare(removed.Get(), SICHINT_DISPLAY, &order);
            if (order != 0) accepted->AddObject(item.Get());
        }
    }
    destinations->Release();
    return accepted.Detach();
}

// The array holds the only references to its items, so they need no attention.
void CJumpList::ReleaseObjectArray(IObjectArray* array, BOOL keepArray) {
    if (array && !keepArray) array->Release();
}

void CJumpList::ClearAllDestinations() {
    for (auto* entry = Categories::First(m_mapDestinations); entry; entry = Categories::Next(m_mapDestinations, entry))
        ReleaseObjectArray(entry->value, FALSE);
    Categories::RemoveAll(m_mapDestinations);
}

void CJumpList::ClearAll() {
    ClearAllDestinations();
    m_destListPtr.Reset();
    ReleaseObjectArray(m_tasksPtr.Detach(), FALSE);
    ReleaseObjectArray(m_removedItemsPtr.Detach(), FALSE);
    m_bInitialized = FALSE;
}

BOOL CJumpList::CommitList() {
    if (!InitializeList()) return FALSE;
    for (auto* entry = Categories::First(m_mapDestinations); entry; entry = Categories::Next(m_mapDestinations, entry)) {
        entry->value = CheckRemovedItems(entry->value);
        if (entry->value) m_destListPtr->AppendCategory(entry->key, entry->value);
    }
    if (CountOf(m_tasksPtr.Get())) m_destListPtr->AddUserTasks(m_tasksPtr.Get());
    const HRESULT result = m_destListPtr->CommitList();
    ClearAll();
    m_bAutoCommit = FALSE;
    return SUCCEEDED(result);
}

// Symbol: ??0CJumpList@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CJumpList__QEAA_H_Z(CJumpList* pThis, int bAutoCommit) {
    return new (pThis) CJumpList(bAutoCommit);
}
// Symbol: ??1CJumpList@@QEAA@XZ
extern "C" void MS_ABI impl___1CJumpList__QEAA_XZ(CJumpList* pThis) {
    pThis->~CJumpList();
}
// Symbol: ?AddDestination@CJumpList@@QEAAHPEB_W0@Z
extern "C" int MS_ABI impl__AddDestination_CJumpList__QEAAHPEB_W0_Z(CJumpList* pThis, const wchar_t* lpcszCategoryName, const wchar_t* strDestinationPath) {
    return pThis->AddDestination(lpcszCategoryName, strDestinationPath);
}
// Symbol: ?AddDestination@CJumpList@@QEAAHPEB_WPEAUIShellItem@@@Z
extern "C" int MS_ABI impl__AddDestination_CJumpList__QEAAHPEB_WPEAUIShellItem___Z(CJumpList* pThis, const wchar_t* strCategoryName, IShellItem* pShellItem) {
    return pThis->AddDestination(strCategoryName, static_cast<IUnknown*>(pShellItem));
}
// Symbol: ?AddDestination@CJumpList@@QEAAHPEB_WPEAUIShellLinkW@@@Z
extern "C" int MS_ABI impl__AddDestination_CJumpList__QEAAHPEB_WPEAUIShellLinkW___Z(CJumpList* pThis, const wchar_t* strCategoryName, IShellLinkW* pShellLink) {
    return pThis->AddDestination(strCategoryName, static_cast<IUnknown*>(pShellLink));
}
// Symbol: ?AddKnownCategory@CJumpList@@QEAAHW4KNOWNDESTCATEGORY@@@Z
extern "C" int MS_ABI impl__AddKnownCategory_CJumpList__QEAAHW4KNOWNDESTCATEGORY___Z(CJumpList* pThis, KNOWNDESTCATEGORY category) {
    return pThis->AddKnownCategory(category);
}
// Symbol: ?AddTask@CJumpList@@QEAAHPEAUIShellLinkW@@@Z
extern "C" int MS_ABI impl__AddTask_CJumpList__QEAAHPEAUIShellLinkW___Z(CJumpList* pThis, IShellLinkW* pShellLink) {
    return pThis->AddTask(pShellLink);
}
// Symbol: ?AddTask@CJumpList@@QEAAHPEB_W000H@Z
extern "C" int MS_ABI impl__AddTask_CJumpList__QEAAHPEB_W000H_Z(CJumpList* pThis, const wchar_t* strTargetExecutablePath, const wchar_t* strCommandLineArgs,
                                                                const wchar_t* strTitle, const wchar_t* strIconLocation, int iIconIndex) {
    return pThis->AddTask(strTargetExecutablePath, strCommandLineArgs, strTitle, strIconLocation, iIconIndex);
}
// Symbol: ?AddTaskSeparator@CJumpList@@QEAAHXZ
extern "C" int MS_ABI impl__AddTaskSeparator_CJumpList__QEAAHXZ(CJumpList* pThis) {
    return pThis->AddTaskSeparator();
}
// Symbol: ?AddTasks@CJumpList@@QEAAHPEAUIObjectArray@@@Z
extern "C" int MS_ABI impl__AddTasks_CJumpList__QEAAHPEAUIObjectArray___Z(CJumpList* pThis, IObjectArray* pObjectCollection) {
    return pThis->AddTasks(pObjectCollection);
}
// Symbol: ?CheckRemovedItems@CJumpList@@IEAAPEAUIObjectCollection@@PEAU2@@Z
extern "C" IObjectCollection* MS_ABI impl__CheckRemovedItems_CJumpList__IEAAPEAUIObjectCollection__PEAU2__Z(CJumpList* pThis, IObjectCollection* pColl) {
    return pThis->CheckRemovedItems(pColl);
}
// Symbol: ?ClearAll@CJumpList@@QEAAXXZ
extern "C" void MS_ABI impl__ClearAll_CJumpList__QEAAXXZ(CJumpList* pThis) {
    pThis->ClearAll();
}
// Symbol: ?ClearAllDestinations@CJumpList@@QEAAXXZ
extern "C" void MS_ABI impl__ClearAllDestinations_CJumpList__QEAAXXZ(CJumpList* pThis) {
    pThis->ClearAllDestinations();
}
// Symbol: ?CommitList@CJumpList@@QEAAHXZ
extern "C" int MS_ABI impl__CommitList_CJumpList__QEAAHXZ(CJumpList* pThis) {
    return pThis->CommitList();
}
// Symbol: ?GetMaxSlots@CJumpList@@QEBAIXZ
extern "C" unsigned int MS_ABI impl__GetMaxSlots_CJumpList__QEBAIXZ(const CJumpList* pThis) {
    return pThis->GetMaxSlots();
}
// Symbol: ?GetObjectCollection@CJumpList@@IEAAPEAUIObjectCollection@@PEB_W@Z
extern "C" IObjectCollection* MS_ABI impl__GetObjectCollection_CJumpList__IEAAPEAUIObjectCollection__PEB_W_Z(CJumpList* pThis, const wchar_t* lpcszCategoryName) {
    return pThis->GetObjectCollection(lpcszCategoryName);
}
// Symbol: ?InitializeList@CJumpList@@QEAAHXZ
extern "C" int MS_ABI impl__InitializeList_CJumpList__QEAAHXZ(CJumpList* pThis) {
    return pThis->InitializeList();
}
// Symbol: ?ReleaseObjectArray@CJumpList@@IEAAXPEAUIObjectArray@@H@Z
extern "C" void MS_ABI impl__ReleaseObjectArray_CJumpList__IEAAXPEAUIObjectArray__H_Z(CJumpList* pThis, IObjectArray* pColl, int bReleaseItemsOnly) {
    pThis->ReleaseObjectArray(pColl, bReleaseItemsOnly);
}
