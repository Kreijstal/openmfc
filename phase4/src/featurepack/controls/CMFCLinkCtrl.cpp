#include "detail/CMFCDesktopAlertWndButtonSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <shellapi.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <new>
#include "detail/MessageMapEntries.h"
#include "detail/VirtualCall.h"

// ---------------------------------------------------------------------------
// Thunks this file calls (definitions named on each line).
// ---------------------------------------------------------------------------
// featurepack/controls/Thunks.cpp
extern "C" void* MS_ABI impl___0CMFCButton__QEAA_XZ(void* pThis);
extern "C" void  MS_ABI impl___1CMFCButton__UEAA_XZ(void* pThis);
extern "C" void  MS_ABI impl__SetTooltip_CMFCButton__QEAAXPEB_W_Z(CMFCButton* pThis, const wchar_t* lpszToolTipText);
// featurepack/controls/CMFCButton.cpp
extern "C" void  MS_ABI impl__SetMouseCursorHand_CMFCButton__QEAAXXZ(void* pThis);
extern "C" void* MS_ABI impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z(void* pThis, void* pDC);
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z(void* pThis, CSize* pRet, int bCalcOnly);
extern "C" int   MS_ABI impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg);
// core/window/CWnd.cpp
extern "C" int   MS_ABI impl__IsWindowEnabled_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" void  MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CWnd* pThis, CString* rString);
extern "C" int   MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
// detail/RegcoreSupport.cpp, core/runtime/CCmdTarget.cpp
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" void  MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void  MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
// detail/MfcExceptionsSupport.cpp
extern "C" void  MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
// core/gdi/CDC.cpp, detail/GdicoreSupport.cpp, core/gdi/CClientDC.cpp
extern "C" CFont* MS_ABI impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC* pThis, CFont* pFont);
extern "C" unsigned long MS_ABI impl__SetTextColor_CDC__UEAAKK_Z(CDC* pThis, unsigned long crColor);
extern "C" int   MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC* pThis, int nBkMode);
extern "C" int   MS_ABI impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
    CDC* pThis, const wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat);
extern "C" CClientDC* MS_ABI impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC* pThis, CWnd* pWnd);
extern "C" void  MS_ABI impl___1CClientDC__UEAA_XZ(CClientDC* pThis);
// core/runtime/AFX_GLOBAL_DATA.cpp, featurepack/CMFC_misc_stubs.cpp
extern "C" void  MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];   // 0x3c1620 (mfc140u)
// featurepack/controls/CMFCControlContainer.cpp, featurepack/controls/CTagManager.cpp
extern "C" int   MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char* pszUTF8, CString* pStrResult, int cbUTF8);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* self, const wchar_t* buffer);
extern "C" void  MS_ABI impl___1CTagManager__UEAA_XZ(void* self);
extern "C" int   MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* self, const wchar_t* tag, CString* value, int trim);

// Forward declarations of this file's own exports (called by later bodies).
extern "C" int  MS_ABI impl__OnClicked_CMFCLinkCtrl__IEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__SetURL_CMFCLinkCtrl__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszURL);
extern "C" void MS_ABI impl__SetURLPrefix_CMFCLinkCtrl__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszPrefix);

namespace {

// ---------------------------------------------------------------------------
// Retail CMFCLinkCtrl layout (see the file header).
// ---------------------------------------------------------------------------
using S_LinkCtrl = CMFCLinkCtrl;
inline S_LinkCtrl* L(void* p) { return static_cast<S_LinkCtrl*>(p); }
inline CWnd*       W(void* p) { return static_cast<CWnd*>(p); }

// AFX_GLOBAL_DATA offsets (the transcription in core/runtime/AFX_GLOBAL_DATA.cpp,
// which declares all four at these offsets).  Retail reads afxGlobalData
// (0x3c1620, mfc140u) + 0x50 / 0x54 / 0x58 (0x3c1670 / 0x3c1674 / 0x3c1678)
// and takes the address + 0x1f8 (0x3c1818).
constexpr std::size_t kGdInitGate               = 0x000;   // m_bInitialized
constexpr std::size_t kGdClrHotLinkNormalText   = 0x050;
constexpr std::size_t kGdClrHotLinkHoveredText  = 0x054;
constexpr std::size_t kGdClrHotLinkVisitedText  = 0x058;
constexpr std::size_t kGdFontDefaultGUIUnderline = 0x1f8;  // a CFont {vfptr, m_hObject}

// Retail's inline GetGlobalData(): if (!m_bInitialized) { Initialize(); m_bInitialized = TRUE; }
// (Initialize 0x6a790, mfc140u; the gate is inlined before every read below.)
inline void EnsureGlobalDataInitialized() {
    int bInit = 0;
    std::memcpy(&bInit, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGdInitGate, sizeof bInit);
    if (bInit == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        const int one = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGdInitGate, &one, sizeof one);
    }
}
inline COLORREF GlobalColor(std::size_t off) {
    COLORREF clr = 0;
    std::memcpy(&clr, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + off, sizeof clr);
    return clr;
}
// &afxGlobalData.fontDefaultGUIUnderline, as retail passes it (lea 0x3c1818).
inline CFont* GlobalUnderlineFont() {
    return reinterpret_cast<CFont*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGdFontDefaultGUIUnderline);
}

// ENSURE(): retail calls ?AfxThrowInvalidArgException@@YAXXZ (0x227720).
inline void ThrowInvalidArg() { impl__AfxThrowInvalidArgException__YAXXZ(); }

// CWaitCursor stand-in for OnClicked (see the comment above that body).
struct WaitCursorScope {
    CCmdTarget* pApp;
    WaitCursorScope() : pApp(static_cast<CCmdTarget*>(impl__AfxGetApp__YAPEAVCWinApp__XZ())) {
        if (pApp != nullptr) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
    ~WaitCursorScope() {
        if (pApp != nullptr) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
    WaitCursorScope(const WaitCursorScope&) = delete;
    WaitCursorScope& operator=(const WaitCursorScope&) = delete;
};

} // namespace

extern CRuntimeClass classCMFCLinkCtrl;

OPENMFC_BEGIN_MESSAGE_MAP(CMFCLinkCtrl, CMFCButton)
    ON_CONTROL_REFLECT_EX(BN_CLICKED, &CMFCLinkCtrl::OnClicked)
    ON_MESSAGE(0x37c, &CMFCLinkCtrl::OnInitControl)
END_MESSAGE_MAP()

CMFCLinkCtrl::CMFCLinkCtrl() {
    m_nFlatStyle = 3;
    m_sizePushOffset = CSize(0, 0);
    m_bTransparent = TRUE;
    impl__SetMouseCursorHand_CMFCButton__QEAAXXZ(this);
}

CRuntimeClass* CMFCLinkCtrl::GetRuntimeClass() const { return &classCMFCLinkCtrl; }

// Symbol: ??0CMFCLinkCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCLinkCtrl__QEAA_XZ(void* self) {
    return new (self) CMFCLinkCtrl();
}

// Symbol: ??1CMFCLinkCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCLinkCtrl__UEAA_XZ(CMFCLinkCtrl* self) {
    self->CMFCLinkCtrl::~CMFCLinkCtrl();
}

// Symbol: ?OnClicked@CMFCLinkCtrl@@IEAAHXZ
extern "C" int MS_ABI impl__OnClicked_CMFCLinkCtrl__IEAAHXZ(void* pThis) {
    if (pThis == nullptr) return TRUE;
    S_LinkCtrl* s = L(pThis);
    if (!impl__IsWindowEnabled_CWnd__QEBAHXZ(W(pThis))) return TRUE;

    if (s->m_bDefaultClickProcess) {
        s->m_bHover = FALSE;
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
        return FALSE;
    }

    WaitCursorScope wait;
    {
        CString strURL = s->m_strURL;
        if (strURL.IsEmpty()) {
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(W(pThis), &strURL);
        }
        {
            CString strFull = s->m_strPrefix;
            strFull += strURL;
            ::ShellExecuteW(nullptr, nullptr, strFull.GetString(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        s->m_bVisited = TRUE;
        s->m_bHover = FALSE;
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
    }
    return TRUE;
}

// Retail (entry RVA 0x78330, mfc140u), fully transcribed:
//     CFont* pOldFont;
//     if (!m_bAlwaysUnderlineText && !m_bHover)                     // +0xb24, +0x124
//         pOldFont = CMFCButton::SelectFont(pDC);                   // direct call 0x1eaa0
//     else
//         pOldFont = pDC->SelectObject(&afxGlobalData.fontDefaultGUIUnderline);  // vslot 12 (+0x60), +0x1f8
//     ENSURE(pOldFont != NULL);                                     // else 0x227720
//     pDC->SetTextColor(m_bHover   ? afxGlobalData.clrHotLinkHoveredText    // +0x54
//                     : m_bVisited ? afxGlobalData.clrHotLinkVisitedText    // +0xb2c, +0x58
//                     :              afxGlobalData.clrHotLinkNormalText);   // +0x50; vslot 14 (+0x70)
//     pDC->SetBkMode(TRANSPARENT);                                  // 0x2a2860
//     CString strLabel;  GetWindowText(strLabel);                   // 0x28be00
//     CRect rectText = rect;
//     pDC->DrawText(strLabel, strLabel.GetLength(), rectText,
//                   m_bMultilineText ? DT_WORDBREAK : DT_SINGLELINE);  // +0xb20 (neg/sbb/and -16/add 0x20); vslot 28 (+0xe0)
//     pDC->SelectObject(pOldFont);                                  // vslot 12
// with the inline GetGlobalData() gate (Initialize 0x6a790) before each
// afxGlobalData read.  uiState is not read.
// Deviation, SelectFont path only: OpenMFC's ?SelectFont@CMFCButton@@ thunk
// selects its font but always returns NULL (featurepack/controls/CMFCButton.cpp,
// "previously selected CFont* not returned"), so retail's ENSURE would throw on
// every non-underlined paint.  On that path a NULL result does not throw; the
// DC's current font is captured with ::GetCurrentObject before the call and
// restored directly afterwards.  The underline path keeps retail's ENSURE.
// Symbol: ?OnDraw@CMFCLinkCtrl@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCLinkCtrl__MEAAXPEAVCDC__AEBVCRect__I_Z(
    void* pThis, CDC* pDC, const RECT* rect, unsigned int uiState) {
    (void)uiState;
    if (pThis == nullptr || pDC == nullptr || rect == nullptr) return;
    S_LinkCtrl* s = L(pThis);

    CFont* pOldFont = nullptr;
    HGDIOBJ hFontBefore = nullptr;   // deviation (see above)
    if (!s->m_bAlwaysUnderlineText && !s->m_bHover) {
        hFontBefore = ::GetCurrentObject(pDC->m_hDC, OBJ_FONT);
        pOldFont = static_cast<CFont*>(openmfc::detail::Virtual<101>(impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z)(pThis, pDC));
    } else {
        EnsureGlobalDataInitialized();
        pOldFont = openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pDC, GlobalUnderlineFont());
        if (pOldFont == nullptr) { ThrowInvalidArg(); return; }
    }

    EnsureGlobalDataInitialized();
    const COLORREF clrText = s->m_bHover   ? GlobalColor(kGdClrHotLinkHoveredText)
                           : s->m_bVisited ? GlobalColor(kGdClrHotLinkVisitedText)
                           :                 GlobalColor(kGdClrHotLinkNormalText);
    openmfc::detail::Virtual<14>(impl__SetTextColor_CDC__UEAAKK_Z)(pDC, clrText);
    impl__SetBkMode_CDC__QEAAHH_Z(pDC, TRANSPARENT);

    CString strLabel;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(W(pThis), &strLabel);
    RECT rectText = *rect;
    impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
        pDC, strLabel.GetString(), strLabel.GetLength(), &rectText,
        s->m_bMultilineText ? DT_WORDBREAK : DT_SINGLELINE);

    if (pOldFont != nullptr) {
        openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pDC, pOldFont);
    } else if (hFontBefore != nullptr && pDC->m_hDC != nullptr) {
        ::SelectObject(pDC->m_hDC, hFontBefore);             // deviation (see above)
    }
}

// Retail (entry RVA 0x78980, mfc140u), fully transcribed:
//     CRect rectFocus = rectClient;                 // 16-byte copy to the stack
//     pDC->DrawFocusRect(rectFocus);                // inline: ::DrawFocusRect(pDC->m_hDC, ...), import 0x2c71d8
// Symbol: ?OnDrawFocusRect@CMFCLinkCtrl@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawFocusRect_CMFCLinkCtrl__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, CDC* pDC, const RECT* rectClient) {
    (void)pThis;
    if (pDC == nullptr || rectClient == nullptr) return;
    RECT rectFocus = *rectClient;
    ::DrawFocusRect(pDC->m_hDC, &rectFocus);
}

// Retail (entry RVA 0x78a10, mfc140u), fully transcribed:
//     CString strDst;
//     CMFCControlContainer::UTF8ToString((LPCSTR)lParam, strDst, (int)wParam);   // 0x34080
//     CTagManager tagManager(strDst);                                             // 0x13d840
//     CString strURL;
//     if (tagManager.ExcludeTag(L"MFCLink_Url", strURL, FALSE))        SetURL(strURL);        // 0x13df50; 0x78670
//     CString strURLPrefix;
//     if (tagManager.ExcludeTag(L"MFCLink_UrlPrefix", strURLPrefix, FALSE)) SetURLPrefix(strURLPrefix);  // 0x786c0
//     CString strFullTextTooltip;
//     if (tagManager.ExcludeTag(L"MFCLink_FullTextTooltip", strFullTextTooltip, FALSE) &&
//         !strFullTextTooltip.IsEmpty()) {
//         strFullTextTooltip.MakeUpper();                                         // 0x1fb80
//         BOOL b = (wcscmp(strFullTextTooltip, L"TRUE") == 0);                    // import 0x2c7770
//         m_bFullTextTooltip = b;  m_bDelayFullTextTooltipSet = b;                // +0x13c, +0x140
//     }                                                  // (EnableFullTextTooltip(b) inlined)
//     CString strTooltip;
//     if (tagManager.ExcludeTag(L"MFCLink_Tooltip", strTooltip, FALSE)) SetTooltip(strTooltip);  // 0x1e700
//     return 0;                                          // ~CStrings, ~CTagManager 0x13d8f0
// The tag strings were read from mfc140u's .rdata (0x33f8f0 / 0x33f908 /
// 0x33f930 / 0x33f960, "TRUE" at 0x33d930) with ustr.py.
// The two EnableFullTextTooltip stores are made on the object's raw bytes, as
// the inlined retail code does, rather than through the exported
// ?EnableFullTextTooltip@CMFCButton@@ thunk (featurepack/controls/Thunks.cpp),
// which calls OpenMFC's C++ CMFCButton method on OpenMFC's own member layout.
// Symbol: ?OnInitControl@CMFCLinkCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnInitControl_CMFCLinkCtrl__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (pThis == nullptr) return 0;
    S_LinkCtrl* s = L(pThis);

    CString strDst;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(lParam), &strDst, static_cast<int>(wParam));
    alignas(16) unsigned char tagManagerStorage[64];
    std::memset(tagManagerStorage, 0, sizeof tagManagerStorage);
    impl___0CTagManager__QEAA_PEB_W_Z(tagManagerStorage, strDst.GetString());

    CString strURL;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            tagManagerStorage, L"MFCLink_Url", &strURL, FALSE)) {
        impl__SetURL_CMFCLinkCtrl__QEAAXPEB_W_Z(pThis, strURL.GetString());
    }

    CString strURLPrefix;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            tagManagerStorage, L"MFCLink_UrlPrefix", &strURLPrefix, FALSE)) {
        impl__SetURLPrefix_CMFCLinkCtrl__QEAAXPEB_W_Z(pThis, strURLPrefix.GetString());
    }

    CString strFullTextTooltip;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            tagManagerStorage, L"MFCLink_FullTextTooltip", &strFullTextTooltip, FALSE) &&
        !strFullTextTooltip.IsEmpty()) {
        strFullTextTooltip.MakeUpper();
        const BOOL bFullTextTooltip = (std::wcscmp(strFullTextTooltip.GetString(), L"TRUE") == 0) ? TRUE : FALSE;
        s->m_bFullTextTooltip = bFullTextTooltip;
        s->m_bDelayFullTextTooltipSet = bFullTextTooltip;
    }

    CString strTooltip;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            tagManagerStorage, L"MFCLink_Tooltip", &strTooltip, FALSE)) {
        impl__SetTooltip_CMFCButton__QEAAXPEB_W_Z(static_cast<CMFCButton*>(W(pThis)), strTooltip.GetString());
    }

    impl___1CTagManager__UEAA_XZ(tagManagerStorage);
    return 0;
}

// Retail (entry RVA 0x789c0, mfc140u), fully transcribed:
//     switch (pMsg->message) {
//     case WM_KEYDOWN:
//         if (pMsg->wParam == VK_SPACE || pMsg->wParam == VK_RETURN) return TRUE;
//         break;
//     case WM_KEYUP:
//         if (pMsg->wParam == VK_SPACE) return TRUE;
//         if (pMsg->wParam == VK_RETURN) { OnClicked(); return TRUE; }   // direct call 0x78520
//         break;
//     }
//     return CMFCButton::PreTranslateMessage(pMsg);                    // tail jump 0x1e560
// Symbol: ?PreTranslateMessage@CMFCLinkCtrl@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCLinkCtrl__MEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    if (pMsg == nullptr) return FALSE;
    switch (pMsg->message) {
    case WM_KEYDOWN:
        if (pMsg->wParam == VK_SPACE || pMsg->wParam == VK_RETURN) return TRUE;
        break;
    case WM_KEYUP:
        if (pMsg->wParam == VK_SPACE) return TRUE;
        if (pMsg->wParam == VK_RETURN) {
            impl__OnClicked_CMFCLinkCtrl__IEAAHXZ(pThis);
            return TRUE;
        }
        break;
    default:
        break;
    }
    return impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Retail (entry RVA 0x78670, mfc140u), fully transcribed -- the inlined
// `m_strURL = lpszURL`:
//     if (lpszURL == NULL) m_strURL.Empty();                        // +0xb30; 0x33b0
//     else m_strURL.SetString(lpszURL, wcslen(lpszURL));            // import 0x2c7748; 0x2e30
// OpenMFC's CString::operator=(const wchar_t*) makes the same NULL/non-NULL split.
// Symbol: ?SetURL@CMFCLinkCtrl@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetURL_CMFCLinkCtrl__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszURL) {
    if (pThis == nullptr) return;
    L(pThis)->m_strURL = lpszURL;
}

// Retail (entry RVA 0x786c0, mfc140u), fully transcribed:
//     ENSURE(lpszPrefix != NULL);                                   // else 0x227720
//     m_strPrefix.SetString(lpszPrefix, wcslen(lpszPrefix));        // +0xb38; tail jump 0x2e30
// Symbol: ?SetURLPrefix@CMFCLinkCtrl@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetURLPrefix_CMFCLinkCtrl__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszPrefix) {
    if (lpszPrefix == nullptr) { ThrowInvalidArg(); return; }
    if (pThis == nullptr) return;
    L(pThis)->m_strPrefix = lpszPrefix;
}

// Retail (entry RVA 0x78700, mfc140u), fully transcribed.  `this` in RCX, the
// hidden CSize return slot in RDX, bVCenter in R8D, bHCenter in R9D:
//     if (m_sizeImage.cx != 0 || m_sizeImage.cy != 0)               // +0x148 / +0x14c
//         return CMFCButton::SizeToContent(FALSE);                  // 0x1e280
//     ENSURE(this != NULL && m_hWnd != NULL);                       // else 0x227720
//     CClientDC dc(this);                                           // 0x2a3b20
//     CFont* pOldFont = dc.SelectObject(&afxGlobalData.fontDefaultGUIUnderline);  // GetGlobalData gate; 0x2a2730
//     ENSURE(pOldFont != NULL);                                     // else 0x227720
//     CString strText;  GetWindowText(strText);                     // 0x28be00
//     CRect rectClient;  ::GetClientRect(m_hWnd, rectClient);       // import 0x2c7330
//     CRect rectText = rectClient;
//     dc.DrawText(strText, strText.GetLength(), rectText, DT_SINGLELINE | DT_CALCRECT);  // 0x420, vslot 28
//     ::InflateRect(rectText, 3, 3);                                // import 0x2c72e8
//     if (!bVCenter && !bHCenter) {
//         SetWindowPos(NULL, -1, -1, rectText.Width(), rectText.Height(),
//                      SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);  // 0x16; 0x2a9a60
//     } else {
//         CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));    // import 0x2c72d8; 0x28ad70
//         ::MapWindowPoints(m_hWnd, pParent ? pParent->m_hWnd : NULL,
//                           (LPPOINT)&rectClient, 2);                // import 0x2c7228
//         int dx = bHCenter ? (rectClient.Width()  - rectText.Width())  / 2 : 0;
//         int dy = bVCenter ? (rectClient.Height() - rectText.Height()) / 2 : 0;
//         SetWindowPos(NULL, rectClient.left + dx, rectClient.top + dy,
//                      rectText.Width(), rectText.Height(), SWP_NOZORDER | SWP_NOACTIVATE);  // 0x14
//     }
//     dc.SelectObject(pOldFont);                                    // 0x2a2730
//     return rectText.Size();                     // ~CString, ~CClientDC 0x2a3be0
// (The halvings are signed divisions: cltd / sub / sar.)
// Deviation: when the second ENSURE fails, the CClientDC is released before
// the exception is raised (retail relies on unwinding to run ~CClientDC).
// Symbol: ?SizeToContent@CMFCLinkCtrl@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCLinkCtrl__UEAA_AVCSize__HH_Z(
    void* pThis, CSize* pRet, int bVCenter, int bHCenter) {
    if (pRet == nullptr) return pRet;
    pRet->cx = 0;
    pRet->cy = 0;
    if (pThis == nullptr) { ThrowInvalidArg(); return pRet; }
    S_LinkCtrl* s = L(pThis);

    if (s->m_sizeImage.cx != 0 || s->m_sizeImage.cy != 0) {
        return impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z(pThis, pRet, FALSE);
    }
    if (s->m_hWnd == nullptr) { ThrowInvalidArg(); return pRet; }

    alignas(CClientDC) unsigned char dcStorage[sizeof(CClientDC)];
    std::memset(dcStorage, 0, sizeof dcStorage);
    CClientDC* pDC = reinterpret_cast<CClientDC*>(dcStorage);
    impl___0CClientDC__QEAA_PEAVCWnd___Z(pDC, W(pThis));

    EnsureGlobalDataInitialized();
    CFont* pOldFont = openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pDC, GlobalUnderlineFont());
    if (pOldFont == nullptr) {
        impl___1CClientDC__UEAA_XZ(pDC);
        ThrowInvalidArg();
        return pRet;
    }

    CSize sizeText(0, 0);
    {
        CString strText;
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(W(pThis), &strText);

        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(s->m_hWnd, &rectClient);
        RECT rectText = rectClient;
        impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
            pDC, strText.GetString(), strText.GetLength(), &rectText, DT_SINGLELINE | DT_CALCRECT);
        ::InflateRect(&rectText, 3, 3);

        const int cxText = rectText.right - rectText.left;
        const int cyText = rectText.bottom - rectText.top;
        if (!bVCenter && !bHCenter) {
            impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(W(pThis), nullptr, -1, -1, cxText, cyText,
                                                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        } else {
            CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(s->m_hWnd));
            ::MapWindowPoints(s->m_hWnd, pParent != nullptr ? pParent->m_hWnd : nullptr,
                              reinterpret_cast<POINT*>(&rectClient), 2);
            const int dx = bHCenter ? ((rectClient.right - rectClient.left) - cxText) / 2 : 0;
            const int dy = bVCenter ? ((rectClient.bottom - rectClient.top) - cyText) / 2 : 0;
            impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(W(pThis), nullptr,
                                                       rectClient.left + dx, rectClient.top + dy,
                                                       cxText, cyText, SWP_NOZORDER | SWP_NOACTIVATE);
        }

        openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pDC, pOldFont);
        sizeText.cx = cxText;
        sizeText.cy = cyText;
    }
    impl___1CClientDC__UEAA_XZ(pDC);
    *pRet = sizeText;
    return pRet;
}

BOOL CMFCLinkCtrl::PreTranslateMessage(MSG* message) {
    return impl__PreTranslateMessage_CMFCLinkCtrl__MEAAHPEAUtagMSG___Z(this, message);
}

BOOL CMFCLinkCtrl::OnClicked() { return impl__OnClicked_CMFCLinkCtrl__IEAAHXZ(this); }
LRESULT CMFCLinkCtrl::OnInitControl(WPARAM wp, LPARAM lp) {
    return impl__OnInitControl_CMFCLinkCtrl__IEAA_J_K_J_Z(this, wp, lp);
}

void CMFCLinkCtrl::OnDraw(CDC* dc, const CRect& rect, UINT state) {
    impl__OnDraw_CMFCLinkCtrl__MEAAXPEAVCDC__AEBVCRect__I_Z(this, dc, rect, state);
}

void CMFCLinkCtrl::OnDrawFocusRect(CDC* dc, const CRect& rect) {
    impl__OnDrawFocusRect_CMFCLinkCtrl__MEAAXPEAVCDC__AEBVCRect___Z(this, dc, rect);
}

CSize CMFCLinkCtrl::SizeToContent(BOOL verticalCenter, BOOL horizontalCenter) {
    CSize size;
    impl__SizeToContent_CMFCLinkCtrl__UEAA_AVCSize__HH_Z(this, &size, verticalCenter, horizontalCenter);
    return size;
}
