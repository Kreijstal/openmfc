#pragma once

#include "openmfc/afxole.h"
#include <memory>
#include <cwchar>
#include <cstring>

namespace openmfc::detail::storage {

struct ReleaseInterface {
    template<class T> void operator()(T* object) const noexcept {
        if (object) object->Release();
    }
};

template<class T> using Owner = std::unique_ptr<T, ReleaseInterface>;

template<class T> Owner<T> Query(IUnknown* object) {
    T* result = nullptr;
    if (object) object->QueryInterface(IID_PPV_ARGS(&result));
    return Owner<T>(result);
}

inline HRESULT CreateMemoryStorage(ILockBytes** bytes, IStorage** storage) {
    *bytes = nullptr;
    *storage = nullptr;
    ILockBytes* backing = nullptr;
    HRESULT hr = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &backing);
    if (FAILED(hr)) return hr;
    hr = ::StgCreateDocfileOnILockBytes(backing, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, storage);
    if (FAILED(hr)) backing->Release();
    else *bytes = backing;
    return hr;
}

// An OBJECTDESCRIPTOR is one movable block. Both offsets count bytes from
// the descriptor and both strings include their terminating wide character.
inline HRESULT MakeDescriptor(REFCLSID clsid, DWORD aspect, DWORD status, LPCWSTR type, LPCWSTR source,
                              const POINT* offset, const SIZE* size, STGMEDIUM* result) {
    if (!result) return E_POINTER;
    *result = {};
    if (!type) type = L"";
    if (!source || !*source) source = type;
    const SIZE_T nameBytes = (std::wcslen(type) + 1) * sizeof(WCHAR);
    const SIZE_T sourceBytes = (std::wcslen(source) + 1) * sizeof(WCHAR);
    const SIZE_T length = sizeof(OBJECTDESCRIPTOR) + nameBytes + sourceBytes;
    if (length > MAXDWORD) return E_OUTOFMEMORY;
    HGLOBAL data = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, length);
    if (!data) return E_OUTOFMEMORY;
    auto* desc = static_cast<OBJECTDESCRIPTOR*>(::GlobalLock(data));
    if (!desc) {
        ::GlobalFree(data);
        return E_OUTOFMEMORY;
    }
    desc->cbSize = static_cast<ULONG>(length);
    desc->clsid = clsid;
    desc->dwDrawAspect = aspect;
    desc->dwStatus = status;
    desc->dwFullUserTypeName = sizeof(*desc);
    desc->dwSrcOfCopy = static_cast<DWORD>(sizeof(*desc) + nameBytes);
    if (offset || size) {
        HDC screen = ::GetDC(nullptr);
        const int dpiX = screen ? ::GetDeviceCaps(screen, LOGPIXELSX) : 96;
        const int dpiY = screen ? ::GetDeviceCaps(screen, LOGPIXELSY) : 96;
        if (screen) ::ReleaseDC(nullptr, screen);
        if (offset) desc->pointl = {::MulDiv(offset->x, 2540, dpiX), ::MulDiv(offset->y, 2540, dpiY)};
        if (size) desc->sizel = {::MulDiv(size->cx, 2540, dpiX), ::MulDiv(size->cy, 2540, dpiY)};
    }
    auto* buffer = reinterpret_cast<BYTE*>(desc);
    std::memcpy(buffer + desc->dwFullUserTypeName, type, nameBytes);
    std::memcpy(buffer + desc->dwSrcOfCopy, source, sourceBytes);
    ::GlobalUnlock(data);
    result->tymed = TYMED_HGLOBAL;
    result->hGlobal = data;
    return S_OK;
}

inline HRESULT ObjectDescriptor(IOleObject* object, LPCWSTR source, DWORD aspect, const POINT* offset,
                                const SIZE* size, STGMEDIUM* result) {
    if (!object || !result) return E_POINTER;
    CLSID clsid{};
    DWORD status = 0;
    LPOLESTR userType = nullptr;
    object->GetUserClassID(&clsid);
    object->GetMiscStatus(aspect, &status);
    if (FAILED(object->GetUserType(USERCLASSTYPE_FULL, &userType)))
        ::OleRegGetUserType(clsid, USERCLASSTYPE_FULL, &userType);
    HRESULT hr = MakeDescriptor(clsid, aspect, status, userType, source, offset, size, result);
    ::CoTaskMemFree(userType);
    return hr;
}
}
