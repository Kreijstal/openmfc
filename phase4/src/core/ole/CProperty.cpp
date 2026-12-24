// CProperty: one value of an OLE property set.
//
// The value is kept in the form of the serialized format: numbers as they are,
// strings and blobs behind a count, vectors behind the number of their elements.
// Only strings that the format stores in ANSI characters (VT_BSTR and the names
// of streams and storages) are wide in memory and converted for the stream.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <malloc.h>
#include <new>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using Bytes = std::vector<BYTE>;

enum class Kind {
    Unsupported,
    Fixed,       // size bytes
    Counted,     // a count of units of size bytes, then the units
    AnsiStream,  // Counted with wide characters in memory and ANSI ones in the stream
};
// What CProperty::Set gets for a value with a count.
enum class Source { Value, AnsiString, WideString };

struct Format {
    Kind kind;
    DWORD size;
    Source source = Source::Value;
};

Format FormatOf(DWORD type) {
    switch (type) {
    case VT_EMPTY: return {Kind::Fixed, 0};
    case VT_I2: case VT_BOOL: return {Kind::Fixed, 2};
    case VT_I4: case VT_R4: return {Kind::Fixed, 4};
    case VT_R8: case VT_CY: case VT_DATE: case VT_I8: case VT_FILETIME: return {Kind::Fixed, 8};
    case VT_CLSID: return {Kind::Fixed, sizeof(CLSID)};
    case VT_LPSTR: return {Kind::Counted, sizeof(char), Source::AnsiString};
    case VT_LPWSTR: return {Kind::Counted, sizeof(wchar_t), Source::WideString};
    case VT_BLOB: case VT_BLOB_OBJECT: case VT_CF: case VT_CLSID + 3: return {Kind::Counted, 1};
    case VT_BSTR: case VT_STREAM: case VT_STORAGE: case VT_STREAMED_OBJECT: case VT_STORED_OBJECT:
        return {Kind::AnsiStream, sizeof(wchar_t), Source::WideString};
    case VT_CLSID + 1: case VT_CLSID + 2: return {Kind::AnsiStream, sizeof(wchar_t)};
    default: return {Kind::Unsupported, 0};
    }
}
bool IsVector(DWORD type) { return (type & VT_VECTOR) != 0; }
DWORD ElementType(DWORD type) { return type & ~static_cast<DWORD>(VT_VECTOR); }

DWORD ReadCount(const BYTE* data) {
    DWORD count;
    std::memcpy(&count, data, sizeof(count));
    return count;
}
void Append(Bytes& bytes, const void* data, std::size_t size) {
    const auto* first = static_cast<const BYTE*>(data);
    bytes.insert(bytes.end(), first, first + size);
}
void AppendCount(Bytes& bytes, std::size_t count) {
    const DWORD value = static_cast<DWORD>(count);
    Append(bytes, &value, sizeof(value));
}

// Reads as much as the stream has: a damaged count must not decide how much
// memory is used.
bool ReadBytes(IStream* stream, Bytes& bytes, ULONGLONG size) {
    constexpr ULONGLONG step = 0x10000;
    while (size) {
        const ULONG part = static_cast<ULONG>((std::min)(size, step));
        const std::size_t old = bytes.size();
        bytes.resize(old + part);
        ULONG read = 0;
        if (FAILED(stream->Read(bytes.data() + old, part, &read)) || read != part) return false;
        size -= part;
    }
    return true;
}
bool WriteBytes(IStream* stream, const void* data, std::size_t size) {
    ULONG written = 0;
    const ULONG length = static_cast<ULONG>(size);
    return !size || (SUCCEEDED(stream->Write(data, length, &written)) && written == length);
}

// The conversions stop behind the first terminator.
void AppendAnsi(Bytes& bytes, const BYTE* text, DWORD count) {
    std::vector<wchar_t> wide(count);
    if (count) std::memcpy(wide.data(), text, count * sizeof(wchar_t));
    const auto end = std::find(wide.begin(), wide.end(), L'\0');
    if (end != wide.end()) wide.erase(end + 1, wide.end());
    const int characters = static_cast<int>(wide.size());
    const int length = characters ? ::WideCharToMultiByte(CP_ACP, 0, wide.data(), characters, nullptr, 0, nullptr, nullptr) : 0;
    std::vector<char> ansi(length);
    if (length) ::WideCharToMultiByte(CP_ACP, 0, wide.data(), characters, ansi.data(), length, nullptr, nullptr);
    AppendCount(bytes, ansi.size());
    Append(bytes, ansi.data(), ansi.size());
}
void AppendWide(Bytes& bytes, Bytes ansi) {
    const auto end = std::find(ansi.begin(), ansi.end(), BYTE(0));
    if (end != ansi.end()) ansi.erase(end + 1, ansi.end());
    const auto* text = reinterpret_cast<const char*>(ansi.data());
    const int characters = static_cast<int>(ansi.size());
    const int length = characters ? ::MultiByteToWideChar(CP_ACP, 0, text, characters, nullptr, 0) : 0;
    std::vector<wchar_t> wide(length);
    if (length) ::MultiByteToWideChar(CP_ACP, 0, text, characters, wide.data(), length);
    AppendCount(bytes, wide.size());
    Append(bytes, wide.data(), wide.size() * sizeof(wchar_t));
}

class Property {
public:
    DWORD id = 0;
    DWORD type = VT_EMPTY;

    Property() = default;
    Property(const Property&) = delete;
    Property& operator=(const Property&) = delete;
    ~Property() { Free(); }

    void* Value() const { return value_; }

    // The memory is cleared and a little larger than needed. So a string without
    // terminator still ends, and every number can be read whatever its type says.
    void* Allocate(std::size_t size) {
        Free();
        constexpr std::size_t reserve = sizeof(CLSID);
        if (size <= SIZE_MAX - reserve) value_ = std::calloc(1, size + reserve);
        return value_;
    }
    void Free() { std::free(std::exchange(value_, nullptr)); }

    BOOL Set(const void* source);
    void* Get(DWORD* size) const;
    BOOL ReadFrom(IStream* stream);
    BOOL WriteTo(IStream* stream) const;

private:
    // Calls action(data, count) for the counted elements that start at data and
    // returns the size of all. The end is only known for the value of a property.
    template<class Action>
    static ULONGLONG ForEachElement(const BYTE* data, DWORD count, DWORD unit, ULONGLONG available, Action action) {
        ULONGLONG position = 0;
        for (DWORD i = 0; i < count; ++i) {
            if (available - position < sizeof(DWORD)) return ULLONG_MAX;
            const DWORD units = ReadCount(data + position);
            position += sizeof(DWORD);
            const ULONGLONG size = static_cast<ULONGLONG>(units) * unit;
            if (available - position < size) return ULLONG_MAX;
            action(data + position, units);
            position += size;
        }
        return position;
    }
    static ULONGLONG VectorSize(const BYTE* data, const Format& format, ULONGLONG available) {
        if (available < sizeof(DWORD)) return ULLONG_MAX;
        const DWORD count = ReadCount(data);
        const BYTE* const elements = data + sizeof(DWORD);
        available -= sizeof(DWORD);
        const ULONGLONG size = format.kind == Kind::Fixed
            ? static_cast<ULONGLONG>(count) * format.size
            : ForEachElement(elements, count, format.size, available, [](const BYTE*, DWORD) {});
        return size > available ? ULLONG_MAX : size + sizeof(DWORD);
    }

    // The size of the value with its counts, or ULLONG_MAX if the memory does not
    // hold one, for instance after SetType.
    ULONGLONG Size(const Format& format) const {
        const auto* data = static_cast<const BYTE*>(value_);
        if (!data) return ULLONG_MAX;
        const ULONGLONG available = ::_msize(value_);
        if (IsVector(type)) return VectorSize(data, format, available);
        const ULONGLONG size = format.kind == Kind::Fixed
            ? format.size : sizeof(DWORD) + static_cast<ULONGLONG>(ReadCount(data)) * format.size;
        return size > available ? ULLONG_MAX : size;
    }

    BOOL Assign(const Bytes& bytes) {
        if (!Allocate(bytes.size())) return FALSE;
        if (!bytes.empty()) std::memcpy(value_, bytes.data(), bytes.size());
        return TRUE;
    }

    void* value_ = nullptr;
};

BOOL Property::Set(const void* source) {
    if (!source || type == VT_EMPTY) {
        Free();
        return TRUE;
    }
    const Format format = FormatOf(ElementType(type));
    if (format.kind == Kind::Unsupported) {
        Free();
        return FALSE;
    }
    // The source may be the present value, so that one goes last.
    Bytes copy;
    const auto* data = static_cast<const BYTE*>(source);
    if (IsVector(type)) {
        Append(copy, data, static_cast<std::size_t>(VectorSize(data, format, LLONG_MAX)));
    } else if (format.kind == Kind::Fixed) {
        Append(copy, data, format.size);
    } else {
        std::size_t count;
        if (format.source == Source::AnsiString) {
            count = std::strlen(static_cast<const char*>(source)) + 1;
        } else if (format.source == Source::WideString) {
            count = std::wcslen(static_cast<const wchar_t*>(source)) + 1;
        } else {
            count = ReadCount(data);
            data += sizeof(DWORD);
        }
        AppendCount(copy, count);
        Append(copy, data, count * format.size);
    }
    return Assign(copy);
}

void* Property::Get(DWORD* size) const {
    const Format format = FormatOf(ElementType(type));
    if (format.kind == Kind::Unsupported) return nullptr;
    const bool fixed = !IsVector(type) && format.kind == Kind::Fixed;
    const ULONGLONG all = fixed ? format.size : Size(format);
    if (!fixed && all == ULLONG_MAX) {
        if (size) *size = 0;
        return nullptr;
    }
    auto* data = static_cast<BYTE*>(value_);
    if (IsVector(type) || fixed) {
        if (size) *size = static_cast<DWORD>(all);
        return data;
    }
    // Only the plain strings are returned without their count; the size leaves it
    // out for all.
    if (size) *size = static_cast<DWORD>(all - sizeof(DWORD));
    const DWORD element = ElementType(type);
    return element == VT_LPSTR || element == VT_LPWSTR ? data + sizeof(DWORD) : data;
}

BOOL Property::ReadFrom(IStream* stream) {
    if (!stream) return FALSE;
    Bytes header;
    if (!ReadBytes(stream, header, sizeof(type))) return FALSE;
    type = ReadCount(header.data());
    const Format format = FormatOf(ElementType(type));
    if (format.kind == Kind::Unsupported) return FALSE;
    // A value that the stream does not have completely is no value.
    Free();
    Bytes value;
    if (!IsVector(type) && format.kind == Kind::Fixed)
        return ReadBytes(stream, value, format.size) && Assign(value);

    DWORD elements = 1;
    if (IsVector(type)) {
        if (!ReadBytes(stream, value, sizeof(DWORD))) return FALSE;
        elements = ReadCount(value.data());
        if (format.kind == Kind::Fixed)
            return ReadBytes(stream, value, static_cast<ULONGLONG>(elements) * format.size) && Assign(value);
    }
    for (; elements; --elements) {
        Bytes count;
        if (!ReadBytes(stream, count, sizeof(DWORD))) return FALSE;
        const ULONGLONG units = ReadCount(count.data());
        if (format.kind == Kind::AnsiStream) {
            Bytes ansi;
            if (units > INT_MAX || !ReadBytes(stream, ansi, units)) return FALSE;
            AppendWide(value, std::move(ansi));
        } else {
            Append(value, count.data(), count.size());
            if (!ReadBytes(stream, value, units * format.size)) return FALSE;
        }
    }
    return Assign(value);
}

BOOL Property::WriteTo(IStream* stream) const {
    const Format format = FormatOf(ElementType(type));
    if (!stream || format.kind == Kind::Unsupported) return FALSE;
    Bytes bytes;
    AppendCount(bytes, type);
    if (type != VT_EMPTY) {
        const ULONGLONG size = Size(format);
        if (size == ULLONG_MAX) return FALSE;
        const auto* data = static_cast<const BYTE*>(value_);
        if (format.kind != Kind::AnsiStream) {
            Append(bytes, data, static_cast<std::size_t>(size));
        } else {
            DWORD elements = 1;
            if (IsVector(type)) {
                elements = ReadCount(data);
                AppendCount(bytes, elements);
                data += sizeof(DWORD);
            }
            ForEachElement(data, elements, format.size, LLONG_MAX,
                           [&bytes](const BYTE* text, DWORD count) { AppendAnsi(bytes, text, count); });
        }
    }
    // The next value starts at a multiple of four bytes.
    bytes.resize((bytes.size() + 3) & ~std::size_t{3});
    return bytes.size() <= ULONG_MAX && WriteBytes(stream, bytes.data(), bytes.size());
}

Property* Self(void* object) { return static_cast<Property*>(object); }

// The callers of this class expect a result and no exception.
template<class Action> BOOL WithoutMemoryError(Action action) {
    try {
        return action();
    } catch (const std::bad_alloc&) {
        return FALSE;
    } catch (const std::length_error&) {
        return FALSE;
    }
}

} // namespace

extern "C" int MS_ABI impl__Set_CProperty__QEAAHQEAX_Z(void* pThis, void* pValue);
extern "C" int MS_ABI impl__Set_CProperty__QEAAHQEAXK_Z(void* pThis, void* pValue, unsigned long dwType);
extern "C" int MS_ABI impl__Set_CProperty__QEAAHKQEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType);

// Symbol: ??0CProperty@@QEAA@KQEAXK@Z
extern "C" void* MS_ABI impl___0CProperty__QEAA_KQEAXK_Z(
    void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType) {
    new (pThis) Property;
    impl__Set_CProperty__QEAAHKQEAXK_Z(pThis, dwPropID, pValue, dwType);
    return pThis;
}
// Symbol: ??0CProperty@@QEAA@XZ
extern "C" void* MS_ABI impl___0CProperty__QEAA_XZ(void* pThis) { return new (pThis) Property; }
// Symbol: ?AllocValue@CProperty@@AEAAPEAXK@Z
extern "C" void* MS_ABI impl__AllocValue_CProperty__AEAAPEAXK_Z(void* pThis, unsigned long cb) {
    return Self(pThis)->Allocate(cb);
}

// Symbol: ?FreeValue@CProperty@@AEAAXXZ
extern "C" void MS_ABI impl__FreeValue_CProperty__AEAAXXZ(void* pThis) { Self(pThis)->Free(); }

// Symbol: ??1CProperty@@QEAA@XZ
extern "C" void MS_ABI impl___1CProperty__QEAA_XZ(void* pThis) { Self(pThis)->~Property(); }

// Symbol: ?Get@CProperty@@QEAAPEAXPEAK@Z
extern "C" void* MS_ABI impl__Get_CProperty__QEAAPEAXPEAK_Z(void* pThis, unsigned long* pcb) {
    return Self(pThis)->Get(pcb);
}

// Symbol: ?Get@CProperty@@QEAAPEAXXZ
extern "C" void* MS_ABI impl__Get_CProperty__QEAAPEAXXZ(void* pThis) { return Self(pThis)->Get(nullptr); }

// Symbol: ?GetID@CProperty@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetID_CProperty__QEAAKXZ(void* pThis) { return Self(pThis)->id; }

// Symbol: ?GetRawValue@CProperty@@QEAAPEAXXZ
extern "C" void* MS_ABI impl__GetRawValue_CProperty__QEAAPEAXXZ(void* pThis) { return Self(pThis)->Value(); }

// Symbol: ?GetType@CProperty@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetType_CProperty__QEAAKXZ(void* pThis) { return Self(pThis)->type; }

// Symbol: ?ReadFromStream@CProperty@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__ReadFromStream_CProperty__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream) {
    return WithoutMemoryError([&] { return Self(pThis)->ReadFrom(pIStream); });
}

// Symbol: ?Set@CProperty@@QEAAHKQEAXK@Z
extern "C" int MS_ABI impl__Set_CProperty__QEAAHKQEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType) {
    Self(pThis)->id = dwPropID;
    return impl__Set_CProperty__QEAAHQEAXK_Z(pThis, pValue, dwType);
}

// Symbol: ?Set@CProperty@@QEAAHQEAX@Z
extern "C" int MS_ABI impl__Set_CProperty__QEAAHQEAX_Z(void* pThis, void* pValue) {
    return WithoutMemoryError([&] { return Self(pThis)->Set(pValue); });
}

// Symbol: ?Set@CProperty@@QEAAHQEAXK@Z
extern "C" int MS_ABI impl__Set_CProperty__QEAAHQEAXK_Z(void* pThis, void* pValue, unsigned long dwType) {
    Self(pThis)->type = dwType;
    return impl__Set_CProperty__QEAAHQEAX_Z(pThis, pValue);
}

// Symbol: ?SetID@CProperty@@QEAAXK@Z
extern "C" void MS_ABI impl__SetID_CProperty__QEAAXK_Z(void* pThis, unsigned long dwPropID) { Self(pThis)->id = dwPropID; }

// Symbol: ?SetType@CProperty@@QEAAXK@Z
extern "C" void MS_ABI impl__SetType_CProperty__QEAAXK_Z(void* pThis, unsigned long dwType) { Self(pThis)->type = dwType; }

// Symbol: ?WriteToStream@CProperty@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__WriteToStream_CProperty__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream) {
    return WithoutMemoryError([&] { return Self(pThis)->WriteTo(pIStream); });
}
