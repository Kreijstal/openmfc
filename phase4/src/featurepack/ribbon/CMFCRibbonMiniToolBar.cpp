extern "C" void* impl___0CMFCRibbonPanelMenu__IEAA_XZ(void*);
extern "C" void impl___1CMFCRibbonPanelMenu__UEAA_XZ(void*);
// CMFCRibbonMiniToolBar — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"

#include <cstddef>
#include <cstdint>



extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd*,unsigned long,unsigned long,unsigned int);
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* pCreateStruct);
extern "C" void* impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA;

extern "C" void OpenMfcRibbonResetContextMenuCloseGuard();

extern "C" void MS_ABI impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(void*, unsigned __int64);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar*,UINT,int,int);
extern "C" void MS_ABI impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(void*,CMFCRibbonBar*,const void*,int);
extern "C" int MS_ABI impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(void*);
extern "C" int impl__m_nMinWidth_CMFCPopupMenu__1HA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
namespace {
// Retail CMFCPopupMenu tail (layout.py CMFCPopupMenu).
struct MiniPopupTail { unsigned char prefix[0x19c0]; HWND related; };
static_assert(offsetof(MiniPopupTail,related)==0x19c0);
}

// Symbol: ??0CMFCRibbonMiniToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonMiniToolBar__QEAA_XZ(void* pThis) {
    // Retail mfc140u RVA 0x110eb0.
    impl___0CMFCRibbonPanelMenu__IEAA_XZ(pThis);
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonMiniToolBar;
    if(auto* previous=static_cast<CWnd*>(impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA)) {
        ::SendMessageW(previous->m_hWnd,WM_CLOSE,0,0);
        impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA=nullptr;
    }
    auto* bar=static_cast<CMFCRibbonMiniToolBar*>(pThis);
    bar->m_bContextMenuMode=FALSE;bar->m_nTransparency=0;bar->m_bWasHovered=bar->m_bWasDroppedDown=FALSE;
    bar->m_wndRibbonBar.m_bIsFloaty=TRUE;
    openmfc::ribbon::Field<BOOL>(bar,0x16a0)=TRUE;
    return pThis;
}
// Symbol: ??1CMFCRibbonMiniToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonMiniToolBar__UEAA_XZ(void* pThis) {
    // Retail mfc140u RVA 0x110f80.
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonMiniToolBar;
    impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA=nullptr;
    if(static_cast<CMFCRibbonMiniToolBar*>(pThis)->m_bContextMenuMode)
        OpenMfcRibbonResetContextMenuCloseGuard();
    impl___1CMFCRibbonPanelMenu__UEAA_XZ(pThis);
}

// Symbol: ?CreateObject@CMFCRibbonMiniToolBar@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonMiniToolBar__SAPEAVCObject__XZ() {
    // Retail 0x110e60.
    void* memory=::operator new(sizeof(CMFCRibbonMiniToolBar));
    try { return impl___0CMFCRibbonMiniToolBar__QEAA_XZ(memory); } catch(...) { ::operator delete(memory);throw; }
}

// Retail RVA 0x111410 (mfc140u): when context-menu mode is off, tests extended-style
// bit 22 and clears the DWORD at +0x1810 if set; it then always calls the base OnCreate.
// A base failure of -1 is returned unchanged. On success it starts timer 0xec06 at
// 100 ms on the HWND at +0x40 only outside context-menu mode, then returns 0. The
// existing base thunk models the helper-failure path but not popup-bar construction.
// The corresponding mfc140 ANSI body at RVA 0x1121a0 calls through IAT slot
// 0x1802c5330, resolved by iat.py to USER32!SetTimer; the mfc140u body uses the
// corresponding slot 0x1802c7308. Call ::SetTimer.
// Symbol: ?OnCreate@CMFCRibbonMiniToolBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCRibbonMiniToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* pCreateStruct) {
    auto* layout = static_cast<CMFCRibbonMiniToolBar*>(pThis);
    if (layout->m_bContextMenuMode == 0 &&
        (impl__GetExStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(pThis)) & (1UL << 22)) != 0) {
        *reinterpret_cast<int32_t*>(static_cast<unsigned char*>(pThis) + 0x1810) = 0;
    }

    const int baseResult = impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(
        pThis, pCreateStruct);
    if (baseResult == -1) return -1;

    if (layout->m_bContextMenuMode == 0) {
        ::SetTimer(layout->m_hWnd, 0xec06, 100, nullptr);
    }
    return 0;
}

// Retail mfc140u RVA 0x111380.
// Symbol: ?OnTimer@CMFCRibbonMiniToolBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonMiniToolBar__IEAAX_K_Z(void* pThis, unsigned __int64 id) {
    impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(pThis,id);
    if(id!=0xec06) return;
    auto* bar=static_cast<CMFCRibbonMiniToolBar*>(pThis);
    if(bar->m_bContextMenuMode) ::KillTimer(bar->m_hWnd,id);
    else if(bar->m_wndRibbonBar.m_pPanel && impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(bar->m_wndRibbonBar.m_pPanel)) bar->m_bWasDroppedDown=TRUE;
    else if(impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(bar)) ::SetLayeredWindowAttributes(bar->m_hWnd,0,bar->m_nTransparency,LWA_ALPHA);
}

// Retail mfc140u RVA 0x110fc0.
// Symbol: ?SetCommands@CMFCRibbonMiniToolBar@@QEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonMiniToolBar__QEAAXPEAVCMFCRibbonBar__AEBV__CList_II___Z(void* pThis,void* pRibbonBar,const void* commands) {
    auto* ribbon=static_cast<CMFCRibbonBar*>(pRibbonBar);
    auto& list=*static_cast<const CList<UINT,UINT>*>(commands);
    openmfc::ribbon::ElementArray elements;
    for(auto pos=list.GetHeadPosition();pos.pNode;) {
        UINT id=list.GetNext(pos);
        if(id) if(auto* e=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(ribbon,id,FALSE,FALSE)) elements.Add(e);
    }
    impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(&static_cast<CMFCRibbonMiniToolBar*>(pThis)->m_wndRibbonBar,ribbon,&elements,TRUE);
}

// Retail mfc140u RVA 0x111090.
// Symbol: ?Show@CMFCRibbonMiniToolBar@@QEAAHHH@Z
extern "C" int MS_ABI impl__Show_CMFCRibbonMiniToolBar__QEAAHHH_Z(void* pThis,int x,int y) {
    auto* bar=static_cast<CMFCRibbonMiniToolBar*>(pThis);
    CSize size; openmfc::ribbon::Call<CSize*>(&bar->m_wndRibbonBar,0x558,&size,FALSE);
    if(!openmfc::ribbon::Call<int>(bar,0x430,bar->m_wndRibbonBar.m_pRibbonBar,x,y-size.cy-::GetSystemMetrics(SM_CYCURSOR)/2,static_cast<HMENU>(nullptr),FALSE,FALSE)) return FALSE; // RVA 0x1110c4
    impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA=bar;
    impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(bar,0,WS_EX_LAYERED,0);
    impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(bar);
    ::SetLayeredWindowAttributes(bar->m_hWnd,0,bar->m_nTransparency,LWA_ALPHA);
    return TRUE;
}

// Retail mfc140u RVA 0x111170.
// Symbol: ?ShowWithContextMenu@CMFCRibbonMiniToolBar@@QEAAHHHIPEAVCWnd@@@Z
extern "C" int MS_ABI impl__ShowWithContextMenu_CMFCRibbonMiniToolBar__QEAAHHHIPEAVCWnd___Z(void* pThis,int x,int y,UINT resource,void* owner) {
    auto* manager=openmfc::detail::g_pContextMenuManager;
    if(!manager) return FALSE;
    if(x==-1 || y==-1) return openmfc::ribbon::Call<int>(manager,0x30,resource,x,y,owner,FALSE,FALSE);
    auto* bar=static_cast<CMFCRibbonMiniToolBar*>(pThis);
    CSize size; openmfc::ribbon::Call<CSize*>(&bar->m_wndRibbonBar,0x558,&size,FALSE);
    if(!openmfc::ribbon::Call<int>(bar,0x430,bar->m_wndRibbonBar.m_pRibbonBar,x,y-size.cy-15,static_cast<HMENU>(nullptr),FALSE,FALSE)) return FALSE;
    impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA=bar;
    bar->m_bContextMenuMode=TRUE; manager->m_bDontCloseActiveMenu=TRUE;
    impl__m_nMinWidth_CMFCPopupMenu__1HA=size.cx;
    openmfc::ribbon::Call<int>(manager,0x30,resource,x,y,owner,FALSE,FALSE);
    auto* popup=static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
    impl__m_nMinWidth_CMFCPopupMenu__1HA=0;
    if(popup) {
        reinterpret_cast<MiniPopupTail*>(popup)->related=bar->m_hWnd;
        RECT rect{}; ::GetWindowRect(popup->m_hWnd,&rect);
        if(rect.top<y) {
            int bottom=::GetSystemMetrics(SM_CYMAXIMIZED)-::GetSystemMetrics(SM_CYSCREEN);
            bottom+=::GetSystemMetrics(SM_CYMAXIMIZED);
            int top=rect.bottom+size.cy+15<bottom ? rect.bottom+15 : rect.top-size.cy-15;
            ::SetWindowPos(bar->m_hWnd,nullptr,rect.left,top,-1,-1,SWP_NOACTIVATE|SWP_NOSIZE|SWP_NOZORDER);
        }
    }
    return TRUE;
}

// Retail mfc140u RVA 0x111480.
// Symbol: ?UpdateTransparency@CMFCRibbonMiniToolBar@@IEAAHXZ
extern "C" int MS_ABI impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(void* pThis) {
    auto* bar=static_cast<CMFCRibbonMiniToolBar*>(pThis);
    RECT rect{}; POINT point{}; ::GetWindowRect(bar->m_hWnd,&rect); ::GetCursorPos(&point);
    auto* panel=bar->m_wndRibbonBar.m_pPanel;
    BYTE alpha=255;
    if(!impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel) && !panel->m_pHighlighted && !impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) {
        if(::PtInRect(&rect,point)) { bar->m_bWasHovered=TRUE; bar->m_bWasDroppedDown=FALSE; }
        else if(!bar->m_bWasDroppedDown) {
            int dx=point.x<rect.left?rect.left-point.x:point.x>rect.right?point.x-rect.right:0;
            int dy=point.y<rect.top?rect.top-point.y:point.y>rect.bottom?point.y-rect.bottom:0;
            int distance=(std::max)(dx,dy), fade=bar->m_bWasHovered?66:22, close=bar->m_bWasHovered?176:44;
            if(distance>close) { ::PostMessageW(bar->m_hWnd,WM_CLOSE,0,0); return FALSE; }
            alpha=distance>=fade?0:static_cast<BYTE>(static_cast<int>((float(fade)-float(distance))/float(fade)*255.0f));
        }
    } else if(bar->m_bWasDroppedDown && ::PtInRect(&rect,point)) bar->m_bWasDroppedDown=FALSE;
    if(alpha==bar->m_nTransparency) return FALSE;
    bar->m_nTransparency=alpha; return TRUE;
}

