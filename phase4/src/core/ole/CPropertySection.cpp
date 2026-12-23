// CPropertySection: one section of a serialized OLE property set.
//
// The format is described in the Windows documentation ("OLE Property Set
// Serialized Data Format"): a header with the size and the number of
// properties, a table of property numbers and offsets, then the values.
// Property 0 is the dictionary with the names of the properties. MFC keeps the
// name of the section itself there, as the name of property 0.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CPtrListSupport.h"
#include "detail/ClassTables.h"

#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void  MS_ABI impl___3_YAXPEAX_Z(void* ptr);

// core/ole/CProperty.cpp
extern "C" void* MS_ABI impl___0CProperty__QEAA_XZ(void* pThis);
extern "C" void  MS_ABI impl___1CProperty__QEAA_XZ(void* pThis);
extern "C" int   MS_ABI impl__Set_CProperty__QEAAHKQEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType);
extern "C" int   MS_ABI impl__Set_CProperty__QEAAHQEAX_Z(void* pThis, void* pValue);
extern "C" void* MS_ABI impl__Get_CProperty__QEAAPEAXPEAK_Z(void* pThis, unsigned long* pcb);
extern "C" unsigned long MS_ABI impl__GetID_CProperty__QEAAKXZ(void* pThis);
extern "C" void* MS_ABI impl__GetRawValue_CProperty__QEAAPEAXXZ(void* pThis);
extern "C" unsigned long MS_ABI impl__GetType_CProperty__QEAAKXZ(void* pThis);
extern "C" void  MS_ABI impl__SetID_CProperty__QEAAXK_Z(void* pThis, unsigned long dwPropID);
extern "C" int   MS_ABI impl__ReadFromStream_CProperty__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream);
extern "C" int   MS_ABI impl__WriteToStream_CProperty__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream);

namespace {

constexpr DWORD kDictionary = 0;  // number of the property that holds the names

// The parts of the serialized format.
struct SectionHeader {
    DWORD size;
    DWORD properties;
};

struct PropertyPosition {
    DWORD id;
    DWORD offset;  // from the start of the section
};

struct DictionaryEntry {
    DWORD id;
    DWORD length;  // of the ANSI name that follows, with its terminator
};

struct Property {
    DWORD id;
    DWORD type;
    void* value;

    static Property* Create() {
        return static_cast<Property*>(impl___0CProperty__QEAA_XZ(impl___2_YAPEAX_K_Z(sizeof(Property))));
    }
    static void Delete(void* property) {
        impl___1CProperty__QEAA_XZ(property);
        impl___3_YAXPEAX_Z(property);
    }
};

struct FreeMemory {
    void operator()(void* memory) const { std::free(memory); }
};
using Buffer = std::unique_ptr<char, FreeMemory>;

Buffer Allocate(std::size_t size) { return Buffer(static_cast<char*>(std::malloc(size))); }

struct ReleaseStream {
    void operator()(IStream* stream) const { stream->Release(); }
};
using StreamPointer = std::unique_ptr<IStream, ReleaseStream>;

StreamPointer Clone(IStream* stream) {
    IStream* clone = nullptr;
    return StreamPointer(SUCCEEDED(stream->Clone(&clone)) ? clone : nullptr);
}

BOOL Read(IStream* stream, void* data, ULONG size) {
    ULONG read = 0;
    return SUCCEEDED(stream->Read(data, size, &read)) && read == size;
}

BOOL Write(IStream* stream, const void* data, ULONG size) {
    ULONG written = 0;
    return SUCCEEDED(stream->Write(data, size, &written)) && written == size;
}

// Leaves position alone when the stream cannot seek.
void Seek(IStream* stream, LONGLONG distance, DWORD origin, ULONGLONG* position = nullptr) {
    LARGE_INTEGER move;
    move.QuadPart = distance;
    ULARGE_INTEGER now = {};
    if (SUCCEEDED(stream->Seek(move, origin, &now)) && position) *position = now.QuadPart;
}

BOOL WriteDictionaryEntry(IStream* stream, DWORD id, const wchar_t* name) {
    const CStringA text(name);
    const DictionaryEntry entry = {id, static_cast<DWORD>(text.GetLength()) + 1};
    const ULONG size = sizeof(entry) + entry.length;
    const Buffer buffer = Allocate(size);
    if (!buffer) return FALSE;
    std::memcpy(buffer.get(), &entry, sizeof(entry));
    std::memcpy(buffer.get() + sizeof(entry), text.GetString(), entry.length);
    return Write(stream, buffer.get(), size);
}

// A property can have a type but no value. Microsoft's DLL crashes on these.
BOOL WriteValue(IStream* stream, void* property) {
    if (impl__GetType_CProperty__QEAAKXZ(property) != VT_EMPTY && !impl__GetRawValue_CProperty__QEAAPEAXXZ(property))
        return FALSE;
    return impl__WriteToStream_CProperty__QEAAHPEAUIStream___Z(property, stream);
}

class Section {
public:
    explicit Section(const GUID& formatID) : formatID_(formatID) {
        const openmfc::detail::tables::InstallOnReturn table(&properties_, openmfc::detail::tables::of::CPtrList);
    }
    ~Section() { RemoveAll(); }

    GUID& FormatID() { return formatID_; }
    DWORD Size() const { return header_.size; }
    OpenMFC_CPtrList& Properties() { return properties_; }
    const CString& Name() const { return name_; }
    void SetName(const wchar_t* name) { name_ = name; }

    Property* Find(DWORD id) const {
        const auto* node = FindNode(id);
        return node ? static_cast<Property*>(node->data) : nullptr;
    }

    BOOL Set(DWORD id, void* value, DWORD type) {
        Property* property = Find(id);
        if (!property) {
            property = Property::Create();
            if (!property) return FALSE;
            properties_.AddTail(property);
        }
        // A type that a property cannot hold is not reported.
        impl__Set_CProperty__QEAAHKQEAXK_Z(property, id, value, type);
        return TRUE;
    }

    // Changes the value of a property that already has a type.
    BOOL SetValue(DWORD id, void* value) {
        Property* property = Find(id);
        if (!property || impl__GetType_CProperty__QEAAKXZ(property) == VT_EMPTY) return FALSE;
        impl__Set_CProperty__QEAAHQEAX_Z(property, value);
        return TRUE;
    }

    void Remove(DWORD id) {
        if (auto* node = FindNode(id)) {
            void* property = node->data;
            properties_.RemoveAt(reinterpret_cast<__POSITION*>(node));
            Property::Delete(property);
        }
    }

    // The names stay.
    void RemoveAll() {
        while (!properties_.IsEmpty()) Property::Delete(properties_.RemoveHead());
    }

    // Names are compared without regard to case. A name that exists keeps its number.
    BOOL SetPropertyName(DWORD id, const wchar_t* name) {
        const CString key = Key(name);
        void* old;
        if (names_.Lookup(key, old)) return FALSE;
        names_.SetAt(key, reinterpret_cast<void*>(static_cast<UINT_PTR>(id)));
        return TRUE;
    }

    BOOL FindPropertyName(const wchar_t* name, DWORD& id) const {
        void* value;
        if (!names_.Lookup(Key(name), value)) return FALSE;
        id = static_cast<DWORD>(reinterpret_cast<UINT_PTR>(value));
        return TRUE;
    }

    BOOL ReadNames(IStream* stream);
    BOOL WriteNames(IStream* stream) const;
    BOOL ReadFrom(IStream* stream, LONGLONG setStart);
    BOOL WriteTo(IStream* stream);

private:
    static CString Key(const wchar_t* name) {
        CString key(name);
        key.MakeLower();
        return key;
    }

    OpenMFC_CPtrList::CNode* FindNode(DWORD id) const {
        for (auto* node = properties_.m_pNodeHead; node; node = node->pNext)
            if (impl__GetID_CProperty__QEAAKXZ(node->data) == id) return node;
        return nullptr;
    }

    GUID formatID_;
    SectionHeader header_ = {};
    OpenMFC_CPtrList properties_;
    CMapStringToPtr names_;
    CString name_;
};

BOOL Section::ReadNames(IStream* stream) {
    DWORD count;
    if (!Read(stream, &count, sizeof(count))) return FALSE;
    for (DWORD i = 0; i < count; ++i) {
        DictionaryEntry entry;
        if (!Read(stream, &entry, sizeof(entry))) return FALSE;
        const Buffer text = Allocate(static_cast<std::size_t>(entry.length) + 1);
        if (!text || !Read(stream, text.get(), entry.length)) return FALSE;
        text.get()[entry.length] = 0;
        const CString name(text.get());
        // Property 0 further on is a name like any other.
        if (i == 0 && entry.id == kDictionary) name_ = name;
        else SetPropertyName(entry.id, name);
    }
    return TRUE;
}

BOOL Section::WriteNames(IStream* stream) const {
    const DWORD count = static_cast<DWORD>(names_.GetCount()) + 1;
    if (!Write(stream, &count, sizeof(count)) || !WriteDictionaryEntry(stream, kDictionary, name_)) return FALSE;
    for (auto position = names_.GetStartPosition(); position;) {
        CString name;
        void* id;
        names_.GetNextAssoc(position, name, id);
        if (!WriteDictionaryEntry(stream, static_cast<DWORD>(reinterpret_cast<UINT_PTR>(id)), name)) return FALSE;
    }
    return TRUE;
}

// A second pointer into the stream walks through the table while the first one
// moves from value to value.
//
// Offsets are counted from the position of the section. The stream is moved to
// setStart first, though, so a set that does not begin at the start of its
// stream is looked for in the wrong place. Microsoft's DLL does this too.
BOOL Section::ReadFrom(IStream* stream, LONGLONG setStart) {
    RemoveAll();
    ULONGLONG start = 0;
    Seek(stream, 0, STREAM_SEEK_CUR, &start);
    if (!Read(stream, &header_, sizeof(header_))) return FALSE;
    const StreamPointer table = Clone(stream);
    if (!table) return FALSE;

    for (DWORD i = 0; i < header_.properties; ++i) {
        PropertyPosition entry;
        if (!Read(table.get(), &entry, sizeof(entry))) return FALSE;
        Seek(stream, setStart, STREAM_SEEK_SET);
        Seek(stream, start + entry.offset, STREAM_SEEK_CUR);

        // Damage in one value does not keep the others from being read.
        if (entry.id == kDictionary) {
            ReadNames(stream);
        } else {
            Property* property = Property::Create();
            if (!property) return FALSE;
            impl__SetID_CProperty__QEAAXK_Z(property, entry.id);
            properties_.AddTail(property);
            impl__ReadFromStream_CProperty__QEAAHPEAUIStream___Z(property, stream);
        }
    }
    return TRUE;
}

BOOL Section::WriteTo(IStream* stream) {
    // A place in the list for the dictionary.
    if (!Set(kDictionary, nullptr, VT_EMPTY)) return FALSE;

    ULONGLONG start = 0;
    Seek(stream, 0, STREAM_SEEK_CUR, &start);
    header_.size = 0;
    header_.properties = static_cast<DWORD>(properties_.GetCount());
    if (!Write(stream, &header_, sizeof(header_))) return FALSE;
    const StreamPointer table = Clone(stream);
    if (!table) return FALSE;

    ULONGLONG position = start;
    Seek(stream, static_cast<LONGLONG>(header_.properties) * sizeof(PropertyPosition), STREAM_SEEK_CUR, &position);
    for (auto* node = properties_.m_pNodeHead; node; node = node->pNext) {
        const DWORD id = impl__GetID_CProperty__QEAAKXZ(node->data);
        const PropertyPosition entry = {id, static_cast<DWORD>(position - start)};
        const BOOL written = id == kDictionary ? WriteNames(stream) : WriteValue(stream, node->data);
        if (!written || !Write(table.get(), &entry, sizeof(entry))) return FALSE;
        Seek(stream, 0, STREAM_SEEK_CUR, &position);
    }

    header_.size = static_cast<DWORD>(position - start);
    Seek(stream, start, STREAM_SEEK_SET);
    if (!Write(stream, &header_, sizeof(header_))) return FALSE;
    Seek(stream, position, STREAM_SEEK_SET);
    return TRUE;
}

Section* Self(void* object) { return static_cast<Section*>(object); }

}  // namespace

extern "C" void* MS_ABI impl__Get_CPropertySection__QEAAPEAXKPEAK_Z(void* pThis, unsigned long dwPropID, unsigned long* pcb);

// Symbol: ??0CPropertySection@@QEAA@U_GUID@@@Z
extern "C" void* MS_ABI impl___0CPropertySection__QEAA_U_GUID___Z(void* pThis, const void* pFormatID)
{ return new (pThis) Section(*static_cast<const GUID*>(pFormatID)); }

// Symbol: ??0CPropertySection@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPropertySection__QEAA_XZ(void* pThis)
{ return new (pThis) Section(GUID_NULL); }

// Symbol: ??1CPropertySection@@QEAA@XZ
extern "C" void MS_ABI impl___1CPropertySection__QEAA_XZ(void* pThis)
{ Self(pThis)->~Section(); }

// Symbol: ?AddProperty@CPropertySection@@QEAAXPEAVCProperty@@@Z
extern "C" void MS_ABI impl__AddProperty_CPropertySection__QEAAXPEAVCProperty___Z(void* pThis, void* pProp)
{ Self(pThis)->Properties().AddTail(pProp); }

// Symbol: ?Get@CPropertySection@@QEAAPEAXK@Z
extern "C" void* MS_ABI impl__Get_CPropertySection__QEAAPEAXK_Z(void* pThis, unsigned long dwPropID)
{ return impl__Get_CPropertySection__QEAAPEAXKPEAK_Z(pThis, dwPropID, nullptr); }

// Symbol: ?Get@CPropertySection@@QEAAPEAXKPEAK@Z
extern "C" void* MS_ABI impl__Get_CPropertySection__QEAAPEAXKPEAK_Z(void* pThis, unsigned long dwPropID, unsigned long* pcb)
{
    Property* property = Self(pThis)->Find(dwPropID);
    return property ? impl__Get_CProperty__QEAAPEAXPEAK_Z(property, pcb) : nullptr;
}

// Symbol: ?GetCount@CPropertySection@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetCount_CPropertySection__QEAAKXZ(void* pThis)
{ return static_cast<unsigned long>(Self(pThis)->Properties().GetCount()); }

// Symbol: ?GetFormatID@CPropertySection@@QEAA?AU_GUID@@XZ
extern "C" void* MS_ABI impl__GetFormatID_CPropertySection__QEAA_AU_GUID__XZ(void* pThis, void* pRetGuid)
{ return new (pRetGuid) GUID(Self(pThis)->FormatID()); }

// Symbol: ?GetID@CPropertySection@@QEAAHPEB_WPEAK@Z
extern "C" int MS_ABI impl__GetID_CPropertySection__QEAAHPEB_WPEAK_Z(void* pThis, const wchar_t* pszName, unsigned long* pdwPropID)
{
    DWORD id;
    if (!Self(pThis)->FindPropertyName(pszName, id)) return FALSE;
    if (pdwPropID) *pdwPropID = id;
    return TRUE;
}

// Symbol: ?GetList@CPropertySection@@QEAAPEAVCPtrList@@XZ
extern "C" void* MS_ABI impl__GetList_CPropertySection__QEAAPEAVCPtrList__XZ(void* pThis)
{ return &Self(pThis)->Properties(); }

// Symbol: ?GetProperty@CPropertySection@@QEAAPEAVCProperty@@K@Z
extern "C" void* MS_ABI impl__GetProperty_CPropertySection__QEAAPEAVCProperty__K_Z(void* pThis, unsigned long dwPropID)
{ return Self(pThis)->Find(dwPropID); }

// Symbol: ?GetSectionName@CPropertySection@@QEAAPEB_WXZ
extern "C" const wchar_t* MS_ABI impl__GetSectionName_CPropertySection__QEAAPEB_WXZ(void* pThis)
{ return Self(pThis)->Name().GetString(); }

// Symbol: ?GetSize@CPropertySection@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetSize_CPropertySection__QEAAKXZ(void* pThis)
{ return Self(pThis)->Size(); }

// Symbol: ?ReadFromStream@CPropertySection@@QEAAHPEAUIStream@@T_LARGE_INTEGER@@@Z
extern "C" int MS_ABI impl__ReadFromStream_CPropertySection__QEAAHPEAUIStream__T_LARGE_INTEGER___Z(void* pThis, IStream* pIStream, long long liPropSet)
{ return Self(pThis)->ReadFrom(pIStream, liPropSet); }

// Symbol: ?ReadNameDictFromStream@CPropertySection@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__ReadNameDictFromStream_CPropertySection__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream)
{ return Self(pThis)->ReadNames(pIStream); }

// Symbol: ?Remove@CPropertySection@@QEAAXK@Z
extern "C" void MS_ABI impl__Remove_CPropertySection__QEAAXK_Z(void* pThis, unsigned long dwPropID)
{ Self(pThis)->Remove(dwPropID); }

// Symbol: ?RemoveAll@CPropertySection@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CPropertySection__QEAAXXZ(void* pThis)
{ Self(pThis)->RemoveAll(); }

// Symbol: ?Set@CPropertySection@@QEAAHKPEAX@Z
extern "C" int MS_ABI impl__Set_CPropertySection__QEAAHKPEAX_Z(void* pThis, unsigned long dwPropID, void* pValue)
{ return Self(pThis)->SetValue(dwPropID, pValue); }

// Symbol: ?Set@CPropertySection@@QEAAHKPEAXK@Z
extern "C" int MS_ABI impl__Set_CPropertySection__QEAAHKPEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType)
{ return Self(pThis)->Set(dwPropID, pValue, dwType); }

// Symbol: ?SetFormatID@CPropertySection@@QEAAXU_GUID@@@Z
extern "C" void MS_ABI impl__SetFormatID_CPropertySection__QEAAXU_GUID___Z(void* pThis, const void* pFormatID)
{ Self(pThis)->FormatID() = *static_cast<const GUID*>(pFormatID); }

// Symbol: ?SetName@CPropertySection@@QEAAHKPEB_W@Z
extern "C" int MS_ABI impl__SetName_CPropertySection__QEAAHKPEB_W_Z(void* pThis, unsigned long dwPropID, const wchar_t* pszName)
{ return Self(pThis)->SetPropertyName(dwPropID, pszName); }

// Symbol: ?SetSectionName@CPropertySection@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SetSectionName_CPropertySection__QEAAHPEB_W_Z(void* pThis, const wchar_t* pszName)
{
    Self(pThis)->SetName(pszName);
    return TRUE;
}

// Symbol: ?WriteNameDictToStream@CPropertySection@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__WriteNameDictToStream_CPropertySection__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream)
{ return Self(pThis)->WriteNames(pIStream); }

// Symbol: ?WriteToStream@CPropertySection@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__WriteToStream_CPropertySection__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream)
{ return Self(pThis)->WriteTo(pIStream); }
