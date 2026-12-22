#pragma once

#include "openmfc/afxole.h"
#include <new>

extern "C" ULONG AFXAPI impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
    CCmdTarget* target, const void* id, void** out);
extern "C" ULONG AFXAPI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget* target);
extern "C" ULONG AFXAPI impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* target);

namespace openmfc::detail::olecore {

// Each interface is embedded in the owning CCmdTarget and shares its COM identity.
template<class Owner, class Interface, size_t Offset>
struct ControlPart : Interface {
    Owner* OwnerObject() {
        return reinterpret_cast<Owner*>(reinterpret_cast<BYTE*>(this) - Offset);
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(OwnerObject(), &id, out);
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(OwnerObject());
    }
    ULONG STDMETHODCALLTYPE Release() override {
        return impl__ExternalRelease_CCmdTarget__QEAAKXZ(OwnerObject());
    }
};

template<class Part>
void InitializeControlPart(void*& storage) {
    static_assert(sizeof(Part) == sizeof(storage));
    ::new(&storage) Part;
}

// These legacy data binding interfaces predate the system OLE DB headers.
inline constexpr IID BoundObjectSiteId = {
    0x9bfbbc01, 0xeff1, 0x101a, {0x84, 0xed, 0, 0xaa, 0, 0x34, 0x1d, 7}
};
inline constexpr IID NotifyDBEventsId = {
    0xdb526cc0, 0xd188, 0x11cd, {0xad, 0x48, 0, 0xaa, 0, 0x3c, 0x9c, 0xb6}
};
inline constexpr IID RowsetNotifyId = {
    0x0c733a83, 0x2a1c, 0x11ce, {0xad, 0xe5, 0, 0xaa, 0, 0x44, 0x77, 0x3d}
};

struct BoundObjectSiteInterface : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCursor(DISPID, void**, void**) = 0;
};
struct NotifyDBEventsInterface : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE OKToDo(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancelled(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SyncBefore(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE AboutToDo(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE FailedToDo(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SyncAfter(DWORD, ULONG, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE DidEvent(DWORD, ULONG, void*) = 0;
};

inline IOleClientSite* ControlClientSite(COleControlSite* site) {
    return reinterpret_cast<IOleClientSite*>(&site->m_xOleClientSiteVftable);
}

} // namespace openmfc::detail::olecore
