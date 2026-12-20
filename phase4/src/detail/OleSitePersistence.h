#pragma once

#include "detail/OleStorage.h"

namespace openmfc::detail::olecore {

inline HRESULT CreateSiteObject(REFCLSID clsid, BSTR license, IOleObject** object) {
    *object = nullptr;
    constexpr DWORD context = CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER;
    if (!license) return ::CoCreateInstance(clsid, nullptr, context, IID_PPV_ARGS(object));

    IClassFactory2* factory = nullptr;
    HRESULT hr = ::CoGetClassObject(clsid, context, nullptr, IID_PPV_ARGS(&factory));
    if (FAILED(hr)) return hr;
    storage::Owner<IClassFactory2> owner(factory);
    return factory->CreateInstanceLic(nullptr, nullptr, IID_IOleObject, license,
                                      reinterpret_cast<void**>(object));
}

// Read from the current file position, including CMemFile and COleStreamFile.
// Both IStream and ILockBytes own their HGLOBAL on successful creation.
template<class Write>
HRESULT CopyControlData(CFile* file, Write write) {
    try {
        BYTE bytes[16384];
        for (;;) {
            UINT count = file->Read(bytes, sizeof(bytes));
            if (!count) return S_OK;
            ULONG written = 0;
            HRESULT hr = write(bytes, count, &written);
            if (FAILED(hr)) return hr;
            if (written != count) return STG_E_WRITEFAULT;
        }
    } catch (CException* error) {
        error->Delete();
        return STG_E_READFAULT;
    }
}

template<class Persist>
HRESULT LoadControlStream(Persist* persist, CFile* file) {
    IStream* stream = nullptr;
    HRESULT hr = ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    if (FAILED(hr)) return hr;
    storage::Owner<IStream> owner(stream);
    hr = CopyControlData(file, [&](const BYTE* bytes, UINT count, ULONG* written) {
        return stream->Write(bytes, count, written);
    });
    if (FAILED(hr)) return hr;
    hr = stream->Seek({}, STREAM_SEEK_SET, nullptr);
    return SUCCEEDED(hr) ? persist->Load(stream) : hr;
}

inline HRESULT LoadControlStorage(IPersistStorage* persist, CFile* file) {
    ILockBytes* backing = nullptr;
    HRESULT hr = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &backing);
    if (FAILED(hr)) return hr;
    storage::Owner<ILockBytes> bytesOwner(backing);
    DWORD mode = STGM_READWRITE | STGM_SHARE_EXCLUSIVE;
    IStorage* root = nullptr;
    if (file) {
        ULARGE_INTEGER offset{};
        hr = CopyControlData(file, [&](const BYTE* bytes, UINT count, ULONG* written) {
            HRESULT status = backing->WriteAt(offset, bytes, count, written);
            offset.QuadPart += *written;
            return status;
        });
        if (FAILED(hr)) return hr;
        hr = ::StgOpenStorageOnILockBytes(backing, nullptr, mode, nullptr, 0, &root);
    } else {
        hr = ::StgCreateDocfileOnILockBytes(backing, mode | STGM_CREATE, 0, &root);
    }
    if (FAILED(hr)) return hr;
    storage::Owner<IStorage> rootOwner(root);
    return file ? persist->Load(root) : persist->InitNew(root);
}

inline HRESULT InitializeSiteObject(IOleObject* object, CFile* file, BOOL isStorage) {
    if (!isStorage || !file) {
        auto init = storage::Query<IPersistStreamInit>(object);
        if (init) return file ? LoadControlStream(init.get(), file)
                              : init->InitNew();
        if (file) {
            auto stream = storage::Query<IPersistStream>(object);
            if (stream) return LoadControlStream(stream.get(), file);
            return E_NOINTERFACE;
        }
    }
    auto storage = storage::Query<IPersistStorage>(object);
    if (storage) return LoadControlStorage(storage.get(), file);
    return file ? E_NOINTERFACE : S_OK;
}

} // namespace openmfc::detail::olecore
