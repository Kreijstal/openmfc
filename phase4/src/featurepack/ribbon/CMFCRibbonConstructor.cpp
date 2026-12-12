// CMFCRibbonConstructor: retail mfc140u RVAs 0xf80a0--0xf96c9.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
#include "openmfc/afxribboninfostorage.h"
#include <cstddef>
#include <cstring>
#include <new>

class CMFCRibbonQuickAccessToolBarDefaultState;

extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" void* MS_ABI impl___0CMFCRibbonLaunchButton__QEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCRibbonLinkCtrl__QEAA_IPEB_W0_Z(
    void*,unsigned int,const wchar_t*,const wchar_t*);

extern "C" int MS_ABI impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
    CMFCToolBarImages* source, CMFCToolBarImages* destination);
extern "C" HICON MS_ABI impl__ExtractIconW_CMFCToolBarImages__QEAAPEAUHICON____H_Z(
    CMFCToolBarImages* images, int index);
extern "C" CMFCRibbonCategory* MS_ABI impl__AddCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIIVCSize__1HPEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, unsigned int uiSmallImage, unsigned int uiLargeImage,
    CSize sizeSmall, CSize sizeLarge, int nInsertAt, CRuntimeClass* categoryClass);
extern "C" CMFCRibbonCategory* MS_ABI impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* , const wchar_t* ,
    unsigned int , int , unsigned int ,
    unsigned int , CSize , CSize ,
    CRuntimeClass* );
extern "C" void* MS_ABI impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* , unsigned int ,
    unsigned int , CSize , CSize ,
    CRuntimeClass* );
extern "C" CMFCRibbonPanel* MS_ABI impl__AddPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEB_WPEAUHICON____PEAUCRuntimeClass___Z(CMFCRibbonCategory* pThis,const wchar_t* lpszLabel,HICON hIcon,CRuntimeClass* pClass);
extern "C" void MS_ABI impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonBaseElement* pElem);
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pButton);
extern "C" void MS_ABI impl__AddToTabs_CMFCRibbonBar__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CMFCRibbonBaseElement* pElement);
extern "C" void MS_ABI impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bEnable);
extern "C" void MS_ABI impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
    CMFCRibbonBar* pThis, const CMFCRibbonQuickAccessToolBarDefaultState& );
extern "C" void MS_ABI impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
    void* pThis, void* pButton);
extern "C" void MS_ABI impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(
    void* pThis, const wchar_t* title, int width);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex);
extern "C" void MS_ABI impl__EnableSpinButtons_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nMin, int nMax);
extern "C" void MS_ABI impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, const CString* strText);
extern "C" int MS_ABI impl__FindItem_CMFCRibbonComboBox__QEBAHPEB_W_Z(const CMFCRibbonComboBox* combo, const wchar_t* text);
extern "C" BOOL MS_ABI impl__SelectItem_CMFCRibbonComboBox__QEAAHH_Z(CMFCRibbonComboBox* combo, int index);
extern "C" void MS_ABI impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(CMFCRibbonSlider* pThis, int nPos, int bRedraw);
extern "C" void MS_ABI impl__SetPos_CMFCRibbonProgressBar__QEAAXHH_Z(CMFCRibbonProgressBar* pThis, int nPos, int bRedraw);
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCRibbonColorButton__QEAAXPEB_WKH0HH_Z(
    void* pThis, const wchar_t* label, unsigned long colorAutomatic,
    int enable, const wchar_t* toolTip, int onTop, int drawBorder);
extern "C" void MS_ABI impl__EnableOtherButton_CMFCRibbonColorButton__QEAAXPEB_W0_Z(
    void* pThis, const wchar_t* label, const wchar_t* toolTip);
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(
    void* pThis, long long sizeBox);
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, int nIconsNum);
extern "C" void MS_ABI impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis);
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHHHK_Z(
    void* pThis, int id, const wchar_t* text, int simpleLook, int smallIndex, int largeIndex, COLORREF color);
extern "C" void* MS_ABI impl___0CMFCRibbonMainPanelButton__QEAA_IPEB_WH_Z(void* pThis, int id, const wchar_t* text, int smallIndex);
extern "C" void MS_ABI impl__SetImage_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(
    void* pThis, HBITMAP bitmap);
extern "C" unsigned int impl__m_nNextPanelID_CMFCRibbonPanel__1IA;
extern "C" BOOL impl__m_bDrawUsingFont_CMFCRibbonFontComboBox__2HA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButtonsGroup__SAPEAUCRuntimeClass__XZ();

extern "C" void* MS_ABI impl___0CMFCRibbonConstructor__QEAA_AEBVCMFCRibbonInfo___Z(
    void* pThis, const void* info);
extern "C" void MS_ABI impl___1CMFCRibbonConstructor__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__ConstructBaseElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, void* pBase, const void* pInfo);
extern "C" void MS_ABI impl__ConstructCategory_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonCategory__AEBVXCategory_CMFCRibbonInfo___Z(
    void* pThis, void* pCategory, const void* pInfo);
extern "C" void MS_ABI impl__ConstructCategoryMain_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo);
extern "C" void MS_ABI impl__ConstructElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, void* pElement, const void* pInfo);
extern "C" void MS_ABI impl__ConstructPanel_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonPanel__AEBVXPanel_CMFCRibbonInfo___Z(
    void* pThis, void* pPanel, const void* pInfo);
extern "C" void MS_ABI impl__ConstructQATElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo);
extern "C" void MS_ABI impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(
    void* pThis, void* pBar);
extern "C" void MS_ABI impl__ConstructTabElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo);
extern "C" void* MS_ABI impl__CreateApplicationButton_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonApplicationButton__AEAVCMFCRibbonBar___Z(
    void* pThis, void* pBar);
extern "C" void* MS_ABI impl__CreateCategory_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXCategory_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo);
extern "C" void* MS_ABI impl__CreateCategoryContext_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXContext_CMFCRibbonInfo__AEBVXCategory_5__Z(
    void* pThis, void* pBar, const void* pContext, const void* pCategoryList);
extern "C" void* MS_ABI impl__CreateCategoryMain_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonMainPanel__AEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pCategoryMainInfo);
extern "C" void* MS_ABI impl__CreateElement_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, const void* pInfo);
extern "C" void* MS_ABI impl__CreatePanel_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonPanel__AEAVCMFCRibbonCategory__AEBVXPanel_CMFCRibbonInfo___Z(
    void* pThis, void* pCategory, const void* pInfo);
extern "C" void MS_ABI impl__SetIcon_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonButton__W4RibbonImageType_CMFCRibbonBaseElement__AEBVCMFCToolBarImages__H_Z(
    void* pThis, void* pButton, int imageType, const void* pImages, int largeIcon);
extern "C" void MS_ABI impl__SetID_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXID_CMFCRibbonInfo___Z(
    void* pThis, void* pElement, const void* id);

namespace {
using namespace openmfc::ribbon_info;
using openmfc::ribbon::Call;
struct RibbonConstructorView { void* const* vfptr; const void* info; };
static_assert(offsetof(RibbonConstructorView, info)==8 && sizeof(RibbonConstructorView)==16, "retail constructor 0xf80a0");
struct ProgressInfoView : RI_XElement {
    int width,height,min,max,pos,infinite;
};
static_assert(offsetof(ProgressInfoView,width)==0x50 && offsetof(ProgressInfoView,infinite)==0x64 && sizeof(ProgressInfoView)==0x68,"retail progress info");
struct RibbonInfoView { void* vfptr; CSize imageSize[2]; RI_XRibbonBar bar; };
static_assert(offsetof(RibbonInfoView,bar)==0x18, "retail info ribbon bar");
static_assert(offsetof(RI_XCategory,m_arPanels)==0x390 && offsetof(RI_XCategory,m_arElements)==0x3b8, "retail category arrays");
static_assert(offsetof(RI_XRibbonBar,m_TabElements)+offsetof(RI_XElementGroup,m_arButtons)==0x430, "retail tab elements");
static_assert(sizeof(RI_XElement)==0x50 && sizeof(RI_XElementButton)==0x88, "retail element storage");
const RibbonInfoView& Info(void* p) { return *static_cast<const RibbonInfoView*>(static_cast<RibbonConstructorView*>(p)->info); }
const wchar_t* Text(const CString& s) { return static_cast<const wchar_t*>(s); }
template<class T> const T& Source(const void* p) { return *static_cast<const T*>(p); }
void* Item(const RI_Array& a, INT_PTR i) {
    if(i<0 || i>=a.m_nSize) AfxThrowInvalidArgException();
    return static_cast<void**>(a.m_pData)[i];
}
void CopyImage(const unsigned char* src, CMFCToolBarImages* dst) {
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
        reinterpret_cast<CMFCToolBarImages*>(const_cast<unsigned char*>(src)),dst);
}
bool Kind(void* p, CRuntimeClass* type) {
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<CObject*>(p),type)!=0;
}
void SetEditValue(CMFCRibbonEdit* edit,const CString& value) {
    // SetEditText consumes the by-value CString (retail RVA 0xfb280).
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* text=new(storage) CString(value);
    impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(edit,text);
}
void SetFloatyWidth(CMFCRibbonEdit* edit,int width) {
    if(width>0 && (!edit->m_pWndEdit || !edit->m_pWndEdit->m_hWnd)) edit->m_nWidthFloaty=width;
}
void GalleryFlags(CMFCRibbonGallery* element,const RI_XElementButtonGallery& src) {
    element->m_bIsButtonMode=src.m_bIsButtonMode;
    element->m_bEnableMenuResize=src.m_bEnableMenuResize;
    element->m_bMenuResizeVertical=src.m_bMenuResizeVertical;
}
static void* MS_ABI ConstructorDeletingDtor(void* p,unsigned flags);
// Retail constructor table RVA 0x304100: one deleting destructor, 16 methods.
static void* const constructorVtable[]={
    reinterpret_cast<void*>(&ConstructorDeletingDtor),
    reinterpret_cast<void*>(&impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z),
    reinterpret_cast<void*>(&impl__CreateElement_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CreatePanel_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonPanel__AEAVCMFCRibbonCategory__AEBVXPanel_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CreateCategory_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXCategory_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CreateCategoryContext_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXContext_CMFCRibbonInfo__AEBVXCategory_5__Z),
    reinterpret_cast<void*>(&impl__CreateCategoryMain_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonMainPanel__AEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CreateApplicationButton_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonApplicationButton__AEAVCMFCRibbonBar___Z),
    reinterpret_cast<void*>(&impl__SetID_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXID_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__SetIcon_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonButton__W4RibbonImageType_CMFCRibbonBaseElement__AEBVCMFCToolBarImages__H_Z),
    reinterpret_cast<void*>(&impl__ConstructBaseElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructQATElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructTabElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructPanel_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonPanel__AEBVXPanel_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructCategory_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonCategory__AEBVXCategory_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__ConstructCategoryMain_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z),
};
static void* MS_ABI ConstructorDeletingDtor(void* p,unsigned flags) {
    impl___1CMFCRibbonConstructor__UEAA_XZ(p);
    if(flags&1) ::operator delete(p);
    return p;
}
} // namespace

// Retail mfc140u RVA 0xf80a0.
// Symbol: ??0CMFCRibbonConstructor@@QEAA@AEBVCMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonConstructor__QEAA_AEBVCMFCRibbonInfo___Z(
    void* pThis, const void* info) {
    auto* self=static_cast<RibbonConstructorView*>(pThis);
    self->vfptr=constructorVtable; self->info=info;
    return pThis;
}

// Retail mfc140u RVA 0xf80f0.
// Symbol: ??1CMFCRibbonConstructor@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonConstructor__UEAA_XZ(void* pThis) {
    static_cast<RibbonConstructorView*>(pThis)->vfptr=constructorVtable;
}

// Retail mfc140u RVA 0xf8c50.
// Symbol: ?ConstructBaseElement@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructBaseElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, void* pBase, const void* pInfo) {
    const auto& src=Source<RI_XElement>(pInfo);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pBase);
    Call<void>(element,0x178,Text(src.m_strText));
    Call<void>(element,0x1a0,Text(src.m_strToolTip));
    Call<void>(element,0x1a8,Text(src.m_strDescription));
    Call<void>(element,0x180,Text(src.m_strKeys),Text(src.m_strMenuKeys));
    Call<void>(pThis,0x40,pBase,static_cast<const void*>(&src.m_ID));
    if(!Kind(element,impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ())) return;
    auto* button=static_cast<CMFCRibbonButton*>(element);
    const auto& source=Source<RI_XElementButton>(pInfo);
    if(!button->m_hIconSmall && !button->m_hIcon) {
        button->m_nSmallImageIndex=source.m_nSmallImageIndex;
        button->m_nLargeImageIndex=source.m_nLargeImageIndex;
    }
    button->m_bIsAlwaysLarge=source.m_bIsAlwaysLarge;
    button->m_bIsDefaultCommand=source.m_bIsDefaultCommand;
    const bool gallery=Kind(button,impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ());
    for(int i=0;i<source.m_arSubItems.m_nSize;++i) {
        auto* child=Call<CMFCRibbonBaseElement*>(pThis,0x10,Item(source.m_arSubItems,i));
        if(!child) continue;
        if(gallery) {
            child->m_bIsOnPaletteTop=source.m_bIsOnPaletteTop;
            // Retail calls the base-button insertion helper even for a gallery.
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(button,child,-1);
        } else {
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(button,child,-1);
            if(child->m_nID-0xe130u<=15) button->m_bIsWindowsMenu=TRUE;
        }
    }
}

// Retail mfc140u RVA 0xf8610.
// Symbol: ?ConstructCategory@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonCategory@@AEBVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructCategory_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonCategory__AEBVXCategory_CMFCRibbonInfo___Z(
    void* pThis, void* pCategory, const void* pInfo) {
    auto* category=static_cast<CMFCRibbonCategory*>(pCategory);
    const auto& src=Source<RI_XCategory>(pInfo);
    CopyImage(src.m_SmallImages.m_Image,&category->m_SmallImages);
    CopyImage(src.m_LargeImages.m_Image,&category->m_LargeImages);
    if(!Text(src.m_strKeys)) AfxThrowInvalidArgException();
    Call<void>(category->m_Tab,0x180,Text(src.m_strKeys),static_cast<const wchar_t*>(nullptr));
    for(int i=0;i<src.m_arPanels.m_nSize;++i) {
        void* source=Item(src.m_arPanels,i);
        void* panel=Call<void*>(pThis,0x18,pCategory,source);
        if(panel) Call<void>(pThis,0x70,panel,source);
    }
    for(int i=0;i<src.m_arElements.m_nSize;++i) {
        auto* element=Call<CMFCRibbonBaseElement*>(pThis,0x10,Item(src.m_arElements,i));
        if(element) impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(category,element);
    }
}

// Retail mfc140u RVA 0xf8500.
// Symbol: ?ConstructCategoryMain@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructCategoryMain_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo) {
    const auto& src=Source<RI_XCategoryMain>(pInfo);
    auto* bar=static_cast<CMFCRibbonBar*>(pBar);
    void* panel=Call<void*>(pThis,0x30,pBar,pInfo);
    CopyImage(src.m_SmallImages.m_Image,&bar->m_pMainCategory->m_SmallImages);
    CopyImage(src.m_LargeImages.m_Image,&bar->m_pMainCategory->m_LargeImages);
    for(int i=0;i<src.m_arElements.m_nSize;++i) {
        auto* source=static_cast<RI_XElement*>(Item(src.m_arElements,i));
        void* element=Call<void*>(pThis,0x10,source);
        if(!element) continue;
        if(source->m_ElementType==7)
            impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(panel,element);
        else Call<void>(panel,0x1a8,element);
    }
    if(src.m_bRecentListEnable)
        impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(panel,Text(src.m_strRecentListLabel),src.m_nRecentListWidth);
}

// Retail mfc140u RVA 0xf8a60.
// Symbol: ?ConstructElement@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, void* pElement, const void* pInfo) {
    const auto& src=Source<RI_XElement>(pInfo);
    if(src.m_ElementType==6 && Kind(pElement,impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ())) {
        Call<void>(pThis,0x50,pElement,pInfo);
        CopyImage(Source<RI_XElementButtonApplication>(pInfo).m_Image.m_Image,
                  &static_cast<CMFCRibbonApplicationButton*>(pElement)->m_Image);
    } else if(src.m_ElementType==8 && Kind(pElement,impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ())) {
        Call<void>(pThis,0x50,pElement,pInfo);
    } else if(src.m_ElementType==16 && Kind(pElement,impl__GetThisClass_CMFCRibbonButtonsGroup__SAPEAUCRuntimeClass__XZ())) {
        const auto& group=Source<RI_XElementGroup>(pInfo);
        auto* target=static_cast<CMFCRibbonButtonsGroup*>(pElement);
        CopyImage(group.m_Images.m_Image,&target->m_Images);
        for(int i=0;i<group.m_arButtons.m_nSize;++i) {
            auto* element=Call<CMFCRibbonBaseElement*>(pThis,0x10,Item(group.m_arButtons,i));
            if(element) impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(target,element);
        }
    }
}

// Retail mfc140u RVA 0xf8750.
// Symbol: ?ConstructPanel@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonPanel@@AEBVXPanel@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructPanel_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonPanel__AEBVXPanel_CMFCRibbonInfo___Z(
    void* pThis, void* pPanel, const void* pInfo) {
    auto* panel=static_cast<CMFCRibbonPanel*>(pPanel);
    const auto& src=Source<RI_XPanel>(pInfo);
    Call<void>(panel->m_btnDefault,0x180,Text(src.m_strKeys),static_cast<const wchar_t*>(nullptr));
    panel->m_bJustifyColumns=src.m_bJustifyColumns;
    panel->m_bCenterColumnVert=src.m_bCenterColumnVert;
    Call<void>(pThis,0x58,static_cast<void*>(panel->m_btnLaunch),static_cast<const void*>(&src.m_btnLaunch));
    for(int i=0;i<src.m_arElements.m_nSize;++i) {
        void* element=Call<void*>(pThis,0x10,Item(src.m_arElements,i));
        if(!element) continue;
        if(Kind(element,impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ())) {
            Call<void>(panel,0x1b0);
            Call<void*>(element,8,1u);
        } else Call<void>(panel,0x1a8,element);
    }
}

// Retail mfc140u RVA 0xf8880.
// Symbol: ?ConstructQATElements@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructQATElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo) {
    (void)pThis;
    const auto& src=Source<RI_XRibbonBar>(pInfo);
    struct DefaultState { CArray<UINT,UINT> commands; CArray<BOOL,BOOL> visible; } state;
    static_assert(sizeof(DefaultState)==0x50, "retail QAT default state");
    const int count=static_cast<int>(src.m_QAT.m_arItems.m_nSize);
    for(int i=0;i<count;++i) {
        if(i>=src.m_QAT.m_arItems.m_nSize) AfxThrowInvalidArgException();
        const auto& item=static_cast<const RI_XQATItem*>(src.m_QAT.m_arItems.m_pData)[i];
        state.commands.Add(item.m_ID.m_Value); state.visible.Add(item.m_bVisible);
    }
    auto* bar=static_cast<CMFCRibbonBar*>(pBar);
    impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
        bar,*reinterpret_cast<const CMFCRibbonQuickAccessToolBarDefaultState*>(&state));
    bar->m_bQuickAccessToolbarOnTop=src.m_QAT.m_bOnTop;
}

// Retail mfc140u RVA 0xf82d0.
// Symbol: ?ConstructRibbonBar@CMFCRibbonConstructor@@UEBAXAEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(
    void* pThis, void* pBar) {
    auto* bar=static_cast<CMFCRibbonBar*>(pBar);
    const auto& src=Info(pThis).bar;
    impl__m_nNextPanelID_CMFCRibbonPanel__1IA=static_cast<unsigned>(-10);
    bar->m_bToolTip=src.m_bToolTip; bar->m_bToolTipDescr=src.m_bToolTipDescr;
    bar->m_bKeyTips=src.m_bKeyTips;
    impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(bar,src.m_bPrintPreview);
    impl__m_bDrawUsingFont_CMFCRibbonFontComboBox__2HA=src.m_bDrawUsingFont;
    if(src.m_btnMain) {
        void* button=bar->m_pMainButton;
        if(!button) button=Call<void*>(pThis,0x38,pBar);
        if(button) Call<void>(pThis,0x58,button,src.m_btnMain);
    }
    if(src.m_MainCategory) Call<void>(pThis,0x80,pBar,src.m_MainCategory);
    Call<void>(pThis,0x68,pBar,static_cast<const void*>(&src));
    for(int i=0;i<src.m_arCategories.m_nSize;++i) {
        void* source=Item(src.m_arCategories,i);
        void* category=Call<void*>(pThis,0x20,pBar,source);
        if(category) Call<void>(pThis,0x78,category,source);
    }
    for(int i=0;i<src.m_arContexts.m_nSize;++i) {
        auto* context=static_cast<RI_XContext*>(Item(src.m_arContexts,i));
        for(int j=0;j<context->m_arCategories.m_nSize;++j) {
            void* source=Item(context->m_arCategories,j);
            void* category=Call<void*>(pThis,0x28,pBar,context,source);
            if(category) Call<void>(pThis,0x78,category,source);
        }
    }
    Call<void>(pThis,0x60,pBar,static_cast<const void*>(&src));
}

// Retail mfc140u RVA 0xf8990.
// Symbol: ?ConstructTabElements@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructTabElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo) {
    const auto& src=Source<RI_XRibbonBar>(pInfo);
    for(int i=0;i<src.m_TabElements.m_arButtons.m_nSize;++i) {
        auto* element=Call<CMFCRibbonBaseElement*>(pThis,0x10,Item(src.m_TabElements.m_arButtons,i));
        if(!element) continue;
        if(Kind(element,impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ()) &&
           static_cast<CMFCRibbonButton*>(element)->m_nSmallImageIndex!=-1)
            Call<void>(pThis,0x48,element,0,static_cast<const void*>(Info(pThis).bar.m_Images.m_Image),FALSE);
        impl__AddToTabs_CMFCRibbonBar__QEAAXPEAVCMFCRibbonBaseElement___Z(static_cast<CMFCRibbonBar*>(pBar),element);
    }
}

// Retail mfc140u RVA 0xf8230.
// Symbol: ?CreateApplicationButton@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonApplicationButton@@AEAVCMFCRibbonBar@@@Z
extern "C" void* MS_ABI impl__CreateApplicationButton_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonApplicationButton__AEAVCMFCRibbonBar___Z(
    void* pThis, void* pBar) {
    (void)pThis;
    auto* bar=static_cast<CMFCRibbonBar*>(pBar);
    bar->m_bAutoDestroyMainButton=TRUE;
    auto* button=new CMFCRibbonApplicationButton();
    bar->m_pMainButton=button;
    if(button) button->m_pRibbonBar=bar;
    bar->m_sizeMainButton=CSize(button?45:0,button?45:0);
    return button;
}

// Retail mfc140u RVA 0xf8150.
// Symbol: ?CreateCategory@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonCategory@@AEAVCMFCRibbonBar@@AEBVXCategory@CMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl__CreateCategory_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXCategory_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pInfo) {
    const auto& src=Source<RI_XCategory>(pInfo);
    const auto& info=Info(pThis);
    return impl__AddCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIIVCSize__1HPEAUCRuntimeClass___Z(
        static_cast<CMFCRibbonBar*>(pBar),Text(src.m_strName),0,0,info.imageSize[0],info.imageSize[1],-1,nullptr);
}

// Retail mfc140u RVA 0xf81a0.
// Symbol: ?CreateCategoryContext@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonCategory@@AEAVCMFCRibbonBar@@AEBVXContext@CMFCRibbonInfo@@AEBVXCategory@5@@Z
extern "C" void* MS_ABI impl__CreateCategoryContext_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXContext_CMFCRibbonInfo__AEBVXCategory_5__Z(
    void* pThis, void* pBar, const void* pContext, const void* pCategoryList) {
    const auto& context=Source<RI_XContext>(pContext);
    const auto& category=Source<RI_XCategory>(pCategoryList);
    const auto& info=Info(pThis);
    return impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
        static_cast<CMFCRibbonBar*>(pBar),Text(category.m_strName),Text(context.m_strText),context.m_ID.m_Value,context.m_Color,
        0,0,info.imageSize[0],info.imageSize[1],nullptr);
}

// Retail mfc140u RVA 0xf81f0.
// Symbol: ?CreateCategoryMain@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonMainPanel@@AEAVCMFCRibbonBar@@AEBVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl__CreateCategoryMain_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonMainPanel__AEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, void* pBar, const void* pCategoryMainInfo) {
    const auto& src=Source<RI_XCategoryMain>(pCategoryMainInfo);
    const auto& info=Info(pThis);
    return impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
        static_cast<CMFCRibbonBar*>(pBar),Text(src.m_strName),0,0,info.imageSize[0],info.imageSize[1],nullptr);
}

// Retail mfc140u RVA 0xf8e30.
// Symbol: ?CreateElement@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl__CreateElement_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    void* pThis, const void* pInfo) {
    const auto& src=Source<RI_XElement>(pInfo);
    const auto& button=Source<RI_XElementButton>(pInfo);
    CMFCRibbonBaseElement* element=nullptr;
    switch(src.m_ElementType) {
    case 6: {
        auto* app=new CMFCRibbonApplicationButton();
        HBITMAP bitmap;
        std::memcpy(&bitmap,Source<RI_XElementButtonApplication>(pInfo).m_Image.m_Image+0xa0,sizeof(bitmap));
        impl__SetImage_CMFCRibbonApplicationButton__QEAAXPEAUHBITMAP_____Z(app,bitmap);
        element=app;
        Call<void>(pThis,0x58,element,pInfo);
        break;
    }
    case 8:
        element=static_cast<CMFCRibbonBaseElement*>(impl___0CMFCRibbonLaunchButton__QEAA_XZ(::operator new(0x278)));
        Call<void>(pThis,0x58,element,pInfo);
        break;
    case 16:
        element=new CMFCRibbonButtonsGroup();
        Call<void>(pThis,0x58,element,pInfo);
        break;
    case 9:
        element=new CMFCRibbonLabel(Text(src.m_strText),src.m_bIsAlwaysLarge);
        Call<void>(pThis,0x40,element,static_cast<const void*>(&src.m_ID));
        break;
    case 11:
    case 12: {
        const auto& source=Source<RI_XElementComboBox>(pInfo);
        CMFCRibbonComboBox* combo;
        if(src.m_ElementType==12) {
            const auto& font=Source<RI_XElementFontComboBox>(pInfo);
            combo=new CMFCRibbonFontComboBox(src.m_ID.m_Value,font.m_nFontType,font.m_nCharSet,font.m_nPitchAndFamily,source.m_nWidth);
        } else {
            combo=new CMFCRibbonComboBox(src.m_ID.m_Value,source.m_bHasEditBox,source.m_nWidth,Text(src.m_strText),button.m_nSmallImageIndex);
        }
        element=combo;
        Call<void>(pThis,0x50,element,pInfo);
        SetFloatyWidth(combo,source.m_nWidthFloaty);
        if(src.m_ElementType==12) combo->m_bHasEditBox=source.m_bHasEditBox;
        combo->m_bResizeDropDownList=source.m_bResizeDropDownList;
        if(src.m_ElementType==11) {
            for(int i=0;i<source.m_arItems.m_nSize;++i) {
                if(i>=source.m_arItems.m_nSize) AfxThrowInvalidArgException();
                const auto& text=static_cast<const CString*>(source.m_arItems.m_pData)[i];
                Call<INT_PTR>(combo,0x548,Text(text),DWORD_PTR(0));
            }
        }
        const BOOL saved=combo->m_bDontNotify;
        combo->m_bDontNotify=TRUE;
        if(!source.m_strValue.IsEmpty()) {
            const int index=impl__FindItem_CMFCRibbonComboBox__QEBAHPEB_W_Z(combo,Text(source.m_strValue));
            if((index<0 || !impl__SelectItem_CMFCRibbonComboBox__QEAAHH_Z(combo,index)) && source.m_bHasEditBox)
                SetEditValue(combo,source.m_strValue);
        }
        combo->m_bDontNotify=saved;
        break;
    }
    case 10: {
        const auto& source=Source<RI_XElementEdit>(pInfo);
        auto* edit=new CMFCRibbonEdit(src.m_ID.m_Value,source.m_nWidth,Text(src.m_strText),button.m_nSmallImageIndex);
        element=edit;
        Call<void>(pThis,0x50,element,pInfo);
        SetFloatyWidth(edit,source.m_nWidthFloaty);
        if(source.m_bHasSpinButtons) impl__EnableSpinButtons_CMFCRibbonEdit__QEAAXHH_Z(edit,source.m_nMin,source.m_nMax);
        const BOOL saved=edit->m_bDontNotify;
        edit->m_bDontNotify=TRUE;
        SetEditValue(edit,source.m_strValue);
        edit->m_bDontNotify=saved;
        break;
    }
    case 3: {
        auto* undo=new CMFCRibbonUndoButton(src.m_ID.m_Value,Text(src.m_strText),button.m_nSmallImageIndex,button.m_nLargeImageIndex);
        element=undo;
        Call<void>(pThis,0x50,element,pInfo);
        GalleryFlags(undo,Source<RI_XElementButtonGallery>(pInfo));
        break;
    }
    case 2: {
        const auto& source=Source<RI_XElementButtonColor>(pInfo);
        auto* color=static_cast<CMFCRibbonColorButton*>(impl___0CMFCRibbonColorButton__QEAA_IPEB_WHHHK_Z(
            ::operator new(sizeof(CMFCRibbonColorButton)),src.m_ID.m_Value,Text(src.m_strText),source.m_bSimpleButtonLook,
            button.m_nSmallImageIndex,button.m_nLargeImageIndex,source.m_clrColor));
        element=color;
        Call<void>(pThis,0x50,element,pInfo);
        impl__EnableAutomaticButton_CMFCRibbonColorButton__QEAAXPEB_WKH0HH_Z(color,
            source.m_strAutomaticBtnLabel.IsEmpty()?nullptr:Text(source.m_strAutomaticBtnLabel),source.m_clrAutomaticBtnColor,
            !source.m_strAutomaticBtnLabel.IsEmpty(),Text(source.m_strAutomaticBtnToolTip),source.m_bAutomaticBtnOnTop,source.m_bAutomaticBtnBorder);
        impl__EnableOtherButton_CMFCRibbonColorButton__QEAAXPEB_W0_Z(color,
            source.m_strOtherBtnLabel.IsEmpty()?nullptr:Text(source.m_strOtherBtnLabel),Text(source.m_strOtherBtnToolTip));
        long long size;
        std::memcpy(&size,&source.m_sizeIcon_cx,sizeof(size));
        impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(color,size);
        GalleryFlags(color,source);
        color->m_nIconsInRow=source.m_nIconsInRow;
        if(source.m_arGroups.m_nSize==0 && !source.m_bIsButtonMode) {
            impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(color,L"",static_cast<int>(color->m_Colors.GetSize()));
            color->m_bHasGroups=TRUE;
        }
        break;
    }
    case 4: {
        const auto& source=Source<RI_XElementButtonGallery>(pInfo);
        auto* gallery=new CMFCRibbonGallery(src.m_ID.m_Value,Text(src.m_strText),button.m_nSmallImageIndex,button.m_nLargeImageIndex,UINT(0),0);
        element=gallery;
        Call<void>(pThis,0x50,element,pInfo);
        GalleryFlags(gallery,source);
        gallery->m_nIconsInRow=source.m_nIconsInRow;
        Call<void>(gallery,0x510);
        CopyImage(source.m_Images.m_Image,&gallery->m_imagesPalette);
        gallery->m_nIcons=gallery->m_imagesPalette.GetCount();
        impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(gallery);
        break;
    }
    case 5: {
        element=static_cast<CMFCRibbonBaseElement*>(impl___0CMFCRibbonLinkCtrl__QEAA_IPEB_W0_Z(
            ::operator new(sizeof(CMFCRibbonLinkCtrl)),src.m_ID.m_Value,Text(src.m_strText),
            Text(Source<RI_XElementButtonLinkCtrl>(pInfo).m_strLink)));
        Call<void>(pThis,0x50,element,pInfo);
        break;
    }
    case 1:
        element=new CMFCRibbonCheckBox(src.m_ID.m_Value,Text(src.m_strText));
        Call<void>(pThis,0x50,element,pInfo);
        break;
    case 7:
        element=static_cast<CMFCRibbonBaseElement*>(impl___0CMFCRibbonMainPanelButton__QEAA_IPEB_WH_Z(
            ::operator new(sizeof(CMFCRibbonButton)),src.m_ID.m_Value,Text(src.m_strText),button.m_nSmallImageIndex));
        Call<void>(pThis,0x50,element,pInfo);
        break;
    case 0:
        element=new CMFCRibbonButton(src.m_ID.m_Value,Text(src.m_strText),button.m_nSmallImageIndex,button.m_nLargeImageIndex,button.m_bIsAlwaysShowDescription);
        Call<void>(pThis,0x50,element,pInfo);
        break;
    case 13: {
        const auto& source=Source<RI_XElementSlider>(pInfo);
        auto* slider=new CMFCRibbonSlider(src.m_ID.m_Value,source.m_nWidth);
        element=slider;
        Call<void>(pThis,0x50,element,pInfo);
        slider->m_bZoomButtons=source.m_bZoomButtons;
        slider->m_nMin=source.m_nMin; slider->m_nMax=source.m_nMax;
        impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(slider,source.m_nPos,FALSE);
        break;
    }
    case 14: {
        const auto& source=Source<ProgressInfoView>(pInfo);
        auto* progress=new CMFCRibbonProgressBar(src.m_ID.m_Value,source.width,source.height);
        element=progress;
        Call<void>(pThis,0x50,element,pInfo);
        progress->m_nMin=source.min; progress->m_nMax=source.max;
        impl__SetPos_CMFCRibbonProgressBar__QEAAXHH_Z(progress,source.pos,FALSE);
        progress->m_bInfiniteMode=source.infinite;
        break;
    }
    case 15:
        // Retail returns immediately: separators receive no base metadata.
        element=new CMFCRibbonSeparator(Source<RI_XElementSeparator>(pInfo).m_bIsHoriz);
        break;
    }
    return element;
}

// Retail mfc140u RVA 0xf8100.
// Symbol: ?CreatePanel@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonPanel@@AEAVCMFCRibbonCategory@@AEBVXPanel@CMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl__CreatePanel_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonPanel__AEAVCMFCRibbonCategory__AEBVXPanel_CMFCRibbonInfo___Z(
    void* pThis, void* pCategory, const void* pInfo) {
    const auto& src=Source<RI_XPanel>(pInfo);
    HICON icon=nullptr;
    if(src.m_nImageIndex!=-1)
        icon=impl__ExtractIconW_CMFCToolBarImages__QEAAPEAUHICON____H_Z(
            reinterpret_cast<CMFCToolBarImages*>(const_cast<unsigned char*>(Info(pThis).bar.m_Images.m_Image)),src.m_nImageIndex);
    return impl__AddPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEB_WPEAUHICON____PEAUCRuntimeClass___Z(
        static_cast<CMFCRibbonCategory*>(pCategory),Text(src.m_strName),icon,nullptr);
}

// Retail mfc140u RVA 0xf8ba0.
// Symbol: ?SetIcon@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonButton@@W4RibbonImageType@CMFCRibbonBaseElement@@AEBVCMFCToolBarImages@@H@Z
extern "C" void MS_ABI impl__SetIcon_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonButton__W4RibbonImageType_CMFCRibbonBaseElement__AEBVCMFCToolBarImages__H_Z(
    void* pThis, void* pButton, int imageType, const void* pImages, int largeIcon) {
    (void)pThis;
    auto* button=static_cast<CMFCRibbonButton*>(pButton);
    HICON& icon=imageType?button->m_hIconSmall:button->m_hIcon;
    if(icon && button->m_bAutoDestroyIcon) { ::DestroyIcon(icon); icon=nullptr; }
    // The final BOOL selects the source image index; it is not an index itself.
    icon=impl__ExtractIconW_CMFCToolBarImages__QEAAPEAUHICON____H_Z(
        const_cast<CMFCToolBarImages*>(static_cast<const CMFCToolBarImages*>(pImages)),
        largeIcon?button->m_nLargeImageIndex:button->m_nSmallImageIndex);
    button->m_bAutoDestroyIcon=TRUE; button->m_bAlphaBlendIcon=TRUE;
    if(largeIcon) button->m_nLargeImageIndex=-1; else button->m_nSmallImageIndex=-1;
}

// Retail mfc140u RVA 0xf8b80.
// Symbol: ?SetID@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXID@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__SetID_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXID_CMFCRibbonInfo___Z(
    void* pThis, void* pElement, const void* id) {
    (void)pThis;
    Call<void>(pElement,0x170,Source<RI_XID>(id).m_Value);
}
