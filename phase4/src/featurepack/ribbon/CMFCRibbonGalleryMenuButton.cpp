// CMFCRibbonGalleryMenuButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>

#include <cstring>
#include <array>
#include <memory>

extern "C" void* MS_ABI impl___0CMFCToolBarMenuButton__QEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCToolBarMenuButton__QEAA_IPEAUHMENU____HPEB_WH_Z(void*,UINT,HMENU,int,const wchar_t*,int);
extern "C" void MS_ABI impl___1CMFCToolBarMenuButton__UEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHAEAVCMFCToolBarImages___Z(void*,UINT,const wchar_t*,int,int,CMFCToolBarImages*);
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHIH_Z(void*,UINT,const wchar_t*,int,int,UINT,int);
extern "C" void MS_ABI impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(CMFCRibbonGallery*,int);
extern "C" int MS_ABI impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(UINT);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(void*,void*);
extern "C" void MS_ABI impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(void*,long long);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(void*);
extern void* const g_retailVft_CMFCRibbonGalleryMenuButton[65];
namespace {
// Retail menu-button fields in the opaque base tail (layout.py).
struct MenuButtonFields {
 unsigned char base[0xc0]; CMFCPopupMenu* popup; unsigned char flags[0xf4-0xc8]; UINT tearOff;
};
static_assert(offsetof(MenuButtonFields,popup)==0xc0);
static_assert(offsetof(MenuButtonFields,tearOff)==0xf4);
static_assert(offsetof(CFrameWndEx,m_Impl)+offsetof(CFrameImpl,m_pRibbonBar)==0x370);
static_assert(offsetof(CMDIFrameWndEx,m_Impl)+offsetof(CFrameImpl,m_pRibbonBar)==0x710);
struct GalleryMenuLayout { unsigned char base[0x128]; CMFCRibbonGallery gallery; };
static_assert(offsetof(GalleryMenuLayout,gallery)==0x128);
static_assert(sizeof(GalleryMenuLayout)==0x620);
template<class R,class... A> R MenuCall(void* p,size_t slot,A... args) {
 return reinterpret_cast<R (MS_ABI*)(void*,A...)>((*static_cast<void***>(p))[slot/8])(p,args...);
}
CMFCRibbonGallery* Gallery(void* p) { return &static_cast<GalleryMenuLayout*>(p)->gallery; }
void Install(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMFCRibbonGalleryMenuButton; }
struct MenuStorageDeleter { void operator()(void* p) const { ::operator delete(p); } };
struct GalleryDeleter { void operator()(CMFCRibbonGallery* p) const { p->CMFCRibbonGallery::~CMFCRibbonGallery(); } };
using MenuBaseGuard=std::unique_ptr<void,decltype(&impl___1CMFCToolBarMenuButton__UEAA_XZ)>;
using GalleryGuard=std::unique_ptr<CMFCRibbonGallery,GalleryDeleter>;
}

// Retail RVA 0x114d50.
// Symbol: ??0CMFCRibbonGalleryMenuButton@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__IEAA_XZ(void* pThis) {
 impl___0CMFCToolBarMenuButton__QEAA_XZ(pThis);
 // Retail unwind maps 0x3811e9/0x381215/0x381241 unwind gallery, then base.
 MenuBaseGuard base(pThis,&impl___1CMFCToolBarMenuButton__UEAA_XZ); Install(pThis);
 new(Gallery(pThis)) CMFCRibbonGallery();
 GalleryGuard gallery(Gallery(pThis));
 impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(pThis);
 gallery.release(); base.release(); return pThis;
}
// Retail RVA 0x114de0.
// Symbol: ??0CMFCRibbonGalleryMenuButton@@QEAA@IHPEB_WAEAVCMFCToolBarImages@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__QEAA_IHPEB_WAEAVCMFCToolBarImages___Z(void* pThis,UINT id,int image,const wchar_t* text,CMFCToolBarImages& images) {
 impl___0CMFCToolBarMenuButton__QEAA_IPEAUHMENU____HPEB_WH_Z(pThis,id,nullptr,image,text,0);
 MenuBaseGuard base(pThis,&impl___1CMFCToolBarMenuButton__UEAA_XZ); Install(pThis);
 impl___0CMFCRibbonGallery__QEAA_IPEB_WHHAEAVCMFCToolBarImages___Z(Gallery(pThis),0,L"",-1,-1,&images);
 GalleryGuard gallery(Gallery(pThis));
 impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(pThis);
 gallery.release(); base.release(); return pThis;
}
// Retail RVA 0x114e50.
// Symbol: ??0CMFCRibbonGalleryMenuButton@@QEAA@IHPEB_WIH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__QEAA_IHPEB_WIH_Z(void* pThis,UINT id,int image,const wchar_t* text,UINT palette,int width) {
 impl___0CMFCToolBarMenuButton__QEAA_IPEAUHMENU____HPEB_WH_Z(pThis,id,nullptr,image,text,0);
 MenuBaseGuard base(pThis,&impl___1CMFCToolBarMenuButton__UEAA_XZ); Install(pThis);
 impl___0CMFCRibbonGallery__QEAA_IPEB_WHHIH_Z(Gallery(pThis),0,L"",-1,-1,palette,width);
 GalleryGuard gallery(Gallery(pThis));
 impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(pThis);
 gallery.release(); base.release(); return pThis;
}
// Retail RVA 0x114ed0.
// Symbol: ??1CMFCRibbonGalleryMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonGalleryMenuButton__UEAA_XZ(void* pThis) {
 Install(pThis); Gallery(pThis)->CMFCRibbonGallery::~CMFCRibbonGallery();
 impl___1CMFCToolBarMenuButton__UEAA_XZ(pThis);
}
// Retail RVA 0x114f00.
// Symbol: ?CommonInit@CMFCRibbonGalleryMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(void* pThis) {
 auto* parent=static_cast<CMFCToolBarButton*>(pThis)->m_pWndParent;
 CFrameWnd* frame=nullptr;
 if (!parent) {
  auto* thread=impl__AfxGetThread__YAPEAVCWinThread__XZ();
  auto* main=thread->m_pMainWnd;
  if (main) {
   auto* candidate=MenuCall<CFrameWnd*>(main,0xf8);
   if (candidate && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(candidate,impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ())) frame=candidate;
  }
 } else {
  frame=static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
  if (!frame) frame=impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(parent);
 }
 if (!frame) return;
 CMFCRibbonBar* ribbon=nullptr;
 if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(frame,impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) ribbon=static_cast<CMDIFrameWndEx*>(frame)->m_Impl.m_pRibbonBar;
 else if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(frame,impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) ribbon=static_cast<CFrameWndEx*>(frame)->m_Impl.m_pRibbonBar;
 if (ribbon) MenuCall<void>(Gallery(pThis),0x278,ribbon);
}
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z(CMFCToolBarMenuButton*,const CMFCToolBarButton*);
// Retail RVA 0x115160.
// Symbol: ?CopyFrom@CMFCRibbonGalleryMenuButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryMenuButton__UEAAXAEBVCMFCToolBarButton___Z(void* pThis,const void* source) {
 impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z(static_cast<CMFCToolBarMenuButton*>(pThis),static_cast<const CMFCToolBarButton*>(source));
 MenuCall<void>(Gallery(pThis),0x2e0,Gallery(const_cast<void*>(source)));
}
// Retail RVA 0x114d10.
// Symbol: ?CreateObject@CMFCRibbonGalleryMenuButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ() {
 // Retail unwind map 0x3713d5 calls operator delete if construction throws.
 std::unique_ptr<void,MenuStorageDeleter> allocation(::operator new(sizeof(GalleryMenuLayout)));
 auto* result=impl___0CMFCRibbonGalleryMenuButton__IEAA_XZ(allocation.get());
 allocation.release(); return result;
}
// Retail RVA 0x114fd0.
// Symbol: ?CreatePopupMenu@CMFCRibbonGalleryMenuButton@@UEAAPEAVCMFCPopupMenu@@XZ
extern "C" void* MS_ABI impl__CreatePopupMenu_CMFCRibbonGalleryMenuButton__UEAAPEAVCMFCPopupMenu__XZ(void* pThis) {
 auto* g=Gallery(pThis);
 MenuCall<void>(g,0x170,static_cast<CMFCToolBarButton*>(pThis)->m_nID);
 impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(g);
 if (!g->m_nIcons) return nullptr;
 if (!g->m_arIcons.GetSize()) impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(g);
 impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(g,impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(g->m_nPaletteID?g->m_nPaletteID:g->m_nID));
 for (INT_PTR i=0;i<g->m_arSubItems.GetSize();++i) MenuCall<void>(g->m_arSubItems[i],0x278,g->m_pRibbonBar);
 // Retail unwind map 0x378501 owns the allocation until construction returns.
 std::unique_ptr<void,MenuStorageDeleter> allocation(::operator new(sizeof(CMFCRibbonPanelMenu)));
 auto* menu=static_cast<CMFCRibbonPanelMenu*>(impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(allocation.get(),g));
 allocation.release();
 menu->m_wndRibbonBar.m_bIsMenuMode=TRUE;
 CSize icon; MenuCall<void>(g,0x528,&icon);
 int columns=g->m_nIconsInRow;
 if (columns<=0) columns=g->m_bSmallIcons?10:4;
 CSize size((icon.cx+(g->m_bSmallIcons?0:8))*columns,0); long long packed; std::memcpy(&packed,&size,8);
 impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(&menu->m_wndRibbonBar,packed);
 menu->m_wndRibbonBar.m_bCustomizeMenu=FALSE; return menu;
}

namespace {
static void MS_ABI GMNoop(void*) {} // retail 0x27d0
static uintptr_t MS_ABI GMZero(void*) { return 0; } // retail 0x71e0
static int MS_ABI GMTrue(void*) { return 1; } // retail 0x3a60
static int MS_ABI GMEditable(void* p) {
 auto* button=static_cast<CMFCToolBarButton*>(p);
 auto* tools=static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
 if (tools && tools->m_uiCmdToolsDummy==button->m_nID) return FALSE; // Retail 0x23792.
 return button->CMFCToolBarButton::IsEditable();
}
static int MS_ABI GMContext(void* p,CWnd* wnd) { return MenuCall<int>(p,0x50,wnd,0); }
static int MS_ABI GMDropped(void* p) { return static_cast<MenuButtonFields*>(p)->popup!=nullptr; }
static CRect* MS_ABI GMRect(void* p,CRect* out) { *out=static_cast<CMFCToolBarButton*>(p)->m_rect; return out; }
static void MS_ABI GMStyle(void* p,UINT style) { static_cast<CMFCToolBarButton*>(p)->m_nStyle=style; }
static void MS_ABI GMEnable(void* p,int enable) { if (MenuCall<HWND>(p,0x80)) ::EnableWindow(MenuCall<HWND>(p,0x80),enable); }
static int MS_ABI GMVisible(void* p) { HWND h=MenuCall<HWND>(p,0x80); return h && (::GetWindowLongW(h,GWL_STYLE)&WS_VISIBLE); }
static int MS_ABI GMOwner(void* p,HWND wnd) { HWND h=MenuCall<HWND>(p,0x80); return h && (h==wnd || ::IsChild(h,wnd)); }
static int MS_ABI GMFocus(void* p) { HWND h=MenuCall<HWND>(p,0x80); return h && (h==::GetFocus() || ::IsChild(h,::GetFocus())); }
static int MS_ABI GMExtra(void* p) { return static_cast<CMFCToolBarButton*>(p)->m_bExtraSize; }
static int MS_ABI GMTear(void* p) { return static_cast<MenuButtonFields*>(p)->tearOff!=0; }
}
// Retail vftable of CMFCRibbonGalleryMenuButton: mfc140u RVA 0x308610, 65 slots.
extern "C" void impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z();
extern "C" void impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z();
extern "C" void impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ();
extern "C" void impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetAccCount_CMFCToolBarButton__UEAAHXZ();
extern "C" void impl__GetRuntimeClass_CMFCRibbonGalleryMenuButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ();
extern "C" void impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z();
extern "C" void impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z();
extern "C" void impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z();
extern "C" void impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z();
extern "C" void impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void impl__SetImage_CMFCToolBarButton__UEAAXH_Z();
extern "C" void impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z();
extern "C" void MS_ABI impl___1CMFCRibbonGalleryMenuButton__UEAA_XZ(void*);
// Retail 0x114da4: flag 0x4 selects the no-op at 0x27d0 instead of free.
static void* MS_ABI CMFCRibbonGalleryMenuButton_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCRibbonGalleryMenuButton__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCRibbonGalleryMenuButton[65] = {
    (void*)&impl__GetRuntimeClass_CMFCRibbonGalleryMenuButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x114d40
    (void*)&CMFCRibbonGalleryMenuButton_DeletingDtor,   // 1 +0x8 CMFCRibbonGalleryMenuButton::~CMFCRibbonGalleryMenuButton() [vector deleting]
    (void*)&impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x172dd0
    (void*)&GMNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&GMNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z,   // 5 +0x28 0x15d900
    (void*)&GMTrue,   // 6 +0x30 UNRESOLVED RVA 0x3a60 BOOL CMFCToolBarButton::CanBeDropped(CMFCToolBar *)
    (void*)&impl__CopyFrom_CMFCRibbonGalleryMenuButton__UEAAXAEBVCMFCToolBarButton___Z,   // 7 +0x38 0x115160
    (void*)&impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z,   // 8 +0x40 0x173010
    (void*)&impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z,   // 9 +0x48 0x173560
    (void*)&impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z,   // 10 +0x50 0x173990
    (void*)&GMZero,   // 11 +0x58 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::OnClickUp()
    (void*)&impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z,   // 12 +0x60 0x173c30
    (void*)&impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z,   // 13 +0x68 0x15e140
    (void*)&GMNoop,   // 14 +0x70 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnMove()
    (void*)&GMNoop,   // 15 +0x78 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnSize(int)
    (void*)&GMZero,   // 16 +0x80 UNRESOLVED RVA 0x71e0 HWND CMFCToolBarButton::GetHwnd()
    (void*)&GMZero,   // 17 +0x88 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::CanBeStretched() const
    (void*)&GMZero,   // 18 +0x90 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::NotifyCommand(int)
    (void*)&GMNoop,   // 19 +0x98 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnAddToCustomizePage()
    (void*)&GMZero,   // 20 +0xa0 UNRESOLVED RVA 0x71e0 HBRUSH CMFCToolBarButton::OnCtlColor(CDC *, UINT)
    (void*)&GMNoop,   // 21 +0xa8 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnDblClk(CWnd *)
    (void*)&GMTrue,   // 22 +0xb0 UNRESOLVED RVA 0x3a60 BOOL CMFCToolBarButton::CanBeStored() const
    (void*)&GMZero,   // 23 +0xb8 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarMenuButton::HaveHotBorder() const
    (void*)&impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ,   // 24 +0xc0 0x175820
    (void*)&GMNoop,   // 25 +0xc8 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnGlobalFontsChanged()
    (void*)&GMEditable,   // 26 +0xd0 UNRESOLVED RVA 0x23760 BOOL CMFCToolBarButton::IsEditable() const
    (void*)&GMContext,   // 27 +0xd8 UNRESOLVED RVA 0x2a4a0 BOOL CMFCToolBarMenuButton::OnContextHelp(CWnd *)
    (void*)&GMZero,   // 28 +0xe0 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::OnCustomizeMenu(CMenu *)
    (void*)&impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z,   // 29 +0xe8 0x175d00
    (void*)&GMDropped,   // 30 +0xf0 UNRESOLVED RVA 0x2a4c0 BOOL CMFCToolBarMenuButton::IsDroppedDown() const
    (void*)&impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ,   // 31 +0xf8 0x175d80
    (void*)&GMTrue,   // 32 +0x100 UNRESOLVED RVA 0x3a60 BOOL CMFCToolBarButton::OnBeforeDrop(CMFCToolBar *)
    (void*)&impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z,   // 33 +0x108 0x15e070
    (void*)&impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ,   // 34 +0x110 0x175e00
    (void*)&GMNoop,   // 35 +0x118 UNRESOLVED RVA 0x27d0 void CMFCToolBarButton::OnShow(BOOL)
    (void*)&GMRect,   // 36 +0x120 UNRESOLVED RVA 0x237d0 const CRect CMFCToolBarButton::GetInvalidateRect() const
    (void*)&GMStyle,   // 37 +0x128 UNRESOLVED RVA 0x237e0 void CMFCToolBarButton::SetStyle(UINT)
    (void*)&impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ,   // 38 +0x130 0x176000
    (void*)&impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z,   // 39 +0x138 0x176040
    (void*)&GMEnable,   // 40 +0x140 UNRESOLVED RVA 0x237f0 void CMFCToolBarButton::EnableWindow(BOOL)
    (void*)&GMVisible,   // 41 +0x148 UNRESOLVED RVA 0x23840 BOOL CMFCToolBarButton::IsWindowVisible()
    (void*)&GMOwner,   // 42 +0x150 UNRESOLVED RVA 0x238a0 BOOL CMFCToolBarButton::IsOwnerOf(HWND)
    (void*)&GMFocus,   // 43 +0x158 UNRESOLVED RVA 0x23920 BOOL CMFCToolBarButton::HasFocus() const
    (void*)&GMZero,   // 44 +0x160 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::OnGetCustomToolTipText(CString &)
    (void*)&GMZero,   // 45 +0x168 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarButton::OnUpdateToolTip(CWnd *, int, CToolTipCtrl &, CString &)
    (void*)&impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ,   // 46 +0x170 0x15e5d0
    (void*)&impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ,   // 47 +0x178 0x15e680
    (void*)&impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z,   // 48 +0x180 0x176100
    (void*)&impl__GetAccCount_CMFCToolBarButton__UEAAHXZ,   // 49 +0x188 0x15eab0
    (void*)&impl__SetImage_CMFCToolBarButton__UEAAXH_Z,   // 50 +0x190 0x15da20
    (void*)&impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ,   // 51 +0x198 0x175f80
    (void*)&GMExtra,   // 52 +0x1a0 UNRESOLVED RVA 0x23970 BOOL CMFCToolBarButton::IsExtraSize() const
    (void*)&impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z,   // 53 +0x1a8 0x1759d0
    (void*)&impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z,   // 54 +0x1b0 0x173d20
    (void*)&impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ,   // 55 +0x1b8 0x173ef0
    (void*)&impl__CreatePopupMenu_CMFCRibbonGalleryMenuButton__UEAAPEAVCMFCPopupMenu__XZ,   // 56 +0x1c0 0x114fd0
    (void*)&GMNoop,   // 57 +0x1c8 UNRESOLVED RVA 0x27d0 void CMFCToolBarMenuButton::OnAfterCreatePopupMenu()
    (void*)&GMTrue,   // 58 +0x1d0 UNRESOLVED RVA 0x3a60 BOOL CMFCRibbonGalleryMenuButton::IsEmptyMenuAllowed() const
    (void*)&GMTrue,   // 59 +0x1d8 UNRESOLVED RVA 0x3a60 BOOL CMFCToolBarMenuButton::IsBorder() const
    (void*)&GMZero,   // 60 +0x1e0 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarMenuButton::OnClickMenuItem()
    (void*)&GMZero,   // 61 +0x1e8 UNRESOLVED RVA 0x71e0 BOOL CMFCToolBarMenuButton::IsExclusive() const
    (void*)&GMTrue,   // 62 +0x1f0 UNRESOLVED RVA 0x3a60 BOOL CMFCRibbonGalleryMenuButton::HasButton() const
    (void*)&GMTear,   // 63 +0x1f8 UNRESOLVED RVA 0x2a4d0 BOOL CMFCToolBarMenuButton::IsTearOffMenu() const
    (void*)&impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z,   // 64 +0x200 0x175f10
};
