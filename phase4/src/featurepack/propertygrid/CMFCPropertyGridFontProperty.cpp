// CMFCPropertyGridFontProperty — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

#include <cstddef>
#include <cstring>
#include <cwchar>
#include <new>

namespace {
// Retail members past the 0x160-byte base (afxpropertygridctrl.h:356 order:
// LOGFONT m_lf; LOGFONT m_lfOrig; DWORD_PTR m_dwFontDialogFlags; COLORREF m_Color),
// pinned by the ctor (RVA 0xc59f0) and OnClickButton (RVA 0xc5ba0, which reads
// the dialog flags as a dword at +0x218 and m_Color at +0x220), both mfc140u.
struct FontPropertyTail {
    LOGFONTW  m_lf;                 // +0x160
    LOGFONTW  m_lfOrig;             // +0x1bc
    DWORD_PTR m_dwFontDialogFlags;  // +0x218
    COLORREF  m_Color;              // +0x220
};
static_assert(sizeof(LOGFONTW) == 0x5c, "retail LOGFONTW size");
static_assert(offsetof(FontPropertyTail, m_lfOrig) == 0x5c, "m_lfOrig at +0x1bc");
static_assert(offsetof(FontPropertyTail, m_dwFontDialogFlags) == 0xb8, "m_dwFontDialogFlags at +0x218");
static_assert(offsetof(FontPropertyTail, m_Color) == 0xc0, "m_Color at +0x220");
static_assert(0x160 + offsetof(FontPropertyTail, m_lf) + offsetof(LOGFONTW, lfFaceName) == 0x17c,
              "m_lf.lfFaceName at +0x17c (FormatProperty RVA 0xc5d80)");
static_assert(0x160 + sizeof(FontPropertyTail) == 0x228,
              "retail sizeof(CMFCPropertyGridFontProperty) (552, RuntimeClasses.cpp descriptor)");
static_assert(sizeof(CMFCPropertyGridProperty) <= 0x160,
              "OpenMFC property base must fit before the retail font-property tail");

inline FontPropertyTail* FontTail(void* pThis) {
    return reinterpret_cast<FontPropertyTail*>(static_cast<unsigned char*>(pThis) + 0x160);
}

// m_pWndList (+0x118): the owner the CMFCPropertyGridProperty side table records.
inline CWnd* OwnerListOf(void* pThis) {
    const CMFCPropertyGridProperty* state =
        FindPropertyGridPropertyState(static_cast<CMFCPropertyGridProperty*>(pThis));
    return state ? reinterpret_cast<CWnd*>(state->m_pWndList) : nullptr;
}

// CFontDialog::m_cf.rgbColors: OpenMFC's CFontDialog keeps the colour that
// DoModal seeds CHOOSEFONT.rgbColors with, and reads back into, in m_clrResult.
struct FontDialogColorAccess : CFontDialog {
    static unsigned long& Color(CFontDialog* p) { return static_cast<FontDialogColorAccess*>(p)->m_clrResult; }
};
} // namespace

// Sibling thunks (each grepped to its definition):
//   core/gdi/CWindowDC.cpp, core/dialog/CFontDialog.cpp, core/dialog/Thunks.cpp,
//   core/dialog/CDialogLifetime.cpp, core/window/CWndFocus.cpp,
//   featurepack/propertygrid/Thunks.cpp (Redraw, SetValue),
//   featurepack/propertygrid/CMFCPropertyGridCtrl.cpp (OnPropertyChanged).
extern "C" CWindowDC* MS_ABI impl___0CWindowDC__QEAA_PEAVCWnd___Z(CWindowDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CWindowDC__UEAA_XZ(CWindowDC* pThis);
extern "C" CFontDialog* MS_ABI impl___0CFontDialog__QEAA_PEAUtagLOGFONTW__KPEAVCDC__PEAVCWnd___Z(
    CFontDialog* pThis, LOGFONTW* lpLogFont, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd);
extern "C" __int64 MS_ABI impl__DoModal_CFontDialog__UEAA_JXZ(CFontDialog* pThis);
extern "C" void MS_ABI impl__GetCurrentFont_CFontDialog__QEAAXPEAUtagLOGFONTW___Z(CFontDialog* pThis, LOGFONTW* p0);
extern "C" void MS_ABI impl___1CDialog__UEAA_XZ(CDialog* pThis);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" void MS_ABI impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(
    CMFCPropertyGridProperty* pThis, const COleVariant* p0);
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
    const CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp);

extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, const COleVariant* varValue,
    const wchar_t* lpszDescr, DWORD_PTR dwData, const wchar_t* lpszEditMask,
    const wchar_t* lpszEditTemplate, const wchar_t* lpszValidChars);
extern "C" void MS_ABI impl___1CMFCPropertyGridProperty__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ(
    CMFCPropertyGridProperty* pThis);

// Symbol: ??0CMFCPropertyGridFontProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAUtagLOGFONTW@@KPEB_W_KK@Z
// Transcribed from retail constructor RVA 0xc59f0 (mfc140u). The base receives
// the face name as its initial value, the description and data arguments; the
// two LOGFONTW copies, the font-dialog flags and the colour occupy the retail tail. The
// OpenMFC base constructor initializes its own state; no retail vftable pointer
// or retail base offsets are written into its differently laid-out base object.
extern "C" void* MS_ABI impl___0CMFCPropertyGridFontProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAUtagLOGFONTW__KPEB_W_KK_Z(
    void* pThis, const CString* name, LOGFONTW* lf, unsigned long dwFontDialogFlags,
    const wchar_t* text, unsigned long long data, unsigned long color) {
    COleVariant faceName(lf->lfFaceName);
    impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
        static_cast<CMFCPropertyGridProperty*>(pThis), name, &faceName, text,
        static_cast<DWORD_PTR>(data), nullptr, nullptr, nullptr);

    FontPropertyTail* tail = FontTail(pThis);
    std::memcpy(&tail->m_lf, lf, sizeof(*lf));
    std::memcpy(&tail->m_lfOrig, lf, sizeof(*lf));
    tail->m_dwFontDialogFlags = dwFontDialogFlags;
    tail->m_Color = color;
    return pThis;
}

// Symbol: ??1CMFCPropertyGridFontProperty@@UEAA@XZ
// The retail destructor only restores the derived vfptr before its base dtor;
// this implementation has no derived non-trivial tail members and delegates
// cleanup to the OpenMFC base destructor thunk.
extern "C" void MS_ABI impl___1CMFCPropertyGridFontProperty__UEAA_XZ(void* pThis) {
    impl___1CMFCPropertyGridProperty__UEAA_XZ(pThis);
}

// Symbol: ?FormatProperty@CMFCPropertyGridFontProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
// Transcribed from retail RVA 0xc5d80 (mfc140u); this in RCX, the hidden return
// slot in RDX, returned in RAX:
//     CString str;
//     CWindowDC dc(m_pWndList);                                        // +0x118; ??0CWindowDC@@ 0x2a3c20
//     int nLogY = ::GetDeviceCaps(dc.GetSafeHdc(), LOGPIXELSY);        // 0x5a
//     if (nLogY != 0)
//         str.Format(_T("%Ts(%i)"), m_lf.lfFaceName,                   // literal at VA 0x1803403f8; +0x17c
//                    ::MulDiv(72, -m_lf.lfHeight, nLogY));             // +0x160
//     else
//         str = m_lf.lfFaceName;                                       // SetString(psz, wcslen(psz))
//     return str;                                                      // ~CWindowDC 0x2a3ce0
// m_pWndList is the owner recorded in the CMFCPropertyGridProperty side table
// (NULL -> CWindowDC(NULL), the screen DC, exactly as retail with no list).
// `%Ts` is the TCHAR string conversion; in this Unicode build it is `%ls`.
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridFontProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pThis, CString* pRet) {
    FontPropertyTail* t = FontTail(pThis);
    CString* str = new (pRet) CString();
    alignas(16) unsigned char dcStorage[sizeof(CWindowDC)];
    CWindowDC* pDC = impl___0CWindowDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CWindowDC*>(dcStorage), OwnerListOf(pThis));
    const int nLogY = ::GetDeviceCaps(pDC->m_hDC, LOGPIXELSY);
    if (nLogY != 0) {
        str->Format(L"%ls(%i)", t->m_lf.lfFaceName, ::MulDiv(72, -t->m_lf.lfHeight, nLogY));
    } else {
        *str = t->m_lf.lfFaceName;
    }
    impl___1CWindowDC__UEAA_XZ(pDC);
    return pRet;
}

// Symbol: ?OnClickButton@CMFCPropertyGridFontProperty@@UEAAXVCPoint@@@Z
// Transcribed from retail RVA 0xc5ba0 (mfc140u):
//     LOGFONT lfPrev = m_lf;  COLORREF nColorPrev = m_Color;           // +0x160, +0x220
//     m_bButtonIsDown = TRUE;  Redraw();                               // +0x64; 0xc1730
//     CFontDialog dlg(&m_lf, m_dwFontDialogFlags, NULL, m_pWndList);   // 0x20eac0; +0x218, +0x118
//     if (m_Color != (COLORREF)-1) dlg.m_cf.rgbColors = m_Color;
//     if (dlg.DoModal() == IDOK) {                                     // 0x20ed60
//         dlg.GetCurrentFont(&m_lf);                                   // 0x20edf0
//         m_Color = dlg.m_cf.rgbColors;
//         if (memcmp(&lfPrev, &m_lf, sizeof(LOGFONT) - sizeof(lfPrev.lfFaceName)) ||   // 0x1c bytes
//             _tcscmp(lfPrev.lfFaceName, m_lf.lfFaceName) || nColorPrev != m_Color)
//             m_pWndList->OnPropertyChanged(this);                     // grid vslot 95
//         CString strFont = FormatProperty();                          // vslot 11
//         if (m_pWndInPlace != NULL) m_pWndInPlace->SetWindowText(strFont);   // +0x100
//         else m_varValue = (LPCTSTR)strFont;                          // +0x08, ??4COleVariant@@ (PEB_W)
//     }
//     (m_pWndInPlace != NULL ? m_pWndInPlace : m_pWndList)->SetFocus();   // 0x2a9b60
//     m_bButtonIsDown = FALSE;  Redraw();
//     // ~CFontDialog
// Model substitutions: m_pWndList is the side table's owner; OpenMFC never
// creates an in-place edit window, so m_pWndInPlace is NULL; dlg.m_cf.rgbColors
// is OpenMFC CFontDialog's m_clrResult (what its DoModal seeds CHOOSEFONT from
// and reads back into).  DEVIATIONS: (1) m_bButtonIsDown (+0x64) has no
// OpenMFC home and is not stored.  (2) FormatProperty is called directly on this
// class's thunk: objects built by the ctor above carry the OpenMFC base vptr,
// so a virtual call would reach the base formatter.  (3) m_varValue is
// protected in OpenMFC's differently laid-out base, so it is assigned through
// the base SetValue thunk (which also refreshes the grid and the modified flag,
// as CMFCPropertyGridColorProperty::SetColor in this directory does).
// (4) SetFocus is skipped when there is no owner (retail would call it on NULL).
// The dialog is built and torn down through exported thunks (the
// core/view/CRichEditView.cpp pattern; CFontDialog adds no non-trivial members).
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridFontProperty__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)point;
    CMFCPropertyGridProperty* pProp = static_cast<CMFCPropertyGridProperty*>(pThis);
    FontPropertyTail* t = FontTail(pThis);
    const LOGFONTW lfPrev = t->m_lf;
    const COLORREF nColorPrev = t->m_Color;
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pProp);

    CWnd* pWndList = OwnerListOf(pThis);
    alignas(16) unsigned char dlgStorage[sizeof(CFontDialog)] = {};
    CFontDialog* pDlg = impl___0CFontDialog__QEAA_PEAUtagLOGFONTW__KPEAVCDC__PEAVCWnd___Z(
        reinterpret_cast<CFontDialog*>(dlgStorage), &t->m_lf,
        static_cast<unsigned long>(t->m_dwFontDialogFlags), nullptr, pWndList);
    if (t->m_Color != static_cast<COLORREF>(-1)) {
        FontDialogColorAccess::Color(pDlg) = t->m_Color;
    }
    if (impl__DoModal_CFontDialog__UEAA_JXZ(pDlg) == IDOK) {
        impl__GetCurrentFont_CFontDialog__QEAAXPEAUtagLOGFONTW___Z(pDlg, &t->m_lf);
        t->m_Color = FontDialogColorAccess::Color(pDlg);
        if (std::memcmp(&lfPrev, &t->m_lf, offsetof(LOGFONTW, lfFaceName)) != 0 ||
            std::wcscmp(lfPrev.lfFaceName, t->m_lf.lfFaceName) != 0 ||
            nColorPrev != t->m_Color) {
            impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
                reinterpret_cast<CMFCPropertyGridCtrl*>(pWndList), pProp);
        }
        alignas(CString) unsigned char strStorage[sizeof(CString)];
        CString* pStrFont = impl__FormatProperty_CMFCPropertyGridFontProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
            pThis, reinterpret_cast<CString*>(strStorage));
        {
            COleVariant varFont(pStrFont->GetString());
            impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(pProp, &varFont);
        }
        pStrFont->~CString();
    }
    if (pWndList != nullptr) impl__SetFocus_CWnd__QEAAPEAV1_XZ(pWndList);
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pProp);
    impl___1CDialog__UEAA_XZ(pDlg);
}

// Symbol: ?ResetOriginalValue@CMFCPropertyGridFontProperty@@MEAAXXZ
// The Unicode export has no resolved RVA. Its constructor establishes the
// LOGFONTW current/original copies at +0x160/+0x1bc (RVA 0xc59f0, mfc140u);
// the ANSI twin's reset restores its LOGFONTA original copy after base reset.
extern "C" void MS_ABI impl__ResetOriginalValue_CMFCPropertyGridFontProperty__MEAAXXZ(void* pThis) {
    impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ(
        static_cast<CMFCPropertyGridProperty*>(pThis));
    FontPropertyTail* tail = FontTail(pThis);
    std::memcpy(&tail->m_lf, &tail->m_lfOrig, sizeof(LOGFONTW));
}
