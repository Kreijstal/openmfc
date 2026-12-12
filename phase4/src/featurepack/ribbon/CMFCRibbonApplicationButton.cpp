#include "detail/RibbonElementSideState.h"
#include <algorithm>
extern double OpenMfcRibbonImageScale();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(CDC*,int,const CRect*,int,const CSize*);
extern "C" int MS_ABI impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(CMFCToolBarImages*,CDC*,CRect,int,int,int,CRect,BYTE);
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(CMFCRibbonButton*,int);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(CMFCRibbonButton*,long long);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" DWORD MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd*);
extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);
extern "C" CFont* MS_ABI impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC*,CFont*);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(void*,void*);
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);
extern "C" unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget*,const void*);
extern "C" int MS_ABI impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(void*);
static_assert(offsetof(CMFCRibbonBar,m_nKeyboardNavLevel)==0x414);
static_assert(offsetof(CMFCRibbonBar,m_nCurrKeyChar)==0x418);
static_assert(offsetof(CMFCRibbonBar,m_pMainCategory)==0xb18);
static_assert(offsetof(CMFCRibbonBar,m_QAToolbar)==0x1380);
static_assert(offsetof(CMFCRibbonBar,m_bWindows7Look)==0x20c8);
static_assert(offsetof(CMFCRibbonBaseElement,m_bIsVisible)==0x15c);
struct ApplicationImageLayout : CMFCToolBarImages { using CMFCToolBarImages::m_clrTransparent; };
static_assert(offsetof(ApplicationImageLayout,m_clrTransparent)==0xd8);
static_assert(sizeof(CMFCRibbonPanelMenu)==0x2f60);

#include "openmfc/afxmfc.h"
#include <new>
// Application-button exports use the retail member layouts declared in afxmfc.h.

#include <windows.h>

#include <cstddef>
#include <cstdint>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

class CDC;
class CRect;
class CWnd;
class CMFCRibbonButton;
class CMFCRibbonBar;
class CMFCToolBarImages;
struct CAccessibilityData;
struct IDispatch;

// Sibling exports used below. Their definitions were verified in:
// CMFCToolBarImages.cpp, CMFCRibbonButton.cpp, CMFCRibbonBar.cpp, and
// core/window/CWndHandleMap.cpp, respectively.
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
    CMFCToolBarImages* pThis, const wchar_t* name, HINSTANCE hInst, int bAdd);
extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(
    CMFCToolBarImages* pThis, HBITMAP hBitmap, int bSet);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pWndParent, CAccessibilityData& data);
extern "C" IDispatch* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
    CMFCRibbonBar* pThis);

namespace {
// CMFCRibbonApplicationButton::CreateObject allocates 0x5a0 bytes in the
// retail body at RVA 0xd88e0 (mfc140u). The embedded image objects begin at
// +0x270 and +0x408 in DrawImage at RVA 0xd8c60 (mfc140u) and SetImage at
// RVA 0xd9570 (mfc140, ANSI twin). The +0xd8 bar pointer and +0x108 opaque pointer are read or
// written by the inspected application-button methods.
struct ToolBarImagesOffsetProbe {
    std::byte _toImageWell[0xa0];
    void* m_hbmImageWell;
};
static_assert(offsetof(ToolBarImagesOffsetProbe, m_hbmImageWell) == 0xa0,
              "CMFCToolBarImages::m_hbmImageWell offset used by retail setters");

struct CWndHandleOffsetProbe {
    std::byte _toHwnd[0x40];
    HWND m_hWnd;
};
static_assert(offsetof(CWndHandleOffsetProbe, m_hWnd) == 0x40,
              "CWnd::m_hWnd offset from include/openmfc/afxwin.h");

struct AccessibilityDataOffsetProbe {
    std::byte _toRole[0x30];
    std::uint32_t m_nAccRole;
    std::int32_t m_bAccState;
};
static_assert(offsetof(AccessibilityDataOffsetProbe, m_nAccRole) == 0x30,
              "CAccessibilityData::m_nAccRole offset from include/openmfc/afxmfc.h");
static_assert(offsetof(AccessibilityDataOffsetProbe, m_bAccState) == 0x34,
              "CAccessibilityData::m_bAccState offset from include/openmfc/afxmfc.h");

CMFCToolBarImages* ImagesAt(void* pThis, std::size_t offset) {
    auto* p=static_cast<CMFCRibbonApplicationButton*>(pThis);
    return offset==0x270 ? &p->m_Image : &p->m_ImageWindows7;
}

bool HasImageWell(CMFCToolBarImages* images) {
    return *reinterpret_cast<void**>(reinterpret_cast<std::byte*>(images) + 0xa0) != nullptr;
}

void SetApplicationButtonImageResource(void* pThis, std::size_t offset, UINT resourceId) {
    if (pThis == nullptr) return;

    CMFCToolBarImages* images = ImagesAt(pThis, offset);
    if (HasImageWell(images)) {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(images);
    }

    // Retail passes the low WORD as MAKEINTRESOURCE and ignores LoadStr's
    // result, then calls SetSingleImage regardless of whether loading worked.
    const auto* resourceName = reinterpret_cast<const wchar_t*>(
        static_cast<std::uintptr_t>(resourceId & 0xffffu));
    (void)impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
        images, resourceName, nullptr, TRUE);
    impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(images);
}

void SetApplicationButtonBitmap(void* pThis, std::size_t offset, HBITMAP bitmap) {
    if (pThis == nullptr) return;

    CMFCToolBarImages* images = ImagesAt(pThis, offset);
    if (HasImageWell(images)) {
        impl__Clear_CMFCToolBarImages__QEAAXXZ(images);
    }
    if (bitmap != nullptr) {
        (void)impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(
            images, bitmap, TRUE);
        impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(images);
    }
}
} // namespace

// Retail mfc140u RVA 0xd88e0.
// Symbol: ?CreateObject@CMFCRibbonApplicationButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonApplicationButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonApplicationButton();
}

// Retail mfc140u RVA 0xd8c60: scale/align the embedded image and draw the Windows 7 arrow.
// Symbol: ?DrawImage@CMFCRibbonApplicationButton@@MEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonApplicationButton__MEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    CMFCRibbonApplicationButton* pThis, CDC* pDC, int /*imageType*/, CRect rectImage) {
    CMFCToolBarImages* images=&pThis->m_Image;
    int horizontal=0,vertical=0;
    const double scale=OpenMfcRibbonImageScale();
    if (pThis->m_pRibbonBar->m_bWindows7Look) {
        if (HasImageWell(&pThis->m_ImageWindows7)) images=&pThis->m_ImageWindows7;
        horizontal=vertical=1;
        CSize size=images->GetImageSize();
        const int cap=scale>1. ? static_cast<int>(16.*scale+.5) : 16;
        if (size.cx>cap) {size.cx=cap; horizontal=3;}
        if (size.cy>cap) {size.cy=cap; vertical=3;}
        rectImage.left+=(rectImage.Width()-size.cx)/2;
        rectImage.right=rectImage.left+size.cx;
        rectImage.top+=(rectImage.Height()-size.cy)/2;
        rectImage.bottom=rectImage.top+size.cy;
        CSize glyph; impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph);
        if (scale>1.) {
            glyph.cx=static_cast<int>(glyph.cx*scale+.5);
            glyph.cy=static_cast<int>(glyph.cy*scale+.5);
        }
        CRect arrow;
        arrow.left=rectImage.right-glyph.cx/2+2;
        arrow.top=rectImage.top+(size.cy-glyph.cy)/2;
        arrow.right=arrow.left+glyph.cx; arrow.bottom=arrow.top+glyph.cy;
        CRect shadow=arrow; shadow.OffsetRect(0,1);
        CSize zero(0,0); const int id=scale>1.?13:0;
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&shadow,3,&zero);
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&arrow,pThis->m_bIsDisabled?1:0,&zero);
        rectImage.OffsetRect(-glyph.cx/2,0);
    } else if (scale!=1.) {
        CSize size=images->GetImageSize();
        horizontal=vertical=(size.cx>=32 && size.cy>=32)?1:3;
    }
    const COLORREF transparent=*reinterpret_cast<const COLORREF*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x28);
    auto& imageColor=reinterpret_cast<ApplicationImageLayout*>(images)->m_clrTransparent;
    if (imageColor!=transparent) imageColor=transparent;
    impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
        images,pDC,rectImage,0,horizontal,vertical,CRect(0,0,0,0),255);
}

// Retail mfc140u RVA 0xd9220: clear level-zero key tips, open the main menu, and select its first item.
// Symbol: ?OnKey@CMFCRibbonApplicationButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonApplicationButton__MEAAHH_Z(
    CMFCRibbonApplicationButton* pThis, int bIsMenuKey) {
    if (pThis->m_pRibbonBar->m_nKeyboardNavLevel==0) {
        impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis->m_pRibbonBar);
        pThis->m_pRibbonBar->m_nCurrKeyChar=0;
    }
    if (!pThis->m_pRibbonBar->m_pMainCategory)
        return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(pThis,bIsMenuKey);
    impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(pThis);
    if (pThis->m_pPopupMenu) ::SendMessageW(pThis->m_pPopupMenu->m_hWnd,WM_KEYDOWN,VK_HOME,0);
    return FALSE;
}

// The ANSI twin at RVA 0xd97f0 (mfc140; no Unicode symbol-map entry) gets the
// parent of the ribbon bar HWND, wraps it with CWnd::FromHandle, and posts
// WM_SYSCOMMAND/SC_CLOSE. The IAT slots were resolved as USER32 GetParent and
// PostMessageA; UNICODE selects PostMessageW in this build.
// Symbol: ?OnLButtonDblClk@CMFCRibbonApplicationButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(
    void* pThis, long long /*point*/) {
    auto* ribbonBar = static_cast<CMFCRibbonApplicationButton*>(pThis)->m_pRibbonBar;
    HWND ribbonHwnd = *reinterpret_cast<HWND*>(reinterpret_cast<std::byte*>(ribbonBar) + 0x40);
    CWnd* parent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(ribbonHwnd));
    HWND parentHwnd = *reinterpret_cast<HWND*>(reinterpret_cast<std::byte*>(parent) + 0x40);
    ::PostMessage(parentHwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
}

// Retail mfc140u RVA 0xd8c10: try the main panel before the ordinary button mouse handler.
// Symbol: ?OnLButtonDown@CMFCRibbonApplicationButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(
    CMFCRibbonApplicationButton* pThis, long long point) {
    if (pThis->m_pRibbonBar->m_pMainCategory) {
        impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(pThis,point);
        if (impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(pThis)) return;
    }
    impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(pThis,point);
}

// The ANSI twin at RVA 0xd9ed0 (mfc140; no Unicode symbol-map entry) calls the
// base SetACCData thunk and always writes role 0x3a and state 0x40100000. It
// also sets the accessible name from the button text or a fallback string;
// that CString/fallback path is not represented by the current shadow model.
// The two scalar fields and the base call are transcribed; name population is
// an explicit deviation until that string path is modeled.
// Symbol: ?SetACCData@CMFCRibbonApplicationButton@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonApplicationButton__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pWndParent, CAccessibilityData& data) {
    if (pThis == nullptr) return FALSE;
    (void)impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        reinterpret_cast<CMFCRibbonButton*>(pThis), pWndParent, data);
    auto* bytes = reinterpret_cast<std::byte*>(&data);
    *reinterpret_cast<std::uint32_t*>(bytes + 0x30) = 0x3a;
    *reinterpret_cast<std::int32_t*>(bytes + 0x34) = 0x40100000;
    return TRUE;
}

// SetImage(UINT) at RVA 0xd9570 (mfc140; no Unicode symbol-map entry) clears an
// existing image well, loads the low-WORD resource via LoadStr, and marks it
// single-image. Retail's conditional ConvertTo32Bits tail also reads global
// image/color settings and base-button state not modeled here; that tail is an
// explicit deviation and is not guessed.
// Symbol: ?SetImage@CMFCRibbonApplicationButton@@QEAAXI@Z
extern "C" void MS_ABI impl__SetImage_CMFCRibbonApplicationButton__QEAAXI_Z(
    void* pThis, unsigned int resourceId) {
    SetApplicationButtonImageResource(pThis, 0x270, resourceId);
}

// SetImage(HBITMAP) at RVA 0xd9610 (mfc140; no Unicode symbol-map entry) clears
// an existing well, adds a non-null bitmap, and marks it single-image. The
// conditional ConvertTo32Bits tail is omitted for the same unmodeled settings
// described above.
// Symbol: ?SetImage@CMFCRibbonApplicationButton@@QEAAXPEAUHBITMAP__@@@Z
extern "C" void MS_ABI impl__SetImage_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(
    void* pThis, HBITMAP bitmap) {
    SetApplicationButtonBitmap(pThis, 0x270, bitmap);
}

// SetWindows7Image(UINT) at RVA 0xd96b0 (mfc140; no Unicode symbol-map entry)
// follows the same resource-load/SetSingleImage sequence at the second embedded
// image object (+0x408). Its conditional ConvertTo32Bits tail is not modeled.
// Symbol: ?SetWindows7Image@CMFCRibbonApplicationButton@@QEAAXI@Z
extern "C" void MS_ABI impl__SetWindows7Image_CMFCRibbonApplicationButton__QEAAXI_Z(
    void* pThis, unsigned int resourceId) {
    SetApplicationButtonImageResource(pThis, 0x408, resourceId);
}

// SetWindows7Image(HBITMAP) at RVA 0xd9750 (mfc140; no Unicode symbol-map entry)
// follows the same bitmap-add sequence at the second embedded image object
// (+0x408). Its conditional ConvertTo32Bits tail is not modeled.
// Symbol: ?SetWindows7Image@CMFCRibbonApplicationButton@@QEAAXPEAUHBITMAP__@@@Z
extern "C" void MS_ABI impl__SetWindows7Image_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(
    void* pThis, HBITMAP bitmap) {
    SetApplicationButtonBitmap(pThis, 0x408, bitmap);
}

// Retail mfc140u RVA 0xd8fd0: measure the main panel, construct its popup, and position it relative to the application button.
// Symbol: ?ShowMainMenu@CMFCRibbonApplicationButton@@IEAAHXZ
extern "C" int MS_ABI impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(void* object) {
    auto* pThis=static_cast<CMFCRibbonApplicationButton*>(object);
    if (static_cast<int>(pThis->m_pRibbonBar->m_pMainCategory->m_arPanels.GetSize())==0) return FALSE;
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
    // Retail 0xd9047 uses CWnd's control-site-aware extended style provider.
    const DWORD exStyle=impl__GetExStyle_CWnd__QEBAKXZ(pThis->m_pRibbonBar);
    CRect bounds=pThis->m_rect;
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis->m_pRibbonBar,reinterpret_cast<RECT*>(&bounds));
    auto& panels=pThis->m_pRibbonBar->m_pMainCategory->m_arPanels;
    if (panels.GetSize()<=0) AfxThrowInvalidArgException();
    auto* panel=openmfc::ribbon_side::IsKindOf(panels[0],"CMFCRibbonMainPanel") ? static_cast<CMFCRibbonMainPanel*>(panels[0]) : nullptr;
    panel->m_nTopMargin=pThis->m_pRibbonBar->m_bWindows7Look?2:bounds.Height()/2-2;
    panel->m_pMainButton=pThis;
    CClientDC dc(pThis->m_pRibbonBar);
    auto* font=static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(
        reinterpret_cast<HGDIOBJ>(::SendMessageW(pThis->m_pRibbonBar->m_hWnd,WM_GETFONT,0,0))));
    auto* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(&dc,font);
    if (!old) AfxThrowInvalidArgException();
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CDC*,int)>(panel,0x1a0)(panel,&dc,0x7fff);
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(&dc,old);
    void* memory=::operator new(0x2f60);
    CMFCRibbonPanelMenu* popup=nullptr;
    if (memory) {
        try {popup=static_cast<CMFCRibbonPanelMenu*>(impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(memory,panel));}
        catch (...) {::operator delete(memory);throw;}
    }
    popup->m_pParentRibbonElement=pThis;
    pThis->m_pPopupMenu=popup;
    const int y=pThis->m_pRibbonBar->m_bWindows7Look?bounds.bottom:(bounds.top+bounds.bottom)/2;
    const int x=(exStyle&WS_EX_LAYOUTRTL)?bounds.right:bounds.left;
    openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*,CWnd*,int,int,HMENU,BOOL,BOOL)>(popup,0x430)(popup,pThis->m_pRibbonBar,x,y,nullptr,FALSE,FALSE);
    impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(pThis,popup);
    return TRUE;
}

// Retail mfc140u RVA 0xd9320: navigate from child zero to the visible quick-access toolbar interface.
// Symbol: ?accNavigate@CMFCRibbonApplicationButton@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonApplicationButton__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonApplicationButton* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd) {
    pvarEnd->vt=VT_EMPTY;
    if (varStart.vt!=VT_I4) return E_INVALIDARG;
    auto* bar=pThis->m_pRibbonBar;
    if (!bar || !bar->m_hWnd) return S_FALSE;
    auto* toolbar=reinterpret_cast<CMFCRibbonBaseElement*>(bar->m_QAToolbar);
    if ((navDir!=4 && navDir!=5) || varStart.lVal!=0 || !toolbar->m_bIsVisible) return S_FALSE;
    pvarEnd->vt=VT_DISPATCH;
    static const GUID dispatchIID={0x00020400,0,0,{0xc0,0,0,0,0,0,0,0x46}};
    auto* target=static_cast<CCmdTarget*>(toolbar);
    impl__ExternalAddRef_CCmdTarget__QEAAKXZ(target);
    pvarEnd->pdispVal=static_cast<IDispatch*>(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(target,&dispatchIID));
    return S_OK;
}

// get_accParent at RVA 0xd8470 (mfc140u) rejects a null output, clears it, and
// returns S_FALSE when no parent ribbon bar/window exists. With a valid bar
// HWND it gets the bar's accessible dispatch, assigns it only if non-null, and
// returns S_OK. GetAccessibleDispatch is called through its verified impl__
// thunk; OpenMFC currently models that helper as returning nullptr.
// Symbol: ?get_accParent@CMFCRibbonApplicationButton@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonApplicationButton__MEAAJPEAPEAUIDispatch___Z(
    void* pThis, IDispatch** ppdispParent) {
    if (ppdispParent == nullptr) return E_INVALIDARG;
    *ppdispParent = nullptr;

    auto* ribbonBar = static_cast<CMFCRibbonApplicationButton*>(pThis)->m_pRibbonBar;
    if (ribbonBar == nullptr) return S_FALSE;
    HWND ribbonHwnd = *reinterpret_cast<HWND*>(reinterpret_cast<std::byte*>(ribbonBar) + 0x40);
    if (ribbonHwnd == nullptr) return S_FALSE;

    *ppdispParent = impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
        reinterpret_cast<CMFCRibbonBar*>(ribbonBar));
    return S_OK;
}
