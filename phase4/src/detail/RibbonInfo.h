#pragma once

// Native x64 records shared by CMFCRibbonInfo, the collector and the
// constructor. Instances are initialized and released by their SDK thunks.
namespace openmfc::ribbon_info {

// MFC CArray<T,ARG>: CObject vfptr followed by four INT_PTR-sized fields.
// Offsets read from ??0XElementButton@CMFCRibbonInfo@@QEAA@XZ (RVA 0xfea80),
// which fills m_arSubItems at +0x60..+0x88.
struct RI_Array {
    void*     vfptr;      // 0x00  retail: the CArray instantiation's vtable
    void*     m_pData;    // 0x08
    long long m_nSize;    // 0x10
    long long m_nMaxSize; // 0x18
    long long m_nGrowBy;  // 0x20
};
static_assert(sizeof(RI_Array) == 0x28, "CArray is 0x28 bytes on x64");

struct RI_XBase {              // ??0XBase 0xfe5c0 / ??1XBase 0xfe610, size 0x10
    void* vfptr;               // 0x00
    int   m_ElementType;       // 0x08
    int   _pad_0c;
};
static_assert(sizeof(RI_XBase) == 0x10, "XBase size");

struct RI_XID {                // ??0XID 0xfe520 / ??1XID 0x2ff0, size 0x10
    CString  m_Name;           // 0x00
    unsigned m_Value;          // 0x08
    int      _pad_0c;
};
static_assert(sizeof(RI_XID) == 0x10, "XID size");

struct RI_XImage {             // ??0XImage 0xfe560 / ??1XImage 0xfe590, size 0x1b8
    RI_XID        m_ID;        // 0x00
    RI_XID        m_ID_HDPI;   // 0x10
    unsigned char m_Image[0x198]; // 0x20  CMFCToolBarImages
};
static_assert(sizeof(RI_XImage) == 0x1b8, "XImage size (XElementGroup puts m_arButtons at +0x208)");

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
static_assert(sizeof(RI_XElement) == 0x50, "XElement size");
static_assert(offsetof(RI_XElement, m_strText) == 0x20, "XElement::m_strText");
static_assert(offsetof(RI_XElement, m_strMenuKeys) == 0x40, "XElement::m_strMenuKeys");

struct RI_XElementSeparator : RI_XElement { // ??0XElementSeparator 0xfe830
    int m_bIsHoriz;            // 0x50
    int _pad_54;
};
static_assert(offsetof(RI_XElementSeparator, m_bIsHoriz) == 0x50, "XElementSeparator::m_bIsHoriz");

struct RI_XElementProgressBar : RI_XElement {
    int m_nWidth;
    int m_nHeight;
    int m_nMin;
    int m_nMax;
    int m_nPos;
    int m_bInfinite;
};
static_assert(sizeof(RI_XElementProgressBar) == 0x68);

struct RI_XElementSlider : RI_XElement {    // ??0XElementSlider 0xff770
    unsigned long m_dwStyle;   // 0x50
    int m_nWidth;              // 0x54
    int m_nMin;                // 0x58
    int m_nMax;                // 0x5c
    int m_nPos;                // 0x60
    int m_bZoomButtons;        // 0x64
};
static_assert(offsetof(RI_XElementSlider, m_nPos) == 0x60, "XElementSlider::m_nPos");

struct RI_XElementGroup : RI_XElement {     // ??0XElementGroup 0xfe8b0, size 0x230
    RI_XImage m_Images;        // 0x50
    RI_Array  m_arButtons;     // 0x208
};
static_assert(sizeof(RI_XElementGroup) == 0x230, "XElementGroup size (operator delete size in ??_G)");
static_assert(offsetof(RI_XElementGroup, m_arButtons) == 0x208, "XElementGroup::m_arButtons");

struct RI_XElementButton : RI_XElement {    // ??0XElementButton 0xfea80, size 0x88
    int m_nSmallImageIndex;         // 0x50
    int m_nLargeImageIndex;         // 0x54
    int m_bIsDefaultCommand;        // 0x58
    int m_bIsAlwaysShowDescription; // 0x5c
    RI_Array m_arSubItems;          // 0x60
};
static_assert(sizeof(RI_XElementButton) == 0x88, "XElementButton size");
static_assert(offsetof(RI_XElementButton, m_arSubItems) == 0x60, "XElementButton::m_arSubItems");

struct RI_XElementButtonLinkCtrl : RI_XElementButton { // ??0XElementButtonLinkCtrl 0xfec60
    CString m_strLink;         // 0x88
};
static_assert(offsetof(RI_XElementButtonLinkCtrl, m_strLink) == 0x88, "XElementButtonLinkCtrl::m_strLink");

struct RI_XElementButtonApplication : RI_XElementButton { // ??0XElementButtonApplication 0xff640
    RI_XImage m_Image;         // 0x88
};
static_assert(offsetof(RI_XElementButtonApplication, m_Image) == 0x88, "XElementButtonApplication::m_Image");

struct RI_XElementEdit : RI_XElementButton { // ??0XElementEdit 0xfed40, size 0xa8
    int m_nWidth;              // 0x88
    int m_nWidthFloaty;        // 0x8c
    int m_bHasSpinButtons;     // 0x90
    int m_nMin;                // 0x94
    int m_nMax;                // 0x98
    int _pad_9c;
    CString m_strValue;        // 0xa0
};
static_assert(sizeof(RI_XElementEdit) == 0xa8, "XElementEdit size");
static_assert(offsetof(RI_XElementEdit, m_strValue) == 0xa0, "XElementEdit::m_strValue");

struct RI_XElementComboBox : RI_XElementEdit { // ??0XElementComboBox 0xfeeb0, size 0xe8
    int m_bHasEditBox;         // 0xa8
    int m_bHasDropDownList;    // 0xac
    int m_bResizeDropDownList; // 0xb0
    int _pad_b4;
    RI_Array m_arItems;        // 0xb8  CStringArray
    CString  m_strValue;       // 0xe0  (shadows XElementEdit::m_strValue)
};
static_assert(sizeof(RI_XElementComboBox) == 0xe8, "XElementComboBox size");
static_assert(offsetof(RI_XElementComboBox, m_arItems) == 0xb8, "XElementComboBox::m_arItems");

struct RI_XElementFontComboBox : RI_XElementComboBox { // ??0XElementFontComboBox 0xff080
    int m_nFontType;             // 0xe8
    unsigned char m_nCharSet;    // 0xec
    unsigned char m_nPitchAndFamily; // 0xed
};
static_assert(offsetof(RI_XElementFontComboBox, m_nCharSet) == 0xec, "XElementFontComboBox::m_nCharSet");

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
static_assert(sizeof(RI_XElementButtonGallery) == 0x280, "XElementButtonGallery size");
static_assert(offsetof(RI_XElementButtonGallery, m_arGroups) == 0x258, "XElementButtonGallery::m_arGroups");

// sizeof == 0x10 is the size ~XElementButtonGallery passes to operator delete
// for each group (RVA 0xff2ec).
struct RI_XGalleryGroup {
    CString m_strName;         // 0x00
    int     m_nItems;          // 0x08
    int     _pad_0c;
};
static_assert(sizeof(RI_XGalleryGroup) == 0x10, "XGalleryGroup size");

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
static_assert(offsetof(RI_XElementButtonColor, m_strOtherBtnToolTip) == 0x2b0,
              "XElementButtonColor::m_strOtherBtnToolTip");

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
static_assert(sizeof(RI_XPanel) == 0xe0, "XPanel size");
static_assert(offsetof(RI_XPanel, m_btnLaunch) == 0x30, "XPanel::m_btnLaunch");
static_assert(offsetof(RI_XPanel, m_arElements) == 0xb8, "XPanel::m_arElements");

struct RI_XCategory : RI_XBase { // ??0XCategory 0xffa80 / ??1XCategory 0xffba0, size 0x3e0
    CString   m_strName;       // 0x10
    CString   m_strKeys;       // 0x18
    RI_XImage m_SmallImages;   // 0x20
    RI_XImage m_LargeImages;   // 0x1d8
    RI_Array  m_arPanels;      // 0x390
    RI_Array  m_arElements;    // 0x3b8
};
static_assert(sizeof(RI_XCategory) == 0x3e0, "XCategory size");
static_assert(offsetof(RI_XCategory, m_arPanels) == 0x390, "XCategory::m_arPanels");
static_assert(offsetof(RI_XCategory, m_arElements) == 0x3b8, "XCategory::m_arElements");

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
static_assert(sizeof(RI_XCategoryMain) == 0x3c8, "XCategoryMain size");
static_assert(offsetof(RI_XCategoryMain, m_arElements) == 0x388, "XCategoryMain::m_arElements");
static_assert(offsetof(RI_XCategoryMain, m_nRecentListWidth) == 0x3c0, "XCategoryMain::m_nRecentListWidth");

struct RI_XContext : RI_XBase { // ??0XContext 0xffcf0 / ??1XContext 0xffda0, size 0x58
    RI_XID   m_ID;             // 0x10
    CString  m_strText;        // 0x20
    int      m_Color;          // 0x28  AFX_RibbonCategoryColor
    int      _pad_2c;
    RI_Array m_arCategories;   // 0x30
};
static_assert(sizeof(RI_XContext) == 0x58, "XContext size");
static_assert(offsetof(RI_XContext, m_arCategories) == 0x30, "XContext::m_arCategories");

struct RI_XQATItem {           // ??0XQATItem 0x100040, size 0x18 (AddItem strides by 0x18)
    RI_XID m_ID;               // 0x00
    int    m_bVisible;         // 0x10
    int    _pad_14;
};
static_assert(sizeof(RI_XQATItem) == 0x18, "XQATItem size");

struct RI_XQAT : RI_XBase {    // ??0XQAT 0x100070 / ??1XQAT 0x1000f0, size 0x40
    RI_Array m_arItems;        // 0x10
    int      m_bOnTop;         // 0x38
    int      _pad_3c;
};
static_assert(sizeof(RI_XQAT) == 0x40, "XQAT size");
static_assert(offsetof(RI_XQAT, m_bOnTop) == 0x38, "XQAT::m_bOnTop");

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
static_assert(sizeof(RI_XRibbonBar) == 0x4b0, "XRibbonBar size");
static_assert(offsetof(RI_XRibbonBar, m_QAT) == 0x1e8, "XRibbonBar::m_QAT");
static_assert(offsetof(RI_XRibbonBar, m_TabElements) == 0x228, "XRibbonBar::m_TabElements");
static_assert(offsetof(RI_XRibbonBar, m_btnMain) == 0x4a8, "XRibbonBar::m_btnMain");

struct RI_XInfoError {         // ??0XInfoError 0xfe440 / ??1XInfoError 0x31c90, size 0x18
    int     m_Error;           // 0x00
    int     _pad_04;
    CString m_strDescription;  // 0x08
    long    m_nLine;           // 0x10
    long    m_nLinePos;        // 0x14
};
static_assert(sizeof(RI_XInfoError) == 0x18, "XInfoError size");

// CMFCRibbonInfo itself.  Offsets read out of ??0CMFCRibbonInfo (RVA 0x107b00,
// mfc140u) and ?Read@CMFCRibbonInfo@@MEAAHAEAVXRibbonInfoParser@1@@Z (RVA
// 0x10b280, mfc140u): m_sizeImage[2] at +0x08, m_RibbonBar at +0x18,
// m_dwVersion at +0x4c8, m_Error at +0x4d0.
struct RI_Size { long cx; long cy; };   // CSize, always passed by reference here
static_assert(sizeof(RI_Size) == 8, "CSize is two 32-bit longs");

struct RI_CMFCRibbonInfo {
    void*         vfptr;          // 0x00
    RI_Size       m_sizeImage[2]; // 0x08
    RI_XRibbonBar m_RibbonBar;    // 0x18
    unsigned long m_dwVersion;    // 0x4c8
    int           _pad_4cc;
    RI_XInfoError m_Error;        // 0x4d0
};
static_assert(sizeof(RI_CMFCRibbonInfo) == 0x4e8, "CMFCRibbonInfo size");
static_assert(offsetof(RI_CMFCRibbonInfo, m_RibbonBar) == 0x18, "CMFCRibbonInfo::m_RibbonBar");
static_assert(offsetof(RI_CMFCRibbonInfo, m_dwVersion) == 0x4c8, "CMFCRibbonInfo::m_dwVersion");
static_assert(offsetof(RI_CMFCRibbonInfo, m_Error) == 0x4d0, "CMFCRibbonInfo::m_Error");

// Retail sizes passed to operator new by XBase::CreateFromType (RVA 0xffc40,
// mfc140u) and XElement::CreateFromType (RVA 0xfffb0, mfc140u).  The layout
// views above are checked against every one of them here.
static_assert(sizeof(RI_XElementButtonLinkCtrl)    == 0x90,  "XElementButtonLinkCtrl size");
static_assert(sizeof(RI_XElementButtonApplication) == 0x240, "XElementButtonApplication size");
static_assert(sizeof(RI_XElementFontComboBox)      == 0xf0,  "XElementFontComboBox size");
static_assert(sizeof(RI_XElementButtonColor)       == 0x2b8, "XElementButtonColor size");
static_assert(sizeof(RI_XElementSlider)            == 0x68,  "XElementSlider size");
static_assert(sizeof(RI_XElementSeparator)         == 0x58,  "XElementSeparator size");


enum ElementType {
    Button, Check, Color, Undo, Gallery, Link, Application, MainPanelButton, Launch,
    Label, Edit, Combo, FontCombo, Slider, Progress, Separator, Group,
    Panel, Category, Context, MainCategory, QAT, RibbonBar
};

template<class T>
T* At(const RI_Array& items, long long i) {
    return items.m_pData && i >= 0 && i < items.m_nSize
        ? static_cast<T*>(static_cast<void**>(items.m_pData)[i]) : nullptr;
}

void* NewRecord(int type);
void DestroyRecord(void* record);
void Append(RI_Array& items, void* record);
void AddString(RI_Array& items, const CString& value);
void AddCommand(RI_XQAT& qat, UINT id, BOOL visible);

} // namespace openmfc::ribbon_info
