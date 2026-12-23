// CSmartDockingStandaloneGuide — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// The standalone (side-arrow) smart-docking marker.  Retail declaration:
// atlmfc/include/afxsmartdockingguide.h:58 (class CSmartDockingStandaloneGuide
// : public CObject).  OpenMFC declares no matching class, so every body below
// works on `void* pThis` through the layout pinned in SdStandaloneGuideLayout,
// which was read from the retail constructor / destructor / Create / Highlight /
// InitImages bodies (mfc140.dll).  The mfc140u.dll bodies are instruction-for-
// instruction identical; the raw bytes differ only in rip-relative call / IAT
// displacements, because every function sits at a different RVA in each image.
//
// Bodies marked "transcribed" follow the retail disassembly instruction for
// instruction except where a "Deviation" note says otherwise (Destroy calls the
// CWnd::DestroyWindow thunk directly instead of through the vftable; IsPtIn uses
// a raw HRGN for its temporary CRgn).  Each cites the function ENTRY RVA in the
// image named.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"

#include <cstddef>
#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// core/window/CWnd.cpp -- CWnd thunks used on the embedded m_wndBmp window.
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" int MS_ABI impl__DestroyWindow_CWnd__UEAAHXZ(CWnd* pThis);
// core/window/CWnd.cpp -- the CWnd::wndTopMost pseudo-window static (its m_hWnd
// slot holds HWND_TOPMOST); only its address is passed, exactly as retail does.
extern "C" const unsigned char impl__wndTopMost_CWnd__2V1_B[];
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);
// featurepack/docking/CSmartDockingStandaloneGuideWnd.cpp -- the embedded m_wndBmp.
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuideWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuideWnd__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CSmartDockingStandaloneGuideWnd__QEAAHPEAUtagRECT__PEAUHBITMAP____PEAUHRGN____PEAVCWnd__HH_Z(
    void* pThis, RECT* pWndRect, HBITMAP hbmpFace, HRGN hrgnShape, CWnd* pwndOwner,
    int bIsDefaultImage, int bIsVert);
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuideWnd__QEAAXH_Z(void* pThis, int bSet);
extern "C" void MS_ABI impl__UpdateLayered_CSmartDockingStandaloneGuideWnd__QEAAXXZ(void* pThis);
// featurepack/toolbar/CMFCToolBarImages.cpp -- m_Image / m_ImageHot.
extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCToolBarImages__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
    CMFCToolBarImages* pThis, const wchar_t* lpszName, HINSTANCE hInst, int bAdd);
extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" void MS_ABI impl__AdaptColors_CMFCToolBarImages__QEAAXKK_Z(
    CMFCToolBarImages* pThis, unsigned long clr1, unsigned long clr2);
extern "C" HRGN MS_ABI impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
    HBITMAP hBitmap, unsigned long clrTransparent);
// core/gdi/CGdiObject.cpp -- m_Rgn.
extern "C" int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject* pThis, HGDIOBJ hObject);
extern "C" int MS_ABI impl__DeleteObject_CGdiObject__QEAAHXZ(CGdiObject* pThis);
// featurepack/docking/RuntimeClasses.cpp -- vftable slot 0.
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSmartDockingStandaloneGuide__UEBAPEAUCRuntimeClass__XZ(const void*);

namespace {

// Retail object layout, sizeof == 0x468.
//   * CreateObject (RVA 0x12ee10 mfc140u) allocates 0x468 bytes.
//   * The constructor (RVA 0x12efc0 mfc140u) stores m_nSideNo = -1 (sdNONE) at
//     +0x08, constructs CSmartDockingStandaloneGuideWnd at +0x10 and the two
//     CMFCToolBarImages at +0x110 / +0x2a8, installs the CRgn vfptr at +0x440 and
//     zeroes m_hObject at +0x448, sets the qword at +0x450 to -1 (m_cx/m_cy), the
//     qword at +0x458 to 0 (m_bHiLited/m_bLayered) and +0x460 to 1
//     (m_bIsDefaultImage).
//   * Create (RVA 0x12f0f0 mfc140u) writes GetRgnBox width/height to +0x450 /
//     +0x454 and, after creating the window, sets +0x45c = 1; Highlight (RVA 0x12f3d0
//     mfc140u) compares/stores its argument at +0x458; InitImages (RVA 0x12f540
//     mfc140u) stores the "no custom bitmap" flag at +0x460.
//   * The destructor (RVA 0x12f090 mfc140u) destroys the members in reverse order
//     at exactly these addresses.
// The declaration order in afxsmartdockingguide.h matches these offsets.
struct SdStandaloneGuideLayout {
    void*         vfptr;                 // +0x000
    int           m_nSideNo;             // +0x008  SDMarkerPlace
    int           _pad0c;                // +0x00c
    unsigned char m_wndBmp[0x100];       // +0x010  CSmartDockingStandaloneGuideWnd (CWnd, m_hWnd at +0x40)
    unsigned char m_Image[0x198];        // +0x110  CMFCToolBarImages
    unsigned char m_ImageHot[0x198];     // +0x2a8  CMFCToolBarImages
    union {
        struct {
            void* m_Rgn_vfptr;           // +0x440  CRgn
            HRGN  m_Rgn_hObject;         // +0x448  CRgn::m_hObject
        };
        unsigned char m_Rgn[0x10];       // +0x440  CRgn (constructed in place)
    };
    int           m_cx;                  // +0x450
    int           m_cy;                  // +0x454
    BOOL          m_bHiLited;            // +0x458
    BOOL          m_bLayered;            // +0x45c
    BOOL          m_bIsDefaultImage;     // +0x460
    int           _pad464;               // +0x464
};
static_assert(offsetof(SdStandaloneGuideLayout, m_nSideNo) == 0x08, "m_nSideNo +0x08");
static_assert(offsetof(SdStandaloneGuideLayout, m_wndBmp) == 0x10, "m_wndBmp +0x10");
static_assert(offsetof(SdStandaloneGuideLayout, m_Image) == 0x110, "m_Image +0x110");
static_assert(offsetof(SdStandaloneGuideLayout, m_ImageHot) == 0x2a8, "m_ImageHot +0x2a8");
static_assert(offsetof(SdStandaloneGuideLayout, m_Rgn_vfptr) == 0x440, "m_Rgn +0x440");
static_assert(offsetof(SdStandaloneGuideLayout, m_Rgn_hObject) == 0x448, "m_Rgn.m_hObject +0x448");
static_assert(offsetof(SdStandaloneGuideLayout, m_cx) == 0x450, "m_cx +0x450");
static_assert(offsetof(SdStandaloneGuideLayout, m_cy) == 0x454, "m_cy +0x454");
static_assert(offsetof(SdStandaloneGuideLayout, m_bHiLited) == 0x458, "m_bHiLited +0x458");
static_assert(offsetof(SdStandaloneGuideLayout, m_bLayered) == 0x45c, "m_bLayered +0x45c");
static_assert(offsetof(SdStandaloneGuideLayout, m_bIsDefaultImage) == 0x460, "m_bIsDefaultImage +0x460");
static_assert(sizeof(SdStandaloneGuideLayout) == 0x468, "CreateObject allocates 0x468");
static_assert(sizeof(CRgn) == 0x10, "CRgn = vfptr + m_hObject");
static_assert(sizeof(CMFCToolBarImages) == 0x198, "CMFCToolBarImages retail size");

// CMFCToolBarImages members retail touches by offset (afxmfc.h harvested layout;
// they are protected there, so they are reached through these byte offsets).
constexpr std::size_t kImgLightPercentage = 0x14;   // m_nLightPercentage
constexpr std::size_t kImgMapTo3DColors   = 0x38;   // m_bMapTo3DColors
constexpr std::size_t kImgAlwaysLight     = 0x3c;   // m_bAlwaysLight
constexpr std::size_t kImgImageWell       = 0xa0;   // m_hbmImageWell
constexpr std::size_t kImgImageLight      = 0xa8;   // m_hbmImageLight
constexpr std::size_t kImgTransparent     = 0xd8;   // m_clrTransparent
template <class T> inline T& ImgField(unsigned char* img, std::size_t off) {
    return *reinterpret_cast<T*>(img + off);
}
inline CMFCToolBarImages* Img(unsigned char* img) { return reinterpret_cast<CMFCToolBarImages*>(img); }
inline CRgn* Rgn(SdStandaloneGuideLayout* g) { return reinterpret_cast<CRgn*>(g->m_Rgn); }
inline HWND WndBmpHwndRaw(SdStandaloneGuideLayout* g) {
    return reinterpret_cast<const CWnd*>(g->m_wndBmp)->m_hWnd;
}
// m_wndBmp.m_hbmpFace: CSmartDockingStandaloneGuideWnd +0xe8 (this+0xf8 in retail).
inline HBITMAP& WndBmpFace(SdStandaloneGuideLayout* g) {
    return *reinterpret_cast<HBITMAP*>(g->m_wndBmp + 0xe8);
}

// Retail reads the marker window's HWND at this+0x50 = m_wndBmp + 0x40, the
// CWnd::m_hWnd slot; the CWnd thunks below read it through OpenMFC's CWnd.
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd +0x40");

inline SdStandaloneGuideLayout* Guide(void* pThis) {
    return static_cast<SdStandaloneGuideLayout*>(pThis);
}
inline const SdStandaloneGuideLayout* Guide(const void* pThis) {
    return static_cast<const SdStandaloneGuideLayout*>(pThis);
}
inline CWnd* WndBmp(void* pThis) {
    return reinterpret_cast<CWnd*>(Guide(pThis)->m_wndBmp);
}
inline HWND WndBmpHwnd(const void* pThis) {
    return reinterpret_cast<const CWnd*>(Guide(pThis)->m_wndBmp)->m_hWnd;
}

// afxsmartdockingguide.h:61 SDMarkerPlace (sdNONE = -1, sdLEFT = 0, ...).
enum : int { kSdLeft = 0, kSdRight = 1, kSdTop = 2, kSdBottom = 3 };

} // namespace

// The class vftable (retail VA 0x18030fa68, mfc140u), slot for slot:
//   0 GetRuntimeClass (0x12ee40)       1 scalar deleting dtor (0x12f040)
//   2 Serialize, 3 AssertValid, 4 Dump  (all 0x27d0, the shared bare `ret`)
//   5 Create  6 Destroy  7 Show  8 AdjustPos  9 Highlight  10 IsPtIn  11 InitImages
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuide__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuide__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z(
    void* pThis, int nSideNo, CWnd* pwndOwner);
extern "C" void MS_ABI impl__Destroy_CSmartDockingStandaloneGuide__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bShow);
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z(void* pThis, const RECT* prcHost);
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bHiLite);
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z(const void* pThis, long long point);
extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(
    void* pThis, void* params);

namespace {

// Slot 1, retail 0x12f040 (mfc140u):
//     this->~CSmartDockingStandaloneGuide();
//     if (flags & 1) { if (flags & 4) operator delete(this, 0x468); else free(this); }
//     return this;
// Both release paths free the block CreateObject's operator new returned.
void* MS_ABI SdGuideScalarDeletingDtor(void* pThis, unsigned int flags) {
    impl___1CSmartDockingStandaloneGuide__UEAA_XZ(pThis);
    if ((flags & 1) != 0) {
        ::operator delete(pThis);
    }
    return pThis;
}
// Slots 2..4: CObject::Serialize / AssertValid / Dump, all the bare `ret` at 0x27d0.
void MS_ABI SdGuideNoOp(void*, void*) {}

using VSlot = void*;
VSlot const g_SdStandaloneGuideVtbl[12] = {
    reinterpret_cast<VSlot>(&impl__GetRuntimeClass_CSmartDockingStandaloneGuide__UEBAPEAUCRuntimeClass__XZ),
    reinterpret_cast<VSlot>(&SdGuideScalarDeletingDtor),
    reinterpret_cast<VSlot>(&SdGuideNoOp),
    reinterpret_cast<VSlot>(&SdGuideNoOp),
    reinterpret_cast<VSlot>(&SdGuideNoOp),
    reinterpret_cast<VSlot>(&impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z),
    reinterpret_cast<VSlot>(&impl__Destroy_CSmartDockingStandaloneGuide__UEAAXXZ),
    reinterpret_cast<VSlot>(&impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z),
    reinterpret_cast<VSlot>(&impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z),
    reinterpret_cast<VSlot>(&impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z),
    reinterpret_cast<VSlot>(&impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z),
    reinterpret_cast<VSlot>(&impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z),
};

// this->InitImages(params) through the object's own vftable, slot 11 (+0x58).
inline void VInitImages(void* pThis, void* params) {
    using PFN = void (MS_ABI*)(void*, void*);
    void* const* vtbl = *static_cast<void* const* const*>(pThis);
    reinterpret_cast<PFN>(vtbl[11])(pThis, params);
}

} // namespace

// Symbol: ??0CSmartDockingStandaloneGuide@@QEAA@XZ
// Transcribed from retail RVA 0x12efc0 (mfc140u):
//     vfptr = &CSmartDockingStandaloneGuide::`vftable';    // 0x18030fa68
//     m_nSideNo = sdNONE (-1);
//     m_wndBmp.CSmartDockingStandaloneGuideWnd();          // 0x130d10
//     m_Image.CMFCToolBarImages(); m_ImageHot.CMFCToolBarImages();   // 0x16b0f0
//     m_Rgn: CRgn vftable (0x1802e29e0), m_hObject = NULL  // inline CRgn()
//     m_cx = m_cy = -1;  m_bHiLited = m_bLayered = FALSE;  m_bIsDefaultImage = TRUE;
// The vftable is this file's MSVC-layout table (above); m_Rgn is OpenMFC's own
// CRgn, constructed in place.
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuide__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingStandaloneGuide);
    SdStandaloneGuideLayout* g = Guide(pThis);
    g->vfptr = const_cast<VSlot*>(g_SdStandaloneGuideVtbl);
    g->m_nSideNo = -1;
    impl___0CSmartDockingStandaloneGuideWnd__QEAA_XZ(g->m_wndBmp);
    impl___0CMFCToolBarImages__QEAA_XZ(g->m_Image);
    impl___0CMFCToolBarImages__QEAA_XZ(g->m_ImageHot);
    new (g->m_Rgn) CRgn();
    g->m_cx = -1;
    g->m_cy = -1;
    g->m_bHiLited = FALSE;
    g->m_bLayered = FALSE;
    g->m_bIsDefaultImage = TRUE;
    return pThis;
}
// Symbol: ??1CSmartDockingStandaloneGuide@@UEAA@XZ
// Transcribed from retail RVA 0x12f090 (mfc140u):
//     vfptr = &CSmartDockingStandaloneGuide::`vftable';
//     Destroy();                                           // direct call 0x12f280
//     m_Rgn.~CRgn();          // CRgn vftable store + ~CGdiObject (0x1c6f0: DeleteObject)
//     m_ImageHot.~CMFCToolBarImages(); m_Image.~CMFCToolBarImages();   // 0x16b550
//     m_wndBmp.~CSmartDockingStandaloneGuideWnd();         // vftable store + ??1CWnd
// ~CGdiObject's CGdiObject::DeleteObject (handle-map detach + ::DeleteObject) runs
// through its thunk first, so OpenMFC's ~CRgn then finds a NULL handle.
// (The previous stub's signature lacked `this`.)
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuide__UEAA_XZ(void* pThis) {
    SdStandaloneGuideLayout* g = Guide(pThis);
    g->vfptr = const_cast<VSlot*>(g_SdStandaloneGuideVtbl);
    impl__Destroy_CSmartDockingStandaloneGuide__UEAAXXZ(pThis);
    impl__DeleteObject_CGdiObject__QEAAHXZ(Rgn(g));
    Rgn(g)->CRgn::~CRgn();
    impl___1CMFCToolBarImages__UEAA_XZ(g->m_ImageHot);
    impl___1CMFCToolBarImages__UEAA_XZ(g->m_Image);
    impl___1CSmartDockingStandaloneGuideWnd__UEAA_XZ(g->m_wndBmp);
}

// Symbol: ?AdjustPos@CSmartDockingStandaloneGuide@@UEAAXVCRect@@@Z
// Transcribed from retail RVA 0x12f300 (mfc140u).  CRect is passed by value,
// which under the x64 MS ABI means by pointer to a caller-owned copy (RDX).
// The four offsets are the literal immediate 0x10 in retail (it does not load
// the m_n*Offset* statics, which also hold 16).  Halving is `sar $1`, i.e. an
// arithmetic shift, reproduced with >> on int.
//     switch (m_nSideNo) {
//     case sdLEFT:   x = rc.left + 16;                            y = ((rc.top+rc.bottom)>>1) - (m_cy>>1); break;
//     case sdRIGHT:  x = rc.right - m_cx - 16;                    y = ((rc.top+rc.bottom)>>1) - (m_cy>>1); break;
//     case sdTOP:    x = ((rc.left+rc.right)>>1) - (m_cx>>1);     y = rc.top + 16;                         break;
//     case sdBOTTOM: x = ((rc.left+rc.right)>>1) - (m_cx>>1);     y = rc.bottom - m_cy - 16;               break;
//     default: return;
//     }
//     if (m_wndBmp.GetSafeHwnd() != NULL)
//         m_wndBmp.SetWindowPos(&CWnd::wndTopMost, x, y, -1, -1, SWP_NOSIZE | SWP_NOACTIVATE /*0x11*/);
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z(
    void* pThis, const RECT* prcHost) {
    SdStandaloneGuideLayout* g = Guide(pThis);
    const RECT& rc = *prcHost;
    int x;
    int y;
    switch (g->m_nSideNo) {
    case kSdLeft:
        x = rc.left + 16;
        y = ((rc.bottom + rc.top) >> 1) - (g->m_cy >> 1);
        break;
    case kSdRight:
        x = rc.right - g->m_cx - 16;
        y = ((rc.bottom + rc.top) >> 1) - (g->m_cy >> 1);
        break;
    case kSdTop:
        x = ((rc.right + rc.left) >> 1) - (g->m_cx >> 1);
        y = rc.top + 16;
        break;
    case kSdBottom:
        x = ((rc.right + rc.left) >> 1) - (g->m_cx >> 1);
        y = rc.bottom - g->m_cy - 16;
        break;
    default:
        return;
    }
    if (WndBmpHwnd(pThis) != nullptr) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
            WndBmp(pThis), reinterpret_cast<const CWnd*>(impl__wndTopMost_CWnd__2V1_B),
            x, y, -1, -1, SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

// Symbol: ?Create@CSmartDockingStandaloneGuide@@UEAAXW4SDMarkerPlace@1@PEAVCWnd@@@Z
// Transcribed from retail RVA 0x12f0f0 (mfc140u):
//     m_nSideNo = nSideNo;
//     BOOL bAlpha = CDockingManager::m_SDParams.m_bIsAlphaMarkers || Theme() == 2;  // +0x58; 0x12ee88
//     InitImages(CDockingManager::m_SDParams);                         // vftable +0x58
//     m_Rgn.Attach(CMFCToolBarImages::CreateRegionFromImage(
//         m_Image.m_hbmImageWell, m_SDParams.m_clrTransparent));       // 0x171170, 0x2a3ed0
//     CRect rcBox(0, 0, 0, 0);  ::GetRgnBox(m_Rgn, &rcBox);
//     m_cx = rcBox.Width();  m_cy = rcBox.Height();
//     m_wndBmp.Create(&rcBox, m_Image.m_hbmImageLight ? m_Image.m_hbmImageLight
//                                                     : m_Image.m_hbmImageWell,
//                     NULL, pwndOwner, m_bIsDefaultImage,
//                     m_nSideNo == sdTOP || m_nSideNo == sdBOTTOM);     // 0x130dc0
//     m_wndBmp.ModifyStyleEx(0, WS_EX_LAYERED);                        // 0x2a9740
//     if (!bAlpha)                                                     // after GetGlobalData()
//         ::SetLayeredWindowAttributes(m_wndBmp.GetSafeHwnd(),
//                                      m_SDParams.m_clrTransparent, 0, LWA_COLORKEY);
//     m_bLayered = TRUE;
//     m_wndBmp.ModifyStyleEx(0, WS_EX_TOPMOST);
// Theme() is SdTheme() (SmartDockingThemeSupport.h).
extern "C" void MS_ABI impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z(
    void* pThis, int nSideNo, CWnd* pwndOwner) {
    SdStandaloneGuideLayout* g = Guide(pThis);
    S_Csmartdockinginfo& params = SdParams();
    g->m_nSideNo = nSideNo;
    const BOOL bAlpha = (params.m_bIsAlphaMarkers != 0 || SdTheme() == 2) ? TRUE : FALSE;
    VInitImages(pThis, &params);
    HRGN hRgn = impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
        ImgField<HBITMAP>(g->m_Image, kImgImageWell), params.m_clrTransparent);
    if (!hRgn) return;
    impl__DeleteObject_CGdiObject__QEAAHXZ(Rgn(g));
    impl__Attach_CGdiObject__QEAAHPEAX_Z(Rgn(g), hRgn);
    RECT rcBox = {0, 0, 0, 0};
    ::GetRgnBox(g->m_Rgn_hObject, &rcBox);
    g->m_cx = rcBox.right - rcBox.left;
    g->m_cy = rcBox.bottom - rcBox.top;
    HBITMAP hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageLight);
    if (hbmp == nullptr) hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageWell);
    impl__Create_CSmartDockingStandaloneGuideWnd__QEAAHPEAUtagRECT__PEAUHBITMAP____PEAUHRGN____PEAVCWnd__HH_Z(
        g->m_wndBmp, &rcBox, hbmp, nullptr, pwndOwner, g->m_bIsDefaultImage,
        static_cast<unsigned>(g->m_nSideNo - kSdTop) <= 1u ? TRUE : FALSE);
    impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(WndBmp(pThis), 0, WS_EX_LAYERED, 0);
    if (!bAlpha) {
        SdEnsureGlobalData();
        ::SetLayeredWindowAttributes(WndBmpHwndRaw(g), params.m_clrTransparent, 0, LWA_COLORKEY);
    }
    g->m_bLayered = TRUE;
    impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(WndBmp(pThis), 0, WS_EX_TOPMOST, 0);
}

// Symbol: ?CreateObject@CSmartDockingStandaloneGuide@@SAPEAVCObject@@XZ
// Transcribed from retail RVA 0x12ee10 (mfc140u): `return new CSmartDockingStandaloneGuide;`
// (operator new(0x468), then the constructor when the allocation succeeded).
extern "C" CObject* MS_ABI impl__CreateObject_CSmartDockingStandaloneGuide__SAPEAVCObject__XZ() {
    void* p = ::operator new(sizeof(SdStandaloneGuideLayout), std::nothrow);
    if (p == nullptr) return nullptr;
    return static_cast<CObject*>(impl___0CSmartDockingStandaloneGuide__QEAA_XZ(p));
}

// Symbol: ?Destroy@CSmartDockingStandaloneGuide@@UEAAXXZ
// Transcribed from retail RVA 0x12f280 (mfc140u):
//     if (::IsWindow(m_wndBmp.m_hWnd))
//         m_wndBmp.DestroyWindow();            // vftable +0xd0 (slot 26)
// Deviation: retail dispatches virtually; slot 26 of the CSmartDockingStandaloneGuideWnd
// vftable (mfc140.dll VA 0x18030d288, the one the destructor installs at +0x10)
// is ?DestroyWindow@CWnd@@UEAAHXZ, and m_wndBmp is an embedded member whose
// dynamic type is exactly that class, so the thunk is called directly.
extern "C" void MS_ABI impl__Destroy_CSmartDockingStandaloneGuide__UEAAXXZ(void* pThis) {
    if (::IsWindow(WndBmpHwnd(pThis))) {
        openmfc::detail::Virtual<26>(impl__DestroyWindow_CWnd__UEAAHXZ)(WndBmp(pThis));
    }
}

// Symbol: ?Highlight@CSmartDockingStandaloneGuide@@UEAAXH@Z
// Transcribed from retail RVA 0x12f3d0 (mfc140u):
//     if (bHiLite == m_bHiLited) { m_wndBmp.UpdateLayered(); return; }   // 0x130ee0
//     m_bHiLited = bHiLite;
//     m_wndBmp.Highlight(bHiLite);                                       // 0x130ea0
//     if (m_bIsDefaultImage && Theme() != 2) return;                     // 0x12ee88
//     HBITMAP hbmp = m_Image.m_hbmImageLight ? m_Image.m_hbmImageLight : m_Image.m_hbmImageWell;
//     if (bHiLite) hbmp = m_ImageHot.m_hbmImageWell ? m_ImageHot.m_hbmImageWell
//                                                   : m_Image.m_hbmImageWell;
//     if (hbmp != NULL) m_wndBmp.m_hbmpFace = hbmp;                      // this+0xf8
//     ::InvalidateRect(m_wndBmp.m_hWnd, NULL, TRUE);
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bHiLite) {
    SdStandaloneGuideLayout* g = Guide(pThis);
    if (bHiLite == g->m_bHiLited) {
        impl__UpdateLayered_CSmartDockingStandaloneGuideWnd__QEAAXXZ(g->m_wndBmp);
        return;
    }
    g->m_bHiLited = bHiLite;
    impl__Highlight_CSmartDockingStandaloneGuideWnd__QEAAXH_Z(g->m_wndBmp, bHiLite);
    if (g->m_bIsDefaultImage != 0 && SdTheme() != 2) {
        return;
    }
    HBITMAP hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageLight);
    if (hbmp == nullptr) hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageWell);
    if (bHiLite != 0) {
        hbmp = ImgField<HBITMAP>(g->m_ImageHot, kImgImageWell);
        if (hbmp == nullptr) hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageWell);
    }
    if (hbmp != nullptr) WndBmpFace(g) = hbmp;
    ::InvalidateRect(WndBmpHwndRaw(g), nullptr, TRUE);
}

namespace {
// OpenMFC does not ship the default resource bitmaps. Render a small window
// with its target side shaded when the built-in resource cannot be loaded.
void AddDefaultGuide(CMFCToolBarImages& image, int side, bool hot) {
    constexpr int size = 26;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return;
    auto* pixels = static_cast<DWORD*>(bits);
    constexpr DWORD border = 0xff42608b;
    const DWORD fill = hot ? 0xffffc65c : 0xff92c7fb;
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const bool edge = x == 0 || y == 0 || x == size - 1 || y == size - 1;
            const bool inner = x >= 4 && x < size - 4 && y >= 4 && y < size - 4;
            const bool outline = x == 4 || x == size - 5 || y == 4 || y == size - 5 || y == 7;
            const bool target = side == 0 ? x < size / 2 : side == 1 ? x >= size / 2 :
                                side == 2 ? y < size / 2 : side == 3 ? y >= size / 2 : true;
            *pixels++ = edge || (inner && outline) ? border :
                        inner ? (target ? fill : 0xffffffff) : 0xffe6effc;
        }
    }
    image.AddImage(bitmap, TRUE);
    ::DeleteObject(bitmap);
}
} // namespace

// Symbol: ?InitImages@CSmartDockingStandaloneGuide@@MEAAXAEAVCSmartDockingInfo@@@Z
// Transcribed from retail RVA 0x12f540 (mfc140u):
//     m_Image.Clear();  m_Image.SetLightPercentage(-1);  m_ImageHot.Clear();   // 0x16f690
//     k = marker index of m_nSideNo: sdLEFT/sdCLEFT 0, sdRIGHT/sdCRIGHT 1,
//         sdTOP/sdCTOP 2, sdBOTTOM/sdCBOTTOM 3, sdCMIDDLE 4; any other side: return.
//     UINT uiID = params.m_uiMarkerBmpResID[k], uiIDLight = params.m_uiMarkerLightBmpResID[k];
//     m_bIsDefaultImage = (uiID == 0);
//     if (uiID == 0) switch (Theme()) {                                  // 0x12ee88
//         case 1: uiID = kTheme1[k]; break;                              // .rdata 0x341ef8
//         case 2: uiID = kTheme2[k]; uiIDLight = kTheme2Light[k]; break; // 0x341ee0 / 0x341ec8
//     }
//     m_Image.SetMapTo3DColors(FALSE);  m_Image.SetAlwaysLight(uiIDLight == 0);
//     m_Image.LoadStr(MAKEINTRESOURCE(uiID));  m_Image.SetSingleImage();  // 0x16b6c0, 0x171320
//     m_Image.SetTransparentColor(params.m_clrTransparent);              // inline: store if different
//     if (uiIDLight != 0) { m_ImageHot.SetMapTo3DColors(FALSE);
//         m_ImageHot.LoadStr(MAKEINTRESOURCE(uiIDLight)); m_ImageHot.SetSingleImage();
//         m_ImageHot.SetTransparentColor(params.m_clrTransparent); }
//     if (!m_bIsDefaultImage) {
//         if (params.m_clrToneSrc != -1 && params.m_clrToneDest != -1)
//             m_Image.AdaptColors(params.m_clrToneSrc, params.m_clrToneDest);   // 0x170c20
//     } else if (params.m_clrToneDest == -1) {
//         GetInstance()->GetSmartDockingHighlightToneColor();            // vslot 119, result unused
//     }
//     if (m_wndBmp.GetSafeHwnd() != NULL) {
//         HBITMAP h = m_Image.m_hbmImageLight ? m_Image.m_hbmImageLight : m_Image.m_hbmImageWell;
//         if (h != NULL) m_wndBmp.m_hbmpFace = h;
//         ::InvalidateRect(m_wndBmp.m_hWnd, NULL, FALSE);
//         if (!params.m_bIsAlphaMarkers && Theme() != 2)
//             ::SetLayeredWindowAttributes(m_wndBmp.m_hWnd, params.m_clrTransparent, 0, LWA_COLORKEY);
//     }
// The resource-ID tables are the dwords read from the .rdata addresses cited.  In
// the default-image branch the tone source is -1, so retail never adapts there and
// discards the visual manager's tone colour; both retail slot-119 bodies (0x18b0f0
// base, 0x197230 Office2003 family) only lazily initialise afxGlobalData and read
// it, so that initialisation is what is reproduced (SdEnsureGlobalData).
extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(
    void* pThis, void* pParams) {
    static const UINT kTheme2[5]      = {17119, 17121, 17117, 17118, 17120};   // 0x341ee0
    static const UINT kTheme2Light[5] = {17124, 17126, 17122, 17123, 17125};   // 0x341ec8
    static const UINT kTheme1[5]      = {17035, 17037, 17033, 17034, 17036};   // 0x341ef8
    SdStandaloneGuideLayout* g = Guide(pThis);
    const S_Csmartdockinginfo& params = *static_cast<const S_Csmartdockinginfo*>(pParams);
    impl__Clear_CMFCToolBarImages__QEAAXXZ(Img(g->m_Image));
    ImgField<int>(g->m_Image, kImgLightPercentage) = -1;
    impl__Clear_CMFCToolBarImages__QEAAXXZ(Img(g->m_ImageHot));

    int k;
    switch (g->m_nSideNo) {
    case 0: case 4: k = 0; break;
    case 1: case 5: k = 1; break;
    case 2: case 6: k = 2; break;
    case 3: case 7: k = 3; break;
    case 8:         k = 4; break;
    default: return;
    }
    UINT uiID = params.m_uiMarkerBmpResID[k];
    UINT uiIDLight = params.m_uiMarkerLightBmpResID[k];
    g->m_bIsDefaultImage = (uiID == 0) ? TRUE : FALSE;
    if (uiID == 0) {
        const int theme = SdTheme();
        if (theme == 1) {
            uiID = kTheme1[k];
        } else if (theme == 2) {
            uiID = kTheme2[k];
            uiIDLight = kTheme2Light[k];
        }
    }
    ImgField<BOOL>(g->m_Image, kImgMapTo3DColors) = FALSE;
    ImgField<BOOL>(g->m_Image, kImgAlwaysLight) = (uiIDLight == 0) ? TRUE : FALSE;
    if (!impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
            Img(g->m_Image), MAKEINTRESOURCEW(static_cast<WORD>(uiID)), nullptr, FALSE) && g->m_bIsDefaultImage)
        AddDefaultGuide(*Img(g->m_Image), k, false);
    impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(Img(g->m_Image));
    if (params.m_clrTransparent != ImgField<COLORREF>(g->m_Image, kImgTransparent)) {
        ImgField<COLORREF>(g->m_Image, kImgTransparent) = params.m_clrTransparent;
    }
    if (uiIDLight != 0) {
        ImgField<BOOL>(g->m_ImageHot, kImgMapTo3DColors) = FALSE;
        if (!impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(
                Img(g->m_ImageHot), MAKEINTRESOURCEW(static_cast<WORD>(uiIDLight)), nullptr, FALSE) && g->m_bIsDefaultImage)
            AddDefaultGuide(*Img(g->m_ImageHot), k, true);
        impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(Img(g->m_ImageHot));
        if (params.m_clrTransparent != ImgField<COLORREF>(g->m_ImageHot, kImgTransparent)) {
            ImgField<COLORREF>(g->m_ImageHot, kImgTransparent) = params.m_clrTransparent;
        }
    }
    if (g->m_bIsDefaultImage == 0) {
        if (params.m_clrToneSrc != 0xFFFFFFFFu && params.m_clrToneDest != 0xFFFFFFFFu) {
            impl__AdaptColors_CMFCToolBarImages__QEAAXKK_Z(
                Img(g->m_Image), params.m_clrToneSrc, params.m_clrToneDest);
        }
    } else if (params.m_clrToneDest == 0xFFFFFFFFu) {
        SdEnsureGlobalData();   // the discarded GetSmartDockingHighlightToneColor() call
    }
    const HWND hWnd = WndBmpHwndRaw(g);
    if (hWnd != nullptr) {
        HBITMAP hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageLight);
        if (hbmp == nullptr) hbmp = ImgField<HBITMAP>(g->m_Image, kImgImageWell);
        if (hbmp != nullptr) WndBmpFace(g) = hbmp;
        ::InvalidateRect(hWnd, nullptr, FALSE);
        if (params.m_bIsAlphaMarkers == 0 && SdTheme() != 2) {
            ::SetLayeredWindowAttributes(hWnd, params.m_clrTransparent, 0, LWA_COLORKEY);
        }
    }
}

// Symbol: ?IsPtIn@CSmartDockingStandaloneGuide@@UEBAHVCPoint@@@Z
// Transcribed from retail RVA 0x12f460 (mfc140u).  CPoint arrives by value in
// RDX as an 8-byte aggregate (x low dword, y high dword); retail spills it and
// passes its address to ScreenToClient.
//     if (m_wndBmp.GetSafeHwnd() == NULL || !::IsWindowVisible(m_wndBmp.m_hWnd)) return FALSE;
//     ::ScreenToClient(m_wndBmp.m_hWnd, &point);
//     if (m_bLayered) return ::PtInRegion(m_Rgn.m_hObject, point.x, point.y);
//     CRgn rgn; rgn.Attach(::CreateRectRgn(0, 0, 0, 0));
//     ::GetWindowRgn(m_wndBmp.m_hWnd, rgn.m_hObject);
//     BOOL b = ::PtInRegion(rgn.m_hObject, point.x, point.y);
//     return b;                                   // ~CRgn -> DeleteObject
// Deviation: the temporary CRgn is modelled as a raw HRGN freed with
// ::DeleteObject.  Retail's CGdiObject::Attach / DeleteObject additionally
// enter and leave the permanent GDI handle map for that handle for the duration
// of the call; nothing can observe the map entry in between, so the result is
// the same.
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z(
    const void* pThis, long long point) {
    const SdStandaloneGuideLayout* g = Guide(pThis);
    const HWND hWnd = WndBmpHwnd(pThis);
    if (hWnd == nullptr || !::IsWindowVisible(hWnd)) {
        return FALSE;
    }
    POINT pt;
    pt.x = static_cast<LONG>(static_cast<unsigned long long>(point) & 0xffffffffu);
    pt.y = static_cast<LONG>(static_cast<unsigned long long>(point) >> 32);
    ::ScreenToClient(hWnd, &pt);
    if (g->m_bLayered != 0) {
        return ::PtInRegion(g->m_Rgn_hObject, pt.x, pt.y);
    }
    HRGN hRgn = ::CreateRectRgn(0, 0, 0, 0);
    ::GetWindowRgn(hWnd, hRgn);
    const BOOL bIn = ::PtInRegion(hRgn, pt.x, pt.y);
    if (hRgn != nullptr) {
        ::DeleteObject(hRgn);
    }
    return bIn;
}

// Symbol: ?Show@CSmartDockingStandaloneGuide@@UEAAXH@Z
// Transcribed from retail RVA 0x12ff40 (mfc140.dll).  mfc140u_rva_symbols.json
// has no entry for this export; the instruction-identical body sits at RVA
// 0x12f2c0 (mfc140u), between Destroy (0x12f280) and AdjustPos (0x12f300), and
// is also slot 7 of the class vftable.
//     if (::IsWindow(m_wndBmp.m_hWnd))
//         m_wndBmp.ShowWindow(bShow ? SW_SHOW : SW_HIDE);   // neg/sbb/and 5
extern "C" void MS_ABI impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bShow) {
    if (::IsWindow(WndBmpHwnd(pThis))) {
        impl__ShowWindow_CWnd__QEAAHH_Z(WndBmp(pThis), bShow != 0 ? SW_SHOW : SW_HIDE);
    }
}

// The four marker offsets are `const int` statics in retail .rdata, each 16:
// read from mfc140.dll RVAs 0x33b7a8 (Top) / 0x33b7ac (Bottom) / 0x33b7b0 (Left)
// / 0x33b7b4 (Right) and mfc140u.dll RVAs 0x33e000 (Top) / 0x33dff8 (Bottom) /
// 0x33e004 (Left) / 0x33dffc (Right).

// Symbol: ?m_nBottomOffsetY@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nBottomOffsetY_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nLeftOffsetX@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nLeftOffsetX_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nRightOffsetX@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nRightOffsetX_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nTopOffsetY@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nTopOffsetY_CSmartDockingStandaloneGuide__1HB = 16;
