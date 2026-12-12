#define OPENMFC_APPCORE_IMPL
#include "OleObjectDescriptorSupport.h"
#include "openmfc/afxwin.h"
#include <cstring>
#include <memory>
namespace {
struct ReleaseInterface { void operator()(IUnknown* value) const { if(value)value->Release(); } };
struct FreeTaskString { void operator()(wchar_t* value) const { ::CoTaskMemFree(value); } };
}
namespace openmfc { namespace detail {
// Retail mfc140u 0x25fd68: OBJECTDESCRIPTOR plus two trailing Unicode strings.
HGLOBAL CreateOleObjectDescriptor(IOleObject* object,const wchar_t* source,DWORD aspect,POINT offset,const SIZE* suppliedSize) {
    IViewObject2* queriedView=nullptr;IOleLink* queriedLink=nullptr;
    object->QueryInterface(IID_IViewObject2,reinterpret_cast<void**>(&queriedView));
    object->QueryInterface(IID_IOleLink,reinterpret_cast<void**>(&queriedLink));
    std::unique_ptr<IViewObject2,ReleaseInterface> view(queriedView);
    std::unique_ptr<IOleLink,ReleaseInterface> link(queriedLink);
    CLSID clsid=GUID_NULL;
    if(object->GetUserClassID(&clsid)!=S_OK)clsid=GUID_NULL;
    LPOLESTR userType=nullptr;object->GetUserType(USERCLASSTYPE_FULL,&userType);
    std::unique_ptr<wchar_t,FreeTaskString> typeOwner(userType),sourceOwner;
    IMoniker* moniker=nullptr;
    std::unique_ptr<IMoniker,ReleaseInterface> monikerOwner;
    if(link) {
        if(userType) {
            CString format;
            if(!format.LoadString(0xf094))AfxThrowInvalidArgException();
            // %T in the Unicode resource selects a Unicode string argument.
            CString converted;converted.Format(format,userType);
            auto bytes=(size_t(converted.GetLength())+1)*sizeof(wchar_t);
            auto* replacement=static_cast<wchar_t*>(::CoTaskMemAlloc(bytes));
            if(replacement) {
                std::memcpy(replacement,converted.GetString(),bytes);
                typeOwner.reset(replacement);userType=replacement;
            }
        }
        LPOLESTR linkName=nullptr;link->GetSourceDisplayName(&linkName);
        sourceOwner.reset(linkName);source=linkName;
    } else if(!source) {
        HRESULT monikerStatus=object->GetMoniker(OLEGETMONIKER_TEMPFORUSER,OLEWHICHMK_OBJFULL,&moniker);
        monikerOwner.reset(moniker);
        if(monikerStatus==S_OK) {
            IBindCtx* context=nullptr;
            HRESULT bindStatus=::CreateBindCtx(0,&context);
            std::unique_ptr<IBindCtx,ReleaseInterface> contextOwner(context);
            if(SUCCEEDED(bindStatus)) {
                LPOLESTR display=nullptr;
                moniker->GetDisplayName(context,nullptr,&display);
                sourceOwner.reset(display);source=display;
            }
        }
    }
    SIZEL extent={};
    if(suppliedSize){extent.cx=suppliedSize->cx;extent.cy=suppliedSize->cy;}
    else if(!view || view->GetExtent(aspect,-1,nullptr,&extent)!=S_OK)extent={};
    DWORD status=0;if(object->GetMiscStatus(aspect,&status)!=S_OK)status=0;
    UINT typeCount=userType?UINT(wcslen(userType)+1):0;
    if(!source || !*source)source=userType;
    UINT sourceCount=source?UINT(wcslen(source)+1):0;
    UINT bytes=sizeof(OBJECTDESCRIPTOR)+(typeCount+sourceCount)*sizeof(wchar_t);
    static_assert(sizeof(OBJECTDESCRIPTOR)==0x34,"retail OLE object descriptor");
    HGLOBAL memory=::GlobalAlloc(0x2042,bytes);
    if(!memory)return nullptr;
    auto* descriptor=static_cast<OBJECTDESCRIPTOR*>(::GlobalLock(memory));
    descriptor->cbSize=bytes;descriptor->clsid=clsid;descriptor->dwDrawAspect=aspect;
    descriptor->sizel=extent;descriptor->pointl={offset.x,offset.y};descriptor->dwStatus=status;
    descriptor->dwFullUserTypeName=typeCount?sizeof(OBJECTDESCRIPTOR):0;
    descriptor->dwSrcOfCopy=sourceCount?sizeof(OBJECTDESCRIPTOR)+typeCount*sizeof(wchar_t):0;
    if(typeCount)std::memcpy(reinterpret_cast<BYTE*>(descriptor)+descriptor->dwFullUserTypeName,userType,typeCount*sizeof(wchar_t));
    if(sourceCount)std::memcpy(reinterpret_cast<BYTE*>(descriptor)+descriptor->dwSrcOfCopy,source,sourceCount*sizeof(wchar_t));
    ::GlobalUnlock(memory);return memory;
}
} }
