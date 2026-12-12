#include "detail/RibbonRetailVtables.h"
// CMFCRibbonColorButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <array>
#include <algorithm>
#include <memory>
#include <type_traits>

// These are existing method thunks, not C++ member calls: CString storage in the
// retail object is manipulated through its CSimpleStringT/CStringT exports.
extern "C" void MS_ABI impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* psz);
extern "C" int MS_ABI impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
    void* pThis, wchar_t ch);
extern "C" void* MS_ABI impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
    void* pThis);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int index);


namespace {
template<class R, class... A> R ColorCall(void* p, size_t slot, A... args) {
    return reinterpret_cast<R (MS_ABI*)(void*, A...)>((*static_cast<void***>(p))[slot/8])(p,args...);
}
using ColorList=CList<unsigned long,unsigned long>;
using ColorPeers=CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*&>;
}
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(CMFCRibbonGallery*,const wchar_t*,int);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonGallery*,const CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonBar*,UINT,ColorPeers&);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(CMFCRibbonGallery*,CMFCRibbonGalleryIcon*);
extern "C" void MS_ABI impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(void*,unsigned long);


extern "C" void MS_ABI impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(CMFCRibbonButton*,CDC*,int,const CRect*);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*,const RECT*,unsigned long,unsigned long);
extern "C" void MS_ABI impl__DrawRect_CDrawingManager__QEAAXAEBVCRect__KK_Z(void*,const CRect*,unsigned long,unsigned long);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(CMFCRibbonGallery*);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButton*,CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(void*,const void*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*,int);
extern "C" void* MS_ABI impl___0CMFCColorDialog__QEAA_KKPEAVCWnd__PEAUHPALETTE_____Z(void*,int,int,void*,void*);
extern "C" void MS_ABI impl___1CMFCColorDialog__UEAA_XZ(void*);
extern "C" INT_PTR MS_ABI impl__DoModal_CDialog__UEAA_JXZ(CDialog*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ();
extern void* const g_retailVft_CMFCRibbonButton[162];
namespace {
struct ColorGlobalLayout {
 int initialized; unsigned char beforeShadow[0x64-4]; unsigned long barShadow;
 unsigned char beforeColorsIcon[0x198-0x68]; HICON colorsIcon;
};
static_assert(offsetof(ColorGlobalLayout,barShadow)==0x64);
static_assert(offsetof(ColorGlobalLayout,colorsIcon)==0x198);
ColorGlobalLayout& ColorGlobals() {
 auto& data=*reinterpret_cast<ColorGlobalLayout*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
 if (!data.initialized) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data); data.initialized=1; }
 return data;
}
struct ColorDialogLayout {
    unsigned char base[0x194]; unsigned long newColor; unsigned char tail[0xf08-0x198];
};
static_assert(offsetof(ColorDialogLayout,newColor)==0x194);
static_assert(sizeof(ColorDialogLayout)==0xf08);
struct DrawingManagerLayout { void* vptr; CDC* dc; };
static_assert(offsetof(DrawingManagerLayout,dc)==8);
static_assert(sizeof(DrawingManagerLayout)==0x10);
struct PaletteImageLayout { unsigned char prefix[0x68]; CSize size; };
static_assert(offsetof(PaletteImageLayout,size)==0x68);
CSize& PaletteSize(CMFCToolBarImages& images) { return reinterpret_cast<PaletteImageLayout*>(&images)->size; }
const CSize& PaletteSize(const CMFCToolBarImages& images) { return reinterpret_cast<const PaletteImageLayout*>(&images)->size; }
struct ColorMenuLayout { CMFCRibbonButton base; CMFCRibbonColorButton* owner; int type; };
static_assert(offsetof(ColorMenuLayout,owner)==0x270);
static_assert(offsetof(ColorMenuLayout,type)==0x278);
static_assert(sizeof(ColorMenuLayout)==0x280);
const RECT* ColorRect(const CRect* r) { return reinterpret_cast<const RECT*>(r); }
RECT* ColorRect(CRect* r) { return reinterpret_cast<RECT*>(r); }
// Retail internal helpers 0xf37a0 and 0xf3800.
void MS_ABI CopyColorMenu(void* dest,void* source) {
 impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(dest,source);
 auto* d=static_cast<ColorMenuLayout*>(dest); auto* src=static_cast<ColorMenuLayout*>(source);
 d->base.m_bIsChecked=ColorCall<int>(source,0x1d0); d->owner=src->owner; d->type=src->type;
}
void MS_ABI DrawColorMenu(void* self,CDC* dc) {
 auto* p=static_cast<ColorMenuLayout*>(self); CRect rect=p->base.m_rect;
 if (::IsRectEmpty(ColorRect(&rect))) return;
 auto* vm=CMFCVisualManager::GetInstance();
 int margin=ColorCall<int>(vm,0x5c8);
 CSize image; impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&image);
 int width=image.cx+2+2*margin;
 unsigned long text=ColorCall<unsigned long>(self,0x4f0,dc), old=0xffffffffUL;
 if (p->base.m_bIsDisabled) {
  if (text==0xffffffffUL) text=ColorCall<unsigned long>(CMFCVisualManager::GetInstance(),0x198);
  old=ColorCall<unsigned long>(dc,0x70,text);
 } else if (text!=0xffffffffUL) old=ColorCall<unsigned long>(dc,0x70,text);
 CRect label=rect; label.left+=width+3;
 ::InflateRect(ColorRect(&label),-p->base.m_szMargin.cx,-p->base.m_szMargin.cx);
 const wchar_t* str=p->base.m_strText;
 ColorCall<int>(dc,0xe0,str,p->base.m_strText.GetLength(),&label,0x8024u);
 if (old!=0xffffffffUL) ColorCall<void>(dc,0x70,old);
 if (p->type==2) {
  HICON& icon=ColorGlobals().colorsIcon;
  if (!icon) icon=static_cast<HICON>(::LoadImageW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(0x42d1),RT_GROUP_ICON),MAKEINTRESOURCEW(0x42d1),IMAGE_ICON,16,16,LR_SHARED));
  ::DrawIconEx(static_cast<HDC>(dc->m_hDC),rect.left+(width-16)/2,rect.top+(rect.Height()-16)/2,icon,16,16,0,nullptr,DI_NORMAL);
 } else if (p->type==1) {
  rect.right=rect.left+width; ::InflateRect(ColorRect(&rect),-2,-2);
  int side=std::min(rect.Width(),rect.Height()); rect.left+=(rect.Width()-side)/2; rect.top+=(rect.Height()-side)/2; rect.right=rect.left+side; rect.bottom=rect.top+side;
  ColorCall<void>(p->owner,0x558,dc,&rect,-1,static_cast<void*>(nullptr),0xffffffffUL);
 }
}
void* MS_ABI DeleteColorMenu(void* self,unsigned flags) {
 static_cast<CMFCRibbonButton*>(self)->CMFCRibbonButton::~CMFCRibbonButton();
 // Retail 0xd7eb4: flag 0x4 selects the no-op at 0x27d0 instead of free.
 if ((flags&5)==1) ::operator delete(self); return self;
}
ColorMenuLayout* MakeColorMenu(CMFCRibbonColorButton* owner,const wchar_t* label,int type,int checked) {
 auto* p=static_cast<ColorMenuLayout*>(::operator new(sizeof(ColorMenuLayout)));
 // Retail factory unwind map 0x378501 frees storage on construction failure.
 auto freeStorage=[](void* storage) { ::operator delete(storage); };
 std::unique_ptr<void,decltype(freeStorage)> allocation(p,freeStorage);
 new(&p->base) CMFCRibbonButton();
 auto destroyBase=[](CMFCRibbonButton* base) { base->CMFCRibbonButton::~CMFCRibbonButton(); };
 std::unique_ptr<CMFCRibbonButton,decltype(destroyBase)> base(&p->base,destroyBase);
 p->base.SetText(label); p->base.m_nID=0;
 p->base.m_nSmallImageIndex=p->base.m_nLargeImageIndex=-1;
 p->base.m_bIsChecked=checked; p->owner=owner; p->type=type;
 static const auto table=[] { std::array<void*,162> t; std::copy_n(g_retailVft_CMFCRibbonButton,162,t.begin());
 t[0]=reinterpret_cast<void*>(&impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ);
 t[1]=reinterpret_cast<void*>(&DeleteColorMenu); t[0x2e0/8]=reinterpret_cast<void*>(&CopyColorMenu); t[0x308/8]=reinterpret_cast<void*>(&DrawColorMenu); return t; }();
 *reinterpret_cast<void* const**>(p)=table.data();
 base.release(); allocation.release(); return p;
}
}

// Retail RVA 0xf3b50: the internal popup item must retain its derived vtable when cloned.
// Symbol: ?CreateObject@CMFCRibbonColorMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonColorMenuButton__SAPEAVCObject__XZ() {
    return reinterpret_cast<CObject*>(MakeColorMenu(nullptr,L"",0,FALSE));
}

// Retail mfc140u RVA 0xf3f70.
extern double OpenMfcRibbonImageScale();
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(void*, long long);

// Retail mfc140u RVA 0xf3f70.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHHHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHHHK_Z(
    void* pThis, int id, const wchar_t* text, int simpleLook, int smallIndex, int largeIndex, COLORREF color) {
    auto* p=new(pThis) CMFCRibbonColorButton();
    p->m_nID=id; p->SetText(text); p->m_nSmallImageIndex=smallIndex; p->m_nLargeImageIndex=largeIndex;
    p->m_bSimpleButtonLook=simpleLook; p->m_Color=color; return p;
}

// Retail mfc140u RVA 0xf3df0.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHK_Z(
    void* pThis, UINT id, const wchar_t* text, int smallIndex, COLORREF color) {
    auto* p = new(pThis) CMFCRibbonColorButton();
    p->m_nID = id; p->SetText(text); p->m_nSmallImageIndex = smallIndex; p->m_Color = color;
    return p;
}

// Retail mfc140u RVA 0xf3c30.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonColorButton();
}

// Retail mfc140u RVA 0xf41b0.
// Symbol: ??1CMFCRibbonColorButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonColorButton__UEAA_XZ(void* pThis) { static_cast<CMFCRibbonColorButton*>(pThis)->CMFCRibbonColorButton::~CMFCRibbonColorButton(); }

// Symbol: ?AddColorsGroup@CMFCRibbonColorButton@@QEAAXPEB_WAEBV?$CList@KK@@H@Z
extern "C" void MS_ABI impl__AddColorsGroup_CMFCRibbonColorButton__QEAAXPEB_WAEBV__CList_KK__H_Z(
    void* pThis, const wchar_t* name, const void* colors, int contiguousColumns) {
    // Retail RVA 0xf52d0.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    const auto& list=*static_cast<const ColorList*>(colors);
    if (list.IsEmpty()) return;
    if (!p->m_bHasGroups) {
        p->m_Colors.RemoveAll(); p->m_arContColumnsRanges.RemoveAll();
        ColorCall<void>(p,0x510);
    }
    int first=static_cast<int>(p->m_Colors.GetSize());
    auto pos=list.GetHeadPosition();
    while (pos != ColorList::POSITION()) p->m_Colors.Add(list.GetNext(pos));
    impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(p,name?name:L"",static_cast<int>(list.GetCount()));
    if (contiguousColumns) p->m_arContColumnsRanges.Add((first&0xffff) | ((static_cast<long long>(p->m_Colors.GetSize()-1)&0xffff)<<16));
    p->m_bHasGroups=TRUE;
}

// RVA 0xf4100 (mfc140u) initializes color/flag defaults and delegates remaining
// array and size initialization to internal helpers; the gallery/base layout is
// not modeled.
// Symbol: ?CommonInit@CMFCRibbonColorButton@@IEAAXXZ
extern "C" int MS_ABI impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(void*, void*);
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonColorButton__IEAAXXZ(void* pThis) {
    auto* p = static_cast<CMFCRibbonColorButton*>(pThis);
    p->m_ColorAutomatic = 0; p->m_ColorHighlighted = COLORREF(-1);
    p->m_bIsAutomaticButtonOnTop = TRUE; p->m_bIsAutomaticButtonBorder = FALSE;
    p->m_bIsDefaultCommand = TRUE; p->m_bIsOwnerDraw = TRUE; p->m_bDefaultButtonStyle = FALSE;
    p->m_bIsButtonMode = TRUE; p->m_bSmallIcons = TRUE; p->m_nIconsInRow = 5;
    p->m_bIsAutomaticButton = p->m_bIsOtherButton = p->m_bHasGroups = p->m_bSimpleButtonLook = FALSE;
    p->m_Colors.RemoveAll();
    impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(nullptr, &p->m_Colors);
    p->m_pOtherButton = p->m_pAutoButton = nullptr;
        CSize box(22,22); long long packed; std::memcpy(&packed,&box,sizeof(packed));
    impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(p,packed);
}

// Symbol: ?CopyFrom@CMFCRibbonColorButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonColorButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* source) {
    // Retail RVA 0xf48d0: copy the base before checking the source class.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    auto* src=static_cast<const CMFCRibbonColorButton*>(source);
    impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(p,src);
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(src,impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ())) return;
    p->m_Color=src->m_Color; p->m_ColorAutomatic=src->m_ColorAutomatic;
    p->m_Colors.RemoveAll(); p->m_DocumentColors.RemoveAll(); p->m_arContColumnsRanges.RemoveAll();
    for (INT_PTR i=0;i<src->m_Colors.GetSize();++i) p->m_Colors.Add(src->m_Colors[i]);
    for (INT_PTR i=0;i<src->m_DocumentColors.GetSize();++i) p->m_DocumentColors.Add(src->m_DocumentColors[i]);
    for (INT_PTR i=0;i<src->m_arContColumnsRanges.GetSize();++i) p->m_arContColumnsRanges.Add(src->m_arContColumnsRanges[i]);
    p->m_bIsAutomaticButton=src->m_bIsAutomaticButton; p->m_bIsAutomaticButtonOnTop=src->m_bIsAutomaticButtonOnTop;
    p->m_bIsAutomaticButtonBorder=src->m_bIsAutomaticButtonBorder; p->m_bIsOtherButton=src->m_bIsOtherButton;
    p->m_strAutomaticButtonLabel=src->m_strAutomaticButtonLabel; p->m_strAutomaticButtonToolTip=src->m_strAutomaticButtonToolTip;
    p->m_strOtherButtonLabel=src->m_strOtherButtonLabel; p->m_strOtherButtonToolTip=src->m_strOtherButtonToolTip;
    p->m_strDocumentColorsLabel=src->m_strDocumentColorsLabel; p->m_bHasGroups=src->m_bHasGroups;
    p->m_sizeBox=src->m_sizeBox; p->m_bSimpleButtonLook=src->m_bSimpleButtonLook;
    PaletteSize(p->m_imagesPalette)=PaletteSize(src->m_imagesPalette);
}

// Retail mfc140u RVA 0xf3be0.
// Symbol: ?CreateObject@CMFCRibbonColorButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonColorButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonColorButton();
}

// Symbol: ?DrawImage@CMFCRibbonColorButton@@MEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonColorButton__MEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    void* pThis, void* pDC, int imageType, const void* rectImage) {
    // Retail RVA 0xf42d0.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis); auto* dc=static_cast<CDC*>(pDC);
    CRect image=*static_cast<const CRect*>(rectImage);
    if (p->m_bSimpleButtonLook) { impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(p,dc,imageType,&image); return; }
    CRect bar=image; double scale=OpenMfcRibbonImageScale();
    int height=scale==1.?5:static_cast<int>(scale*5);
    bar.top=bar.bottom-height+1;
    if (!(p->m_rect.Width()&1)) { ++bar.left; ++bar.right; }
    ::OffsetRect(ColorRect(&image),0,-1);
    impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(p,dc,imageType,&image);
    unsigned long color=ColorCall<int>(p,0x1c8)?ColorGlobals().barShadow:(p->m_Color==0xffffffffUL?p->m_ColorAutomatic:p->m_Color);
    unsigned long border=p->m_bIsAutomaticButtonBorder && p->m_Color==0xffffffffUL?0xc5c5c5:0xffffffffUL;
    if (CMFCToolBarImages::m_bIsDrawOnGlass) {
        ::InflateRect(ColorRect(&bar),-1,-1);
        DrawingManagerLayout manager{nullptr,dc};
        impl__DrawRect_CDrawingManager__QEAAXAEBVCRect__KK_Z(&manager,&bar,color,border);
    } else {
        // Retail 0xf44aa assembles PALETTERGB from the three color bytes.
        HBRUSH brush=::CreateSolidBrush((color&0x00ffffffUL)|0x02000000UL);
        if (!brush) AfxThrowResourceException(); // CBrush constructor, 0x2a409f.
        auto deleteBrush=[](HBRUSH handle) { ::DeleteObject(handle); };
        std::unique_ptr<std::remove_pointer_t<HBRUSH>,decltype(deleteBrush)> brushGuard(brush,deleteBrush);
        ::FillRect(static_cast<HDC>(dc->m_hDC),ColorRect(&bar),brush);
        if (border!=0xffffffffUL) impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc,ColorRect(&bar),border,border);
    }
}

// Retail mfc140u RVA 0xf4760.
// Symbol: ?EnableAutomaticButton@CMFCRibbonColorButton@@QEAAXPEB_WKH0HH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCRibbonColorButton__QEAAXPEB_WKH0HH_Z(
    void* pThis, const wchar_t* label, unsigned long colorAutomatic,
    int enable, const wchar_t* toolTip, int onTop, int drawBorder) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    const wchar_t* effectiveLabel = label ? label : L"";
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strAutomaticButtonLabel, effectiveLabel);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strAutomaticButtonToolTip, toolTip ? toolTip : effectiveLabel);
    impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
        &self->m_strAutomaticButtonToolTip, L'&');
    self->m_ColorAutomatic = static_cast<std::uint32_t>(colorAutomatic);
    self->m_bIsAutomaticButton = enable;
    self->m_bIsAutomaticButtonOnTop = onTop;
    self->m_bIsAutomaticButtonBorder = drawBorder;
}

// Retail mfc140u RVA 0xf4830.
// Symbol: ?EnableOtherButton@CMFCRibbonColorButton@@QEAAXPEB_W0@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCRibbonColorButton__QEAAXPEB_W0_Z(
    void* pThis, const wchar_t* label, const wchar_t* toolTip) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    self->m_bIsOtherButton = label != nullptr;
    const wchar_t* effectiveLabel = label ? label : L"";
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strOtherButtonLabel, effectiveLabel);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strOtherButtonToolTip, toolTip ? toolTip : effectiveLabel);
    impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
        &self->m_strOtherButtonToolTip, L'&');
}

// Retail mfc140u RVA 0xf5280.
// Symbol: ?GetColorByIndex@CMFCRibbonColorButton@@IEBAKH@Z
extern "C" unsigned long MS_ABI impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(
    const void* pThis, int index) {
    const auto* self = static_cast<const CMFCRibbonColorButton*>(pThis);
    if (index < 0) return 0xffffffffUL;
    if (static_cast<std::int64_t>(index) < self->m_Colors.GetSize()) {
        return self->m_Colors.GetData()[index];
    }
    const std::int64_t documentIndex =
        static_cast<std::int64_t>(index) - self->m_Colors.GetSize();
    if (documentIndex >= self->m_DocumentColors.GetSize()) return 0xffffffffUL;
    return self->m_DocumentColors.GetData()[documentIndex];
}

// Retail mfc140u RVA 0xf4bd0.
// Symbol: ?GetHighlightedColor@CMFCRibbonColorButton@@QEBAKXZ
extern "C" unsigned long MS_ABI impl__GetHighlightedColor_CMFCRibbonColorButton__QEBAKXZ(
    const void* pThis) {
    return static_cast<const CMFCRibbonColorButton*>(pThis)->m_ColorHighlighted;
}

// RVA 0xf5640 (mfc140u) maps the icon index to a color, looks up the color-name
// table or formats an RGB fallback, and otherwise delegates to the base tooltip.
// The color-name table and full CString/base-gallery behavior are unavailable;
// this conservative stub constructs an empty CString result.
// Symbol: ?GetIconToolTip@CMFCRibbonColorButton@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" void* MS_ABI impl__GetIconToolTip_CMFCRibbonColorButton__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    void* pRet, const void* /*pThis*/, const void* /*pIcon*/) {
    return impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(pRet);
}

// Retail mfc140u RVA 0xf5610.
// Symbol: ?NotifyHighlightListItem@CMFCRibbonColorButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonColorButton__MEAAXH_Z(
    void* pThis, int index) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    self->m_ColorHighlighted = static_cast<std::uint32_t>(
        impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(pThis, index));
    impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
        static_cast<CMFCRibbonBaseElement*>(pThis), index);
}

// Symbol: ?OnClickPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    void* pThis, void* icon) {
    // Retail RVA 0xf5240.
    auto color=impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(pThis,static_cast<CMFCRibbonGalleryIcon*>(icon)->m_nIndex);
    if (color!=0xffffffffUL) impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(pThis,color);
    impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(static_cast<CMFCRibbonGallery*>(pThis),static_cast<CMFCRibbonGalleryIcon*>(icon));
}

// Symbol: ?OnClickPaletteSubItem@CMFCRibbonColorButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonColorButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    void* pThis, void* button, void* menuBar) {
    // Retail RVA 0xf5120: compare each popup clone's original element.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    auto* original=static_cast<CMFCRibbonButton*>(button)->m_pOriginal;
    if (original && original==p->m_pOtherButton) {
        auto* target=p->m_pOriginal?static_cast<CMFCRibbonColorButton*>(p->m_pOriginal):p;
        ColorCall<void>(p,0x340);
        auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(p);
        alignas(8) ColorDialogLayout dialog;
        impl___0CMFCColorDialog__QEAA_KKPEAVCWnd__PEAUHPALETTE_____Z(&dialog,p->m_Color,0,bar,nullptr);
        // Retail unwind map 0x37e7b5 destroys the completed dialog on every exit.
        std::unique_ptr<void,decltype(&impl___1CMFCColorDialog__UEAA_XZ)> cleanup(&dialog,&impl___1CMFCColorDialog__UEAA_XZ);
        if (impl__DoModal_CDialog__UEAA_JXZ(reinterpret_cast<CDialog*>(&dialog))==IDOK) {
            auto color=dialog.newColor;
            impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(target,color);
            impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(target,0);
        }
        return TRUE;
    }
    if (original && original==p->m_pAutoButton) {
        impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(p,0xffffffffUL);
        impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(p,1);
    }
    return FALSE;
}

// Symbol: ?OnDrawPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    void* pThis, void* pDC, const void* rect, int iconIndex,
    void* icon, unsigned long textColor) {
    // Retail RVA 0xf4c70.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis); auto* i=static_cast<CMFCRibbonGalleryIcon*>(icon);
    CRect box=*static_cast<const CRect*>(rect);
    int edge=p->m_arContColumnsRanges.GetSize()>0?0:2, top=1,bottom=1,highlight=0,checked;
    unsigned long color;
    if (!i) { color=p->m_ColorAutomatic; checked=p->m_Color==0xffffffffUL; edge=2; }
    else {
        color=impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(p,iconIndex); checked=p->m_Color==color;
        highlight=ColorCall<int>(i,0x1b0);
        bool contiguous=false;
        if (iconIndex<p->m_Colors.GetSize()) for (INT_PTR n=0;n<p->m_arContColumnsRanges.GetSize();++n) {
            auto range=p->m_arContColumnsRanges[n];
            if (iconIndex>=(range&0xffff) && iconIndex<=((range>>16)&0xffff)) { contiguous=true; break; }
        }
        if (contiguous) {
            edge=0; top=bottom=0;
            if (i->m_bIsFirstInColumn) { ++box.top; top=1; }
            if (i->m_bIsLastInColumn) { --box.bottom; bottom=1; }
        } else if (p->m_arContColumnsRanges.GetSize()>0) --box.bottom;
    }
    ::InflateRect(ColorRect(&box),-2,-edge);
    auto* vm=CMFCVisualManager::GetInstance();
    ColorCall<void>(vm,0x5a0,static_cast<CDC*>(pDC),p,icon,color,&box,top,bottom,highlight,checked,0);
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonColorButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ(void* pThis) {
    // Retail RVA 0xf4e30.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis); p->m_ColorHighlighted=0xffffffffUL;
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(p);
    for (INT_PTR n=0;n<p->m_arSubItems.GetSize();) {
        auto* item=p->m_arSubItems[n];
        if (item && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(item,impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ())) {
            ColorCall<void*>(item,8,1u); p->m_arSubItems.RemoveAt(n);
        } else ++n;
    }
    if (!p->m_bHasGroups) { ColorCall<void>(p,0x510); impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(p,L"",static_cast<int>(p->m_Colors.GetSize())); }
    int documents=static_cast<int>(p->m_DocumentColors.GetSize());
    if (documents>0) impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(p,p->m_strDocumentColorsLabel,documents);
    if (p->m_bIsOtherButton) {
        auto* item=MakeColorMenu(p,p->m_strOtherButtonLabel,2,0); p->m_pOtherButton=&item->base;
        ColorCall<void>(item,0x1a0,static_cast<const wchar_t*>(p->m_strOtherButtonToolTip)); item->base.m_bIsOnPaletteTop=FALSE;
        impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(p,&item->base,0);
    }
    if (p->m_bIsAutomaticButton) {
        auto* item=MakeColorMenu(p,p->m_strAutomaticButtonLabel,1,p->m_Color==0xffffffffUL); p->m_pAutoButton=&item->base;
        ColorCall<void>(item,0x1a0,static_cast<const wchar_t*>(p->m_strAutomaticButtonToolTip)); item->base.m_bIsOnPaletteTop=p->m_bIsAutomaticButtonOnTop;
        impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(p,&item->base,0);
    }
    CSize size=p->m_sizeBox;
    if (p->m_bHasGroups && p->m_arContColumnsRanges.GetSize()>0) size.cy-=3;
    PaletteSize(p->m_imagesPalette)=size;
    impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(p);
    if (documents>0) { p->m_arGroupNames.RemoveAt(p->m_arGroupNames.GetSize()-1); p->m_arGroupLen.RemoveAt(p->m_arGroupLen.GetSize()-1); p->m_nIcons-=documents; }
}

// Retail mfc140u RVA 0xf5430.
// Symbol: ?RemoveAllColorGroups@CMFCRibbonColorButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllColorGroups_CMFCRibbonColorButton__QEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonColorButton*>(pThis);
    p->m_Colors.RemoveAll(); p->m_arContColumnsRanges.RemoveAll(); p->m_bHasGroups = FALSE;
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
}

// Retail mfc140u RVA 0xf46b0.
// Symbol: ?SetACCData@CMFCRibbonColorButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonColorButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    if (!pThis || !pData) return FALSE;

    (void)impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        static_cast<CMFCRibbonButton*>(pThis), pParent, *pData);

    const auto color = static_cast<const CMFCRibbonColorButton*>(pThis)->m_Color;
    wchar_t rgb[32];
    std::swprintf(rgb, sizeof(rgb) / sizeof(rgb[0]), L"RGB(%u, %u, %u)",
        color & 0xffu, (color >> 8) & 0xffu, (color >> 16) & 0xffu);
    pData->m_nAccRole = 0x3a;
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&pData->m_strAccValue, rgb);
    return TRUE;
}

// The Unicode symbol is absent from the --u map; the ANSI twin at RVA 0xf6070
// (mfc140) scales CSize using module DPI state, writes +0x5d0 and updates gallery
// sizing fields at +0x350/+0x354. The DPI state and gallery sizing path are not
// modeled here.
// Symbol: ?SetColorBoxSize@CMFCRibbonColorButton@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(
    void* pThis, long long sizeBox) {

    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    CSize size; std::memcpy(&size,&sizeBox,sizeof(size));
    double scale=OpenMfcRibbonImageScale();
    if (scale!=1.) { size.cx=static_cast<int>(size.cx*scale+.5); size.cy=static_cast<int>(size.cy*scale+.5); }
    p->m_sizeBox=size;
    if (p->m_bHasGroups && p->m_arContColumnsRanges.GetSize()>0) size.cy-=3;
    PaletteSize(p->m_imagesPalette)=size;
}

// Symbol: ?SetDocumentColors@CMFCRibbonColorButton@@QEAAXPEB_WAEAV?$CList@KK@@@Z
extern "C" void MS_ABI impl__SetDocumentColors_CMFCRibbonColorButton__QEAAXPEB_WAEAV__CList_KK___Z(
    void* pThis, const wchar_t* label, void* colors) {
    // Retail RVA 0xf4be0; a null label is a single space.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&p->m_strDocumentColorsLabel,label?label:L" ");
    p->m_DocumentColors.RemoveAll();
    auto& list=*static_cast<ColorList*>(colors); auto pos=list.GetHeadPosition();
    while (pos!=ColorList::POSITION()) p->m_DocumentColors.Add(list.GetNext(pos));
}

// Symbol: ?SetPalette@CMFCRibbonColorButton@@QEAAXPEAVCPalette@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonColorButton__QEAAXPEAVCPalette___Z(
    void* pThis, void* palette) {
    // Retail RVA 0xf4b70.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    if (p->m_bHasGroups) return;
    if (palette) impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(p,0x0000001000000010LL);
    p->m_Colors.RemoveAll();
    impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(palette,&p->m_Colors);
}

// Symbol: ?UpdateColor@CMFCRibbonColorButton@@QEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(
    void* pThis, unsigned long color) {
    // Retail RVA 0xf4530.
    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    if (p->m_Color==color) return;
    p->m_Color=color;
    auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(p);
    if (bar) {
        ColorPeers peers;
        impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(bar,p->m_nID,peers);
        for (INT_PTR i=0;i<peers.GetSize();++i) {
            auto* peer=peers[i];
            if (peer && peer!=p && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(peer,impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ())) {
                static_cast<CMFCRibbonColorButton*>(peer)->m_Color=color; ColorCall<void>(peer,0x380);
            }
        }
    }
    if (p->m_pParentMenu) {
        if (p->m_pParentMenu->m_bIsFloaty) {
            auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(p->m_pParentMenu->m_hWnd));
            if (parent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(parent,impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ())) return;
        }
        auto* frame=impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(p->m_pParentMenu);
        ::PostMessageW(frame->m_hWnd,WM_CLOSE,0,0);
    } else ColorCall<void>(p,0x380);
}
