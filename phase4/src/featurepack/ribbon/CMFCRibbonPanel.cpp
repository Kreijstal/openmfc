extern "C" unsigned int impl__m_nNextPanelID_CMFCRibbonPanel__1IA;
extern "C" void* impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
#include "detail/RibbonContainerSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);

extern "C" CWnd* impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" int impl__GetScrollLimit_CWnd__QEAAHH_Z(CWnd*,int);
extern "C" void* impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void*);
extern "C" void impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(CMFCRibbonBar*,CObject*,int);


extern "C" CMFCRibbonBaseElement* impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(int,const CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>&,CRect,CMFCRibbonBaseElement*,int,int,int&);
extern "C" void impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu*,int);
extern "C" int impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(void*,int);
extern "C" int impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(unsigned);
extern "C" unsigned impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(unsigned);
extern "C" CMFCRibbonBar* impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void*);
extern "C" void impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*,int);
extern "C" void impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(CMFCRibbonButton*,long long);

extern "C" void impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(CMFCRibbonPanel*,CDC*,const CRect&);
namespace {
int NativeMenuImageMargin() {
 auto* manager=CMFCVisualManager::GetInstance();
 // Retail inline 0xf3790 returns 2; client managers can override +0x5c8.
 return openmfc::ribbon::IsCompactElement(manager)?2:openmfc::ribbon::Call<int>(manager,0x5c8);
}
}
extern "C" void impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(CMFCRibbonPanel*,CDC*);
#include <map>
extern "C" CSize* impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
namespace {
using namespace openmfc::ribbon;
void PanelCompact(CMFCRibbonBaseElement* e,BOOL compact) {
 if(!IsCompactElement(e)) { Call<void>(e,0x1e8,compact);return; }
 if(compact) {
  if(ElementBool(e,0x130)&&ElementTest(e,0x228)) {ElementBool(e,0x12c)=TRUE;ElementBool(e,0x130)=FALSE;}
  else if(!ElementBool(e,0x12c)&&ElementTest(e,0x220)) ElementBool(e,0x130)=TRUE;
 } else if(ElementBool(e,0x12c)) {ElementBool(e,0x12c)=FALSE;ElementBool(e,0x130)=ElementTest(e,0x220);}
}
BOOL PanelCanCompact(CMFCRibbonBaseElement* e) {
 return !IsCompactElement(e)?Call<BOOL>(e,0x1f0):!ElementBool(e,0x164)&&!ElementBool(e,0x12c)&&ElementTest(e,ElementBool(e,0x130)?0x228:0x220);
}
bool PanelPlaceColumns(CMFCRibbonPanel* panel,CDC* dc,const CRect& bounds,int width,int height) {
 // Retail 0x117927..0x1181f3: lay out columns, then reduce one supported mode.
 auto items=Array(panel->m_arElements);
 for(;;) {
  std::map<int,int> columnCounts;int x=0,y=0,columnWidth=0;
  for(auto* item:items) {
   CSize size=ElementSize(item,dc);auto& rect=ElementBounds(item);
   if(!size.cx&&!size.cy) {::SetRectEmpty(&rect);continue;}
   if(ElementTest(item,0x240)) {
    int left=bounds.left+panel->m_nXMargin+x+columnWidth;
    int top=bounds.top+panel->m_nYMargin;rect={left,top,left+size.cx,top+height};
    x+=columnWidth+size.cx+panel->m_nXMargin;y=columnWidth=0;continue;
   }
   if(ElementTest(item,0x298)) size.cy=height;
   if(y+size.cy>height) { if(!y) return false;x+=columnWidth;y=columnWidth=0; }
   int left=bounds.left+panel->m_nXMargin+x,top=bounds.top+panel->m_nYMargin+y;
   rect={left,top,left+size.cx,top+size.cy};++columnCounts[left];columnWidth=std::max(columnWidth,int(size.cx));y+=size.cy;
  }
  if(x+columnWidth<=width) {panel->m_nFullWidth=x+columnWidth;return true;}
  if(!columnWidth) return false;
  bool changed=false;
  for(auto* item:items) if(!::IsRectEmpty(&ElementBounds(item))&&ElementTest(item,0x328)) {Call<void>(item,0x330);changed=true;break;}
  if(changed) continue;
  int run=0,required=std::min(3,int(items.size()));
  for(int i=int(items.size())-1;i>=0&&!changed;--i) {
   auto* item=items[i];if(::IsRectEmpty(&ElementBounds(item))) continue;
   if(!ElementBool(item,0x12c)&&!ElementBool(item,0x130)&&PanelCanCompact(item)) {
    if(++run==required) {for(int j=0;j<run;++j) if(!::IsRectEmpty(&ElementBounds(items[i+j]))) PanelCompact(items[i+j],TRUE);changed=true;}
   } else run=0;
  }
  if(changed) continue;
  run=0;int left=-1;
  for(int i=int(items.size())-1;i>=0&&!changed;--i) {
   auto* item=items[i];if(::IsRectEmpty(&ElementBounds(item))) continue;
   int itemLeft=ElementBounds(item).left;
   if((left==-1||left==itemLeft)&&ElementBool(item,0x130)&&ElementTest(item,0x228)) {
    left=itemLeft;if(++run==3) {for(int j=0;j<3;++j) if(!::IsRectEmpty(&ElementBounds(items[i+j]))) PanelCompact(items[i+j],TRUE);changed=true;}
   } else {run=0;left=-1;}
  }
  if(changed) continue;
  int begin=items.size()>=3?1:0;
  for(int i=begin;i<int(items.size());++i) {
   auto* item=items[i];
   if(::IsRectEmpty(&ElementBounds(item))||ElementBool(item,0x12c)||ElementBool(item,0x130)||!PanelCanCompact(item)||i+1>=int(items.size())) continue;
   auto* next=items[i+1];
   if(ElementBool(next,0x130)&&columnCounts[ElementBounds(next).left]<3) {ElementBool(item,0x130)=TRUE;ElementBool(item,0x12c)=FALSE;changed=true;break;}
  }
  if(changed) continue;
  for(int i=begin;i<int(items.size());++i) {
   auto* item=items[i];if(!::IsRectEmpty(&ElementBounds(item))&&ElementBool(item,0x130)&&ElementTest(item,0x228)) {
    ElementBool(item,0x12c)=TRUE;ElementBool(item,0x130)=FALSE;changed=true;
   }
  }
  if(!changed) return false;
 }
}
bool PanelPlaceRows(CMFCRibbonPanel* panel,CDC* dc,const CRect& bounds,int width,int height,int captionHeight) {
 // Retail 0x1181fb..0x11880c. Tall elements occupy a separate strip (row 999).
 int cached=0;if(!panel->m_bIsCalcWidth&&ScalarMapLookup(panel->m_mapNonOptWidths,width,cached)) width=cached;
 auto items=Array(panel->m_arElements);int largeX=0,lastLargeHeight=0,previousLargeWidth=0,previousLargeHeight=0;
 BOOL previousLarge=FALSE,previousSeparator=FALSE;
 if(!panel->m_bFloatyMode) for(auto* item:items) {
  CSize size=ElementSize(item,dc);BOOL large=ElementTest(item,0x218)&&!ElementBool(item,0x12c)&&!ElementBool(item,0x130);
  BOOL separator=ElementTest(item,0x240);BOOL afterLarge=separator&&previousLarge&&!previousSeparator;
  if(large||afterLarge) {
   if(separator) { if(previousLargeWidth||previousLargeHeight) size.cy=lastLargeHeight; }
   else {previousLargeWidth=size.cx;previousLargeHeight=size.cy;lastLargeHeight=size.cy;}
   int h=bounds.bottom==0x7fff?size.cy:height;
   int left=bounds.left+panel->m_nXMargin+largeX;
   ElementBounds(item)={left,bounds.top,left+size.cx,bounds.top+h};ElementRow(item)=999;
   largeX+=size.cx+panel->m_nXMargin;
  }
  previousLarge=large;previousSeparator=afterLarge;
 }
 int x=largeX,y=0,rowHeight=0,maxBottom=0;std::vector<int> rowWidths;panel->m_nRows=0;
 for(auto* item:items) {
  CSize size=ElementSize(item,dc);auto& rect=ElementBounds(item);
  if(!size.cx&&!size.cy) {::SetRectEmpty(&rect);continue;}
  if(ElementRow(item)!=-1) continue;
  if(ElementTest(item,0x240)) {::SetRectEmpty(&rect);continue;}
  int previousHeight=rowHeight;
  if(x+size.cx+panel->m_nXMargin-1>width) {
   if(x==largeX) return false;
   y+=rowHeight+(panel->m_bFloatyMode?panel->m_nYMargin:0);
   rowWidths.push_back(x);++panel->m_nRows;x=largeX;previousHeight=0;
  }
  if(y+size.cy>height) return false;
  int left=bounds.left+panel->m_nXMargin+x,top=bounds.top+panel->m_nYMargin+y;
  rect={left,top,left+size.cx,top+size.cy};ElementRow(item)=panel->m_nRows;
  rowHeight=std::max(previousHeight,int(size.cy));x+=size.cx+panel->m_nXMargin-1;
  panel->m_nFullWidth=std::max(panel->m_nFullWidth,x-1);maxBottom=std::max(maxBottom,int(rect.bottom));
 }
 rowWidths.push_back(x);++panel->m_nRows;
 if(bounds.bottom==0x7fff) {panel->m_rect.bottom=panel->m_nYMargin+maxBottom+captionHeight;height=panel->m_rect.Height()-panel->m_nYMargin-captionHeight;}
 bool balanced=false;
 if(!panel->m_bIsQATPopup&&panel->m_nRows>1) for(;;) {
  int maximum=0,source=-1;for(int i=0;i<int(rowWidths.size());++i) if(rowWidths[i]>maximum) {maximum=rowWidths[i];source=i;}
  CMFCRibbonBaseElement* shortest=nullptr;int narrowest=9999;
  for(auto* item:items) {auto& rect=ElementBounds(item);int w=rect.right-rect.left;if(ElementRow(item)==source&&!::IsRectEmpty(&rect)&&w<narrowest) {shortest=item;narrowest=w;}}
  int target=-1;
  if(shortest) for(int i=source+1;i<int(rowWidths.size());++i) if(rowWidths[i]+narrowest<maximum) {target=i;break;}
  if(target<0) break;
  int destination=0,top=0;int oldLeft=ElementBounds(shortest).left;
  for(auto* item:items) {
   auto& rect=ElementBounds(item);
   if(ElementRow(item)==target) {destination=std::max(destination,int(rect.right)+panel->m_nXMargin);top=rect.top;}
   else if(ElementRow(item)==source&&rect.left>oldLeft) ::OffsetRect(&rect,-narrowest-panel->m_nXMargin,0);
  }
  auto& rect=ElementBounds(shortest);int h=rect.bottom-rect.top;rect={destination,top,destination+narrowest,top+h};ElementRow(shortest)=target;
  rowWidths[target]+=narrowest;rowWidths[source]-=narrowest;balanced=true;
 }
 if(balanced) {
  int right=0;for(auto* item:items) right=std::max(right,int(ElementBounds(item).right));
  panel->m_nFullWidth=right-panel->m_rect.left-panel->m_nXMargin;
 }
 if(bounds.bottom!=0x7fff&&!panel->m_bFloatyMode&&panel->m_nRows>1) {
  int gap=(height-panel->m_nRows*rowHeight)/(panel->m_nRows+1);
  if(gap>0) for(auto* item:items) if(ElementRow(item)!=999&&!::IsRectEmpty(&ElementBounds(item))) ::OffsetRect(&ElementBounds(item),0,(ElementRow(item)+1)*gap-ElementRow(item));
 }
 if(panel->m_bIsQATPopup&&rowHeight>0&&!items.empty()) {auto& rect=ElementBounds(items.back());rect.bottom=rect.top+rowHeight;}
 return true;
}
}
extern "C" CClientDC* impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC*,CWnd*);
extern "C" void impl___1CClientDC__UEAA_XZ(CClientDC*);
extern "C" CFont* impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC*,CFont*);
extern "C" CGdiObject* impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);
extern "C" int impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(CMFCRibbonCategory*,CDC*);
extern "C" void impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(CMFCRibbonCategory*,CMFCRibbonButton*);
extern "C" void* impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(void*,void*);
extern "C" void impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);
extern "C" void impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(CMFCRibbonPanelMenuBar*);
extern "C" void impl__SetActive_CMFCRibbonPanelMenuBar__QEAAXH_Z(CMFCRibbonPanelMenuBar*,int);
namespace {
void ElementEvent(CMFCRibbonBaseElement* element,size_t slot,BOOL value) {
 if(!openmfc::ribbon::IsCompactElement(element)) openmfc::ribbon::Call<void>(element,slot,value);
}
}
extern void* const g_retailVft_CMFCRibbonSeparator[];
namespace {
BOOL AlignByColumn(CMFCRibbonBaseElement* element) {
 return openmfc::ribbon::IsCompactElement(element)?TRUE:openmfc::ribbon::Call<BOOL>(element,0x338);
}
}

#include "detail/RibbonElementSideState.h"
extern "C" CObject* impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass*);

extern "C" CWnd* impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);

extern "C" void impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);

// CMFCRibbonPanel — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-23_impl.cpp, mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#include <cstring>
#include <string>

// Panel state resides at its retail offsets. Raw embedded-button storage is
// constructed and destroyed by RibbonContainerSupport; element state uses the
// element family's existing dispatch adapter until that family is modelled.
static CMFCRibbonBaseElement* PanelElementGetFocused(CMFCRibbonBaseElement* p) { return openmfc::ribbon_side::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(void*)>(p,0x3a8)(p); }
static CMFCRibbonBaseElement* PanelElementGetPressed(CMFCRibbonBaseElement* p) { return openmfc::ribbon_side::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(void*)>(p,0x390)(p); }
static CMFCRibbonBaseElement* PanelElementHitTest(CMFCRibbonBaseElement* p, long long point) { return openmfc::ribbon_side::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(void*,long long)>(p,0x268)(p,point); }
static void PanelElementRedraw(CMFCRibbonBaseElement* p) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(p,0x380)(p); }
static void PanelElementOnLButtonDown(CMFCRibbonBaseElement* p, long long point) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,long long)>(p,0x430)(p,point); }
static int PanelElementNotifyControlCommand(CMFCRibbonBaseElement* p, int a, int n, WPARAM w, LPARAM l) { return openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*,int,int,WPARAM,LPARAM)>(p,0x468)(p,a,n,w,l); }
static void PanelElementOnAfterChangeRect(CMFCRibbonBaseElement* p, CDC* dc) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CDC*)>(p,0x258)(p,dc); }
static int PanelElementSetACCData(CMFCRibbonBaseElement* p, CWnd* wnd, CAccessibilityData& data) { return openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*,CWnd*,CAccessibilityData&)>(p,0x168)(p,wnd,data); }
static void PanelElementCopyFrom(CMFCRibbonBaseElement* p, const CMFCRibbonBaseElement& src) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,const CMFCRibbonBaseElement&)>(p,0x2e0)(p,src); }
static void PanelElementGetVisibleElements(CMFCRibbonBaseElement* p, RibbonElementArray& array) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,RibbonElementArray&)>(p,0x3f0)(p,array); }
static void PanelElementOnUpdateCmdUI(CMFCRibbonBaseElement* p, CMFCRibbonCmdUI* ui, CFrameWnd* wnd, int disable) { return openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CMFCRibbonCmdUI*,CFrameWnd*,int)>(p,0x460)(p,ui,wnd,disable); }

namespace {

CMFCRibbonBaseElement* PanelHighlighted(const CMFCRibbonPanel* panel) { return panel->m_pHighlighted; }
void SetPanelHighlighted(const CMFCRibbonPanel* panel, CMFCRibbonBaseElement* element) { const_cast<CMFCRibbonPanel*>(panel)->m_pHighlighted=element; }

// Copy of the panel's native element array, taken under
// RibbonMutex() so that element thunks are called without holding it.
// Null entries are skipped for the existing element adapters.
std::vector<CMFCRibbonBaseElement*> PanelElements(const CMFCRibbonPanel* pPanel) {
    std::vector<CMFCRibbonBaseElement*> out;
    std::lock_guard<std::mutex> lock(openmfc::ribbon_state::RibbonMutex());

    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(pPanel->m_arElements)) {
        if (p != nullptr) out.push_back(p);
    }
    return out;
}

// The element rect (+0xc8); see the block comment above.
RECT ElementRect(const CMFCRibbonBaseElement* pElem) {
    if(!pElem) return RECT{};
    return openmfc::ribbon::Field<RECT>(pElem,0xc8);
}

// The panel's own m_rect (+0x10c) / m_rectCaption (+0xfc); see above.
RECT PanelRect(const CMFCRibbonPanel* pPanel) {
    return RECT{pPanel->m_rect.left,pPanel->m_rect.top,pPanel->m_rect.right,pPanel->m_rect.bottom};
}

POINT UnpackPoint(long long packed) {
    POINT pt;
    std::memcpy(&pt, &packed, sizeof pt);
    return pt;
}

bool PanelRuntimeClassIs(const CObject* pObject, const char* szName) {
    if (pObject == nullptr) return false;
    const CRuntimeClass* pClass = pObject->GetRuntimeClass();
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr && std::strcmp(pClass->m_lpszClassName, szName) == 0)
            return true;
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}

} // namespace

// Exported element / bar thunks the bodies below reach (definitions in
// CMFCRibbonBaseElement.cpp, CMFCRibbonButtonsGroup.cpp, CMFCRibbonEdit.cpp,
// CMFCRibbonGallery.cpp, CMFCRibbonBar.cpp).
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBaseElement__UEAAPEAV1_VCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long point);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long point);
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonBaseElement__MEAAHHH_K_J_Z(
    CMFCRibbonBaseElement* pThis, int bAccelerator, int nNotifyCode, WPARAM wParam, LPARAM lParam);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement* pThis, CDC* pDC);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(void* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery* pThis, int bIsRTL);
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup* pThis, int bShow);
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(void* pThis, int bShow);
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar* pThis);

// This file's own thunks, used before their definitions.
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption);
extern "C" void MS_ABI impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem);
extern "C" void MS_ABI impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(
    CMFCRibbonPanel* pThis, int nScrollOffset, int bIsDelta);

namespace {

// Element OnShow (vftable +0x260): the base slot is the inline no-op at
// mfc140u 0x27d0; the exported overrides are CMFCRibbonButtonsGroup (0xea950)
// and CMFCRibbonEdit (0xfc3e0, inherited by CMFCRibbonComboBox).
void ElementOnShow(CMFCRibbonBaseElement* pElem, BOOL bShow) {
    if(!openmfc::ribbon::IsCompactElement(pElem)) {openmfc::ribbon::Call<void>(pElem,0x260,bShow);return;}
    if (PanelRuntimeClassIs(pElem, "CMFCRibbonButtonsGroup"))
        impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(reinterpret_cast<CMFCRibbonButtonsGroup*>(pElem), bShow);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonEdit"))
        impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(pElem, bShow);
}

// Element OnRTLChanged (vftable +0x3f8): base is the same inline no-op; the
// exported overrides are CMFCRibbonButtonsGroup (0xeb760), CMFCRibbonEdit
// (0xfc860) and CMFCRibbonGallery (0x114c80).
void ElementOnRTLChanged(CMFCRibbonBaseElement* pElem, BOOL bIsRTL) {
    if(!openmfc::ribbon::IsCompactElement(pElem)) {openmfc::ribbon::Call<void>(pElem,0x3f8,bIsRTL);return;}
    if (PanelRuntimeClassIs(pElem, "CMFCRibbonButtonsGroup"))
        impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(reinterpret_cast<CMFCRibbonButtonsGroup*>(pElem), bIsRTL);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonEdit"))
        impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(pElem, bIsRTL);
    else if (PanelRuntimeClassIs(pElem, "CMFCRibbonGallery"))
        impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(reinterpret_cast<CMFCRibbonGallery*>(pElem), bIsRTL);
}

} // namespace


























// Symbol: ??1CMFCRibbonPanel@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonPanel__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMFCRibbonPanel*>(pThis)->CMFCRibbonPanel::~CMFCRibbonPanel();
}
// Symbol: ?Add@CMFCRibbonPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElement) {
    // Retail 0x116600.
    openmfc::ribbon::Call<int>(pThis,0x1b8,pElement,int(pThis->m_arElements.GetSize()));
}
// Symbol: ?AddSeparator@CMFCRibbonPanel@@UEAAXXZ
extern "C" void MS_ABI impl__AddSeparator_CMFCRibbonPanel__UEAAXXZ(CMFCRibbonPanel* pThis) {
    // Retail 0x116620.
    openmfc::ribbon::Call<int>(pThis,0x1c0,int(pThis->m_arElements.GetSize()));
}
// Symbol: ?GetCount@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__GetCount_CMFCRibbonPanel__QEBAHXZ(const CMFCRibbonPanel* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    return static_cast<int>(openmfc::ribbon::Array((const_cast<CMFCRibbonPanel*>(pThis))->m_arElements).size());
}
// Symbol: ?GetElement@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetElement_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__H_Z(
    const CMFCRibbonPanel* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    const auto elements = openmfc::ribbon::Array((const_cast<CMFCRibbonPanel*>(pThis))->m_arElements);
    if (nIndex >= static_cast<int>(elements.size())) return nullptr;
    return elements[static_cast<size_t>(nIndex)];
}
// Symbol: ?CreateObject@CMFCRibbonPanel@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonPanel__SAPEAVCObject__XZ() {
    return new CMFCRibbonPanel();
}
// Symbol: ?GetRuntimeClass@CMFCRibbonPanel@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonPanel__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonPanel* pThis) {
    return CMFCRibbonPanel::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonPanel@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanel__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonPanel::GetThisClass();
}
extern "C" int MS_ABI impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z(CMFCToolBar*,UINT,UINT,UINT,int,UINT,UINT,UINT);
extern "C" CMFCToolBarButton* MS_ABI impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(const CMFCToolBar*,int);
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonButtonsGroup*,CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(CMFCRibbonButtonsGroup*,CMFCToolBarImages*,CMFCToolBarImages*,CMFCToolBarImages*);
// Symbol: ?AddToolBar@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonButtonsGroup@@IIII@Z
extern "C" CMFCRibbonButtonsGroup* MS_ABI impl__AddToolBar_CMFCRibbonPanel__QEAAPEAVCMFCRibbonButtonsGroup__IIII_Z(
    CMFCRibbonPanel* pThis, unsigned int uiToolbarResID, unsigned int uiColdResID,
    unsigned int uiHotResID, unsigned int uiDisabledResID)
{
    // Retail 0x116810: separators end groups; only the final group is returned.
    using namespace openmfc::ribbon;
    CMFCToolBar toolbar;
    if(!impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z(&toolbar,uiToolbarResID,uiColdResID,0,TRUE,uiDisabledResID,0,uiHotResID)) return nullptr;
    CMFCToolBarImages *images=nullptr,*hot=nullptr,*disabled=nullptr;
    if(toolbar.m_bLocked) {
        images=&toolbar.m_ColdImagesLocked;
        hot=&toolbar.m_ImagesLocked;
        disabled=&toolbar.m_DisabledImagesLocked;
        if(images->GetCount()>0) { if(!uiHotResID) hot=nullptr; }
        else { images=hot; hot=nullptr; }
    }
    std::vector<CMFCRibbonBaseElement*> pending;
    auto appendGroup=[&]() {
        auto* group=static_cast<CMFCRibbonButtonsGroup*>(::operator new(0x670));
        ConstructGroup(group,g_retailVft_CMFCRibbonButtonsGroup);
        for(auto* button:pending) impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group,button);
        impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(group,images,hot,disabled);
        Call<void>(pThis,0x1a8,static_cast<CMFCRibbonBaseElement*>(group));
        pending.clear();
        return group;
    };
    for(int i=0;i<toolbar.m_Buttons.GetCount();++i) {
        auto* source=impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(&toolbar,i);
        if(source->m_nStyle&1) { if(!pending.empty()) appendGroup(); }
        else {
            auto* button=new CMFCRibbonButton;
            Call<void>(button,0x170,source->m_nID);
            Call<void>(button,0x178,source->m_strText.GetString());
            button->m_nSmallImageIndex=source->m_bUserButton?source->m_iUserImage:source->m_iImage;
            pending.push_back(button);
        }
    }
    return pending.empty()?nullptr:appendGroup();
}
// Symbol: ?CalcTotalWidth@CMFCRibbonPanel@@IEAAHXZ
extern "C" int MS_ABI impl__CalcTotalWidth_CMFCRibbonPanel__IEAAHXZ(
    CMFCRibbonPanel* pThis)
{
    // Retail 0x119ef0.
    int right=0;
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) {
        auto rect=ElementRect(element);
        if(!::IsRectEmpty(&rect)) right=(std::max)(right,int(rect.right));
    }
    return (std::max)(0,right-pThis->m_nXMargin/2-pThis->m_rect.left-1);
}
// Symbol: ?CancelMode@CMFCRibbonPanel@@IEAAXXZ
extern "C" void MS_ABI impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis)
{
    // Retail 0x11ac30. Compact element callbacks remain with the element family.
    pThis->m_bMouseIsDown=FALSE;
    if(pThis->m_pHighlighted) {
        auto* hot=pThis->m_pHighlighted;
        if(openmfc::ribbon_side::IsOwnObject(hot)) {
            hot->m_bIsHighlighted=hot->m_bIsPressed=hot->m_bIsFocused=FALSE;
        } else {
            openmfc::ribbon::Field<BOOL>(hot,0x13c)=FALSE;
            openmfc::ribbon::Call<void>(hot,0x450,FALSE);
            hot=pThis->m_pHighlighted;
            openmfc::ribbon::Field<BOOL>(hot,0x144)=FALSE;
            openmfc::ribbon::Field<BOOL>(hot,0x140)=FALSE;
            openmfc::ribbon::Call<void>(hot,0x458,FALSE);
        }
        openmfc::ribbon::Call<void>(pThis,0x220,pThis->m_pHighlighted);
        pThis->m_pHighlighted=nullptr;
    }
    if(pThis->m_bIsHighlighted) {
        pThis->m_bIsHighlighted=FALSE;
        auto* window=openmfc::ribbon::Call<CWnd*>(pThis,0x158);
        if(window&&window->m_hWnd) {
            window=openmfc::ribbon::Call<CWnd*>(pThis,0x158);
            ::RedrawWindow(window->m_hWnd,reinterpret_cast<RECT*>(&pThis->m_rect),nullptr,0x105);
        }
    }
}

// Symbol: ?CenterElementsInColumn@CMFCRibbonPanel@@IEAAXHHH@Z
extern "C" void MS_ABI impl__CenterElementsInColumn_CMFCRibbonPanel__IEAAXHHH_Z(CMFCRibbonPanel* pThis,int first,int last,int captionHeight) {
    // Retail 0x119ff0.
    using namespace openmfc::ribbon;
    if(first>last||first<0||last<0) return;
    if(last>=pThis->m_arElements.GetSize()) AfxThrowInvalidArgException();
    int delta=std::max(0,int(pThis->m_rect.bottom-ElementBounds(pThis->m_arElements[last]).bottom-pThis->m_nYMargin-captionHeight)/2);
    for(int i=first;i<=last;++i) ::OffsetRect(&ElementBounds(pThis->m_arElements[i]),0,delta);
}
// Symbol: ?CleanUpSizes@CMFCRibbonPanel@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(
    CMFCRibbonPanel* pThis)
{
    // Retail 0x11c7a0.
    pThis->m_arWidths.RemoveAll();
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) {
        if(!element) continue;
        openmfc::ribbon_side::CallCleanUpSizes(element);
    }
    openmfc::ribbon::Call<void>(pThis->m_btnDefault,0x318);
}

// Symbol: ?CommonInit@CMFCRibbonPanel@@IEAAXPEB_WPEAUHICON__@@@Z
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonPanel__IEAAXPEB_WPEAUHICON_____Z(CMFCRibbonPanel* pThis,const wchar_t* name,HICON icon) {
    // Retail 0x116260.
    openmfc::ribbon::Field<void*>(pThis->m_btnDefault,0x278)=pThis;
    openmfc::ribbon::Field<HICON>(pThis->m_btnDefault,0x270)=icon;
    unsigned int id=impl__m_nNextPanelID_CMFCRibbonPanel__1IA;
    if(id+0x6c<=6) id=static_cast<unsigned int>(-109);
    impl__m_nNextPanelID_CMFCRibbonPanel__1IA=id-1;
    openmfc::ribbon::Field<UINT>(pThis->m_btnDefault,0x118)=id;
    pThis->m_strName=name ? name : L"";
    int newline=pThis->m_strName.Find(L'\n');
    if(newline>=0) {
        openmfc::ribbon::Field<CString>(pThis->m_btnDefault,0xa8)=pThis->m_strName.Mid(newline+1);
        pThis->m_strName=pThis->m_strName.Left(newline);
    }
    openmfc::ribbon::Field<CString>(pThis->m_btnDefault,0xa0)=pThis->m_strName;
    pThis->m_bShowCaption=pThis->m_bForceCollpapse=pThis->m_bIsHighlighted=pThis->m_bIsCalcWidth=FALSE;
    pThis->m_bAlignByColumn=TRUE; pThis->m_bCenterColumnVert=FALSE;
    pThis->m_bMenuMode=pThis->m_bIsDefaultMenuLook=pThis->m_bFloatyMode=pThis->m_bIsQATPopup=FALSE;
    pThis->m_bIsFirst=pThis->m_bIsLast=TRUE;
    pThis->m_bJustifyColumns=pThis->m_bSizeIsLocked=pThis->m_bScrollDnAvailable=pThis->m_bTruncateCaption=pThis->m_bMouseIsDown=FALSE;
    pThis->m_nCurrWidthIndex=pThis->m_nFullWidth=pThis->m_nRows=pThis->m_nScrollOffset=0;
    pThis->m_nXMargin=4; pThis->m_nYMargin=2;
    pThis->m_rectCaption.SetRectEmpty(); pThis->m_rect.SetRectEmpty(); pThis->m_rectMenuAreaTop.SetRectEmpty(); pThis->m_rectMenuAreaBottom.SetRectEmpty();
    pThis->m_dwData=0; pThis->m_pScrollBar=nullptr; pThis->m_pParent=nullptr; pThis->m_pParentMenuBar=nullptr; pThis->m_pPaletteButton=nullptr; pThis->m_pHighlighted=nullptr;
}
// Symbol: ?CopyFrom@CMFCRibbonPanel@@MEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel* pThis,CMFCRibbonPanel& src)
{
    // Retail 0x116070 appends widths and cloned elements to the destination.
    pThis->m_strName=src.m_strName;pThis->m_dwData=src.m_dwData;pThis->m_pParent=src.m_pParent;
    pThis->m_nXMargin=src.m_nXMargin;pThis->m_nYMargin=src.m_nYMargin;
    pThis->m_bShowCaption=src.m_bShowCaption;pThis->m_bAlignByColumn=src.m_bAlignByColumn;
    pThis->m_bCenterColumnVert=src.m_bCenterColumnVert;pThis->m_bJustifyColumns=src.m_bJustifyColumns;
    for(auto width:openmfc::ribbon::Array(src.m_arWidths)) pThis->m_arWidths.Add(width);
    for(auto* original:openmfc::ribbon::Array(src.m_arElements)) {
        auto* clone=static_cast<CMFCRibbonBaseElement*>(impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(original->GetRuntimeClass()));
        openmfc::ribbon_side::CallCopyFrom(clone,*original);
        openmfc::ribbon_side::CallSetOriginal(clone,original);
        pThis->m_arElements.Add(clone);
    }
    auto* launch=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch);
    auto* original=reinterpret_cast<CMFCRibbonBaseElement*>(src.m_btnLaunch);
    openmfc::ribbon_side::CallCopyFrom(launch,*original);
    openmfc::ribbon_side::CallSetOriginal(launch,original);
}
#include "detail/FrameVirtualCall.h"
extern "C" void MS_ABI impl__OnDrawPaletteMenu_CMFCRibbonPanel__IEAAXPEAVCDC___Z(CMFCRibbonPanel*,CDC*);
// Symbol: ?DoPaint@CMFCRibbonPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC)
{
    // Retail 0x116ca0: clip background, caption, embedded buttons and elements.
    using namespace openmfc::ribbon;
    using openmfc::detail::FrameCompatibleVirtualCall;
    if(pThis->m_rect.IsRectEmpty()) return;
    RECT clip{},intersection{};
    Call<int>(pDC,0xb0,&clip);
    if(!::IntersectRect(&intersection,reinterpret_cast<const RECT*>(&pThis->m_rect),&clip)) return;
    COLORREF oldColor=::GetTextColor(pDC->m_hAttribDC),textColor;
    if(pThis->m_pParent&&!pThis->m_pPaletteButton) {
        textColor=FrameCompatibleVirtualCall<0x450>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawRibbonPanel,
            pDC,pThis,pThis->m_rect,pThis->m_rectCaption);
    } else {
        if(!Field<int>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0)) {
            impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
            Field<int>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0)=1;
        }
        textColor=Field<COLORREF>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x74);
    }
    if(!pThis->m_rectCaption.IsRectEmpty()&&::IntersectRect(&intersection,reinterpret_cast<const RECT*>(&pThis->m_rectCaption),&clip))
        FrameCompatibleVirtualCall<0x458>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawRibbonPanelCaption,
            pDC,pThis,pThis->m_rectCaption);
    if(::IntersectRect(&intersection,&ElementBounds(pThis->m_btnLaunch),&clip)) Call<void>(pThis->m_btnLaunch,0x308,pDC);
    Call<COLORREF>(pDC,0x70,textColor);
    if(!::IsRectEmpty(&ElementBounds(pThis->m_btnDefault))) {
        if(::IntersectRect(&intersection,&ElementBounds(pThis->m_btnDefault),&clip)) Call<void>(pThis->m_btnDefault,0x308,pDC);
    } else if(pThis->m_pPaletteButton) {
        impl__OnDrawPaletteMenu_CMFCRibbonPanel__IEAAXPEAVCDC___Z(pThis,pDC);
    } else {
        if(pThis->m_bIsDefaultMenuLook&&pThis->m_pParentMenuBar) {
            auto* menu=pThis->m_pParentMenuBar;
            BOOL old=menu->m_bDisableSideBarInXPMode; menu->m_bDisableSideBarInXPMode=FALSE;
            FrameCompatibleVirtualCall<0x78>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnFillBarBackground,
                pDC,menu,pThis->m_rect,pThis->m_rect,FALSE);
            pThis->m_pParentMenuBar->m_bDisableSideBarInXPMode=old;
        }
        for(int i=0;i<pThis->m_arElements.GetSize();++i) {
            auto* element=pThis->m_arElements[i];
            if(!::IntersectRect(&intersection,&ElementBounds(element),&clip)) continue;
            Call<COLORREF>(pDC,0x70,textColor);
            BOOL old=element->m_bIsHighlighted;
            if(pThis->m_bMenuMode&&Call<BOOL>(element,0x1d8)&&!pThis->m_pHighlighted) element->m_bIsHighlighted=TRUE;
            Call<void>(element,0x308,pDC);
            element->m_bIsHighlighted=old;
        }
    }
    Call<COLORREF>(pDC,0x70,oldColor);
}
// Symbol: ?EnableLaunchButton@CMFCRibbonPanel@@QEAAXIHPEB_W@Z
extern "C" void MS_ABI impl__EnableLaunchButton_CMFCRibbonPanel__QEAAXIHPEB_W_Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, int nIconIndex, const wchar_t* lpszKeys)
{
    // Retail 0x1165a0: ID, small image index, then SetKeys.
    using namespace openmfc::ribbon;
    Call<void>(pThis->m_btnLaunch,0x170,uiCmdID);
    Field<int>(pThis->m_btnLaunch,0x1b8)=nIconIndex;
    Call<void>(pThis->m_btnLaunch,0x180,lpszKeys,static_cast<const wchar_t*>(nullptr));
}
// NOT-A-STUB: retail RVA 0x11b1a0 searches child slot +0x358, launch, then default-button data.
// Symbol: ?FindByData@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(
    const CMFCRibbonPanel* pThis, unsigned long long dwData) {
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) {
        auto* found=openmfc::ribbon_side::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(const void*,ULONGLONG)>(element,0x358)(element,dwData);
        if(found) return found;
    }
    auto* launch=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnLaunch));
    if(auto* found=openmfc::ribbon_side::VSlot<CMFCRibbonBaseElement* (MS_ABI*)(const void*,ULONGLONG)>(launch,0x358)(launch,dwData)) return found;
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault));
    return button->m_dwData==dwData?button:nullptr;
}

// Symbol: ?FindByID@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(
    const CMFCRibbonPanel* pThis, unsigned int nID) {
    // Retail 0x11b0f0.
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements))
        if(auto* found=openmfc::ribbon_side::CallFindByID(element,nID)) return found;
    auto* launch=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnLaunch));
    if(auto* found=openmfc::ribbon_side::CallFindByID(launch,nID)) return found;
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault));
    return button->GetID()==nID?button:nullptr;
}

// Symbol: ?GetCaptionSize@CMFCRibbonPanel@@IEBA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCaptionSize_CMFCRibbonPanel__IEBA_AVCSize__PEAVCDC___Z(const CMFCRibbonPanel* pThis,CSize* pRet,CDC* pDC) {
    // Retail 0x119f70.
    *pRet=CSize(0,0);if(pThis->m_bFloatyMode) return pRet;
    SIZE measured{};::GetTextExtentPoint32W(pDC->m_hDC,pThis->m_strName.GetString(),pThis->m_strName.GetLength(),&measured);
    pRet->cy=measured.cy+1+pThis->m_nYMargin;pRet->cx=measured.cx;
    if(openmfc::ribbon::Field<UINT>(pThis->m_btnLaunch,0x118)>0) pRet->cx+=1+pRet->cy;
    return pRet;
}
// Symbol: ?GetDroppedDown@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel* pThis)
{
    // Retail 0x11b960.
    if(!::IsRectEmpty(&openmfc::ribbon::Field<RECT>(pThis->m_btnDefault,0xc8))) {
        auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault));
        if(auto* element=openmfc::ribbon_side::CallGetDroppedDown(button)) return element;
    }
    for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) if(auto* element=openmfc::ribbon_side::CallGetDroppedDown(item)) return element;
    return nullptr;
}
// Retail 0x115d70 / CommonInit 0x116260.
CMFCRibbonPanel::CMFCRibbonPanel(const wchar_t* name, HICON icon) {
    openmfc::ribbon::ConstructEmbeddedElement(m_btnLaunch,g_retailVft_CMFCRibbonLaunchButton,sizeof(m_btnLaunch),true);
    openmfc::ribbon::ConstructEmbeddedElement(m_btnDefault,g_retailVft_CMFCRibbonDefaultPanelButton,sizeof(m_btnDefault),true);
    impl__CommonInit_CMFCRibbonPanel__IEAAXPEB_WPEAUHICON_____Z(this,name,icon);
    openmfc::ribbon::ConstructScalarMap(m_mapNonOptWidths);
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonPanel;
}
CMFCRibbonPanel::~CMFCRibbonPanel() {
    // Retail 0x1164c0 closes a dropped-down element before releasing members.
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonPanel;
    if(auto* element=impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(this)) openmfc::ribbon_side::CallClosePopupMenu(element);
    for(auto element:openmfc::ribbon::Array(m_arElements)) if(element) delete element;
    if(auto icon=openmfc::ribbon::Field<HICON>(m_btnDefault,0x270)) ::DestroyIcon(icon);
    openmfc::ribbon::DestroyScalarMap(m_mapNonOptWidths);
    openmfc::ribbon::DestroyEmbeddedElement(m_btnDefault,true);
    openmfc::ribbon::DestroyEmbeddedElement(m_btnLaunch,true);
}
void CMFCRibbonPanel::Add(CMFCRibbonBaseElement* element) {
    openmfc::ribbon::Call<int>(this,0x1b8,element,int(m_arElements.GetSize()));
}
void CMFCRibbonPanel::AddSeparator() {
    openmfc::ribbon::Call<int>(this,0x1c0,int(m_arElements.GetSize()));
}
int CMFCRibbonPanel::GetCount() const {

    return static_cast<int>(openmfc::ribbon::Array(this->m_arElements).size());
}
CMFCRibbonBaseElement* CMFCRibbonPanel::GetElement(int nIndex) const {

    if (nIndex < 0 || nIndex >= static_cast<int>(openmfc::ribbon::Array(this->m_arElements).size())) return nullptr;
    return openmfc::ribbon::Array(this->m_arElements)[static_cast<size_t>(nIndex)];
}
CString CMFCRibbonPanel::GetName() const { return m_strName; }
// Symbol: ??0CMFCRibbonPanel@@IEAA@PEAVCMFCRibbonGallery@@@Z
// CMFCRibbonPanel::CMFCRibbonPanel()
extern "C" void* MS_ABI impl___0CMFCRibbonPanel__IEAA_PEAVCMFCRibbonGallery___Z(void* storage, CMFCRibbonGallery* gallery) {
    auto* panel=new(storage) CMFCRibbonPanel();
    panel->m_pPaletteButton=gallery;
    return panel;
}
// Symbol: ??0CMFCRibbonPanel@@IEAA@PEB_WPEAUHICON__@@@Z
// CMFCRibbonPanel::CMFCRibbonPanel(const wchar_t* lpszName, HICON hIcon)
extern "C" void* MS_ABI impl___0CMFCRibbonPanel__IEAA_PEB_WPEAUHICON_____Z(
    void* storage, const wchar_t* pName, HICON hIcon) {
    return new(storage) CMFCRibbonPanel(pName,hIcon);
}
//=============================================================================
// CMFCRibbonPanel -- element-collection and list-mutation exports.
//
// The retail panel keeps its elements in a CArray at +0x6d8 (data) / +0x6e0
// (count) and dispatches to the element virtuals for the per-element work.
// OpenMFC's clean-room CMFCRibbonPanel declares none of those members and
// CMFCRibbonBaseElement declares none of those virtuals, so the element list
// lives in the ribbon_state side table (see CMFCRibbonPanel::Add above) and
// the bodies below call the exported base-element implementations directly
// instead of dispatching through a vtable.  A separator is a null entry in
// that list (see CMFCRibbonPanel::AddSeparator above), so null entries are
// skipped by every scan.
//=============================================================================

// Base-element implementations the retail panel reaches through the element
// vtable; definitions live in featurepack/ribbon/CMFCRibbonBaseElement.cpp.
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonBaseElement* pThis, CList<unsigned int, unsigned int>& lstIDs);
// CMFCRibbonCmdUI is not declared by the clean-room headers; only a pointer
// to it crosses the OnUpdateCmdUI signature below.
class CMFCRibbonCmdUI;
class CMFCRibbonPanelMenu;
class CMFCRibbonDefaultPanelButton;
// CMFCRibbonBaseElement::CopyFrom (element vtable +0x2e0); the definition in
// featurepack/ribbon/CMFCRibbonBaseElement.cpp copies the modeled command ID.

// CMFCRibbonButton::SetMenu overloads -- defined in
// featurepack/ribbon/CMFCRibbonButton.cpp (typed, currently no-op bodies).
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, unsigned int uiMenuResID, int bRightAlign, int bTopAlign);
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
    CMFCRibbonButton* pThis, HMENU hMenu, int bRightAlign, int bTopAlign);

namespace {

// Native links: panel +0x158 and category +0x760 (retail CommonInit).
const CMFCRibbonCategory* PanelParentCategory(const CMFCRibbonPanel* pPanel)
{
    return pPanel ? pPanel->m_pParent : nullptr;
}

const CMFCRibbonBar* CategoryParentBar(const CMFCRibbonCategory* pCategory)
{
    return pCategory ? pCategory->m_pParentRibbonBar : nullptr;
}

// OpenMFC currently carries TWO CRuntimeClass descriptors for every ribbon
// class: the file-scope globals in featurepack/ribbon/RuntimeClasses.cpp
// (what the exported GetThisClass thunks return, and therefore what an MSVC
// client's RUNTIME_CLASS() chain reaches) and the static members defined by
// IMPLEMENT_DYNAMIC in detail/MfccoreSupport.cpp (what the vtable of an
// object constructed inside this DLL returns from GetRuntimeClass).  Checked
// with nm on build-phase4/obj: `D classCMFCRibbonButton` in RuntimeClasses.o
// versus `D _ZN16CMFCRibbonButton21classCMFCRibbonButtonE` in
// MfccoreSupport.o.  Retail's IsKindOf / IsDerivedFrom compare descriptor
// pointers; across those two worlds a pointer compare never matches, so the
// class tests in this file walk the m_pfnGetBaseClass chain and compare
// m_lpszClassName instead.  Class names are unique, so the answer is the one
// retail's pointer compare gives.  This is a deviation forced by the duplicate
// descriptors; drop it once a single descriptor per class exists.
bool RuntimeClassDerivesFrom(const CRuntimeClass* pClass, const char* szName)
{
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr &&
            std::strcmp(pClass->m_lpszClassName, szName) == 0) {
            return true;
        }
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}

// vtable slot 0 is GetRuntimeClass for MSVC-built and OpenMFC-built objects
// alike (see the header comment of core/runtime/CObject.cpp).
bool ObjectIsKindOf(const CObject* pObject, const char* szName)
{
    if (pObject == nullptr) return false;
    return RuntimeClassDerivesFrom(pObject->GetRuntimeClass(), szName);
}

} // namespace

namespace {

// The IAccessible entry points below take/return a VARIANT.  On x64 a VARIANT
// is 16 bytes, so MSVC passes it by pointer to a caller-owned copy -- which is
// exactly what the retail bodies do (`cmpw $0x3,(%rdx)`, `mov %eax,0x8(%rdi)`).
// Only the two fields those bodies touch are needed here: the discriminant at
// +0 and the long at +8.
struct RibbonAccVariant {
    unsigned short vt;
    unsigned short wReserved1;
    unsigned short wReserved2;
    unsigned short wReserved3;
    long           lVal;
};
static_assert(sizeof(RibbonAccVariant) >= 12, "VARIANT prefix");

constexpr unsigned short kVarTypeEmpty = 0;   // VT_EMPTY
constexpr unsigned short kVarTypeI4 = 3;      // VT_I4
constexpr long kHrOk = 0L;                    // S_OK
constexpr long kHrFalse = 1L;                 // S_FALSE
constexpr long kHrInvalidArg = (long)0x80070057L; // E_INVALIDARG

// NAVDIR_* constants from oleacc.h, as retail's accNavigate dispatches on
// them (the `sub $3 / sub $1 ...` chain starting at the instruction
// 0x18011d6ab inside accNavigate, entry RVA 0x11d650 in mfc140u).
constexpr long kNavDirLeft = 3;
constexpr long kNavDirRight = 4;
constexpr long kNavDirNext = 5;
constexpr long kNavDirPrevious = 6;
constexpr long kNavDirFirstChild = 7;
constexpr long kNavDirLastChild = 8;

}

extern "C" void impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel*,CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>&);
extern "C" void impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
// Symbol: ?accDoDefaultAction@CMFCRibbonPanel@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonPanel__MEAAJUtagVARIANT___Z(CMFCRibbonPanel* pThis,const RibbonAccVariant* pvarChild)
{
    // Retail 0x11d9a0.
    if(!pvarChild||pvarChild->vt!=kVarTypeI4) return kHrInvalidArg;
    if(!pvarChild->lVal) return kHrFalse;
    CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*> visible;
    impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis,visible);
    INT_PTR i=pvarChild->lVal-1;
    if(i<0||i>=visible.GetSize()) return kHrInvalidArg;
    auto* element=visible[i];
    if(!element) return kHrFalse;
    if(openmfc::ribbon_side::IsOwnObject(element)) impl__OnAccDefaultAction_CMFCRibbonBaseElement__UEAAXXZ(element);
    else openmfc::ribbon::Call<void>(element,0x2c8);
    return kHrOk;
}

// CMFCRibbonPanel::accHitTest(long, long, VARIANT*) -- retail (RVA 0x11e560),
// transcribed:
//     if (pvarChild == NULL) return E_INVALIDARG;
//     pvarChild->vt = VT_I4; pvarChild->lVal = 0;   // movw $0x3 / movl $0x0
//     if (<pointer at +0x158> == NULL)      return S_FALSE;   // 0x18011e6e3
//     CWnd* pWnd = GetParentWnd();                            // vtable +0x158
//     if (pWnd == NULL || pWnd->m_hWnd == NULL) return S_FALSE;
//     ... map the screen point through the parent window, walk the visible
//     elements and, on a hit, set pvarChild->lVal = i + 1 ...
//     return S_OK;
// The +0x158 parent-category pointer is not declared by the clean-room
// CMFCRibbonPanel, so retail's first bail-out is the only reachable path and
// the result -- VT_I4 / 0 written, S_FALSE returned -- is exact for the
// modeled state.  Returning S_OK while leaving the caller's VARIANT untouched
// (what the generated stub did) would hand an accessibility client an
// uninitialised child id.
// TODO(clean-room): partially transcribed -- the parent link and the panel /
// element rects are not modeled, so no child can be hit.
// Symbol: ?accHitTest@CMFCRibbonPanel@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonPanel__MEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonPanel* /*pThis*/, long /*xLeft*/, long /*yTop*/, RibbonAccVariant* pvarChild)
{
    if (pvarChild == nullptr) return kHrInvalidArg;
    pvarChild->vt = kVarTypeI4;
    pvarChild->lVal = 0;
    return kHrFalse; // no parent window is modeled: nothing can be hit
}

// Symbol: ?accLocation@CMFCRibbonPanel@@MEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonPanel__MEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonPanel* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, const RibbonAccVariant* pvarChild)
{
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return kHrInvalidArg;
    if (pvarChild == nullptr || pvarChild->vt != kVarTypeI4) return kHrOk;
    if(pvarChild->lVal>0) {
        openmfc::ribbon::Call<int>(pThis,0x160,pvarChild->lVal);
        const RECT& rect=openmfc::ribbon::Field<RECT>(pThis,0x7c);
        *pxLeft=rect.left;*pyTop=rect.top;*pcxWidth=rect.right-rect.left;*pcyHeight=rect.bottom-rect.top;
        return kHrOk;
    }
    if(pvarChild->lVal<0) return kHrOk;

    CWnd* pWnd = openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ)>(pThis,0x158)(pThis);
    if (pWnd == nullptr || pWnd->m_hWnd == nullptr) return kHrFalse;

    RECT rect = PanelRect(pThis);
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pWnd, &rect);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return kHrOk;
}

// CMFCRibbonPanel::accNavigate(long, VARIANT, VARIANT*) -- retail (RVA
// 0x11e3c0; mfc140u RVA 0x11d650), transcribed:
//     if (pvarEndUpAt == NULL) return E_INVALIDARG;
//     pvarEndUpAt->vt = VT_EMPTY;                       // `mov %ax,(%r9)`, eax 0
//     if (varStart.vt != VT_I4) return E_INVALIDARG;
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                           // 0x18011cfa0 (mfc140u)
//     switch (navDir) {                                 // `sub $3 / sub $1 ...` chain
//     case NAVDIR_FIRSTCHILD:                           // 7
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = 1; return S_OK;
//     case NAVDIR_LASTCHILD:                            // 8
//         if (varStart.lVal != 0) return S_FALSE;
//         pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = ar.GetSize(); return S_OK;
//     case NAVDIR_RIGHT: case NAVDIR_NEXT:              // 4, 5
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal + 1;
//             if (pvarEndUpAt->lVal <= ar.GetSize()) return S_OK;
//             pvarEndUpAt->vt = VT_EMPTY; return S_FALSE;
//         }
//         <sibling panel: m_pParent (+0x158) -> GetPanelIndex(this) + 1 <
//          m_pParent->panel count (+0x7b0) ? GetPanel(i) : S_FALSE>
//     case NAVDIR_LEFT: case NAVDIR_PREVIOUS:           // 3, 6
//         if (varStart.lVal != 0) {
//             pvarEndUpAt->vt = VT_I4; pvarEndUpAt->lVal = varStart.lVal - 1;
//             if (pvarEndUpAt->lVal > 0) return S_OK;
//             pvarEndUpAt->vt = VT_EMPTY; return S_FALSE;
//         }
//         <sibling panel: GetPanelIndex(this) - 1 >= 0 ? GetPanel(i) : S_FALSE>
//     default: return S_FALSE;                          // UP, DOWN, anything else
//     }
//     // sibling panel found: pvarEndUpAt->vt = VT_DISPATCH (9);
//     // pPanel->ExternalAddRef();                       // 0x18026cd80 (mfc140u)
//     // pvarEndUpAt->pdispVal = pPanel->GetInterface(&IID_IDispatch); // 0x18026ce40,
//     // return S_OK;                                   // IID {00020400-...-46} at 0x1802d9b48
// Note that FIRSTCHILD does not test ar.GetSize(): retail answers child 1
// even for a panel with no visible element, and LASTCHILD answers 0 then.
// The validation, the VT_EMPTY pre-write, the navDir dispatch and the index
// stepping are reproduced exactly against the modeled visible-child count,
// which is 0 for every OpenMFC panel (element rects are not modeled -- the
// same count get_accChildCount below reports).
// Deviation: the lVal == 0 sibling-panel branch returns S_FALSE with
// VT_EMPTY even when a neighbouring panel exists.  Retail hands back that
// panel's IDispatch, which needs a CCmdTarget-derived panel; the clean-room
// CMFCRibbonPanel derives from CObject and has no IDispatch to return.
// Signature: `this` in RCX, navDir in EDX, varStart by pointer in R8,
// pvarEndUpAt in R9.
// TODO(clean-room): partially transcribed -- element rects (the visible
// set) and the panel's IDispatch are not modeled.
// Symbol: ?accNavigate@CMFCRibbonPanel@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonPanel__MEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonPanel* /*pThis*/, long navDir, const RibbonAccVariant* pvarStart,
    RibbonAccVariant* pvarEndUpAt)
{
    if (pvarEndUpAt == nullptr) return kHrInvalidArg;
    pvarEndUpAt->vt = kVarTypeEmpty;
    if (pvarStart == nullptr || pvarStart->vt != kVarTypeI4) return kHrInvalidArg;

    const long nVisible = 0;    // modeled visible-child set (see get_accChildCount)
    const long lStart = pvarStart->lVal;

    switch (navDir) {
    case kNavDirFirstChild:
        if (lStart != 0) return kHrFalse;
        pvarEndUpAt->vt = kVarTypeI4;
        pvarEndUpAt->lVal = 1;
        return kHrOk;
    case kNavDirLastChild:
        if (lStart != 0) return kHrFalse;
        pvarEndUpAt->vt = kVarTypeI4;
        pvarEndUpAt->lVal = nVisible;
        return kHrOk;
    case kNavDirRight:
    case kNavDirNext:
        if (lStart != 0) {
            pvarEndUpAt->vt = kVarTypeI4;
            pvarEndUpAt->lVal = lStart + 1;
            if (pvarEndUpAt->lVal <= nVisible) return kHrOk;
            pvarEndUpAt->vt = kVarTypeEmpty;
            return kHrFalse;
        }
        return kHrFalse;    // sibling panel: no IDispatch to hand back (see above)
    case kNavDirLeft:
    case kNavDirPrevious:
        if (lStart != 0) {
            pvarEndUpAt->vt = kVarTypeI4;
            pvarEndUpAt->lVal = lStart - 1;
            if (pvarEndUpAt->lVal > 0) return kHrOk;
            pvarEndUpAt->vt = kVarTypeEmpty;
            return kHrFalse;
        }
        return kHrFalse;    // sibling panel: no IDispatch to hand back (see above)
    default:
        return kHrFalse;
    }
}

// CMFCRibbonPanel::get_accChildCount(long*) -- retail (RVA 0x11e200),
// transcribed:
//     if (pcountChildren == NULL) return E_INVALIDARG;
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                       // 0x18011dd10
//     *pcountChildren = ar.GetSize();
//     return S_OK;
// CMFCRibbonPanel::GetVisibleElements dispatches to each element's
// GetVisibleElements (base implementation RVA 0x11b90: append `this` only
// when the element rect at +0xc8 is not empty).  OpenMFC models no element
// rects, so the visible set is always empty and the count is always 0.
// TODO(clean-room): partially transcribed -- element rects are not modeled,
// so the reported child count is always 0.
// Symbol: ?get_accChildCount@CMFCRibbonPanel@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonPanel__MEAAJPEAJ_Z(
    CMFCRibbonPanel* /*pThis*/, long* pcountChildren)
{
    if (pcountChildren == nullptr) return kHrInvalidArg;
    *pcountChildren = 0;
    return kHrOk;
}

// CMFCRibbonPanel::get_accParent(IDispatch**) -- retail (RVA 0x11e1a0),
// transcribed:
//     if (ppdispParent == NULL) return E_INVALIDARG;
//     CCmdTarget* pParent = <pointer at +0x158>;        // parent category
//     pParent->ExternalAddRef();                        // 0x18026bb40
//     *ppdispParent = pParent->GetInterface(&IID_IDispatch); // 0x18026bc00
//     return *ppdispParent != NULL ? S_OK : E_INVALIDARG;
// (the trailing `neg/sbb/not/and 0x80070057` sequence is exactly that
// conditional).  Note that retail does NOT test the +0x158 pointer: with no
// parent category it calls ExternalAddRef on NULL and faults.  There is
// therefore no "retail no-parent path" to copy; E_INVALIDARG is retail's
// answer for the neighbouring case -- a parent that exposes no IDispatch --
// and it is the honest one here, since the +0x158 parent pointer is not
// declared by the clean-room CMFCRibbonPanel and no parent IDispatch can be
// produced.  *ppdispParent is cleared first so the caller never reads an
// uninitialised interface pointer.
// TODO(clean-room): partially transcribed -- the +0x158 parent link is not
// modeled, so the parent IDispatch is never available.
// Symbol: ?get_accParent@CMFCRibbonPanel@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonPanel__MEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonPanel* /*pThis*/, void** ppdispParent)
{
    if (ppdispParent == nullptr) return kHrInvalidArg;
    *ppdispParent = nullptr;
    return kHrInvalidArg;
}

// Symbol: ?GetElements@CMFCRibbonPanel@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel* pThis,CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>& arElements)
{
    // Retail 0x11b6d0.
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) {
        if(openmfc::ribbon_side::IsOwnObject(element)) arElements.Add(element);
        else {
            using Enumerate=void (*)(void*,CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>&);
            openmfc::ribbon::Slot<Enumerate>(element,0x3e8)(element,arElements);
        }
    }
    if(openmfc::ribbon::Field<UINT>(pThis->m_btnLaunch,0x118)) arElements.Add(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch));
    if(!openmfc::ribbon::Call<int>(pThis,0x178)) arElements.Add(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault));
}

// Symbol: ?GetElementsByID@CMFCRibbonPanel@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel* pThis,unsigned int uiCmd,CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>& arElements)
{
    // Retail 0x11b840.
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) openmfc::ribbon_side::CallGetElementsByID(element,uiCmd,arElements);
    openmfc::ribbon_side::CallGetElementsByID(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault),uiCmd,arElements);
    openmfc::ribbon_side::CallGetElementsByID(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch),uiCmd,arElements);
}

// Symbol: ?GetFirstTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis) {
    // Retail 0x11c500 / 0x11c670.
    if(pThis->m_pPaletteButton) {
        // Palette non-gallery items above/below the gallery precede gallery icons.
        for(INT_PTR i=0;i<pThis->m_arElements.GetSize();++i) {
            auto* item=pThis->m_arElements[i];
            if(!PanelRuntimeClassIs(item,"CMFCRibbonLabel")&&!PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")&&openmfc::ribbon::ElementBool(item,0x16c))
                if(auto* stop=openmfc::ribbon_side::CallTabStop(item,true)) return stop;
        }
        for(INT_PTR i=0;i<pThis->m_arElements.GetSize();++i) {
            auto* item=pThis->m_arElements[i];
            if(PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")) if(auto* stop=openmfc::ribbon_side::CallTabStop(item,true)) return stop;
        }
    }
    for(INT_PTR i=0;i<pThis->m_arElements.GetSize();++i) if(auto* stop=openmfc::ribbon_side::CallTabStop(pThis->m_arElements[i],true)) return stop;
    return nullptr;
}

// CMFCRibbonPanel::GetFocused() const -- retail (mfc140u RVA 0x11cee0):
//     if (!m_btnDefault.m_rect.IsRectEmpty() && m_btnDefault.IsFocused()) return &m_btnDefault;
//     if (m_btnLaunch.IsFocused()) return &m_btnLaunch;          // slot +0x1b8, no rect test
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if ((p = m_arElements[i]->GetFocused()) != NULL) return p;   // element vftable +0x3a8
//     return NULL;
// The embedded buttons do not exist here (empty rect, focus flag clear -- see
// the modeling note at the top of this file), so the element scan is what
// runs; it calls the exported base GetFocused.
// Symbol: ?GetFocused@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis) {
    // Retail 0x11cee0.
    using namespace openmfc::ribbon;
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault));
    if(!::IsRectEmpty(&ElementBounds(button))&&ElementTest(button,0x1b8)) return button;
    auto* launch=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnLaunch));
    if(ElementTest(launch,0x1b8)) return launch;
    using namespace openmfc::ribbon;
    for(auto* item:Array(pThis->m_arElements)) {
      auto* found=IsCompactElement(item)?impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(item):Call<CMFCRibbonBaseElement*>(item,0x3a8);if(found) return found;
    }return nullptr;
}

// CMFCRibbonPanel::GetGalleryRect() -- retail (RVA 0x11dfe0), transcribed:
//     *pRet = <CRect at +0x10c>;
//     if (!<CRect at +0x11c>.IsRectEmpty()) pRet->top    = <+0x11c>.bottom; // +0x128
//     if (!<CRect at +0x12c>.IsRectEmpty()) pRet->bottom = <+0x12c>.top;    // +0x130
//     return pRet;
// None of those three rects is declared by the clean-room CMFCRibbonPanel, so
// an empty rect is the only truthful result -- the same treatment as
// CMFCRibbonPanel::GetCaptionSize above.
//
// ABI note: for an MSVC x64 member function returning a large struct, `this`
// stays in RCX and the hidden return buffer is passed in RDX (retail loads
// the member rect through RCX and stores the result through RDX), and the
// buffer is returned in RAX -- hence the (pThis, pRet) parameter order here.
// TODO(clean-room): transcribed partially -- the panel layout rects are not
// modeled.
// Symbol: ?GetGalleryRect@CMFCRibbonPanel@@QEAA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetGalleryRect_CMFCRibbonPanel__QEAA_AVCRect__XZ(
    CMFCRibbonPanel* /*pThis*/, CRect* pRet)
{
    if (!pRet) return nullptr;
    pRet->left = 0;
    pRet->top = 0;
    pRet->right = 0;
    pRet->bottom = 0;
    return pRet;
}

// Symbol: ?GetHeight@CMFCRibbonPanel@@MEBAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(const CMFCRibbonPanel* pThis,CDC* pDC) {
    // Retail 0x117560.
    using namespace openmfc::ribbon;
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault));
    Call<void>(button,0x310,pDC);
    int height=0;
    if(pThis->m_pParent) {
        TEXTMETRICW tm{};::GetTextMetricsW(pDC->m_hDC,&tm);
        height=3*(std::max(int(tm.tmHeight),int(Field<CSize>(&pThis->m_pParent->m_SmallImages,0x68).cy))+6);
    }
    auto measure=[&](CMFCRibbonBaseElement* element) {
        CSize size=ElementSize(element,pDC,0x200);if(height<=size.cy) height=ElementSize(element,pDC,0x200).cy;
    };
    measure(button);
    for(auto* element:Array(pThis->m_arElements)) { ElementCalcText(element,pDC);measure(element); }
    return height+2*pThis->m_nYMargin+3;
}

// CMFCRibbonPanel::GetHighlighted() const -- retail (mfc140u RVA 0x11ba00) is
// `return m_pHighlighted;` (+0x3e8), kept in the retail panel members and
// maintained by Highlight / SetFocused below.
// Symbol: ?GetHighlighted@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return nullptr;
    return PanelHighlighted(pThis);
}

// CMFCRibbonPanel::GetIndex(CMFCRibbonBaseElement*) const -- retail (RVA
// 0x11b760), transcribed in full:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i] == pElem) return i;
//     return -1;
// The element list is the ribbon_state side-table vector, so this is exact
// apart from the separator representation (retail stores CMFCRibbonSeparator
// objects where OpenMFC stores null entries; both occupy one index).
// Symbol: ?GetIndex@CMFCRibbonPanel@@UEBAHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__GetIndex_CMFCRibbonPanel__UEBAHPEAVCMFCRibbonBaseElement___Z(
    const CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem)
{
    if (!pThis) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());


    const auto elements = openmfc::ribbon::Array(pThis->m_arElements);
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == pElem) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Symbol: ?GetItemIDsList@CMFCRibbonPanel@@QEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(
    const CMFCRibbonPanel* pThis, CList<unsigned int, unsigned int>& lstIDs) {
    // Retail 0x11b7b0.
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) openmfc::ribbon_side::CallGetItemIDsList(element,lstIDs);
    openmfc::ribbon_side::CallGetItemIDsList(reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(pThis->m_btnDefault)),lstIDs);
}

// Symbol: ?GetLastTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis) {
    // Retail 0x11c500 / 0x11c670.
    if(pThis->m_pPaletteButton) {
        // Palette non-gallery items above/below the gallery precede gallery icons.
        for(INT_PTR i=pThis->m_arElements.GetSize();i-->0;) {
            auto* item=pThis->m_arElements[i];
            if(!PanelRuntimeClassIs(item,"CMFCRibbonLabel")&&!PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")&&!openmfc::ribbon::ElementBool(item,0x16c))
                if(auto* stop=openmfc::ribbon_side::CallTabStop(item,true)) return stop;
        }
        for(INT_PTR i=pThis->m_arElements.GetSize();i-->0;) {
            auto* item=pThis->m_arElements[i];
            if(PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")) if(auto* stop=openmfc::ribbon_side::CallTabStop(item,true)) return stop;
        }
    }
    for(INT_PTR i=pThis->m_arElements.GetSize();i-->0;) if(auto* stop=openmfc::ribbon_side::CallTabStop(pThis->m_arElements[i],false)) return stop;
    return nullptr;
}

// Symbol: ?GetMinWidth@CMFCRibbonPanel@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(CMFCRibbonPanel* pThis,CDC* pDC)
{
    // Retail 0x11a520.
    openmfc::ribbon::Call<void>(pThis->m_btnDefault,0x310,pDC);
    CSize size;
    using Measure=CSize* (*)(void*,CSize*,CDC*);
    return openmfc::ribbon::Slot<Measure>(pThis->m_btnDefault,0x200)(pThis->m_btnDefault,&size,pDC)->cx;
}

// Symbol: ?GetPaltteMinSize@CMFCRibbonPanel@@IEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(const CMFCRibbonPanel* pThis,CSize* pRet) {
    // Retail 0x11c930.
    using namespace openmfc::ribbon;
    auto* gallery=pThis->m_pPaletteButton;if(!gallery) {*pRet=CSize(-1,-1);return pRet;}
    BOOL undo=PanelRuntimeClassIs(gallery,"CMFCRibbonUndoButton");
    CWnd* parent=reinterpret_cast<CMFCRibbonBaseElement*>(gallery)->GetTopLevelRibbonBar();
    alignas(CClientDC) unsigned char storage[sizeof(CClientDC)];auto* dc=impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(storage),parent);
    auto* font=static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(reinterpret_cast<HGDIOBJ>(::SendMessageW(parent->m_hWnd,WM_GETFONT,0,0))));
    auto* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,font);
    if(!old) {impl___1CClientDC__UEAA_XZ(dc);AfxThrowInvalidArgException();}
    CSize icon;Call<void*>(gallery,0x528,&icon);
    int labelWidth=0,labelHeight=0,commandsWidth=0,commandsHeight=0;
    for(auto* item:Array(pThis->m_arElements)) {
      ElementMode(item,FALSE);ElementCalcText(item,dc);CSize size=ElementSize(item,dc);
      if(PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")) continue;
      if(PanelRuntimeClassIs(item,"CMFCRibbonLabel")) {labelWidth=std::max(labelWidth,int(size.cx));int margin=Call<int>(gallery,0x550);labelHeight=std::max(labelHeight,int(size.cy)+margin);}
      else {
        if(!undo) {CSize images;impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&images);size.cx+=12+images.cx+2*NativeMenuImageMargin();}
        commandsWidth=std::max(commandsWidth,int(size.cx));commandsHeight+=size.cy;
      }
    }
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,old);impl___1CClientDC__UEAA_XZ(dc);
    *pRet=CSize(std::max(commandsWidth,::GetSystemMetrics(SM_CXVSCROLL)+std::max(labelWidth,int(icon.cx))),icon.cy+commandsHeight+labelHeight);return pRet;
}

// Symbol: ?GetParentButton@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetParentButton_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel* pThis)
{
    // Retail 0x11c8f0.
    if(!pThis->m_pParentMenuBar) return nullptr;
    CWnd* popup=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_pParentMenuBar->m_hWnd));
    return openmfc::ribbon::Field<CMFCRibbonBaseElement*>(popup,0x19b8);
}

// NOT-A-STUB: retail 0x11b590 returns the native menu-bar pointer, else the category's ribbon-bar pointer.
// Symbol: ?GetParentWnd@CMFCRibbonPanel@@MEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(const CMFCRibbonPanel* pThis)
{
    // Retail 0x11b590.
    if(pThis->m_pParentMenuBar) return pThis->m_pParentMenuBar;
    return pThis->m_pParent?pThis->m_pParent->m_pParentRibbonBar:nullptr;
}

// CMFCRibbonPanel::GetPressed() const -- retail (mfc140u RVA 0x11b8f0):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if ((p = m_arElements[i]->GetPressed()) != NULL) return p;   // element vftable +0x390
//     return NULL;
// Called through the exported base GetPressed (see the note at the top).
// Symbol: ?GetPressed@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel* pThis) {
    // Retail 0x11b8f0.
    using namespace openmfc::ribbon;
    for(auto* item:Array(pThis->m_arElements)) {
      auto* found=IsCompactElement(item)?impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(item):Call<CMFCRibbonBaseElement*>(item,0x390);if(found) return found;
    }return nullptr;
}

// CMFCRibbonPanel::GetVisibleElements(CArray<CMFCRibbonBaseElement*,
// CMFCRibbonBaseElement*>&) -- retail (mfc140u RVA 0x11cfa0):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->GetVisibleElements(arElements);      // element vftable +0x3f0
//     m_btnDefault.GetVisibleElements(arElements);
//     m_btnLaunch.GetVisibleElements(arElements);               // tail call
// The element calls go to the exported base GetVisibleElements.  The base
// body (mfc140u 0x11b70) appends `this` only for a non-empty m_rect, so the
// two embedded buttons -- absent here, with empty rects -- add nothing.
// Symbol: ?GetVisibleElements@CMFCRibbonPanel@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    // Retail 0x11cfa0.
    for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) openmfc::ribbon_side::CallGetVisibleElements(item,arElements);
    openmfc::ribbon_side::CallGetVisibleElements(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault),arElements);
    openmfc::ribbon_side::CallGetVisibleElements(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch),arElements);
}

// Symbol: ?HasElement@CMFCRibbonPanel@@QEBAHPEBVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(
    const CMFCRibbonPanel* pThis, const CMFCRibbonBaseElement* pElement) {
    // Retail 0x11b640.
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements))
        if(openmfc::ribbon_side::CallFind(element,pElement)) return TRUE;
    return FALSE;
}

// CMFCRibbonPanel::Highlight(BOOL bHighlight, CPoint point) -- retail (mfc140u
// RVA 0x11a570), transcribed:
//     BOOL bWasHighlighted = m_bIsHighlighted;
//     if (!bHighlight) m_bMouseIsDown = FALSE;
//     BOOL bMouseIsDown = m_bMouseIsDown;
//     m_bIsHighlighted = bHighlight;
//     CMFCRibbonBaseElement* pHot = NULL;
//     if (bHighlight && (pHot = HitTest(point)) != NULL                 // own vftable +0x180
//         && (!bMouseIsDown || pHot->IsPressed()))                      // element +0x1c0 (+0x144)
//         pHot->OnMouseMove(point);                                     // element +0x440
//     BOOL bChanged = FALSE, bFocused = FALSE;
//     if (pHot != m_pHighlighted) {
//         if (m_pParent && m_pParent->m_pParentRibbonBar && pHot)
//             m_pParent->m_pParentRibbonBar->PopTooltip();             // 0xde8b0
//         if (m_pParentMenuBar) m_pParentMenuBar->PopTooltip();        // 0x120190
//         if (m_pHighlighted) {
//             m_pHighlighted->m_bIsHighlighted = FALSE; m_pHighlighted->OnHighlight(FALSE);
//             if (m_bMenuMode && m_pHighlighted->m_bIsFocused) {
//                 m_pHighlighted->m_bIsFocused = FALSE; bFocused = TRUE;
//                 m_pHighlighted->OnSetFocus(FALSE);
//             }
//             RedrawElement(m_pHighlighted);                           // own vftable +0x220
//             m_pHighlighted = NULL;
//         }
//         bChanged = TRUE;
//     }
//     if (pHot && (m_bMenuMode || !bMouseIsDown || pHot->IsPressed())) {
//         m_pHighlighted = pHot;
//         if (!pHot->m_bIsHighlighted) {
//             pHot->OnHighlight(TRUE); pHot->m_bIsHighlighted = TRUE;
//             if (bFocused) { pHot->m_bIsFocused = TRUE; pHot->OnSetFocus(TRUE); }
//             RedrawElement(pHot);
//         }
//     }
//     if (bWasHighlighted != bHighlight && m_pParent && GetParentWnd())
//         ::RedrawWindow(GetParentWnd()->m_hWnd, &m_rect, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME);
//     if (m_bFloatyMode && bWasHighlighted != bHighlight) m_pParentMenuBar->SetActive(m_bIsHighlighted);
//     if (bChanged && m_pParentMenuBar) m_pParentMenuBar->OnChangeHighlighted(m_pHighlighted);
// Symbol: ?Highlight@CMFCRibbonPanel@@MEAAXHVCPoint@@@Z
extern "C" void MS_ABI impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z(CMFCRibbonPanel* pThis,int bHighlight,long long point) {
    // Retail 0x11a570.
    using namespace openmfc::ribbon;
    BOOL wasHighlighted=pThis->m_bIsHighlighted;
    if(!bHighlight) pThis->m_bMouseIsDown=FALSE;
    BOOL mouseDown=pThis->m_bMouseIsDown;pThis->m_bIsHighlighted=bHighlight;
    CMFCRibbonBaseElement* hit=nullptr;
    if(bHighlight) {
        hit=Call<CMFCRibbonBaseElement*>(pThis,0x180,point,FALSE);
        if(hit&&(!mouseDown||ElementTest(hit,0x1c0))) {
            if(!IsCompactElement(hit)) Call<void>(hit,0x440,point);
        }
    }
    BOOL changed=FALSE,transferFocus=FALSE;
    if(hit!=pThis->m_pHighlighted) {
        if(pThis->m_pParent&&pThis->m_pParent->m_pParentRibbonBar&&hit)
            impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(pThis->m_pParent->m_pParentRibbonBar);
        if(pThis->m_pParentMenuBar) impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(pThis->m_pParentMenuBar);
        if(auto* old=pThis->m_pHighlighted) {
            ElementBool(old,0x13c)=FALSE;ElementEvent(old,0x450,FALSE);
            if(pThis->m_bMenuMode&&ElementBool(old,0x140)) {
                ElementBool(old,0x140)=FALSE;ElementEvent(old,0x458,FALSE);transferFocus=TRUE;
            }
            Call<void>(pThis,0x220,old);pThis->m_pHighlighted=nullptr;
        }
        changed=TRUE;
    }
    if(hit&&(pThis->m_bMenuMode||!mouseDown||ElementTest(hit,0x1c0))) {
        pThis->m_pHighlighted=hit;
        if(!ElementBool(hit,0x13c)) {
            ElementEvent(hit,0x450,TRUE);ElementBool(hit,0x13c)=TRUE;
            if(transferFocus) { ElementBool(hit,0x140)=TRUE;ElementEvent(hit,0x458,TRUE); }
            Call<void>(pThis,0x220,hit);
        }
    }
    if(wasHighlighted!=bHighlight&&pThis->m_pParent) {
        if(auto* wnd=Call<CWnd*>(pThis,0x158)) ::RedrawWindow(wnd->m_hWnd,reinterpret_cast<const RECT*>(&pThis->m_rect),nullptr,0x105);
    }
    if(pThis->m_bFloatyMode&&wasHighlighted!=bHighlight)
        impl__SetActive_CMFCRibbonPanelMenuBar__QEAAXH_Z(pThis->m_pParentMenuBar,pThis->m_bIsHighlighted);
    if(changed&&pThis->m_pParentMenuBar) Call<void>(pThis->m_pParentMenuBar,0x8b8,pThis->m_pHighlighted);
}

// CMFCRibbonPanel::HitTest(CPoint, BOOL) -- retail (mfc140u RVA 0x11a830):
//     if (!m_btnDefault.m_rect.IsRectEmpty() && m_btnDefault.m_rect.PtInRect(pt)) return &m_btnDefault;
//     if (!m_btnLaunch.m_rect.IsRectEmpty() && m_btnLaunch.m_rect.PtInRect(pt))   return &m_btnLaunch; // +0x238
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* p = m_arElements[i];
//         if (!p->m_rect.IsRectEmpty() && p->m_rect.PtInRect(pt)) return p->HitTest(pt);  // vftable +0x268
//     }
//     if (!bCheckPanelCaption) return NULL;
//     return m_rectCaption.PtInRect(pt) ? &m_btnDefault : NULL;                    // +0xfc
// The embedded buttons are absent (empty rects; see the top of this file), so
// their two branches are not taken.  The caption branch would hand back
// &m_btnDefault, an object that does not exist here; the caption rect of a
// never-laid-out panel is empty, so that branch yields NULL as well.  The
// element scan uses ElementRect() and the exported base HitTest (the base
// slot target 0x10130 is `return this`).  CPoint arrives packed in RDX.
// Symbol: ?HitTest@CMFCRibbonPanel@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption) {
    // Retail 0x11a830.
    using namespace openmfc::ribbon;POINT pt=UnpackPoint(point);
    for(auto offset:{size_t(0x3f0),size_t(0x170)}) {
      auto* item=reinterpret_cast<CMFCRibbonBaseElement*>(reinterpret_cast<char*>(pThis)+offset);
      if(::PtInRect(&ElementBounds(item),pt)) return item;
    }
    for(auto* item:Array(pThis->m_arElements)) if(::PtInRect(&ElementBounds(item),pt)) {
      if(IsCompactElement(item)) return impl__HitTest_CMFCRibbonBaseElement__UEAAPEAV1_VCPoint___Z(item,point);
      return Call<CMFCRibbonBaseElement*>(item,0x268,point);
    }
    if(bCheckPanelCaption&&::PtInRect(reinterpret_cast<const RECT*>(&pThis->m_rectCaption),pt)) return reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault);
    return nullptr;
}

// CMFCRibbonPanel::HitTestEx(CPoint) const -- retail (mfc140u RVA 0x11a960):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (!m_arElements[i]->m_rect.IsRectEmpty() && m_arElements[i]->m_rect.PtInRect(pt))
//             return i;
//     return -1;
// The index is the position in the side-table element list (separators are
// stored there as null entries and keep their index, as retail's separator
// objects do; a separator has no element rect to hit).
// Symbol: ?HitTestEx@CMFCRibbonPanel@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z(
    const CMFCRibbonPanel* pThis, long long point)
{
    if (!pThis) return -1;
    const POINT pt = UnpackPoint(point);
    std::vector<CMFCRibbonBaseElement*> elements;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());

        elements = openmfc::ribbon::Array(pThis->m_arElements);
    }
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == nullptr) continue;
        RECT rc = ElementRect(elements[i]);
        if (!::IsRectEmpty(&rc) && ::PtInRect(&rc, pt)) return static_cast<int>(i);
    }
    return -1;
}

// Symbol: ?Insert@CMFCRibbonPanel@@UEAAHPEAVCMFCRibbonBaseElement@@H@Z
extern "C" int MS_ABI impl__Insert_CMFCRibbonPanel__UEAAHPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem, int nIndex) {
    // Retail 0x116640.
    int count=int(pThis->m_arElements.GetSize());
    if(nIndex==-1) nIndex=count;
    if(nIndex<0||nIndex>count) return FALSE;
    openmfc::ribbon_side::CallSetParentCategory(pElem,pThis->m_pParent);
    if(!AlignByColumn(pElem)&&pThis->m_bAlignByColumn)
        for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) if(!AlignByColumn(item)) { pThis->m_bAlignByColumn=FALSE;break; }
    pThis->m_arElements.InsertAt(nIndex,pElem);return TRUE;
}

// Symbol: ?InsertSeparator@CMFCRibbonPanel@@UEAAHH@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCRibbonPanel__UEAAHH_Z(
    CMFCRibbonPanel* pThis, int nIndex) {
    // Retail 0x116760.
    if(nIndex<0||nIndex>pThis->m_arElements.GetSize()) return FALSE;
    auto* separator=static_cast<CMFCRibbonBaseElement*>(::operator new(0x188));
    openmfc::ribbon::ConstructEmbeddedElement(separator,g_retailVft_CMFCRibbonSeparator,0x188,false);
    openmfc::ribbon::Field<BOOL>(separator,0x180)=FALSE;
    openmfc::ribbon::Field<void*>(separator,0xe0)=pThis->m_pParent;
    pThis->m_arElements.InsertAt(nIndex,separator);return TRUE;
}
// Symbol: ?IsCollapsed@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(
    const CMFCRibbonPanel* pThis)
{
    // Retail 0x11b0a0.
    return !::IsRectEmpty(&openmfc::ribbon::Field<RECT>(pThis->m_btnDefault,0xc8));
}

// CMFCRibbonPanel::IsWindows7Look() const -- retail (RVA 0x11dc20; mfc140u
// RVA 0x11ceb0), in full:
//     if (m_pParent == NULL) return FALSE;                       // +0x158
//     if (m_pParent->m_pParentRibbonBar == NULL) return FALSE;   // category +0x760
//     return m_pParent->m_pParentRibbonBar->m_bWindows7Look;     // bar +0x20c8
// The bar member is declared by the clean-room CMFCRibbonBar (afxmfc.h,
// byte 8392 == 0x20c8, zeroed by its constructor; the only writer,
// CMFCRibbonBar::SetWindows7Look in featurepack/ribbon/CMFCRibbonBar.cpp,
// is still a generated stub, so the flag currently reads 0 for every bar).
// The two parent links are recovered from the ribbon_state side tables
// exactly as in GetParentWnd above; that is the only deviation from retail.
// Symbol: ?IsWindows7Look@CMFCRibbonPanel@@QEBAHXZ
extern "C" int MS_ABI impl__IsWindows7Look_CMFCRibbonPanel__QEBAHXZ(
    const CMFCRibbonPanel* pThis)
{
    if (!pThis) return 0;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    const CMFCRibbonCategory* pCategory = PanelParentCategory(pThis);
    if (pCategory == nullptr) return 0;
    const CMFCRibbonBar* pBar = CategoryParentBar(pCategory);
    if (pBar == nullptr) return 0;
    return pBar->m_bWindows7Look;
}

// Symbol: ?JustifyElementsInColumn@CMFCRibbonPanel@@IEAAXHH@Z
extern "C" void MS_ABI impl__JustifyElementsInColumn_CMFCRibbonPanel__IEAAXHH_Z(CMFCRibbonPanel* pThis,int nFirst,int nLast)
{
    // Retail 0x11a0e0.
    if(nFirst>nLast||nFirst<0||nLast<0) return;
    LONG width=0;
    for(int i=nFirst;i<=nLast;++i) {
        RECT r=ElementRect(pThis->m_arElements[i]);
        width=(std::max)(width,r.right-r.left);
    }
    for(int i=nFirst;i<=nLast;++i) {
        auto element=pThis->m_arElements[i];
        RECT r=ElementRect(element); r.right=r.left+width;
        if(openmfc::ribbon_side::IsOwnObject(element)) element->m_rect=r;
        else openmfc::ribbon::Field<RECT>(element,0xc8)=r;
    }
}

// CMFCRibbonPanel::MakeGalleryItemVisible(CMFCRibbonBaseElement* pItem) --
// retail (mfc140u RVA 0x11d160), transcribed:
//     if (!pItem->IsKindOf(RUNTIME_CLASS(CMFCRibbonGalleryIcon))) return;   // 0x3092c8
//     int nTop = pItem->m_rect.top, nBottom = pItem->m_rect.bottom;          // +0xcc / +0xd4
//     CRect rectGallery = GetGalleryRect();                                  // 0x11d270
//     int nDelta;
//     if (nTop < rectGallery.top)            nDelta = rectGallery.top - nTop;
//     else if (nBottom > rectGallery.bottom) nDelta = rectGallery.bottom - nBottom;
//     else return;
//     if (nDelta == 0) return;
//     ScrollPalette(nDelta, TRUE);                                           // 0x11c830
//     if (GetParentWnd() != NULL)
//         ::RedrawWindow(GetParentWnd()->m_hWnd, rectGallery, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME);
//     if (m_pScrollBar != NULL && m_pScrollBar->m_hWnd != NULL)              // +0x150
//         ::SetScrollPos(m_pScrollBar->m_hWnd, SB_CTL, m_nScrollOffset, TRUE);
// The item rect comes from ElementRect() and m_pScrollBar is 0 (see the top
// of this file); the class test walks the runtime-class chain by name.
// Symbol: ?MakeGalleryItemVisible@CMFCRibbonPanel@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__MakeGalleryItemVisible_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pItem)
{
    if (!pThis || !pItem) return;
    if (!PanelRuntimeClassIs(pItem, "CMFCRibbonGalleryIcon")) return;
    const RECT rcItem = ElementRect(pItem);
    CRect rectGallery;
    impl__GetGalleryRect_CMFCRibbonPanel__QEAA_AVCRect__XZ(pThis, &rectGallery);
    int nDelta;
    if (rcItem.top < rectGallery.top) nDelta = rectGallery.top - rcItem.top;
    else if (rcItem.bottom > rectGallery.bottom) nDelta = rectGallery.bottom - rcItem.bottom;
    else return;
    if (nDelta == 0) return;
    impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(pThis, nDelta, TRUE);
    if (CWnd* pWnd = openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ)>(pThis,0x158)(pThis)) {
        RECT rc = {rectGallery.left, rectGallery.top, rectGallery.right, rectGallery.bottom};
        ::RedrawWindow(pWnd->m_hWnd, &rc, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    if(pThis->m_pScrollBar&&pThis->m_pScrollBar->m_hWnd)
        ::SetScrollPos(pThis->m_pScrollBar->m_hWnd,SB_CTL,pThis->m_nScrollOffset,TRUE);
}

// CMFCRibbonPanel::MouseButtonDown(CPoint point) -- retail (mfc140u RVA
// 0x11aa30), transcribed:
//     m_bMouseIsDown = TRUE;
//     if (m_pHighlighted == NULL) return NULL;
//     if (!m_pHighlighted->HasMenu()                                     // element +0x280
//         || !m_pHighlighted->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))  // 0x300a80
//         || ((CMFCRibbonButton*)m_pHighlighted)->m_rectMenu.IsRectEmpty() // +0x1a8
//         || !m_rectMenu.PtInRect(point)) {
//         m_pHighlighted->m_bIsPressed = TRUE;                           // +0x144
//         RedrawElement(m_pHighlighted);                                 // own +0x220
//     }
//     HWND hWndParentMenu = m_pParentMenuBar ? m_pParentMenuBar->m_hWnd : NULL;
//     m_pHighlighted->OnLButtonDown(point);                              // element +0x430
//     if (hWndParentMenu != NULL && !::IsWindow(hWndParentMenu)) return NULL;
//     return m_pHighlighted;
// The base HasMenu slot target is mfc140u 0x71e0 (`return FALSE`), so the
// pressed branch is the one taken; the m_bIsPressed write is skipped (element
// members are unmodeled, see the top of this file).  m_pParentMenuBar is 0.
// OnLButtonDown is the exported base thunk.  Retail re-reads m_pHighlighted
// after OnLButtonDown; it is re-read from the side table here as well.
// Symbol: ?MouseButtonDown@CMFCRibbonPanel@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(CMFCRibbonPanel* pThis,long long point) {
    // Retail 0x11aa30.
    using namespace openmfc::ribbon;
    pThis->m_bMouseIsDown=TRUE;
    auto* element=pThis->m_pHighlighted;if(!element) return nullptr;
    bool press=true;
    if(!IsCompactElement(element)&&Call<BOOL>(element,0x280)&&PanelRuntimeClassIs(element,"CMFCRibbonButton")) {
        const RECT& menu=Field<RECT>(element,0x1a8);POINT pt=UnpackPoint(point);
        press=!::IsRectEmpty(&menu)&&::PtInRect(&menu,pt);
    }
    if(press) { ElementBool(element,0x144)=TRUE;Call<void>(pThis,0x220,element); }
    HWND menu=pThis->m_pParentMenuBar?pThis->m_pParentMenuBar->m_hWnd:nullptr;
    if(IsCompactElement(element)) impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(element,point);
    else Call<void>(element,0x430,point);
    if(menu&&!::IsWindow(menu)) return nullptr;
    return pThis->m_pHighlighted;
}

// CMFCRibbonPanel::MouseButtonUp(CPoint point) -- retail (mfc140u RVA
// 0x11ab60), transcribed:
//     m_bMouseIsDown = FALSE;
//     if (m_pHighlighted == NULL) return;
//     CWnd* pWnd = GetParentWnd(); HWND hWnd = pWnd ? pWnd->m_hWnd : NULL;  // own +0x158
//     CMFCRibbonBaseElement* pHot = m_pHighlighted;
//     pHot->OnLButtonUp(point);                                          // element +0x438
//     if (!::IsWindow(hWnd)) return;
//     if (pHot->m_bIsPressed) {                                          // +0x144
//         pHot->m_bIsPressed = FALSE;
//         RedrawElement(pHot);
//         if (m_pHighlighted != NULL && m_pHighlighted != pHot) RedrawElement(m_pHighlighted);
//     }
// The base OnLButtonUp slot is the inline no-op at mfc140u 0x27d0, and the
// element's m_bIsPressed reads clear (see the top of this file), so after
// the IsWindow test nothing further runs.
// Symbol: ?MouseButtonUp@CMFCRibbonPanel@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z(CMFCRibbonPanel* pThis,long long point) {
    // Retail 0x11ab60.
    using namespace openmfc::ribbon;
    pThis->m_bMouseIsDown=FALSE;
    auto* element=pThis->m_pHighlighted;if(!element) return;
    auto* parent=Call<CWnd*>(pThis,0x158);HWND window=parent?parent->m_hWnd:nullptr;
    if(!IsCompactElement(element)) Call<void>(element,0x438,point);
    if(!::IsWindow(window)) return;
    if(ElementBool(element,0x144)) {
        ElementBool(element,0x144)=FALSE;Call<void>(pThis,0x220,element);
        if(pThis->m_pHighlighted&&pThis->m_pHighlighted!=element) Call<void>(pThis,0x220,pThis->m_pHighlighted);
    }
}

// CMFCRibbonPanel::NotifyControlCommand(BOOL, int, WPARAM, LPARAM) -- retail
// (mfc140u RVA 0x11ade0):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i]->NotifyControlCommand(bAccelerator, nNotifyCode, wParam, lParam))
//             return TRUE;                                              // element +0x468
//     return FALSE;
// Called through the exported base NotifyControlCommand (slot target 0x71e0).
// Symbol: ?NotifyControlCommand@CMFCRibbonPanel@@MEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonPanel__MEAAHHH_K_J_Z(
    CMFCRibbonPanel* pThis, int bAccelerator, int nNotifyCode, WPARAM wParam, LPARAM lParam)
{
    if (!pThis) return FALSE;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        if (PanelElementNotifyControlCommand(
                pElem, bAccelerator, nNotifyCode, wParam, lParam))
            return TRUE;
    }
    return FALSE;
}

// CMFCRibbonPanel::OnAfterChangeRect(CDC*) -- retail (mfc140u RVA 0x11ae80):
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* p = m_arElements[i];
//         p->OnShow(!p->m_rect.IsRectEmpty());                           // element +0x260
//         p->OnAfterChangeRect(pDC);                                     // element +0x258
//     }
//     m_btnDefault.OnShow(!m_btnDefault.m_rect.IsRectEmpty());
//     m_btnDefault.OnAfterChangeRect(pDC);
//     m_btnLaunch.OnAfterChangeRect(pDC);
// OnShow goes through ElementOnShow, OnAfterChangeRect through the exported
// base thunk (see the top of this file); the two embedded buttons are not
// modeled.
// Symbol: ?OnAfterChangeRect@CMFCRibbonPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonPanel__MEAAXPEAVCDC___Z(
    CMFCRibbonPanel* pThis, CDC* pDC) {
    // Retail 0x11ae80.
    auto after=[&](CMFCRibbonBaseElement* item) {
      if(!openmfc::ribbon::IsCompactElement(item)) openmfc::ribbon::Call<void>(item,0x258,pDC);
      else impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(item,pDC);
    };
    for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) {ElementOnShow(item,!::IsRectEmpty(&openmfc::ribbon::ElementBounds(item)));after(item);}
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault);
    ElementOnShow(button,!::IsRectEmpty(&openmfc::ribbon::ElementBounds(button)));after(button);
    after(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch));
}

// Symbol: ?OnDrawPaletteMenu@CMFCRibbonPanel@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawPaletteMenu_CMFCRibbonPanel__IEAAXPEAVCDC___Z(CMFCRibbonPanel* pThis,CDC* pDC) {
    // Retail 0x117060.
    using namespace openmfc::ribbon;
    auto* gallery=pThis->m_pPaletteButton;auto* menu=pThis->m_pParentMenuBar;
    auto draw=[&](CMFCRibbonBaseElement* item) {
      if(!IsCompactElement(item)) Call<void>(item,0x308,pDC);
      else if(PanelRuntimeClassIs(item,"CMFCRibbonButton")) impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(static_cast<CMFCRibbonButton*>(item),pDC);
    };
    if(IsCompactElement(gallery)) {
      // Compact galleries have no native image strip or menu-look member.
      // Keep their existing element draw adapters without reading native offsets.
      for(auto* item:Array(pThis->m_arElements)) draw(item);return;
    }
    BOOL undo=PanelRuntimeClassIs(gallery,"CMFCRibbonUndoButton");
    BOOL whole=!undo&&Field<BOOL>(gallery,0x4e8);
    CRect clip=pThis->m_rect,topLine(0,0,0,0),bottomLine(0,0,0,0);
    auto* manager=CMFCVisualManager::GetInstance();
    auto background=[&](CRect bounds) {
      int old=Field<int>(menu,0x1350);Field<int>(menu,0x1350)=0;
      if(IsCompactElement(manager)) manager->OnFillBarBackground(pDC,menu,bounds,bounds,FALSE);
      else Call<void>(manager,0x78,pDC,menu,bounds,bounds,FALSE);
      Field<int>(menu,0x1350)=old;
    };
    if(!pThis->m_rectMenuAreaBottom.IsRectEmpty()) {
      if(menu&&!whole&&!undo) background(pThis->m_rectMenuAreaBottom);
      bottomLine=pThis->m_rectMenuAreaBottom;bottomLine.bottom=bottomLine.top;--bottomLine.top;
      clip.bottom=pThis->m_rectMenuAreaBottom.top-1;
    }
    if(!pThis->m_rectMenuAreaTop.IsRectEmpty()) {
      if(menu&&!whole) background(pThis->m_rectMenuAreaTop);
      topLine=pThis->m_rectMenuAreaTop;topLine.top=topLine.bottom;++topLine.bottom;
      clip.top=pThis->m_rectMenuAreaTop.bottom+1;
    }
    if(menu&&whole) background(pThis->m_rect);
    HRGN region=::CreateRectRgnIndirect(reinterpret_cast<const RECT*>(&clip));::SelectClipRgn(pDC->m_hDC,region);
    auto& images=Field<CMFCToolBarImages>(gallery,0x2e8);tagAFXDrawState state{};
    if(images.GetCount()>0) {
      auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;if(!Field<int>(data,0)) {impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);Field<int>(data,0)=TRUE;}
      Field<COLORREF>(&images,0xd8)=Field<COLORREF>(data,0x28);
      CSize icon;Call<void*>(gallery,0x528,&icon);images.PrepareDrawImage(state,icon,FALSE);
    }
    for(auto* item:Array(pThis->m_arElements)) if(PanelRuntimeClassIs(item,"CMFCRibbonLabel")||PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")) draw(item);
    ::SelectClipRgn(pDC->m_hDC,nullptr);
    for(auto* item:Array(pThis->m_arElements)) if(!PanelRuntimeClassIs(item,"CMFCRibbonLabel")&&!PanelRuntimeClassIs(item,"CMFCRibbonGalleryIcon")) {ElementBool(item,0x160)=TRUE;draw(item);}
    auto separator=[&](CRect line) {
      if(line.IsRectEmpty()) return;
      if(IsCompactElement(manager)) manager->OnDrawSeparator(pDC,menu,line,FALSE);
      else Call<void>(manager,0xa0,pDC,menu,line,FALSE);
    };
    separator(topLine);separator(bottomLine);
    if(images.GetCount()>0) images.EndDrawImage(state);
    ::DeleteObject(region);
}

// Symbol: ?OnKey@CMFCRibbonPanel@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanel__UEAAHI_Z(CMFCRibbonPanel* pThis,unsigned nChar) {
    // Retail 0x11ba10.
    using namespace openmfc::ribbon;
    if(!pThis||Array(pThis->m_arElements).empty()) return FALSE;
    auto* old=pThis->m_pHighlighted;auto* menu=pThis->m_pParentMenuBar;
    HWND hwnd=menu?Field<HWND>(menu,0x40):nullptr;
    if(old&&!IsCompactElement(old)&&Call<BOOL>(old,0x498,nChar)) return TRUE;
    CMFCRibbonBaseElement* next=nullptr;BOOL activate=nChar==VK_RETURN||nChar==VK_SPACE;
    if(nChar==VK_HOME||nChar==VK_END) {
      if(!pThis->m_bMenuMode) return FALSE;
      next=nChar==VK_HOME?impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis):impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
    } else if(nChar==VK_TAB||(nChar>=VK_LEFT&&nChar<=VK_DOWN)) {
      if(nChar==VK_RIGHT&&pThis->m_bMenuMode&&old&&!IsCompactElement(old)&&Call<BOOL>(old,0x280)&&!Call<BOOL>(old,0x1d8)) {
        Call<void>(old,0x288);auto* popup=Field<void*>(old,0x108);if(popup) ::SendMessageW(Field<HWND>(popup,0x40),WM_KEYDOWN,VK_HOME,0);return FALSE;
      }
      if(nChar==VK_LEFT&&pThis->m_bMenuMode&&menu&&(!old||!ElementTest(old,0x418))) {
        auto* popup=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(hwnd));
        if(popup&&impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(popup)) {
          auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(menu);
          if(bar&&Field<void*>(bar,0xc10)==pThis) impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(bar,Field<CObject*>(bar,0xc08),TRUE);
          impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(static_cast<CMFCPopupMenu*>(popup),FALSE);return TRUE;
        }
      }
      if(old) {
        if(pThis->m_pPaletteButton&&hwnd&&pThis->m_pScrollBar&&ElementTest(old,0x418)&&(nChar==VK_UP||nChar==VK_DOWN)) {
          CRect gallery;impl__GetGalleryRect_CMFCRibbonPanel__QEAA_AVCRect__XZ(pThis,&gallery);auto r=ElementBounds(old);
          int delta=0;
          if(nChar==VK_DOWN&&r.bottom>gallery.bottom&&::GetScrollPos(Field<HWND>(pThis->m_pScrollBar,0x40),SB_CTL)<impl__GetScrollLimit_CWnd__QEAAHH_Z(pThis->m_pScrollBar,SB_CTL)) delta=r.bottom-r.top;
          if(nChar==VK_UP&&r.top<gallery.top&&::GetScrollPos(Field<HWND>(pThis->m_pScrollBar,0x40),SB_CTL)>0) delta=r.top-r.bottom;
          if(delta) {impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(pThis,delta,TRUE);::RedrawWindow(hwnd,reinterpret_cast<const RECT*>(&gallery),nullptr,0x105);::SetScrollPos(Field<HWND>(pThis->m_pScrollBar,0x40),SB_CTL,pThis->m_nScrollOffset,TRUE);}
        }
        ElementArray visible;impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis,visible);
        int edge=0;next=impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(nChar,visible,pThis->m_rect,old,FALSE,FALSE,edge);
        if(!next&&pThis->m_bMenuMode) next=nChar==VK_DOWN?impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis):impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
      } else next=(nChar==VK_RIGHT||nChar==VK_DOWN||nChar==VK_TAB)?impl__GetFirstTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis):impl__GetLastTabStop_CMFCRibbonPanel__IEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
    } else if(!activate&&pThis->m_bMenuMode&&impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(nChar)) {
      unsigned upper=impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(nChar);
      for(auto* e:Array(pThis->m_arElements)) {
        if(!IsCompactElement(e)&&Call<BOOL>(e,0x3d8,nChar)) return TRUE;
        CString storage=IsCompactElement(e)?e->GetText():Field<CString>(e,0xa0);const wchar_t* text=storage;
        const wchar_t* key=text?std::wcschr(text,L'&'):nullptr;
        if(key&&impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(key[1])==upper&&!ElementTest(e,0x1c8)) {next=e;activate=TRUE;break;}
      }
    }
    BOOL result=next!=nullptr;
    if(next&&next!=old) {
      if(old) {
        if(ElementBool(old,0x13c)) {ElementBool(old,0x13c)=FALSE;ElementEvent(old,0x450,FALSE);}
        if(ElementBool(old,0x140)) {ElementBool(old,0x140)=FALSE;ElementEvent(old,0x458,FALSE);}
        openmfc::ribbon_side::CallRedraw(old);pThis->m_pHighlighted=nullptr;
      }
      if(Field<BOOL>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x278)&&menu&&pThis->m_bMenuMode) {
        auto r=ElementBounds(next);POINT point{r.left,r.top};::ClientToScreen(hwnd,&point);
        Call<BOOL>(menu,0x4b8,MAKELONG(point.x,point.y));
        int index=Call<int>(pThis,0x190,next);::NotifyWinEvent(EVENT_OBJECT_FOCUS,hwnd,OBJID_CLIENT,index+1);
      }
      pThis->m_pHighlighted=next;ElementEvent(next,0x450,TRUE);
      if(pThis->m_pPaletteButton) impl__MakeGalleryItemVisible_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(pThis,next);
      ElementBool(next,0x13c)=ElementBool(next,0x140)=TRUE;ElementEvent(next,0x458,TRUE);openmfc::ribbon_side::CallRedraw(next);
      if(menu) {
        auto* popup=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(hwnd));
        if(popup&&PanelRuntimeClassIs(popup,"CMFCRibbonPanelMenu")) {
          if(Field<BOOL>(popup,0x16a4)) {
            BOOL moved=FALSE;
            while(ElementBounds(next).top<0&&Call<BOOL>(popup,0x3d8)) {--Field<int>(menu,0x1364);Call<void>(menu,0x7d8);impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(popup,FALSE);moved=TRUE;}
            RECT client{};::GetClientRect(hwnd,&client);
            while(ElementBounds(next).bottom>client.bottom&&Call<BOOL>(popup,0x3e0)) {++Field<int>(menu,0x1364);Call<void>(menu,0x7d8);impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(popup,FALSE);moved=TRUE;}
            if(moved) ::RedrawWindow(hwnd,nullptr,nullptr,0x105);
          }
          auto* parent=Field<void*>(popup,0x19b8);if(parent&&!IsCompactElement(parent)) Call<void>(parent,0x408,menu,next);
        }
      }
    }
    if(!activate) return result;
    auto* e=pThis->m_pHighlighted;
    if(!e||!PanelRuntimeClassIs(e,"CMFCRibbonButton")) return result;
    if(!IsCompactElement(e)&&Call<BOOL>(e,0x280)) {
      Call<void>(e,0x288);if(hwnd&&!::IsWindow(hwnd)) return TRUE;
      auto* popup=Field<void*>(e,0x108);if(popup) ::SendMessageW(Field<HWND>(popup,0x40),WM_KEYDOWN,VK_HOME,0);return TRUE;
    }
    if(ElementTest(e,0x1c8)) return result;
    auto* bar=menu?impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(menu):nullptr;
    if(bar&&Field<void*>(bar,0xc10)==pThis) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(bar,TRUE);
    auto r=ElementBounds(e);CPoint point(r.left,r.top);
    if(!IsCompactElement(e)) Call<void>(e,0x4d8,point);else impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(static_cast<CMFCRibbonButton*>(e),static_cast<long long>(static_cast<unsigned long long>(static_cast<unsigned>(point.x))|(static_cast<unsigned long long>(static_cast<unsigned>(point.y))<<32)));
    if(bar) {auto* frame=bar->GetTopLevelFrame();if(frame) ::SetFocus(frame->GetSafeHwnd());}
    return TRUE;
}

// Symbol: ?OnRTLChanged@CMFCRibbonPanel@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bIsRTL) {
    // Retail 0x11cc10.
    for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) ElementOnRTLChanged(item,bIsRTL);
    ElementOnRTLChanged(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault),bIsRTL);
    ElementOnRTLChanged(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnLaunch),bIsRTL);
}

// CMFCRibbonPanel::OnSetAccData(long lVal) -- retail (mfc140u RVA 0x11d2d0):
//     m_AccData.Clear();                                     // +0x40, inline Clear()
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     GetVisibleElements(ar);                                // 0x11cfa0
//     int nIndex = lVal - 1;
//     if (nIndex < 0 || nIndex >= ar.GetSize()) return FALSE;
//     CWnd* pWnd = GetParentWnd();                           // own +0x158
//     if (pWnd == NULL || pWnd->m_hWnd == NULL) return FALSE;
//     return ar[nIndex]->SetACCData(GetParentWnd(), m_AccData);   // element +0x168
// m_AccData lives in the retail panel members; SetACCData is the
// exported base thunk.
// Symbol: ?OnSetAccData@CMFCRibbonPanel@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonPanel__MEAAHJ_Z(
    CMFCRibbonPanel* pThis, long lVal)
{
    if (!pThis) return FALSE;
    CAccessibilityData* pData;
    {
        pData = &pThis->m_AccData;   // node-based map: stable address
    }
    pData->m_nAccRole = 0;
    pData->m_bAccState = 0;
    pData->m_nAccHit = 0;
    pData->m_rectAccLocation = CRect(0, 0, 0, 0);
    pData->m_ptAccHit = CPoint(0, 0);
    pData->m_strAccName.Empty();
    pData->m_strAccValue.Empty();
    pData->m_strDescription.Empty();
    pData->m_strAccKeys.Empty();
    pData->m_strAccHelp.Empty();
    pData->m_strAccDefAction.Empty();

    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
    impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
    const long nIndex = lVal - 1;
    if (nIndex < 0 || nIndex >= static_cast<long>(ar.GetSize())) return FALSE;
    CWnd* pWnd = openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ)>(pThis,0x158)(pThis);
    if (pWnd == nullptr || pWnd->m_hWnd == nullptr) return FALSE;
    if(openmfc::ribbon_side::IsOwnObject(ar[nIndex])) return impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(ar[nIndex],pWnd,*pData);
    return openmfc::ribbon::Slot<decltype(&impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)>(ar[nIndex],0x168)(ar[nIndex],pWnd,*pData);
}

// CMFCRibbonPanel::OnShow(BOOL bShow) -- retail (mfc140u RVA 0x11afd0):
//     for (i = 0; i < m_arElements.GetSize(); i++) {
//         CMFCRibbonBaseElement* p = m_arElements[i];
//         p->OnShow(bShow && !p->m_rect.IsRectEmpty());                  // element +0x260
//     }
// OnShow goes through ElementOnShow (see the top of this file).
// Symbol: ?OnShow@CMFCRibbonPanel@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonPanel__MEAAXH_Z(
    CMFCRibbonPanel* pThis, int bShow)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        RECT rc = ElementRect(pElem);
        ElementOnShow(pElem, bShow && !::IsRectEmpty(&rc));
    }
}

// CMFCRibbonPanel::OnUpdateCmdUI(CMFCRibbonCmdUI*, CFrameWnd*, BOOL) -- retail
// (mfc140u RVA 0x11ad40):
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         m_arElements[i]->OnUpdateCmdUI(pCmdUI, pTarget, bDisableIfNoHndler);   // +0x460
//     m_btnLaunch.OnUpdateCmdUI(pCmdUI, pTarget, bDisableIfNoHndler);
// The element calls go to the exported base OnUpdateCmdUI; the embedded
// launch button is not modeled.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonPanel@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler)
{
    if (!pThis) return;
    for (CMFCRibbonBaseElement* pElem : PanelElements(pThis)) {
        PanelElementOnUpdateCmdUI(
            pElem, pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Symbol: ?RecalcWidths@CMFCRibbonPanel@@UEAAXPEAVCDC@@H@Z
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z(CMFCRibbonPanel* pThis,CDC* pDC,int nHeight) {
    // Retail 0x11a180.
    using namespace openmfc::ribbon;
    RECT work{};::SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault);ElementCalcText(button,pDC);
    int minimum=ElementSize(button,pDC,0x200).cx;
    pThis->m_arWidths.RemoveAll();DestroyScalarMap(pThis->m_mapNonOptWidths);pThis->m_bIsCalcWidth=TRUE;pThis->m_nCurrWidthIndex=0;
    auto layout=[&](int width) {CRect rect(0,0,width,nHeight);Slot<decltype(&impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z)>(pThis,0x1e8)(pThis,pDC,rect);};
    int previous=-1;
    if(pThis->m_bAlignByColumn&&!pThis->m_bFloatyMode) {
        int width=0x7fff;
        do {
            layout(width);if(!pThis->m_bShowCaption) break;
            if(previous!=-1&&pThis->m_nFullWidth>=previous) width-=16;
            else {
                previous=pThis->m_nFullWidth;
                if(previous<=minimum||(previous<=minimum*3/2&&pThis->m_arElements.GetSize()==1)) {
                    if(pThis->m_arWidths.IsEmpty()) {pThis->m_arWidths.Add(previous);pThis->m_bIsCalcWidth=FALSE;return;}
                    break;
                }
                pThis->m_arWidths.Add(previous);width=previous-16;
            }
        } while(width>2*pThis->m_nXMargin);
    } else if(pThis->m_bIsQATPopup) {
        layout(work.right-work.left-10);pThis->m_arWidths.Add(pThis->m_nFullWidth);
    } else {
        for(int rows=1;rows<=3;++rows) {
            bool matched=false;
            for(int width=minimum+1;width<work.right-work.left;width+=16) {
                layout(width);
                if(previous!=-1&&pThis->m_nFullWidth>previous) {matched=true;break;}
                if(pThis->m_nRows==rows&&pThis->m_nFullWidth>0) {
                    if(rows==2&&!pThis->m_bFloatyMode) pThis->m_arWidths.RemoveAll();
                    pThis->m_arWidths.Add(pThis->m_nFullWidth);
                    ScalarMapSet(pThis->m_mapNonOptWidths,pThis->m_nFullWidth+pThis->m_nXMargin,width);
                    previous=pThis->m_nFullWidth;matched=true;break;
                }
            }
            if(!matched&&pThis->m_arWidths.IsEmpty()) pThis->m_arWidths.Add(0x7fff);
        }
    }
    pThis->m_arWidths.Add(minimum);pThis->m_bIsCalcWidth=FALSE;
}

// CMFCRibbonPanel::RedrawElement(CMFCRibbonBaseElement* pElem) -- retail
// (mfc140u RVA 0x11b5b0), in full:
//     CRect rect = pElem->m_rect;                                        // +0xc8
//     if (rect.IsRectEmpty()) return;
//     CWnd* pWnd = GetParentWnd();                                       // own +0x158
//     if (pWnd == NULL || pWnd->m_hWnd == NULL) return;
//     ::InvalidateRect(pWnd->m_hWnd, rect, TRUE);
//     ::UpdateWindow(pWnd->m_hWnd);
// The element rect comes from ElementRect() (see the top of this file).
// Symbol: ?RedrawElement@CMFCRibbonPanel@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__RedrawElement_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem)
{
    if (!pThis || !pElem) return;
    RECT rect = ElementRect(pElem);
    if (::IsRectEmpty(&rect)) return;
    CWnd* pWnd = openmfc::ribbon::Slot<decltype(&impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ)>(pThis,0x158)(pThis);
    if (pWnd == nullptr || pWnd->m_hWnd == nullptr) return;
    ::InvalidateRect(pWnd->m_hWnd, &rect, TRUE);
    ::UpdateWindow(pWnd->m_hWnd);
}

// Symbol: ?Remove@CMFCRibbonPanel@@QEAAHHH@Z
extern "C" int MS_ABI impl__Remove_CMFCRibbonPanel__QEAAHHH_Z(
    CMFCRibbonPanel* pThis, int nIndex, int bDelete) {
    // Retail 0x116a50.
    if(nIndex<0||nIndex>=pThis->m_arElements.GetSize()) return FALSE;
    auto* element=pThis->m_arElements[nIndex];pThis->m_arElements.RemoveAt(nIndex);
    if(pThis->m_pHighlighted==element) pThis->m_pHighlighted=nullptr;
    if(bDelete&&element) delete element;
    if(!pThis->m_bAlignByColumn) {
        int rows=0;
        for(auto* item:openmfc::ribbon::Array(pThis->m_arElements)) if(!AlignByColumn(item)) ++rows;
        if(rows<2) pThis->m_bAlignByColumn=TRUE;
    }
    return TRUE;
}

// CMFCRibbonPanel::RemoveAll() -- retail (mfc140u RVA 0x116c10; ANSI twin
// 0x1179a0, whose export map names it), transcribed:
//     for (i = 0; i < m_arElements.GetSize(); i++)
//         if (m_arElements[i] != NULL) delete m_arElements[i];  // vtable +0x8, flag 1
//     m_arElements.RemoveAll();          // the two-argument CArray SetSize helper at
//                                        // 0x180011f68 (mfc140; 0x180011f48 in mfc140u)
//                                        // called with nNewSize = 0; it takes no
//                                        // grow-by argument (R8 is not read) and uses
//                                        // m_nGrowBy (+0x20) when it has to grow
//     <flag at +0xb0> = 1;               // the cached flag Insert/Remove maintain
//     m_pHighlighted = NULL;             // +0x3e8
// Every non-null element is deleted and the list emptied, which is what the
// side-table body does; the null test is retail's own (`test %rcx,%rcx` at
// 0x180116c42 inside RemoveAll, mfc140u), and a null entry here is OpenMFC's
// separator (see AddSeparator above; retail's AddSeparator stores a
// CMFCRibbonSeparator object instead).  The +0xb0 flag and the +0x3e8
// highlighted pointer are not declared by the clean-room CMFCRibbonPanel.
// The elements are collected under the lock and destroyed after it is
// released, as Remove above does, so a derived-class destructor that touches
// ribbon state cannot deadlock on the non-recursive RibbonMutex().
// TODO(clean-room): partially transcribed -- the +0xb0 flag and the +0x3e8
// highlighted pointer are not modeled.
// Symbol: ?RemoveAll@CMFCRibbonPanel@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonPanel__QEAAXXZ(CMFCRibbonPanel* pThis)
{
    if (!pThis) return;

    std::vector<CMFCRibbonBaseElement*> doomed;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());


        openmfc::ribbon::Array(pThis->m_arElements).swap(doomed);

    }

    pThis->m_bAlignByColumn=TRUE; pThis->m_pHighlighted=nullptr;
    for (CMFCRibbonBaseElement* pElem : doomed) {
        if (pElem) {
            delete pElem;
        }
    }
}

// CMFCRibbonPanel::Replace(int, CMFCRibbonBaseElement*) -- retail (mfc140u
// RVA 0x11b320; ANSI twin 0x11c0a0), transcribed:
//     if (nIndex < 0 || nIndex >= m_arElements.GetSize()) return FALSE;
//     CMFCRibbonBaseElement* pOld = m_arElements[nIndex];
//     pElem->CopyFrom(*pOld);                 // element vtable +0x2e0
//     m_arElements[nIndex] = pElem;
//     if (pOld != NULL) delete pOld;          // vtable +0x8, flag 1
//     return TRUE;
// The bounds contract, the copy, the slot store and the delete are
// reproduced against the side-table list.  CopyFrom is reached through the
// exported base implementation rather than the element vtable (OpenMFC's
// elements dispatch nothing), so only the command ID is copied.
// Deviation: retail dereferences pElem unconditionally (`mov (%r8),%rax`),
// so a null pElem faults there; this body returns FALSE instead of storing a
// null -- which the side table would read as a separator -- and faulting.
// Deviation: a null slot (OpenMFC's separator representation; retail's
// array holds a CMFCRibbonSeparator object there) is replaced without the
// CopyFrom step, since there is no source element to copy.
// Ownership: the new element joins the owned set and the old one leaves it
// before being destroyed, as in Remove above.
// Symbol: ?Replace@CMFCRibbonPanel@@QEAAHHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, int nIndex, CMFCRibbonBaseElement* pElem) {
    // Retail 0x11b320.
    if(nIndex<0||nIndex>=pThis->m_arElements.GetSize()) return FALSE;
    auto* old=pThis->m_arElements[nIndex];
    openmfc::ribbon_side::CallCopyFrom(pElem,*old);
    pThis->m_arElements[nIndex]=pElem;
    if(old) delete old;return TRUE;
}

// Symbol: ?ReplaceByID@CMFCRibbonPanel@@QEAAHIPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonPanel__QEAAHIPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, CMFCRibbonBaseElement* pElem) {
    // Retail 0x11b3b0.
    if(uiCmdID-1u>0xfffffffdu) return FALSE;
    for(INT_PTR i=0;i<pThis->m_arElements.GetSize();++i) {
        auto* child=pThis->m_arElements[i];
        if(child->GetID()==uiCmdID) return impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(pThis,int(i),pElem);
        if(openmfc::ribbon_side::CallReplaceByID(child,uiCmdID,pElem)) return TRUE;
    }
    return FALSE;
}

// Symbol: ?Reposition@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(CMFCRibbonPanel* pThis,CDC* pDC,const CRect& rect) {
    // Retail 0x117700.
    using namespace openmfc::ribbon;
    pThis->m_rectCaption.SetRectEmpty();pThis->m_rectMenuAreaTop.SetRectEmpty();pThis->m_rectMenuAreaBottom.SetRectEmpty();
    if(pThis->m_pPaletteButton) { Call<void>(pThis,0x1f8,pDC,&rect);return; }
    if(pThis->m_bMenuMode) { Call<void>(pThis,0x1f0,pDC,&rect);return; }
    Field<void*>(pThis->m_btnDefault,0xe0)=pThis->m_pParent;Field<void*>(pThis->m_btnLaunch,0xe0)=pThis->m_pParent;
    Field<void*>(pThis->m_btnLaunch,0x270)=pThis;
    auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault);
    ElementCalcText(button,pDC);CSize buttonSize=ElementSize(button,pDC,0x200);
    pThis->m_rect=rect;::SetRectEmpty(&Field<RECT>(pThis->m_btnLaunch,0xc8));
    if(pThis->m_bForceCollpapse) { impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(pThis,pDC);return; }
    ::SetRectEmpty(&ElementBounds(button));pThis->m_nFullWidth=pThis->m_nRows=0;pThis->m_bShowCaption=TRUE;
    CSize caption;impl__GetCaptionSize_CMFCRibbonPanel__IEBA_AVCSize__PEAVCDC___Z(pThis,&caption,pDC);
    if(!pThis->m_bTruncateCaption) pThis->m_rect.right=pThis->m_rect.left+std::max(int(caption.cx),rect.Width());
    for(auto* item:Array(pThis->m_arElements)) {
        ElementCalcText(item,pDC);
        if(pThis->m_bFloatyMode) PanelCompact(item,TRUE);else ElementMode(item,FALSE);
        ElementBool(item,0x134)=pThis->m_bFloatyMode;ElementRow(item)=-1;
    }
    int width=rect.Width()-pThis->m_nXMargin,height=rect.Height()-pThis->m_nYMargin-caption.cy;
    bool columns=pThis->m_bAlignByColumn&&!pThis->m_bFloatyMode;
    bool placed=columns?PanelPlaceColumns(pThis,pDC,rect,width,height):PanelPlaceRows(pThis,pDC,rect,width,height,caption.cy);
    if(!placed) {impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(pThis,pDC);return;}
    if(pThis->m_bFloatyMode) return;
    if(columns&&(pThis->m_bCenterColumnVert||pThis->m_bJustifyColumns)) {
        int first=-1,last=-1,left=-1;
        auto finish=[&]() {
            if(pThis->m_bCenterColumnVert) impl__CenterElementsInColumn_CMFCRibbonPanel__IEAAXHHH_Z(pThis,first,last,caption.cy);
            if(pThis->m_bJustifyColumns) impl__JustifyElementsInColumn_CMFCRibbonPanel__IEAAXHH_Z(pThis,first,last);
        };
        for(int i=0;i<pThis->m_arElements.GetSize();++i) {auto& bounds=ElementBounds(pThis->m_arElements[i]);if(::IsRectEmpty(&bounds)) continue;
            if(first<0) {first=last=i;left=bounds.left;}
            if(left!=bounds.left) {finish();first=i;left=bounds.left;}last=i;
        }
        finish();
    }
    int content=columns?impl__CalcTotalWidth_CMFCRibbonPanel__IEAAHXZ(pThis):pThis->m_nFullWidth-1;
    if(content<caption.cx&&!pThis->m_bTruncateCaption) {
        int delta=(caption.cx-content)/2;for(auto* item:Array(pThis->m_arElements)) ::OffsetRect(&ElementBounds(item),delta,0);
        pThis->m_nFullWidth=std::max(pThis->m_nFullWidth,int(caption.cx));content=caption.cx;
    }
    if(pThis->m_arElements.IsEmpty()) pThis->m_nFullWidth=std::max(int(buttonSize.cx),int(caption.cx))+pThis->m_nXMargin;
    pThis->m_rect.right=pThis->m_rect.left+(content<buttonSize.cx?pThis->m_nXMargin+buttonSize.cx:content+2*pThis->m_nXMargin);
    if(Field<UINT>(pThis->m_btnLaunch,0x118)>0) {
        RECT launch={pThis->m_rect.right-1-caption.cy,pThis->m_rect.bottom-caption.cy,pThis->m_rect.right-2,pThis->m_rect.bottom-2};
        Field<RECT>(pThis->m_btnLaunch,0xc8)=launch;
    }
    if(pThis->m_bShowCaption) {pThis->m_rectCaption=pThis->m_rect;pThis->m_rectCaption.top=pThis->m_rectCaption.bottom-caption.cy-1;}
}

// Symbol: ?RepositionMenu@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__RepositionMenu_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(CMFCRibbonPanel* pThis,CDC* pDC,const CRect& rect) {
    // Retail 0x118dd0.
    using namespace openmfc::ribbon;
    pThis->m_bScrollDnAvailable=FALSE;pThis->m_nXMargin=pThis->m_nYMargin=0;
    int imageWidth=pThis->m_pParent?Field<CSize>(&pThis->m_pParent->m_LargeImages,0x68).cx:0;
    int y=0,width=0;
    for(int i=0;i<pThis->m_arElements.GetSize();++i) {
        auto* item=pThis->m_arElements[i];
        if(i<pThis->m_nScrollOffset) {ElementBounds(item)={-1,-1,-1,-1};continue;}
        ElementCalcText(item,pDC);PanelCompact(item,FALSE);
        if(!IsCompactElement(item)) Call<void>(item,0x188,TRUE);else ElementBool(item,0x160)=TRUE;
        CSize size=ElementSize(item,pDC);
        if(!size.cx&&!size.cy) {::SetRectEmpty(&ElementBounds(item));continue;}
        if(!rect.IsRectEmpty()) {
            size.cx=rect.Width();
            if(pThis->m_bIsDefaultMenuLook) {CSize menuSize;impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&menuSize);if(!IsCompactElement(item)) Field<int>(item,0x120)=menuSize.cx;}
        }
        int left=rect.left+pThis->m_nXMargin,top=rect.top+pThis->m_nYMargin+y;
        ElementBounds(item)={left,top,left+size.cx,top+size.cy};width=std::max(width,int(size.cx));y+=size.cy;
        if(y>rect.bottom) pThis->m_bScrollDnAvailable=TRUE;
    }
    if(pThis->m_bIsDefaultMenuLook) {
        CSize menuSize;impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&menuSize);
        // The visual manager's menu image margin is a separate family virtual.
        width+=menuSize.cx+2*NativeMenuImageMargin();
    }
    pThis->m_nFullWidth=width;
    if(rect.IsRectEmpty()) for(auto* item:Array(pThis->m_arElements)) {
        auto& bounds=ElementBounds(item);if(!::IsRectEmpty(&bounds)) {bounds.right=bounds.left+width;if(imageWidth>0&&ElementTest(item,0x240)) bounds.left+=imageWidth+pThis->m_nXMargin;}
        if(!IsCompactElement(item)) Call<void>(item,0x258,pDC);
    }
    pThis->m_rect=rect;pThis->m_rect.right=pThis->m_rect.left+width;pThis->m_rect.bottom=pThis->m_rect.top+y;
}

// Symbol: ?ReposPalette@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__ReposPalette_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(CMFCRibbonPanel* pThis,CDC* pDC,const CRect& rect) {
    // Retail 0x119110.
    using namespace openmfc::ribbon;
    if(rect==CRect(0,0,0,0)) return;
    auto* gallery=pThis->m_pPaletteButton;bool undo=PanelRuntimeClassIs(gallery,"CMFCRibbonUndoButton");
    pThis->m_nScrollOffset=0;pThis->m_nXMargin=pThis->m_nYMargin=0;
    int left=rect.left,top=rect.top,bottom=rect.bottom>0?rect.bottom:rect.top+0x7fa4;
    int scrollWidth=(rect.bottom>0||(!IsCompactElement(gallery)&&Field<BOOL>(gallery,0x4d8)))?::GetSystemMetrics(SM_CXVSCROLL):0;
    pThis->m_rect=CRect(left,top,rect.right,bottom);
    int contentRight=rect.right;
    if(pThis->m_bSizeIsLocked) contentRight-=scrollWidth;else pThis->m_rect.right+=scrollWidth;
    auto items=Array(pThis->m_arElements);
    pThis->m_rectMenuAreaTop=pThis->m_rect;
    int contentTop=top,contentBottom=bottom,imageWidth=0,commandHeight=0;bool hasTop=false,hasBottom=false;
    auto label=[](CMFCRibbonBaseElement* e) {return PanelRuntimeClassIs(e,"CMFCRibbonLabel");};
    auto icon=[](CMFCRibbonBaseElement* e) {return PanelRuntimeClassIs(e,"CMFCRibbonGalleryIcon");};
    auto command=[&](CMFCRibbonBaseElement* e) {return !label(e)&&!icon(e);};
    auto imageSize=[&](CMFCRibbonBaseElement* e,int type) {
        CSize size(0,0);if(!IsCompactElement(e)) Call<void*>(e,0x238,&size,type);else size=e->GetImageSize(static_cast<CMFCRibbonBaseElement::RibbonImageType>(type));return size;
    };
    auto prepare=[&](CMFCRibbonBaseElement* e) {
        ElementCalcText(e,pDC);PanelCompact(e,TRUE);CSize image=imageSize(e,0);
        if(!image.cx&&!image.cy) PanelCompact(e,FALSE);
        if(!IsCompactElement(e)) Call<void>(e,0x188,TRUE);else ElementBool(e,0x160)=TRUE;
    };
    if(pThis->m_bSizeIsLocked) {
        pThis->m_rectMenuAreaBottom=pThis->m_rect;int upper=top,lower=bottom;
        for(auto* item:items) if(command(item)) {
            bool onTop=ElementBool(item,0x16c)!=FALSE;hasTop|=onTop;hasBottom|=!onTop;
            prepare(item);CSize size=ElementSize(item,pDC);size.cx=pThis->m_rect.Width();
            int y;
            if(onTop) {y=upper;upper+=size.cy;pThis->m_rectMenuAreaTop.bottom=upper;contentTop=upper+4;}
            else {y=lower-size.cy;lower=y;pThis->m_rectMenuAreaBottom.top=y;contentBottom=y-4;}
            ElementBounds(item)={left,y,left+size.cx,y+size.cy};
        }
    } else {
        for(auto* item:items) if(command(item)) {
            prepare(item);CSize size=ElementSize(item,pDC);commandHeight=std::max(commandHeight,int(size.cy));
            imageWidth=std::max(imageWidth,int(imageSize(item,1).cx));
        }
        if(!imageWidth&&!undo) {
            CSize menu;impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&menu);
            imageWidth=pThis->m_pParent?Field<CSize>(&pThis->m_pParent->m_SmallImages,0x68).cx:menu.cx+2*NativeMenuImageMargin();
        }
        for(auto* item:items) if(command(item)&&ElementBool(item,0x16c)) {
            CSize size=ElementSize(item,pDC);auto& bounds=ElementBounds(item);
            if(!size.cx&&!size.cy) {::SetRectEmpty(&bounds);continue;}
            if(!IsCompactElement(item)) Field<int>(item,0x120)=imageWidth;
            int y=top+contentTop;bounds={left,y,left+pThis->m_rect.Width(),y+commandHeight};contentTop+=commandHeight;
        }
        pThis->m_rectMenuAreaTop.bottom=contentTop;
    }
    int x=left,lastBottom=0,previousBottom=pThis->m_rect.bottom;bool firstLabel=true;
    if(!pThis->m_bSizeIsLocked) pThis->m_rect.bottom=contentTop;
    auto groupMargin=[&]() {return IsCompactElement(gallery)?0:Call<int>(gallery,0x550);};
    for(int i=0;i<int(items.size());++i) {
        auto* item=items[i];
        if(command(item)) {if(ElementBool(item,0x16c)) hasTop=true;else hasBottom=true;continue;}
        if(label(item)) {
            if(x>left) contentTop=previousBottom;
            int y=contentTop+(i>0?1:0);CString text=item->GetText();
            if(text.IsEmpty()) {
                lastBottom=0;contentTop=firstLabel?y:y+groupMargin();::SetRectEmpty(&ElementBounds(item));
            } else {
                ElementCalcText(item,pDC);CSize size=ElementSize(item,pDC);
                lastBottom=y+size.cy;contentTop=lastBottom+groupMargin();firstLabel=false;
                ElementBounds(item)={left,y,contentRight,lastBottom};
            }
            x=left;previousBottom=lastBottom;
            if(!pThis->m_bSizeIsLocked) pThis->m_rect.bottom=lastBottom;
        } else {
            firstLabel=false;PanelCompact(item,FALSE);CSize size=ElementSize(item,pDC);
            if(x+size.cx>contentRight&&x!=left) {x=left;contentTop+=size.cy;}
            lastBottom=contentTop+size.cy;ElementBounds(item)={x,contentTop,x+size.cx,lastBottom};
            if(!pThis->m_bSizeIsLocked) pThis->m_rect.bottom=lastBottom;
            previousBottom=lastBottom;x+=size.cx;
        }
    }
    if(!pThis->m_bSizeIsLocked) pThis->m_rect.bottom=std::min<LONG>(pThis->m_rect.bottom,contentBottom);
    pThis->m_nFullWidth=pThis->m_rect.Width();
    if(hasBottom) {
        if(!pThis->m_bSizeIsLocked) {
            int y=pThis->m_rect.bottom+4;pThis->m_rectMenuAreaBottom=pThis->m_rect;pThis->m_rectMenuAreaBottom.top=y;
            for(auto* item:items) if(command(item)&&!ElementBool(item,0x16c)) {
                CSize size=ElementSize(item,pDC);auto& bounds=ElementBounds(item);
                if(!size.cx&&!size.cy) {::SetRectEmpty(&bounds);continue;}
                if(!IsCompactElement(item)) Field<int>(item,0x120)=imageWidth;
                int placed=top+y;bounds={left,placed,left+pThis->m_rect.Width(),placed+commandHeight};pThis->m_rect.bottom=placed+commandHeight;y+=commandHeight;
            }
            pThis->m_rectMenuAreaBottom.bottom=y;
        }
    } else pThis->m_rectMenuAreaBottom.SetRectEmpty();
    if(!hasTop) pThis->m_rectMenuAreaTop.SetRectEmpty();
    for(auto* item:items) if(item&&icon(item)&&!IsCompactElement(item)) {
        for(size_t offset:{size_t(0x27c),size_t(0x280),size_t(0x284),size_t(0x288)}) Field<BOOL>(item,offset)=FALSE;
        RECT bounds=ElementBounds(item);if(::IsRectEmpty(&bounds)) continue;
        POINT points[]={{bounds.left-2,(bounds.top+bounds.bottom)/2},{bounds.right+2,(bounds.top+bounds.bottom)/2},{(bounds.left+bounds.right)/2,bounds.top-2},{(bounds.left+bounds.right)/2,bounds.bottom+2}};
        for(int i=0;i<4;++i) {
            auto point=points[i];auto* hit=Call<CMFCRibbonBaseElement*>(pThis,0x180,CPoint(point.x,point.y),FALSE);
            Field<BOOL>(item,0x27c+4*i)=!hit||!icon(hit);
        }
    }
    if((rect.bottom>0||scrollWidth)&&pThis->m_pScrollBar) {
        int scrollTop=hasTop?pThis->m_rectMenuAreaTop.bottom+1:top;
        int scrollBottom=hasBottom?pThis->m_rectMenuAreaBottom.top-1:pThis->m_rect.bottom;
        HWND hwnd=pThis->m_pScrollBar->m_hWnd;
        ::SetWindowPos(hwnd,nullptr,pThis->m_rect.right-scrollWidth,scrollTop,scrollWidth,scrollBottom-scrollTop-1,0x14);
        int range=lastBottom+pThis->m_rectMenuAreaTop.top-pThis->m_rectMenuAreaTop.bottom;
        int page=contentBottom-top;
        if(range>page) {
            SCROLLINFO info{sizeof(info),SIF_RANGE|SIF_PAGE|SIF_POS,0,range,UINT(page),0,0};
            ::SetScrollInfo(hwnd,SB_CTL,&info,TRUE);::EnableScrollBar(hwnd,SB_CTL,ESB_ENABLE_BOTH);::EnableWindow(hwnd,TRUE);
        } else if(rect.bottom>0) ::EnableScrollBar(hwnd,SB_CTL,ESB_DISABLE_BOTH);
    }
}

// Symbol: ?ScrollPalette@CMFCRibbonPanel@@IEAAXHH@Z
extern "C" void MS_ABI impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(CMFCRibbonPanel* pThis,int nScrollOffset,int bIsDelta)
{
    // Retail 0x11c830.
    int delta=bIsDelta?nScrollOffset:pThis->m_nScrollOffset-nScrollOffset;
    if(!delta) return;
    pThis->m_nScrollOffset=bIsDelta?pThis->m_nScrollOffset-delta:nScrollOffset;
    for(auto element:openmfc::ribbon::Array(pThis->m_arElements)) {
        if(!PanelRuntimeClassIs(element,"CMFCRibbonLabel")&&!PanelRuntimeClassIs(element,"CMFCRibbonGalleryIcon")) continue;
        RECT r=ElementRect(element); ::OffsetRect(&r,0,delta);
        if(openmfc::ribbon_side::IsOwnObject(element)) element->m_rect=r;
        else openmfc::ribbon::Field<RECT>(element,0xc8)=r;
    }
}

// CMFCRibbonPanel::SetACCData(CWnd*, CAccessibilityData&) -- retail (mfc140u
// RVA 0x11da80, from the mfc140u panel vftable slot +0x168; ANSI twin
// 0x11e7f0), transcribed (offsets are the CAccessibilityData layout declared
// in afxmfc.h):
//     data.m_strAccDefAction.Empty(); data.m_strAccValue.Empty();
//     data.m_strDescription.Empty();  data.m_strAccKeys.Empty();   // +0x28/+0x8/+0x10/+0x18
//     data.m_strAccName = m_strName;                                // +0x0 <- +0x140
//     data.m_nAccRole = 0x16;                                       // ROLE_SYSTEM_TOOLBAR
//     data.m_strAccValue = L"Group";                                // SetString(p, wcslen(p))
//     data.m_rectAccLocation = m_rect;                              // +0x3c <- +0x10c
//     if (m_pParent && m_pParent->m_pParentRibbonBar && bar->m_hWnd)
//         bar->ClientToScreen(&data.m_rectAccLocation);             // 0x1802a3310
//     data.m_bAccState = 0;                                         // +0x34
//     return TRUE;
// The pParent argument is unused; screen mapping follows the native category/bar links.
// Symbol: ?SetACCData@CMFCRibbonPanel@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonPanel__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonPanel* pThis, CWnd* /*pParent*/, CAccessibilityData& data)
{
    if (!pThis) return 0;

    data.m_strAccDefAction.Empty();
    data.m_strAccValue.Empty();
    data.m_strDescription.Empty();
    data.m_strAccKeys.Empty();
    data.m_strAccName = pThis->GetName();
    data.m_nAccRole = 0x16;              // ROLE_SYSTEM_TOOLBAR
    data.m_strAccValue = L"Group";

    RECT rect = PanelRect(pThis);
    CWnd* pBar=pThis->m_pParent?pThis->m_pParent->m_pParentRibbonBar:nullptr;
    if (pBar != nullptr && pBar->m_hWnd != nullptr) {
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pBar, &rect);
    }
    data.m_rectAccLocation = CRect(rect.left, rect.top, rect.right, rect.bottom);
    data.m_bAccState = 0;
    return 1;
}

// CMFCRibbonPanel::SetElementMenu(UINT, UINT, BOOL, BOOL) -- retail (mfc140u
// RVA 0x11b2c0; ANSI twin 0x11c040), transcribed:
//     CMFCRibbonBaseElement* pElem = FindByID(uiCmdID);         // 0x18011b0f0 (mfc140u)
//     if (pElem == NULL) return FALSE;
//     if (!pElem->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))) return FALSE;  // 0x180300a80
//     ((CMFCRibbonButton*)pElem)->SetMenu(uiMenuResID, bRightAlign, bTopAlign); // 0x1800e5580
//     return TRUE;
// FindByID is this file's own exported panel implementation, the class test
// is the name-walk ObjectIsKindOf above (see its comment for why a pointer
// compare cannot be used yet), and the menu is handed to the exported
// CMFCRibbonButton::SetMenu(UINT, int, int), which is still a no-op in
// featurepack/ribbon/CMFCRibbonButton.cpp -- so the return contract is exact
// and the menu itself is dropped there, not here.
// Symbol: ?SetElementMenu@CMFCRibbonPanel@@QEAAHIIHH@Z
extern "C" int MS_ABI impl__SetElementMenu_CMFCRibbonPanel__QEAAHIIHH_Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, unsigned int uiMenuResID,
    int bRightAlign, int bTopAlign)
{
    if (!pThis) return 0;

    CMFCRibbonBaseElement* pElem =
        impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(pThis, uiCmdID);
    if (pElem == nullptr) return 0;
    if (!ObjectIsKindOf(pElem, "CMFCRibbonButton")) return 0;

    impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
        static_cast<CMFCRibbonButton*>(pElem), uiMenuResID, bRightAlign, bTopAlign);
    return 1;
}

// CMFCRibbonPanel::SetElementMenu(UINT, HMENU, BOOL, BOOL) -- retail (mfc140u
// RVA 0x11b250; ANSI twin 0x11bfd0) is the HMENU twin of the overload above:
// the same FindByID / IsKindOf(CMFCRibbonButton) gate, then
// CMFCRibbonButton::SetMenu(HMENU, int, int) (0x1800e52c0 in mfc140u) and
// TRUE.  Same wiring and the same caveat about the no-op SetMenu body.
// Symbol: ?SetElementMenu@CMFCRibbonPanel@@QEAAHIPEAUHMENU__@@HH@Z
extern "C" int MS_ABI impl__SetElementMenu_CMFCRibbonPanel__QEAAHIPEAUHMENU____HH_Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, HMENU hMenu, int bRightAlign, int bTopAlign)
{
    if (!pThis) return 0;

    CMFCRibbonBaseElement* pElem =
        impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(pThis, uiCmdID);
    if (pElem == nullptr) return 0;
    if (!ObjectIsKindOf(pElem, "CMFCRibbonButton")) return 0;

    impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
        static_cast<CMFCRibbonButton*>(pElem), hMenu, bRightAlign, bTopAlign);
    return 1;
}

// CMFCRibbonPanel::SetElementRTC(int, CRuntimeClass*) -- retail (mfc140u RVA
// 0x11b450; ANSI twin 0x11c1d0), transcribed:
//     if (pRTC == NULL) AfxThrowInvalidArgException();          // ENSURE
//     if (!pRTC->IsDerivedFrom(RUNTIME_CLASS(CMFCRibbonBaseElement))) return NULL;
//     CMFCRibbonBaseElement* pElem = (CMFCRibbonBaseElement*)pRTC->CreateObject();
//     if (pElem != NULL && !pElem->IsKindOf(RUNTIME_CLASS(CMFCRibbonBaseElement)))
//         pElem = NULL;                                          // DYNAMIC_DOWNCAST
//     if (!Replace(nIndex, pElem)) { if (pElem) delete pElem; }
//     return pElem;
// CreateObject is the inline CRuntimeClass helper in afx.h (the retail call
// lands on the exported one at 0x180234d60 in mfc140u); the IsDerivedFrom
// (0x180234e20) and IsKindOf (0x180234cf0) tests are the name-walk helpers
// above, for the duplicate-descriptor reason given there.  A created object
// that fails the downcast is leaked exactly as retail leaks it (retail never
// deletes the non-element object either).  A descriptor without a creator
// yields NULL from CreateObject; retail then passes that NULL to Replace,
// which faults on it when nIndex is in range and returns FALSE (so NULL
// comes back) when it is not.  Here Replace refuses the null and NULL is
// returned either way.  Caveat: retail's ribbon element descriptors DO carry
// creators (mfc140u 0x180300a80 = CMFCRibbonButton has
// ?CreateObject@CMFCRibbonButton@@ at +0x10), so
// SetElementRTC(i, RUNTIME_CLASS(CMFCRibbonButton)) creates a button there;
// the descriptors OpenMFC hands an MSVC client from
// featurepack/ribbon/RuntimeClasses.cpp leave m_pfnCreateObject NULL even
// though the factories exist in featurepack/ribbon/DynCreateFactories.cpp,
// so the same call currently returns NULL from this body.
// Deviation: after a failed Replace retail deletes pElem and still returns
// the dead pointer (`mov %rbx,%rax` is reached on both arms); this body
// returns NULL on that path, since handing back freed memory can only crash
// the caller.
// Deviation: a null pRTC returns NULL instead of throwing -- OpenMFC's
// AfxThrowInvalidArgException is reached through the C++ exception machinery
// the impl__ thunks do not use.
// Symbol: ?SetElementRTC@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@HPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__SetElementRTC_CMFCRibbonPanel__QEAAPEAVCMFCRibbonBaseElement__HPEAUCRuntimeClass___Z(
    CMFCRibbonPanel* pThis, int nIndex, CRuntimeClass* pRTC)
{
    if (!pThis || !pRTC) return nullptr;
    if (!RuntimeClassDerivesFrom(pRTC, "CMFCRibbonBaseElement")) return nullptr;

    CObject* pObject = pRTC->CreateObject();
    CMFCRibbonBaseElement* pElem = nullptr;
    if (ObjectIsKindOf(pObject, "CMFCRibbonBaseElement")) {
        pElem = static_cast<CMFCRibbonBaseElement*>(pObject);
    }

    if (!impl__Replace_CMFCRibbonPanel__QEAAHHPEAVCMFCRibbonBaseElement___Z(pThis, nIndex, pElem)) {
        if (pElem) {
            delete pElem;
        }
        return nullptr;
    }
    return pElem;
}

// CMFCRibbonPanel::SetElementRTCByID(UINT, CRuntimeClass*) -- retail (mfc140u
// RVA 0x11b4f0; ANSI twin 0x11c270) is SetElementRTC with ReplaceByID
// (0x18011b3b0 in mfc140u) in place of Replace: the same ENSURE, the same
// IsDerivedFrom gate, CreateObject + downcast, then
//     if (!ReplaceByID(uiCmdID, pElem)) { if (pElem) delete pElem; }
//     return pElem;
// Same wiring and the same two deviations as SetElementRTC above (NULL
// instead of a freed pointer after a failed replace; NULL instead of a throw
// for a null pRTC).
// Symbol: ?SetElementRTCByID@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@IPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__SetElementRTCByID_CMFCRibbonPanel__QEAAPEAVCMFCRibbonBaseElement__IPEAUCRuntimeClass___Z(
    CMFCRibbonPanel* pThis, unsigned int uiCmdID, CRuntimeClass* pRTC)
{
    if (!pThis || !pRTC) return nullptr;
    if (!RuntimeClassDerivesFrom(pRTC, "CMFCRibbonBaseElement")) return nullptr;

    CObject* pObject = pRTC->CreateObject();
    CMFCRibbonBaseElement* pElem = nullptr;
    if (ObjectIsKindOf(pObject, "CMFCRibbonBaseElement")) {
        pElem = static_cast<CMFCRibbonBaseElement*>(pObject);
    }

    if (!impl__ReplaceByID_CMFCRibbonPanel__QEAAHIPEAVCMFCRibbonBaseElement___Z(pThis, uiCmdID, pElem)) {
        if (pElem) {
            delete pElem;
        }
        return nullptr;
    }
    return pElem;
}

// Retail mfc140u RVA 0x11d050.
// Symbol: ?SetFocused@CMFCRibbonPanel@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pNewFocus)
{
    auto* old=impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
    if(old==pNewFocus) return;
    if(old) {
        old->m_bIsFocused=FALSE; openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,BOOL)>(old,0x458)(old,FALSE);
        if(old->m_bIsHighlighted) {
            old->m_bIsHighlighted=FALSE; openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,BOOL)>(old,0x450)(old,FALSE);
            if(PanelHighlighted(pThis)==old) SetPanelHighlighted(pThis,nullptr);
        }
        openmfc::ribbon_side::CallRedraw(old);
    }
    if(pNewFocus) {
        pNewFocus->m_bIsHighlighted=pNewFocus->m_bIsFocused=TRUE;
        openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,BOOL)>(pNewFocus,0x458)(pNewFocus,TRUE);
        openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,BOOL)>(pNewFocus,0x450)(pNewFocus,TRUE);
        openmfc::ribbon_side::CallRedraw(pNewFocus); SetPanelHighlighted(pThis,pNewFocus);
    }
}

// CMFCRibbonPanel::SetKeys(LPCTSTR lpszKeys) -- retail (mfc140u RVA 0x11cbf0),
// in full:  m_btnDefault.SetKeys(lpszKeys, NULL);   // +0x3f0, element vftable +0x180
// The base SetKeys (mfc140u 0xff80) stores m_strKeys = lpszKeys (or L"" for
// NULL) and m_strMenuKeys = lpszMenuKeys (or L"").  The embedded default
// button is not an object here, so its two key strings are kept in the
// retail panel members.
// Symbol: ?SetKeys@CMFCRibbonPanel@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(
    CMFCRibbonPanel* pThis, const wchar_t* lpszKeys)
{
    if (!pThis) return;
    auto& st = *pThis;
    openmfc::ribbon::Field<CString>(pThis->m_btnDefault,0xa8) = lpszKeys != nullptr ? lpszKeys : L"";
    openmfc::ribbon::Field<CString>(pThis->m_btnDefault,0xb0) = L"";
}

// Symbol: ?ShowDefaultButton@CMFCRibbonPanel@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__ShowDefaultButton_CMFCRibbonPanel__IEAAXPEAVCDC___Z(CMFCRibbonPanel* pThis,CDC* pDC)
{
    // Retail 0x119e40: GetSize returns CSize through the result pointer.
    CSize size;
    using GetSize=CSize* (*)(void*,CSize*,CDC*);
    openmfc::ribbon::Slot<GetSize>(pThis->m_btnDefault,0x200)(pThis->m_btnDefault,&size,pDC);
    for(auto element:openmfc::ribbon::Array(pThis->m_arElements)) {
        if(openmfc::ribbon_side::IsOwnObject(element)) element->m_rect=RECT{};
        else openmfc::ribbon::Field<RECT>(element,0xc8)=RECT{};
    }
    pThis->m_rect.right=pThis->m_rect.left+size.cx;
    openmfc::ribbon::Field<CRect>(pThis->m_btnDefault,0xc8)=pThis->m_rect;
    pThis->m_nRows=0;
    openmfc::ribbon::Field<ULONGLONG>(pThis,0xa0)=0;
}

// Symbol: ?ShowPopup@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonPanelMenu@@PEAVCMFCRibbonDefaultPanelButton@@@Z
extern "C" CMFCRibbonPanelMenu* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(CMFCRibbonPanel* pThis,CMFCRibbonDefaultPanelButton* pButton) {
    // Retail 0x11ccc0.
    using namespace openmfc::ribbon;
    auto* button=pButton?reinterpret_cast<CMFCRibbonBaseElement*>(pButton):reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_btnDefault);
    CWnd* parent=nullptr;
    if(IsCompactElement(button)) parent=impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(pThis);
    else parent=Call<CWnd*>(button,0x158);
    if(!parent) return nullptr;
    if(pThis->m_pParent) impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(pThis->m_pParent,reinterpret_cast<CMFCRibbonButton*>(button));
    DWORD style=DWORD(::GetWindowLongPtrW(parent->m_hWnd,GWL_EXSTYLE));
    if(pThis->m_arWidths.IsEmpty()) {
        if(!pThis->m_pParent) AfxThrowInvalidArgException();
        alignas(CClientDC) unsigned char storage[sizeof(CClientDC)];
        auto* dc=impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(storage),parent);
        auto* font=static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(reinterpret_cast<HGDIOBJ>(::SendMessageW(parent->m_hWnd,WM_GETFONT,0,0))));
        auto* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,font);
        if(!old) { impl___1CClientDC__UEAA_XZ(dc);AfxThrowInvalidArgException(); }
        int height=impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(pThis->m_pParent,dc);
        Call<void>(pThis,0x1a0,dc,height);
        impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,old);impl___1CClientDC__UEAA_XZ(dc);
    }
    RECT rect=ElementBounds(button);impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(parent,&rect);
    auto* popup=static_cast<CMFCRibbonPanelMenu*>(impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(::operator new(0x2f60),pThis));
    Field<void*>(popup,0x19b8)=button;
    if(IsCompactElement(button)) button->m_pPopupMenu=popup;else Field<void*>(button,0x108)=popup;
    Call<BOOL>(popup,0x430,parent,int(style&WS_EX_LAYOUTRTL?rect.right:rect.left),int(rect.bottom),static_cast<HMENU>(nullptr),FALSE,FALSE);
    impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(button,popup);
    return popup;
}
