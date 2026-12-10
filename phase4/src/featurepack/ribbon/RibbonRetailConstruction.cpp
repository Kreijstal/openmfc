#include "openmfc/afxmfc.h"
#include "detail/RibbonRetailVtables.h"
#include <new>
#define MS_ABI
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonColorButton__IEAAXXZ(void*);
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(void*);
// Retail constructor/factory RVAs: 0xf3c30, 0x111720, 0x1286e0,
// 0x10ec30, 0xd88e0 and 0x1226f0 respectively.
CMFCRibbonColorButton::CMFCRibbonColorButton() {
    OpenMfcInstallRetailVft_CMFCRibbonColorButton(this);
    m_Color = COLORREF(-1);
    impl__CommonInit_CMFCRibbonColorButton__IEAAXXZ(this);
}
CMFCRibbonColorButton::~CMFCRibbonColorButton() { OpenMfcInstallRetailVft_CMFCRibbonColorButton(this); }
CMFCRibbonGalleryIcon::CMFCRibbonGalleryIcon() { OpenMfcInstallRetailVft_CMFCRibbonGalleryIcon(this); }
CMFCRibbonGalleryIcon::~CMFCRibbonGalleryIcon() { OpenMfcInstallRetailVft_CMFCRibbonGalleryIcon(this); }
CMFCRibbonUndoButton::CMFCRibbonUndoButton() {
    OpenMfcInstallRetailVft_CMFCRibbonUndoButton(this);
    impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(this);
}
CMFCRibbonUndoButton::~CMFCRibbonUndoButton() { OpenMfcInstallRetailVft_CMFCRibbonUndoButton(this); }
CMFCRibbonLinkCtrl::CMFCRibbonLinkCtrl() { OpenMfcInstallRetailVft_CMFCRibbonLinkCtrl(this); }
CMFCRibbonLinkCtrl::~CMFCRibbonLinkCtrl() { OpenMfcInstallRetailVft_CMFCRibbonLinkCtrl(this); }
CMFCRibbonApplicationButton::CMFCRibbonApplicationButton() { OpenMfcInstallRetailVft_CMFCRibbonApplicationButton(this); }
CMFCRibbonApplicationButton::~CMFCRibbonApplicationButton() { OpenMfcInstallRetailVft_CMFCRibbonApplicationButton(this); }
CMFCRibbonQuickAccessToolBar::CMFCRibbonQuickAccessToolBar() { OpenMfcInstallRetailVft_CMFCRibbonQuickAccessToolBar(this); }
CMFCRibbonQuickAccessToolBar::~CMFCRibbonQuickAccessToolBar() { OpenMfcInstallRetailVft_CMFCRibbonQuickAccessToolBar(this); }

extern "C" void MS_ABI impl___1CMFCRibbonCaptionButton__UEAA_XZ(void* p) { static_cast<CMFCRibbonCaptionButton*>(p)->CMFCRibbonCaptionButton::~CMFCRibbonCaptionButton(); }

extern "C" void MS_ABI impl___1CMFCRibbonContextCaption__UEAA_XZ(void* p) { static_cast<CMFCRibbonContextCaption*>(p)->CMFCRibbonContextCaption::~CMFCRibbonContextCaption(); }

extern "C" void MS_ABI impl___1CMFCRibbonGalleryIcon__UEAA_XZ(void* p) { static_cast<CMFCRibbonGalleryIcon*>(p)->CMFCRibbonGalleryIcon::~CMFCRibbonGalleryIcon(); }

extern "C" void MS_ABI impl___1CMFCRibbonApplicationButton__UEAA_XZ(void* p) { static_cast<CMFCRibbonApplicationButton*>(p)->CMFCRibbonApplicationButton::~CMFCRibbonApplicationButton(); }

extern "C" void MS_ABI impl___1CMFCRibbonTab__UEAA_XZ(void* p) { static_cast<CMFCRibbonTab*>(p)->CMFCRibbonTab::~CMFCRibbonTab(); }

extern "C" void MS_ABI impl___1CMFCRibbonSeparator__UEAA_XZ(void* p) { static_cast<CMFCRibbonSeparator*>(p)->CMFCRibbonSeparator::~CMFCRibbonSeparator(); }

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
// afxGlobalData.GetRibbonImageScale: initialized flag +0, scale +0x2b8,
// enabled flag +0x2c0 (retail constructors 0x112560 and 0xf54c5).
double OpenMfcRibbonImageScale() {
    auto* gd=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<int*>(gd)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(gd); *reinterpret_cast<int*>(gd)=1; }
    return *reinterpret_cast<int*>(gd+0x2c0) ? *reinterpret_cast<double*>(gd+0x2b8) : 1.;
}

// Retail 0x128810 / 0x128920 use the owner-draw gallery constructor.
CMFCRibbonUndoButton::CMFCRibbonUndoButton(UINT id,const wchar_t* text,int smallImage,int large)
    : CMFCRibbonGallery(id,text,smallImage,large,CSize(0,0),0,FALSE) {
    OpenMfcInstallRetailVft_CMFCRibbonUndoButton(this);
    impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(this);
}
CMFCRibbonUndoButton::CMFCRibbonUndoButton(UINT id,const wchar_t* text,HICON icon)
    : CMFCRibbonGallery(id,text,-1,-1,CSize(0,0),0,FALSE) {
    OpenMfcInstallRetailVft_CMFCRibbonUndoButton(this);
    impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(this); m_hIcon=icon;
}
