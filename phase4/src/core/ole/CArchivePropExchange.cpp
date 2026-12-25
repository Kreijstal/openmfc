// CArchivePropExchange: writes the properties of a control to an archive and
// reads them back (IPersistStreamInit and IPersistStorage of COleControl).
//
// The properties follow each other without names, so a property is always
// written, also one that has its default value. Fonts, pictures and other
// objects start with a byte that says whether data follows: the class and what
// IPersistStream wrote.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <ocidl.h>
#include <olectl.h>

#include <algorithm>
#include <cstring>
#include <memory>
#include <new>
#include <utility>
#include <vector>

#include "core/ole/PropExchange.h"

// core/ole/CArchiveStream.cpp
extern "C" void* MS_ABI impl___0CArchiveStream__QEAA_PEAVCArchive___Z(void* pThis, CArchive* pArchive);
// core/ole/CFontHolder.cpp
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font);
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
    void* self, const void* pFontDesc, void* pFontDispAmbient);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);

namespace {

constexpr BYTE kStoredObject = 0;
constexpr BYTE kDefaultObject = 0xFF;
constexpr int kGenericException = 1;          // CArchiveException::genericException

// Names of the standard classes in old streams.
constexpr CLSID kOldFontClass = {0xFB8F0823, 0x0164, 0x101B, {0x84, 0xED, 0x08, 0x00, 0x2B, 0x2E, 0xC7, 0x13}};
constexpr CLSID kOldPictureClass = {0xFB8F0824, 0x0164, 0x101B, {0x84, 0xED, 0x08, 0x00, 0x2B, 0x2E, 0xC7, 0x13}};

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using Pointer = std::unique_ptr<T, ReleaseInterface>;

template<class T> Pointer<T> Query(IUnknown* object, REFIID iid = __uuidof(T)) {
    T* result = nullptr;
    if (!object || FAILED(object->QueryInterface(iid, reinterpret_cast<void**>(&result)))) result = nullptr;
    return Pointer<T>(result);
}

// IPersistStreamInit begins with the functions of IPersistStream.
Pointer<IPersistStream> QueryPersistence(IUnknown* object) {
    Pointer<IPersistStream> persist = Query<IPersistStream>(object);
    return persist ? std::move(persist) : Query<IPersistStream>(object, IID_IPersistStreamInit);
}

BOOL IsSameObject(IUnknown* first, IUnknown* second) {
    if (first == second) return TRUE;
    if (!first || !second) return FALSE;
    const Pointer<IUnknown> firstIdentity = Query<IUnknown>(first), secondIdentity = Query<IUnknown>(second);
    return firstIdentity == secondIdentity;
}

[[noreturn]] void ThrowObjectError() {
    AfxThrowArchiveException(kGenericException, nullptr);
    std::abort();
}

// CArchiveStream lets an object use the archive as a stream.
class ArchiveStream {
public:
    explicit ArchiveStream(CArchive& archive) { impl___0CArchiveStream__QEAA_PEAVCArchive___Z(storage_, &archive); }
    IStream* get() { return reinterpret_cast<IStream*>(storage_); }

private:
    struct Layout : IStream {
        CArchive* archive;
    };
    alignas(Layout) BYTE storage_[sizeof(Layout)];
};

void Write(CArchive& archive, const CLSID& type) { archive.Write(&type, sizeof(type)); }

CLSID ReadClass(CArchive& archive) {
    CLSID type;
    archive >> type.Data1 >> type.Data2 >> type.Data3;
    archive.EnsureRead(type.Data4, sizeof(type.Data4));
    return type;
}

// The byte and the data of an object.
void StoreObject(CArchive& archive, IPersistStream* persist) {
    archive << kStoredObject;
    CLSID type;
    if (FAILED(persist->GetClassID(&type))) ThrowObjectError();
    Write(archive, type);
    if (FAILED(persist->Save(ArchiveStream(archive).get(), TRUE))) ThrowObjectError();
}

HRESULT CreateObject(REFCLSID type, REFIID iid, void** object) {
    return ::CoCreateInstance(type, nullptr, CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER, iid, object);
}

Pointer<IUnknown> LoadObject(CArchive& archive, REFCLSID type, REFIID iid) {
    ArchiveStream stream(archive);
    IUnknown* created = nullptr;
    void** const result = reinterpret_cast<void**>(&created);
    if (type == CLSID_StdPicture || type == kOldPictureClass) {
        if (FAILED(::OleLoadPicture(stream.get(), 0, FALSE, iid, result)) || !created) ThrowObjectError();
        return Pointer<IUnknown>(created);
    }
    // A class that refuses to create an object is asked a second time.
    if (FAILED(CreateObject(type, iid, result)) && FAILED(CreateObject(type, iid, result))) ThrowObjectError();
    if (!created) ThrowObjectError();
    Pointer<IUnknown> object(created);
    const Pointer<IPersistStream> persist = QueryPersistence(created);
    if (!persist || FAILED(persist->Load(stream.get()))) ThrowObjectError();
    return object;
}

// --- Blobs: a count, then as many bytes ---------------------------------------

void StoreBlob(CArchive& archive, HGLOBAL blob) {
    DWORD count = 0;
    const SIZE_T size = blob ? ::GlobalSize(blob) : 0;
    const BYTE* memory = size >= sizeof(count) ? static_cast<const BYTE*>(::GlobalLock(blob)) : nullptr;
    if (!memory) {
        archive << count;
        return;
    }
    // A count that is too large is written as the memory really is.
    std::memcpy(&count, memory, sizeof(count));
    count = static_cast<DWORD>((std::min<SIZE_T>)(count, size - sizeof(count)));
    try {
        archive << count;
        archive.Write(memory + sizeof(count), count);
    } catch (...) {
        ::GlobalUnlock(blob);
        throw;
    }
    ::GlobalUnlock(blob);
}

// The memory grows with the data that is really there: the count of a damaged
// archive can be anything.
HGLOBAL LoadBlob(CArchive& archive) {
    constexpr DWORD step = 0x10000;
    DWORD count;
    archive >> count;
    std::vector<BYTE> bytes(sizeof(count));
    std::memcpy(bytes.data(), &count, sizeof(count));
    for (DWORD left = count; left;) {
        const DWORD part = (std::min)(left, step);
        const std::size_t end = bytes.size();
        bytes.resize(end + part);
        archive.EnsureRead(bytes.data() + end, part);
        left -= part;
    }
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    void* memory = blob ? ::GlobalLock(blob) : nullptr;
    if (!memory) {
        if (blob) ::GlobalFree(blob);
        AfxThrowMemoryException();
        return nullptr;
    }
    std::memcpy(memory, bytes.data(), bytes.size());
    ::GlobalUnlock(blob);
    return blob;
}

// --- Fonts --------------------------------------------------------------------

FONTDESC DefaultFont() {
    static wchar_t name[] = L"MS Shell Dlg";
    FONTDESC font = {sizeof(font), name};
    font.cySize.int64 = 12 * 10000;
    font.sWeight = FW_NORMAL;
    font.sCharset = DEFAULT_CHARSET;
    return font;
}

BOOL Matches(IFont* font, const FONTDESC& description) {
    BOOL flag = FALSE;
    font->get_Italic(&flag);
    if (flag != description.fItalic) return FALSE;
    font->get_Underline(&(flag = FALSE));
    if (flag != description.fUnderline) return FALSE;
    font->get_Strikethrough(&(flag = FALSE));
    if (flag != description.fStrikethrough) return FALSE;
    short number = 0;
    font->get_Charset(&number);
    if (number != description.sCharset) return FALSE;
    font->get_Weight(&(number = 0));
    if (number != description.sWeight) return FALSE;
    CY size = {};
    font->get_Size(&size);
    if (size.int64 != description.cySize.int64) return FALSE;
    BSTR name = nullptr;
    font->get_Name(&name);
    const CString text(name);
    ::SysFreeString(name);
    return text == CString(description.lpstrName);
}

// The font of the container counts before the font of the control.
BOOL IsDefaultFont(IFont* font, const FONTDESC* description, IFontDisp* ambient) {
    if (ambient) {
        const Pointer<IFont> other = Query<IFont>(ambient);
        return other && other->IsEqual(font) == S_OK;
    }
    return Matches(font, description ? *description : DefaultFont());
}

// A font that cannot be read is replaced by the default.
Pointer<IFont> LoadFont(CArchive& archive) {
    ArchiveStream stream(archive);
    CLSID type;
    if (FAILED(::ReadClassStm(stream.get(), &type))) return nullptr;
    IFont* created = nullptr;
    void** const result = reinterpret_cast<void**>(&created);
    const HRESULT status = type == CLSID_StdFont || type == kOldFontClass
        ? ::OleCreateFontIndirect(nullptr, IID_IFont, result) : CreateObject(type, IID_IFont, result);
    Pointer<IFont> font(SUCCEEDED(status) ? created : nullptr);
    const Pointer<IPersistStream> persist = Query<IPersistStream>(font.get());
    if (!persist || FAILED(persist->Load(stream.get()))) return nullptr;
    return font;
}

}  // namespace

class CArchivePropExchange final : public CPropExchange {
public:
    explicit CArchivePropExchange(CArchive& archive) : CPropExchange(archive.IsLoading()), m_ar(archive) {}
    static void operator delete(void* object) { impl___3_YAXPEAX_Z(object); }
    static void* operator new(std::size_t, void* place) { return place; }
    static void operator delete(void*, void*) {}

    BOOL ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) override;
    BOOL ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) override;
    BOOL ExchangeFontProp(LPCWSTR name, CFontHolder& holder, const FONTDESC* description, LPFONTDISP ambient) override;
    BOOL ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) override;

private:
    template<class T> void Exchange(void* value) {
        if (m_bLoading) m_ar >> *static_cast<T*>(value);
        else m_ar << *static_cast<const T*>(value);
    }

    // Whether the next object was stored with its data.
    BOOL HasStoredObject() {
        BYTE kind;
        m_ar >> kind;
        return kind != kDefaultObject;
    }

    CArchive& m_ar;
};

// Types that a control cannot have are accepted, but nothing is stored.
BOOL CArchivePropExchange::ExchangeProp(LPCWSTR, VARTYPE type, void* value, const void*) {
    switch (type) {
    case VT_UI1: Exchange<BYTE>(value); break;
    case VT_I2: Exchange<short>(value); break;
    case VT_I4: Exchange<long>(value); break;
    case VT_R4: Exchange<float>(value); break;
    case VT_R8: Exchange<double>(value); break;
    case VT_CY:
        Exchange<unsigned long>(&static_cast<CY*>(value)->Lo);
        Exchange<long>(&static_cast<CY*>(value)->Hi);
        break;
    case VT_BOOL: {
        BOOL& flag = *static_cast<BOOL*>(value);
        BYTE stored = static_cast<BYTE>(flag);
        if (m_bLoading) flag = FALSE;
        Exchange<BYTE>(&stored);
        if (m_bLoading) flag = stored;
        break;
    }
    case VT_BSTR:
    case VT_LPSTR: Exchange<CString>(value); break;
    }
    return TRUE;
}

BOOL CArchivePropExchange::ExchangeBlobProp(LPCWSTR, HGLOBAL* blob, HGLOBAL) {
    if (!m_bLoading) {
        StoreBlob(m_ar, *blob);
        return TRUE;
    }
    if (HGLOBAL old = std::exchange(*blob, nullptr)) ::GlobalFree(old);
    *blob = LoadBlob(m_ar);
    return TRUE;
}

BOOL CArchivePropExchange::ExchangeFontProp(LPCWSTR, CFontHolder& holder, const FONTDESC* description,
                                            LPFONTDISP ambient) {
    if (!m_bLoading) {
        IFont* font = reinterpret_cast<IFont*>(holder.m_pFont);
        const Pointer<IPersistStream> persist =
            font && !IsDefaultFont(font, description, ambient) ? Query<IPersistStream>(font) : nullptr;
        if (persist) StoreObject(m_ar, persist.get());
        else m_ar << kDefaultObject;
        return TRUE;
    }

    if (Pointer<IFont> font = HasStoredObject() ? LoadFont(m_ar) : nullptr) {
        impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(&holder, font.release());   // takes the reference
        return TRUE;
    }
    const FONTDESC standard = DefaultFont();
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
        &holder, description ? description : &standard, ambient);
    return TRUE;
}

BOOL CArchivePropExchange::ExchangePersistentProp(LPCWSTR, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) {
    if (!m_bLoading) {
        if (IsSameObject(*object, preset)) {
            m_ar << kDefaultObject;
        } else if (const Pointer<IPersistStream> persist = QueryPersistence(*object)) {
            StoreObject(m_ar, persist.get());
        } else {
            // Microsoft's DLL reports an error here even for no object at all,
            // although it writes data that can be read again.
            m_ar << kStoredObject;
            if (!*object) Write(m_ar, CLSID_NULL);
            ThrowObjectError();
        }
        return TRUE;
    }

    if (IUnknown* old = std::exchange(*object, nullptr)) old->Release();
    if (!HasStoredObject()) {
        if (preset && FAILED(preset->QueryInterface(iid, reinterpret_cast<void**>(object)))) *object = nullptr;
        return TRUE;
    }
    const CLSID type = ReadClass(m_ar);
    if (type != CLSID_NULL) *object = LoadObject(m_ar, type, iid).release();
    return TRUE;
}

namespace {
CArchivePropExchange* Self(void* object) { return static_cast<CArchivePropExchange*>(object); }
}  // namespace

// Symbol: ??0CArchivePropExchange@@QEAA@AEAVCArchive@@@Z
extern "C" void* MS_ABI impl___0CArchivePropExchange__QEAA_AEAVCArchive___Z(void* pThis, CArchive* pArchive) {
    return new (pThis) CArchivePropExchange(*pArchive);
}

// Symbol: ?ExchangeBlobProp@CArchivePropExchange@@UEAAHPEB_WPEAPEAXPEAX@Z
extern "C" int MS_ABI impl__ExchangeBlobProp_CArchivePropExchange__UEAAHPEB_WPEAPEAXPEAX_Z(
    void* pThis, const wchar_t* pszPropName, HGLOBAL* phBlob, HGLOBAL hBlobDefault) {
    return Self(pThis)->CArchivePropExchange::ExchangeBlobProp(pszPropName, phBlob, hBlobDefault);
}

// Symbol: ?ExchangeFontProp@CArchivePropExchange@@UEAAHPEB_WAEAVCFontHolder@@PEBUtagFONTDESC@@PEAUIFontDisp@@@Z
extern "C" int MS_ABI impl__ExchangeFontProp_CArchivePropExchange__UEAAHPEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
    void* pThis, const wchar_t* pszPropName, void* pFontHolder, const FONTDESC* pFontDesc, IFontDisp* pFontDispAmbient) {
    return Self(pThis)->CArchivePropExchange::ExchangeFontProp(
        pszPropName, *static_cast<CFontHolder*>(pFontHolder), pFontDesc, pFontDispAmbient);
}

// Symbol: ?ExchangePersistentProp@CArchivePropExchange@@UEAAHPEB_WPEAPEAUIUnknown@@AEBU_GUID@@PEAU2@@Z
extern "C" int MS_ABI impl__ExchangePersistentProp_CArchivePropExchange__UEAAHPEB_WPEAPEAUIUnknown__AEBU_GUID__PEAU2__Z(
    void* pThis, const wchar_t* pszPropName, IUnknown** ppUnk, const GUID* piid, IUnknown* pUnkDefault) {
    return Self(pThis)->CArchivePropExchange::ExchangePersistentProp(pszPropName, ppUnk, *piid, pUnkDefault);
}

// Symbol: ?ExchangeProp@CArchivePropExchange@@UEAAHPEB_WGPEAXPEBX@Z
extern "C" int MS_ABI impl__ExchangeProp_CArchivePropExchange__UEAAHPEB_WGPEAXPEBX_Z(
    void* pThis, const wchar_t* pszPropName, unsigned short vtProp, void* pvProp, const void* pvDefault) {
    return Self(pThis)->CArchivePropExchange::ExchangeProp(pszPropName, vtProp, pvProp, pvDefault);
}
