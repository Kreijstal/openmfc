// CSmartDockingGroupGuide — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// One of the five markers of the central smart-docking "diamond".  Retail
// declaration: atlmfc/include/afxsmartdockingguide.h:134 (class
// CSmartDockingGroupGuide : public CSmartDockingStandaloneGuide).  OpenMFC
// declares no matching class, so every body below works on `void* pThis`
// through the layout pinned in SdGroupGuideLayout.  The base part reuses the
// CSmartDockingStandaloneGuide layout pinned in CSmartDockingStandaloneGuide.cpp
// verbatim; the derived members were read from the retail constructor
// (RVA 0x12fc90 mfc140u), destructor (RVA 0x12fd50 mfc140u) and Create
// (RVA 0x12fe50 mfc140u).  The mfc140.dll bodies (ctor 0x130910, dtor 0x1309d0)
// are instruction-for-instruction identical.
//
// The group guide overrides Create(SDMarkerPlace, CWnd*), Destroy, Show and
// AdjustPos with EMPTY bodies: slots 5..8 of its vftable (mfc140u VA
// 0x18030f670, the one the constructor installs) all point at RVA 0x27d0
// (mfc140u), a shared `ret 0` body (identical-COMDAT-folded; the symbol map
// names it ?AddDockSite@CFrameWndEx@@QEAAXXZ).  The four exports resolve to that
// same RVA through the export table.  In the base vftable (installed by
// ??0CSmartDockingStandaloneGuide; checked in mfc140.dll, VA 0x18030d9b8 in THAT
// image) those slots are Create / Destroy / Show / AdjustPos, so the slot
// mapping is established from the retail tables, not assumed.  Each of those
// four bodies is therefore complete as written.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"

#include <cstddef>
#include <new>

// featurepack/docking/CSmartDockingStandaloneGuide.cpp -- the base class.
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuide__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuide__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(
    void* pThis, void* params);
// featurepack/docking/RuntimeClasses.cpp -- vftable slot 0.
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSmartDockingStandaloneGuide__UEBAPEAUCRuntimeClass__XZ(const void*);
// core/gdi/*.cpp
extern "C" int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject* pThis, HGDIOBJ hObject);
extern "C" CPen* MS_ABI impl___0CPen__QEAA_HHK_Z(CPen* pThis, int nPenStyle, int nWidth, unsigned long crColor);
extern "C" CPen* MS_ABI impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(CDC* pThis, CPen* pPen);
extern "C" CPoint MS_ABI impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(CDC* pThis, int x, int y);
extern "C" int MS_ABI impl__LineTo_CDC__QEAAHHH_Z(CDC* pThis, int x, int y);
// featurepack/toolbar/CMFCToolBarImages.cpp (declared per the mangled names).
extern "C" HRGN MS_ABI impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
    HBITMAP hBitmap, unsigned long clrTransparent);
extern "C" int MS_ABI impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
    CMFCToolBarImages* pThis, CDC* pDC, CRect rect, int iImageIndex,
    int horzAlign, int vertAlign, CRect rectSrc, unsigned char alphaSrc);
extern "C" int MS_ABI impl__PrepareDrawImage_CMFCToolBarImages__QEAAHAEAUtagAFXDrawState__VCSize__H_Z(
    CMFCToolBarImages* pThis, void* pDS, long long sizeImageDest, int bFadeInactive);
extern "C" int MS_ABI impl__Draw_CMFCToolBarImages__QEAAHPEAVCDC__HHHHHHHHE_Z(
    CMFCToolBarImages* pThis, CDC* pDC, int x, int y, int iImage, int bHilite, int bDisabled,
    int bIndeterminate, int bShadow, int bInactive, unsigned char alphaSrc);
extern "C" void MS_ABI impl__EndDrawImage_CMFCToolBarImages__QEAAXAEAUtagAFXDrawState___Z(CMFCToolBarImages* pThis, void* pDS);

// core/gdi/CGdiObject.cpp -- used on the embedded m_Rgn by DestroyImages.
extern "C" int MS_ABI impl__DeleteObject_CGdiObject__QEAAHXZ(CGdiObject* pThis);
// featurepack/docking/CSmartDockingGroupGuidesWnd.cpp --
// ?Update@CSmartDockingGroupGuidesWnd@@QEAAXXZ, a non-static member taking only
// `this`.  This declaration follows the mangled name.  NOTE: at the time of
// writing the definition in that file is a placeholder `()` with an empty body
// (no `this` parameter); under the x64 MS ABI a call passing `this` in RCX to it
// is harmless, and the definition's parameter list is reported for repair.
extern "C" void MS_ABI impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis);

namespace {

// Retail object layout, sizeof == 0x4a8.
//   * The scalar deleting destructor (vftable slot 1, unexported; RVA 0x12fd00
//     mfc140u, 0x130980 in mfc140.dll) passes the size 0x4a8 on its sized-delete
//     path.
//   * The constructor (RVA 0x12fc90 mfc140u) calls ??0CSmartDockingStandaloneGuide
//     (RVA 0x12efc0 mfc140u), stores m_clrFrame = -1 at +0x470, installs the class
//     vftable, zeroes m_pCentralGroup at +0x468, constructs the two CPen members
//     inline (CPen vftable mfc140u VA 0x1802e0d70 at +0x478 / +0x488, m_hObject 0
//     at +0x480 / +0x490) and sets m_bVisible = 1 at +0x4a0.
//   * Create (RVA 0x12fe50 mfc140u) stores m_nOffsetX / m_nOffsetY at +0x498 /
//     +0x49c.
// The declaration order in afxsmartdockingguide.h:157-163 matches these offsets.
struct SdGroupGuideLayout {
    // ---- CSmartDockingStandaloneGuide part (sizeof 0x468), copied verbatim
    // ---- from SdStandaloneGuideLayout in CSmartDockingStandaloneGuide.cpp.
    void*         vfptr;                 // +0x000
    int           m_nSideNo;             // +0x008  SDMarkerPlace
    int           _pad0c;                // +0x00c
    unsigned char m_wndBmp[0x100];       // +0x010  CSmartDockingStandaloneGuideWnd (CWnd, m_hWnd at +0x40)
    unsigned char m_Image[0x198];        // +0x110  CMFCToolBarImages
    unsigned char m_ImageHot[0x198];     // +0x2a8  CMFCToolBarImages
    void*         m_Rgn_vfptr;           // +0x440  CRgn
    HRGN          m_Rgn_hObject;         // +0x448  CRgn::m_hObject
    int           m_cx;                  // +0x450
    int           m_cy;                  // +0x454
    BOOL          m_bHiLited;            // +0x458
    BOOL          m_bLayered;            // +0x45c
    BOOL          m_bIsDefaultImage;     // +0x460
    int           _pad464;               // +0x464
    // ---- CSmartDockingGroupGuide members.
    void*         m_pCentralGroup;       // +0x468  CSmartDockingGroupGuidesManager*
    COLORREF      m_clrFrame;            // +0x470
    int           _pad474;               // +0x474
    void*         m_penFrame_vfptr;      // +0x478  CPen
    HGDIOBJ       m_penFrame_hObject;    // +0x480
    void*         m_penHighlight_vfptr;  // +0x488  CPen
    HGDIOBJ       m_penHighlight_hObject;// +0x490
    int           m_nOffsetX;            // +0x498
    int           m_nOffsetY;            // +0x49c
    BOOL          m_bVisible;            // +0x4a0
    int           _pad4a4;               // +0x4a4
};
static_assert(offsetof(SdGroupGuideLayout, m_nSideNo) == 0x08, "m_nSideNo +0x08");
static_assert(offsetof(SdGroupGuideLayout, m_Rgn_vfptr) == 0x440, "m_Rgn +0x440");
static_assert(offsetof(SdGroupGuideLayout, m_Rgn_hObject) == 0x448, "m_Rgn.m_hObject +0x448");
static_assert(offsetof(SdGroupGuideLayout, m_bHiLited) == 0x458, "m_bHiLited +0x458");
static_assert(offsetof(SdGroupGuideLayout, m_bIsDefaultImage) == 0x460, "m_bIsDefaultImage +0x460");
static_assert(offsetof(SdGroupGuideLayout, m_pCentralGroup) == 0x468, "m_pCentralGroup +0x468");
static_assert(offsetof(SdGroupGuideLayout, m_clrFrame) == 0x470, "m_clrFrame +0x470");
static_assert(offsetof(SdGroupGuideLayout, m_penFrame_vfptr) == 0x478, "m_penFrame +0x478");
static_assert(offsetof(SdGroupGuideLayout, m_penHighlight_vfptr) == 0x488, "m_penHighlight +0x488");
static_assert(offsetof(SdGroupGuideLayout, m_nOffsetX) == 0x498, "m_nOffsetX +0x498");
static_assert(offsetof(SdGroupGuideLayout, m_nOffsetY) == 0x49c, "m_nOffsetY +0x49c");
static_assert(offsetof(SdGroupGuideLayout, m_bVisible) == 0x4a0, "m_bVisible +0x4a0");
static_assert(sizeof(SdGroupGuideLayout) == 0x4a8, "sized delete of 0x4a8");

// CSmartDockingGroupGuidesManager (afxsmartdockingguide.h:168, : public CObject)
// begins with its vfptr followed by `CSmartDockingGroupGuidesWnd m_Wnd`.  Retail
// reaches m_Wnd as m_pCentralGroup + 0x8 (the `add $0x8,%rcx` before the Update
// call in Highlight / SetVisible) and m_Wnd.m_hWnd as m_pCentralGroup + 0x48
// (IsPtIn), i.e. m_Wnd + CWnd::m_hWnd (+0x40).
constexpr std::size_t kMgrWnd = 0x08;
constexpr std::size_t kMgrWndHwnd = 0x48;
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd +0x40");
static_assert(kMgrWndHwnd == kMgrWnd + 0x40, "m_Wnd.m_hWnd = m_Wnd + CWnd::m_hWnd");

// DestroyImages passes this+0x440 (m_Rgn) to CGdiObject::DeleteObject, which
// touches only m_hObject (+0x8; retail RVA 0x2a3f60 mfc140u tests it, then
// Detaches and ::DeleteObject's it); OpenMFC's CGdiObject keeps it at the same
// offset.
static_assert(offsetof(CGdiObject, m_hObject) == 0x08, "CGdiObject::m_hObject +0x08");

inline SdGroupGuideLayout* Guide(void* pThis) {
    return static_cast<SdGroupGuideLayout*>(pThis);
}
inline const SdGroupGuideLayout* Guide(const void* pThis) {
    return static_cast<const SdGroupGuideLayout*>(pThis);
}
inline void* CentralWnd(const SdGroupGuideLayout* g) {
    return static_cast<unsigned char*>(g->m_pCentralGroup) + kMgrWnd;
}
inline HWND CentralWndHwnd(const SdGroupGuideLayout* g) {
    return *reinterpret_cast<const HWND*>(
        static_cast<const unsigned char*>(g->m_pCentralGroup) + kMgrWndHwnd);
}

} // namespace

// The class vftable (retail VA 0x18030f670, mfc140u), slot for slot:
//   0 CSmartDockingStandaloneGuide::GetRuntimeClass (0x12ee40; the class is not DYNAMIC)
//   1 scalar deleting dtor (0x12fd00)   2..4 Serialize / AssertValid / Dump (0x27d0)
//   5 Create(SDMarkerPlace, CWnd*)  6 Destroy  7 Show  8 AdjustPos   (all 0x27d0, empty)
//   9 Highlight (0x12fda0)  10 IsPtIn (0x12fe00)
//   11 CSmartDockingStandaloneGuide::InitImages (0x12f540, inherited)
//   12 Create(SDMarkerPlace, CSmartDockingGroupGuidesManager*) (0x12fe50)
//   13 DestroyImages (0x130010)  14 Draw (0x130020)
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuide__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingGroupGuide__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingGroupGuide__UEAAXVCRect___Z(void* pThis, const RECT* prcHost);
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z(
    void* pThis, int nSideNo, void* pCentralGroup);
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__UEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCWnd___Z(
    void* pThis, int nSideNo, CWnd* pwndOwner);
extern "C" void MS_ABI impl__Destroy_CSmartDockingGroupGuide__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z(void* pThis, CDC* pDC, int bAlpha);
extern "C" void MS_ABI impl__Highlight_CSmartDockingGroupGuide__UEAAXH_Z(void* pThis, int bHiLite);
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingGroupGuide__UEBAHVCPoint___Z(const void* pThis, long long point);
extern "C" void MS_ABI impl__Show_CSmartDockingGroupGuide__UEAAXH_Z(void* pThis, int bShow);

namespace {

// Slot 1, retail 0x12fd00 (mfc140u):
//     this->~CSmartDockingGroupGuide();
//     if (flags & 1) { if (flags & 4) operator delete(this, 0x4a8); else free(this); }
//     return this;
void* MS_ABI SdGroupGuideScalarDeletingDtor(void* pThis, unsigned int flags) {
    impl___1CSmartDockingGroupGuide__UEAA_XZ(pThis);
    if ((flags & 1) != 0) {
        ::operator delete(pThis);
    }
    return pThis;
}
// Slots 2..4: CObject::Serialize / AssertValid / Dump, the bare `ret` at 0x27d0.
void MS_ABI SdGroupGuideNoOp(void*, void*) {}

using VSlot = void*;
VSlot const g_SdGroupGuideVtbl[15] = {
    reinterpret_cast<VSlot>(&impl__GetRuntimeClass_CSmartDockingStandaloneGuide__UEBAPEAUCRuntimeClass__XZ),
    reinterpret_cast<VSlot>(&SdGroupGuideScalarDeletingDtor),
    reinterpret_cast<VSlot>(&SdGroupGuideNoOp),
    reinterpret_cast<VSlot>(&SdGroupGuideNoOp),
    reinterpret_cast<VSlot>(&SdGroupGuideNoOp),
    reinterpret_cast<VSlot>(&impl__Create_CSmartDockingGroupGuide__UEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCWnd___Z),
    reinterpret_cast<VSlot>(&impl__Destroy_CSmartDockingGroupGuide__UEAAXXZ),
    reinterpret_cast<VSlot>(&impl__Show_CSmartDockingGroupGuide__UEAAXH_Z),
    reinterpret_cast<VSlot>(&impl__AdjustPos_CSmartDockingGroupGuide__UEAAXVCRect___Z),
    reinterpret_cast<VSlot>(&impl__Highlight_CSmartDockingGroupGuide__UEAAXH_Z),
    reinterpret_cast<VSlot>(&impl__IsPtIn_CSmartDockingGroupGuide__UEBAHVCPoint___Z),
    reinterpret_cast<VSlot>(&impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z),
    reinterpret_cast<VSlot>(&impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z),
    reinterpret_cast<VSlot>(&impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ),
    reinterpret_cast<VSlot>(&impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z),
};

// this->InitImages(params) through the object's own vftable, slot 11 (+0x58).
inline void VInitImages(void* pThis, void* params) {
    using PFN = void (MS_ABI*)(void*, void*);
    void* const* vtbl = *static_cast<void* const* const*>(pThis);
    reinterpret_cast<PFN>(vtbl[11])(pThis, params);
}

inline CPen* PenFrame(SdGroupGuideLayout* g) { return reinterpret_cast<CPen*>(&g->m_penFrame_vfptr); }
inline CPen* PenHighlight(SdGroupGuideLayout* g) { return reinterpret_cast<CPen*>(&g->m_penHighlight_vfptr); }
inline CMFCToolBarImages* Img(unsigned char* img) { return reinterpret_cast<CMFCToolBarImages*>(img); }
// CMFCToolBarImages members read by offset (afxmfc.h harvested layout; protected there).
constexpr std::size_t kImgSizeImage = 0x68;   // m_sizeImage
constexpr std::size_t kImgImageWell = 0xa0;   // m_hbmImageWell
inline SIZE ImgSize(const unsigned char* img) { return *reinterpret_cast<const SIZE*>(img + kImgSizeImage); }
inline HBITMAP ImgWell(const unsigned char* img) { return *reinterpret_cast<HBITMAP const*>(img + kImgImageWell); }
static_assert(sizeof(CPen) == 0x10, "CPen = vfptr + m_hObject");
static_assert(sizeof(CMFCToolBarImages) == 0x198, "CMFCToolBarImages retail size");

} // namespace

// Symbol: ??0CSmartDockingGroupGuide@@QEAA@XZ
// Transcribed from retail RVA 0x12fc90 (mfc140u):
//     CSmartDockingStandaloneGuide::CSmartDockingStandaloneGuide();   // 0x12efc0
//     m_clrFrame = (COLORREF)-1;
//     vfptr = &CSmartDockingGroupGuide::`vftable';                    // 0x18030f670
//     m_pCentralGroup = NULL;
//     m_penFrame, m_penHighlight: CPen vftable (0x1802e0d70), m_hObject = NULL   // inline CPen()
//     m_bVisible = TRUE;
// m_nOffsetX / m_nOffsetY are left unwritten, as in retail.
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuide__QEAA_XZ(void* pThis) {
    SdGroupGuideLayout* g = Guide(pThis);
    impl___0CSmartDockingStandaloneGuide__QEAA_XZ(pThis);
    g->m_clrFrame = 0xFFFFFFFFu;
    g->vfptr = const_cast<VSlot*>(g_SdGroupGuideVtbl);
    g->m_pCentralGroup = nullptr;
    new (PenFrame(g)) CPen();
    new (PenHighlight(g)) CPen();
    g->m_bVisible = TRUE;
    return pThis;
}
// Symbol: ??1CSmartDockingGroupGuide@@UEAA@XZ
// Transcribed from retail RVA 0x12fd50 (mfc140u):
//     vfptr = &CSmartDockingGroupGuide::`vftable';
//     m_penHighlight.~CPen();  m_penFrame.~CPen();   // CPen vftable store + ~CGdiObject (0x1c6f0: DeleteObject)
//     CSmartDockingStandaloneGuide::~CSmartDockingStandaloneGuide();   // tail jump 0x12f090
// CGdiObject::DeleteObject runs through its thunk first, so OpenMFC's ~CPen then
// finds a NULL handle.  (The previous stub's signature returned a pointer.)
extern "C" void MS_ABI impl___1CSmartDockingGroupGuide__UEAA_XZ(void* pThis) {
    SdGroupGuideLayout* g = Guide(pThis);
    g->vfptr = const_cast<VSlot*>(g_SdGroupGuideVtbl);
    impl__DeleteObject_CGdiObject__QEAAHXZ(PenHighlight(g));
    PenHighlight(g)->CPen::~CPen();
    impl__DeleteObject_CGdiObject__QEAAHXZ(PenFrame(g));
    PenFrame(g)->CPen::~CPen();
    impl___1CSmartDockingStandaloneGuide__UEAA_XZ(pThis);
}

// Symbol: ?AdjustPos@CSmartDockingGroupGuide@@UEAAXVCRect@@@Z
// Retail body is empty: the export and vftable slot 8 both resolve to the shared
// `ret 0` at RVA 0x27d0 (mfc140u); see the file header.  The group's position is
// driven by CSmartDockingGroupGuidesManager::AdjustPos instead.  CRect by value
// arrives as a pointer to a caller-owned copy (RDX).
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingGroupGuide__UEAAXVCRect___Z(
    void* pThis, const RECT* prcHost) {
    (void)pThis; (void)prcHost;
}

// Symbol: ?Create@CSmartDockingGroupGuide@@MEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@PEAVCSmartDockingGroupGuidesManager@@@Z
// Transcribed from retail RVA 0x12fe50 (mfc140u):
//     m_nSideNo = nSideNo;  m_pCentralGroup = pCentralGroup;
//     InitImages(CDockingManager::m_SDParams);                    // vftable +0x58
//     if (m_bIsDefaultImage) switch (Theme()) {                    // 0x12ee88
//         case 1: m_SDParams.m_sizeTotal = CSize(0x58, 0x58); m_SDParams.m_nCentralGroupOffset = 9; break;
//         case 2: m_SDParams.m_sizeTotal = CSize(0x6e, 0x6e); m_SDParams.m_nCentralGroupOffset = 5; break;
//     }
//     COLORREF clrBaseGroupBackground;                             // discarded
//     CMFCVisualManager::GetInstance()->GetSmartDockingBaseGuideColors(
//         clrBaseGroupBackground, m_clrFrame);                     // 0x9774, vslot 118 (+0x3b0)
//     m_penFrame.Attach(::CreatePen(PS_SOLID, 1, m_clrFrame));
//     m_penHighlight.Attach(::CreatePen(PS_SOLID, 1, RGB(0x41, 0x70, 0xca)));
//     CSize sizeTotal = m_SDParams.m_sizeTotal, sizeImage = m_Image.GetImageSize();
//     switch (m_nSideNo) {
//     case sdCLEFT:   m_nOffsetX = 0;                         m_nOffsetY = (H - h) / 2; break;
//     case sdCRIGHT:  m_nOffsetX = W - w;                     m_nOffsetY = (H - h) / 2; break;
//     case sdCTOP:    m_nOffsetX = (W - w) / 2;               m_nOffsetY = 0;           break;
//     case sdCBOTTOM: m_nOffsetX = (W - w) / 2;               m_nOffsetY = H - h;       break;
//     case sdCMIDDLE: m_nOffsetX = (W - w) / 2;               m_nOffsetY = (H - h) / 2; break;
//     }
//     m_Rgn.Attach(CMFCToolBarImages::CreateRegionFromImage(
//         m_Image.m_hbmImageWell, m_SDParams.m_clrTransparent));  // 0x171170, 0x2a3ed0
//     ::OffsetRgn(m_Rgn, m_nOffsetX, m_nOffsetY);
// (The halvings are signed cltd/sub/sar divisions, i.e. C's `/ 2`.)  Theme() is
// SdTheme() and the visual-manager call SdGetBaseGuideColors()
// (SmartDockingThemeSupport.h).
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__MEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCSmartDockingGroupGuidesManager___Z(
    void* pThis, int nSideNo, void* pCentralGroup) {
    SdGroupGuideLayout* g = Guide(pThis);
    S_Csmartdockinginfo& params = SdParams();
    g->m_nSideNo = nSideNo;
    g->m_pCentralGroup = pCentralGroup;
    VInitImages(pThis, &params);
    if (g->m_bIsDefaultImage != 0) {
        const int theme = SdTheme();
        if (theme == 1) {
            params.m_nCentralGroupOffset = 9;
            params.cx = 0x58;
            params.cy = 0x58;
        } else if (theme == 2) {
            params.m_nCentralGroupOffset = 5;
            params.cx = 0x6e;
            params.cy = 0x6e;
        }
    }
    unsigned long clrBaseGroupBackground = 0;   // discarded, as in retail
    unsigned long clrFrame = g->m_clrFrame;
    SdGetBaseGuideColors(clrBaseGroupBackground, clrFrame);
    g->m_clrFrame = clrFrame;
    impl__Attach_CGdiObject__QEAAHPEAX_Z(PenFrame(g), ::CreatePen(PS_SOLID, 1, g->m_clrFrame));
    impl__Attach_CGdiObject__QEAAHPEAX_Z(PenHighlight(g), ::CreatePen(PS_SOLID, 1, 0xca7041));
    const int W = params.cx;
    const int H = params.cy;
    const SIZE sizeImage = ImgSize(g->m_Image);
    switch (g->m_nSideNo) {
    case 4: g->m_nOffsetX = 0;                      g->m_nOffsetY = (H - sizeImage.cy) / 2; break;
    case 5: g->m_nOffsetX = W - sizeImage.cx;       g->m_nOffsetY = (H - sizeImage.cy) / 2; break;
    case 6: g->m_nOffsetX = (W - sizeImage.cx) / 2; g->m_nOffsetY = 0;                      break;
    case 7: g->m_nOffsetX = (W - sizeImage.cx) / 2; g->m_nOffsetY = H - sizeImage.cy;       break;
    case 8: g->m_nOffsetX = (W - sizeImage.cx) / 2; g->m_nOffsetY = (H - sizeImage.cy) / 2; break;
    default: break;
    }
    HRGN hRgn = impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
        ImgWell(g->m_Image), params.m_clrTransparent);
    impl__Attach_CGdiObject__QEAAHPEAX_Z(reinterpret_cast<CGdiObject*>(&g->m_Rgn_vfptr), hRgn);
    ::OffsetRgn(g->m_Rgn_hObject, g->m_nOffsetX, g->m_nOffsetY);
}

// Symbol: ?Create@CSmartDockingGroupGuide@@UEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@PEAVCWnd@@@Z
// Retail body is empty: the export and vftable slot 5 both resolve to the shared
// `ret 0` at RVA 0x27d0 (mfc140u); see the file header.  Group markers are
// created through the protected Create(SDMarkerPlace, CSmartDockingGroupGuidesManager*)
// overload above.
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuide__UEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__PEAVCWnd___Z(
    void* pThis, int nSideNo, CWnd* pwndOwner) {
    (void)pThis; (void)nSideNo; (void)pwndOwner;
}

// Symbol: ?Destroy@CSmartDockingGroupGuide@@UEAAXXZ
// Retail body is empty: the export and vftable slot 6 both resolve to the shared
// `ret 0` at RVA 0x27d0 (mfc140u); see the file header.  A group marker owns no
// window of its own (the manager's m_Wnd paints all five).
extern "C" void MS_ABI impl__Destroy_CSmartDockingGroupGuide__UEAAXXZ(void* pThis) {
    (void)pThis;
}

// Symbol: ?DestroyImages@CSmartDockingGroupGuide@@MEAAXXZ
// Transcribed from retail RVA 0x130010 (mfc140u): `add $0x440,%rcx; jmp
// ?DeleteObject@CGdiObject@@QEAAHXZ` (RVA 0x2a3f60 mfc140u), i.e.
//     m_Rgn.DeleteObject();
extern "C" void MS_ABI impl__DestroyImages_CSmartDockingGroupGuide__MEAAXXZ(void* pThis) {
    impl__DeleteObject_CGdiObject__QEAAHXZ(
        reinterpret_cast<CGdiObject*>(&Guide(pThis)->m_Rgn_vfptr));
}

// Symbol: ?Draw@CSmartDockingGroupGuide@@MEAAXAEAVCDC@@H@Z
// Transcribed from retail RVA 0x130020 (mfc140u):
//     BOOL bInactive = !m_bHiLited && !m_bIsDefaultImage && m_ImageHot.m_hbmImageWell == NULL;
//     CMFCToolBarImages* pImage = (m_bHiLited && m_ImageHot.m_hbmImageWell != NULL)
//                                 ? &m_ImageHot : &m_Image;
//     if (bAlpha && !m_bHiLited) {
//         CSize size = pImage->GetImageSize();                    // +0x68
//         pImage->DrawEx(&dc, CRect(m_nOffsetX, m_nOffsetY, m_nOffsetX + size.cx,
//                        m_nOffsetY + size.cy), 0, ImageAlignHorzLeft, ImageAlignVertTop,
//                        CRect(0, 0, 0, 0), 0xc0);               // 0x16d0b0
//         return;
//     }
//     CAfxDrawState ds;
//     pImage->PrepareDrawImage(ds, CSize(0, 0), bInactive);      // 0x16c060
//     pImage->Draw(&dc, m_nOffsetX, m_nOffsetY, 0, FALSE, FALSE, FALSE, FALSE,
//                  bInactive, 0xff);                             // 0x16c6d0
//     pImage->EndDrawImage(ds);                                  // 0x16c270
//     if (!m_bIsDefaultImage || Theme() == 2) return;            // 0x12ee88
//     CRect rect(0, 0, 0, 0);  ::GetRgnBox(m_Rgn, &rect);
//     CPen* pOld = dc.SelectObject(m_bHiLited ? &m_penHighlight : &m_penFrame);   // 0x2a2730
//     switch (m_nSideNo) {
//     case sdCLEFT:   rect.right -= 7;  MoveTo(right, top);  LineTo(left, top);
//                     LineTo(left, bottom);  LineTo(right, bottom);  DrawGripLines(rect, FALSE); break;
//     case sdCRIGHT:  rect.left += 7;   MoveTo(left, top);  LineTo(right-1, top);
//                     LineTo(right-1, bottom);  LineTo(left, bottom);  DrawGripLines(rect, FALSE); break;
//     case sdCTOP:    rect.bottom -= 7; MoveTo(left, bottom);  LineTo(left, top);
//                     LineTo(right, top);  LineTo(right, bottom);  DrawGripLines(rect, TRUE); break;
//     case sdCBOTTOM: rect.top += 7;    MoveTo(left, top);  LineTo(left, bottom-1);
//                     LineTo(right, bottom-1);  LineTo(right, top);  DrawGripLines(rect, TRUE); break;
//     }
//     dc.SelectObject(pOld);
// DrawGripLines is the unexported helper at RVA 0x12eec4 (mfc140u), transcribed in
// CSmartDockingStandaloneGuideWnd.cpp's OnPaint comment; it receives the adjusted
// rect by value.  Theme() is SdTheme() (SmartDockingThemeSupport.h).
namespace {
void SdGroupDrawGripLines(CDC* pDC, RECT rect, BOOL bIsVert) {   // RVA 0x12eec4 (mfc140u)
    ::InflateRect(&rect, -1, -1);
    const COLORREF clr[2] = {0xc6c6c6, 0xcecece};
    for (int i = 0; i < 2; ++i) {
        alignas(void*) unsigned char penStorage[sizeof(CPen)] = {};
        CPen* pPen = reinterpret_cast<CPen*>(penStorage);
        impl___0CPen__QEAA_HHK_Z(pPen, PS_SOLID, 1, clr[i]);
        CPen* pOld = impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(pDC, pPen);
        if (bIsVert) {
            impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.left + i, rect.top);
            impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left + i, rect.bottom);
        } else {
            impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.left, rect.top + i);
            impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.top + i);
        }
        impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(pDC, pOld);
        impl__DeleteObject_CGdiObject__QEAAHXZ(pPen);
    }
}
} // namespace
extern "C" void MS_ABI impl__Draw_CSmartDockingGroupGuide__MEAAXAEAVCDC__H_Z(
    void* pThis, CDC* pDC, int bAlpha) {
    SdGroupGuideLayout* g = Guide(pThis);
    const BOOL bInactive = (g->m_bHiLited == 0 && g->m_bIsDefaultImage == 0 &&
                            ImgWell(g->m_ImageHot) == nullptr) ? TRUE : FALSE;
    unsigned char* pImage = (g->m_bHiLited != 0 && ImgWell(g->m_ImageHot) != nullptr)
                            ? g->m_ImageHot : g->m_Image;
    if (bAlpha != 0 && g->m_bHiLited == 0) {
        const SIZE size = ImgSize(pImage);
        CRect rectDst(g->m_nOffsetX, g->m_nOffsetY, g->m_nOffsetX + size.cx, g->m_nOffsetY + size.cy);
        CRect rectSrc(0, 0, 0, 0);
        impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
            Img(pImage), pDC, rectDst, 0, 0, 0, rectSrc, 0xc0);
        return;
    }
    HBITMAP ds[3] = {nullptr, nullptr, nullptr};   // AFXDrawState
    impl__PrepareDrawImage_CMFCToolBarImages__QEAAHAEAUtagAFXDrawState__VCSize__H_Z(Img(pImage), ds, 0, bInactive);
    impl__Draw_CMFCToolBarImages__QEAAHPEAVCDC__HHHHHHHHE_Z(
        Img(pImage), pDC, g->m_nOffsetX, g->m_nOffsetY, 0, FALSE, FALSE, FALSE, FALSE, bInactive, 0xff);
    impl__EndDrawImage_CMFCToolBarImages__QEAAXAEAUtagAFXDrawState___Z(Img(pImage), ds);
    if (g->m_bIsDefaultImage == 0 || SdTheme() == 2) {
        return;
    }
    RECT rect = {0, 0, 0, 0};
    ::GetRgnBox(g->m_Rgn_hObject, &rect);
    CPen* pOld = impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(
        pDC, g->m_bHiLited != 0 ? PenHighlight(g) : PenFrame(g));
    switch (g->m_nSideNo) {
    case 4:
        rect.right -= 7;
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.right, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left, rect.bottom);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.bottom);
        SdGroupDrawGripLines(pDC, rect, FALSE);
        break;
    case 5:
        rect.left += 7;
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.left, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right - 1, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right - 1, rect.bottom);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left, rect.bottom);
        SdGroupDrawGripLines(pDC, rect, FALSE);
        break;
    case 6:
        rect.bottom -= 7;
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.left, rect.bottom);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.bottom);
        SdGroupDrawGripLines(pDC, rect, TRUE);
        break;
    case 7:
        rect.top += 7;
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC, rect.left, rect.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.left, rect.bottom - 1);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.bottom - 1);
        impl__LineTo_CDC__QEAAHHH_Z(pDC, rect.right, rect.top);
        SdGroupDrawGripLines(pDC, rect, TRUE);
        break;
    default:
        break;
    }
    impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(pDC, pOld);
}

// Symbol: ?Highlight@CSmartDockingGroupGuide@@UEAAXH@Z
// Transcribed from retail RVA 0x12fda0 (mfc140u):
//     if (m_bHiLited != bHiLite) {
//         m_bHiLited = bHiLite;
//         m_pCentralGroup->m_Wnd.Update();   // call to RVA 0x12f960 (mfc140u)
//     }
// Retail does not test m_pCentralGroup for NULL here; neither does this body.
extern "C" void MS_ABI impl__Highlight_CSmartDockingGroupGuide__UEAAXH_Z(void* pThis, int bHiLite) {
    SdGroupGuideLayout* g = Guide(pThis);
    if (g->m_bHiLited != bHiLite) {
        g->m_bHiLited = bHiLite;
        impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(CentralWnd(g));
    }
}

// Symbol: ?IsPtIn@CSmartDockingGroupGuide@@UEBAHVCPoint@@@Z
// Transcribed from retail RVA 0x12fe00 (mfc140u).  CPoint arrives by value in
// RDX as an 8-byte aggregate (x low dword, y high dword); retail spills it and
// passes its address to ScreenToClient.  IAT slots resolved with iatu.py:
// 0x1802c7318 = USER32!ScreenToClient, 0x1802c6210 = GDI32!PtInRegion.
//     if (!m_bVisible) return FALSE;
//     ::ScreenToClient(m_pCentralGroup->m_Wnd.m_hWnd, &point);
//     return ::PtInRegion(m_Rgn.m_hObject, point.x, point.y);
// Retail does not test m_pCentralGroup for NULL; neither does this body.
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingGroupGuide__UEBAHVCPoint___Z(
    const void* pThis, long long point) {
    const SdGroupGuideLayout* g = Guide(pThis);
    if (g->m_bVisible == 0) {
        return FALSE;
    }
    POINT pt;
    pt.x = static_cast<LONG>(static_cast<unsigned long long>(point) & 0xffffffffu);
    pt.y = static_cast<LONG>(static_cast<unsigned long long>(point) >> 32);
    ::ScreenToClient(CentralWndHwnd(g), &pt);
    return ::PtInRegion(g->m_Rgn_hObject, pt.x, pt.y);
}

// Symbol: ?SetVisible@CSmartDockingGroupGuide@@QEAAXHH@Z
// Transcribed from retail RVA 0x12fdd0 (mfc140u; resolved through the export
// table -- mfc140u_rva_symbols.json has no name at that RVA; mfc140.dll 0x130a50):
//     m_bVisible = bVisible;
//     if (bRedraw && m_pCentralGroup != NULL)
//         m_pCentralGroup->m_Wnd.Update();   // call to RVA 0x12f960 (mfc140u)
extern "C" void MS_ABI impl__SetVisible_CSmartDockingGroupGuide__QEAAXHH_Z(
    void* pThis, int bVisible, int bRedraw) {
    SdGroupGuideLayout* g = Guide(pThis);
    g->m_bVisible = bVisible;
    if (bRedraw != 0 && g->m_pCentralGroup != nullptr) {
        impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(CentralWnd(g));
    }
}

// Symbol: ?Show@CSmartDockingGroupGuide@@UEAAXH@Z
// Retail body is empty: the export and vftable slot 7 both resolve to the shared
// `ret 0` at RVA 0x27d0 (mfc140u); see the file header.  Visibility of a group
// marker is SetVisible's m_bVisible, painted by the manager's window.
extern "C" void MS_ABI impl__Show_CSmartDockingGroupGuide__UEAAXH_Z(void* pThis, int bShow) {
    (void)pThis; (void)bShow;
}
