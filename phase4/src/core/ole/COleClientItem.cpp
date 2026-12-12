// COleClientItem — OpenMFC implementation.
// Sources: global_ole-1_impl.cpp, global_ole-2_impl.cpp, ole_olectors_exports.cpp, olecore.cpp
// Unless explicitly tagged (mfc140u), numeric retail RVA/VA citations below
// refer to mfc140.dll (ANSI twin). The bodies and member offsets transfer, but
// the addresses do not; do not treat an ANSI address as an mfc140u address.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/OleProcessStateSupport.h"
#include "detail/OleObjectDescriptorSupport.h"
#include "detail/RegcoreSupport.h"
extern void* g_retailVft_COleClientItem[];
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include <shellapi.h>
#include <memory>
extern DVTARGETDEVICE* OpenMfcOleCreateTargetDevice(const PRINTDLGW*);
extern "C" long MS_ABI impl__AfxRegOpenKeyEx__YAJPEAUHKEY____PEB_WKKPEAPEAU1_PEAVCAtlTransactionManager_ATL___Z(HKEY,const wchar_t*,unsigned long,unsigned long,HKEY*,void*);
extern "C" int MS_ABI impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(COleClientItem*,IOleCache**,DVTARGETDEVICE**,unsigned long*);
extern "C" void* MS_ABI impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(const COleDocument*,void**,CRuntimeClass*);
extern "C" CWnd* MS_ABI impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(const CWnd*);
#include <new>
#include <utility>
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" UINT impl__AfxGetFileTitle__YAIPEB_WPEA_WI_Z(const wchar_t*,wchar_t*,UINT);

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Forward declarations for impl functions referenced from other impls below.
extern "C" int MS_ABI impl__FinishCreate_COleClientItem__MEAAHJ_Z(
        COleClientItem* pThis, long hr);
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem*);
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium);
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
        COleClientItem* pThis, COleDataSource* pDataSource);
extern "C" void MS_ABI impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
        tagPOINT* lpOffset, tagSIZE* lpSize);
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
        const COleClientItem* pThis, GUID* pClassID);
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(
        GUID& clsid);
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ();
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(
        COleClientItem* pThis, CRect& rClipRect);
extern "C" void MS_ABI impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        COleClientItem* pThis, OLE_NOTIFICATION nCode, unsigned long dwParam);
extern "C" CSplitterWnd* MS_ABI impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(
        const CWnd* pWnd, int bAnyState);
extern "C" int MS_ABI impl__DoScrollBy_CSplitterWnd__UEAAHPEAVCView__VCSize__H_Z(
        CSplitterWnd* pThis, CView* pView, long long sizeExtent, int bDoScroll);
extern "C" int MS_ABI impl__OnScrollBy_CView__UEAAHVCSize__H_Z(
        CView* pThis, long long sizeExtent, int bDoScroll);
extern "C" void MS_ABI impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__OnDiscardUndoState_COleClientItem__MEAAXXZ(
        COleClientItem* pThis);
extern "C" int MS_ABI impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z(
        COleClientItem* pThis, const CRect* pRect);

namespace {
void EnsureItemNumber(COleClientItem* item) {
    auto* state = GetClientItemState(item, true);
    if (state && state->itemNumber() == 0)
        state->itemNumber() = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
}

void ReleaseFrameHook(COleFrameHook*& holder) {
    auto* hook = std::exchange(holder, nullptr);
    if (!hook) return;
    hook->m_pActiveItem = nullptr;
    hook->m_retailTail.m_xOleInPlaceFrame.SetActiveObject(nullptr, nullptr);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(hook);
}

void FormatClientItemName(wchar_t* buffer, unsigned int cchBuffer, DWORD itemNumber) {
    if (!buffer || cchBuffer == 0) return;

    static const wchar_t prefix[] = L"Embedding ";
    unsigned int written = 0;
    while (prefix[written] != L'\0' && written + 1 < cchBuffer) {
        buffer[written] = prefix[written];
        ++written;
    }

    wchar_t digits[10];
    unsigned int digitCount = 0;
    do {
        digits[digitCount++] = static_cast<wchar_t>(L'0' + itemNumber % 10);
        itemNumber /= 10;
    } while (itemNumber != 0 && digitCount < sizeof(digits) / sizeof(digits[0]));
    while (digitCount != 0 && written + 1 < cchBuffer) {
        buffer[written++] = digits[--digitCount];
    }
    buffer[written] = L'\0';
}
}

//=============================================================================
// Wave 2: COleClientItem methods (30 exports).
//
// Each implementation is an extern "C" ms_abi function named impl_<mangled>
// with the MSVC-retail parameter list passed explicitly (first parameter is
// the COleClientItem "this" pointer).  The build script scans the
// "// Symbol:" comments below and excludes those symbols from the generated
// weak stubs, so these strong definitions take effect.
//
// The COleClientItem state model and member order still differ from retail. In
// particular, do not treat the public member names here as proof that a field
// is at its retail offset. Retail-only state that collides with live members is
// kept in pThis-keyed ClientItemState; non-conflicting tail state is named in
// afxole.h. Several methods remain conservative or stubbed despite that model.
//=============================================================================

//-----------------------------------------------------------------------------
// Creation
//-----------------------------------------------------------------------------







//-----------------------------------------------------------------------------
// Activation
//-----------------------------------------------------------------------------




//-----------------------------------------------------------------------------
// State
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// Clipboard / Data source
//-----------------------------------------------------------------------------









//-----------------------------------------------------------------------------
// Query / Get accessors
//-----------------------------------------------------------------------------









//-----------------------------------------------------------------------------
// Storage / lifetime
//-----------------------------------------------------------------------------




// COleClientItem / COleServerDoc methods, wave 2 (ole-2). The method-level
// comments below distinguish retail observations from the local approximations;
// do not read this legacy grouping as a claim that every body is complete or
// that its untagged numeric addresses are from mfc140u (see the file-level
// ANSI-twin note above).
//
// COleClientItem layout in include/openmfc/afxole.h is not the retail layout:
// it omits multiple retail fields and places its declared members differently.
// The retail offsets below come from the disassemblies, not from that header.
// COleServerDoc's retail tail (+0x234..+0x293) is now named in afxole.h and
// pinned in CDocObjectServer.cpp. Its interface-part vtables remain storage
// only, so methods requiring those callbacks are still conservative.
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass drops the
// generated stubs for these symbols.

#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxstr.h"

#include <ole2.h>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---- sibling impl_ exports (defined in other phase4/src/*.cpp) ----
extern "C" int MS_ABI impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(
    CDocument* pThis, CFrameWnd* pFrameWnd);
// AfxMessageBox(UINT,UINT,UINT) — impl defined in strcore.cpp
// (mangled: ?AfxMessageBox@@YAHIII@Z)
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT nIDPrompt, UINT nType,
                                                    UINT nIDHelp);

// ---- forward declarations for impl_ functions defined later in this file ----
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& /*ar*/);
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& /*ar*/);

//=============================================================================
// COleClientItem
//=============================================================================












//=============================================================================
// COleServerDoc
//=============================================================================
//
// The retail COleServerDoc carries its in-place frame, doc-frame, item rects,
// and doc-object server inside the region that OpenMFC leaves as padding (only
// m_bEmbedded is declared). Functions below that depend on that region return
// safe defaults and are marked TODO(clean-room).



















#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

























// Retail 0x247c98 validates the class before OleLoad, including callback policy.
static HRESULT ClientOleLoadAllowed(COleClientItem* item,IOleClientSite* site,IUnknown** result) {
    if(!result)return E_POINTER;
    *result=nullptr;CLSID clsid;
    HRESULT status=::ReadClassStg(item->m_lpStorage,&clsid);
    if(FAILED(status))return status;
    auto* allowed=item->m_retailTail.m_ClassesAllowedInStorage;
    DWORD count=item->m_retailTail.m_nClassesAllowedInStorage;
    if(count) {
        bool found=false;auto* classes=static_cast<const CLSID*>(allowed);
        for(DWORD i=0;i<count;++i)if(IsEqualGUID(clsid,classes[i])){found=true;break;}
        if(!found)return E_ACCESSDENIED;
    } else if(allowed) {
        using Policy=HRESULT(__cdecl*)(REFCLSID,REFIID);
        status=reinterpret_cast<Policy>(allowed)(clsid,IID_IUnknown);
        if(FAILED(status))return status;
    }
    return ::OleLoad(item->m_lpStorage,IID_IUnknown,site,reinterpret_cast<void**>(result));
}
static void ClientLoadStorageObject(COleClientItem* item) {
    IUnknown* unknown=nullptr;
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(item);
    HRESULT status=ClientOleLoadAllowed(item,site,&unknown);
    openmfc::ole_dialog_abi::Call<52,void>(item,status);
    item->m_lpObject=nullptr;
    if(unknown){unknown->QueryInterface(IID_IOleObject,reinterpret_cast<void**>(&item->m_lpObject));unknown->Release();}
    if(!item->m_lpObject)AfxThrowOleException(E_OUTOFMEMORY);
}

static FORMATETC* ClientCreationFormat(COleClientItem* item,CLIPFORMAT format,FORMATETC* supplied,FORMATETC& temporary) {
    item->m_dwItemNumber=impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
    openmfc::ole_dialog_abi::Call<54,void>(item);
    if(!supplied && format) {
        temporary={};temporary.cfFormat=format;temporary.dwAspect=DVASPECT_CONTENT;temporary.lindex=-1;temporary.tymed=DWORD(-1);
        supplied=&temporary;
    }
    return supplied; // retail 0x2451a0 / 0x245400
}

// Symbol: ?CreateFromFile@COleClientItem@@QEAAHPEB_WAEBU_GUID@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
// Retail mfc140u RVA 0x2451a0.
extern "C" int MS_ABI impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, const GUID& clsid,
        OLERENDER render, unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(pThis,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(pThis);
    CString filename(lpszFileName);
    HRESULT result=::OleCreateFromFile(clsid,filename,IID_IUnknown,render,format,site,pThis->m_lpStorage,reinterpret_cast<void**>(&pThis->m_lpObject));
    return openmfc::ole_dialog_abi::Call<51,BOOL>(pThis,result);
}

// Symbol: ?CreateLinkFromFile@COleClientItem@@QEAAHPEB_WW4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
// Retail mfc140u RVA 0x2452e0.
extern "C" int MS_ABI impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(pThis,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(pThis);
    CString filename(lpszFileName);
    HRESULT result=::OleCreateLinkToFile(filename,IID_IUnknown,render,format,site,pThis->m_lpStorage,reinterpret_cast<void**>(&pThis->m_lpObject));
    return openmfc::ole_dialog_abi::Call<51,BOOL>(pThis,result);
}

// Symbol: ?CreateLinkFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
// Retail mfc140u RVA 0x244fe0.
extern "C" int MS_ABI impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(pThis,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(pThis);
    auto* data=pDataObject->GetIDataObject(TRUE);
    HRESULT result=::OleCreateLinkFromData(data,IID_IUnknown,render,format,site,pThis->m_lpStorage,reinterpret_cast<void**>(&pThis->m_lpObject));
    if(data)data->Release();
    return openmfc::ole_dialog_abi::Call<51,BOOL>(pThis,result);
}

// Symbol: ?CreateStaticFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
// Retail mfc140u RVA 0x2450c0.
extern "C" int MS_ABI impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(pThis,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(pThis);
    auto* data=pDataObject->GetIDataObject(TRUE);
    HRESULT result=::OleCreateStaticFromData(data,IID_IUnknown,render,format,site,pThis->m_lpStorage,reinterpret_cast<void**>(&pThis->m_lpObject));
    if(data)data->Release();
    return openmfc::ole_dialog_abi::Call<51,BOOL>(pThis,result);
}
// Symbol: ?CreateCloneFrom@COleClientItem@@QEAAHPEBV1@@Z
// Retail mfc140u RVA 0x2454d0.
extern "C" int MS_ABI impl__CreateCloneFrom_COleClientItem__QEAAHPEBV1__Z(COleClientItem* item, const COleClientItem* source) {
    item->m_dwItemNumber=impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
    openmfc::ole_dialog_abi::Call<54,void>(item);
    IPersistStorage* persist=nullptr;
    source->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist));
    HRESULT status=::OleSave(persist,item->m_lpStorage,FALSE);
    persist->SaveCompleted(nullptr);persist->Release();
    if(status!=S_OK){item->m_scLast=status;return FALSE;}
    DWORD aspect;IAdviseSink* sink=nullptr;
    source->m_lpViewObject->GetAdvise(&aspect,nullptr,&sink);
    if(sink)sink->Release();
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(item);
    IUnknown* object=nullptr;status=ClientOleLoadAllowed(item,site,&object);
    item->m_lpObject=reinterpret_cast<IOleObject*>(object);
    return openmfc::ole_dialog_abi::Call<51,BOOL>(item,status);
}
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(COleClientItem*);

// Symbol: ?FinishCreate@COleClientItem@@MEAAHJ@Z
// Retail mfc140u RVA 0x244ba0.
extern "C" int MS_ABI impl__FinishCreate_COleClientItem__MEAAHJ_Z(
        COleClientItem* pThis, long hr) {
    try {
        if(pThis->m_lpObject) {
            auto* previous=pThis->m_lpObject;pThis->m_lpObject=nullptr;
            previous->QueryInterface(IID_IOleObject,reinterpret_cast<void**>(&pThis->m_lpObject));previous->Release();
            if(!pThis->m_lpObject)AfxThrowOleException(E_OUTOFMEMORY);
        }
        openmfc::ole_dialog_abi::Call<52,void>(pThis,hr);
        impl__UpdateItemType_COleClientItem__QEAAXXZ(pThis);
        pThis->m_lpObject->QueryInterface(IID_IViewObject2,reinterpret_cast<void**>(&pThis->m_lpViewObject));
        if(!pThis->m_lpViewObject)openmfc::ole_dialog_abi::Call<52,void>(pThis,E_NOINTERFACE);
        if(pThis->m_retailTail.m_nItemType!=3) {
            auto* sink=reinterpret_cast<IAdviseSink*>(&pThis->m_retailTail.m_xAdviseSink);
            HRESULT result=pThis->m_lpObject->Advise(sink,&pThis->m_dwConnection);
            openmfc::ole_dialog_abi::Call<52,void>(pThis,result);
            pThis->m_lpViewObject->SetAdvise(DVASPECT_CONTENT,0,sink);
            auto* app=AfxGetApp();
            pThis->m_lpObject->SetHostNames(app?app->m_pszAppName:nullptr,pThis->m_pDocument->m_strTitle);
        }
        ::OleSetContainedObject(pThis->m_lpObject,TRUE);
        pThis->m_retailTail.m_nItemState=1;return TRUE;
    } catch(CException* exception){exception->Delete();return FALSE;} // retail 0x244ba0
}

// Symbol: ?Activate@COleClientItem@@QEAAXJPEAVCView@@PEAUtagMSG@@@Z
// Retail mfc140u RVA 0x24a360.
extern "C" void MS_ABI impl__Activate_COleClientItem__QEAAXJPEAVCView__PEAUtagMSG___Z(
        COleClientItem* pThis, long nVerb, CView* pView, tagMSG* lpMsg) {
    if(!pThis->m_retailTail.m_pView)pThis->m_retailTail.m_pView=pView;
    auto* state=openmfc::detail::GetOleProcessState();
    CView* previous=std::exchange(state->m_pActivateView,nullptr);
    RECT position={};const RECT* bounds=nullptr;
    if(pView){openmfc::ole_dialog_abi::Call<30,void>(pThis,&position);if(!::IsRectEmpty(&position)){bounds=&position;state->m_pActivateView=pView;}}
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(pThis);
    HRESULT result=pThis->m_lpObject->DoVerb(nVerb,lpMsg,site,UINT(-1),pView?pView->m_hWnd:nullptr,bounds);
    state->m_pActivateView=previous;
    if(!pThis->IsInPlaceActive())pThis->m_retailTail.m_pView=nullptr;
    pThis->m_bLinkUnavail=FAILED(result);
    openmfc::ole_dialog_abi::Call<52,void>(pThis,result); // retail 0x24a360
}
// Symbol: ?ActivateAs@COleClientItem@@UEAAHPEB_WAEBU_GUID@@1@Z
// Retail mfc140u RVA 0x24aba0.
extern "C" int MS_ABI impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z(COleClientItem* item, const wchar_t* userType, const GUID& oldClass, const GUID& newClass) {
    HRESULT status=::CoTreatAsClass(oldClass,newClass);
    if(status!=S_OK && userType) {
        HKEY classes=nullptr;
        impl__AfxRegOpenKeyEx__YAJPEAUHKEY____PEB_WKKPEAPEAU1_PEAVCAtlTransactionManager_ATL___Z(HKEY_CLASSES_ROOT,L"CLSID",0,KEY_SET_VALUE,&classes,nullptr);
        LPOLESTR name=nullptr;
        ::StringFromCLSID(oldClass,&name);
        ::RegSetValueW(classes,name,REG_SZ,userType,static_cast<DWORD>(wcslen(userType)*sizeof(wchar_t)));
        ::CoTaskMemFree(name);
        status=::CoTreatAsClass(oldClass,newClass);
        ::RegCloseKey(classes);
    }
    item->m_scLast=status;
    if(FAILED(status))return FALSE;
    auto* document=static_cast<COleDocument*>(item->m_pDocument);
    void* position=openmfc::ole_dialog_abi::Call<71,void*>(document);
    while(auto* next=static_cast<COleClientItem*>(impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(document,&position,COleClientItem::GetThisClass())))
        next->COleClientItem::Reload();
    return TRUE;
}

// Symbol: ?DeactivateUI@COleClientItem@@QEAAXXZ
// Retail mfc140u RVA 0x2490c0.
extern "C" void MS_ABI impl__DeactivateUI_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    IOleInPlaceObject* object=nullptr;
    if(pThis->m_lpObject && SUCCEEDED(pThis->m_lpObject->QueryInterface(IID_IOleInPlaceObject,reinterpret_cast<void**>(&object))) && object) {
        pThis->m_scLast=object->UIDeactivate();object->Release();
        if(SUCCEEDED(pThis->m_scLast)) {
            if(pThis->m_retailTail.m_nItemState==4)pThis->m_retailTail.m_nItemState=3;
            return;
        }
    }
    pThis->COleClientItem::Close(OLECLOSE_SAVEIFDIRTY); // retail 0x2490c0
}

// Symbol: ?CheckGeneral@COleClientItem@@MEAAXJ@Z
// Retail mfc140u RVA 0x24a4c0.
extern "C" void MS_ABI impl__CheckGeneral_COleClientItem__MEAAXJ_Z(
        COleClientItem* pThis, long nCode) {
    pThis->m_scLast=nCode;
    if(FAILED(nCode))AfxThrowOleException(nCode); // retail 0x24a4c0
}
// Symbol: ?CanPaste@COleClientItem@@SAHXZ
// Retail checks the MFC-registered clipboard formats.  We register the same
// well-known format names and ask the clipboard for each.
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ() {
    static const CLIPFORMAT cfEmbeddedObject =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Embedded Object");
    static const CLIPFORMAT cfLinkSource =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source");
    static const CLIPFORMAT cfObjectDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Object Descriptor");
    static const CLIPFORMAT cfLinkSourceDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source Descriptor");
    static const CLIPFORMAT cfFileName =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileName");
    static const CLIPFORMAT cfFileNameW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileNameW");
    static const CLIPFORMAT cfRichTextFormat =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Rich Text Format");
    static const CLIPFORMAT cfRichTextFormatW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Rich Text FormatW");

    return ::IsClipboardFormatAvailable(cfEmbeddedObject) ||
           ::IsClipboardFormatAvailable(cfLinkSource) ||
           ::IsClipboardFormatAvailable(cfObjectDescriptor) ||
           ::IsClipboardFormatAvailable(cfLinkSourceDescriptor) ||
           ::IsClipboardFormatAvailable(cfFileName) ||
           ::IsClipboardFormatAvailable(cfFileNameW) ||
           ::IsClipboardFormatAvailable(cfRichTextFormat) ||
           ::IsClipboardFormatAvailable(cfRichTextFormatW);
}
// Symbol: ?CanPasteLink@COleClientItem@@SAHXZ
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ() {
    static const CLIPFORMAT cfLinkSource =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source");
    static const CLIPFORMAT cfLinkSourceDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source Descriptor");
    static const CLIPFORMAT cfFileName =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileName");
    static const CLIPFORMAT cfFileNameW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileNameW");

    return ::IsClipboardFormatAvailable(cfLinkSource) ||
           ::IsClipboardFormatAvailable(cfLinkSourceDescriptor) ||
           ::IsClipboardFormatAvailable(cfFileName) ||
           ::IsClipboardFormatAvailable(cfFileNameW);
}
// Symbol: ?CanCreateFromData@COleClientItem@@SAHPEBVCOleDataObject@@@Z
// A clipboard-backed data object can always be pasted; an arbitrary
// IDataObject is only usable if it exposes embedded-object creation.
extern "C" int MS_ABI impl__CanCreateFromData_COleClientItem__SAHPEBVCOleDataObject___Z(
        const COleDataObject* pDataObject) {
    if (!pDataObject) return FALSE;
    if (pDataObject->m_bClipboard) {
        return impl__CanPaste_COleClientItem__SAHXZ();
    }
    LPDATAOBJECT pData = pDataObject->m_lpDataObject;
    if (!pData) return FALSE;
    // TODO(clean-room): transcribed partially.  Retail queries the data
    // object for embedded-object support; without that IID we conservatively
    // refuse non-clipboard data objects.
    return FALSE;
}
// Symbol: ?CanCreateLinkFromData@COleClientItem@@SAHPEBVCOleDataObject@@@Z
extern "C" int MS_ABI impl__CanCreateLinkFromData_COleClientItem__SAHPEBVCOleDataObject___Z(
        const COleDataObject* pDataObject) {
    if (!pDataObject) return FALSE;
    if (pDataObject->m_bClipboard) {
        return impl__CanPasteLink_COleClientItem__SAHXZ();
    }
    LPDATAOBJECT pData = pDataObject->m_lpDataObject;
    if (!pData) return FALSE;
    // TODO(clean-room): transcribed partially (see CanCreateFromData).
    return FALSE;
}
// Symbol: ?GetClipboardData@COleClientItem@@QEAAXPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
// Attempts to populate a COleDataSource with embedded-item data and, when
// requested, delayed-render formats from the object. Important limitation:
// GetEmbeddedItemData below is a stub that clears the medium, so this body
// currently does not cache an embedded payload; lpOffset/lpSize are also
// ignored, and this body does not invoke GetLinkSourceData to create the MFC
// link-source medium.
extern "C" void MS_ABI impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
        tagPOINT* lpOffset, tagSIZE* lpSize) {
    (void)lpOffset; (void)lpSize;
    if (!pThis || !pDataSource) return;

    STGMEDIUM medium;
    memset(&medium, 0, sizeof(medium));
    impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(pThis, &medium);
    if (medium.tymed != TYMED_NULL && medium.tymed != 0) {
        static const CLIPFORMAT cfEmbeddedObject =
            (CLIPFORMAT)::RegisterClipboardFormatW(L"Embedded Object");
        pDataSource->CacheData(cfEmbeddedObject, &medium, nullptr);
    }
    if (bIncludeLink) {
        impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(pThis, pDataSource);
    }
}
// Symbol: ?AddCachedData@COleClientItem@@IEAAXPEAVCOleDataSource@@@Z
// Enumerates the object's advertised formats and delays-render each of them
// through the supplied data source (matches retail's cache strategy).
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
        COleClientItem* pThis, COleDataSource* pDataSource) {
    if (!pThis || !pDataSource || !pThis->m_lpObject) return;

    IDataObject* pData = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(
            IID_IDataObject, reinterpret_cast<void**>(&pData)))) {
        return;
    }
    IEnumFORMATETC* pEnum = nullptr;
    if (SUCCEEDED(pData->EnumFormatEtc(DATADIR_GET, &pEnum))) {
        FORMATETC formatEtc;
        ULONG fetched = 0;
        while (pEnum->Next(1, &formatEtc, &fetched) == S_OK && fetched != 0) {
            pDataSource->DelayRenderData(formatEtc.cfFormat, &formatEtc);
        }
        pEnum->Release();
    }
    pData->Release();
}
// Symbol: ?GetEmbeddedItemData@COleClientItem@@IEAAXPEAUtagSTGMEDIUM@@@Z
// TODO(clean-room): transcribed partially. Retail creates a compound-doc
// storage containing the embedded object and returns a TYMED_ISTORAGE medium.
// IStorage state is represented in ClientItemState but is not wired into this
// body, so the medium is left empty.
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!pThis || !lpMedium) return;
    memset(lpMedium, 0, sizeof(STGMEDIUM));
}
// Symbol: ?DoDragDrop@COleClientItem@@QEAAKPEBUtagRECT@@VCPoint@@HK0@Z
// Starts a drag/drop using this item's data source and returns its drop
// effect. Deviation: the by-value CPoint (an 8-byte MS_ABI register argument),
// key state, and final DWORD are ignored; only the effect and rectangle are
// forwarded to COleDataSource::DoDragDrop.
extern "C" unsigned long MS_ABI impl__DoDragDrop_COleClientItem__QEAAKPEBUtagRECT__VCPoint__HK0_Z(
        COleClientItem* pThis, const tagRECT* lpRect, long long pt,
        int dwKeyState, unsigned long dwEffect, unsigned long dwUnused) {
    (void)pt; (void)dwKeyState; (void)dwUnused;
    if (!pThis || !pThis->m_lpObject) return (unsigned long)DROPEFFECT_NONE;

    COleDataSource* pDataSource = new COleDataSource();
    if (!pDataSource) return (unsigned long)DROPEFFECT_NONE;
    impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, pDataSource, TRUE, nullptr, nullptr);
    DROPEFFECT dropEffect = pDataSource->DoDragDrop((DWORD)dwEffect, lpRect, nullptr);
    delete pDataSource;
    return (unsigned long)dropEffect;
}
// Symbol: ?GetClassID@COleClientItem@@QEBAXPEAU_GUID@@@Z
// Retail RVA 0x246690 delegates to IOleObject::GetUserClassID and falls back
// to CLSID_NULL for every result other than S_OK.
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
        const COleClientItem* pThis, GUID* pClassID) {
    if (!pClassID) return;
    if (!pThis || !pThis->m_lpObject) {
        memset(pClassID, 0, sizeof(GUID));
        return;
    }
    if (pThis->m_lpObject->GetUserClassID(pClassID) != S_OK) {
        memset(pClassID, 0, sizeof(GUID));
    }
}
// Symbol: ?GetCachedExtent@COleClientItem@@QEAAHPEAUtagSIZE@@W4tagDVASPECT@@@Z
// Retail uses IViewObject2::GetExtent on its cached view for the default
// aspect. The cached IViewObject2 pointer is represented in ClientItemState,
// but this approximation still calls IOleObject::GetExtent directly, which is
// not identical.
extern "C" int MS_ABI impl__GetCachedExtent_COleClientItem__QEAAHPEAUtagSIZE__W4tagDVASPECT___Z(
        COleClientItem* pThis, tagSIZE* lpSize, DVASPECT nDrawAspect) {
    if (!pThis || !lpSize) return FALSE;
    DVASPECT aspect = nDrawAspect;
    if (aspect == (DVASPECT)-1) {
        aspect = (DVASPECT)pThis->m_nDrawAspect;
    }
    if (!pThis->m_lpObject) return FALSE;

    SIZEL size = {0, 0};
    HRESULT hr = pThis->m_lpObject->GetExtent((DWORD)aspect, &size);
    if (FAILED(hr)) return FALSE;
    lpSize->cx = (LONG)size.cx;
    lpSize->cy = (LONG)size.cy;
    return TRUE;
}
// Symbol: ?GetClientSite@COleClientItem@@MEAAPEAUIOleClientSite@@XZ
extern "C" IOleClientSite* MS_ABI impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(
        COleClientItem* item) {
    return item ? &item->m_retailTail.m_xOleClientSite : nullptr;
}
IOleClientSite* COleClientItem::GetClientSite() {
    return impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(this);
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@QEBAPEAUHICON__@@XZ
// Delegates to the static registry lookup using this item's class id.
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__QEBAPEAUHICON____XZ(
        const COleClientItem* pThis) {
    if (!pThis) return nullptr;
    GUID clsid;
    memset(&clsid, 0, sizeof(clsid));
    impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(pThis, &clsid);
    return impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(clsid);
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@SAPEAUHICON__@@AEAU_GUID@@@Z
// Retail mfc140u RVA 0x244810.
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(GUID& clsid) {
    LPOLESTR name=nullptr;
    if(FAILED(::StringFromCLSID(clsid,&name)))return nullptr;
    auto loadIcon=[](HKEY key)->HICON {
        wchar_t value[262]={};DWORD bytes=0x20a,type=0;
        if(::RegQueryValueExW(key,nullptr,nullptr,&type,reinterpret_cast<BYTE*>(value),&bytes)!=ERROR_SUCCESS)return nullptr;
        wchar_t* comma=wcschr(value,L',');
        int index=0;
        if(comma){*comma=0;index=_wtol(comma+1);}
        auto* app=AfxGetApp();
        HICON icon=::ExtractIconW(app?app->m_hInstance:nullptr,value,index);
        return icon==reinterpret_cast<HICON>(1)?nullptr:icon;
    };
    HICON icon=nullptr;HKEY classes=nullptr,object=nullptr,defaultIcon=nullptr;
    if(::RegOpenKeyExW(HKEY_CLASSES_ROOT,L"CLSID",0,KEY_READ,&classes)==ERROR_SUCCESS) {
        if(::RegOpenKeyExW(classes,name,0,KEY_READ,&object)==ERROR_SUCCESS) {
            if(::RegOpenKeyExW(object,L"DefaultIcon",0,KEY_READ,&defaultIcon)==ERROR_SUCCESS) {
                icon=loadIcon(defaultIcon);::RegCloseKey(defaultIcon);
            }
            ::RegCloseKey(object);
        }
        ::RegCloseKey(classes);
    }
    if(!icon && ::RegOpenKeyExW(HKEY_CLASSES_ROOT,L"DocShortcut",0,KEY_READ,&object)==ERROR_SUCCESS) {
        if(::RegOpenKeyExW(object,L"DefaultIcon",0,KEY_READ,&defaultIcon)==ERROR_SUCCESS) {
            icon=loadIcon(defaultIcon);::RegCloseKey(defaultIcon);
        }
        ::RegCloseKey(object);
    }
    ::CoTaskMemFree(name);return icon;
}
// Symbol: ?GetInPlaceWindow@COleClientItem@@QEAAPEAVCWnd@@XZ
// Retail mfc140u 0x2492a0 returns the live server HWND while the item is UI active.
extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(
        COleClientItem* item) {
    auto* hook = item ? item->m_retailTail.m_pInPlaceFrame : nullptr;
    if (!hook || !hook->m_lpActiveObject) return nullptr;
    HWND window = item->m_retailTail.m_hWndServer;
    if (!::IsWindow(window) && hook->m_lpActiveObject->GetWindow(&window) != S_OK)
        return nullptr;
    return ::IsWindow(window) ? CWnd::FromHandle(window) : nullptr;
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_W@Z
// Retail reads the item number at +0x58 and sends it with "Embedding %lu" to
// the common formatter (entries RVA 0x244770 and 0x244790 (mfc140u)). The
// offset-colliding number is kept in ClientItemState; the no-length overload
// uses retail's fixed 0x15-character capacity. The local formatter emits the
// same text with bounded, null-terminated output.
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer) {
    if (!pThis || !lpszBuffer) return;
    const ClientItemState* state = FindClientItemState(pThis);
    FormatClientItemName(lpszBuffer, 0x15, state ? state->itemNumber() : 0);
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_WI@Z
// The sized retail overload passes nMaxLen to the same formatter.
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer, unsigned int nMaxLen) {
    if (!pThis || !lpszBuffer || nMaxLen == 0) return;
    const ClientItemState* state = FindClientItemState(pThis);
    FormatClientItemName(lpszBuffer, nMaxLen, state ? state->itemNumber() : 0);
}

// Symbol: ?CommitItem@COleClientItem@@UEAAXH@Z
// Retail mfc140u RVA 0x2460c0.
extern "C" void MS_ABI impl__CommitItem_COleClientItem__UEAAXH_Z(
        COleClientItem* pThis, int bSuccess) {
    // Retail 0x2460c0: SaveCompleted consumes the pending storage handoff.
    if(!pThis->m_bNeedCommit)return;
    if(pThis->m_lpNewStorage && !bSuccess){pThis->m_lpNewStorage->Release();pThis->m_lpNewStorage=nullptr;}
    IPersistStorage* persist=nullptr;
    pThis->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist));
    if(!persist)AfxThrowInvalidArgException();
    persist->SaveCompleted(pThis->m_lpNewStorage);persist->Release();
    if(pThis->m_lpNewStorage) {
        pThis->m_lpStorage->Release();pThis->m_lpStorage=pThis->m_lpNewStorage;pThis->m_lpNewStorage=nullptr;
    }
    pThis->m_bNeedCommit=FALSE;
}
// Symbol: ?GetItemStorage@COleClientItem@@UEAAXXZ
// Retail is a two-way dispatcher on the container document's compound-file
// flag (entry RVA 0x246060 (mfc140u)). The compound target remains a stub;
// the flat target now creates and tracks the in-memory storage pair.
extern "C" void MS_ABI impl__GetItemStorage_COleClientItem__UEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis || !pThis->ContainerDocRef()) return;
    if (pThis->ContainerDocRef()->m_bCompoundFile) {
        impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(pThis);
    } else {
        impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(pThis);
    }
}

// Symbol: ?Delete@COleClientItem@@QEAAXH@Z
// Retail mfc140u RVA 0x2443f0.
extern "C" void MS_ABI impl__Delete_COleClientItem__QEAAXH_Z(
        COleClientItem* pThis, int bAutoDelete) {
    // Retail 0x2443f0 retains ownership unless bAutoDelete requests removal.
    openmfc::ole_dialog_abi::Call<24,void>(pThis,static_cast<OLECLOSE>(OLECLOSE_NOSAVE));
    auto* document=static_cast<COleDocument*>(pThis->m_pDocument);
    if(document && document->m_bCompoundFile && document->m_lpRootStg) {
        wchar_t name[21];swprintf(name,21,L"Embedding %lu",pThis->m_dwItemNumber);
        document->m_lpRootStg->DestroyElement(name);
    }
    if(bAutoDelete) {
        if(document)openmfc::ole_dialog_abi::Call<74,void>(document,static_cast<CDocItem*>(pThis));
        impl__InternalRelease_CCmdTarget__QEAAKXZ(pThis);
    }
}
// Symbol: ?FreezeLink@COleClientItem@@UEAAHXZ
// Retail mfc140u RVA 0x24afb0.
extern "C" int MS_ABI impl__FreezeLink_COleClientItem__UEAAHXZ(COleClientItem* item) {
    item->COleClientItem::Close(OLECLOSE_SAVEIFDIRTY);
    IDataObject* data=nullptr;
    item->m_lpObject->QueryInterface(IID_IDataObject,reinterpret_cast<void**>(&data));
    COleDataObject source;source.Attach(data,TRUE);
    struct Contents {
        IOleObject* object;IStorage* storage;ILockBytes* bytes;IViewObject2* view;DWORD connection,number;
        explicit Contents(COleClientItem* i):object(i->m_lpObject),storage(i->m_lpStorage),bytes(i->m_lpLockBytes),view(i->m_lpViewObject),connection(i->m_dwConnection),number(i->m_dwItemNumber){}
        void Restore(COleClientItem* i)const {i->m_lpObject=object;i->m_lpStorage=storage;i->m_lpLockBytes=bytes;i->m_lpViewObject=view;i->m_dwConnection=connection;}
    } old(item);
    item->m_lpObject=nullptr;item->m_lpStorage=nullptr;item->m_lpLockBytes=nullptr;item->m_lpViewObject=nullptr;item->m_dwConnection=0;
    if(!impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(item,&source,OLERENDER_DRAW,0,nullptr)) {
        old.Restore(item);return FALSE;
    }
    Contents replacement(item);old.Restore(item);item->m_dwItemNumber=old.number;
    impl__Delete_COleClientItem__QEAAXH_Z(item,FALSE);
    replacement.Restore(item);item->m_dwItemNumber=replacement.number;
    impl__UpdateItemType_COleClientItem__QEAAXXZ(item);
    openmfc::ole_dialog_abi::Call<29,void>(item,4,item->m_retailTail.m_nItemState);
    openmfc::ole_dialog_abi::Call<27,void>(item->m_pDocument,TRUE);
    return TRUE;
}
// COleClientItem::ReportError(int) const — retail (0x26c4c0). Maps the given
// HRESULT to a prompt resource and shows it with a message box; returns
// TRUE when a prompt was shown, FALSE otherwise.
//   E_NOTIMPL(0x80004001) / E_NOINTERFACE(0x80004002) / E_FAIL(0x80004005)
//     -> AFX_IDP_OLE_INIT_FAILED (0xF181)
//   OLE_E_STATIC(0x8004000B) -> AFX_IDP_OLE_CANT_INSERT (0xF180)
//   E_OUTOFMEMORY(0x8007000E) -> AFX_IDP_E_OUTOFMEMORY (0xF10A)
// The message box uses nType = MB_OK(0) and nIDHelp = -1, exactly as retail
// passes them (rdx=0, r8d=-1).
// Symbol: ?ReportError@COleClientItem@@UEBAHJ@Z
extern "C" int MS_ABI impl__ReportError_COleClientItem__UEBAHJ_Z(
    const COleClientItem* pThis, long nCode)
{
    (void)pThis;
    if (nCode == static_cast<long>(0x80004001) || nCode == static_cast<long>(0x80004002) ||
        nCode == static_cast<long>(0x80004005)) {
        impl__AfxMessageBox__YAHIII_Z(0xF181, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    if (nCode == static_cast<long>(0x8004000B) /* OLE_E_STATIC */) {
        impl__AfxMessageBox__YAHIII_Z(0xF180, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    if (nCode == static_cast<long>(0x8007000E) /* E_OUTOFMEMORY */) {
        impl__AfxMessageBox__YAHIII_Z(0xF10A, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    return FALSE;
}
// COleClientItem::Run() — retail (0x24af10):
//     if (m_lpObject) {
//         if (!OleIsRunning(m_lpObject)) {
//             hr = OleRun(m_lpObject);
//             OnRun(hr);                 // virtual, vtable slot 0x1A0
//         }
//     }
// The OnRun notification virtual is not declared in OpenMFC's header, so the
// notification step is skipped (TODO below).
// Symbol: ?Run@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__Run_COleClientItem__QEAAXXZ(COleClientItem* pThis)
{
    if (!pThis || !pThis->m_lpObject) return;
    if (!OleIsRunning(pThis->m_lpObject)) {
        HRESULT hr = OleRun(pThis->m_lpObject);
        // TODO(clean-room): transcribed partially. Retail dispatches the
        // virtual OnRun(HRESULT) (COleClientItem vtable slot 0x1A0) so derived
        // classes can react to the run result; OnRun is not modeled in the
        // OpenMFC header.
        (void)hr;
    }
}
// COleClientItem::SetDrawAspect(DVASPECT) — retail (0x246c20):
//     if (nDrawAspect == DVASPECT_ICON) {
//         // ensure the icon metafile is cached: render via IOleItemContainer
//         // (helpers 0x246760 / 0x246850) and release a temporary
//         // TYMED_MFPICT medium (ReleaseStgMedium).
//     }
//     m_nDrawAspect = nDrawAspect;
//     GetDocument()->SetModifiedFlag();
// Symbol: ?SetDrawAspect@COleClientItem@@UEAAXW4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z(
    COleClientItem* pThis, int nDrawAspect)
{
    if(nDrawAspect==DVASPECT_ICON) {
        pThis->COleClientItem::SetIconicMetafile(nullptr);
        HGLOBAL icon=pThis->COleClientItem::GetIconicMetafile();
        if(icon){STGMEDIUM medium{};medium.tymed=TYMED_MFPICT;medium.hMetaFilePict=icon;::ReleaseStgMedium(&medium);}
    }
    pThis->m_nDrawAspect=nDrawAspect;
    openmfc::ole_dialog_abi::Call<27,void>(pThis->m_pDocument,TRUE); // retail 0x246c20
}

// Symbol: ?SetItemRects@COleClientItem@@QEAAHPEBUtagRECT@@0@Z
// Retail mfc140u RVA 0x249140.
extern "C" int MS_ABI impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(
    COleClientItem* pThis, const RECT* lpPosRect, const RECT* lpClipRect)
{
    IOleInPlaceObject* object=nullptr;
    if(!pThis->m_lpObject || FAILED(pThis->m_lpObject->QueryInterface(IID_IOleInPlaceObject,reinterpret_cast<void**>(&object))))return FALSE;
    RECT position={},clip={};
    if(!lpPosRect){openmfc::ole_dialog_abi::Call<30,void>(pThis,&position);lpPosRect=&position;}
    if(!lpClipRect){openmfc::ole_dialog_abi::Call<36,void>(pThis,&clip);lpClipRect=&clip;}
    pThis->m_scLast=object->SetObjectRects(lpPosRect,lpClipRect);object->Release();
    return SUCCEEDED(pThis->m_scLast); // retail 0x249140
}
// COleClientItem::SetLinkUpdateOptions(OLEUPDATE) — retail (0x24b240):
//     pLink = QueryInterface(m_lpObject, IID_IOleLink);
//     if (pLink) {
//         hr = pLink->SetUpdateOptions(nUpdateOptions);
//         pLink->Release();
//         OnRun(hr);                   // virtual, vtable slot 0x1A0
//     }
// The OnRun notification virtual is not declared in OpenMFC's header.
// Symbol: ?SetLinkUpdateOptions@COleClientItem@@QEAAXW4tagOLEUPDATE@@@Z
extern "C" void MS_ABI impl__SetLinkUpdateOptions_COleClientItem__QEAAXW4tagOLEUPDATE___Z(
    COleClientItem* pThis, int nUpdateOptions)
{
    if (!pThis || !pThis->m_lpObject) return;
    IOleLink* pLink = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(
            IID_IOleLink, reinterpret_cast<void**>(&pLink))) || !pLink) {
        return;
    }
    HRESULT hr = pLink->SetUpdateOptions(
        static_cast<OLEUPDATE>(nUpdateOptions));
    pLink->Release();
    // TODO(clean-room): transcribed partially. Retail then dispatches the
    // virtual OnRun(HRESULT) (vtable slot 0x1A0); OnRun is not modeled in the
    // OpenMFC header.
    (void)hr;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagDVTARGETDEVICE@@@Z
// Retail mfc140u RVA 0x24acd0.
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(COleClientItem* item, const DVTARGETDEVICE* device) {
    IOleCache* cache=nullptr;DVTARGETDEVICE* previous=nullptr;DWORD cookie=0;
    if(!impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(item,&cache,&previous,&cookie))
        item->m_lpObject->QueryInterface(IID_IOleCache,reinterpret_cast<void**>(&cache));
    if(!cache)return FALSE;
    BOOL result=TRUE;
    if(!device) { if(previous)cache->Uncache(cookie); }
    else if(!previous || device->tdSize!=previous->tdSize || memcmp(device,previous,device->tdSize)) {
        FORMATETC format={CF_METAFILEPICT,const_cast<DVTARGETDEVICE*>(device),DVASPECT_CONTENT,-1,TYMED_MFPICT};
        DWORD connection=0;
        result=cache->Cache(&format,ADVFCACHE_ONSAVE,&connection)==S_OK;
        if(result && previous)cache->Uncache(cookie);
    }
    ::CoTaskMemFree(previous);cache->Release();return result;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagPDW@@@Z
// Retail mfc140u RVA 0x24ae30.
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagPDW___Z(COleClientItem* item, const tagPDW* dialog) {
    DVTARGETDEVICE* device=dialog?OpenMfcOleCreateTargetDevice(dialog):nullptr;
    BOOL result=impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(item,device);
    ::CoTaskMemFree(device);return result;
}

// Symbol: ?UpdateItemType@COleClientItem@@QEAAXXZ
// Retail mfc140u RVA 0x244b20.
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(
    COleClientItem* pThis)
{
    IOleLink* link=nullptr;
    if(SUCCEEDED(pThis->m_lpObject->QueryInterface(IID_IOleLink,reinterpret_cast<void**>(&link))) && link) {
        pThis->m_retailTail.m_nItemType=1;link->Release();
    } else {
        DWORD status=0;
        pThis->m_retailTail.m_nItemType=pThis->m_lpObject->GetMiscStatus(DVASPECT_CONTENT,&status)==S_OK && !(status&OLEMISC_STATIC)?2:3;
    } // retail 0x244b20
}
// COleClientItem::WriteItem(CArchive&) — retail (0x2460a0) dispatches on the
// container document's compound-file flag:
//     if (GetDocument()->m_bCompoundFile) WriteItemCompound(ar);
//     else                               WriteItemFlat(ar);
// Symbol: ?WriteItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (pThis->ContainerDocRef() && pThis->ContainerDocRef()->m_bCompoundFile) {
        impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    } else {
        impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    }
}
// Symbol: ?WriteItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
// Retail mfc140u RVA 0x245e60.
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive) {
    if(archive.m_bForceFlat) {
        IStorage* storage=item->m_lpStorage;ILockBytes* bytes=item->m_lpLockBytes;
        item->m_lpStorage=nullptr;item->m_lpLockBytes=nullptr;
        impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(item);
        impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(item,archive);
        if(item->m_lpStorage)item->m_lpStorage->Release();
        if(item->m_lpLockBytes)item->m_lpLockBytes->Release();
        item->m_lpStorage=storage;item->m_lpLockBytes=bytes;return;
    }
    auto* document=static_cast<COleDocument*>(item->m_pDocument);
    IStorage* storage=item->m_lpStorage;
    if(!document->m_bSameAsLoad) {
        wchar_t name[21];FormatClientItemName(name,21,item->m_dwItemNumber);
        HRESULT status=document->m_lpRootStg->CreateStorage(name,0x11012,0,0,&storage);
        if(status!=S_OK)AfxThrowOleException(status);
        item->m_lpNewStorage=storage;item->m_bNeedCommit=TRUE;
    }
    IPersistStorage* persist=nullptr;
    item->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist));
    HRESULT status=S_OK;
    if(!document->m_bSameAsLoad || persist->IsDirty()==S_OK)
        status=::OleSave(persist,storage,document->m_bSameAsLoad);
    persist->Release();
    if(FAILED(status))AfxThrowOleException(status);
    item->m_bNeedCommit=TRUE;storage->Commit(STGC_ONLYIFCURRENT);
}
// Symbol: ?WriteItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
// Retail mfc140u RVA 0x245910.
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive) {
    IPersistStorage* persist=nullptr;
    item->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist));
    auto* document=static_cast<COleDocument*>(item->m_pDocument);
    if(document->m_bCompoundFile || persist->IsDirty()==S_OK) {
        ::OleSave(persist,item->m_lpStorage,!document->m_bCompoundFile);
        persist->SaveCompleted(nullptr);
    }
    persist->Release();item->m_lpStorage->Commit(STGC_OVERWRITE);
    HGLOBAL memory=nullptr;
    HRESULT status=::GetHGlobalFromILockBytes(item->m_lpLockBytes,&memory);
    if(status!=S_OK)AfxThrowOleException(status);
    STATSTG stat={};status=item->m_lpLockBytes->Stat(&stat,STATFLAG_NONAME);
    if(status!=S_OK)AfxThrowOleException(status);
    if(archive.IsLoading())AfxThrowArchiveException(2,archive.m_strFileName);
    archive<<stat.cbSize.LowPart;
    void* bytes=::GlobalLock(memory);
    try {archive.Write(bytes,stat.cbSize.LowPart);}catch(...){::GlobalUnlock(memory);throw;}
    ::GlobalUnlock(memory);
}
extern "C" void MS_ABI impl__ExternalDisconnect_CCmdTarget__QEAAXXZ(CCmdTarget*);
// Symbol: ??0COleClientItem@@QEAA@PEAVCOleDocument@@@Z
// COleClientItem::COleClientItem(COleDocument* pContainerDoc)
extern "C" void* MS_ABI impl___0COleClientItem__QEAA_PEAVCOleDocument___Z(
    void* storage, COleDocument* document) {
    return new (storage) COleClientItem(document);
}
COleClientItem::COleClientItem(COleDocument* pContainerDoc)
    : m_lpObject(nullptr), m_lpViewObject(nullptr), m_dwItemNumber(0),
      m_nDrawAspect(DVASPECT_CONTENT), m_scLast(S_OK), m_lpStorage(nullptr),
      m_lpLockBytes(nullptr), m_dwConnection(0), m_bLinkUnavail(0), m_bMoniker(0),
      m_bLocked(0), m_bNeedCommit(0), m_bClosing(0), m_bReserved{}, m_lpNewStorage(nullptr) {
    m_pDocument = nullptr;
    m_retailTail.m_dwFrameMenuBarVisibility = 1;
    openmfc::ole_dialog_abi::Install(this,g_retailVft_COleClientItem);
    GetClientItemState(this, true);
    if(pContainerDoc)openmfc::ole_dialog_abi::Call<73,void>(pContainerDoc,this);
    impl__AfxOleLockApp();
}
COleClientItem::~COleClientItem() {
    openmfc::ole_dialog_abi::Install(this,g_retailVft_COleClientItem);
    COleClientItem::Release(OLECLOSE_NOSAVE);
    if(ContainerDocRef())openmfc::ole_dialog_abi::Call<74,void>(ContainerDocRef(),this);
    impl__ExternalDisconnect_CCmdTarget__QEAAXXZ(this);
    RemoveClientItemState(this);
    impl__AfxOleUnlockApp();
}
BOOL COleClientItem::CreateFromClipboard(OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    IDataObject* dataObject = nullptr;
    HRESULT hr = OleGetClipboard(&dataObject);
    if (FAILED(hr) || !dataObject) return FALSE;
    COleDataObject wrapper;
    wrapper.Attach(dataObject, TRUE);
    return CreateFromData(&wrapper, render, cfFormat, lpFormatEtc);
}
BOOL COleClientItem::CreateNewItem(REFCLSID clsid, OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(this,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(this);
    HRESULT result=::OleCreate(clsid,IID_IUnknown,render,format,site,m_lpStorage,reinterpret_cast<void**>(&m_lpObject));
    return openmfc::ole_dialog_abi::Call<51,BOOL>(this,result);
}
BOOL COleClientItem::CreateStaticFromClipboard(OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    IDataObject* data=nullptr;HRESULT result=::OleGetClipboard(&data);
    if(FAILED(result))return FALSE;
    COleDataObject wrapper;wrapper.Attach(data,TRUE);
    return impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(this,&wrapper,render,cfFormat,lpFormatEtc);
}
BOOL COleClientItem::CreateFromData(COleDataObject* pDataObject, OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    FORMATETC temporary;auto* format=ClientCreationFormat(this,cfFormat,lpFormatEtc,temporary);
    auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(this);
    auto* data=pDataObject->GetIDataObject(TRUE);
    HRESULT result=::OleCreateFromData(data,IID_IUnknown,render,format,site,m_lpStorage,reinterpret_cast<void**>(&m_lpObject));
    if(data)data->Release();
    return openmfc::ole_dialog_abi::Call<51,BOOL>(this,result);
}
BOOL COleClientItem::CreateLinkFromClipboard(OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    IDataObject* data=nullptr;HRESULT result=::OleGetClipboard(&data);
    if(FAILED(result))return FALSE;
    COleDataObject wrapper;wrapper.Attach(data,TRUE);
    return impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(this,&wrapper,render,cfFormat,lpFormatEtc);
}
void COleClientItem::Activate(LONG nVerb, CView* pView, HWND hwndParent, LPCRECT lpRect, LPCRECT lpClipRect, BOOL bSplit) {
    (void)lpClipRect; (void)bSplit;
    if (!m_lpObject) return;
    HWND parent = hwndParent;
    if (!parent && pView) parent = pView->GetSafeHwnd();
    const HRESULT hr = InvokeOleVerb(nVerb, pView, nullptr, parent, lpRect);
    if (SUCCEEDED(hr)) {
        ClientItemState* state = GetClientItemState(this, true);
        if (state) state->activeVerb = nVerb;
        if (InPlaceObjectRef()) {
            InPlaceObjectRef()->Release();
            InPlaceObjectRef() = nullptr;
        }
        if (SUCCEEDED(m_lpObject->QueryInterface(IID_IOleInPlaceObject, reinterpret_cast<void**>(&InPlaceObjectRef())))) {
            m_retailTail.m_nItemState=3;
        }
        StatusRef() = OLE_RUNNING;
    }
}
void COleClientItem::Deactivate() {
    IOleInPlaceObject* object=nullptr;
    if(m_lpObject && SUCCEEDED(m_lpObject->QueryInterface(IID_IOleInPlaceObject,reinterpret_cast<void**>(&object))) && object) {
        m_scLast=object->InPlaceDeactivate();object->Release();
        if(SUCCEEDED(m_scLast)){m_retailTail.m_nItemState=1;return;}
    }
    COleClientItem::Close(OLECLOSE_SAVEIFDIRTY); // retail 0x249050
}
int COleClientItem::DoVerb(LONG nVerb, CView* pView, MSG* lpMsg) {
    try {
        impl__Activate_COleClientItem__QEAAXJPEAVCView__PEAUtagMSG___Z(this,nVerb,pView,lpMsg);
        return TRUE;
    } catch(CException* exception){exception->Delete();return FALSE;} // retail 0x26c510
}
HRESULT COleClientItem::InvokeOleVerb(LONG verb, CView* view, MSG* message, HWND parent, LPCRECT position) {
    auto& tail = m_retailTail;
    auto* previousView = std::exchange(tail.m_pView, view);
    const auto previousStatus = StatusRef();
    const bool hadFrame = tail.m_pInPlaceFrame != nullptr;
    const bool hadDocumentFrame = tail.m_pInPlaceDoc != nullptr;
    CRect bounds(0, 0, 0, 0);
    if (!position) {
        OnGetItemPosition(bounds);
        position = bounds;
    }
    const HRESULT result = m_lpObject->DoVerb(verb, message, COleClientItem::GetClientSite(), 0, parent, position);
    if (FAILED(result)) {
        tail.m_pView = previousView;
        if (!hadFrame) ReleaseFrameHook(tail.m_pInPlaceFrame);
        if (!hadDocumentFrame) ReleaseFrameHook(tail.m_pInPlaceDoc);
        StatusRef() = previousStatus;
    }
    return result;
}
BOOL COleClientItem::IsInPlaceActive() const {
    return static_cast<UINT>(m_retailTail.m_nItemState-3)<=1; // retail 0x26c711
}
OLE_STATUS COleClientItem::GetItemState() const {
    return StatusRef();
}
void COleClientItem::SetItemState(OLE_STATUS nNewState) {
    StatusRef() = nNewState;
}
void COleClientItem::Close(OLE_CLOSE dwCloseOption) {
    if(m_bClosing)return;
    m_bClosing=TRUE;
    m_scLast=m_lpObject->Close(dwCloseOption);
    if(m_bLocked){::OleLockRunning(m_lpObject,FALSE,TRUE);m_bLocked=FALSE;}
    if(m_retailTail.m_nItemState!=1) {
        if(m_retailTail.m_nItemState==4)openmfc::ole_dialog_abi::Call<34,void>(this,FALSE);
        if(m_retailTail.m_nItemState==3)openmfc::ole_dialog_abi::Call<40,void>(this);
        if(m_retailTail.m_nItemState!=1) {
            openmfc::ole_dialog_abi::Call<29,void>(this,4,DWORD(1));m_retailTail.m_nItemState=1;
        }
    }
    m_bClosing=FALSE; // retail 0x244630
}
void COleClientItem::Release(OLECLOSE dwCloseOption) {
    m_scLast=S_OK;
    if(m_lpViewObject) {
        DWORD aspect=0;IAdviseSink* sink=nullptr;
        m_lpViewObject->GetAdvise(&aspect,nullptr,&sink);
        if(sink)sink->Release();
        m_lpViewObject->SetAdvise(aspect,0,nullptr);
        m_lpViewObject->Release();m_lpViewObject=nullptr;
    }
    if(m_lpObject) {
        if(m_dwConnection){m_lpObject->Unadvise(m_dwConnection);m_dwConnection=0;}
        m_scLast=m_lpObject->Close(dwCloseOption);
        m_lpObject->Release();m_lpObject=nullptr;
    }
    if(m_lpStorage){m_lpStorage->Release();m_lpStorage=nullptr;}
    if(m_lpLockBytes){m_lpLockBytes->Release();m_lpLockBytes=nullptr;}
    if(LinkRef()){LinkRef()->Release();LinkRef()=nullptr;}
    if(InPlaceObjectRef()){InPlaceObjectRef()->Release();InPlaceObjectRef()=nullptr;}
    if(m_retailTail.m_pInPlaceFrame) {
        impl__InternalRelease_CCmdTarget__QEAAKXZ(m_retailTail.m_pInPlaceFrame);m_retailTail.m_pInPlaceFrame=nullptr;
        if(m_retailTail.m_pInPlaceDoc){impl__InternalRelease_CCmdTarget__QEAAKXZ(m_retailTail.m_pInPlaceDoc);m_retailTail.m_pInPlaceDoc=nullptr;}
    } // retail 0x244500
}
BOOL COleClientItem::Draw(CDC* pDC, LPCRECT lpBounds, DVASPECT nDrawAspect) {
    if (!m_lpObject || !pDC || !pDC->GetSafeHdc() || !lpBounds) return FALSE;
    return SUCCEEDED(OleDraw(m_lpObject, nDrawAspect, pDC->GetSafeHdc(), lpBounds));
}
BOOL COleClientItem::GetExtent(LPSIZE lpSize, DVASPECT nDrawAspect) {
    if (!m_lpObject || !lpSize) return FALSE;
    SIZEL sizel = {};
    HRESULT hr = m_lpObject->GetExtent(nDrawAspect, &sizel);
    if (FAILED(hr)) return FALSE;
    lpSize->cx = sizel.cx;
    lpSize->cy = sizel.cy;
    return TRUE;
}
BOOL COleClientItem::SetExtent(const CSize& size, DVASPECT nDrawAspect) {
    if (!m_lpObject) return FALSE;
    SIZEL sizel = { size.cx, size.cy };
    return SUCCEEDED(m_lpObject->SetExtent(nDrawAspect, &sizel));
}
void COleClientItem::GetClassID(CLSID* pClassID) {
    if (!pClassID) return;
    *pClassID = CLSID_NULL;
    if (m_lpObject) m_lpObject->GetUserClassID(pClassID);
}
void COleClientItem::CopyToClipboard(BOOL bIncludeLink) {
    (void)bIncludeLink;
    if (!m_lpObject) return;
    IDataObject* dataObject = nullptr;
    if (SUCCEEDED(m_lpObject->QueryInterface(IID_IDataObject, reinterpret_cast<void**>(&dataObject)))) {
        OleSetClipboard(dataObject);
        dataObject->Release();
    }
}
void COleClientItem::OnChange(OLE_NOTIFICATION nCode, DWORD dwParam) {
    (void)dwParam;
    if(nCode==0 || nCode==1)openmfc::ole_dialog_abi::Call<27,void>(m_pDocument,TRUE); // retail 0x246540
}
void COleClientItem::OnActivate() {
    if(!m_bLocked){::OleLockRunning(m_lpObject,TRUE,FALSE);m_bLocked=TRUE;}
    if(m_retailTail.m_nItemState!=3) {
        openmfc::ole_dialog_abi::Call<29,void>(this,4,DWORD(3));m_retailTail.m_nItemState=3;
    } // retail 0x248700
}
void COleClientItem::OnDeactivate() {
    if(m_retailTail.m_nItemState!=1) {
        openmfc::ole_dialog_abi::Call<29,void>(this,4,DWORD(1));m_retailTail.m_nItemState=1;
    }
    auto detach=[](COleFrameHook*& holder) {
        auto* hook=holder;if(!hook)return;
        auto* frame=hook->m_pFrameWnd;
        if(frame && *reinterpret_cast<COleFrameHook**>(frame->m_retailMiddle.m_pNotifyHook)==hook){*reinterpret_cast<COleFrameHook**>(frame->m_retailMiddle.m_pNotifyHook)=nullptr;hook->m_pFrameWnd=nullptr;}
        impl__InternalRelease_CCmdTarget__QEAAKXZ(hook);holder=nullptr;
    };
    if(m_retailTail.m_pInPlaceFrame){detach(m_retailTail.m_pInPlaceFrame);detach(m_retailTail.m_pInPlaceDoc);}
    m_retailTail.m_pView=nullptr; // retail 0x248d70
}
void COleClientItem::OnGetItemPosition(CRect& rPosition) {
    (void)rPosition; // NOT-A-STUB: retail base is the bare return at RVA 0x27d0.
}
BOOL COleClientItem::OnChangeItemPosition(const CRect& rectPos) {
    if(m_retailTail.m_nItemState!=3 && m_retailTail.m_nItemState!=4)return FALSE;
    RECT clip={},intersection={};openmfc::ole_dialog_abi::Call<36,void>(this,&clip);
    ::IntersectRect(&intersection,&clip,reinterpret_cast<const RECT*>(&rectPos));
    if(::IsRectEmpty(&intersection))return FALSE;
    return impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(this,reinterpret_cast<const RECT*>(&rectPos),&clip); // retail 0x248e60
}
void COleClientItem::OnDiscardUndoState() {
    // NOT-A-STUB: retail base is the bare return at RVA 0x27d0.
}
void COleClientItem::SetControlSite(COleControlSite* pSite) {
    ControlSiteRef() = pSite;
}
COleControlSite* COleClientItem::GetControlSite() const {
    return ControlSiteRef();
}
void COleClientItem::Serialize(CArchive& ar) {
    CDocItem::Serialize(ar);
    if(ar.IsStoring()) {
        ar<<DWORD(0x100)<<m_dwItemNumber;
        DWORD aspect=0;IAdviseSink* sink=nullptr;
        m_lpViewObject->GetAdvise(&aspect,nullptr,&sink);
        if(sink)sink->Release();
        ar<<aspect<<WORD(m_bMoniker)<<m_nDrawAspect;
        openmfc::ole_dialog_abi::Call<56,void>(this,&ar);
    } else {
        DWORD version=0,advise=0;WORD moniker=0;
        ar>>version;
        if(version!=0x100)AfxThrowArchiveException(1);
        ar>>m_dwItemNumber>>advise>>moniker>>m_nDrawAspect;
        openmfc::ole_dialog_abi::Call<55,void>(this,&ar);
        if(!openmfc::ole_dialog_abi::Call<51,BOOL>(this,S_OK))AfxThrowArchiveException(1);
        if(moniker) {
            auto* site=openmfc::ole_dialog_abi::Call<50,IOleClientSite*>(this);
            IMoniker* value=nullptr;
            if(site->GetMoniker(OLEGETMONIKER_FORCEASSIGN,OLEWHICHMK_OBJREL,&value)==S_OK && value)value->Release();
        }
        if(m_dwItemNumber>=ContainerDocRef()->m_dwNextItemNumber)ContainerDocRef()->m_dwNextItemNumber=m_dwItemNumber+1;
    } // retail 0x246170
}
void COleClientItem::AssertValid() const {
    ClientItemState* state = FindClientItemState(this);
    if (!state) {
        state = GetClientItemState(const_cast<COleClientItem*>(this), true);
    }
    if (state) state->item = const_cast<COleClientItem*>(this);

    if (StatusRef() != OLE_EMPTY && !m_lpObject && !LinkRef()) {
        const_cast<COleClientItem*>(this)->StatusRef() = OLE_EMPTY;
    }
}
void COleClientItem::OnShowItem() {
    auto* document=static_cast<COleDocument*>(m_pDocument);
    auto* view=m_retailTail.m_pView;
    if(!view) {
        void* pos=openmfc::ole_dialog_abi::Call<28,void*>(document);
        if(!pos)return;
        view=openmfc::ole_dialog_abi::Call<29,CView*>(document,&pos);
        if(!view)return;
    }
    auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(view);
    if(frame) {
        openmfc::ole_dialog_abi::Call<97,void>(frame,-1);
        openmfc::ole_dialog_abi::Call<107,void>(frame,TRUE);
        frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(frame);
        if(frame){openmfc::ole_dialog_abi::Call<97,void>(frame,-1);openmfc::ole_dialog_abi::Call<107,void>(frame,TRUE);}
    }
    if(!document->m_strPathName.IsEmpty())impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bUserCtrl=TRUE; // retail 0x246590
}
void COleClientItem::OnOpen() {
    if (StatusRef() < OLE_OPEN) {
        StatusRef() = OLE_OPEN;
    }
    m_retailTail.m_nItemState=3;
}
void COleClientItem::OnClose() {
    if (StatusRef() == OLE_OPEN || StatusRef() == OLE_RUNNING) {
        StatusRef() = OLE_LOADED;
    }
    m_retailTail.m_nItemState=1;
}
BOOL COleClientItem::OnShowControlBars(CFrameWnd* pFrameWnd, BOOL bShow) {
    if (!pFrameWnd) return FALSE;
    constexpr int hiddenForInPlace = 0x04;
    BOOL changed = FALSE;
    auto* node = openmfc::detail::frame::ControlBars(pFrameWnd).m_pNodeHead;
    while (node) {
        auto* bar = static_cast<CControlBar*>(node->data);
        node = node->pNext;
        if (!bar || !(bar->GetBarStyle() & CBRS_HIDE_INPLACE)) continue;
        if (bShow) {
            if (!(bar->m_nStateFlags & hiddenForInPlace)) continue;
            bar->m_nStateFlags &= ~hiddenForInPlace;
        } else {
            if (!bar->IsVisible()) continue;
            bar->m_nStateFlags |= hiddenForInPlace;
        }
        pFrameWnd->ShowControlBar(bar, bShow, TRUE);
        changed = TRUE;
    }
    return changed;
}
HGLOBAL COleClientItem::GetIconicMetafile() {
    // Retail 0x246850 first takes ownership of an unshared IDataObject medium.
    IDataObject* data=nullptr;
    if(!m_lpObject || FAILED(m_lpObject->QueryInterface(IID_IDataObject,reinterpret_cast<void**>(&data))) || !data)return nullptr;
    FORMATETC format={CF_METAFILEPICT,nullptr,DVASPECT_ICON,-1,TYMED_MFPICT};STGMEDIUM medium{};
    HRESULT status=data->GetData(&format,&medium);data->Release();
    if(status==S_OK) {
        if(medium.pUnkForRelease){::ReleaseStgMedium(&medium);return nullptr;}
        return medium.hMetaFilePict;
    }
    CLSID clsid;if(m_lpObject->GetUserClassID(&clsid)!=S_OK)return nullptr;
    HGLOBAL icon=nullptr;bool haveLabel=false;
    if(m_retailTail.m_nItemType==1) {
        IOleLink* link=nullptr;
        if(SUCCEEDED(m_lpObject->QueryInterface(IID_IOleLink,reinterpret_cast<void**>(&link))) && link) {
            LPOLESTR source=nullptr;link->GetSourceDisplayName(&source);
            CString label;
            if(source){wchar_t title[MAX_PATH]={};impl__AfxGetFileTitle__YAIPEB_WPEA_WI_Z(source,title,MAX_PATH);label=title;::CoTaskMemFree(source);}
            link->Release();
            haveLabel=!label.IsEmpty();
            if(haveLabel)icon=::OleGetIconOfClass(clsid,const_cast<LPWSTR>(static_cast<LPCWSTR>(label)),FALSE);
        }
    }
    if(!haveLabel)icon=::OleGetIconOfClass(clsid,nullptr,TRUE);
    if(icon)COleClientItem::SetIconicMetafile(icon);
    return icon;
}
BOOL COleClientItem::SetIconicMetafile(HGLOBAL hMetaPict) {
    // Retail 0x246760: establish the icon cache even when no metafile is supplied.
    IOleCache* cache=nullptr;
    if(!m_lpObject || FAILED(m_lpObject->QueryInterface(IID_IOleCache,reinterpret_cast<void**>(&cache))) || !cache)return FALSE;
    FORMATETC format={CF_METAFILEPICT,nullptr,DVASPECT_ICON,-1,TYMED_MFPICT};DWORD cookie=0;
    HRESULT result=cache->Cache(&format,ADVF_NODATA|ADVF_PRIMEFIRST|ADVF_ONLYONCE,&cookie);
    if(SUCCEEDED(result) && hMetaPict) {
        STGMEDIUM medium{};medium.tymed=TYMED_MFPICT;medium.hMetaFilePict=hMetaPict;
        result=cache->SetData(&format,&medium,FALSE);
    }
    cache->Release();return SUCCEEDED(result);
}
HGLOBAL COleClientItem::GetMetaFile() {
    ClientItemState* state = FindClientItemState(this);
    if (state && state->contentMetafile) return DuplicateGlobalMemory(state->contentMetafile);
    if (!m_lpObject) return nullptr;
    IDataObject* data = nullptr;
    if (FAILED(m_lpObject->QueryInterface(IID_IDataObject, reinterpret_cast<void**>(&data))) || !data) return nullptr;
    FORMATETC fmt = {};
    fmt.cfFormat = CF_METAFILEPICT;
    fmt.dwAspect = DVASPECT_CONTENT;
    fmt.lindex = -1;
    fmt.tymed = TYMED_MFPICT;
    STGMEDIUM medium = {};
    HRESULT hr = data->GetData(&fmt, &medium);
    data->Release();
    if (FAILED(hr) || medium.tymed != TYMED_MFPICT) {
        ReleaseStgMedium(&medium);
        return nullptr;
    }
    HGLOBAL copy = DuplicateGlobalMemory(medium.hMetaFilePict);
    ReleaseStgMedium(&medium);
    return copy;
}
void COleClientItem::SetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) {
        state->hostName = lpszHost ? lpszHost : L"";
        state->hostObjectName = lpszHostObj ? lpszHostObj : L"";
    }

    if (m_lpObject) {
        m_lpObject->SetHostNames(lpszHost ? lpszHost : L"",
                                 lpszHostObj ? lpszHostObj : L"");
    }
}
BOOL COleClientItem::ConvertTo(REFCLSID clsidNew) {
    if (!m_lpObject) return FALSE;
    CLSID clsidOld = CLSID_NULL;
    if (FAILED(m_lpObject->GetUserClassID(&clsidOld))) return FALSE;
    return SUCCEEDED(CoTreatAsClass(clsidOld, clsidNew));
}
BOOL COleClientItem::ActivateAs(REFCLSID clsidNew, REFCLSID clsidOld) {
    return SUCCEEDED(CoTreatAsClass(clsidOld, clsidNew));
}
BOOL COleClientItem::Reload() {
    // Retail mfc140u RVA 0x24ab20.
    COleClientItem::Close(OLECLOSE_SAVEIFDIRTY);
    if(m_lpObject){m_lpObject->Release();m_lpObject=nullptr;}
    if(m_lpViewObject){m_lpViewObject->Release();m_lpViewObject=nullptr;}
    IUnknown* object=nullptr;
    HRESULT status=ClientOleLoadAllowed(this,nullptr,&object);
    m_lpObject=reinterpret_cast<IOleObject*>(object);
    return openmfc::ole_dialog_abi::Call<51,BOOL>(this,status);
}

BOOL COleClientItem::UpdateLink() {
    m_scLast=S_OK;
    if(m_lpObject->IsUpToDate()!=S_OK) {
        m_scLast=m_lpObject->Update();
        openmfc::ole_dialog_abi::Call<27,void>(m_pDocument,TRUE);
    }
    return m_scLast==S_OK; // retail 0x24af50
}
BOOL COleClientItem::IsLinkUpToDate() const {
    if (!m_lpObject) return TRUE;
    return m_lpObject->IsUpToDate() == S_OK;
}
BOOL COleClientItem::CanActivate() { return m_lpObject != nullptr; }
BOOL COleClientItem::IsOpen() const {
    return m_retailTail.m_nItemState==2; // afxole.inl openState
}
BOOL COleClientItem::IsRunning() const {
    return ::OleIsRunning(m_lpObject); // afxole.inl
}
HRESULT COleClientItem::EnumVerbs(IEnumOLEVERB** ppEnumOleVerb) {
    if (!ppEnumOleVerb) return E_POINTER;
    *ppEnumOleVerb = nullptr;
    if (!m_lpObject) return OLE_E_NOTRUNNING;
    CLSID clsid = CLSID_NULL;
    HRESULT hr = m_lpObject->GetUserClassID(&clsid);
    if (FAILED(hr)) return hr;
    return OleRegEnumVerbs(clsid, ppEnumOleVerb);
}
LONG COleClientItem::GetActiveVerb() const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), false);
    return state ? state->activeVerb : OLEIVERB_PRIMARY;
}
void COleClientItem::SetActiveVerb(LONG nVerb) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) state->activeVerb = nVerb;
}
BOOL COleClientItem::IsModified() const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), false);
    return state ? state->modified : FALSE;
}
void COleClientItem::SetModifiedFlag(BOOL bModified) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) state->modified = bModified;
}
void COleClientItem::AttachDataObject(COleDataObject& dataObject) const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), true);
    if (!state) return;

    if (state->attachedDataObject) {
        state->attachedDataObject->Release();
        state->attachedDataObject = nullptr;
    }

    state->attachedDataObject = dataObject.GetIDataObject(TRUE);
}
// ---- Wave 3 sibling thunks ----
// AfxThrowMemoryException() exists in this DLL only as its impl__ thunk, so it
// is called through that (see the briefing's rule on impl__-only entry points).
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

// ---- forward declarations for Wave 3 impl_ functions defined later below ----
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);

//=============================================================================
// Wave 3 — COleClientItem, decoded from the retail mfc140 exports.
//
// Retail COleClientItem member offsets, read out of the disassembly cited at
// each function below and cross-checked between them.  COleClientItem derives
// CDocItem : CCmdTarget : CObject; CCmdTarget keeps m_dwRef at +0x08 and
// m_pModuleState at +0x38 (the value every nested-interface METHOD_PROLOGUE
// loads), and CDocItem adds m_pDocument at +0x40:
//
//   +0x40  m_pDocument      COleDocument*   GetNewItemNumber       0x242d0a
//   +0x48  m_lpObject       IOleObject*     GetUserType            0x249385
//   +0x50  m_lpViewObject   IViewObject2*   Release                0x242b10
//   +0x58  item number      DWORD           GetItemStorageCompound 0x244118
//   +0x5c  m_nDrawAspect    DVASPECT        GetObjectDescriptorData 0x24589b
//   +0x60  m_scLast         SCODE           CheckGeneral           0x248904
//   +0x68  m_lpStorage      IStorage*       GetItemStorageFlat     0x243cf8
//   +0x70  m_lpLockBytes    ILockBytes*     GetItemStorageFlat     0x243cda
//   +0x78  advise cookie    DWORD           Release                0x242b96
//   +0x90  item state       int             OnActivateUI           0x246c30
//   +0x98  m_pView          CView*          OnScrollBy             0x246ea0
//   +0xa0  saved view style DWORD           OnActivateUI           0x246c6e
//   +0xa8  in-place frame   COleFrameHook*  OnSetMenu              0x2473c6
//   +0xb0  in-place docframe COleFrameHook* OnSetMenu              0x2473bb
//   +0xd8  XOleClientSite sub-object  (OnShowWindow 0x245e7c: lea -0xd8(%rcx))
//   +0xe0  XAdviseSink    sub-object  (OnSave       0x246046: lea -0xe0(%rcx))
//   +0xe8  XOleIPSite     sub-object  (OnUIActivate 0x248216: lea -0xe8(%rcx))
//
// OpenMFC's COleClientItem (include/openmfc/afxole.h) declares its public
// members in a different order and at different offsets from retail. The
// retail-only item number, storage pointers, view/frame state, and interface
// part offsets are recorded in RetailCOleClientItemLayout and the public tail
// overlay; fields that cannot safely overlay the compact public members are
// represented in the pThis-keyed ClientItemState. The archive's internal
// storage/buffer state and the nested COM interface maps are still unavailable,
// so methods depending on those facilities remain documented stubs.
//
// The COleClientItem primary vftable is at .rdata rva 0x329c48.  It was located
// by searching the image for the address of OnActivateUI (0x246bc0), which the
// disassembly of XOleIPSite::OnUIActivate shows sits at vftable byte 0x138.
// Slots referenced below.  The names marked (map) are the RVA symbol map's own
// names for those addresses; the ones marked (call site) have no RVA of their
// own — the linker folded their bodies — and are identified by the caller that
// uses that slot, named in brackets:
//   0x0e8 OnChange             0x244b40  (map)
//   0x0f0 OnGetItemPosition    0x002820  (call site: XOleIPSite::
//                                         GetWindowContext fills lprcPosRect)
//   0x100 OnDiscardUndoState   0x002820  (call site: XOleIPSite::
//                                         DiscardUndoState)
//   0x108 OnDeactivateAndUndo  0x2472b0  (map)
//   0x110 OnDeactivateUI       0x246f10  (map)
//   0x120 OnGetClipRect        0x244b70  (call site: XOleIPSite::
//                                         GetWindowContext fills lprcClipRect)
//   0x128 CanActivate          0x246a40  (map)
//   0x130 OnActivate           0x246b60  (map)
//   0x138 OnActivateUI         0x246bc0  (map)
//   0x140 OnDeactivate         0x2471d0  (map)
//   0x148 OnGetWindowContext   0x246dd0  (map)
//   0x150 OnChangeItemPosition 0x2472c0  (map)
//   0x158 OnInsertMenus        0x247360  (map)
//   0x160 OnSetMenu            0x2473b0  (map)
//   0x168 OnRemoveMenus        0x247470  (map)
//   0x170 OnUpdateFrameTitle   0x007260  (call site: COleFrameHook::
//                                         OnUpdateFrameTitle, 0x246790)
//   0x190 GetClientSite        0x248790  (map)
//   0x1a0 CheckGeneral         0x248900  (map)
//   0x1a8 OnDataChange         0x002820  (call site: XAdviseSink::OnDataChange)
//   0x1b8 ReadItem             0x244680  (map)
// 0x002820 is a one-instruction body (`ret`) and 0x007260 a two-instruction one
// (`xor %eax,%eax; ret`); both are identical-code-folded, and the RVA map names
// them after whichever symbol won the fold (CRichEditDoc::UpdateModifiedFlag
// and COleControl::XOleObject::Update), so those names carry no meaning here.
//
// GUIDs referenced by address in the disassembly, read out of .rdata:
//   0x2d79d8 IID_IPersistStorage   0x2d7a08 IID_IDataObject
//   0x2d7aa8 IID_IOleCache         0x2d7b08 IID_IOleLink
//   0x2d7b58 IID_IOleInPlaceObject
//
// Retail's OLE_NOTIFICATION codes, as passed to OnChange by the functions
// below, are OLE_CHANGED=0, OLE_SAVED=1, OLE_CLOSED=2, OLE_RENAMED=3,
// OLE_CHANGED_STATE=4.  OpenMFC's afxole.h defines OLE_CHANGED as 5 and has no
// macro at all for the other four, so the numeric codes are written out
// literally below rather than through those macros.
//
// Retail routes the HRESULT of most of these calls through the protected
// virtual CheckGeneral (vftable byte 0x1a0, 0x248900), whose whole body is
//     m_scLast = 0; if (sc) { m_scLast = sc; if (sc < 0) AfxThrowOleException(sc); }
// OpenMFC's CheckGeneral thunk (above in this file) instead writes the SCODE
// into StatusRef(), which is the item state, not m_scLast — calling it would
// corrupt the item state, so the throw-on-failure half is reproduced inline
// where retail calls it, and that deviation is noted at each site.
//=============================================================================

// The retail-only fields that do not collide with OpenMFC's existing public
// members overlay its former tail padding. The object-size assertion is portable;
// the client-item tail-offset assertions are compiled only outside the GNU ABI
// build, where clang-cl is authoritative for the retail layout.
static_assert(sizeof(COleClientItem) == 0xf0, "COleClientItem size remains 0xf0");
#ifndef __GNUC__
#define ASSERT_CLIENTITEM_TAIL(member, offset) \
    static_assert(offsetof(COleClientItem, m_retailTail) + \
                      offsetof(COleClientItem::RetailTailStorage, member) == (offset), \
                  "COleClientItem::RetailTailStorage::" #member)
static_assert(offsetof(COleClientItem, m_retailTail) == 0x90,
              "COleClientItem retail tail begins at +0x90");
ASSERT_CLIENTITEM_TAIL(m_nItemState, 0x90);
ASSERT_CLIENTITEM_TAIL(m_nItemType, 0x94);
ASSERT_CLIENTITEM_TAIL(m_pView, 0x98);
ASSERT_CLIENTITEM_TAIL(m_dwContainerStyle, 0xa0);
ASSERT_CLIENTITEM_TAIL(m_reserved_a4, 0xa4);
ASSERT_CLIENTITEM_TAIL(m_pInPlaceFrame, 0xa8);
ASSERT_CLIENTITEM_TAIL(m_pInPlaceDoc, 0xb0);
ASSERT_CLIENTITEM_TAIL(m_hWndServer, 0xb8);
ASSERT_CLIENTITEM_TAIL(m_dwFrameMenuBarVisibility, 0xc0);
ASSERT_CLIENTITEM_TAIL(m_reserved_c4, 0xc4);
ASSERT_CLIENTITEM_TAIL(m_ClassesAllowedInStorage, 0xc8);
ASSERT_CLIENTITEM_TAIL(m_nClassesAllowedInStorage, 0xd0);
ASSERT_CLIENTITEM_TAIL(m_reserved_d4, 0xd4);
ASSERT_CLIENTITEM_TAIL(m_xOleClientSite, 0xd8);
ASSERT_CLIENTITEM_TAIL(m_xAdviseSink, 0xe0);
ASSERT_CLIENTITEM_TAIL(m_xOleIPSite, 0xe8);
#undef ASSERT_CLIENTITEM_TAIL
#endif

#define ASSERT_DOCUMENT_TAIL(member, offset) static_assert(offsetof(COleDocument,member)==offset,"retail OLE document member")
ASSERT_DOCUMENT_TAIL(m_lpRootStg,0x1c8);
ASSERT_DOCUMENT_TAIL(m_bSameAsLoad,0x1d0);
ASSERT_DOCUMENT_TAIL(m_bRemember,0x1d4);
ASSERT_DOCUMENT_TAIL(m_strStorageName,0x1d8);
ASSERT_DOCUMENT_TAIL(m_ptd,0x1e0);
#undef ASSERT_DOCUMENT_TAIL

// Symbol: ?GetItemStorageCompound@COleClientItem@@QEAAXXZ
// Retail RVA 0x245aa0: initialize the document, then create its named child storage.
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    auto* document=static_cast<COleDocument*>(pThis->m_pDocument);
    if(!document) { AfxThrowInvalidArgException();return; }
    if(!document->m_lpRootStg) {
        document->m_bEmbedded=FALSE;
        if(!openmfc::ole_dialog_abi::Call<32,BOOL>(document)) { AfxThrowMemoryException();return; }
    }
    wchar_t name[21];::swprintf_s(name,21,L"Embedding %lu",pThis->m_dwItemNumber);
    IStorage* storage=nullptr;
    HRESULT result=document->m_lpRootStg->CreateStorage(name,0x11012,0,0,&storage);
    if(result!=S_OK) { AfxThrowOleException(result);return; }
    pThis->m_lpStorage=storage;
}

// Symbol: ?GetItemStorageFlat@COleClientItem@@QEAAXXZ
// Retail entry: RVA 0x2456b0 (mfc140u). CreateILockBytesOnHGlobal(NULL, TRUE)
// writes item+0x70; StgCreateDocfileOnILockBytes then creates item+0x68 with
// flags 0x1012 (STGM_READWRITE|STGM_SHARE_EXCLUSIVE|STGM_CREATE). On the first
// failure retail throws the OLE exception; on the second it releases and clears
// the lock-bytes pointer before throwing. The state table owns these COM refs.
// Deviation: null this/missing side-state are guarded and return, rather than
// retail's unchecked writes, because the local object does not hold these refs.
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    ClientItemState* state = GetClientItemState(pThis, true);
    if (!state) return;

    ILockBytes* lockBytes = nullptr;
    HRESULT hr = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &lockBytes);
    if (FAILED(hr)) {
        AfxThrowOleException(hr);
        return;
    }
    state->lockBytes() = lockBytes;

    IStorage* storage = nullptr;
    hr = ::StgCreateDocfileOnILockBytes(
        lockBytes, STGM_READWRITE | STGM_SHARE_EXCLUSIVE | STGM_CREATE,
        0, &storage);
    if (FAILED(hr)) {
        lockBytes->Release();
        state->lockBytes() = nullptr;
        AfxThrowOleException(hr);
        return;
    }
    state->storage() = storage;
}

// Symbol: ?GetLinkSourceData@COleClientItem@@IEAAHPEAUtagSTGMEDIUM@@@Z
// Retail entry: RVA 0x2471f0 (mfc140u). Retail obtains an IOleLink source
// moniker, or asks GetClientSite()->GetMoniker when the object is not linked;
// it serializes the moniker and object's CLSID into an IStream and returns it
// in a TYMED_ISTREAM medium. The non-link case depends on the implementation
// of GetMoniker on the client site.
extern "C" int MS_ABI impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!pThis || !lpMedium) return FALSE;

    LPMONIKER pmk = nullptr;
    IOleLink* pLink = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&pLink));
    }
    if (pLink) {
        HRESULT hrMk = pLink->GetSourceMoniker(&pmk);
        pLink->Release();
        if (FAILED(hrMk)) return FALSE;
    } else {
        IOleClientSite* pSite =
            impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(pThis);
        if (!pSite) return FALSE;
        if (FAILED(pSite->GetMoniker(OLEGETMONIKER_TEMPFORUSER,
                                     OLEWHICHMK_OBJFULL, &pmk))) {
            return FALSE;
        }
    }
    if (!pmk) return FALSE;

    LPSTREAM pStream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &pStream)) || !pStream) {
        pmk->Release();
        impl__AfxThrowMemoryException__YAXXZ();
        return FALSE;
    }
    HRESULT hr = OleSaveToStream(pmk, pStream);
    pmk->Release();
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    CLSID clsid = CLSID_NULL;
    hr = pThis->m_lpObject ? pThis->m_lpObject->GetUserClassID(&clsid) : E_UNEXPECTED;
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    hr = WriteClassStm(pStream, clsid);
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    lpMedium->tymed = TYMED_ISTREAM;
    lpMedium->pstm = pStream;
    lpMedium->pUnkForRelease = nullptr;
    return TRUE;
}

// Symbol: ?GetLinkUpdateOptions@COleClientItem@@QEAA?AW4tagOLEUPDATE@@XZ
// COleClientItem::GetLinkUpdateOptions() — transcribed from retail 0x249690:
//     DWORD dwUpdateOpt;                       // uninitialised stack slot
//     IOleLink* pLink = QI(m_lpObject, IID_IOleLink);       // 0x2496a9
//     HRESULT hr = pLink->GetUpdateOptions(&dwUpdateOpt);   // vtbl 0x20
//     pLink->Release();                                     // vtbl 0x10
//     CheckGeneral(hr);                                     // vftable 0x1a0
//     return dwUpdateOpt;                                   // 0x2496f1
// The generated signature for this thunk was wrong (eight parameters from a
// bad demangle); the real one is (this) returning the OLEUPDATE enum in eax.
// Two deviations, both because retail cannot be reproduced safely here:
//  * retail never null-checks the QueryInterface result and faults when the
//    object is not a link; this returns the default instead;
//  * retail's CheckGeneral throws on a negative SCODE — reproduced inline,
//    because OpenMFC's CheckGeneral would also overwrite StatusRef() (see the
//    block comment above).
extern "C" int MS_ABI impl__GetLinkUpdateOptions_COleClientItem__QEAA_AW4tagOLEUPDATE__XZ(
        COleClientItem* pThis) {
    DWORD dwUpdateOpt = OLEUPDATE_ALWAYS;
    if (!pThis) return static_cast<int>(dwUpdateOpt);

    IOleLink* pLink = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&pLink));
    }
    if (!pLink) return static_cast<int>(dwUpdateOpt);

    HRESULT hr = pLink->GetUpdateOptions(&dwUpdateOpt);
    pLink->Release();
    if (FAILED(hr)) AfxThrowOleException(hr);
    return static_cast<int>(dwUpdateOpt);
}

// Symbol: ?GetNewItemNumber@COleClientItem@@QEAAKXZ
// Retail starts at the document's next number and skips numbers already in use.
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem* item) {
    auto* document=static_cast<COleDocument*>(item->m_pDocument);
    DWORD candidate=document->m_dwNextItemNumber;
    for(;;++candidate) {
        POSITION pos=reinterpret_cast<POSITION>(openmfc::ole_dialog_abi::Call<71,void*>(document));
        bool used=false;
        while(auto* other=document->GetNextClientItem(pos))if(other->m_dwItemNumber==candidate){used=true;break;}
        if(!used){document->m_dwNextItemNumber=candidate+1;return candidate;}
    } // retail 0x244700
}

// Symbol: ?GetObjectDescriptorData@COleClientItem@@IEAAXPEAUtagPOINT@@PEAUtagSIZE@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, POINT* lpOffset, SIZE* lpSize, STGMEDIUM* lpMedium) {
    POINT offset={};SIZE size={};
    HDC screen=::GetDC(nullptr);
    auto convert=[&](LONG& x,LONG& y) {x=::MulDiv(x,2540,::GetDeviceCaps(screen,LOGPIXELSX));y=::MulDiv(y,2540,::GetDeviceCaps(screen,LOGPIXELSY));};
    if(lpOffset){offset=*lpOffset;convert(offset.x,offset.y);}
    if(lpSize){size=*lpSize;convert(size.cx,size.cy);}
    ::ReleaseDC(nullptr,screen);
    ::InterlockedIncrement(&pThis->m_dwRef);
    CString source=static_cast<CDocument*>(pThis->m_pDocument)->m_strPathName;
    HGLOBAL descriptor=openmfc::detail::CreateOleObjectDescriptor(pThis->m_lpObject,source,pThis->m_nDrawAspect,offset,&size);
    ::InterlockedDecrement(&pThis->m_dwRef); // retail 0x247447 does not dispatch FinalRelease
    if(!descriptor)AfxThrowMemoryException();
    lpMedium->tymed=TYMED_HGLOBAL;lpMedium->hGlobal=descriptor;lpMedium->pUnkForRelease=nullptr; // 0x2473a0
}

// Symbol: ?GetPrintDeviceInfo@COleClientItem@@IEAAHPEAPEAUIOleCache@@PEAPEAUtagDVTARGETDEVICE@@PEAK@Z
// COleClientItem::GetPrintDeviceInfo(IOleCache**, DVTARGETDEVICE**, DWORD*) —
// transcribed from retail 0x245100:
//     *ppOleCache = NULL; *pptd = NULL;                      // 0x24510a
//     IOleCache* pCache = QI(m_lpObject, IID_IOleCache);     // 0x245122
//     if (pCache == NULL) return FALSE;                      // 0x2451b8
//     IEnumSTATDATA* pEnum;
//     if (FAILED(pCache->EnumCache(&pEnum)) || pEnum == NULL) // vtbl 0x28
//         { pCache->Release(); return FALSE; }
//     STATDATA sd;
//     while (pEnum->Next(1, &sd, NULL) == S_OK) {             // vtbl 0x18
//         if (sd.formatetc.ptd != NULL) {                     // 0x245164
//             if (pdwConnection) *pdwConnection = sd.dwConnection; // 0x2451c9
//             *pptd = sd.formatetc.ptd;                       // 0x2451d7
//             pEnum->Release();
//             *ppOleCache = pCache;   // kept alive, handed to the caller
//             return TRUE;                                    // 0x2451e7
//         }
//     }
//     pEnum->Release(); pCache->Release(); return FALSE;      // 0x245193
// i.e. it finds the first cache entry that carries a target device and hands
// the caller that DVTARGETDEVICE, its advise connection, and a still-referenced
// IOleCache.  Deviations: retail leaks the IAdviseSink that IEnumSTATDATA::Next
// AddRefs into every STATDATA it returns; this body releases those references,
// changing sink lifetime/refcount behavior (which a sink can observe). Also,
// `pThis`, `m_lpObject`, `ppOleCache` and `pptd`
// are null-checked here, where retail dereferences all four unchecked.
extern "C" int MS_ABI impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(
        COleClientItem* pThis, IOleCache** ppOleCache, DVTARGETDEVICE** pptd,
        unsigned long* pdwConnection) {
    if (!ppOleCache || !pptd) return FALSE;
    *ppOleCache = nullptr;
    *pptd = nullptr;
    if (!pThis || !pThis->m_lpObject) return FALSE;

    IOleCache* pCache = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(IID_IOleCache,
                                                 reinterpret_cast<void**>(&pCache))) ||
        !pCache) {
        return FALSE;
    }

    IEnumSTATDATA* pEnum = nullptr;
    if (FAILED(pCache->EnumCache(&pEnum)) || !pEnum) {
        pCache->Release();
        return FALSE;
    }

    STATDATA sd;
    memset(&sd, 0, sizeof(sd));
    while (pEnum->Next(1, &sd, nullptr) == S_OK) {
        if (sd.formatetc.ptd != nullptr) {
            if (pdwConnection) *pdwConnection = sd.dwConnection;
            *pptd = sd.formatetc.ptd;
            if (sd.pAdvSink) sd.pAdvSink->Release();
            pEnum->Release();
            *ppOleCache = pCache;
            return TRUE;
        }
        if (sd.pAdvSink) sd.pAdvSink->Release();
        memset(&sd, 0, sizeof(sd));
    }
    pEnum->Release();
    pCache->Release();
    return FALSE;
}

// Symbol: ?GetUserType@COleClientItem@@QEAAXW4tagUSERCLASSTYPE@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
// COleClientItem::GetUserType(USERCLASSTYPE, CString&).  This wide-string
// overload has no RVA in the map (the retail DLL on this host is the ANSI
// mfc140.dll), but its ANSI twin
// ?GetUserType@COleClientItem@@QEAAXW4tagUSERCLASSTYPE@@AEAV?$CStringT@D...@Z
// is at 0x249370 and is the same code:
//     LPOLESTR pszUserType;   // stack slot, NOT pre-initialised by retail
//     HRESULT hr = m_lpObject->GetUserType(nUserClassType, &pszUserType);
//                                                          // vtbl 0x80
//     CheckGeneral(hr);                                    // vftable 0x1a0
//     rString = pszUserType;                               // 0x2493be
//     CoTaskMemFree(pszUserType);                          // 0x2493c8
// The generated signature was wrong (eight parameters from a bad demangle);
// the real one is (this, USERCLASSTYPE, CString&).
// Deviations:
//  * CheckGeneral (0x248900) throws when the SCODE is negative, so retail's
//    assignment and free are reached only when hr >= 0; that throw is
//    reproduced inline here for the reason given in the block comment above,
//    but this frees the string first, where retail (which never gets there)
//    would leak it;
//  * retail assigns and frees whatever the callee left in the uninitialised
//    slot even for a non-negative-but-non-S_OK hr; here the pointer starts
//    NULL and both steps are skipped while it is still NULL;
//  * the m_lpObject null guard is added — retail dereferences it unchecked.
extern "C" void MS_ABI impl__GetUserType_COleClientItem__QEAAXW4tagUSERCLASSTYPE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        COleClientItem* pThis, int nUserClassType, CString& rString) {
    if (!pThis || !pThis->m_lpObject) return;

    LPOLESTR pszUserType = nullptr;
    HRESULT hr = pThis->m_lpObject->GetUserType(static_cast<DWORD>(nUserClassType),
                                                &pszUserType);
    if (FAILED(hr)) {
        if (pszUserType) CoTaskMemFree(pszUserType);
        AfxThrowOleException(hr);
        return;
    }
    if (pszUserType) {
        rString = pszUserType;
        CoTaskMemFree(pszUserType);
    }
}

// Symbol: ?OnActivateUI@COleClientItem@@UEAAXXZ
// Retail mfc140u RVA 0x248760.
extern "C" void MS_ABI impl__OnActivateUI_COleClientItem__UEAAXXZ(COleClientItem* item) {
    auto& state=item->m_retailTail;
    CFrameWnd* main=nullptr;CFrameWnd* document=nullptr;
    if(openmfc::ole_dialog_abi::Call<41,BOOL>(item,&main,&document,static_cast<OLEINPLACEFRAMEINFO*>(nullptr))) {
        state.m_dwFrameMenuBarVisibility=openmfc::ole_dialog_abi::Call<100,DWORD>(main);
        openmfc::ole_dialog_abi::Call<99,void>(main,DWORD(1));
    }
    if(state.m_nItemState!=4)openmfc::ole_dialog_abi::Call<29,void>(item,4,4);
    state.m_nItemState=4;
    state.m_dwContainerStyle=static_cast<DWORD>(::GetWindowLongW(state.m_pView->m_hWnd,GWL_STYLE));
    CWnd::ModifyStyle(state.m_pView->m_hWnd,0,WS_CLIPCHILDREN,0);
    IOleInPlaceObject* object=nullptr;HWND server=nullptr;
    item->m_lpObject->QueryInterface(IID_IOleInPlaceObject,reinterpret_cast<void**>(&object));
    if(object) { if(object->GetWindow(&server)!=S_OK)server=nullptr;object->Release(); }
    state.m_hWndServer=server;
    if(state.m_pInPlaceFrame)*reinterpret_cast<COleFrameHook**>(state.m_pInPlaceFrame->m_pFrameWnd->m_retailMiddle.m_pNotifyHook)=state.m_pInPlaceFrame;
    if(state.m_pInPlaceDoc)*reinterpret_cast<COleFrameHook**>(state.m_pInPlaceDoc->m_pFrameWnd->m_retailMiddle.m_pNotifyHook)=state.m_pInPlaceDoc;
}

// Symbol: ?OnDataChange@COleClientItem@@MEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
// COleClientItem::OnDataChange(LPFORMATETC, LPSTGMEDIUM) — this symbol has no
// RVA of its own; slot 0x1a8 of the COleClientItem vftable (.rdata 0x329c48)
// points at 0x002820, whose whole body is `ret`.  The base implementation
// therefore does nothing with either argument, and derived classes override it;
// XAdviseSink::OnDataChange (0x245f70, below) is what calls it.  Transcribed
// exactly.  The generated signature was missing the `this` parameter.
extern "C" void MS_ABI impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpMedium) {
    (void)pThis; (void)lpFormatEtc; (void)lpMedium;
}

// Symbol: ?OnDeactivateAndUndo@COleClientItem@@MEAAXXZ
// COleClientItem::OnDeactivateAndUndo() — retail 0x2472b0 is a single
// instruction, `jmp 0x180247520`, and 0x247520 is
// ?DeactivateUI@COleClientItem@@QEAAXXZ.  So the whole body is a tail call to
// DeactivateUI().  Transcribed exactly, through OpenMFC's DeactivateUI thunk.
// (For reference, retail DeactivateUI is:
//      IOleInPlaceObject* p = QI(m_lpObject, IID_IOleInPlaceObject);
//      if (p) { m_scLast = p->UIDeactivate(); p->Release();
//               if (m_scLast >= 0) { if (state == 4) state = 3; return; } }
//      Close(OLECLOSE_SAVEIFDIRTY);
//  OpenMFC's DeactivateUI thunk is its own partial transcription of that.)
extern "C" void MS_ABI impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    impl__DeactivateUI_COleClientItem__QEAAXXZ(pThis);
}

// Symbol: ?OnDeactivateUI@COleClientItem@@UEAAXH@Z
// Retail mfc140u RVA 0x248ab0.
extern "C" void MS_ABI impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(COleClientItem* item, int) {
    auto& state=item->m_retailTail;
    if(state.m_nItemState!=3) {
        openmfc::ole_dialog_abi::Call<29,void>(item,4,3);state.m_nItemState=3;
    }
    if(state.m_pView && openmfc::ole_dialog_abi::Call<28,void*>(item->m_pDocument))
        CWnd::ModifyStyle(state.m_pView->m_hWnd,WS_CLIPCHILDREN,state.m_dwContainerStyle&WS_CLIPCHILDREN,0);
    CFrameWnd* main=nullptr;CFrameWnd* document=nullptr;
    if(openmfc::ole_dialog_abi::Call<41,BOOL>(item,&main,&document,static_cast<OLEINPLACEFRAMEINFO*>(nullptr))) {
        if(openmfc::ole_dialog_abi::Call<100,DWORD>(main)!=1)AfxThrowInvalidArgException();
        openmfc::ole_dialog_abi::Call<99,void>(main,state.m_dwFrameMenuBarVisibility);
        auto update=[](CFrameWnd* frame) {
            frame->m_retailTail.m_dwBorderFlags|=2;
            if(openmfc::ole_dialog_abi::Call<105,BOOL>(frame,3,static_cast<RECT*>(nullptr)))frame->m_retailTail.m_dwBorderFlags|=0xc;
        };
        update(main);if(document)update(document);
    }
    if(state.m_pInPlaceFrame) {
        auto* hook=state.m_pInPlaceFrame;auto* frame=hook->m_pFrameWnd;
        openmfc::ole_dialog_abi::Call<47,BOOL>(item,frame,TRUE);
        ::OleSetMenuDescriptor(nullptr,frame->m_hWnd,nullptr,nullptr,nullptr);
        if(state.m_pInPlaceDoc)::OleSetMenuDescriptor(nullptr,state.m_pInPlaceDoc->m_pFrameWnd->m_hWnd,nullptr,nullptr,nullptr);
        openmfc::ole_dialog_abi::Call<110,void>(frame,static_cast<HMENU>(nullptr));
        auto*& notify=*reinterpret_cast<COleFrameHook**>(frame->m_retailMiddle.m_pNotifyHook);
        if(notify==hook)notify=nullptr;
        if(state.m_pInPlaceDoc) {
            hook=state.m_pInPlaceDoc;frame=hook->m_pFrameWnd;
            openmfc::ole_dialog_abi::Call<47,BOOL>(item,frame,TRUE);
            auto*& other=*reinterpret_cast<COleFrameHook**>(frame->m_retailMiddle.m_pNotifyHook);
            if(other==hook)other=nullptr;
        }
    }
    state.m_hWndServer=nullptr;
    auto* thread=AfxGetThread();
    if(thread)if(auto* window=openmfc::ole_dialog_abi::Call<31,CWnd*>(thread)) {
        auto* top=impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(window);
        if(!top)AfxThrowInvalidArgException();
        if(::GetActiveWindow()==top->m_hWnd)::SetFocus(top->m_hWnd);
    }
}

// Symbol: ?OnGetClipboardData@COleClientItem@@UEAAPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
// COleClientItem::OnGetClipboardData(BOOL, LPPOINT, LPSIZE) — transcribed from
// retail 0x248960:
//     void* p = ??2@YAPEAX_K@Z(0x60);          // operator new, 0x002840
//     COleDataSource* pDataSource =
//         p ? ??0COleDataSource@@QEAA@XZ(p) : NULL;  // ctor at 0x252050
//     GetClipboardData(pDataSource, bIncludeLink, lpOffset, lpSize); // 0x248b10
//         // ?GetClipboardData@COleClientItem@@QEAAXPEAVCOleDataSource@@H
//         //  PEAUtagPOINT@@PEAUtagSIZE@@@Z, confirmed by RVA lookup
//     return pDataSource;                               // 0x2489b7
// The GetClipboardData call site is followed by a `nop` (0x2489b6), i.e. it
// sits inside a try region; the handler funclet was not decoded, so nothing is
// claimed about it here.  Deviations: retail tolerates a failed allocation and
// calls GetClipboardData with NULL, whereas OpenMFC's operator new throws
// instead of returning NULL.
extern "C" COleDataSource* MS_ABI impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, int bIncludeLink, POINT* lpOffset, SIZE* lpSize) {
    if (!pThis) return nullptr;
    COleDataSource* pDataSource = new COleDataSource();
    impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, pDataSource, bIncludeLink, lpOffset, lpSize);
    return pDataSource;
}

// Symbol: ?OnGetClipRect@COleClientItem@@MEAAXAEAVCRect@@@Z
// COleClientItem::OnGetClipRect(CRect&).  This symbol has no RVA in the map,
// but slot 0x120 of the COleClientItem vftable (.rdata 0x329c48) points at
// 0x244b70, and XOleIPSite::GetWindowContext (0x248341) calls exactly that
// slot to fill the caller's clip rectangle.  The body at 0x244b70 is three
// instructions:
//     mov 0x98(%rcx),%rcx      ; m_pView
//     mov 0x40(%rcx),%rcx      ; m_pView->m_hWnd
//     jmp *GetClientRect       ; GetClientRect(hWnd, &rClipRect)
// (the RVA map names 0x244b70 after COleDocObjectItem::OnGetItemPosition,
// which the linker folded with it; the name carries no meaning here.)
// Deviation: the retail m_pView pointer is now represented at +0x98 and is
// tried first. If it is unset, this implementation falls back to the item's
// control-site window and then its in-place object's window; with neither
// available it empties the rectangle instead of making retail's unchecked
// GetClientRect call.
extern "C" void MS_ABI impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(
        COleClientItem* pThis, CRect& rClipRect) {
    rClipRect.SetRectEmpty();
    if (!pThis) return;

    const auto* retail = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(pThis);
    HWND hWnd = retail->m_pView ? retail->m_pView->GetSafeHwnd() : nullptr;
    if (!hWnd && pThis->ControlSiteRef()) {
        CWnd* pSiteWnd = pThis->ControlSiteRef()->GetWindow();
        if (pSiteWnd) hWnd = pSiteWnd->GetSafeHwnd();
    }
    if (!hWnd && pThis->InPlaceObjectRef()) {
        if (FAILED(pThis->InPlaceObjectRef()->GetWindow(&hWnd))) hWnd = nullptr;
    }
    if (hWnd) ::GetClientRect(hWnd, static_cast<RECT*>(rClipRect));
}
void COleClientItem::OnGetClipRect(CRect& clip) {
    impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(this, clip);
}

// Symbol: ?OnGetWindowContext@COleClientItem@@MEAAHPEAPEAVCFrameWnd@@0PEAUtagOIFI@@@Z
extern "C" BOOL MS_ABI impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
    COleClientItem* item, CFrameWnd** mainFrame, CFrameWnd** docFrame, OLEINPLACEFRAMEINFO* info) {
    if (!mainFrame || !docFrame) return FALSE;
    CWnd* view = item ? item->m_retailTail.m_pView : nullptr;
    *mainFrame = view ? view->GetTopLevelFrame() : nullptr;
    *docFrame = nullptr;
    if (!*mainFrame) return FALSE;

    auto* parent = view->GetParentFrame();
    if (parent != *mainFrame) *docFrame = parent;
    if (info) {
        info->hwndFrame = (*mainFrame)->GetSafeHwnd();
        info->fMDIApp = *docFrame != nullptr;
        info->haccel = nullptr;
        info->cAccelEntries = 0;
    }
    return TRUE;
}
BOOL COleClientItem::OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, OLEINPLACEFRAMEINFO* info) {
    return impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
        this, frame, document, info);
}

// Symbol: ?OnInsertMenus@COleClientItem@@UEAAXPEAVCMenu@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" void MS_ABI impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z(
    COleClientItem* item, CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (item) item->COleClientItem::OnInsertMenus(shared, widths);
}

void COleClientItem::OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (!widths) return;
    widths->width[0] = widths->width[2] = widths->width[4] = 0;
    if (!shared || !shared->m_hMenu) return;
    COleClientItem::OnRemoveMenus(shared);
    auto source = GetOleMenuResource(ContainerDocRef(), false);
    if (!source) return;
    auto& menu = GetClientItemState(this, true)->mergedMenus[shared->m_hMenu];
    menu.source = std::move(source);
    impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(
        shared->m_hMenu, menu.source.get(), widths->width, 0, FALSE);
}

// Symbol: ?OnRemoveMenus@COleClientItem@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z(
    COleClientItem* item, CMenu* shared) {
    if (item) item->COleClientItem::OnRemoveMenus(shared);
}

void COleClientItem::OnRemoveMenus(CMenu* shared) {
    auto* state = GetClientItemState(this, false);
    if (!shared || !state) return;
    auto merge = state->mergedMenus.extract(shared->m_hMenu);
    if (merge.empty()) return;

    auto& menu = merge.mapped();
    if (menu.help) {
        for (int i = ::GetMenuItemCount(shared->m_hMenu) - 1; i >= 0; --i) {
            if (::GetSubMenu(shared->m_hMenu, i) == menu.help.get())
                ::RemoveMenu(shared->m_hMenu, i, MF_BYPOSITION);
        }
        menu.help.reset();
    }
    if (menu.source)
        impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(shared->m_hMenu, menu.source.get(), nullptr);
}

// Symbol: ?OnScrollBy@COleClientItem@@MEAAHVCSize@@@Z
// COleClientItem::OnScrollBy(CSize) — retail 0x246e90:
//     CSplitterWnd* pSplitter = CView::GetParentSplitter(m_pView, FALSE);
//                                                              // 0x246ea9
//     if (pSplitter != NULL)
//         return pSplitter->vftable[0x370](m_pView, sizeExtent, TRUE);
//                                                              // 0x246ec2
//     return m_pView->vftable[0x2e8](sizeExtent, TRUE);        // 0x246eeb
// i.e. it scrolls through the splitter when the view is in one and otherwise
// asks the view itself, in both cases with bDoScroll = TRUE. m_pView is now
// available in the checked retail tail overlay; the calls below use the local
// splitter/view thunks rather than retail's incompatible vtable byte offsets.
extern "C" int MS_ABI impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(
        COleClientItem* pThis, long long sizeExtent) {
    if (!pThis) return FALSE;
    const auto* retail = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(pThis);
    CView* pView = retail->m_pView;
    if (!pView) return FALSE;

    CSplitterWnd* pSplitter =
        impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(pView, FALSE);
    if (pSplitter) {
        return impl__DoScrollBy_CSplitterWnd__UEAAHPEAVCView__VCSize__H_Z(
            pSplitter, pView, sizeExtent, TRUE);
    }
    return impl__OnScrollBy_CView__UEAAHVCSize__H_Z(pView, sizeExtent, TRUE);
}

// Symbol: ?OnSetMenu@COleClientItem@@UEAAXPEAVCMenu@@PEAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z(
    COleClientItem* item, CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    if (item) item->COleClientItem::OnSetMenu(shared, descriptor, activeWindow);
}

void COleClientItem::OnSetMenu(CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    auto* hook = m_retailTail.m_pInPlaceFrame;
    if (!hook || !hook->m_pFrameWnd || !hook->m_pFrameWnd->m_hWnd) return;
    auto* frame = hook->m_pFrameWnd;
    auto* document = m_retailTail.m_pInPlaceDoc;
    auto& menus = hook->m_retailTail;
    const HMENU menu = shared ? shared->m_hMenu : nullptr;
    if (menu) {
        if (document && document->m_pFrameWnd != frame->GetActiveFrame()) return;
        m_retailTail.m_hWndServer = activeWindow;
        if (!std::exchange(menus.m_bSharedMenuInstalled, TRUE))
            menus.m_hOriginalMenu = ::GetMenu(frame->m_hWnd);
        frame->OnUpdateFrameMenu(menu);
    } else if (std::exchange(menus.m_bSharedMenuInstalled, FALSE)) {
        m_retailTail.m_hWndServer = nullptr;
        const HMENU original = std::exchange(menus.m_hOriginalMenu, nullptr);
        if (original) frame->OnUpdateFrameMenu(original);
        else {
            ::SetMenu(frame->m_hWnd, nullptr);
            ::DrawMenuBar(frame->m_hWnd);
        }
    }

    ::OleSetMenuDescriptor(descriptor, frame->m_hWnd, activeWindow, nullptr, nullptr);
    if (document && document->m_pFrameWnd && document->m_pFrameWnd->m_hWnd)
        ::OleSetMenuDescriptor(descriptor, document->m_pFrameWnd->m_hWnd, activeWindow, nullptr, nullptr);
}

// Symbol: ?OnUpdateFrameTitle@COleClientItem@@UEAAHXZ
// No separate RVA for this symbol is resolved in either export map. In the
// ANSI twin, the COleClientItem vftable slot 0x170 at RVA 0x329c48 (mfc140)
// points to the folded body at RVA 0x007260 (mfc140), `xor %eax,%eax; ret`;
// COleFrameHook::OnUpdateFrameTitle (entry RVA 0x246790 (mfc140)) confirms the
// slot. The base implementation is an unconditional FALSE. This exact
// constant-return body is retained as a stub under the campaign metric; no
// mfc140u address is inferred from the ANSI addresses.
extern "C" int MS_ABI impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ(
        COleClientItem* pThis) {
    (void)pThis;
    return FALSE;   // retail: xor %eax,%eax; ret
}

// Symbol: ?ReactivateAndUndo@COleClientItem@@QEAAHXZ
// Retail entry: RVA 0x247690 (mfc140.dll, ANSI twin; the --u symbol lookup did
// not resolve). Retail queries m_lpObject for IOleInPlaceObject, calls
// ReactivateAndUndo and releases it; a nonnegative HRESULT returns TRUE,
// otherwise the item closes with OLECLOSE_SAVEIFDIRTY and returns FALSE. The
// local body follows that behavior with null guards, but cannot store retail's
// m_scLast at item+0x60 because that field is absent from the OpenMFC class.
extern "C" int MS_ABI impl__ReactivateAndUndo_COleClientItem__QEAAHXZ(
        COleClientItem* pThis) {
    if (!pThis) return FALSE;

    IOleInPlaceObject* pInPlace = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleInPlaceObject,
                                          reinterpret_cast<void**>(&pInPlace));
    }
    if (pInPlace) {
        HRESULT hr = pInPlace->ReactivateAndUndo();
        pInPlace->Release();
        if (SUCCEEDED(hr)) return TRUE;
    }
    pThis->Close(OLECLOSE_SAVEIFDIRTY);
    return FALSE;
}

// Symbol: ?ReadItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
// COleClientItem::ReadItem(CArchive&) — transcribed from retail 0x244680, a
// four-instruction dispatcher:
//     if (m_pDocument->[doc+0x1c0] != 0)  // the document's compound-file
//                                         // flag: the branch picks the
//                                         // compound reader over the flat one
//         ReadItemCompound(ar);            // jmp 0x2441e0
//     else
//         ReadItemFlat(ar);                // jmp 0x243d50
// OpenMFC's COleDocument does declare m_bCompoundFile, so the dispatch itself
// is reproduced; both targets are still stubs (see immediately below), so the
// call is currently a no-op either way.
extern "C" void MS_ABI impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    if (pThis->ContainerDocRef() && pThis->ContainerDocRef()->m_bCompoundFile) {
        impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    } else {
        impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    }
}

// Symbol: ?ReadItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
// Retail mfc140u RVA 0x245bd0: storage ownership and load-policy dispatch.
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    // Retail 0x245bd0: flat archives are loaded, then converted to document storage.
    if(ar.m_bForceFlat) {
        impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis,ar);
        if(pThis->m_lpStorage){pThis->m_lpStorage->Release();pThis->m_lpStorage=nullptr;}
        if(pThis->m_lpLockBytes){pThis->m_lpLockBytes->Release();pThis->m_lpLockBytes=nullptr;}
        pThis->m_dwItemNumber=impl__GetNewItemNumber_COleClientItem__QEAAKXZ(pThis);
        impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(pThis);
        IPersistStorage* persist=nullptr;pThis->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist));
        HRESULT status=::OleSave(persist,pThis->m_lpStorage,FALSE);
        if(FAILED(status)){persist->Release();openmfc::ole_dialog_abi::Call<52,void>(pThis,status);}
        persist->SaveCompleted(pThis->m_lpStorage);persist->Release();return;
    }
    auto* document=static_cast<COleDocument*>(pThis->m_pDocument);
    wchar_t name[21];::swprintf_s(name,21,L"Embedding %lu",pThis->m_dwItemNumber);
    DWORD mode=(document->m_bSearchMode || document->m_bGetThumbnailMode || document->m_bPreviewHandlerMode)?0x12:0x10012;
    IStorage* storage=nullptr;
    HRESULT status=document->m_lpRootStg->OpenStorage(name,nullptr,mode,nullptr,0,&storage);
    if(status!=S_OK)status=document->m_lpRootStg->OpenStorage(name,nullptr,0x10,nullptr,0,&storage);
    if(status!=S_OK)AfxThrowOleException(status);
    pThis->m_lpStorage=storage;
    ClientLoadStorageObject(pThis);
}

// Symbol: ?ReadItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
// Retail mfc140u RVA 0x245730: storage ownership and load-policy dispatch.
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    // Retail 0x245730: DWORD length followed by a compound-file byte image.
    if(!ar.IsLoading())AfxThrowArchiveException(4,ar.m_strFileName);
    DWORD count=0;ar>>count;
    HGLOBAL memory=::GlobalAlloc(0x2002,count);
    if(!memory)AfxThrowMemoryException();
    void* bytes=::GlobalLock(memory);
    UINT read;
    try {read=ar.Read(bytes,count);}catch(...){::GlobalUnlock(memory);::GlobalFree(memory);throw;}
    ::GlobalUnlock(memory);
    if(read!=count){::GlobalFree(memory);AfxThrowArchiveException(3);}
    HRESULT status=::CreateILockBytesOnHGlobal(memory,TRUE,&pThis->m_lpLockBytes);
    if(status!=S_OK){::GlobalFree(memory);AfxThrowOleException(status);}
    status=::StgOpenStorageOnILockBytes(pThis->m_lpLockBytes,nullptr,0x12,nullptr,0,&pThis->m_lpStorage);
    if(status!=S_OK){pThis->m_lpLockBytes->Release();pThis->m_lpLockBytes=nullptr;AfxThrowOleException(status);}
    ClientLoadStorageObject(pThis);
}

// Symbol: ?Release@COleClientItem@@UEAAXW4tagOLECLOSE@@@Z
// Retail entry: RVA 0x242b00 (mfc140.dll, ANSI twin; the --u symbol lookup did
// not resolve). It clears m_scLast, tears down IViewObject advise state,
// unadvises and closes/releases m_lpObject, releases m_lpStorage and
// m_lpLockBytes, and releases its in-place frame hooks. OpenMFC also releases
// its cached link and in-place object.
extern "C" void MS_ABI impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z(
        COleClientItem* pThis, unsigned long dwCloseOption) {
    if (pThis) pThis->COleClientItem::Release(static_cast<OLECLOSE>(dwCloseOption));
}

//=============================================================================
// COleClientItem nested COM interface implementations — XOleClientSite,
// XAdviseSink, XOleIPSite.
//
// Retail disassemblies in this section show the nested interface subobjects at
// item+0xd8 (XOleClientSite), item+0xe0 (XAdviseSink), and item+0xe8
// (XOleIPSite); these offsets are from mfc140.dll (ANSI twin) where noted, not
// Unicode-image addresses. Many methods recover the owner by subtracting that
// subobject offset and establish module state; some methods (for example
// GetContainer and ContextSensitiveHelp) have no such prologue.
//
// The legacy vftable addresses 0x329b80 and 0x329e20 and associated body RVAs
// discussed below belong to mfc140.dll (ANSI twin), not mfc140u.dll.
//=============================================================================

// Symbol: ?CanInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x249d20 (mfc140u). After the module-state prologue it
// dispatches CanActivate through vtable byte offset 0x128, returning S_OK when
// true and S_FALSE otherwise.
extern "C" long MS_ABI impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    return item->CanActivate() ? S_OK : S_FALSE;
}

// Symbol: ?ContextSensitiveHelp@XOleIPSite@COleClientItem@@UEAAJH@Z
// COleClientItem::XOleIPSite::ContextSensitiveHelp(BOOL) — retail mfc140u 0x249cf0.
// This one has no module-state prologue; the whole body is:
//     COleFrameHook* pFrame = pThis->[item+0xa8];   // mov -0x40(%rcx),%rcx
//     if (pFrame == NULL) return E_UNEXPECTED;      // 0x8000ffff
//     return (pFrame + 0x80)->vftable[0x20](fEnterMode);
//         // a tail jump into the frame hook's own embedded interface,
//         // IOleWindow::ContextSensitiveHelp at slot 4
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* part, BOOL entering) {
    if (!part) return E_UNEXPECTED;
    auto* item = reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    auto* hook = item->m_retailTail.m_pInPlaceFrame;
    return hook ? hook->m_retailTail.m_xOleInPlaceFrame.ContextSensitiveHelp(entering)
                : E_UNEXPECTED;
}

// Symbol: ?DeactivateAndUndo@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x24a210 (mfc140u). It dispatches the item's
// OnDeactivateAndUndo virtual at vtable byte offset 0x108, then returns S_OK.
// The +0xe8 owner offset is represented; the local OnDeactivateAndUndo thunk
// is called, omitting retail's unavailable module-state prologue.
extern "C" long MS_ABI impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(item);
    return S_OK;
}

// Symbol: ?DiscardUndoState@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x24a1b0 (mfc140u). It dispatches OnDiscardUndoState at
// vtable byte offset 0x100 and then returns S_OK. The +0xe8 owner offset is
// represented and the local callback thunk is used; retail module-state setup
// is omitted and this raw part has no installed interface vtable.
extern "C" long MS_ABI impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDiscardUndoState_COleClientItem__MEAAXXZ(item);
    return S_OK;
}

// Symbol: ?GetContainer@XOleClientSite@COleClientItem@@UEAAJPEAPEAUIOleContainer@@@Z
// The document's GetContainer returns an owned reference for the caller.
extern "C" long MS_ABI impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(
    void* part, IOleContainer** container) {
    if (!container) return E_POINTER;
    *container = nullptr;
    if (!part) return E_UNEXPECTED;
    const auto* item = reinterpret_cast<const COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    auto* document = static_cast<COleDocument*>(item->m_pDocument);
    if (!document) return E_UNEXPECTED;
    *container = document->GetContainer();
    return *container ? S_OK : E_NOINTERFACE;
}

// Symbol: ?GetMoniker@XOleClientSite@COleClientItem@@UEAAJKKPEAPEAUIMoniker@@@Z
// Retail composes the document moniker with an item moniker for its full name.
extern "C" long MS_ABI impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(
    void* part, DWORD assign, DWORD which, IMoniker** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    if (!part) return E_FAIL;
    auto* item = reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    auto* document = static_cast<COleDocument*>(item->m_pDocument);
    if (!document) return E_FAIL;
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    const auto release = [](IMoniker* moniker) { moniker->Release(); };
    using Moniker = std::unique_ptr<IMoniker, decltype(release)>;

    if (which == OLEWHICHMK_CONTAINER) {
        *result = document->GetMoniker(static_cast<OLEGETMONIKER>(assign));
    } else if (which == OLEWHICHMK_OBJFULL) {
        auto* site = static_cast<IOleClientSite*>(part);
        IMoniker* name = nullptr;
        site->GetMoniker(assign, OLEWHICHMK_CONTAINER, &name);
        Moniker container(name, release);
        name = nullptr;
        site->GetMoniker(assign, OLEWHICHMK_OBJREL, &name);
        Moniker relative(name, release);
        if (container && relative) ::CreateGenericComposite(container.get(), relative.get(), result);
    } else if (which == OLEWHICHMK_OBJREL && document->IsKindOf(RUNTIME_CLASS(COleLinkingDoc))) {
        auto* container = document->GetMoniker(static_cast<OLEGETMONIKER>(assign));
        if (!container) return E_FAIL;
        container->Release();

        auto* itemState = GetClientItemState(item, true);
        if (assign == OLEGETMONIKER_UNASSIGN) {
            itemState->monikerAssigned() = 0;
            return E_FAIL;
        }
        if (assign != OLEGETMONIKER_TEMPFORUSER && assign != OLEGETMONIKER_FORCEASSIGN &&
            (assign != OLEGETMONIKER_ONLYIFTHERE || !itemState->monikerAssigned())) return E_FAIL;

        if (item->GetObject()) EnsureItemNumber(item);
        wchar_t name[21];
        impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(item, name);
        if (SUCCEEDED(::CreateItemMoniker(L"\\", name, result)) && *result &&
            assign != OLEGETMONIKER_TEMPFORUSER && !itemState->monikerAssigned() && item->GetObject()) {
            itemState->monikerAssigned() = 1;
            item->GetObject()->SetMoniker(OLEWHICHMK_OBJREL, *result);
            if (item->m_pDocument) item->m_pDocument->SetModifiedFlag(TRUE);
        }
    }
    return *result ? S_OK : E_FAIL;
}

// Symbol: ?GetWindow@XOleIPSite@COleClientItem@@UEAAJPEAPEAUHWND__@@@Z
// COleClientItem::XOleIPSite::GetWindow(HWND*) — retail entry RVA 0x248100
// (mfc140.dll, ANSI twin). With no module-state prologue, it checks phwnd,
// reads m_pView from outer item+0x98, writes that view's HWND (or NULL), and
// returns S_OK for a non-null HWND or E_FAIL otherwise. Both offsets are
// pinned in RetailCOleClientItemLayout; the local tail view pointer is used.
extern "C" long MS_ABI impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(
        void* pThisItf, HWND* phwnd) {
    if (!phwnd) return E_POINTER;
    *phwnd = nullptr;
    if (!pThisItf) return E_FAIL;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    const auto* item = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(
        part - offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    CView* pView = item->m_pView;
    *phwnd = pView ? pView->GetSafeHwnd() : nullptr;
    return *phwnd ? S_OK : E_FAIL;
}

// Symbol: ?GetWindowContext@XOleIPSite@COleClientItem@@UEAAJPEAPEAUIOleInPlaceFrame@@PEAPEAUIOleInPlaceUIWindow@@PEAUtagRECT@@2PEAUtagOIFI@@@Z
extern "C" HRESULT MS_ABI impl__GetWindowContext_XOleIPSite_COleClientItem__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
    void* part, IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document,
    RECT* position, RECT* clip, OLEINPLACEFRAMEINFO* info) {
    if (!part) return E_UNEXPECTED;
    auto* site = static_cast<COleClientItem::XOleIPSite*>(part);
    return site->COleClientItem::XOleIPSite::GetWindowContext(frame, document, position, clip, info);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindowContext(
    IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document, RECT* position,
    RECT* clip, OLEINPLACEFRAMEINFO* info) {
    if (frame) *frame = nullptr;
    if (document) *document = nullptr;
    if (!frame || !document || !position || !clip || !info) return E_POINTER;
    auto* item = reinterpret_cast<COleClientItem*>(reinterpret_cast<BYTE*>(this) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));

    try {
        openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
        CRect bounds(0, 0, 0, 0);
        openmfc::ole_dialog_abi::Call<30,void>(item,&bounds);
        *position = *static_cast<RECT*>(bounds);
        item->OnGetClipRect(bounds);
        *clip = *static_cast<RECT*>(bounds);

        CFrameWnd* mainFrame = nullptr;
        CFrameWnd* docFrame = nullptr;
        if (!item->OnGetWindowContext(&mainFrame, &docFrame, info) || !mainFrame)
            return E_UNEXPECTED;

        auto& mainHook = item->m_retailTail.m_pInPlaceFrame;
        auto& docHook = item->m_retailTail.m_pInPlaceDoc;
        if (!mainHook) mainHook = new COleFrameHook(mainFrame, item);
        if (docFrame && !docHook) docHook = new COleFrameHook(docFrame, item);
        mainHook->m_retailTail.m_hAccelTable = info->haccel;

        auto& framePart = mainHook->m_retailTail.m_xOleInPlaceFrame;
        framePart.AddRef();
        *frame = &framePart;
        if (docFrame) {
            auto& docPart = docHook->m_retailTail.m_xOleInPlaceFrame;
            docPart.AddRef();
            *document = &docPart;
        }
        return S_OK;
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// Symbol: ?OnClose@XAdviseSink@COleClientItem@@UEAAXXZ
// Retail entry: RVA 0x247c30 (mfc140u). After the module-state prologue it
// dispatches OnChange(2, 0). The +0xe0 part offset is represented, but its
// vtable is not installed and retail module state has no compatible backing.
extern "C" void MS_ABI impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(
        void* pThisItf) {
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(2), 0);
}

// Symbol: ?OnDataChange@XAdviseSink@COleClientItem@@UEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        void* pThisItf, FORMATETC* lpFormatEtc, STGMEDIUM* lpMedium) {
    auto* item=reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(pThisItf)-0xe0);
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    openmfc::ole_dialog_abi::Call<53,void>(item,lpFormatEtc,lpMedium); // retail 0x247b10
}

// Symbol: ?OnInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x2481b0 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnActivate at vtable byte offset 0x130 and then returns S_OK.
extern "C" long MS_ABI impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    openmfc::ole_dialog_abi::Call<38,void>(item);
    return S_OK;
}

// Symbol: ?OnInPlaceDeactivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x248590 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnDeactivate at vtable byte offset 0x140 and then returns S_OK.
extern "C" long MS_ABI impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    openmfc::ole_dialog_abi::Call<40,void>(item);
    ReleaseFrameHook(item->m_retailTail.m_pInPlaceFrame);
    ReleaseFrameHook(item->m_retailTail.m_pInPlaceDoc);
    item->m_retailTail.m_pView = nullptr;
    return S_OK;
}

// Symbol: ?OnPosRectChange@XOleIPSite@COleClientItem@@UEAAJPEBUtagRECT@@@Z
// COleClientItem::XOleIPSite::OnPosRectChange(LPCRECT) — retail 0x2486b0,
// after the module-state prologue:
//     CRect rect(0,0,0,0); CopyRect(&rect, lprcPosRect);       // 0x2486fa
//     pThis->OnChangeItemPosition(rect);   // vftable byte 0x150 (0x2472c0)
//     return S_OK;                         // xor %eax,%eax at 0x248718
// (the BOOL the virtual returns is discarded.) The wrapper calls the local
// OnChangeItemPosition thunk and returns S_OK; it omits retail module-state
// setup, and the raw interface part is not installed.
extern "C" long MS_ABI impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(
        void* pThisItf, const RECT* lprcPosRect) {
    if (!pThisItf) return E_UNEXPECTED;
    if (!lprcPosRect) return E_POINTER;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    CRect rect = *lprcPosRect;
    impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z(item, &rect);
    return S_OK;
}

// Symbol: ?OnRename@XAdviseSink@COleClientItem@@UEAAXPEAUIMoniker@@@Z
// COleClientItem::XAdviseSink::OnRename(IMoniker*).  This symbol has no RVA in
// the map, but slot 5 of the XAdviseSink vftable (.rdata 0x329b80, the table
// whose slot 3 is XAdviseSink::OnDataChange at 0x245f70) holds 0x002820, whose
// entire body is `ret`.  Unlike its four siblings on the same interface it does
// not even take the module state — it is an empty function that ignores the
// moniker.  Transcribed exactly.  (0x002820 is an identical-code-folded body
// the RVA map names after CRichEditDoc::UpdateModifiedFlag; the name carries no
// meaning here.)
extern "C" void MS_ABI impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(
        void* pThisItf, IMoniker* pmk) {
    (void)pThisItf; (void)pmk;
}

// Symbol: ?OnSave@XAdviseSink@COleClientItem@@UEAAXXZ
// Retail entry: RVA 0x246040 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnChange(1, 0). The +0xe0 owner offset is represented, but the
// interface part and retail module-state backing are not installed.
extern "C" void MS_ABI impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(
        void* pThisItf) {
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(1), 0);
}

// Symbol: ?OnShowWindow@XOleClientSite@COleClientItem@@UEAAJH@Z
// Retail entry: RVA 0x245e70 (mfc140.dll, ANSI twin; --u lookup unresolved).
// Unless item state at +0x90 is 3 or 4, it sets state to 2 when fShow is true
// or 1 otherwise, sends OnChange(4, newState) when the value changes, and
// returns S_OK. The tail overlay now models both the part offset and state.
// Deviation: the local CObject-derived base has no retail module-state field,
// so this performs the callback without retail's module-state prologue.
extern "C" long MS_ABI impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fShow) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<openmfc::detail::olecore::RetailCOleClientItemLayout*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    const int oldState = item->m_nItemState;
    if (oldState == 3 || oldState == 4) return S_OK;

    const int newState = fShow ? 2 : 1;
    if (newState != oldState) {
        impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
            reinterpret_cast<COleClientItem*>(item),
            static_cast<OLE_NOTIFICATION>(4), static_cast<unsigned long>(newState));
        item->m_nItemState = newState;
    }
    return S_OK;
}

// Symbol: ?OnUIActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x248210 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnActivateUI at vtable byte offset 0x138 and then returns S_OK.
// The owner offset is represented, but the nested interface part and retail
// module-state backing are not installed.
extern "C" long MS_ABI impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnActivateUI_COleClientItem__UEAAXXZ(item);
    return S_OK;
}

// Symbol: ?OnUIDeactivate@XOleIPSite@COleClientItem@@UEAAJH@Z
// COleClientItem::XOleIPSite::OnUIDeactivate(BOOL fUndoable) — retail
// 0x248520, after the module-state prologue:
//     pThis->OnDeactivateUI(fUndoable);   // vftable byte 0x110 (0x246f10)
//     return S_OK;                        // xor %eax,%eax at 0x24855f
// The wrapper dispatches OnDeactivateUI through the local thunk and returns
// S_OK. Retail module-state setup is omitted, and the raw interface part is not
// installed.
extern "C" long MS_ABI impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fUndoable) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(item, fUndoable);
    return S_OK;
}

// Symbol: ?OnViewChange@XAdviseSink@COleClientItem@@UEAAXKJ@Z
// COleClientItem::XAdviseSink::OnViewChange(DWORD aspect, LONG lindex) —
// retail 0x245fe0, after the module-state prologue, is one call:
//     pThis->OnChange(OLE_CHANGED /*0*/, aspect);  // vftable 0x0e8,
//                                                  // edx=0, r8d=aspect
// lindex is not read. The wrapper dispatches OnChange(0, aspect) through its
// local thunk; retail module-state setup is omitted and the raw part is not
// installed as a usable interface.
extern "C" void MS_ABI impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(
        void* pThisItf, unsigned long aspect, long lindex) {
    (void)lindex;
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(0), aspect);
}

// Symbol: ?RequestNewObjectLayout@XOleClientSite@COleClientItem@@UEAAJXZ
// The symbol has no separate RVA in either export map. In mfc140.dll (ANSI
// twin), XOleClientSite vftable slot 8 points to RVA 0x00f540 (mfc140), whose
// body unconditionally returns E_NOTIMPL and touches no item state. No owner
// recovery is needed for this behavior. The exact bare constant return remains
// a stub under the campaign metric; the ANSI address is not an mfc140u address.
extern "C" long MS_ABI impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;   // retail: mov $0x80004001,%eax; ret
}

// Symbol: ?SaveObject@XOleClientSite@COleClientItem@@UEAAJXZ
// Retail mfc140.dll (ANSI twin) entry RVA 0x245a90 obtains IPersistStorage,
// checks IsDirty, calls ole32!OleSave(persist, item storage, TRUE) when dirty,
// then SaveCompleted(NULL) on success and notifies the document. The storage
// pointer is backed by ClientItemState. Deviation: the document's retail virtual
// notification and module-state prologue are unavailable here. The --u lookup
// did not resolve this symbol; the OleSave IAT slot was verified with iat.py.
extern "C" long MS_ABI impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* pThis = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    if (!pThis->m_lpObject) return E_UNEXPECTED;

    IPersistStorage* pPersist = nullptr;
    HRESULT hr = pThis->m_lpObject->QueryInterface(
        IID_IPersistStorage, reinterpret_cast<void**>(&pPersist));
    if (FAILED(hr) || !pPersist) return FAILED(hr) ? hr : E_NOINTERFACE;

    hr = S_OK;
    if (pPersist->IsDirty() == S_OK) {
        ClientItemState* state = GetClientItemState(pThis, false);
        hr = ::OleSave(pPersist, state ? state->storage() : nullptr, TRUE);
        if (SUCCEEDED(hr)) hr = pPersist->SaveCompleted(nullptr);
    }
    pPersist->Release();
    return hr;
}

// Symbol: ?Scroll@XOleIPSite@COleClientItem@@UEAAJUtagSIZE@@@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0x2484a0 recovers the item from its
// +0xe8 part, calls OnScrollBy(CSize), and returns TRUE iff that callback
// returns FALSE. m_pView and the local OnScrollBy thunk are now modeled. The
// local callback omits the retail module-state prologue; the raw interface slot
// is not installed. The --u lookup did not resolve this symbol.
extern "C" long MS_ABI impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(
        void* pThisItf, long long sizeExtent) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    const int bScrolled = impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(item, sizeExtent);
    return bScrolled ? 0 : 1;
}

// Symbol: ?ShowObject@XOleClientSite@COleClientItem@@UEAAJXZ
// Retail mfc140.dll RVA 0x245e20 dispatches OnShowItem from the +0xd8 part.
extern "C" long MS_ABI impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    openmfc::ole_dialog_abi::Call<35,void>(item);
    return S_OK;
}

namespace {
template<size_t Offset>
COleClientItem* ClientItemFromPart(void* part) {
    return reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) - Offset);
}

using ClientItemLayout = openmfc::detail::olecore::RetailCOleClientItemLayout;
constexpr size_t clientSiteOffset = offsetof(ClientItemLayout, m_xOleClientSiteVftable);
constexpr size_t adviseSinkOffset = offsetof(ClientItemLayout, m_xAdviseSinkVftable);
constexpr size_t inPlaceSiteOffset = offsetof(ClientItemLayout, m_xOleIPSiteVftable);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<clientSiteOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleClientSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<clientSiteOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleClientSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<clientSiteOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XAdviseSink::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<adviseSinkOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XAdviseSink::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<adviseSinkOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XAdviseSink::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<adviseSinkOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<inPlaceSiteOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleIPSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<inPlaceSiteOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleIPSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<inPlaceSiteOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetContainer(IOleContainer** container) {
    return impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(this, container);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, moniker);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::OnShowWindow(BOOL show) {
    return impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(this, show);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::RequestNewObjectLayout() {
    return impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::SaveObject() {
    return impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::ShowObject() {
    return impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnClose() {
    impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnDataChange(FORMATETC* format, STGMEDIUM* medium) {
    impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnRename(IMoniker* moniker) {
    impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(this, moniker);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnSave() {
    impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnViewChange(DWORD aspect, LONG index) {
    impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(this, aspect, index);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::CanInPlaceActivate() {
    return impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::ContextSensitiveHelp(BOOL entering) {
    return impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(this, entering);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DeactivateAndUndo() {
    return impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DiscardUndoState() {
    return impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindow(HWND* window) {
    return impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(this, window);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceActivate() {
    return impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceDeactivate() {
    return impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnPosRectChange(LPCRECT position) {
    return impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(this, position);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIActivate() {
    return impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIDeactivate(BOOL undoable) {
    return impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(this, undoable);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::Scroll(SIZE extent) {
    long long packedExtent;
    std::memcpy(&packedExtent, &extent, sizeof(extent));
    return impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(this, packedExtent);
}

COleDocument*& COleClientItem::ContainerDocRef() const { return reinterpret_cast<COleDocument*&>(const_cast<COleClientItem*>(this)->m_pDocument); }
IOleLink*& COleClientItem::LinkRef() const { return GetClientItemState(const_cast<COleClientItem*>(this),true)->cachedLink; }
IOleInPlaceObject*& COleClientItem::InPlaceObjectRef() const { return GetClientItemState(const_cast<COleClientItem*>(this),true)->cachedInPlaceObject; }
OLE_STATUS& COleClientItem::StatusRef() const { return reinterpret_cast<OLE_STATUS&>(const_cast<COleClientItem*>(this)->m_retailTail.m_nItemState); }
COleControlSite*& COleClientItem::ControlSiteRef() const { return GetClientItemState(const_cast<COleClientItem*>(this),true)->cachedControlSite; }
IOleInPlaceFrame*& COleClientItem::FrameRef() const { return GetClientItemState(const_cast<COleClientItem*>(this),true)->cachedFrame; }
IOleInPlaceUIWindow*& COleClientItem::DocFrameRef() const { return GetClientItemState(const_cast<COleClientItem*>(this),true)->cachedDocFrame; }
