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
#include "detail/OleDialogAbi.h"
extern "C" int MS_ABI impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(COleClientItem*, const wchar_t*, const GUID&, OLERENDER, unsigned short, FORMATETC*);
extern "C" int MS_ABI impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(COleClientItem*, const wchar_t*, OLERENDER, unsigned short, FORMATETC*);
extern "C" int MS_ABI impl__CreateNewItem_COleClientItem__QEAAHAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(COleClientItem*, const GUID*, OLERENDER, unsigned short, FORMATETC*);
extern "C" int MS_ABI impl__SetIconicMetafile_COleClientItem__QEAAHPEAX_Z(COleClientItem*, void*);
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif





















extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
namespace {
// Retail OLE dialog hook 0x24e890.
UINT CALLBACK InsertDialogHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INITDIALOG)
        return static_cast<UINT>(impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(window, message, wParam, lParam));
    if (message == WM_COMMAND && LOWORD(wParam) == 0x63) {
        ::SendMessageW(window, WM_COMMAND, 0xe146, 0);
        return TRUE;
    }
    return FALSE;
}
// Retail internal help check 0x24c278 queries the resource-help command.
bool HasResourceHelp(CCmdTarget* target) {
    AFX_CMDHANDLERINFO handler{};
    return openmfc::ole_dialog_abi::Call<5, BOOL>(target, UINT(0xe204), int(0), static_cast<void*>(nullptr), &handler) != FALSE;
}
bool InsertDialogHelpEnabled() {
    if (auto* thread = AfxGetThread()) {
        auto* window = openmfc::ole_dialog_abi::Call<31, CWnd*>(thread);
        if (window && HasResourceHelp(window)) return true;
    }
    auto* app = AfxGetApp();
    return app && HasResourceHelp(app);
}
}

// Symbol: ??0COleInsertDialog@@QEAA@KPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0COleInsertDialog__QEAA_KPEAVCWnd___Z(
        void* p, unsigned long dwFlags, CWnd* pParentWnd) {
    return new (p) COleInsertDialog(dwFlags, pParentWnd);
}
COleInsertDialog::COleInsertDialog(DWORD dwFlags, CWnd* pParentWnd)
    : COleDialog(0, pParentWnd), m_dwFlags(dwFlags) {
    memset(&m_io, 0, sizeof(m_io));
    m_io.cbStruct = sizeof(OLEUIINSERTOBJECTW);
    m_io.hWndOwner = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
    m_io.dwFlags = dwFlags;
    if (InsertDialogHelpEnabled()) m_io.dwFlags |= 0x800;
    m_io.lpfnHook = &InsertDialogHook;
    static_assert(offsetof(COleInsertDialog, m_nIDHelp) == 0xe8);
    m_nIDHelp = 0x7804;
    memset(_oleinsertdialog_padding, 0, sizeof(_oleinsertdialog_padding));
    // Retail constructor 0x24ce90: filename buffer +0x1e8, MAX_PATH WCHARs.
    static_assert(offsetof(COleInsertDialog, m_dwFlags) == 0x1e8);
    static_assert(offsetof(COleInsertDialog, m_dwFlags) + MAX_PATH * sizeof(wchar_t) <= sizeof(COleInsertDialog));
    m_io.lpszFile = reinterpret_cast<wchar_t*>(&m_dwFlags);
    m_io.cchFile = MAX_PATH;
    m_io.lpszFile[0] = 0;
}
COleInsertDialog::~COleInsertDialog() {
}
__int64 COleInsertDialog::DoModal() {
    return DoModal(0UL);
}
__int64 COleInsertDialog::DoModal(unsigned long) {
    UINT result = OleUIInsertObjectW(&m_io);
    return (result == OLEUI_OK) ? IDOK : IDCANCEL;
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
    // Retail mfc140u RVA 0x24d600.
    BOOL result;
    if (m_io.dwFlags & IOF_SELECTCREATEFROMFILE) {
        // Retail 0x24d61b takes the inline buffer, independently of m_io.lpszFile.
        const auto* fileName = reinterpret_cast<const wchar_t*>(&m_dwFlags);
        if (m_io.dwFlags & IOF_CHECKLINK)
            result = impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(pItem, fileName, OLERENDER_DRAW, 0, nullptr);
        else
            result = impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(pItem, fileName, GUID_NULL, OLERENDER_DRAW, 0, nullptr);
    } else {
        result = impl__CreateNewItem_COleClientItem__QEAAHAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(pItem, &m_io.clsid, OLERENDER_DRAW, 0, nullptr);
    }
    if (result && (m_io.dwFlags & IOF_CHECKDISPLAYASICON)) {
        if (!impl__SetIconicMetafile_COleClientItem__QEAAHPEAX_Z(pItem, m_io.hMetaPict)) return TRUE;
        openmfc::ole_dialog_abi::Call<23, void>(pItem, DVASPECT_ICON);
    }
    return result;
}
COleClientItem* COleInsertDialog::CreateItem(COleDocument* pDoc) {
    (void)pDoc;
    return nullptr;
}
void COleInsertDialog::GetIconMetafile(HGLOBAL* phMetaPict) {
    if (phMetaPict) *phMetaPict = m_io.hMetaPict;
}
UINT COleInsertDialog::GetSelectionType() const {
    if (m_io.dwFlags & IOF_SELECTCREATECONTROL) {
        return IOF_SELECTCREATECONTROL;
    }
    if (m_io.dwFlags & IOF_SELECTCREATEFROMFILE) {
        return IOF_SELECTCREATEFROMFILE;
    }
    if (m_io.dwFlags & IOF_SELECTCREATENEW) {
        return IOF_SELECTCREATENEW;
    }
    return 0;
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

