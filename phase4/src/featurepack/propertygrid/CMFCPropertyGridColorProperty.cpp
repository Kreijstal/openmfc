// CMFCPropertyGridColorProperty — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, mfccore.cpp
//
// The retail 0x160-byte base is declared in afxmfc.h. The color tail below
// follows the shipping constructor (0xc4960) and destructor (0xc4b10).

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RetailControlDispatch.h"
#include "detail/RetailControlVftables.h"
#include "detail/FrameFamilyVtables.h"

#include <array>
#include <algorithm>

#include <cstddef>
#include <cstdlib>
#include <new>

namespace {

// Retail CArray<COLORREF,COLORREF> view; construction uses the native template.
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

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);
extern "C" void* MS_ABI impl___0CMFCMaskedEdit__QEAA_XZ(void*);
extern "C" void MS_ABI impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__Create_CEdit__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(CEdit*, DWORD, const RECT*, CWnd*, UINT);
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
extern "C" void* MS_ABI impl___0CMFCPropertyGridColorProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBKPEAVCPalette__PEB_W_K_Z(
    void* pThis, const CString* strName, const COLORREF* color, void* pPalette,
    const wchar_t* lpszDescr, unsigned long long dwData) {
    const COLORREF clr = *color;
    COleVariant varValue(static_cast<long>(clr));
    impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), strName, &varValue,
        lpszDescr, static_cast<DWORD_PTR>(dwData), nullptr, nullptr, nullptr);

    InstallControlVft(pThis, g_retailVft_CMFCPropertyGridColorProperty);
    static_cast<CMFCPropertyGridProperty*>(pThis)->m_dwFlags = 1;
    ColorPropertyTail* t = ColorTail(pThis);
    t->m_Color = clr;                                   // +0x160
    t->m_ColorOrig = clr;                               // +0x164
    new (&t->m_strAutoColor) CString();                 // +0x170
    new (&t->m_strOtherColor) CString();                // +0x178
    new(&t->m_Colors) CArray<COLORREF, COLORREF>();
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
    InstallControlVft(pThis, g_retailVft_CMFCPropertyGridColorProperty);
    ColorPropertyTail* t = ColorTail(pThis);
    using ColorArray = CArray<COLORREF, COLORREF>;
    reinterpret_cast<ColorArray*>(&t->m_Colors)->ColorArray::~ColorArray();
    t->m_strOtherColor.~CString();
    t->m_strAutoColor.~CString();
    impl___1CMFCPropertyGridProperty__UEAA_XZ(pThis);
}

// Retail mfc140u RVA 0xc5020.
// Symbol: ?AdjustInPlaceEditRect@CMFCPropertyGridColorProperty@@MEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridColorProperty__MEAAXAEAVCRect__0_Z(
    void* pThis, CRect* rectEdit, CRect* rectSpin) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pThis);
    auto* owner = property->m_pWndList;
    rectSpin->SetRectEmpty(); *rectEdit = property->m_Rect; rectEdit->DeflateRect(0, 2);
    int margin = owner->m_bMarkModifiedProperties && property->m_bIsModified ? owner->m_nBoldEditLeftMargin : owner->m_nEditLeftMargin;
    rectEdit->left = owner->m_nLeftColumnWidth + owner->m_rectList.left + property->m_Rect.Height() - margin + 5;
    RetailControlCall<void>(property, 32);
    rectEdit->right = property->m_rectButton.left;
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

extern "C" void* MS_ABI impl___0CMFCPopupMenu__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCPopupMenu__UEAA_XZ(void*);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void* MS_ABI impl___0CMFCColorBar__IEAA_AEBV__CArray_KK__KPEB_W11AEAV__CList_KK__HHHKIPEAVCMFCColorButton___Z(
    void*, const void*, COLORREF, const wchar_t*, const wchar_t*, const wchar_t*,
    void*, int, int, int, COLORREF, UINT, void*);
extern "C" void MS_ABI impl__EnableOtherButton_CMFCColorBar__QEAAXPEB_WHH_Z(void*, const wchar_t*, int, int);
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCColorBar__QEAAXPEB_WKH_Z(void*, const wchar_t*, unsigned long, int);
extern "C" void MS_ABI impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(CMFCPropertyGridProperty*);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCColorPopupMenu__UEBAPEAUCRuntimeClass__XZ(const void*);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCColorPopupMenu__MEBAPEBUAFX_MSGMAP__XZ(const void*);
extern "C" void MS_ABI impl___1CMFCColorPopupMenu__UEAA_XZ(void*);
extern "C" void* MS_ABI impl__CreateTearOffBar_CMFCColorPopupMenu__UEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z(
    void*, void*, unsigned int, const wchar_t*);

namespace {
// Retail inline popup constructor at 0xc4ce3..0xc4d49 and SetPropList at
// 0xc4d55. The embedded bar's owner pointer is bar+0x14f8.
struct ColorPopupStorage {
    unsigned char base[0x19c8];
    unsigned char bar[0x14f8];
    CMFCPropertyGridCtrl* owner;
    unsigned char barEnd[8];
    BOOL enabledInCustomizeMode;
};
static_assert(sizeof(CMFCPopupMenu) == 0x19c8, "popup base");
static_assert(offsetof(ColorPopupStorage, bar) == 0x19c8, "color bar");
static_assert(offsetof(ColorPopupStorage, owner) == 0x2ec0, "property list");
static_assert(offsetof(ColorPopupStorage, enabledInCustomizeMode) == 0x2ed0, "customize flag");
static_assert(sizeof(ColorPopupStorage) == 0x2ed8, "color popup size");

static void* MS_ABI ColorPopupMenuBar(void* popup) {
    // Retail inline RVA 0x27f80.
    return static_cast<ColorPopupStorage*>(popup)->bar;
}
static void* MS_ABI DeleteColorPopup(void* popup, unsigned int flags) {
    impl___1CMFCColorPopupMenu__UEAA_XZ(popup);
    // Retail 0x27fad: bit 2 selects the no-op sized delete at 0x27d0.
    if ((flags & 5u) == 1u) impl___3_YAXPEAX_Z(popup);
    return popup;
}
}

void* const* RetailColorPopupVft() {
    // Retail tables 0x2e13d0 / 0x2f85b0 differ only in these five slots.
    static const std::array<void*, 135> table = [] {
        std::array<void*, 135> result;
        std::copy_n(g_retailVft_CMFCPopupMenu, result.size(), result.begin());
        result[0] = reinterpret_cast<void*>(&impl__GetRuntimeClass_CMFCColorPopupMenu__UEBAPEAUCRuntimeClass__XZ);
        result[1] = reinterpret_cast<void*>(&DeleteColorPopup);
        result[12] = reinterpret_cast<void*>(&impl__GetMessageMap_CMFCColorPopupMenu__MEBAPEBUAFX_MSGMAP__XZ);
        result[116] = reinterpret_cast<void*>(&ColorPopupMenuBar);
        result[129] = reinterpret_cast<void*>(&impl__CreateTearOffBar_CMFCColorPopupMenu__UEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z);
        return result;
    }();
    return table.data();
}

// Symbol: ?OnClickButton@CMFCPropertyGridColorProperty@@UEAAXVCPoint@@@Z
// Retail mfc140u RVA 0xc4c60; the input point is unused.
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z(
    void* pThis, CPoint /*point*/) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pThis);
    auto* tail = ColorTail(pThis);
    property->m_bButtonIsDown = TRUE;
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(property);
    CList<COLORREF, COLORREF> documentColors;
    auto* popup = static_cast<ColorPopupStorage*>(impl___2_YAPEAX_K_Z(sizeof(ColorPopupStorage)));
    if (popup) {
        try {
            impl___0CMFCPopupMenu__QEAA_XZ(popup);
        } catch (...) {
            impl___3_YAXPEAX_Z(popup);
            throw;
        }
        InstallControlVft(popup, RetailColorPopupVft());
        try {
            impl___0CMFCColorBar__IEAA_AEBV__CArray_KK__KPEB_W11AEAV__CList_KK__HHHKIPEAVCMFCColorButton___Z(
                popup->bar, &tail->m_Colors, tail->m_Color, nullptr, nullptr, nullptr,
                &documentColors, tail->m_nColumnsNumber, -1, -1, tail->m_ColorAutomatic, UINT(-1), nullptr);
        } catch (...) {
            impl___1CMFCPopupMenu__UEAA_XZ(popup);
            impl___3_YAXPEAX_Z(popup);
            throw;
        }
        popup->enabledInCustomizeMode = FALSE;
    }
    tail->m_pPopup = popup;
    popup->owner = property->m_pWndList;
    if (!tail->m_strOtherColor.IsEmpty()) {
        impl__EnableOtherButton_CMFCColorBar__QEAAXPEB_WHH_Z(
            popup->bar, tail->m_strOtherColor, !tail->m_bStdColorDlg, TRUE);
    }
    if (!tail->m_strAutoColor.IsEmpty()) {
        impl__EnableAutomaticButton_CMFCColorBar__QEAAXPEB_WKH_Z(
            popup->bar, tail->m_strAutoColor, tail->m_ColorAutomatic, TRUE);
    }
    auto* owner = property->m_pWndList;
    POINT position = {owner->m_nLeftColumnWidth + owner->m_rectList.left + 1,
                      property->m_rectButton.bottom + 1};
    ::ClientToScreen(owner->m_hWnd, &position);
    if (!RetailControlCall<BOOL>(tail->m_pPopup, 134, owner, position.x, position.y,
                                 static_cast<HMENU>(nullptr), FALSE, FALSE)) {
        tail->m_pPopup = nullptr;
    } else {
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(RetailControlCall<CWnd*>(tail->m_pPopup, 116));
    }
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
// fails; here FillRect just receives a NULL brush. (2) The base OnDrawValue
// thunk calls FormatProperty virtually through the OpenMFC base vptr (see the
// ctor's DEVIATION 2), so the text it draws comes from the base FormatProperty
// and not from this class's hex formatter.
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

// Retail mfc140u RVA 0xc4e70.
// Symbol: ?OnEdit@CMFCPropertyGridColorProperty@@UEAAHPEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridColorProperty__UEAAHPEAUtagPOINT___Z(
    void* pThis, POINT* lptClick) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pThis);
    auto* owner = property->m_pWndList;
    property->m_pWndInPlace = nullptr;
    CRect rect(0, 0, 0, 0), spin(0, 0, 0, 0);
    RetailControlCall<void>(property, 33, &rect, &spin);
    auto* edit = static_cast<CEdit*>(impl___0CMFCMaskedEdit__QEAA_XZ(impl___2_YAPEAX_K_Z(0x128)));
    impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(edit, L"01234567890ABCDEFabcdef");
    impl__Create_CEdit__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(edit, property->m_bEnabled ? 0x50000000 : 0x50000800, static_cast<const RECT*>(rect), owner, 3);
    property->m_pWndInPlace = edit;
    CString text = RetailControlString(property, 11);
    ::SetWindowTextW(edit->m_hWnd, text);
    HFONT font = property->m_bIsModified && owner->m_bMarkModifiedProperties ? HFONT(owner->m_fontBold.m_hObject) : HFONT(::SendMessageW(owner->m_hWnd, WM_GETFONT, 0, 0));
    ::SendMessageW(edit->m_hWnd, WM_SETFONT, WPARAM(font), TRUE);
    ::SetFocus(edit->m_hWnd);
    property->m_bInPlaceEdit = TRUE;
    return TRUE;
}

// Retail mfc140u RVA 0xc53a0.
// Symbol: ?OnUpdateValue@CMFCPropertyGridColorProperty@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(void* pThis) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pThis);
    if (!property->m_pWndInPlace) return FALSE;
    HWND edit = property->m_pWndInPlace->m_hWnd;
    int count = ::GetWindowTextLengthW(edit);
    if (count) {
        std::wstring text(count + 1, L'\0'); ::GetWindowTextW(edit, &text[0], count + 1);
        unsigned int red = 0, green = 0, blue = 0;
        swscanf(text.c_str(), L"%2x%2x%2x", &red, &green, &blue);
        auto* tail = ColorTail(pThis); COLORREF previous = tail->m_Color;
        tail->m_Color = RGB(BYTE(red), BYTE(green), BYTE(blue));
        if (previous != tail->m_Color) RetailControlCall<void>(property->m_pWndList, 95, property);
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
// DEVIATIONS: in OpenMFC's base, m_varValue is a protected member of a
// different layout and cannot be reached from this free function, so the
// value is stored through the base SetValue thunk; that thunk also refreshes
// the owning grid (TouchPropertyGridCtrl), which stands in for retail's
// InvalidateRect/UpdateWindow pair (OpenMFC does not model m_Rect), and
// recomputes the base's modified flag, which retail's SetColor does not touch.
// The in-place branch is absent because OpenMFC never creates m_pWndInPlace.
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void* pThis, unsigned long color) {
    ColorTail(pThis)->m_Color = color;
    COleVariant varValue(static_cast<long>(color));
    impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), &varValue);
}

// Symbol: ?SetColumnsNumber@CMFCPropertyGridColorProperty@@QEAAXH@Z
// Transcribed from retail entry RVA 0xc52e0 (mfc140u): m_nColumnsNumber = nColumnsNumber (+0x1b0).
extern "C" void MS_ABI impl__SetColumnsNumber_CMFCPropertyGridColorProperty__QEAAXH_Z(void* pThis, int nColumnsNumber) {
    ColorTail(pThis)->m_nColumnsNumber = nColumnsNumber;
}
