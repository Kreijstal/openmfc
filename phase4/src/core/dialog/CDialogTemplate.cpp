// CDialogTemplate: an editable copy of a dialog template in memory, of either the
// DLGTEMPLATE or the DLGTEMPLATEEX format of the Windows SDK documentation.
#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"

#include <cstring>
#include <cwchar>
#include <new>

extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* lpszResource, const wchar_t* lpszType);        // core/runtime/Globals.cpp

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

namespace {

// The object of the program, afxpriv.h.
struct DialogTemplate {
    HGLOBAL m_hTemplate;
    DWORD m_dwTemplateSize;
    BOOL m_bSystemFont;
};

DialogTemplate& Object(void* self) { return *static_cast<DialogTemplate*>(self); }
const DialogTemplate& Object(const void* self) { return *static_cast<const DialogTemplate*>(self); }

#pragma pack(push, 1)
struct ExtendedTemplate {          // DLGTEMPLATEEX up to its variable part
    WORD version, signature;
    DWORD helpId, exStyle, style;
    WORD itemCount;
    short x, y, cx, cy;
};
struct ExtendedItem {              // DLGITEMTEMPLATEEX, likewise
    DWORD helpId, exStyle, style;
    short x, y, cx, cy;
    DWORD id;
};
#pragma pack(pop)

const ExtendedTemplate* Extended(const DLGTEMPLATE* dialog) {
    const auto* extended = reinterpret_cast<const ExtendedTemplate*>(dialog);
    return extended->signature == 0xFFFF ? extended : nullptr;
}

DWORD StyleOf(const DLGTEMPLATE* dialog) {
    const auto* extended = Extended(dialog);
    return extended ? extended->style : dialog->style;
}

void SetStyle(DLGTEMPLATE* dialog, DWORD style) {
    if (Extended(dialog)) reinterpret_cast<ExtendedTemplate*>(dialog)->style = style;
    else dialog->style = style;
}

bool HasFont(const DLGTEMPLATE* dialog) { return (StyleOf(dialog) & DS_SETFONT) != 0; }

SIZE SizeOf(const DLGTEMPLATE* dialog) {
    const auto* extended = Extended(dialog);
    return extended ? SIZE{extended->cx, extended->cy} : SIZE{dialog->cx, dialog->cy};
}

int ItemCount(const DLGTEMPLATE* dialog) {
    const auto* extended = Extended(dialog);
    return extended ? extended->itemCount : dialog->cdit;
}

const WORD* SkipText(const WORD* text) {
    while (*text++) {}
    return text;
}

// A menu, class or title is a text or 0xFFFF and a number.
const WORD* SkipTextOrNumber(const WORD* text) {
    return *text == 0xFFFF ? text + 2 : SkipText(text);
}

template<class Pointer>
Pointer Align(Pointer position) {
    return reinterpret_cast<Pointer>((reinterpret_cast<ULONG_PTR>(position) + 3) & ~static_cast<ULONG_PTR>(3));
}

// The font follows the title: its size, weight and style in the extended format, name.
const WORD* FontOf(const DLGTEMPLATE* dialog) {
    const auto* extended = Extended(dialog);
    const auto* text = extended ? reinterpret_cast<const WORD*>(extended + 1) : reinterpret_cast<const WORD*>(dialog + 1);
    text = SkipTextOrNumber(text);        // menu
    text = SkipTextOrNumber(text);        // class
    return SkipText(text);                // title
}

// Words between the size and the name of the font.
int WordsBeforeFontName(const DLGTEMPLATE* dialog) { return Extended(dialog) ? 3 : 1; }

const WORD* EndOfFont(const DLGTEMPLATE* dialog) {
    const WORD* font = FontOf(dialog);
    return HasFont(dialog) ? SkipText(font + WordsBeforeFontName(dialog)) : font;
}

UINT TemplateSize(const DLGTEMPLATE* dialog) {
    const auto* end = reinterpret_cast<const BYTE*>(EndOfFont(dialog));
    for (int i = ItemCount(dialog); i > 0; --i) {
        const auto* text = reinterpret_cast<const WORD*>(
            Align(end) + (Extended(dialog) ? sizeof(ExtendedItem) : sizeof(DLGITEMTEMPLATE)));
        text = SkipTextOrNumber(text);    // class
        text = SkipTextOrNumber(text);    // title
        // Creation data. Its size includes the size field only in the old format.
        const WORD extra = *text;
        end = reinterpret_cast<const BYTE*>(text);
        end += Extended(dialog) || !extra ? sizeof(WORD) + extra : extra;
    }
    return static_cast<UINT>(end - reinterpret_cast<const BYTE*>(dialog));
}

bool ReadFont(const DLGTEMPLATE* dialog, CString& name, WORD& size) {
    if (!HasFont(dialog)) return false;
    const WORD* font = FontOf(dialog);
    size = *font;
    name = reinterpret_cast<const wchar_t*>(font + WordsBeforeFontName(dialog));
    return true;
}

class LockedTemplate {
public:
    explicit LockedTemplate(HGLOBAL handle) : handle_(handle), data_(static_cast<DLGTEMPLATE*>(::GlobalLock(handle))) {}
    ~LockedTemplate() { ::GlobalUnlock(handle_); }
    LockedTemplate(const LockedTemplate&) = delete;
    LockedTemplate& operator=(const LockedTemplate&) = delete;
    operator DLGTEMPLATE*() const { return data_; }

private:
    HGLOBAL handle_;
    DLGTEMPLATE* data_;
};

// Room for the longest font name, so that the font can be changed in place.
constexpr UINT roomForFont = 4 * sizeof(WORD) + LF_FACESIZE * sizeof(wchar_t);

bool Copy(DialogTemplate& object, const DLGTEMPLATE* dialog, UINT size) {
    const HGLOBAL copy = ::GlobalAlloc(GPTR, size + roomForFont);
    if (!copy) return false;
    std::memcpy(::GlobalLock(copy), dialog, size);
    ::GlobalUnlock(copy);
    if (object.m_hTemplate) ::GlobalFree(object.m_hTemplate);
    object = {copy, size, !HasFont(dialog)};
    return true;
}

bool ReplaceFont(DialogTemplate& object, const wchar_t* name, WORD size) {
    const auto length = std::wcslen(name);
    if (!object.m_dwTemplateSize || length >= LF_FACESIZE) return false;
    const LockedTemplate dialog(object.m_hTemplate);
    auto* start = reinterpret_cast<BYTE*>(static_cast<DLGTEMPLATE*>(dialog));
    auto* font = const_cast<WORD*>(FontOf(dialog));
    auto* oldItems = Align(reinterpret_cast<BYTE*>(const_cast<WORD*>(EndOfFont(dialog))));
    auto* faceName = font + WordsBeforeFontName(dialog);
    auto* newItems = Align(reinterpret_cast<BYTE*>(faceName + length + 1));

    if (ItemCount(dialog)) std::memmove(newItems, oldItems, object.m_dwTemplateSize - (oldItems - start));
    if (!HasFont(dialog) && faceName != font + 1) font[1] = font[2] = 0;      // weight and style
    *font = size;
    std::memcpy(faceName, name, (length + 1) * sizeof(wchar_t));
    SetStyle(dialog, StyleOf(dialog) | DS_SETFONT);
    object.m_dwTemplateSize += static_cast<DWORD>(newItems - oldItems);
    object.m_bSystemFont = FALSE;
    return true;
}

struct SystemFont {
    wchar_t name[LF_FACESIZE] = L"System";
    WORD size = 10;
};

// The font of the user interface that Windows itself uses in dialogs.
SystemFont DialogFont() {
    SystemFont result;
    HGDIOBJ font = ::GetStockObject(DEFAULT_GUI_FONT);
    if (!font) font = ::GetStockObject(SYSTEM_FONT);
    LOGFONTW description;
    if (!font || !::GetObjectW(font, sizeof(description), &description)) return result;
    std::memcpy(result.name, description.lfFaceName, sizeof(result.name));
    const HDC screen = ::GetDC(nullptr);
    const LONG height = description.lfHeight < 0 ? -description.lfHeight : description.lfHeight;
    result.size = static_cast<WORD>(::MulDiv(height, 72, ::GetDeviceCaps(screen, LOGPIXELSY)));
    ::ReleaseDC(nullptr, screen);
    return result;
}

// The average size of a character in the font, as the dialog manager computes it.
SIZE BaseUnits(const wchar_t* name, WORD size) {
    const HDC screen = ::GetDC(nullptr);
    const int height = -::MulDiv(size, ::GetDeviceCaps(screen, LOGPIXELSY), 72);
    const HFONT font = ::CreateFontW(height, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0, name);
    const HGDIOBJ previous = ::SelectObject(screen, font);
    static constexpr wchar_t alphabet[] = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    TEXTMETRICW metrics{};
    SIZE extent{};
    ::GetTextMetricsW(screen, &metrics);
    ::GetTextExtentPoint32W(screen, alphabet, 52, &extent);
    ::SelectObject(screen, previous);
    ::DeleteObject(font);
    ::ReleaseDC(nullptr, screen);
    return {(extent.cx + 26) / 52, metrics.tmHeight};
}

} // namespace

// Symbol: ??0CDialogTemplate@@QEAA@PEAX@Z
extern "C" void* MS_ABI impl___0CDialogTemplate__QEAA_PEAX_Z(void* self, void* tmpl) {
    auto* object = new (self) DialogTemplate{};
    if (tmpl) {
        const LockedTemplate dialog(tmpl);
        Copy(*object, dialog, TemplateSize(dialog));
    }
    return self;
}
// Symbol: ??0CDialogTemplate@@QEAA@PEBUDLGTEMPLATE@@@Z
extern "C" void* MS_ABI impl___0CDialogTemplate__QEAA_PEBUDLGTEMPLATE___Z(void* self, const DLGTEMPLATE* tmpl) {
    auto* object = new (self) DialogTemplate{};
    if (tmpl) Copy(*object, tmpl, TemplateSize(tmpl));
    return self;
}
// Symbol: ??1CDialogTemplate@@QEAA@XZ
extern "C" void MS_ABI impl___1CDialogTemplate__QEAA_XZ(void* self) {
    if (Object(self).m_hTemplate) ::GlobalFree(Object(self).m_hTemplate);
}
// Symbol: ?SetTemplate@CDialogTemplate@@IEAAHPEBUDLGTEMPLATE@@I@Z
extern "C" int MS_ABI impl__SetTemplate_CDialogTemplate__IEAAHPEBUDLGTEMPLATE__I_Z(void* self, const DLGTEMPLATE* tmpl, unsigned int cb) {
    return Copy(Object(self), tmpl, cb);
}
// Symbol: ?GetFont@CDialogTemplate@@QEBAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAG@Z
extern "C" int MS_ABI impl__GetFont_CDialogTemplate__QEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAG_Z(
    void* self, CString* fontName, unsigned short* fontSize) {
    const LockedTemplate dialog(Object(self).m_hTemplate);
    return ReadFont(dialog, *fontName, *fontSize);
}
// Symbol: ?GetFont@CDialogTemplate@@SAHPEBUDLGTEMPLATE@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAG@Z
extern "C" int MS_ABI impl__GetFont_CDialogTemplate__SAHPEBUDLGTEMPLATE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAG_Z(
    const DLGTEMPLATE* tmpl, CString* fontName, unsigned short* fontSize) {
    return ReadFont(tmpl, *fontName, *fontSize);
}
// Symbol: ?Detach@CDialogTemplate@@QEAAPEAXXZ
extern "C" void* MS_ABI impl__Detach_CDialogTemplate__QEAAPEAXXZ(void* pThis) {
    const HGLOBAL handle = Object(pThis).m_hTemplate;
    Object(pThis).m_hTemplate = nullptr;
    return handle;
}
// Symbol: ?GetFontSizeField@CDialogTemplate@@KAPEAEPEBUDLGTEMPLATE@@@Z
extern "C" unsigned char* MS_ABI impl__GetFontSizeField_CDialogTemplate__KAPEAEPEBUDLGTEMPLATE___Z(const DLGTEMPLATE* pTemplate) {
    return reinterpret_cast<unsigned char*>(const_cast<WORD*>(FontOf(pTemplate)));
}
// Symbol: ?GetSizeInDialogUnits@CDialogTemplate@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__GetSizeInDialogUnits_CDialogTemplate__QEBAXPEAUtagSIZE___Z(const void* pThis, SIZE* pSize) {
    const LockedTemplate dialog(Object(pThis).m_hTemplate);
    *pSize = SizeOf(dialog);
}
// Symbol: ?GetSizeInPixels@CDialogTemplate@@QEBAXPEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__GetSizeInPixels_CDialogTemplate__QEBAXPEAUtagSIZE___Z(const void* pThis, SIZE* pSize) {
    const LockedTemplate dialog(Object(pThis).m_hTemplate);
    CString name;
    WORD size = 0;
    SIZE base;
    if (ReadFont(dialog, name, size)) {
        base = BaseUnits(name.GetString(), size);
    } else {
        const LONG units = ::GetDialogBaseUnits();
        base = {LOWORD(units), HIWORD(units)};
    }
    const SIZE units = SizeOf(dialog);
    *pSize = {::MulDiv(units.cx, base.cx, 4), ::MulDiv(units.cy, base.cy, 8)};
}
// Symbol: ?GetTemplateSize@CDialogTemplate@@KAIPEBUDLGTEMPLATE@@@Z
extern "C" unsigned int MS_ABI impl__GetTemplateSize_CDialogTemplate__KAIPEBUDLGTEMPLATE___Z(const DLGTEMPLATE* pTemplate) {
    return TemplateSize(pTemplate);
}
// Symbol: ?HasFont@CDialogTemplate@@QEBAHXZ
extern "C" int MS_ABI impl__HasFont_CDialogTemplate__QEBAHXZ(const void* pThis) {
    const LockedTemplate dialog(Object(pThis).m_hTemplate);
    return static_cast<int>(StyleOf(dialog) & DS_SETFONT);
}
// Symbol: ?Load@CDialogTemplate@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__Load_CDialogTemplate__QEAAHPEB_W_Z(void* pThis, const wchar_t* lpDialogTemplateID) {
    const HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(lpDialogTemplateID, RT_DIALOG);
    const HRSRC resource = ::FindResourceW(module, lpDialogTemplateID, RT_DIALOG);
    const HGLOBAL data = resource ? ::LoadResource(module, resource) : nullptr;
    const auto* dialog = data ? static_cast<const DLGTEMPLATE*>(::LockResource(data)) : nullptr;
    return dialog && Copy(Object(pThis), dialog, ::SizeofResource(module, resource));
}
// Symbol: ?SetFont@CDialogTemplate@@QEAAHPEB_WG@Z
extern "C" int MS_ABI impl__SetFont_CDialogTemplate__QEAAHPEB_WG_Z(void* pThis, const wchar_t* lpFaceName, unsigned short nFontSize) {
    return ReplaceFont(Object(pThis), lpFaceName, nFontSize);
}
// Symbol: ?SetSystemFont@CDialogTemplate@@QEAAHG@Z
extern "C" int MS_ABI impl__SetSystemFont_CDialogTemplate__QEAAHG_Z(void* pThis, unsigned short nFontSize) {
    const SystemFont font = DialogFont();
    return ReplaceFont(Object(pThis), font.name, nFontSize ? nFontSize : font.size);
}

namespace openmfc::detail::dlgcore {

namespace {
HGLOBAL CopyWithSystemFont(const DLGTEMPLATE* dialog, const SystemFont& font) {
    DialogTemplate copy{};
    if (!Copy(copy, dialog, TemplateSize(dialog))) impl__AfxThrowMemoryException__YAXXZ();
    ReplaceFont(copy, font.name, font.size);
    return copy.m_hTemplate;
}
}

// The pages of a property sheet have the font of the sheet, which is that of the system.
// Returns a copy with this font for the page to own, or null if the template has it.
HGLOBAL PageTemplateWithSystemFont(const DLGTEMPLATE* dialog) {
    const SystemFont system = DialogFont();
    CString name;
    WORD size = 0;
    const bool same = ReadFont(dialog, name, size) && size == system.size && std::wcscmp(name.GetString(), system.name) == 0;
    return same ? nullptr : CopyWithSystemFont(dialog, system);
}

// Returns a copy with the font of the system for the caller to free, or null if the
// template names a font.
HGLOBAL TemplateWithDefaultFont(const DLGTEMPLATE* dialog) {
    return HasFont(dialog) ? nullptr : CopyWithSystemFont(dialog, DialogFont());
}

} // namespace openmfc::detail::dlgcore
