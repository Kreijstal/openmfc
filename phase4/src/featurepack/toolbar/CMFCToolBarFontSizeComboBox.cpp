// CMFCToolBarFontSizeComboBox: a combo box with the sizes of a font in points.
// Programs read and write the size in twips (1/20 point).

#include "detail/ToolBarComboSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "ToolBarControlMembers.h"

#include <climits>
#include <cwchar>
#include <new>

extern "C" void MS_ABI impl__RemoveAllItems_CMFCToolBarComboBoxButton__QEAAXXZ(CMFCToolBarComboBoxButton* button);

namespace {

using openmfc::detail::toolbar::MembersOf;

constexpr int kTwipsPerPoint = 20;
constexpr int kTwipsPerInch = 1440;
constexpr int kNoSize = -1;        // the box is empty
constexpr int kInvalidSize = -2;   // the text is not a number

CMFCToolBarFontSizeComboBox* Own(void* button) { return static_cast<CMFCToolBarFontSizeComboBox*>(button); }

// Sizes are shown in half points, with the decimal point of the C locale of the program.
CString PointText(int twips) {
    CString text;
    if (twips < 0) return text;
    const long long halfPoints = (twips + 5LL) / 10;
    wchar_t buffer[32];
    if (halfPoints % 2) std::swprintf(buffer, _countof(buffer), L"%.1f", halfPoints / 2.0);
    else std::swprintf(buffer, _countof(buffer), L"%lld", halfPoints / 2);
    text = buffer;
    return text;
}

const wchar_t* SkipBlanks(const wchar_t* text) {
    while (*text == L' ' || *text == L'\t') ++text;
    return text;
}

int TwipsFromText(const wchar_t* text) {
    text = SkipBlanks(text);
    if (!*text) return kNoSize;
    wchar_t* end = nullptr;
    const double points = std::wcstod(text, &end);
    if (end == text || *SkipBlanks(end)) return kInvalidSize;
    if (points < 0) return 0;
    const double twips = points * kTwipsPerPoint;
    return twips <= INT_MAX ? static_cast<int>(twips) : INT_MIN;   // also for NaN
}

// Scalable fonts have no sizes of their own.
void AddUsualSizes(CMFCToolBarFontSizeComboBox& button) {
    for (const wchar_t* size : {L"8", L"9", L"10", L"11", L"12", L"14", L"16", L"18", L"20",
                                L"22", L"24", L"26", L"28", L"36", L"48", L"72"})
        button.AddItem(size);
}

// Drawing of the combo box is off while its items change.
class RedrawPause {
public:
    explicit RedrawPause(CMFCToolBarFontSizeComboBox& button) : button_(button) { Set(FALSE); }
    ~RedrawPause() { Set(TRUE); }
    RedrawPause(const RedrawPause&) = delete;
    RedrawPause& operator=(const RedrawPause&) = delete;

private:
    void Set(BOOL redraw) {
        const CComboBox* combo = MembersOf(button_).m_pWndCombo;
        if (combo && combo->GetSafeHwnd()) ::SendMessageW(combo->GetSafeHwnd(), WM_SETREDRAW, redraw, 0);
    }
    CMFCToolBarFontSizeComboBox& button_;
};

}  // namespace

IMPLEMENT_SERIAL(CMFCToolBarFontSizeComboBox, CMFCToolBarComboBoxButton, 1)

CMFCToolBarFontSizeComboBox::CMFCToolBarFontSizeComboBox() = default;
CMFCToolBarFontSizeComboBox::CMFCToolBarFontSizeComboBox(UINT id, int image, DWORD style, int width)
    : CMFCToolBarComboBoxButton(id, image, style, width) {}
CMFCToolBarFontSizeComboBox::~CMFCToolBarFontSizeComboBox() = default;

// Symbol: ??0CMFCToolBarFontSizeComboBox@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarFontSizeComboBox__IEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCToolBarFontSizeComboBox : nullptr;
}

// Symbol: ??0CMFCToolBarFontSizeComboBox@@QEAA@IHKH@Z
extern "C" void* MS_ABI impl___0CMFCToolBarFontSizeComboBox__QEAA_IHKH_Z(
    void* storage, unsigned int id, int image, unsigned long style, int width) {
    return storage ? new (storage) CMFCToolBarFontSizeComboBox(id, image, style, width) : nullptr;
}

// Symbol: ??1CMFCToolBarFontSizeComboBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarFontSizeComboBox__UEAA_XZ(void* button) {
    if (button) Own(button)->CMFCToolBarFontSizeComboBox::~CMFCToolBarFontSizeComboBox();
}

// Symbol: ?CreateObject@CMFCToolBarFontSizeComboBox@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCToolBarFontSizeComboBox__SAPEAVCObject__XZ() {
    return CMFCToolBarFontSizeComboBox::CreateObject();
}

// Symbol: ?CreateCombo@CMFCToolBarFontSizeComboBox@@MEAAPEAVCComboBox@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" CComboBox* MS_ABI impl__CreateCombo_CMFCToolBarFontSizeComboBox__MEAAPEAVCComboBox__PEAVCWnd__AEBVCRect___Z(
    void* button, CWnd* parent, const RECT* bounds) {
    if (!button || !bounds) return nullptr;
    return openmfc::detail::CreateToolBarFontWindow(parent, *bounds, MembersOf(*Own(button)).m_dwStyle, Own(button)->m_nID);
}

// Symbol: ?InsertSize@CMFCToolBarFontSizeComboBox@@IEAAXH@Z
extern "C" void MS_ABI impl__InsertSize_CMFCToolBarFontSizeComboBox__IEAAXH_Z(void* pThis, int nSize) {
    const CString text = PointText(nSize);
    Own(pThis)->AddItem(text, static_cast<DWORD_PTR>(nSize));
}

// Symbol: ?EnumSizeCallBack@CMFCToolBarFontSizeComboBox@@KAHPEAUtagLOGFONTW@@PEAUtagNEWTEXTMETRICW@@HPEAX@Z
extern "C" int MS_ABI impl__EnumSizeCallBack_CMFCToolBarFontSizeComboBox__KAHPEAUtagLOGFONTW__PEAUtagNEWTEXTMETRICW__HPEAX_Z(
    LOGFONTW* /*lplf*/, NEWTEXTMETRICW* lpntm, int FontType, void* lpv) {
    CMFCToolBarFontSizeComboBox& button = *Own(lpv);
    if (FontType != RASTER_FONTTYPE) {
        AddUsualSizes(button);
        return FALSE;
    }
    const int height = lpntm->tmHeight - lpntm->tmInternalLeading;
    impl__InsertSize_CMFCToolBarFontSizeComboBox__IEAAXH_Z(&button, ::MulDiv(height, kTwipsPerInch, button.m_nLogVert));
    return TRUE;
}

// Symbol: ?RebuildFontSizes@CMFCToolBarFontSizeComboBox@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__RebuildFontSizes_CMFCToolBarFontSizeComboBox__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, const CString* pStrFontName) {
    if (!pStrFontName || pStrFontName->IsEmpty()) return;
    CMFCToolBarFontSizeComboBox& button = *Own(pThis);
    const CString font = *pStrFontName;
    const CString text = MembersOf(button).m_strEdit;

    const RedrawPause pause(button);
    impl__RemoveAllItems_CMFCToolBarComboBoxButton__QEAAXXZ(&button);

    const HWND desktop = ::GetDesktopWindow();
    if (const HDC screen = ::GetWindowDC(desktop)) {
        button.m_nLogVert = ::GetDeviceCaps(screen, LOGPIXELSY);
        ::EnumFontFamiliesW(screen, font,
            reinterpret_cast<FONTENUMPROCW>(impl__EnumSizeCallBack_CMFCToolBarFontSizeComboBox__KAHPEAUtagLOGFONTW__PEAUtagNEWTEXTMETRICW__HPEAX_Z),
            reinterpret_cast<LPARAM>(&button));
        ::ReleaseDC(desktop, screen);
    }
    openmfc::detail::RefreshToolBarComboItems(button);

    if (button.SelectItem(static_cast<const wchar_t*>(text))) return;
    MembersOf(button).m_strEdit = text;
    const CComboBox* combo = MembersOf(button).m_pWndCombo;
    if (combo && combo->GetSafeHwnd()) ::SetWindowTextW(combo->GetSafeHwnd(), text);
}

// Symbol: ?TwipsToPointString@CMFCToolBarFontSizeComboBox@@IEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__TwipsToPointString_CMFCToolBarFontSizeComboBox__IEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* /*pThis*/, CString* pRet, int nTwips) {
    return new (pRet) CString(PointText(nTwips));
}

// Symbol: ?SetTwipSize@CMFCToolBarFontSizeComboBox@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTwipSize_CMFCToolBarFontSizeComboBox__QEAAXH_Z(void* pThis, int nSize) {
    CMFCToolBarFontSizeComboBox& button = *Own(pThis);
    const CString text = PointText(nSize);
    if (!button.SelectItem(static_cast<const wchar_t*>(text))) button.SetText(text);
}

// Symbol: ?GetTwipSize@CMFCToolBarFontSizeComboBox@@QEBAHXZ
extern "C" int MS_ABI impl__GetTwipSize_CMFCToolBarFontSizeComboBox__QEBAHXZ(const void* pThis) {
    const auto& button = *static_cast<const CMFCToolBarFontSizeComboBox*>(pThis);
    // A selection does not change the text of the button before the window
    // reports it. The text is newer only if it is not one of the items.
    CString text = MembersOf(button).m_strEdit;
    if (button.FindItem(text) >= 0)
        if (const wchar_t* selected = button.GetItem()) text = selected;
    return TwipsFromText(text);
}

int CMFCToolBarFontSizeComboBox::GetTwipSize() const {
    return impl__GetTwipSize_CMFCToolBarFontSizeComboBox__QEBAHXZ(this);
}

void CMFCToolBarFontSizeComboBox::SetTwipSize(int size) {
    impl__SetTwipSize_CMFCToolBarFontSizeComboBox__QEAAXH_Z(this, size);
}

void CMFCToolBarFontSizeComboBox::RebuildFontSizes(const CString& face) {
    impl__RebuildFontSizes_CMFCToolBarFontSizeComboBox__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &face);
}
