// CMFCRibbonCollector -- retail mfc140u RVAs 0xf1550--0xf3280.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonCollectorSupport.h"
#include "detail/RibbonElementSideState.h"

extern "C" void* MS_ABI impl__CreateFromType_XBase_CMFCRibbonInfo__SAPEAV12_W4XElementType_2__Z(int);
extern "C" long long MS_ABI impl__AddItem_XQAT_CMFCRibbonInfo__QEAA_JAEBVXQATItem_12__Z(void*, const void*);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCToolBarImages__UEAA_XZ(void*);
extern "C" int MS_ABI impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(CMFCToolBarImages*, CMFCToolBarImages*);
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHAEBV1_H_Z(CMFCToolBarImages*, const CMFCToolBarImages*, int);
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(CMFCToolBarImages*, HBITMAP, int);
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages*);
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(const CSize*,void**);
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____PEAU2_K_Z(HBITMAP,COLORREF);
extern "C" const wchar_t* MS_ABI impl__GetItem_CMFCRibbonComboBox__QEBAPEB_WH_Z(const CMFCRibbonComboBox*,int);
extern "C" CMFCRibbonContextCaption* MS_ABI impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(const CMFCRibbonBar*,unsigned);

extern "C" void* MS_ABI impl___0CMFCRibbonCollector__QEAA_AEAVCMFCRibbonInfo__K_Z(
    void* pThis, void* pInfo, std::uint32_t flags);
extern "C" void MS_ABI impl___1CMFCRibbonCollector__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__CollectBaseElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo__H_Z(
    void* pThis, const void* pBase, void* pElement, int index);
extern "C" void MS_ABI impl__CollectCategory_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    void* pThis, const void* pCategory, void* pInfo);
extern "C" void MS_ABI impl__CollectCategoryMain_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pCategoryMain);
extern "C" void* MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAPEAVXElement_CMFCRibbonInfo__AEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pBase);
extern "C" void MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pInfo);
extern "C" void MS_ABI impl__CollectImageInfo_CMFCRibbonCollector__MEAAXAEAVCMFCToolBarImages__AEAVXImage_CMFCRibbonInfo__H_Z(
    void* pThis, void* pImages, void* pInfo, int bCollectID);
extern "C" void MS_ABI impl__CollectPanel_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonPanel__AEAVXPanel_CMFCRibbonInfo___Z(
    void* pThis, const void* pPanel, void* pInfo);
extern "C" void MS_ABI impl__CollectQATElements_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pInfo);
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pInfo);
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__UEAAXAEBVCMFCRibbonBar___Z(void* pThis, const void* pBar);
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    void* pThis, const void* pCategory, void* pXCategory);
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXImage_CMFCRibbonInfo__1_Z(
    void* pThis, const void* pCategory, void* pSmall, void* pLarge);
extern "C" void MS_ABI impl__GetElementImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXImage_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pImage);
extern "C" void MS_ABI impl__GetID_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXID_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pID);
extern "C" void MS_ABI impl__GetRibbonBarImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pImage);

namespace {
using namespace openmfc::ribbon_info;
using openmfc::ribbon::Slot;
using openmfc::ribbon_side::IsKindOf;
using Collector = openmfc::ribbon_collector::Collector;
using ImageAccess = openmfc::ribbon_collector::ImageAccess;
ImageAccess& ImageState(CMFCToolBarImages& image) { return static_cast<ImageAccess&>(image); }
using XProgress = openmfc::ribbon_collector::XProgress;
template<class R=void,class... A> R Invoke(const void* obj,size_t slot,A... args) {
    using Fn=R (MS_ABI*)(const void*,A...);
    return Slot<Fn>(obj,slot)(obj,args...);
}
Collector& State(void* p) { return *static_cast<Collector*>(p); }
unsigned Flags(void* p) { return State(p).flags; }
CMFCRibbonInfo& Info(void* p) { return *State(p).info; }
ImageAccess& Images(RI_XImage& p) { return *reinterpret_cast<ImageAccess*>(p.m_Image); }
template<class T> T* NewNode(int type) {
    return static_cast<T*>(impl__CreateFromType_XBase_CMFCRibbonInfo__SAPEAV12_W4XElementType_2__Z(type));
}
// RI_Array and the native CArray have the same storage and CRT allocation.
// Use CArray's growth, element construction and bounds checks.
template<class T> void Append(RI_Array& array,T value) {
    reinterpret_cast<CArray<T,const T&>*>(&array)->Add(value);
}
template<class T> T* At(RI_Array& array,INT_PTR index) {
    return static_cast<T*>(reinterpret_cast<CArray<void*,void*>*>(&array)->GetAt(index));
}
struct DescriptionTemporary {
    alignas(CString) unsigned char storage[sizeof(CString)];
    CString* result;
    explicit DescriptionTemporary(const void* base) : result(Invoke<CString*>(base,0x198,static_cast<void*>(storage))) {}
    ~DescriptionTemporary() { reinterpret_cast<CString*>(storage)->~CString(); }
};
struct ImageTemporary {
    alignas(CMFCToolBarImages) unsigned char storage[sizeof(CMFCToolBarImages)];
    ImageTemporary() { impl___0CMFCToolBarImages__QEAA_XZ(storage); }
    ~ImageTemporary() { impl___1CMFCToolBarImages__UEAA_XZ(storage); }
    ImageAccess& get() { return *reinterpret_cast<ImageAccess*>(storage); }
};
// RVA 0xf11a8: the two temporary compatible DCs used by 0xf1298.
struct IconSurface {
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ old;
    explicit IconSurface(const CSize& size) {
        HDC screen=::GetDC(nullptr);
        dc=::CreateCompatibleDC(screen);
        ::ReleaseDC(nullptr,screen);
        bitmap=impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(&size,nullptr);
        old=::SelectObject(dc,bitmap);
    }
    ~IconSurface() {
        ::SelectObject(dc,old);
        ::DeleteObject(bitmap);
        ::DeleteDC(dc);
    }
};
// RVA 0xf1298: preserve icon alpha, synthesizing it from DI_MASK for old icons.
bool AddIconBitmap(CMFCToolBarImages& images,HICON icon) {
    if(!icon) return false;
    ICONINFO ii{};
    ::GetIconInfo(icon,&ii);
    BITMAP bm{};
    if(!::GetObjectW(ii.hbmColor,sizeof(bm),&bm)) return false;
    CSize size(bm.bmWidth,bm.bmHeight);
    IconSurface color(size);
    ::DrawIconEx(color.dc,0,0,icon,size.cx,size.cy,0,nullptr,DI_NORMAL);
    ::GetObjectW(color.bitmap,sizeof(bm),&bm);
    auto* bits=static_cast<unsigned char*>(bm.bmBits);
    const int pixels=size.cx*size.cy;
    bool alpha=false;
    if(bits) for(int i=0;i<pixels;++i) if(bits[4*i+3]) { alpha=true;break; }
    if(!alpha) {
        IconSurface mask(size);
        ::DrawIconEx(mask.dc,0,0,icon,size.cx,size.cy,0,nullptr,DI_MASK);
        BITMAP mb{};
        ::GetObjectW(mask.bitmap,sizeof(mb),&mb);
        auto* maskBits=static_cast<unsigned char*>(mb.bmBits);
        if(!bits || !maskBits) return false;
        for(int i=0;i<pixels;++i) bits[4*i+3]=static_cast<unsigned char>(~maskBits[4*i+2]);
    }
    HBITMAP copy=impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____PEAU2_K_Z(color.bitmap,COLORREF(-1));
    if(!copy) return false;
    bool result=impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(&images,copy,FALSE)!=-1;
    ::DeleteObject(copy);
    // Retail leaves the ICONINFO bitmaps alone; only its drawing surfaces and copy are released.
    return result;
}
void* MS_ABI DeleteCollector(void* obj,unsigned flags) {
    impl___1CMFCRibbonCollector__UEAA_XZ(obj);
    if(flags&1) impl___3_YAXPEAX_Z(obj);
    return obj;
}
// Retail table 0x302628: same slots as afxribboncollector.h.
void* const CollectorTable[]={
    reinterpret_cast<void*>(&DeleteCollector),
    reinterpret_cast<void*>(&impl__CollectRibbonBar_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectRibbonBar_CMFCRibbonCollector__UEAAXAEBVCMFCRibbonBar___Z),
    reinterpret_cast<void*>(&impl__CollectElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectElement_CMFCRibbonCollector__MEAAPEAVXElement_CMFCRibbonInfo__AEBVCMFCRibbonBaseElement___Z),
    reinterpret_cast<void*>(&impl__GetID_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXID_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__GetRibbonBarImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXImage_CMFCRibbonInfo__1_Z),
    reinterpret_cast<void*>(&impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__GetElementImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXImage_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectBaseElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo__H_Z),
    reinterpret_cast<void*>(&impl__CollectQATElements_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectPanel_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonPanel__AEAVXPanel_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectCategory_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectCategoryMain_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXCategoryMain_CMFCRibbonInfo___Z),
    reinterpret_cast<void*>(&impl__CollectImageInfo_CMFCRibbonCollector__MEAAXAEAVCMFCToolBarImages__AEAVXImage_CMFCRibbonInfo__H_Z),
};
void InstallTable(void* p) { State(p).vfptr=const_cast<void**>(CollectorTable); }
}

// Symbol: ??0CMFCRibbonCollector@@QEAA@AEAVCMFCRibbonInfo@@K@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCollector__QEAA_AEAVCMFCRibbonInfo__K_Z(
    void* pThis, void* pInfo, std::uint32_t flags) {
    // RVA 0xf1550.
    InstallTable(pThis);
    State(pThis).info=static_cast<CMFCRibbonInfo*>(pInfo);
    State(pThis).flags=flags;
    return pThis;
}

// Symbol: ??1CMFCRibbonCollector@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCollector__UEAA_XZ(void* pThis) {
    // RVA 0xf15a0: restore this class's table; m_Info is a non-owning reference.
    InstallTable(pThis);
}

// Symbol: ?CollectBaseElement@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXElement@CMFCRibbonInfo@@H@Z
extern "C" void MS_ABI impl__CollectBaseElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo__H_Z(
    void* pThis, const void* pBase, void* pElement, int index) {
    // RVA 0xf2900. The fourth argument controls recursive button subitems.
    const auto& base=*static_cast<const CMFCRibbonBaseElement*>(pBase);
    auto& out=*static_cast<RI_XElement*>(pElement);
    out.m_strText=static_cast<const wchar_t*>(base.m_strText);
    if(Flags(pThis)&1) Invoke(pBase,0x368);
    out.m_strToolTip=base.m_strToolTip;
    {
        DescriptionTemporary description(pBase);
        out.m_strDescription=*description.result;
    }
    out.m_strKeys=static_cast<const wchar_t*>(base.m_strKeys);
    out.m_strMenuKeys=static_cast<const wchar_t*>(base.m_strMenuKeys);
    Invoke(pThis,0x28,pBase,&out.m_ID);
    if(IsKindOf(pBase,"CMFCRibbonButton")) {
        const auto& button=*static_cast<const CMFCRibbonButton*>(pBase);
        auto& dst=*static_cast<RI_XElementButton*>(pElement);
        dst.m_nSmallImageIndex=button.m_nSmallImageIndex;
        dst.m_nLargeImageIndex=button.m_nLargeImageIndex;
        dst.m_bIsAlwaysLarge=Invoke<int>(pBase,0x1e0);
        dst.m_bIsDefaultCommand=button.m_bIsDefaultCommand;
        if(index) {
            const int count=static_cast<int>(button.m_arSubItems.GetSize());
            for(int i=0;i<count;++i) {
                auto* child=button.m_arSubItems[i];
                auto* node=Invoke<RI_XElement*>(pThis,0x20,child);
                if(node) {
                    node->m_bIsOnPaletteTop=child->m_bIsOnPaletteTop;
                    Append(dst.m_arSubItems,node);
                }
            }
        }
    }
}

// Symbol: ?CollectCategory@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectCategory_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    void* pThis, const void* pCategory, void* pInfo) {
    // RVA 0xf1be0.
    const auto& src=*static_cast<const CMFCRibbonCategory*>(pCategory);
    auto& dst=*static_cast<RI_XCategory*>(pInfo);
    dst.m_strName=static_cast<const wchar_t*>(src.m_strName);
    dst.m_strKeys=static_cast<const wchar_t*>(reinterpret_cast<const CMFCRibbonBaseElement*>(src.m_Tab)->m_strKeys);
    const int count=static_cast<int>(src.m_arPanels.GetSize());
    for(int i=0;i<count;++i) {
        auto* node=NewNode<RI_XPanel>(17);
        Invoke(pThis,0x60,src.m_arPanels[i],node);
        Append(dst.m_arPanels,node);
    }
    if(Flags(pThis)&8) for(int i=0;i<src.m_arElements.GetSize();++i) {
        auto* element=src.m_arElements[i];
        if(IsKindOf(element,"CMFCRibbonDefaultPanelButton")) continue;
        if(auto* node=Invoke<RI_XElement*>(pThis,0x20,element)) Append(dst.m_arElements,node);
    }
    Invoke(pThis,0x40,pCategory,&dst);
}

// Symbol: ?CollectCategoryMain@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectCategoryMain_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXCategoryMain_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pCategoryMain) {
    // RVA 0xf1a10.
    const auto& bar=*static_cast<const CMFCRibbonBar*>(pBar);
    auto& dst=*static_cast<RI_XCategoryMain*>(pCategoryMain);
    auto* category=bar.m_pMainCategory;
    if(!category) return;
    dst.m_strName=static_cast<const wchar_t*>(category->m_strName);
    if(category->m_arPanels.GetSize()>0) {
        auto* panel=category->m_arPanels[0];
        if(!panel || !IsKindOf(panel,"CMFCRibbonMainPanel")) return;
        auto& main=*static_cast<CMFCRibbonMainPanel*>(panel);
        const int count=static_cast<int>(panel->m_arElements.GetSize());
        for(int i=0;i<count;++i) {
            auto* element=panel->m_arElements[i];
            if(element==main.m_pElemOnRight) continue;
            if(auto* node=Invoke<RI_XElement*>(pThis,0x20,element)) Append(dst.m_arElements,node);
        }
        if(main.m_pElemOnRight && IsKindOf(main.m_pElemOnRight,"CMFCRibbonRecentFilesList")) {
            dst.m_bRecentListEnable=TRUE;
            dst.m_strRecentListLabel=static_cast<const wchar_t*>(main.m_pElemOnRight->m_strText);
            dst.m_nRecentListWidth=main.m_nRightPaneWidth;
        }
    }
    Invoke(pThis,0x38,category,&dst.m_SmallImages,&dst.m_LargeImages);
}

// Symbol: ?CollectElement@CMFCRibbonCollector@@MEAAPEAVXElement@CMFCRibbonInfo@@AEBVCMFCRibbonBaseElement@@@Z
extern "C" void* MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAPEAVXElement_CMFCRibbonInfo__AEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pBase) {
    // RVA 0xf1ec0: test derived runtime classes before their bases.
    int type=-1;
    const char* classes[]={"CMFCRibbonButtonsGroup","CMFCRibbonLabel","CMFCRibbonFontComboBox",
        "CMFCRibbonComboBox","CMFCRibbonEdit","CMFCRibbonUndoButton","CMFCRibbonColorButton",
        "CMFCRibbonGallery","CMFCRibbonLinkCtrl","CMFCRibbonCheckBox","CMFCRibbonMainPanelButton",
        "CMFCRibbonButton","CMFCRibbonSlider","CMFCRibbonProgressBar","CMFCRibbonSeparator"};
    const int types[]={16,9,12,11,10,3,2,4,5,1,7,0,13,14,15};
    for(unsigned i=0;i<sizeof(types)/sizeof(*types);++i) if(IsKindOf(pBase,classes[i])) {type=types[i];break;}
    if(type<0) return nullptr;
    auto* node=NewNode<RI_XElement>(type);
    if(type==16) { Invoke(pThis,0x18,pBase,node);return node; }
    if(type==15) {
        static_cast<RI_XElementSeparator*>(node)->m_bIsHoriz=static_cast<const CMFCRibbonSeparator*>(pBase)->m_bIsHoriz;
        return node;
    }
    Invoke(pThis,0x50,pBase,node,type==3 ? FALSE : TRUE);
    if(type==12 || type==11) {
        const auto& src=*static_cast<const CMFCRibbonComboBox*>(pBase);
        auto& dst=*static_cast<RI_XElementComboBox*>(node);
        dst.m_nWidth=src.m_nWidth;dst.m_nWidthFloaty=src.m_nWidthFloaty;
        dst.m_bHasEditBox=src.m_bHasEditBox;dst.m_bResizeDropDownList=src.m_bResizeDropDownList;
        dst.m_strValue=src.m_strEdit;
        if(type==12) {
            const auto& font=*static_cast<const CMFCRibbonFontComboBox*>(pBase);
            auto& out=*static_cast<RI_XElementFontComboBox*>(node);
            out.m_nFontType=font.m_nFontType;out.m_nCharSet=font.m_nCharSet;out.m_nPitchAndFamily=font.m_nPitchAndFamily;
        } else {
            const int count=static_cast<int>(src.m_lstItems.GetCount());
            for(int i=0;i<count;++i) Append(dst.m_arItems,CString(impl__GetItem_CMFCRibbonComboBox__QEBAPEB_WH_Z(&src,i)));
        }
    } else if(type==10) {
        const auto& src=*static_cast<const CMFCRibbonEdit*>(pBase);
        auto& dst=*static_cast<RI_XElementEdit*>(node);
        dst.m_nWidth=src.m_nWidth;dst.m_nWidthFloaty=src.m_nWidthFloaty;
        if(Invoke<int>(pBase,0x518)) {
            dst.m_bHasSpinButtons=TRUE;
            dst.m_nMin=Invoke<int>(pBase,0x520);dst.m_nMax=Invoke<int>(pBase,0x528);
        }
        dst.m_strValue=src.m_strEdit;
    } else if(type==3 || type==2 || type==4) {
        const auto& src=*static_cast<const CMFCRibbonGallery*>(pBase);
        auto& dst=*static_cast<RI_XElementButtonGallery*>(node);
        dst.m_bIsButtonMode=src.m_bIsButtonMode;
        dst.m_bEnableMenuResize=src.m_bEnableMenuResize;
        dst.m_bMenuResizeVertical=src.m_bMenuResizeVertical;
        if(type!=3) dst.m_nIconsInRow=src.m_nIconsInRow;
        if(type==2) {
            const auto& color=*static_cast<const CMFCRibbonColorButton*>(pBase);
            auto& out=*static_cast<RI_XElementButtonColor*>(node);
            out.m_clrColor=color.m_Color;
            out.m_strAutomaticBtnLabel=color.m_strAutomaticButtonLabel;
            out.m_strAutomaticBtnToolTip=color.m_strAutomaticButtonToolTip;
            out.m_clrAutomaticBtnColor=color.m_ColorAutomatic;
            out.m_bAutomaticBtnOnTop=color.m_bIsAutomaticButtonOnTop;
            out.m_bAutomaticBtnBorder=color.m_bIsAutomaticButtonBorder;
            out.m_strOtherBtnLabel=color.m_strOtherButtonLabel;
            out.m_strOtherBtnToolTip=color.m_strOtherButtonToolTip;
            out.m_sizeIcon_cx=color.m_sizeBox.cx;out.m_sizeIcon_cy=color.m_sizeBox.cy;
            out.m_bSimpleButtonLook=Invoke<int>(pBase,0x560);
        } else if(type==4) {
            Invoke(pThis,0x48,pBase,&dst.m_Images);
            auto& image=Images(dst.m_Images);
            if(image.m_iCount>0) {dst.m_sizeIcon_cx=image.m_sizeImage.cx;dst.m_sizeIcon_cy=image.m_sizeImage.cy;}
        }
    } else if(type==5) {
        static_cast<RI_XElementButtonLinkCtrl*>(node)->m_strLink=static_cast<const wchar_t*>(static_cast<const CMFCRibbonLinkCtrl*>(pBase)->m_strLink);
    } else if(type==0) {
        static_cast<RI_XElementButton*>(node)->m_bIsAlwaysShowDescription=static_cast<const CMFCRibbonButton*>(pBase)->m_bAlwaysShowDescription;
    } else if(type==13) {
        const auto& src=*static_cast<const CMFCRibbonSlider*>(pBase);
        auto& dst=*static_cast<RI_XElementSlider*>(node);
        dst.m_nWidth=src.m_nWidth;dst.m_bZoomButtons=src.m_bZoomButtons;
        dst.m_nMin=src.m_nMin;dst.m_nMax=src.m_nMax;dst.m_nPos=src.m_nPos;
    } else if(type==14) {
        const auto& src=*static_cast<const CMFCRibbonProgressBar*>(pBase);
        auto& dst=*static_cast<XProgress*>(node);
        dst.width=src.m_nWidth;dst.minimum=src.m_nMin;dst.maximum=src.m_nMax;
        dst.position=src.m_nPos;dst.infinite=src.m_bInfiniteMode;
    }
    return node;
}

// Symbol: ?CollectElement@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pInfo) {
    // RVA 0xf27a0: callers supply the specialized application/launch/group model.
    auto& dst=*static_cast<RI_XElement*>(pInfo);
    if(dst.m_ElementType==6 && IsKindOf(pBase,"CMFCRibbonApplicationButton")) {
        Invoke(pThis,0x50,pBase,pInfo,TRUE);
        Invoke(pThis,0x48,pBase,&static_cast<RI_XElementButtonApplication*>(pInfo)->m_Image);
    } else if(dst.m_ElementType==8 && IsKindOf(pBase,"CMFCRibbonLaunchButton")) {
        Invoke(pThis,0x50,pBase,pInfo,TRUE);
    } else if(dst.m_ElementType==16 && IsKindOf(pBase,"CMFCRibbonButtonsGroup")) {
        const auto& src=*static_cast<const CMFCRibbonButtonsGroup*>(pBase);
        auto& group=*static_cast<RI_XElementGroup*>(pInfo);
        const int count=static_cast<int>(src.m_arButtons.GetSize());
        if(count>0) {
            Invoke(pThis,0x48,pBase,&group.m_Images);
            for(int i=0;i<count;++i) if(auto* node=Invoke<RI_XElement*>(pThis,0x20,src.m_arButtons[i])) Append(group.m_arButtons,node);
        }
    }
}

// Symbol: ?CollectImageInfo@CMFCRibbonCollector@@MEAAXAEAVCMFCToolBarImages@@AEAVXImage@CMFCRibbonInfo@@H@Z
extern "C" void MS_ABI impl__CollectImageInfo_CMFCRibbonCollector__MEAAXAEAVCMFCToolBarImages__AEAVXImage_CMFCRibbonInfo__H_Z(
    void* pThis, void* pImages, void* pInfo, int bCollectID) {
    // RVA 0xf3280: a unique original resource ID precedes the image copy.
    (void)pThis;
    auto& src=*static_cast<CMFCToolBarImages*>(pImages);
    auto& dst=*static_cast<RI_XImage*>(pInfo);
    const auto& ids=*reinterpret_cast<const CList<UINT,UINT>*>(ImageState(src).m_lstOrigResIds);
    if(bCollectID && ids.GetCount()==1 && ids.GetHeadPosition().pNode) dst.m_ID.m_Value=ids.GetHead();
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(&src,&Images(dst));
}

// Symbol: ?CollectPanel@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonPanel@@AEAVXPanel@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectPanel_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonPanel__AEAVXPanel_CMFCRibbonInfo___Z(
    void* pThis, const void* pPanel, void* pInfo) {
    // RVA 0xf1da0.
    const auto& src=*static_cast<const CMFCRibbonPanel*>(pPanel);
    auto& dst=*static_cast<RI_XPanel*>(pInfo);
    dst.m_strName=static_cast<const wchar_t*>(src.m_strName);
    dst.m_strKeys=static_cast<const wchar_t*>(reinterpret_cast<const CMFCRibbonBaseElement*>(src.m_btnDefault)->m_strKeys);
    dst.m_bJustifyColumns=src.m_bJustifyColumns;dst.m_bCenterColumnVert=src.m_bCenterColumnVert;
    Invoke(pThis,0x18,static_cast<const void*>(src.m_btnLaunch),&dst.m_btnLaunch);
    const int count=static_cast<int>(src.m_arElements.GetSize());
    for(int i=0;i<count;++i) if(auto* node=Invoke<RI_XElement*>(pThis,0x20,src.m_arElements[i])) Append(dst.m_arElements,node);
}

// Symbol: ?CollectQATElements@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectQATElements_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pInfo) {
    // RVA 0xf1910: collect the saved defaults, not the current QAT buttons.
    (void)pThis;
    const auto& src=*static_cast<const CMFCRibbonBar*>(pBar);
    auto& dst=*static_cast<RI_XRibbonBar*>(pInfo);
    const auto& defaults=reinterpret_cast<const CMFCRibbonQuickAccessToolBar*>(src.m_QAToolbar)->m_DefaultState;
    for(int i=0;i<defaults.m_arCommands.GetSize();++i) {
        UINT id=defaults.m_arCommands[i];
        if(!id) continue;
        RI_XQATItem item{};
        item.m_ID.m_Value=id;
        item.m_bVisible=defaults.m_arVisible[i];
        impl__AddItem_XQAT_CMFCRibbonInfo__QEAA_JAEBVXQATItem_12__Z(&dst.m_QAT,&item);
    }
    dst.m_QAT.m_bOnTop=src.m_bQuickAccessToolbarOnTop;
}

// Symbol: ?CollectRibbonBar@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pInfo) {
    // RVA 0xf15d0. Existing model contents are appended to, just as in retail.
    const auto& src=*static_cast<const CMFCRibbonBar*>(pBar);
    auto& dst=*static_cast<RI_XRibbonBar*>(pInfo);
    dst.m_bToolTip=src.m_bToolTip;dst.m_bToolTipDescr=src.m_bToolTipDescr;
    dst.m_bKeyTips=src.m_bKeyTips;dst.m_bPrintPreview=src.m_bIsPrintPreview;
    dst.m_bDrawUsingFont=CMFCRibbonFontComboBox::m_bDrawUsingFont;
    if(src.m_pMainButton) {
        dst.m_btnMain=NewNode<RI_XElementButtonApplication>(6);
        Invoke(pThis,0x18,src.m_pMainButton,dst.m_btnMain);
    }
    dst.m_MainCategory=NewNode<RI_XCategoryMain>(20);
    Invoke(pThis,0x70,pBar,dst.m_MainCategory);
    Invoke(pThis,0x58,pBar,&dst);
    Invoke(pThis,0x18,static_cast<const void*>(src.m_TabElements),&dst.m_TabElements);
    const int first=dst.m_bPrintPreview ? 1 : 0;
    const int count=static_cast<int>(src.m_arCategories.GetSize());
    for(int i=first;i<count;++i) {
        auto* category=src.m_arCategories[i];
        if(category->m_uiContextID) continue;
        auto* node=NewNode<RI_XCategory>(18);
        Invoke(pThis,0x68,category,node);
        Append(dst.m_arCategories,node);
    }
    UINT last=0;
    RI_XContext* context=nullptr;
    for(int i=first;i<count;++i) {
        auto* category=src.m_arCategories[i];
        UINT id=category->m_uiContextID;
        if(!id) continue;
        if(id!=last) {
            context=NewNode<RI_XContext>(19);
            auto* caption=impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(&src,id);
            context->m_strText=static_cast<const wchar_t*>(caption->m_strText);
            Invoke(pThis,0x28,caption,&context->m_ID);
            context->m_Color=caption->m_Color;
            Append(dst.m_arContexts,context);
            last=id;
        }
        if(context) {
            auto* node=NewNode<RI_XCategory>(18);
            Invoke(pThis,0x68,category,node);
            Append(context->m_arCategories,node);
        }
    }
    Invoke(pThis,0x30,pBar,&dst);
}

// Symbol: ?CollectRibbonBar@CMFCRibbonCollector@@UEAAXAEBVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__UEAAXAEBVCMFCRibbonBar___Z(void* pThis, const void* pBar) {
    // RVA 0xf15b0: public entry dispatches through the protected virtual overload.
    Invoke(pThis,0x08,pBar,&Info(pThis).m_RibbonBar);
}

// Symbol: ?GetCategoryImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    void* pThis, const void* pCategory, void* pXCategory) {
    // RVA 0xf2ec0: optionally merge group image strips into the category strip.
    const auto& src=*static_cast<const CMFCRibbonCategory*>(pCategory);
    auto& dst=*static_cast<RI_XCategory*>(pXCategory);
    Invoke(pThis,0x38,pCategory,&dst.m_SmallImages,&dst.m_LargeImages);
    if(!(Flags(pThis)&4)) return;
    auto& images=Images(dst.m_SmallImages);
    if(!images.m_hbmImageWell || images.m_iCount==0) {
        images.m_sizeImage=Info(pThis).m_sizeImage[0];
        images.m_clrTransparent=COLORREF(-1);images.m_bAlwaysLight=TRUE;
    }
    int next=images.m_iCount;
    for(int i=0;i<src.m_arPanels.GetSize();++i) {
        auto* panel=src.m_arPanels[i];
        for(int j=0;j<panel->m_arElements.GetSize();++j) {
            auto* element=panel->m_arElements[j];
            if(!element || !IsKindOf(element,"CMFCRibbonButtonsGroup")) continue;
            auto& group=*static_cast<CMFCRibbonButtonsGroup*>(element);
            if(!ImageState(group.m_Images).m_hbmImageWell || !ImageState(group.m_Images).m_iCount) continue;
            auto* outPanel=At<RI_XPanel>(dst.m_arPanels,i);
            auto* outGroup=At<RI_XElementGroup>(outPanel->m_arElements,j);
            for(int k=0;k<group.m_arButtons.GetSize();++k) {
                auto* child=group.m_arButtons[k];
                if(!child || !IsKindOf(child,"CMFCRibbonButton")) continue;
                int index=static_cast<CMFCRibbonButton*>(child)->m_nSmallImageIndex;
                if(index==-1) continue;
                At<RI_XElementButton>(outGroup->m_arButtons,k)->m_nSmallImageIndex=next++;
                impl__AddImage_CMFCToolBarImages__QEAAHAEBV1_H_Z(&images,&group.m_Images,index);
            }
        }
    }
    if(images.m_iCount==0) impl__Clear_CMFCToolBarImages__QEAAXXZ(&images);
}

// Symbol: ?GetCategoryImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXImage@CMFCRibbonInfo@@1@Z
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXImage_CMFCRibbonInfo__1_Z(
    void* pThis, const void* pCategory, void* pSmall, void* pLarge) {
    // RVA 0xf3150: use explicit category resources only when collection found no ID.
    const auto& src=*static_cast<const CMFCRibbonCategory*>(pCategory);
    auto& smallImage=*static_cast<RI_XImage*>(pSmall);
    auto& largeImage=*static_cast<RI_XImage*>(pLarge);
    int collect=(Flags(pThis)&0x10)!=0;
    Invoke(pThis,0x78,const_cast<CMFCToolBarImages*>(&src.m_SmallImages),&smallImage,collect);
    if(collect && !smallImage.m_ID.m_Value) smallImage.m_ID.m_Value=src.m_uiSmallImagesResID;
    Invoke(pThis,0x78,const_cast<CMFCToolBarImages*>(&src.m_LargeImages),&largeImage,collect);
    if(collect && !largeImage.m_ID.m_Value) largeImage.m_ID.m_Value=src.m_uiLargeImagesResID;
}

// Symbol: ?GetElementImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXImage@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetElementImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXImage_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pImage) {
    // RVA 0xf31e0.
    const CMFCToolBarImages* images=nullptr;
    if(IsKindOf(pBase,"CMFCRibbonApplicationButton")) images=&static_cast<const CMFCRibbonApplicationButton*>(pBase)->m_Image;
    else if(IsKindOf(pBase,"CMFCRibbonButtonsGroup") && !(Flags(pThis)&4)) images=&static_cast<const CMFCRibbonButtonsGroup*>(pBase)->m_Images;
    else if(IsKindOf(pBase,"CMFCRibbonGallery")) images=&static_cast<const CMFCRibbonGallery*>(pBase)->m_imagesPalette;
    if(images) Invoke(pThis,0x78,const_cast<CMFCToolBarImages*>(images),pImage,int((Flags(pThis)&0x10)!=0));
}

// Symbol: ?GetID@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXID@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetID_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXID_CMFCRibbonInfo___Z(
    void* pThis, const void* pBase, void* pID) {
    // RVA 0xf2b00: context-caption IDs replace the command ID only for 0/-1.
    (void)pThis;
    const auto& base=*static_cast<const CMFCRibbonBaseElement*>(pBase);
    UINT id=base.m_nID;
    if((id==0 || id==UINT(-1)) && IsKindOf(pBase,"CMFCRibbonContextCaption")) id=static_cast<const CMFCRibbonContextCaption*>(pBase)->m_uiID;
    static_cast<RI_XID*>(pID)->m_Value=id==UINT(-1) ? 0 : id;
}

// Symbol: ?GetRibbonBarImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetRibbonBarImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    void* pThis, const void* pBar, void* pImage) {
    // RVA 0xf2b60: collect tab and panel icons into one ribbon image strip.
    if(!(Flags(pThis)&2)) return;
    const auto& src=*static_cast<const CMFCRibbonBar*>(pBar);
    auto& dst=*static_cast<RI_XRibbonBar*>(pImage);
    ImageTemporary temporary;
    auto& images=temporary.get();
    images.m_sizeImage=Info(pThis).m_sizeImage[0];
    images.m_clrTransparent=COLORREF(-1);images.m_bAlwaysLight=TRUE;
    int next=0;
    const auto& tabs=*reinterpret_cast<const CMFCRibbonButtonsGroup*>(src.m_TabElements);
    const int tabCount=static_cast<int>(tabs.m_arButtons.GetSize());
    for(int i=0;i<tabCount;++i) {
        auto* element=tabs.m_arButtons[i];
        if(!IsKindOf(element,"CMFCRibbonButton")) continue;
        HICON icon=static_cast<CMFCRibbonButton*>(element)->m_hIcon;
        if(icon && AddIconBitmap(images,icon)) At<RI_XElementButton>(dst.m_TabElements.m_arButtons,i)->m_nSmallImageIndex=next++;
    }
    auto collectPanels=[&](CMFCRibbonCategory* category,auto output) {
        for(int p=0;p<category->m_arPanels.GetSize();++p) {
            auto* panel=category->m_arPanels[p];
            HICON icon=reinterpret_cast<const openmfc::ribbon_collector::DefaultPanelButton*>(panel->m_btnDefault)->icon;
            // Retail resolves the corresponding model only after adding an icon.
            if(icon && AddIconBitmap(images,icon)) At<RI_XPanel>(output()->m_arPanels,p)->m_nImageIndex=next++;
        }
    };
    const int first=dst.m_bPrintPreview ? 1 : 0;
    const int count=static_cast<int>(src.m_arCategories.GetSize());
    int regular=0;
    for(int i=first;i<count;++i) {
        auto* category=src.m_arCategories[i];
        if(category->m_uiContextID) continue;
        const int index=regular++;
        collectPanels(category,[&] { return At<RI_XCategory>(dst.m_arCategories,index); });
    }
    UINT last=0;
    int context=-1,within=0;
    for(int i=first;i<count;++i) {
        auto* category=src.m_arCategories[i];
        UINT id=category->m_uiContextID;
        if(!id) continue;
        if(id!=last) {++context;within=0;last=id;}
        const int index=within++;
        collectPanels(category,[&] {
            auto* out=At<RI_XContext>(dst.m_arContexts,context);
            return At<RI_XCategory>(out->m_arCategories,index);
        });
    }
    if(images.m_hbmImageWell && images.m_iCount>0) Invoke(pThis,0x78,&images,&dst.m_Images,FALSE);
}
