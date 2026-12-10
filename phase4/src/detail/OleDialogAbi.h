#pragma once
#include <cstddef>

// Primary retail vtables live in a separate translation unit so their thunk
// declarations cannot conflict with the typed declarations used by callers.
extern void* g_retailVft_COleObjectFactory[];
extern void* g_retailVft_COleTemplateServer[];
extern void* g_retailVft_COleControlContainer[];
extern void* g_retailVft_COleMessageFilter[];
extern void* g_retailVft_CRichEditCntrItem[];
extern void* g_retailVft_CDHtmlDialog[];
extern void* g_retailVft_CColorDialog[];
extern void* g_retailVft_CPageSetupDialog[];
extern void* g_retailVft_CFindReplaceDialog[];
extern void* g_retailVft_CTaskDialog[];

namespace openmfc { namespace ole_dialog_abi {
void Install(void* object, void* const* table);
// AFX_NOVTABLE destructors retain the caller's primary vfptr. A scoped frame
// bridges that rule through our C++ destructor bodies; it holds no object state.
void DestroyWithRetailVptr(void* object, void (__cdecl* destroy)(void*));
bool RestoreDestructorVptr(void* object);
template<size_t slot, class Result, class Object, class... Args>
Result Call(Object* object, Args... args) {
    using Fn = Result (__cdecl*)(Object*, Args...);
    return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(object))[slot])(object, args...);
}
} }

extern void* g_retailVft_COleDocument[];
extern void* g_retailVft_COleLinkingDoc[];
