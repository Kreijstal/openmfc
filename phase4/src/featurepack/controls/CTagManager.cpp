// CTagManager — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"
#include "detail/RetailControlVftables.h"

extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
// Symbol: ??0CTagManager@@QEAA@PEB_W@Z
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* self, const wchar_t* buffer) {
    return new (self) CTagManager(buffer);
}
// Symbol: ??1CTagManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void* self) {
    static_cast<CTagManager*>(self)->CTagManager::~CTagManager();
}
// Symbol: ?SetBuffer@CTagManager@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetBuffer_CTagManager__QEAAXPEB_W_Z(void* self, const wchar_t* buffer) {
    static_cast<CTagManager*>(self)->m_strBuffer = buffer ? buffer : L"";
}
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" int MS_ABI impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z(CStdioFile*, const wchar_t*, UINT, void*);
static BOOL TagLoadResource(CTagManager* self, const wchar_t* name, const wchar_t* type) {
    // Retail 0x13d980: resources contain a null-terminated ACP string.
    if (!name || !type) return FALSE;
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, type);
    HRSRC resource = ::FindResourceW(module, name, type);
    if (!resource) return FALSE;
    HGLOBAL loaded = ::LoadResource(module, resource);
    if (!loaded) return FALSE;
    const char* text = static_cast<const char*>(::LockResource(loaded));
    if (!text) { AfxThrowResourceException(); return FALSE; }
    int count = ::MultiByteToWideChar(CP_ACP, 0, text, -1, nullptr, 0);
    if (!count) return FALSE;
    std::wstring wide(count, L'\0');
    if (!::MultiByteToWideChar(CP_ACP, 0, text, -1, &wide[0], count)) return FALSE;
    self->m_strBuffer = wide.c_str();
    return TRUE;
}
// Symbol: ?LoadFromFile@CTagManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromFile_CTagManager__QEAAHPEB_W_Z(void* self, const wchar_t* path) {
    auto* tag = static_cast<CTagManager*>(self);
    tag->m_strBuffer.Empty();
    std::wstring filename = path ? path : L"";
    if (filename.find_first_of(L"\\/:") == std::wstring::npos) {
        wchar_t module[MAX_PATH] = {};
        if (::GetModuleFileNameW(nullptr, module, MAX_PATH)) {
            std::wstring directory(module);
            size_t split = directory.find_last_of(L"\\/");
            if (split != std::wstring::npos) filename = directory.substr(0, split + 1) + filename;
        }
    }
    CStdioFile file;
    if (!impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z(&file, filename.c_str(), 0, nullptr)) return FALSE;
    CString line, buffer;
    while (file.CStdioFile::ReadString(line)) buffer += line;
    tag->m_strBuffer = buffer;
    return TRUE;
}
// Symbol: ?LoadFromResource@CTagManager@@QEAAHIPEB_W@Z
extern "C" int MS_ABI impl__LoadFromResource_CTagManager__QEAAHIPEB_W_Z(void* self, unsigned int resourceId, const wchar_t* type) {
    return TagLoadResource(static_cast<CTagManager*>(self), MAKEINTRESOURCEW(resourceId), type);
}
// Symbol: ?LoadFromResource@CTagManager@@QEAAHPEB_W0@Z
extern "C" int MS_ABI impl__LoadFromResource_CTagManager__QEAAHPEB_W0_Z(void* self, const wchar_t* resourceName, const wchar_t* type) {
    return TagLoadResource(static_cast<CTagManager*>(self), resourceName, type);
}
// Symbol: ?ParseColor@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAK@Z
extern "C" int MS_ABI impl__ParseColor_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(
    const CString* value, unsigned long* color) {
    // Retail 0x13e5d0: RGB tags or three comma-separated decimal channels;
    // one decimal component is a packed COLORREF. Four components are invalid.
    if (!value || !color) return FALSE;
    const std::wstring text=CStringText(value);
    std::wstring red,green,blue,alpha;
    std::vector<std::wstring> values;
    if (ExtractNamedValue(text,L"R",&red,true) && ExtractNamedValue(text,L"G",&green,true) && ExtractNamedValue(text,L"B",&blue,true)) {
        values={red,green,blue};
        if (ExtractNamedValue(text,L"A",&alpha,true) && !alpha.empty()) values.push_back(alpha);
    } else values=SplitList(text.c_str());
    if (values.size()==3) { *color=RGB(_wtol(values[0].c_str()),_wtol(values[1].c_str()),_wtol(values[2].c_str())); return TRUE; }
    if (values.size()==1 && !values[0].empty()) { *color=static_cast<COLORREF>(_wtol(values[0].c_str())); return TRUE; }
    return FALSE;
}
// Symbol: ?ParseColorHEX@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAK@Z
extern "C" int MS_ABI impl__ParseColorHEX_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(
    const CString* value, unsigned long* color) {
    return ParseUnsignedHex(CStringText(value), color) ? TRUE : FALSE;
}
// Symbol: ?ParsePoint@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCPoint@@@Z
extern "C" int MS_ABI impl__ParsePoint_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCPoint___Z(
    const CString* value, CPoint* point) {
    int parts[2] = {};
    if (!point || !ParseInts(CStringText(value), parts, 2)) return FALSE;
    point->SetPoint(parts[0], parts[1]);
    return TRUE;
}
// Symbol: ?ParseSize@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCSize@@@Z
extern "C" int MS_ABI impl__ParseSize_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCSize___Z(
    const CString* value, CSize* size) {
    int parts[2] = {};
    if (!size || !ParseInts(CStringText(value), parts, 2)) return FALSE;
    size->SetSize(parts[0], parts[1]);
    return TRUE;
}
// Symbol: ?ParseRect@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCRect@@@Z
extern "C" int MS_ABI impl__ParseRect_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(
    const CString* value, CRect* rect) {
    int parts[4] = {};
    if (!rect || !ParseInts(CStringText(value), parts, 4)) return FALSE;
    rect->SetRect(parts[0], parts[1], parts[2], parts[3]);
    return TRUE;
}
// Symbol: ?ParseFont@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAUtagLOGFONTW@@@Z
extern "C" int MS_ABI impl__ParseFont_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAUtagLOGFONTW___Z(
    const CString* value, LOGFONTW* font) {
    return ParseFontText(CStringText(value), font) ? TRUE : FALSE;
}
// Symbol: ?ParseString@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@0AEAVCStringArray@@HH@Z
extern "C" int MS_ABI impl__ParseString_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__0AEAVCStringArray__HH_Z(
    const CString* value, const CString* separators, CStringArray* output, int trim, int removeEmpty) {
    if (!value || !output) return FALSE;
    output->RemoveAll();

    const wchar_t* sep = separators ? static_cast<const wchar_t*>(*separators) : L",;";
    std::wstring text = static_cast<const wchar_t*>(*value);
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find_first_of(sep, start);
        std::wstring token = text.substr(start, end == std::wstring::npos ? std::wstring::npos : end - start);
        if (trim) {
            size_t first = token.find_first_not_of(L" \t\r\n");
            size_t last = token.find_last_not_of(L" \t\r\n");
            token = first == std::wstring::npos ? L"" : token.substr(first, last - first + 1);
        }
        if (!removeEmpty || !token.empty()) output->Add(CString(token.c_str()));
        if (end == std::wstring::npos) break;
        start = end + 1;
    }
    return TRUE;
}
// Symbol: ?ExcludeTag@CTagManager@@QEAAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" int MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* self, const wchar_t* tag, CString* value, int trim) {
    if (!value || !tag) return FALSE;
    // Retail RVA 0x13df50: match nested equal tags, trim the extracted text,
    // and remove the entire matched element from the object's CString.
    std::wstring buffer = static_cast<CTagManager*>(self)->m_strBuffer.GetString();
    std::wstring open = L"<" + std::wstring(tag) + L">";
    std::wstring close = L"</" + std::wstring(tag) + L">";
    size_t start = buffer.find(open);
    if (start == std::wstring::npos) return FALSE;
    size_t content = start + open.size(), cursor = content, finish = std::wstring::npos;
    int depth = 1;
    while (depth) {
        size_t next = buffer.find(L'<', cursor);
        if (next == std::wstring::npos) return FALSE;
        if (buffer.compare(next, open.size(), open) == 0) { ++depth; cursor = next + open.size(); }
        else if (buffer.compare(next, close.size(), close) == 0) {
            --depth;
            if (!depth) { finish = next; break; }
            cursor = next + close.size();
        } else cursor = next + 1;
    }
    std::wstring extracted = buffer.substr(content, finish - content);
    size_t first = 0, last = extracted.size();
    while (first < last && std::iswspace(extracted[first])) ++first;
    while (last > first && std::iswspace(extracted[last - 1])) --last;
    extracted = extracted.substr(first, last - first);
    buffer.erase(start, finish + close.size() - start);
    static_cast<CTagManager*>(self)->m_strBuffer = buffer.c_str();
    if (trim) { // Retail's argument is bIsCharsList, not a trim switch.
        if (extracted.size() > 1 && extracted.front() == L'"') extracted = extracted.substr(1, extracted.size() - 2);
        const std::pair<const wchar_t*, const wchar_t*> escapes[] = {
            {L"\\t", L"\t"}, {L"\\n", L"\n"}, {L"\\r", L"\r"}, {L"\\b", L"\b"},
            {L"LT", L"<"}, {L"GT", L">"}, {L"AMP", L"&"}
        };
        for (auto escape : escapes) {
            size_t pos = 0, from = wcslen(escape.first), to = wcslen(escape.second);
            while ((pos = extracted.find(escape.first, pos)) != std::wstring::npos) {
                extracted.replace(pos, from, escape.second);
                pos += to;
            }
        }
    }
    *value = extracted.c_str();
    return TRUE;
}
// Symbol: ?ReadBool@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAH@Z
extern "C" int MS_ABI impl__ReadBool_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void* self, const CString* tag, int* value) {
    std::wstring text;
    return value && GetTagManagerValue(self, tag, &text) && ParseBoolText(text.c_str(), value) ? TRUE : FALSE;
}
// Symbol: ?ReadColor@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAK@Z
extern "C" int MS_ABI impl__ReadColor_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(
    void* self, const CString* tag, unsigned long* value) {
    std::wstring text;
    if (!value || !GetTagManagerValue(self,tag,&text)) return FALSE;
    const CString colorText(text.c_str());
    return impl__ParseColor_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(&colorText,value);
}
// Symbol: ?ReadFont@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAUtagLOGFONTW@@@Z
extern "C" int MS_ABI impl__ReadFont_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAUtagLOGFONTW___Z(
    void* self, const CString* tag, LOGFONTW* value) {
    std::wstring text;
    return value && GetTagManagerValue(self, tag, &text) && ParseFontText(text.c_str(), value) ? TRUE : FALSE;
}
// Symbol: ?ReadInt@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAH@Z
extern "C" int MS_ABI impl__ReadInt_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void* self, const CString* tag, int* value) {
    std::wstring text;
    return value && GetTagManagerValue(self, tag, &text) && ParseSingleInt(text.c_str(), value) ? TRUE : FALSE;
}
// Symbol: ?ReadPoint@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCPoint@@@Z
extern "C" int MS_ABI impl__ReadPoint_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCPoint___Z(
    void* self, const CString* tag, CPoint* value) {
    std::wstring text;
    int parts[2] = {};
    if (!value || !GetTagManagerValue(self, tag, &text) || !ParseInts(text.c_str(), parts, 2)) return FALSE;
    value->SetPoint(parts[0], parts[1]);
    return TRUE;
}
// Symbol: ?ReadRect@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCRect@@@Z
extern "C" int MS_ABI impl__ReadRect_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(
    void* self, const CString* tag, CRect* value) {
    std::wstring text;
    int parts[4] = {};
    if (!value || !GetTagManagerValue(self, tag, &text) || !ParseInts(text.c_str(), parts, 4)) return FALSE;
    value->SetRect(parts[0], parts[1], parts[2], parts[3]);
    return TRUE;
}
// Symbol: ?ReadSize@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCSize@@@Z
extern "C" int MS_ABI impl__ReadSize_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCSize___Z(
    void* self, const CString* tag, CSize* value) {
    std::wstring text;
    int parts[2] = {};
    if (!value || !GetTagManagerValue(self, tag, &text) || !ParseInts(text.c_str(), parts, 2)) return FALSE;
    value->SetSize(parts[0], parts[1]);
    return TRUE;
}
// Symbol: ?ParseControlRendererInfo@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRendererInfo@@@Z
extern "C" int MS_ABI impl__ParseControlRendererInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRendererInfo___Z(
    const CString* value, CMFCControlRendererInfo* info) {
    // Retail 0x13fad0..0x13fd75: preserve the caller's resource and commit
    // only a valid rectangle. CommonInit supplies transparent/default flags.
    if (!value || !info) return FALSE;
    struct Tags {
        alignas(8) unsigned char storage[sizeof(CTagManager)];
        explicit Tags(const wchar_t* text) { impl___0CTagManager__QEAA_PEB_W_Z(storage,text); }
        ~Tags() { impl___1CTagManager__UEAA_XZ(storage); }
    } tags(CStringText(value));
    CMFCControlRendererInfo parsed;
    parsed.SetResourceID(info->GetResourceID());
    const CString rectTag(L"RECT"),sizeTag(L"SIZE"),corners(L"CORNERS"),sides(L"SIDES"),interior(L"INTERIOR"),transparent(L"TRANSPARENT"),premultiply(L"PREMLTCHECK");
    if (!impl__ReadRect_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(tags.storage,&rectTag,&parsed.m_rectImage)) {
        CSize size(0,0);
        if (impl__ReadSize_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCSize___Z(tags.storage,&sizeTag,&size)) parsed.m_rectImage=CRect(0,0,size.cx,size.cy);
    }
    if (parsed.m_rectImage.IsRectEmpty()) return FALSE;
    impl__ReadRect_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(tags.storage,&corners,&parsed.m_rectCorners);
    impl__ReadRect_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(tags.storage,&sides,&parsed.m_rectSides);
    impl__ReadRect_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCRect___Z(tags.storage,&interior,&parsed.m_rectInter);
    impl__ReadColor_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(tags.storage,&transparent,&parsed.m_clrTransparent);
    impl__ReadBool_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(tags.storage,&premultiply,&parsed.m_bPreMultiplyCheck);
    *info=parsed;
    return TRUE;
}
// Symbol: ?ParseControlRenderer@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRenderer@@I@Z
extern "C" int MS_ABI impl__ParseControlRenderer_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__I_Z(
    const CString* value, CMFCControlRenderer* renderer, unsigned int id) {
    if (!renderer) return FALSE;
    // Retail 0x13fdfb: failure must leave the renderer cleared.
    reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(renderer))[12])(renderer);
    CMFCControlRendererInfo info;
    info.SetResourceID(MAKEINTRESOURCEW(static_cast<WORD>(id)));
    if (!impl__ParseControlRendererInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRendererInfo___Z(value, &info)) return FALSE;
    return renderer->Create(info, FALSE);
}
// Symbol: ?ParseControlRenderer@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRenderer@@PEB_W@Z
extern "C" int MS_ABI impl__ParseControlRenderer_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__PEB_W_Z(
    const CString* value, CMFCControlRenderer* renderer, const wchar_t* resource) {
    if (!renderer) return FALSE;
    // Retail 0x13fdfb: failure must leave the renderer cleared.
    reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(renderer))[12])(renderer);
    CMFCControlRendererInfo info; info.SetResourceID(resource);
    if (!impl__ParseControlRendererInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRendererInfo___Z(value,&info)) return FALSE;
    return renderer->Create(info,FALSE);
}
// Retail 0x13f8f0: clear first, require SIZE, preserve default transparency
// when TRANSPARENT is absent, and load the supplied resource name.
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(CMFCToolBarImages*,const wchar_t*,HINSTANCE,int);
extern "C" int MS_ABI impl__Mirror_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages*);
struct ImageTagMembers : CMFCToolBarImages {
    static COLORREF& Transparent(CMFCToolBarImages* p) { return p->*&ImageTagMembers::m_clrTransparent; }
    static BOOL& Premultiply(CMFCToolBarImages* p) { return p->*&ImageTagMembers::m_bAutoCheckPremlt; }
    static CSize& Size(CMFCToolBarImages* p) { return p->*&ImageTagMembers::m_sizeImage; }
    static HBITMAP Well(CMFCToolBarImages* p) { return p->*&ImageTagMembers::m_hbmImageWell; }
};
static BOOL ParseImageTags(const CString* value,CMFCToolBarImages* images,const wchar_t* resource) {
    struct Tags {
        alignas(8) unsigned char storage[sizeof(CTagManager)];
        explicit Tags(const wchar_t* text) { impl___0CTagManager__QEAA_PEB_W_Z(storage,text); }
        ~Tags() { impl___1CTagManager__UEAA_XZ(storage); }
    } tags(CStringText(value));
    images->Clear(); ImageTagMembers::Transparent(images)=(COLORREF)-1;
    CString sizeTag(L"SIZE"),premultiplyTag(L"PREMLTCHECK"),transparentTag(L"TRANSPARENT"); CSize size(0,0);
    if (!impl__ReadSize_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCSize___Z(tags.storage,&sizeTag,&size) || (size.cx==0 && size.cy==0)) return FALSE;
    BOOL premultiply=TRUE;
    impl__ReadBool_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(tags.storage,&premultiplyTag,&premultiply);
    ImageTagMembers::Premultiply(images)=premultiply; ImageTagMembers::Size(images)=size;
    impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(images,resource,nullptr,FALSE);
    COLORREF transparent=0xff000000;
    if (impl__ReadColor_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAK_Z(tags.storage,&transparentTag,&transparent)) ImageTagMembers::Transparent(images)=transparent;
    BITMAP bitmap={};
    if (CMFCToolBarImages::m_bIsRTL && ImageTagMembers::Well(images) && transparent==0xff000000 &&
        ::GetObjectW(ImageTagMembers::Well(images),sizeof(bitmap),&bitmap) && bitmap.bmBitsPixel==32)
        impl__Mirror_CMFCToolBarImages__QEAAHXZ(images);
    return TRUE;
}
// Symbol: ?ParseToolBarImages@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolBarImages@@I@Z
extern "C" int MS_ABI impl__ParseToolBarImages_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__I_Z(
    const CString* value, CMFCToolBarImages* images, unsigned int id) {
    if (!images) return FALSE;
    return ParseImageTags(value,images,MAKEINTRESOURCEW(static_cast<WORD>(id)));
}
// Symbol: ?ParseToolBarImages@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolBarImages@@PEB_W@Z
extern "C" int MS_ABI impl__ParseToolBarImages_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__PEB_W_Z(
    const CString* value, CMFCToolBarImages* images, const wchar_t* resourceId) {
    if (!images) return FALSE;
    return ParseImageTags(value,images,resourceId);
}
// Symbol: ?ParseToolTipInfo@CTagManager@@SAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolTipInfo@@@Z
extern "C" int MS_ABI impl__ParseToolTipInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolTipInfo___Z(
    const CString* value, CMFCToolTipInfo* info) {
    if (!info) return FALSE;
    ToolTipInfoState parsed;
    if (!ParseToolTipInfoText(CStringText(value), &parsed)) return FALSE;
    g_toolTipInfoStates[info] = parsed;
    return TRUE;
}
// Symbol: ?ReadControlRendererInfo@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRendererInfo@@@Z
extern "C" int MS_ABI impl__ReadControlRendererInfo_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRendererInfo___Z(
    void* self, const CString* tag, CMFCControlRendererInfo* info) {
    std::wstring text;
    CString value;
    if (!info || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseControlRendererInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRendererInfo___Z(&value, info);
}
// Symbol: ?ReadControlRenderer@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRenderer@@I@Z
extern "C" int MS_ABI impl__ReadControlRenderer_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__I_Z(
    void* self, const CString* tag, CMFCControlRenderer* renderer, unsigned int id) {
    std::wstring text;
    CString value;
    if (!renderer || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseControlRenderer_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__I_Z(&value, renderer, id);
}
// Symbol: ?ReadControlRenderer@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCControlRenderer@@PEB_W@Z
extern "C" int MS_ABI impl__ReadControlRenderer_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__PEB_W_Z(
    void* self, const CString* tag, CMFCControlRenderer* renderer, const wchar_t* resourceId) {
    std::wstring text;
    CString value;
    if (!renderer || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseControlRenderer_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCControlRenderer__PEB_W_Z(&value, renderer, resourceId);
}
// Symbol: ?ReadToolBarImages@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolBarImages@@I@Z
extern "C" int MS_ABI impl__ReadToolBarImages_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__I_Z(
    void* self, const CString* tag, CMFCToolBarImages* images, unsigned int id) {
    std::wstring text;
    CString value;
    if (!images || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseToolBarImages_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__I_Z(&value, images, id);
}
// Symbol: ?ReadToolBarImages@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolBarImages@@PEB_W@Z
extern "C" int MS_ABI impl__ReadToolBarImages_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__PEB_W_Z(
    void* self, const CString* tag, CMFCToolBarImages* images, const wchar_t* resourceId) {
    std::wstring text;
    CString value;
    if (!images || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseToolBarImages_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolBarImages__PEB_W_Z(&value, images, resourceId);
}
// Symbol: ?ReadToolTipInfo@CTagManager@@QEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAVCMFCToolTipInfo@@@Z
extern "C" int MS_ABI impl__ReadToolTipInfo_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolTipInfo___Z(
    void* self, const CString* tag, CMFCToolTipInfo* info) {
    std::wstring text;
    CString value;
    if (!info || !GetTagManagerValue(self, tag, &text)) return FALSE;
    value = text.c_str();
    return impl__ParseToolTipInfo_CTagManager__SAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAVCMFCToolTipInfo___Z(&value, info);
}

CTagManager::CTagManager(const wchar_t* buffer) : m_strBuffer(buffer ? buffer : L"") { InstallControlVft(this, g_retailVft_CTagManager); }
CTagManager::~CTagManager() { InstallControlVft(this, g_retailVft_CTagManager); }
