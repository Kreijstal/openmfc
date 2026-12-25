// COlePropertiesDialog: the properties of a linked or embedded object.
//
// Windows shows the property sheet (OleUIObjectProperties). Its pages ask and
// change the object through m_xOleUIObjInfo and m_xLinkInfo. An object is
// known to them by its position among the items of the document, from one on.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <cstddef>
#include <cstring>
#include <memory>
#include <new>

// core/dialog/CDialog.cpp
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog* pThis);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog* pThis);
extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
// core/ole/COleClientItem.cpp
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
    const COleClientItem* pThis, GUID* pClassID);
extern "C" void MS_ABI impl__GetUserType_COleClientItem__QEAAXW4tagUSERCLASSTYPE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleClientItem* pThis, int nUserClassType, CString& rString);
// core/ole/Thunks.cpp
extern "C" void* MS_ABI impl__GetIconicMetafile_COleClientItem__QEAAPEAXXZ(COleClientItem* pThis);
extern "C" int MS_ABI impl__SetIconicMetafile_COleClientItem__QEAAHPEAX_Z(COleClientItem* pThis, void* hMetaPict);
// core/collections/Globals.cpp
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT nIDPrompt, UINT nType, UINT nIDHelp);
// core/exceptions/COleException.cpp
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);

// core/ole/COleUILinkInfo.cpp
#pragma comment(linker, "/alternatename:??0COleUILinkInfo@@QEAA@PEAVCOleClientItem@@@Z=impl___0COleUILinkInfo__QEAA_PEAVCOleClientItem___Z")

namespace {

constexpr UINT kFailedToConvert = 0xF18B;      // AFX_IDP_FAILED_TO_CONVERT
constexpr UINT kLinkedType = 0xF094;           // AFX_IDS_PASTELINKEDTYPE, "Linked %s"
constexpr int kLink = 1;                       // OT_LINK
constexpr DWORD kUnchangedAspect = static_cast<DWORD>(-1);
constexpr int kUnchangedScale = -1;

struct FreeTaskMemory {
    void operator()(void* memory) const { ::CoTaskMemFree(memory); }
};
using TaskString = std::unique_ptr<OLECHAR, FreeTaskMemory>;

TaskString CopyToTaskMemory(const CString& text) {
    const std::size_t size = (static_cast<std::size_t>(text.GetLength()) + 1) * sizeof(OLECHAR);
    TaskString copy(static_cast<LPOLESTR>(::CoTaskMemAlloc(size)));
    if (copy) std::memcpy(copy.get(), text.GetString(), size);
    return copy;
}

CString UserType(COleClientItem* item, USERCLASSTYPE form) {
    CString type;
    impl__GetUserType_COleClientItem__QEAAXW4tagUSERCLASSTYPE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        item, form, type);
    return type;
}

bool IsLink(const COleClientItem* item) {
    return item->COleClientItem::m_retailTail.m_nItemType == kLink;
}

DWORD ObjectSize(const COleClientItem* item) {
    STATSTG status;
    if (!item->m_lpLockBytes || FAILED(item->m_lpLockBytes->Stat(&status, STATFLAG_NONAME)))
        return static_cast<DWORD>(-1);          // not known
    return status.cbSize.LowPart;
}

LPOLESTR UserTypeForPage(COleClientItem* item, USERCLASSTYPE form) {
    LPOLESTR type = nullptr;
    item->m_lpObject->GetUserType(form, &type);
    return type;
}

LPOLESTR SourceOfLink(const COleClientItem* item) {
    IOleLink* link = nullptr;
    if (FAILED(item->m_lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&link))) || !link) return nullptr;
    LPOLESTR name = nullptr;
    if (FAILED(link->GetSourceDisplayName(&name))) name = nullptr;
    link->Release();
    return name;
}

// The pages are not prepared for exceptions.
template<class Action> HRESULT Guarded(Action action) {
    try {
        return action();
    } catch (CException* error) {
        const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
        return FAILED(result) ? result : E_FAIL;
    }
}

// The dialog becomes the window of this object when it is created. Its pages
// report their initialization here.
UINT CALLBACK PageHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    return message == WM_INITDIALOG
        ? static_cast<UINT>(impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(window, message, wParam, lParam)) : 0;
}

DWORD PositionInDocument(COleDocument* document, const COleClientItem* searched) {
    if (!document) return 0;
    DWORD number = 0;
    POSITION position = document->GetStartPosition();
    while (const COleClientItem* item = document->GetNextClientItem(position)) {
        ++number;
        if (item == searched) break;
    }
    return number;
}

}  // namespace

COlePropertiesDialog::COlePropertiesDialog(COleClientItem* pItem, UINT nScaleMin, UINT nScaleMax, CWnd* pParentWnd)
    : COleDialog(pParentWnd), m_op{}, m_gp{}, m_vp{}, m_lp{}, m_psh{},
      m_pDoc(pItem ? pItem->GetDocument() : nullptr), m_xLinkInfo(pItem) {
    if (!pItem) impl__AfxThrowInvalidArgException__YAXXZ();

    m_psh.dwSize = sizeof(m_psh);
    m_gp.cbStruct = sizeof(m_gp);
    m_gp.lpfnHook = PageHook;
    m_vp.cbStruct = sizeof(m_vp);
    m_vp.lpfnHook = PageHook;
    m_vp.nScaleMin = nScaleMin;
    m_vp.nScaleMax = nScaleMax;
    m_lp.cbStruct = sizeof(m_lp);
    m_lp.lpfnHook = PageHook;

    m_op.cbStruct = sizeof(m_op);
    m_op.lpPS = &m_psh;
    m_op.lpGP = &m_gp;
    m_op.lpVP = &m_vp;
    m_op.lpObjInfo = &m_xOleUIObjInfo;
    m_op.lpLinkInfo = &m_xLinkInfo;
    m_op.dwObject = PositionInDocument(m_pDoc, pItem);
    if (IsLink(pItem)) {
        m_op.dwFlags |= OPF_OBJECTISLINK;
        m_op.lpLP = &m_lp;
    }
}

COlePropertiesDialog::~COlePropertiesDialog() = default;

INT_PTR COlePropertiesDialog::DoModal() {
    // A program that scales its objects overrides OnApplyScale. The call
    // without an object asks for that.
    if (!OnApplyScale(nullptr, kUnchangedScale, FALSE)) m_vp.dwFlags |= VPF_DISABLESCALE;

    m_psh.hwndParent = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const INT_PTR result = MapResult(::OleUIObjectPropertiesW(&m_op));
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result;
}

BOOL COlePropertiesDialog::OnApplyScale(COleClientItem*, int, BOOL) { return FALSE; }

BOOL COlePropertiesDialog::OnInitDialog() { return COleDialog::OnInitDialog(); }

COlePropertiesDialog& COlePropertiesDialog::XOleUIObjInfo::Dialog() {
    return *reinterpret_cast<COlePropertiesDialog*>(
        reinterpret_cast<BYTE*>(this) - offsetof(COlePropertiesDialog, m_xOleUIObjInfo));
}

COleClientItem* COlePropertiesDialog::XOleUIObjInfo::Item(DWORD object) {
    COlePropertiesDialog& dialog = Dialog();
    if (!dialog.m_pDoc) return dialog.m_xLinkInfo.m_pItem;
    COleClientItem* item = nullptr;
    POSITION position = dialog.m_pDoc->GetStartPosition();
    for (DWORD number = 0; number < object; ++number) {
        item = dialog.m_pDoc->GetNextClientItem(position);
        if (!item) break;
    }
    return item;
}

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::QueryInterface(REFIID, void**) { return E_NOTIMPL; }
ULONG STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::AddRef() { return 0; }
ULONG STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::Release() { return 0; }

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::GetObjectInfo(
    DWORD object, DWORD* size, LPWSTR* label, LPWSTR* type, LPWSTR* shortType, LPWSTR* location) {
    return Guarded([&]() -> HRESULT {
        COleClientItem* const item = Item(object);
        if (!item || !item->m_lpObject) return E_INVALIDARG;
        if (size) *size = ObjectSize(item);
        if (label) {
            CString text = UserType(item, USERCLASSTYPE_FULL);
            if (IsLink(item)) {
                CString linked;
                linked.Format(kLinkedType, text.GetString());
                text = linked;
            }
            *label = CopyToTaskMemory(text).release();
        }
        if (type) *type = UserTypeForPage(item, USERCLASSTYPE_FULL);
        if (shortType) *shortType = UserTypeForPage(item, USERCLASSTYPE_SHORT);
        if (location) {
            const COleDocument* document = item->GetDocument();
            *location = IsLink(item) ? SourceOfLink(item)
                : CopyToTaskMemory(document ? CString(document->GetPathName()) : CString()).release();
        }
        return S_OK;
    });
}

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo(
    DWORD object, CLSID* classId, WORD* format, CLSID*, LPCLSID*, UINT*) {
    return Guarded([&]() -> HRESULT {
        COleClientItem* const item = Item(object);
        if (!item) return E_INVALIDARG;
        if (IsLink(item)) {
            if (classId) impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(item, classId);
            if (format) *format = 0;
            return S_OK;
        }
        // The class that the data belong to, also when another one emulates it.
        CLSID stored = CLSID_NULL;
        CLIPFORMAT storedFormat = 0;
        if (item->m_lpStorage) {
            if (FAILED(::ReadClassStg(item->m_lpStorage, &stored))) stored = CLSID_NULL;
            if (FAILED(::ReadFmtUserTypeStg(item->m_lpStorage, &storedFormat, nullptr))) storedFormat = 0;
        }
        if (classId) *classId = stored;
        if (format) *format = storedFormat;
        return S_OK;
    });
}

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::ConvertObject(DWORD object, REFCLSID newClass) {
    return Guarded([&]() -> HRESULT {
        COleClientItem* const item = Item(object);
        if (!item) return E_INVALIDARG;
        if (item->ConvertTo(newClass)) return S_OK;
        impl__AfxMessageBox__YAHIII_Z(kFailedToConvert, MB_OK, static_cast<UINT>(-1));
        return E_FAIL;
    });
}

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::GetViewInfo(
    DWORD object, HGLOBAL* metafile, DWORD* aspect, int* currentScale) {
    return Guarded([&]() -> HRESULT {
        COleClientItem* const item = Item(object);
        if (!item) return E_INVALIDARG;
        if (metafile) *metafile = impl__GetIconicMetafile_COleClientItem__QEAAPEAXXZ(item);
        if (aspect) *aspect = item->m_nDrawAspect;
        if (currentScale) *currentScale = 100;
        return S_OK;
    });
}

HRESULT STDMETHODCALLTYPE COlePropertiesDialog::XOleUIObjInfo::SetViewInfo(
    DWORD object, HGLOBAL metafile, DWORD aspect, int currentScale, BOOL relativeToOriginal) {
    return Guarded([&]() -> HRESULT {
        COleClientItem* const item = Item(object);
        if (!item) return E_INVALIDARG;
        if (aspect != kUnchangedAspect) {
            item->OnChange(OLE_CHANGED_ASPECT, aspect);
            item->SetDrawAspect(static_cast<DVASPECT>(aspect));
        }
        if (metafile) {
            impl__SetIconicMetafile_COleClientItem__QEAAHPEAX_Z(item, metafile);
            if (item->m_nDrawAspect == DVASPECT_ICON) item->OnChange(OLE_CHANGED, DVASPECT_ICON);
        }
        // An icon has its own size, and another view starts with it.
        if (aspect == DVASPECT_ICON) {
            currentScale = 100;
            relativeToOriginal = TRUE;
        } else if (aspect != kUnchangedAspect && currentScale == kUnchangedScale) {
            currentScale = 100;
            relativeToOriginal = FALSE;
        }
        if (currentScale != kUnchangedScale) Dialog().OnApplyScale(item, currentScale, relativeToOriginal);
        return S_OK;
    });
}

namespace {
COlePropertiesDialog::XOleUIObjInfo* Part(void* object) {
    return static_cast<COlePropertiesDialog::XOleUIObjInfo*>(object);
}
}  // namespace

// Symbol: ??0COlePropertiesDialog@@QEAA@PEAVCOleClientItem@@IIPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0COlePropertiesDialog__QEAA_PEAVCOleClientItem__IIPEAVCWnd___Z(
    void* p, COleClientItem* pItem, unsigned int nScaleMin, unsigned int nScaleMax,
    CWnd* pParentWnd) {
    return new (p) COlePropertiesDialog(pItem, nScaleMin, nScaleMax, pParentWnd);
}

// Symbol: ?OnApplyScale@COlePropertiesDialog@@UEAAHPEAVCOleClientItem@@HH@Z
extern "C" int MS_ABI impl__OnApplyScale_COlePropertiesDialog__UEAAHPEAVCOleClientItem__HH_Z(
    COlePropertiesDialog* pThis, COleClientItem* pItem, int nCurrentScale, int bRelativeToOrig) {
    return pThis->COlePropertiesDialog::OnApplyScale(pItem, nCurrentScale, bRelativeToOrig);
}

// Symbol: ?OnInitDialog@COlePropertiesDialog@@UEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_COlePropertiesDialog__UEAAHXZ(COlePropertiesDialog* pThis) {
    return pThis->COlePropertiesDialog::OnInitDialog();
}

// Symbol: ?ConvertObject@XOleUIObjInfo@COlePropertiesDialog@@UEAAJKAEBU_GUID@@@Z
extern "C" long MS_ABI impl__ConvertObject_XOleUIObjInfo_COlePropertiesDialog__UEAAJKAEBU_GUID___Z(
    void* pThis, unsigned long dwObject, const GUID* clsidNew) {
    return Part(pThis)->COlePropertiesDialog::XOleUIObjInfo::ConvertObject(dwObject, *clsidNew);
}

// Symbol: ?GetConvertInfo@XOleUIObjInfo@COlePropertiesDialog@@UEAAJKPEAU_GUID@@PEAG0PEAPEAU3@PEAI@Z
extern "C" long MS_ABI impl__GetConvertInfo_XOleUIObjInfo_COlePropertiesDialog__UEAAJKPEAU_GUID__PEAG0PEAPEAU3_PEAI_Z(
    void* pThis, unsigned long dwObject, GUID* lpClassID, unsigned short* lpwFormat,
    GUID* lpConvertDefaultClassID, GUID** lplpClsidExclude, unsigned int* lpcClsidExclude) {
    return Part(pThis)->COlePropertiesDialog::XOleUIObjInfo::GetConvertInfo(
        dwObject, lpClassID, lpwFormat, lpConvertDefaultClassID, lplpClsidExclude, lpcClsidExclude);
}

// Symbol: ?GetObjectInfo@XOleUIObjInfo@COlePropertiesDialog@@UEAAJKPEAKPEAPEA_W111@Z
extern "C" long MS_ABI impl__GetObjectInfo_XOleUIObjInfo_COlePropertiesDialog__UEAAJKPEAKPEAPEA_W111_Z(
    void* pThis, unsigned long dwObject, unsigned long* lpdwObjSize, wchar_t** lplpszLabel,
    wchar_t** lplpszType, wchar_t** lplpszShortType, wchar_t** lplpszLocation) {
    return Part(pThis)->COlePropertiesDialog::XOleUIObjInfo::GetObjectInfo(
        dwObject, lpdwObjSize, lplpszLabel, lplpszType, lplpszShortType, lplpszLocation);
}

// Symbol: ?GetViewInfo@XOleUIObjInfo@COlePropertiesDialog@@UEAAJKPEAPEAXPEAKPEAH@Z
extern "C" long MS_ABI impl__GetViewInfo_XOleUIObjInfo_COlePropertiesDialog__UEAAJKPEAPEAXPEAKPEAH_Z(
    void* pThis, unsigned long dwObject, HGLOBAL* phMetaPict, unsigned long* pdvAspect,
    int* pnCurrentScale) {
    return Part(pThis)->COlePropertiesDialog::XOleUIObjInfo::GetViewInfo(dwObject, phMetaPict, pdvAspect, pnCurrentScale);
}

// Symbol: ?SetViewInfo@XOleUIObjInfo@COlePropertiesDialog@@UEAAJKPEAXKHH@Z
extern "C" long MS_ABI impl__SetViewInfo_XOleUIObjInfo_COlePropertiesDialog__UEAAJKPEAXKHH_Z(
    void* pThis, unsigned long dwObject, HGLOBAL hMetaPict, unsigned long dvAspect,
    int nCurrentScale, int bRelativeToOrig) {
    return Part(pThis)->COlePropertiesDialog::XOleUIObjInfo::SetViewInfo(
        dwObject, hMetaPict, dvAspect, nCurrentScale, bRelativeToOrig);
}
