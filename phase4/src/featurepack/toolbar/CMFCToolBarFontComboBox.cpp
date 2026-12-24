// CMFCToolBarFontComboBox - a toolbar combo box with the installed fonts.

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMFCFontCatalog.h"
#include "detail/ToolBarComboSupport.h"
#include "detail/ToolBarControlArchive.h"
#include "openmfc/afxfontcombobox.h"
#include "ToolBarGlobals.h"

#include <cwchar>
#include <memory>
#include <new>

extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarComboBoxButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarComboBoxButton* button, const CMFCToolBarButton* source);
extern "C" int MS_ABI impl__Create_CComboBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CComboBox* combo, DWORD style, const RECT* bounds, CWnd* parent, UINT id);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" int MS_ABI impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(CWinApp* app, PRINTDLGW* defaults);
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void* names, void* mode);
extern "C" std::int32_t impl__m_nCount_CMFCToolBarFontComboBox__1HA;

extern "C" CObList impl__m_lstFonts_CMFCToolBarFontComboBox__1VCObList__A;
extern "C" int MS_ABI impl__EnumFamScreenCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z(
    ENUMLOGFONTEXW* pelf, NEWTEXTMETRICEXW* lpntm, int FontType, void* pThis);
extern "C" int MS_ABI impl__EnumFamPrinterCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z(
    ENUMLOGFONTEXW* pelf, NEWTEXTMETRICEXW* lpntm, int FontType, void* pThis);

using openmfc::detail::toolbar::Members;

namespace {
CObList& SharedFonts() { return impl__m_lstFonts_CMFCToolBarFontComboBox__1VCObList__A; }
std::int32_t& SharedFontUsers() { return impl__m_nCount_CMFCToolBarFontComboBox__1HA; }

CMFCToolBarFontComboBox& Self(void* button) { return *static_cast<CMFCToolBarFontComboBox*>(button); }

const CMFCFontInfo* NextFont(const CObList& fonts, CObList::POSITION& position) {
    return static_cast<const CMFCFontInfo*>(fonts.GetNext(position));
}

void DeleteFonts(CObList& fonts) {
    while (!fonts.IsEmpty()) delete static_cast<CMFCFontInfo*>(fonts.RemoveHead());
}

// The parts of a requested pitch and family that are zero accept every font.
bool AcceptsPitch(BYTE wanted, BYTE pitchAndFamily) {
    const BYTE pitch = wanted & 0x0f, family = wanted & 0xf0;
    return (!pitch || pitch == (pitchAndFamily & 0x0f)) && (!family || family == (pitchAndFamily & 0xf0));
}

// Fonts are sorted by name, and a name appears once.
bool AddFont(const CMFCToolBarFontComboBox& button, const LOGFONTW& font, int type, const wchar_t* script) {
    const auto& settings = button.m_fontSettings;
    if (!AcceptsPitch(settings.m_nPitchAndFamily, font.lfPitchAndFamily)) return false;

    CObList& fonts = settings.m_pLstFontsExternal ? *settings.m_pLstFontsExternal : SharedFonts();
    CObList::POSITION following = fonts.GetHeadPosition();
    while (following != nullptr) {
        CObList::POSITION next = following;
        const int order = std::wcscmp(NextFont(fonts, next)->m_strName, font.lfFaceName);
        if (order == 0) return false;
        if (order > 0) break;
        following = next;
    }
    auto* const info = new CMFCFontInfo(font.lfFaceName, script, font.lfCharSet, font.lfPitchAndFamily, type);
    if (following != nullptr) fonts.InsertBefore(following, info);
    else fonts.AddTail(info);
    return true;
}

int AddEnumeratedFont(void* button, ENUMLOGFONTEXW& font, int type) {
    static_cast<CMFCToolBarFontComboBox*>(button)->AddFont(reinterpret_cast<ENUMLOGFONTW*>(&font), type, font.elfScript);
    return TRUE;
}

void EnumerateFonts(CMFCToolBarFontComboBox& button) {
    LOGFONTW all{};
    all.lfCharSet = button.m_fontSettings.m_nCharSet;
    const LPARAM self = reinterpret_cast<LPARAM>(&button);

    const HDC screen = ::GetDC(nullptr);
    ::EnumFontFamiliesExW(screen, &all, reinterpret_cast<FONTENUMPROCW>(
        impl__EnumFamScreenCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z), self, 0);
    ::ReleaseDC(nullptr, screen);

    PRINTDLGW defaults{sizeof defaults};
    CWinApp* const app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (!app || !impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(app, &defaults)) return;
    if (const HDC printer = static_cast<HDC>(impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(defaults.hDevNames, defaults.hDevMode))) {
        ::EnumFontFamiliesExW(printer, &all, reinterpret_cast<FONTENUMPROCW>(
            impl__EnumFamPrinterCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z), self, 0);
        ::DeleteDC(printer);
    }
}

int CountFonts(const wchar_t* name) {
    int count = 0;
    for (CObList::POSITION position = SharedFonts().GetHeadPosition(); position != nullptr;) {
        if (NextFont(SharedFonts(), position)->m_strName == name) ++count;
    }
    return count;
}

// Adds the shared fonts of the wanted types to the items of the button.
void AddFontItems(CMFCToolBarFontComboBox& button) {
    for (CObList::POSITION position = SharedFonts().GetHeadPosition(); position != nullptr;) {
        const CMFCFontInfo* const font = NextFont(SharedFonts(), position);
        if (!(font->m_nType & button.m_fontSettings.m_nFontType)) continue;
        const CString text = CountFonts(font->m_strName) > 1 ? font->GetFullName() : font->m_strName;
        button.AddItem(text, reinterpret_cast<DWORD_PTR>(font));
    }
}

bool MatchesFont(const CMFCFontInfo& font, const CString& name, BYTE charSet, BOOL exact) {
    const CString fullName = font.GetFullName();
    const bool sameCharSet = charSet == DEFAULT_CHARSET || charSet == font.m_nCharSet;
    if (!exact) return sameCharSet && _wcsnicmp(fullName, name, name.GetLength()) == 0;
    return _wcsicmp(fullName, name) == 0 || (sameCharSet && _wcsicmp(font.m_strName, name) == 0);
}

class ToolBarFontWindow final : public CMFCFontComboBox {
public:
    ToolBarFontWindow() { m_bToolBarMode = TRUE; }
};
}  // namespace

IMPLEMENT_SERIAL(CMFCToolBarFontComboBox, CMFCToolBarComboBoxButton, 1)

CMFCToolBarFontComboBox::CMFCToolBarFontComboBox()
    : m_fontSettings{DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE, DEFAULT_CHARSET, DEFAULT_PITCH, nullptr} {
    ++SharedFontUsers();
}

CMFCToolBarFontComboBox::CMFCToolBarFontComboBox(CObList* fonts, int types, BYTE charSet, BYTE pitch)
    : m_fontSettings{types, charSet, pitch, fonts} {
    EnumerateFonts(*this);
    if (!fonts) ++SharedFontUsers();
}

CMFCToolBarFontComboBox::CMFCToolBarFontComboBox(UINT id, int image, int types, BYTE charSet,
                                               DWORD style, int width, BYTE pitch)
    : CMFCToolBarComboBoxButton(id, image, style, width), m_fontSettings{types, charSet, pitch, nullptr} {
    if (SharedFontUsers()++ == 0) EnumerateFonts(*this);
    AddFontItems(*this);
}

CMFCToolBarFontComboBox::~CMFCToolBarFontComboBox() {
    if (!m_fontSettings.m_pLstFontsExternal && --SharedFontUsers() == 0) DeleteFonts(SharedFonts());
}

// Symbol: ??0CMFCToolBarFontComboBox@@IEAA@PEAVCObList@@HEE@Z
extern "C" void* MS_ABI impl___0CMFCToolBarFontComboBox__IEAA_PEAVCObList__HEE_Z(
    void* storage, CObList* fonts, int types, BYTE charSet, BYTE pitch) {
    return storage ? new (storage) CMFCToolBarFontComboBox(fonts, types, charSet, pitch) : nullptr;
}

// Symbol: ??0CMFCToolBarFontComboBox@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarFontComboBox__IEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCToolBarFontComboBox : nullptr;
}

// Symbol: ??0CMFCToolBarFontComboBox@@QEAA@IHHEKHE@Z
extern "C" void* MS_ABI impl___0CMFCToolBarFontComboBox__QEAA_IHHEKHE_Z(
    void* storage, unsigned int id, int image, int types, BYTE charSet,
    unsigned long style, int width, BYTE pitch) {
    return storage ? new (storage) CMFCToolBarFontComboBox(id, image, types, charSet, style, width, pitch) : nullptr;
}

// Symbol: ??1CMFCToolBarFontComboBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarFontComboBox__UEAA_XZ(void* button) {
    if (button) static_cast<CMFCToolBarFontComboBox*>(button)->CMFCToolBarFontComboBox::~CMFCToolBarFontComboBox();
}

std::vector<CMFCFontInfo> openmfc::detail::CollectFontCatalog(int fontTypes, BYTE charSet, BYTE pitchAndFamily) {
    CObList fonts;
    const CMFCToolBarFontComboBox collector(&fonts, fontTypes, charSet, pitchAndFamily);
    std::vector<CMFCFontInfo> catalog;
    for (CObList::POSITION position = fonts.GetHeadPosition(); position != nullptr;) {
        const CMFCFontInfo* const font = NextFont(fonts, position);
        if (font->m_nType & fontTypes) catalog.push_back(*font);
    }
    DeleteFonts(fonts);
    return catalog;
}

// Symbol: ?CreateObject@CMFCToolBarFontComboBox@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCToolBarFontComboBox__SAPEAVCObject__XZ() {
    return CMFCToolBarFontComboBox::CreateObject();
}

// Symbol: ?AddFont@CMFCToolBarFontComboBox@@MEAAHPEAUtagENUMLOGFONTW@@HPEB_W@Z
extern "C" int MS_ABI impl__AddFont_CMFCToolBarFontComboBox__MEAAHPEAUtagENUMLOGFONTW__HPEB_W_Z(
    void* pThis, ENUMLOGFONTW* pelf, int nType, const wchar_t* lpszScript) {
    return AddFont(Self(pThis), pelf->elfLogFont, nType, lpszScript);
}

// Symbol: ?ClearFonts@CMFCToolBarFontComboBox@@KAXXZ
extern "C" void MS_ABI impl__ClearFonts_CMFCToolBarFontComboBox__KAXXZ() {
    DeleteFonts(SharedFonts());
}

// Symbol: ?GetFontsCount@CMFCToolBarFontComboBox@@KAHPEB_W@Z
extern "C" int MS_ABI impl__GetFontsCount_CMFCToolBarFontComboBox__KAHPEB_W_Z(const wchar_t* lpszName) {
    return CountFonts(lpszName);
}

// Symbol: ?EnumFamScreenCallBackEx@CMFCToolBarFontComboBox@@KAHPEAUtagENUMLOGFONTEXW@@PEAUtagNEWTEXTMETRICEXW@@HPEAX@Z
extern "C" int MS_ABI impl__EnumFamScreenCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z(
    ENUMLOGFONTEXW* pelf, NEWTEXTMETRICEXW*, int FontType, void* pThis) {
    return AddEnumeratedFont(pThis, *pelf, FontType);
}

// Symbol: ?EnumFamPrinterCallBackEx@CMFCToolBarFontComboBox@@KAHPEAUtagENUMLOGFONTEXW@@PEAUtagNEWTEXTMETRICEXW@@HPEAX@Z
extern "C" int MS_ABI impl__EnumFamPrinterCallBackEx_CMFCToolBarFontComboBox__KAHPEAUtagENUMLOGFONTEXW__PEAUtagNEWTEXTMETRICEXW__HPEAX_Z(
    ENUMLOGFONTEXW* pelf, NEWTEXTMETRICEXW*, int FontType, void* pThis) {
    return AddEnumeratedFont(pThis, *pelf, FontType);
}

// Symbol: ?RebuildFonts@CMFCToolBarFontComboBox@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildFonts_CMFCToolBarFontComboBox__IEAAXXZ(void* pThis) {
    EnumerateFonts(Self(pThis));
}

// Symbol: ?SetContext@CMFCToolBarFontComboBox@@IEAAXXZ
extern "C" void MS_ABI impl__SetContext_CMFCToolBarFontComboBox__IEAAXXZ(void* button) {
    AddFontItems(Self(button));
}

// Symbol: ?CopyFrom@CMFCToolBarFontComboBox@@MEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarFontComboBox__MEAAXAEBVCMFCToolBarButton___Z(void* pThis, const CMFCToolBarButton* pSrc) {
    impl__CopyFrom_CMFCToolBarComboBoxButton__UEAAXAEBVCMFCToolBarButton___Z(&Self(pThis), pSrc);
    auto& settings = Self(pThis).m_fontSettings;
    const auto& source = static_cast<const CMFCToolBarFontComboBox*>(pSrc)->m_fontSettings;
    settings.m_nFontType = source.m_nFontType;
    settings.m_nCharSet = source.m_nCharSet;
    settings.m_nPitchAndFamily = source.m_nPitchAndFamily;
}

CComboBox* openmfc::detail::CreateToolBarFontWindow(CWnd* parent, const RECT& bounds, DWORD style, UINT id) {
    auto window = std::make_unique<ToolBarFontWindow>();
    const DWORD fontStyle = style | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS;
    if (!impl__Create_CComboBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(window.get(), fontStyle, &bounds, parent, id)) return nullptr;
    return window.release();
}

// The windows are ordinary objects with a virtual destructor, so their owner deletes them like any other.
bool openmfc::detail::DestroyToolBarFontWindow(CWnd*) {
    return false;
}

bool openmfc::detail::DrawToolBarFontComboItem(CMFCToolBarComboBoxButton& button, DRAWITEMSTRUCT& item) {
    CComboBox* const combo = Members(button).m_pWndCombo;
    if (!combo || combo->m_hWnd != item.hwndItem) return false;
    combo->DrawItem(&item);
    return true;
}

// Symbol: ?CreateCombo@CMFCToolBarFontComboBox@@MEAAPEAVCComboBox@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" CComboBox* MS_ABI impl__CreateCombo_CMFCToolBarFontComboBox__MEAAPEAVCComboBox__PEAVCWnd__AEBVCRect___Z(
    void* button, CWnd* parent, const RECT* bounds) {
    return openmfc::detail::CreateToolBarFontWindow(parent, *bounds, Members(Self(button)).m_dwStyle, Self(button).m_nID);
}

// The items are not saved: they are the fonts of the computer that loads the button.
void CMFCToolBarFontComboBox::Serialize(CArchive& archive) {
    CMFCToolBarButton::Serialize(archive);
    auto& members = Members(*this);
    if (archive.IsStoring()) {
        archive << members.m_iWidth << members.m_dwStyle << members.m_iSelIndex << members.m_strEdit
                << members.m_nDropDownHeight << m_fontSettings.m_nFontType << m_fontSettings.m_nCharSet;
        return;
    }
    archive >> members.m_iWidth;
    m_rect.right = m_rect.left + members.m_iWidth;
    archive >> members.m_dwStyle >> members.m_iSelIndex;
    openmfc::detail::ReadToolBarControlText(archive, members.m_strEdit);
    archive >> members.m_nDropDownHeight >> m_fontSettings.m_nFontType >> m_fontSettings.m_nCharSet;
    if (SharedFonts().IsEmpty()) EnumerateFonts(*this);
    AddFontItems(*this);
    members.m_iSelIndex = __max(members.m_iSelIndex, -1);
}

// Symbol: ?Serialize@CMFCToolBarFontComboBox@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarFontComboBox__MEAAXAEAVCArchive___Z(void* button, CArchive* archive) {
    if (button && archive) static_cast<CMFCToolBarFontComboBox*>(button)->CMFCToolBarFontComboBox::Serialize(*archive);
}

BOOL CMFCToolBarFontComboBox::SetFont(const wchar_t* name, BYTE charSet, BOOL exact) {
    const CString wanted(name);
    for (int i = 0; i < GetCount(); ++i) {
        const CMFCFontInfo* const font = GetFontDesc(i);
        if (font && MatchesFont(*font, wanted, charSet, exact)) return SelectItem(i);
    }
    return FALSE;
}

// Symbol: ?SetFont@CMFCToolBarFontComboBox@@QEAAHPEB_WEH@Z
extern "C" int MS_ABI impl__SetFont_CMFCToolBarFontComboBox__QEAAHPEB_WEH_Z(
    void* pThis, const wchar_t* lpszName, BYTE nCharSet, int bExact) {
    return Self(pThis).SetFont(lpszName, nCharSet, bExact);
}

const CMFCFontInfo* CMFCToolBarFontComboBox::GetFontDesc(int index) const {
    return reinterpret_cast<const CMFCFontInfo*>(GetItemData(index));
}

// Symbol: ?m_lstFonts@CMFCToolBarFontComboBox@@1VCObList@@A
extern "C" CObList impl__m_lstFonts_CMFCToolBarFontComboBox__1VCObList__A{};
