// Exported functions and objects that belong to no class: registration of OLE
// servers and controls, menu merging, URLs, window classes, global objects.
#include <windows.h>
#include <objbase.h>
#include <ocidl.h>
#include <prsht.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>

#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <iterator>
#include <new>
#include <string>

#include "openmfc/afxwin.h"
#include "detail/CWinAppSupport.h"
#include "detail/RecoveryHandler.h"
#include "detail/VirtualCall.h"
#include "detail/DlgcoreSupport.h"
#include "detail/OlecoreSupport.h"
#include "detail/SynccoreSupport.h"
#include "detail/WincoreSupport.h"
#include "detail/RegcoreSupport.h"
#include "detail/AuxDataSupport.h"
#include "detail/InetcoreSupport.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxdll_.h"
#include "openmfc/afxstat_.h"
#include "detail/COleControlLockSupport.h"
#include "detail/CControlSiteFactoryMgrSupport.h"
#include "detail/ControlBarLayoutSupport.h"

#ifndef MS_ABI
  #ifdef __GNUC__
    #define MS_ABI __attribute__((ms_abi))
  #else
    #define MS_ABI
  #endif
#endif

// The global objects at the end of this file serve the static objects of the
// other files.
#pragma warning(disable : 4073)
#pragma init_seg(lib)

extern "C" {
BOOL MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
void MS_ABI impl__AfxTermThread__YAXPEAUHINSTANCE_____Z(HINSTANCE);
int MS_ABI impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW*);
int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(UINT, LPWSTR, UINT);
int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT prompt, UINT type, UINT help);
int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject*, HGDIOBJ);
unsigned long MS_ABI impl__ApplicationRecoveryCallback_CWinApp__UEAAKPEAX_Z(CWinApp*, void*);
void MS_ABI impl__CleanUp_CMFCToolBarImages__SAXXZ();
void MS_ABI impl__DestroyInstance_CMFCVisualManager__SAXH_Z(int onlyAutoDestroy);
void MS_ABI impl__CleanUp_AFX_GLOBAL_DATA__QEAAXXZ(void*);
void* MS_ABI impl___0AFX_GLOBAL_DATA__QEAA_XZ(void*);
void MS_ABI impl___1AFX_GLOBAL_DATA__QEAA_XZ(void*);
int MS_ABI impl__GetFont_CDialogTemplate__SAHPEBUDLGTEMPLATE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAG_Z(
    const DLGTEMPLATE*, CString* face, WORD* size);
int MS_ABI impl__DoPrintPreview_CView__QEAAHIPEAV1_PEAUCRuntimeClass__PEAUCPrintPreviewState___Z(
    CView*, UINT toolBarTemplate, CView* printed, CRuntimeClass* previewClass, void* state);
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ();
void MS_ABI impl__OnPreviewClose_CPreviewView__IEAAXXZ(void*);
void* MS_ABI impl___0COleControlLock__QEAA_AEBU_GUID___Z(void*, const GUID*);
int MS_ABI impl__AfxOleRegisterHelper__YAHPEBQEB_W0HHPEAUHKEY_____Z(
    const wchar_t* const*, const wchar_t* const*, int, int, HKEY);
void MS_ABI impl___1COleControlLock__UEAA_XZ(void*);
extern unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern IMAGE_DOS_HEADER __ImageBase;
}

COccManager* OpenMfcSetOccManager(COccManager* requested);
extern "C" void* g4_g_pOccManager = nullptr;

namespace {
int perUserRegistration = 0;
LONG globalsReferences = 0;

AFX_MODULE_STATE& Module() { return *impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ(); }

DWORD TextBytes(const wchar_t* text) {
    return static_cast<DWORD>((std::wcslen(text) + 1) * sizeof(wchar_t));
}

CString LoadText(UINT id) {
    wchar_t text[256]{};
    return impl__AfxLoadString__YAHIPEA_WI_Z(id, text, 256) ? CString(text) : CString();
}

CString ClassIdText(const GUID& id) {
    wchar_t text[40]{};
    ::StringFromGUID2(id, text, 40);
    return CString(text);
}

CString ModulePath(HINSTANCE module) {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        const DWORD length = ::GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
        if (length < path.size()) return CString(path.c_str(), static_cast<int>(length));
        path.resize(path.size() * 2);
    }
}

// --- Registry ---------------------------------------------------------------

// A key below a root. With registration for the current user only, the classes
// of that user take the place of HKEY_CLASSES_ROOT.
struct KeyPath {
    HKEY root;
    CString path;

    KeyPath(HKEY where, const wchar_t* name) : root(where), path(name) {
        if (where != HKEY_CLASSES_ROOT || !perUserRegistration) return;
        root = HKEY_CURRENT_USER;
        path = CString(L"Software\\Classes\\") + name;
    }
};

class RegistryKey {
public:
    RegistryKey() = default;
    RegistryKey(HKEY parent, const wchar_t* name) { Create(parent, name); }
    ~RegistryKey() { if (key_) ::RegCloseKey(key_); }
    RegistryKey(const RegistryKey&) = delete;
    RegistryKey& operator=(const RegistryKey&) = delete;

    bool Create(HKEY parent, const wchar_t* name) {
        const KeyPath key(parent, name);
        if (::RegCreateKeyW(key.root, key.path, &key_) != ERROR_SUCCESS) key_ = nullptr;
        return key_ != nullptr;
    }
    bool Open(HKEY parent, const wchar_t* name, REGSAM access) {
        const KeyPath key(parent, name);
        if (::RegOpenKeyExW(key.root, key.path, 0, access, &key_) != ERROR_SUCCESS) key_ = nullptr;
        return key_ != nullptr;
    }
    bool Set(const wchar_t* name, const wchar_t* text) const {
        return ::RegSetValueExW(key_, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(text),
                                TextBytes(text)) == ERROR_SUCCESS;
    }
    bool SetSubKey(const wchar_t* name, const wchar_t* text) const {
        RegistryKey sub(key_, name);
        return sub && sub.Set(nullptr, text);
    }
    explicit operator bool() const { return key_ != nullptr; }
    operator HKEY() const { return key_; }

private:
    HKEY key_ = nullptr;
};

LONG DeleteTree(HKEY parent, const wchar_t* name) {
    const KeyPath key(parent, name);
    HKEY tree = nullptr;
    LONG result = ::RegOpenKeyExW(key.root, key.path, 0, KEY_READ | KEY_WRITE | DELETE, &tree);
    if (result != ERROR_SUCCESS) return result;
    result = ::RegDeleteTreeW(tree, nullptr);
    ::RegCloseKey(tree);
    return result == ERROR_SUCCESS ? ::RegDeleteKeyW(key.root, key.path) : result;
}

bool DeleteClassTree(const wchar_t* name) {
    const LONG result = DeleteTree(HKEY_CLASSES_ROOT, name);
    return result == ERROR_SUCCESS || result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND;
}

// Deletes a key of HKEY_CLASSES_ROOT and then each parent that has no other
// key below it.
void DeleteKeyAndEmptyParents(CString name) {
    while (!name.IsEmpty()) {
        const KeyPath key(HKEY_CLASSES_ROOT, name);
        if (::RegDeleteKeyW(key.root, key.path) != ERROR_SUCCESS) return;
        const int end = name.ReverseFind(L'\\');
        if (end < 0) return;
        name = name.Left(end);
    }
}

// Texts for the placeholders %1 to %9 of a registration table.
struct Symbols {
    const wchar_t* const* texts;
    int count;

    CString Expand(const wchar_t* pattern) const {
        CString result;
        for (; *pattern; ++pattern) {
            if (*pattern != L'%' || pattern[1] < L'1' || pattern[1] > L'9') {
                result += *pattern;
                continue;
            }
            const int index = *++pattern - L'1';
            if (index >= count) result += L'?';
            else if (texts[index]) result += texts[index];
        }
        return result;
    }
};

bool WriteEntry(HKEY root, const CString& name, const CString& value, bool replace) {
    if (root == HKEY_CLASSES_ROOT && name.IsEmpty()) return true;
    const KeyPath key(root, name);
    if (!replace) {
        HKEY present = nullptr;
        if (::RegOpenKeyExW(key.root, key.path, 0, KEY_READ, &present) == ERROR_SUCCESS) {
            ::RegCloseKey(present);
            return true;
        }
    }
    return ::RegSetValueW(key.root, key.path, REG_SZ, value,
                          value.GetLength() * static_cast<DWORD>(sizeof(wchar_t))) == ERROR_SUCCESS;
}

// The entries of a server, by kind of application. Entries that describe the
// type for the user stay as they are when the key exists already; the others
// say where the server is and are always written.
enum : unsigned {
    inPlace = 1 << 0, embedding = 1 << 1, container = 1 << 2, automation = 1 << 3, docObject = 1 << 4,
    servers = inPlace | embedding | docObject,
    everyKind = servers | container | automation
};
enum class Host { Any, Program, Library };

struct ServerEntry {
    unsigned kinds;
    bool replace;
    Host host;
    const wchar_t* key;
    const wchar_t* value;
};
constexpr ServerEntry serverEntries[] = {
    {everyKind, false, Host::Any, L"%2", L"%5"},
    {servers, false, Host::Any, L"%2\\Insertable", L""},
    {servers, false, Host::Any, L"%2\\protocol\\StdFileEditing\\verb\\0", L"&Edit"},
    {everyKind, false, Host::Any, L"CLSID\\%1", L"%5"},
    {servers, false, Host::Any, L"CLSID\\%1\\Insertable", L""},
    {servers, false, Host::Any, L"CLSID\\%1\\Verb\\0", L"&Edit,0,2"},
    {inPlace | docObject, false, Host::Any, L"CLSID\\%1\\Verb\\1", L"&Open,0,2"},
    {servers, false, Host::Any, L"CLSID\\%1\\AuxUserType\\2", L"%4"},
    {servers, false, Host::Any, L"CLSID\\%1\\AuxUserType\\3", L"%6"},
    {servers, false, Host::Any, L"CLSID\\%1\\MiscStatus", L"32"},
    {docObject, false, Host::Any, L"%2\\DocObject", L"0"},
    {docObject, false, Host::Any, L"CLSID\\%1\\DocObject", L"0"},
    {docObject, false, Host::Any, L"CLSID\\%1\\Printable", L""},

    {everyKind, true, Host::Any, L"%2\\CLSID", L"%1"},
    {everyKind, true, Host::Any, L"CLSID\\%1\\ProgID", L"%2"},
    {servers, true, Host::Any, L"%2\\protocol\\StdFileEditing\\server", L"%3"},
    {everyKind, true, Host::Program, L"CLSID\\%1\\LocalServer32", L"%3"},
    {everyKind, true, Host::Program, L"CLSID\\%1\\InprocHandler32", L"ole32.dll"},
    {everyKind, true, Host::Library, L"CLSID\\%1\\InProcServer32", L"%3"},
    {servers | container, true, Host::Any, L"CLSID\\%1\\DefaultIcon", L"%3,%7"},
    {docObject, true, Host::Any, L"CLSID\\%1\\DefaultExtension", L"%9, %8"},
};

template<class Action>
bool ForEachServerEntry(int kind, bool replace, Action action) {
    const unsigned mask = 1u << kind;
    // Containers and document object servers are programs in any case.
    const bool library = Module().m_bDLL && !(mask & (container | docObject));
    for (const auto& entry : serverEntries) {
        if (!(entry.kinds & mask) || entry.replace != replace) continue;
        if (entry.host != Host::Any && (entry.host == Host::Library) != library) continue;
        if (!action(entry)) return false;
    }
    return true;
}
constexpr bool IsServerKind(int kind) { return kind >= 0 && kind <= 4; }

// "Drawing (*.drw)" gives ".drw".
CString ExtensionInFilter(const CString& filter) {
    const int open = filter.Find(L'(');
    if (open < 0) return {};
    const int dot = filter.Find(L'.', open);
    if (dot < 0) return {};
    const int close = filter.Find(L')', dot);
    return close < 0 ? CString() : filter.Mid(dot, close - dot);
}

int ExistingIcon(const wchar_t* path, int index) {
    const HICON icon = ::ExtractIconW(Module().m_hCurrentInstanceHandle, path, static_cast<UINT>(index));
    if (!icon) return 0;
    if (index != -1) ::DestroyIcon(icon);   // -1 asks for the number of icons
    return index;
}

int RegisterServer(const GUID* id, const wchar_t* className, const wchar_t* shortName,
                   const wchar_t* longName, int kind, const wchar_t* const* texts,
                   const wchar_t* const* places, int iconIndex, const wchar_t* filterName,
                   const wchar_t* filterExtension) {
    if (!id || (!IsServerKind(kind) && (!texts || !places))) return FALSE;

    const CString idText = ClassIdText(*id);
    const CString path = ModulePath(Module().m_hCurrentInstanceHandle);
    const CString quoted = CString(L"\"") + path + L"\"";
    CString icon;
    icon.Format(L"%d", ExistingIcon(path, iconIndex));
    const CString filter(filterName);
    CString extension(filterExtension);
    if (extension.IsEmpty()) extension = ExtensionInFilter(filter);

    const wchar_t* const list[] = {idText, className, quoted, shortName, longName,
                                   Module().m_lpszCurrentAppName, icon, filter, extension};
    const Symbols symbols{list, static_cast<int>(std::size(list))};
    const auto write = [&](const wchar_t* const* table, bool replace) {
        if (table)
            return impl__AfxOleRegisterHelper__YAHPEBQEB_W0HHPEAUHKEY_____Z(
                table, list, symbols.count, replace, HKEY_CLASSES_ROOT) != FALSE;
        return ForEachServerEntry(kind, replace, [&](const ServerEntry& entry) {
            return WriteEntry(HKEY_CLASSES_ROOT, symbols.Expand(entry.key),
                              symbols.Expand(entry.value), replace);
        });
    };
    return write(texts, false) && write(places, true);
}

// Flags of the functions that register controls.
constexpr int afxRegInsertable = 1, afxRegApartmentThreading = 2, afxRegFreeThreading = 4;

const wchar_t* ThreadingModel(int flags) {
    switch (flags & (afxRegApartmentThreading | afxRegFreeThreading)) {
    case afxRegApartmentThreading: return L"Apartment";
    case afxRegFreeThreading: return L"Free";
    case afxRegApartmentThreading | afxRegFreeThreading: return L"Both";
    default: return nullptr;
    }
}

// --- Controls that the program has locked ------------------------------------

S_Colecontrollock* AsLock(COleControlLock* lock) { return reinterpret_cast<S_Colecontrollock*>(lock); }

void ReleaseLock(COleControlLock* lock) {
    Module().m_lockList.Remove(lock);
    impl___1COleControlLock__UEAA_XZ(lock);
    ::operator delete(lock);
}

// --- Bitmaps of disabled buttons ----------------------------------------------

class MemoryDC {
public:
    explicit MemoryDC(HDC like) : dc_(::CreateCompatibleDC(like)) {}
    ~MemoryDC() {
        if (old_) ::SelectObject(dc_, old_);
        ::DeleteDC(dc_);
    }
    MemoryDC(const MemoryDC&) = delete;
    MemoryDC& operator=(const MemoryDC&) = delete;
    bool Select(HBITMAP bitmap) {
        const HGDIOBJ old = bitmap ? ::SelectObject(dc_, bitmap) : nullptr;
        if (old && !old_) old_ = old;
        return old != nullptr;
    }
    operator HDC() const { return dc_; }

private:
    HDC dc_;
    HGDIOBJ old_ = nullptr;
};

// A picture with a monochrome mask. The mask is 1 where the picture has the
// color of its top left pixel or is white, but not both.
class MaskedPicture {
public:
    MaskedPicture(HDC like, const CBitmap& bitmap)
        : picture_(like), maskDC_(like) {
        BITMAP info{};
        if (!::GetObjectW(bitmap.m_hObject, sizeof(info), &info)) return;
        width_ = info.bmWidth;
        height_ = info.bmHeight;
        mask_.handle = ::CreateBitmap(width_, height_, 1, 1, nullptr);
        if (!picture_.Select(static_cast<HBITMAP>(bitmap.m_hObject)) || !maskDC_.Select(mask_.handle)) return;
        const COLORREF old = ::SetBkColor(picture_, ::GetPixel(picture_, 0, 0));
        ::BitBlt(maskDC_, 0, 0, width_, height_, picture_, 0, 0, SRCCOPY);
        ::SetBkColor(picture_, RGB(255, 255, 255));
        ::BitBlt(maskDC_, 0, 0, width_, height_, picture_, 0, 0, SRCINVERT);
        ::SetBkColor(picture_, old);
        valid_ = true;
    }

    explicit operator bool() const { return valid_; }
    int Width() const { return width_; }
    int Height() const { return height_; }

    void DrawGray(HDC dc, int x, int y, COLORREF background) const {
        const RECT area{x, y, x + width_, y + height_};
        ::SetBkColor(dc, background);
        ::ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &area, nullptr, 0, nullptr);
        ::SetBkColor(dc, RGB(255, 255, 255));   // callers find the device context like this
        // An engraved look: the light edge first, one pixel to the lower right.
        const COLORREF oldText = ::SetTextColor(dc, RGB(0, 0, 0));
        Emboss(dc, x + 1, y + 1, COLOR_BTNHIGHLIGHT);
        Emboss(dc, x, y, COLOR_BTNSHADOW);
        ::SetTextColor(dc, oldText);
    }

    void DrawDithered(HDC dc, int x, int y, COLORREF first, COLORREF second) const {
        const WORD rows[8] = {0x5555, 0xaaaa, 0x5555, 0xaaaa, 0x5555, 0xaaaa, 0x5555, 0xaaaa};
        const HBITMAP checks = ::CreateBitmap(8, 8, 1, 1, rows);
        const HBRUSH brush = ::CreatePatternBrush(checks);
        const COLORREF oldText = ::SetTextColor(dc, first), oldBack = ::SetBkColor(dc, second);
        const RECT area{x, y, x + width_, y + height_};
        ::FillRect(dc, &area, brush);
        ::DeleteObject(brush);
        ::DeleteObject(checks);
        // Inverting twice restores the pattern except where the mask clears it.
        ::SetTextColor(dc, RGB(0, 0, 0));
        ::SetBkColor(dc, RGB(255, 255, 255));
        ::BitBlt(dc, x, y, width_, height_, picture_, 0, 0, SRCINVERT);
        ::BitBlt(dc, x, y, width_, height_, maskDC_, 0, 0, SRCAND);
        ::BitBlt(dc, x, y, width_, height_, picture_, 0, 0, SRCINVERT);
        ::SetTextColor(dc, oldText);
        ::SetBkColor(dc, oldBack);
    }

private:
    void Emboss(HDC dc, int x, int y, int systemColor) const {
        constexpr DWORD brushWhereMaskIsBlack = 0x00B8074A;
        const HBRUSH brush = ::CreateSolidBrush(::GetSysColor(systemColor));
        const HGDIOBJ oldBrush = ::SelectObject(dc, brush);
        ::BitBlt(dc, x, y, width_, height_, maskDC_, 0, 0, brushWhereMaskIsBlack);
        ::SelectObject(dc, oldBrush);
        ::DeleteObject(brush);
    }

    struct OwnedBitmap {
        HBITMAP handle = nullptr;
        ~OwnedBitmap() { if (handle) ::DeleteObject(handle); }
    };
    OwnedBitmap mask_;   // before the device context that selects it
    MemoryDC picture_;
    MemoryDC maskDC_;
    int width_ = 0, height_ = 0;
    bool valid_ = false;
};

template<class Draw>
void DrawIntoNewBitmap(const CBitmap* source, CBitmap* result, Draw draw) {
    if (!source || !result) return;
    const MaskedPicture picture(nullptr, *source);
    if (!picture) return;
    BITMAP info{};
    ::GetObjectW(source->m_hObject, sizeof(info), &info);
    const HBITMAP bitmap = ::CreateBitmap(info.bmWidth, info.bmHeight, info.bmPlanes, info.bmBitsPixel, nullptr);
    if (!bitmap) return;
    {
        MemoryDC dc(nullptr);
        if (dc.Select(bitmap)) draw(picture, dc);
    }
    result->DeleteObject();
    impl__Attach_CGdiObject__QEAAHPEAX_Z(result, bitmap);
}

// --- URLs ----------------------------------------------------------------------

constexpr DWORD unknownService = 0x1000;

// The AFX_INET_SERVICE_ values.
DWORD ServiceOfScheme(INTERNET_SCHEME scheme) {
    switch (scheme) {
    case INTERNET_SCHEME_FTP: return 1;
    case INTERNET_SCHEME_GOPHER: return 2;
    case INTERNET_SCHEME_HTTP: return 3;
    case INTERNET_SCHEME_HTTPS: return 0x100b;
    case INTERNET_SCHEME_FILE: return 0x1001;
    case INTERNET_SCHEME_MAILTO: return 0x1002;
    case INTERNET_SCHEME_NEWS: return 0x1006;
    default: return unknownService;
    }
}
struct UrlPart {
    CString* text;
    int size;
};

bool SplitUrl(const wchar_t* url, DWORD& service, INTERNET_PORT& port, DWORD flags,
              UrlPart host, UrlPart object, UrlPart user, UrlPart password) {
    service = unknownService;
    if (!url) return false;

    // Escape sequences are resolved after the URL has been split.
    const DWORD splitFlags = flags & ICU_DECODE ? ICU_ESCAPE : 0;
    flags &= ~static_cast<DWORD>(ICU_DECODE);
    std::wstring canonical(INTERNET_MAX_URL_LENGTH, L'\0');
    DWORD length = static_cast<DWORD>(canonical.size());
    if (!::InternetCanonicalizeUrlW(url, canonical.data(), &length, flags)) {
        if (::GetLastError() != ERROR_INSUFFICIENT_BUFFER) return false;
        canonical.resize(length + 1);
        length = static_cast<DWORD>(canonical.size());
        if (!::InternetCanonicalizeUrlW(url, canonical.data(), &length, flags)) return false;
    }

    URL_COMPONENTSW parts{};
    parts.dwStructSize = sizeof(parts);
    const auto receive = [](UrlPart part, LPWSTR& buffer, DWORD& size) {
        if (!part.text) return;
        buffer = part.text->GetBuffer(part.size);
        size = static_cast<DWORD>(part.size);
    };
    // The object includes the text after '?' and '#'.
    receive(host, parts.lpszHostName, parts.dwHostNameLength);
    receive(object, parts.lpszUrlPath, parts.dwUrlPathLength);
    receive(user, parts.lpszUserName, parts.dwUserNameLength);
    receive(password, parts.lpszPassword, parts.dwPasswordLength);
    const bool split = ::InternetCrackUrlW(canonical.c_str(), 0, splitFlags, &parts) != FALSE;
    for (const UrlPart& part : {host, object, user, password})
        if (part.text) part.text->ReleaseBuffer();
    if (!split) return false;

    service = ServiceOfScheme(parts.nScheme);
    port = parts.nPort;
    return true;
}
}  // namespace

// Symbol: ?AFXGetParentFrame@@YAPEAVCFrameWnd@@PEBVCWnd@@@Z
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd) {
    return pWnd ? pWnd->GetParentFrame() : nullptr;
}
// Symbol: ?AFXGetRegPath@@YA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W0@Z
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName) {
    if (!lpszPostFix) AfxThrowInvalidArgException();
    CString path(lpszProfileName);
    if (path.IsEmpty()) {
        const auto* app = AfxGetApp();
        if (!app || !app->m_pszRegistryKey || !app->m_pszProfileName) AfxThrowInvalidArgException();
        path = L"SOFTWARE\\";
        for (const wchar_t* part : {static_cast<const wchar_t*>(app->m_pszRegistryKey),
                                    static_cast<const wchar_t*>(app->m_pszProfileName), lpszPostFix}) {
            // An empty company name leaves out its level.
            if (part == app->m_pszRegistryKey && !*part) continue;
            path += part;
            path += L'\\';
        }
    }
    return ::new (pRet) CString(path);
}
// Symbol: ?AFXPlaySystemSound@@YAXH@Z
extern "C" void MS_ABI impl__AFXPlaySystemSound__YAXH_Z(int p0) {
    ::MessageBeep(static_cast<UINT>(p0));
}
// Symbol: ??0CPrintPreviewState@@QEAA@XZ
namespace {
struct PrintPreviewState {
    UINT mainPane;
    HMENU menu;
    DWORD visibleBars;
    CView* activeView;
    BOOL (CALLBACK* close)(CFrameWnd*);
    HACCEL accelerators;
};

// The frame calls this instead of closing while it shows a preview.
BOOL CALLBACK CloseFramePreview(CFrameWnd* frame) {
    const HWND pane = ::GetDlgItem(frame->m_hWnd, AFX_IDW_PANE_FIRST);
    auto* view = static_cast<CWnd*>(CWnd::FromHandlePermanent(pane));
    if (view && view->IsKindOf(impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ()))
        impl__OnPreviewClose_CPreviewView__IEAAXXZ(view);
    return FALSE;
}
}  // namespace
extern "C" void* MS_ABI impl___0CPrintPreviewState__QEAA_XZ(void* place) {
    if (!place) return nullptr;
    constexpr UINT statusBar = 0xe801, firstBar = 0xe800;
    return ::new (place) PrintPreviewState{
        AFX_IDW_PANE_FIRST, nullptr, 1u << (statusBar - firstBar), nullptr, &CloseFramePreview, nullptr};
}
// Symbol: ?AFXPrintPreview@@YAXPEAVCView@@@Z
extern "C" void MS_ABI impl__AFXPrintPreview__YAXPEAVCView___Z(CView* pView) {
    if (!pView) return;
    constexpr UINT previewDialog = 16658;     // IDD_AFXBAR_RES_PRINT_PREVIEW
    constexpr UINT commandFailed = 0xf109;    // AFX_IDP_COMMAND_FAILURE

    // The preview view owns the state from here on, unless it cannot start.
    void* const storage = ::operator new(sizeof(PrintPreviewState));
    void* const state = impl___0CPrintPreviewState__QEAA_XZ(storage);
    if (impl__DoPrintPreview_CView__QEAAHIPEAV1_PEAUCRuntimeClass__PEAUCPrintPreviewState___Z(
            pView, previewDialog, pView, impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ(), state))
        return;
    impl__AfxMessageBox__YAHIII_Z(commandFailed, MB_OK, static_cast<UINT>(-1));
    ::operator delete(storage);
}
// Symbol: ?AFXSoundThreadProc@@YAXPEAX@Z
extern "C" void MS_ABI impl__AFXSoundThreadProc__YAXPEAX_Z(void* p0) {
    // The argument of the thread is the number of the sound.
    ::MessageBeep(static_cast<UINT>(reinterpret_cast<uintptr_t>(p0)));
}
// Symbol: ?AfxApplicationRecoveryWrapper@@YAKPEAX@Z
extern "C" unsigned long MS_ABI impl__AfxApplicationRecoveryWrapper__YAKPEAX_Z(void* p0) {
    auto* app = AfxGetApp();
    return app ? openmfc::detail::Virtual<55>(impl__ApplicationRecoveryCallback_CWinApp__UEAAKPEAX_Z)(app, p0) : 0;
}
// Symbol: ?AfxAutosaveTimerProc@@YAXPEAUHWND__@@I_KK@Z
extern "C" void MS_ABI impl__AfxAutosaveTimerProc__YAXPEAUHWND____I_KK_Z(HWND, UINT, UINT_PTR, DWORD) {
    namespace recovery = openmfc::detail::recovery;
    if (auto* handler = recovery::Current(AfxGetApp())) recovery::SetSaveOnIdle(handler, TRUE);
}
// Symbol: ?AfxCheckError@@YAXJ@Z
extern "C" void MS_ABI impl__AfxCheckError__YAXJ_Z(long p0) {
    const HRESULT hr = static_cast<HRESULT>(p0);
    if (FAILED(hr)) {
        if (hr == E_OUTOFMEMORY) {
            AfxThrowMemoryException();
        } else {
            AfxThrowOleException(static_cast<LONG>(hr));
        }
    }
}
// Symbol: ?AfxConnectionAdvise@@YAHPEAUIUnknown@@AEBU_GUID@@0HPEAK@Z
namespace {
IConnectionPoint* FindConnectionPoint(IUnknown* source, const GUID* iid) {
    IConnectionPointContainer* container = nullptr;
    if (!source || !iid || FAILED(source->QueryInterface(IID_IConnectionPointContainer,
                                                         reinterpret_cast<void**>(&container))) || !container)
        return nullptr;
    IConnectionPoint* point = nullptr;
    if (FAILED(container->FindConnectionPoint(*iid, &point))) point = nullptr;
    container->Release();
    return point;
}
}  // namespace
extern "C" int MS_ABI impl__AfxConnectionAdvise__YAHPEAUIUnknown__AEBU_GUID__0HPEAK_Z(
    IUnknown* pUnkSrc, const GUID* iid, IUnknown* pUnkSink, int bRefCount, unsigned long* pdwCookie) {
    if (!pUnkSink || !pdwCookie) return FALSE;
    IConnectionPoint* point = FindConnectionPoint(pUnkSrc, iid);
    if (!point) return FALSE;
    const bool connected = SUCCEEDED(point->Advise(pUnkSink, pdwCookie));
    point->Release();
    // The caller can ask that the connection does not keep the sink alive.
    if (connected && !bRefCount) pUnkSink->Release();
    return connected;
}
// Symbol: ?AfxConnectionUnadvise@@YAHPEAUIUnknown@@AEBU_GUID@@0HK@Z
extern "C" int MS_ABI impl__AfxConnectionUnadvise__YAHPEAUIUnknown__AEBU_GUID__0HK_Z(
    IUnknown* pUnkSrc, const GUID* iid, IUnknown* pUnkSink, int bRefCount, unsigned long dwCookie) {
    IConnectionPoint* point = FindConnectionPoint(pUnkSrc, iid);
    if (!point) return FALSE;
    // Gives back the reference that AfxConnectionAdvise has taken away.
    const bool addReference = !bRefCount && pUnkSink;
    if (addReference) pUnkSink->AddRef();
    const bool disconnected = SUCCEEDED(point->Unadvise(dwCookie));
    if (!disconnected && addReference) pUnkSink->Release();
    point->Release();
    return disconnected;
}
// Symbol: ?AfxCoreInitModule@@YAXXZ
extern "C" void MS_ABI impl__AfxCoreInitModule__YAXXZ() {
    // Makes the classes and resources of this library known to the calling DLL.
    // The library list of the module keeps the object.
    const auto self = reinterpret_cast<HINSTANCE>(&__ImageBase);
    (new CDynLinkLibrary(self, self))->m_bSystem = TRUE;
}
// Symbol: ?AfxCreateDC@@YAPEAUHDC__@@PEAX0@Z
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void* p0, void* p1) {
    HGLOBAL hDevNames = reinterpret_cast<HGLOBAL>(p0);
    HGLOBAL hDevMode = reinterpret_cast<HGLOBAL>(p1);
    if (hDevNames == nullptr) return nullptr;
    DEVNAMES* pDevNames = static_cast<DEVNAMES*>(::GlobalLock(hDevNames));
    if (pDevNames == nullptr) return nullptr;
    const wchar_t* base = reinterpret_cast<const wchar_t*>(pDevNames);
    const wchar_t* lpszDriver = base + pDevNames->wDriverOffset;
    const wchar_t* lpszDevice = base + pDevNames->wDeviceOffset;
    const wchar_t* lpszOutput = base + pDevNames->wOutputOffset;
    DEVMODEW* pDevMode = nullptr;
    if (hDevMode != nullptr) pDevMode = static_cast<DEVMODEW*>(::GlobalLock(hDevMode));
    HDC hdc = ::CreateDCW(lpszDriver, lpszDevice, lpszOutput, pDevMode);
    if (pDevMode != nullptr) ::GlobalUnlock(hDevMode);
    ::GlobalUnlock(hDevNames);
    return hdc;
}
// Symbol: ?AfxCriticalNewHandler@@YAH_K@Z
extern "C" int MS_ABI impl__AfxCriticalNewHandler__YAH_K_Z(unsigned __int64 p0) {
    (void)p0;
    AfxThrowMemoryException();
    return 0;
}
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(UINT, LPWSTR, UINT);
// Symbol: ?AfxCustomLogFont@@YAHIPEAUtagLOGFONTW@@@Z
extern "C" int MS_ABI impl__AfxCustomLogFont__YAHIPEAUtagLOGFONTW___Z(
    UINT resource, LOGFONTW* font) {
    if (!font) AfxThrowInvalidArgException();
    wchar_t text[256]{};
    if (!impl__AfxLoadString__YAHIPEA_WI_Z(resource, text, 256)) return FALSE;
    if (auto* split = wcschr(text, L'\n')) {
        *split++ = 0;
        font->lfHeight = ::MulDiv(_wtoi(split), openmfc::detail::GetAuxData().cyPixelsPerInch, 72);
    }
    wcsncpy_s(font->lfFaceName, text, _TRUNCATE);
    return TRUE;
}
// Symbol: ?AfxDelRegTreeHelper@@YAJPEAUHKEY__@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCAtlTransactionManager@3@@Z
extern "C" long MS_ABI impl__AfxDelRegTreeHelper__YAJPEAUHKEY____AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCAtlTransactionManager_3__Z(
    HKEY hParentKey, const CString* pstrKeyName, void* pTM) {
    (void)pTM;
    return pstrKeyName ? DeleteTree(hParentKey, *pstrKeyName) : ERROR_INVALID_PARAMETER;
}
// Symbol: ?AfxDeleteObject@@YAXPEAPEAX@Z
extern "C" void MS_ABI impl__AfxDeleteObject__YAXPEAPEAX_Z(void** p0) {
    if (p0 && *p0) {
        ::DeleteObject(reinterpret_cast<HGDIOBJ>(*p0));
        *p0 = nullptr;
    }
}
// Symbol: ?AfxDllCanUnloadNow@@YAJXZ
extern "C" long MS_ABI impl__AfxDllCanUnloadNow__YAJXZ() {
    return openmfc::detail::olecore::g_nOleLockCount ? S_FALSE : S_OK;
}
// Symbol: ?AfxDllGetClassObject@@YAJAEBU_GUID@@0PEAPEAX@Z
extern "C" long MS_ABI impl__AfxDllGetClassObject__YAJAEBU_GUID__0PEAPEAX_Z(const void* /*struct*/* p0, const void* /*struct*/* p1, void** p2) {
    if (!p2) return E_POINTER;
    *p2 = nullptr;
    if (!p0 || !p1) return E_INVALIDARG;
    const CLSID& clsid = *reinterpret_cast<const CLSID*>(p0);
    const IID& riid = *reinterpret_cast<const IID*>(p1);
    for (COleObjectFactory* pFactory : openmfc::detail::olecore::g_oleObjectFactories) {
        if (pFactory && IsEqualCLSID(pFactory->GetClassID(), clsid))
            return pFactory->m_xClassFactory.QueryInterface(riid, p2);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
}
// Symbol: ?AfxDoRegisterMFCControlClass@@YAXPEB_W0@Z
extern "C" void MS_ABI impl__AfxDoRegisterMFCControlClass__YAXPEB_W0_Z(const wchar_t* p0, const wchar_t* p1) {
    // A copy of a system window class under the name of a library control.
    if (!p0 || !*p0 || !p1 || !*p1) return;
    const HINSTANCE program = ::GetModuleHandleW(nullptr);
    WNDCLASSEXW window{sizeof(window)};
    if (::GetClassInfoExW(program, p0, &window)) return;
    window.cbSize = sizeof(window);
    if (!::GetClassInfoExW(program, p1, &window)) return;
    window.lpszClassName = p0;
    window.hInstance = program;
    ::RegisterClassExW(&window);
}
// Symbol: ?AfxDrawDitheredBitmap@@YAXPEAVCDC@@HHAEBVCBitmap@@KK@Z
extern "C" void MS_ABI impl__AfxDrawDitheredBitmap__YAXPEAVCDC__HHAEBVCBitmap__KK_Z(void* /*class*/* p0, int p1, int p2, const void* /*class*/* p3, unsigned long p4, unsigned long p5) {
    const auto* dc = reinterpret_cast<const CDC*>(p0);
    const auto* source = reinterpret_cast<const CBitmap*>(p3);
    if (!dc || !source) return;
    if (const MaskedPicture picture{dc->GetSafeHdc(), *source})
        picture.DrawDithered(dc->GetSafeHdc(), p1, p2, p4, p5);
}
// Symbol: ?AfxDrawGrayBitmap@@YAXPEAVCDC@@HHAEBVCBitmap@@K@Z
extern "C" void MS_ABI impl__AfxDrawGrayBitmap__YAXPEAVCDC__HHAEBVCBitmap__K_Z(void* /*class*/* p0, int p1, int p2, const void* /*class*/* p3, unsigned long p4) {
    const auto* dc = reinterpret_cast<const CDC*>(p0);
    const auto* source = reinterpret_cast<const CBitmap*>(p3);
    if (!dc || !source) return;
    if (const MaskedPicture picture{dc->GetSafeHdc(), *source})
        picture.DrawGray(dc->GetSafeHdc(), p1, p2, p4);
}
// Symbol: ?AfxEnableControlContainer@@YAXPEAVCOccManager@@@Z
extern "C" void MS_ABI impl__AfxEnableControlContainer__YAXPEAVCOccManager___Z(void* pOccManager) {
    g4_g_pOccManager = OpenMfcSetOccManager(static_cast<COccManager*>(pOccManager));
}
// Symbol: ?AfxEndDeferRegisterClass@@YAHJ@Z
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long requested) {
    auto* module = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
    DWORD pending = static_cast<DWORD>(requested) & ~module->m_fRegisteredClasses;
    if (!pending) return TRUE;
    DWORD registered = 0;
    WNDCLASSW wc{};
    wc.lpfnWndProc = ::DefWindowProcW;
    wc.hInstance = module->m_hCurrentInstanceHandle;
    wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
    auto add = [&](DWORD bit, LPCWSTR name, UINT style, int color, WORD icon = 0) {
        if (!(pending & bit)) return;
        wc.style = style;
        wc.lpszClassName = name;
        wc.hbrBackground = reinterpret_cast<HBRUSH>(INT_PTR(color));
        wc.hIcon = icon ? ::LoadIconW(wc.hInstance, MAKEINTRESOURCEW(icon)) : nullptr;
        if (icon && !wc.hIcon) wc.hIcon = ::LoadIconW(nullptr, IDI_APPLICATION);
        if (impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&wc)) registered |= bit;
    };
    constexpr UINT viewStyle = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    add(0x01, L"AfxWnd140u", viewStyle, 0);
    add(0x20, L"AfxOleControl140u", viewStyle | CS_PARENTDC, 0);
    add(0x02, L"AfxControlBar140u", 0, COLOR_BTNFACE + 1);
    add(0x04, L"AfxMDIFrame140u", CS_DBLCLKS, 0, 0x7a01);
    add(0x08, L"AfxFrameOrView140u", viewStyle, COLOR_WINDOW + 1, 0x7a02);

    // MFC's registration mask uses a different bit order from INITCOMMONCONTROLSEX.
    constexpr struct { DWORD flag, classes; } controls[] = {
        {0x10, ICC_WIN95_CLASSES}, {0x40, ICC_UPDOWN_CLASS}, {0x80, ICC_TREEVIEW_CLASSES},
        {0x100, ICC_TAB_CLASSES}, {0x200, ICC_PROGRESS_CLASS}, {0x400, ICC_LISTVIEW_CLASSES},
        {0x800, ICC_HOTKEY_CLASS}, {0x1000, ICC_BAR_CLASSES}, {0x2000, ICC_ANIMATE_CLASS},
        {0x4000, ICC_INTERNET_CLASSES}, {0x8000, ICC_COOL_CLASSES}, {0x10000, ICC_USEREX_CLASSES},
        {0x20000, ICC_DATE_CLASSES}, {0x40000, ICC_LINK_CLASS}, {0x80000, ICC_PAGESCROLLER_CLASS}
    };
    for (auto item : controls) {
        if (!(pending & item.flag)) continue;
        INITCOMMONCONTROLSEX init{sizeof(init), item.classes};
        if (::InitCommonControlsEx(&init)) registered |= item.flag;
    }
    module->m_fRegisteredClasses |= registered;
    if ((module->m_fRegisteredClasses & 0x3fc0) == 0x3fc0)
        module->m_fRegisteredClasses |= 0x10;
    return (module->m_fRegisteredClasses & pending) == pending;
}
// Symbol: ?AfxEnumMetaFileProc@@YAHPEAUHDC__@@PEAUtagHANDLETABLE@@PEAUtagMETARECORD@@H_J@Z
extern "C" int MS_ABI impl__AfxEnumMetaFileProc__YAHPEAUHDC____PEAUtagHANDLETABLE__PEAUtagMETARECORD__H_J_Z(void* /*struct*/* p0, void* /*struct*/* p1, void* /*struct*/* p2, int p3, __int64 p4) {
    (void)p4;
    ::PlayMetaFileRecord(reinterpret_cast<HDC>(p0), reinterpret_cast<LPHANDLETABLE>(p1),
                          reinterpret_cast<LPMETARECORD>(p2), static_cast<UINT>(p3));
    return 1;
}
// Symbol: ?AfxFindMessageEntry@@YAPEBUAFX_MSGMAP_ENTRY@@PEBU1@III@Z
extern "C" void* MS_ABI impl__AfxFindMessageEntry__YAPEBUAFX_MSGMAP_ENTRY__PEBU1_III_Z(const void* /*struct*/* p0, unsigned int p1, unsigned int p2, unsigned int p3) {
    const auto* entry = reinterpret_cast<const AFX_MSGMAP_ENTRY*>(p0);
    for (; entry && entry->nSig != AfxSig_end; ++entry) {
        if (entry->nMessage == p1 && entry->nCode == p2 && p3 >= entry->nID && p3 <= entry->nLastID)
            return const_cast<AFX_MSGMAP_ENTRY*>(entry);
    }
    return nullptr;
}
// Symbol: ?AfxGetClassIDFromString@@YAJPEB_WPEAU_GUID@@@Z
extern "C" long MS_ABI impl__AfxGetClassIDFromString__YAJPEB_WPEAU_GUID___Z(const wchar_t* p0, void* /*struct*/* p1) {
    if (!p0 || !p1) return E_INVALIDARG;
    auto* id = reinterpret_cast<CLSID*>(p1);
    return *p0 == L'{' ? ::CLSIDFromString(p0, id) : ::CLSIDFromProgID(p0, id);
}
// Symbol: ?AfxGetDitheredBitmap@@YAXAEBVCBitmap@@PEAV1@KK@Z
extern "C" void MS_ABI impl__AfxGetDitheredBitmap__YAXAEBVCBitmap__PEAV1_KK_Z(const void* /*class*/* p0, void* /*class*/* p1, unsigned long p2, unsigned long p3) {
    DrawIntoNewBitmap(reinterpret_cast<const CBitmap*>(p0), reinterpret_cast<CBitmap*>(p1),
        [=](const MaskedPicture& picture, HDC dc) { picture.DrawDithered(dc, 0, 0, p2, p3); });
}
// Symbol: ?AfxGetDlgItemStartFromHWND@@YAPEAUHWND__@@HPEAU1@@Z
extern "C" void* MS_ABI impl__AfxGetDlgItemStartFromHWND__YAPEAUHWND____HPEAU1__Z(int p0, void* /*struct*/* p1) {
    // Several controls can have the same number: search from this one on.
    HWND window = reinterpret_cast<HWND>(p1);
    while (window && ::GetDlgCtrlID(window) != p0) window = ::GetWindow(window, GW_HWNDNEXT);
    return window;
}
// Symbol: ?AfxGetGrayBitmap@@YAXAEBVCBitmap@@PEAV1@K@Z
extern "C" void MS_ABI impl__AfxGetGrayBitmap__YAXAEBVCBitmap__PEAV1_K_Z(const void* /*class*/* p0, void* /*class*/* p1, unsigned long p2) {
    DrawIntoNewBitmap(reinterpret_cast<const CBitmap*>(p0), reinterpret_cast<CBitmap*>(p1),
        [=](const MaskedPicture& picture, HDC dc) { picture.DrawGray(dc, 0, 0, p2); });
}
// Symbol: ?AfxGetInProcServer@@YAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__AfxGetInProcServer__YAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const wchar_t* classId, CString* path) {
    if (!classId || !path) return FALSE;
    RegistryKey server;
    if (!server.Open(HKEY_CLASSES_ROOT, CString(L"CLSID\\") + classId + L"\\InProcServer32", KEY_QUERY_VALUE))
        return FALSE;
    wchar_t text[MAX_PATH + 1]{};
    DWORD size = MAX_PATH * sizeof(wchar_t), type = 0;
    if (::RegQueryValueExW(server, nullptr, nullptr, &type, reinterpret_cast<BYTE*>(text), &size) != ERROR_SUCCESS ||
        (type != REG_SZ && type != REG_EXPAND_SZ))
        return FALSE;
    *path = text;
    return TRUE;
}
// Symbol: ?AfxGetInternetHandleType@@YAKPEAX@Z
extern "C" unsigned long MS_ABI impl__AfxGetInternetHandleType__YAKPEAX_Z(void* p0) {
    DWORD type = 0, size = sizeof(type);
    if (!p0 || !::InternetQueryOptionW(p0, INTERNET_OPTION_HANDLE_TYPE, &type, &size)) return unknownService;
    return type;
}
// Symbol: ?AfxGetModuleFileName@@YAXPEAUHINSTANCE__@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__AfxGetModuleFileName__YAXPEAUHINSTANCE____AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    HINSTANCE module, CString* name) {
    if (name) *name = ModulePath(module);
}
// Symbol: ?AfxGetModuleShortFileName@@YAXPEAUHINSTANCE__@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__AfxGetModuleShortFileName__YAXPEAUHINSTANCE____AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    HINSTANCE module, CString* name) {
    if (!name) return;
    *name = ModulePath(module);
    wchar_t shortName[MAX_PATH];
    const DWORD length = ::GetShortPathNameW(*name, shortName, MAX_PATH);
    if (length && length < MAX_PATH) *name = shortName;
}
// Symbol: ?AfxGetPerUserRegistration@@YAHXZ
extern "C" int MS_ABI impl__AfxGetPerUserRegistration__YAHXZ() {
    return perUserRegistration;
}
// Symbol: ?AfxGetPropSheetFont@@YAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAGH@Z
namespace {
// The font in the template with which the system creates property sheets.
struct PropertySheetFont {
    CString face;
    WORD size = 0;
    bool found = false;

    explicit PropertySheetFont(bool wizard) {
        constexpr WORD sheetTemplate = 1006, wizardTemplate = 1020;
        const HMODULE controls = ::GetModuleHandleW(L"comctl32.dll");
        if (!controls) return;
        const HRSRC resource = ::FindResourceW(
            controls, MAKEINTRESOURCEW(wizard ? wizardTemplate : sheetTemplate), RT_DIALOG);
        const HGLOBAL data = resource ? ::LoadResource(controls, resource) : nullptr;
        const auto* dialog = data ? static_cast<const DLGTEMPLATE*>(::LockResource(data)) : nullptr;
        found = dialog &&
            impl__GetFont_CDialogTemplate__SAHPEBUDLGTEMPLATE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAG_Z(
                dialog, &face, &size);
    }
};
}  // namespace
extern "C" int MS_ABI impl__AfxGetPropSheetFont__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAGH_Z(
    CString* pStrFace, WORD* pwSize, int bWizard) {
    // The first caller decides which template is read.
    static const PropertySheetFont font(bWizard != FALSE);
    if (font.found) {
        if (pStrFace) *pStrFace = font.face;
        if (pwSize) *pwSize = font.size;
    }
    return TRUE;
}
// Symbol: ?AfxGlobalsAddRef@@YAXXZ
extern "C" void MS_ABI impl__AfxGlobalsAddRef__YAXXZ() {
    ::InterlockedIncrement(&globalsReferences);
}
// Symbol: ?AfxGlobalsRelease@@YAXXZ
extern "C" void MS_ABI impl__ControlBarCleanUp__YAXXZ();
extern "C" void MS_ABI impl__AfxGlobalsRelease__YAXXZ() {
    if (::InterlockedDecrement(&globalsReferences) == 0) impl__ControlBarCleanUp__YAXXZ();
}
// Symbol: ?AfxHtmlHelp@@YAPEAUHWND__@@PEAU1@PEB_WI_K@Z
extern "C" void* MS_ABI impl__AfxHtmlHelp__YAPEAUHWND____PEAU1_PEB_WI_K_Z(void* /*struct*/* p0, const wchar_t* p1, unsigned int p2, unsigned __int64 p3) {
    using HtmlHelpFn = HWND(WINAPI*)(HWND, LPCWSTR, UINT, ULONG_PTR);
    static HtmlHelpFn s_pHtmlHelpW = nullptr;
    static bool s_tried = false;
    if (!s_tried) {
        s_tried = true;
        HMODULE hMod = ::GetModuleHandleW(L"hhctrl.ocx");
        if (!hMod) hMod = ::LoadLibraryW(L"hhctrl.ocx");
        if (hMod) {
            s_pHtmlHelpW = reinterpret_cast<HtmlHelpFn>(::GetProcAddress(hMod, "HtmlHelpW"));
        }
    }
    if (!s_pHtmlHelpW) return nullptr;
    HWND hWnd = reinterpret_cast<HWND>(p0);
    return reinterpret_cast<void*>(s_pHtmlHelpW(hWnd, p1, p2, static_cast<ULONG_PTR>(p3)));
}
// Symbol: ?AfxInitCurrentStateApp@@YAHXZ
extern "C" int MS_ABI impl__AfxInitCurrentStateApp__YAHXZ() {
    CWinApp* app = Module().m_pCurrentWinApp;
    if (!app || app->InitInstance()) return TRUE;
    app->ExitInstance();
    return FALSE;
}
// Symbol: ?AfxInitExtensionModule@@YAHAEAUAFX_EXTENSION_MODULE@@PEAUHINSTANCE__@@@Z
namespace {
// The classes of this library are in the list of the program too, after those
// that an extension DLL has just added.
bool IsLibraryClass(const CRuntimeClass* type) {
    HMODULE owner = nullptr;
    return ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                reinterpret_cast<const wchar_t*>(type), &owner) &&
        owner == reinterpret_cast<HMODULE>(&__ImageBase);
}
}  // namespace
extern "C" int MS_ABI impl__AfxInitExtensionModule__YAHAEAUAFX_EXTENSION_MODULE__PEAUHINSTANCE_____Z(void* /*struct*/* p0, void* /*struct*/* p1) {
    auto& extension = *reinterpret_cast<AFX_EXTENSION_MODULE*>(p0);
    if (extension.bInitialized) return TRUE;
    extension.bInitialized = TRUE;
    extension.hModule = extension.hResource = reinterpret_cast<HINSTANCE>(p1);

    // What the static objects of the DLL have registered moves over to it.
    auto& module = Module();
    CRuntimeClass* const first = module.m_classList.GetHead();
    CRuntimeClass* rest = first;
    if (first != module.m_pClassInit && !(first && IsLibraryClass(first))) {
        rest = module.m_pClassInit;
        if (!rest)
            for (rest = first; rest && !IsLibraryClass(rest); ) rest = rest->m_pNextClass;
    }
    extension.pFirstSharedClass = rest == first ? nullptr : first;
    module.m_classList.m_pHead = rest;

    COleObjectFactory* const factory = module.m_factoryList.GetHead();
    extension.pFirstSharedFactory = factory == module.m_pFactoryInit ? nullptr : factory;
    module.m_factoryList.m_pHead = module.m_pFactoryInit;
    return TRUE;
}
// Symbol: ?AfxInitNetworkAddressControl@@YAHXZ
extern "C" int MS_ABI impl__AfxInitNetworkAddressControl__YAHXZ() {
    auto& module = Module();
    if (!module.m_bInitNetworkAddressControlCalled) {
        module.m_bInitNetworkAddressControl = ::InitNetworkAddressControl();
        module.m_bInitNetworkAddressControlCalled = TRUE;
    }
    return module.m_bInitNetworkAddressControl;
}
// Symbol: ?AfxInitRichEdit2@@YAHXZ
extern "C" int MS_ABI impl__AfxInitRichEdit2__YAHXZ() {
    static bool s_tried = false;
    static HMODULE s_hMod = nullptr;
    if (!s_tried) {
        s_tried = true;
        s_hMod = ::LoadLibraryW(L"riched20.dll");
    }
    return s_hMod ? TRUE : FALSE;
}
// Symbol: ?AfxInitRichEdit5@@YAHXZ
extern "C" int MS_ABI impl__AfxInitRichEdit5__YAHXZ() {
    static bool s_tried = false;
    static HMODULE s_hMod = nullptr;
    if (!s_tried) {
        s_tried = true;
        s_hMod = ::LoadLibraryW(L"msftedit.dll");
    }
    return s_hMod ? TRUE : FALSE;
}
// Symbol: ?AfxInitRichEdit@@YAHXZ
extern "C" int MS_ABI impl__AfxInitRichEdit__YAHXZ() {
    static bool s_tried = false;
    static HMODULE s_hMod = nullptr;
    if (!s_tried) {
        s_tried = true;
        s_hMod = ::LoadLibraryW(L"riched32.dll");
    }
    return s_hMod ? TRUE : FALSE;
}
// Symbol: ?AfxInternetStatusCallback@@YAXPEAX_KK0K@Z
extern "C" void MS_ABI impl__AfxInternetStatusCallback__YAXPEAX_KK0K_Z(void* p0, unsigned __int64 p1, unsigned long p2, void* p3, unsigned long p4) {
    openmfc::detail::inetcore::WinInetStatusCallback(static_cast<HINTERNET>(p0), p1, p2, p3, p4);
}
// Symbol: ?AfxIsMFCToolBar@@YAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__AfxIsMFCToolBar__YAHPEAVCWnd___Z(void* /*class*/* p0) {
    const auto* window = reinterpret_cast<const CWnd*>(p0);
    if (!window) AfxThrowInvalidArgException();
    return window->IsKindOf(CMFCToolBar::GetThisClass());
}
// Symbol: ?AfxIsModuleDll@@YAHXZ
extern "C" int MS_ABI impl__AfxIsModuleDll__YAHXZ() {
    return Module().m_bDLL;
}
// Symbol: ?AfxLoadLangResourceDLL@@YAPEAUHINSTANCE__@@PEB_W0@Z
extern "C" void* MS_ABI impl__AfxLoadLangResourceDLL__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* p0, const wchar_t* p1) {
    (void)p1;
    return p0 ? ::LoadLibraryExW(p0, nullptr, LOAD_LIBRARY_AS_DATAFILE) : nullptr;
}
// Symbol: ?AfxLoadLangResourceDLL@@YAPEAUHINSTANCE__@@PEB_W@Z
extern "C" void* MS_ABI impl__AfxLoadLangResourceDLL__YAPEAUHINSTANCE____PEB_W_Z(const wchar_t* p0) {
    return p0 ? ::LoadLibraryExW(p0, nullptr, LOAD_LIBRARY_AS_DATAFILE) : nullptr;
}
// Symbol: ?AfxLoadString@@YAHIPEADI@Z
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEADI_Z(unsigned int nID, char* lpszBuf, unsigned int nMaxBuf) {
    return ::LoadStringA(AfxGetResourceHandle(), nID, lpszBuf, nMaxBuf);
}
// Symbol: ?AfxMergeMenus@@YAPEAUHMENU__@@PEAU1@0PEAJHH@Z
extern "C" HMENU MS_ABI impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(
    HMENU shared, HMENU source, LONG* widths, int group, BOOL mergeHelp) {
    // The shared menu has six groups. Container and server take turns; a
    // separator in the source menu ends one of its groups.
    constexpr int groups = 6, serverHelp = 5;
    const auto startOf = [&](int which) {
        int position = 0;
        for (int i = 0; i < which && i < groups; ++i) position += widths[i];
        return position;
    };
    HMENU containerHelp = nullptr;
    HMENU mergedHelp = nullptr;
    int position = startOf(groups);
    const auto enter = [&](int which) {
        group = which;
        if (which < groups) position = startOf(which);
        if (which == serverHelp && mergeHelp && widths[serverHelp] == 1)
            containerHelp = ::GetSubMenu(shared, position);
        if (which >= 0 && which < groups) widths[which] = 0;
    };

    enter(group);
    const int count = ::GetMenuItemCount(source);
    for (int i = 0; i < count; ++i) {
        const HMENU popup = ::GetSubMenu(source, i);
        const UINT state = ::GetMenuState(source, i, MF_BYPOSITION);
        if (!popup && (state & MF_SEPARATOR)) {
            enter(group + 2);
            continue;
        }
        wchar_t text[256]{};
        if (!::GetMenuStringW(source, i, text, static_cast<int>(std::size(text)), MF_BYPOSITION)) continue;

        if (popup && containerHelp && !mergedHelp) {
            // The help of the server becomes a part of the container's.
            CString title(Module().m_lpszCurrentAppName);
            title += L' ';
            title += text;
            ::AppendMenuW(containerHelp, MF_STRING | MF_POPUP, reinterpret_cast<UINT_PTR>(popup), title);
            mergedHelp = popup;
            continue;
        }
        if (popup && ::GetMenuItemCount(popup) == 0) continue;
        // The upper byte of the state of a popup is the number of its items.
        const UINT flags = MF_BYPOSITION | (popup ? (state & 0xff) | MF_POPUP : state);
        ::InsertMenuW(shared, position++, flags,
                      popup ? reinterpret_cast<UINT_PTR>(popup) : ::GetMenuItemID(source, i), text);
        if (group >= 0 && group < groups) ++widths[group];
    }
    if (mergedHelp) {
        // The common help menu counts as the container's.
        widths[serverHelp] = 0;
        ++widths[serverHelp - 1];
    }
    return mergedHelp;
}
// Symbol: ?AfxOleCanExitApp@@YAHXZ
extern "C" int MS_ABI impl__AfxOleCanExitApp__YAHXZ() {
    return impl__AfxOleCanExitApp();
}
// Symbol: ?AfxOleGetUserCtrl@@YAHXZ
extern "C" int MS_ABI impl__AfxOleGetUserCtrl__YAHXZ() {
    return impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bUserCtrl;
}
// Symbol: ?AfxOleInit@@YAHXZ
extern "C" int MS_ABI impl__AfxOleInit__YAHXZ() {
    return impl__AfxOleInit();
}
// Symbol: ?AfxOleInprocRegisterHelper@@YAHPEAUHKEY__@@0H@Z
extern "C" int MS_ABI impl__AfxOleInprocRegisterHelper__YAHPEAUHKEY____0H_Z(
    HKEY hkeyProgID, HKEY hkeyClassID, int nRegFlags) {
    const bool insertable = (nRegFlags & afxRegInsertable) != 0;
    if (insertable && (!hkeyProgID || !hkeyClassID)) return FALSE;
    if (const wchar_t* model = ThreadingModel(nRegFlags)) {
        // Programs need no threading model, so only DLLs report its absence.
        RegistryKey server;
        const bool written = hkeyClassID && server.Open(hkeyClassID, L"InprocServer32", KEY_SET_VALUE) &&
            server.Set(L"ThreadingModel", model);
        if (!written && Module().m_bDLL) return FALSE;
    }
    return !insertable || (RegistryKey(hkeyProgID, L"Insertable") && RegistryKey(hkeyClassID, L"Insertable"));
}
// Symbol: ?AfxOleLockApp@@YAXXZ
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ() {
    impl__AfxOleLockApp();
}
// Symbol: ?AfxOleLockControl@@YAHAEBU_GUID@@@Z
extern "C" int MS_ABI impl__AfxOleLockControl__YAHAEBU_GUID___Z(const void* /*struct*/* p0) {
    if (!p0) return FALSE;
    const auto& id = *reinterpret_cast<const CLSID*>(p0);
    IClassFactory* factory = nullptr;
    if (FAILED(::CoGetClassObject(id, CLSCTX_INPROC, nullptr, IID_IClassFactory,
                                  reinterpret_cast<void**>(&factory))) || !factory)
        return FALSE;
    if (FAILED(factory->LockServer(TRUE))) {
        factory->Release();
        return FALSE;
    }
    auto* lock = static_cast<COleControlLock*>(
        impl___0COleControlLock__QEAA_AEBU_GUID___Z(::operator new(sizeof(S_Colecontrollock)), &id));
    AsLock(lock)->m_pClassFactory = factory;
    Module().m_lockList.AddHead(lock);
    return TRUE;
}
// Symbol: ?AfxOleLockControl@@YAHPEB_W@Z
extern "C" int MS_ABI impl__AfxOleLockControl__YAHPEB_W_Z(const wchar_t* p0) {
    CLSID id;
    return SUCCEEDED(impl__AfxGetClassIDFromString__YAJPEB_WPEAU_GUID___Z(p0, reinterpret_cast<void**>(&id))) &&
        impl__AfxOleLockControl__YAHAEBU_GUID___Z(reinterpret_cast<const void**>(&id));
}
// Symbol: ?AfxOleOnReleaseAllObjects@@YAXXZ
extern "C" void MS_ABI impl__AfxOleOnReleaseAllObjects__YAXXZ() {
    // A server that the user has not taken over ends with its last object.
    if (Module().m_bUserCtrl) return;
    const CWinThread* thread = AfxGetThread();
    const CWnd* window = thread ? thread->m_pMainWnd : nullptr;
    if (window && ::IsWindow(window->m_hWnd)) ::PostMessageW(window->m_hWnd, WM_CLOSE, 0, 0);
}
// Symbol: ?AfxOleRegisterControlClass@@YAHPEAUHINSTANCE__@@AEBU_GUID@@PEB_WIIHK1GG@Z
extern "C" int MS_ABI impl__AfxOleRegisterControlClass__YAHPEAUHINSTANCE____AEBU_GUID__PEB_WIIHK1GG_Z(
    HINSTANCE hInstance, const GUID* pclsid, const wchar_t* pszProgID,
    unsigned int idTypeName, unsigned int idBitmap, int nRegFlags,
    unsigned long dwMiscStatus, const GUID* ptlid,
    unsigned short wVerMajor, unsigned short wVerMinor) {
    if (!pclsid || !ptlid) return FALSE;
    const CString id = ClassIdText(*pclsid);
    const CString path = ModulePath(hInstance);
    CString name = LoadText(idTypeName);
    if (name.IsEmpty()) name = id;
    CString bitmap, status, version;
    bitmap.Format(L"%s, %d", path.GetString(), static_cast<int>(idBitmap));
    status.Format(L"%d", static_cast<int>(dwMiscStatus));
    version.Format(L"%d.%d", wVerMajor, wVerMinor);

    const RegistryKey program(HKEY_CLASSES_ROOT, pszProgID ? pszProgID : L"(null)");
    if (!program || !program.Set(nullptr, name) || !program.SetSubKey(L"CLSID", id)) return FALSE;
    const RegistryKey control(HKEY_CLASSES_ROOT, CString(L"CLSID\\") + id);
    return control && control.Set(nullptr, name) &&
        control.SetSubKey(L"ProgID", pszProgID ? pszProgID : L"") &&
        control.SetSubKey(L"InprocServer32", path) &&
        control.SetSubKey(L"ToolboxBitmap32", bitmap) &&
        control.SetSubKey(L"MiscStatus", L"0") && control.SetSubKey(L"MiscStatus\\1", status) &&
        control.SetSubKey(L"Control", L"") &&
        control.SetSubKey(L"TypeLib", ClassIdText(*ptlid)) && control.SetSubKey(L"Version", version) &&
        impl__AfxOleInprocRegisterHelper__YAHPEAUHKEY____0H_Z(program, control, nRegFlags);
}
// Symbol: ?AfxOleRegisterHelper@@YAHPEBQEB_W0HHPEAUHKEY__@@@Z
extern "C" int MS_ABI impl__AfxOleRegisterHelper__YAHPEBQEB_W0HHPEAUHKEY_____Z(
    const wchar_t* const* rglpszRegister, const wchar_t* const* rglpszSymbols,
    int nSymbols, int bReplace, HKEY hkeyRoot) {
    if (!rglpszRegister) return TRUE;
    // Each entry is the name of a key, a null character and the value.
    const Symbols symbols{rglpszSymbols, nSymbols};
    for (; *rglpszRegister; ++rglpszRegister) {
        const wchar_t* const key = *rglpszRegister;
        const wchar_t* const value = key + std::wcslen(key) + 1;
        if (!WriteEntry(hkeyRoot, symbols.Expand(key), symbols.Expand(value), bReplace != FALSE)) return FALSE;
    }
    return TRUE;
}
// Symbol: ?AfxOleRegisterPropertyPageClass@@YAHPEAUHINSTANCE__@@AEBU_GUID@@I@Z
extern "C" int MS_ABI impl__AfxOleRegisterPropertyPageClass__YAHPEAUHINSTANCE____AEBU_GUID__IH_Z(void**, const void**, unsigned int, int);
extern "C" int MS_ABI impl__AfxOleRegisterPropertyPageClass__YAHPEAUHINSTANCE____AEBU_GUID__I_Z(void* /*struct*/* p0, const void* /*struct*/* p1, unsigned int p2) {
    return impl__AfxOleRegisterPropertyPageClass__YAHPEAUHINSTANCE____AEBU_GUID__IH_Z(p0, p1, p2, 0);
}
// Symbol: ?AfxOleRegisterPropertyPageClass@@YAHPEAUHINSTANCE__@@AEBU_GUID@@IH@Z
extern "C" int MS_ABI impl__AfxOleRegisterPropertyPageClass__YAHPEAUHINSTANCE____AEBU_GUID__IH_Z(void* /*struct*/* p0, const void* /*struct*/* p1, unsigned int p2, int p3) {
    if (!p1) return FALSE;
    const CString id = ClassIdText(*reinterpret_cast<const CLSID*>(p1));
    CString name = LoadText(p2);
    if (name.IsEmpty()) name = id;
    const RegistryKey page(HKEY_CLASSES_ROOT, CString(L"CLSID\\") + id);
    if (!page || !page.Set(nullptr, name)) return FALSE;
    const RegistryKey server(page, L"InprocServer32");
    if (!server || !server.Set(nullptr, ModulePath(reinterpret_cast<HINSTANCE>(p0)))) return FALSE;
    const wchar_t* const model = ThreadingModel(p3);
    return !model || server.Set(L"ThreadingModel", model);
}
// Symbol: ?AfxOleRegisterServerClass@@YAHAEBU_GUID@@PEB_W11W4OLE_APPTYPE@@PEAPEB_W3H11@Z
extern "C" int MS_ABI impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H11_Z(
    const GUID* pclsid, const wchar_t* lpszClassName, const wchar_t* lpszShortTypeName,
    const wchar_t* lpszLongTypeName, int nAppType, const wchar_t** rglpszRegister,
    const wchar_t** rglpszOverwrite, int nIconIndex,
    const wchar_t* lpszLocalFilterName, const wchar_t* lpszLocalFilterExt) {
    return RegisterServer(pclsid, lpszClassName, lpszShortTypeName, lpszLongTypeName, nAppType,
                          rglpszRegister, rglpszOverwrite, nIconIndex, lpszLocalFilterName, lpszLocalFilterExt);
}
// Symbol: ?AfxOleRegisterServerClass@@YAHAEBU_GUID@@PEB_W11W4OLE_APPTYPE@@PEAPEB_W3H1@Z
extern "C" int MS_ABI impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H1_Z(
    const GUID* pclsid, const wchar_t* lpszClassName, const wchar_t* lpszShortTypeName,
    const wchar_t* lpszLongTypeName, int nAppType, const wchar_t** rglpszRegister,
    const wchar_t** rglpszOverwrite, int nIconIndex,
    const wchar_t* lpszLocalFilterName) {
    return RegisterServer(pclsid, lpszClassName, lpszShortTypeName, lpszLongTypeName, nAppType,
                          rglpszRegister, rglpszOverwrite, nIconIndex, lpszLocalFilterName, nullptr);
}
// Symbol: ?AfxOleRegisterTypeLib@@YAHPEAUHINSTANCE__@@AEBU_GUID@@PEB_W2@Z
extern "C" int MS_ABI impl__AfxOleRegisterTypeLib__YAHPEAUHINSTANCE____AEBU_GUID__PEB_W2_Z(void* /*struct*/* p0, const void* /*struct*/* p1, const wchar_t* p2, const wchar_t* p3) {
    (void)p1; // clsid isn't needed to load/register the type library itself
    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(p0);
    wchar_t szPath[MAX_PATH] = {};
    if (!hInst || ::GetModuleFileNameW(hInst, szPath, MAX_PATH) == 0) return FALSE;
    if (p2 && p2[0]) {
        std::wcsncat(szPath, p2, MAX_PATH - std::wcslen(szPath) - 1);
    }
    ITypeLib* pTypeLib = nullptr;
    HRESULT hr = ::LoadTypeLibEx(szPath, REGKIND_NONE, &pTypeLib);
    if (FAILED(hr) || !pTypeLib) return FALSE;
    hr = ::RegisterTypeLib(pTypeLib, szPath, p3);
    pTypeLib->Release();
    return SUCCEEDED(hr) ? TRUE : FALSE;
}
// Symbol: ?AfxOleSetEditMenu@@YAXPEAVCOleClientItem@@PEAVCMenu@@IIII@Z
extern "C" void MS_ABI impl__AfxOleSetEditMenu__YAXPEAVCOleClientItem__PEAVCMenu__IIII_Z(void* /*class*/* p0, void* /*class*/* p1, unsigned int p2, unsigned int p3, unsigned int p4, unsigned int p5) {
    impl__AfxOleSetEditMenu(reinterpret_cast<COleClientItem*>(p0), reinterpret_cast<CMenu*>(p1), p2, p3, p4, p5);
}
// Symbol: ?AfxOleSetUserCtrl@@YAXH@Z
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int p0) {
    Module().m_bUserCtrl = p0;
}
// Symbol: ?AfxOleTerm@@YAXH@Z
extern "C" void MS_ABI impl__AfxOleTerm__YAXH_Z(int p0) {
    impl__AfxOleTerm(p0);
}
// Symbol: ?AfxOleTermOrFreeLib@@YAXHH@Z
extern "C" void MS_ABI impl__AfxOleTermOrFreeLib__YAXHH_Z(int p0, int p1) {
    if (p0) impl__AfxOleTerm(p1);
    else ::CoFreeUnusedLibraries();
}
// Symbol: ?AfxOleUnlockAllControls@@YAXXZ
extern "C" void MS_ABI impl__AfxOleUnlockAllControls__YAXXZ() {
    while (COleControlLock* lock = Module().m_lockList.GetHead()) ReleaseLock(lock);
}
// Symbol: ?AfxOleUnlockApp@@YAXXZ
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ() {
    impl__AfxOleUnlockApp();
}
// Symbol: ?AfxOleUnlockControl@@YAHAEBU_GUID@@@Z
extern "C" int MS_ABI impl__AfxOleUnlockControl__YAHAEBU_GUID___Z(const void* /*struct*/* p0) {
    if (!p0) return FALSE;
    const auto& id = *reinterpret_cast<const CLSID*>(p0);
    // One call undoes all locks of the class.
    auto& locks = Module().m_lockList;
    BOOL released = FALSE;
    for (COleControlLock* lock = locks.GetHead(); lock; ) {
        COleControlLock* const next = locks.GetNext(lock);
        if (IsEqualCLSID(AsLock(lock)->m_clsid, id)) {
            ReleaseLock(lock);
            released = TRUE;
        }
        lock = next;
    }
    return released;
}
// Symbol: ?AfxOleUnlockControl@@YAHPEB_W@Z
extern "C" int MS_ABI impl__AfxOleUnlockControl__YAHPEB_W_Z(const wchar_t* p0) {
    CLSID id;
    return SUCCEEDED(impl__AfxGetClassIDFromString__YAJPEB_WPEAU_GUID___Z(p0, reinterpret_cast<void**>(&id))) &&
        impl__AfxOleUnlockControl__YAHAEBU_GUID___Z(reinterpret_cast<const void**>(&id));
}
// Symbol: ?AfxOleUnregisterClass@@YAHAEBU_GUID@@PEB_W@Z
extern "C" int MS_ABI impl__AfxOleUnregisterClass__YAHAEBU_GUID__PEB_W_Z(const void* /*struct*/* p0, const wchar_t* p1) {
    if (!p0) return FALSE;
    const bool classDeleted =
        DeleteClassTree(CString(L"CLSID\\") + ClassIdText(*reinterpret_cast<const CLSID*>(p0)));
    const bool programDeleted = !p1 || !*p1 || DeleteClassTree(p1);
    return classDeleted && programDeleted;
}
// Symbol: ?AfxOleUnregisterHelper@@YAHPEBQEB_W0HPEAUHKEY__@@@Z
extern "C" int MS_ABI impl__AfxOleUnregisterHelper__YAHPEBQEB_W0HPEAUHKEY_____Z(
    const wchar_t* const* rglpszRegister, const wchar_t* const* rglpszSymbols,
    int nSymbols, HKEY hkeyRoot) {
    // The keys are those of HKEY_CLASSES_ROOT, whatever the caller passes.
    (void)hkeyRoot;
    if (!rglpszRegister) return TRUE;
    const Symbols symbols{rglpszSymbols, nSymbols};
    for (; *rglpszRegister; ++rglpszRegister) DeleteKeyAndEmptyParents(symbols.Expand(*rglpszRegister));
    return TRUE;
}
// Symbol: ?AfxOleUnregisterServerClass@@YAHAEBU_GUID@@PEB_W11W4OLE_APPTYPE@@PEAPEB_W3@Z
extern "C" int MS_ABI impl__AfxOleUnregisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3_Z(
    const GUID* pclsid, const wchar_t* lpszClassName, const wchar_t* lpszShortTypeName,
    const wchar_t* lpszLongTypeName, int nAppType, const wchar_t** rglpszRegister,
    const wchar_t** rglpszOverwrite) {
    if (!pclsid || !IsServerKind(nAppType)) return FALSE;
    const CString id = ClassIdText(*pclsid);
    const CString path = CString(L"\"") + ModulePath(Module().m_hCurrentInstanceHandle) + L"\"";
    const wchar_t* const list[] = {id, lpszClassName, path, lpszShortTypeName, lpszLongTypeName,
                                   Module().m_lpszCurrentAppName};
    const Symbols symbols{list, static_cast<int>(std::size(list))};
    const auto remove = [&](const wchar_t* const* table, bool replace) {
        if (table) {
            impl__AfxOleUnregisterHelper__YAHPEBQEB_W0HPEAUHKEY_____Z(table, list, symbols.count, HKEY_CLASSES_ROOT);
            return;
        }
        ForEachServerEntry(nAppType, replace, [&](const ServerEntry& entry) {
            DeleteKeyAndEmptyParents(symbols.Expand(entry.key));
            return true;
        });
    };
    remove(rglpszRegister, false);
    remove(rglpszOverwrite, true);
    return TRUE;
}
// Symbol: ?AfxOleUnregisterTypeLib@@YAHAEBU_GUID@@GGK@Z
extern "C" int MS_ABI impl__AfxOleUnregisterTypeLib__YAHAEBU_GUID__GGK_Z(const void* /*struct*/* p0, unsigned short p1, unsigned short p2, unsigned long p3) {
    if (!p0) return FALSE;
    const GUID& libid = *reinterpret_cast<const GUID*>(p0);
#ifdef _WIN64
    HRESULT hr = ::UnRegisterTypeLib(libid, p1, p2, static_cast<LCID>(p3), SYS_WIN64);
#else
    HRESULT hr = ::UnRegisterTypeLib(libid, p1, p2, static_cast<LCID>(p3), SYS_WIN32);
#endif
    return SUCCEEDED(hr) ? TRUE : FALSE;
}
// Symbol: ?AfxParseURL@@YAHPEB_WAEAKAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@2AEAG@Z
extern "C" int MS_ABI impl__AfxParseURL__YAHPEB_WAEAKAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__2AEAG_Z(
    const wchar_t* url, unsigned long* service, CString* server, CString* object, unsigned short* port) {
    return SplitUrl(url, *service, *port, 0, {server, INTERNET_MAX_URL_LENGTH}, {object, INTERNET_MAX_URL_LENGTH},
                    {}, {});
}
// Symbol: ?AfxParseURLEx@@YAHPEB_WAEAKAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@2AEAG22K@Z
extern "C" int MS_ABI impl__AfxParseURLEx__YAHPEB_WAEAKAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__2AEAG22K_Z(
    const wchar_t* url, unsigned long* service, CString* server, CString* object, unsigned short* port,
    CString* user, CString* password, unsigned long flags) {
    return SplitUrl(url, *service, *port, flags, {server, INTERNET_MAX_HOST_NAME_LENGTH},
                    {object, INTERNET_MAX_PATH_LENGTH}, {user, INTERNET_MAX_USER_NAME_LENGTH},
                    {password, INTERNET_MAX_PASSWORD_LENGTH});
}
// Symbol: ?AfxPropPageCallback@@YAIPEAUHWND__@@IPEAU_PROPSHEETPAGEW@@@Z
extern "C" UINT CALLBACK impl__AfxPropPageCallback__YAIPEAUHWND____IPEAU_PROPSHEETPAGEW___Z(
    HWND, UINT message, PROPSHEETPAGEW* page) {
    // The page object is attached to the window that is created next.
    if (message == PSPCB_CREATE) {
        impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(reinterpret_cast<CWnd*>(page->lParam));
        return TRUE;
    }
    if (message == PSPCB_RELEASE) impl__AfxUnhookWindowCreate__YAHXZ();
    return 0;
}
// Symbol: ?AfxPropSheetCallback@@YAHPEAUHWND__@@I_J@Z
extern "C" int MS_ABI impl__AfxPropSheetCallback__YAHPEAUHWND____I_J_Z(HWND hWnd, UINT message, LPARAM lParam) {
    (void)hWnd;
    if (message != PSCB_PRECREATE || !lParam) return FALSE;
    // CPropertySheet::Create leaves the styles for the sheet in the thread state.
    // The font items follow the template only if its own style says so.
    const auto* thread = AfxGetThreadState();
    auto* dialog = reinterpret_cast<DLGTEMPLATE*>(lParam);
    dialog->style = (thread->m_dwPropStyle & ~static_cast<DWORD>(DS_SETFONT)) | (dialog->style & DS_SETFONT);
    dialog->dwExtendedStyle = thread->m_dwPropExStyle;
    return TRUE;
}
// Symbol: ?AfxRegCreateKey@@YAJPEAUHKEY__@@PEB_WPEAPEAU1@PEAVCAtlTransactionManager@ATL@@@Z
extern "C" long MS_ABI impl__AfxRegCreateKey__YAJPEAUHKEY____PEB_WPEAPEAU1_PEAVCAtlTransactionManager_ATL___Z(
    HKEY hKey, const wchar_t* lpszSubKey, HKEY* phkResult, void* pTransaction) {
    (void)pTransaction;
    const KeyPath key(hKey, lpszSubKey);
    return ::RegCreateKeyW(key.root, key.path, phkResult);
}
// Symbol: ?AfxRegDeleteKey@@YAJPEAUHKEY__@@PEB_WPEAVCAtlTransactionManager@ATL@@@Z
extern "C" long MS_ABI impl__AfxRegDeleteKey__YAJPEAUHKEY____PEB_WPEAVCAtlTransactionManager_ATL___Z(
    HKEY hKey, const wchar_t* lpszSubKey, void* pTransaction) {
    (void)pTransaction;
    const KeyPath key(hKey, lpszSubKey);
    return ::RegDeleteKeyW(key.root, key.path);
}
// Symbol: ?AfxRegOpenKey@@YAJPEAUHKEY__@@PEB_WPEAPEAU1@PEAVCAtlTransactionManager@ATL@@@Z
extern "C" long MS_ABI impl__AfxRegOpenKey__YAJPEAUHKEY____PEB_WPEAPEAU1_PEAVCAtlTransactionManager_ATL___Z(
    HKEY hKey, const wchar_t* lpszSubKey, HKEY* phkResult, void* pTransaction) {
    (void)pTransaction;
    const KeyPath key(hKey, lpszSubKey);
    return ::RegOpenKeyW(key.root, key.path, phkResult);
}
// Symbol: ?AfxRegOpenKeyEx@@YAJPEAUHKEY__@@PEB_WKKPEAPEAU1@PEAVCAtlTransactionManager@ATL@@@Z
extern "C" long MS_ABI impl__AfxRegOpenKeyEx__YAJPEAUHKEY____PEB_WKKPEAPEAU1_PEAVCAtlTransactionManager_ATL___Z(
    HKEY hKey, const wchar_t* lpszSubKey, unsigned long ulOptions, unsigned long samDesired,
    HKEY* phkResult, void* pTransaction) {
    (void)pTransaction;
    const KeyPath key(hKey, lpszSubKey);
    return ::RegOpenKeyExW(key.root, key.path, ulOptions, samDesired, phkResult);
}
// Symbol: ?AfxRegQueryValue@@YAJPEAUHKEY__@@PEB_WPEA_WPEAJ@Z
extern "C" long MS_ABI impl__AfxRegQueryValue__YAJPEAUHKEY____PEB_WPEA_WPEAJ_Z(
    HKEY hKey, const wchar_t* lpszSubKey, wchar_t* lpszValue, long* plValueLength) {
    const KeyPath key(hKey, lpszSubKey);
    return ::RegQueryValueW(key.root, key.path, lpszValue, plValueLength);
}
// Symbol: ?AfxRegSetValue@@YAJPEAUHKEY__@@PEB_WK1K@Z
extern "C" long MS_ABI impl__AfxRegSetValue__YAJPEAUHKEY____PEB_WK1K_Z(
    HKEY hKey, const wchar_t* lpszSubKey, unsigned long dwType, const wchar_t* lpszValue, unsigned long cbValue) {
    const KeyPath key(hKey, lpszSubKey);
    return ::RegSetValueW(key.root, key.path, dwType, lpszValue, cbValue);
}
// Symbol: ?AfxRegisterMFCCtrlClasses@@YAXXZ
extern "C" void MS_ABI impl__AfxRegisterMFCCtrlClasses__YAXXZ() {
    // Names for dialog templates, with the system control each one builds on.
    constexpr const wchar_t* controls[][2] = {
        {L"MFCButton", WC_BUTTONW}, {L"MFCColorButton", WC_BUTTONW}, {L"MFCLink", WC_BUTTONW},
        {L"MFCMenuButton", WC_BUTTONW}, {L"MFCEditBrowse", WC_EDITW}, {L"MFCMaskedEdit", WC_EDITW},
        {L"MFCFontComboBox", WC_COMBOBOXW}, {L"MFCPropertyGrid", WC_STATICW}, {L"MFCVSListBox", WC_STATICW},
        {L"MFCShellList", WC_LISTVIEWW}, {L"MFCShellTree", WC_TREEVIEWW}
    };
    for (const auto& control : controls)
        impl__AfxDoRegisterMFCControlClass__YAXPEB_W0_Z(control[0], control[1]);
}
// Symbol: ?AfxRegisterPreviewHandler@@YAHPEB_W00@Z
namespace {
constexpr const wchar_t* previewHandlers = L"Software\\Microsoft\\Windows\\CurrentVersion\\PreviewHandlers";

bool RegisterShellExtension(const wchar_t* extension, const wchar_t* interfaceId, const wchar_t* classId) {
    // The shell knows handlers for all users only.
    return ::RegSetValueW(HKEY_CLASSES_ROOT, CString(extension) + L"\\ShellEx\\" + interfaceId, REG_SZ,
                          classId, TextBytes(classId)) == ERROR_SUCCESS;
}
}  // namespace
extern "C" int MS_ABI impl__AfxRegisterPreviewHandler__YAHPEB_W00_Z(const wchar_t* p0, const wchar_t* p1, const wchar_t* p2) {
    if (!p0 || !p1 || !p2) return FALSE;
    const RegistryKey list(HKEY_LOCAL_MACHINE, previewHandlers);
    return list && list.Set(p0, CString(p1) + L" Preview Handler") &&
        RegisterShellExtension(p2, L"{8895b1c6-b41f-4c1c-a562-0d564250836f}", p0);
}
extern "C" int MS_ABI impl__AfxRegisterSiteFactory__YAHPEAVIControlSiteFactory___Z(void* pFactory) {
    return openmfc::detail::ControlSiteFactories().RegisterSiteFactory(
        static_cast<IControlSiteFactory*>(pFactory));
}
// Symbol: ?AfxRegisterThumbnailHandler@@YAHPEB_W0K@Z
extern "C" int MS_ABI impl__AfxRegisterThumbnailHandler__YAHPEB_W0K_Z(const wchar_t* p0, const wchar_t* p1, unsigned long p2) {
    if (!p0 || !p1 || !RegisterShellExtension(p1, L"{E357FCCD-A995-4576-B01F-234630154E96}", p0)) return FALSE;
    const DWORD treatment = p2;   // how the shell decorates the thumbnail
    return ::RegSetKeyValueW(HKEY_CLASSES_ROOT, p1, L"Treatment", REG_DWORD, &treatment, sizeof(treatment)) ==
        ERROR_SUCCESS;
}
// Symbol: ?AfxRepositionWindow@@YAXPEAUAFX_SIZEPARENTPARAMS@@PEAUHWND__@@PEBUtagRECT@@@Z
extern "C" void MS_ABI impl__AfxRepositionWindow__YAXPEAUAFX_SIZEPARENTPARAMS__PEAUHWND____PEBUtagRECT___Z(
    void* p0, HWND hWnd, const RECT* lpRect) {
    auto* layout = static_cast<AFX_SIZEPARENTPARAMS*>(p0);
    if (!lpRect || (layout && !layout->hDWP)) return;   // a layout without a list only measures

    RECT current{};
    ::GetWindowRect(hWnd, &current);
    if (const HWND parent = ::GetParent(hWnd)) {
        ::ScreenToClient(parent, reinterpret_cast<POINT*>(&current.left));
        ::ScreenToClient(parent, reinterpret_cast<POINT*>(&current.right));
    }
    if (::EqualRect(&current, lpRect)) return;

    constexpr UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
    const int width = lpRect->right - lpRect->left, height = lpRect->bottom - lpRect->top;
    if (layout)
        layout->hDWP = ::DeferWindowPos(layout->hDWP, hWnd, nullptr, lpRect->left, lpRect->top, width, height, flags);
    else
        ::SetWindowPos(hWnd, nullptr, lpRect->left, lpRect->top, width, height, flags);
}
// Symbol: ?AfxResolveShortcut@@YAHPEAVCWnd@@PEB_WPEA_WH@Z
namespace {
// The shell library creates the object itself, so the caller needs no COM.
IShellLinkW* CreateShellLink() {
    using GetClassObject = HRESULT (WINAPI*)(REFCLSID, REFIID, void**);
    const HMODULE shell = ::GetModuleHandleW(L"shell32.dll");
    const auto getClassObject = shell
        ? reinterpret_cast<GetClassObject>(::GetProcAddress(shell, "DllGetClassObject")) : nullptr;
    IClassFactory* factory = nullptr;
    if (!getClassObject || FAILED(getClassObject(CLSID_ShellLink, IID_IClassFactory,
                                                 reinterpret_cast<void**>(&factory))) || !factory)
        return nullptr;
    IShellLinkW* link = nullptr;
    if (FAILED(factory->CreateInstance(nullptr, IID_IShellLinkW, reinterpret_cast<void**>(&link)))) link = nullptr;
    factory->Release();
    return link;
}
}  // namespace
extern "C" int MS_ABI impl__AfxResolveShortcut__YAHPEAVCWnd__PEB_WPEA_WH_Z(void* /*class*/* p0, const wchar_t* p1, wchar_t* p2, int p3) {
    if (!p2) return FALSE;
    *p2 = L'\0';
    const auto* window = reinterpret_cast<const CWnd*>(p0);
    if (!window || !p1) return FALSE;
    SHFILEINFOW info{};
    if (!::SHGetFileInfoW(p1, 0, &info, sizeof(info), SHGFI_ATTRIBUTES) || !(info.dwAttributes & SFGAO_LINK))
        return FALSE;

    IShellLinkW* link = CreateShellLink();
    if (!link) return FALSE;
    bool resolved = false;
    IPersistFile* file = nullptr;
    if (SUCCEEDED(link->QueryInterface(IID_IPersistFile, reinterpret_cast<void**>(&file))) && file) {
        if (SUCCEEDED(file->Load(p1, STGM_READ)) && SUCCEEDED(link->Resolve(window->m_hWnd, SLR_ANY_MATCH))) {
            link->GetPath(p2, p3, nullptr, 0);
            resolved = true;
        }
        file->Release();
    }
    link->Release();
    return resolved;
}
// Symbol: ?AfxSafeArrayInit@@YAXPEAVCOleSafeArray@@@Z
extern "C" void MS_ABI impl__AfxSafeArrayInit__YAXPEAVCOleSafeArray___Z(void* /*class*/* p0) {
    if (p0) std::memset(p0, 0, sizeof(COleSafeArray));
}
// Symbol: ?AfxSetPerUserRegistration@@YAXH@Z
extern "C" void MS_ABI impl__AfxSetPerUserRegistration__YAXH_Z(int p0) {
    perUserRegistration = p0;
}
// Symbol: ?AfxStringFromCLSID@@YA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBU_GUID@@@Z
extern "C" CString* MS_ABI impl__AfxStringFromCLSID__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBU_GUID___Z(
    CString* pRet, const GUID* pclsid) {
    return ::new (pRet) CString(pclsid ? ClassIdText(*pclsid) : CString());
}
// Symbol: ?AfxTermExtensionModule@@YAXAEAUAFX_EXTENSION_MODULE@@H@Z
extern "C" void MS_ABI impl__AfxTermExtensionModule__YAXAEAUAFX_EXTENSION_MODULE__H_Z(void* /*struct*/* p0, int p1) {
    const auto& extension = *reinterpret_cast<const AFX_EXTENSION_MODULE*>(p0);
    if (!extension.bInitialized) return;
    auto& libraries = Module().m_libraryList;
    for (CDynLinkLibrary* library = libraries.GetHead(); library; ) {
        CDynLinkLibrary* const next = library->m_pNextDLL;
        // The entry for this library itself is a static object.
        if (!library->m_bSystem && (p1 || library->m_hModule == extension.hModule)) delete library;
        library = next;
    }
}
// Symbol: ?AfxUnRegisterPreviewHandler@@YAHPEB_W@Z
extern "C" int MS_ABI impl__AfxUnRegisterPreviewHandler__YAHPEB_W_Z(const wchar_t* p0) {
    if (!p0) return FALSE;
    const LONG result = ::RegDeleteKeyValueW(HKEY_LOCAL_MACHINE, previewHandlers, p0);
    return result == ERROR_SUCCESS || result == ERROR_FILE_NOT_FOUND;
}
// Symbol: ?AfxUnmergeMenus@@YAXPEAUHMENU__@@00@Z
namespace {
int PositionOfPopup(HMENU menu, HMENU popup) {
    const int count = ::GetMenuItemCount(menu);
    for (int i = 0; i < count; ++i)
        if (::GetSubMenu(menu, i) == popup) return i;
    return -1;
}
}  // namespace
extern "C" void MS_ABI impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(HMENU shared, HMENU source, HMENU mergedHelp) {
    for (int i = ::GetMenuItemCount(shared) - 1; i >= 0; --i) {
        const HMENU popup = ::GetSubMenu(shared, i);
        if (!popup) continue;
        if (mergedHelp) {
            // The help menu of the container is the last one that can hold it.
            // The menus of the server are to the left.
            const int help = PositionOfPopup(popup, mergedHelp);
            if (help < 0) continue;
            ::RemoveMenu(popup, help, MF_BYPOSITION);
            mergedHelp = nullptr;
        } else if (PositionOfPopup(source, popup) >= 0) {
            ::RemoveMenu(shared, i, MF_BYPOSITION);
        }
    }
}
extern "C" int MS_ABI impl__AfxUnregisterSiteFactory__YAHPEAVIControlSiteFactory___Z(void* pFactory) {
    return openmfc::detail::ControlSiteFactories().UnregisterSiteFactory(
        static_cast<IControlSiteFactory*>(pFactory));
}
// Symbol: ?AfxUnregisterWndClasses@@YAXXZ
extern "C" void MS_ABI impl__AfxUnregisterWndClasses__YAXXZ() {
    // AfxRegisterClass notes the classes of a DLL, one name in a line. Those of
    // a program go with the process.
    auto& module = Module();
    const CString names = module.m_strUnregisterList;
    for (int start = 0; start < names.GetLength(); ) {
        int end = names.Find(L'\n', start);
        if (end < 0) end = names.GetLength();
        ::UnregisterClassW(names.Mid(start, end - start), module.m_hCurrentInstanceHandle);
        start = end + 1;
    }
    module.m_strUnregisterList.Empty();
}
// Symbol: ?AfxVerifyLicFile@@YAHPEAUHINSTANCE__@@PEB_W1I@Z
extern "C" int MS_ABI impl__AfxVerifyLicFile__YAHPEAUHINSTANCE____PEB_W1I_Z(void* /*struct*/* p0, const wchar_t* p1, const wchar_t* p2, unsigned int p3) {
    // The file next to the module has to begin with the text of the license.
    if (!p1 || !p2) return FALSE;
    CString path = ModulePath(reinterpret_cast<HINSTANCE>(p0));
    path = path.Left(path.ReverseFind(L'\\') + 1) + p1;
    const HANDLE file = ::CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                      FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return FALSE;

    const std::string expected = [&] {
        std::string text(::WideCharToMultiByte(CP_ACP, 0, p2, -1, nullptr, 0, nullptr, nullptr), '\0');
        ::WideCharToMultiByte(CP_ACP, 0, p2, -1, text.data(), static_cast<int>(text.size()), nullptr, nullptr);
        text.pop_back();
        return text;
    }();
    std::string actual(expected.size(), '\0');
    DWORD read = 0;
    const BOOL ok = expected.empty() ||
        ::ReadFile(file, actual.data(), static_cast<DWORD>(actual.size()), &read, nullptr);
    ::CloseHandle(file);
    const bool wholeText = p3 == static_cast<UINT>(-1) || p3 == std::wcslen(p2);
    return ok && wholeText && read == expected.size() && actual == expected;
}
// Symbol: ?AfxWinTerm@@YAXXZ
extern "C" void MS_ABI impl__AfxWinTerm__YAXXZ() {
    impl__AfxTermThread__YAXPEAUHINSTANCE_____Z(nullptr);
    impl__AfxUnregisterWndClasses__YAXXZ();
}
// Symbol: ?AfxWndProcDllOle@@YA_JPEAUHWND__@@I_K_J@Z
extern "C" __int64 MS_ABI impl__AfxWndProcDllOle__YA_JPEAUHWND____I_K_J_Z(void* /*struct*/* p0, unsigned int p1, unsigned __int64 p2, __int64 p3) {
    return static_cast<__int64>(AfxWndProc(reinterpret_cast<HWND>(p0), p1, static_cast<WPARAM>(p2), static_cast<LPARAM>(p3)));
}
// Symbol: ?ChWindowFromPoint@@YAPEAUHWND__@@PEAU1@UtagPOINT@@@Z
extern "C" void* MS_ABI impl__ChWindowFromPoint__YAPEAUHWND____PEAU1_UtagPOINT___Z(void* /*struct*/* p0, POINT p1) {
    const HWND window = reinterpret_cast<HWND>(p0);
    if (!window) AfxThrowInvalidArgException();
    // The topmost visible child at the point, disabled ones included.
    ::ClientToScreen(window, &p1);
    for (HWND child = ::GetWindow(window, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        RECT area;
        if ((::GetWindowLongPtrW(child, GWL_STYLE) & WS_VISIBLE) && ::GetWindowRect(child, &area) &&
            ::PtInRect(&area, p1))
            return child;
    }
    return nullptr;
}
// Symbol: ?ControlBarCleanUp@@YAXXZ
extern "C" void MS_ABI impl__ControlBarCleanUp__YAXXZ() {
    impl__CleanUp_CMFCToolBarImages__SAXXZ();
    impl__DestroyInstance_CMFCVisualManager__SAXH_Z(TRUE);
    impl__CleanUp_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
}
// Symbol: ?GetCommCtrlVersion@@YAJPEAK0@Z
extern "C" long MS_ABI impl__GetCommCtrlVersion__YAJPEAK0_Z(unsigned long* p0, unsigned long* p1) {
    if (!p0 || !p1) return E_INVALIDARG;
    const HMODULE controls = ::LoadLibraryW(L"comctl32.dll");
    if (!controls) return E_FAIL;
    HRESULT result = E_FAIL;
    if (const auto getVersion = reinterpret_cast<DLLGETVERSIONPROC>(::GetProcAddress(controls, "DllGetVersion"))) {
        DLLVERSIONINFO version{sizeof(version)};
        result = getVersion(&version);
        if (SUCCEEDED(result)) {
            *p0 = version.dwMajorVersion;
            *p1 = version.dwMinorVersion;
        }
    }
    ::FreeLibrary(controls);
    return result;
}
// Symbol: ?IsHelpKey@@YAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsHelpKey__YAHPEAUtagMSG___Z(void* /*struct*/* p0) {
    const auto* message = reinterpret_cast<const MSG*>(p0);
    if (!message || message->message != WM_KEYDOWN || message->wParam != VK_F1) return FALSE;
    if (HIWORD(message->lParam) & KF_REPEAT) return FALSE;
    for (const int key : {VK_SHIFT, VK_CONTROL, VK_MENU})
        if (::GetKeyState(key) < 0) return FALSE;
    return TRUE;
}
// Symbol: ?_AfxDeleteRegKey@@YAHPEB_W@Z
extern "C" int MS_ABI impl___AfxDeleteRegKey__YAHPEB_W_Z(const wchar_t* p0) {
    if (!p0) return FALSE;
    DeleteKeyAndEmptyParents(p0);
    return TRUE;
}
// Symbol: ?_AfxFindSiteOrWnd@@YAPEAUCOleControlSiteOrWnd@@PEAVCWnd@@0@Z
extern "C" void* MS_ABI impl___AfxFindSiteOrWnd__YAPEAUCOleControlSiteOrWnd__PEAVCWnd__0_Z(void* /*class*/* p0, void* /*class*/* p1) {
    auto* dialog = reinterpret_cast<CWnd*>(p0);
    return dialog && p1 ? dialog->FindSiteOrWnd(reinterpret_cast<const COleControlSiteOrWnd*>(p1)) : p1;
}
// Symbol: ?afxGlobalData@@3UAFX_GLOBAL_DATA@@A
extern "C" alignas(16) unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720]{};
namespace {
// Other files know the object as bytes, so its lifetime is managed here.
struct GlobalDataLifetime {
    GlobalDataLifetime() { impl___0AFX_GLOBAL_DATA__QEAA_XZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A); }
    ~GlobalDataLifetime() { impl___1AFX_GLOBAL_DATA__QEAA_XZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A); }
} globalDataLifetime;
}  // namespace
// Symbol: ?afxGlobalUtils@@3VCGlobalUtils@@A
extern "C" alignas(16) unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[sizeof(CGlobalUtils)]{};
namespace {
struct GlobalUtilsLifetime {
    GlobalUtilsLifetime() { ::new (impl__afxGlobalUtils__3VCGlobalUtils__A) CGlobalUtils; }
} globalUtilsLifetime;
}  // namespace
// Symbol: ?afxKeyboardManager@@3PEAVCKeyboardManager@@EA
extern "C" void* MS_ABI impl__afxKeyboardManager__3PEAVCKeyboardManager__EA = {};
// Symbol: ?afxMenuHash@@3VCMenuHash@@A
extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A{};
// Symbol: ?afxShellManager@@3PEAVCShellManager@@EA
extern "C" void* MS_ABI impl__afxShellManager__3PEAVCShellManager__EA = {};
// Symbol: ?afxUserToolsManager@@3PEAVCUserToolsManager@@EA
extern "C" void* MS_ABI impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = {};
// Symbol: ?g_pTopLevelFrame@@3PEAVCFrameWnd@@EA
extern "C" void* MS_ABI impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA = {};
