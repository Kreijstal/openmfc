// Web pages in dialogs and views, without a browser: CDHtmlDialog, its event sinks and
// CHtmlView talk to objects of this program, which record every call.
//
// COM objects made of single functions. An object has several interfaces ("faces"); every
// function that a test does not supply reports its number and answers E_NOTIMPL.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <afxhtml.h>
#include <afxdhtml.h>
#include <afxpriv.h>
#include <docobj.h>
#include <exdispid.h>
#include <mshtmcid.h>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace fakes {
constexpr int kFunctions = 220;
inline std::string log;
inline void Log(const char* format, ...) {
    char line[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    log += line;
    log += ';';
}
inline std::string Take() { std::string result; result.swap(log); return result; }

struct Object;
struct Face {
    void* const* table;
    Object* owner;
    const char* name;
    IID iid;
    void* functions[kFunctions];
};

template<int N> HRESULT STDMETHODCALLTYPE Number(void*) { return N; }
template<int N> HRESULT STDMETHODCALLTYPE Missing(Face* face) {
    Log("%s#%d", face->name, N);
    return E_NOTIMPL;
}
template<int... N> void FillMissing(void** out, std::integer_sequence<int, N...>) {
    ((out[N] = reinterpret_cast<void*>(&Missing<N>)), ...);
}
template<int... N> void* const* Numbers(std::integer_sequence<int, N...>) {
    static void* const table[] = {reinterpret_cast<void*>(&Number<N>)...};
    return table;
}
// The position of a function in the table of its interface.
template<class Method> int Position(Method method) {
    struct { void* const* table; } counter{Numbers(std::make_integer_sequence<int, kFunctions>())};
    using Plain = HRESULT (STDMETHODCALLTYPE IUnknown::*)();
    Plain plain;
    static_assert(sizeof(plain) == sizeof(method));
    memcpy(&plain, &method, sizeof(plain));
    return (reinterpret_cast<IUnknown*>(&counter)->*plain)();
}
template<class T> struct Same { using Type = T; };

struct Object {
    const char* name;
    LONG refs = 1;
    std::vector<Face*> faces;
    explicit Object(const char* objectName) : name(objectName) {}
    Object(const Object&) = delete;

    static HRESULT STDMETHODCALLTYPE Query(Face* face, REFIID iid, void** out) {
        for (Face* each : face->owner->faces) {
            if (each->iid == iid || iid == IID_IUnknown) {
                ++face->owner->refs;
                *out = each;
                return S_OK;
            }
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(Face* face) { return ++face->owner->refs; }
    static ULONG STDMETHODCALLTYPE Release(Face* face) { return --face->owner->refs; }

    template<class Interface> Face* Add(const char* faceName, const IID& iid) {
        auto* face = new Face{};
        face->table = face->functions;
        face->owner = this;
        face->name = faceName;
        face->iid = iid;
        FillMissing(face->functions, std::make_integer_sequence<int, kFunctions>());
        face->functions[0] = reinterpret_cast<void*>(&Query);
        face->functions[1] = reinterpret_cast<void*>(&AddRef);
        face->functions[2] = reinterpret_cast<void*>(&Release);
        faces.push_back(face);
        return face;
    }
    template<class Interface> Face* Add(const char* faceName) { return Add<Interface>(faceName, __uuidof(Interface)); }
    template<class Interface> Interface* As() {
        for (Face* face : faces) if (face->iid == __uuidof(Interface)) return reinterpret_cast<Interface*>(face);
        return nullptr;
    }
    IUnknown* Unknown() { return reinterpret_cast<IUnknown*>(faces.front()); }
};
// On(face, &Interface::Function, [](Face*, arguments...) -> HRESULT {...})
template<class R, class I, class... Args>
void On(Face* face, R (STDMETHODCALLTYPE I::*method)(Args...),
        typename Same<R (STDMETHODCALLTYPE*)(Face*, Args...)>::Type function) {
    face->functions[Position(method)] = reinterpret_cast<void*>(function);
}
template<class T> HRESULT Give(T** out, Object& object) {
    ++object.refs;
    *out = object.As<T>();
    return S_OK;
}

inline std::string Text(LPCWSTR text) {
    if (!text) return "(null)";
    char result[600];
    int count = WideCharToMultiByte(CP_ACP, 0, text, -1, result, sizeof(result), nullptr, nullptr);
    return count ? result : "(long)";
}
inline std::string Text(const VARIANT* value) {
    if (!value) return "(null)";
    char result[700];
    if (value->vt == VT_BSTR) sprintf_s(result, "'%s'", Text(value->bstrVal).c_str());
    else if (value->vt == VT_I4) sprintf_s(result, "%ld", value->lVal);
    else if (value->vt == VT_BOOL) sprintf_s(result, "bool %d", value->boolVal);
    else if (value->vt == VT_R8) sprintf_s(result, "%g", value->dblVal);
    else if (value->vt == (VT_ARRAY | VT_UI1)) {
        std::string bytes = "[";
        for (ULONG i = 0; i < value->parray->rgsabound[0].cElements && i < 40; ++i) {
            char one[8];
            sprintf_s(one, "%02x", static_cast<BYTE*>(value->parray->pvData)[i]);
            bytes += one;
        }
        return bytes + "]";
    } else sprintf_s(result, "vt%u", value->vt);
    return result;
}
}
using namespace fakes;

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
#define CHECK_LOG(expected) do { const std::string got = Take(); if (got != (expected)) { ++failures; \
    std::printf("FAIL line %d: %s\n  got      %s\n", __LINE__, #expected, got.c_str()); } } while (0)

struct Application : CWinApp {
    int DoMessageBox(LPCTSTR, UINT, UINT help) override { Log("box %u", help); return IDOK; }
} app;

struct Element : Object {
    using Object::Object;
    CComVariant property;
    VARIANT_BOOL checked = VARIANT_FALSE, undetermined = VARIANT_FALSE;
};
Element& Self(Face* face) { return *static_cast<Element*>(face->owner); }

Object document("document"), elements("all"), window("window"), event("event"), group("group");
Object source("source"), browser("browser"), target("target");
Element box("box"), first("first"), second("second"), list("list"), page("object"), control("control");
Element option("option");
LPCWSTR state = L"complete";
long selected = 1;
HRESULT browserResult = S_OK;
DWORD commandFlags = 0;
std::string markup;

void AddProperties(Element& object) {
    Face* face = object.Add<IDispatch>("dispatch");
    On(face, &IDispatch::GetIDsOfNames, [](Face*, REFIID, LPOLESTR* name, UINT, LCID, DISPID* id) -> HRESULT {
        *id = DISPID_UNKNOWN;
        if (wcscmp(*name, L"Good") != 0) return DISP_E_UNKNOWNNAME;
        *id = 70;
        return S_OK;
    });
    On(face, &IDispatch::Invoke, [](Face* f, DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* params, VARIANT* result,
                                    EXCEPINFO*, UINT*) -> HRESULT {
        if (flags & DISPATCH_PROPERTYPUT) {
            const bool named = params->cNamedArgs == 1 && params->rgdispidNamedArgs[0] == DISPID_PROPERTYPUT;
            Log("%s.put %ld %s%s", f->owner->name, id, Text(params->rgvarg).c_str(), named ? "" : " unnamed");
            Self(f).property = params->rgvarg[0];
            return S_OK;
        }
        Log("%s.get %ld", f->owner->name, id);
        return VariantCopy(result, &Self(f).property);
    });
}

void AddButton(Element& object) {
    Face* face = object.Add<IHTMLOptionButtonElement>("button");
    On(face, &IHTMLOptionButtonElement::get_checked, [](Face* f, VARIANT_BOOL* value) -> HRESULT {
        *value = Self(f).checked;
        return S_OK;
    });
    On(face, &IHTMLOptionButtonElement::put_checked, [](Face* f, VARIANT_BOOL value) -> HRESULT {
        Log("%s.checked %d", f->owner->name, value);
        return S_OK;
    });
    On(face, &IHTMLOptionButtonElement::get_indeterminate, [](Face* f, VARIANT_BOOL* value) -> HRESULT {
        *value = Self(f).undetermined;
        return S_OK;
    });
    On(face, &IHTMLOptionButtonElement::put_indeterminate, [](Face* f, VARIANT_BOOL value) -> HRESULT {
        Log("%s.undetermined %d", f->owner->name, value);
        return S_OK;
    });
}

void AddSource(Object& object) {
    Face* face = object.Add<IConnectionPointContainer>("container");
    On(face, &IConnectionPointContainer::FindConnectionPoint, [](Face* f, REFIID iid, IConnectionPoint** out) -> HRESULT {
        Log("%s.find %08lx", f->owner->name, iid.Data1);
        return Give(out, source);
    });
}

void AddElement(Element& object) {
    Face* face = object.Add<IHTMLElement>("element");
    On(face, &IHTMLElement::get_id, [](Face*, BSTR* id) -> HRESULT { *id = SysAllocString(L"box"); return S_OK; });
    On(face, &IHTMLElement::put_innerText, [](Face*, BSTR text) -> HRESULT { Log("text %s", Text(text).c_str()); return S_OK; });
    On(face, &IHTMLElement::scrollIntoView, [](Face*, VARIANT) -> HRESULT { Log("scroll"); return S_OK; });
}

HRESULT FindElement(LPCWSTR name, IDispatch** out) {
    *out = nullptr;
    struct { LPCWSTR name; Object& object; } known[] = {
        {L"box", box}, {L"group", group}, {L"list", list}, {L"object", page}};
    for (auto& each : known) if (wcscmp(each.name, name) == 0) return Give(out, each.object);
    return S_OK;
}

void BuildPage() {
    Face* face = document.Add<IDispatch>("dispatch");
    face = document.Add<IHTMLDocument2>("document");
    On(face, &IHTMLDocument2::get_all, [](Face*, IHTMLElementCollection** out) -> HRESULT { return Give(out, elements); });
    On(face, &IHTMLDocument2::get_parentWindow, [](Face*, IHTMLWindow2** out) -> HRESULT { return Give(out, window); });
    On(face, &IHTMLDocument2::get_readyState, [](Face*, BSTR* out) -> HRESULT { *out = SysAllocString(state); return S_OK; });
    AddSource(document);
    face = window.Add<IHTMLWindow2>("window");
    On(face, &IHTMLWindow2::get_event, [](Face*, IHTMLEventObj** out) -> HRESULT { return Give(out, event); });
    face = event.Add<IHTMLEventObj>("event");
    On(face, &IHTMLEventObj::get_srcElement, [](Face*, IHTMLElement** out) -> HRESULT { return Give(out, box); });
    On(face, &IHTMLEventObj::put_cancelBubble, [](Face*, VARIANT_BOOL value) -> HRESULT { Log("cancelBubble %d", value); return S_OK; });
    face = elements.Add<IHTMLElementCollection>("all");
    On(face, &IHTMLElementCollection::item, [](Face*, VARIANT name, VARIANT, IDispatch** out) -> HRESULT {
        return FindElement(name.vt == VT_BSTR ? name.bstrVal : L"", out);
    });
    AddProperties(box);
    AddElement(box);
    AddSource(box);
    AddButton(box);
    AddProperties(first);
    AddButton(first);
    AddProperties(second);
    AddButton(second);
    face = group.Add<IDispatch>("dispatch");
    face = group.Add<IHTMLElementCollection>("group");
    On(face, &IHTMLElementCollection::get_length, [](Face*, long* count) -> HRESULT { *count = 2; return S_OK; });
    On(face, &IHTMLElementCollection::item, [](Face*, VARIANT index, VARIANT, IDispatch** out) -> HRESULT {
        return Give(out, index.lVal ? second : first);
    });
    AddProperties(list);
    face = list.Add<IHTMLSelectElement>("select");
    On(face, &IHTMLSelectElement::get_selectedIndex, [](Face*, long* index) -> HRESULT { *index = selected; return S_OK; });
    On(face, &IHTMLSelectElement::put_selectedIndex, [](Face*, long index) -> HRESULT { Log("select %ld", index); return S_OK; });
    On(face, &IHTMLSelectElement::get_value, [](Face*, BSTR* value) -> HRESULT { *value = SysAllocString(L"v1"); return S_OK; });
    On(face, &IHTMLSelectElement::put_value, [](Face*, BSTR value) -> HRESULT { Log("value %s", Text(value).c_str()); return S_OK; });
    On(face, &IHTMLSelectElement::get_length, [](Face*, long* count) -> HRESULT { *count = 3; return S_OK; });
    static long current;
    On(face, &IHTMLSelectElement::item, [](Face*, VARIANT index, VARIANT, IDispatch** out) -> HRESULT {
        current = index.lVal;
        return Give(out, option);
    });
    AddProperties(option);
    face = option.Add<IHTMLOptionElement>("option");
    On(face, &IHTMLOptionElement::get_text, [](Face*, BSTR* text) -> HRESULT {
        const wchar_t name[] = {L'T', static_cast<wchar_t>(L'0' + current), 0};
        *text = SysAllocString(name);
        return S_OK;
    });
    face = page.Add<IDispatch>("dispatch");
    face = page.Add<IHTMLObjectElement>("object");
    On(face, &IHTMLObjectElement::get_object, [](Face*, IDispatch** out) -> HRESULT { return Give(out, control); });
    AddProperties(control);
    face = source.Add<IConnectionPoint>("source");
    On(face, &IConnectionPoint::Advise, [](Face*, IUnknown*, DWORD* cookie) -> HRESULT { Log("advise"); *cookie = 77; return S_OK; });
    On(face, &IConnectionPoint::Unadvise, [](Face*, DWORD cookie) -> HRESULT { Log("unadvise %lu", cookie); return S_OK; });
}

struct Page : CDHtmlDialog {
    using CDHtmlDialog::DDX_DHtml_ElementText;
    const DHtmlEventMapEntry* map = nullptr;
    HRESULT answer = S_OK;
    const DHtmlEventMapEntry* GetDHtmlEventMap() override { return map; }
    HRESULT OnElement(IHTMLElement* element) {
        Log("OnElement %d", element == box.As<IHTMLElement>());
        return answer;
    }
    long __stdcall OnControl(short a, double b, float c, BSTR d, VARIANT_BOOL e, long* f) {
        Log("OnControl %d %g %g %s %d %ld", a, b, c, Text(d).c_str(), e, *f);
        *f = 9;
        return 5;
    }
    void __stdcall OnSilent() { Log("OnSilent"); }
};

#pragma warning(disable : 4191 5205)
using theClass = Page;
template<class Method> DHEVTFUNCCONTROL ControlHandler(Method method) {
    return static_cast<DHEVTFUNCCONTROL>(reinterpret_cast<void (__stdcall Page::*)()>(method));
}

void TestElementSink() {
    const DHtmlEventMapEntry map[] = {
        {DHTMLEVENTMAPENTRY_NAME, 7, L"box", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_ELEMENT, 8, L"Box", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_ELEMENT, 8, nullptr, (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_ELEMENT, 9, L"box", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_END, 0, nullptr, nullptr}};
    Page dialog;
    dialog.map = map;
    dialog.m_spHtmlDoc = document.As<IHTMLDocument2>();
    Take();
    const LONG before = box.refs;
    auto* sink = new CDHtmlElementEventSink(&dialog, box.As<IDispatch>());
    CHECK(sink->m_spunkElem == box.Unknown() && !sink->m_dwCookie && box.refs == before + 1);
    void* found = nullptr;
    CHECK(sink->QueryInterface(IID_IDispatch, &found) == S_OK && found == sink);
    CHECK(sink->QueryInterface(DIID_HTMLElementEvents, &found) == E_NOINTERFACE && !found);
    CHECK(sink->QueryInterface(IID_IUnknown, nullptr) == E_POINTER);
    CHECK(sink->AddRef() == 1 && sink->Release() == 1);
    UINT count = 3;
    CHECK(sink->GetTypeInfoCount(&count) == E_NOTIMPL && !count);
    CHECK(sink->Advise(box.Unknown(), IID_IDispatch) == S_OK && sink->m_dwCookie == 77);
    CHECK_LOG("box.find 00020400;advise;");
    // The interface of UnAdvise does not matter.
    CHECK(sink->UnAdvise(box.Unknown(), IID_IDispatch) == S_OK && sink->m_dwCookie == 77);
    CHECK_LOG("box.find 3050f33c;unadvise 77;");
    CHECK(sink->Advise(nullptr, IID_IDispatch) == E_INVALIDARG);
    CHECK(sink->UnAdvise(nullptr, IID_IDispatch) == E_INVALIDARG);
    CHECK(sink->Advise(window.Unknown(), IID_IDispatch) == E_NOINTERFACE);

    DISPPARAMS none{};
    auto invoke = [&](DISPID id, HRESULT expected) {
        CComVariant result(3L);
        CHECK(sink->Invoke(id, IID_NULL, 0, DISPATCH_METHOD, &none, &result, nullptr, nullptr) == expected);
        return result;
    };
    CHECK(invoke(9, S_OK) == CComVariant(true));
    CHECK_LOG("OnElement 1;");
    dialog.answer = E_FAIL;
    CHECK(invoke(9, S_OK) == CComVariant(false));
    CHECK(sink->Invoke(9, IID_NULL, 0, DISPATCH_METHOD, &none, nullptr, nullptr, nullptr) == S_OK);
    CHECK_LOG("OnElement 1;OnElement 1;");
    CHECK(invoke(7, DISP_E_MEMBERNOTFOUND).vt == VT_EMPTY);
    CHECK(invoke(8, DISP_E_MEMBERNOTFOUND).vt == VT_EMPTY);
    dialog.m_spHtmlDoc.Release();
    CHECK(invoke(9, E_NOINTERFACE).vt == VT_EMPTY);
    CHECK_LOG("");
    delete sink;
    CHECK(box.refs == before);
    CHECK_LOG("");
}

FUNCDESC function;
ELEMDESC parameters[9];
TYPEDESC pointed, aliasTarget;
TYPEATTR attributes, userType;
DISPID described = 20;

void TestControlSink() {
    Object types("types"), user("user");
    Face* face = types.Add<ITypeInfo>("types");
    attributes.cFuncs = 2;
    On(face, &ITypeInfo::GetTypeAttr, [](Face*, TYPEATTR** out) -> HRESULT { *out = &attributes; return S_OK; });
    On(face, &ITypeInfo::ReleaseTypeAttr, [](Face*, TYPEATTR*) -> void {});
    On(face, &ITypeInfo::GetFuncDesc, [](Face*, UINT index, FUNCDESC** out) -> HRESULT {
        function.memid = index ? described : 999;
        *out = &function;
        return S_OK;
    });
    On(face, &ITypeInfo::ReleaseFuncDesc, [](Face*, FUNCDESC*) -> void {});
    static Object* userObject = &user;
    On(face, &ITypeInfo::GetRefTypeInfo, [](Face*, HREFTYPE, ITypeInfo** out) -> HRESULT { return Give(out, *userObject); });
    face = user.Add<ITypeInfo>("user");
    On(face, &ITypeInfo::GetTypeAttr, [](Face*, TYPEATTR** out) -> HRESULT { *out = &userType; return S_OK; });
    On(face, &ITypeInfo::ReleaseTypeAttr, [](Face*, TYPEATTR*) -> void {});

    const DHtmlEventMapEntry map[] = {
        {DHTMLEVENTMAPENTRY_ELEMENT, 20, L"grid", ControlHandler(&Page::OnSilent)},
        {DHTMLEVENTMAPENTRY_CONTROL, 20, L"Grid", ControlHandler(&Page::OnSilent)},
        {DHTMLEVENTMAPENTRY_CONTROL, 20, L"grid", ControlHandler(&Page::OnControl)},
        {DHTMLEVENTMAPENTRY_CONTROL, 21, L"grid", ControlHandler(&Page::OnSilent)},
        {DHTMLEVENTMAPENTRY_END, 0, nullptr, nullptr}};
    Page dialog;
    dialog.map = map;
    {
        CDHtmlControlSink sink;
        CHECK(!sink.m_szControlId && !sink.m_dwCookie && !sink.m_spunkObj && !sink.m_pHandler && !sink.m_dwThunkOffset);
        CHECK(sink.ConnectToControl(nullptr) == E_FAIL);
        ATL::_ATL_FUNC_INFO info{};
        CHECK(sink.GetFuncInfoFromId(IID_NULL, 20, 0, info) == E_FAIL);
        // A control without type information keeps the reference.
        CHECK(sink.ConnectToControl(window.Unknown()) == E_NOINTERFACE);
        CHECK(sink.m_spunkObj == window.Unknown() && window.refs == 2);

        sink.m_pHandler = &dialog;
        sink.m_szControlId = L"grid";
        CDHtmlSinkHandler* handler = &dialog;
        sink.m_dwThunkOffset = reinterpret_cast<char*>(handler) - reinterpret_cast<char*>(&dialog);
        sink.m_spTypeInfo = types.As<ITypeInfo>();
        sink.m_iid = IID_IHTMLElement;
        void* found = nullptr;
        CHECK(sink.QueryInterface(IID_IHTMLElement, &found) == S_OK && found == &sink);
        CHECK(sink.QueryInterface(IID_IHTMLWindow2, &found) == E_NOINTERFACE && !found);

        function.callconv = CC_STDCALL;
        function.lprgelemdescParam = parameters;
        const VARTYPE plain[] = {VT_I2, VT_R8, VT_R4, VT_BSTR, VT_BOOL, VT_PTR};
        for (int i = 0; i < 6; ++i) parameters[i].tdesc.vt = plain[i];
        parameters[5].tdesc.lptdesc = &pointed;
        pointed.vt = VT_I4;
        function.cParams = 6;
        function.elemdescFunc.tdesc.vt = VT_I4;
        CHECK(sink.GetFuncInfoFromId(IID_NULL, 20, 0, info) == S_OK);
        CHECK(info.cc == CC_STDCALL && info.vtReturn == VT_I4 && info.nParams == 6);
        CHECK(info.pVarTypes[1] == VT_R8 && info.pVarTypes[5] == (VT_BYREF | VT_I4));

        long number = 8;
        VARIANT arguments[6]{};
        arguments[5].vt = VT_I2; arguments[5].iVal = -3;
        arguments[4].vt = VT_R8; arguments[4].dblVal = 1.5;
        arguments[3].vt = VT_R4; arguments[3].fltVal = 2.25f;
        arguments[2].vt = VT_BSTR; arguments[2].bstrVal = SysAllocString(L"text");
        arguments[1].vt = VT_BOOL; arguments[1].boolVal = VARIANT_TRUE;
        arguments[0].vt = VT_BYREF | VT_I4; arguments[0].plVal = &number;
        DISPPARAMS params{arguments, nullptr, 6, 0};
        CComVariant result;
        CHECK(sink.Invoke(20, IID_NULL, 0, DISPATCH_METHOD, &params, &result, nullptr, nullptr) == S_OK);
        CHECK(result == CComVariant(5L) && number == 9);
        CHECK_LOG("OnControl -3 1.5 2.25 text -1 8;");
        CHECK(sink.Invoke(20, IID_NULL, 0, DISPATCH_METHOD, &params, nullptr, nullptr, nullptr) == S_OK);
        CHECK_LOG("OnControl -3 1.5 2.25 text -1 9;");
        SysFreeString(arguments[2].bstrVal);
        // Not in the type library: ignored. Not in the map: an error.
        CHECK(sink.Invoke(21, IID_NULL, 0, DISPATCH_METHOD, &params, nullptr, nullptr, nullptr) == S_OK);
        CHECK(sink.Invoke(22, IID_NULL, 0, DISPATCH_METHOD, &params, nullptr, nullptr, nullptr) == DISP_E_MEMBERNOTFOUND);
        // Events without parameters fail before their handler.
        described = 21;
        function.cParams = 0;
        CHECK(sink.Invoke(21, IID_NULL, 0, DISPATCH_METHOD, &params, nullptr, nullptr, nullptr) == E_OUTOFMEMORY);
        CHECK_LOG("");

        parameters[0].tdesc.vt = VT_USERDEFINED;
        parameters[1].tdesc.vt = VT_SAFEARRAY;
        parameters[1].tdesc.lptdesc = &pointed;
        userType.typekind = TKIND_ENUM;
        function.cParams = 2;
        function.elemdescFunc.tdesc.vt = VT_VOID;
        CHECK(sink.GetFuncInfoFromId(IID_NULL, 21, 0, info) == S_OK && info.vtReturn == VT_EMPTY);
        CHECK(info.pVarTypes[0] == VT_I4 && info.pVarTypes[1] == (VT_ARRAY | VT_I4));
        function.cParams = 9;
        CHECK(sink.GetFuncInfoFromId(IID_NULL, 21, 0, info) == E_FAIL);
        userType.typekind = TKIND_ALIAS;
        userType.tdescAlias.vt = VT_BSTR;
        CHECK(sink.GetUserDefinedType(types.As<ITypeInfo>(), 1) == VT_BSTR);
        userType.typekind = TKIND_RECORD;
        CHECK(sink.GetUserDefinedType(types.As<ITypeInfo>(), 1) == VT_USERDEFINED);
        CHECK(user.refs == 1);
    }
    CHECK(window.refs == 1 && types.refs == 1);
}

template<class T> void ReadNumber(Page& dialog, LPCWSTR text, bool valid, T expected) {
    box.property = text;
    CDataExchange exchange(&dialog, TRUE);
    T value = 99;
    bool thrown = false;
    try {
        dialog.DDX_DHtml_ElementText(&exchange, L"box", 5, value);
    } catch (CUserException* error) {
        error->Delete();
        thrown = true;
    }
    if (thrown == valid || value != (valid ? expected : T(99))) {
        ++failures;
        std::printf("FAIL number '%s' valid %d value %g\n", Text(text).c_str(), !thrown, static_cast<double>(value));
    }
}

void TestExchange() {
    Page dialog;
    CDataExchange get(&dialog, TRUE), put(&dialog, FALSE);
    CString text = L"old";
    dialog.DDX_DHtml_ElementText(&get, L"box", 5, text);
    CHECK(text == L"old");
    dialog.m_spHtmlDoc = document.As<IHTMLDocument2>();

    IDispatch* found = nullptr;
    BOOL several = TRUE;
    CHECK(dialog.GetElement(L"box", &found, &several) == S_OK && !several);
    found->Release();
    CHECK(dialog.GetElement(L"group", &found, &several) == S_OK && several);
    found->Release();
    CHECK(dialog.GetElement(L"none", &found, &several) == E_NOINTERFACE && !found && !several);
    CHECK(dialog.GetElement(nullptr, &found, &several) == E_INVALIDARG && !found);
    CHECK(box.refs == 1 && group.refs == 1);

    box.property = 7L;
    dialog.DDX_DHtml_ElementText(&get, L"box", 5, text);
    CHECK(text == L"7");
    text = L"old";
    dialog.DDX_DHtml_ElementText(&get, L"none", 5, text);
    CHECK(text.IsEmpty());
    Take();
    text = L"new";
    dialog.DDX_DHtml_ElementText(&put, L"box", 6, text);
    short tiny = -4;
    double real = 1.0 / 3;
    float single = 1234567.0f;
    DWORD large = 0xffffffff;
    dialog.DDX_DHtml_ElementText(&put, L"box", 5, tiny);
    dialog.DDX_DHtml_ElementText(&put, L"box", 5, real);
    dialog.DDX_DHtml_ElementText(&put, L"box", 5, single);
    dialog.DDX_DHtml_ElementText(&put, L"box", 5, large);
    CHECK_LOG("box.put 6 'new';box.put 5 '-4';box.put 5 '0.333333333333333';box.put 5 '1.23457e+06';box.put 5 '4294967295';");

    ReadNumber<short>(dialog, L" -12\t", true, -12);
    ReadNumber<short>(dialog, L"32768", false, 0);
    ReadNumber<int>(dialog, L"99999999999", true, 2147483647);
    ReadNumber<int>(dialog, L"+7", true, 7);
    ReadNumber<int>(dialog, L"-0", false, 0);
    ReadNumber<int>(dialog, L"00", true, 0);
    ReadNumber<int>(dialog, L"5x", false, 0);
    ReadNumber<int>(dialog, L"", false, 0);
    ReadNumber<long>(dialog, L"0x10", false, 0);
    ReadNumber<DWORD>(dialog, L"4294967295", true, 4294967295u);
    ReadNumber<DWORD>(dialog, L"-5", false, 0);
    ReadNumber<double>(dialog, L"1e3", true, 1000);
    ReadNumber<double>(dialog, L".0", false, 0);
    ReadNumber<double>(dialog, L"1.5 2", false, 0);
    ReadNumber<float>(dialog, L".5", true, 0.5f);
    Take();
    ReadNumber<int>(dialog, L"word", false, 0);
    CHECK_LOG("box.get 5;scroll;box 61712;scroll;cancelBubble -1;");
    ReadNumber<double>(dialog, L"word", false, 0);
    CHECK_LOG("box.get 5;box 61713;scroll;cancelBubble -1;");

    int check = 9;
    box.checked = 1;
    box.undetermined = VARIANT_TRUE;
    dialog.DDX_DHtml_CheckBox(&get, L"box", check);
    CHECK(check == 3);
    check = 2;
    dialog.DDX_DHtml_CheckBox(&put, L"box", check);
    CHECK_LOG("box.checked 0;box.undetermined -1;");
    long index = 9;
    dialog.DDX_DHtml_Radio(&get, L"group", index);
    CHECK(index == -1);
    second.checked = VARIANT_TRUE;
    dialog.DDX_DHtml_Radio(&get, L"group", index);
    CHECK(index == 1);
    dialog.DDX_DHtml_Radio(&put, L"group", index);
    CHECK_LOG("second.checked -1;");
    index = 9;
    dialog.DDX_DHtml_Radio(&get, L"box", index);
    CHECK(index == 9);
    dialog.DDX_DHtml_SelectIndex(&get, L"list", index);
    CHECK(index == 1);
    dialog.DDX_DHtml_SelectValue(&get, L"list", text);
    CHECK(text == L"v1");
    dialog.DDX_DHtml_SelectString(&get, L"list", text);
    CHECK(text == L"T1");
    selected = -1;
    dialog.DDX_DHtml_SelectString(&get, L"list", text);
    CHECK(text.IsEmpty());
    index = 2;
    dialog.DDX_DHtml_SelectIndex(&put, L"list", index);
    text = L"T2";
    dialog.DDX_DHtml_SelectString(&put, L"list", text);
    dialog.DDX_DHtml_SelectValue(&put, L"list", text);
    text = L"T";
    dialog.DDX_DHtml_SelectString(&put, L"list", text);
    CHECK_LOG("select 2;select 2;value T2;select -1;");

    CComVariant value(L"old");
    control.property = 6L;
    dialog.DDX_DHtml_AxControl(&get, L"object", 5, value);
    CHECK(value == CComVariant(6L));
    dialog.DDX_DHtml_AxControl(&get, L"object", L"Bad", value);
    CHECK(value.vt == VT_EMPTY);
    dialog.DDX_DHtml_AxControl(&get, L"object", L"Good", value);
    CHECK(value == CComVariant(6L));
    dialog.DDX_DHtml_AxControl(&put, L"object", L"Good", value);
    dialog.DDX_DHtml_AxControl(&put, L"object", 5, value);
    dialog.DDX_DHtml_AxControl(&put, L"object", L"Bad", value);
    CHECK_LOG("control.get 5;control.get 70;control.put 70 6;control.put 5 6;");
    dialog.SetElementText(L"box", nullptr);
    dialog.SetElementProperty(L"box", 8, &value);
    CHECK_LOG("text (null);box.put 8 6;");
    for (Object* object : {static_cast<Object*>(&box), static_cast<Object*>(&group), static_cast<Object*>(&first),
                           static_cast<Object*>(&second), static_cast<Object*>(&list), static_cast<Object*>(&option),
                           static_cast<Object*>(&control), &elements, &event, &window}) CHECK(object->refs == 1);
    box.checked = second.checked = VARIANT_FALSE;
}

void TestConnections() {
    const DHtmlEventMapEntry map[] = {
        {DHTMLEVENTMAPENTRY_ELEMENT, 8, L"box", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_ELEMENT, 9, L"box", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_ELEMENT, 9, L"none", (DHEVTFUNCCONTROL)(DHEVTFUNC)&Page::OnElement},
        {DHTMLEVENTMAPENTRY_END, 0, nullptr, nullptr}};
    Page dialog;
    dialog.map = map;
    dialog.m_spHtmlDoc = document.As<IHTMLDocument2>();
    // One connection for each element, not for each entry.
    CHECK(dialog.OnDocumentReadyStateChange(nullptr) == S_OK);
    CHECK_LOG("box.find 00020400;advise;");
    CHECK(dialog.OnDocumentReadyStateChange(nullptr) == S_OK);
    state = L"interactive";
    CHECK(dialog.OnDocumentReadyStateChange(nullptr) == S_OK);
    CHECK_LOG("");
    state = L"loading";
    CHECK(dialog.OnDocumentReadyStateChange(nullptr) == S_OK);
    CHECK_LOG("box.find 00020400;unadvise 77;");
    state = L"complete";
    dialog.m_spHtmlDoc.Release();
    CHECK(dialog.OnDocumentReadyStateChange(nullptr) == S_OK);
    CHECK_LOG("");
    CHECK(box.refs == 1);
}

struct Frame : CFrameWnd {
    const char* name = "";
    BOOL eat = FALSE;
    BOOL PreTranslateMessage(MSG*) override { Log("%s", name); return eat; }
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_SETMESSAGESTRING)
            Log("%s status %llu %s", name, static_cast<unsigned long long>(wParam), Text(reinterpret_cast<LPCWSTR>(lParam)).c_str());
        return CFrameWnd::WindowProc(message, wParam, lParam);
    }
    void PostNcDestroy() override {}
};

struct View : CHtmlView {
    using CHtmlView::GetEventSinkMap;
    using CHtmlView::m_pBrowserApp;
    using CHtmlView::OnEditCopy;
    using CHtmlView::OnEditCut;
    using CHtmlView::OnEditPaste;
    using CHtmlView::OnUpdateEditCopy;
    BOOL cancel = -1;
    void OnBeforeNavigate2(LPCTSTR url, DWORD flags, LPCTSTR frame, CByteArray& data, LPCTSTR headers, BOOL* stop) override {
        Log("before %s %lu %s %d %s %d", Text(url).c_str(), flags, Text(frame).c_str(), static_cast<int>(data.GetSize()),
            Text(headers).c_str(), *stop);
        if (cancel >= 0) *stop = cancel;
        else CHtmlView::OnBeforeNavigate2(url, flags, frame, data, headers, stop);
    }
    void OnNavigateComplete2(LPCTSTR url) override { Log("complete '%s'", Text(url).c_str()); }
    void OnDocumentComplete(LPCTSTR url) override { Log("document '%s'", Text(url).c_str()); }
    void OnNavigateError(LPCTSTR url, LPCTSTR frame, DWORD error, BOOL* stop) override {
        Log("error '%s' '%s' %lu %d", Text(url).c_str(), Text(frame).c_str(), error, *stop);
        if (cancel >= 0) *stop = cancel;
        else CHtmlView::OnNavigateError(url, frame, error, stop);
    }
    void OnQuit() override { Log("quit"); }
    void OnProgressChange(long progress, long maximum) override { Log("progress %ld %ld", progress, maximum); }
    void PostNcDestroy() override {}
};

template<class... Args> void Fire(View& view, DISPID id, Args... args) {
    for (auto* entry = view.GetEventSinkMap()->lpEntries; entry->dispEntry.pfn; ++entry) {
        if (entry->dispEntry.lDispID != id) continue;
        CHECK(entry->nCtrlIDFirst == AFX_IDW_PANE_FIRST);
        using Handler = void (CCmdTarget::*)(Args...);
        (view.*reinterpret_cast<Handler>(entry->dispEntry.pfn))(args...);
        return;
    }
    CHECK(!"event in the map");
}

struct Item : CCmdUI { void Enable(BOOL enable) override { Log("enable %d", enable); } };

void BuildBrowser() {
    Face* face = browser.Add<IWebBrowser2>("browser");
    On(face, &IWebBrowser2::get_Document, [](Face*, IDispatch** out) -> HRESULT { return Give(out, target); });
    On(face, &IWebBrowser2::get_LocationName, [](Face*, BSTR* out) -> HRESULT { *out = SysAllocString(L"name"); return browserResult; });
    On(face, &IWebBrowser2::get_Busy, [](Face*, VARIANT_BOOL* out) -> HRESULT { *out = VARIANT_TRUE; return browserResult; });
    On(face, &IWebBrowser2::get_Left, [](Face*, long* out) -> HRESULT { *out = 11; return browserResult; });
    On(face, &IWebBrowser2::QueryStatusWB, [](Face*, OLECMDID, OLECMDF* out) -> HRESULT {
        *out = OLECMDF_ENABLED;
        return browserResult;
    });
    On(face, &IWebBrowser2::Navigate2, [](Face*, VARIANT* url, VARIANT* flags, VARIANT* frame, VARIANT* data, VARIANT* headers) -> HRESULT {
        Log("navigate %s %s %s %s %s", Text(url).c_str(), Text(flags).c_str(), Text(frame).c_str(), Text(data).c_str(), Text(headers).c_str());
        return S_OK;
    });
    face = browser.Add<IOleInPlaceActiveObject>("active");
    On(face, &IOleInPlaceActiveObject::TranslateAccelerator, [](Face*, MSG* message) -> HRESULT {
        Log("browser");
        return message->wParam == VK_TAB ? S_OK : S_FALSE;
    });
    face = target.Add<IDispatch>("dispatch");
    face = target.Add<IOleCommandTarget>("commands");
    On(face, &IOleCommandTarget::QueryStatus, [](Face*, const GUID* set, ULONG, OLECMD* command, OLECMDTEXT*) -> HRESULT {
        Log("query %d %lu", set && *set == CGID_MSHTML, command->cmdID);
        command->cmdf = commandFlags;
        return S_OK;
    });
    On(face, &IOleCommandTarget::Exec, [](Face*, const GUID* set, DWORD command, DWORD options, VARIANT*, VARIANT*) -> HRESULT {
        Log("exec %s %lu %lu", set ? *set == CGID_MSHTML ? "page" : "other" : "standard", command, options);
        return S_OK;
    });
    face = target.Add<IPersistStreamInit>("stream");
    On(face, &IPersistStreamInit::Save, [](Face*, IStream* stream, BOOL clear) -> HRESULT {
        CHECK(!clear);
        return stream->Write(markup.data(), static_cast<ULONG>(markup.size()), nullptr);
    });
}

void TestView() {
    View view;
    view.m_pBrowserApp = browser.As<IWebBrowser2>();
    CHECK(view.GetLocationName() == L"name" && view.GetBusy() == VARIANT_TRUE && view.GetLeft() == 11);
    CHECK(view.QueryStatusWB(OLECMDID_COPY) == OLECMDF_ENABLED);
    browserResult = E_FAIL;
    CHECK(view.GetLocationName().IsEmpty() && !view.GetBusy());
    int thrown = 0;
    try { view.GetLeft(); } catch (CUserException* error) { error->Delete(); ++thrown; }
    try { view.QueryStatusWB(OLECMDID_COPY); } catch (CUserException* error) { error->Delete(); ++thrown; }
    CHECK(thrown == 2);
    browserResult = S_OK;

    CByteArray data;
    view.Navigate2(L"u", 9, data);
    data.Add(1); data.Add(0); data.Add(3);
    view.Navigate2(L"u", 9, data, L"frame", L"head");
    CHECK_LOG("navigate 'u' 9 '(null)' [] '(null)';navigate 'u' 9 'frame' [010003] 'head';");

    CString text = L"old";
    CHECK(!view.GetSource(text) && text == L"old");
    markup = "<html>hi</html>";
    CHECK(view.GetSource(text) && text == L"<html>hi</html>");
    CHECK(target.refs == 1);

    BOOL supported = 7, enabled = 7, checked = 7;
    commandFlags = OLECMDF_SUPPORTED | OLECMDF_LATCHED;
    // Only HTML pages have these commands.
    CHECK(view.QueryFormsCommand(IDM_COPY, &supported, &enabled, &checked) == E_FAIL && supported == 7);
    CHECK_LOG("");
    target.Add<IHTMLDocument2>("page");
    CHECK(view.QueryFormsCommand(IDM_COPY, &supported, &enabled, &checked) == S_OK);
    CHECK(supported == 1 && enabled == 0 && checked == 1);
    CHECK(view.ExecFormsCommand(IDM_BOLD, nullptr, nullptr) == S_OK);
    CHECK_LOG("query 1 15;exec page 52 2;");
    view.OnEditCopy();
    view.OnEditCut();
    view.OnEditPaste();
    view.OnFilePrint();
    CHECK_LOG("exec page 15 2;exec page 16 2;exec page 26 2;exec standard 6 0;");
    Item item;
    commandFlags = OLECMDF_ENABLED;
    view.OnUpdateEditCopy(&item);
    CHECK_LOG("query 1 15;enable 1;");

    CComVariant url(L"http://u"), frame(L"frame"), flags(66L), headers(L"head"), nothing;
    VARIANT bytes{}, post{};
    bytes.vt = VT_ARRAY | VT_UI1;
    bytes.parray = SafeArrayCreateVector(VT_UI1, 0, 3);
    post.vt = VT_VARIANT | VT_BYREF;
    post.pvarVal = &bytes;
    IDispatch* sender = nullptr;
    VARIANT_BOOL stop = VARIANT_TRUE;
    Fire(view, DISPID_BEFORENAVIGATE2, sender, static_cast<VARIANT*>(&url), static_cast<VARIANT*>(&flags),
         static_cast<VARIANT*>(&frame), &post, static_cast<VARIANT*>(&headers), &stop);
    CHECK(stop == VARIANT_FALSE);
    view.cancel = 5;
    bytes.vt = VT_EMPTY;
    Fire(view, DISPID_BEFORENAVIGATE2, sender, static_cast<VARIANT*>(&url), static_cast<VARIANT*>(&flags),
         static_cast<VARIANT*>(&frame), &post, static_cast<VARIANT*>(&headers), &stop);
    CHECK(stop == VARIANT_TRUE);
    SafeArrayDestroy(bytes.parray);
    CHECK_LOG("before http://u 66 frame 3 head 0;before http://u 66 frame 0 head 0;");
    stop = VARIANT_FALSE;
    Fire(view, DISPID_NAVIGATEERROR, sender, static_cast<VARIANT*>(&url), static_cast<VARIANT*>(&frame),
         static_cast<VARIANT*>(&flags), &stop);
    CHECK(stop == VARIANT_TRUE);
    Fire(view, DISPID_NAVIGATECOMPLETE2, sender, static_cast<VARIANT*>(&url));
    Fire(view, DISPID_DOCUMENTCOMPLETE, sender, static_cast<VARIANT*>(&nothing));
    Fire(view, DISPID_PROGRESSCHANGE, 3L, 4L);
    Fire(view, DISPID_ONQUIT);
    CHECK_LOG("error 'http://u' 'frame' 66 0;complete 'http://u';document '';progress 3 4;quit;");
    BOOL answer = 5;
    view.CHtmlView::OnNewWindow2(&sender, &answer);
    CHECK(!answer);
    CHECK(view.OnTranslateUrl(0, nullptr, nullptr) == S_FALSE && view.OnGetOptionKeyPath(nullptr, 0) == S_FALSE);
    CHECK(view.OnDocWindowActivate(TRUE) == S_OK);

    // The frames of the view see a message before the page does.
    Frame outer, inner;
    outer.name = "outer";
    inner.name = "inner";
    CHECK(outer.Create(nullptr, L"outer", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300)));
    CHECK(inner.Create(nullptr, L"inner", WS_CHILD, CRect(0, 0, 300, 200), &outer));
    CHECK(view.CWnd::Create(nullptr, L"page", WS_CHILD | WS_BORDER, CRect(0, 0, 200, 100), &inner, AFX_IDW_PANE_FIRST));
    CHECK((view.GetStyle() & (WS_CLIPCHILDREN | WS_BORDER)) == WS_CLIPCHILDREN && (view.GetExStyle() & WS_EX_CLIENTEDGE));
    Take();
    MSG message{};
    message.hwnd = view.m_hWnd;
    message.message = WM_KEYDOWN;
    message.wParam = VK_RETURN;
    CHECK(!view.PreTranslateMessage(&message));
    message.wParam = VK_TAB;
    CHECK(view.PreTranslateMessage(&message));
    outer.eat = TRUE;
    CHECK(view.PreTranslateMessage(&message));
    inner.eat = TRUE;
    CHECK(view.PreTranslateMessage(&message));
    CHECK_LOG("inner;outer;browser;inner;outer;browser;inner;outer;inner;");
    view.CHtmlView::OnStatusTextChange(L"text");
    CHECK_LOG("inner status 0 text;");
    view.DestroyWindow();
    CHECK(view.m_pBrowserApp == browser.As<IWebBrowser2>());
    view.m_pBrowserApp.Release();
    inner.DestroyWindow();
    outer.DestroyWindow();
    CHECK(browser.refs == 1 && target.refs == 1);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit()) return 2;
    BuildPage();
    BuildBrowser();
    TestElementSink();
    TestControlSink();
    TestExchange();
    TestConnections();
    TestView();
    if (!failures) std::puts("HTML hosting checks passed");
    TerminateProcess(GetCurrentProcess(), failures ? 1 : 0);
}
