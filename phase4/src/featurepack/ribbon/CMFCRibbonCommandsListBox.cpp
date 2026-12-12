
#include "detail/RibbonCustomizeSupport.h"
#include "detail/FrameToolbarMetrics.h"

extern "C" void* MS_ABI impl___0CMFCRibbonSeparator__QEAA_H_Z(void*, int);
extern "C" void MS_ABI impl___1CWnd__UEAA_XZ(CWnd*);

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CListBox__UEAA_XZ(CListBox* pThis);

struct CMFCRibbonCommandsListBoxRetailPrefix {
    unsigned char _baseToHwnd[0x40];
    HWND m_hWnd;
    unsigned char _baseToTextOffset[0xe8 - 0x48];
    int m_nTextOffset;
    int m_bDrawDefaultIcon;
    int m_bCommandsOnly;
    unsigned char _paddingF4[0xf8 - 0xf4];
    void* m_pRibbonBar;
    void* m_pSeparator;
};
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_hWnd) == 0x40,
              "CMFCRibbonCommandsListBox::m_hWnd @ +0x40");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_nTextOffset) == 0xe8,
              "CMFCRibbonCommandsListBox::m_nTextOffset @ +0xe8");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_bDrawDefaultIcon) == 0xec,
              "CMFCRibbonCommandsListBox::m_bDrawDefaultIcon @ +0xec");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_bCommandsOnly) == 0xf0,
              "CMFCRibbonCommandsListBox::m_bCommandsOnly @ +0xf0");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_pRibbonBar) == 0xf8,
              "CMFCRibbonCommandsListBox::m_pRibbonBar @ +0xf8");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_pSeparator) == 0x100,
              "CMFCRibbonCommandsListBox::m_pSeparator @ +0x100");
static_assert(sizeof(CMFCRibbonCommandsListBoxRetailPrefix)==0x108);


extern "C" void MS_ABI impl__GetElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonCategory*,openmfc::ribbon::ElementArray&);
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" int MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC*,int);
using namespace openmfc::ribbon_customize;
namespace {
struct ImageScaleGuard {
    BOOL saved;
    ImageScaleGuard() { openmfc::detail::FrameGlobalData(); saved=Field<BOOL>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x2c0); Field<BOOL>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x2c0)=FALSE; }
    ~ImageScaleGuard() { Field<BOOL>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x2c0)=saved; }
};
int ImageWidth(void* element) {
    CSize size;
    VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(element,0x238)(element,&size,1);
    return size.cx;
}
int InsertElement(void* element,void* list,int deep) {
    return VSlot<int (MS_ABI*)(void*,void*,int)>(element,0x2f8)(element,list,deep);
}

UINT RibbonCommandsListBoxElementId(const void* pElement) {
    return reinterpret_cast<const CMFCRibbonBaseElement*>(pElement)->m_nID;
}

HWND RibbonCommandsListBoxHwnd(void* pThis) {
    return reinterpret_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis)->m_hWnd;
}

void* RibbonCommandsListBoxItemData(void* pThis, int index) {
    return reinterpret_cast<void*>(::SendMessage(
        RibbonCommandsListBoxHwnd(pThis), LB_GETITEMDATA,
        static_cast<WPARAM>(index), 0));
}
} // namespace

// Retail mfc140u RVA 0xf7650.
// Symbol: ??0CMFCRibbonCommandsListBox@@QEAA@PEAVCMFCRibbonBar@@HHH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(
    void* pThis, void* pRibbonBar, int bCreateSeparator, int bDrawDefaultIcon, int bCommandsOnly) {
    impl___0CWnd__QEAA_XZ(pThis);
    *static_cast<void* const**>(pThis) = g_retailVft_CMFCRibbonCommandsListBox;
    auto* layout = reinterpret_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    layout->m_nTextOffset = 0;
    layout->m_bDrawDefaultIcon = bDrawDefaultIcon;
    layout->m_bCommandsOnly = bCommandsOnly;
    layout->m_pRibbonBar = pRibbonBar;
    layout->m_pSeparator = nullptr;
    if (bCreateSeparator) {
        void* separator = nullptr;
        try {
            // Retail RVA 0xf76ab: MFC allocation may return null.
            separator = impl___2_YAPEAX_K_Z(0x188);
            if (separator) impl___0CMFCRibbonSeparator__QEAA_H_Z(separator, TRUE);
        } catch (...) {
            ::operator delete(separator);
            impl___1CWnd__UEAA_XZ(static_cast<CWnd*>(pThis));
            throw;
        }
        layout->m_pSeparator = separator;
    }
    return pThis;
}

// Retail mfc140u RVA 0xf7740.
// Symbol: ??1CMFCRibbonCommandsListBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCommandsListBox__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis) = g_retailVft_CMFCRibbonCommandsListBox;
    auto* layout = static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    if (layout->m_pSeparator)
        openmfc::ribbon::Call<void*>(layout->m_pSeparator, 8, 1u);
    impl___1CListBox__UEAA_XZ(static_cast<CListBox*>(pThis));
}

extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(void*,unsigned int);

// Symbol: ?AddCommand@CMFCRibbonCommandsListBox@@QEAAHPEAVCMFCRibbonBaseElement@@HH@Z
extern "C" int MS_ABI impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(
    void* pThis, void* pCommand, int bSelect, int bDeep) {
    // Retail 0xf7f80.
    auto* self=static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    UINT id=RibbonCommandsListBoxElementId(pCommand);
    if(impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(pThis,id)>=0 && id!=0) return FALSE;
    if(self->m_nTextOffset==0) { ImageScaleGuard guard; self->m_nTextOffset=ImageWidth(pCommand)+2; }
    int index=InsertElement(pCommand,pThis,bDeep);
    if(bSelect) Msg(pThis,LB_SETCURSEL,index);
    return TRUE;
}

// Symbol: ?DrawItem@CMFCRibbonCommandsListBox@@MEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagDRAWITEMSTRUCT___Z(
    void* pThis, void* pDrawItemStruct) {
    // Retail 0xf7790: list colors, per-item icon flag and virtual OnDrawOnList.
    auto* draw=static_cast<DRAWITEMSTRUCT*>(pDrawItemStruct);
    CDC* dc=impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(draw->hDC);
    CRect bounds(draw->rcItem);
    if(draw->itemID==UINT(-1)) return;
    ImageScaleGuard guard;
    impl__SetBkMode_CDC__QEAAHH_Z(dc,TRANSPARENT);
    BOOL selected=(draw->itemState&ODS_SELECTED)!=0;
    BOOL focus=selected && (draw->itemState&ODS_FOCUS)!=0;
    auto* element=static_cast<CMFCRibbonBaseElement*>(RibbonCommandsListBoxItemData(pThis,draw->itemID));
    CString text;
    impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(static_cast<CListBox*>(pThis),draw->itemID,&text);
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    HBRUSH brush=focus ? ::GetSysColorBrush(COLOR_HIGHLIGHT) : Field<HBRUSH>(data,(selected?0xa8:0x108)+8);
    ::FillRect(draw->hDC,&draw->rcItem,brush);
    COLORREF color=focus ? ::GetSysColor(COLOR_HIGHLIGHTTEXT) : Field<COLORREF>(data,selected?0x34:0x7c);
    VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(dc,0x70)(dc,color);
    BOOL saved=element->m_bDrawDefaultIcon;
    auto* self=static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    element->m_bDrawDefaultIcon=self->m_bDrawDefaultIcon;
    VSlot<void (MS_ABI*)(void*,CDC*,CString,int,CRect,BOOL,BOOL)>(element,0x300)(element,dc,text,self->m_nTextOffset,bounds,selected,focus);
    element->m_bDrawDefaultIcon=saved;
}

// Symbol: ?FillFromArray@CMFCRibbonCommandsListBox@@QEAAXAEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@HH@Z
extern "C" void MS_ABI impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(
    void* pThis, const void* pArray, int bDeep, int bIgnoreSeparators) {
    // Retail 0xf7c20.
    Msg(pThis,LB_RESETCONTENT);
    auto* self=static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    self->m_nTextOffset=0;
    ImageScaleGuard guard;
    auto& array=*static_cast<const openmfc::ribbon::ElementArray*>(pArray);
    for(auto* element:openmfc::ribbon::Array(array)) {
        if(bIgnoreSeparators && openmfc::ribbon_side::IsKindOf(element,"CMFCRibbonSeparator")) continue;
        InsertElement(element,pThis,bDeep);
        self->m_nTextOffset=std::max(self->m_nTextOffset,ImageWidth(element)+2);
    }
    if(Msg(pThis,LB_GETCOUNT)>0) Msg(pThis,LB_SETCURSEL,0);
}

// Symbol: ?FillFromCategory@CMFCRibbonCommandsListBox@@QEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__FillFromCategory_CMFCRibbonCommandsListBox__QEAAXPEAVCMFCRibbonCategory___Z(
    void* pThis, void* pCategory) {
    // Retail 0xf7b40.
    Msg(pThis,LB_RESETCONTENT);
    auto* self=static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    self->m_nTextOffset=0;
    if(!pCategory) return;
    openmfc::ribbon::ElementArray elements;
    impl__GetElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(static_cast<CMFCRibbonCategory*>(pCategory),elements);
    impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(pThis,&elements,TRUE,TRUE);
    if(self->m_pSeparator) InsertElement(self->m_pSeparator,pThis,FALSE);
}

// Symbol: ?FillFromIDs@CMFCRibbonCommandsListBox@@QEAAXAEBV?$CList@II@@H@Z
extern "C" void MS_ABI impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(
    void* pThis, const void* pCommands, int bDeep) {
    // Retail 0xf7dc0.
    auto* self=static_cast<CMFCRibbonCommandsListBoxRetailPrefix*>(pThis);
    openmfc::ribbon::ElementArray elements;
    const auto& ids=*static_cast<const CList<UINT,UINT>*>(pCommands);
    auto pos=ids.GetHeadPosition();
    while(pos!=nullptr) {
        UINT id=ids.GetNext(pos);
        auto* element=id ? impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(static_cast<CMFCRibbonBar*>(self->m_pRibbonBar),id,FALSE,FALSE) : static_cast<CMFCRibbonBaseElement*>(self->m_pSeparator);
        if(element) elements.Add(element);
    }
    impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(pThis,&elements,bDeep,FALSE);
}

// Symbol: ?GetCommand@CMFCRibbonCommandsListBox@@QEBAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void* MS_ABI impl__GetCommand_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, int nIndex) {
    return RibbonCommandsListBoxItemData(pThis, nIndex);
}

// Symbol: ?GetCommandIndex@CMFCRibbonCommandsListBox@@QEBAHI@Z
extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(
    void* pThis, unsigned int commandId) {
    int count = static_cast<int>(::SendMessage(
        RibbonCommandsListBoxHwnd(pThis), LB_GETCOUNT, 0, 0));
    for (int index = 0; index < count;) {
        const void* item = RibbonCommandsListBoxItemData(pThis, index);
        if (RibbonCommandsListBoxElementId(item) == commandId) {
            return index;
        }
        ++index;
        count = static_cast<int>(::SendMessage(
            RibbonCommandsListBoxHwnd(pThis), LB_GETCOUNT, 0, 0));
    }
    return -1;
}

// Symbol: ?GetSelected@CMFCRibbonCommandsListBox@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" void* MS_ABI impl__GetSelected_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__XZ(
    void* pThis) {
    const int index = static_cast<int>(::SendMessage(
        RibbonCommandsListBoxHwnd(pThis), LB_GETCURSEL, 0, 0));
    return index < 0 ? nullptr : RibbonCommandsListBoxItemData(pThis, index);
}

// Symbol: ?MeasureItem@CMFCRibbonCommandsListBox@@MEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__MeasureItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    void* pThis, void* pMeasureItemStruct) {
    if (pThis == nullptr || pMeasureItemStruct == nullptr) {
        return;
    }

    const HWND hwnd = RibbonCommandsListBoxHwnd(pThis);
    HDC hdc = ::GetDC(hwnd);
    if (hdc == nullptr) {
        return;
    }

    HGDIOBJ oldFont = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    TEXTMETRICW metrics{};
    if (oldFont != nullptr && oldFont != HGDI_ERROR && ::GetTextMetricsW(hdc, &metrics)) {
        static_cast<MEASUREITEMSTRUCT*>(pMeasureItemStruct)->itemHeight = metrics.tmHeight + 6;
    }

    if (oldFont != nullptr && oldFont != HGDI_ERROR) {
        ::SelectObject(hdc, oldFont);
    }
    ::ReleaseDC(hwnd, hdc);
}

