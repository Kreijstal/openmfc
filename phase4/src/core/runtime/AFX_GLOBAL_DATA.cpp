// AFX_GLOBAL_DATA — OpenMFC implementation.
// Sources: collections_strings.cpp, manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RegcoreSupport.h"

#include <string_view>
#include <uxtheme.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <initializer_list>
#include <new>
#include <string>

extern "C" int MS_ABI impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW*);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);

// Symbol: ?ExcludeTag@AFX_GLOBAL_DATA@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W0H@Z
extern "C" int MS_ABI impl__ExcludeTag_AFX_GLOBAL_DATA__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0H_Z(
    void*, CString& buffer, const wchar_t* tag, CString& value, BOOL charsList) {
    if (!tag) return FALSE;
    const std::wstring open = std::wstring(L"<") + tag + L">";
    const std::wstring close = std::wstring(L"</") + tag + L">";
    const std::wstring_view text(buffer.GetString(), buffer.GetLength());
    const auto first = text.find(open);
    if (first == text.npos) return FALSE;

    // Balance nested occurrences of this tag before modifying either string.
    const auto content = first + open.size();
    size_t cursor = content;
    for (int depth = 1; depth; ) {
        cursor = text.find(L'<', cursor);
        if (cursor == text.npos) return FALSE;
        if (text.compare(cursor, close.size(), close) == 0) {
            if (--depth == 0) break;
            cursor += close.size();
        } else if (text.compare(cursor, open.size(), open) == 0) {
            ++depth;
            cursor += open.size();
        } else {
            ++cursor;
        }
    }

    value = buffer.Mid(static_cast<int>(content), static_cast<int>(cursor - content));
    value.TrimLeft().TrimRight();
    buffer.Delete(static_cast<int>(first), static_cast<int>(cursor + close.size() - first));
    if (charsList) {
        if (value.GetLength() > 1 && value[0] == L'"') value = value.Mid(1, value.GetLength() - 2);
        value.Replace(L"\\t", L"\t");
        value.Replace(L"\\n", L"\n");
        value.Replace(L"\\r", L"\r");
        value.Replace(L"\\b", L"\b");
        value.Replace(L"LT", L"<");
        value.Replace(L"GT", L">");
        value.Replace(L"AMP", L"&");
    }
    return TRUE;
}

CString openmfc::detail::mfccore::RegisterWindowClass(const wchar_t* prefix) {
    if (!prefix) AfxThrowInvalidArgException();
    HINSTANCE instance = AfxGetInstanceHandle();
    HCURSOR cursor = ::LoadCursorW(nullptr, IDC_ARROW);
    CString name;
    name.Format(L"%ls:%x:%x:%x:%x", prefix, static_cast<UINT>(reinterpret_cast<UINT_PTR>(instance)),
                CS_DBLCLKS, static_cast<UINT>(reinterpret_cast<UINT_PTR>(cursor)), COLOR_BTNFACE + 1);

    WNDCLASSW info{};
    if (!::GetClassInfoW(instance, name, &info)) {
        info.style = CS_DBLCLKS;
        info.lpfnWndProc = ::DefWindowProcW;
        info.hInstance = instance;
        info.hCursor = cursor;
        info.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        info.lpszClassName = name;
        if (!impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&info)) AfxThrowResourceException();
    }
    return name;
}

// Symbol: ?RegisterWindowClass@AFX_GLOBAL_DATA@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@Z
extern "C" CString* MS_ABI impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
    void*, CString* result, const wchar_t* prefix) {
    return ::new (result) CString(openmfc::detail::mfccore::RegisterWindowClass(prefix));
}

// Symbol: ?DrawTextOnGlass@AFX_GLOBAL_DATA@@QEAAHPEAXPEAVCDC@@HHV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@KHK@Z
extern "C" int MS_ABI impl__DrawTextOnGlass_AFX_GLOBAL_DATA__QEAAHPEAXPEAVCDC__HHV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
    void* self, HTHEME theme, CDC* dc, int part, int state, CString text, CRect rect, DWORD flags, int glow, COLORREF color) {
    if (!dc) return FALSE;
    if (theme && impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(self)) {
        auto module = ::GetModuleHandleW(L"uxtheme.dll");
        if (module) {
            auto draw = reinterpret_cast<decltype(&::DrawThemeTextEx)>(::GetProcAddress(module, "DrawThemeTextEx"));
            if (draw) {
                DTTOPTS options{};
                options.dwSize = sizeof(options);
                options.dwFlags = DTT_COMPOSITED;
                if (glow > 0) {
                    options.dwFlags |= DTT_GLOWSIZE;
                    options.iGlowSize = glow;
                }
                if (color != CLR_INVALID) {
                    options.dwFlags |= DTT_TEXTCOLOR;
                    options.crText = color;
                }
                draw(theme, dc->GetSafeHdc(), part, state, text, -1, flags, rect, &options);
                return TRUE;
            }
            auto basic = reinterpret_cast<decltype(&::DrawThemeText)>(::GetProcAddress(module, "DrawThemeText"));
            if (basic) {
                basic(theme, dc->GetSafeHdc(), part, state, text, -1, flags, 0, rect);
                return TRUE;
            }
        }
    }
    dc->DrawText(text.GetString(), text.GetLength(), rect, flags);
    return FALSE;
}

namespace {
// The members of the public structure AFX_GLOBAL_DATA (afxglobals.h).
struct AfxGlobalData {
    BOOL m_bInitialized;
    BOOL m_bUseSystemFont;
    BOOL m_bDontReduceFontHeight;
    BOOL m_bInSettingChange;
    HBRUSH hbrBtnHilite, hbrBtnShadow, hbrWindow;
    COLORREF clrBtnFace, clrBtnShadow, clrBtnHilite, clrBtnText, clrWindowFrame, clrBtnDkShadow, clrBtnLight;
    COLORREF clrGrayedText, clrHilite, clrTextHilite;
    COLORREF clrHotLinkNormalText, clrHotLinkHoveredText, clrHotLinkVisitedText;
    COLORREF clrBarWindow, clrBarFace, clrBarShadow, clrBarHilite, clrBarDkShadow, clrBarLight, clrBarText;
    COLORREF clrWindow, clrWindowText, clrCaptionText, clrMenuText;
    COLORREF clrActiveCaption, clrInactiveCaption, clrInactiveCaptionText;
    COLORREF clrActiveCaptionGradient, clrInactiveCaptionGradient;
    COLORREF clrActiveBorder, clrInactiveBorder;
    CBrush brBtnFace, brHilite, brLight, brBlack, brActiveCaption, brInactiveCaption, brWindow, brBarFace;
    CPen penHilite, penBarFace, penBarShadow;
    HCURSOR m_hcurStretch, m_hcurStretchVert, m_hcurHand, m_hcurSizeAll, m_hcurMoveTab, m_hcurNoMoveTab;
    HICON m_hiconTool, m_hiconLink, m_hiconColors;
    SIZE m_sizeSmallIcon;
    CFont fontRegular, fontTooltip, fontBold, fontDefaultGUIBold, fontUnderline, fontDefaultGUIUnderline;
    CFont fontVert, fontVertCaption, fontSmall, fontMarlett;
    RECT m_rectVirtual;
    BOOL bIsWindows7, bIsRemoteSession;
    BOOL m_bIsBlackHighContrast, m_bIsWhiteHighContrast;
    BOOL m_bUseBuiltIn32BitIcons;
    BOOL m_bMenuAnimation, m_bMenuFadeEffect;
    BOOL m_bIsRTL;
    BOOL m_bEnableAccessibility;
    BOOL m_bUnderlineKeyboardShortcuts, m_bSysUnderlineKeyboardShortcuts;
    BOOL m_bRefreshAutohideBars;
    int m_nBitsPerPixel;
    int m_nDragFrameThicknessFloat, m_nDragFrameThicknessDock;
    int m_nAutoHideToolBarSpacing, m_nAutoHideToolBarMargin;
    int m_nCoveredMainWndClientAreaPercent;
    int m_nMaxToolTipWidth;
    int m_nShellAutohideBars;
    int m_nTextHeightHorz, m_nTextHeightVert, m_nTextWidthHorz, m_nTextWidthVert;
    double m_dblRibbonImageScale;
    BOOL m_bIsRibbonImageScale;
    BOOL m_bBufferedPaintInited;
    HINSTANCE m_hinstDwmapiDLL;
};
static_assert(sizeof(AfxGlobalData) == 720, "size of AFX_GLOBAL_DATA");
static_assert(offsetof(AfxGlobalData, clrBtnFace) == 0x28 && offsetof(AfxGlobalData, brBtnFace) == 0xa8 &&
              offsetof(AfxGlobalData, m_hcurHand) == 0x168 && offsetof(AfxGlobalData, fontRegular) == 0x1a8 &&
              offsetof(AfxGlobalData, m_rectVirtual) == 0x248 && offsetof(AfxGlobalData, m_dblRibbonImageScale) == 0x2b8,
              "layout of AFX_GLOBAL_DATA");

AfxGlobalData* GD(void* self) { return static_cast<AfxGlobalData*>(self); }

void Replace(CGdiObject& object, HGDIOBJ replacement) {
    object.DeleteObject();
    if (replacement) object.Attach(replacement);
}

class ScreenDC {
public:
    ScreenDC() : dc_(::GetDC(nullptr)) {}
    ~ScreenDC() { ::ReleaseDC(nullptr, dc_); }
    ScreenDC(const ScreenDC&) = delete;
    ScreenDC& operator=(const ScreenDC&) = delete;
    operator HDC() const { return dc_; }
private:
    HDC dc_;
};

COLORREF Between(COLORREF from, COLORREF to) {
    const auto middle = [](int a, int b) { return a + (b - a) / 2; };
    return RGB(middle(GetRValue(from), GetRValue(to)), middle(GetGValue(from), GetGValue(to)),
               middle(GetBValue(from), GetBValue(to)));
}

// The composition state is asked for once, until ResetCheckCompositionFlag.
bool compositionKnown = false;
BOOL compositionEnabled = FALSE;

HRESULT AskForComposition(BOOL* enabled) {
    using Function = HRESULT (WINAPI*)(BOOL*);
    static const auto function = reinterpret_cast<Function>(reinterpret_cast<void*>(::GetProcAddress(
        ::LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "DwmIsCompositionEnabled")));
    return function ? function(enabled) : E_NOTIMPL;
}

struct FontSearch {
    const wchar_t* name;
    bool found;
};

int CALLBACK CompareFamily(const LOGFONTW* font, const TEXTMETRICW*, DWORD, LPARAM parameter) {
    auto& search = *reinterpret_cast<FontSearch*>(parameter);
    search.found = ::lstrcmpiW(font->lfFaceName, search.name) == 0;
    return !search.found;
}

bool HasFamily(HDC dc, const wchar_t* name) {
    FontSearch search{name, false};
    ::EnumFontFamiliesW(dc, nullptr, CompareFamily, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

// The result always contains the origin.
BOOL CALLBACK AddMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM parameter) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (::GetMonitorInfoW(monitor, &info)) {
        auto* all = reinterpret_cast<RECT*>(parameter);
        all->left = (std::min)(all->left, info.rcWork.left);
        all->top = (std::min)(all->top, info.rcWork.top);
        all->right = (std::max)(all->right, info.rcWork.right);
        all->bottom = (std::max)(all->bottom, info.rcWork.bottom);
    }
    return TRUE;
}

bool IsWindows7OrLater() {
    OSVERSIONINFOEXW wanted{};
    wanted.dwOSVersionInfoSize = sizeof(wanted);
    wanted.dwMajorVersion = 6;
    wanted.dwMinorVersion = 1;
    DWORDLONG conditions = ::VerSetConditionMask(0, VER_MAJORVERSION, VER_GREATER_EQUAL);
    conditions = ::VerSetConditionMask(conditions, VER_MINORVERSION, VER_GREATER_EQUAL);
    return ::VerifyVersionInfoW(&wanted, VER_MAJORVERSION | VER_MINORVERSION, conditions) != FALSE;
}

void CreateMenuFonts(AfxGlobalData& data, LOGFONTW font) {
    Replace(data.fontRegular, ::CreateFontIndirectW(&font));
    LOGFONTW bold = font;
    bold.lfWeight = FW_BOLD;
    Replace(data.fontBold, ::CreateFontIndirectW(&bold));
    font.lfUnderline = TRUE;
    Replace(data.fontUnderline, ::CreateFontIndirectW(&font));
}
} // namespace

extern "C" void MS_ABI impl__CleanUp_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int MS_ABI impl__SelectClipRgn_CDC__QEAAHPEAVCRgn___Z(CDC*, CRgn*);
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__UpdateTextMetrics_AFX_GLOBAL_DATA__IEAAXXZ(void*);
extern "C" void* MS_ABI impl__CreateDitherBitmap_AFX_GLOBAL_DATA__IEAAPEAUHBITMAP____PEAUHDC_____Z(void*, HDC);
extern "C" int MS_ABI impl__GetNonClientMetrics_AFX_GLOBAL_DATA__QEAAHAEAUtagNONCLIENTMETRICSW___Z(void*, NONCLIENTMETRICSW&);

extern "C" void MS_ABI impl__CleanUp_CMenuImages__SAXXZ();
extern "C" std::int32_t impl__m_bSDParamsModified_CDockingManager__1HA;
extern "C" std::uint32_t impl__m_Style_CMFCVisualManagerOffice2007__1W4Style_1_A;
extern "C" void* impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA;
extern "C" void MS_ABI impl__CleanStyle_CMFCVisualManagerOffice2007__SAXXZ();
extern "C" int MS_ABI impl__SetStyle_CMFCVisualManagerOffice2007__SAHW4Style_1_PEB_W_Z(int style, const wchar_t* path);
extern "C" void MS_ABI impl__SetDefaultManager_CMFCVisualManager__SAXPEAUCRuntimeClass___Z(void* type);
extern "C" void* MS_ABI impl__GetITaskbarList_CWinApp__QEAAPEAUITaskbarList__XZ(void* app);
extern "C" void* MS_ABI impl__GetITaskbarList3_CWinApp__QEAAPEAUITaskbarList3__XZ(void* app);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

// Symbol: ??0AFX_GLOBAL_DATA@@QEAA@XZ
extern "C" void* MS_ABI impl___0AFX_GLOBAL_DATA__QEAA_XZ(void* storage) {
    if (!storage) return nullptr;
    auto* data = ::new(storage) AfxGlobalData{};
    data->m_nDragFrameThicknessFloat = 4;
    data->m_nDragFrameThicknessDock = 3;
    data->m_nAutoHideToolBarSpacing = 14;
    data->m_nAutoHideToolBarMargin = 4;
    data->m_nCoveredMainWndClientAreaPercent = 50;
    data->m_nMaxToolTipWidth = -1;
    data->m_bUseBuiltIn32BitIcons = TRUE;
    data->m_bIsRibbonImageScale = TRUE;
    return data;
}

// Symbol: ??1AFX_GLOBAL_DATA@@QEAA@XZ
extern "C" void MS_ABI impl___1AFX_GLOBAL_DATA__QEAA_XZ(void* pThis) {
    if (!pThis) return;
    impl__CleanUp_AFX_GLOBAL_DATA__QEAAXXZ(pThis);
    GD(pThis)->~AfxGlobalData();
}

namespace openmfc::detail::mfccore {
CFont& GlobalMenuFont(BOOL horizontal) {
    auto* data = GD(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    return horizontal ? data->fontRegular : data->fontVert;
}
}

// Symbol: ?CleanUp@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUp_AFX_GLOBAL_DATA__QEAAXXZ(void* self)
{
    auto& data = *GD(self);
    data.brLight.DeleteObject();
    for (CFont* font : {&data.fontRegular, &data.fontTooltip, &data.fontBold, &data.fontUnderline, &data.fontVert, &data.fontVertCaption})
        font->DeleteObject();
    if (data.m_bBufferedPaintInited) {
        ::BufferedPaintUnInit();
        data.m_bBufferedPaintInited = FALSE;
    }
    data.m_bEnableAccessibility = FALSE;
}

// Symbol: ?CreateDitherBitmap@AFX_GLOBAL_DATA@@IEAAPEAUHBITMAP__@@PEAUHDC__@@@Z
extern "C" void* MS_ABI impl__CreateDitherBitmap_AFX_GLOBAL_DATA__IEAAPEAUHBITMAP____PEAUHDC_____Z(void*, HDC dc)
{
    // A chessboard of black and the highlight colour.
    struct {
        BITMAPINFOHEADER header;
        RGBQUAD colors[2];
    } info{};
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = 8;
    info.header.biHeight = 8;
    info.header.biPlanes = 1;
    info.header.biBitCount = 1;
    const COLORREF light = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    info.colors[1].rgbRed = GetRValue(light);
    info.colors[1].rgbGreen = GetGValue(light);
    info.colors[1].rgbBlue = GetBValue(light);
    BYTE rows[8][sizeof(DWORD)]{};
    for (int row = 0; row < 8; ++row) rows[row][0] = row % 2 ? 0x55 : 0xaa;
    return ::CreateDIBitmap(dc, &info.header, CBM_INIT, rows, reinterpret_cast<const BITMAPINFO*>(&info), DIB_RGB_COLORS);
}

// Symbol: ?DrawParentBackground@AFX_GLOBAL_DATA@@QEAAHPEAVCWnd@@PEAVCDC@@PEAUtagRECT@@@Z
extern "C" int MS_ABI impl__DrawParentBackground_AFX_GLOBAL_DATA__QEAAHPEAVCWnd__PEAVCDC__PEAUtagRECT___Z(void*, CWnd* window, CDC* dc, RECT* rect)
{
    if (!window || !dc) return FALSE;
    CRgn clip;
    if (rect) {
        clip.CreateRectRgnIndirect(rect);
        impl__SelectClipRgn_CDC__QEAAHPEAVCRgn___Z(dc, &clip);
    }
    BOOL drawn = ::DrawThemeParentBackground(window->GetSafeHwnd(), dc->GetSafeHdc(), rect) == S_OK;
    if (!drawn) {
        if (CWnd* parent = window->GetParent()) {
            POINT origin{};
            ::MapWindowPoints(window->GetSafeHwnd(), parent->GetSafeHwnd(), &origin, 1);
            POINT previous{};
            ::OffsetWindowOrgEx(dc->GetSafeHdc(), origin.x, origin.y, &previous);
            drawn = static_cast<BOOL>(::SendMessageW(parent->GetSafeHwnd(), WM_ERASEBKGND,
                                                    reinterpret_cast<WPARAM>(dc->GetSafeHdc()), 0));
            ::SetWindowOrgEx(dc->GetSafeHdc(), previous.x, previous.y, nullptr);
        }
    }
    if (rect) impl__SelectClipRgn_CDC__QEAAHPEAVCRgn___Z(dc, nullptr);
    return drawn;
}

// Symbol: ?EnableAccessibilitySupport@AFX_GLOBAL_DATA@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableAccessibilitySupport_AFX_GLOBAL_DATA__QEAAXH_Z(void* self, int enable)
{
    GD(self)->m_bEnableAccessibility = enable;
}

// Symbol: ?GetColor@AFX_GLOBAL_DATA@@QEAAKH@Z
extern "C" unsigned long MS_ABI impl__GetColor_AFX_GLOBAL_DATA__QEAAKH_Z(void* self, int color)
{
    const auto& data = *GD(self);
    switch (color) {
    case COLOR_ACTIVECAPTION: return data.clrActiveCaption;
    case COLOR_INACTIVECAPTION: return data.clrInactiveCaption;
    case COLOR_WINDOW: return data.clrWindow;
    case COLOR_WINDOWFRAME: return data.clrWindowFrame;
    case COLOR_MENUTEXT: return data.clrMenuText;
    case COLOR_WINDOWTEXT: return data.clrWindowText;
    case COLOR_CAPTIONTEXT: return data.clrCaptionText;
    case COLOR_ACTIVEBORDER: return data.clrActiveBorder;
    case COLOR_INACTIVEBORDER: return data.clrInactiveBorder;
    case COLOR_HIGHLIGHT: return data.clrHilite;
    case COLOR_HIGHLIGHTTEXT: return data.clrTextHilite;
    case COLOR_BTNFACE: return data.clrBtnFace;
    case COLOR_BTNSHADOW: return data.clrBtnShadow;
    case COLOR_GRAYTEXT: return data.clrGrayedText;
    case COLOR_BTNTEXT: return data.clrBtnText;
    case COLOR_INACTIVECAPTIONTEXT: return data.clrInactiveCaptionText;
    case COLOR_BTNHIGHLIGHT: return data.clrBtnHilite;
    case COLOR_3DDKSHADOW: return data.clrBtnDkShadow;
    case COLOR_3DLIGHT: return data.clrBtnLight;
    default: return ::GetSysColor(color);
    }
}

// Symbol: ?GetHandCursor@AFX_GLOBAL_DATA@@QEAAPEAUHICON__@@XZ
extern "C" void* MS_ABI impl__GetHandCursor_AFX_GLOBAL_DATA__QEAAPEAUHICON____XZ(void* self)
{
    auto& cursor = GD(self)->m_hcurHand;
    if (!cursor) cursor = ::LoadCursorW(nullptr, IDC_HAND);
    return cursor;
}

// Symbol: ?GetITaskbarList@AFX_GLOBAL_DATA@@QEAAPEAUITaskbarList@@XZ
extern "C" void* MS_ABI impl__GetITaskbarList_AFX_GLOBAL_DATA__QEAAPEAUITaskbarList__XZ(void*)
{
    CWinApp* app = AfxGetApp();
    return app ? impl__GetITaskbarList_CWinApp__QEAAPEAUITaskbarList__XZ(app) : nullptr;
}

// Symbol: ?GetITaskbarList3@AFX_GLOBAL_DATA@@QEAAPEAUITaskbarList3@@XZ
extern "C" void* MS_ABI impl__GetITaskbarList3_AFX_GLOBAL_DATA__QEAAPEAUITaskbarList3__XZ(void*)
{
    CWinApp* app = AfxGetApp();
    return app ? impl__GetITaskbarList3_CWinApp__QEAAPEAUITaskbarList3__XZ(app) : nullptr;
}

// Symbol: ?GetNonClientMetrics@AFX_GLOBAL_DATA@@QEAAHAEAUtagNONCLIENTMETRICSW@@@Z
extern "C" int MS_ABI impl__GetNonClientMetrics_AFX_GLOBAL_DATA__QEAAHAEAUtagNONCLIENTMETRICSW___Z(void*, NONCLIENTMETRICSW& info)
{
    // Programs built for Windows XP pass a structure without the last member.
    NONCLIENTMETRICSW complete{};
    complete.cbSize = sizeof(complete);
    if (!::SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(complete), &complete, 0)) return FALSE;
    complete.cbSize = offsetof(NONCLIENTMETRICSW, iPaddedBorderWidth);
    std::memcpy(&info, &complete, complete.cbSize);
    return TRUE;
}

// Symbol: ?Initialize@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* self)
{
    auto& data = *GD(self);
    if (data.m_bInitialized) return;
    data.bIsWindows7 = IsWindows7OrLater();
    data.bIsRemoteSession = ::GetSystemMetrics(SM_REMOTESESSION);
    data.m_bEnableAccessibility = TRUE;
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(self);
    impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(self);
    impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(self);
}

// Symbol: ?IsDwmCompositionEnabled@AFX_GLOBAL_DATA@@QEAAHXZ
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*)
{
    if (!compositionKnown) compositionKnown = AskForComposition(&compositionEnabled) == S_OK;
    return compositionEnabled;
}

// Symbol: ?OnSettingChange@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(void* self)
{
    auto& data = *GD(self);
    data.m_bInSettingChange = TRUE;
    compositionKnown = false;

    ::SetRectEmpty(&data.m_rectVirtual);
    if (!::EnumDisplayMonitors(nullptr, nullptr, AddMonitor, reinterpret_cast<LPARAM>(&data.m_rectVirtual)))
        ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &data.m_rectVirtual, 0);
    data.m_sizeSmallIcon.cx = ::GetSystemMetrics(SM_CXSMICON);
    data.m_sizeSmallIcon.cy = ::GetSystemMetrics(SM_CYSMICON);

    data.m_bMenuAnimation = data.m_bMenuFadeEffect = FALSE;
    ::SystemParametersInfoW(SPI_GETMENUANIMATION, 0, &data.m_bMenuAnimation, 0);
    if (data.m_bMenuAnimation) ::SystemParametersInfoW(SPI_GETMENUFADE, 0, &data.m_bMenuFadeEffect, 0);
    ::SystemParametersInfoW(SPI_GETKEYBOARDCUES, 0, &data.m_bSysUnderlineKeyboardShortcuts, 0);
    data.m_bUnderlineKeyboardShortcuts = data.m_bSysUnderlineKeyboardShortcuts;

    data.m_bRefreshAutohideBars = TRUE;
    data.m_nShellAutohideBars = 0;
    data.m_bInSettingChange = FALSE;
}

// Symbol: ?ResetCheckCompositionFlag@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__ResetCheckCompositionFlag_AFX_GLOBAL_DATA__QEAAXXZ(void*)
{
    compositionKnown = false;
}

// Symbol: ?Resume@AFX_GLOBAL_DATA@@QEAAHXZ
extern "C" int MS_ABI impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(void* self)
{
    auto& accessibility = GD(self)->m_bEnableAccessibility;
    accessibility = accessibility != FALSE;
    // The styles of the Office 2007 look hold images, which are loaded again.
    const int style = static_cast<int>(impl__m_Style_CMFCVisualManagerOffice2007__1W4Style_1_A);
    impl__CleanStyle_CMFCVisualManagerOffice2007__SAXXZ();
    if (void* manager = impl__m_pRTIDefault_CMFCVisualManager__1PEAUCRuntimeClass__EA) {
        impl__SetStyle_CMFCVisualManagerOffice2007__SAHW4Style_1_PEB_W_Z(style, nullptr);
        impl__SetDefaultManager_CMFCVisualManager__SAXPEAUCRuntimeClass___Z(manager);
    }
    return TRUE;
}

// Symbol: ?SetLayeredAttrib@AFX_GLOBAL_DATA@@QEAAHPEAUHWND__@@KEK@Z
extern "C" int MS_ABI impl__SetLayeredAttrib_AFX_GLOBAL_DATA__QEAAHPEAUHWND____KEK_Z(void*, HWND window, unsigned long key, unsigned char alpha, unsigned long flags)
{
    return ::SetLayeredWindowAttributes(window, key, alpha, flags);
}

// Symbol: ?SetMenuFont@AFX_GLOBAL_DATA@@QEAAHPEAUtagLOGFONTW@@H@Z
extern "C" int MS_ABI impl__SetMenuFont_AFX_GLOBAL_DATA__QEAAHPEAUtagLOGFONTW__H_Z(void* self, LOGFONTW* font, int horizontal)
{
    if (!font) AfxThrowInvalidArgException();
    auto& data = *GD(self);
    if (horizontal) CreateMenuFonts(data, *font);
    else Replace(data.fontVert, ::CreateFontIndirectW(font));
    impl__UpdateTextMetrics_AFX_GLOBAL_DATA__IEAAXXZ(self);
    return TRUE;
}

// Symbol: ?ShellCreateItemFromParsingName@AFX_GLOBAL_DATA@@QEAAJPEB_WPEAUIBindCtx@@AEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__ShellCreateItemFromParsingName_AFX_GLOBAL_DATA__QEAAJPEB_WPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(void*, const wchar_t* path, void* context, const GUID& iid, void** out)
{
    using Function = HRESULT (WINAPI*)(const wchar_t*, void*, const GUID&, void**);
    const HMODULE shell = ::GetModuleHandleW(L"shell32.dll");
    const auto create = shell ? reinterpret_cast<Function>(reinterpret_cast<void*>(
        ::GetProcAddress(shell, "SHCreateItemFromParsingName"))) : nullptr;
    return create ? create(path, context, iid, out) : E_FAIL;
}

// Symbol: ?UpdateFonts@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateFonts_AFX_GLOBAL_DATA__QEAAXXZ(void* self)
{
    auto& data = *GD(self);
    const ScreenDC screen;

    const double scale = ::GetDeviceCaps(screen, LOGPIXELSX) / 96.;
    data.m_dblRibbonImageScale = scale > 1. && scale < 1.1 ? 1. : scale;

    NONCLIENTMETRICSW info;
    impl__GetNonClientMetrics_AFX_GLOBAL_DATA__QEAAHAEAUtagNONCLIENTMETRICSW___Z(self, info);
    const LOGFONTW& menu = info.lfMenuFont;

    LOGFONTW font{};
    font.lfCharSet = static_cast<BYTE>(::GetTextCharsetInfo(screen, nullptr, 0));
    font.lfWeight = menu.lfWeight;
    font.lfItalic = menu.lfItalic;
    if (data.m_bUseSystemFont || menu.lfCharSet > SYMBOL_CHARSET) {
        wcscpy_s(font.lfFaceName, menu.lfFaceName);
    } else if (HasFamily(screen, L"Segoe UI")) {
        wcscpy_s(font.lfFaceName, L"Segoe UI");
        font.lfQuality = CLEARTYPE_QUALITY;
    } else {
        wcscpy_s(font.lfFaceName, HasFamily(screen, L"Tahoma") ? L"Tahoma" : L"MS Sans Serif");
    }

    const int sign = menu.lfHeight < 0 ? -1 : 1;
    int height = std::abs(menu.lfHeight);
    if (height <= 12) height = 11;
    else if (!data.m_bDontReduceFontHeight) --height;
    font.lfHeight = sign * height;
    CreateMenuFonts(data, font);

    LOGFONTW smaller = font;
    smaller.lfHeight = sign * ((1 + height) * 2 / 3);
    Replace(data.fontSmall, ::CreateFontIndirectW(&smaller));

    LOGFONTW tooltip = font;
    tooltip.lfItalic = info.lfStatusFont.lfItalic;
    tooltip.lfWeight = info.lfStatusFont.lfWeight;
    Replace(data.fontTooltip, ::CreateFontIndirectW(&tooltip));

    LOGFONTW symbols = font;
    symbols.lfCharSet = SYMBOL_CHARSET;
    symbols.lfWeight = 0;
    symbols.lfHeight = ::GetSystemMetrics(SM_CYMENUCHECK) - 1;
    wcscpy_s(symbols.lfFaceName, L"Marlett");
    Replace(data.fontMarlett, ::CreateFontIndirectW(&symbols));

    // Text that runs down, and up in captions. Not every font can be turned.
    LOGFONTW vertical{};
    vertical.lfHeight = menu.lfHeight;
    vertical.lfWeight = menu.lfWeight;
    vertical.lfItalic = menu.lfItalic;
    vertical.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
    wcscpy_s(vertical.lfFaceName, L"Arial");
    vertical.lfOrientation = 900;
    vertical.lfEscapement = 2700;
    Replace(data.fontVert, ::CreateFontIndirectW(&vertical));
    vertical.lfEscapement = 900;
    Replace(data.fontVertCaption, ::CreateFontIndirectW(&vertical));

    LOGFONTW standard{};
    ::GetObjectW(::GetStockObject(DEFAULT_GUI_FONT), sizeof(standard), &standard);
    LOGFONTW bold = standard;
    bold.lfWeight = FW_BOLD;
    Replace(data.fontDefaultGUIBold, ::CreateFontIndirectW(&bold));
    standard.lfUnderline = TRUE;
    Replace(data.fontDefaultGUIUnderline, ::CreateFontIndirectW(&standard));

    impl__UpdateTextMetrics_AFX_GLOBAL_DATA__IEAAXXZ(self);
}

// Symbol: ?UpdateSysColors@AFX_GLOBAL_DATA@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void* self)
{
    auto& data = *GD(self);
    data.clrBtnFace = data.clrBarFace = ::GetSysColor(COLOR_BTNFACE);
    data.clrBtnShadow = data.clrBarShadow = ::GetSysColor(COLOR_BTNSHADOW);
    data.clrBtnHilite = data.clrBarHilite = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    data.clrBtnDkShadow = data.clrBarDkShadow = ::GetSysColor(COLOR_3DDKSHADOW);
    data.clrBtnLight = data.clrBarLight = ::GetSysColor(COLOR_3DLIGHT);
    data.clrBtnText = data.clrBarText = ::GetSysColor(COLOR_BTNTEXT);
    data.clrWindow = data.clrBarWindow = ::GetSysColor(COLOR_WINDOW);
    data.clrWindowText = ::GetSysColor(COLOR_WINDOWTEXT);
    data.clrWindowFrame = ::GetSysColor(COLOR_WINDOWFRAME);
    data.clrGrayedText = ::GetSysColor(COLOR_GRAYTEXT);
    data.clrHilite = ::GetSysColor(COLOR_HIGHLIGHT);
    data.clrTextHilite = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
    data.clrMenuText = ::GetSysColor(COLOR_MENUTEXT);
    data.clrCaptionText = ::GetSysColor(COLOR_CAPTIONTEXT);
    data.clrActiveCaption = ::GetSysColor(COLOR_ACTIVECAPTION);
    data.clrActiveCaptionGradient = ::GetSysColor(COLOR_GRADIENTACTIVECAPTION);
    data.clrInactiveCaption = ::GetSysColor(COLOR_INACTIVECAPTION);
    data.clrInactiveCaptionGradient = ::GetSysColor(COLOR_GRADIENTINACTIVECAPTION);
    data.clrInactiveCaptionText = ::GetSysColor(COLOR_INACTIVECAPTIONTEXT);
    data.clrActiveBorder = ::GetSysColor(COLOR_ACTIVEBORDER);
    data.clrInactiveBorder = ::GetSysColor(COLOR_INACTIVEBORDER);
    data.clrHotLinkNormalText = ::GetSysColor(COLOR_HOTLIGHT);
    data.clrHotLinkHoveredText = RGB(0, 0, 255);
    data.clrHotLinkVisitedText = RGB(128, 0, 128);

    // Recognized by its colours, not by the setting of the system.
    const COLORREF black = RGB(0, 0, 0), white = RGB(255, 255, 255);
    data.m_bIsBlackHighContrast = data.clrBtnLight == white && data.clrBtnFace == black;
    data.m_bIsWhiteHighContrast = data.clrBtnDkShadow == black && data.clrBtnFace == white;

    const ScreenDC screen;
    data.m_nBitsPerPixel = ::GetDeviceCaps(screen, BITSPIXEL);

    data.hbrBtnHilite = ::GetSysColorBrush(COLOR_BTNHIGHLIGHT);
    data.hbrBtnShadow = ::GetSysColorBrush(COLOR_BTNSHADOW);
    data.hbrWindow = ::GetSysColorBrush(COLOR_WINDOW);
    Replace(data.brBtnFace, ::CreateSolidBrush(data.clrBtnFace));
    Replace(data.brBarFace, ::CreateSolidBrush(data.clrBarFace));
    Replace(data.brHilite, ::CreateSolidBrush(data.clrHilite));
    Replace(data.brBlack, ::CreateSolidBrush(data.clrBtnDkShadow));
    Replace(data.brActiveCaption, ::CreateSolidBrush(data.clrActiveCaption));
    Replace(data.brInactiveCaption, ::CreateSolidBrush(data.clrInactiveCaption));
    Replace(data.brWindow, ::CreateSolidBrush(data.clrWindow));
    if (data.m_nBitsPerPixel > 8) {
        Replace(data.brLight, ::CreateSolidBrush(Between(data.clrBtnFace, data.clrBtnHilite)));
    } else {
        const auto bitmap = static_cast<HBITMAP>(
            impl__CreateDitherBitmap_AFX_GLOBAL_DATA__IEAAPEAUHBITMAP____PEAUHDC_____Z(self, screen));
        Replace(data.brLight, ::CreatePatternBrush(bitmap));
        ::DeleteObject(bitmap);
    }

    // Black whatever their names say, as in Microsoft's library.
    for (CPen* pen : {&data.penHilite, &data.penBarFace, &data.penBarShadow})
        Replace(*pen, ::CreatePen(PS_SOLID, 1, black));

    // Both are drawn with the colours above.
    impl__CleanUp_CMenuImages__SAXXZ();
    impl__m_bSDParamsModified_CDockingManager__1HA = TRUE;
}

// Symbol: ?UpdateTextMetrics@AFX_GLOBAL_DATA@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateTextMetrics_AFX_GLOBAL_DATA__IEAAXXZ(void* self)
{
    auto& data = *GD(self);
    const ScreenDC screen;
    const auto measure = [&screen](int& height, int& width) {
        TEXTMETRICW metrics{};
        ::GetTextMetricsW(screen, &metrics);
        const int margin = metrics.tmHeight < 15 ? 2 : 5;
        height = metrics.tmHeight + margin;
        width = metrics.tmMaxCharWidth + margin;
    };
    const HGDIOBJ previous = data.fontRegular.GetSafeHandle() ?
        ::SelectObject(screen, data.fontRegular.GetSafeHandle()) : nullptr;
    if (!previous) AfxThrowInvalidArgException();
    measure(data.m_nTextHeightHorz, data.m_nTextWidthHorz);
    // Without a vertical font, the horizontal one counts for both.
    if (data.fontVert.GetSafeHandle()) ::SelectObject(screen, data.fontVert.GetSafeHandle());
    measure(data.m_nTextHeightVert, data.m_nTextWidthVert);
    ::SelectObject(screen, previous);
}
