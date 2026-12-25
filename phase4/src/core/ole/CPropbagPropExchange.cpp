// CPropbagPropExchange: exchanges the properties of a control with a property
// bag, where a container keeps them by name (IPersistPropertyBag of
// COleControl).
//
// Simple values are passed as they are. Fonts, pictures and other objects are
// passed as VT_UNKNOWN, and it is up to the bag to store them. A block of
// memory travels in an object that implements IPersistStream.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <ocidl.h>
#include <oleauto.h>
#include <olectl.h>

#include <cstring>
#include <memory>
#include <new>
#include <utility>

#include "core/ole/PropExchangeDefaults.h"

// core/ole/CBlobProperty.cpp
extern "C" void* MS_ABI impl___0CBlobProperty__QEAA_PEAX_Z(void* pThis, void* pBlob);
extern "C" void* MS_ABI impl__GetBlob_CBlobProperty__QEAAPEAXXZ(void* pThis);
// core/ole/CFontHolder.cpp
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font);
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
    void* self, const void* pFontDesc, void* pFontDispAmbient);
// detail/MemcoreSupport.cpp
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);

namespace {
using namespace openmfc::detail::exchange;

struct Variant : VARIANT {
    explicit Variant(VARTYPE type = VT_EMPTY) : VARIANT{} { vt = type; }
    ~Variant() { ::VariantClear(this); }
    Variant(const Variant&) = delete;
    Variant& operator=(const Variant&) = delete;
};

// PX_Color has its own type for the same number.
VARTYPE BagType(VARTYPE type) {
    constexpr VARTYPE color = VT_I4 | 0x8000;  // VT_COLOR of afxdisp.h
    return type == color ? VARTYPE(VT_I4) : type;
}

BOOL WholeNumber(const VARIANT& stored, LONGLONG& number) {
    switch (stored.vt) {
    case VT_EMPTY:
    case VT_NULL: number = 0; return TRUE;
    case VT_BOOL: number = stored.boolVal; return TRUE;
    case VT_I1: number = static_cast<signed char>(stored.cVal); return TRUE;
    case VT_UI1: number = stored.bVal; return TRUE;
    case VT_I2: number = stored.iVal; return TRUE;
    case VT_UI2: number = stored.uiVal; return TRUE;
    case VT_I4:
    case VT_INT:
    case VT_ERROR: number = stored.lVal; return TRUE;
    case VT_UI4:
    case VT_UINT: number = stored.ulVal; return TRUE;
    case VT_I8:
    case VT_UI8: number = stored.llVal; return TRUE;
    default: return FALSE;
    }
}

BOOL LoadText(const VARIANT& stored, CString& text) {
    if (stored.vt == VT_BSTR) {
        text = stored.bstrVal;
        return TRUE;
    }
    if (stored.vt == VT_NULL) {
        text.Empty();
        return TRUE;
    }
    Variant converted;
    if (FAILED(::VariantChangeType(&converted, &stored, 0, VT_BSTR))) return FALSE;
    text = converted.bstrVal;
    return TRUE;
}

// The bag is asked for a type and should deliver it. Microsoft's DLL does not
// check that and takes the bytes of any other type for the value; here it is
// converted. A whole number is cut to the size of the property, not rejected.
BOOL Load(const VARIANT& stored, VARTYPE type, void* value) {
    if (IsText(type)) return LoadText(stored, *static_cast<CString*>(value));

    LONGLONG number;
    if (WholeNumber(stored, number)) {
        switch (type) {
        case VT_UI1: *static_cast<BYTE*>(value) = static_cast<BYTE>(number); return TRUE;
        case VT_I2: *static_cast<short*>(value) = static_cast<short>(number); return TRUE;
        case VT_I4: *static_cast<long*>(value) = static_cast<long>(number); return TRUE;
        // TRUE of a VARIANT is -1, and so it arrives.
        case VT_BOOL: *static_cast<BOOL*>(value) = static_cast<VARIANT_BOOL>(number); return TRUE;
        case VT_R4: *static_cast<float*>(value) = static_cast<float>(number); return TRUE;
        case VT_R8: *static_cast<double*>(value) = static_cast<double>(number); return TRUE;
        }
    }

    const std::size_t size = SizeOf(type);
    Variant converted;
    if (stored.vt == VT_NULL && type == VT_CY) converted.vt = VT_CY;
    else if (!size || FAILED(::VariantChangeType(&converted, &stored, 0, type))) return FALSE;
    if (type == VT_BOOL) *static_cast<BOOL*>(value) = converted.boolVal;
    else std::memcpy(value, &converted.cyVal, size);
    return TRUE;
}

BOOL Store(VARTYPE type, const void* value, VARIANT& result) {
    if (IsText(type)) {
        const CString& text = *static_cast<const CString*>(value);
        result.vt = VT_BSTR;
        result.bstrVal = ::SysAllocStringLen(text.GetString(), text.GetLength());
        if (!result.bstrVal) AfxThrowMemoryException();
        return TRUE;
    }
    const std::size_t size = SizeOf(type);
    if (!size) return FALSE;
    result.vt = type;
    // Only the lower half of a BOOL counts, as in Microsoft's DLL.
    if (type == VT_BOOL) result.boolVal = static_cast<VARIANT_BOOL>(*static_cast<const BOOL*>(value));
    else std::memcpy(&result.cyVal, value, size);
    return TRUE;
}

// The object of a VARIANT, which keeps its reference.
IUnknown* ObjectIn(const VARIANT& stored) {
    return stored.vt == VT_UNKNOWN || stored.vt == VT_DISPATCH ? stored.punkVal : nullptr;
}

BOOL IsSameObject(IUnknown* first, IUnknown* second, REFIID iid) {
    if (first == second) return TRUE;
    if (!first || !second) return FALSE;
    const auto query = [&iid](IUnknown* object) {
        IUnknown* result = nullptr;
        if (FAILED(object->QueryInterface(iid, reinterpret_cast<void**>(&result)))) result = nullptr;
        return Pointer<IUnknown>(result);
    };
    const Pointer<IUnknown> one = query(first);
    return one && one == query(second);
}

// CBlobProperty as declared in the DLL; only its interface matters here. It
// does not free its memory.
class BlobProperty {
public:
    explicit BlobProperty(HGLOBAL blob) {
        void* memory = impl___2_YAPEAX_K_Z(objectSize);
        object_.reset(static_cast<IUnknown*>(impl___0CBlobProperty__QEAA_PEAX_Z(memory, blob)));
    }
    IUnknown* Object() const { return object_.get(); }
    HGLOBAL Memory() const { return impl__GetBlob_CBlobProperty__QEAAPEAXXZ(object_.get()); }

private:
    // The table, the reference count and the handle.
    static constexpr std::size_t objectSize = 3 * sizeof(void*);
    Pointer<IUnknown> object_;
};

struct FreeMemory {
    void operator()(void* memory) const { ::GlobalFree(memory); }
};
using Memory = std::unique_ptr<void, FreeMemory>;

// A blob starts with the number of its bytes. Nothing comes back for an empty
// or damaged one.
HGLOBAL CopyBlob(HGLOBAL source) {
    const SIZE_T available = source ? ::GlobalSize(source) : 0;
    if (available < sizeof(DWORD)) return nullptr;
    const void* bytes = ::GlobalLock(source);
    if (!bytes) return nullptr;
    DWORD count;
    std::memcpy(&count, bytes, sizeof(count));
    HGLOBAL result = nullptr;
    if (count && count <= available - sizeof(count)) {
        result = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(count) + static_cast<SIZE_T>(count));
        if (void* target = result ? ::GlobalLock(result) : nullptr) {
            std::memcpy(target, bytes, sizeof(count) + static_cast<SIZE_T>(count));
            ::GlobalUnlock(result);
        }
    }
    ::GlobalUnlock(source);
    return result;
}

void RequireArguments(const void* name, const void* value) {
    if (!name || !value) AfxThrowInvalidArgException();
}
}  // namespace

class CPropbagPropExchange final : public CPropExchange {
public:
    CPropbagPropExchange(IPropertyBag* bag, IErrorLog* log, BOOL loading, BOOL saveAll)
        : CPropExchange(loading), m_lpPropBag(bag), m_lpErrorLog(log), m_bSaveAllProperties(saveAll) {
        if (bag) bag->AddRef();
        if (log) log->AddRef();
    }
    ~CPropbagPropExchange() override {
        if (m_lpPropBag) m_lpPropBag->Release();
        if (m_lpErrorLog) m_lpErrorLog->Release();
    }
    static void operator delete(void* object) { impl___3_YAXPEAX_Z(object); }
    static void* operator new(std::size_t, void* place) { return place; }
    static void operator delete(void*, void*) {}

    BOOL ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) override;
    BOOL ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) override;
    BOOL ExchangeFontProp(LPCWSTR name, CFontHolder& holder, const FONTDESC* description, LPFONTDISP ambient) override;
    BOOL ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) override;

private:
    BOOL Read(LPCWSTR name, VARIANT& result) {
        return m_lpPropBag && SUCCEEDED(m_lpPropBag->Read(name, &result, m_lpErrorLog));
    }
    BOOL Write(LPCWSTR name, VARIANT& value) {
        return m_lpPropBag && SUCCEEDED(m_lpPropBag->Write(name, &value));
    }
    // The bag gets the object without a reference of its own.
    BOOL WriteObject(LPCWSTR name, IUnknown* object) {
        VARIANT value{};
        value.vt = VT_UNKNOWN;
        value.punkVal = object;
        return Write(name, value);
    }

    IPropertyBag* m_lpPropBag;
    IErrorLog* m_lpErrorLog;
    BOOL m_bSaveAllProperties;
};

BOOL CPropbagPropExchange::ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) {
    RequireArguments(name, value);
    type = BagType(type);

    if (m_bLoading) {
        Variant stored(type == VT_LPSTR ? VARTYPE(VT_BSTR) : type);
        if (Read(name, stored) && Load(stored, type, value)) return TRUE;
        return preset && CopyDefault(type, value, preset);
    }

    if (!m_bSaveAllProperties && preset && IsDefault(type, value, preset)) return TRUE;
    Variant stored;
    return Store(type, value, stored) && Write(name, stored);
}

BOOL CPropbagPropExchange::ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) {
    RequireArguments(name, blob);
    if (!m_bLoading) return WriteObject(name, BlobProperty(*blob).Object());

    // The bag loads its data into the object it gets. The old memory lives on
    // until the end because it may be the default too.
    const Memory old(std::exchange(*blob, nullptr));
    const BlobProperty property(nullptr);
    Variant stored(VT_UNKNOWN);
    stored.punkVal = property.Object();
    stored.punkVal->AddRef();
    const BOOL found = Read(name, stored);
    Memory loaded(property.Memory());
    if (found) {
        *blob = loaded.release();
        return TRUE;
    }
    *blob = CopyBlob(preset);
    return *blob != nullptr;
}

BOOL CPropbagPropExchange::ExchangeFontProp(LPCWSTR name, CFontHolder& holder, const FONTDESC* description,
                                            LPFONTDISP ambient) {
    RequireArguments(name, &holder);
    if (!m_bLoading) {
        IFont* font = reinterpret_cast<IFont*>(holder.m_pFont);
        return !font || (!m_bSaveAllProperties && IsDefaultFont(font, description, ambient)) || WriteObject(name, font);
    }

    Variant stored(VT_UNKNOWN);
    if (Read(name, stored)) {
        if (Pointer<IFont> font = Query<IFont>(ObjectIn(stored))) {
            impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(&holder, font.release());  // the holder takes the reference
            return TRUE;
        }
    }
    const FONTDESC standard = DefaultFont();
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
        &holder, description ? description : &standard, ambient);
    return FALSE;
}

BOOL CPropbagPropExchange::ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) {
    RequireArguments(name, object);
    if (!m_bLoading) {
        if (!*object) return TRUE;
        const BOOL same = IsSameObject(*object, preset, iid);
        return (same && !m_bSaveAllProperties) || WriteObject(name, *object);
    }

    if (IUnknown* old = std::exchange(*object, nullptr)) old->Release();
    const auto take = [&](IUnknown* source) {
        if (source && SUCCEEDED(source->QueryInterface(iid, reinterpret_cast<void**>(object)))) return TRUE;
        *object = nullptr;
        return FALSE;
    };
    Variant stored(VT_UNKNOWN);
    if (Read(name, stored) && take(ObjectIn(stored))) return TRUE;
    // Without a default no object is a good result.
    return !preset || take(preset);
}

namespace {
CPropbagPropExchange* Self(void* object) { return static_cast<CPropbagPropExchange*>(object); }
}  // namespace

// Symbol: ??0CPropbagPropExchange@@QEAA@PEAUIPropertyBag@@PEAUIErrorLog@@HH@Z
extern "C" void* MS_ABI impl___0CPropbagPropExchange__QEAA_PEAUIPropertyBag__PEAUIErrorLog__HH_Z(
    void* pThis, IPropertyBag* pPropBag, IErrorLog* pErrorLog, int bLoading, int bSaveAllProperties) {
    return new (pThis) CPropbagPropExchange(pPropBag, pErrorLog, bLoading, bSaveAllProperties);
}

// Symbol: ??1CPropbagPropExchange@@UEAA@XZ
extern "C" void MS_ABI impl___1CPropbagPropExchange__UEAA_XZ(void* pThis) {
    Self(pThis)->CPropbagPropExchange::~CPropbagPropExchange();
}

// Symbol: ?ExchangeBlobProp@CPropbagPropExchange@@UEAAHPEB_WPEAPEAXPEAX@Z
extern "C" int MS_ABI impl__ExchangeBlobProp_CPropbagPropExchange__UEAAHPEB_WPEAPEAXPEAX_Z(
    void* pThis, const wchar_t* pszPropName, HGLOBAL* phBlob, HGLOBAL hBlobDefault) {
    return Self(pThis)->CPropbagPropExchange::ExchangeBlobProp(pszPropName, phBlob, hBlobDefault);
}

// Symbol: ?ExchangeFontProp@CPropbagPropExchange@@UEAAHPEB_WAEAVCFontHolder@@PEBUtagFONTDESC@@PEAUIFontDisp@@@Z
extern "C" int MS_ABI impl__ExchangeFontProp_CPropbagPropExchange__UEAAHPEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
    void* pThis, const wchar_t* pszPropName, void* pFontHolder, const FONTDESC* pFontDesc, IFontDisp* pFontDispAmbient) {
    return Self(pThis)->CPropbagPropExchange::ExchangeFontProp(
        pszPropName, *static_cast<CFontHolder*>(pFontHolder), pFontDesc, pFontDispAmbient);
}

// Symbol: ?ExchangePersistentProp@CPropbagPropExchange@@UEAAHPEB_WPEAPEAUIUnknown@@AEBU_GUID@@PEAU2@@Z
extern "C" int MS_ABI impl__ExchangePersistentProp_CPropbagPropExchange__UEAAHPEB_WPEAPEAUIUnknown__AEBU_GUID__PEAU2__Z(
    void* pThis, const wchar_t* pszPropName, IUnknown** ppUnk, const GUID* piid, IUnknown* pUnkDefault) {
    return Self(pThis)->CPropbagPropExchange::ExchangePersistentProp(pszPropName, ppUnk, *piid, pUnkDefault);
}

// Symbol: ?ExchangeProp@CPropbagPropExchange@@UEAAHPEB_WGPEAXPEBX@Z
extern "C" int MS_ABI impl__ExchangeProp_CPropbagPropExchange__UEAAHPEB_WGPEAXPEBX_Z(
    void* pThis, const wchar_t* pszPropName, unsigned short vtProp, void* pvProp, const void* pvDefault) {
    return Self(pThis)->CPropbagPropExchange::ExchangeProp(pszPropName, vtProp, pvProp, pvDefault);
}
