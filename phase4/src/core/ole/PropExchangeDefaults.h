#pragma once
// What the classes derived from CPropExchange share: the types that PX_...
// functions pass to ExchangeProp, their defaults, and the default font.

#include <memory>
#include <cstring>
#include <cwchar>

#include <ocidl.h>
#include <oleauto.h>

#include "core/ole/PropExchange.h"

namespace openmfc::detail::exchange {

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using Pointer = std::unique_ptr<T, ReleaseInterface>;

template<class T> Pointer<T> Query(IUnknown* object) {
    T* result = nullptr;
    if (!object || FAILED(object->QueryInterface(__uuidof(T), reinterpret_cast<void**>(&result)))) result = nullptr;
    return Pointer<T>(result);
}

struct FreeString {
    void operator()(OLECHAR* text) const { ::SysFreeString(text); }
};
using String = std::unique_ptr<OLECHAR, FreeString>;

inline BOOL IsText(VARTYPE type) { return type == VT_BSTR || type == VT_LPSTR; }

inline std::size_t SizeOf(VARTYPE type) {
    switch (type) {
    case VT_UI1: return sizeof(BYTE);
    case VT_I2: return sizeof(short);
    case VT_I4: return sizeof(long);
    case VT_BOOL: return sizeof(BOOL);
    case VT_R4: return sizeof(float);
    case VT_R8: return sizeof(double);
    case VT_CY: return sizeof(CY);
    default: return 0;
    }
}

// PX_String passes a CString as default with VT_BSTR and a literal with VT_LPSTR.
inline const wchar_t* DefaultText(VARTYPE type, const void* preset) {
    return type == VT_BSTR ? static_cast<const CString*>(preset)->GetString() : static_cast<const wchar_t*>(preset);
}

inline BOOL CopyDefault(VARTYPE type, void* value, const void* preset) {
    if (type == VT_BSTR) {
        *static_cast<CString*>(value) = *static_cast<const CString*>(preset);
        return TRUE;
    }
    if (type == VT_LPSTR) {
        *static_cast<CString*>(value) = static_cast<const wchar_t*>(preset);
        return TRUE;
    }
    const std::size_t size = SizeOf(type);
    std::memcpy(value, preset, size);
    return size != 0;
}

// Numbers are compared as they are stored: 0.0 and -0.0 are different.
inline BOOL IsDefault(VARTYPE type, const void* value, const void* preset) {
    if (IsText(type))
        return std::wcscmp(static_cast<const CString*>(value)->GetString(), DefaultText(type, preset)) == 0;
    const std::size_t size = type == VT_UI1 ? 0 : SizeOf(type);
    return size && std::memcmp(value, preset, size) == 0;
}

inline FONTDESC DefaultFont() {
    static wchar_t name[] = L"MS Shell Dlg";
    FONTDESC font = {sizeof(font), name};
    font.cySize.int64 = 12 * 10000;
    font.sWeight = FW_NORMAL;
    font.sCharset = DEFAULT_CHARSET;
    return font;
}

inline BOOL Matches(IFont* font, const FONTDESC& description) {
    BOOL flag;
    short number;
    CY size;
    if (FAILED(font->get_Italic(&flag)) || flag != description.fItalic) return FALSE;
    if (FAILED(font->get_Underline(&flag)) || flag != description.fUnderline) return FALSE;
    if (FAILED(font->get_Strikethrough(&flag)) || flag != description.fStrikethrough) return FALSE;
    if (FAILED(font->get_Charset(&number)) || number != description.sCharset) return FALSE;
    if (FAILED(font->get_Weight(&number)) || number != description.sWeight) return FALSE;
    if (FAILED(font->get_Size(&size)) || size.int64 != description.cySize.int64) return FALSE;
    BSTR text = nullptr;
    if (FAILED(font->get_Name(&text))) return FALSE;
    const String name(text);
    return name && description.lpstrName && std::wcscmp(name.get(), description.lpstrName) == 0;
}

// The font of the container counts before the font of the control.
inline BOOL IsDefaultFont(IFont* font, const FONTDESC* description, IFontDisp* ambient) {
    if (ambient) {
        const Pointer<IFont> other = Query<IFont>(ambient);
        return other && other->IsEqual(font) == S_OK;
    }
    return Matches(font, description ? *description : DefaultFont());
}

}  // namespace openmfc::detail::exchange
