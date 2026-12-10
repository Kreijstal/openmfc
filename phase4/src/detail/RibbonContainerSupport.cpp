#include "RibbonContainerSupport.h"
#include <cstring>
extern void* const g_retailVft_CMFCRibbonBaseElement[];
extern void* const g_retailVft_CMFCRibbonButton[];
extern "C" void impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern void* const g_retailVft_CMFCPopupMenuBar[];
extern void* const g_retailVft_CToolTipCtrl[];
extern "C" void* impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
extern "C" void impl___1CMFCBaseAccessibleObject__UEAA_XZ(void*);

namespace openmfc::ribbon {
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
void* MapDeletingDestructor(void* memory,unsigned flags) { DestroyScalarMap(memory);if(flags&1) ::operator delete(memory);return memory; }
void* const scalarMapVft[]={reinterpret_cast<void*>(&MapRuntimeClass),reinterpret_cast<void*>(&MapDeletingDestructor),
    reinterpret_cast<void*>(&MapNoop),reinterpret_cast<void*>(&MapNoop),reinterpret_cast<void*>(&MapNoop)};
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
    return table==g_retailVft_CMFCRibbonBaseElement||table==g_retailVft_CMFCRibbonButton||
        table==g_retailVft_CMFCRibbonLaunchButton||table==g_retailVft_CMFCRibbonDefaultPanelButton||
        table==g_retailVft_CMFCRibbonTab||table==g_retailVft_CMFCRibbonCaptionButton||
        table==g_retailVft_CMFCRibbonButtonsGroup||table==g_retailVft_CMFCRibbonQuickAccessToolBar||
        table==g_retailVft_CMFCRibbonTabsGroup||table==g_retailVft_CRibbonCategoryScroll;
}
