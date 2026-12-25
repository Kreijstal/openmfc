// CResetPropExchange: gives the properties of a control their default values
// (COleControl::OnResetState).

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <algorithm>
#include <cstring>
#include <new>
#include <utility>

#include "core/ole/PropExchangeDefaults.h"

// core/ole/CFontHolder.cpp
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
    void* self, const void* pFontDesc, void* pFontDispAmbient);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);                           // detail/MemcoreSupport.cpp

namespace exchange = openmfc::detail::exchange;

namespace {

// A blob starts with the number of bytes that follow. Without any, there is no
// need for memory.
HGLOBAL CopyBlob(HGLOBAL source) {
    const SIZE_T available = ::GlobalSize(source);
    const void* const from = available > sizeof(DWORD) ? ::GlobalLock(source) : nullptr;
    if (!from) return nullptr;
    DWORD count;
    std::memcpy(&count, from, sizeof(count));
    count = static_cast<DWORD>((std::min<SIZE_T>)(count, available - sizeof(count)));

    HGLOBAL copy = count ? ::GlobalAlloc(GMEM_MOVEABLE, sizeof(count) + count) : nullptr;
    if (void* const to = copy ? ::GlobalLock(copy) : nullptr) {
        std::memcpy(to, from, sizeof(count) + count);
        std::memcpy(to, &count, sizeof(count));
        ::GlobalUnlock(copy);
    }
    ::GlobalUnlock(source);
    return copy;
}

}  // namespace

class CResetPropExchange final : public CPropExchange {
public:
    CResetPropExchange() : CPropExchange(TRUE) {}
    static void* operator new(std::size_t, void* place) { return place; }
    static void operator delete(void*, void*) {}
    static void operator delete(void* object) { impl___3_YAXPEAX_Z(object); }

    BOOL ExchangeProp(LPCWSTR, VARTYPE type, void* value, const void* preset) override {
        return preset && exchange::CopyDefault(type, value, preset);
    }

    BOOL ExchangeBlobProp(LPCWSTR, HGLOBAL* blob, HGLOBAL preset) override {
        if (HGLOBAL old = std::exchange(*blob, nullptr)) ::GlobalFree(old);
        if (!preset) return TRUE;
        *blob = CopyBlob(preset);
        return *blob != nullptr;
    }

    BOOL ExchangeFontProp(LPCWSTR, CFontHolder& font, const FONTDESC* description, LPFONTDISP ambient) override {
        const FONTDESC standard = exchange::DefaultFont();
        impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
            &font, description ? description : &standard, ambient);
        return TRUE;
    }

    BOOL ExchangePersistentProp(LPCWSTR, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) override {
        if (IUnknown* old = std::exchange(*object, nullptr)) old->Release();
        if (!preset || SUCCEEDED(preset->QueryInterface(iid, reinterpret_cast<void**>(object)))) return TRUE;
        *object = nullptr;
        return FALSE;
    }
};

namespace {
CResetPropExchange* Self(void* object) { return static_cast<CResetPropExchange*>(object); }
}  // namespace

// Symbol: ??0CResetPropExchange@@QEAA@XZ
extern "C" void* MS_ABI impl___0CResetPropExchange__QEAA_XZ(void* pThis) { return new (pThis) CResetPropExchange; }

// Symbol: ?ExchangeBlobProp@CResetPropExchange@@UEAAHPEB_WPEAPEAXPEAX@Z
extern "C" int MS_ABI impl__ExchangeBlobProp_CResetPropExchange__UEAAHPEB_WPEAPEAXPEAX_Z(
    void* pThis, const wchar_t* pszPropName, HGLOBAL* phBlob, HGLOBAL hBlobDefault) {
    return Self(pThis)->ExchangeBlobProp(pszPropName, phBlob, hBlobDefault);
}

// Symbol: ?ExchangeFontProp@CResetPropExchange@@UEAAHPEB_WAEAVCFontHolder@@PEBUtagFONTDESC@@PEAUIFontDisp@@@Z
extern "C" int MS_ABI impl__ExchangeFontProp_CResetPropExchange__UEAAHPEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
    void* pThis, const wchar_t* pszPropName, void* pFontHolder, const FONTDESC* pFontDesc, IFontDisp* pFontDispAmbient) {
    return Self(pThis)->ExchangeFontProp(pszPropName, *static_cast<CFontHolder*>(pFontHolder), pFontDesc, pFontDispAmbient);
}

// Symbol: ?ExchangePersistentProp@CResetPropExchange@@UEAAHPEB_WPEAPEAUIUnknown@@AEBU_GUID@@PEAU2@@Z
extern "C" int MS_ABI impl__ExchangePersistentProp_CResetPropExchange__UEAAHPEB_WPEAPEAUIUnknown__AEBU_GUID__PEAU2__Z(
    void* pThis, const wchar_t* pszPropName, IUnknown** ppUnk, const GUID* piid, IUnknown* pUnkDefault) {
    return Self(pThis)->ExchangePersistentProp(pszPropName, ppUnk, *piid, pUnkDefault);
}

// Symbol: ?ExchangeProp@CResetPropExchange@@UEAAHPEB_WGPEAXPEBX@Z
extern "C" int MS_ABI impl__ExchangeProp_CResetPropExchange__UEAAHPEB_WGPEAXPEBX_Z(
    void* pThis, const wchar_t* pszPropName, unsigned short vtProp, void* pvProp, const void* pvDefault) {
    return Self(pThis)->ExchangeProp(pszPropName, vtProp, pvProp, pvDefault);
}
