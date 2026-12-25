// CPropertySet: a serialized OLE property set, a list of sections.
//
// The format is described in the Windows documentation ("OLE Property Set
// Serialized Data Format"): a header, a table with the format and the position
// of each section, then the sections, which CPropertySection.cpp reads and
// writes.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CPtrListSupport.h"
#include "detail/ClassTables.h"

#include <cstddef>
#include <memory>
#include <new>

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void  MS_ABI impl___3_YAXPEAX_Z(void* ptr);

// core/ole/CPropertySection.cpp
extern "C" void* MS_ABI impl___0CPropertySection__QEAA_U_GUID___Z(void* pThis, const void* pFormatID);
extern "C" void  MS_ABI impl___1CPropertySection__QEAA_XZ(void* pThis);
extern "C" void  MS_ABI impl__AddProperty_CPropertySection__QEAAXPEAVCProperty___Z(void* pThis, void* pProp);
extern "C" void* MS_ABI impl__GetFormatID_CPropertySection__QEAA_AU_GUID__XZ(void* pThis, void* pRetGuid);
extern "C" void* MS_ABI impl__GetProperty_CPropertySection__QEAAPEAVCProperty__K_Z(void* pThis, unsigned long dwPropID);
extern "C" void* MS_ABI impl__Get_CPropertySection__QEAAPEAXKPEAK_Z(void* pThis, unsigned long dwPropID, unsigned long* pcb);
extern "C" int   MS_ABI impl__ReadFromStream_CPropertySection__QEAAHPEAUIStream__T_LARGE_INTEGER___Z(void* pThis, IStream* pIStream, long long liPropSet);
extern "C" void  MS_ABI impl__Remove_CPropertySection__QEAAXK_Z(void* pThis, unsigned long dwPropID);
extern "C" int   MS_ABI impl__Set_CPropertySection__QEAAHKPEAXK_Z(void* pThis, unsigned long dwPropID, void* pValue, unsigned long dwType);
extern "C" int   MS_ABI impl__Set_CPropertySection__QEAAHKPEAX_Z(void* pThis, unsigned long dwPropID, void* pValue);
extern "C" int   MS_ABI impl__WriteToStream_CPropertySection__QEAAHPEAUIStream___Z(void* pThis, IStream* pIStream);

namespace {

// The parts of the serialized format.
struct SetHeader {
    WORD byteOrder;
    WORD formatVersion;
    DWORD systemVersion;
    CLSID classID;
    DWORD sections;
};

struct SectionPosition {
    GUID formatID;
    DWORD offset;
};

constexpr WORD kLittleEndian = 0xFFFE;

// CPropertySection through its exported functions.
class Section {
public:
    static Section* Create(const GUID& formatID) {
        // Its format, size and number of properties, their list, their names and its own name.
        constexpr std::size_t size = sizeof(GUID) + 2 * sizeof(DWORD) + sizeof(OpenMFC_CPtrList) +
                                     sizeof(CMapStringToPtr) + sizeof(CString);
        return static_cast<Section*>(impl___0CPropertySection__QEAA_U_GUID___Z(impl___2_YAPEAX_K_Z(size), &formatID));
    }
    static void Delete(Section* section) {
        if (!section) return;
        impl___1CPropertySection__QEAA_XZ(section);
        impl___3_YAXPEAX_Z(section);
    }

    GUID FormatID() {
        GUID result;
        impl__GetFormatID_CPropertySection__QEAA_AU_GUID__XZ(this, &result);
        return result;
    }
    void* Find(DWORD id) { return impl__GetProperty_CPropertySection__QEAAPEAVCProperty__K_Z(this, id); }
    void* Get(DWORD id, DWORD* size) { return impl__Get_CPropertySection__QEAAPEAXKPEAK_Z(this, id, size); }
    void Add(void* property) { impl__AddProperty_CPropertySection__QEAAXPEAVCProperty___Z(this, property); }
    void Remove(DWORD id) { impl__Remove_CPropertySection__QEAAXK_Z(this, id); }
    BOOL SetValue(DWORD id, void* value) { return impl__Set_CPropertySection__QEAAHKPEAX_Z(this, id, value); }
    BOOL Set(DWORD id, void* value, DWORD type) {
        return impl__Set_CPropertySection__QEAAHKPEAXK_Z(this, id, value, type);
    }
    BOOL ReadFrom(IStream* stream, LONGLONG setStart) {
        return impl__ReadFromStream_CPropertySection__QEAAHPEAUIStream__T_LARGE_INTEGER___Z(this, stream, setStart);
    }
    BOOL WriteTo(IStream* stream) { return impl__WriteToStream_CPropertySection__QEAAHPEAUIStream___Z(this, stream); }
};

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

class PropertySet {
public:
    explicit PropertySet(const CLSID& classID) {
        const openmfc::detail::tables::InstallOnReturn table(&sections_, openmfc::detail::tables::of::CPtrList);
        header_.byteOrder = kLittleEndian;
        header_.classID = classID;
    }
    ~PropertySet() { RemoveAll(); }

    SetHeader& Header() { return header_; }
    OpenMFC_CPtrList& Sections() { return sections_; }

    // The first section of the format; a program can add more of the same.
    Section* Find(const GUID& formatID) const {
        const auto* node = FindNode(formatID);
        return node ? static_cast<Section*>(node->data) : nullptr;
    }

    Section* FindOrAdd(const GUID& formatID) {
        Section* section = Find(formatID);
        if (!section) {
            section = Section::Create(formatID);
            sections_.AddTail(section);
        }
        return section;
    }

    void Remove(const GUID& formatID) {
        if (auto* node = FindNode(formatID)) {
            auto* section = static_cast<Section*>(node->data);
            sections_.RemoveAt(reinterpret_cast<__POSITION*>(node));
            Section::Delete(section);
        }
    }

    void RemoveAll() {
        while (!sections_.IsEmpty()) Section::Delete(static_cast<Section*>(sections_.RemoveHead()));
    }

    BOOL ReadFrom(IStream* stream);
    BOOL WriteTo(IStream* stream);

private:
    OpenMFC_CPtrList::CNode* FindNode(const GUID& formatID) const {
        for (auto* node = sections_.m_pNodeHead; node; node = node->pNext)
            if (node->data && static_cast<Section*>(node->data)->FormatID() == formatID) return node;
        return nullptr;
    }

    SetHeader header_ = {};
    OpenMFC_CPtrList sections_;
};

// A second pointer into the stream walks through the table while the first one
// moves from section to section.
BOOL PropertySet::ReadFrom(IStream* stream) {
    RemoveAll();
    ULONGLONG start = 0;
    Seek(stream, 0, STREAM_SEEK_CUR, &start);
    if (!Read(stream, &header_, sizeof(header_))) return FALSE;
    const StreamPointer table = Clone(stream);
    if (!table) return FALSE;

    // The number comes from the stream, but its table ends with the stream too.
    const DWORD count = header_.sections;
    for (DWORD i = 0; i < count; ++i) {
        SectionPosition entry;
        if (!Read(table.get(), &entry, sizeof(entry))) return FALSE;
        Seek(stream, start, STREAM_SEEK_SET);
        Seek(stream, entry.offset, STREAM_SEEK_CUR);
        Section* section = Section::Create(entry.formatID);
        sections_.AddTail(section);
        // Damage in one section does not keep the others from being read.
        section->ReadFrom(stream, static_cast<LONGLONG>(start));
    }
    return TRUE;
}

// Positions of sections are counted from the start of the stream, even if the
// set begins later. Microsoft's DLL does this too.
BOOL PropertySet::WriteTo(IStream* stream) {
    header_.sections = static_cast<DWORD>(sections_.GetCount());
    if (!Write(stream, &header_, sizeof(header_))) return FALSE;
    const StreamPointer table = Clone(stream);
    if (!table) return FALSE;

    ULONGLONG position = 0;
    Seek(stream, static_cast<LONGLONG>(header_.sections) * sizeof(SectionPosition), STREAM_SEEK_CUR, &position);
    for (auto* node = sections_.m_pNodeHead; node; node = node->pNext) {
        auto* section = static_cast<Section*>(node->data);
        if (!section || !section->WriteTo(stream)) return FALSE;
        const SectionPosition entry = {section->FormatID(), static_cast<DWORD>(position)};
        if (!Write(table.get(), &entry, sizeof(entry))) return FALSE;
        Seek(stream, 0, STREAM_SEEK_CUR, &position);
    }
    return TRUE;
}

PropertySet* Self(void* object) { return static_cast<PropertySet*>(object); }

}  // namespace

extern "C" void* MS_ABI impl__Get_CPropertySet__QEAAPEAXU_GUID__KPEAK_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID, unsigned long* pcb);

// Symbol: ??0CPropertySet@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPropertySet__QEAA_XZ(void* pThis)
{ return new (pThis) PropertySet(CLSID_NULL); }

// Symbol: ??0CPropertySet@@QEAA@U_GUID@@@Z
extern "C" void* MS_ABI impl___0CPropertySet__QEAA_U_GUID___Z(void* pThis, const GUID* pClsID)
{ return new (pThis) PropertySet(*pClsID); }

// Symbol: ??1CPropertySet@@QEAA@XZ
extern "C" void MS_ABI impl___1CPropertySet__QEAA_XZ(void* pThis)
{ Self(pThis)->~PropertySet(); }

// Symbol: ?AddProperty@CPropertySet@@QEAAXU_GUID@@PEAVCProperty@@@Z
extern "C" void MS_ABI impl__AddProperty_CPropertySet__QEAAXU_GUID__PEAVCProperty___Z(void* pThis, const GUID* pFormatID, void* pProp)
{ if (Section* section = Self(pThis)->Find(*pFormatID)) section->Add(pProp); }

// Symbol: ?AddSection@CPropertySet@@QEAAPEAVCPropertySection@@U_GUID@@@Z
extern "C" void* MS_ABI impl__AddSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void* pThis, const GUID* pFormatID)
{ return Self(pThis)->FindOrAdd(*pFormatID); }

// Symbol: ?AddSection@CPropertySet@@QEAAXPEAVCPropertySection@@@Z
extern "C" void MS_ABI impl__AddSection_CPropertySet__QEAAXPEAVCPropertySection___Z(void* pThis, void* pSect)
{ Self(pThis)->Sections().AddTail(pSect); }

// Symbol: ?Get@CPropertySet@@QEAAPEAXU_GUID@@K@Z
extern "C" void* MS_ABI impl__Get_CPropertySet__QEAAPEAXU_GUID__K_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID)
{ return impl__Get_CPropertySet__QEAAPEAXU_GUID__KPEAK_Z(pThis, pFormatID, dwPropID, nullptr); }

// Symbol: ?Get@CPropertySet@@QEAAPEAXU_GUID@@KPEAK@Z
extern "C" void* MS_ABI impl__Get_CPropertySet__QEAAPEAXU_GUID__KPEAK_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID, unsigned long* pcb)
{
    Section* section = Self(pThis)->Find(*pFormatID);
    return section ? section->Get(dwPropID, pcb) : nullptr;
}

// Symbol: ?GetByteOrder@CPropertySet@@QEAAGXZ
extern "C" unsigned short MS_ABI impl__GetByteOrder_CPropertySet__QEAAGXZ(void* pThis)
{ return Self(pThis)->Header().byteOrder; }

// Symbol: ?GetClassID@CPropertySet@@QEAA?AU_GUID@@XZ
extern "C" void* MS_ABI impl__GetClassID_CPropertySet__QEAA_AU_GUID__XZ(void* pThis, GUID* pResult)
{ return new (pResult) GUID(Self(pThis)->Header().classID); }

// Symbol: ?GetCount@CPropertySet@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetCount_CPropertySet__QEAAKXZ(void* pThis)
{ return static_cast<unsigned long>(Self(pThis)->Sections().GetCount()); }

// Symbol: ?GetFormatVersion@CPropertySet@@QEAAGXZ
extern "C" unsigned short MS_ABI impl__GetFormatVersion_CPropertySet__QEAAGXZ(void* pThis)
{ return Self(pThis)->Header().formatVersion; }

// Symbol: ?GetList@CPropertySet@@QEAAPEAVCPtrList@@XZ
extern "C" void* MS_ABI impl__GetList_CPropertySet__QEAAPEAVCPtrList__XZ(void* pThis)
{ return &Self(pThis)->Sections(); }

// Symbol: ?GetOSVersion@CPropertySet@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetOSVersion_CPropertySet__QEAAKXZ(void* pThis)
{ return Self(pThis)->Header().systemVersion; }

// Symbol: ?GetProperty@CPropertySet@@QEAAPEAVCProperty@@U_GUID@@K@Z
extern "C" void* MS_ABI impl__GetProperty_CPropertySet__QEAAPEAVCProperty__U_GUID__K_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID)
{
    Section* section = Self(pThis)->Find(*pFormatID);
    return section ? section->Find(dwPropID) : nullptr;
}

// Symbol: ?GetSection@CPropertySet@@QEAAPEAVCPropertySection@@U_GUID@@@Z
extern "C" void* MS_ABI impl__GetSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void* pThis, const GUID* pFormatID)
{ return Self(pThis)->Find(*pFormatID); }

// Symbol: ?ReadFromStream@CPropertySet@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__ReadFromStream_CPropertySet__QEAAHPEAUIStream___Z(void* pThis, IStream* pStream)
{ return pStream && Self(pThis)->ReadFrom(pStream); }

// Symbol: ?Remove@CPropertySet@@QEAAXU_GUID@@@Z
extern "C" void MS_ABI impl__Remove_CPropertySet__QEAAXU_GUID___Z(void* pThis, const GUID* pFormatID)
{ Self(pThis)->Remove(*pFormatID); }

// Symbol: ?Remove@CPropertySet@@QEAAXU_GUID@@K@Z
extern "C" void MS_ABI impl__Remove_CPropertySet__QEAAXU_GUID__K_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID)
{ if (Section* section = Self(pThis)->Find(*pFormatID)) section->Remove(dwPropID); }

// Symbol: ?RemoveAll@CPropertySet@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CPropertySet__QEAAXXZ(void* pThis)
{ Self(pThis)->RemoveAll(); }

// Symbol: ?Set@CPropertySet@@QEAAHU_GUID@@KPEAX@Z
extern "C" int MS_ABI impl__Set_CPropertySet__QEAAHU_GUID__KPEAX_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID, void* pValue)
{
    Section* section = Self(pThis)->Find(*pFormatID);
    return section && section->SetValue(dwPropID, pValue);
}

// Symbol: ?Set@CPropertySet@@QEAAHU_GUID@@KPEAXK@Z
extern "C" int MS_ABI impl__Set_CPropertySet__QEAAHU_GUID__KPEAXK_Z(void* pThis, const GUID* pFormatID, unsigned long dwPropID, void* pValue, unsigned long dwType)
{ return Self(pThis)->FindOrAdd(*pFormatID)->Set(dwPropID, pValue, dwType); }

// Symbol: ?SetClassID@CPropertySet@@QEAAXU_GUID@@@Z
extern "C" void MS_ABI impl__SetClassID_CPropertySet__QEAAXU_GUID___Z(void* pThis, const GUID* pClsID)
{ Self(pThis)->Header().classID = *pClsID; }

// Symbol: ?SetFormatVersion@CPropertySet@@QEAAXG@Z
extern "C" void MS_ABI impl__SetFormatVersion_CPropertySet__QEAAXG_Z(void* pThis, unsigned short wFmtVersion)
{ Self(pThis)->Header().formatVersion = wFmtVersion; }

// Symbol: ?SetOSVersion@CPropertySet@@QEAAXK@Z
extern "C" void MS_ABI impl__SetOSVersion_CPropertySet__QEAAXK_Z(void* pThis, unsigned long dwOSVer)
{ Self(pThis)->Header().systemVersion = dwOSVer; }

// Symbol: ?WriteToStream@CPropertySet@@QEAAHPEAUIStream@@@Z
extern "C" int MS_ABI impl__WriteToStream_CPropertySet__QEAAHPEAUIStream___Z(void* pThis, IStream* pStream)
{ return pStream && Self(pThis)->WriteTo(pStream); }

