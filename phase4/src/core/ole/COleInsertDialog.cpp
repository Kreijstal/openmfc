// COleInsertDialog — OpenMFC implementation.
// Sources: global_ctordtor_param.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"

// Parameterized-constructor export thunk for COleInsertDialog. The MS_ABI
// thunk placement-constructs the object using the constructor defined below.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#include <memory>
#include <vector>
#include "detail/OleClientCreation.h"
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Symbol: ??0COleInsertDialog@@QEAA@KPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0COleInsertDialog__QEAA_KPEAVCWnd___Z(
        void* p, unsigned long dwFlags, CWnd* pParentWnd) {
    return new (p) COleInsertDialog(dwFlags, pParentWnd);
}
COleInsertDialog::COleInsertDialog(DWORD dwFlags, CWnd* pParentWnd)
    : COleDialog(0, pParentWnd) {
    memset(&m_io, 0, sizeof(m_io));
    m_io.cbStruct = sizeof(OLEUIINSERTOBJECTW);
    m_io.hWndOwner = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
    m_io.dwFlags = dwFlags;
    m_nIDHelp = 0x7804;
    m_io.lpszFile = m_szFileName;
    m_io.cchFile = _countof(m_szFileName);
}
COleInsertDialog::~COleInsertDialog() {
}
__int64 COleInsertDialog::DoModal() {
    return DoModal(0UL);
}
__int64 COleInsertDialog::DoModal(unsigned long filter) {
    if (filter == 2) m_io.dwFlags |= IOF_SHOWINSERTCONTROL | IOF_SELECTCREATECONTROL;
    if (filter != 1) return MapResult(::OleUIInsertObjectW(&m_io));

    // The DocObjectsOnly filter uses OLEUI's exclusion list. Preserve
    // exclusions that the caller supplied for the lifetime of the dialog.
    m_io.dwFlags |= IOF_DISABLELINK | IOF_DISABLEDISPLAYASICON;
    const auto originalCount = m_io.cClsidExclude;
    auto* original = m_io.lpClsidExclude;
    std::vector<CLSID> excluded;
    if (original) excluded.assign(original, original + originalCount);
    HKEY classes = nullptr;
    if (::RegOpenKeyExW(HKEY_CLASSES_ROOT, L"CLSID", 0, KEY_READ, &classes) == ERROR_SUCCESS) {
        WCHAR name[128];
        for (DWORD i = 0;; ++i) {
            DWORD size = _countof(name);
            LONG status = ::RegEnumKeyExW(classes, i, name, &size, nullptr, nullptr, nullptr, nullptr);
            if (status == ERROR_MORE_DATA) continue;
            if (status != ERROR_SUCCESS) break;
            CLSID id{};
            if (*name != L'{' || FAILED(::CLSIDFromString(name, &id))) continue;
            wcscat_s(name, L"\\DocObject");
            HKEY key = nullptr;
            if (::RegOpenKeyExW(classes, name, 0, KEY_READ, &key) == ERROR_SUCCESS)
                ::RegCloseKey(key);
            else excluded.push_back(id);
        }
        ::RegCloseKey(classes);
    }
    m_io.cClsidExclude = static_cast<UINT>(excluded.size());
    m_io.lpClsidExclude = excluded.data();
    UINT result = ::OleUIInsertObjectW(&m_io);
    m_io.cClsidExclude = originalCount;
    m_io.lpClsidExclude = original;
    return MapResult(result);
}
CLSID COleInsertDialog::GetClassID() const {
    return m_io.clsid;
}
CString COleInsertDialog::GetPathName() const {
    return m_io.lpszFile ? m_io.lpszFile : L"";
}
BOOL COleInsertDialog::IsCreateNew() const {
    return m_io.dwFlags & IOF_SELECTCREATENEW || !(m_io.dwFlags & IOF_SELECTCREATEFROMFILE);
}
BOOL COleInsertDialog::IsDisplayAsIcon() const {
    return m_io.dwFlags & IOF_CHECKDISPLAYASICON;
}
int COleInsertDialog::CreateItem(COleClientItem* pItem) {
    if (!pItem) return FALSE;
    BOOL created;
    switch (GetSelectionType()) {
    case insertFromFile:
        created = impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            pItem, m_io.lpszFile, CLSID_NULL, OLERENDER_DRAW, 0, nullptr);
        break;
    case linkToFile:
        created = impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(
            pItem, m_io.lpszFile, OLERENDER_DRAW, 0, nullptr);
        break;
    default:
        created = pItem->CreateNewItem(m_io.clsid);
        break;
    }
    if (created && IsDisplayAsIcon() && m_io.hMetaPict) pItem->SetIconicMetafile(m_io.hMetaPict);
    return created;
}
COleClientItem* COleInsertDialog::CreateItem(COleDocument* pDoc) {
    auto item = std::make_unique<COleClientItem>(pDoc);
    return CreateItem(item.get()) ? item.release() : nullptr;
}
void COleInsertDialog::GetIconMetafile(HGLOBAL* phMetaPict) {
    if (phMetaPict) *phMetaPict = m_io.hMetaPict;
}
UINT COleInsertDialog::GetSelectionType() const {
    if (!(m_io.dwFlags & IOF_SELECTCREATEFROMFILE)) return createNewItem;
    return m_io.dwFlags & IOF_CHECKLINK ? linkToFile : insertFromFile;
}
void COleInsertDialog::AddClassIDToList(CLSID*& rgclsid, int& nCount, int& nAlloc, CLSID* pClassID) {
    // Retain OpenMFC's pre-existing null-ID guard and realloc growth policy.
    // Retail mfc140u RVA 0x24cff0 instead initializes a null list at capacity 16
    // and grows a full list fourfold; its allocation-failure handling also differs.
    if (!pClassID) {
        return;
    }
    if (nCount >= nAlloc) {
        int nNewAlloc = nAlloc > 0 ? nAlloc * 2 : 8;
        CLSID* pNewList = static_cast<CLSID*>(std::realloc(rgclsid, sizeof(CLSID) * nNewAlloc));
        if (!pNewList) {
            return;
        }
        rgclsid = pNewList;
        nAlloc = nNewAlloc;
    }
    rgclsid[nCount++] = *pClassID;
}

// === Moved from ManualThunks.cpp ===
// Symbol: ?AddClassIDToList@COleInsertDialog@@IEAAXAEAPEAU_GUID@@AEAH1PEAU2@@Z
extern "C" void MS_ABI impl__AddClassIDToList_COleInsertDialog__IEAAXAEAPEAU_GUID__AEAH1PEAU2__Z(
        COleInsertDialog* pThis, CLSID** rgclsid, int* nCount, int* nAlloc, CLSID* pClassID) {
    pThis->AddClassIDToList(*rgclsid, *nCount, *nAlloc, pClassID);
}
