// CMonikerFile: a stream that a moniker or a URL names.
//
// A bind host turns a URL into a moniker and binds the moniker to its storage.
// CAsyncMonikerFile passes the host of its container, everything else uses the
// plain host of this file.

#define OPENMFC_APPCORE_IMPL

#include "openmfc/afxole.h"

#include <objbase.h>
#include <urlmon.h>

#include <memory>
#include <new>

#ifndef MS_ABI
#define MS_ABI
#endif

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" int MS_ABI impl__OsErrorToException_CFileException__SAHJ_Z(long lOsError);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMonikerFile__SAPEAUCRuntimeClass__XZ();   // OleFileRuntimeClasses.cpp

namespace {

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using Pointer = std::unique_ptr<T, ReleaseInterface>;

// urlmon.dll is loaded with the first URL: few programs need it.
template<class Function> Function UrlmonFunction(const char* name) {
    static const HMODULE module = ::LoadLibraryW(L"urlmon.dll");
    return module ? reinterpret_cast<Function>(::GetProcAddress(module, name)) : nullptr;
}

HRESULT CreateUrlMoniker(LPCWSTR url, IMoniker** moniker) {
    static const auto create = UrlmonFunction<decltype(&::CreateURLMoniker)>("CreateURLMoniker");
    return create ? create(nullptr, url, moniker) : HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}

HRESULT RegisterCallback(IBindCtx* context, IBindStatusCallback* callback) {
    static const auto add = UrlmonFunction<decltype(&::RegisterBindStatusCallback)>("RegisterBindStatusCallback");
    return add ? add(context, callback, nullptr, 0) : HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}

HRESULT CreateAsyncContext(IBindStatusCallback* callback, IBindCtx** context) {
    static const auto create = UrlmonFunction<decltype(&::CreateAsyncBindCtx)>("CreateAsyncBindCtx");
    return create ? create(0, callback, nullptr, context) : HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}

// Errors of structured storage are the errors of files.
void Report(CFileException* error, HRESULT result) {
    if (!error) return;
    const bool storage = HRESULT_FACILITY(result) == FACILITY_STORAGE && HRESULT_CODE(result) < 0x100;
    if (storage) {
        error->m_lOsError = HRESULT_CODE(result);
        error->m_cause = impl__OsErrorToException_CFileException__SAHJ_Z(error->m_lOsError);
    } else {
        error->m_lOsError = result;
        error->m_cause = result == STG_E_INUSE || result == STG_E_SHAREREQUIRED
            ? CFileException::sharingViolation : CFileException::genericException;
    }
}

class BindHost final : public IBindHost {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** result) override {
        if (!result) return E_POINTER;
        const bool known = iid == IID_IUnknown || iid == __uuidof(IBindHost);
        *result = known ? this : nullptr;
        if (!known) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ::InterlockedIncrement(&references_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = ::InterlockedDecrement(&references_);
        if (!left) delete this;
        return left;
    }

    HRESULT STDMETHODCALLTYPE CreateMoniker(LPOLESTR name, IBindCtx*, IMoniker** moniker, DWORD) override {
        if (!name || !moniker) return E_POINTER;
        return *name ? CreateUrlMoniker(name, moniker) : E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE MonikerBindToStorage(IMoniker* moniker, IBindCtx* context, IBindStatusCallback* callback,
                                                   REFIID iid, void** object) override {
        if (!moniker || !object) return E_POINTER;
        Pointer<IBindCtx> own;
        HRESULT result = S_OK;
        if (!context) {
            result = callback ? CreateAsyncContext(callback, &context) : ::CreateBindCtx(0, &context);
            if (SUCCEEDED(result)) own.reset(context);
        } else if (callback) {
            result = RegisterCallback(context, callback);
        }
        if (FAILED(result)) return result;
        *object = nullptr;
        return moniker->BindToStorage(context, nullptr, iid, object);
    }

    HRESULT STDMETHODCALLTYPE MonikerBindToObject(IMoniker*, IBindCtx*, IBindStatusCallback*, REFIID, void**) override {
        return E_NOTIMPL;
    }

private:
    LONG references_ = 1;
};

}  // namespace

// As declared in the public header afxole.h.
class CMonikerFile : public COleStreamFile {
public:
    ~CMonikerFile() override;
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMonikerFile__SAPEAUCRuntimeClass__XZ(); }

    virtual BOOL Open(LPCWSTR url, CFileException* error = nullptr);
    virtual BOOL Open(IMoniker* moniker, CFileException* error = nullptr);
    void Close() override;
    void Flush() override;
    BOOL Detach(CFileException* error = nullptr);

    static IBindHost* CreateBindHost() { return new BindHost; }
    IBindCtx* CreateBindContext(CFileException*) { return nullptr; }
    BOOL Attach(LPCWSTR url, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context, CFileException* error);
    BOOL Attach(IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                CFileException* error);

    virtual BOOL Open(LPCWSTR url, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                      CFileException* error);
    virtual BOOL Open(IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                      CFileException* error);
    virtual BOOL PostBindToStream(CFileException* error);

protected:
    void SetMoniker(IMoniker* moniker);

    IMoniker* m_Moniker = nullptr;
};

CMonikerFile::~CMonikerFile() {
    CMonikerFile::Close();
}

void CMonikerFile::SetMoniker(IMoniker* moniker) {
    if (m_Moniker == moniker) return;
    if (moniker) moniker->AddRef();
    IMoniker* const old = m_Moniker;
    m_Moniker = moniker;
    if (old) old->Release();
}

BOOL CMonikerFile::Open(LPCWSTR url, CFileException* error) {
    const Pointer<IBindHost> host(CreateBindHost());
    const Pointer<IBindCtx> context(CreateBindContext(error));
    return Open(url, host.get(), nullptr, context.get(), error);
}

BOOL CMonikerFile::Open(IMoniker* moniker, CFileException* error) {
    const Pointer<IBindHost> host(CreateBindHost());
    const Pointer<IBindCtx> context(CreateBindContext(error));
    // Only the function for URLs calls the one that a program can replace.
    return CMonikerFile::Open(moniker, host.get(), nullptr, context.get(), error);
}

BOOL CMonikerFile::Open(LPCWSTR url, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                        CFileException* error) {
    Close();
    return Attach(url, host, callback, context, error);
}

BOOL CMonikerFile::Open(IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                        CFileException* error) {
    Close();
    return Attach(moniker, host, callback, context, error);
}

BOOL CMonikerFile::Attach(LPCWSTR url, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                          CFileException* error) {
    if (!host) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (!url || !*url) {
        if (error) {
            error->m_cause = CFileException::badPath;
            error->m_strFileName = url;
        }
        return FALSE;
    }
    IMoniker* created = nullptr;
    const HRESULT result = host->CreateMoniker(const_cast<LPWSTR>(url), context, &created, 0);
    if (FAILED(result)) {
        Report(error, result);
        return FALSE;
    }
    const Pointer<IMoniker> moniker(created);
    return Attach(created, host, callback, context, error);
}

BOOL CMonikerFile::Attach(IMoniker* moniker, IBindHost* host, IBindStatusCallback* callback, IBindCtx* context,
                          CFileException* error) {
    SetMoniker(moniker);
    if (!host) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    IStream* bound = nullptr;
    const HRESULT result = host->MonikerBindToStorage(moniker, context, callback, IID_IStream,
                                                      reinterpret_cast<void**>(&bound));
    if (FAILED(result)) {
        Report(error, result);
        return FALSE;
    }
    // The callback may have supplied the stream already.
    Pointer<IStream> stream(bound);
    if (!m_lpStream) m_lpStream = stream.release();
    return PostBindToStream(error);
}

BOOL CMonikerFile::PostBindToStream(CFileException* error) {
    if (m_lpStream) return TRUE;
    Detach();
    Report(error, E_UNEXPECTED);
    return FALSE;
}

void CMonikerFile::Close() {
    SetMoniker(nullptr);
    COleStreamFile::Close();
}

// Many streams of monikers are read-only and cannot be committed.
void CMonikerFile::Flush() {
    if (m_lpStream) m_lpStream->Commit(STGC_DEFAULT);
    else impl__AfxThrowInvalidArgException__YAXXZ();
}

BOOL CMonikerFile::Detach(CFileException* error) {
    try {
        Close();
        return TRUE;
    } catch (CFileException* failure) {
        if (error) {
            error->m_cause = failure->m_cause;
            error->m_lOsError = failure->m_lOsError;
            error->m_strFileName = failure->m_strFileName;
        }
        failure->Delete();
        return FALSE;
    }
}

namespace {
CMonikerFile* Self(void* object) { return static_cast<CMonikerFile*>(object); }
}  // namespace

// Symbol: ?CreateBindHost@CMonikerFile@@KAPEAUIBindHost@@XZ
extern "C" IBindHost* MS_ABI impl__CreateBindHost_CMonikerFile__KAPEAUIBindHost__XZ() {
    return CMonikerFile::CreateBindHost();
}

// Symbol: ?CreateBindContext@CMonikerFile@@IEAAPEAUIBindCtx@@PEAVCFileException@@@Z
extern "C" IBindCtx* MS_ABI impl__CreateBindContext_CMonikerFile__IEAAPEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, CFileException* pError) {
    return Self(pThis)->CreateBindContext(pError);
}

// Symbol: ?Close@CMonikerFile@@UEAAXXZ
extern "C" void MS_ABI impl__Close_CMonikerFile__UEAAXXZ(void* pThis) { Self(pThis)->CMonikerFile::Close(); }

// Symbol: ?Flush@CMonikerFile@@UEAAXXZ
extern "C" void MS_ABI impl__Flush_CMonikerFile__UEAAXXZ(void* pThis) { Self(pThis)->CMonikerFile::Flush(); }

// Symbol: ?Detach@CMonikerFile@@QEAAHPEAVCFileException@@@Z
extern "C" int MS_ABI impl__Detach_CMonikerFile__QEAAHPEAVCFileException___Z(void* pThis, CFileException* pError) {
    return Self(pThis)->Detach(pError);
}

// Symbol: ?PostBindToStream@CMonikerFile@@MEAAHPEAVCFileException@@@Z
extern "C" int MS_ABI impl__PostBindToStream_CMonikerFile__MEAAHPEAVCFileException___Z(void* pThis, CFileException* pError) {
    return Self(pThis)->CMonikerFile::PostBindToStream(pError);
}

// Symbol: ?Attach@CMonikerFile@@IEAAHPEAUIMoniker@@PEAUIBindHost@@PEAUIBindStatusCallback@@PEAUIBindCtx@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Attach_CMonikerFile__IEAAHPEAUIMoniker__PEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IBindHost* pBindHost, IBindStatusCallback* pBSC, IBindCtx* pBindCtx, CFileException* pError) {
    return Self(pThis)->Attach(pMoniker, pBindHost, pBSC, pBindCtx, pError);
}

// Symbol: ?Attach@CMonikerFile@@IEAAHPEB_WPEAUIBindHost@@PEAUIBindStatusCallback@@PEAUIBindCtx@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Attach_CMonikerFile__IEAAHPEB_WPEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IBindHost* pBindHost, IBindStatusCallback* pBSC, IBindCtx* pBindCtx, CFileException* pError) {
    return Self(pThis)->Attach(lpszURL, pBindHost, pBSC, pBindCtx, pError);
}

// Symbol: ?Open@CMonikerFile@@MEAAHPEAUIMoniker@@PEAUIBindHost@@PEAUIBindStatusCallback@@PEAUIBindCtx@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CMonikerFile__MEAAHPEAUIMoniker__PEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, IMoniker* pMoniker, IBindHost* pBindHost, IBindStatusCallback* pBSC, IBindCtx* pBindCtx, CFileException* pError) {
    return Self(pThis)->CMonikerFile::Open(pMoniker, pBindHost, pBSC, pBindCtx, pError);
}

// Symbol: ?Open@CMonikerFile@@MEAAHPEB_WPEAUIBindHost@@PEAUIBindStatusCallback@@PEAUIBindCtx@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CMonikerFile__MEAAHPEB_WPEAUIBindHost__PEAUIBindStatusCallback__PEAUIBindCtx__PEAVCFileException___Z(
    void* pThis, const wchar_t* lpszURL, IBindHost* pBindHost, IBindStatusCallback* pBSC, IBindCtx* pBindCtx, CFileException* pError) {
    return Self(pThis)->CMonikerFile::Open(lpszURL, pBindHost, pBSC, pBindCtx, pError);
}

// Symbol: ?Open@CMonikerFile@@UEAAHPEAUIMoniker@@PEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CMonikerFile__UEAAHPEAUIMoniker__PEAVCFileException___Z(void* pThis, IMoniker* pMoniker, CFileException* pError) {
    return Self(pThis)->CMonikerFile::Open(pMoniker, pError);
}

// Symbol: ?Open@CMonikerFile@@UEAAHPEB_WPEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CMonikerFile__UEAAHPEB_WPEAVCFileException___Z(void* pThis, const wchar_t* lpszURL, CFileException* pError) {
    return Self(pThis)->CMonikerFile::Open(lpszURL, pError);
}

// Symbol: ??1CMonikerFile@@UEAA@XZ
extern "C" void MS_ABI impl___1CMonikerFile__UEAA_XZ(void* pThis) {
    Self(pThis)->CMonikerFile::~CMonikerFile();
}
