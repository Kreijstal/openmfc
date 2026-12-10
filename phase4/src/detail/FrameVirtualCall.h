#pragma once
#include "detail/FrameFamilyVtables.h"
#include <windows.h>
#include <utility>
#include <type_traits>

namespace openmfc::detail {
// CDockingManager::RecalcLayout has a BOOL parameter in the retail ABI.
// Its local implementation helper intentionally has no parameter.
template<class Manager> void FrameDockingRecalc(Manager* p, int notify = 1) {
    reinterpret_cast<void(*)(void*, int)>((*reinterpret_cast<void***>(p))[0x78/8])(p, notify);
}
// Use the member declaration only for its signature. Dispatch is through the
// retail byte offset, regardless of the abbreviated local C++ virtual order.
template<class Method> struct FrameVirtualSignature;
template<class R, class C, class... P> struct FrameVirtualSignature<R(C::*)(P...)> {
    template<class Object, class... A> static R Invoke(Object* p, std::size_t slot, A&&... args) {
        auto target = (*reinterpret_cast<void***>(p))[slot/8];
        if constexpr (std::is_class_v<R> || std::is_union_v<R>) {
            R result;
            reinterpret_cast<R*(*)(void*, R*, P...)>(target)(p, &result, std::forward<A>(args)...);
            return result;
        } else return reinterpret_cast<R(*)(void*, P...)>(target)(p, std::forward<A>(args)...);
    }
};
template<class R, class C, class... P> struct FrameVirtualSignature<R(C::*)(P...) const> {
    template<class Object, class... A> static R Invoke(Object* p, std::size_t slot, A&&... args) {
        auto target = (*reinterpret_cast<void* const* const*>(p))[slot/8];
        if constexpr (std::is_class_v<R> || std::is_union_v<R>) {
            R result;
            reinterpret_cast<R*(*)(const void*, R*, P...)>(target)(p, &result, std::forward<A>(args)...);
            return result;
        } else return reinterpret_cast<R(*)(const void*, P...)>(target)(p, std::forward<A>(args)...);
    }
};
template<std::size_t Slot, class Object, class Method, class... A>
decltype(auto) FrameVirtualCall(Object* p, Method, A&&... args) {
    return FrameVirtualSignature<Method>::Invoke(p, Slot, std::forward<A>(args)...);
}
inline bool FrameUsesRetailSlots(const void* object) {
    if (HasRetailFrameFamilyVft(object)) return true;
    // Foreign clients use retail headers. Locally constructed legacy classes
    // still have their abbreviated compiler tables during base construction.
    static HMODULE module = [] {
        HMODULE result = nullptr;
        ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&FrameUsesRetailSlots), &result);
        return result;
    }();
    const auto* base = reinterpret_cast<const unsigned char*>(module);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const auto* table = *static_cast<const unsigned char* const*>(object);
    return table < base || table >= base + nt->OptionalHeader.SizeOfImage;
}
template<std::size_t Slot, class Object, class Method, class... A>
decltype(auto) FrameCompatibleVirtualCall(Object* p, Method method, A&&... args) {
    if (FrameUsesRetailSlots(p)) return FrameVirtualCall<Slot>(p, method, std::forward<A>(args)...);
    return (p->*method)(std::forward<A>(args)...);
}

}

namespace openmfc::detail {
// Scalar/pointer-returning retail slots, including hooks absent from local declarations.
template<std::size_t Offset, class Result = void, class... Args>
Result FrameSlotCall(void* object, Args... args) {
    return reinterpret_cast<Result(*)(void*, Args...)>((*static_cast<void***>(object))[Offset / 8])(object, args...);
}
}
