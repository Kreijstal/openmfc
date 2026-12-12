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
// Symbol: ?SelectItem@CMFCRibbonGallery@@QEAAXH@Z
extern "C" void MS_ABI impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(CMFCRibbonGallery* pThis, int nItem) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    g_galleryLastSelectedByID[pThis->GetID()] = nItem;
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
// CMFCRibbonGallery::RemoveItemToolTips() -- retail removes the per-item tooltip CString
// array at +0x480 (releasing its entries); that array is not modeled here.
// TODO(clean-room): transcribed partially -- gallery items are not modeled.
// Symbol: ?RemoveItemToolTips@CMFCRibbonGallery@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveItemToolTips_CMFCRibbonGallery__QEAAXXZ(
    CMFCRibbonGallery* pThis)
{
    if (!pThis) return;
}
// CMFCRibbonGallery::SetGroupName(int, const wchar_t*) -- retail replaces the
// CString name of the group at m_arGroups[nIndex] (+0x2a0/+0x2a8) and, when a
// parent menu button exists, of the corresponding button in the drop-down
// menu. No group state is modeled.
// TODO(clean-room): transcribed partially -- gallery groups are not modeled.
// Symbol: ?SetGroupName@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetGroupName_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int /*nIndex*/, const wchar_t* /*lpszName*/)
{
    if (!pThis) return;
}
// CMFCRibbonGallery::SetItemToolTip(int, const wchar_t*) -- for nonnegative indices, retail
// extends and updates the per-item tooltip CString array (header +0x480, data +0x488, count
// +0x490); negative indices return without changes. That array is not modeled here.
// TODO(clean-room): transcribed partially -- the tooltip array is not modeled.
// Symbol: ?SetItemToolTip@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetItemToolTip_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int /*nIndex*/, const wchar_t* /*lpszToolTip*/)
{
    if (!pThis) return;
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
// CMFCRibbonGallery::SetParentCategory(CMFCRibbonCategory*) -- retail first
// delegates to CMFCRibbonBaseElement::SetParentCategory (not declared in the
// clean-room header) and then propagates the category to every item in the
// gallery. Neither the base setter nor the items are modeled.
// TODO(clean-room): transcribed partially -- the base element setter and the
// gallery items are not modeled.
// Symbol: ?SetParentCategory@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonCategory* /*pCategory*/)
{
    if (!pThis) return;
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
// Stub: at mfc140u RVA 0x112960 retail does this only while m_bBuilt (+0x4e0) is false:
// it appends the image group, updates palette/group state, then removes existing icon objects.
// Those members are not modeled here; the already-built path returns without doing this work.
// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WAEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, CMFCToolBarImages* pImages) {
    (void)pThis; (void)lpszGroupName; (void)pImages;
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

// Stub: at mfc140u RVA 0x1127e0, a non-null name and an unbuilt gallery are required; retail
// loads the bitmap resource and delegates to the image-group overload, which clears existing icon
// objects. This entry does not rebuild icon locations; the resource-backed members are not modeled.
// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WIH@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WIH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, unsigned int uiImagesPaletteResID,
    int cxPaletteImage) {
    (void)pThis; (void)lpszGroupName; (void)uiImagesPaletteResID; (void)cxPaletteImage;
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

// Stub: mfc140u entry RVA 0x1149a0 checks the final gallery icon through its virtual state
// query and otherwise delegates to a base routine; the icon array and base dispatch are unavailable.
// Symbol: ?GetDroppedDown@CMFCRibbonGallery@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonGallery__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    (void)pThis;
    return nullptr;
}

// Stub: mfc140u RVA 0x112bd0 returns the group-name CString data after checking the index
// against the array at +0x2a0/+0x2a8; an invalid index follows retail's failure path, not a null
// return. The group-name array is not modeled.
// Symbol: ?GetGroupName@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetGroupName_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nGroupIndex) {
    (void)pThis; (void)nGroupIndex;
    return nullptr;
}

// Stub: mfc140u RVA 0x113d20 delegates to the base highlighted query when gallery-mode checks
// fail; otherwise it searches the icon array through each icon's highlighted query. The icon
// array and mode fields are unavailable.
// Symbol: ?GetHighlighted@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    (void)pThis;
    return nullptr;
}

// Stub: mfc140u entry RVA 0x114800 selects a CString from the icon index, using gallery text
// for the three special indices and a constant string otherwise; that text state is not modeled.
// Symbol: ?GetIconDescription@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconDescription_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
    (void)pThis; (void)pIcon;
    return pResult;
}

// Retail mfc140u RVA 0x114c70.
// Symbol: ?GetIconSize@CMFCRibbonGallery@@MEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetIconSize_CMFCRibbonGallery__MEBA_AVCSize__XZ(
    const CMFCRibbonGallery* pThis, CSize* pResult) {
    *pResult=pThis->m_imagesPalette.GetImageSize();
    return pResult;
}

// Stub: mfc140u RVA 0x114680 selects a tooltip using the special-icon index, per-item tooltip
// array (+0x488/+0x490), and fallback resource labels; those members and their ownership are not
// modeled.
// Symbol: ?GetIconToolTip@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconToolTip_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
    (void)pThis; (void)pIcon;
    return pResult;
}

// Stub: mfc140u RVA 0x114640 returns the selected tooltip from +0x488 when the index is in
// range (+0x490); negative or out-of-range indices return null. That array is absent here.
// Symbol: ?GetItemToolTip@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetItemToolTip_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nItemIndex) {
    (void)pThis; (void)nItemIndex;
    return nullptr;
}

// Stub: mfc140u RVA 0x114ad0 delegates to CMFCRibbonButton::GetKeyTipRect when gallery
// flags/count do not permit custom handling; otherwise it uses the sizing vtable slot, inherited
// rectangle, and final special icon's rect. The required layout and geometry are unavailable.
// Symbol: ?GetKeyTipRect@CMFCRibbonGallery@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonGallery__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonGallery* pThis, CRect* pResult, CDC* pDC, int bIsMenu) {
    (void)pThis; (void)pDC; (void)bIsMenu;
    return pResult;
}

// Stub: mfc140u entry RVA 0x114880 appends the button subitems at +0x250/+0x258 and gallery
// icons (excluding the final three special entries) to the supplied CArray; those arrays are absent.
// Symbol: ?GetMenuItems@CMFCRibbonGallery@@IEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonGallery* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arButtons) {
    (void)pThis; (void)arButtons;
}

// Stub: mfc140u entry RVA 0x114960 asks the regular-size vtable slot and adds 8 to its height
// when +0x4d4 is zero; the layout and sizing dispatch are not available.
// Symbol: ?GetMenuRowHeight@CMFCRibbonGallery@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuRowHeight_CMFCRibbonGallery__IEBAHXZ(
    const CMFCRibbonGallery* pThis) {
    (void)pThis;
    return 0;
}

// Stub: mfc140u RVA 0x113cb0 scans the icon array and returns the first icon whose virtual
// pressed query is non-null (or null if none); that array is not represented here.
// Symbol: ?GetPressed@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    (void)pThis;
    return nullptr;
}

// Stub: mfc140u RVA 0x113b90 returns the gallery itself on its mode/virtual-query bypass paths;
// otherwise it hit-tests icon rectangles using the packed CPoint and returns a matching icon or
// null. The icon collection and gallery geometry are not modeled.
// Symbol: ?HitTest@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonGallery* pThis, long long point) {
    (void)pThis; (void)point;
    return nullptr;
}

// Stub: mfc140u RVA 0x113320 first calls CMFCRibbonButton::OnAfterChangeRect, then conditionally
// recomputes palette dimensions and icon rectangles (or clears the row/column counts) and rebuilds
// icon state. The required image/icon members are absent.
// Symbol: ?OnAfterChangeRect@CMFCRibbonGallery@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonGallery__UEAAXPEAVCDC___Z(
    CMFCRibbonGallery* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
}

// Stub: mfc140u entry RVA 0x113dd0 handles special icon indices, updates selection, and routes
// palette-click behavior through gallery/menu state; those states and dispatch paths are absent.
// Symbol: ?OnClickPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonGalleryIcon* pIcon) {
    (void)pThis; (void)pIcon;
}

// Stub: mfc140u RVA 0x1135b0 draws only on the unbuilt path, checks +0x4d4, calls a gallery
// vtable slot, and dispatches rendering through the image-list member at +0x2e8. Those members
// and palette state are not modeled.
// Symbol: ?OnDrawPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    CMFCRibbonGallery* pThis, CDC* pDC, CRect rect, int nIconIndex,
    CMFCRibbonGalleryIcon* pIcon, unsigned long clrText) {
    (void)pThis; (void)pDC; (void)rect; (void)nIconIndex; (void)pIcon; (void)clrText;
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

// Stub: the Unicode name lookup did not resolve this export. Its ANSI twin entry RVA 0x115a10
// forwards bIsRTL to the embedded image-list object at +0x2e8, which is not modeled.
// Symbol: ?OnRTLChanged@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bIsRTL) {
    (void)pThis; (void)bIsRTL;
}

// Stub: the Unicode name lookup did not resolve this export. Its ANSI twin entry RVA 0x115a20
// walks the icon array and updates focus state on the special icon; the array is not modeled.
// Symbol: ?OnSetFocus@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bSet) {
    (void)pThis; (void)bSet;
}

// Stub: the Unicode name lookup did not resolve this export. Its ANSI twin entry RVA 0x114f70
// sets up a popup-menu object from gallery geometry, icon arrays, and menu state absent here.
// Symbol: ?OnShowPopupMenu@CMFCRibbonGallery@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(
    CMFCRibbonGallery* pThis) {
    (void)pThis;
}

// Stub: the Unicode name lookup did not resolve this export. Its ANSI twin entry RVA 0x1146b0
// lays out icon rectangles and special icons from gallery/image geometry that is not modeled.
// Symbol: ?RebuildIconLocations@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis) {
    (void)pThis;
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
