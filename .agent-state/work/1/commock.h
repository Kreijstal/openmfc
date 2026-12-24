// An interface whose methods report their position to a handler.
#pragma once
#include <functional>
#include <utility>
#include <cstdio>
#include <atlconv.h>
struct Mock {
    void** table; LONG refs = 1; const char* name;
    std::function<HRESULT(REFIID, void**)> query;
    std::function<HRESULT(int, void**)> call;
    template<int I> static HRESULT STDMETHODCALLTYPE Slot(Mock* self, void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
        void* args[] = {a, b, c, d, e, f, g, h};
        if (self->call) return self->call(I, args);
        return E_NOTIMPL;
    }
    static HRESULT STDMETHODCALLTYPE QI(Mock* self, REFIID id, void** out) {
        *out = nullptr;
        if (id == IID_IUnknown) { *out = self; ++self->refs; return S_OK; }
        HRESULT hr = self->query ? self->query(id, out) : E_NOINTERFACE;
        return hr;
    }
    static ULONG STDMETHODCALLTYPE Add(Mock* self) { return ++self->refs; }
    static ULONG STDMETHODCALLTYPE Rel(Mock* self) { return --self->refs; }
    template<int... N> static void** Table(std::integer_sequence<int, N...>) {
        static void* t[] = {(void*)&QI, (void*)&Add, (void*)&Rel, (void*)&Slot<N + 3>...};
        return t;
    }
    explicit Mock(const char* n) : table(Table(std::make_integer_sequence<int, 150>())), name(n) {}
    template<class T> T* As() { return reinterpret_cast<T*>(this); }
};
