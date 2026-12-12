// COleObjectFactory — OpenMFC implementation.
// Sources: olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/RegcoreSupport.h"
#include "openmfc/afxdll_.h"
extern "C" void MS_ABI impl__AfxLockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__AfxUnlockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__AfxOleOnReleaseAllObjects__YAXXZ();
namespace {
struct FactoryListLock {FactoryListLock(){impl__AfxLockGlobals__YAXH_Z(0);}~FactoryListLock(){impl__AfxUnlockGlobals__YAXH_Z(0);}};
template<class Operation> void ForModuleFactories(Operation operation) {
 auto* module=impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
 {FactoryListLock lock;for(auto* factory=module->m_factoryList.GetHead();factory;factory=factory->m_pNextFactory)operation(factory);}
 {FactoryListLock lock;for(auto* library=module->m_libraryList.GetHead();library;library=library->m_pNextDLL)
  for(auto* factory=library->m_factoryList.GetHead();factory;factory=factory->m_pNextFactory)operation(factory);}
}
}

// Export wrappers (placement-new the C++ ctors above; matches .def aliases).
// Symbol: ??0COleObjectFactory@@QEAA@AEBU_GUID@@PEAUCRuntimeClass@@HPEB_W@Z
// Ordinal: 850
extern "C" COleObjectFactory* MS_ABI impl___0COleObjectFactory__QEAA_AEBU_GUID__PEAUCRuntimeClass__HPEB_W_Z(
    COleObjectFactory* pThis, const GUID* pClsid, CRuntimeClass* pRuntimeClass,
    int bMultiInstance, const wchar_t* lpszProgID) {
    return new(pThis) COleObjectFactory(*pClsid, pRuntimeClass, bMultiInstance, lpszProgID);
}
// Symbol: ??0COleObjectFactory@@QEAA@AEBU_GUID@@PEAUCRuntimeClass@@HHPEB_W@Z
// Ordinal: 849
extern "C" COleObjectFactory* MS_ABI impl___0COleObjectFactory__QEAA_AEBU_GUID__PEAUCRuntimeClass__HHPEB_W_Z(
    COleObjectFactory* pThis, const GUID* pClsid, CRuntimeClass* pRuntimeClass,
    int bMultiInstance, int bFreeOnRelease, const wchar_t* lpszProgID) {
    return new(pThis) COleObjectFactory(*pClsid, pRuntimeClass, bMultiInstance,
                                         bFreeOnRelease, lpszProgID);
}
// Symbol: ?CreateInstance@XClassFactory@COleObjectFactory@@UEAAJPEAUIUnknown@@AEBU_GUID@@PEAPEAX@Z
// Ordinal: 3312
extern "C" HRESULT MS_ABI impl__CreateInstance_XClassFactory_COleObjectFactory__UEAAJPEAUIUnknown__AEBU_GUID__PEAPEAX_Z(
    COleObjectFactory::XClassFactory* pThis, IUnknown* pUnkOuter,
    const GUID* priid, void** ppv) {
    return pThis->CreateInstance(pUnkOuter, *priid, ppv);
}
// Symbol: ?CreateInstanceLic@XClassFactory@COleObjectFactory@@UEAAJPEAUIUnknown@@0AEBU_GUID@@PEA_WPEAPEAX@Z
// Ordinal: 3313
extern "C" HRESULT MS_ABI impl__CreateInstanceLic_XClassFactory_COleObjectFactory__UEAAJPEAUIUnknown__0AEBU_GUID__PEA_WPEAPEAX_Z(
    COleObjectFactory::XClassFactory* pThis, IUnknown* pUnkOuter,
    IUnknown* pUnkReserved, const GUID* priid, wchar_t* bstrKey, void** ppv) {
    return pThis->CreateInstanceLic(pUnkOuter, pUnkReserved, *priid, bstrKey, ppv);
}
// Symbol: ?GetLicInfo@XClassFactory@COleObjectFactory@@UEAAJPEAUtagLICINFO@@@Z
// Ordinal: 5685
extern "C" HRESULT MS_ABI impl__GetLicInfo_XClassFactory_COleObjectFactory__UEAAJPEAUtagLICINFO___Z(
    COleObjectFactory::XClassFactory* pThis, LICINFO* pLicInfo) {
    return pThis->GetLicInfo(pLicInfo);
}
// Symbol: ?LockServer@XClassFactory@COleObjectFactory@@UEAAJH@Z
// Ordinal: 8199
extern "C" HRESULT MS_ABI impl__LockServer_XClassFactory_COleObjectFactory__UEAAJH_Z(
    COleObjectFactory::XClassFactory* pThis, int fLock) {
    return pThis->LockServer(fLock);
}
// Symbol: ?RequestLicKey@XClassFactory@COleObjectFactory@@UEAAJKPEAPEA_W@Z
// Ordinal: 12488
extern "C" HRESULT MS_ABI impl__RequestLicKey_XClassFactory_COleObjectFactory__UEAAJKPEAPEA_W_Z(
    COleObjectFactory::XClassFactory* pThis, unsigned long dwReserved,
    wchar_t** pbstrKey) {
    return pThis->RequestLicKey(dwReserved, pbstrKey);
}
COleObjectFactory::COleObjectFactory()
    : COleObjectFactory(GUID_NULL, nullptr, FALSE, nullptr) {}
COleObjectFactory::COleObjectFactory(REFCLSID clsid, CRuntimeClass* runtime,
                                    BOOL multi, const wchar_t* progID)
    : COleObjectFactory(clsid, runtime, multi, FALSE, progID) {}
COleObjectFactory::COleObjectFactory(REFCLSID clsid, CRuntimeClass* runtime,
                                    BOOL multi, BOOL flags, const wchar_t* progID)
    : m_xClassFactory(this) {
    // Retail 0x25bbb0 / CommonConstruct 0x25bc20.
    CommonConstruct(clsid, runtime, multi, flags, progID);
    openmfc::ole_dialog_abi::Install(this, g_retailVft_COleObjectFactory);
}
COleObjectFactory::~COleObjectFactory() {
    openmfc::ole_dialog_abi::Install(this, g_retailVft_COleObjectFactory);
    Revoke();
    RemoveOleObjectFactory(this);
}
void COleObjectFactory::CommonConstruct(REFCLSID clsid, CRuntimeClass* runtime,
                                       BOOL multi, BOOL flags, const wchar_t* progID) {
    m_dwRegister = 0;
    m_bRegistered = 0;
    m_clsid = clsid;
    m_nFlags = flags;
    m_lpszProgID = progID;
    m_pRuntimeClass = runtime;
    m_bMultiInstance = multi;
    m_bOAT = 0xff;
    m_bLicenseChecked = m_bLicenseValid = 0;
    m_pNextFactory = nullptr;
    AddOleObjectFactory(this);
}
BOOL COleObjectFactory::Register() {
    // Retail 0x25bd90: DLL factories are registered locally, executable factories with COM.
    if(!impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bDLL &&
       ::CoRegisterClassObject(m_clsid,&m_xClassFactory,CLSCTX_LOCAL_SERVER,m_bMultiInstance?REGCLS_SINGLEUSE:REGCLS_MULTIPLEUSE,&m_dwRegister)!=S_OK)return FALSE;
    ++m_bRegistered;return TRUE;
}
void COleObjectFactory::Revoke() {
    if(m_bRegistered) {
        if(m_dwRegister){::CoRevokeClassObject(m_dwRegister);m_dwRegister=0;}
        m_bRegistered=0;
    } // retail 0x25bf60
}
BOOL COleObjectFactory::IsRegistered() const {
    return m_dwRegister != 0;
}
BOOL COleObjectFactory::IsLicenseValid() {
    if (!m_bLicenseChecked) {
        m_bLicenseValid = static_cast<BYTE>(openmfc::ole_dialog_abi::Call<26, BOOL>(this));
        m_bLicenseChecked = TRUE;
    }
    return m_bLicenseValid;
}
int COleObjectFactory::RegisterAll() {
    BOOL result=TRUE;
    ForModuleFactories([&](COleObjectFactory* factory){
        if(!openmfc::ole_dialog_abi::Call<22,BOOL>(factory) && !IsEqualGUID(factory->m_clsid,GUID_NULL))
            result&=!!openmfc::ole_dialog_abi::Call<23,BOOL>(factory);
    });
    return result; // retail 0x25be40
}
BOOL COleObjectFactory::UpdateRegistryAll(BOOL bRegister) {
    BOOL result=TRUE;
    ForModuleFactories([&](COleObjectFactory* factory){result&=!!openmfc::ole_dialog_abi::Call<24,BOOL>(factory,bRegister);});
    return result; // retail 0x25c070
}
void COleObjectFactory::RevokeAll() {
    ForModuleFactories([](COleObjectFactory* factory){factory->COleObjectFactory::Revoke();}); // retail 0x25bf90
}
BOOL COleObjectFactory::Unregister() {
    Revoke();
    return TRUE;
}
BOOL COleObjectFactory::UnregisterAll() {
    RevokeAll();
    return TRUE;
}
CCmdTarget* COleObjectFactory::OnCreateObject() {
    if (!m_pRuntimeClass) {
        return nullptr;
    }
    CObject* pObject = m_pRuntimeClass->CreateObject();
    return pObject ? static_cast<CCmdTarget*>(pObject) : nullptr;
}
BOOL COleObjectFactory::OnVerifyFile(LPCTSTR lpszFileName) {
    return lpszFileName && *lpszFileName;
}
extern "C" int MS_ABI impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H1_Z(const GUID*,const wchar_t*,const wchar_t*,const wchar_t*,int,const wchar_t**,const wchar_t**,int,const wchar_t*);
extern "C" int MS_ABI impl__AfxOleUnregisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3_Z(const GUID*,const wchar_t*,const wchar_t*,const wchar_t*,int,const wchar_t**,const wchar_t**);
extern "C" int MS_ABI impl__AfxOleInprocRegisterHelper__YAHPEAUHKEY____0H_Z(HKEY,HKEY,int);
BOOL COleObjectFactory::UpdateRegistry(BOOL bRegister) {
    if(!m_lpszProgID)return FALSE;
    if(!bRegister)return impl__AfxOleUnregisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3_Z(&m_clsid,m_lpszProgID,m_lpszProgID,m_lpszProgID,3,nullptr,nullptr);
    BOOL result=impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H1_Z(&m_clsid,m_lpszProgID,m_lpszProgID,m_lpszProgID,3,nullptr,nullptr,0,nullptr);
    if(result!=TRUE)return result;
    result=FALSE;
    LPOLESTR clsid=nullptr;
    if(SUCCEEDED(::StringFromCLSID(m_clsid,&clsid))) {
        CString key=CString(L"CLSID\\")+clsid;
        HKEY handle=nullptr;
        if(::RegOpenKeyExW(HKEY_CLASSES_ROOT,key,0,0x2001f,&handle)==ERROR_SUCCESS) {
            result=impl__AfxOleInprocRegisterHelper__YAHPEAUHKEY____0H_Z(nullptr,handle,m_nFlags);
            ::RegCloseKey(handle);
        }
        ::CoTaskMemFree(clsid);
    }
    if(!result)impl__AfxOleUnregisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3_Z(&m_clsid,m_lpszProgID,m_lpszProgID,m_lpszProgID,3,nullptr,nullptr);
    return result; // retail 0x25c190
}
void COleObjectFactory::ConnectTemplate(COleTemplateServer* pTemplate) {
    (void)pTemplate;
}
BOOL COleObjectFactory::VerifyUserLicense() {
    return TRUE;
}
BOOL COleObjectFactory::VerifyLicenseKey(BSTR bstrKey) {
    (void)bstrKey;
    return TRUE;
}
BOOL COleObjectFactory::GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey) {
    (void)dwReserved;
    if (pbstrKey) {
        *pbstrKey = nullptr;
    }
    return FALSE;
}
COleObjectFactory::XClassFactory::XClassFactory(COleObjectFactory* pOuter)
    {
    (void)pOuter;
}
STDMETHODIMP COleObjectFactory::XClassFactory::QueryInterface(REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;
    *ppv = nullptr;
    if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IClassFactory) ||
        IsEqualIID(riid, IID_IClassFactory2)) {
        *ppv = this;
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}
STDMETHODIMP COleObjectFactory::XClassFactory::CreateInstance(
    IUnknown* pUnkOuter, REFIID riid, void** ppv) {
    return openmfc::ole_dialog_abi::Call<7,HRESULT>(this,pUnkOuter,static_cast<IUnknown*>(nullptr),&riid,static_cast<BSTR>(nullptr),ppv); // 0x25c630
}
STDMETHODIMP COleObjectFactory::XClassFactory::LockServer(BOOL fLock) {
    openmfc::detail::CmdTargetModuleScope scope(Outer()->m_pModuleState);
    auto* module=impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
    if(fLock)::InterlockedIncrement(&module->m_nObjectCount);
    else if(::InterlockedDecrement(&module->m_nObjectCount)==0)impl__AfxOleOnReleaseAllObjects__YAXXZ();
    return S_OK; // retail 0x25c660
}
STDMETHODIMP COleObjectFactory::XClassFactory::GetLicInfo(LICINFO* pLicInfo) {
    openmfc::detail::CmdTargetModuleScope scope(Outer()->m_pModuleState);
    if (!pLicInfo) return E_POINTER;
    // Retail 0x25c6d0 preserves cbLicInfo, caches user-license validation,
    // and frees the trial runtime key returned by the virtual method.
    pLicInfo->fLicVerified=Outer()->IsLicenseValid();
    BSTR key=nullptr;
    pLicInfo->fRuntimeKeyAvail=openmfc::ole_dialog_abi::Call<27,BOOL>(Outer(),DWORD(0),&key);
    ::SysFreeString(key);
    return S_OK;
}
STDMETHODIMP COleObjectFactory::XClassFactory::RequestLicKey(
    DWORD dwReserved, BSTR* pbstrKey) {
    openmfc::detail::CmdTargetModuleScope scope(Outer()->m_pModuleState);
    *pbstrKey=nullptr;
    if(!Outer()->IsLicenseValid())return CLASS_E_NOTLICENSED;
    return openmfc::ole_dialog_abi::Call<27,BOOL>(Outer(),dwReserved,pbstrKey)?S_OK:E_FAIL; // 0x25c750
}
STDMETHODIMP COleObjectFactory::XClassFactory::CreateInstanceLic(
    IUnknown* pUnkOuter, IUnknown* pUnkReserved, REFIID riid,
    BSTR bstrKey, void** ppv) {
    openmfc::detail::CmdTargetModuleScope scope(Outer()->m_pModuleState);
    (void)pUnkReserved;
    if(!ppv)return E_POINTER;
    *ppv=nullptr;
    if(SysStringLen(bstrKey)) {
        if(!openmfc::ole_dialog_abi::Call<28,BOOL>(Outer(),bstrKey))return CLASS_E_NOTLICENSED;
    } else if(!Outer()->IsLicenseValid())return CLASS_E_NOTLICENSED;
    if(pUnkOuter && !IsEqualIID(riid,IID_IUnknown))return CLASS_E_NOAGGREGATION;
    CCmdTarget* object=nullptr;HRESULT result=E_OUTOFMEMORY;
    try {
        object=openmfc::ole_dialog_abi::Call<25,CCmdTarget*>(Outer());
        if(object) {
            if(pUnkOuter && !object->m_xInnerUnknown)result=CLASS_E_NOAGGREGATION;
            else {
                object->m_pOuterUnknown=pUnkOuter;
                if(openmfc::ole_dialog_abi::Call<18,BOOL>(object))result=S_OK;
            }
        }
    } catch(CException* exception) { exception->Delete(); }
    if(result==S_OK) {
        if(pUnkOuter)*ppv=&object->m_xInnerUnknown;
        else {
            result=static_cast<HRESULT>(impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(object,&riid,ppv));
            if(result==S_OK)impl__InternalRelease_CCmdTarget__QEAAKXZ(object);
        }
    }
    if(result!=S_OK && object)openmfc::ole_dialog_abi::Call<1,void>(object,1u);
    return result; // retail 0x25c7e0
}

// === Moved from ManualThunks.cpp ===
extern "C" int MS_ABI impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H1_Z(
    const GUID* pclsid, const wchar_t* lpszClassName, const wchar_t* lpszShortTypeName,
    const wchar_t* lpszLongTypeName, int nAppType, const wchar_t** rglpszRegister,
    const wchar_t** rglpszOverwrite, int nIconIndex, const wchar_t* lpszLocalFilterName);

// Symbol: ?UpdateRegistry@COleObjectFactory@@QEAAXPEB_W@Z
// Retail RVA 0x25c020 (mfc140u): if lpszProgID is NULL fall back to the
// factory's own ProgID (retail m_lpszProgID at +0x70) and return when that is
// NULL too; otherwise AfxOleRegisterServerClass(m_clsid, progID, progID,
// progID, OAT_DISPATCH_OBJECT (3), NULL, NULL, 0, NULL).  OpenMFC constructs
// this object with its borrowed retail m_lpszProgID pointer.
extern "C" void MS_ABI impl__UpdateRegistry_COleObjectFactory__QEAAXPEB_W_Z(
    COleObjectFactory* pThis, const wchar_t* lpszProgID) {
    if (lpszProgID == nullptr) {
        if (!pThis->m_lpszProgID) return;
        lpszProgID = pThis->m_lpszProgID;
    }
    impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H1_Z(
        &pThis->m_clsid, lpszProgID, lpszProgID, lpszProgID, 3, nullptr, nullptr, 0,
        nullptr);
}

COleTemplateServer* COleObjectFactory::GetTemplate() const { return dynamic_cast<COleTemplateServer*>(const_cast<COleObjectFactory*>(this)); }
