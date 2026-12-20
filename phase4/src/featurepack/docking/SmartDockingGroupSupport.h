#pragma once

#include "openmfc/afxmfc.h"

namespace openmfc::detail {

class SmartDockingGroupWindow : public CWnd {
public:
    SmartDockingGroupWindow();
    const AFX_MSGMAP* GetMessageMap() const override;
    void OnClose();
    BOOL OnEraseBkgnd(CDC* dc);
    void OnPaint();

    void* m_pCentralGroup = nullptr;
    CBrush m_brBaseBackground;
    CBrush m_brBaseBorder;
};
static_assert(offsetof(SmartDockingGroupWindow, m_pCentralGroup) == 0xe8);
static_assert(offsetof(SmartDockingGroupWindow, m_brBaseBackground) == 0xf0);
static_assert(offsetof(SmartDockingGroupWindow, m_brBaseBorder) == 0x100);
static_assert(sizeof(SmartDockingGroupWindow) == 0x110);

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

} // namespace openmfc::detail
