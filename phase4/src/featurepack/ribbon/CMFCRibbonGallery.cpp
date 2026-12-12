#include "detail/RibbonRetailVtables.h"
// CMFCRibbonGallery — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-17_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonCategorySupport.h"
#include "detail/MfccoreSupport.h"

#include "detail/RibbonElementSideState.h"
extern "C" void MS_ABI impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(CMFCToolBarImages*);
extern "C" int MS_ABI impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages*,double);
extern "C" void MS_ABI impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery*);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButton*,const CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButton*,CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery*);
extern double OpenMfcRibbonImageScale();
class CMFCRibbonGalleryIcon;

extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(CMFCRibbonButton*,CMFCRibbonCategory*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(const CMFCRibbonPanel*,unsigned long long);
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(CMFCToolBarImages*,HBITMAP,int);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonButton__MEAA_AVCRect__PEAVCDC__H_Z(CMFCRibbonButton*,CRect*,CDC*,int);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);
extern "C" void MS_ABI impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery*);
extern "C" int MS_ABI impl__Draw_CMFCToolBarImages__QEAAHPEAVCDC__HHHHHHHHE_Z(CMFCToolBarImages*,CDC*,int,int,int,BOOL,BOOL,BOOL,BOOL,BOOL,BYTE);
extern "C" int MS_ABI impl__Mirror_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages*);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(const CMFCRibbonBaseElement*);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND,HWND*);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(void*,void*);
extern "C" void MS_ABI impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(void*,long long);
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);
extern "C" void MS_ABI impl__TriggerResize_CMFCPopupMenu__QEAAXXZ(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
namespace {
// Protected image members retain the layout harvested by layout.py.
struct GalleryImagesAccess : CMFCToolBarImages {
    static HBITMAP Bitmap(const CMFCToolBarImages& images) {
        static_assert(offsetof(GalleryImagesAccess,m_hbmImageWell)==0xa0,"image bitmap");
        return static_cast<const GalleryImagesAccess&>(images).m_hbmImageWell;
    }
    static void SetSize(CMFCToolBarImages& images,CSize size) {
        static_assert(offsetof(GalleryImagesAccess,m_sizeImage)==0x68,"image size");
        static_cast<GalleryImagesAccess&>(images).m_sizeImage=size;
    }
    static void SetTransparent(CMFCToolBarImages& images,COLORREF color) {
        static_assert(offsetof(GalleryImagesAccess,m_clrTransparent)==0xd8,"transparent color");
        static_cast<GalleryImagesAccess&>(images).m_clrTransparent=color;
    }
};
// AFX_GLOBAL_DATA::clrBtnFace is +0x28 in the retail layout.
struct GalleryGlobalColors { unsigned char prefix[0x28]; COLORREF clrBtnFace; };
static_assert(offsetof(GalleryGlobalColors,clrBtnFace)==0x28,"global button color");
// IsButtonLook is inline in afxribbonpalettegallery.h; retail repeats it at 0x113d2a.
bool GalleryButtonLook(const CMFCRibbonGallery* g) {
    return g->m_bQuickAccessMode || g->m_bFloatyMode || g->m_bIsButtonMode ||
        g->m_bIsCollapsed || g->m_pParentGroup || !g->m_nIcons;
}
CMFCRibbonGalleryIcon* GalleryIcon(CMFCRibbonBaseElement* p) {
    return p && openmfc::ribbon_side::IsKindOf(p,"CMFCRibbonGalleryIcon")?static_cast<CMFCRibbonGalleryIcon*>(p):nullptr;
}
CSize GalleryIconSize(const CMFCRibbonGallery* g) {
    CSize size;
    openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(const void*,CSize*)>(g,0x528)(g,&size);
    return size;
}
}


extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
    CMFCRibbonButton* pThis, int bIsMenuKey);

// Retail mfc140u RVA 0x112260.
// Symbol: ??0CMFCRibbonGallery@@QEAA@IPEB_WHHAEAVCMFCToolBarImages@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHAEAVCMFCToolBarImages___Z(
    void* pThis, UINT nID, const wchar_t* lpszText, int nSmallImageIndex, int nLargeImageIndex, CMFCToolBarImages* pImages) {
    auto* p=new(pThis) CMFCRibbonGallery();
    p->m_nID=nID; p->SetText(lpszText); p->m_nSmallImageIndex=nSmallImageIndex; p->m_nLargeImageIndex=nLargeImageIndex;
    pImages->CopyTo(p->m_imagesPalette); p->m_nIcons=p->m_imagesPalette.GetCount();
    impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(p); return p;
}

// Retail mfc140u RVA 0x112600.
// Symbol: ??0CMFCRibbonGallery@@QEAA@IPEB_WHHVCSize@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHVCSize__HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, int nSmallImageIndex, int nLargeImageIndex,
    CSize sizeIcon, int nIcons, int defaultButtonStyle) {
    return new(pThis) CMFCRibbonGallery(nID,lpszText,nSmallImageIndex,nLargeImageIndex,sizeIcon,nIcons,defaultButtonStyle);
}


extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,void*,CDC*);
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,void*,CDC*);
// Retail mfc140u RVA 0x112f90.
// Symbol: ?GetRegularSize@CMFCRibbonGallery@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonGallery__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonGallery* pThis, void* pRet, CDC* pDC) {
    auto* g=const_cast<CMFCRibbonGallery*>(pThis); CSize icon;
    openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*)>(g,0x528)(g,&icon);
    int smallHeight=g->m_pParent?g->m_pParent->GetImageSize(FALSE).cy:16; g->m_bSmallIcons=icon.cy<=smallHeight*3/2;
    if(g->m_bResetColumns && !g->m_bSmallIcons) { g->m_nPanelColumns=6; if(g->m_pParentMenu && !*reinterpret_cast<void**>(reinterpret_cast<char*>(g->m_pParentMenu)+0x1580)) g->m_nPanelColumns=3; }
    g->m_bResetColumns=FALSE;
    if(!pThis->m_bQuickAccessMode && !pThis->m_bFloatyMode && !pThis->m_bIsButtonMode && !pThis->m_bIsCollapsed && !pThis->m_pParentGroup && pThis->m_nIcons!=0) {
        if(g->m_arIcons.IsEmpty()) impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(g);
        CSize large=g->m_pParent?g->m_pParent->GetImageSize(TRUE):CSize(0,0); int width,height;
        if(g->m_bSmallIcons) { int rows=3; if((large.cx || large.cy) && icon.cy) rows=(std::max)(3,2*large.cy/icon.cy); width=g->m_nPanelColumns*icon.cx; height=rows*icon.cy+6; }
        else { width=g->m_nPanelColumns*(icon.cx+8); height=icon.cy+18; }
        width+=openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*)>(g,0x490)(g)+12;
        BuildCSizeResult(pRet,width,height); return pRet;
    }
    return impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(g,pRet,pDC);
}

// Retail mfc140u RVA 0x112f30.
// Symbol: ?GetCompactSize@CMFCRibbonGallery@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonGallery__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonGallery* pThis, void* pRet, CDC* pDC) {
    if(!pThis->m_bQuickAccessMode && !pThis->m_bFloatyMode && !pThis->m_bIsButtonMode && !pThis->m_bIsCollapsed && !pThis->m_pParentGroup && pThis->m_nIcons!=0) return impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(pThis,pRet,pDC);
    return impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(pThis,pRet,pDC);
}
// Symbol: ?OnDraw@CMFCRibbonGallery@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonGallery__UEAAXPEAVCDC___Z(CMFCRibbonGallery* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    (void)CMFCVisualManager::GetInstance();
}

// Retail mfc140u RVA 0x114a10.
// Symbol: ?OnEnable@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery* pThis, int bEnable) {
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) pThis->m_arIcons[i]->m_bIsDisabled=!bEnable;
}
// Retail mfc140u RVA 0x1144d0.
// Symbol: ?SelectItem@CMFCRibbonGallery@@QEAAXH@Z
extern "C" void MS_ABI impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(CMFCRibbonGallery* pThis, int nItem) {
    pThis->m_nSelected=nItem;
    int item=0;
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* icon=GalleryIcon(pThis->m_arIcons[i]);
        if(icon) icon->m_bIsChecked=item++==nItem;
    }
    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        g_galleryLastSelectedByID[pThis->m_nPaletteID?pThis->m_nPaletteID:pThis->m_nID]=nItem;
    }
    openmfc::ribbon_side::CallRedraw(pThis);
}
// Symbol: ?GetLastSelectedItem@CMFCRibbonGallery@@SAHI@Z
extern "C" int MS_ABI impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(UINT nGalleryID) {
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_galleryLastSelectedByID.find(nGalleryID);
    return (it != g_galleryLastSelectedByID.end()) ? it->second : -1;
}
// Symbol: ?m_mapSelectedItems@CMFCRibbonGallery@@1V?$CMap@IIHH@@A
// This preserves the exported 56-byte data size, but is opaque zeroed storage rather than a
// modeled CMap; GetLastSelectedItem currently tracks values in a separate clean-room side table.
extern "C" CMap_IIHH_56Bytes impl__m_mapSelectedItems_CMFCRibbonGallery__1V__CMap_IIHH__A = {};
// Retail mfc140u RVA 0x114660.
// Symbol: ?RemoveItemToolTips@CMFCRibbonGallery@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveItemToolTips_CMFCRibbonGallery__QEAAXXZ(
    CMFCRibbonGallery* pThis) {
    pThis->m_arToolTips.RemoveAll();
}
// Retail mfc140u RVA 0x112a90.
// Symbol: ?SetGroupName@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetGroupName_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int nIndex, const wchar_t* lpszName)
{
    pThis->m_arGroupNames[nIndex]=lpszName;
    if(pThis->m_arIcons.IsEmpty()) return;
    auto* label=pThis->m_arIcons[pThis->m_arGroupLen[nIndex]];
    if(!label || !openmfc::ribbon_side::IsKindOf(label,"CMFCRibbonLabel")) return;
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,const wchar_t*)>(label,0x178)(label,lpszName);
    if(!pThis->m_pPopupMenu || !openmfc::ribbon_side::IsKindOf(pThis->m_pPopupMenu,"CMFCRibbonPanelMenu")) return;
    auto* panel=static_cast<CMFCRibbonPanelMenu*>(pThis->m_pPopupMenu)->m_wndRibbonBar.m_pPanel;
    if(!panel) return;
    auto* copy=impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(panel,reinterpret_cast<ULONGLONG>(label));
    if(copy) {
        openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,const wchar_t*)>(copy,0x178)(copy,lpszName);
        openmfc::ribbon_side::CallRedraw(copy);
    }
}
// Retail mfc140u RVA 0x1145b0.
// Symbol: ?SetItemToolTip@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetItemToolTip_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int nIndex, const wchar_t* lpszToolTip)
{
    if(nIndex<0) return;
    if(nIndex>=pThis->m_arToolTips.GetSize()) pThis->m_arToolTips.SetSize(nIndex+1);
    pThis->m_arToolTips[nIndex]=lpszToolTip?lpszToolTip:L"";
}

// Retail mfc140u RVA 0x114a70.
// Symbol: ?SetNotifyParentID@CMFCRibbonGallery@@IEAAXH@Z
extern "C" void MS_ABI impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(
    CMFCRibbonGallery* pThis, int nID)
{
    pThis->m_bNotifyPaletteID=nID;
    auto* original=pThis->m_pOriginal;
    if (original && openmfc::ribbon_side::IsKindOf(original,"CMFCRibbonGallery")) static_cast<CMFCRibbonGallery*>(original)->m_bNotifyPaletteID=nID;
}

// Retail mfc140u RVA 0x112c00.
// Symbol: ?SetPalette@CMFCRibbonGallery@@QEAAXAEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery* pThis, CMFCToolBarImages& images)
{
    if (pThis->m_bIsOwnerDraw) return;
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(pThis,0x510)(pThis);
    images.CopyTo(pThis->m_imagesPalette); pThis->m_nIcons=pThis->m_imagesPalette.GetCount();
    impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x112c60.
// Symbol: ?SetPalette@CMFCRibbonGallery@@QEAAXIH@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXIH_Z(
    CMFCRibbonGallery* pThis, unsigned int uiImageResID, int cxPaletteImage)
{
    if (pThis->m_bIsOwnerDraw) return;
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(pThis,0x510)(pThis);
    pThis->m_imagesPalette.Load(uiImageResID,nullptr,TRUE);
    auto* bytes=reinterpret_cast<char*>(&pThis->m_imagesPalette);
    BITMAP bitmap{}; GetObjectW(*reinterpret_cast<HBITMAP*>(bytes+0xa0),sizeof(bitmap),&bitmap);
    *reinterpret_cast<CSize*>(bytes+0x68)=CSize(cxPaletteImage,bitmap.bmHeight);
    impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(&pThis->m_imagesPalette);
    pThis->m_nIcons=pThis->m_imagesPalette.GetCount();
    impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(pThis);
}
// Retail mfc140u RVA 0x114160.
// Symbol: ?SetParentCategory@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonCategory* pCategory)
{
    impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(pThis,pCategory);
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i)
        openmfc::ribbon_side::CallSetParentCategory(pThis->m_arIcons[i],pCategory);
}
CMFCRibbonGallery::CMFCRibbonGallery() { m_bIsDefaultCommand = FALSE; m_nIconsInRow = -1; m_nPanelColumns = 6; m_bDefaultButtonStyle = TRUE; OpenMfcInstallRetailVft_CMFCRibbonGallery(this); }
CMFCRibbonGallery::~CMFCRibbonGallery() {
    OpenMfcInstallRetailVft_CMFCRibbonGallery(this);
    for (INT_PTR i=0; i<m_arIcons.GetSize(); ++i) {
        auto* p=m_arIcons[i];
        if (p) reinterpret_cast<void* (MS_ABI*)(void*,UINT)>((*reinterpret_cast<void***>(p))[1])(p,1);
    }
    m_arIcons.RemoveAll();
}
// Retail mfc140u RVA 0x112960.
// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WAEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, CMFCToolBarImages* pImages) {
    if(pThis->m_bIsOwnerDraw) return;
    pThis->m_arGroupNames.Add(CString(lpszGroupName));
    pThis->m_arGroupLen.Add(pThis->m_imagesPalette.GetCount());
    if(pThis->m_imagesPalette.GetCount()==0) pImages->CopyTo(pThis->m_imagesPalette);
    else impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(&pThis->m_imagesPalette,GalleryImagesAccess::Bitmap(*pImages),FALSE);
    pThis->m_nIcons=pThis->m_imagesPalette.GetCount();
    impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x112a10.
// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WH@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, int nIconsNum) {

    if (!pThis->m_bIsOwnerDraw) return;
    pThis->m_arGroupNames.Add(CString(lpszGroupName)); pThis->m_arGroupLen.Add(pThis->m_nIcons);
    pThis->m_nIcons+=nIconsNum;
    impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(pThis);

}

// Retail mfc140u RVA 0x1127e0.
// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WIH@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WIH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, unsigned int uiImagesPaletteResID,
    int cxPaletteImage) {
    if(!lpszGroupName) AfxThrowInvalidArgException();
    if(pThis->m_bIsOwnerDraw) return;
    CMFCToolBarImages images;
    images.Load(LOWORD(uiImagesPaletteResID),nullptr,
        !GalleryImagesAccess::Bitmap(pThis->m_imagesPalette) || pThis->m_imagesPalette.GetCount()==0);
    BITMAP bitmap;
    ::GetObjectW(GalleryImagesAccess::Bitmap(images),sizeof(bitmap),&bitmap);
    GalleryImagesAccess::SetSize(images,CSize(cxPaletteImage,bitmap.bmHeight));
    impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(&images);
    double scale=OpenMfcRibbonImageScale();
    if(scale!=1.) {
        if(!*reinterpret_cast<BOOL*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A))
            impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        GalleryImagesAccess::SetTransparent(images,
            reinterpret_cast<GalleryGlobalColors*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)->clrBtnFace);
        impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&images,scale);
    }
    impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WAEAVCMFCToolBarImages___Z(pThis,lpszGroupName,&images);
}

// Retail mfc140u RVA 0x112ec0.
// Symbol: ?AddSubItem@CMFCRibbonGallery@@QEAAXPEAVCMFCRibbonBaseElement@@HH@Z
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonGallery__QEAAXPEAVCMFCRibbonBaseElement__HH_Z(
    CMFCRibbonGallery* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex, int bOnTop) {

    pSubItem->m_bIsOnPaletteTop=bOnTop;
    impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,pSubItem,nIndex);

}

// Retail mfc140u RVA 0x112cf0.
// Symbol: ?Clear@CMFCRibbonGallery@@UEAAXXZ
extern "C" void MS_ABI impl__Clear_CMFCRibbonGallery__UEAAXXZ(CMFCRibbonGallery* pThis) {
    { std::lock_guard<std::mutex> lock(g_ribbonMutex); g_galleryLastSelectedByID.erase(pThis->m_nPaletteID ? pThis->m_nPaletteID : pThis->m_nID); }
    impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(pThis);
    pThis->m_arGroupNames.RemoveAll(); pThis->m_arGroupLen.RemoveAll(); pThis->m_arToolTips.RemoveAll();
    pThis->m_imagesPalette.Clear(); pThis->m_nScrollOffset=pThis->m_nScrollTotal=pThis->m_nIcons=0;
}

// Retail mfc140u RVA 0x112ed0.
// Symbol: ?CommonInit@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery* pThis) {
    pThis->m_bIsDefaultCommand=FALSE; pThis->m_nIconsInRow=-1;
    pThis->m_bIsButtonMode=pThis->m_bNotifyPaletteID=FALSE; pThis->m_nPaletteID=0; pThis->m_nImagesInRow=0;
    pThis->m_nImagesInColumn=pThis->m_nScrollOffset=pThis->m_nScrollTotal=pThis->m_nSelected=0;
    pThis->m_bSmallIcons=pThis->m_bEnableMenuResize=pThis->m_bMenuResizeVertical=pThis->m_bIsOwnerDraw=FALSE;
    pThis->m_bIsCollapsed=pThis->m_bResetColumns=FALSE; pThis->m_nIcons=0;
    pThis->m_nPanelColumns=6; pThis->m_bDefaultButtonStyle=TRUE; pThis->m_bMenuSideBar=FALSE;
}

// Retail mfc140u RVA 0x113f60.
// Symbol: ?CopyFrom@CMFCRibbonGallery@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonGallery* pThis, const CMFCRibbonBaseElement* pSource) {
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis,pSource);
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pSource,
            impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ())) return;
    const auto* src=static_cast<const CMFCRibbonGallery*>(pSource);
    impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(pThis);
    src->m_imagesPalette.CopyTo(pThis->m_imagesPalette);
    pThis->m_bSmallIcons=src->m_bSmallIcons; pThis->m_nSelected=src->m_nSelected;
    pThis->m_bEnableMenuResize=src->m_bEnableMenuResize; pThis->m_bMenuResizeVertical=src->m_bMenuResizeVertical;
    pThis->m_nPaletteID=src->m_nPaletteID; pThis->m_bIsButtonMode=src->m_bIsButtonMode;
    pThis->m_nIconsInRow=src->m_nIconsInRow; pThis->m_nPanelColumns=src->m_nPanelColumns;
    pThis->m_bIsOwnerDraw=src->m_bIsOwnerDraw; pThis->m_bDefaultButtonStyle=src->m_bDefaultButtonStyle;
    pThis->m_nIcons=src->m_nIcons; pThis->m_bMenuSideBar=src->m_bMenuSideBar;
    pThis->m_arGroupNames.Copy(src->m_arGroupNames); pThis->m_arGroupLen.Copy(src->m_arGroupLen);
    pThis->m_arToolTips.Copy(src->m_arToolTips);
    impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x113650.
// Symbol: ?CreateIcons@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery* pThis) {

    INT_PTR group=0;
    auto addIcon=[&](int index) {
        auto* icon=new CMFCRibbonGalleryIcon(); icon->m_pOwner=pThis; icon->m_nIndex=index; icon->m_pParent=pThis->m_pParent;
        return icon;
    };
    for (int i=0; i<pThis->m_nIcons; ++i) {
        if (group<pThis->m_arGroupLen.GetSize() && pThis->m_arGroupLen[group]==i) {
            CString text=pThis->m_arGroupNames[group];
            if (!text.IsEmpty()) text=CString(L"   ")+text;
            auto* label=new CMFCRibbonLabel(text,FALSE); label->m_dwData=reinterpret_cast<DWORD_PTR>(label);
            pThis->m_arIcons.Add(label); ++group;
        }
        auto* icon=addIcon(i); if (pThis->m_nSelected==i) icon->m_bIsChecked=TRUE;
        pThis->m_arIcons.Add(icon);
    }
    pThis->m_arIcons.Add(addIcon(-1)); pThis->m_arIcons.Add(addIcon(-2)); pThis->m_arIcons.Add(addIcon(-3));
}

// Retail mfc140u RVA 0x1149a0.
// Symbol: ?GetDroppedDown@CMFCRibbonGallery@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonGallery__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    if(!pThis->m_arIcons.IsEmpty()) {
        auto* last=pThis->m_arIcons[pThis->m_arIcons.GetUpperBound()];
        if(openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(last,0x1d8)(last)) return last;
    }
    return impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(pThis);
}

// Retail mfc140u RVA 0x112bd0.
// Symbol: ?GetGroupName@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetGroupName_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nGroupIndex) {
    return pThis->m_arGroupNames.ElementAt(nGroupIndex).GetString();
}

// Retail mfc140u RVA 0x113d20.
// Symbol: ?GetHighlighted@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    if(GalleryButtonLook(pThis)) return impl__GetHighlighted_CMFCRibbonBaseElement__UEAAPEAV1_XZ(pThis);
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* found=openmfc::ribbon_side::CallGetHighlighted(pThis->m_arIcons[i]);
        if(found) return found;
    }
    return nullptr;
}

// Retail mfc140u RVA 0x114800.
// Symbol: ?GetIconDescription@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconDescription_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
return new(pResult) CString(pIcon->m_nIndex>=-3 && pIcon->m_nIndex<=-1?pThis->m_strDescription:CString());
}

// Retail mfc140u RVA 0x114c70.
// Symbol: ?GetIconSize@CMFCRibbonGallery@@MEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetIconSize_CMFCRibbonGallery__MEBA_AVCSize__XZ(
    const CMFCRibbonGallery* pThis, CSize* pResult) {
    *pResult=pThis->m_imagesPalette.GetImageSize();
    return pResult;
}

// Retail mfc140u RVA 0x114680.
// Symbol: ?GetIconToolTip@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconToolTip_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
    CString text;
    int index=pIcon->m_nIndex;
    if(index==-3) {
        if(!text.LoadString(0x42d3)) AfxThrowInvalidArgException();
    } else if(index==-1 || index==-2) {
        if(pThis->m_nImagesInColumn==1)
            text.Format(0x42d4,pThis->m_nScrollOffset+1,pThis->m_nScrollTotal+1);
        else text.Format(0x42d5,pThis->m_nScrollOffset+1,
            pThis->m_nScrollOffset+pThis->m_nImagesInColumn,
            pThis->m_nScrollTotal+pThis->m_nImagesInColumn);
    } else if(index>=0 && index<pThis->m_arToolTips.GetSize()) text=pThis->m_arToolTips[index];
    return new(pResult) CString(text);
}

// Retail mfc140u RVA 0x114640.
// Symbol: ?GetItemToolTip@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetItemToolTip_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nItemIndex) {
    if(nItemIndex<0 || nItemIndex>=pThis->m_arToolTips.GetSize()) return nullptr;
    return pThis->m_arToolTips.ElementAt(nItemIndex).GetString();
}

// Retail mfc140u RVA 0x114ad0.
// Symbol: ?GetKeyTipRect@CMFCRibbonGallery@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonGallery__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonGallery* pThis, CRect* pResult, CDC* pDC, int bIsMenu) {
    if(GalleryButtonLook(pThis)) return impl__GetKeyTipRect_CMFCRibbonButton__MEAA_AVCRect__PEAVCDC__H_Z(pThis,pResult,pDC,bIsMenu);
    CSize size;
    openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*,CDC*)>(pThis,0x3b8)(pThis,&size,pDC);
    if((size.cx==0 && size.cy==0) || pThis->m_rect.IsRectEmpty()) return new(pResult) CRect();
    int x=pThis->m_rect.right-size.cx/2, y=pThis->m_rect.bottom-size.cy/2;
    if(!pThis->m_arIcons.IsEmpty()) {
        auto* last=GalleryIcon(pThis->m_arIcons[pThis->m_arIcons.GetUpperBound()]);
        if(last && last->m_nIndex==-3 && !last->m_rect.IsRectEmpty()) {
            x=(last->m_rect.left+last->m_rect.right)/2; y=last->m_rect.bottom-3;
        }
    }
    return new(pResult) CRect(x,y,x+size.cx,y+size.cy);
}

// Retail mfc140u RVA 0x114880.
// Symbol: ?GetMenuItems@CMFCRibbonGallery@@IEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonGallery* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arButtons) {
    for(INT_PTR i=0;i<pThis->m_arSubItems.GetSize();++i) arButtons.Add(pThis->m_arSubItems[i]);
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize()-3;++i) arButtons.Add(pThis->m_arIcons[i]);
}

// Retail mfc140u RVA 0x114960.
// Symbol: ?GetMenuRowHeight@CMFCRibbonGallery@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuRowHeight_CMFCRibbonGallery__IEBAHXZ(
    const CMFCRibbonGallery* pThis) {
    const BOOL smallIcons=pThis->m_bSmallIcons;
    CSize size=GalleryIconSize(pThis);
    return size.cy+(smallIcons?0:8);
}

// Retail mfc140u RVA 0x113cb0.
// Symbol: ?GetPressed@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* found=openmfc::ribbon_side::CallGetPressed(pThis->m_arIcons[i]);
        if(found) return found;
    }
    return nullptr;
}

// Retail mfc140u RVA 0x113b90.
// Symbol: ?HitTest@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonGallery* pThis, long long point) {
    if(openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1c8)(pThis)) return nullptr;
    if(GalleryButtonLook(pThis)) return pThis;
    POINT pt; std::memcpy(&pt,&point,sizeof(pt));
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* icon=pThis->m_arIcons[i];
        if(icon->m_rect.PtInRect(CPoint(pt.x,pt.y))) return icon;
    }
    return nullptr;
}

// Retail mfc140u RVA 0x113320.
// Symbol: ?OnAfterChangeRect@CMFCRibbonGallery@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonGallery__UEAAXPEAVCDC___Z(
    CMFCRibbonGallery* pThis, CDC* pDC) {
    impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(pThis,pDC);
    pThis->m_nScrollOffset=pThis->m_nScrollTotal=0;
    CSize size=GalleryIconSize(pThis);
    if(!size.cx || !size.cy || GalleryButtonLook(pThis)) {
        pThis->m_nImagesInRow=pThis->m_nImagesInColumn=0;
        impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(pThis);
        return;
    }
    const int strip=openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*)>(pThis,0x490)(pThis)+6;
    CRect rect=pThis->m_rect;
    rect.InflateRect(0,pThis->m_bSmallIcons?0:-4); rect.right-=strip;
    const int border=pThis->m_bSmallIcons?0:8;
    pThis->m_nImagesInRow=rect.Width()/(size.cx+border);
    pThis->m_nImagesInColumn=rect.Height()/(size.cy+border);
    if(pThis->m_nImagesInRow) {
        pThis->m_nScrollTotal=pThis->m_nIcons/pThis->m_nImagesInRow-pThis->m_nImagesInColumn;
        if(pThis->m_nIcons%pThis->m_nImagesInRow) ++pThis->m_nScrollTotal;
    }
    impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(pThis);
    rect=pThis->m_rect; rect.InflateRect(-1,-3); rect.right-=2;
    int y=rect.top, height=rect.Height()/3;
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* icon=GalleryIcon(pThis->m_arIcons[i]);
        if(icon && icon->m_nIndex<0) {
            int bottom=i==pThis->m_arIcons.GetUpperBound()?rect.bottom:y+height;
            icon->m_rect=CRect(rect.right-strip,y,rect.right,bottom); y=bottom;
        }
    }
}

// Retail mfc140u RVA 0x113dd0.
// Symbol: ?OnClickPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonGalleryIcon* pIcon) {
    int index=pIcon->m_nIndex;
    if(index==-3) return;
    if(index==-1 || index==-2) {
        pThis->m_nScrollOffset=index==-1?(std::max)(0,pThis->m_nScrollOffset-1):
            (std::min)(pThis->m_nScrollTotal,pThis->m_nScrollOffset+1);
        impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(pThis);
        openmfc::ribbon_side::CallRedraw(pThis);
        return;
    }
    int item=0;
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* icon=GalleryIcon(pThis->m_arIcons[i]);
        if(!icon) continue;
        icon->m_bIsChecked=FALSE;
        if(icon==pIcon) {
            pThis->m_nSelected=item; pIcon->m_bIsChecked=TRUE;
            if(pIcon->m_rect.IsRectEmpty() && pThis->m_nImagesInRow>0) {
                pThis->m_nScrollOffset=(std::min)(pThis->m_nScrollTotal,item/pThis->m_nImagesInRow);
                impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(pThis);
            }
        }
        ++item;
    }
    openmfc::ribbon_side::CallRedraw(pThis);
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_galleryLastSelectedByID[pThis->m_nPaletteID?pThis->m_nPaletteID:pThis->m_nID]=index;
}

// Retail mfc140u RVA 0x1135b0.
// Symbol: ?OnDrawPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    CMFCRibbonGallery* pThis, CDC* pDC, CRect rect, int nIconIndex,
    CMFCRibbonGalleryIcon* pIcon, unsigned long clrText) {
    if(pThis->m_bIsOwnerDraw) return;
    if(!pThis->m_bSmallIcons) rect.InflateRect(-4,-4);
    BOOL disabled=openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x1c8)(pThis);
    impl__Draw_CMFCToolBarImages__QEAAHPEAVCDC__HHHHHHHHE_Z(&pThis->m_imagesPalette,pDC,
        rect.left,rect.top,nIconIndex,FALSE,disabled,FALSE,FALSE,FALSE,255);
}

// Retail ANSI-twin entry RVA 0x115850 (mfc140.dll) sets the argument to TRUE and tail-jumps
// to CMFCRibbonButton::OnKey; the Unicode lookup did not resolve this export. Forward to the
// sibling thunk so this wrapper preserves retail dispatch (the sibling currently returns 0).
// Symbol: ?OnKey@CMFCRibbonGallery@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonGallery__MEAAHH_Z(
    CMFCRibbonGallery* pThis, int /*bIsMenuKey*/) {
    return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
        reinterpret_cast<CMFCRibbonButton*>(pThis), TRUE);
}

// Retail mfc140u RVA 0x114c80.
// Symbol: ?OnRTLChanged@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bIsRTL) {
    impl__Mirror_CMFCToolBarImages__QEAAHXZ(&pThis->m_imagesPalette);
}

// Retail mfc140u RVA 0x114c90.
// Symbol: ?OnSetFocus@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bSet) {
    for(INT_PTR i=pThis->m_arIcons.GetSize();i>0;) {
        auto* icon=GalleryIcon(pThis->m_arIcons[--i]);
        if(icon && icon->m_nIndex==-3) {
            icon->m_bIsFocused=bSet; openmfc::ribbon_side::CallRedraw(icon); return;
        }
    }
}

// Retail mfc140u RVA 0x1141e0.
// Symbol: ?OnShowPopupMenu@CMFCRibbonGallery@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(
    CMFCRibbonGallery* pThis) {
    auto* parent=openmfc::ribbon_side::VSlot<CWnd* (MS_ABI*)(void*)>(pThis,0x158)(pThis);
    if(!parent || !parent->m_hWnd) return;
    auto* ribbon=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    if(!ribbon || !ribbon->m_hWnd) return;
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
    BOOL rtl=(::GetWindowLongPtrW(ribbon->m_hWnd,GWL_EXSTYLE)&WS_EX_LAYOUTRTL)!=0;
    if(pThis->m_arIcons.IsEmpty()) impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(pThis);
    int selected=impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(pThis->m_nPaletteID?pThis->m_nPaletteID:pThis->m_nID);
    if(selected>=0) impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(pThis,selected);
    auto* button=GalleryButtonLook(pThis)?static_cast<CMFCRibbonBaseElement*>(pThis):pThis->m_arIcons[pThis->m_arIcons.GetUpperBound()];
    auto* owner=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(nullptr,nullptr));
    auto* menu=static_cast<CMFCRibbonPanelMenu*>(::operator new(sizeof(CMFCRibbonPanelMenu)));
    try {
        impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(menu,pThis);
    } catch(...) {
        // Retail unwind map RVA 0x378501 deletes the allocation if construction throws.
        ::operator delete(menu);
        throw;
    }
    menu->m_pParentRibbonElement=button; button->m_pPopupMenu=menu;
    menu->m_wndRibbonBar.m_bIsMenuMode=TRUE;
    CRect rect=pThis->m_rect;
    ::MapWindowPoints(parent->m_hWnd,nullptr,reinterpret_cast<POINT*>(&rect),2);
    int iconWidth=GalleryIconSize(pThis).cx+(pThis->m_bSmallIcons?0:8);
    int x=rtl?rect.right:rect.left, y=rect.bottom;
    if(impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) {x=rtl?rect.left:rect.right;y=rect.top;}
    if(!GalleryButtonLook(pThis)) {x=rtl?rect.right:rect.left;y=rect.top+3;}
    int columns=pThis->m_nIconsInRow;
    if(columns<=0) {
        columns=(std::max)(4,button==pThis?4:pThis->m_nPanelColumns);
        if(pThis->m_bSmallIcons) columns=10;
    }
    CSize preferred(columns*iconWidth,0); long long packed; std::memcpy(&packed,&preferred,8);
    impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(&menu->m_wndRibbonBar,packed);
    openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*,CWnd*,int,int,HMENU,BOOL,BOOL)>(menu,0x430)(menu,owner,x,y,nullptr,FALSE,FALSE);
    impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(button,menu);
    pThis->m_bOnBeforeShowItemMenuIsSent=FALSE;
    if(menu->m_bHasBeenResized) impl__TriggerResize_CMFCPopupMenu__QEAAXXZ(menu);
}

// Retail mfc140u RVA 0x113920.
// Symbol: ?RebuildIconLocations@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis) {
    CRect rect=pThis->m_rect;
    CSize size=GalleryIconSize(pThis);
    rect.InflateRect(0,pThis->m_bSmallIcons?0:-4);
    int border=pThis->m_bSmallIcons?0:8, width=size.cx+border, height=size.cy+border;
    int extra=(std::max)(0,(rect.Height()-height*pThis->m_nImagesInColumn)/2);
    int row=0,column=0;
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) {
        auto* icon=GalleryIcon(pThis->m_arIcons[i]);
        if(!icon) continue;
        icon->m_bIsFirstInRow=icon->m_bIsLastInRow=icon->m_bIsFirstInColumn=icon->m_bIsLastInColumn=FALSE;
        icon->m_pParentMenu=pThis->m_pParentMenu;
        if(icon->m_nIndex<0) {
            if(icon->m_nIndex==-1) icon->m_bIsDisabled=pThis->m_nScrollOffset==0;
            else if(icon->m_nIndex==-2) icon->m_bIsDisabled=pThis->m_nScrollOffset>=pThis->m_nScrollTotal;
            continue;
        }
        int visibleRow=row-pThis->m_nScrollOffset;
        if(visibleRow>=0 && visibleRow<pThis->m_nImagesInColumn) {
            int x=rect.left+2+column*width, y=rect.top+extra+visibleRow*height;
            icon->m_rect=CRect(x,y,x+width,y+height);
            icon->m_bIsFirstInRow=column==0;
            icon->m_bIsLastInRow=column==pThis->m_nImagesInRow-1;
            icon->m_bIsFirstInColumn=row==pThis->m_nScrollOffset;
            icon->m_bIsLastInColumn=visibleRow==pThis->m_nImagesInColumn-1;
        } else icon->m_rect.SetRectEmpty();
        if(++column==pThis->m_nImagesInRow) {column=0;++row;}
    }
}

// Retail mfc140u RVA 0x112d80.
// Symbol: ?RedrawIcons@CMFCRibbonGallery@@QEAAXXZ
extern "C" void MS_ABI impl__RedrawIcons_CMFCRibbonGallery__QEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if(pThis->m_pPopupMenu) {
        auto menuBar=openmfc::ribbon_side::VSlot<CWnd* (MS_ABI*)(void*)>(pThis->m_pPopupMenu,0x3a0);
        if(menuBar(pThis->m_pPopupMenu)) {
            ::RedrawWindow(menuBar(pThis->m_pPopupMenu)->m_hWnd,nullptr,nullptr,0x105); return;
        }
    }
    for(INT_PTR i=0;i<pThis->m_arIcons.GetSize();++i) openmfc::ribbon_side::CallRedraw(pThis->m_arIcons[i]);
}

// Retail mfc140u RVA 0x112e40.
// Symbol: ?RemoveAll@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis) {
    for (INT_PTR i=0; i<pThis->m_arIcons.GetSize(); ++i) {
        auto* p=pThis->m_arIcons[i];
        if (p) openmfc::ribbon_side::VSlot<void* (MS_ABI*)(void*,UINT)>(p,8)(p,1);
    }
    pThis->m_arIcons.RemoveAll();
}

CMFCRibbonGallery::CMFCRibbonGallery(UINT id, const wchar_t* text, int smallImage, int large, UINT palette, int width)
    : CMFCRibbonGallery() {
    m_nID = id; SetText(text); m_nSmallImageIndex = smallImage; m_nLargeImageIndex = large;
    if (palette) {
        impl__SetPalette_CMFCRibbonGallery__QEAAXIH_Z(this, palette, width);
        double scale=OpenMfcRibbonImageScale();
        if (scale!=1.) impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&m_imagesPalette,scale);
    }
}

// Retail owner-draw base constructor, 0x112600.
CMFCRibbonGallery::CMFCRibbonGallery(UINT id,const wchar_t* text,int smallImage,int large,CSize icon,int count,BOOL defaultStyle) : CMFCRibbonGallery() {
    m_nID=id; SetText(text); m_nSmallImageIndex=smallImage; m_nLargeImageIndex=large;
    m_bIsOwnerDraw=TRUE; m_bDefaultButtonStyle=defaultStyle; m_nIcons=count;
    *reinterpret_cast<CSize*>(reinterpret_cast<char*>(&m_imagesPalette)+0x68)=icon;
}
