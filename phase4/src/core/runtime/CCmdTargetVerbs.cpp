// OLE verbs are message-map entries, in derived-to-base declaration order.
#define OPENMFC_APPCORE_IMPL
#include "detail/OleVerbSupport.h"
#include <cstdlib>
#include <cstring>
#include <new>

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);

namespace {
constexpr UINT verbMessage = 0xC002;       // afxole.h: ON_OLEVERB and ON_STDOLEVERB

// ON_OLEVERB writes 1 as the verb. Such verbs are numbered from 0 in the order of the maps.
bool IsCustomVerb(const AFX_MSGMAP_ENTRY& entry) {
    return entry.nMessage == verbMessage && entry.nCode == 0 && entry.nID <= 1 && entry.nLastID >= 1;
}

bool IsStandardVerb(const AFX_MSGMAP_ENTRY& entry, UINT verb) {
    return entry.nMessage == verbMessage && entry.nCode == 0 && entry.nID <= verb && entry.nLastID >= verb;
}

// Calls the function with the entries of the class and then those of its base classes until
// it returns true.
template<class Function>
bool ForEachEntry(const CCmdTarget& target, Function function) {
    struct Access : CCmdTarget {
        using CCmdTarget::GetMessageMap;
    };
    const AFX_MSGMAP* map = static_cast<const Access&>(target).GetMessageMap();
    while (map) {
        for (const auto* entry = map->lpEntries; entry->nSig != AfxSig_end; ++entry)
            if (function(*entry)) return true;
        map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr;
    }
    return false;
}

using VerbHandler = BOOL (CCmdTarget::*)(MSG*, HWND, const RECT*);

// Allocation is staged so failed resource/name/object allocation releases all
// entries already collected, including when an MFC exception unwinds the walk.
struct Verbs {
    OLEVERB* data=nullptr;
    ULONG count=0,capacity=0;
    ~Verbs() {
        for(ULONG i=0;i<count;++i)CoTaskMemFree(data[i].lpszVerbName);
        std::free(data);
    }
    void Append(UINT resource) {
        if(count==capacity) {
            size_t next=static_cast<size_t>(capacity)+10;
            if(next>ULONG_MAX || next>SIZE_MAX/sizeof(OLEVERB)) {
                impl__AfxThrowMemoryException__YAXXZ();return;
            }
            auto* grown=static_cast<OLEVERB*>(std::realloc(data,next*sizeof(OLEVERB)));
            if(!grown) { impl__AfxThrowMemoryException__YAXXZ();return; }
            data=grown;capacity=static_cast<ULONG>(next);
        }
        const wchar_t* name=nullptr;
        HINSTANCE module=static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(resource));
        int length=module ? LoadStringW(module,resource,reinterpret_cast<LPWSTR>(&name),0) : 0;
        if(!length) { name=L"<unknown verb>";length=14; }
        auto* copy=static_cast<wchar_t*>(CoTaskMemAlloc((static_cast<size_t>(length)+1)*sizeof(wchar_t)));
        if(!copy) { impl__AfxThrowMemoryException__YAXXZ();return; }
        std::memcpy(copy,name,length*sizeof(wchar_t));copy[length]=0;
        data[count]={static_cast<LONG>(count),copy,0,OLEVERBATTRIB_ONCONTAINERMENU};
        ++count;
    }
};
}

// Symbol: ?DoOleVerb@CCmdTarget@@QEAAHJPEAUtagMSG@@PEAUHWND__@@PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__DoOleVerb_CCmdTarget__QEAAHJPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z(
    CCmdTarget* target,long verb,void* message,void* parent,const void* rectangle) {
    AFX_PMSG handler = nullptr;
    long number = 0;
    ForEachEntry(*target, [&](const AFX_MSGMAP_ENTRY& entry) {
        const bool found = IsCustomVerb(entry) ? number++ == verb : IsStandardVerb(entry, static_cast<UINT>(verb));
        if (found) handler = entry.pfn;
        return found;
    });
    if (!handler) return FALSE;
    const BOOL done = (target->*reinterpret_cast<VerbHandler>(handler))(
        static_cast<MSG*>(message), static_cast<HWND>(parent), static_cast<const RECT*>(rectangle));
    if (!done) impl__AfxThrowOleException__YAXJ_Z(S_OK);
    return TRUE;
}

// Symbol: ?EnumOleVerbs@CCmdTarget@@QEAAHPEAPEAUIEnumOLEVERB@@@Z
extern "C" int MS_ABI impl__EnumOleVerbs_CCmdTarget__QEAAHPEAPEAUIEnumOLEVERB___Z(CCmdTarget* target,void** out) {
    if (!out) impl__AfxThrowInvalidArgException__YAXXZ();
    *out = nullptr;
    Verbs verbs;
    ForEachEntry(*target, [&](const AFX_MSGMAP_ENTRY& entry) {
        if (IsCustomVerb(entry)) verbs.Append(static_cast<UINT>(entry.nSig));
        return false;
    });
    if (!verbs.count) return FALSE;
    auto* enumerator = new CEnumOleVerb;
    enumerator->SetVerbs(verbs.data, verbs.count);
    verbs.data = nullptr;            // the enumerator owns them now
    verbs.count = 0;
    *out = enumerator->Interface();
    return TRUE;
}

BOOL CCmdTarget::DoOleVerb(LONG verb,MSG* message,HWND parent,const RECT* rectangle) {
    return impl__DoOleVerb_CCmdTarget__QEAAHJPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z(this,verb,message,parent,rectangle);
}
BOOL CCmdTarget::EnumOleVerbs(IEnumOLEVERB** out) {
    return impl__EnumOleVerbs_CCmdTarget__QEAAHPEAPEAUIEnumOLEVERB___Z(this,reinterpret_cast<void**>(out));
}
