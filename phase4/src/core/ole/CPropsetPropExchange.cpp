// CPropsetPropExchange: exchanges the properties of a control with a section
// of an OLE property set (COleControl::GetPropsetData and SetPropsetData).
//
// Each property gets the next number, and its name goes into the dictionary of
// the section. Fonts, pictures and other objects are stored as VT_BLOB with
// their class and the data of IPersistStream, or, when the object can describe
// itself as a property set, as a blob with that property set.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <ocidl.h>
#include <oleauto.h>
#include <olectl.h>

#include <cstring>
#include <memory>
#include <new>
#include <vector>

#include "core/ole/PropExchange.h"

// core/ole/CPropertySection.cpp
extern "C" int   MS_ABI impl__GetID_CPropertySection__QEAAHPEB_WPEAK_Z(void* pThis, const wchar_t* pszName, unsigned long* pdwPropID);
extern "C" void* MS_ABI impl__GetProperty_CPropertySection__QEAAPEAVCProperty__K_Z(void* pThis, unsigned long dwPropID);
extern "C" int   MS_ABI impl__SetName_CPropertySection__QEAAHKPEB_W_Z(void* pThis, unsigned long dwPropID, const wchar_t* pszName);
extern "C" int   MS_ABI impl__Set_CPropertySection__QEAAHKPEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType);
// core/ole/CProperty.cpp
extern "C" void* MS_ABI impl__Get_CProperty__QEAAPEAXPEAK_Z(void* pThis, unsigned long* pcb);
extern "C" void* MS_ABI impl__GetRawValue_CProperty__QEAAPEAXXZ(void* pThis);
extern "C" unsigned long MS_ABI impl__GetType_CProperty__QEAAKXZ(void* pThis);
// core/ole/CFontHolder.cpp
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font);
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
    void* self, const void* pFontDesc, void* pFontDispAmbient);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* ptr);

namespace {

constexpr DWORD kFirstProperty = 256;         // lower numbers have fixed meanings in some sets
constexpr DWORD kPropertySetBlob = 75;        // type of a blob that is a property set itself
constexpr DWORD kClassPosition = 8;           // of the class in the header of a property set

// Names of the standard classes in old property sets.
constexpr CLSID kOldFontClass = {0xFB8F0823, 0x0164, 0x101B, {0x84, 0xED, 0x08, 0x00, 0x2B, 0x2E, 0xC7, 0x13}};
constexpr CLSID kOldPictureClass = {0xFB8F0824, 0x0164, 0x101B, {0x84, 0xED, 0x08, 0x00, 0x2B, 0x2E, 0xC7, 0x13}};
constexpr wchar_t kPropertySetFormat[] = L"{FB8F0821-0164-101B-84ED-08002B2EC713}";

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using Pointer = std::unique_ptr<T, ReleaseInterface>;

template<class T> Pointer<T> Query(IUnknown* object) {
    T* result = nullptr;
    if (!object || FAILED(object->QueryInterface(__uuidof(T), reinterpret_cast<void**>(&result)))) result = nullptr;
    return Pointer<T>(result);
}

struct FreeString {
    void operator()(OLECHAR* text) const { ::SysFreeString(text); }
};
using String = std::unique_ptr<OLECHAR, FreeString>;

void Release(IUnknown*& object) {
    if (IUnknown* old = object) {
        object = nullptr;
        old->Release();
    }
}

// --- Blobs: a count, then as many bytes ---------------------------------------

using Bytes = std::vector<BYTE>;

Bytes CountedBytes(const void* data, DWORD size) {
    Bytes result(sizeof(DWORD) + size);
    std::memcpy(result.data(), &size, sizeof(size));
    if (size) std::memcpy(result.data() + sizeof(size), data, size);
    return result;
}

// FALSE when the memory is smaller than its count says.
BOOL ReadBlobHandle(HGLOBAL blob, Bytes& bytes) {
    bytes = CountedBytes(nullptr, 0);
    if (!blob) return TRUE;
    BOOL result = FALSE;
    const SIZE_T size = ::GlobalSize(blob);
    if (const void* memory = size >= sizeof(DWORD) ? ::GlobalLock(blob) : nullptr) {
        DWORD count;
        std::memcpy(&count, memory, sizeof(count));
        if (count <= size - sizeof(count)) {
            const BYTE* start = static_cast<const BYTE*>(memory);
            bytes.assign(start, start + sizeof(count) + count);
            result = TRUE;
        }
        ::GlobalUnlock(blob);
    }
    return result;
}

// An empty blob has no handle.
HGLOBAL CreateBlobHandle(const Bytes& bytes) {
    if (bytes.size() <= sizeof(DWORD)) return nullptr;
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (void* memory = blob ? ::GlobalLock(blob) : nullptr) {
        std::memcpy(memory, bytes.data(), bytes.size());
        ::GlobalUnlock(blob);
    }
    return blob;
}

// --- Simple values ------------------------------------------------------------

BOOL IsText(VARTYPE type) { return type == VT_BSTR || type == VT_LPSTR; }

std::size_t SizeOf(VARTYPE type) {
    switch (type) {
    case VT_UI1: return sizeof(BYTE);
    case VT_I2: return sizeof(short);
    case VT_I4: return sizeof(long);
    case VT_BOOL: return sizeof(BOOL);
    case VT_R4: return sizeof(float);
    case VT_R8: return sizeof(double);
    case VT_CY: return sizeof(CY);
    default: return 0;
    }
}

// PX_String passes a CString as default with VT_BSTR and a literal with VT_LPSTR.
const wchar_t* DefaultText(VARTYPE type, const void* preset) {
    return type == VT_BSTR ? static_cast<const CString*>(preset)->GetString() : static_cast<const wchar_t*>(preset);
}

BOOL CopyDefault(VARTYPE type, void* value, const void* preset) {
    if (IsText(type)) {
        *static_cast<CString*>(value) = DefaultText(type, preset);
        return TRUE;
    }
    const std::size_t size = SizeOf(type);
    std::memcpy(value, preset, size);
    return size != 0;
}

// Numbers are compared as they are stored: 0.0 and -0.0 are different.
BOOL IsDefault(VARTYPE type, const void* value, const void* preset) {
    if (IsText(type))
        return std::wcscmp(static_cast<const CString*>(value)->GetString(), DefaultText(type, preset)) == 0;
    const std::size_t size = type == VT_UI1 ? 0 : SizeOf(type);
    return size && std::memcmp(value, preset, size) == 0;
}

// A property found in the section. Its data belongs to the section. One without
// a value counts as missing.
struct StoredValue {
    const BYTE* data = nullptr;
    DWORD size = 0;  // without the count of a counted type
    DWORD type = VT_EMPTY;

    explicit operator bool() const { return data != nullptr; }

    BOOL IsCounted() const { return type == VT_BSTR || type == VT_BLOB || type == kPropertySetBlob; }

    CString Text() const {
        const std::size_t characters = size / sizeof(wchar_t);
        switch (type) {
        case VT_LPSTR: {
            const char* text = reinterpret_cast<const char*>(data);
            return CString(CStringA(text, static_cast<int>(strnlen(text, size))));
        }
        case VT_LPWSTR: return WideText(data, characters);
        case VT_BSTR: return WideText(data + sizeof(DWORD), characters);
        default: return CString();
        }
    }

    // The value as a blob: the count is at its start, whatever the type is.
    BOOL ReadBlob(Bytes& bytes) const {
        const std::size_t available = size + (IsCounted() ? sizeof(DWORD) : 0);
        DWORD count;
        if (available < sizeof(count)) return FALSE;
        std::memcpy(&count, data, sizeof(count));
        if (count > available - sizeof(count)) return FALSE;
        bytes.assign(data, data + sizeof(count) + count);
        return TRUE;
    }

    BOOL Number(VARIANT& result) const {
        result = {};
        if (size < SizeOfNumber()) return FALSE;
        result.vt = static_cast<VARTYPE>(type);
        switch (type) {
        case VT_I2:
        case VT_BOOL:
        case VT_I4:
        case VT_R4:
        case VT_R8:
        case VT_CY: std::memcpy(&result.cyVal, data, SizeOfNumber()); return TRUE;
        default: result.vt = VT_EMPTY; return FALSE;
        }
    }

private:
    std::size_t SizeOfNumber() const { return type == VT_BOOL ? sizeof(VARIANT_BOOL) : SizeOf(static_cast<VARTYPE>(type)); }

    static CString WideText(const BYTE* text, std::size_t characters) {
        const wchar_t* start = reinterpret_cast<const wchar_t*>(text);
        return CString(start, static_cast<int>(wcsnlen(start, characters)));
    }
};

BOOL Load(const StoredValue& stored, VARTYPE type, void* value) {
    if (IsText(type)) {
        *static_cast<CString*>(value) = stored.Text();
        return TRUE;
    }
    if (type == VT_UI1 || !SizeOf(type)) return FALSE;

    VARIANT source, result = {};
    String text;
    if (type == VT_BOOL && (stored.type == VT_LPSTR || stored.type == VT_LPWSTR)) {
        text.reset(::SysAllocString(stored.Text().GetString()));
        source = {};
        source.vt = VT_BSTR;
        source.bstrVal = text.get();
    } else if (!stored.Number(source)) {
        return FALSE;
    }
    if (FAILED(::VariantChangeType(&result, &source, 0, type))) return FALSE;
    if (type == VT_BOOL) *static_cast<BOOL*>(value) = result.boolVal != VARIANT_FALSE;
    else std::memcpy(value, &result.cyVal, SizeOf(type));
    return TRUE;
}

// --- Objects ------------------------------------------------------------------

Pointer<IStream> CreateMemoryStream() {
    IStream* stream = nullptr;
    return Pointer<IStream>(SUCCEEDED(::CreateStreamOnHGlobal(nullptr, TRUE, &stream)) ? stream : nullptr);
}

BOOL Seek(IStream* stream, LONGLONG position) {
    LARGE_INTEGER target;
    target.QuadPart = position;
    return SUCCEEDED(stream->Seek(target, STREAM_SEEK_SET, nullptr));
}

// A stream that holds the bytes of a blob without the count.
Pointer<IStream> OpenBlob(const Bytes& bytes) {
    Pointer<IStream> stream = CreateMemoryStream();
    const ULONG size = static_cast<ULONG>(bytes.size() - sizeof(DWORD));
    ULARGE_INTEGER end;
    end.QuadPart = size;
    ULONG written = 0;
    if (!stream || FAILED(stream->SetSize(end)) ||
        FAILED(stream->Write(bytes.data() + sizeof(DWORD), size, &written)) || written != size || !Seek(stream.get(), 0))
        return nullptr;
    return stream;
}

BOOL ReadAll(IStream* stream, Bytes& bytes) {
    STATSTG information;
    if (FAILED(stream->Stat(&information, STATFLAG_NONAME)) || information.cbSize.HighPart || !Seek(stream, 0)) return FALSE;
    const DWORD size = information.cbSize.LowPart;
    bytes.assign(sizeof(DWORD) + static_cast<std::size_t>(size), 0);
    std::memcpy(bytes.data(), &size, sizeof(size));
    ULONG read = 0;
    return SUCCEEDED(stream->Read(bytes.data() + sizeof(DWORD), size, &read)) && read == size;
}

FORMATETC PropertySetFormat() {
    static const CLIPFORMAT format = static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(kPropertySetFormat));
    return {format, nullptr, DVASPECT_CONTENT, -1, TYMED_ISTREAM};
}

BOOL SaveAsPropertySet(IUnknown* object, Bytes& bytes) {
    const Pointer<IDataObject> data = Query<IDataObject>(object);
    FORMATETC format = PropertySetFormat();
    STGMEDIUM medium = {};
    if (!data || FAILED(data->GetData(&format, &medium))) return FALSE;
    const BOOL result = medium.tymed == TYMED_ISTREAM && medium.pstm && ReadAll(medium.pstm, bytes);
    ::ReleaseStgMedium(&medium);
    return result;
}

BOOL SaveAsStream(IUnknown* object, Bytes& bytes) {
    const Pointer<IPersistStream> persist = Query<IPersistStream>(object);
    const Pointer<IStream> stream = persist ? CreateMemoryStream() : nullptr;
    CLSID type;
    return stream && SUCCEEDED(persist->GetClassID(&type)) && SUCCEEDED(::WriteClassStm(stream.get(), type)) &&
           SUCCEEDED(persist->Save(stream.get(), TRUE)) && ReadAll(stream.get(), bytes);
}

FONTDESC DefaultFont() {
    static wchar_t name[] = L"MS Shell Dlg";
    FONTDESC font = {sizeof(font), name};
    font.cySize.int64 = 12 * 10000;
    font.sWeight = FW_NORMAL;
    font.sCharset = DEFAULT_CHARSET;
    return font;
}

HRESULT CreateFontObject(REFIID iid, void** object) {
    FONTDESC font = DefaultFont();
    return ::OleCreateFontIndirect(&font, iid, object);
}

HRESULT CreateObject(REFCLSID type, REFIID iid, void** object) {
    return ::CoCreateInstance(type, nullptr, CLSCTX_INPROC | CLSCTX_LOCAL_SERVER, iid, object);
}

// The class is in the header of the set. The object reads the set itself.
BOOL CreateFromPropertySet(IStream* stream, REFIID iid, IUnknown*& object) {
    CLSID type;
    if (!Seek(stream, kClassPosition) || FAILED(::ReadClassStm(stream, &type)) || !Seek(stream, 0)) return FALSE;

    HRESULT result;
    if (type == CLSID_StdFont || type == kOldFontClass) {
        result = CreateFontObject(iid, reinterpret_cast<void**>(&object));
    } else if (type == CLSID_StdPicture || type == kOldPictureClass) {
        PICTDESC empty = {sizeof(empty), static_cast<UINT>(PICTYPE_UNINITIALIZED)};
        result = ::OleCreatePictureIndirect(&empty, iid, FALSE, reinterpret_cast<void**>(&object));
    } else {
        result = CreateObject(type, iid, reinterpret_cast<void**>(&object));
    }
    if (FAILED(result)) {
        object = nullptr;
        return FALSE;
    }

    const Pointer<IDataObject> data = Query<IDataObject>(object);
    FORMATETC format = PropertySetFormat();
    STGMEDIUM medium = {TYMED_ISTREAM};
    medium.pstm = stream;
    if (data && SUCCEEDED(data->SetData(&format, &medium, FALSE))) return TRUE;
    Release(object);
    return FALSE;
}

// The class, then the data of the object. An object that cannot read its data
// stays in place although the result is FALSE.
BOOL LoadFromStream(IStream* stream, REFIID iid, IUnknown*& object) {
    CLSID type;
    if (FAILED(::ReadClassStm(stream, &type))) return FALSE;
    if (type == CLSID_StdPicture || type == kOldPictureClass) {
        if (SUCCEEDED(::OleLoadPicture(stream, 0, FALSE, iid, reinterpret_cast<void**>(&object)))) return TRUE;
        object = nullptr;
        return FALSE;
    }
    if (FAILED(CreateObject(type, iid, reinterpret_cast<void**>(&object)))) {
        object = nullptr;
        return FALSE;
    }
    const Pointer<IPersistStream> persist = Query<IPersistStream>(object);
    if (!persist) {
        Release(object);
        return FALSE;
    }
    return SUCCEEDED(persist->Load(stream));
}

Pointer<IFont> LoadFont(IStream* stream) {
    CLSID type;
    if (FAILED(::ReadClassStm(stream, &type))) return nullptr;
    IFont* created = nullptr;
    const HRESULT result = type == CLSID_StdFont || type == kOldFontClass
        ? CreateFontObject(IID_IFont, reinterpret_cast<void**>(&created))
        : CreateObject(type, IID_IFont, reinterpret_cast<void**>(&created));
    Pointer<IFont> font(SUCCEEDED(result) ? created : nullptr);
    const Pointer<IPersistStream> persist = Query<IPersistStream>(font.get());
    if (!persist || FAILED(persist->Load(stream))) return nullptr;
    return font;
}

BOOL Matches(IFont* font, const FONTDESC& description) {
    BOOL flag;
    short number;
    CY size;
    if (FAILED(font->get_Italic(&flag)) || flag != description.fItalic) return FALSE;
    if (FAILED(font->get_Underline(&flag)) || flag != description.fUnderline) return FALSE;
    if (FAILED(font->get_Strikethrough(&flag)) || flag != description.fStrikethrough) return FALSE;
    if (FAILED(font->get_Charset(&number)) || number != description.sCharset) return FALSE;
    if (FAILED(font->get_Weight(&number)) || number != description.sWeight) return FALSE;
    if (FAILED(font->get_Size(&size)) || size.int64 != description.cySize.int64) return FALSE;
    BSTR text = nullptr;
    if (FAILED(font->get_Name(&text))) return FALSE;
    const String name(text);
    return name && description.lpstrName && std::wcscmp(name.get(), description.lpstrName) == 0;
}

// The font of the container counts before the font of the control.
BOOL IsDefaultFont(IFont* font, const FONTDESC* description, IFontDisp* ambient) {
    if (ambient) {
        const Pointer<IFont> other = Query<IFont>(ambient);
        return other && other->IsEqual(font) == S_OK;
    }
    return Matches(font, description ? *description : DefaultFont());
}

}  // namespace

class CPropsetPropExchange final : public CPropExchange {
public:
    CPropsetPropExchange(void* section, IStorage* storage, BOOL loading)
        : CPropExchange(loading), section_(section), storage_(storage) {}
    static void operator delete(void* object) { impl___3_YAXPEAX_Z(object); }
    static void* operator new(std::size_t, void* place) { return place; }
    static void operator delete(void*, void*) {}

    BOOL ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) override;
    BOOL ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) override;
    BOOL ExchangeFontProp(LPCWSTR name, CFontHolder& font, const FONTDESC* description, LPFONTDISP ambient) override;
    BOOL ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) override;

private:
    // Each property takes a number, also one whose name is there already and
    // that is therefore not stored.
    BOOL AddName(LPCWSTR name, DWORD& id) {
        id = next_++;
        return impl__SetName_CPropertySection__QEAAHKPEB_W_Z(section_, id, name);
    }

    BOOL Store(DWORD id, const void* value, DWORD type) {
        return impl__Set_CPropertySection__QEAAHKPEAXK_Z(section_, id, const_cast<void*>(value), type);
    }

    StoredValue Find(LPCWSTR name) const {
        StoredValue result;
        DWORD id;
        void* property = impl__GetID_CPropertySection__QEAAHPEB_WPEAK_Z(section_, name, &id)
            ? impl__GetProperty_CPropertySection__QEAAPEAVCProperty__K_Z(section_, id) : nullptr;
        if (property && impl__GetRawValue_CProperty__QEAAPEAXXZ(property)) {
            result.data = static_cast<const BYTE*>(impl__Get_CProperty__QEAAPEAXPEAK_Z(property, &result.size));
            result.type = impl__GetType_CProperty__QEAAKXZ(property);
        }
        return result;
    }

    // The data of an object, and in type how it was written.
    Pointer<IStream> OpenObject(LPCWSTR name, DWORD& type) const {
        const StoredValue stored = Find(name);
        type = stored.type;
        Bytes bytes;
        if (!stored || (type != VT_BLOB && type != kPropertySetBlob) || !stored.ReadBlob(bytes)) return nullptr;
        return OpenBlob(bytes);
    }

    BOOL StoreObject(LPCWSTR name, IUnknown* object) {
        DWORD id;
        Bytes bytes;
        if (!AddName(name, id)) return FALSE;
        if (SaveAsPropertySet(object, bytes)) return Store(id, bytes.data(), kPropertySetBlob);
        return SaveAsStream(object, bytes) && Store(id, bytes.data(), VT_BLOB);
    }

    void* section_;
    IStorage* storage_;  // nothing is stored there
    DWORD next_ = kFirstProperty;
};

BOOL CPropsetPropExchange::ExchangeProp(LPCWSTR name, VARTYPE type, void* value, const void* preset) {
    if (m_bLoading) {
        if (const StoredValue stored = Find(name)) return Load(stored, type, value);
        return preset && CopyDefault(type, value, preset);
    }

    if (preset && IsDefault(type, value, preset)) return TRUE;
    DWORD id;
    if (!AddName(name, id)) return FALSE;
    switch (type) {
    case VT_BOOL: {
        const VARIANT_BOOL flag = *static_cast<const BOOL*>(value) ? VARIANT_TRUE : VARIANT_FALSE;
        return Store(id, &flag, type);
    }
    case VT_BSTR:
        return Store(id, static_cast<const CString*>(value)->GetString(), type);
    case VT_LPSTR:
        // Microsoft's DLL stores the wide text under a type for ANSI text.
        // Most texts are cut after the first character by this.
        return Store(id, static_cast<const CString*>(value)->GetString(), type);
    case VT_I2:
    case VT_I4:
    case VT_R4:
    case VT_R8:
    case VT_CY:
        return Store(id, value, type);
    default:
        // A property without a value.
        return Store(id, nullptr, type);
    }
}

BOOL CPropsetPropExchange::ExchangeBlobProp(LPCWSTR name, HGLOBAL* blob, HGLOBAL preset) {
    Bytes bytes;
    if (m_bLoading) {
        if (HGLOBAL old = *blob) {
            *blob = nullptr;
            ::GlobalFree(old);
        }
        const StoredValue stored = Find(name);
        if (stored ? !stored.ReadBlob(bytes) : !ReadBlobHandle(preset, bytes)) return FALSE;
        *blob = CreateBlobHandle(bytes);
        return *blob || bytes.size() <= sizeof(DWORD);
    }

    // The default does not matter here.
    DWORD id;
    return AddName(name, id) && ReadBlobHandle(*blob, bytes) && Store(id, bytes.data(), VT_BLOB);
}

BOOL CPropsetPropExchange::ExchangeFontProp(LPCWSTR name, CFontHolder& holder, const FONTDESC* description,
                                            LPFONTDISP ambient) {
    if (!m_bLoading) {
        IFont* font = reinterpret_cast<IFont*>(holder.m_pFont);
        return !font || IsDefaultFont(font, description, ambient) || StoreObject(name, font);
    }

    DWORD type;
    Pointer<IFont> font;
    if (const Pointer<IStream> stream = OpenObject(name, type)) {
        if (type == kPropertySetBlob) {
            IUnknown* object = nullptr;
            if (CreateFromPropertySet(stream.get(), IID_IFont, object)) font.reset(static_cast<IFont*>(object));
        } else {
            font = LoadFont(stream.get());
        }
    }
    if (font) {
        impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(&holder, font.get());
        return TRUE;
    }
    const FONTDESC standard = DefaultFont();
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(
        &holder, description ? description : &standard, ambient);
    return FALSE;
}

BOOL CPropsetPropExchange::ExchangePersistentProp(LPCWSTR name, LPUNKNOWN* object, REFIID iid, LPUNKNOWN preset) {
    if (!m_bLoading) return !*object || *object == preset || StoreObject(name, *object);

    Release(*object);
    DWORD type;
    BOOL result = FALSE;
    if (const Pointer<IStream> stream = OpenObject(name, type)) {
        // An object that came from a property set is delivered, but the result
        // does not say so and a default takes its place. That is what
        // Microsoft's DLL does.
        if (type == kPropertySetBlob) CreateFromPropertySet(stream.get(), iid, *object);
        else result = LoadFromStream(stream.get(), iid, *object);
    }
    if (!result && preset) {
        Release(*object);
        result = SUCCEEDED(preset->QueryInterface(iid, reinterpret_cast<void**>(object)));
        if (!result) *object = nullptr;
    }
    return result;
}

namespace {
CPropsetPropExchange* Self(void* object) { return static_cast<CPropsetPropExchange*>(object); }
}  // namespace

// Symbol: ??0CPropsetPropExchange@@QEAA@AEAVCPropertySection@@PEAUIStorage@@H@Z
extern "C" void* MS_ABI impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(
    void* pThis, void* pSection, void* pStorage, int bLoading) {
    return new (pThis) CPropsetPropExchange(pSection, static_cast<IStorage*>(pStorage), bLoading);
}

// Symbol: ?ExchangeBlobProp@CPropsetPropExchange@@UEAAHPEB_WPEAPEAXPEAX@Z
extern "C" int MS_ABI impl__ExchangeBlobProp_CPropsetPropExchange__UEAAHPEB_WPEAPEAXPEAX_Z(
    void* pThis, const wchar_t* pszPropName, HGLOBAL* phBlob, HGLOBAL hBlobDefault) {
    return Self(pThis)->CPropsetPropExchange::ExchangeBlobProp(pszPropName, phBlob, hBlobDefault);
}

// Symbol: ?ExchangeFontProp@CPropsetPropExchange@@UEAAHPEB_WAEAVCFontHolder@@PEBUtagFONTDESC@@PEAUIFontDisp@@@Z
extern "C" int MS_ABI impl__ExchangeFontProp_CPropsetPropExchange__UEAAHPEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
    void* pThis, const wchar_t* pszPropName, void* pFontHolder, const FONTDESC* pFontDesc, IFontDisp* pFontDispAmbient) {
    return Self(pThis)->CPropsetPropExchange::ExchangeFontProp(
        pszPropName, *static_cast<CFontHolder*>(pFontHolder), pFontDesc, pFontDispAmbient);
}

// Symbol: ?ExchangePersistentProp@CPropsetPropExchange@@UEAAHPEB_WPEAPEAUIUnknown@@AEBU_GUID@@PEAU2@@Z
extern "C" int MS_ABI impl__ExchangePersistentProp_CPropsetPropExchange__UEAAHPEB_WPEAPEAUIUnknown__AEBU_GUID__PEAU2__Z(
    void* pThis, const wchar_t* pszPropName, IUnknown** ppUnk, const GUID* piid, IUnknown* pUnkDefault) {
    return Self(pThis)->CPropsetPropExchange::ExchangePersistentProp(pszPropName, ppUnk, *piid, pUnkDefault);
}

// Symbol: ?ExchangeProp@CPropsetPropExchange@@UEAAHPEB_WGPEAXPEBX@Z
extern "C" int MS_ABI impl__ExchangeProp_CPropsetPropExchange__UEAAHPEB_WGPEAXPEBX_Z(
    void* pThis, const wchar_t* pszPropName, unsigned short vtProp, void* pvProp, const void* pvDefault) {
    return Self(pThis)->CPropsetPropExchange::ExchangeProp(pszPropName, vtProp, pvProp, pvDefault);
}
