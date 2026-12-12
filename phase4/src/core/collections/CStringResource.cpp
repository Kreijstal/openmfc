// Native Unicode CString resource loading preserves the destination on misses.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "detail/StringResourceSupport.h"
#include <cerrno>
extern "C" void* impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
namespace {
HINSTANCE FindModule(UINT id) noexcept {
    return static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(id));
}
int LoadImage(CString& text,const WORD* image) {
    if(!image)return FALSE;
    int length=*image;
    wchar_t* buffer=text.GetBuffer(length);
    int result=wmemcpy_s(buffer,length,reinterpret_cast<const wchar_t*>(image+1),*image);
    if(result && result!=STRUNCATE) {
        if(result==ENOMEM)AfxThrowMemoryException();
        else AfxThrowInvalidArgException();
    }
    text.ReleaseBufferSetLength(length);
    return TRUE;
}
}
int CString::LoadStringW(UINT id) {
    auto module=FindModule(id);
    if(module)return LoadString(module,id);
    // Built-in English MFC strings used by OLE/document paths. Client and
    // extension resources above retain precedence. Retail RT_STRING blocks:
    // 0x53c368, 0x53c608, 0x53caf8, 0x53d678, 0x53deb8 and 0x541a18.
    const wchar_t* builtin=nullptr;
    switch(id) {
    // Ribbon customization strings: verified retail RT_STRING entries.
    case 0x3e89:builtin=L"[Unassigned]";break; // 0x5403c8
    case 0x3eef:builtin=L"All your changes will be lost! Do you really want to reset the toolbar '%Ts'?";break; // 0x54092c
    case 0x3ef2:builtin=L"Default";break; // 0x540b04
    case 0x3ef3:builtin=L"All your changes will be lost! Do you really want to reset the keyboard assignments?";break; // 0x540b14
    case 0x42c7:builtin=L"<Separator>";break; // 0x5414f2
    // Gallery tooltips: retail RT_STRING entries at 0x541616, 0x541620, 0x54163a.
    case 0x42d3:builtin=L"More";break;
    case 0x42d4:builtin=L"Row %d of %d";break;
    case 0x42d5:builtin=L"Row %d-%d of %d";break;
    case 0xe003:builtin=L"%1 in %2";break;
    case 0xf001:builtin=L"Save As";break;
    case 0xf003:builtin=L"Untitled";break;
    case 0xf004:builtin=L"Save Copy As";break;
    case 0xf094:builtin=L"Linked %Ts";break; // retail RT_STRING at 0x53d678
    case 0xf098:builtin=L"Invalid Currency.";break;
    case 0xf100:builtin=L"Incorrect filename.";break;
    case 0xf101:builtin=L"Failed to open document.";break;
    case 0xf103:builtin=L"Save changes to %1?";break;
    case 0xf187:builtin=L"Update %1 before proceeding?";break;
    case 0xf18a:builtin=L"Failed to update the system registry.\nPlease try using REGEDIT.";break;
    case 0xf190:builtin=L"Unable to load mail system support.";break;
    case 0xf191:builtin=L"Mail system DLL is invalid.";break;
    case 0xf192:builtin=L"Send Mail failed to send message.";break;
    }
    if(!builtin)return FALSE;
    *this=builtin;return TRUE;
}
int CString::LoadStringW(HINSTANCE module,UINT id) {
    return LoadImage(*this,openmfc::detail::StringResourceImage(module,id));
}
int CString::LoadStringW(HINSTANCE module,UINT id,unsigned short language) {
    return LoadImage(*this,openmfc::detail::StringResourceImage(module,id,language));
}
// Symbol: ?LoadStringW@?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@QEAAHI@Z
extern "C" int impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(CString* self,UINT id) {return self->LoadString(id);}
// Symbol: ?LoadStringW@?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@QEAAHPEAUHINSTANCE__@@I@Z
extern "C" int impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(CString* self,HINSTANCE module,UINT id) {return self->LoadString(module,id);}
// Symbol: ?LoadStringW@?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@QEAAHPEAUHINSTANCE__@@IG@Z
extern "C" int impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____IG_Z(CString* self,HINSTANCE module,UINT id,unsigned short language) {return self->LoadString(module,id,language);}
