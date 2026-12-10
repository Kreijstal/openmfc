#pragma once
#include "afx.h"
// Retail ribbon-info member storage. Vftables are installed by the exported
// constructors; image objects reserve the unmodelled CMFCToolBarImages block.
namespace openmfc::ribbon_info {
struct RI_Array {
    void*     vfptr;      // 0x00  retail: the CArray instantiation's vtable
    void*     m_pData;    // 0x08
    long long m_nSize;    // 0x10
    long long m_nMaxSize; // 0x18
    long long m_nGrowBy;  // 0x20
};

struct RI_XBase {              // ??0XBase 0xfe5c0 / ??1XBase 0xfe610, size 0x10
    void* vfptr;               // 0x00
    int   m_ElementType;       // 0x08
    int   _pad_0c;
};

struct RI_XID {                // ??0XID 0xfe520 / ??1XID 0x2ff0, size 0x10
    CString  m_Name;           // 0x00
    unsigned m_Value;          // 0x08
    int      _pad_0c;
};

struct RI_XImage {             // ??0XImage 0xfe560 / ??1XImage 0xfe590, size 0x1b8
    RI_XID        m_ID;        // 0x00
    RI_XID        m_ID_HDPI;   // 0x10
    unsigned char m_Image[0x198]; // 0x20  CMFCToolBarImages
};

struct RI_XElement : RI_XBase { // ??0XElement 0xfe620 / ??1XElement 0xfe730, size 0x50
    RI_XID  m_ID;              // 0x10
    CString m_strText;         // 0x20
    CString m_strToolTip;      // 0x28
    CString m_strDescription;  // 0x30
    CString m_strKeys;         // 0x38
    CString m_strMenuKeys;     // 0x40
    int     m_bIsOnPaletteTop; // 0x48
    int     m_bIsAlwaysLarge;  // 0x4c
};

struct RI_XElementSeparator : RI_XElement { // ??0XElementSeparator 0xfe830
    int m_bIsHoriz;            // 0x50
    int _pad_54;
};

struct RI_XElementSlider : RI_XElement {    // ??0XElementSlider 0xff770
    unsigned long m_dwStyle;   // 0x50
    int m_nWidth;              // 0x54
    int m_nMin;                // 0x58
    int m_nMax;                // 0x5c
    int m_nPos;                // 0x60
    int m_bZoomButtons;        // 0x64
};

struct RI_XElementGroup : RI_XElement {     // ??0XElementGroup 0xfe8b0, size 0x230
    RI_XImage m_Images;        // 0x50
    RI_Array  m_arButtons;     // 0x208
};

struct RI_XElementButton : RI_XElement {    // ??0XElementButton 0xfea80, size 0x88
    int m_nSmallImageIndex;         // 0x50
    int m_nLargeImageIndex;         // 0x54
    int m_bIsDefaultCommand;        // 0x58
    int m_bIsAlwaysShowDescription; // 0x5c
    RI_Array m_arSubItems;          // 0x60
};

struct RI_XElementButtonLinkCtrl : RI_XElementButton { // ??0XElementButtonLinkCtrl 0xfec60
    CString m_strLink;         // 0x88
};

struct RI_XElementButtonApplication : RI_XElementButton { // ??0XElementButtonApplication 0xff640
    RI_XImage m_Image;         // 0x88
};

struct RI_XElementEdit : RI_XElementButton { // ??0XElementEdit 0xfed40, size 0xa8
    int m_nWidth;              // 0x88
    int m_nWidthFloaty;        // 0x8c
    int m_bHasSpinButtons;     // 0x90
    int m_nMin;                // 0x94
    int m_nMax;                // 0x98
    int _pad_9c;
    CString m_strValue;        // 0xa0
};

struct RI_XElementComboBox : RI_XElementEdit { // ??0XElementComboBox 0xfeeb0, size 0xe8
    int m_bHasEditBox;         // 0xa8
    int m_bHasDropDownList;    // 0xac
    int m_bResizeDropDownList; // 0xb0
    int _pad_b4;
    RI_Array m_arItems;        // 0xb8  CStringArray
    CString  m_strValue;       // 0xe0  (shadows XElementEdit::m_strValue)
};

struct RI_XElementFontComboBox : RI_XElementComboBox { // ??0XElementFontComboBox 0xff080
    int m_nFontType;             // 0xe8
    unsigned char m_nCharSet;    // 0xec
    unsigned char m_nPitchAndFamily; // 0xed
};

struct RI_XElementButtonGallery : RI_XElementButton { // ??0XElementButtonGallery 0xff200, size 0x280
    int m_bIsButtonMode;       // 0x88
    int m_bEnableMenuResize;   // 0x8c
    int m_bMenuResizeVertical; // 0x90
    int m_nIconsInRow;         // 0x94
    long m_sizeIcon_cx;        // 0x98
    long m_sizeIcon_cy;        // 0x9c
    RI_XImage m_Images;        // 0xa0
    RI_Array  m_arGroups;      // 0x258
};

struct RI_XGalleryGroup {
    CString m_strName;         // 0x00
    int     m_nItems;          // 0x08
    int     _pad_0c;
};

struct RI_XElementButtonColor : RI_XElementButtonGallery { // ??0XElementButtonColor 0xff340
    unsigned long m_clrColor;             // 0x280
    int m_bSimpleButtonLook;              // 0x284
    CString m_strAutomaticBtnLabel;       // 0x288
    CString m_strAutomaticBtnToolTip;     // 0x290
    unsigned long m_clrAutomaticBtnColor; // 0x298
    int m_bAutomaticBtnOnTop;             // 0x29c
    int m_bAutomaticBtnBorder;            // 0x2a0
    int _pad_2a4;
    CString m_strOtherBtnLabel;           // 0x2a8
    CString m_strOtherBtnToolTip;         // 0x2b0
};

struct RI_XPanel : RI_XBase {  // ??0XPanel 0xff890 / ??1XPanel 0xff990, size 0xe0
    CString m_strName;         // 0x10
    CString m_strKeys;         // 0x18
    int m_nImageIndex;         // 0x20
    int m_bJustifyColumns;     // 0x24
    int m_bCenterColumnVert;   // 0x28
    int _pad_2c;
    RI_XElementButton m_btnLaunch; // 0x30  XElementButtonLaunch adds no members
    RI_Array m_arElements;         // 0xb8
};

struct RI_XCategory : RI_XBase { // ??0XCategory 0xffa80 / ??1XCategory 0xffba0, size 0x3e0
    CString   m_strName;       // 0x10
    CString   m_strKeys;       // 0x18
    RI_XImage m_SmallImages;   // 0x20
    RI_XImage m_LargeImages;   // 0x1d8
    RI_Array  m_arPanels;      // 0x390
    RI_Array  m_arElements;    // 0x3b8
};

struct RI_XCategoryMain : RI_XBase { // ??0XCategoryMain 0xffe50 / ??1XCategoryMain 0xfff50
    CString   m_strName;            // 0x10
    RI_XImage m_SmallImages;        // 0x18
    RI_XImage m_LargeImages;        // 0x1d0
    RI_Array  m_arElements;         // 0x388
    int       m_bRecentListEnable;  // 0x3b0
    int       _pad_3b4;
    CString   m_strRecentListLabel; // 0x3b8
    int       m_nRecentListWidth;   // 0x3c0
    int       _pad_3c4;
};

struct RI_XContext : RI_XBase { // ??0XContext 0xffcf0 / ??1XContext 0xffda0, size 0x58
    RI_XID   m_ID;             // 0x10
    CString  m_strText;        // 0x20
    int      m_Color;          // 0x28  AFX_RibbonCategoryColor
    int      _pad_2c;
    RI_Array m_arCategories;   // 0x30
};

struct RI_XQATItem {           // ??0XQATItem 0x100040, size 0x18 (AddItem strides by 0x18)
    RI_XID m_ID;               // 0x00
    int    m_bVisible;         // 0x10
    int    _pad_14;
};

struct RI_XQAT : RI_XBase {    // ??0XQAT 0x100070 / ??1XQAT 0x1000f0, size 0x40
    RI_Array m_arItems;        // 0x10
    int      m_bOnTop;         // 0x38
    int      _pad_3c;
};

struct RI_XRibbonBar : RI_XBase { // ??0XRibbonBar 0x100180 / ??1XRibbonBar 0x1002d0, size 0x4b0
    int m_bToolTip;            // 0x10
    int m_bToolTipDescr;       // 0x14
    int m_bKeyTips;            // 0x18
    int m_bPrintPreview;       // 0x1c
    int m_bDrawUsingFont;      // 0x20
    int _pad_24;
    RI_XImage m_Images;        // 0x28
    void*     m_MainCategory;  // 0x1e0  XCategoryMain*
    RI_XQAT   m_QAT;           // 0x1e8
    RI_XElementGroup m_TabElements; // 0x228
    RI_Array  m_arCategories;  // 0x458
    RI_Array  m_arContexts;    // 0x480
    void*     m_btnMain;       // 0x4a8  XElementButtonApplication*
};

struct RI_XInfoError {         // ??0XInfoError 0xfe440 / ??1XInfoError 0x31c90, size 0x18
    int     m_Error;           // 0x00
    int     _pad_04;
    CString m_strDescription;  // 0x08
    long    m_nLine;           // 0x10
    long    m_nLinePos;        // 0x14
};
}
