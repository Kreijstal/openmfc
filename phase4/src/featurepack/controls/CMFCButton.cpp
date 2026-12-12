// CMFCButton — OpenMFC implementation.
// Sources: global_cmfcbutton.cpp, global_mfc-feature-34_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCButtonSupport.h"
#include "detail/RetailControlVftables.h"
#include "detail/RetailControlDispatch.h"
extern "C" int MS_ABI impl__PrepareDrawImage_CMFCToolBarImages__QEAAHAEAUtagAFXDrawState__VCSize__H_Z(CMFCToolBarImages*, tagAFXDrawState*, long long, int);
extern "C" void MS_ABI impl__EndDrawImage_CMFCToolBarImages__QEAAXAEAUtagAFXDrawState___Z(CMFCToolBarImages*, tagAFXDrawState*);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(CDC*, int, const CRect*, int, const CSize*);
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" void* MS_ABI impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(void*, void*, void*);
extern "C" void MS_ABI impl___1CMemDC__UEAA_XZ(void*);
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl**);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd*);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
#include "detail/MfcFeature34ImplSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" BOOL MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CWnd*, CREATESTRUCTW*);
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd*, MSG*);
extern "C" long MS_ABI impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z(void*, void*, void*);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int MS_ABI impl__DrawParentBackground_AFX_GLOBAL_DATA__QEAAHPEAVCWnd__PEAVCDC__PEAUtagRECT___Z(void*, CWnd*, CDC*, RECT*);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, unsigned long, unsigned long);
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(CToolTipCtrl**, CWnd*, UINT);
extern "C" void MS_ABI impl__GetText_CToolTipCtrl__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd___K_Z(const CToolTipCtrl*, CString&, CWnd*, UINT_PTR);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(CToolTipCtrl*, CWnd*, const wchar_t*, const RECT*, unsigned __int64);
extern "C" void* OpenMFCControlVisualManager();
static BYTE* ButtonGlobals() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<int*>(data)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); *reinterpret_cast<int*>(data) = 1; }
    return data;
}
static COLORREF ButtonColor(size_t offset) { return *reinterpret_cast<COLORREF*>(ButtonGlobals() + offset); }
static LRESULT ButtonDefault(void* self) { return impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(self)); }

// OnSetCursor(CWnd*, UINT, UINT): when a custom cursor was installed, sets it
// while the pointer is over the button client area; otherwise defers to the
// base dispatch.  Transcribed from retail RVA 0x1e830.
// Symbol: ?OnSetCursor@CMFCButton@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCButton__IEAAHPEAVCWnd__II_Z(
    void* pThis, void* /*pWnd*/, unsigned int /*nHitTest*/, unsigned int /*message*/)
{
    if (pThis == nullptr) return 0;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (s->m_hCursor != nullptr) {
        RECT rc;
        ::GetClientRect(s->m_hWnd, &rc);
        POINT pt;
        ::GetCursorPos(&pt);
        ::ScreenToClient(s->m_hWnd, &pt);
        if (::PtInRect(&rc, pt)) {
            ::SetCursor(s->m_hCursor);
            return 1;
        }
    }
    return int(ButtonDefault(pThis));
}
// OnSetFont(CFont*, BOOL): caches the CFont::m_hObject handle (offset 8) into
// the 0xb00 slot and redraws on request.  Retail RVA 0x1eb20.
// Symbol: ?OnSetFont@CMFCButton@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCButton__IEAAXPEAVCFont__H_Z(
    void* pThis, void* pFont, int bRedraw)
{
    if (pThis == nullptr) return;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    s->m_hFont = (pFont != nullptr) ? *reinterpret_cast<HFONT*>(reinterpret_cast<char*>(pFont) + 8)
                                      : nullptr;
    if (bRedraw != 0 && s->m_hWnd != nullptr) {
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
    }
}
// OnSetImage(WPARAM, LPARAM): routes the bitmap (wParam==0) or icon
// (wParam==1) handle in lParam into the matching SetImageInternal overload.
// Retail RVA 0x1f410.
// Symbol: ?OnSetImage@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnSetImage_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long wParam, long long lParam)
{
    if (pThis == nullptr) return 0;
    if (wParam == 0) {
        impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
            pThis, reinterpret_cast<void*>(lParam), 0, 0, 1, 0, 0);
    } else if (wParam == 1) {
        impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
            pThis, reinterpret_cast<void*>(lParam), 0, 0, 0, 0, 0);
    }
    return 0;
}
// OnSize(UINT, int, int): copies the focus-draw flag pair, then defers to the
// base dispatch.  Retail RVA 0x1ec10.
// Symbol: ?OnSize@CMFCButton@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCButton__IEAAXIHH_Z(
    void* pThis, unsigned int /*nType*/, int /*cx*/, int /*cy*/)
{
    if (pThis == nullptr) return;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    s->m_bDelayFullTextTooltipSet = s->m_bFullTextTooltip;
    ButtonDefault(pThis);
}
// OnTimer(UINT_PTR): while the autorepeat timer fires over a clicked/hovered
// radio-style button, repeats the BN_CLICKED-style WM_COMMAND to the parent.
// Retail RVA 0x1f0e0.
// Symbol: ?OnTimer@CMFCButton@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCButton__IEAAX_K_Z(
    void* pThis, unsigned long long nIDEvent)
{
    if (pThis == nullptr) return;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (nIDEvent == 0xec0d && s->m_bPushed != 0 && s->m_bHighlighted != 0) {
        SendButtonCommandToParent(pThis);
    }
    ButtonDefault(pThis);
}
// OnUpdateToolTips(WPARAM, LPARAM): relays the mouse state to the tooltip
// helper.  The retail body (RVA 0x1f4f0) drives the tooltip-manager global
// (0x1803b25e8) which is not modeled; the guard checks are kept.
// Symbol: ?OnUpdateToolTips@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnUpdateToolTips_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long wParam, long long /*lParam*/)
{
    auto* button = static_cast<CMFCButton*>(pThis);
    if (button->m_pToolTip && button->m_pToolTip->m_hWnd && (wParam & 0x40)) {
        CString text;
        impl__GetText_CToolTipCtrl__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd___K_Z(button->m_pToolTip, text, button, 0);
        impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(&button->m_pToolTip, button, 0x40);
        if (button->m_pToolTip) impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(button->m_pToolTip, button, text, nullptr, 0);
    }
    return 0;
}
// PreCreateWindow(CREATESTRUCTW&): decodes the button style and forces the
// BS_OWNERDRAW bit (style = (style & ~BS_PUSHBUTTON) | BS_OWNERDRAW).
// Retail RVA 0x1cd30.
// Symbol: ?PreCreateWindow@CMFCButton@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMFCButton__MEAAHAEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct)
{
    if (pThis == nullptr || lpCreateStruct == nullptr) return FALSE;
    impl__InitStyle_CMFCButton__IEAAXK_Z(pThis, lpCreateStruct->style);
    lpCreateStruct->style = (lpCreateStruct->style & ~1u) | 0xA;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(static_cast<CWnd*>(pThis), lpCreateStruct);
}
// PreSubclassWindow(): decodes the live window style, then forces
// BS_OWNERDRAW via ModifyStyle(1, 0xB, 0).  Retail RVA 0x1cd00.
// Symbol: ?PreSubclassWindow@CMFCButton@@MEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CMFCButton__MEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (s->m_hWnd == nullptr) return;
    LONG_PTR style = ::GetWindowLongPtrW(s->m_hWnd, GWL_STYLE);
    impl__InitStyle_CMFCButton__IEAAXK_Z(pThis, static_cast<unsigned long>(style));
    impl__ModifyStyle_CWnd__SAHPEAUHWND____KKI_Z(s->m_hWnd, 1, 0xB, 0);
}
// PreTranslateMessage(MSG*): relays mouse messages to the tooltip helper,
// turns VK_RETURN into a WM_COMMAND click, and handles the radio-group
// keyboard navigation (VK_SPACE toggles, arrow keys move the check).
// Transcribed from retail RVA 0x1e560.
// Symbol: ?PreTranslateMessage@CMFCButton@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z(
    void* pThis, MSG* pMsg)
{
    if (pThis == nullptr || pMsg == nullptr) return 0;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);

    // (a) Relay mouse messages to the tooltip helper.
    if (s->m_pToolTip != nullptr) {
        HWND hwndHelper = *reinterpret_cast<HWND*>(reinterpret_cast<char*>(s->m_pToolTip) + 0x40);
        if (hwndHelper != nullptr &&
            pMsg->message >= WM_MOUSEMOVE && pMsg->message <= WM_LBUTTONUP) {
            ::SendMessageW(hwndHelper, 0x407 /* TTM_RELAYEVENT */, 0,
                           reinterpret_cast<LPARAM>(pMsg));
        }
    }

    if (pMsg->message == WM_KEYDOWN) {
        // (b) VK_RETURN behaves like a click.  Retail gates this on the global
        // animation pointer (0x1803be288) being null; that global is not
        // modeled, so the path is always taken.
        if (pMsg->wParam == VK_RETURN && !impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) {
            HWND hParent = ::GetParent(s->m_hWnd);
            void* pParent = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hParent);
            if (pParent != nullptr) {
                SendButtonCommandToParent(pThis);
                return 1;
            }
        }

        // (c) Auto-toggle keyboard navigation.
        if (s->m_bAutoCheck != 0) {
            HWND hParent = ::GetParent(s->m_hWnd);
            void* pParent = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hParent);
            if (pParent != nullptr) {
                switch (pMsg->wParam) {
                case VK_SPACE:
                    if (s->m_bCheckButton != 0) {
                        s->m_bChecked = (s->m_bChecked == 0) ? 1 : 0;
                        if (s->m_hWnd != nullptr) {
                            ::RedrawWindow(s->m_hWnd, nullptr, nullptr,
                                           RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                        }
                        SendButtonCommandToParent(pThis);
                        return 1;
                    }
                    break;
                case VK_LEFT:
                case VK_UP:
                    if (impl__CheckNextPrevRadioButton_CMFCButton__IEAAHH_Z(pThis, 0) != 0) {
                        return 1;
                    }
                    break;
                case VK_RIGHT:
                case VK_DOWN:
                    if (impl__CheckNextPrevRadioButton_CMFCButton__IEAAHH_Z(pThis, 1) != 0) {
                        return 1;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }
    return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(static_cast<CWnd*>(pThis), pMsg);
}
extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);
static CFont* ButtonFontFromHandle(HFONT font) { return reinterpret_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(font)); }
// Retail mfc140u RVA 0x1eaa0.
// Symbol: ?SelectFont@CMFCButton@@MEAAPEAVCFont@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z(
    void* pThis, void* pDC)
{
    if (pThis == nullptr) return nullptr;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (s->m_hFont != nullptr &&
        ::GetObjectType(reinterpret_cast<HGDIOBJ>(s->m_hFont)) != OBJ_FONT) {
        s->m_hFont = nullptr;
    }
    void* previous = s->m_hFont
        ? RetailControlCall<void*>(pDC, 12, ButtonFontFromHandle(s->m_hFont))
        : RetailControlCall<void*>(pDC, 11, int(DEFAULT_GUI_FONT));
    if (!previous) AfxThrowInvalidArgException();
    return previous;
}
// SetAutorepeatMode(int): stores the autorepeat timer interval.  Retail RVA
// 0x1f0d0 (single store into m_nAutoRepeatTimeDelay at 0x144).
// Symbol: ?SetAutorepeatMode@CMFCButton@@QEAAXH@Z
extern "C" void MS_ABI impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(
    void* pThis, int nMode)
{
    if (pThis == nullptr) return;
    reinterpret_cast<S_Cmfcbutton*>(pThis)->m_nAutoRepeatTimeDelay = nMode;
}
extern "C" BOOL MS_ABI impl__Load_CPngImage__QEAAHIPEAUHINSTANCE_____Z(void*, UINT, HINSTANCE);
extern "C" HGDIOBJ MS_ABI impl__Detach_CGdiObject__QEAAPEAXXZ(CGdiObject*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" void MS_ABI impl__ClearImages_CMFCButton__IEAAXH_Z(void*, int);
// Retail helper RVA 0x1dc10: CPngImage has the CBitmap layout; detach on success.
static HBITMAP ButtonBitmapResource(UINT resource) {
    if (!resource) return nullptr;
    CBitmap png;
    if (impl__Load_CPngImage__QEAAHIPEAUHINSTANCE_____Z(&png, static_cast<WORD>(resource), nullptr))
        return static_cast<HBITMAP>(impl__Detach_CGdiObject__QEAAPEAXXZ(&png));
    const wchar_t* name = MAKEINTRESOURCEW(static_cast<WORD>(resource));
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP);
    return module ? static_cast<HBITMAP>(::LoadImageW(module, name, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS)) : nullptr;
}
// Retail RVA 0x1dd00: clear the selected trio and load owned resource bitmaps.
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXIIHI@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXIIHI_Z(
    void* pThis, unsigned int resource, unsigned int hot, int checked, unsigned int disabled) {
    if (!pThis) return;
    impl__ClearImages_CMFCButton__IEAAXH_Z(pThis, checked);
    if (!resource) return;
    HBITMAP bitmap = ButtonBitmapResource(resource);
    HBITMAP bitmapHot = ButtonBitmapResource(hot);
    HBITMAP bitmapDisabled = ButtonBitmapResource(disabled);
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(pThis, bitmap, TRUE, bitmapHot, FALSE, checked, bitmapDisabled);
}
// SetImageInternal(HBITMAP, int, HBITMAP, int, int, HBITMAP): bitmap image
// setter.  Retail (RVA 0x1da00) calls an InitStyle-like helper and drives the
// image objects; the primary bitmap is kept in the first image object's
// handle slot (0x1f8) which OnGetImage reads back.
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXPEAUHBITMAP__@@H0HH0@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
    void* pThis, void* bitmap, int destroy, void* hot, int mapColors, int checked, void* disabled) {
    if (pThis) static_cast<CMFCButton*>(pThis)->SetBitmapImages(static_cast<HBITMAP>(bitmap), destroy, static_cast<HBITMAP>(hot), mapColors, checked, static_cast<HBITMAP>(disabled));
}
// SetImageInternal(HICON, int, HICON, int, HICON, int): icon image setter.
// Retail (RVA 0x1d6f0) resolves the icon dimensions via GetIconInfo/GetObject
// and drives the image objects; the observable subset kept here is the icon
// handle slot plus the m_sizeImage (0x148/0x14c) dimensions.
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXPEAUHICON__@@H0H0H@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
    void* pThis, void* icon, int destroy, void* hot, int checked, void* disabled, int alpha) {
    if (pThis) static_cast<CMFCButton*>(pThis)->SetIconImages(static_cast<HICON>(icon), destroy, static_cast<HICON>(hot), checked, static_cast<HICON>(disabled), alpha);
}
// SetImage(UINT, UINT, UINT) / SetCheckedImage(UINT, UINT, UINT): route into
// the UINT SetImageInternal overload with bChecked = 0 / 1.  Retail RVAs
// 0x1d650 / 0x1d6d0.
// Symbol: ?SetImage@CMFCButton@@QEAAXIII@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXIII_Z(
    void* pThis, unsigned int nID, unsigned int nImage, unsigned int nCheckedImage)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXIIHI_Z(pThis, nID, nImage, 0, nCheckedImage);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXIII@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXIII_Z(
    void* pThis, unsigned int nID, unsigned int nImage, unsigned int nCheckedImage)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXIIHI_Z(pThis, nID, nImage, 1, nCheckedImage);
}
// SetImage(HBITMAP, int, HBITMAP, int, HBITMAP) / checked variant: route into
// the HBITMAP SetImageInternal overload with bChecked = 0 / 1.  Retail RVAs
// 0x1d620 / 0x1d6a0.
// Symbol: ?SetImage@CMFCButton@@QEAAXPEAUHBITMAP__@@H0H0@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXPEAUHBITMAP____H0H0_Z(
    void* pThis, void* hBitmap, int bAutoDestroy, void* hBitmapHot,
    int bAutoDestroyHot, void* hBitmapChecked)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
        pThis, hBitmap, bAutoDestroy, hBitmapHot, bAutoDestroyHot, 0, hBitmapChecked);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXPEAUHBITMAP__@@H0H0@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXPEAUHBITMAP____H0H0_Z(
    void* pThis, void* hBitmap, int bAutoDestroy, void* hBitmapHot,
    int bAutoDestroyHot, void* hBitmapChecked)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
        pThis, hBitmap, bAutoDestroy, hBitmapHot, bAutoDestroyHot, 1, hBitmapChecked);
}
// SetImage(HICON, int, HICON, int, HICON) / checked variant: route into the
// HICON SetImageInternal overload with bChecked = 0 / 1.  Retail RVAs
// 0x1d5f0 / 0x1d670.  Note the retail parameter order is
// (hIcon, bAutoDestroy, hIconHot, hIconChecked, bAutoDestroyHot).
// Symbol: ?SetImage@CMFCButton@@QEAAXPEAUHICON__@@H00H@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXPEAUHICON____H00H_Z(
    void* pThis, void* hIcon, int bAutoDestroy, void* hIconHot,
    void* hIconChecked, int bAutoDestroyHot)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
        pThis, hIcon, bAutoDestroy, hIconHot, 0, hIconChecked, bAutoDestroyHot);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXPEAUHICON__@@H00H@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXPEAUHICON____H00H_Z(
    void* pThis, void* hIcon, int bAutoDestroy, void* hIconHot,
    void* hIconChecked, int bAutoDestroyHot)
{
    if (pThis == nullptr) return;
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
        pThis, hIcon, bAutoDestroy, hIconHot, 1, hIconChecked, bAutoDestroyHot);
}
// SetMouseCursor(HICON): installs a custom cursor.  Retail RVA 0x1e7d0
// (single store into m_hCursor at 0xb08).
// Symbol: ?SetMouseCursor@CMFCButton@@QEAAXPEAUHICON__@@@Z
extern "C" void MS_ABI impl__SetMouseCursor_CMFCButton__QEAAXPEAUHICON_____Z(
    void* pThis, void* hCursor)
{
    if (pThis == nullptr) return;
    reinterpret_cast<S_Cmfcbutton*>(pThis)->m_hCursor = reinterpret_cast<HICON>(hCursor);
}
// SetMouseCursorHand(): installs the standard hand cursor.  Retail
// (RVA 0x1e7e0) takes it from a cached visual-manager cursor; LoadCursorW
// with IDC_HAND is the public equivalent.
// Symbol: ?SetMouseCursorHand@CMFCButton@@QEAAXXZ
extern "C" void MS_ABI impl__SetMouseCursorHand_CMFCButton__QEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    // TODO(clean-room): uses LoadCursorW(IDC_HAND) instead of the cached
    // visual-manager cursor (0x18006c790).
    reinterpret_cast<S_Cmfcbutton*>(pThis)->m_hCursor =
        ::LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_HAND));
}
// SetStdImage(CMenuImages::IMAGES_IDS, IMAGE_STATE, IMAGE_STATE): stores the
// standard-image id/state triplet.  Retail (RVA 0x1dd80) also fills the
// 8-byte m_sizeImage slot from CMenuImages::GetImage (internal 0x18008f600)
// and a vtable-side-effect call; the image lookup is not modeled, so the size
// slot is cleared.
// Symbol: ?SetStdImage@CMFCButton@@QEAAXW4IMAGES_IDS@CMenuImages@@W4IMAGE_STATE@3@0@Z
extern "C" void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
    void* pThis, int nImageId, int nState, int nStateHot)
{
    if (pThis == nullptr) return;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    RetailControlCall<void>(pThis, 93);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&s->m_sizeImage);
    s->m_nStdImageId = nImageId;          // 0xae8
    s->m_nStdImageDisabledId = nStateHot;  // 0xaec
    s->m_StdImageState = nState;                 // 0xaf0
}
// SizeToContent(BOOL): computes the size the button needs for its text and
// image plus the fixed margins (GetImageHorzMargin = 10, GetVertMargin = 5),
// and resizes the window when bCalcOnly is FALSE.  The retail body
// (RVA 0x1e280) measures the text through internal font/CString helpers; a
// DrawTextW DT_CALCRECT pass is the equivalent.  CSize is returned through
// the hidden return slot (this in %rcx, slot in %rdx).
// Symbol: ?SizeToContent@CMFCButton@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z(
    void* pThis, CSize* pRet, int bCalcOnly)
{
    if (!pRet) return pRet;
    pRet->cx = 0;
    pRet->cy = 0;
    if (pThis == nullptr) return pRet;
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (s->m_hWnd == nullptr) return pRet;

    // Text extent using the cached menu font (or the stock default GUI font).
    int textW = 0;
    int textH = 0;
    wchar_t buf[1024];
    const int nLen = ::GetWindowTextW(s->m_hWnd, buf, 1024);
    HDC hdc = ::GetDC(s->m_hWnd);
    if (hdc != nullptr) {
        HFONT hFont = reinterpret_cast<HFONT>(s->m_hFont);
        if (hFont == nullptr) {
            hFont = reinterpret_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
        }
        HGDIOBJ hOld = ::SelectObject(hdc, hFont);
        RECT rc = {0, 0, 0, 0};
        if (nLen > 0) {
            ::DrawTextW(hdc, buf, nLen, &rc, DT_CALCRECT | DT_SINGLELINE);
            textW = rc.right - rc.left;
            textH = rc.bottom - rc.top;
        }
        ::SelectObject(hdc, hOld);
        ::ReleaseDC(s->m_hWnd, hdc);
    }

    const int iconW = s->m_sizeImage.cx;
    const int iconH = s->m_sizeImage.cy;
    const int marginX = RetailControlCall<int>(pThis, 102);
    const int marginY = RetailControlCall<int>(pThis, 103);
    if (s->m_bTopImage == 0) {
        // Side-by-side layout.
        pRet->cx = iconW + marginX + textW + (textW > 0 ? marginX : 0);
        pRet->cy = 2 * marginY + (textH > iconH ? textH : iconH);
    } else {
        pRet->cx = marginX + (textW > iconW ? textW : iconW) + (textW > 0 ? marginX : 0);
        pRet->cy = iconH + marginY + textH + (iconH > 0 ? marginY : 0) +
                   (textH > 0 ? marginY : 0);
    }

    if (bCalcOnly == 0) {
        ::SetWindowPos(s->m_hWnd, nullptr, 0, 0, pRet->cx, pRet->cy,
                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return pRet;
}
// UncheckRadioButtonsInGroup(): unchecks every checked CMFCButton radio
// sibling in the WS_GROUP, removing WS_TABSTOP from them, then restores
// WS_TABSTOP on `this`.  Transcribed from retail RVA 0x1efb0 (same walk as
// the private helper in the feature-34 batch, reimplemented here).
// Symbol: ?UncheckRadioButtonsInGroup@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__UncheckRadioButtonsInGroup_CMFCButton__IEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    UncheckRadioButtonsInGroupImpl_Cmfcbutton(reinterpret_cast<S_Cmfcbutton*>(pThis));
}
// get_accState(tagVARIANT, VARIANT*): MSAA state for the child variant.
// Retail (RVA 0x1fb00) resolves the child index through an internal
// VariantChangeType helper that fills *pvarVal, then ORs the button state
// bits into pvarVal->lVal: STATE_SYSTEM_FOCUSED (0x80) while a click is in
// progress, and for a checked button STATE_SYSTEM_SELECTED (0x2) when
// m_bRadioButton is set, else STATE_SYSTEM_CHECKED (0x10).
// Symbol: ?get_accState@CMFCButton@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CMFCButton__UEAAJUtagVARIANT__PEAU2__Z(
    void* pThis, const VARIANT& varChild, VARIANT* pvarVal)
{
    VARIANT child = varChild;
    HRESULT result = impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z(pThis, &child, pvarVal);
    if (FAILED(result)) return result;
    auto* button = static_cast<CMFCButton*>(pThis);
    if (button->m_bHighlighted) pvarVal->lVal |= STATE_SYSTEM_FOCUSED;
    if (button->m_bChecked) pvarVal->lVal |= button->m_bRadioButton ? STATE_SYSTEM_SELECTED : STATE_SYSTEM_CHECKED;
    return result;
}
// OnEraseBkgnd always reports the background as erased (the button paints
// everything itself through the draw virtuals).
// Symbol: ?OnEraseBkgnd@CMFCButton@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCButton__IEAAHPEAVCDC___Z(
    void* /*pThis*/, void* /*pDC*/)
{
    return 1;
}
// OnGetFont returns the font handle stored in the CString slot at 0xb00.
// Symbol: ?OnGetFont@CMFCButton@@IEAAPEAUHFONT__@@XZ
extern "C" void* MS_ABI impl__OnGetFont_CMFCButton__IEAAPEAUHFONT____XZ(
    void* pThis)
{
    if (pThis == nullptr) return nullptr;
    return reinterpret_cast<S_MfcFeature34Impl*>(pThis)->m_hFont;
}
// GetImageHorzMargin: fixed 10-pixel horizontal margin.
// Symbol: ?GetImageHorzMargin@CMFCButton@@MEBAHXZ
extern "C" int MS_ABI impl__GetImageHorzMargin_CMFCButton__MEBAHXZ(
    void* /*pThis*/)
{
    return 10;
}
// GetVertMargin: fixed 5-pixel vertical margin.
// Symbol: ?GetVertMargin@CMFCButton@@MEBAHXZ
extern "C" int MS_ABI impl__GetVertMargin_CMFCButton__MEBAHXZ(
    void* /*pThis*/)
{
    return 5;
}
// OnGetCheck returns the check state only for radio/check buttons.
// Symbol: ?OnGetCheck@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnGetCheck_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long /*wParam*/, long long /*lParam*/)
{
    if (pThis == nullptr) return 0;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    if (s->m_bCheckButton == 0 && s->m_bRadioButton == 0) return 0;
    return s->m_bChecked != 0 ? 1 : 0;
}
// EnableWindowsTheming(int): static member, stores into the class static
// m_bWinXPTheme (defined in feature_static_data.cpp).
// Symbol: ?EnableWindowsTheming@CMFCButton@@SAXH@Z
extern "C" void MS_ABI impl__EnableWindowsTheming_CMFCButton__SAXH_Z(
    int bEnable)
{
    impl__m_bWinXPTheme_CMFCButton__1HA = bEnable;
}
// InitStyle(UINT): decodes the button style bits into the radio/check/toggle
// flags and the flat-style, and lazily probes whether WinXP theming is
// available (once).
// Symbol: ?InitStyle@CMFCButton@@IEAAXK@Z
extern "C" void MS_ABI impl__InitStyle_CMFCButton__IEAAXK_Z(
    void* pThis, unsigned long dwStyle)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);

    switch (dwStyle & 0xf) {
    case 0x2: // BS_CHECKBOX
        s->m_bCheckButton = 1;
        break;
    case 0x3: // BS_AUTOCHECKBOX
        s->m_bCheckButton = 1;
        s->m_bAutoCheck = 1;
        break;
    case 0x4: // BS_RADIOBUTTON
        s->m_bRadioButton = 1;
        break;
    case 0x9: // BS_AUTORADIOBUTTON
        s->m_bAutoCheck = 1;
        s->m_bRadioButton = 1;
        break;
    default:
        break;
    }

    if (s->m_bCheckButton != 0 || s->m_bRadioButton != 0) {
        switch (dwStyle & 0x300) {
        case 0x100: s->m_nAlignStyle = 0; break; // BS_LEFT
        case 0x200: s->m_nAlignStyle = 1; break; // BS_RIGHT
        case 0x300: s->m_nAlignStyle = 2; break; // BS_CENTER
        default: break;
        }
    }

    // Retail 0x1cdf7: test manifest resource #1, type L"24", once.
    if (!impl__m_bWinXPThemeWasChecked_CMFCButton__1HA) {
        if (!impl__m_bWinXPTheme_CMFCButton__1HA)
            impl__m_bWinXPTheme_CMFCButton__1HA = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(1), L"24") != nullptr;
        impl__m_bWinXPThemeWasChecked_CMFCButton__1HA = TRUE;
    }
}
// EnableMenuFont(BOOL, BOOL): stores the shared menu font (or NULL when
// disabled) into the 0xb00 slot and redraws when requested.
// Symbol: ?EnableMenuFont@CMFCButton@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableMenuFont_CMFCButton__QEAAXHH_Z(
    void* pThis, int bEnable, int bRedraw)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    if (bEnable != 0) {
        // Retail stores the process-global MFC menu font (0x1803c17d0).
        // DEFAULT_GUI_FONT is the closest public equivalent.
        // TODO(clean-room): uses DEFAULT_GUI_FONT instead of the MFC global.
        s->m_hFont = reinterpret_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    } else {
        s->m_hFont = nullptr;
    }
    if (bRedraw != 0) {
        HWND hwnd = s->m_hWnd;
        if (hwnd != nullptr) {
            ::InvalidateRect(hwnd, nullptr, TRUE);
            ::UpdateWindow(hwnd);
        }
    }
}
// OnSetCheck(WPARAM, LPARAM): mirrors OnGetCheck; updates m_bChecked when the
// requested state differs from the current one and unchecks the radio group.
// Symbol: ?OnSetCheck@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnSetCheck_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long wParam, long long /*lParam*/)
{
    if (pThis == nullptr) return 0;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    if (s->m_bCheckButton == 0 && s->m_bRadioButton == 0) return 0;

    const int bNewCheck = (wParam != 0) ? 1 : 0;
    if ((bNewCheck == 0) == (s->m_bChecked == 0)) {
        return 0; // state unchanged
    }
    s->m_bChecked = bNewCheck;
    if (s->m_bRadioButton != 0) {
        UncheckRadioButtonsInGroupImpl_MfcFeature34Impl(s);
    }
    if (s->m_hWnd != nullptr) {
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
    }
    return 0;
}
// OnGetImage(WPARAM, LPARAM): wParam==0 returns the first image object's
// bitmap cell (0x1f8); wParam==1 returns the icon from the image object.
// Symbol: ?OnGetImage@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnGetImage_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long wParam, long long /*lParam*/)
{
    if (pThis == nullptr) return 0;
    if (wParam == 0) {
        // m_Images[0] + 0xa0 holds the bitmap handle.
        return static_cast<long long>(reinterpret_cast<long long>(
            *reinterpret_cast<void**>(reinterpret_cast<char*>(pThis) + 0x1f8)));
    }
    if (wParam == 1) {
        return reinterpret_cast<long long>(static_cast<CMFCButton*>(pThis)->m_Image.ExtractIcon(0));
    }
    return 0;
}
// CleanUp(): virtual cleanup -- resets the icon, the image indices and the six
// 408-byte image objects.
// Symbol: ?CleanUp@CMFCButton@@UEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCButton__UEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    s->m_sizeImage = CSize(0, 0);
    s->m_nStdImageId = -1;
    s->m_nStdImageDisabledId = -1;
    // Retail runs the image-object reset ctor (0x18016f690) on all six.
    // TODO(clean-room): image objects are zeroed instead of reconstructed.
    for (int i = 0; i < 6; ++i) {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(reinterpret_cast<CMFCToolBarImages*>(reinterpret_cast<char*>(s) + 0x158 + i * 0x198));
    }
}
// ClearImages(BOOL): like CleanUp but clears the first three image objects
// (or the last three when bClearImages == FALSE) plus the icon state.
// Symbol: ?ClearImages@CMFCButton@@IEAAXH@Z
extern "C" void MS_ABI impl__ClearImages_CMFCButton__IEAAXH_Z(
    void* pThis, int bClearImages)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    s->m_sizeImage = CSize(0, 0);
    s->m_nStdImageId = -1;
    s->m_nStdImageDisabledId = -1;
    // TODO(clean-room): image objects are zeroed instead of reconstructed.
    const int first = (bClearImages != 0) ? 3 : 0;
    for (int i = 0; i < 3; ++i) {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(reinterpret_cast<CMFCToolBarImages*>(reinterpret_cast<char*>(s) + 0x158 + (first + i) * 0x198));
    }
}
// OnMouseMove(UINT, CPoint): hot-tracking -- highlights the button while the
// pointer is inside and the left button is down, captures the mouse, and
// clears the states when the pointer leaves.
// Symbol: ?OnMouseMove@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCButton__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, POINT point)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    s->m_bHover = 0;

    const bool bLeftDown = (nFlags & MK_LBUTTON) != 0;
    const bool bNeedTracking =
        bLeftDown || s->m_nFlatStyle != 0 ||
        (impl__m_bWinXPTheme_CMFCButton__1HA != 0 && !s->m_bDontUseWinXPTheme);
    if (!bNeedTracking) {
        ButtonDefault(pThis); return;
    }
    HWND hwnd = s->m_hWnd;
    if (hwnd == nullptr) return;

    RECT clientRect;
    std::memset(&clientRect, 0, sizeof(clientRect));
    ::GetClientRect(hwnd, &clientRect);

    POINT ptScreen = point;
    ::ClientToScreen(hwnd, &ptScreen);

    bool changed = false;
    if (::PtInRect(&clientRect, point)) {
        HWND hwndUnder = ::WindowFromPoint(ptScreen);
        void* pUnder = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hwndUnder);
        HWND hwndOf = (pUnder != nullptr)
                          ? *reinterpret_cast<HWND*>(reinterpret_cast<char*>(pUnder) + 0x40)
                          : nullptr;
        if (hwndOf != hwnd) {
            goto not_over_button;
        }
        s->m_bHover = 1;
        if (s->m_bHighlighted == 0) {
            s->m_bHighlighted = 1;
            changed = true;
        }
        if (bLeftDown) {
            if (s->m_bPushed == 0 && s->m_bClickiedInside != 0) {
                s->m_bPushed = 1;
                changed = true;
            }
        }
        if (s->m_bCaptured == 0) {
            ::SetCapture(hwnd);
            s->m_bCaptured = 1;
            changed = true;
        }
    } else {
not_over_button:
        if (bLeftDown) {
            if (s->m_bPushed != 0) {
                s->m_bPushed = 0;
                changed = true;
            }
        } else {
            if (s->m_bHighlighted != 0) {
                s->m_bHighlighted = 0;
                changed = true;
            }
        }
        if (s->m_bCaptured != 0 && !bLeftDown) {
            ::ReleaseCapture();
            s->m_bCaptured = 0;
        }
    }
    if (changed) {
        ::InvalidateRect(hwnd, nullptr, TRUE);
        ::UpdateWindow(hwnd);
    }
    ButtonDefault(pThis);
}
// OnLButtonDown(UINT, CPoint): for multiline buttons forwards the press to the
// parent as WM_COMMAND; otherwise records pressed state, captures the mouse and
// starts the autorepeat timer.
// Symbol: ?OnLButtonDown@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCButton__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nFlags*/, POINT /*point*/)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    HWND hwnd = s->m_hWnd;
    if (hwnd == nullptr) return;

    if (s->m_bResponseOnButtonDown != 0) {
        HWND hParent = ::GetParent(hwnd);
        if (hParent != nullptr) {
            WORD id = static_cast<WORD>(::GetDlgCtrlID(hwnd));
            ::SendMessageW(hParent, WM_COMMAND, MAKEWPARAM(id, 0), reinterpret_cast<LPARAM>(hwnd));
        }
    } else {
        s->m_bPushed = 1;
        s->m_bClickiedInside = 1;
        s->m_bHighlighted = 1;
        if (s->m_bCaptured == 0) {
            ::SetCapture(hwnd);
            s->m_bCaptured = 1;
        }
        ::InvalidateRect(hwnd, nullptr, TRUE);
        ::UpdateWindow(hwnd);
        if (s->m_nAutoRepeatTimeDelay > 0) {
            ::SetTimer(hwnd, 0xec0d, static_cast<UINT>(s->m_nAutoRepeatTimeDelay), nullptr);
        }
    }
    ButtonDefault(pThis);
}
// OnLButtonUp(UINT, CPoint): completes the click -- toggles radio/check state,
// sends BN_CLICKED, releases the capture, kills the autorepeat timer and pops
// the tooltip.
// Symbol: ?OnLButtonUp@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCButton__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nFlags*/, POINT /*point*/)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    HWND hwnd = s->m_hWnd;
    if (hwnd == nullptr) return;

    const bool bClickedInside =
        s->m_bPushed != 0 && s->m_bClickiedInside != 0 && s->m_bHighlighted != 0;
    s->m_bPushed = 0;
    s->m_bClickiedInside = 0;
    s->m_bHighlighted = 0;

    if (bClickedInside) {
        if (s->m_bAutoCheck != 0) {
            if (s->m_bCheckButton != 0) {
                s->m_bChecked = (s->m_bChecked == 0) ? 1 : 0; // toggle
            } else if (s->m_bRadioButton != 0 && s->m_bChecked == 0) {
                s->m_bChecked = 1;
                UncheckRadioButtonsInGroupImpl_MfcFeature34Impl(s);
            }
        }
    }

    if (s->m_bWasDblClk != 0) {
        s->m_bWasDblClk = 0;
        HWND hParent = ::GetParent(hwnd);
        if (hParent != nullptr) {
            WORD id = static_cast<WORD>(::GetDlgCtrlID(hwnd));
            ::SendMessageW(hParent, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED),
                           reinterpret_cast<LPARAM>(hwnd));
        }
    }

    if (::IsWindow(hwnd)) {
        ::RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        ButtonDefault(pThis);
        if (::IsWindow(hwnd)) {
            if (s->m_bCaptured != 0) {
                ::ReleaseCapture();
                s->m_bCaptured = 0;
            }
            if (s->m_nAutoRepeatTimeDelay > 0) {
                ::KillTimer(hwnd, 0xec0d);
            }
            if (s->m_pToolTip != nullptr) {
                HWND hwndHelper = *reinterpret_cast<HWND*>(reinterpret_cast<char*>(s->m_pToolTip) + 0x40);
                if (hwndHelper != nullptr) {
                    ::SendMessageW(hwndHelper, 0x41c, 0, 0); // TTM_POP
                }
            }
        }
    }
}
// OnLButtonDblClk(UINT, CPoint): treats a double-click like a press (sets the
// pressed/hover/click states, redraws) and marks the button as pushed.
// Symbol: ?OnLButtonDblClk@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCButton__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nFlags*/, POINT /*point*/)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    s->m_bPushed = 1;
    s->m_bClickiedInside = 1;
    s->m_bHighlighted = 1;
    if (s->m_hWnd != nullptr) {
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
    }
    ButtonDefault(pThis);
    s->m_bWasDblClk = 1;
}
// OnCancelMode(): releases the capture (if held), resets the pressed/hover
// states, redraws and kills the autorepeat timer.
// Symbol: ?OnCancelMode@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCButton__IEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    ButtonDefault(pThis);
    if (s->m_bCaptured != 0) {
        ::ReleaseCapture();
        s->m_bHighlighted = 0;
        s->m_bCaptured = 0;
        s->m_bPushed = 0;
        s->m_bClickiedInside = 0;
        s->m_bHover = 0;
        if (s->m_hWnd != nullptr) {
            ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
            ::UpdateWindow(s->m_hWnd);
        }
    }
    if (s->m_nAutoRepeatTimeDelay >= 0) {
        ::KillTimer(s->m_hWnd, 0xec0d);
    }
}
// OnKillFocus(CWnd*): releases the capture, resets the pressed/hover states and
// redraws.
// Symbol: ?OnKillFocus@CMFCButton@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCButton__IEAAXPEAVCWnd___Z(
    void* pThis, void* /*pNewWnd*/)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    ButtonDefault(pThis);
    if (s->m_bCaptured != 0) {
        ::ReleaseCapture();
        s->m_bCaptured = 0;
    }
    s->m_bPushed = 0;
    s->m_bClickiedInside = 0;
    s->m_bHighlighted = 0;
    s->m_bHover = 0;
    if (s->m_hWnd != nullptr) {
        ::InvalidateRect(s->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(s->m_hWnd);
    }
}
// OnEnable(BOOL): when disabling, resets the pressed states and capture; always
// redraws.
// Symbol: ?OnEnable@CMFCButton@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCButton__IEAAXH_Z(
    void* pThis, int bEnable)
{
    if (pThis == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    if (bEnable == 0) {
        s->m_bPushed = 0;
        s->m_bClickiedInside = 0;
        s->m_bHighlighted = 0;
        if (s->m_bCaptured != 0) {
            ::ReleaseCapture();
            s->m_bCaptured = 0;
        }
    }
    if (s->m_hWnd != nullptr) {
        ::RedrawWindow(s->m_hWnd, nullptr, nullptr,
                       RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    }
    ButtonDefault(pThis);
}
// CheckNextPrevRadioButton(BOOL): walks the radio group with
// GetNextDlgGroupItem, finds the next visible/enabled check-style sibling,
// checks it and notifies the parent.
// Symbol: ?CheckNextPrevRadioButton@CMFCButton@@IEAAHH@Z
extern "C" int MS_ABI impl__CheckNextPrevRadioButton_CMFCButton__IEAAHH_Z(
    void* pThis, int bNext)
{
    if (pThis == nullptr) return 0;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    if (s->m_bRadioButton == 0) return 0;
    HWND hwndThis = s->m_hWnd;
    if (hwndThis == nullptr) return 0;
    HWND hParent = ::GetParent(hwndThis);

    HWND hwndCurrent = hwndThis;
    for (;;) {
        HWND hwndNext = ::GetNextDlgGroupItem(hParent, hwndCurrent,
                                              (bNext != 0) ? FALSE : TRUE);
        if (hwndNext == nullptr || hwndNext == hwndThis) return 0;
        void* pNext = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hwndNext);
        if (pNext == pThis) return 0;
        if (pNext != nullptr && static_cast<CObject*>(pNext)->IsKindOf(RUNTIME_CLASS(CMFCButton)) &&
            *reinterpret_cast<int*>(reinterpret_cast<char*>(pNext) + 0x130) != 0) {
            // A check-style CMFCButton sibling; require it to be visible and
            // enabled (retail: (style & 0x18000000) == WS_VISIBLE).
            LONG_PTR style = ::GetWindowLongPtrW(hwndNext, GWL_STYLE);
            if ((style & 0x18000000L) == WS_VISIBLE) {
                if (*reinterpret_cast<int*>(reinterpret_cast<char*>(pNext) + 0x128) != 0) {
                    return 0; // already checked
                }
                ::SendMessageW(hwndNext, BM_SETCHECK, BST_CHECKED, 1);
                WORD id = static_cast<WORD>(::GetWindowLongPtrW(hwndNext, GWL_ID));
                // Retail resolves the parent CWnd via FromHandlePermanent and
                // sends WM_COMMAND to its m_hWnd (== hParent).
                ::SendMessageW(hParent, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED),
                               reinterpret_cast<LPARAM>(hwndNext));
                return 1;
            }
        }
        hwndCurrent = hwndNext;
    }
}
// OnDrawFocusRect(CDC*, const CRect&): deflates the rect, fills it with the
// focus color (unless themed/transparent) and draws the focus rectangle.
// Symbol: ?OnDrawFocusRect@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, void* pDC, const RECT* rect)
{
    if (pThis == nullptr || pDC == nullptr || rect == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    HDC hdc = hdc_of_MfcFeature34Impl(pDC);
    if (hdc == nullptr) return;

    RECT r = *rect;
    ::InflateRect(&r, -1, -1);

    COLORREF clrFocus = (s->m_clrFace != -1)
                            ? static_cast<COLORREF>(s->m_clrFace)
                            : ButtonColor(0x28);
    // TODO(clean-room): retail reads the color from the global state singleton
    // (0x1803c1648) when m_clrFace == -1.

    const bool bThemedTransparent =
        impl__m_bWinXPTheme_CMFCButton__1HA != 0 && !s->m_bDontUseWinXPTheme;
    if (!bThemedTransparent) {
        ::InflateRect(&r, -1, -1);
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(static_cast<CDC*>(pDC), &r, clrFocus, clrFocus);
    }
    ::DrawFocusRect(hdc, &r);
}
// OnDrawParentBackground(CDC*, CRect): fills the rect with the parent/button
// face background.  Retail forwards to the global visual-manager helper; that
// global is not modeled, so the button-face brush is used instead.
// Symbol: ?OnDrawParentBackground@CMFCButton@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawParentBackground_CMFCButton__UEAAXPEAVCDC__VCRect___Z(
    void* pThis, void* pDC, RECT rect)
{
    (void)pThis;
    if (pDC == nullptr) return;
    HDC hdc = hdc_of_MfcFeature34Impl(pDC);
    if (hdc == nullptr) return;
    // TODO(clean-room): global visual-manager OnDrawParentBackground not modeled.
    ::FillRect(hdc, &rect, ::GetSysColorBrush(COLOR_BTNFACE));
}
// OnFillBackground(CDC*, const CRect&): fills the button face; when checked,
// draws a highlight frame around the interior.
// Symbol: ?OnFillBackground@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, void* pDC, const RECT* rectClient)
{
    if (pThis == nullptr || pDC == nullptr || rectClient == nullptr) return;
    S_MfcFeature34Impl* s = reinterpret_cast<S_MfcFeature34Impl*>(pThis);
    HDC hdc = hdc_of_MfcFeature34Impl(pDC);
    if (hdc == nullptr) return;

    if (s->m_bTransparent) {
        impl__DrawParentBackground_AFX_GLOBAL_DATA__QEAAHPEAVCWnd__PEAVCDC__PEAUtagRECT___Z(ButtonGlobals(), static_cast<CWnd*>(pThis), static_cast<CDC*>(pDC), nullptr);
    } else {
        HBRUSH brush = s->m_clrFace == COLORREF(-1)
            ? *reinterpret_cast<HBRUSH*>(ButtonGlobals() + 0xb0) : ::CreateSolidBrush(s->m_clrFace);
        ::FillRect(hdc, rectClient, brush);
        if (s->m_clrFace != COLORREF(-1)) ::DeleteObject(brush);
    }

    if (s->m_bChecked != 0 && s->m_bHighlightChecked != 0) {
        if (!(s->m_bPushed != 0 && s->m_bHighlighted != 0)) {
            // Retail draws a highlight frame via 0x180056900; approximate with
            // a one-pixel highlight border.
            // TODO(clean-room): highlight frame approximated with FrameRect.
            RECT frame = *rectClient;
            ::InflateRect(&frame, -1, -1);
            ::FrameRect(hdc, &frame, ::GetSysColorBrush(COLOR_HIGHLIGHT));
        }
    }
}
// DrawBorder(CDC*, CRect&, UINT): draws the border and deflates rectClient by
// the space the border consumed.  Retail fills the face with global state
// colors; approximated with standard edge drawing.
// Symbol: ?DrawBorder@CMFCButton@@IEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__DrawBorder_CMFCButton__IEAAXPEAVCDC__AEAVCRect__I_Z(
    void* pThis, void* pDC, RECT* rectClient, unsigned int uiState)
{
    auto* button = static_cast<CMFCButton*>(pThis);
    auto* dc = static_cast<CDC*>(pDC);
    if (button->m_nFlatStyle == 3) { ::InflateRect(rectClient, -2, -2); return; }
    BOOL themed = impl__m_bWinXPTheme_CMFCButton__1HA && !button->m_bDontUseWinXPTheme;
    BOOL themeDrawn = themed && RetailControlCall<BOOL>(OpenMFCControlVisualManager(), 115, dc, *reinterpret_cast<const CRect*>(rectClient), button, uiState);
    bool pressed = (button->m_bPushed && button->m_bHighlighted) || (uiState & ODS_SELECTED) || button->m_bChecked;
    auto frame = [&](size_t light, size_t shadow) { impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc, rectClient, ButtonColor(light), ButtonColor(shadow)); };
    if (!pressed) {
        if (!themeDrawn && (button->m_nFlatStyle != 1 || button->m_bHighlighted)) {
            frame(0x30, 0x3c); ::InflateRect(rectClient, -1, -1);
            if (button->m_nFlatStyle == 0 || (button->m_nFlatStyle == 2 && button->m_bHighlighted)) frame(0x40, 0x2c);
            ::InflateRect(rectClient, -1, -1);
        } else ::InflateRect(rectClient, -2, -2);
    } else {
        if (!themeDrawn) {
            frame(0x3c, 0x30); ::InflateRect(rectClient, -1, -1);
            if (button->m_nFlatStyle != 1) frame(0x2c, 0x40);
            ::InflateRect(rectClient, -1, -1);
        } else ::InflateRect(rectClient, -2, -2);
        if (!themed) { rectClient->left += button->m_sizePushOffset.cx; rectClient->top += button->m_sizePushOffset.cy; }
    }
}
// OnDrawBorder(CDC*, CRect&, UINT): retail is a direct jump to DrawBorder
// (RVA 0x1ec30 -> 0x1f160); forwarded to the same implementation.
// Symbol: ?OnDrawBorder@CMFCButton@@MEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCButton__MEAAXPEAVCDC__AEAVCRect__I_Z(
    void* pThis, void* pDC, RECT* rectClient, unsigned int uiState)
{
    impl__DrawBorder_CMFCButton__IEAAXPEAVCDC__AEAVCRect__I_Z(
        pThis, pDC, rectClient, uiState);
}
// Retail mfc140u RVA 0x1d590.
// Symbol: ?OnDrawText@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@II@Z
extern "C" void MS_ABI impl__OnDrawText_CMFCButton__MEAAXPEAVCDC__AEBVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z(
    void* pThis, void* pDC, const RECT* rect, const void* strText,
    unsigned int uiFormat, unsigned int /*uiState*/)
{
    const auto& text = *static_cast<const CString*>(strText);
    RECT copy = *rect;
    RetailControlCall<int>(pDC, 28, text.GetString(), text.GetLength(), &copy, uiFormat);
}
// Retail mfc140u RVA 0x1cf60.
// Symbol: ?OnDraw@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    void* pThis, void* pDC, const RECT* rect, unsigned int uiState)
{
    auto* button = static_cast<CMFCButton*>(pThis);
    auto* dc = static_cast<CDC*>(pDC);
    RECT textRect = *rect, imageRect = *rect;
    int length = ::GetWindowTextLengthW(button->m_hWnd);
    std::wstring caption(length + 1, L'\0'); ::GetWindowTextW(button->m_hWnd, &caption[0], length + 1);
    CString text(caption.c_str());
    const int cx = button->m_sizeImage.cx, cy = button->m_sizeImage.cy;
    if (cx) {
        if (!text.IsEmpty()) {
            if (button->m_bTopImage) {
                int margin = RetailControlCall<int>(button, 103);
                textRect.top = imageRect.bottom = imageRect.top + cy + margin;
                textRect.bottom -= RetailControlCall<int>(button, 103);
            } else if (button->m_bRightImage) {
                textRect.right = imageRect.left = textRect.right - cx - RetailControlCall<int>(button, 102) / 2;
                imageRect.right -= RetailControlCall<int>(button, 102) / 2;
            } else {
                textRect.left += cx + RetailControlCall<int>(button, 102) / 2;
                imageRect.left += RetailControlCall<int>(button, 102) / 2;
                imageRect.right = textRect.left;
            }
        }
        ::InflateRect(&imageRect, -(imageRect.right - imageRect.left - cx) / 2, -std::max<LONG>((imageRect.bottom - imageRect.top - cy) / 2, 0));
    } else ::SetRectEmpty(&imageRect);
    auto* previous = RetailControlCall<CFont*>(button, 101, dc);
    if (!previous) { AfxThrowResourceException(); return; }
    ::SetBkMode(dc->GetSafeHdc(), TRANSPARENT);
    COLORREF color = button->m_clrRegular == COLORREF(-1) ? ::GetSysColor(COLOR_BTNTEXT) : button->m_clrRegular;
    if (button->m_bHighlighted && button->m_clrHover != COLORREF(-1)) color = button->m_clrHover;
    BOOL singleLine = text.IsEmpty() || wcschr(text.GetString(), L'\n') == nullptr;
    UINT format = singleLine ? 0x8024 : 0x8000;
    if (!singleLine) ::InflateRect(&textRect, 0, -RetailControlCall<int>(button, 103) / 2);
    if (button->m_nAlignStyle == 2) format |= DT_CENTER;
    else if (button->m_nAlignStyle == 1) { format |= DT_RIGHT; textRect.right -= RetailControlCall<int>(button, 102) / 2; }
    else if (button->m_nAlignStyle == 0) textRect.left += RetailControlCall<int>(button, 102) / 2;
    if (::GetWindowLongPtrW(button->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) format |= DT_RTLREADING;
    BOOL disabled = (uiState & ODS_DISABLED) && button->m_bGrayDisabled;
    if (disabled) {
        RetailControlCall<COLORREF>(dc, 14, ::GetSysColor(COLOR_BTNHIGHLIGHT));
        RECT shadow = textRect; ::OffsetRect(&shadow, 1, 1);
        RetailControlCall<void>(button, 100, dc, &shadow, &text, format, uiState);
        color = ::GetSysColor(COLOR_GRAYTEXT);
    }
    RetailControlCall<COLORREF>(dc, 14, color);
    if (button->m_bDelayFullTextTooltipSet) {
        SIZE extent = {};
        ::GetTextExtentPoint32W(dc->m_hAttribDC, text.GetString(), text.GetLength(), &extent);
        button->SetTooltip(singleLine && extent.cx > textRect.right - textRect.left ? text.GetString() : nullptr);
        button->m_bDelayFullTextTooltipSet = FALSE;
    }
    RetailControlCall<void>(button, 100, dc, &textRect, &text, format, uiState);
    if (!::IsRectEmpty(&imageRect)) {
        if (button->m_nStdImageId != -1) {
            int id = button->m_nStdImageId;
            if (disabled && button->m_nStdImageDisabledId) id = button->m_nStdImageDisabledId;
            CRect image(imageRect); CSize zero(0, 0);
            impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(dc, id, &image, button->m_StdImageState, &zero);
        } else {
            CMFCToolBarImages* checked = disabled && button->m_ImageCheckedDisabled.GetCount() ? &button->m_ImageCheckedDisabled :
                button->m_bHighlighted && button->m_ImageCheckedHot.GetCount() ? &button->m_ImageCheckedHot : &button->m_ImageChecked;
            CMFCToolBarImages* ordinary = disabled && button->m_ImageDisabled.GetCount() ? &button->m_ImageDisabled :
                button->m_bHighlighted && button->m_ImageHot.GetCount() ? &button->m_ImageHot : &button->m_Image;
            BOOL useChecked = button->m_bChecked && checked->GetCount();
            CMFCToolBarImages* images = useChecked ? checked : ordinary;
            if (images->GetCount()) {
                alignas(void*) unsigned char storage[0x18] = {};
                auto* state = reinterpret_cast<tagAFXDrawState*>(storage);
                impl__PrepareDrawImage_CMFCToolBarImages__QEAAHAEAUtagAFXDrawState__VCSize__H_Z(images, state, 0, FALSE);
                BOOL gray = disabled && !(useChecked ? button->m_ImageCheckedDisabled.GetCount() : button->m_ImageDisabled.GetCount());
                images->Draw(dc, imageRect.left, imageRect.top, 0, FALSE, gray, FALSE, FALSE, FALSE, 255);
                impl__EndDrawImage_CMFCToolBarImages__QEAAXAEAUtagAFXDrawState___Z(images, state);
            }
        }
    }
    RetailControlCall<CFont*>(dc, 12, previous);
}
// DrawItem(LPDRAWITEMSTRUCT): owner-draw entry point -- validates the control
// type, then invokes OnFillBackground, OnDrawBorder, OnDraw and OnDrawFocusRect.
// Symbol: ?DrawItem@CMFCButton@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CMFCButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    void* pThis, DRAWITEMSTRUCT* lpDIS)
{
    if (pThis == nullptr) return;
    if (lpDIS == nullptr || lpDIS->CtlType != ODT_BUTTON) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    // Retail 0x1cbd0: draw through CMemDC, then the retail drawing slots.
    struct Buffer {
        alignas(void*) unsigned char storage[0x68];
        Buffer(void* dc, void* wnd) { impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(storage, dc, wnd); }
        ~Buffer() { impl___1CMemDC__UEAA_XZ(storage); }
    } buffer(impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(lpDIS->hDC), pThis);
    void* dc = *reinterpret_cast<BOOL*>(buffer.storage + 0x10)
        ? static_cast<void*>(buffer.storage + 0x20) : *reinterpret_cast<void**>(buffer.storage + 8);
    RECT rect = lpDIS->rcItem;
    const UINT state = lpDIS->itemState;
    RetailControlCall<void>(pThis, 96, dc, &rect);
    RetailControlCall<void>(pThis, 97, dc, &rect, state);
    RetailControlCall<void>(pThis, 99, dc, &rect, state);
    if ((state & ODS_FOCUS) && static_cast<CMFCButton*>(pThis)->m_bDrawFocus)
        RetailControlCall<void>(pThis, 98, dc, &rect);
}
// OnInitControl(WPARAM, LPARAM): retail parses the "MFCButton_Style",
// "MFCButton_Autosize", "MFCButton_Tooltip" and "MFCButton_FullTextTool"
// window properties and the runtime font to configure the button.  Those
// property/registry lookups and the font helper are not modeled.
// Symbol: ?OnInitControl@CMFCButton@@IEAA_J_K_J@Z
extern "C" long long MS_ABI impl__OnInitControl_CMFCButton__IEAA_J_K_J_Z(
    void* pThis, unsigned long long /*wParam*/, long long /*lParam*/)
{
    if (pThis == nullptr) return 0;
    // TODO(clean-room): property/style parsing not modeled.
    return 0;
}
// OnDestroy(): cleans up the tooltip helper object at 0xaf8.
// Symbol: ?OnDestroy@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCButton__IEAAXXZ(
    void* pThis)
{
    if (pThis == nullptr) return;
    impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(&static_cast<CMFCButton*>(pThis)->m_pToolTip);
    impl__OnDestroy_CWnd__IEAAXXZ(static_cast<CWnd*>(pThis));
}

extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCToolBarImages__UEAA_XZ(void*);
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl**);
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(CToolTipCtrl**, CWnd*, UINT);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(CToolTipCtrl*, CWnd*, const wchar_t*, const RECT*, unsigned __int64);
extern "C" void MS_ABI impl__UpdateTipText_CToolTipCtrl__QEAAXPEB_WPEAVCWnd___K_Z(CToolTipCtrl*, const wchar_t*, CWnd*, unsigned __int64);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

// Retail 0x1c930. m_bAutoDestroyImage (+0x138) is not written by this ctor.
CMFCButton::CMFCButton() {
    InstallControlVft(this, g_retailVft_CMFCButton);
    m_sizeImage = CSize(0, 0);
    m_sizePushOffset = CSize(2, 2);
    m_nFlatStyle = 0;
    m_nAlignStyle = 2;
    m_bRightImage = m_bTopImage = m_bTransparent = FALSE;
    m_bDrawFocus = m_bHighlightChecked = m_bGrayDisabled = TRUE;
    m_bResponseOnButtonDown = m_bDontUseWinXPTheme = m_bWasDblClk = FALSE;
    m_bPushed = m_bClickiedInside = m_bHighlighted = m_bCaptured = m_bHover = FALSE;
    m_bChecked = m_bCheckButton = m_bRadioButton = m_bAutoCheck = FALSE;
    m_bFullTextTooltip = m_bDelayFullTextTooltipSet = FALSE;
    m_nAutoRepeatTimeDelay = 0;
    m_nStdImageId = m_nStdImageDisabledId = -1;
    m_StdImageState = 0;
    m_pToolTip = nullptr;
    m_hFont = nullptr;
    m_hCursor = nullptr;
    m_clrRegular = m_clrHover = m_clrFace = COLORREF(-1);
    m_bEnableActiveAccessibility = true;
}
// Retail 0x1cad0: delete tooltip, CleanUp (direct), then six image destructors.
CMFCButton::~CMFCButton() {
    InstallControlVft(this, g_retailVft_CMFCButton);
    impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(&m_pToolTip);
    impl__CleanUp_CMFCButton__UEAAXXZ(this);
}
void CMFCButton::SetImage(HICON icon, BOOL destroy, HICON hot, HICON disabled, BOOL alpha) {
    impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(this, icon, destroy, hot, FALSE, disabled, alpha);
}
void CMFCButton::SetFaceColor(COLORREF color, BOOL redraw) {
    m_clrFace = color;
    if (redraw && m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
}
void CMFCButton::SetTextColor(COLORREF color) { m_clrRegular = color; }
void CMFCButton::SetTextHotColor(COLORREF color) { m_clrHover = color; }
BOOL CMFCButton::IsOwnerDraw() const { return (GetStyle() & BS_TYPEMASK) == BS_OWNERDRAW; }
void CMFCButton::EnableFullTextTooltip(BOOL enable) { m_bFullTextTooltip = m_bDelayFullTextTooltipSet = enable; }
// Retail 0x1e700, using the existing tooltip-manager exports.
void CMFCButton::SetTooltip(const wchar_t* text) {
    if (!m_hWnd) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
    if (!text) {
        if (m_pToolTip && m_pToolTip->m_hWnd) ::SendMessageW(m_pToolTip->m_hWnd, TTM_ACTIVATE, FALSE, 0);
        return;
    }
    if (m_pToolTip && m_pToolTip->m_hWnd) {
        impl__UpdateTipText_CToolTipCtrl__QEAAXPEB_WPEAVCWnd___K_Z(m_pToolTip, text, this, 0);
    } else if (impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(&m_pToolTip, this, 0x40)) {
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(m_pToolTip, this, text, nullptr, 0);
    }
    if (m_pToolTip && m_pToolTip->m_hWnd) ::SendMessageW(m_pToolTip->m_hWnd, TTM_ACTIVATE, TRUE, 0);
}

extern "C" int MS_ABI impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(HBITMAP, int);
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(CMFCToolBarImages*, HBITMAP, int);
extern "C" int MS_ABI impl__AddIcon_CMFCToolBarImages__QEAAHPEAUHICON____H_Z(CMFCToolBarImages*, HICON, int);
// Retail 0x1da00: images own copies; the input handles are destroyed only on request.
void CMFCButton::SetBitmapImages(HBITMAP bitmap, BOOL destroy, HBITMAP hot, BOOL mapColors, BOOL checked, HBITMAP disabled) {
    impl__ClearImages_CMFCButton__IEAAXH_Z(this, checked);
    if (!bitmap) return;
    CMFCToolBarImages* images[] = {checked ? &m_ImageChecked : &m_Image, checked ? &m_ImageCheckedHot : &m_ImageHot, checked ? &m_ImageCheckedDisabled : &m_ImageDisabled};
    HBITMAP handles[] = {bitmap, hot, disabled};
    int count = disabled ? 3 : 2;
    for (int i = 0; i < count; ++i) {
        HBITMAP handle = handles[i];
        if (!handle) break;
        BITMAP info{};
        ::GetObjectW(handle, sizeof(info), &info);
        BOOL map = mapColors || (info.bmBitsPixel >= 9 && info.bmBitsPixel <= 31);
        BOOL alpha = !mapColors && info.bmBitsPixel == 32;
        if (!i) m_sizeImage = CSize(info.bmWidth, info.bmHeight);
        if (alpha) impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(handle, TRUE);
        images[i]->m_sizeImage = CSize(info.bmWidth, info.bmHeight);
        images[i]->m_clrTransparent = map ? RGB(192,192,192) : alpha ? COLORREF(-1) : ::GetSysColor(COLOR_BTNFACE);
        impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(images[i], handle, TRUE);
    }
    if (destroy) {
        if (hot) ::DeleteObject(hot);
        ::DeleteObject(bitmap);
        if (disabled) ::DeleteObject(disabled);
    }
}
// Retail 0x1d6f0: select the normal/checked trio, flatten non-alpha icons,
// set each cell size, copy through AddIcon, then release the supplied icons.
void CMFCButton::SetIconImages(HICON icon, BOOL destroy, HICON hot, BOOL checked, HICON disabled, BOOL alpha) {
    impl__ClearImages_CMFCButton__IEAAXH_Z(this, checked);
    if (!icon) return;
    CMFCToolBarImages* images[] = {checked ? &m_ImageChecked : &m_Image, checked ? &m_ImageCheckedHot : &m_ImageHot, checked ? &m_ImageCheckedDisabled : &m_ImageDisabled};
    HICON handles[] = {icon, hot, disabled};
    for (int i = 0, count = disabled ? 3 : 2; i < count; ++i) {
        HICON handle = handles[i];
        if (!handle) continue;
        ICONINFO info{};
        BITMAP bitmap{};
        ::GetIconInfo(handle, &info);
        ::GetObjectW(info.hbmColor, sizeof(bitmap), &bitmap);
        m_sizeImage = CSize(bitmap.bmWidth, bitmap.bmHeight);
        if (!alpha) {
            HDC dc = ::CreateCompatibleDC(nullptr);
            HBITMAP copy = static_cast<HBITMAP>(::CopyImage(info.hbmColor, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
            if (copy) {
                HGDIOBJ old = ::SelectObject(dc, copy);
                RECT rect{0, 0, m_sizeImage.cx, m_sizeImage.cy};
                ::FillRect(dc, &rect, ::GetSysColorBrush(COLOR_BTNFACE));
                ::DrawIconEx(dc, 0, 0, handle, m_sizeImage.cx, m_sizeImage.cy, 0, nullptr, DI_NORMAL);
                if (old) ::SelectObject(dc, old);
                ::DeleteObject(copy);
            }
            ::DeleteDC(dc);
        }
        ::DeleteObject(info.hbmColor);
        ::DeleteObject(info.hbmMask);
        images[i]->m_sizeImage = CSize(bitmap.bmWidth, bitmap.bmHeight);
        if (!alpha) images[i]->m_clrTransparent = ::GetSysColor(COLOR_BTNFACE);
        impl__AddIcon_CMFCToolBarImages__QEAAHPEAUHICON____H_Z(images[i], handle, alpha);
    }
    if (destroy) {
        ::DestroyIcon(icon);
        if (hot) ::DestroyIcon(hot);
        if (disabled) ::DestroyIcon(disabled);
    }
}
