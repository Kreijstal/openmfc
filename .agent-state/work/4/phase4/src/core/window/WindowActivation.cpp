#include "detail/WindowActivationSupport.h"

namespace openmfc { namespace detail {
WindowActivationState windowActivation;
BOOL InitializeWindowActivation() {
    auto& state=windowActivation;
    if(state.unavailable || state.context!=INVALID_HANDLE_VALUE)return TRUE;
    ACTIVATION_CONTEXT_BASIC_INFORMATION information;
    if(!::QueryActCtxW(0x80000010u,&state.context,nullptr,ActivationContextBasicInformation,
                      &information,sizeof(information),nullptr))return FALSE;
    HANDLE context=information.hActCtx;
    if(!context) {
        HMODULE module;
        if(!::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<const wchar_t*>(&state.context),&module))return FALSE;
        wchar_t filename[MAX_PATH+1];
        DWORD length=::GetModuleFileNameW(module,filename,MAX_PATH+1);
        if(!length)return FALSE;
        if(length>=MAX_PATH+1){::SetLastError(ERROR_BUFFER_OVERFLOW);return FALSE;}
        ACTCTXW description;
        description.cbSize=sizeof(description);
        description.dwFlags=ACTCTX_FLAG_RESOURCE_NAME_VALID|ACTCTX_FLAG_HMODULE_VALID;
        description.lpSource=filename;
        description.lpResourceName=MAKEINTRESOURCEW(3);
        description.hModule=module;
        context=::CreateActCtxW(&description);
        if(context==INVALID_HANDLE_VALUE) {
            DWORD error=::GetLastError();
            if(error-ERROR_RESOURCE_DATA_NOT_FOUND>3u && error-ERROR_FILE_NOT_FOUND>1u)return FALSE;
            context=nullptr;
        }
    }
    state.context=context;
    ULONG_PTR cookie=0;
    if(::ActivateActCtx(context,&cookie)) {
        __try {
            ACTCTX_SECTION_KEYED_DATA section;
            section.cbSize=sizeof(section);
            if(::FindActCtxSectionStringW(0,nullptr,ACTIVATION_CONTEXT_SECTION_DLL_REDIRECTION,
                                         L"Comctl32.dll",&section))::LoadLibraryW(L"Comctl32.dll");
        } __finally {::DeactivateActCtx(0,cookie);}
    }
    return TRUE;
}
BOOL ActivateWindowContext(ULONG_PTR* cookie) {
    auto& state=windowActivation;
    if(state.cleanupStarted)::OutputDebugStringA("IsolationAware function called after IsolationAwareCleanup\n");
    if(state.unavailable)return TRUE;
    if((state.cleanupStarted || InitializeWindowActivation()) && ::ActivateActCtx(state.context,cookie))return TRUE;
    DWORD error=::GetLastError();
    if(error==ERROR_MOD_NOT_FOUND || error==ERROR_PROC_NOT_FOUND || error==ERROR_CALL_NOT_IMPLEMENTED ||
       error==ERROR_INVALID_FUNCTION || error==ERROR_NOT_SUPPORTED) {
        state.unavailable=TRUE;
        return TRUE;
    }
    return FALSE;
}
namespace {
void FinishContext(ULONG_PTR cookie,BOOL failed) {
    if(windowActivation.bypass && windowActivation.unavailable)return;
    DWORD error=failed?::GetLastError():0;
    ::DeactivateActCtx(0,cookie);
    if(failed)::SetLastError(error);
}
}
HWND ContextCreateWindow(CREATESTRUCTW create) {
    ULONG_PTR cookie=0;
    HWND result=nullptr;
    if(!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie))return nullptr;
    // The native isolation-aware wrapper uses SEH finally, including for
    // foreign API exceptions and structured exceptions.
    __try {
        result=::CreateWindowExW(create.dwExStyle,create.lpszClass,create.lpszName,create.style,
            create.x,create.y,create.cx,create.cy,create.hwndParent,create.hMenu,create.hInstance,create.lpCreateParams);
    } __finally {FinishContext(cookie,result==nullptr);}
    return result;
}
HWND ContextCreateDialog(HINSTANCE module, const DLGTEMPLATE* dialog, HWND parent, DLGPROC procedure) {
    ULONG_PTR cookie = 0;
    HWND result = nullptr;
    if (!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie))
        return nullptr;
    __try {
        result = ::CreateDialogIndirectParamW(module, dialog, parent, procedure, 0);
    } __finally { FinishContext(cookie, result == nullptr); }
    return result;
}
namespace {
// The version of the common controls that the context selects need not be the one
// this library is linked to.
template<class Function>
Function CommonControl(const char* name) {
    const HMODULE module = ::LoadLibraryW(L"Comctl32.dll");
    return module ? reinterpret_cast<Function>(::GetProcAddress(module, name)) : nullptr;
}
}
INT_PTR ContextPropertySheet(const PROPSHEETHEADERW* sheet) {
    ULONG_PTR cookie = 0;
    INT_PTR result = -1;
    if (!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie)) return -1;
    __try {
        if (const auto show = CommonControl<decltype(&::PropertySheetW)>("PropertySheetW")) result = show(sheet);
    } __finally { FinishContext(cookie, result == -1); }
    return result;
}
HPROPSHEETPAGE ContextCreatePropertySheetPage(const PROPSHEETPAGEW* page) {
    ULONG_PTR cookie = 0;
    HPROPSHEETPAGE result = nullptr;
    if (!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie)) return nullptr;
    __try {
        if (const auto create = CommonControl<decltype(&::CreatePropertySheetPageW)>("CreatePropertySheetPageW"))
            result = create(page);
    } __finally { FinishContext(cookie, result == nullptr); }
    return result;
}
BOOL ContextDestroyPropertySheetPage(HPROPSHEETPAGE page) {
    ULONG_PTR cookie = 0;
    BOOL result = FALSE;
    if (!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie)) return FALSE;
    __try {
        if (const auto destroy = CommonControl<decltype(&::DestroyPropertySheetPage)>("DestroyPropertySheetPage"))
            result = destroy(page);
    } __finally { FinishContext(cookie, !result); }
    return result;
}
BOOL ContextMenuClassInfo(WNDCLASSEXW* info) {
    ULONG_PTR cookie=0;
    BOOL result=FALSE;
    if(!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie))return FALSE;
    __try {result=::GetClassInfoExW(nullptr,L"#32768",info);}
    __finally {FinishContext(cookie,!result);}
    return result;
}
HMODULE ContextLoadLibrary(const wchar_t* name,HANDLE file,DWORD flags) {
    ULONG_PTR cookie=0;
    HMODULE result=nullptr;
    if(!windowActivation.bypass && !windowActivation.unavailable && !ActivateWindowContext(&cookie))return nullptr;
    __try {result=::LoadLibraryExW(name,file,flags);}
    __finally {FinishContext(cookie,result==nullptr);}
    return result;
}
} }
