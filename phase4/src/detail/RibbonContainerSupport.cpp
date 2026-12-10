#include "RibbonContainerSupport.h"
#include <cstring>
#include "RibbonElementSideState.h"
extern void* const g_retailVft_CMFCRibbonBaseElement[];
extern void* const g_retailVft_CMFCRibbonButton[];
extern "C" void impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern void* const g_retailVft_CMFCPopupMenuBar[];
extern void* const g_retailVft_CToolTipCtrl[];
extern "C" void* impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
extern "C" void impl___1CMFCBaseAccessibleObject__UEAA_XZ(void*);

extern "C" void impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);
extern "C" CSize* impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,CSize*,CDC*);
extern "C" CSize* impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,CSize*,CDC*);
extern "C" CSize* impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,CSize*,CDC*);
extern "C" long long* impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(void*,long long*,void*);
extern "C" void impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);
namespace openmfc::ribbon {
bool IsCompactElement(const void* p) { return ribbon_side::IsOwnObject(p); }
RECT& ElementBounds(void* p) { return IsCompactElement(p)?ribbon_side::State(p).rect:Field<RECT>(p,0xc8); }
BOOL& ElementBool(void* p,size_t offset) {
 if(!IsCompactElement(p)) return Field<BOOL>(p,offset);
 auto& s=ribbon_side::State(p);
 switch(offset) {
 case 0x124: return s.bTextAlwaysOnRight;
 case 0x128: return s.bDontNotify;
 case 0x12c: return s.bCompactMode;
 case 0x130: return s.bIntermediateMode;
 case 0x134: return s.bFloatyMode;
 case 0x138: return s.bQuickAccessMode;
 case 0x13c: return s.bIsHighlighted;
 case 0x140: return s.bIsFocused;
 case 0x144: return s.bIsPressed;
 case 0x148: return s.bIsDisabled;
 case 0x14c: return s.bIsChecked;
 case 0x150: return s.bIsRadio;
 case 0x154: return s.bIsDroppedDown;
 case 0x158: return s.bShowGroupBorder;
 case 0x15c: return s.bIsVisible;
 case 0x160: return s.bIsDefaultMenuLook;
 case 0x164: return s.bIsAlwaysLarge;
 case 0x168: return s.bDrawDefaultIcon;
 case 0x16c: return s.bIsOnPaletteTop;
 case 0x170: return s.bOnBeforeShowItemMenuIsSent;
 case 0x174: return s.bEnableUpdateTooltipInfo;
 case 0x178: return s.bEnableTooltipInfoShortcut;
 case 0x17c: return s.bIsTabElement;
 default: AfxThrowInvalidArgException(); }
}
int& ElementRow(void* element) { return IsCompactElement(element)?ribbon_side::State(element).row:Field<int>(element,0x11c); }
BOOL ElementTest(void* element,size_t slot) {
 if(!IsCompactElement(element)) return Call<BOOL>(element,slot);
 switch(slot) {
 case 0x1b0:return ElementBool(element,0x13c);
 case 0x1b8:return ElementBool(element,0x140);
 case 0x1c0:return ElementBool(element,0x144);
 case 0x1c8:return ElementBool(element,0x148);
 case 0x240:return ribbon_side::IsKindOf(element,"CMFCRibbonSeparator");
 case 0x248:return !ElementBool(element,0x148)&&!ribbon_side::IsKindOf(element,"CMFCRibbonSeparator");
 case 0x218:return ribbon_side::IsKindOf(element,"CMFCRibbonButton")&&static_cast<CMFCRibbonButton*>(element)->IsLargeImage();
 case 0x220:case 0x228:return ribbon_side::IsKindOf(element,"CMFCRibbonButton");
 case 0x320:case 0x338:return TRUE;
 default:return FALSE;
 }
}
void ElementCalcText(void* element,CDC* dc) {
 if(!IsCompactElement(element)) Call<void>(element,0x310,dc);
 else if(ribbon_side::IsKindOf(element,"CMFCRibbonButton")) impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(static_cast<CMFCRibbonButton*>(element),dc);
}
CSize ElementSize(void* element,CDC* dc,size_t slot) {
 CSize size(0,0);
 if(!IsCompactElement(element)) { Call<void*>(element,slot,&size,dc);return size; }
 if(ribbon_side::IsKindOf(element,"CMFCRibbonSeparator")) return CSize(4,4);
 if(ribbon_side::IsKindOf(element,"CMFCRibbonButtonsGroup")) { impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(element,reinterpret_cast<long long*>(&size),dc);return size; }
 if(ribbon_side::IsKindOf(element,"CMFCRibbonButton")) {
  if(slot==0x1f8) slot=ElementBool(element,0x130)?0x210:ElementBool(element,0x12c)?0x208:0x200;
  auto* button=static_cast<CMFCRibbonButton*>(element);
  if(slot==0x208) impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(button,&size,dc);
  else if(slot==0x210) impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(button,&size,dc);
  else impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(button,&size,dc);
 }
 return size;
}
void ElementMode(void* element,BOOL row) {
 if(!IsCompactElement(element)) { Call<void>(element,0x230,row);return; }
 ElementBool(element,0x12c)=ElementBool(element,0x130)=FALSE;
 auto& state=ribbon_side::State(element);
 if(state.pParentGroup||row) {
  if(ElementTest(element,0x228)) ElementBool(element,0x12c)=TRUE;
  else if(ElementTest(element,0x220)) ElementBool(element,0x130)=TRUE;
 } else if(!ElementTest(element,0x218)) ElementBool(element,0x130)=ElementTest(element,0x220);
}
void ConstructEmbeddedElement(void* memory,void* const* table,size_t size,bool button) {
    // Retail base element 0xfb30; button defaults also verified
    // by the CRibbonCategoryScroll constructor at 0xecd40.
    std::memset(memory,0,size);
    impl___0CMFCBaseAccessibleObject__QEAA_XZ(memory);
    for(size_t offset=0xa0;offset<=0xc0;offset+=8) new(&Field<CString>(memory,offset)) CString;
    Field<int>(memory,0x11c)=-1;
    for(size_t offset:{size_t(0x15c),size_t(0x168),size_t(0x174),size_t(0x178)}) Field<BOOL>(memory,offset)=TRUE;
    if(button) {
        Field<CSize>(memory,0x190)=CSize(3,3);
        Field<int>(memory,0x1b8)=Field<int>(memory,0x1bc)=Field<int>(memory,0x1c8)=-1;
        Field<int>(memory,0x1c0)=2;
        Field<BOOL>(memory,0x1ec)=TRUE;
        new(&Field<CArray<int,int>>(memory,0x220)) CArray<int,int>;
        new(&Field<ElementArray>(memory,0x248)) ElementArray;
    }
    *static_cast<void* const**>(memory)=table;
}
void DestroyEmbeddedElement(void* memory,bool button) {
    // Retail button 0xe5150, base element 0xfd10.
    if(button) {
        Field<void*>(memory,0)=const_cast<void**>(g_retailVft_CMFCRibbonButton);
        auto& subitems=Field<ElementArray>(memory,0x248);
        for(auto item:Array(subitems)) if(item) Call<void>(item,8,1u);
        subitems.RemoveAll();
        if(Field<BOOL>(memory,0x1f0)) if(auto h=Field<HMENU>(memory,0x1d0)) ::DestroyMenu(h);
        if(Field<BOOL>(memory,0x200)) {
            if(auto h=Field<HICON>(memory,0x1d8)) ::DestroyIcon(h);
            if(auto h=Field<HICON>(memory,0x1e0)) ::DestroyIcon(h);
        }
        subitems.~CArray();
        Field<CArray<int,int>>(memory,0x220).~CArray();
    }
    Field<void*>(memory,0)=const_cast<void**>(g_retailVft_CMFCRibbonBaseElement);
    if(auto* popup=Field<void*>(memory,0x108)) {
        if(Field<void*>(popup,0x19b8)!=memory) AfxThrowInvalidArgException();
        Field<void*>(popup,0x19b8)=nullptr;
        impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(static_cast<CMFCRibbonBaseElement*>(memory));
    }
    for(size_t offset=0xc0;;offset-=8) {
        Field<CString>(memory,offset).~CString();
        if(offset==0xa0) break;
    }
    impl___1CMFCBaseAccessibleObject__UEAA_XZ(memory);
}
void ConstructGroup(void* memory,void* const* table) {
    ConstructEmbeddedElement(memory,table,0x670,false);
    new(&Field<ElementArray>(memory,0x180)) ElementArray;
    for(size_t offset:{size_t(0x1a8),size_t(0x340),size_t(0x4d8)}) new(&Field<CMFCToolBarImages>(memory,offset)) CMFCToolBarImages;
    if(table==g_retailVft_CMFCRibbonQuickAccessToolBar) {
        new(&Field<CArray<UINT,UINT>>(memory,0x670)) CArray<UINT,UINT>;
        new(&Field<CArray<int,int>>(memory,0x698)) CArray<int,int>;
        Field<CRect>(memory,0x6c0).SetRectEmpty();
    }
}
void DestroyGroup(void* memory) {
    // Retail TabsGroup 0xebb20 owns the array, but borrows the category tabs.
    if(*static_cast<void* const**>(memory)==g_retailVft_CMFCRibbonTabsGroup)
        Field<ElementArray>(memory,0x180).RemoveAll();
    if(*static_cast<void* const**>(memory)==g_retailVft_CMFCRibbonQuickAccessToolBar) {
        Field<CArray<int,int>>(memory,0x698).~CArray();
        Field<CArray<UINT,UINT>>(memory,0x670).~CArray();
    }
    Field<void*>(memory,0)=const_cast<void**>(g_retailVft_CMFCRibbonButtonsGroup);
    auto& buttons=Field<ElementArray>(memory,0x180);
    for(auto button:Array(buttons)) if(button) delete button;
    buttons.~CArray();
    for(size_t offset:{size_t(0x4d8),size_t(0x340),size_t(0x1a8)}) Field<CMFCToolBarImages>(memory,offset).CMFCToolBarImages::~CMFCToolBarImages();
    DestroyEmbeddedElement(memory,false);
}
}
extern "C" void impl___1CRibbonCategoryScroll__UEAA_XZ(void* memory) { openmfc::ribbon::DestroyEmbeddedElement(memory,true); }

extern "C" void RibbonDestroyElement(void* memory,int button) { openmfc::ribbon::DestroyEmbeddedElement(memory,button!=0); }
extern "C" void RibbonAppendElement(void* array,void* element) {
    static_cast<openmfc::ribbon::ElementArray*>(array)->Add(static_cast<CMFCRibbonBaseElement*>(element));
}
extern "C" void* RibbonDefaultTip(void* button,void* result) {
    using namespace openmfc::ribbon;
    // Retail 0x1151a0.
    return new(result) CString(::IsRectEmpty(&Field<RECT>(button,0xc8))?CString():Field<CString>(button,0xa0));
}
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void* RibbonDefaultImageSize(void*,LONG* result) {
    using namespace openmfc::ribbon;
    // Retail 0x1152c0: the default panel icon is 16px at ribbon image scale.
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    double scale=Field<int>(data,0x2c0)?Field<double>(data,0x2b8):1.0;
    result[0]=result[1]=LONG(16.0*scale+0.5);
    return result;
}
extern "C" CSize impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A;
extern "C" CSize impl__m_sizeButton_CMFCToolBar__1VCSize__A;
extern "C" CSize impl__m_sizeCurButton_CMFCToolBar__1VCSize__A;
extern "C" CSize* impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
extern "C" int RibbonToolbarColumnWidth(void* toolbar) {
    using namespace openmfc::ribbon;
    // Retail inline 0x23980 / 0x239b4, afxtoolbar.h GetButtonSize.
    if(Field<int>(toolbar,0x10ec)) return impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx>0?
        impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx:impl__m_sizeButton_CMFCToolBar__1VCSize__A.cx;
    bool large=Field<int>(toolbar,0x10bc)!=0;
    CSize size=Field<int>(toolbar,0x10b8)?Field<CSize>(toolbar,large?0x1168:0x1158):
        large?impl__m_sizeCurButton_CMFCToolBar__1VCSize__A:impl__m_sizeButton_CMFCToolBar__1VCSize__A;
    if(Call<int>(toolbar,0x6c8)) {
        CSize extra;
        Call<void*>(CMFCVisualManager::GetInstance(),0x290,&extra);
        size.cx+=extra.cx;
    }
    return size.cx;
}
extern "C" void* RibbonMenuImageSize(void* bar,void* result) {
    using namespace openmfc::ribbon;
    // Retail inline 0x23a80, afxpopupmenubar.h.
    auto* related=Field<void*>(bar,0x1358);
    if(related&&Field<int>(related,0x10b8)) Field<CSize>(result,0)=Field<CSize>(related,0x1160);
    else impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(static_cast<CSize*>(result));
    return result;
}

namespace openmfc::ribbon {
namespace {
CRuntimeClass* MapRuntimeClass(const void*) { return CObject::GetThisClass(); }
void MapNoop() {}
extern "C" void impl__WriteCount_CArchive__QEAAX_K_Z(CArchive*,ULONGLONG);
extern "C" ULONGLONG impl__ReadCount_CArchive__QEAA_KXZ(CArchive*);
extern "C" UINT impl__Read_CArchive__QEAAIPEAXI_Z(CArchive*,void*,UINT);
extern "C" void impl__Write_CArchive__QEAAXPEBXI_Z(CArchive*,const void*,UINT);
void MapSerialize(void* map,CArchive& ar) {
 // Retail 0x235a0 uses SerializeElements<int> for both key and value.
 if(!(Field<WORD>(&ar,0x20)&1)) {
  impl__WriteCount_CArchive__QEAAX_K_Z(&ar,Field<INT_PTR>(map,0x18));
  auto** buckets=Field<void**>(map,8);
  if(buckets) for(UINT i=0;i<Field<UINT>(map,0x10);++i)
   for(void* node=buckets[i];node;node=Field<void*>(node,8)) {
    impl__Write_CArchive__QEAAXPEBXI_Z(&ar,node,4);
    impl__Write_CArchive__QEAAXPEBXI_Z(&ar,static_cast<char*>(node)+4,4);
   }
 } else {
  auto count=impl__ReadCount_CArchive__QEAA_KXZ(&ar);
  while(count--) { int key,value;
   if(impl__Read_CArchive__QEAAIPEAXI_Z(&ar,&key,4)!=4||impl__Read_CArchive__QEAAIPEAXI_Z(&ar,&value,4)!=4)
    AfxThrowArchiveException(CArchiveException::endOfFile);
   ScalarMapSet(map,key,value);
  }
 }
}
void* MapDeletingDestructor(void* memory,unsigned flags) { DestroyScalarMap(memory);if((flags&1)&&!(flags&4)) ::operator delete(memory);return memory; }
void* const scalarMapVft[]={reinterpret_cast<void*>(&MapRuntimeClass),reinterpret_cast<void*>(&MapDeletingDestructor),
    reinterpret_cast<void*>(&MapSerialize),reinterpret_cast<void*>(&MapNoop),reinterpret_cast<void*>(&MapNoop)};
}
bool ScalarMapLookup(const void* map,int key,int& value) {
 auto* buckets=Field<void**>(map,8);if(!buckets) return false;
 int quotient=key/127773,remainder=key%127773;unsigned mixed=unsigned(remainder)*16807u-unsigned(quotient)*2836u;
 if(int(mixed)<0) mixed+=0x7fffffffu;UINT hash=mixed%Field<UINT>(map,0x10);
 for(void* node=buckets[hash];node;node=Field<void*>(node,8)) if(Field<UINT>(node,0x10)==mixed&&Field<int>(node,0)==key) {value=Field<int>(node,4);return true;}return false;
}
void ScalarMapSet(void* map,int key,int value) {
 // Retail 0x2346c / 0x236e0, CMap<int,int,int,int>.
 UINT bucketsCount=Field<UINT>(map,0x10);
 auto*& buckets=Field<void**>(map,8);
 if(!buckets) { buckets=static_cast<void**>(std::calloc(bucketsCount,sizeof(void*)));if(!buckets) AfxThrowMemoryException(); }
 int quotient=key/127773,remainder=key%127773;
 unsigned mixed=unsigned(remainder)*16807u-unsigned(quotient)*2836u;
 if(int(mixed)<0) mixed+=0x7fffffffu;
 UINT hash=mixed%bucketsCount;
 for(void* node=buckets[hash];node;node=Field<void*>(node,8))
  if(Field<UINT>(node,0x10)==mixed&&Field<int>(node,0)==key) { Field<int>(node,4)=value;return; }
 auto*& freeList=Field<void*>(map,0x20);
 if(!freeList) {
  auto count=Field<INT_PTR>(map,0x30);
  void* block=std::malloc(8+size_t(count)*0x18);if(!block) AfxThrowMemoryException();
  Field<void*>(block,0)=Field<void*>(map,0x28);Field<void*>(map,0x28)=block;
  for(INT_PTR i=count;i-->0;) { void* node=static_cast<char*>(block)+8+i*0x18;Field<void*>(node,8)=freeList;freeList=node; }
 }
 void* node=freeList;freeList=Field<void*>(node,8);std::memset(node,0,0x18);
 Field<int>(node,0)=key;Field<int>(node,4)=value;Field<UINT>(node,0x10)=mixed;
 Field<void*>(node,8)=buckets[hash];buckets[hash]=node;++Field<INT_PTR>(map,0x18);
}
void ConstructScalarMap(void* memory) {
    // Retail scalar CMap constructor: panel 0x115e10 and popup bar 0xbbfe3.
    std::memset(memory,0,0x38);
    Field<void*>(memory,0)=const_cast<void**>(scalarMapVft);
    Field<UINT>(memory,0x10)=17;
    Field<INT_PTR>(memory,0x30)=10;
}
void DestroyScalarMap(void* memory) {
    // Scalar keys/values require no element destructors. CPlex chains at +0x28.
    std::free(Field<void*>(memory,8));
    auto* block=Field<void*>(memory,0x28);
    while(block) { auto* next=Field<void*>(block,0);std::free(block);block=next; }
    Field<void*>(memory,8)=nullptr;Field<void*>(memory,0x28)=nullptr;
    Field<INT_PTR>(memory,0x18)=0;Field<void*>(memory,0x20)=nullptr;
}
void ConstructPopupMenuBarTail(void* memory) {
    // Retail 0xbbf80, own member block of the currently undersized base.
    std::memset(static_cast<char*>(memory)+0x1350,0,0xd0);
    Field<int>(memory,0x1370)=Field<int>(memory,0x1374)=-1;
    Field<BOOL>(memory,0x1378)=Field<BOOL>(memory,0x137c)=Field<BOOL>(memory,0x1380)=TRUE;
    Field<BOOL>(memory,0x138c)=Field<BOOL>(memory,0x1394)=TRUE;
    Field<BOOL>(memory,0x10ec)=TRUE;
    Field<CPoint>(memory,0x13a8)=CPoint(-1,-1);
    new(&Field<CArray<UINT,UINT>>(memory,0x13b0)) CArray<UINT,UINT>;
    ConstructScalarMap(static_cast<char*>(memory)+0x13e8);
}
void DestroyPopupMenuBarTail(void* memory) {
    DestroyScalarMap(static_cast<char*>(memory)+0x13e8);
    Field<CArray<UINT,UINT>>(memory,0x13b0).~CArray();
}
}

extern "C" unsigned int impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern "C" int impl__m_bMenuShadows_CMFCMenuBar__1HA;
extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl___0CMFCPopupMenuBar__QEAA_XZ(void*);
extern "C" void impl___1CMFCPopupMenuBar__UEAA_XZ(void*);
extern "C" void* impl___0CWnd__QEAA_XZ(void*);
extern "C" void impl___1CWnd__UEAA_XZ(CWnd*);
extern "C" void* impl___0CToolTipCtrl__QEAA_XZ(void*);
extern "C" void impl___1CToolTipCtrl__UEAA_XZ(void*);
namespace openmfc::ribbon {
void ConstructPopupMembers(void* memory) {
    // Retail 0xb4cb0: explicit construction of the base's raw member storage.
    new(&Field<CString>(memory,0x218)) CString;
    auto* menu=static_cast<char*>(memory)+0x230;
    impl___0CMFCPopupMenuBar__QEAA_XZ(menu);
    ConstructPopupMenuBarTail(menu);
    *reinterpret_cast<void* const**>(menu)=g_retailVft_CMFCPopupMenuBar;
    auto* scroll=static_cast<char*>(memory)+0x16e0;
    impl___0CWnd__QEAA_XZ(scroll);
    *static_cast<void* const**>(static_cast<void*>(scroll))=g_retailVft_CScrollBar;
    for(size_t offset:{size_t(0x17c8),size_t(0x17d8),size_t(0x17e8),size_t(0x1818),size_t(0x1828)}) new(&Field<CBitmap>(memory,offset)) CBitmap;
    impl___0CToolTipCtrl__QEAA_XZ(static_cast<char*>(memory)+0x1858);
    Field<void*>(memory,0x1858)=const_cast<void**>(g_retailVft_CToolTipCtrl);
    // Retail Initialize 0xb4fa0.
    auto* global=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(global,0)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(global);Field<int>(global,0)=1; }
    if(Field<int>(global,0x278)) Field<BYTE>(memory,0x48)=1;
    if(Field<int>(global,0x25c)) impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A=0;
    auto animation=[&]() {
        unsigned type=impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
        return type!=999?type:!Field<int>(global,0x26c)?0u:Field<int>(global,0x270)?3u:2u;
    };
    Field<BOOL>(memory,0x169c)=animation()==0;
    // STUB: scroll-button height (+0x16d0) requires CMFCVisualManager's
    // retail GetPopupMenuBorderSize slot +0x5f8; that separate family still
    // installs its compact C++ table. The height is not synthesized here.
    if(impl__m_bMenuShadows_CMFCMenuBar__1HA&&!impl__m_bCustomizeMode_CMFCToolBar__1HA&&Field<int>(global,0x288)>8)
        Field<int>(memory,0x1810)=Field<int>(CMFCVisualManager::GetInstance(),0xcc);
    if(animation()==3&&Field<int>(global,0x288)<=8) {
        impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A=0;Field<BOOL>(memory,0x169c)=TRUE;
    }
    Field<BOOL>(memory,0x1f0)=Field<BOOL>(memory,0x1660)=TRUE;
    Field<int>(memory,0x167c)=Field<int>(memory,0x16d4)=-1;
    Field<BOOL>(memory,0x1694)=Field<BOOL>(memory,0x1698)=TRUE;
    Field<int>(memory,0x19b0)=2;
}
void DestroyPopupMembers(void* memory) {
    // Retail CMFCPopupMenu destructor 0xb5210: detach before member destruction.
    if(auto* element=Field<CMFCRibbonBaseElement*>(memory,0x19b8))
        impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(element,nullptr);
    Field<void*>(memory,0x19b8)=nullptr;
    if(Field<BOOL>(memory,0x1660)&&Field<HMENU>(memory,0x1658)) ::DestroyMenu(Field<HMENU>(memory,0x1658));
    Field<HMENU>(memory,0x1658)=nullptr;Field<BOOL>(memory,0x1660)=FALSE;
    if(HWND hwnd=Field<HWND>(memory,0x19c0);hwnd&&::IsWindow(hwnd)) ::SendMessageW(hwnd,WM_CLOSE,0,0);
    Field<HWND>(memory,0x19c0)=nullptr;
    impl___1CToolTipCtrl__UEAA_XZ(static_cast<char*>(memory)+0x1858);
    for(size_t offset:{size_t(0x1828),size_t(0x1818),size_t(0x17e8),size_t(0x17d8),size_t(0x17c8)}) Field<CBitmap>(memory,offset).CBitmap::~CBitmap();
    impl___1CWnd__UEAA_XZ(&Field<CWnd>(memory,0x16e0));
    auto* menu=static_cast<char*>(memory)+0x230;
    DestroyPopupMenuBarTail(menu);
    impl___1CMFCPopupMenuBar__UEAA_XZ(menu);
    Field<CString>(memory,0x218).~CString();
}
}

extern "C" void RibbonDestroyStringArray(void* memory) {
    // CStringArray's native 0x28-byte representation matches this CArray storage.
    using Strings=CArray<CString,const CString&>;
    static_cast<Strings*>(memory)->Strings::~Strings();
}

extern "C" bool OpenMfcRibbonIsNativeElementTable(const void* table) {
    return table==g_retailVft_CMFCRibbonSeparator||table==g_retailVft_CMFCRibbonBaseElement||table==g_retailVft_CMFCRibbonButton||
        table==g_retailVft_CMFCRibbonLaunchButton||table==g_retailVft_CMFCRibbonDefaultPanelButton||
        table==g_retailVft_CMFCRibbonTab||table==g_retailVft_CMFCRibbonCaptionButton||
        table==g_retailVft_CMFCRibbonButtonsGroup||table==g_retailVft_CMFCRibbonQuickAccessToolBar||
        table==g_retailVft_CMFCRibbonTabsGroup||table==g_retailVft_CRibbonCategoryScroll;
}

extern "C" void RibbonSerializeStringArray(void* memory,CArchive& archive) {
    static_cast<CArray<CString,const CString&>*>(memory)->CArray<CString,const CString&>::Serialize(archive);
}
