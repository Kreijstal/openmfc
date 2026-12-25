#pragma once
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <map>
#include <string>
#include <functional>
#include <vector>
#define IMPORTED __declspec(dllimport)
class CPropbagPropExchange : public CPropExchange {
public:
    IMPORTED CPropbagPropExchange(IPropertyBag*, IErrorLog*, BOOL loading, BOOL saveAll);
    IMPORTED virtual ~CPropbagPropExchange();
    IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override;
    IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override;
    IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override;
    IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override;
private:
    void* storage[32];
};
inline std::string Narrow(const wchar_t* t) { std::string s; if (!t) return "(null)"; for (; *t; ++t) s += (*t < 128 && *t >= 32) ? char(*t) : '?'; return s; }
inline std::string Fmt(const char* f, ...) { char b[600]; va_list a; va_start(a, f); vsnprintf(b, 600, f, a); va_end(a); return b; }
inline std::string Var(const VARIANT& v) {
    switch (v.vt) {
    case VT_BSTR: return Fmt("bstr(%s:%u)", Narrow(v.bstrVal).c_str(), v.bstrVal ? SysStringLen(v.bstrVal) : 0);
    case VT_I2: return Fmt("i2(%d)", v.iVal);
    case VT_I4: return Fmt("i4(%ld)", v.lVal);
    case VT_UI1: return Fmt("ui1(%d)", v.bVal);
    case VT_R4: return Fmt("r4(%g)", v.fltVal);
    case VT_R8: return Fmt("r8(%g)", v.dblVal);
    case VT_DATE: return Fmt("date(%g)", v.date);
    case VT_CY: return Fmt("cy(%lld)", v.cyVal.int64);
    case VT_BOOL: return Fmt("bool(%d)", v.boolVal);
    case VT_UNKNOWN: return Fmt("unk(%s)", v.punkVal ? "set" : "null");
    case VT_DISPATCH: return Fmt("disp(%s)", v.punkVal ? "set" : "null");
    case VT_EMPTY: return "empty";
    }
    return Fmt("vt%d", v.vt);
}
struct Log : IErrorLog {
    STDMETHODIMP QueryInterface(REFIID, void**) { printf("  log QI\n"); return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() { printf("  log addref\n"); return 2; }
    STDMETHODIMP_(ULONG) Release() { printf("  log release\n"); return 1; }
    STDMETHODIMP AddError(LPCOLESTR n, EXCEPINFO* e) { printf("  ERROR %s %08lx %d %s\n", Narrow(n).c_str(), e ? e->scode : 0, e ? e->wCode : 0, e ? Narrow(e->bstrDescription).c_str() : ""); return S_OK; }
};
struct Bag : IPropertyBag {
    std::map<std::wstring, CComVariant> values;
    HRESULT result = S_OK; bool coerce = false; int refs = 1; bool quiet = false;
    std::function<void(VARIANT*)> onWrite;
    STDMETHODIMP QueryInterface(REFIID id, void** o) { printf("  bag QI\n"); *o = 0; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() { ++refs; return refs; }
    STDMETHODIMP_(ULONG) Release() { --refs; return refs; }
    STDMETHODIMP Read(LPCOLESTR n, VARIANT* v, IErrorLog* l) {
        if (!quiet) printf("  Read(%s, %s, %s)\n", Narrow(n).c_str(), Var(*v).c_str(), l ? "log" : "null");
        if (FAILED(result)) return result;
        auto i = values.find(n ? n : L"");
        if (i == values.end()) return E_INVALIDARG;
        if (coerce && v->vt != VT_EMPTY) { CComVariant t; VARTYPE w = v->vt; HRESULT h = VariantChangeType(&t, &i->second, 0, w); if (FAILED(h)) return h; VariantInit(v); return t.Detach(v) == S_OK ? result : E_FAIL; }
        VariantInit(v);
        { VARIANT z; memset(&z, 0, sizeof z); VariantCopy(&z, &i->second); *v = z; }
        return result;
    }
    STDMETHODIMP Write(LPCOLESTR n, VARIANT* v) {
        if (!quiet) printf("  Write(%s, %s)\n", Narrow(n).c_str(), Var(*v).c_str());
        if (onWrite) onWrite(v);
        if (SUCCEEDED(result)) values[n ? n : L""] = *v;
        return result;
    }
};
