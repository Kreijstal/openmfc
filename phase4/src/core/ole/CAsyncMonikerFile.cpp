// CAsyncMonikerFile: a stream file whose data arrives while the program goes
// on. The moniker reports to a callback object of the file, which passes the
// events to virtual functions of the file. The file can be closed or deleted in
// any of them; the callback object lives as long as the moniker needs it.

#define OPENMFC_APPCORE_IMPL

#include "openmfc/afxole.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/ClassTables.h"
#include "detail/FilecoreSupport.h"
#include "detail/OleStorage.h"
#include "detail/OlecoreSupport.h"

#include <new>
#include <utility>

#include <servprov.h>
#include <urlmon.h>

using openmfc::detail::CmdTargetModuleScope;
using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

// These classes have no other C++ definition in this library: the constructors
// and functions are the exports below, and ClassTables.h describes the tables.
// The virtual functions have the order of the public header.
class _AfxBindStatusCallback;

class CMonikerFile : public COleStreamFile {
public:
    ~CMonikerFile() override;
    virtual BOOL Open(const wchar_t* url, CFileException* error);
    virtual BOOL Open(IMoniker* moniker, CFileException* error);
    virtual BOOL Open(const wchar_t* url, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                      CFileException* error);
    virtual BOOL Open(IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                      CFileException* error);
    virtual BOOL PostBindToStream(CFileException* error);

    IMoniker* m_Moniker;
};

class CAsyncMonikerFile : public CMonikerFile {
public:
    ~CAsyncMonikerFile() override;
    using CMonikerFile::Open;
    virtual BOOL Open(const wchar_t* url, IBindHost* host, CFileException* error);
    virtual BOOL Open(IMoniker* moniker, IBindHost* host, CFileException* error);
    virtual BOOL Open(IMoniker* moniker, IServiceProvider* provider, CFileException* error);
    virtual BOOL Open(IMoniker* moniker, IUnknown* source, CFileException* error);
    virtual BOOL Open(const wchar_t* url, IServiceProvider* provider, CFileException* error);
    virtual BOOL Open(const wchar_t* url, IUnknown* source, CFileException* error);
    virtual IUnknown* CreateBindStatusCallback(IUnknown* controlling);
    virtual DWORD GetBindInfo() const;
    virtual LONG GetPriority() const;
    virtual void OnDataAvailable(DWORD size, DWORD flags);
    virtual void OnLowResource();
    virtual void OnStartBinding();
    virtual void OnProgress(ULONG progress, ULONG maximum, ULONG status, const wchar_t* text);
    virtual void OnStopBinding(HRESULT result, const wchar_t* error);

    _AfxBindStatusCallback* m_pAfxBSCCurrent;   // with a reference
    BOOL m_bStopBindingReceived;
    IBinding* m_Binding;
    FORMATETC* m_pFormatEtc;                    // only during OnDataAvailable
};

extern "C" void* MS_ABI impl___0COleStreamFile__QEAA_PEAUIStream___Z(void* pThis, IStream* lpStream);
extern "C" void MS_ABI impl___1CMonikerFile__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Close_CMonikerFile__UEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__Attach_CMonikerFile__IEAAHPEB_WPEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IBindHost* pBindHost, IBindStatusCallback* pBSC,
    IBindCtx* pBindCtx, CFileException* pError);
extern "C" int MS_ABI impl__Attach_CMonikerFile__IEAAHPEAUIMoniker__PEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IBindHost* pBindHost, IBindStatusCallback* pBSC,
    IBindCtx* pBindCtx, CFileException* pError);
extern "C" IBindHost* MS_ABI impl__CreateBindHost_CMonikerFile__KAPEAUIBindHost__XZ();
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException* error);
extern "C" int MS_ABI impl__OsErrorToException_CFileException__SAHJ_Z(long lOsError);
extern "C" void MS_ABI impl__AfxThrowFileException__YAXHJPEB_W_Z(int cause, long lOsError, const wchar_t* name);
extern "C" void MS_ABI impl__EndCallbacks_CAsyncMonikerFile__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Close_CAsyncMonikerFile__UEAAXXZ(void* pThis);

// The callback object. It can be a part of an object of the user: `controlling`
// then answers for its interfaces and its lifetime, and the reference that the
// file has counts on the inner unknown.
class _AfxBindStatusCallback final : public IBindStatusCallback {
public:
    _AfxBindStatusCallback(CAsyncMonikerFile* file, IUnknown* controlling)
        : inner_(this), controlling_(controlling ? controlling : &inner_), file_(file),
          module_(impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()) {
        impl__AfxOleLockApp__YAXXZ();
    }
    IUnknown* Inner() { return &inner_; }
    // The file does not want to hear any more.
    void Disconnect() { file_ = nullptr; }

    STDMETHODIMP QueryInterface(REFIID iid, void** object) override { return controlling_->QueryInterface(iid, object); }
    STDMETHODIMP_(ULONG) AddRef() override { return controlling_->AddRef(); }
    STDMETHODIMP_(ULONG) Release() override { return controlling_->Release(); }

    STDMETHODIMP OnStartBinding(DWORD, IBinding* binding) override {
        if (!binding) return E_POINTER;
        return Call([=](CAsyncMonikerFile* file) {
            binding->AddRef();
            if (IBinding* old = std::exchange(file->m_Binding, binding)) old->Release();
            file->OnStartBinding();
            return S_OK;
        });
    }
    STDMETHODIMP GetPriority(LONG* priority) override {
        if (!priority) return E_POINTER;
        return Call([=](CAsyncMonikerFile* file) { *priority = file->GetPriority(); return S_OK; });
    }
    STDMETHODIMP OnLowResource(DWORD) override {
        return Call([](CAsyncMonikerFile* file) { file->OnLowResource(); return S_OK; });
    }
    STDMETHODIMP OnProgress(ULONG progress, ULONG maximum, ULONG status, LPCWSTR text) override {
        return Call([=](CAsyncMonikerFile* file) { file->OnProgress(progress, maximum, status, text); return S_OK; });
    }
    STDMETHODIMP OnStopBinding(HRESULT result, LPCWSTR error) override {
        return Call([=](CAsyncMonikerFile* file) {
            file->m_bStopBindingReceived = TRUE;
            file->OnStopBinding(result, error);
            if (file_) impl__EndCallbacks_CAsyncMonikerFile__IEAAXXZ(file_);
            return S_OK;
        });
    }
    STDMETHODIMP GetBindInfo(DWORD* flags, BINDINFO* info) override {
        if (!flags || !info) return E_POINTER;
        if (info->cbSize < sizeof(BINDINFO)) return E_INVALIDARG;
        return Call([=](CAsyncMonikerFile* file) {
            info->szExtraInfo = nullptr;
            *flags = file->GetBindInfo();
            return S_OK;
        });
    }
    STDMETHODIMP OnDataAvailable(DWORD flags, DWORD size, FORMATETC* format, STGMEDIUM* medium) override {
        if (!medium) return file_ ? E_POINTER : E_FAIL;
        return Call([=](CAsyncMonikerFile* file) {
            // All data comes through the stream of the first call.
            if (!file->GetStream()) {
                if (medium->tymed != TYMED_ISTREAM || !medium->pstm) return E_UNEXPECTED;
                medium->pstm->AddRef();
                file->Attach(medium->pstm);
            }
            const Format current(*this, format);
            file->OnDataAvailable(size, flags);
            return S_OK;
        });
    }
    STDMETHODIMP OnObjectAvailable(REFIID, IUnknown*) override { return E_UNEXPECTED; }   // a file binds to storage

private:
    struct InnerUnknown final : IUnknown {
        explicit InnerUnknown(_AfxBindStatusCallback* owner) : owner_(owner) {}
        STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
            if (!object) return E_POINTER;
            *object = nullptr;
            if (iid == IID_IUnknown) *object = static_cast<IUnknown*>(this);
            else if (iid == __uuidof(IBindStatusCallback)) *object = static_cast<IBindStatusCallback*>(owner_);
            else return E_NOINTERFACE;
            static_cast<IUnknown*>(*object)->AddRef();
            return S_OK;
        }
        STDMETHODIMP_(ULONG) AddRef() override { return ::InterlockedIncrement(&references_); }
        STDMETHODIMP_(ULONG) Release() override {
            const LONG references = ::InterlockedDecrement(&references_);
            if (!references) delete owner_;
            return references;
        }
        _AfxBindStatusCallback* owner_;
        LONG references_ = 1;
    };

    // The format belongs to the caller. The file may be gone afterwards.
    struct Format {
        Format(_AfxBindStatusCallback& callback, FORMATETC* format) : callback_(callback) {
            callback_.file_->m_pFormatEtc = format;
        }
        ~Format() { if (callback_.file_) callback_.file_->m_pFormatEtc = nullptr; }
        _AfxBindStatusCallback& callback_;
    };

    ~_AfxBindStatusCallback() {
        const CmdTargetModuleScope state(module_);
        impl__AfxOleUnlockApp__YAXXZ();
    }

    template<class Action> HRESULT Call(Action action) {
        if (!file_) return E_FAIL;
        inner_.AddRef();
        const Owner<IUnknown> keep(&inner_);
        const CmdTargetModuleScope state(module_);
        try {
            return action(file_);
        } catch (CException* error) {
            const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
            error->Delete();
            return result;
        }
    }

    InnerUnknown inner_;
    IUnknown* const controlling_;   // without a reference, as in every aggregation
    CAsyncMonikerFile* file_;
    AFX_MODULE_STATE* const module_;
};

namespace {
CAsyncMonikerFile* File(void* object) { return static_cast<CAsyncMonikerFile*>(object); }

// Errors of a stream as file errors.
void ThrowStreamError(HRESULT result) {
    if (HRESULT_FACILITY(result) == FACILITY_STORAGE && HRESULT_CODE(result) < 256) {
        const long code = HRESULT_CODE(result);
        impl__AfxThrowFileException__YAXHJPEB_W_Z(impl__OsErrorToException_CFileException__SAHJ_Z(code), code, nullptr);
    }
    const bool shared = result == STG_E_INUSE || result == STG_E_SHAREREQUIRED;
    impl__AfxThrowFileException__YAXHJPEB_W_Z(
        shared ? CFileException::sharingViolation : CFileException::genericException, result, nullptr);
}

bool IsAsynchronous(IMoniker* moniker) {
    if (!moniker) return false;
    using Function = HRESULT(WINAPI*)(IMoniker*);
    static const auto ask = [] {
        const HMODULE library = ::LoadLibraryExW(L"urlmon.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return library ? reinterpret_cast<Function>(::GetProcAddress(library, "IsAsyncMoniker")) : nullptr;
    }();
    return ask && ask(moniker) == S_OK;
}

Owner<IBindHost> ServiceHost(IServiceProvider* provider) {
    IBindHost* host = nullptr;
    if (!provider || FAILED(provider->QueryService(__uuidof(IBindHost), __uuidof(IBindHost),
                                                   reinterpret_cast<void**>(&host)))) host = nullptr;
    return Owner<IBindHost>(host);
}
Owner<IBindHost> DefaultHost() { return Owner<IBindHost>(impl__CreateBindHost_CMonikerFile__KAPEAUIBindHost__XZ()); }

BOOL Attach(CAsyncMonikerFile* file, const wchar_t* url, IBindHost* host, IBindStatusCallback* callback,
            CFileException* error) {
    return impl__Attach_CMonikerFile__IEAAHPEB_WPEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
        file, url, host, callback, nullptr, error);
}
BOOL Attach(CAsyncMonikerFile* file, IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback,
            CFileException* error) {
    return impl__Attach_CMonikerFile__IEAAHPEAUIMoniker__PEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
        file, moniker, host, callback, nullptr, error);
}

// All other functions end here. The callbacks may already come before this returns.
template<class Source>
BOOL OpenWithHost(CAsyncMonikerFile* file, Source source, IBindHost* host, CFileException* error) {
    file->Close();
    file->m_bStopBindingReceived = FALSE;
    if (error && error->m_cause != CFileException::none) return FALSE;   // left from before
    Owner<IBindStatusCallback> callback;
    if (IUnknown* object = file->CreateBindStatusCallback(nullptr)) {
        const Owner<IUnknown> created(object);
        callback = Query<IBindStatusCallback>(object);
    }
    Owner<IBindHost> standard;
    if (!host) {
        standard = DefaultHost();
        host = standard.get();
    }
    return Attach(file, source, host, callback.get(), error);
}
}  // namespace

//=============================================================================
// Construction
//=============================================================================
// Symbol: ??0CAsyncMonikerFile@@QEAA@XZ
extern "C" void* MS_ABI impl___0CAsyncMonikerFile__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CAsyncMonikerFile);
    if (!pThis) return nullptr;
    impl___0COleStreamFile__QEAA_PEAUIStream___Z(pThis, nullptr);
    CAsyncMonikerFile* file = File(pThis);
    file->m_Moniker = nullptr;
    file->m_pAfxBSCCurrent = nullptr;
    file->m_bStopBindingReceived = FALSE;
    file->m_Binding = nullptr;
    file->m_pFormatEtc = nullptr;
    return pThis;
}
// Symbol: ??1CAsyncMonikerFile@@UEAA@XZ
extern "C" void MS_ABI impl___1CAsyncMonikerFile__UEAA_XZ(void* pThis) {
    if (!pThis) return;
    // The derived part is gone: events that come now are for this class.
    *static_cast<void***>(pThis) = openmfc::detail::tables::Table(openmfc::detail::tables::of::CAsyncMonikerFile);
    try {
        impl__Close_CAsyncMonikerFile__UEAAXXZ(pThis);
    } catch (CException* error) {
        error->Delete();
    }
    impl___1CMonikerFile__UEAA_XZ(pThis);
}

// Symbol: ?EndCallbacks@CAsyncMonikerFile@@IEAAXXZ
extern "C" void MS_ABI impl__EndCallbacks_CAsyncMonikerFile__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    if (_AfxBindStatusCallback* callback = std::exchange(File(pThis)->m_pAfxBSCCurrent, nullptr)) {
        callback->Disconnect();
        callback->Inner()->Release();
    }
}

// Symbol: ?Close@CAsyncMonikerFile@@UEAAXXZ
extern "C" void MS_ABI impl__Close_CAsyncMonikerFile__UEAAXXZ(void* pThis) {
    CAsyncMonikerFile* file = File(pThis);
    if (!file) return;
    if (file->m_Binding && !file->m_bStopBindingReceived) {
        // OnStopBinding may come during this call and may close the file, too.
        file->m_Binding->AddRef();
        const Owner<IBinding> binding(file->m_Binding);
        binding->Abort();
    }
    if (IBinding* binding = std::exchange(file->m_Binding, nullptr)) binding->Release();
    impl__EndCallbacks_CAsyncMonikerFile__IEAAXXZ(file);
    file->m_pFormatEtc = nullptr;
    impl__Close_CMonikerFile__UEAAXXZ(file);
}

// Symbol: ?CreateBindStatusCallback@CAsyncMonikerFile@@MEAAPEAUIUnknown@@PEAU2@@Z
extern "C" IUnknown* MS_ABI impl__CreateBindStatusCallback_CAsyncMonikerFile__MEAAPEAUIUnknown__PEAU2__Z(
    void* pThis, IUnknown* pUnkControlling) {
    if (!pThis) return nullptr;
    auto* callback = new _AfxBindStatusCallback(File(pThis), pUnkControlling);
    impl__EndCallbacks_CAsyncMonikerFile__IEAAXXZ(pThis);
    File(pThis)->m_pAfxBSCCurrent = callback;
    callback->Inner()->AddRef();   // one reference for the file and one for the caller
    return callback->Inner();
}

//=============================================================================
// Opening
//=============================================================================
// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEAUIMoniker@@PEAUIBindHost@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEAUIMoniker__PEAUIBindHost__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IBindHost* pBindHost, CFileException* pError) {
    return pThis && OpenWithHost(File(pThis), pMoniker, pBindHost, pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEAUIMoniker@@PEAUIServiceProvider@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEAUIMoniker__PEAUIServiceProvider__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IServiceProvider* pServiceProvider, CFileException* pError) {
    if (!pThis) return FALSE;
    auto host = ServiceHost(pServiceProvider);
    if (!host) host = Query<IBindHost>(pServiceProvider);
    return host ? File(pThis)->Open(pMoniker, host.get(), pError) : File(pThis)->Open(pMoniker, pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEAUIMoniker@@PEAUIUnknown@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEAUIMoniker__PEAUIUnknown__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IUnknown* pUnknown, CFileException* pError) {
    if (!pThis) return FALSE;
    // Unlike the function for addresses, Microsoft's does not ask an object that
    // provides no services for a bind host.
    const auto provider = Query<IServiceProvider>(pUnknown);
    auto host = ServiceHost(provider.get());
    if (!host && provider) host = Query<IBindHost>(pUnknown);
    return host ? File(pThis)->Open(pMoniker, host.get(), pError) : File(pThis)->Open(pMoniker, pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEAUIMoniker@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEAUIMoniker__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, CFileException* pError) {
    return pThis && File(pThis)->Open(pMoniker, DefaultHost().get(), pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEB_WPEAUIBindHost@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEB_WPEAUIBindHost__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IBindHost* pBindHost, CFileException* pError) {
    return pThis && OpenWithHost(File(pThis), lpszURL, pBindHost, pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEB_WPEAUIServiceProvider@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEB_WPEAUIServiceProvider__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IServiceProvider* pServiceProvider, CFileException* pError) {
    if (!pThis) return FALSE;
    auto host = ServiceHost(pServiceProvider);
    if (!host) host = Query<IBindHost>(pServiceProvider);
    if (!host) host = DefaultHost();
    return File(pThis)->Open(lpszURL, host.get(), pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEB_WPEAUIUnknown@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEB_WPEAUIUnknown__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IUnknown* pUnknown, CFileException* pError) {
    if (!pThis) return FALSE;
    auto host = ServiceHost(Query<IServiceProvider>(pUnknown).get());
    if (!host) host = Query<IBindHost>(pUnknown);
    if (!host) host = DefaultHost();
    return File(pThis)->Open(lpszURL, host.get(), pError);
}

// Symbol: ?Open@CAsyncMonikerFile@@UEAAHPEB_WPEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CAsyncMonikerFile__UEAAHPEB_WPEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, CFileException* pError) {
    return pThis && File(pThis)->Open(lpszURL, DefaultHost().get(), pError);
}

// Without a stream the data has to come later, which not every moniker can do.
// Symbol: ?PostBindToStream@CAsyncMonikerFile@@MEAAHPEAVCFileException@@@Z
extern "C" int MS_ABI impl__PostBindToStream_CAsyncMonikerFile__MEAAHPEAVCFileException___Z(
    void* pThis, CFileException* pError) {
    CAsyncMonikerFile* file = File(pThis);
    if (!file) return FALSE;
    if (IsAsynchronous(file->m_Moniker) || file->GetStream()) return TRUE;
    file->Close();
    if (pError) {
        pError->m_cause = CFileException::genericException;
        pError->m_lOsError = E_UNEXPECTED;
    }
    return FALSE;
}

//=============================================================================
// Data and events
//=============================================================================
// The end of the data that is here now is not an error.
// Symbol: ?Read@CAsyncMonikerFile@@UEAAIPEAXI@Z
extern "C" unsigned int MS_ABI impl__Read_CAsyncMonikerFile__UEAAIPEAXI_Z(
    void* pThis, void* lpBuf, unsigned int nCount) {
    IStream* stream = pThis ? File(pThis)->GetStream() : nullptr;
    if (!nCount) return 0;
    if (!stream || !lpBuf) ThrowStreamError(E_INVALIDARG);
    ULONG read = 0;
    const HRESULT result = stream->Read(lpBuf, nCount, &read);
    if (FAILED(result) && result != E_PENDING) ThrowStreamError(result);
    return read;
}

// Symbol: ?GetBindInfo@CAsyncMonikerFile@@MEBAKXZ
extern "C" unsigned long MS_ABI impl__GetBindInfo_CAsyncMonikerFile__MEBAKXZ(const void* pThis) {
    return BINDF_ASYNCHRONOUS | BINDF_ASYNCSTORAGE;
}

// Symbol: ?GetPriority@CAsyncMonikerFile@@MEBAJXZ
extern "C" long MS_ABI impl__GetPriority_CAsyncMonikerFile__MEBAJXZ(const void* pThis) {
    return THREAD_PRIORITY_NORMAL;
}

// For derived classes:
// Symbol: ?OnDataAvailable@CAsyncMonikerFile@@MEAAXKK@Z
extern "C" void MS_ABI impl__OnDataAvailable_CAsyncMonikerFile__MEAAXKK_Z(
    void* pThis, unsigned long dwSize, unsigned long bscfFlag) {}

// Symbol: ?OnLowResource@CAsyncMonikerFile@@MEAAXXZ
extern "C" void MS_ABI impl__OnLowResource_CAsyncMonikerFile__MEAAXXZ(void* pThis) {}

// Symbol: ?OnStartBinding@CAsyncMonikerFile@@MEAAXXZ
extern "C" void MS_ABI impl__OnStartBinding_CAsyncMonikerFile__MEAAXXZ(void* pThis) {}

// Symbol: ?OnProgress@CAsyncMonikerFile@@MEAAXKKKPEB_W@Z
extern "C" void MS_ABI impl__OnProgress_CAsyncMonikerFile__MEAAXKKKPEB_W_Z(
    void* pThis, unsigned long ulProgress, unsigned long ulProgressMax,
    unsigned long ulStatusCode, const wchar_t* szStatusText) {}

// Symbol: ?OnStopBinding@CAsyncMonikerFile@@MEAAXJPEB_W@Z
extern "C" void MS_ABI impl__OnStopBinding_CAsyncMonikerFile__MEAAXJPEB_W_Z(
    void* pThis, long hresult, const wchar_t* szError) {}
