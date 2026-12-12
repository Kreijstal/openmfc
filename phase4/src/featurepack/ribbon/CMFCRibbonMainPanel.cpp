// CMFCRibbonMainPanel — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonContainerSupport.h"
#include "detail/RibbonElementSideState.h"
#include <array>
#include <cmath>
#include <climits>
#include <memory>
extern "C" void impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel*,CMFCRibbonPanel&);
extern "C" int impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ();
extern "C" void impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup*);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);


extern "C" CMFCRibbonBaseElement* impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(CMFCRibbonPanel*,long long);
extern "C" CWnd* impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" void impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" void impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" void impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(void*);
extern "C" CRuntimeClass* impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* impl__GetRuntimeClass_CMFCRibbonRecentFilesList__UEBAPEAUCRuntimeClass__XZ(const void*);
extern "C" void* impl__GetRegularSize_CMFCRibbonRecentFilesList__MEAA_AVCSize__PEAVCDC___Z(void*,void*,void*);
extern "C" void impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(void*,void*);
extern "C" void impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(void*,void*);
extern "C" int impl__OnMenuKey_CMFCRibbonRecentFilesList__MEAAHI_Z(void*,unsigned int);
extern "C" void impl__SetText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement*,const wchar_t*);
extern "C" void impl__AddToRight_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonBaseElement__H_Z(void*,void*,int);
extern "C" void impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(void*,void*,void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int impl__m_bMenuShadows_CMFCMenuBar__1HA;
extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;

namespace {
void MainPanelGlobalData() {
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!openmfc::ribbon::Field<int>(data,0)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        openmfc::ribbon::Field<int>(data,0)=TRUE;
    }
}
void* NewRecentFilesList(const wchar_t* title) {
    // Retail 0x1102d0 constructs a group of size 0x670, then installs the
    // recent-files overrides. layout.py confirms all other slots are inherited.
    static const auto table=[] {
        std::array<void*,151> result;
        for(size_t i=0;i<result.size();++i) result[i]=g_retailVft_CMFCRibbonButtonsGroup[i];
        result[0]=reinterpret_cast<void*>(&impl__GetRuntimeClass_CMFCRibbonRecentFilesList__UEBAPEAUCRuntimeClass__XZ);
        result[64]=reinterpret_cast<void*>(&impl__GetRegularSize_CMFCRibbonRecentFilesList__MEAA_AVCSize__PEAVCDC___Z);
        result[75]=reinterpret_cast<void*>(&impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z);
        result[97]=reinterpret_cast<void*>(&impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z);
        result[123]=reinterpret_cast<void*>(&impl__OnMenuKey_CMFCRibbonRecentFilesList__MEAAHI_Z);
        return result;
    }();
    // Retail unwind map 0x380e99 frees the allocation if construction fails.
    auto freeMemory=[](void* memory) { ::operator delete(memory); };
    std::unique_ptr<void,decltype(freeMemory)> allocation(impl___2_YAPEAX_K_Z(0x670),freeMemory);
    void* memory=allocation.get();
    // Retail 0x1102f9: allocation failure skips construction.
    if(!memory) return nullptr;
    openmfc::ribbon::ConstructGroup(memory,g_retailVft_CMFCRibbonButtonsGroup);
    *static_cast<void* const**>(memory)=table.data();
    try { impl__SetText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(static_cast<CMFCRibbonBaseElement*>(memory),title); }
    catch(...) { openmfc::ribbon::DestroyGroup(memory);throw; }
    return allocation.release();
}
}

CMFCRibbonMainPanel::CMFCRibbonMainPanel() {
    // Retail 0x10fb50: the named-panel base is constructed with null name/icon.
    m_nBottomElementsNum=m_nTopMargin=m_nRightPaneWidth=0;
    m_rectMenuElements.SetRectEmpty(); m_pMainButton=nullptr; m_pElemOnRight=nullptr;
    m_bMenuMode=TRUE;
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonMainPanel;
}
CMFCRibbonMainPanel::~CMFCRibbonMainPanel() {
    // Retail 0x10fc10; all owned elements belong to the panel base.
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonMainPanel;
}

// Symbol: ?Add@CMFCRibbonMainPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonMainPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement) {
    // Retail 0x110490: insert before right and bottom elements.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pElement);
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.InsertAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum-(panel->m_pElemOnRight?1:0),element);
}

// Symbol: ?AddRecentFilesList@CMFCRibbonMainPanel@@QEAAXPEB_WH@Z
extern "C" void MS_ABI impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(void* pThis, const wchar_t* title, int width) {
    // Retail 0x1102d0.
    if(!title) AfxThrowInvalidArgException();
    impl__AddToRight_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,NewRecentFilesList(title),width);
}

// Symbol: ?AddToBottom@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonMainPanelButton@@@Z
extern "C" void MS_ABI impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
    void* pThis, void* pButton) {
    // Retail 0x110410.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pButton);
    ++panel->m_nBottomElementsNum;
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.Add(element);
}

// Symbol: ?AddToRight@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddToRight_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, void* pElement, int count) {
    // Retail 0x110340: replace and destroy the previous right element.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pElement);
    if(panel->m_pElemOnRight) {
        panel->m_arElements.RemoveAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum-1);
        delete panel->m_pElemOnRight;
        panel->m_pElemOnRight=nullptr;
    }
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.InsertAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum,element);
    panel->m_pElemOnRight=element; panel->m_nRightPaneWidth=count;
}

// Symbol: ?CopyFrom@CMFCRibbonMainPanel@@MEAAXAEAVCMFCRibbonPanel@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonMainPanel__MEAAXAEAVCMFCRibbonPanel___Z(void* pThis,void* pPanel)
{
    // Retail 0x110520.
    auto* self=static_cast<CMFCRibbonMainPanel*>(pThis);auto* src=static_cast<CMFCRibbonMainPanel*>(pPanel);
    impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(self,*src);
    self->m_nBottomElementsNum=src->m_nBottomElementsNum;self->m_nTopMargin=src->m_nTopMargin;
    self->m_pMainButton=src->m_pMainButton;self->m_nRightPaneWidth=src->m_nRightPaneWidth;self->m_pElemOnRight=nullptr;
    if(src->m_pElemOnRight) {
        for(INT_PTR i=0;i<src->m_arElements.GetSize();++i) if(src->m_arElements[i]==src->m_pElemOnRight) { self->m_pElemOnRight=self->m_arElements[i];break; }
        if(self->m_pElemOnRight&&impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(self->m_pElemOnRight,impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ()))
            impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(reinterpret_cast<CMFCRibbonButtonsGroup*>(self->m_pElemOnRight));
    }
}

// Symbol: ?DoPaint@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonMainPanel__MEAAXPEAVCDC___Z(void* pThis, void* pDC) {
    // Retail 0x1106c0.
    using namespace openmfc::ribbon;
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);auto* dc=static_cast<CDC*>(pDC);
    if(panel->m_rect.IsRectEmpty()) return;
    CRect clip(0,0,0,0),intersection(0,0,0,0);
    Call<int>(dc,0xb0,&clip);
    if(!::IntersectRect(reinterpret_cast<RECT*>(&intersection),reinterpret_cast<RECT*>(&panel->m_rect),reinterpret_cast<RECT*>(&clip))) return;
    const COLORREF oldColor=::GetTextColor(dc->m_hAttribDC);
    auto* manager=CMFCVisualManager::GetInstance();
    const COLORREF color=Call<COLORREF>(manager,0x450,dc,panel,panel->m_rect,CRect(0,0,0,0));
    auto* wnd=Call<CWnd*>(panel,0x158);
    impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(panel,dc,wnd);
    CRect commands=panel->m_rectMenuElements,right(0,0,0,0);
    if(panel->m_pElemOnRight) {
        right=panel->m_pElemOnRight->m_rect;
        Call<void>(manager,0x4f8,dc,panel,right);
    }
    if(!right.IsRectEmpty()) commands.right=right.right;
    Call<void>(manager,0x4f0,dc,panel,panel->m_rectMenuElements);
    Call<void>(manager,0x4e8,dc,panel,commands);
    Call<COLORREF>(dc,0x70,color);
    for(auto* element:Array(panel->m_arElements)) {
        if(::IntersectRect(reinterpret_cast<RECT*>(&intersection),reinterpret_cast<RECT*>(&element->m_rect),reinterpret_cast<RECT*>(&clip))) {
            Call<COLORREF>(dc,0x70,color);Call<void>(element,0x308,dc);
        }
    }
    Call<COLORREF>(dc,0x70,oldColor);
}

// Symbol: ?DrawApplicationButton@CMFCRibbonMainPanel@@IEAAXPEAVCDC@@PEAVCWnd@@@Z
extern "C" void MS_ABI impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(void* pThis, void* pDC, void* pWnd) {
    // Retail 0x110a30.
    using namespace openmfc::ribbon;
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);auto* button=panel->m_pMainButton;
    if(!button) return;
    CRect original=button->m_rect,rect=original;
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(button->m_pRibbonBar,reinterpret_cast<RECT*>(&rect));
    impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(static_cast<CWnd*>(pWnd),reinterpret_cast<RECT*>(&rect));
    if(rect.top>panel->m_rectMenuElements.bottom) return;
    button->m_rect=rect;
    Call<void>(CMFCVisualManager::GetInstance(),0x430,static_cast<CDC*>(pDC),button);
    Call<void>(button,0x308,static_cast<CDC*>(pDC));
    button->m_rect=original;
}

// Symbol: ?GetCommandsFrame@CMFCRibbonMainPanel@@QEBA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetCommandsFrame_CMFCRibbonMainPanel__QEBA_AVCRect__XZ(void* pThis,CRect* result) {
    // Retail 0x110980 (member-function aggregate return uses RDX).
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    *result=panel->m_rectMenuElements;
    if(panel->m_pElemOnRight) {
        auto* right=panel->m_pElemOnRight;
        auto rect=openmfc::ribbon::Field<RECT>(right,0xc8);
        if(!::IsRectEmpty(&rect)) result->right=rect.right;
    }
    return result;
}

// Symbol: ?GetMenuElements@CMFCRibbonMainPanel@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuElements_CMFCRibbonMainPanel__IEBAHXZ(void* pThis) {
    // Retail 0x110500.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    return int(panel->m_arElements.GetSize())-panel->m_nBottomElementsNum-(panel->m_pElemOnRight?1:0);
}

// Symbol: ?GetPreferedMenuLocation@CMFCRibbonMainPanel@@MEAAHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetPreferedMenuLocation_CMFCRibbonMainPanel__MEAAHAEAVCRect___Z(void* pThis, CRect& rect) {
    // Retail 0x110630.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    if(!panel->m_pElemOnRight) return FALSE;
    rect=panel->m_pElemOnRight->m_rect;rect.InflateRect(-1,-1);
    int shadow=0;
    if(impl__m_bMenuShadows_CMFCMenuBar__1HA&&!impl__m_bCustomizeMode_CMFCToolBar__1HA) {
        MainPanelGlobalData();
        if(openmfc::ribbon::Field<int>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,0x288)>8)
            shadow=CMFCVisualManager::GetInstance()->m_nMenuShadowDepth;
    }
    rect.right-=shadow+3;rect.bottom-=shadow+3;
    return TRUE;
}

// Symbol: ?MouseButtonDown@CMFCRibbonMainPanel@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" void* MS_ABI impl__MouseButtonDown_CMFCRibbonMainPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(void* pThis, CPoint point) {
    // Retail 0x110b20.
    using namespace openmfc::ribbon;
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    long long packed;static_assert(sizeof(packed)==sizeof(point));std::memcpy(&packed,&point,sizeof(point));
    auto* result=impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(panel,packed);
    if(panel->m_pMainButton) {
        auto* button=panel->m_pMainButton;CRect rect=button->m_rect;
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(button->m_pRibbonBar,reinterpret_cast<RECT*>(&rect));
        auto* wnd=Call<CWnd*>(panel,0x158);
        impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(wnd,reinterpret_cast<RECT*>(&rect));
        if(::PtInRect(reinterpret_cast<RECT*>(&rect),point)) {Call<void>(button,0x340);return nullptr;}
    }
    return result;
}

// Symbol: ?OnDrawMenuBorder@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonMainPanel__MEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar___Z(void* pThis, void* pDC, void* pBar) {
    // Retail 0x1109f0.
    auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(static_cast<CWnd*>(pBar)->m_hWnd));
    impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(pThis,pDC,parent);
}

// Symbol: ?RecalcWidths@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@H@Z
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonMainPanel__MEAAXPEAVCDC__H_Z(void* pThis, void* pDC, int) {
    // Retail 0x10fc20: measure by repositioning into an effectively unbounded rect.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    panel->m_arWidths.RemoveAll();panel->m_nCurrWidthIndex=0;panel->m_bIsCalcWidth=TRUE;
    CRect rect(0,0,32767,32767);
    using Repos=void (*)(void*,CDC*,const CRect&);
    openmfc::ribbon::Slot<Repos>(panel,0x1e8)(panel,static_cast<CDC*>(pDC),rect);
    panel->m_arWidths.Add(panel->m_nFullWidth);panel->m_bIsCalcWidth=FALSE;
}

// Symbol: ?Reposition@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__Reposition_CMFCRibbonMainPanel__MEAAXPEAVCDC__AEBVCRect___Z(void* pThis, void* pDC, const CRect& rect) {
    // Retail 0x10fce0.
    using namespace openmfc::ribbon;
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);auto* dc=static_cast<CDC*>(pDC);
    const int menuCount=int(panel->m_arElements.GetSize())-panel->m_nBottomElementsNum-(panel->m_pElemOnRight?1:0);
    int y=panel->m_nTopMargin,maxWidth=0;
    panel->m_rectMenuElements=rect;
    panel->m_rectMenuElements.InflateRect(-panel->m_nXMargin,-panel->m_nYMargin);
    panel->m_rectMenuElements.top+=panel->m_nTopMargin;
    const int imageWidth=panel->m_pParent?panel->m_pParent->m_LargeImages.GetImageSize().cx:0;
    for(int i=0;i<menuCount;++i) {
        auto* element=panel->m_arElements[i];
        Call<void>(element,0x310,dc);Call<void>(element,0x188,TRUE);
        CSize size=ElementSize(element,dc);
        if(size.cx==0&&size.cy==0) element->m_rect.SetRectEmpty();
        else {
            int x=rect.left+panel->m_nXMargin,top=rect.top+panel->m_nYMargin+y;
            element->m_rect=CRect(x,top,x+size.cx,top+size.cy);
            if(maxWidth<size.cx) maxWidth=size.cx;
            y+=size.cy;
        }
    }
    maxWidth+=2*panel->m_nXMargin;
    panel->m_rectMenuElements.right=panel->m_rectMenuElements.left+maxWidth;
    panel->m_rectMenuElements.bottom=panel->m_nYMargin+y;
    panel->m_rectMenuElements.InflateRect(1,1);
    panel->m_nFullWidth=maxWidth+2*panel->m_nXMargin;
    for(int i=0;i<menuCount;++i) {
        auto* element=panel->m_arElements[i];
        if(!element->m_rect.IsRectEmpty()) {
            element->m_rect.right=element->m_rect.left+maxWidth;
            if(imageWidth>0&&impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(element,impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ()))
                element->m_rect.left+=imageWidth+4;
        }
    }
    if(auto* right=panel->m_pElemOnRight) {
        const BOOL recent=impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(right,impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ());
        if(recent&&Field<INT_PTR>(right,0x190)==0) impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(right);
        Call<void>(right,0x230,FALSE);Call<void>(right,0x310,dc);
        CSize size=ElementSize(right,dc);
        MainPanelGlobalData();
        auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
        const double scale=Field<int>(data,0x2c0)?Field<double>(data,0x2b8):1.0;
        int minimum=panel->m_nRightPaneWidth;
        if(scale!=1.0) {
            const double scaled=minimum*scale;
            minimum=std::isfinite(scaled)&&scaled>=INT_MIN&&scaled<double(INT_MAX)+1.0?static_cast<int>(scaled):INT_MIN;
        }
        if(size.cx<minimum) size.cx=minimum;
        if(panel->m_rectMenuElements.Height()<size.cy) panel->m_rectMenuElements.bottom=panel->m_rectMenuElements.top+size.cy;
        CRect bounds(panel->m_rectMenuElements.right,panel->m_rectMenuElements.top,
                     panel->m_rectMenuElements.right+size.cx,panel->m_rectMenuElements.bottom);
        if(!recent) bounds.InflateRect(0,-1);
        right->m_rect=bounds;panel->m_nFullWidth+=size.cx;
    }
    if(panel->m_nBottomElementsNum>0) {
        int x=panel->m_nFullWidth-panel->m_nXMargin+rect.left;
        y=panel->m_rectMenuElements.bottom+panel->m_nYMargin;
        int rowHeight=0;
        for(int i=0;i<panel->m_nBottomElementsNum;++i) {
            auto* element=panel->m_arElements[panel->m_arElements.GetSize()-i-1];
            Call<void>(element,0x310,dc);CSize size=ElementSize(element,dc);
            if(size.cx==0&&size.cy==0) element->m_rect.SetRectEmpty();
            else {
                size.cx+=3;
                if(x-size.cx<rect.left+panel->m_nXMargin) {
                    x=rect.left-panel->m_nXMargin+panel->m_nFullWidth;y+=rowHeight;rowHeight=0;
                }
                element->m_rect=CRect(x-size.cx,y,x,y+size.cy);
                x=element->m_rect.left-4;
                if(rowHeight<size.cy) rowHeight=size.cy;
            }
        }
        y+=rowHeight;
    }
    for(auto* element:Array(panel->m_arElements)) Call<void>(element,0x258,dc);
    panel->m_rect=rect;
    panel->m_rect.bottom=panel->m_rect.top+panel->m_nYMargin+y;
    panel->m_rect.right=panel->m_rect.left+panel->m_nXMargin+panel->m_nFullWidth;
}
