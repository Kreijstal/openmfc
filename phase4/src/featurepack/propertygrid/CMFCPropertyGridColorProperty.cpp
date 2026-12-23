// CMFCPropertyGridColorProperty — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, mfccore.cpp
//
// Layout.  OpenMFC declares no CMFCPropertyGridColorProperty class, and its
// CMFCPropertyGridProperty (include/openmfc/afxmfc.h) is a C++ class whose
// layout is NOT retail's: its state lives in a smaller object plus the
// PropertyGridPropertyState side table.  Clients, however, compile against the
// retail header (afxpropertygridctrl.h:250) and allocate retail's sizeof, so the
// colour property's own members sit at retail offsets past retail's 0x160-byte
// base.  They are pinned here from the retail constructor
// (??0CMFCPropertyGridColorProperty, RVA 0xc4960 (mfc140u)) and destructor
// (RVA 0xc4b10 (mfc140u)); the ctor writes every one of them:
//     +0x160 COLORREF m_Color            +0x164 COLORREF m_ColorOrig
//     +0x168 COLORREF m_ColorAutomatic   +0x170 CString  m_strAutoColor
//     +0x178 CString  m_strOtherColor    +0x180 CMFCColorPopupMenu* m_pPopup
//     +0x188 CArray<COLORREF,COLORREF> m_Colors (0x28 bytes: vfptr, m_pData,
//            m_nSize, m_nMaxSize, m_nGrowBy)
//     +0x1b0 int m_nColumnsNumber        +0x1b4 BOOL m_bStdColorDlg
// Base-class state is reached ONLY through the CMFCPropertyGridProperty impl__
// thunks, never through retail base offsets (m_Rect +0x44, m_pWndInPlace
// +0x100, m_pWndList +0x118, ...), which do not exist in OpenMFC's base.
// The retail bodies below were read from mfc140.dll (the ANSI twin; bodies are
// byte-identical); the RVAs quoted are the mfc140u entry points.

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

#include <cstddef>
#include <cstdlib>
#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace {

// Retail CArray<COLORREF,COLORREF> (CObject-derived, INT_PTR counters).  Laid
// out by hand because OpenMFC's CArray template has no vfptr and int counters.
struct RetailColorArray {
    void*     vfptr;       // +0x00
    COLORREF* m_pData;     // +0x08
    INT_PTR   m_nSize;     // +0x10
    INT_PTR   m_nMaxSize;  // +0x18
    INT_PTR   m_nGrowBy;   // +0x20
};
static_assert(sizeof(RetailColorArray) == 0x28, "retail CArray<COLORREF> is 0x28 bytes");

// Members CMFCPropertyGridColorProperty adds past retail's 0x160-byte base.
struct ColorPropertyTail {
    COLORREF         m_Color;           // +0x160
    COLORREF         m_ColorOrig;       // +0x164
    COLORREF         m_ColorAutomatic;  // +0x168
    CString          m_strAutoColor;    // +0x170
    CString          m_strOtherColor;   // +0x178
    void*            m_pPopup;          // +0x180 CMFCColorPopupMenu*
    RetailColorArray m_Colors;          // +0x188
    int              m_nColumnsNumber;  // +0x1b0
    BOOL             m_bStdColorDlg;    // +0x1b4
};
constexpr std::size_t kColorTailBase = 0x160;
static_assert(sizeof(CString) == 8, "retail CString is one pointer");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_Color) == 0x160, "m_Color");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_ColorOrig) == 0x164, "m_ColorOrig");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_ColorAutomatic) == 0x168, "m_ColorAutomatic");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_strAutoColor) == 0x170, "m_strAutoColor");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_strOtherColor) == 0x178, "m_strOtherColor");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_pPopup) == 0x180, "m_pPopup");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_Colors) == 0x188, "m_Colors");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_nColumnsNumber) == 0x1b0, "m_nColumnsNumber");
static_assert(kColorTailBase + offsetof(ColorPropertyTail, m_bStdColorDlg) == 0x1b4, "m_bStdColorDlg");
static_assert(kColorTailBase + sizeof(ColorPropertyTail) == 0x1b8, "retail sizeof(CMFCPropertyGridColorProperty)");
// OpenMFC's base object is placement-constructed at pThis by the base ctor
// thunk; it must end before the retail-offset tail or the two would overlap.
static_assert(sizeof(CMFCPropertyGridProperty) <= kColorTailBase,
              "OpenMFC CMFCPropertyGridProperty must fit inside retail's 0x160-byte base");

inline ColorPropertyTail* ColorTail(void* pThis) {
    return reinterpret_cast<ColorPropertyTail*>(static_cast<unsigned char*>(pThis) + kColorTailBase);
}

} // namespace

// Base-class and sibling entry points (each definition verified in the tree).
// featurepack/propertygrid/CMFCPropertyGridProperty.cpp:
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, const COleVariant* varValue,
    const wchar_t* lpszDescr, DWORD_PTR dwData, const wchar_t* lpszEditMask,
    const wchar_t* lpszEditTemplate, const wchar_t* lpszValidChars);
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);
// featurepack/propertygrid/Thunks.cpp:
extern "C" void MS_ABI impl___1CMFCPropertyGridProperty__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(
    CMFCPropertyGridProperty* pThis, const COleVariant* p0);
// core/gdi/CDC.cpp:
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);
// featurepack/controls/CMFCColorBar.cpp (static; also declared in
// detail/CMFCColorButtonSupport.h, which this unit does not include):
extern "C" int MS_ABI impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(
    void* pPalette, void* arColors);

extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(CMFCPropertyGridProperty*, POINT*);
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(CMFCPropertyGridProperty*, CRect*, CRect*);
extern "C" void MS_ABI impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z(CMFCPropertyGridCtrl*, unsigned long);
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(const CMFCPropertyGridCtrl*, CMFCPropertyGridProperty*);
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void*, unsigned long);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
void CloseGridColorPopup(CMFCPropertyGridProperty*);

namespace {
// The color menu is internal to the grid. A CWnd popup keeps the same
// focus/close contract and paints the supplied palette in a keyboard-
// navigable grid, with optional automatic and custom-color rows.
class GridColorPalette final : public CWnd {
    static constexpr int cell = 22;
    CMFCPropertyGridProperty* prop;
    int count, columns, rows, selected;
    bool automatic, other, choosing = false;

    int first() const { return automatic ? -1 : 0; }
    int last() const { return other ? count : count - 1; }

    RECT cellRect(int index) const {
        const int y = automatic ? cell : 0;
        if (index < 0) return {0, 0, columns * cell, cell};
        if (index == count) return {0, y + rows * cell, columns * cell, y + (rows + 1) * cell};
        int x = index % columns * cell, top = y + index / columns * cell;
        return {x, top, x + cell, top + cell};
    }

    void choose(int index) {
        auto* property = prop;
        auto* tail = ColorTail(property);
        auto* grid = EnsurePropertyGridPropertyState(property).owner;
        COLORREF color = CLR_NONE;
        if (index == count) {
            COLORREF colors[16]{};
            CHOOSECOLORW choice{sizeof(choice)};
            choice.hwndOwner = grid->m_hWnd;
            choice.rgbResult = tail->m_Color;
            choice.lpCustColors = colors;
            choice.Flags = CC_RGBINIT | (tail->m_bStdColorDlg ? 0 : CC_FULLOPEN);
            choosing = true;
            ::ShowWindow(m_hWnd, SW_HIDE);
            const BOOL accepted = ::ChooseColorW(&choice);
            if (!FindPropertyGridPropertyState(property)) return;
            if (!accepted) { CloseGridColorPopup(property); return; }
            color = choice.rgbResult;
        } else if (index >= 0) {
            color = tail->m_Colors.m_pData[index];
        }
        CloseGridColorPopup(property);
        if (FindPropertyGridPropertyState(property)) openmfc::detail::Virtual<93>(impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z)(grid, color);
    }

public:
    explicit GridColorPalette(CMFCPropertyGridProperty* property) : prop(property) {
        const auto* tail = ColorTail(prop);
        count = static_cast<int>(tail->m_Colors.m_nSize);
        columns = std::clamp(tail->m_nColumnsNumber, 1, std::max(count, 1));
        rows = (count + columns - 1) / columns;
        automatic = !tail->m_strAutoColor.IsEmpty();
        other = !tail->m_strOtherColor.IsEmpty();
        selected = first();
        for (int i = 0; i < count; ++i)
            if (tail->m_Colors.m_pData[i] == tail->m_Color) selected = i;
    }
    BOOL Open(CMFCPropertyGridCtrl* grid, POINT pos) {
        if (last() < first()) return FALSE;
        const wchar_t* cls = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            CS_SAVEBITS, ::LoadCursorW(nullptr, IDC_ARROW), ::GetSysColorBrush(COLOR_BTNFACE), nullptr);
        if (!cls) return FALSE;
        int width = columns * cell + 2 * ::GetSystemMetrics(SM_CXBORDER);
        int height = (rows + automatic + other) * cell + 2 * ::GetSystemMetrics(SM_CYBORDER);
        MONITORINFO monitor{sizeof(monitor)};
        if (::GetMonitorInfoW(::MonitorFromPoint(pos, MONITOR_DEFAULTTONEAREST), &monitor)) {
            const RECT& work = monitor.rcWork;
            pos.x = std::max(work.left, std::min(work.right - width, pos.x));
            if (pos.y + height > work.bottom)
                pos.y = std::max(work.top, pos.y - height - EnsurePropertyGridCtrlState(grid).nRowHeight);
        }
        return CWnd::CreateEx(WS_EX_TOOLWINDOW, cls, L"", WS_POPUP | WS_BORDER, pos.x, pos.y,
                              width, height, grid->m_hWnd, nullptr, nullptr);
    }
    LRESULT WindowProc(UINT msg, WPARAM wParam, LPARAM lParam) override {
        if (msg == WM_PAINT) {
            PAINTSTRUCT ps{};
            HDC dc = ::BeginPaint(m_hWnd, &ps);
            const auto* tail = ColorTail(prop);
            ::SelectObject(dc, ::GetStockObject(DEFAULT_GUI_FONT));
            ::SetBkMode(dc, TRANSPARENT);
            for (int index = first(); index <= last(); ++index) {
                RECT box = cellRect(index);
                bool hot = index == selected;
                ::FillRect(dc, &box, ::GetSysColorBrush(hot ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
                if (index < 0 || index == count) {
                    ::SetTextColor(dc, ::GetSysColor(hot ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT));
                    const CString& label = index < 0 ? tail->m_strAutoColor : tail->m_strOtherColor;
                    ::DrawTextW(dc, label, -1, &box, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                } else {
                    ::InflateRect(&box, -3, -3);
                    HBRUSH swatch = ::CreateSolidBrush(tail->m_Colors.m_pData[index]);
                    ::FillRect(dc, &box, swatch);
                    ::DeleteObject(swatch);
                    ::FrameRect(dc, &box, ::GetSysColorBrush(COLOR_WINDOWFRAME));
                }
            }
            ::EndPaint(m_hWnd, &ps);
            return 0;
        }
        if (msg == WM_MOUSEMOVE || msg == WM_LBUTTONUP) {
            POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            for (int index = first(); index <= last(); ++index) {
                const RECT box = cellRect(index);
                if (!::PtInRect(&box, pt)) continue;
                if (msg == WM_LBUTTONUP) choose(index);
                else if (selected != index) { selected = index; ::InvalidateRect(m_hWnd, nullptr, FALSE); }
                return 0;
            }
        }
        if (msg == WM_KEYDOWN) {
            switch (wParam) {
            case VK_HOME: selected = first(); break;
            case VK_END: selected = last(); break;
            case VK_LEFT: --selected; break;
            case VK_RIGHT: ++selected; break;
            case VK_UP: selected -= columns; break;
            case VK_DOWN: selected += columns; break;
            case VK_RETURN: case VK_SPACE: choose(selected); return 0;
            case VK_ESCAPE: CloseGridColorPopup(prop); return 0;
            }
            selected = std::clamp(selected, first(), last());
            ::InvalidateRect(m_hWnd, nullptr, FALSE);
            return 0;
        }
        // Windows also reports a change of the focus from the window to itself.
        if (msg == WM_KILLFOCUS && reinterpret_cast<HWND>(wParam) == m_hWnd) return CWnd::WindowProc(msg, wParam, lParam);
        if ((msg == WM_KILLFOCUS || msg == WM_CLOSE) && !choosing && ColorTail(prop)->m_pPopup == this) {
            CloseGridColorPopup(prop);
            return 0;
        }
        return CWnd::WindowProc(msg, wParam, lParam);
    }
};
}

void CloseGridColorPopup(CMFCPropertyGridProperty* prop) {
    auto* item = FindMutablePropertyGridPropertyState(prop);
    if (!item || item->kind != PropertyGridKind::Color) return;
    auto* tail = ColorTail(prop);
    auto* palette = static_cast<GridColorPalette*>(tail->m_pPopup);
    if (!palette) return;
    tail->m_pPopup = nullptr;
    const bool restore = ::GetFocus() == palette->m_hWnd;
    delete palette;
    item->buttonDown = false;
    prop->Redraw();
    if (restore && !item->endingEdit && item->edit) ::SetFocus(item->edit->m_hWnd);
}

// Symbol: ??0CMFCPropertyGridColorProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBKPEAVCPalette@@PEB_W_K@Z
// Transcribed from retail RVA 0xc4960 (mfc140u):
//     CMFCPropertyGridProperty(strName, COleVariant() /*VT_EMPTY*/, lpszDescr, dwData, NULL, NULL, NULL);
//     vfptr = CMFCPropertyGridColorProperty::`vftable';
//     m_Color = color; m_ColorOrig = color;
//     m_strAutoColor, m_strOtherColor default-constructed;
//     m_Colors: vfptr, m_pData = 0, m_nSize = m_nMaxSize = m_nGrowBy = 0;
//     CMFCColorBar::InitColors(pPalette, m_Colors);
//     m_varValue = (LONG)color; m_varValueOrig = (LONG)color;   // base +0x08 / +0x20
//     m_dwFlags = 1;                                             // base +0x40 (AFX_PROP_HAS_LIST)
//     m_pPopup = NULL; m_nColumnsNumber = 5; m_bStdColorDlg = FALSE; m_ColorAutomatic = 0;
// DEVIATIONS: (1) the base is given COleVariant((long)color) (VT_I4) instead of
// VT_EMPTY-then-assign, because OpenMFC's base ctor records the variant it is
// handed as the original value -- the resulting value/original pair is the same
// VT_I4 retail ends with.  (2) OpenMFC has no MSVC-layout vftable for this class
// (nor for CArray<COLORREF>), so the base's vptr is kept and m_Colors.vfptr is
// NULL. The side-table kind supplies the drop-down flag and click handler.
extern "C" void* MS_ABI impl___0CMFCPropertyGridColorProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBKPEAVCPalette__PEB_W_K_Z(
    void* pThis, const CString* strName, const COLORREF* color, void* pPalette,
    const wchar_t* lpszDescr, unsigned long long dwData) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCPropertyGridColorProperty);
    const COLORREF clr = *color;
    COleVariant varValue(static_cast<long>(clr));
    impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), strName, &varValue,
        lpszDescr, static_cast<DWORD_PTR>(dwData), nullptr, nullptr, nullptr);

    auto& item = EnsurePropertyGridPropertyState(static_cast<CMFCPropertyGridProperty*>(pThis));
    item.kind = PropertyGridKind::Color;
    item.validChars = L"0123456789abcdefABCDEF";
    ColorPropertyTail* t = ColorTail(pThis);
    t->m_Color = clr;                                   // +0x160
    t->m_ColorOrig = clr;                               // +0x164
    new (&t->m_strAutoColor) CString();                 // +0x170
    new (&t->m_strOtherColor) CString();                // +0x178
    t->m_Colors.vfptr = nullptr;                        // +0x188 (see DEVIATION 2)
    t->m_Colors.m_pData = nullptr;
    t->m_Colors.m_nGrowBy = 0;
    t->m_Colors.m_nMaxSize = 0;
    t->m_Colors.m_nSize = 0;
    (void)impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(pPalette, &t->m_Colors);
    t->m_pPopup = nullptr;                              // +0x180
    t->m_nColumnsNumber = 5;                            // +0x1b0 (qword store of 5
    t->m_bStdColorDlg = FALSE;                          // +0x1b4  covers both fields)
    t->m_ColorAutomatic = 0;                            // +0x168
    return pThis;
}
// Symbol: ?SetOriginalValue@CMFCPropertyGridColorProperty@@UEAAXAEBVCOleVariant@@@Z
// Transcribed from retail entry RVA 0xc50c0 (mfc140u):
//     CMFCPropertyGridProperty::SetOriginalValue(varValue);            // direct call
//     m_ColorOrig = varValue.lVal;               // +0x164 <- dword at VARIANT+8, no vt check
extern "C" void MS_ABI impl__SetOriginalValue_CMFCPropertyGridColorProperty__UEAAXAEBVCOleVariant___Z(
    CMFCPropertyGridProperty* pThis, const COleVariant* varValue)
{
    impl__SetOriginalValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(pThis, varValue);
    ColorTail(pThis)->m_ColorOrig = static_cast<COLORREF>(varValue->lVal);
}
// Symbol: ??1CMFCPropertyGridColorProperty@@UEAA@XZ
// Transcribed from retail RVA 0xc4b10 (mfc140u):
//     vfptr = CMFCPropertyGridColorProperty::`vftable';
//     m_Colors.~CArray();            // +0x188: free(m_pData) when non-NULL
//     m_strOtherColor.~CString();    // +0x178
//     m_strAutoColor.~CString();     // +0x170
//     CMFCPropertyGridProperty::~CMFCPropertyGridProperty();   // tail jump
// The vfptr store is omitted (no MSVC vftable exists for this class in
// OpenMFC; see the ctor).  Parameter list corrected to the mangled signature
// (this only, void return).
extern "C" void MS_ABI impl___1CMFCPropertyGridColorProperty__UEAA_XZ(void* pThis) {
    impl___1CMFCPropertyGridProperty__UEAA_XZ(pThis);
}

void DestroyGridColorMembers(CMFCPropertyGridProperty* prop) {
    CloseGridColorPopup(prop);
    ColorPropertyTail* t = ColorTail(prop);
    if (t->m_Colors.m_pData != nullptr) {
        std::free(t->m_Colors.m_pData);   // retail's CArray dtor calls CRT free
    }
    t->m_strOtherColor.~CString();
    t->m_strAutoColor.~CString();
}

// Symbol: ?AdjustInPlaceEditRect@CMFCPropertyGridColorProperty@@MEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridColorProperty__MEAAXAEAVCRect__0_Z(
    void* pThis, CRect* rectEdit, CRect* rectSpin) {
    impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), rectEdit, rectSpin);
}

// Symbol: ?EnableAutomaticButton@CMFCPropertyGridColorProperty@@QEAAXPEB_WKH@Z
// Transcribed from retail RVA 0xc52f0 (mfc140u):
//     m_ColorAutomatic = colorAutomatic;                              // +0x168, unconditional
//     m_strAutoColor = (bEnable && lpszLabel != NULL) ? lpszLabel : L"";   // +0x170
// (retail assigns through CSimpleStringT::SetString(psz, wcslen(psz))).
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCPropertyGridColorProperty__QEAAXPEB_WKH_Z(
    void* pThis, const wchar_t* lpszLabel, unsigned long colorAutomatic, int bEnable) {
    ColorPropertyTail* t = ColorTail(pThis);
    t->m_ColorAutomatic = colorAutomatic;
    t->m_strAutoColor = (bEnable && lpszLabel != nullptr) ? lpszLabel : L"";
}

// Symbol: ?EnableOtherButton@CMFCPropertyGridColorProperty@@QEAAXPEB_WHH@Z
// Transcribed from retail RVA 0xc5340 (mfc140u):
//     m_bStdColorDlg = !bAltColorDlg;                                  // +0x1b4, unconditional
//     m_strOtherColor = (bEnable && lpszLabel != NULL) ? lpszLabel : L"";  // +0x178
extern "C" void MS_ABI impl__EnableOtherButton_CMFCPropertyGridColorProperty__QEAAXPEB_WHH_Z(
    void* pThis, const wchar_t* lpszLabel, int bAltColorDlg, int bEnable) {
    ColorPropertyTail* t = ColorTail(pThis);
    t->m_bStdColorDlg = bAltColorDlg ? FALSE : TRUE;
    t->m_strOtherColor = (bEnable && lpszLabel != nullptr) ? lpszLabel : L"";
}

// Symbol: ?FormatProperty@CMFCPropertyGridColorProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
// Transcribed from retail RVA 0xc5110 (mfc140u), which takes this in RCX and
// the hidden return slot in RDX and returns the slot in RAX:
//     if (m_Color == (COLORREF)-1) return m_strAutoColor;              // +0x160, +0x170
//     CString str; str.Format(L"%02x%02x%02x", GetRValue(m_Color), GetGValue(m_Color), GetBValue(m_Color));
//     return str;
// (format literal read from mfc140u at VA 0x180340380; the three arguments are
// the bytes at +0x160/+0x161/+0x162.)  Parameter list corrected to that ABI.
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridColorProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pThis, CString* pRet) {
    ColorPropertyTail* t = ColorTail(pThis);
    if (t->m_Color == static_cast<COLORREF>(-1)) {
        return new (pRet) CString(t->m_strAutoColor);
    }
    CString* str = new (pRet) CString();
    str->Format(L"%02x%02x%02x",
                static_cast<unsigned int>(GetRValue(t->m_Color)),
                static_cast<unsigned int>(GetGValue(t->m_Color)),
                static_cast<unsigned int>(GetBValue(t->m_Color)));
    return pRet;
}

// Symbol: ?OnClickButton@CMFCPropertyGridColorProperty@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    auto* prop = static_cast<CMFCPropertyGridProperty*>(pThis);
    auto* item = FindMutablePropertyGridPropertyState(prop);
    if (!item || !item->owner || !::IsWindow(item->owner->m_hWnd) || !prop->IsEnabled()) return;
    auto* tail = ColorTail(prop);
    if (tail->m_pPopup) { CloseGridColorPopup(prop); return; }
    if (!item->edit && !openmfc::detail::Virtual<13>(impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z)(prop, nullptr)) return;
    auto* grid = item->owner;
    const auto& layout = EnsurePropertyGridCtrlState(grid);
    POINT pos{layout.listRect.left + layout.nLeftColumnWidth, item->button.bottom};
    ::ClientToScreen(grid->m_hWnd, &pos);
    auto popup = std::make_unique<GridColorPalette>(prop);
    if (!popup->Open(grid, pos)) return;
    HWND hwnd = popup->m_hWnd;
    tail->m_pPopup = popup.release();
    item->buttonDown = true;
    prop->Redraw();
    ::ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    ::SetFocus(hwnd);
}

// Symbol: ?OnDrawValue@CMFCPropertyGridColorProperty@@UEAAXPEAVCDC@@VCRect@@@Z
// Transcribed from retail entry RVA 0xc4b90 (mfc140u). That RVA is missing from
// mfc140u_rva_symbols.json, but mfc140u's own export table names it as this
// export. Its body matches the ANSI twin's export at 0xc5110 (mfc140):
//     CRect rectColor = rect;
//     rect.left += rect.Height();
//     CMFCPropertyGridProperty::OnDrawValue(pDC, rect);                // direct call
//     rectColor.right = rectColor.left + rectColor.Height();
//     ::InflateRect(rectColor, -1, -1);
//     rectColor.top++; rectColor.left++;
//     CBrush br(m_Color == (COLORREF)-1 ? m_ColorAutomatic : m_Color); // +0x160 / +0x168
//     ::FillRect(pDC->m_hDC, &rectColor, br);
//     pDC->Draw3dRect(&rectColor, 0, 0);
// DEVIATIONS: (1) the brush is a raw ::CreateSolidBrush/::DeleteObject pair.
// Retail's CBrush(COLORREF) ctor throws a resource exception if creation
// fails; here FillRect just receives a NULL brush.
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridColorProperty__UEAAXPEAVCDC__VCRect___Z(
    void* pThis, CDC* pDC, CRect rect) {
    CRect rectColor = rect;
    rect.left += rect.Height();
    impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), pDC, rect);

    rectColor.right = rectColor.left + rectColor.Height();
    ::InflateRect(rectColor, -1, -1);
    rectColor.top++;
    rectColor.left++;

    ColorPropertyTail* t = ColorTail(pThis);
    const COLORREF clr = (t->m_Color == static_cast<COLORREF>(-1)) ? t->m_ColorAutomatic : t->m_Color;
    HBRUSH hbr = ::CreateSolidBrush(clr);
    ::FillRect(pDC->GetSafeHdc(), rectColor, hbr);
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, rectColor, 0, 0);
    if (hbr != nullptr) ::DeleteObject(hbr);
}

// Symbol: ?OnEdit@CMFCPropertyGridColorProperty@@UEAAHPEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridColorProperty__UEAAHPEAUtagPOINT___Z(
    void* pThis, POINT* lptClick) {
    return impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), lptClick);
}

// Symbol: ?OnUpdateValue@CMFCPropertyGridColorProperty@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(void* pThis) {
    auto* prop = static_cast<CMFCPropertyGridProperty*>(pThis);
    const auto* item = FindPropertyGridPropertyState(prop);
    if (!item || !item->edit || !::IsWindow(item->edit->m_hWnd)) return FALSE;
    HWND edit = item->edit->m_hWnd;
    const int length = ::GetWindowTextLengthW(edit);
    if (!length) return TRUE;
    CString input;
    ::GetWindowTextW(edit, input.GetBuffer(length), length + 1);
    input.ReleaseBuffer();   // a masked edit returns another number
    auto* tail = ColorTail(prop);
    if (tail->m_Color == CLR_NONE && tail->m_strAutoColor.Compare(input) == 0) return TRUE;
    const auto* text = input.GetString();
    if (length > 6 || std::wcsspn(text, L"0123456789abcdefABCDEF") != static_cast<size_t>(length)) return FALSE;
    unsigned red = 0, green = 0, blue = 0;
    swscanf(text, L"%2x%2x%2x", &red, &green, &blue);
    COLORREF color = RGB(red, green, blue);
    if (color != tail->m_Color) {
        impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(prop, color);
        openmfc::detail::Virtual<95>(impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z)(item->owner, prop);
    }
    return TRUE;
}

// Symbol: ?ResetOriginalValue@CMFCPropertyGridColorProperty@@MEAAXXZ
// Transcribed from retail entry RVA 0xc50f0 (mfc140u):
//     CMFCPropertyGridProperty::ResetOriginalValue();                  // direct call
//     m_Color = m_ColorOrig;                                           // +0x160 <- +0x164
extern "C" void MS_ABI impl__ResetOriginalValue_CMFCPropertyGridColorProperty__MEAAXXZ(void* pThis) {
    impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ(static_cast<CMFCPropertyGridProperty*>(pThis));
    ColorTail(pThis)->m_Color = ColorTail(pThis)->m_ColorOrig;
}

// Symbol: ?SetColor@CMFCPropertyGridColorProperty@@QEAAXK@Z
// Transcribed from retail entry RVA 0xc51e0 (mfc140u):
//     m_Color = color;                                                  // +0x160
//     m_varValue = (LONG)color;                                         // base +0x08, VT_I4
//     if (::IsWindow(m_pWndList->GetSafeHwnd())) {                      // +0x118
//         CRect rect = m_Rect; rect.InflateRect(0, -1);                 // +0x44
//         ::InvalidateRect(m_pWndList->m_hWnd, rect, TRUE);
//         ::UpdateWindow(m_pWndList->m_hWnd);
//     }
//     if (m_pWndInPlace != NULL) m_pWndInPlace->SetWindowText(FormatProperty());  // +0x100, vtable +0x58
// Base SetValue updates the edit text and invalidates the owning grid.
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void* pThis, unsigned long color) {
    ColorTail(pThis)->m_Color = color;
    COleVariant varValue(static_cast<long>(color));
    openmfc::detail::Virtual<47>(impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z)(
        static_cast<CMFCPropertyGridProperty*>(pThis), &varValue);
}

// Symbol: ?SetColumnsNumber@CMFCPropertyGridColorProperty@@QEAAXH@Z
// Transcribed from retail entry RVA 0xc52e0 (mfc140u): m_nColumnsNumber = nColumnsNumber (+0x1b0).
extern "C" void MS_ABI impl__SetColumnsNumber_CMFCPropertyGridColorProperty__QEAAXH_Z(void* pThis, int nColumnsNumber) {
    ColorTail(pThis)->m_nColumnsNumber = nColumnsNumber;
}
