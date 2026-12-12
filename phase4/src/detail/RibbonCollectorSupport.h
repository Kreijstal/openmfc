#pragma once
#include "detail/RibbonContainerSupport.h"
#include "openmfc/afxribboninfostorage.h"

namespace openmfc::ribbon_collector {
// Retail ctor 0xf1550 and afxribboncollector.h (layout.py).
struct Collector {
    void* vfptr;
    CMFCRibbonInfo* info;
    unsigned flags;
    unsigned padding;
};
static_assert(offsetof(Collector,info)==0x08);
static_assert(offsetof(Collector,flags)==0x10);
static_assert(sizeof(Collector)==0x18);

// Expose the native toolbar storage without changing its layout.
struct ImageAccess : CMFCToolBarImages {
    using CMFCToolBarImages::m_iCount;
    using CMFCToolBarImages::m_sizeImage;
    using CMFCToolBarImages::m_hbmImageWell;
    using CMFCToolBarImages::m_clrTransparent;
    using CMFCToolBarImages::m_bAlwaysLight;
    using CMFCToolBarImages::m_lstOrigResIds;
};
static_assert(sizeof(ImageAccess)==0x198);
static_assert(offsetof(ImageAccess,m_iCount)==0x08);
static_assert(offsetof(ImageAccess,m_sizeImage)==0x68);
static_assert(offsetof(ImageAccess,m_hbmImageWell)==0xa0);
static_assert(offsetof(ImageAccess,m_clrTransparent)==0xd8);
static_assert(offsetof(ImageAccess,m_bAlwaysLight)==0x3c);
static_assert(offsetof(ImageAccess,m_lstOrigResIds)==0xf0);

// CMFCRibbonDefaultPanelButton has a second icon after its button base.
// The collector reads this field at panel+0x660 (retail 0xf2cad).
struct DefaultPanelButton : CMFCRibbonButton {
    HICON icon;
    CMFCRibbonPanel* panel;
};
static_assert(offsetof(DefaultPanelButton,icon)==0x270);
static_assert(offsetof(DefaultPanelButton,panel)==0x278);
static_assert(sizeof(DefaultPanelButton)==0x280);
static_assert(offsetof(CMFCRibbonPanel,m_btnDefault)+offsetof(DefaultPanelButton,icon)==0x660);

// XElementProgressBar ctor 0xfec50 and collector 0xf26fc.
struct XProgress : ribbon_info::RI_XElement {
    int width,height,minimum,maximum,position,infinite;
};
static_assert(offsetof(XProgress,width)==0x50);
static_assert(offsetof(XProgress,height)==0x54);
static_assert(offsetof(XProgress,minimum)==0x58);
static_assert(offsetof(XProgress,maximum)==0x5c);
static_assert(offsetof(XProgress,position)==0x60);
static_assert(offsetof(XProgress,infinite)==0x64);
static_assert(sizeof(XProgress)==0x68);
static_assert(sizeof(ribbon_info::RI_Array)==sizeof(CArray<void*,void*>));
}
