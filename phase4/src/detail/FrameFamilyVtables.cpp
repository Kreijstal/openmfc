// Retail x64 primary vftables. Generated with vtgen.py; inline slots below
// are transcribed from the retail headers and the cited mfc140u RVA.
#include <windows.h>
#include <new>
#include <cstdint>
#include <cstring>
#ifndef MS_ABI
#define MS_ABI
#endif
extern "C" void impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z();
extern "C" void impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z();
extern "C" void impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" void impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z();
extern "C" void impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ();
extern "C" void impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z();
extern "C" SIZE openmfc_FrameVisualButtonExtraBorder();
extern "C" void impl__GetAvailableExpandSize_CPane__UEBAHXZ();
extern "C" int impl__m_bHighlightDisabledItems_CMFCMenuBar__1HA;
extern "C" int impl__m_bHideInAutoHideMode_CDockablePane__2HA;
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" unsigned char impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A[];
extern "C" unsigned char impl__m_sizeButton_CMFCToolBar__1VCSize__A[];
extern "C" unsigned char impl__m_sizeCurButton_CMFCToolBar__1VCSize__A[];
extern "C" unsigned char impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A[];
extern "C" void* openmfc_FrameFamily_VisualManager();
namespace {
template<class T> T& field(void* p, std::size_t offset) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + offset); }
template<class R, class... A> R call(void* p, std::size_t byteSlot, A... args) {
    return reinterpret_cast<R(MS_ABI*)(void*, A...)>((*static_cast<void***>(p))[byteSlot / 8])(p, args...);
}
SIZE ButtonSize(void* p) {
    SIZE result;
    if (field<int>(p, 0x10b8)) result = field<SIZE>(p, field<int>(p, 0x10bc) ? 0x1168 : 0x1158);
    else result = field<SIZE>(field<int>(p, 0x10bc) ? impl__m_sizeCurButton_CMFCToolBar__1VCSize__A : impl__m_sizeButton_CMFCToolBar__1VCSize__A, 0);
    if (call<int>(p, 0x6c8)) {
        SIZE extra = openmfc_FrameVisualButtonExtraBorder();
        result.cx += extra.cx; result.cy += extra.cy;
    }
    return result;
}
// Retail RVA 0x27d0.
static void MS_ABI in_27d0() {  }
// Retail RVA 0x3a60.
static int MS_ABI in_3a60() { return 1; }
// Retail RVA 0x71e0.
static int MS_ABI in_71e0() { return 0; }
// Retail RVA 0x88a0.
static int MS_ABI in_88a0() { return -1; }
// Retail RVA 0x1c9830.
static int MS_ABI in_1c9830() { return 5000; }
// Retail RVA 0x23970.
static int MS_ABI in_23970(void* p) { return field<int>(p, 0x5c); }
// Retail RVA 0x29340.
static int MS_ABI in_29340(void* p) { return field<int>(p, 0x168); }
// Retail RVA 0x87b10.
static int MS_ABI in_87b10(void* p) { return field<int>(p, 0x208); }
// Retail RVA 0x23a50.
static int MS_ABI in_23a50(void* p) { return field<int>(p, 0x10d8); }
// Retail RVA 0x8750.
static unsigned long MS_ABI in_8750(void* p) { return field<unsigned long>(p, 0x100); }
// Retail RVA 0x8760.
static void* MS_ABI in_8760(void* p) { return field<void*>(p, 0x128); }
// Retail RVA 0x8770.
static int MS_ABI in_8770(void* p) { return field<int>(p, 0xec); }
// Retail RVA 0x8780.
static int MS_ABI in_8780(void* p) { return field<int>(p, 0xf0); }
// Retail RVA 0x87c0.
static unsigned long MS_ABI in_87c0(void* p) { return field<unsigned long>(p, 0x104); }
// Retail RVA 0x87d0.
static unsigned long MS_ABI in_87d0(void* p) { return field<unsigned long>(p, 0x108); }
// Retail RVA 0x8880.
static int MS_ABI in_8880(void* p) { return field<int>(p, 0x214); }
// Retail RVA 0x88d0.
static int MS_ABI in_88d0(void* p) { return field<int>(p, 0x218); }
// Retail RVA 0x23a40.
static int MS_ABI in_23a40(void* p) { return field<int>(p, 0x10d0); }
// Retail RVA 0x12e30.
static int MS_ABI in_12e30(void* p) { return field<int>(p, 0x438); }
// Retail RVA 0x12e40.
static int MS_ABI in_12e40(void* p) { return field<int>(p, 0x420); }
// Retail RVA 0x12ec0.
static unsigned int MS_ABI in_12ec0(void* p) { return field<unsigned int>(p, 0x474); }
// Retail RVA 0x23a70.
static int MS_ABI in_23a70(void* p) { return field<int>(p, 0x10ec); }
// Retail RVA 0x8790.
static void MS_ABI in_8790(void* p, unsigned int v) { field<unsigned int>(p, 0xf0) = v; }
// Retail RVA 0x8830.
static void MS_ABI in_8830(void* p, unsigned int v) { field<unsigned int>(p, 0x104) = v; }
// Retail RVA 0x8840.
static void MS_ABI in_8840(void* p, unsigned int v) { field<unsigned int>(p, 0x108) = v; }
// Retail RVA 0x88c0.
static void MS_ABI in_88c0(void* p, unsigned int v) { field<unsigned int>(p, 0x218) = v; }
// Retail RVA 0x8850.
static void MS_ABI in_8850(void* p, unsigned int v) { field<unsigned int>(p, 0x100) = v; }
// Retail RVA 0x237e0.
static void MS_ABI in_237e0(void* p, unsigned int v) { field<unsigned int>(p, 0x28) = v; }
// Retail RVA 0x87f0.
static int MS_ABI in_87f0(void* p) { return field<int>(p, 0x108) & 4; }
// Retail RVA 0x8800.
static int MS_ABI in_8800(void* p) { return field<int>(p, 0x108) & 2; }
// Retail RVA 0x87e0.
static int MS_ABI in_87e0(void* p) { return field<int>(p, 0x108) & 8; }
// Retail RVA 0x1c9890.
static int MS_ABI in_1c9890(void* p) { return field<int>(p, 0x14c) & 1; }
// Retail RVA 0x1c9880.
static int MS_ABI in_1c9880(void* p) { return field<int>(p, 0x14c) & 2; }
// Retail RVA 0x1c9870.
static int MS_ABI in_1c9870(void* p) { return field<int>(p, 0x14c) & 4; }
// Retail RVA 0x1c9860.
static int MS_ABI in_1c9860(void* p) { return field<int>(p, 0x14c) & 8; }
// Retail RVA 0x1c9850.
static int MS_ABI in_1c9850(void* p) { return field<int>(p, 0x14c) & 16; }
// Retail RVA 0x1c9840.
static int MS_ABI in_1c9840(void* p) { return field<int>(p, 0x14c) & 32; }
// Retail RVA 0x23a60.
static int MS_ABI in_23a60(void* p) { return field<int>(p, 0x10c4) == 0; }
// Retail RVA 0x88b0.
static int MS_ABI in_88b0(void* p) { return field<int>(p, 0x218) == 0; }
// Retail RVA 0x3780.
static void MS_ABI in_3780(void* p) { ::EnableWindow(field<HWND>(p, 0x40), FALSE); }
// Retail RVA 0x3790.
static void MS_ABI in_3790(void* p) { ::EnableWindow(field<HWND>(p, 0x40), TRUE); }
// Retail RVA 0x237d0.
static void* MS_ABI in_237d0(void* p, void* ret) { std::memcpy(ret, static_cast<unsigned char*>(p) + 0x68, 16); return ret; }
// Retail RVA 0x237f0.
static void MS_ABI in_237f0(void* p, int enable) { if (call<HWND>(p, 0x80)) ::EnableWindow(call<HWND>(p, 0x80), enable); }
// Retail RVA 0x23840.
static int MS_ABI in_23840(void* p) { if (!call<HWND>(p, 0x80)) return FALSE; auto* w = reinterpret_cast<void*(*)(HWND)>(&impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z)(call<HWND>(p, 0x80)); return w && (GetWindowLongW(field<HWND>(w, 0x40), GWL_STYLE) & WS_VISIBLE) ? TRUE : FALSE; }
// Retail RVA 0x238a0.
static int MS_ABI in_238a0(void* p, HWND w) { if (!call<HWND>(p, 0x80)) return FALSE; return call<HWND>(p, 0x80) == w || ::IsChild(call<HWND>(p, 0x80), w) ? TRUE : FALSE; }
// Retail RVA 0x23920.
static int MS_ABI in_23920(void* p) { HWND w = call<HWND>(p, 0x80); return w && (w == ::GetFocus() || ::IsChild(w, ::GetFocus())) ? TRUE : FALSE; }
// Retail RVA 0x8700.
static int MS_ABI in_8700(void* p) { return call<int>(p, 0x2e0) == 0; }
// Retail RVA 0x8730.
static int MS_ABI in_8730(void* p) { return call<int>(p, 0x3a8); }
// Retail RVA 0x8860.
static int MS_ABI in_8860(void* p) { return call<unsigned long>(p, 0x338) & 0xa000; }
// Retail RVA 0x8900.
static int MS_ABI in_8900(void* p, void* target) { auto enabled = call<unsigned long>(p, 0x340); return (enabled & call<unsigned long>(target, 0x338)) != 0; }
// Retail RVA 0x87a0.
static HICON MS_ABI in_87a0(void* p, int big) { return reinterpret_cast<HICON>(::SendMessageW(field<HWND>(p, 0x40), WM_GETICON, big, 0)); }
// Retail RVA 0x8810.
static void MS_ABI in_8810(void* p, unsigned long alignment) { field<unsigned long>(p, 0x104) = (field<unsigned long>(p, 0x104) & ~0xf000UL) | alignment; }
// Retail RVA 0x1c740.
static void MS_ABI in_1c740(void* p, SIZE* size) { bool floating = call<int>(p, 0x2d8) != 0; size->cx = floating ? 40 : 16; size->cy = floating ? 16 : 40; }
// Retail RVA 0x88f0.
static void* MS_ABI in_88f0(void* p, int* done) { *done = FALSE; return p; }
// Retail RVA 0x88e0.
static void* MS_ABI in_88e0(void*, void* ret) { *static_cast<std::uint64_t*>(ret) = 0; return ret; }
// Retail RVA 0x8890.
static void MS_ABI in_8890(void* p, void* size) { std::memcpy(size, static_cast<unsigned char*>(p) + 0x200, 8); }
// Retail RVA 0x12dc0.
static int MS_ABI in_12dc0(void* p, void* pane) { return pane && reinterpret_cast<int(*)(void*, void*)>(&impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z)(pane, reinterpret_cast<void*(*)()>(&impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ)()) && (call<int>(p, 0x2e0) || call<int>(p, 0x360)); }
// Retail RVA 0x3fdd0.
static void MS_ABI in_3fdd0(void*, RECT* top, RECT* bottom) { ::SetRectEmpty(top); ::SetRectEmpty(bottom); }
// Retail RVA 0x12e50.
static void MS_ABI in_12e50(void* p) { call<void>(p, 0x608, p, 0, static_cast<void*>(nullptr)); }
// Retail RVA 0x12e80.
static int MS_ABI in_12e80(void* p) { return call<int>(p, 0x630, static_cast<void*>(nullptr), static_cast<void*>(nullptr), 3); }
// Retail RVA 0x34cf0.
static void* MS_ABI in_34cf0(void* p) { return static_cast<unsigned char*>(p) + 0x230; }
// Retail RVA 0x27f30.
static int MS_ABI in_27f30(void* p) { void* bar = call<void*>(p, 0x3a0); return bar ? field<int>(bar, 0x1384) : FALSE; }
// Retail RVA 0x27f60.
static int MS_ABI in_27f60(void* p) { return field<int>(p, 0x169c) != 0 && field<int>(p, 0x16cc) == 0; }
// Retail RVA 0x66ea0.
static int MS_ABI in_66ea0(void* p, void* popup, unsigned int id) { reinterpret_cast<void(*)(void*, void*, unsigned int)>(&impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z)(static_cast<unsigned char*>(p) + 0x1f0, popup, id); return TRUE; }
// Retail RVA 0x87b20.
static int MS_ABI in_87b20(void* p, void* popup, unsigned int id) { reinterpret_cast<void(*)(void*, void*, unsigned int)>(&impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z)(static_cast<unsigned char*>(p) + 0x590, popup, id); return TRUE; }
// Retail RVA 0x23a80.
static SIZE* MS_ABI in_23a80(void* p, SIZE* size) { void* bar = field<void*>(p, 0x1358); if (bar && field<int>(bar, 0x10b8)) *size = field<SIZE>(bar, 0x1160); else reinterpret_cast<void(*)(SIZE*)>(&impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ)(size); return size; }
// Retail RVA 0x23ac0.
static int MS_ABI in_23ac0() { return impl__m_bHighlightDisabledItems_CMFCMenuBar__1HA; }
// Retail RVA 0x12eb0.
static int MS_ABI in_12eb0() { return impl__m_bHideInAutoHideMode_CDockablePane__2HA; }
// Retail RVA 0x23760.
static int MS_ABI in_23760(void* p) { unsigned int id = field<unsigned int>(p, 0x24); if (id - 0xe110 <= 15 || id - 0xf000 <= 0x1ef || static_cast<int>(id) >= 0xff00 || id - 0xe210 <= 15) return FALSE; if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA && field<unsigned int>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA, 0x40) == id) return FALSE; auto* node = field<void*>(impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A, 8); for (; node; node = field<void*>(node, 0)) if (field<unsigned int>(node, 0x10) == id) return FALSE; return TRUE; }
// Retail RVA 0x5cbd0.
static void* MS_ABI in_5cbd0(void* p) { HWND owner = field<HWND>(p, 0xa0); if (!owner) owner = ::GetParent(field<HWND>(p, 0x40)); void* target = reinterpret_cast<void*(*)(HWND)>(&impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z)(owner); if (target && (!field<int>(p, 0x10f4) || call<int>(target, 0x2b0))) return target; return reinterpret_cast<void*(*)(void*)>(&impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z)(p); }
// Retail RVA 0x8a940.
static int MS_ABI in_8a940(void* p) { return field<int>(p, 0x218) ? 0xffff : reinterpret_cast<int(*)(void*)>(&impl__GetAvailableExpandSize_CPane__UEBAHXZ)(p); }
// Retail RVA 0x23980.
static int MS_ABI in_23980(void* p) { if (field<int>(p, 0x10ec)) { int menu = field<int>(impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A, 0); return menu > 0 ? menu : field<int>(impl__m_sizeButton_CMFCToolBar__1VCSize__A, 0); } return ButtonSize(p).cx; }
// Retail RVA 0x8a900.
static int MS_ABI in_8a900(void* p) { if (field<int>(p, 0x1398)) return ButtonSize(p).cx; int menu = field<int>(impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A, 0); return (menu > 0 ? menu : field<int>(impl__m_sizeButton_CMFCToolBar__1VCSize__A, 0)) - 2; }
}

// Retail vftable of CFrameWndEx: mfc140u RVA 0x2e9708, 129 slots.
extern "C" void impl__ActivateFrame_CFrameWnd__UEAAXH_Z();
extern "C" void impl__AdjustClientArea_CFrameWndEx__MEAAXXZ();
extern "C" void impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z();
extern "C" void impl__BeginModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DelayUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EndModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__ExitHelpMode_CFrameWnd__UEAAXXZ();
extern "C" void impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ();
extern "C" void impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenuBarState_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ();
extern "C" void impl__GetMessageMap_CFrameWndEx__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CFrameWndEx__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CFrameWndEx__MEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CFrameWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__LoadFrame_CFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z();
extern "C" void impl__NegotiateBorderSpace_CFrameWndEx__UEAAHIPEAUtagRECT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnClosePopupMenu_CFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z();
extern "C" void impl__OnCmdMsg_CFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CFrameWndEx__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDrawMenuImage_CFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnHideMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnMoveMiniFrame_CFrameWndEx__UEAAHPEAVCWnd___Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnSetPreviewMode_CFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z();
extern "C" void impl__OnShowMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnShowPanes_CFrameWndEx__UEAAHH_Z();
extern "C" void impl__OnShowPopupMenu_CFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z();
extern "C" void impl__OnUpdateFrameTitle_CFrameWndEx__UEAAXH_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CFrameWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CFrameWndEx__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RecalcLayout_CFrameWndEx__UEAAXH_Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenuBarState_CFrameWnd__UEAAHK_Z();
extern "C" void impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z();
extern "C" void impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CFrameWndEx__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CFrameWndEx__MEAA_XZ(void*);
static void* MS_ABI CFrameWndEx_DeletingDtor(void* p, unsigned int flags) { impl___1CFrameWndEx__MEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CFrameWndEx[129] = {
    (void*)&impl__GetRuntimeClass_CFrameWndEx__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x66f00
    (void*)&CFrameWndEx_DeletingDtor,   // 1 +0x8 CFrameWndEx::~CFrameWndEx() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x68830
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CFrameWndEx__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x67010
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x67820
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x2a1060
    (void*)&impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x2a10a0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CFrameWndEx__UEAAX_KI_Z,   // 33 +0x108 0x67890
    (void*)&impl__HtmlHelpW_CFrameWndEx__MEAAX_KI_Z,   // 34 +0x110 0x67870
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CFrameWndEx__MEAAH_K_J_Z,   // 63 +0x1f8 0x67690
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&impl__BeginModalState_CFrameWnd__UEAAXXZ,   // 67 +0x218 0x29d3d0
    (void*)&impl__EndModalState_CFrameWnd__UEAAXXZ,   // 68 +0x220 0x29d560
    (void*)&impl__PreTranslateMessage_CFrameWndEx__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x67100
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CFrameWnd__MEAAXXZ,   // 74 +0x250 0x20f410
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CFrameWnd__UEBAHXZ,   // 86 +0x2b0 0x3a60
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z,   // 91 +0x2d8 0x29d920
    (void*)&impl__LoadFrame_CFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z,   // 92 +0x2e0 0x67730
    (void*)&impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ,   // 93 +0x2e8 0x29ede0
    (void*)&impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ,   // 94 +0x2f0 0x10130
    (void*)&impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x1e2460
    (void*)&impl__RecalcLayout_CFrameWndEx__UEAAXH_Z,   // 96 +0x300 0x68180
    (void*)&impl__ActivateFrame_CFrameWnd__UEAAXH_Z,   // 97 +0x308 0x2a0dc0
    (void*)&in_29340,   // 98 +0x310 inline RVA 0x29340 UINT CFrameWnd::GetTrackingID()
    (void*)&impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z,   // 99 +0x318 0x2a0f00
    (void*)&impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ,   // 100 +0x320 0x2a0f60
    (void*)&impl__SetMenuBarState_CFrameWnd__UEAAHK_Z,   // 101 +0x328 0x2a0f70
    (void*)&impl__GetMenuBarState_CFrameWnd__UEBAKXZ,   // 102 +0x330 0x2a1000
    (void*)&impl__OnSetPreviewMode_CFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z,   // 103 +0x338 0x68430
    (void*)&impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ,   // 104 +0x340 0x29f590
    (void*)&impl__NegotiateBorderSpace_CFrameWndEx__UEAAHIPEAUtagRECT___Z,   // 105 +0x348 0x683d0
    (void*)&impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z,   // 106 +0x350 0x29db40
    (void*)&impl__OnUpdateFrameTitle_CFrameWndEx__UEAAXH_Z,   // 107 +0x358 0x68b90
    (void*)&impl__OnUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z,   // 108 +0x360 0x67ae0
    (void*)&impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ,   // 109 +0x368 0x29ce60
    (void*)&impl__DelayUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z,   // 110 +0x370 0x67a10
    (void*)&impl__ExitHelpMode_CFrameWnd__UEAAXXZ,   // 111 +0x378 0x29d140
    (void*)&impl__OnShowMenuBar_CFrameWnd__MEAAXXZ,   // 112 +0x380 0x27d0
    (void*)&impl__OnHideMenuBar_CFrameWnd__MEAAXXZ,   // 113 +0x388 0x27d0
    (void*)&impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z,   // 114 +0x390 0x67e50
    (void*)&impl__OnMoveMiniFrame_CFrameWndEx__UEAAHPEAVCWnd___Z,   // 115 +0x398 0x67ff0
    (void*)&impl__AdjustClientArea_CFrameWndEx__MEAAXXZ,   // 116 +0x3a0 0x67ed0
    (void*)&impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ,   // 117 +0x3a8 0x67a50
    (void*)&impl__OnShowPopupMenu_CFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z,   // 118 +0x3b0 0x687d0
    (void*)&in_66ea0,   // 119 +0x3b8 inline RVA 0x66ea0 BOOL CFrameWndEx::OnShowCustomizePane(CMFCPopupMenu *, UINT)
    (void*)&impl__OnClosePopupMenu_CFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z,   // 120 +0x3c0 0x675d0
    (void*)&impl__OnDrawMenuImage_CFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z,   // 121 +0x3c8 0x67670
    (void*)&in_71e0,   // 122 +0x3d0 inline RVA 0x71e0 BOOL CFrameWndEx::OnMenuButtonToolHitTest(CMFCToolBarButton *, TTTOOLINFOW *)
    (void*)&in_71e0,   // 123 +0x3d8 inline RVA 0x71e0 BOOL CFrameWndEx::GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &)
    (void*)&in_27d0,   // 124 +0x3e0 inline RVA 0x27d0 void CFrameWndEx::OnDrawMenuLogo(CDC *, CMFCPopupMenu *, const CRect &)
    (void*)&in_3a60,   // 125 +0x3e8 inline RVA 0x3a60 BOOL CFrameWndEx::OnTearOffMenu(CMFCPopupMenu *, CPane *)
    (void*)&impl__OnShowPanes_CFrameWndEx__UEAAHH_Z,   // 126 +0x3f0 0x68510
    (void*)&in_3a60,   // 127 +0x3f8 inline RVA 0x3a60 BOOL CFrameWndEx::OnCloseMiniFrame(CPaneFrameWnd *)
    (void*)&in_3a60,   // 128 +0x400 inline RVA 0x3a60 BOOL CFrameWndEx::OnCloseDockingPane(CDockablePane *)
};

// Retail vftable of CMDIFrameWndEx: mfc140u RVA 0x2ee9a8, 142 slots.
extern "C" void impl__ActivateFrame_CFrameWnd__UEAAXH_Z();
extern "C" void impl__AdjustClientArea_CMDIFrameWndEx__UEAAXXZ();
extern "C" void impl__AdjustDockingLayout_CMDIFrameWndEx__UEAAXPEAX_Z();
extern "C" void impl__BeginModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__ControlBarToTabbedDocument_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEAVCDockablePane___Z();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateClient_CMDIFrameWnd__UEAAHPEAUtagCREATESTRUCTW__PEAVCMenu___Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateDocumentWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateNewWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z();
extern "C" void impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CMDIFrameWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DelayUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EndModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__ExitHelpMode_CFrameWnd__UEAAXXZ();
extern "C" void impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ();
extern "C" void impl__GetActiveFrame_CMDIFrameWnd__UEAAPEAVCFrameWnd__XZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInPlaceActiveItem_CMDIFrameWndEx__MEAAPEAVCOleClientItem__XZ();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenuBarState_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ();
extern "C" void impl__GetMessageMap_CMDIFrameWndEx__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMDIFrameWndEx__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__GetWindowMenuPopup_CMDIFrameWndEx__MEAAPEAUHMENU____PEAU2__Z();
extern "C" void impl__HtmlHelpW_CMDIFrameWndEx__MEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CFrameWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__LoadFrame_CMDIFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z();
extern "C" void impl__LoadMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z();
extern "C" void impl__NegotiateBorderSpace_CMDIFrameWndEx__UEAAHIPEAUtagRECT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnClosePopupMenu_CMDIFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z();
extern "C" void impl__OnCmdMsg_CMDIFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CMDIFrameWndEx__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateClient_CMDIFrameWndEx__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDrawMenuImage_CMDIFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnHideMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnMoveMiniFrame_CMDIFrameWndEx__UEAAHPEAVCWnd___Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnSetMenu_CMDIFrameWndEx__MEAAHPEAUHMENU_____Z();
extern "C" void impl__OnSetPreviewMode_CMDIFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z();
extern "C" void impl__OnShowMDITabContextMenu_CMDIFrameWndEx__UEAAHVCPoint__KH_Z();
extern "C" void impl__OnShowMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnShowPanes_CMDIFrameWndEx__UEAAHH_Z();
extern "C" void impl__OnShowPopupMenu_CMDIFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateFrameMenu_CMDIFrameWndEx__UEAAXPEAUHMENU_____Z();
extern "C" void impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CFrameWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CMDIFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMDIFrameWndEx__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RecalcLayout_CMDIFrameWndEx__UEAAXH_Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SaveMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z();
extern "C" void impl__SetMenuBarState_CMDIFrameWnd__UEAAHK_Z();
extern "C" void impl__SetMenuBarVisibility_CMDIFrameWnd__UEAAXK_Z();
extern "C" void impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__TabbedDocumentToControlBar_CMDIFrameWndEx__UEAAHPEAVCMDIChildWndEx___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CMDIFrameWndEx__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMDIFrameWndEx__MEAA_XZ(void*);
static void* MS_ABI CMDIFrameWndEx_DeletingDtor(void* p, unsigned int flags) { impl___1CMDIFrameWndEx__MEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMDIFrameWndEx[142] = {
    (void*)&impl__GetRuntimeClass_CMDIFrameWndEx__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x87b80
    (void*)&CMDIFrameWndEx_DeletingDtor,   // 1 +0x8 CMDIFrameWndEx::~CMDIFrameWndEx() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CMDIFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x89ef0
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMDIFrameWndEx__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x87d50
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CMDIFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x885e0
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x2a1060
    (void*)&impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x2a10a0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CMDIFrameWndEx__UEAAX_KI_Z,   // 33 +0x108 0x88a30
    (void*)&impl__HtmlHelpW_CMDIFrameWndEx__MEAAX_KI_Z,   // 34 +0x110 0x88a10
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CMDIFrameWndEx__MEAAH_K_J_Z,   // 63 +0x1f8 0x883d0
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&impl__BeginModalState_CFrameWnd__UEAAXXZ,   // 67 +0x218 0x29d3d0
    (void*)&impl__EndModalState_CFrameWnd__UEAAXXZ,   // 68 +0x220 0x29d560
    (void*)&impl__PreTranslateMessage_CMDIFrameWndEx__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x87f90
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CMDIFrameWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x2a67f0
    (void*)&impl__PostNcDestroy_CFrameWnd__MEAAXXZ,   // 74 +0x250 0x20f410
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CFrameWnd__UEBAHXZ,   // 86 +0x2b0 0x3a60
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z,   // 91 +0x2d8 0x29d920
    (void*)&impl__LoadFrame_CMDIFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z,   // 92 +0x2e0 0x884a0
    (void*)&impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ,   // 93 +0x2e8 0x29ede0
    (void*)&impl__GetActiveFrame_CMDIFrameWnd__UEAAPEAVCFrameWnd__XZ,   // 94 +0x2f0 0x2a6990
    (void*)&impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x1e2460
    (void*)&impl__RecalcLayout_CMDIFrameWndEx__UEAAXH_Z,   // 96 +0x300 0x893a0
    (void*)&impl__ActivateFrame_CFrameWnd__UEAAXH_Z,   // 97 +0x308 0x2a0dc0
    (void*)&in_29340,   // 98 +0x310 inline RVA 0x29340 UINT CFrameWnd::GetTrackingID()
    (void*)&impl__SetMenuBarVisibility_CMDIFrameWnd__UEAAXK_Z,   // 99 +0x318 0x2a7f70
    (void*)&impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ,   // 100 +0x320 0x2a0f60
    (void*)&impl__SetMenuBarState_CMDIFrameWnd__UEAAHK_Z,   // 101 +0x328 0x2a7f90
    (void*)&impl__GetMenuBarState_CFrameWnd__UEBAKXZ,   // 102 +0x330 0x2a1000
    (void*)&impl__OnSetPreviewMode_CMDIFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z,   // 103 +0x338 0x88fc0
    (void*)&impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ,   // 104 +0x340 0x29f590
    (void*)&impl__NegotiateBorderSpace_CMDIFrameWndEx__UEAAHIPEAUtagRECT___Z,   // 105 +0x348 0x89650
    (void*)&impl__OnCreateClient_CMDIFrameWndEx__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z,   // 106 +0x350 0x87e50
    (void*)&impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z,   // 107 +0x358 0x2a7cb0
    (void*)&impl__OnUpdateFrameMenu_CMDIFrameWndEx__UEAAXPEAUHMENU_____Z,   // 108 +0x360 0x88d40
    (void*)&impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ,   // 109 +0x368 0x29ce60
    (void*)&impl__DelayUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z,   // 110 +0x370 0x2a6930
    (void*)&impl__ExitHelpMode_CFrameWnd__UEAAXXZ,   // 111 +0x378 0x29d140
    (void*)&impl__OnShowMenuBar_CFrameWnd__MEAAXXZ,   // 112 +0x380 0x27d0
    (void*)&impl__OnHideMenuBar_CFrameWnd__MEAAXXZ,   // 113 +0x388 0x27d0
    (void*)&impl__CreateClient_CMDIFrameWnd__UEAAHPEAUtagCREATESTRUCTW__PEAVCMenu___Z,   // 114 +0x390 0x2a6710
    (void*)&impl__GetWindowMenuPopup_CMDIFrameWndEx__MEAAPEAUHMENU____PEAU2__Z,   // 115 +0x398 0x88470
    (void*)&impl__AdjustDockingLayout_CMDIFrameWndEx__UEAAXPEAX_Z,   // 116 +0x3a0 0x89250
    (void*)&impl__OnMoveMiniFrame_CMDIFrameWndEx__UEAAHPEAVCWnd___Z,   // 117 +0x3a8 0x89360
    (void*)&impl__OnShowMDITabContextMenu_CMDIFrameWndEx__UEAAHVCPoint__KH_Z,   // 118 +0x3b0 0x8a5e0
    (void*)&impl__ControlBarToTabbedDocument_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEAVCDockablePane___Z,   // 119 +0x3b8 0x8a140
    (void*)&impl__TabbedDocumentToControlBar_CMDIFrameWndEx__UEAAHPEAVCMDIChildWndEx___Z,   // 120 +0x3c0 0x8a2b0
    (void*)&in_87b10,   // 121 +0x3c8 inline RVA 0x87b10 BOOL CMDIFrameWndEx::CanConvertControlBarToMDIChild()
    (void*)&impl__OnSetMenu_CMDIFrameWndEx__MEAAHPEAUHMENU_____Z,   // 122 +0x3d0 0x87d60
    (void*)&impl__OnShowPopupMenu_CMDIFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z,   // 123 +0x3d8 0x687d0
    (void*)&in_87b20,   // 124 +0x3e0 inline RVA 0x87b20 BOOL CMDIFrameWndEx::OnShowCustomizePane(CMFCPopupMenu *, UINT)
    (void*)&impl__OnClosePopupMenu_CMDIFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z,   // 125 +0x3e8 0x88900
    (void*)&impl__OnDrawMenuImage_CMDIFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z,   // 126 +0x3f0 0x889a0
    (void*)&in_71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMDIFrameWndEx::OnMenuButtonToolHitTest(CMFCToolBarButton *, TTTOOLINFOW *)
    (void*)&in_71e0,   // 128 +0x400 inline RVA 0x71e0 BOOL CMDIFrameWndEx::GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &)
    (void*)&in_71e0,   // 129 +0x408 inline RVA 0x71e0 BOOL CMDIFrameWndEx::OnEraseMDIClientBackground(CDC *)
    (void*)&in_27d0,   // 130 +0x410 inline RVA 0x27d0 void CMDIFrameWndEx::OnSizeMDIClient(const CRect &, const CRect &)
    (void*)&in_27d0,   // 131 +0x418 inline RVA 0x27d0 void CMDIFrameWndEx::OnDrawMenuLogo(CDC *, CMFCPopupMenu *, const CRect &)
    (void*)&in_3a60,   // 132 +0x420 inline RVA 0x3a60 BOOL CMDIFrameWndEx::OnTearOffMenu(CMFCPopupMenu *, CPane *)
    (void*)&impl__OnShowPanes_CMDIFrameWndEx__UEAAHH_Z,   // 133 +0x428 0x89090
    (void*)&impl__AdjustClientArea_CMDIFrameWndEx__UEAAXXZ,   // 134 +0x430 0x892d0
    (void*)&in_3a60,   // 135 +0x438 inline RVA 0x3a60 BOOL CMDIFrameWndEx::OnCloseMiniFrame(CPaneFrameWnd *)
    (void*)&in_3a60,   // 136 +0x440 inline RVA 0x3a60 BOOL CMDIFrameWndEx::OnCloseDockingPane(CDockablePane *)
    (void*)&impl__LoadMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z,   // 137 +0x448 0x89c40
    (void*)&impl__SaveMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z,   // 138 +0x450 0x89c60
    (void*)&impl__CreateDocumentWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z,   // 139 +0x458 0x71e0
    (void*)&impl__CreateNewWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z,   // 140 +0x460 0x89b70
    (void*)&impl__GetInPlaceActiveItem_CMDIFrameWndEx__MEAAPEAVCOleClientItem__XZ,   // 141 +0x468 0x67a50
};

// Retail vftable of CMDIChildWndEx: mfc140u RVA 0x2ee018, 140 slots.
extern "C" void impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z();
extern "C" void impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ();
extern "C" void impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z();
extern "C" void impl__BeginModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CanShowOnMDITabs_CMDIChildWndEx__UEAAHXZ();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z();
extern "C" void impl__Create_CMDIChildWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCMDIFrameWnd__PEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CMDIChildWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DelayUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z();
extern "C" void impl__DestroyWindow_CMDIChildWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EndModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__ExitHelpMode_CFrameWnd__UEAAXXZ();
extern "C" void impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ();
extern "C" void impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDocumentName_CMDIChildWndEx__UEAAPEB_WPEAPEAVCObject___Z();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetFrameIcon_CMDIChildWndEx__UEBAPEAUHICON____XZ();
extern "C" void impl__GetFrameText_CMDIChildWndEx__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenuBarState_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageBar_CMDIChildWnd__MEAAPEAVCWnd__XZ();
extern "C" void impl__GetMessageMap_CMDIChildWndEx__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMDIChildWndEx__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTaskbarPreviewWnd_CMDIChildWndEx__UEAAPEAVCWnd__XZ();
extern "C" void impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ();
extern "C" void impl__GetTrackingID_CMDIChildWnd__UEAAIXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CFrameWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsTabbedMDIChild_CMDIChildWndEx__UEAAHXZ();
extern "C" void impl__LoadFrame_CMDIChildWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z();
extern "C" void impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CFrameWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnHideMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnMoveMiniFrame_CMDIChildWndEx__UEAAHPEAVCWnd___Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPressTaskbarThmbnailCloseButton_CMDIChildWndEx__UEAAXXZ();
extern "C" void impl__OnSetPreviewMode_CMDIChildWndEx__UEAAXHPEAUCPrintPreviewState___Z();
extern "C" void impl__OnShowMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnTaskbarTabThumbnailActivate_CMDIChildWndEx__UEAAXIPEAVCWnd__H_Z();
extern "C" void impl__OnTaskbarTabThumbnailMouseActivate_CMDIChildWndEx__UEAAHPEAVCWnd__II_Z();
extern "C" void impl__OnTaskbarTabThumbnailStretch_CMDIChildWndEx__UEAAHPEAUHBITMAP____AEBVCRect__01_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z();
extern "C" void impl__OnUpdateFrameMenu_CMDIChildWnd__UEAAXHPEAVCWnd__PEAUHMENU_____Z();
extern "C" void impl__OnUpdateFrameTitle_CMDIChildWndEx__UEAAXH_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CFrameWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CMDIChildWndEx__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMDIChildWndEx__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z();
extern "C" void impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenuBarState_CFrameWnd__UEAAHK_Z();
extern "C" void impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z();
extern "C" void impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z();
extern "C" void impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z();
extern "C" void impl__UpdateTaskbarTabIcon_CMDIChildWndEx__UEAAXPEAUHICON_____Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMDIChildWndEx__MEAA_XZ(void*);
static void* MS_ABI CMDIChildWndEx_DeletingDtor(void* p, unsigned int flags) { impl___1CMDIChildWndEx__MEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMDIChildWndEx[140] = {
    (void*)&impl__GetRuntimeClass_CMDIChildWndEx__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x83810
    (void*)&CMDIChildWndEx_DeletingDtor,   // 1 +0x8 CMDIChildWndEx::~CMDIChildWndEx() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x29e360
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMDIChildWndEx__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x83980
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CMDIChildWnd__UEAAHXZ,   // 26 +0xd0 0x2a6da0
    (void*)&impl__PreCreateWindow_CMDIChildWndEx__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x84e80
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x2a1060
    (void*)&impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x2a10a0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CFrameWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x29d2f0
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&impl__BeginModalState_CFrameWnd__UEAAXXZ,   // 67 +0x218 0x29d3d0
    (void*)&impl__EndModalState_CFrameWnd__UEAAXXZ,   // 68 +0x220 0x29d560
    (void*)&impl__PreTranslateMessage_CMDIChildWndEx__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x83990
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CMDIChildWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x2a6d90
    (void*)&impl__PostNcDestroy_CFrameWnd__MEAAXXZ,   // 74 +0x250 0x20f410
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CFrameWnd__UEBAHXZ,   // 86 +0x2b0 0x3a60
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z,   // 91 +0x2d8 0x29d920
    (void*)&impl__LoadFrame_CMDIChildWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z,   // 92 +0x2e0 0x2a7110
    (void*)&impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ,   // 93 +0x2e8 0x29ede0
    (void*)&impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ,   // 94 +0x2f0 0x10130
    (void*)&impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x1e2460
    (void*)&impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z,   // 96 +0x300 0x852b0
    (void*)&impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z,   // 97 +0x308 0x84650
    (void*)&impl__GetTrackingID_CMDIChildWnd__UEAAIXZ,   // 98 +0x310 0x2a7720
    (void*)&impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z,   // 99 +0x318 0x2a0f00
    (void*)&impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ,   // 100 +0x320 0x2a0f60
    (void*)&impl__SetMenuBarState_CFrameWnd__UEAAHK_Z,   // 101 +0x328 0x2a0f70
    (void*)&impl__GetMenuBarState_CFrameWnd__UEBAKXZ,   // 102 +0x330 0x2a1000
    (void*)&impl__OnSetPreviewMode_CMDIChildWndEx__UEAAXHPEAUCPrintPreviewState___Z,   // 103 +0x338 0x84fa0
    (void*)&impl__GetMessageBar_CMDIChildWnd__MEAAPEAVCWnd__XZ,   // 104 +0x340 0x2a78a0
    (void*)&impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z,   // 105 +0x348 0x2a03a0
    (void*)&impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z,   // 106 +0x350 0x29db40
    (void*)&impl__OnUpdateFrameTitle_CMDIChildWndEx__UEAAXH_Z,   // 107 +0x358 0x84ad0
    (void*)&impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z,   // 108 +0x360 0x29dec0
    (void*)&impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ,   // 109 +0x368 0x29ce60
    (void*)&impl__DelayUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z,   // 110 +0x370 0x2a0130
    (void*)&impl__ExitHelpMode_CFrameWnd__UEAAXXZ,   // 111 +0x378 0x29d140
    (void*)&impl__OnShowMenuBar_CFrameWnd__MEAAXXZ,   // 112 +0x380 0x27d0
    (void*)&impl__OnHideMenuBar_CFrameWnd__MEAAXXZ,   // 113 +0x388 0x27d0
    (void*)&impl__Create_CMDIChildWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCMDIFrameWnd__PEAUCCreateContext___Z,   // 114 +0x390 0x2a6f10
    (void*)&impl__OnUpdateFrameMenu_CMDIChildWnd__UEAAXHPEAVCWnd__PEAUHMENU_____Z,   // 115 +0x398 0x2a7b70
    (void*)&impl__IsTabbedMDIChild_CMDIChildWndEx__UEAAHXZ,   // 116 +0x3a0 0x86ad0
    (void*)&impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z,   // 117 +0x3a8 0x85100
    (void*)&impl__OnMoveMiniFrame_CMDIChildWndEx__UEAAHPEAVCWnd___Z,   // 118 +0x3b0 0x85270
    (void*)&in_71e0,   // 119 +0x3b8 inline RVA 0x71e0 BOOL CMDIChildWndEx::GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &)
    (void*)&impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z,   // 120 +0x3c0 0x83ca0
    (void*)&impl__GetFrameText_CMDIChildWndEx__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 121 +0x3c8 0x84a30
    (void*)&impl__GetFrameIcon_CMDIChildWndEx__UEBAPEAUHICON____XZ,   // 122 +0x3d0 0x84a90
    (void*)&impl__CanShowOnMDITabs_CMDIChildWndEx__UEAAHXZ,   // 123 +0x3d8 0x86b00
    (void*)&in_3a60,   // 124 +0x3e0 inline RVA 0x3a60 BOOL CMDIChildWndEx::CanShowOnWindowsList()
    (void*)&in_71e0,   // 125 +0x3e8 inline RVA 0x71e0 BOOL CMDIChildWndEx::IsReadOnly()
    (void*)&impl__UpdateTaskbarTabIcon_CMDIChildWndEx__UEAAXPEAUHICON_____Z,   // 126 +0x3f0 0x841e0
    (void*)&in_3a60,   // 127 +0x3f8 inline RVA 0x3a60 BOOL CMDIChildWndEx::CanShowOnTaskBarTabs()
    (void*)&in_71e0,   // 128 +0x400 inline RVA 0x71e0 HBITMAP CMDIChildWndEx::OnGetIconicThumbnail(int, int)
    (void*)&in_71e0,   // 129 +0x408 inline RVA 0x71e0 HBITMAP CMDIChildWndEx::OnGetIconicLivePreviewBitmap(BOOL, CPoint &)
    (void*)&impl__OnTaskbarTabThumbnailStretch_CMDIChildWndEx__UEAAHPEAUHBITMAP____AEBVCRect__01_Z,   // 130 +0x410 0x86270
    (void*)&impl__GetTaskbarPreviewWnd_CMDIChildWndEx__UEAAPEAVCWnd__XZ,   // 131 +0x418 0x86650
    (void*)&impl__OnPressTaskbarThmbnailCloseButton_CMDIChildWndEx__UEAAXXZ,   // 132 +0x420 0x86770
    (void*)&impl__OnTaskbarTabThumbnailActivate_CMDIChildWndEx__UEAAXIPEAVCWnd__H_Z,   // 133 +0x428 0x866f0
    (void*)&impl__OnTaskbarTabThumbnailMouseActivate_CMDIChildWndEx__UEAAHPEAVCWnd__II_Z,   // 134 +0x430 0x86710
    (void*)&impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ,   // 135 +0x438 0x868b0
    (void*)&impl__GetDocumentName_CMDIChildWndEx__UEAAPEB_WPEAPEAVCObject___Z,   // 136 +0x440 0x85e90
    (void*)&impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z,   // 137 +0x448 0x868e0
    (void*)&impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ,   // 138 +0x450 0x86a10
    (void*)&impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z,   // 139 +0x458 0x847a0
};

// Retail vftable of CDockingManager: mfc140u RVA 0x2e6120, 26 slots.
extern "C" void impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z();
extern "C" void impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z();
extern "C" void impl__AdjustPaneFrames_CDockingManager__UEAAXXZ();
extern "C" void impl__AdjustRectToClientArea_CDockingManager__UEAAHAEAVCRect__K_Z();
extern "C" void impl__DeterminePaneAndStatus_CDockingManager__UEAA_AW4AFX_CS_STATUS__VCPoint__HKPEAPEAVCBasePane__PEBV4_2_Z();
extern "C" void impl__FindDockSiteByPane_CDockingManager__UEAAPEAVCDockSite__PEAVCPane___Z();
extern "C" void impl__FindDockSite_CDockingManager__UEAAPEAVCDockSite__KH_Z();
extern "C" void impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z();
extern "C" void impl__FixupVirtualRects_CDockingManager__UEAAXXZ();
extern "C" void impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z();
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LoadState_CDockingManager__UEAAHPEB_WI_Z();
extern "C" void impl__OnActivateFrame_CDockingManager__UEAAXH_Z();
extern "C" void impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z();
extern "C" void impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z();
extern "C" void impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z();
extern "C" void impl__RecalcLayout_CDockingManager__UEAAXH_Z();
extern "C" void impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z();
extern "C" void impl__SaveState_CDockingManager__UEAAHPEB_WI_Z();
extern "C" void impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetDockState_CDockingManager__UEAAXXZ();
extern "C" void impl__ShowDelayShowMiniFrames_CDockingManager__UEAAXH_Z();
extern "C" void impl__ShowPanes_CDockingManager__UEAAHH_Z();
extern "C" void MS_ABI impl___1CDockingManager__UEAA_XZ(void*);
static void* MS_ABI CDockingManager_DeletingDtor(void* p, unsigned int flags) { impl___1CDockingManager__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CDockingManager[26] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CDockingManager_DeletingDtor,   // 1 +0x8 CDockingManager::~CDockingManager() [vector deleting]
    (void*)&impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x4ac40
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z,   // 5 +0x28 0x47cb0
    (void*)&impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z,   // 6 +0x30 0x47b00
    (void*)&impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z,   // 7 +0x38 0x4d1c0
    (void*)&impl__DeterminePaneAndStatus_CDockingManager__UEAA_AW4AFX_CS_STATUS__VCPoint__HKPEAPEAVCBasePane__PEBV4_2_Z,   // 8 +0x40 0x47d70
    (void*)&impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z,   // 9 +0x48 0x47a80
    (void*)&impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z,   // 10 +0x50 0x47ac0
    (void*)&impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z,   // 11 +0x58 0x47fd0
    (void*)&impl__FindDockSite_CDockingManager__UEAAPEAVCDockSite__KH_Z,   // 12 +0x60 0x481e0
    (void*)&impl__FindDockSiteByPane_CDockingManager__UEAAPEAVCDockSite__PEAVCPane___Z,   // 13 +0x68 0x48500
    (void*)&impl__FixupVirtualRects_CDockingManager__UEAAXXZ,   // 14 +0x70 0x48290
    (void*)&impl__RecalcLayout_CDockingManager__UEAAXH_Z,   // 15 +0x78 0x49910
    (void*)&impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z,   // 16 +0x80 0x49ae0
    (void*)&impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z,   // 17 +0x88 0x492a0
    (void*)&impl__AdjustPaneFrames_CDockingManager__UEAAXXZ,   // 18 +0x90 0x49a30
    (void*)&impl__SaveState_CDockingManager__UEAAHPEB_WI_Z,   // 19 +0x98 0x4a4c0
    (void*)&impl__LoadState_CDockingManager__UEAAHPEB_WI_Z,   // 20 +0xa0 0x4a860
    (void*)&impl__SetDockState_CDockingManager__UEAAXXZ,   // 21 +0xa8 0x4bdf0
    (void*)&impl__ShowPanes_CDockingManager__UEAAHH_Z,   // 22 +0xb0 0x4d640
    (void*)&impl__ShowDelayShowMiniFrames_CDockingManager__UEAAXH_Z,   // 23 +0xb8 0x4d870
    (void*)&impl__OnActivateFrame_CDockingManager__UEAAXH_Z,   // 24 +0xc0 0x4d900
    (void*)&impl__AdjustRectToClientArea_CDockingManager__UEAAHAEAVCRect__K_Z,   // 25 +0xc8 0x49160
};

// Retail vftable of CDockablePane: mfc140u RVA 0x2e5118, 234 slots.
extern "C" void impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z();
extern "C" void impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z();
extern "C" void impl__AdjustSizeImmediate_CPane__UEAAXH_Z();
extern "C" void impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z();
extern "C" void impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z();
extern "C" void impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z();
extern "C" void impl__CanAutoHide_CDockablePane__UEBAHXZ();
extern "C" void impl__CanBeTabbedDocument_CPane__UEBAHXZ();
extern "C" void impl__CanFloat_CBasePane__UEBAHXZ();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ();
extern "C" void impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z();
extern "C" void impl__CopyState_CBasePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CDockablePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CPane__UEAAXPEAV1__Z();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z();
extern "C" void impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ();
extern "C" void impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z();
extern "C" void impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z();
extern "C" void impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z();
extern "C" void impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z();
extern "C" void impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z();
extern "C" void impl__DockPaneStandard_CDockablePane__UEAAPEAVCPane__AEAH_Z();
extern "C" void impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z();
extern "C" void impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z();
extern "C" void impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__EnableGripper_CDockablePane__UEAAXH_Z();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__EnterDragMode_CDockablePane__MEAAXH_Z();
extern "C" void impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z();
extern "C" void impl__GetAvailableExpandSize_CPane__UEBAHXZ();
extern "C" void impl__GetAvailableStretchSize_CPane__UEBAHXZ();
extern "C" void impl__GetCaptionHeight_CDockablePane__UEBAHXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetCurrentAlignment_CBasePane__UEBAKXZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ();
extern "C" void impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ();
extern "C" void impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CDockablePane__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z();
extern "C" void impl__GetRuntimeClass_CDockablePane__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsChangeState_CDockablePane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z();
extern "C" void impl__IsDocked_CDockablePane__UEBAHXZ();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsMDITabbed_CBasePane__UEBAHXZ();
extern "C" void impl__IsTabbed_CPane__UEBAHXZ();
extern "C" void impl__IsVisible_CDockablePane__UEBAHXZ();
extern "C" void impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z();
extern "C" void impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z();
extern "C" void impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z();
extern "C" void impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnAfterFloat_CPane__UEAAXXZ();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnBeforeFloat_CDockablePane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnPressCloseButton_CDockablePane__MEAAXXZ();
extern "C" void impl__OnProcessDblClk_CPane__UEAAXXZ();
extern "C" void impl__OnRTLChanged_CPane__MEAAXH_Z();
extern "C" void impl__OnSetAccData_CBasePane__UEAAHJ_Z();
extern "C" void impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z();
extern "C" void impl__OnSlide_CDockablePane__MEAAXH_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z();
extern "C" void impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z();
extern "C" void impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__RecalcLayout_CPane__UEAAXXZ();
extern "C" void impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SaveState_CDockablePane__UEAAHPEB_WHI_Z();
extern "C" void impl__Serialize_CDockablePane__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetActiveInGroup_CPane__UEAAXH_Z();
extern "C" void impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z();
extern "C" void impl__SetCaptionButtons_CDockablePane__MEAAXXZ();
extern "C" void impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z();
extern "C" void impl__SetDragMode_CPane__MEAAXH_Z();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z();
extern "C" void impl__ShowPane_CDockablePane__UEAAXHHH_Z();
extern "C" void impl__Slide_CDockablePane__UEAAXHH_Z();
extern "C" void impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ();
extern "C" void impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ();
extern "C" void impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ();
extern "C" void impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z();
extern "C" void impl__ToggleAutoHide_CDockablePane__UEAAXXZ();
extern "C" void impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z();
extern "C" void impl__UndockPane_CDockablePane__UEAAXH_Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CBasePane__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CBasePane__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CBasePane__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CBasePane__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CDockablePane__UEAA_XZ(void*);
static void* MS_ABI CDockablePane_DeletingDtor(void* p, unsigned int flags) { impl___1CDockablePane__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CDockablePane[234] = {
    (void*)&impl__GetRuntimeClass_CDockablePane__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x12f60
    (void*)&CDockablePane_DeletingDtor,   // 1 +0x8 CDockablePane::~CDockablePane() [vector deleting]
    (void*)&impl__Serialize_CDockablePane__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x45810
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDockablePane__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x40090
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0xcf60
    (void*)&impl__get_accChildCount_CBasePane__UEAAJPEAJ_Z,   // 41 +0x148 0xcf50
    (void*)&impl__get_accChild_CBasePane__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0xcfc0
    (void*)&impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0xcff0
    (void*)&impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0xd660
    (void*)&impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0xd0d0
    (void*)&impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0xd1b0
    (void*)&impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0xd230
    (void*)&impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0xd2d0
    (void*)&impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x3a60
    (void*)&impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0xd380
    (void*)&impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0xd360
    (void*)&impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0xd360
    (void*)&impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0xd420
    (void*)&impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0xd4a0
    (void*)&impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0xd4f0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CBasePane__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0xd5f0
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x45550
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&in_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CDockablePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&in_8700,   // 94 +0x2f0 inline RVA 0x8700 BOOL CBasePane::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&in_3a60,   // 96 +0x300 inline RVA 0x3a60 BOOL CDockablePane::IsResizable() const
    (void*)&impl__IsVisible_CDockablePane__UEBAHXZ,   // 97 +0x308 0x454e0
    (void*)&in_8730,   // 98 +0x310 inline RVA 0x8730 BOOL CBasePane::DoesAllowDynInsertBefore() const
    (void*)&in_12dc0,   // 99 +0x318 inline RVA 0x12dc0 BOOL CDockablePane::CanAcceptPane(const CBasePane *) const
    (void*)&in_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&in_3a60,   // 101 +0x328 inline RVA 0x3a60 BOOL CDockablePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&in_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&in_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&impl__GetCaptionHeight_CDockablePane__UEBAHXZ,   // 107 +0x358 0x466d0
    (void*)&impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ,   // 108 +0x360 0x460a0
    (void*)&in_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&in_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&in_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ,   // 112 +0x380 0xc7a0
    (void*)&in_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&in_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&in_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&in_87e0,   // 116 +0x3a0 inline RVA 0x87e0 BOOL CBasePane::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&in_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&impl__CanAutoHide_CDockablePane__UEBAHXZ,   // 119 +0x3b8 0x46500
    (void*)&in_3a60,   // 120 +0x3c0 inline RVA 0x3a60 BOOL CBasePane::CanFocus() const
    (void*)&in_12e30,   // 121 +0x3c8 inline RVA 0x12e30 BOOL CDockablePane::IsAutoHideMode() const
    (void*)&in_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&in_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&in_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&in_8850,   // 125 +0x3e8 inline RVA 0x8850 void CBasePane::EnableDocking(DWORD)
    (void*)&impl__EnableGripper_CDockablePane__UEAAXH_Z,   // 126 +0x3f0 0x40310
    (void*)&in_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z,   // 130 +0x410 0x44090
    (void*)&in_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&in_88e0,   // 132 +0x420 inline RVA 0x88e0 CSize CBasePane::StretchPane(int, BOOL)
    (void*)&in_27d0,   // 133 +0x428 inline RVA 0x27d0 void CBasePane::AdjustLayout()
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&in_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z,   // 137 +0x448 0x404f0
    (void*)&impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z,   // 138 +0x450 0x405b0
    (void*)&impl__ShowPane_CDockablePane__UEAAXHHH_Z,   // 139 +0x458 0x44b90
    (void*)&impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z,   // 140 +0x460 0xb3e0
    (void*)&impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z,   // 141 +0x468 0x457f0
    (void*)&impl__SaveState_CDockablePane__UEAAHPEB_WHI_Z,   // 142 +0x470 0x45800
    (void*)&impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z,   // 143 +0x478 0xb500
    (void*)&impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z,   // 144 +0x480 0xb620
    (void*)&impl__CopyState_CBasePane__UEAAXPEAV1__Z,   // 145 +0x488 0xcdc0
    (void*)&impl__UndockPane_CDockablePane__UEAAXH_Z,   // 146 +0x490 0x44ed0
    (void*)&impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z,   // 147 +0x498 0x45450
    (void*)&impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z,   // 148 +0x4a0 0xced0
    (void*)&in_3a60,   // 149 +0x4a8 inline RVA 0x3a60 BOOL CBasePane::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&impl__OnSetAccData_CBasePane__UEAAHJ_Z,   // 151 +0x4b8 0x3a60
    (void*)&in_71e0,   // 152 +0x4c0 inline RVA 0x71e0 BOOL CDockablePane::IsAccessibilityCompatible()
    (void*)&in_27d0,   // 153 +0x4c8 inline RVA 0x27d0 void CBasePane::AccNotifyObjectFocusEvent(int)
    (void*)&impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x92b0
    (void*)&impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0xb1b0
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&in_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&in_8890,   // 158 +0x4f0 inline RVA 0x8890 void CPane::GetMinSize(CSize &) const
    (void*)&in_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&in_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&in_3a60,   // 164 +0x520 inline RVA 0x3a60 BOOL CPane::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&in_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&in_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&in_88e0,   // 171 +0x558 inline RVA 0x88e0 CSize CPane::CalcSize(BOOL)
    (void*)&impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z,   // 172 +0x560 0xa0b80
    (void*)&impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z,   // 173 +0x568 0xa0cf0
    (void*)&impl__DockPaneStandard_CDockablePane__UEAAPEAVCPane__AEAH_Z,   // 174 +0x570 0x45c90
    (void*)&impl__IsChangeState_CDockablePane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z,   // 175 +0x578 0x41200
    (void*)&impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z,   // 176 +0x580 0xa2290
    (void*)&impl__OnProcessDblClk_CPane__UEAAXXZ,   // 177 +0x588 0xa1ac0
    (void*)&impl__OnBeforeFloat_CDockablePane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z,   // 178 +0x590 0x43670
    (void*)&impl__OnAfterFloat_CPane__UEAAXXZ,   // 179 +0x598 0xa0380
    (void*)&impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 180 +0x5a0 0x9f4f0
    (void*)&impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 181 +0x5a8 0x9f540
    (void*)&impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z,   // 182 +0x5b0 0xa0fd0
    (void*)&impl__AdjustSizeImmediate_CPane__UEAAXH_Z,   // 183 +0x5b8 0xa24a0
    (void*)&impl__ToggleAutoHide_CDockablePane__UEAAXXZ,   // 184 +0x5c0 0x46470
    (void*)&impl__OnPressCloseButton_CDockablePane__MEAAXXZ,   // 185 +0x5c8 0x41f00
    (void*)&impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z,   // 186 +0x5d0 0x46740
    (void*)&impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z,   // 187 +0x5d8 0xa2730
    (void*)&in_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&in_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&in_27d0,   // 190 +0x5f0 inline RVA 0x27d0 void CDockablePane::OnContinueMoving()
    (void*)&impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z,   // 191 +0x5f8 0x40ef0
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x40460
    (void*)&in_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
    (void*)&in_27d0,   // 195 +0x618 inline RVA 0x27d0 void CPane::OnAfterStretch(int)
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x43d10
    (void*)&impl__EnterDragMode_CDockablePane__MEAAXH_Z,   // 199 +0x638 0x41fd0
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ,   // 201 +0x648 0x41410
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z,   // 202 +0x650 0x40100
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 203 +0x658 0x400a0
    (void*)&impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 204 +0x660 0x40190
    (void*)&in_3fdd0,   // 205 +0x668 inline RVA 0x3fdd0 void CDockablePane::GetTabArea(CRect &, CRect &) const
    (void*)&in_3a60,   // 206 +0x670 inline RVA 0x3a60 BOOL CDockablePane::IsTabLocationBottom() const
    (void*)&impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z,   // 207 +0x678 0x40fd0
    (void*)&impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z,   // 208 +0x680 0x46080
    (void*)&in_3a60,   // 209 +0x688 inline RVA 0x3a60 BOOL CDockablePane::HasAutoHideMode() const
    (void*)&in_12e40,   // 210 +0x690 inline RVA 0x12e40 BOOL CDockablePane::IsAutohideAllEnabled() const
    (void*)&impl__Slide_CDockablePane__UEAAXHH_Z,   // 211 +0x698 0x42ee0
    (void*)&impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z,   // 212 +0x6a0 0x45ec0
    (void*)&impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z,   // 213 +0x6a8 0x436e0
    (void*)&impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ,   // 214 +0x6b0 0x43be0
    (void*)&impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z,   // 215 +0x6b8 0x443d0
    (void*)&impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z,   // 216 +0x6c0 0x44540
    (void*)&in_12e50,   // 217 +0x6c8 inline RVA 0x12e50 void CDockablePane::OnAfterDockFromMiniFrame()
    (void*)&impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z,   // 218 +0x6d0 0x42300
    (void*)&in_12e80,   // 219 +0x6d8 inline RVA 0x12e80 BOOL CDockablePane::DockToRecentPos()
    (void*)&impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z,   // 220 +0x6e0 0x41fe0
    (void*)&in_12eb0,   // 221 +0x6e8 inline RVA 0x12eb0 BOOL CDockablePane::IsHideInAutoHideMode() const
    (void*)&in_12ec0,   // 222 +0x6f0 inline RVA 0x12ec0 UINT CDockablePane::GetAHSlideMode() const
    (void*)&impl__CopyState_CDockablePane__UEAAXPEAV1__Z,   // 223 +0x6f8 0x465c0
    (void*)&impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ,   // 224 +0x700 0x41500
    (void*)&in_27d0,   // 225 +0x708 inline RVA 0x27d0 void CDockablePane::OnPressButtons(UINT)
    (void*)&impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z,   // 226 +0x710 0x446a0
    (void*)&impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z,   // 227 +0x718 0x44a30
    (void*)&impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z,   // 228 +0x720 0x450b0
    (void*)&impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ,   // 229 +0x728 0x451e0
    (void*)&impl__SetCaptionButtons_CDockablePane__MEAAXXZ,   // 230 +0x730 0x460e0
    (void*)&impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ,   // 231 +0x738 0x42570
    (void*)&impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z,   // 232 +0x740 0x42720
    (void*)&impl__OnSlide_CDockablePane__MEAAXH_Z,   // 233 +0x748 0x42950
};

// Retail vftable of CWinAppEx: mfc140u RVA 0x320520, 85 slots.
extern "C" void impl__AddToRecentFileList_CWinApp__UEAAXPEB_W_Z();
extern "C" void impl__ApplicationRecoveryCallback_CWinApp__UEAAKPEAX_Z();
extern "C" void impl__CleanState_CWinAppEx__UEAAHPEB_W_Z();
extern "C" void impl__Delete_CWinThread__UEAAXXZ();
extern "C" void impl__DoMessageBox_CWinApp__UEAAHPEB_WII_Z();
extern "C" void impl__DoWaitCursor_CWinApp__UEAAXH_Z();
extern "C" void impl__ExitInstance_CWinAppEx__UEAAHXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDataRecoveryHandler_CWinApp__UEAAPEAVCDataRecoveryHandler__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CCmdTarget__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ();
extern "C" void impl__GetMessageMap_CWinApp__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetProfileBinary_CWinApp__UEAAHPEB_W0PEAPEAEPEAI_Z();
extern "C" void impl__GetProfileIntW_CWinApp__UEAAIPEB_W0H_Z();
extern "C" void impl__GetProfileStringW_CWinApp__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z();
extern "C" void impl__GetRuntimeClass_CWinAppEx__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWinApp__UEAAX_KI_Z();
extern "C" void impl__InitApplication_CWinApp__UEAAHXZ();
extern "C" void impl__InitInstance_CWinApp__UEAAHXZ();
extern "C" void impl__InitLibId_CWinApp__UEAAXXZ();
extern "C" void impl__IsIdleMessage_CWinThread__UEAAHPEAUtagMSG___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsTaskbarInteractionEnabled_CWinApp__UEAAHXZ();
extern "C" void impl__LoadAppLangResourceDLL_CWinApp__UEAAPEAUHINSTANCE____XZ();
extern "C" void impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z();
extern "C" void impl__LoadSysPolicies_CWinApp__UEAAHXZ();
extern "C" void impl__LoadWindowPlacement_CWinAppEx__MEAAHAEAVCRect__AEAH1_Z();
extern "C" void impl__OnAppContextHelp_CWinAppEx__UEAAXPEAVCWnd__QEBK_Z();
extern "C" void impl__OnClosingMainFrame_CWinAppEx__MEAAXPEAVCFrameImpl___Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDDECommand_CWinApp__UEAAHPEA_W_Z();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__OnIdle_CWinApp__UEAAHJ_Z();
extern "C" void impl__OnViewDoubleClick_CWinAppEx__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_WH_Z();
extern "C" void impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z();
extern "C" void impl__PreTranslateMessage_CWinThread__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ProcessMessageFilter_CWinThread__UEAAHHPEAUtagMSG___Z();
extern "C" void impl__ProcessWndProcException_CWinApp__UEAA_JPEAVCException__PEBUtagMSG___Z();
extern "C" void impl__PumpMessage_CWinThread__UEAAHXZ();
extern "C" void impl__RegisterWithRestartManager_CWinApp__UEAAJHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__RegisterWithRestartManager_CWinApp__UEAAJPEB_WKP6AKPEAX_Z1KK_Z();
extern "C" void impl__Register_CWinApp__UEAAHXZ();
extern "C" void impl__ReloadWindowPlacement_CWinAppEx__MEAAHPEAVCFrameWnd___Z();
extern "C" void impl__RestartInstance_CWinApp__UEAAHXZ();
extern "C" void impl__Run_CWinApp__UEAAHXZ();
extern "C" void impl__SaveAllModified_CWinApp__UEAAHXZ();
extern "C" void impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z();
extern "C" void impl__ShowPopupMenu_CWinAppEx__UEAAHIAEBVCPoint__PEAVCWnd___Z();
extern "C" void impl__StoreWindowPlacement_CWinAppEx__MEAAHAEBVCRect__HH_Z();
extern "C" void impl__Unregister_CWinApp__UEAAHXZ();
extern "C" void impl__WinHelpInternal_CWinApp__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWinApp__UEAAX_KI_Z();
extern "C" void impl__WriteProfileBinary_CWinApp__UEAAHPEB_W0PEAEI_Z();
extern "C" void impl__WriteProfileInt_CWinApp__UEAAHPEB_W0H_Z();
extern "C" void impl__WriteProfileStringW_CWinApp__UEAAHPEB_W00_Z();
extern "C" void MS_ABI impl___1CWinAppEx__UEAA_XZ(void*);
static void* MS_ABI CWinAppEx_DeletingDtor(void* p, unsigned int flags) { impl___1CWinAppEx__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CWinAppEx[85] = {
    (void*)&impl__GetRuntimeClass_CWinAppEx__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c73e0
    (void*)&CWinAppEx_DeletingDtor,   // 1 +0x8 CWinAppEx::~CWinAppEx() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CWinApp__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1cb020
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CCmdTarget__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x1de870
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__InitInstance_CWinApp__UEAAHXZ,   // 22 +0xb0 0x1cbb00
    (void*)&impl__Run_CWinApp__UEAAHXZ,   // 23 +0xb8 0x1cc820
    (void*)&impl__PreTranslateMessage_CWinThread__UEAAHPEAUtagMSG___Z,   // 24 +0xc0 0x274700
    (void*)&impl__PumpMessage_CWinThread__UEAAHXZ,   // 25 +0xc8 0x274990
    (void*)&impl__OnIdle_CWinApp__UEAAHJ_Z,   // 26 +0xd0 0x1cd290
    (void*)&impl__IsIdleMessage_CWinThread__UEAAHPEAUtagMSG___Z,   // 27 +0xd8 0x274470
    (void*)&impl__ExitInstance_CWinAppEx__UEAAHXZ,   // 28 +0xe0 0x1c7550
    (void*)&impl__ProcessWndProcException_CWinApp__UEAA_JPEAVCException__PEBUtagMSG___Z,   // 29 +0xe8 0x1cd1b0
    (void*)&impl__ProcessMessageFilter_CWinThread__UEAAHHPEAUtagMSG___Z,   // 30 +0xf0 0x2747b0
    (void*)&impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ,   // 31 +0xf8 0x274960
    (void*)&impl__Delete_CWinThread__UEAAXXZ,   // 32 +0x100 0x274360
    (void*)&impl__GetProfileIntW_CWinApp__UEAAIPEB_W0H_Z,   // 33 +0x108 0x1cfb30
    (void*)&impl__WriteProfileInt_CWinApp__UEAAHPEB_W0H_Z,   // 34 +0x110 0x1cffc0
    (void*)&impl__GetProfileStringW_CWinApp__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z,   // 35 +0x118 0x1cfbe0
    (void*)&impl__WriteProfileStringW_CWinApp__UEAAHPEB_W00_Z,   // 36 +0x120 0x1d0080
    (void*)&impl__GetProfileBinary_CWinApp__UEAAHPEB_W0PEAPEAEPEAI_Z,   // 37 +0x128 0x1cfe00
    (void*)&impl__WriteProfileBinary_CWinApp__UEAAHPEB_W0PEAEI_Z,   // 38 +0x130 0x1d0160
    (void*)&impl__InitLibId_CWinApp__UEAAXXZ,   // 39 +0x138 0x27d0
    (void*)&impl__Register_CWinApp__UEAAHXZ,   // 40 +0x140 0x3a60
    (void*)&impl__Unregister_CWinApp__UEAAHXZ,   // 41 +0x148 0x1cf060
    (void*)&impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_WH_Z,   // 42 +0x150 0x1ce860
    (void*)&impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z,   // 43 +0x158 0x1ce830
    (void*)&impl__AddToRecentFileList_CWinApp__UEAAXPEB_W_Z,   // 44 +0x160 0x1ce7f0
    (void*)&impl__InitApplication_CWinApp__UEAAHXZ,   // 45 +0x168 0x1cba90
    (void*)&impl__SaveAllModified_CWinApp__UEAAHXZ,   // 46 +0x170 0x1ce7d0
    (void*)&impl__DoMessageBox_CWinApp__UEAAHPEB_WII_Z,   // 47 +0x178 0x1cea70
    (void*)&impl__DoWaitCursor_CWinApp__UEAAXH_Z,   // 48 +0x180 0x1ce730
    (void*)&impl__OnDDECommand_CWinApp__UEAAHPEA_W_Z,   // 49 +0x188 0x1ce910
    (void*)&impl__WinHelpW_CWinApp__UEAAX_KI_Z,   // 50 +0x190 0x1cc890
    (void*)&impl__HtmlHelpW_CWinApp__UEAAX_KI_Z,   // 51 +0x198 0x1cc910
    (void*)&impl__WinHelpInternal_CWinApp__UEAAX_KI_Z,   // 52 +0x1a0 0x1cc990
    (void*)&impl__RegisterWithRestartManager_CWinApp__UEAAJPEB_WKP6AKPEAX_Z1KK_Z,   // 53 +0x1a8 0x1cce70
    (void*)&impl__RegisterWithRestartManager_CWinApp__UEAAJHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 54 +0x1b0 0x1cca50
    (void*)&impl__ApplicationRecoveryCallback_CWinApp__UEAAKPEAX_Z,   // 55 +0x1b8 0x1ccf90
    (void*)&in_1c9890,   // 56 +0x1c0 inline RVA 0x1c9890 BOOL CWinApp::SupportsRestartManager() const
    (void*)&in_1c9880,   // 57 +0x1c8 inline RVA 0x1c9880 BOOL CWinApp::SupportsApplicationRecovery() const
    (void*)&in_1c9870,   // 58 +0x1d0 inline RVA 0x1c9870 BOOL CWinApp::SupportsAutosaveAtRestart() const
    (void*)&in_1c9860,   // 59 +0x1d8 inline RVA 0x1c9860 BOOL CWinApp::SupportsAutosaveAtInterval() const
    (void*)&in_1c9850,   // 60 +0x1e0 inline RVA 0x1c9850 BOOL CWinApp::ReopenPreviousFilesAtRestart() const
    (void*)&in_1c9840,   // 61 +0x1e8 inline RVA 0x1c9840 BOOL CWinApp::RestoreAutosavedFilesAtRestart() const
    (void*)&in_71e0,   // 62 +0x1f0 inline RVA 0x71e0 DWORD CWinApp::GetApplicationRestartFlags()
    (void*)&in_71e0,   // 63 +0x1f8 inline RVA 0x71e0 LPVOID CWinApp::GetApplicationRecoveryParameter()
    (void*)&in_1c9830,   // 64 +0x200 inline RVA 0x1c9830 DWORD CWinApp::GetApplicationRecoveryPingInterval()
    (void*)&impl__GetDataRecoveryHandler_CWinApp__UEAAPEAVCDataRecoveryHandler__XZ,   // 65 +0x208 0x1cd0d0
    (void*)&impl__IsTaskbarInteractionEnabled_CWinApp__UEAAHXZ,   // 66 +0x210 0x1d02d0
    (void*)&impl__RestartInstance_CWinApp__UEAAHXZ,   // 67 +0x218 0x1cbdd0
    (void*)&impl__LoadAppLangResourceDLL_CWinApp__UEAAPEAUHINSTANCE____XZ,   // 68 +0x220 0x1cbbf0
    (void*)&impl__LoadSysPolicies_CWinApp__UEAAHXZ,   // 69 +0x228 0x1cb940
    (void*)&impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z,   // 70 +0x230 0x1c7b60
    (void*)&impl__CleanState_CWinAppEx__UEAAHPEB_W_Z,   // 71 +0x238 0x1c8110
    (void*)&impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z,   // 72 +0x240 0x1c81f0
    (void*)&impl__OnViewDoubleClick_CWinAppEx__UEAAHPEAVCWnd__H_Z,   // 73 +0x248 0x1c85a0
    (void*)&impl__ShowPopupMenu_CWinAppEx__UEAAHIAEBVCPoint__PEAVCWnd___Z,   // 74 +0x250 0x1c8660
    (void*)&impl__OnAppContextHelp_CWinAppEx__UEAAXPEAVCWnd__QEBK_Z,   // 75 +0x258 0x1c9620
    (void*)&in_71e0,   // 76 +0x260 inline RVA 0x71e0 BOOL CWinAppEx::OnWorkspaceIdle(CWnd *)
    (void*)&impl__OnClosingMainFrame_CWinAppEx__MEAAXPEAVCFrameImpl___Z,   // 77 +0x268 0x1c8580
    (void*)&in_27d0,   // 78 +0x270 inline RVA 0x27d0 void CWinAppEx::PreLoadState()
    (void*)&in_27d0,   // 79 +0x278 inline RVA 0x27d0 void CWinAppEx::LoadCustomState()
    (void*)&in_27d0,   // 80 +0x280 inline RVA 0x27d0 void CWinAppEx::PreSaveState()
    (void*)&in_27d0,   // 81 +0x288 inline RVA 0x27d0 void CWinAppEx::SaveCustomState()
    (void*)&impl__LoadWindowPlacement_CWinAppEx__MEAAHAEAVCRect__AEAH1_Z,   // 82 +0x290 0x1c88c0
    (void*)&impl__StoreWindowPlacement_CWinAppEx__MEAAHAEBVCRect__HH_Z,   // 83 +0x298 0x1c89f0
    (void*)&impl__ReloadWindowPlacement_CWinAppEx__MEAAHPEAVCFrameWnd___Z,   // 84 +0x2a0 0x1c86b0
};

// Retail vftable of CContextMenuManager: mfc140u RVA 0x2e2f98, 11 slots.
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LoadState_CContextMenuManager__UEAAHPEB_W_Z();
extern "C" void impl__ResetState_CContextMenuManager__UEAAHXZ();
extern "C" void impl__SaveState_CContextMenuManager__UEAAHPEB_W_Z();
extern "C" void impl__ShowPopupMenu_CContextMenuManager__UEAAHIHHPEAVCWnd__HH_Z();
extern "C" void impl__ShowPopupMenu_CContextMenuManager__UEAAPEAVCMFCPopupMenu__PEAUHMENU____HHPEAVCWnd__HHH_Z();
extern "C" void impl__TrackPopupMenu_CContextMenuManager__UEAAIPEAUHMENU____HHPEAVCWnd__H_Z();
extern "C" void MS_ABI impl___1CContextMenuManager__UEAA_XZ(void*);
static void* MS_ABI CContextMenuManager_DeletingDtor(void* p, unsigned int flags) { impl___1CContextMenuManager__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CContextMenuManager[11] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CContextMenuManager_DeletingDtor,   // 1 +0x8 CContextMenuManager::~CContextMenuManager() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__ShowPopupMenu_CContextMenuManager__UEAAPEAVCMFCPopupMenu__PEAUHMENU____HHPEAVCWnd__HHH_Z,   // 5 +0x28 0x2fdc0
    (void*)&impl__ShowPopupMenu_CContextMenuManager__UEAAHIHHPEAVCWnd__HH_Z,   // 6 +0x30 0x2fcb0
    (void*)&impl__TrackPopupMenu_CContextMenuManager__UEAAIPEAUHMENU____HHPEAVCWnd__H_Z,   // 7 +0x38 0x2ff40
    (void*)&impl__LoadState_CContextMenuManager__UEAAHPEB_W_Z,   // 8 +0x40 0x304a0
    (void*)&impl__SaveState_CContextMenuManager__UEAAHPEB_W_Z,   // 9 +0x48 0x306e0
    (void*)&impl__ResetState_CContextMenuManager__UEAAHXZ,   // 10 +0x50 0x308c0
};

// Retail vftable of CKeyboardManager: mfc140u RVA 0x2ebdd8, 5 slots.
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CKeyboardManager__UEAA_XZ(void*);
static void* MS_ABI CKeyboardManager_DeletingDtor(void* p, unsigned int flags) { impl___1CKeyboardManager__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CKeyboardManager[5] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CKeyboardManager_DeletingDtor,   // 1 +0x8 CKeyboardManager::~CKeyboardManager() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
};

// Retail vftable of CUserToolsManager: mfc140u RVA 0x31c058, 5 slots.
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CUserToolsManager__UEAA_XZ(void*);
static void* MS_ABI CUserToolsManager_DeletingDtor(void* p, unsigned int flags) { impl___1CUserToolsManager__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CUserToolsManager[5] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CUserToolsManager_DeletingDtor,   // 1 +0x8 CUserToolsManager::~CUserToolsManager() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
};

// Retail vftable of CFrameImpl: mfc140u RVA 0x2e9208, 1 slots.
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void*);
static void* MS_ABI CFrameImpl_DeletingDtor(void* p, unsigned int flags) { impl___1CFrameImpl__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CFrameImpl[1] = {
    (void*)&CFrameImpl_DeletingDtor,   // 0 +0x0 CFrameImpl::~CFrameImpl() [vector deleting]
};

// Retail vftable of CMFCMenuBar: mfc140u RVA 0x2eef18, 274 slots.
extern "C" void impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ();
extern "C" void impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z();
extern "C" void impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z();
extern "C" void impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z();
extern "C" void impl__AdjustLayout_CMFCToolBar__UEAAXXZ();
extern "C" void impl__AdjustLocations_CMFCMenuBar__UEAAXXZ();
extern "C" void impl__AdjustSizeImmediate_CPane__UEAAXH_Z();
extern "C" void impl__BuildOrigItems_CMFCMenuBar__MEAAHI_Z();
extern "C" void impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z();
extern "C" void impl__CalcFixedLayout_CMFCMenuBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__CalcLayout_CMFCMenuBar__UEAA_AVCSize__KH_Z();
extern "C" void impl__CalcMaxButtonHeight_CMFCMenuBar__UEAAHXZ();
extern "C" void impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CanBeTabbedDocument_CPane__UEBAHXZ();
extern "C" void impl__CanFloat_CBasePane__UEBAHXZ();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__ConvertToTabbedDocument_CPane__UEAAXH_Z();
extern "C" void impl__CopyState_CBasePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CPane__UEAAXPEAV1__Z();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z();
extern "C" void impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z();
extern "C" void impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CMFCMenuBar__UEAAHPEAVCWnd__KKVCRect__I_Z();
extern "C" void impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z();
extern "C" void impl__Create_CMFCMenuBar__UEAAHPEAVCWnd__KI_Z();
extern "C" void impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__Deactivate_CMFCToolBar__UEAAXXZ();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z();
extern "C" void impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z();
extern "C" void impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z();
extern "C" void impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z();
extern "C" void impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z();
extern "C" void impl__EnableDocking_CMFCToolBar__UEAAXK_Z();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__EnterDragMode_CPane__MEAAXH_Z();
extern "C" void impl__FindDropIndex_CMFCMenuBar__MEBAHVCPoint__AEAVCRect___Z();
extern "C" void impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z();
extern "C" void impl__GetAvailableStretchSize_CPane__UEBAHXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetCurrentAlignment_CBasePane__UEBAKXZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z();
extern "C" void impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CMFCMenuBar__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z();
extern "C" void impl__GetRowHeight_CMFCMenuBar__UEBAHXZ();
extern "C" void impl__GetRuntimeClass_CMFCMenuBar__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z();
extern "C" void impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z();
extern "C" void impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z();
extern "C" void impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z();
extern "C" void impl__IsDocked_CBasePane__UEBAHXZ();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsMDITabbed_CBasePane__UEBAHXZ();
extern "C" void impl__IsPureMenuButton_CMFCMenuBar__MEBAHPEAVCMFCToolBarButton___Z();
extern "C" void impl__IsTabbed_CPane__UEBAHXZ();
extern "C" void impl__IsVisible_CBasePane__UEBAHXZ();
extern "C" void impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z();
extern "C" void impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z();
extern "C" void impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z();
extern "C" void impl__LoadState_CMFCMenuBar__UEAAHPEB_WHI_Z();
extern "C" void impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z();
extern "C" void impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z();
extern "C" void impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z();
extern "C" void impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z();
extern "C" void impl__NextMenu_CMFCToolBar__UEAAHXZ();
extern "C" void impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z();
extern "C" void impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ();
extern "C" void impl__OnAfterChangeParent_CMFCBaseToolBar__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnAfterFloat_CMFCToolBar__MEAAXXZ();
extern "C" void impl__OnAfterStretch_CMFCBaseToolBar__MEAAXH_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnCalcSeparatorRect_CMFCToolBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z();
extern "C" void impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z();
extern "C" void impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CMFCToolBar__MEAAH_K_J_Z();
extern "C" void impl__OnContinueMoving_CPane__MEAAXXZ();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z();
extern "C" void impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragLeave_CMFCToolBar__MEAAXXZ();
extern "C" void impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnPressCloseButton_CPane__UEAAXXZ();
extern "C" void impl__OnProcessDblClk_CPane__UEAAXXZ();
extern "C" void impl__OnRTLChanged_CPane__MEAAXH_Z();
extern "C" void impl__OnSendCommand_CMFCMenuBar__UEAAHPEBVCMFCToolBarButton___Z();
extern "C" void impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z();
extern "C" void impl__OnSetDefaultButtonText_CMFCMenuBar__UEAAHPEAVCMFCToolBarButton___Z();
extern "C" void impl__OnToolHitTest_CMFCMenuBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__OnUserToolTip_CMFCToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCMenuBar__UEAAHPEAUtagMSG___Z();
extern "C" void impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__PrevMenu_CMFCToolBar__UEAAHXZ();
extern "C" void impl__RecalcLayout_CPane__UEAAXXZ();
extern "C" void impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ();
extern "C" void impl__RemoveButton_CMFCToolBar__UEAAHH_Z();
extern "C" void impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z();
extern "C" void impl__ResetImages_CMFCMenuBar__MEAAXXZ();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__RestoreFocus_CMFCToolBar__UEAAXXZ();
extern "C" void impl__RestoreOriginalState_CMFCMenuBar__UEAAHXZ();
extern "C" void impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z();
extern "C" void impl__SaveState_CMFCMenuBar__UEAAHPEB_WHI_Z();
extern "C" void impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetActiveInGroup_CPane__UEAAXH_Z();
extern "C" void impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z();
extern "C" void impl__SetButtons_CMFCToolBar__UEAAHPEBIHH_Z();
extern "C" void impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z();
extern "C" void impl__SetDragMode_CPane__MEAAXH_Z();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z();
extern "C" void impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z();
extern "C" void impl__ShowPane_CBasePane__UEAAXHHH_Z();
extern "C" void impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z();
extern "C" void impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ();
extern "C" void impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z();
extern "C" void impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__TranslateChar_CMFCToolBar__UEAAHI_Z();
extern "C" void impl__UndockPane_CPane__UEAAXH_Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CBasePane__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CMFCToolBar__MEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CMFCToolBar__MEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMFCMenuBar__UEAA_XZ(void*);
static void* MS_ABI CMFCMenuBar_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCMenuBar__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCMenuBar[274] = {
    (void*)&impl__GetRuntimeClass_CMFCMenuBar__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x8ad40
    (void*)&CMFCMenuBar_DeletingDtor,   // 1 +0x8 CMFCMenuBar::~CMFCMenuBar() [vector deleting]
    (void*)&impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x153070
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCMenuBar__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x8af10
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CMFCMenuBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x8c000
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0xcf60
    (void*)&impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z,   // 41 +0x148 0x15a320
    (void*)&impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x15a350
    (void*)&impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0xcff0
    (void*)&impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0xd660
    (void*)&impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0xd0d0
    (void*)&impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0xd1b0
    (void*)&impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0xd230
    (void*)&impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0xd2d0
    (void*)&impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x3a60
    (void*)&impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0xd380
    (void*)&impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0xd360
    (void*)&impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0xd360
    (void*)&impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0xd420
    (void*)&impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0xd4a0
    (void*)&impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0xd4f0
    (void*)&impl__accNavigate_CMFCToolBar__MEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x15a3e0
    (void*)&impl__accHitTest_CMFCToolBar__MEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x15a250
    (void*)&impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x15a4a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CMFCToolBar__MEAAH_K_J_Z,   // 63 +0x1f8 0x154a60
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCMenuBar__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x8cf20
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&in_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CBasePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&in_23a50,   // 94 +0x2f0 inline RVA 0x23a50 BOOL CMFCToolBar::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&in_71e0,   // 96 +0x300 inline RVA 0x71e0 BOOL CPane::IsResizable() const
    (void*)&impl__IsVisible_CBasePane__UEBAHXZ,   // 97 +0x308 0xb310
    (void*)&in_8730,   // 98 +0x310 inline RVA 0x8730 BOOL CBasePane::DoesAllowDynInsertBefore() const
    (void*)&in_71e0,   // 99 +0x318 inline RVA 0x71e0 BOOL CBasePane::CanAcceptPane(const CBasePane *) const
    (void*)&in_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&in_71e0,   // 101 +0x328 inline RVA 0x71e0 BOOL CBasePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&in_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&in_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&in_71e0,   // 107 +0x358 inline RVA 0x71e0 int CBasePane::GetCaptionHeight() const
    (void*)&in_71e0,   // 108 +0x360 inline RVA 0x71e0 BOOL CPane::IsInFloatingMultiPaneFrameWnd() const
    (void*)&in_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&in_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&in_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&in_3a60,   // 112 +0x380 inline RVA 0x3a60 AFX_DOCK_TYPE CMFCBaseToolBar::GetDockingMode() const
    (void*)&in_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&in_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&in_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&in_71e0,   // 116 +0x3a0 inline RVA 0x71e0 BOOL CMFCMenuBar::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&in_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&in_8800,   // 119 +0x3b8 inline RVA 0x8800 BOOL CBasePane::CanAutoHide() const
    (void*)&in_71e0,   // 120 +0x3c0 inline RVA 0x71e0 BOOL CMFCToolBar::CanFocus() const
    (void*)&in_71e0,   // 121 +0x3c8 inline RVA 0x71e0 BOOL CBasePane::IsAutoHideMode() const
    (void*)&in_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&in_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&in_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&impl__EnableDocking_CMFCToolBar__UEAAXK_Z,   // 125 +0x3e8 0x15a600
    (void*)&in_27d0,   // 126 +0x3f0 inline RVA 0x27d0 void CBasePane::EnableGripper(BOOL)
    (void*)&in_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&in_71e0,   // 130 +0x410 inline RVA 0x71e0 BOOL CPane::DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL)
    (void*)&in_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z,   // 132 +0x420 0x154c40
    (void*)&impl__AdjustLayout_CMFCToolBar__UEAAXXZ,   // 133 +0x428 0x156ff0
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&in_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z,   // 137 +0x448 0x15a140
    (void*)&impl__OnAfterChangeParent_CMFCBaseToolBar__UEAAXPEAVCWnd___Z,   // 138 +0x450 0x27d0
    (void*)&impl__ShowPane_CBasePane__UEAAXHHH_Z,   // 139 +0x458 0xbf90
    (void*)&impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z,   // 140 +0x460 0xb3e0
    (void*)&impl__LoadState_CMFCMenuBar__UEAAHPEB_WHI_Z,   // 141 +0x468 0x8c1f0
    (void*)&impl__SaveState_CMFCMenuBar__UEAAHPEB_WHI_Z,   // 142 +0x470 0x8c600
    (void*)&impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z,   // 143 +0x478 0xb500
    (void*)&impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z,   // 144 +0x480 0xb620
    (void*)&impl__CopyState_CBasePane__UEAAXPEAV1__Z,   // 145 +0x488 0xcdc0
    (void*)&impl__UndockPane_CPane__UEAAXH_Z,   // 146 +0x490 0xa2440
    (void*)&impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z,   // 147 +0x498 0x151c80
    (void*)&impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z,   // 148 +0x4a0 0xced0
    (void*)&in_3a60,   // 149 +0x4a8 inline RVA 0x3a60 BOOL CBasePane::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z,   // 151 +0x4b8 0x15a190
    (void*)&in_3a60,   // 152 +0x4c0 inline RVA 0x3a60 BOOL CBasePane::IsAccessibilityCompatible()
    (void*)&impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z,   // 153 +0x4c8 0x15a560
    (void*)&impl__CalcFixedLayout_CMFCMenuBar__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x8d210
    (void*)&impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0x14f290
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&in_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&in_1c740,   // 158 +0x4f0 inline RVA 0x1c740 void CMFCBaseToolBar::GetMinSize(CSize &) const
    (void*)&in_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&in_8a940,   // 160 +0x500 inline RVA 0x8a940 int CMFCMenuBar::GetAvailableExpandSize() const
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&in_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&in_71e0,   // 164 +0x520 inline RVA 0x71e0 BOOL CMFCMenuBar::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&in_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&in_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z,   // 171 +0x558 0x154f90
    (void*)&impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z,   // 172 +0x560 0xa0b80
    (void*)&impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z,   // 173 +0x568 0xa0cf0
    (void*)&in_88f0,   // 174 +0x570 inline RVA 0x88f0 CPane *CPane::DockPaneStandard(BOOL &)
    (void*)&impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z,   // 175 +0x578 0xa1150
    (void*)&impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z,   // 176 +0x580 0xa2290
    (void*)&impl__OnProcessDblClk_CPane__UEAAXXZ,   // 177 +0x588 0xa1ac0
    (void*)&impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z,   // 178 +0x590 0x3a60
    (void*)&impl__OnAfterFloat_CMFCToolBar__MEAAXXZ,   // 179 +0x598 0x15a030
    (void*)&impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 180 +0x5a0 0x9f4f0
    (void*)&impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 181 +0x5a8 0x9f540
    (void*)&impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z,   // 182 +0x5b0 0xa0fd0
    (void*)&impl__AdjustSizeImmediate_CPane__UEAAXH_Z,   // 183 +0x5b8 0xa24a0
    (void*)&in_27d0,   // 184 +0x5c0 inline RVA 0x27d0 void CPane::ToggleAutoHide()
    (void*)&impl__OnPressCloseButton_CPane__UEAAXXZ,   // 185 +0x5c8 0xa3010
    (void*)&impl__ConvertToTabbedDocument_CPane__UEAAXH_Z,   // 186 +0x5d0 0x27d0
    (void*)&in_71e0,   // 187 +0x5d8 inline RVA 0x71e0 BOOL CMFCBaseToolBar::OnShowControlBarMenu(CPoint)
    (void*)&in_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&in_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&impl__OnContinueMoving_CPane__MEAAXXZ,   // 190 +0x5f0 0xa0410
    (void*)&in_27d0,   // 191 +0x5f8 inline RVA 0x27d0 void CPane::OnDrawDragRect(LPCRECT, LPCRECT)
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x15a0a0
    (void*)&in_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
    (void*)&impl__OnAfterStretch_CMFCBaseToolBar__MEAAXH_Z,   // 195 +0x618 0x1c860
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x9ff80
    (void*)&impl__EnterDragMode_CPane__MEAAXH_Z,   // 199 +0x638 0x9f960
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ,   // 201 +0x648 0x9fa30
    (void*)&impl__Create_CMFCMenuBar__UEAAHPEAVCWnd__KI_Z,   // 202 +0x650 0x8d1c0
    (void*)&impl__CreateEx_CMFCMenuBar__UEAAHPEAVCWnd__KKVCRect__I_Z,   // 203 +0x658 0x8d1d0
    (void*)&impl__ResetImages_CMFCMenuBar__MEAAXXZ,   // 204 +0x660 0x8c860
    (void*)&impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z,   // 205 +0x668 0x14e2b0
    (void*)&impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z,   // 206 +0x670 0x14e300
    (void*)&impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z,   // 207 +0x678 0x14e360
    (void*)&impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z,   // 208 +0x680 0x14e650
    (void*)&impl__SetButtons_CMFCToolBar__UEAAHPEBIHH_Z,   // 209 +0x688 0x14de90
    (void*)&impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z,   // 210 +0x690 0x14eac0
    (void*)&impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z,   // 211 +0x698 0x14e940
    (void*)&impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z,   // 212 +0x6a0 0x14ebb0
    (void*)&impl__RemoveButton_CMFCToolBar__UEAAHH_Z,   // 213 +0x6a8 0x14ecf0
    (void*)&impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ,   // 214 +0x6b0 0x14ec50
    (void*)&impl__GetRowHeight_CMFCMenuBar__UEBAHXZ,   // 215 +0x6b8 0x8d260
    (void*)&in_8a900,   // 216 +0x6c0 inline RVA 0x8a900 int CMFCMenuBar::GetColumnWidth() const
    (void*)&in_71e0,   // 217 +0x6c8 inline RVA 0x71e0 BOOL CMFCMenuBar::IsButtonExtraSizeAvailable() const
    (void*)&impl__Deactivate_CMFCToolBar__UEAAXXZ,   // 218 +0x6d0 0x157fc0
    (void*)&impl__RestoreFocus_CMFCToolBar__UEAAXXZ,   // 219 +0x6d8 0x158720
    (void*)&in_23a40,   // 220 +0x6e0 inline RVA 0x23a40 BOOL CMFCToolBar::IsResourceChanged() const
    (void*)&impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 221 +0x6e8 0x14ef30
    (void*)&impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 222 +0x6f0 0x14ef70
    (void*)&impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z,   // 223 +0x6f8 0x14f040
    (void*)&in_71e0,   // 224 +0x700 inline RVA 0x71e0 BOOL CMFCMenuBar::AllowChangeTextLabels() const
    (void*)&in_3a60,   // 225 +0x708 inline RVA 0x3a60 BOOL CMFCToolBar::OnBeforeRemoveButton(CMFCToolBarButton *, DROPEFFECT)
    (void*)&impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z,   // 226 +0x710 0x153880
    (void*)&in_3a60,   // 227 +0x718 inline RVA 0x3a60 BOOL CMFCMenuBar::CanBeRestored() const
    (void*)&impl__RestoreOriginalState_CMFCMenuBar__UEAAHXZ,   // 228 +0x720 0x8ca30
    (void*)&in_27d0,   // 229 +0x728 inline RVA 0x27d0 void CMFCToolBar::OnReset()
    (void*)&impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z,   // 230 +0x730 0x150390
    (void*)&impl__TranslateChar_CMFCToolBar__UEAAHI_Z,   // 231 +0x738 0x159570
    (void*)&impl__PrevMenu_CMFCToolBar__UEAAHXZ,   // 232 +0x740 0x157ae0
    (void*)&impl__NextMenu_CMFCToolBar__UEAAHXZ,   // 233 +0x748 0x157c30
    (void*)&impl__OnSetDefaultButtonText_CMFCMenuBar__UEAAHPEAVCMFCToolBarButton___Z,   // 234 +0x750 0x8d370
    (void*)&in_27d0,   // 235 +0x758 inline RVA 0x27d0 void CMFCToolBar::OnFillBackground(CDC *)
    (void*)&impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ,   // 236 +0x760 0x15b360
    (void*)&impl__OnUserToolTip_CMFCToolBar__UEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 237 +0x768 0x159370
    (void*)&impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z,   // 238 +0x770 0x8d580
    (void*)&impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ,   // 239 +0x778 0x15b6d0
    (void*)&impl__CalcLayout_CMFCMenuBar__UEAA_AVCSize__KH_Z,   // 240 +0x780 0x8b480
    (void*)&impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z,   // 241 +0x788 0x14fd00
    (void*)&impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z,   // 242 +0x790 0x152db0
    (void*)&in_5cbd0,   // 243 +0x798 inline RVA 0x5cbd0 CWnd *CMFCToolBar::GetCommandTarget() const
    (void*)&impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ,   // 244 +0x7a0 0x15ba50
    (void*)&impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z,   // 245 +0x7a8 0x152520
    (void*)&impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 246 +0x7b0 0x152250
    (void*)&impl__OnDragLeave_CMFCToolBar__MEAAXXZ,   // 247 +0x7b8 0x152290
    (void*)&impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 248 +0x7c0 0x152340
    (void*)&impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z,   // 249 +0x7c8 0x154b80
    (void*)&impl__FindDropIndex_CMFCMenuBar__MEBAHVCPoint__AEAVCRect___Z,   // 250 +0x7d0 0x8d4c0
    (void*)&impl__AdjustLocations_CMFCMenuBar__UEAAXXZ,   // 251 +0x7d8 0x8bd40
    (void*)&impl__OnSendCommand_CMFCMenuBar__UEAAHPEBVCMFCToolBarButton___Z,   // 252 +0x7e0 0x8bf50
    (void*)&in_71e0,   // 253 +0x7e8 inline RVA 0x71e0 BOOL CMFCToolBar::AllowSelectDisabled() const
    (void*)&in_3a60,   // 254 +0x7f0 inline RVA 0x3a60 BOOL CMFCToolBar::AllowShowOnList() const
    (void*)&in_71e0,   // 255 +0x7f8 inline RVA 0x71e0 BOOL CMFCToolBar::AlwaysSaveSelection() const
    (void*)&impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z,   // 256 +0x800 0x1561a0
    (void*)&impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z,   // 257 +0x808 0x1561f0
    (void*)&in_71e0,   // 258 +0x810 inline RVA 0x71e0 BOOL CMFCToolBar::OnKey(UINT)
    (void*)&impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z,   // 259 +0x818 0x156490
    (void*)&impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z,   // 260 +0x820 0x157550
    (void*)&impl__IsPureMenuButton_CMFCMenuBar__MEBAHPEAVCMFCToolBarButton___Z,   // 261 +0x828 0x8e0b0
    (void*)&impl__OnCalcSeparatorRect_CMFCToolBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z,   // 262 +0x830 0x15ac70
    (void*)&impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z,   // 263 +0x838 0x155fd0
    (void*)&impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z,   // 264 +0x840 0x1566f0
    (void*)&impl__CalcMaxButtonHeight_CMFCMenuBar__UEAAHXZ,   // 265 +0x848 0x8dc70
    (void*)&in_3a60,   // 266 +0x850 inline RVA 0x3a60 BOOL CMFCToolBar::AllowAltCustomization() const
    (void*)&impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ,   // 267 +0x858 0x154260
    (void*)&impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z,   // 268 +0x860 0x15a620
    (void*)&impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z,   // 269 +0x868 0x15a660
    (void*)&impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z,   // 270 +0x870 0x159950
    (void*)&impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z,   // 271 +0x878 0x8af20
    (void*)&impl__BuildOrigItems_CMFCMenuBar__MEAAHI_Z,   // 272 +0x880 0x8dd20
    (void*)&in_27d0,   // 273 +0x888 inline RVA 0x27d0 void CMFCMenuBar::OnDefaultMenuLoaded(HMENU)
};

// Retail vftable of CMFCPopupMenuBar: mfc140u RVA 0x2f8fc8, 278 slots.
extern "C" void impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ();
extern "C" void impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z();
extern "C" void impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z();
extern "C" void impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z();
extern "C" void impl__AdjustLayout_CMFCPopupMenuBar__MEAAXXZ();
extern "C" void impl__AdjustLocations_CMFCPopupMenuBar__MEAAXXZ();
extern "C" void impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z();
extern "C" void impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z();
extern "C" void impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ();
extern "C" void impl__CalcSize_CMFCPopupMenuBar__MEAA_AVCSize__H_Z();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CanBeRestored_CMFCToolBar__UEBAHXZ();
extern "C" void impl__CanBeTabbedDocument_CPane__UEBAHXZ();
extern "C" void impl__CanFloat_CBasePane__UEBAHXZ();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__CloseDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__ConvertToTabbedDocument_CPane__UEAAXH_Z();
extern "C" void impl__CopyState_CBasePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CPane__UEAAXPEAV1__Z();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z();
extern "C" void impl__CreateDroppedButton_CMFCPopupMenuBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z();
extern "C" void impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CMFCToolBar__UEAAHPEAVCWnd__KKVCRect__I_Z();
extern "C" void impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CMFCToolBar__UEAAHPEAVCWnd__KI_Z();
extern "C" void impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__Deactivate_CMFCToolBar__UEAAXXZ();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z();
extern "C" void impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z();
extern "C" void impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z();
extern "C" void impl__DrawDragCursor_CMFCPopupMenuBar__MEAAXPEAVCDC___Z();
extern "C" void impl__DrawSeparator_CMFCPopupMenuBar__MEAAXPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__EnableContextMenuItems_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z();
extern "C" void impl__EnableDocking_CMFCToolBar__UEAAXK_Z();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__EnterDragMode_CPane__MEAAXH_Z();
extern "C" void impl__ExportToMenu_CMFCPopupMenuBar__UEBAPEAUHMENU____XZ();
extern "C" void impl__FindDropIndex_CMFCPopupMenuBar__MEBAHVCPoint__AEAVCRect___Z();
extern "C" void impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z();
extern "C" void impl__GetAvailableExpandSize_CPane__UEBAHXZ();
extern "C" void impl__GetAvailableStretchSize_CPane__UEBAHXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetCommandTarget_CMFCPopupMenuBar__MEBAPEAVCWnd__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetCurrentAlignment_CBasePane__UEBAKXZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z();
extern "C" void impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CMFCPopupMenuBar__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z();
extern "C" void impl__GetRowHeight_CMFCToolBar__UEBAHXZ();
extern "C" void impl__GetRuntimeClass_CMFCPopupMenuBar__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__ImportFromMenu_CMFCPopupMenuBar__UEAAHPEAUHMENU____H_Z();
extern "C" void impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z();
extern "C" void impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z();
extern "C" void impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z();
extern "C" void impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z();
extern "C" void impl__IsDocked_CBasePane__UEBAHXZ();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsMDITabbed_CBasePane__UEBAHXZ();
extern "C" void impl__IsTabbed_CPane__UEBAHXZ();
extern "C" void impl__IsVisible_CBasePane__UEBAHXZ();
extern "C" void impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z();
extern "C" void impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z();
extern "C" void impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z();
extern "C" void impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z();
extern "C" void impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z();
extern "C" void impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z();
extern "C" void impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z();
extern "C" void impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z();
extern "C" void impl__NextMenu_CMFCToolBar__UEAAHXZ();
extern "C" void impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z();
extern "C" void impl__OnAfterButtonDelete_CMFCPopupMenuBar__MEAAXXZ();
extern "C" void impl__OnAfterChangeParent_CMFCBaseToolBar__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnAfterFloat_CMFCToolBar__MEAAXXZ();
extern "C" void impl__OnAfterStretch_CMFCBaseToolBar__MEAAXH_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnCalcSeparatorRect_CMFCPopupMenuBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z();
extern "C" void impl__OnChangeHot_CMFCPopupMenuBar__MEAAXH_Z();
extern "C" void impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CMFCToolBar__MEAAH_K_J_Z();
extern "C" void impl__OnContinueMoving_CPane__MEAAXXZ();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z();
extern "C" void impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragLeave_CMFCToolBar__MEAAXXZ();
extern "C" void impl__OnDragOver_CMFCPopupMenuBar__MEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnFillBackground_CMFCPopupMenuBar__MEAAXPEAVCDC___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ();
extern "C" void impl__OnKey_CMFCPopupMenuBar__MEAAHI_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnPressCloseButton_CPane__UEAAXXZ();
extern "C" void impl__OnProcessDblClk_CPane__UEAAXXZ();
extern "C" void impl__OnRTLChanged_CPane__MEAAXH_Z();
extern "C" void impl__OnSendCommand_CMFCPopupMenuBar__MEAAHPEBVCMFCToolBarButton___Z();
extern "C" void impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z();
extern "C" void impl__OnSetDefaultButtonText_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton___Z();
extern "C" void impl__OnToolHitTest_CMFCPopupMenuBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z();
extern "C" void impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__PrevMenu_CMFCToolBar__UEAAHXZ();
extern "C" void impl__RecalcLayout_CPane__UEAAXXZ();
extern "C" void impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ();
extern "C" void impl__RemoveButton_CMFCToolBar__UEAAHH_Z();
extern "C" void impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z();
extern "C" void impl__ResetImages_CMFCToolBar__UEAAXXZ();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__RestoreDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ();
extern "C" void impl__RestoreFocus_CMFCToolBar__UEAAXXZ();
extern "C" void impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ();
extern "C" void impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z();
extern "C" void impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z();
extern "C" void impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetActiveInGroup_CPane__UEAAXH_Z();
extern "C" void impl__SetButtonStyle_CMFCPopupMenuBar__UEAAXHI_Z();
extern "C" void impl__SetButtons_CMFCToolBar__UEAAHPEBIHH_Z();
extern "C" void impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z();
extern "C" void impl__SetDragMode_CPane__MEAAXH_Z();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z();
extern "C" void impl__ShowCommandMessageString_CMFCPopupMenuBar__MEAAXI_Z();
extern "C" void impl__ShowPane_CBasePane__UEAAXHHH_Z();
extern "C" void impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z();
extern "C" void impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ();
extern "C" void impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z();
extern "C" void impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__UndockPane_CPane__UEAAXH_Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CBasePane__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CMFCToolBar__MEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CMFCToolBar__MEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMFCPopupMenuBar__UEAA_XZ(void*);
static void* MS_ABI CMFCPopupMenuBar_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPopupMenuBar__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPopupMenuBar[278] = {
    (void*)&impl__GetRuntimeClass_CMFCPopupMenuBar__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x24500
    (void*)&CMFCPopupMenuBar_DeletingDtor,   // 1 +0x8 CMFCPopupMenuBar::~CMFCPopupMenuBar() [vector deleting]
    (void*)&impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x153070
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCPopupMenuBar__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xbc150
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CMFCPopupMenuBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0xbef60
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0xcf60
    (void*)&impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z,   // 41 +0x148 0x15a320
    (void*)&impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x15a350
    (void*)&impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0xcff0
    (void*)&impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0xd660
    (void*)&impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0xd0d0
    (void*)&impl__get_accRole_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0xbfd70
    (void*)&impl__get_accState_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0xbfdd0
    (void*)&impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0xd2d0
    (void*)&impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x3a60
    (void*)&impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0xd380
    (void*)&impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0xd360
    (void*)&impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0xd360
    (void*)&impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0xd420
    (void*)&impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0xd4a0
    (void*)&impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0xd4f0
    (void*)&impl__accNavigate_CMFCToolBar__MEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x15a3e0
    (void*)&impl__accHitTest_CMFCToolBar__MEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x15a250
    (void*)&impl__accDoDefaultAction_CMFCToolBar__MEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x15a4a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CMFCToolBar__MEAAH_K_J_Z,   // 63 +0x1f8 0x154a60
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z,   // 69 +0x228 0x154940
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&in_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CBasePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&in_23a50,   // 94 +0x2f0 inline RVA 0x23a50 BOOL CMFCToolBar::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&in_71e0,   // 96 +0x300 inline RVA 0x71e0 BOOL CPane::IsResizable() const
    (void*)&impl__IsVisible_CBasePane__UEBAHXZ,   // 97 +0x308 0xb310
    (void*)&in_8730,   // 98 +0x310 inline RVA 0x8730 BOOL CBasePane::DoesAllowDynInsertBefore() const
    (void*)&in_71e0,   // 99 +0x318 inline RVA 0x71e0 BOOL CBasePane::CanAcceptPane(const CBasePane *) const
    (void*)&in_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&in_71e0,   // 101 +0x328 inline RVA 0x71e0 BOOL CBasePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&in_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&in_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&in_71e0,   // 107 +0x358 inline RVA 0x71e0 int CBasePane::GetCaptionHeight() const
    (void*)&in_71e0,   // 108 +0x360 inline RVA 0x71e0 BOOL CPane::IsInFloatingMultiPaneFrameWnd() const
    (void*)&in_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&in_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&in_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&in_3a60,   // 112 +0x380 inline RVA 0x3a60 AFX_DOCK_TYPE CMFCBaseToolBar::GetDockingMode() const
    (void*)&in_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&in_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&in_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&in_23a60,   // 116 +0x3a0 inline RVA 0x23a60 BOOL CMFCToolBar::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&in_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&in_8800,   // 119 +0x3b8 inline RVA 0x8800 BOOL CBasePane::CanAutoHide() const
    (void*)&in_71e0,   // 120 +0x3c0 inline RVA 0x71e0 BOOL CMFCToolBar::CanFocus() const
    (void*)&in_71e0,   // 121 +0x3c8 inline RVA 0x71e0 BOOL CBasePane::IsAutoHideMode() const
    (void*)&in_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&in_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&in_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&impl__EnableDocking_CMFCToolBar__UEAAXK_Z,   // 125 +0x3e8 0x15a600
    (void*)&in_27d0,   // 126 +0x3f0 inline RVA 0x27d0 void CBasePane::EnableGripper(BOOL)
    (void*)&in_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&in_71e0,   // 130 +0x410 inline RVA 0x71e0 BOOL CPane::DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL)
    (void*)&in_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z,   // 132 +0x420 0x154c40
    (void*)&impl__AdjustLayout_CMFCPopupMenuBar__MEAAXXZ,   // 133 +0x428 0xbf770
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&in_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z,   // 137 +0x448 0x15a140
    (void*)&impl__OnAfterChangeParent_CMFCBaseToolBar__UEAAXPEAVCWnd___Z,   // 138 +0x450 0x27d0
    (void*)&impl__ShowPane_CBasePane__UEAAXHHH_Z,   // 139 +0x458 0xbf90
    (void*)&impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z,   // 140 +0x460 0xb3e0
    (void*)&impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z,   // 141 +0x468 0x1539c0
    (void*)&impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z,   // 142 +0x470 0x153510
    (void*)&impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z,   // 143 +0x478 0xb500
    (void*)&impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z,   // 144 +0x480 0xb620
    (void*)&impl__CopyState_CBasePane__UEAAXPEAV1__Z,   // 145 +0x488 0xcdc0
    (void*)&impl__UndockPane_CPane__UEAAXH_Z,   // 146 +0x490 0xa2440
    (void*)&impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z,   // 147 +0x498 0x151c80
    (void*)&impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z,   // 148 +0x4a0 0xced0
    (void*)&in_3a60,   // 149 +0x4a8 inline RVA 0x3a60 BOOL CBasePane::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z,   // 151 +0x4b8 0x15a190
    (void*)&in_3a60,   // 152 +0x4c0 inline RVA 0x3a60 BOOL CBasePane::IsAccessibilityCompatible()
    (void*)&impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z,   // 153 +0x4c8 0x15a560
    (void*)&impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x14f0b0
    (void*)&impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0x14f290
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&in_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&in_1c740,   // 158 +0x4f0 inline RVA 0x1c740 void CMFCBaseToolBar::GetMinSize(CSize &) const
    (void*)&in_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&in_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&in_71e0,   // 164 +0x520 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&in_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&in_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&impl__CalcSize_CMFCPopupMenuBar__MEAA_AVCSize__H_Z,   // 171 +0x558 0xbca50
    (void*)&impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z,   // 172 +0x560 0xa0b80
    (void*)&impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z,   // 173 +0x568 0xa0cf0
    (void*)&in_88f0,   // 174 +0x570 inline RVA 0x88f0 CPane *CPane::DockPaneStandard(BOOL &)
    (void*)&impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z,   // 175 +0x578 0xa1150
    (void*)&impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z,   // 176 +0x580 0xa2290
    (void*)&impl__OnProcessDblClk_CPane__UEAAXXZ,   // 177 +0x588 0xa1ac0
    (void*)&impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z,   // 178 +0x590 0x3a60
    (void*)&impl__OnAfterFloat_CMFCToolBar__MEAAXXZ,   // 179 +0x598 0x15a030
    (void*)&impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 180 +0x5a0 0x9f4f0
    (void*)&impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 181 +0x5a8 0x9f540
    (void*)&impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z,   // 182 +0x5b0 0xa0fd0
    (void*)&in_27d0,   // 183 +0x5b8 inline RVA 0x27d0 void CMFCPopupMenuBar::AdjustSizeImmediate(BOOL)
    (void*)&in_27d0,   // 184 +0x5c0 inline RVA 0x27d0 void CPane::ToggleAutoHide()
    (void*)&impl__OnPressCloseButton_CPane__UEAAXXZ,   // 185 +0x5c8 0xa3010
    (void*)&impl__ConvertToTabbedDocument_CPane__UEAAXH_Z,   // 186 +0x5d0 0x27d0
    (void*)&in_71e0,   // 187 +0x5d8 inline RVA 0x71e0 BOOL CMFCBaseToolBar::OnShowControlBarMenu(CPoint)
    (void*)&in_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&in_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&impl__OnContinueMoving_CPane__MEAAXXZ,   // 190 +0x5f0 0xa0410
    (void*)&in_27d0,   // 191 +0x5f8 inline RVA 0x27d0 void CPane::OnDrawDragRect(LPCRECT, LPCRECT)
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x15a0a0
    (void*)&in_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
    (void*)&impl__OnAfterStretch_CMFCBaseToolBar__MEAAXH_Z,   // 195 +0x618 0x1c860
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x9ff80
    (void*)&impl__EnterDragMode_CPane__MEAAXH_Z,   // 199 +0x638 0x9f960
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ,   // 201 +0x648 0x9fa30
    (void*)&impl__Create_CMFCToolBar__UEAAHPEAVCWnd__KI_Z,   // 202 +0x650 0x14d850
    (void*)&impl__CreateEx_CMFCToolBar__UEAAHPEAVCWnd__KKVCRect__I_Z,   // 203 +0x658 0x14d890
    (void*)&impl__ResetImages_CMFCToolBar__UEAAXXZ,   // 204 +0x660 0x159300
    (void*)&impl__LoadBitmapW_CMFCToolBar__UEAAHIIIHII_Z,   // 205 +0x668 0x14e2b0
    (void*)&impl__LoadToolBar_CMFCToolBar__UEAAHIIIHIII_Z,   // 206 +0x670 0x14e300
    (void*)&impl__LoadBitmapEx_CMFCToolBar__UEAAHAEAVCMFCToolBarInfo__H_Z,   // 207 +0x678 0x14e360
    (void*)&impl__LoadToolBarEx_CMFCToolBar__UEAAHIAEAVCMFCToolBarInfo__H_Z,   // 208 +0x680 0x14e650
    (void*)&impl__SetButtons_CMFCToolBar__UEAAHPEBIHH_Z,   // 209 +0x688 0x14de90
    (void*)&impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z,   // 210 +0x690 0x14eac0
    (void*)&impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z,   // 211 +0x698 0x14e940
    (void*)&impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z,   // 212 +0x6a0 0x14ebb0
    (void*)&impl__RemoveButton_CMFCToolBar__UEAAHH_Z,   // 213 +0x6a8 0x14ecf0
    (void*)&impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ,   // 214 +0x6b0 0x14ec50
    (void*)&impl__GetRowHeight_CMFCToolBar__UEBAHXZ,   // 215 +0x6b8 0x158d10
    (void*)&in_23980,   // 216 +0x6c0 inline RVA 0x23980 int CMFCToolBar::GetColumnWidth() const
    (void*)&in_71e0,   // 217 +0x6c8 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::IsButtonExtraSizeAvailable() const
    (void*)&impl__Deactivate_CMFCToolBar__UEAAXXZ,   // 218 +0x6d0 0x157fc0
    (void*)&impl__RestoreFocus_CMFCToolBar__UEAAXXZ,   // 219 +0x6d8 0x158720
    (void*)&in_23a40,   // 220 +0x6e0 inline RVA 0x23a40 BOOL CMFCToolBar::IsResourceChanged() const
    (void*)&impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 221 +0x6e8 0x14ef30
    (void*)&impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 222 +0x6f0 0x14ef70
    (void*)&impl__SetButtonStyle_CMFCPopupMenuBar__UEAAXHI_Z,   // 223 +0x6f8 0xbf2c0
    (void*)&in_3a60,   // 224 +0x700 inline RVA 0x3a60 BOOL CMFCToolBar::AllowChangeTextLabels() const
    (void*)&in_3a60,   // 225 +0x708 inline RVA 0x3a60 BOOL CMFCToolBar::OnBeforeRemoveButton(CMFCToolBarButton *, DROPEFFECT)
    (void*)&impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z,   // 226 +0x710 0x153880
    (void*)&impl__CanBeRestored_CMFCToolBar__UEBAHXZ,   // 227 +0x718 0x156950
    (void*)&impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ,   // 228 +0x720 0x156520
    (void*)&in_27d0,   // 229 +0x728 inline RVA 0x27d0 void CMFCToolBar::OnReset()
    (void*)&impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z,   // 230 +0x730 0x150390
    (void*)&in_71e0,   // 231 +0x738 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::TranslateChar(UINT)
    (void*)&impl__PrevMenu_CMFCToolBar__UEAAHXZ,   // 232 +0x740 0x157ae0
    (void*)&impl__NextMenu_CMFCToolBar__UEAAHXZ,   // 233 +0x748 0x157c30
    (void*)&impl__OnSetDefaultButtonText_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton___Z,   // 234 +0x750 0xbe990
    (void*)&impl__OnFillBackground_CMFCPopupMenuBar__MEAAXPEAVCDC___Z,   // 235 +0x758 0xbee10
    (void*)&impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ,   // 236 +0x760 0x15b360
    (void*)&in_71e0,   // 237 +0x768 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::OnUserToolTip(CMFCToolBarButton *, CString &) const
    (void*)&impl__OnChangeHot_CMFCPopupMenuBar__MEAAXH_Z,   // 238 +0x770 0xbd940
    (void*)&impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ,   // 239 +0x778 0x15b6d0
    (void*)&impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z,   // 240 +0x780 0x154d70
    (void*)&impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z,   // 241 +0x788 0x14fd00
    (void*)&impl__DrawDragCursor_CMFCPopupMenuBar__MEAAXPEAVCDC___Z,   // 242 +0x790 0xbcda0
    (void*)&impl__GetCommandTarget_CMFCPopupMenuBar__MEBAPEAVCWnd__XZ,   // 243 +0x798 0xbf490
    (void*)&impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ,   // 244 +0x7a0 0x15ba50
    (void*)&impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z,   // 245 +0x7a8 0x152520
    (void*)&impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 246 +0x7b0 0x152250
    (void*)&impl__OnDragLeave_CMFCToolBar__MEAAXXZ,   // 247 +0x7b8 0x152290
    (void*)&impl__OnDragOver_CMFCPopupMenuBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 248 +0x7c0 0xbed80
    (void*)&impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z,   // 249 +0x7c8 0x154b80
    (void*)&impl__FindDropIndex_CMFCPopupMenuBar__MEBAHVCPoint__AEAVCRect___Z,   // 250 +0x7d0 0xbced0
    (void*)&impl__AdjustLocations_CMFCPopupMenuBar__MEAAXXZ,   // 251 +0x7d8 0xbc6c0
    (void*)&impl__OnSendCommand_CMFCPopupMenuBar__MEAAHPEBVCMFCToolBarButton___Z,   // 252 +0x7e0 0xbc160
    (void*)&in_23ac0,   // 253 +0x7e8 inline RVA 0x23ac0 BOOL CMFCPopupMenuBar::AllowSelectDisabled() const
    (void*)&in_71e0,   // 254 +0x7f0 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::AllowShowOnList() const
    (void*)&in_71e0,   // 255 +0x7f8 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::AlwaysSaveSelection() const
    (void*)&impl__DrawSeparator_CMFCPopupMenuBar__MEAAXPEAVCDC__AEBVCRect__H_Z,   // 256 +0x800 0xbc9f0
    (void*)&impl__CreateDroppedButton_CMFCPopupMenuBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z,   // 257 +0x808 0xbcfe0
    (void*)&impl__OnKey_CMFCPopupMenuBar__MEAAHI_Z,   // 258 +0x810 0xbde70
    (void*)&impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z,   // 259 +0x818 0x156490
    (void*)&impl__EnableContextMenuItems_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z,   // 260 +0x820 0xbea20
    (void*)&in_23a70,   // 261 +0x828 inline RVA 0x23a70 BOOL CMFCToolBar::IsPureMenuButton(CMFCToolBarButton *) const
    (void*)&impl__OnCalcSeparatorRect_CMFCPopupMenuBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z,   // 262 +0x830 0xbf8a0
    (void*)&impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z,   // 263 +0x838 0x155fd0
    (void*)&impl__ShowCommandMessageString_CMFCPopupMenuBar__MEAAXI_Z,   // 264 +0x840 0xbfc60
    (void*)&impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ,   // 265 +0x848 0x1590b0
    (void*)&in_71e0,   // 266 +0x850 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::AllowAltCustomization() const
    (void*)&impl__OnAfterButtonDelete_CMFCPopupMenuBar__MEAAXXZ,   // 267 +0x858 0xbf930
    (void*)&impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z,   // 268 +0x860 0x15a620
    (void*)&impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z,   // 269 +0x868 0x15a660
    (void*)&impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z,   // 270 +0x870 0x159950
    (void*)&in_23a80,   // 271 +0x878 inline RVA 0x23a80 CSize CMFCPopupMenuBar::GetCurrentMenuImageSize() const
    (void*)&impl__ImportFromMenu_CMFCPopupMenuBar__UEAAHPEAUHMENU____H_Z,   // 272 +0x880 0xbd100
    (void*)&impl__ExportToMenu_CMFCPopupMenuBar__UEBAPEAUHMENU____XZ,   // 273 +0x888 0xbd7b0
    (void*)&impl__CloseDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ,   // 274 +0x890 0xbf500
    (void*)&impl__RestoreDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ,   // 275 +0x898 0xbf550
    (void*)&in_71e0,   // 276 +0x8a0 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::IsRibbonPanel() const
    (void*)&in_71e0,   // 277 +0x8a8 inline RVA 0x71e0 BOOL CMFCPopupMenuBar::IsRibbonPanelInRegularMode() const
};

// Retail vftable of CMFCPopupMenu: mfc140u RVA 0x2f85b0, 135 slots.
extern "C" void impl__ActivateFrame_CFrameWnd__UEAAXH_Z();
extern "C" void impl__BeginModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CMiniFrameWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateTearOffBar_CMFCPopupMenu__MEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z();
extern "C" void impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z();
extern "C" void impl__Create_CMFCPopupMenu__UEAAHPEAVCWnd__HHPEAUHMENU____HH_Z();
extern "C" void impl__Create_CMiniFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DelayUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z();
extern "C" void impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EndModalState_CFrameWnd__UEAAXXZ();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__ExitHelpMode_CFrameWnd__UEAAXXZ();
extern "C" void impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ();
extern "C" void impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ();
extern "C" void impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenuBarState_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ();
extern "C" void impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ();
extern "C" void impl__GetMessageMap_CMFCPopupMenu__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetParentArea_CMFCPopupMenu__UEAAPEAVCWnd__AEAVCRect___Z();
extern "C" void impl__GetRuntimeClass_CMFCPopupMenu__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ();
extern "C" void impl__IsFrameWnd_CFrameWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ();
extern "C" void impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ();
extern "C" void impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z();
extern "C" void impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CMFCPopupMenu__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CFrameWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnHideMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnNotify_CMFCPopupMenu__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnSetPreviewMode_CFrameWnd__UEAAXHPEAUCPrintPreviewState___Z();
extern "C" void impl__OnShowMenuBar_CFrameWnd__MEAAXXZ();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z();
extern "C" void impl__OnUpdateFrameTitle_CFrameWnd__UEAAXH_Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CMiniFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCPopupMenu__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SaveState_CMFCPopupMenu__UEAAXXZ();
extern "C" void impl__SetMenuBarState_CFrameWnd__UEAAHK_Z();
extern "C" void impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z();
extern "C" void impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CMFCPopupMenu__MEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CMFCPopupMenu__MEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMFCPopupMenu__UEAA_XZ(void*);
static void* MS_ABI CMFCPopupMenu_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPopupMenu__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPopupMenu[135] = {
    (void*)&impl__GetRuntimeClass_CMFCPopupMenu__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x2e680
    (void*)&CMFCPopupMenu_DeletingDtor,   // 1 +0x8 CMFCPopupMenu::~CMFCPopupMenu() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CMFCPopupMenu__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0xb9740
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCPopupMenu__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xb5340
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CMiniFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x2a8f20
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CFrameWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x2a1060
    (void*)&impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x2a10a0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CMFCPopupMenu__MEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0xbbc20
    (void*)&impl__get_accChildCount_CMFCPopupMenu__MEAAJPEAJ_Z,   // 41 +0x148 0xbbca0
    (void*)&impl__get_accChild_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0xbbd00
    (void*)&impl__get_accName_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0xbbb00
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0xbbd90
    (void*)&impl__get_accState_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0xbbe30
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CFrameWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x29d2f0
    (void*)&impl__OnNotify_CMFCPopupMenu__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0xba740
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&impl__BeginModalState_CFrameWnd__UEAAXXZ,   // 67 +0x218 0x29d3d0
    (void*)&impl__EndModalState_CFrameWnd__UEAAXXZ,   // 68 +0x220 0x29d560
    (void*)&impl__PreTranslateMessage_CMFCPopupMenu__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0xba650
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ,   // 74 +0x250 0xb6f90
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CFrameWnd__UEBAHXZ,   // 86 +0x2b0 0x3a60
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z,   // 91 +0x2d8 0x29d920
    (void*)&impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z,   // 92 +0x2e0 0x29dd00
    (void*)&impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ,   // 93 +0x2e8 0x29ede0
    (void*)&impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ,   // 94 +0x2f0 0x10130
    (void*)&impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x1e2460
    (void*)&impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z,   // 96 +0x300 0xb5b50
    (void*)&impl__ActivateFrame_CFrameWnd__UEAAXH_Z,   // 97 +0x308 0x2a0dc0
    (void*)&in_29340,   // 98 +0x310 inline RVA 0x29340 UINT CFrameWnd::GetTrackingID()
    (void*)&impl__SetMenuBarVisibility_CFrameWnd__UEAAXK_Z,   // 99 +0x318 0x2a0f00
    (void*)&impl__GetMenuBarVisibility_CFrameWnd__UEBAKXZ,   // 100 +0x320 0x2a0f60
    (void*)&impl__SetMenuBarState_CFrameWnd__UEAAHK_Z,   // 101 +0x328 0x2a0f70
    (void*)&impl__GetMenuBarState_CFrameWnd__UEBAKXZ,   // 102 +0x330 0x2a1000
    (void*)&impl__OnSetPreviewMode_CFrameWnd__UEAAXHPEAUCPrintPreviewState___Z,   // 103 +0x338 0x29fe10
    (void*)&impl__GetMessageBar_CFrameWnd__UEAAPEAVCWnd__XZ,   // 104 +0x340 0x29f590
    (void*)&impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z,   // 105 +0x348 0x2a03a0
    (void*)&impl__OnCreateClient_CFrameWnd__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z,   // 106 +0x350 0x29db40
    (void*)&impl__OnUpdateFrameTitle_CFrameWnd__UEAAXH_Z,   // 107 +0x358 0x29fbc0
    (void*)&impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z,   // 108 +0x360 0x29dec0
    (void*)&impl__GetDefaultAccelerator_CFrameWnd__UEAAPEAUHACCEL____XZ,   // 109 +0x368 0x29ce60
    (void*)&impl__DelayUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z,   // 110 +0x370 0x2a0130
    (void*)&impl__ExitHelpMode_CFrameWnd__UEAAXXZ,   // 111 +0x378 0x29d140
    (void*)&impl__OnShowMenuBar_CFrameWnd__MEAAXXZ,   // 112 +0x380 0x27d0
    (void*)&impl__OnHideMenuBar_CFrameWnd__MEAAXXZ,   // 113 +0x388 0x27d0
    (void*)&impl__Create_CMiniFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z,   // 114 +0x390 0x2a8de0
    (void*)&impl__CreateEx_CMiniFrameWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z,   // 115 +0x398 0x2a8e20
    (void*)&in_34cf0,   // 116 +0x3a0 inline RVA 0x34cf0 CMFCPopupMenuBar *CMFCPopupMenu::GetMenuBar()
    (void*)&in_27f30,   // 117 +0x3a8 inline RVA 0x27f30 BOOL CMFCPopupMenu::InCommand()
    (void*)&in_27f60,   // 118 +0x3b0 inline RVA 0x27f60 BOOL CMFCPopupMenu::IsIdle() const
    (void*)&impl__GetParentArea_CMFCPopupMenu__UEAAPEAVCWnd__AEAVCRect___Z,   // 119 +0x3b8 0xbb3a0
    (void*)&in_71e0,   // 120 +0x3c0 inline RVA 0x71e0 BOOL CMFCPopupMenu::IsAlwaysClose() const
    (void*)&in_3a60,   // 121 +0x3c8 inline RVA 0x3a60 BOOL CMFCPopupMenu::DefaultMouseClickOnClose() const
    (void*)&impl__SaveState_CMFCPopupMenu__UEAAXXZ,   // 122 +0x3d0 0xb6ff0
    (void*)&impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ,   // 123 +0x3d8 0xb8010
    (void*)&impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ,   // 124 +0x3e0 0xb8040
    (void*)&impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z,   // 125 +0x3e8 0xb8b20
    (void*)&impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z,   // 126 +0x3f0 0xb91a0
    (void*)&impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ,   // 127 +0x3f8 0xb8320
    (void*)&impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z,   // 128 +0x400 0xb9dd0
    (void*)&impl__CreateTearOffBar_CMFCPopupMenu__MEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z,   // 129 +0x408 0xba230
    (void*)&in_27d0,   // 130 +0x410 inline RVA 0x27d0 void CMFCPopupMenu::OnChooseItem(UINT)
    (void*)&in_27d0,   // 131 +0x418 inline RVA 0x27d0 void CMFCPopupMenu::OnChangeHot(int)
    (void*)&in_71e0,   // 132 +0x420 inline RVA 0x71e0 BOOL CMFCPopupMenu::IsRibbonMiniToolBar() const
    (void*)&impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ,   // 133 +0x428 0xbb420
    (void*)&impl__Create_CMFCPopupMenu__UEAAHPEAVCWnd__HHPEAUHMENU____HH_Z,   // 134 +0x430 0xb5350
};

// Retail vftable of CMFCToolBarMenuButtonsButton: mfc140u RVA 0x3186f8, 53 slots.
extern "C" void impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z();
extern "C" void impl__CopyFrom_CMFCToolBarMenuButtonsButton__UEAAXAEBVCMFCToolBarButton___Z();
extern "C" void impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetAccCount_CMFCToolBarButton__UEAAHXZ();
extern "C" void impl__GetRuntimeClass_CMFCToolBarMenuButtonsButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__OnCalculateSize_CMFCToolBarMenuButtonsButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z();
extern "C" void impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__OnDraw_CMFCToolBarMenuButtonsButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z();
extern "C" void impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z();
extern "C" void impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z();
extern "C" void impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ();
extern "C" void impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void impl__SetImage_CMFCToolBarButton__UEAAXH_Z();
extern "C" void MS_ABI impl___1CMFCToolBarMenuButtonsButton__UEAA_XZ(void*);
static void* MS_ABI CMFCToolBarMenuButtonsButton_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCToolBarMenuButtonsButton__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCToolBarMenuButtonsButton[53] = {
    (void*)&impl__GetRuntimeClass_CMFCToolBarMenuButtonsButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1762f0
    (void*)&CMFCToolBarMenuButtonsButton_DeletingDtor,   // 1 +0x8 CMFCToolBarMenuButtonsButton::~CMFCToolBarMenuButtonsButton() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CMFCToolBarMenuButtonsButton::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z,   // 5 +0x28 0x15d900
    (void*)&in_3a60,   // 6 +0x30 inline RVA 0x3a60 BOOL CMFCToolBarButton::CanBeDropped(CMFCToolBar *)
    (void*)&impl__CopyFrom_CMFCToolBarMenuButtonsButton__UEAAXAEBVCMFCToolBarButton___Z,   // 7 +0x38 0x176440
    (void*)&impl__OnDraw_CMFCToolBarMenuButtonsButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z,   // 8 +0x40 0x1763d0
    (void*)&impl__OnCalculateSize_CMFCToolBarMenuButtonsButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z,   // 9 +0x48 0xd7db0
    (void*)&in_71e0,   // 10 +0x50 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnClick(CWnd *, BOOL)
    (void*)&in_71e0,   // 11 +0x58 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnClickUp()
    (void*)&impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z,   // 12 +0x60 0x15e570
    (void*)&impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z,   // 13 +0x68 0x15e140
    (void*)&in_27d0,   // 14 +0x70 inline RVA 0x27d0 void CMFCToolBarButton::OnMove()
    (void*)&in_27d0,   // 15 +0x78 inline RVA 0x27d0 void CMFCToolBarButton::OnSize(int)
    (void*)&in_71e0,   // 16 +0x80 inline RVA 0x71e0 HWND CMFCToolBarButton::GetHwnd()
    (void*)&in_71e0,   // 17 +0x88 inline RVA 0x71e0 BOOL CMFCToolBarButton::CanBeStretched() const
    (void*)&in_71e0,   // 18 +0x90 inline RVA 0x71e0 BOOL CMFCToolBarButton::NotifyCommand(int)
    (void*)&in_27d0,   // 19 +0x98 inline RVA 0x27d0 void CMFCToolBarButton::OnAddToCustomizePage()
    (void*)&in_71e0,   // 20 +0xa0 inline RVA 0x71e0 HBRUSH CMFCToolBarButton::OnCtlColor(CDC *, UINT)
    (void*)&in_27d0,   // 21 +0xa8 inline RVA 0x27d0 void CMFCToolBarButton::OnDblClk(CWnd *)
    (void*)&in_71e0,   // 22 +0xb0 inline RVA 0x71e0 BOOL CMFCToolBarMenuButtonsButton::CanBeStored() const
    (void*)&in_71e0,   // 23 +0xb8 inline RVA 0x71e0 BOOL CMFCToolBarMenuButtonsButton::HaveHotBorder() const
    (void*)&in_27d0,   // 24 +0xc0 inline RVA 0x27d0 void CMFCToolBarButton::OnCancelMode()
    (void*)&in_27d0,   // 25 +0xc8 inline RVA 0x27d0 void CMFCToolBarButton::OnGlobalFontsChanged()
    (void*)&in_23760,   // 26 +0xd0 inline RVA 0x23760 BOOL CMFCToolBarButton::IsEditable() const
    (void*)&in_71e0,   // 27 +0xd8 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnContextHelp(CWnd *)
    (void*)&in_71e0,   // 28 +0xe0 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnCustomizeMenu(CMenu *)
    (void*)&impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z,   // 29 +0xe8 0x15db10
    (void*)&in_71e0,   // 30 +0xf0 inline RVA 0x71e0 BOOL CMFCToolBarButton::IsDroppedDown() const
    (void*)&in_3a60,   // 31 +0xf8 inline RVA 0x3a60 BOOL CMFCToolBarButton::OnBeforeDrag() const
    (void*)&in_3a60,   // 32 +0x100 inline RVA 0x3a60 BOOL CMFCToolBarButton::OnBeforeDrop(CMFCToolBar *)
    (void*)&impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z,   // 33 +0x108 0x15e070
    (void*)&in_27d0,   // 34 +0x110 inline RVA 0x27d0 void CMFCToolBarButton::SaveBarState()
    (void*)&in_27d0,   // 35 +0x118 inline RVA 0x27d0 void CMFCToolBarButton::OnShow(BOOL)
    (void*)&in_237d0,   // 36 +0x120 inline RVA 0x237d0 const CRect CMFCToolBarButton::GetInvalidateRect() const
    (void*)&in_237e0,   // 37 +0x128 inline RVA 0x237e0 void CMFCToolBarButton::SetStyle(UINT)
    (void*)&impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ,   // 38 +0x130 0x15e3b0
    (void*)&impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z,   // 39 +0x138 0x15e560
    (void*)&in_237f0,   // 40 +0x140 inline RVA 0x237f0 void CMFCToolBarButton::EnableWindow(BOOL)
    (void*)&in_23840,   // 41 +0x148 inline RVA 0x23840 BOOL CMFCToolBarButton::IsWindowVisible()
    (void*)&in_238a0,   // 42 +0x150 inline RVA 0x238a0 BOOL CMFCToolBarButton::IsOwnerOf(HWND)
    (void*)&in_23920,   // 43 +0x158 inline RVA 0x23920 BOOL CMFCToolBarButton::HasFocus() const
    (void*)&in_71e0,   // 44 +0x160 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnGetCustomToolTipText(CString &)
    (void*)&in_71e0,   // 45 +0x168 inline RVA 0x71e0 BOOL CMFCToolBarButton::OnUpdateToolTip(CWnd *, int, CToolTipCtrl &, CString &)
    (void*)&impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ,   // 46 +0x170 0x15e5d0
    (void*)&impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ,   // 47 +0x178 0x15e680
    (void*)&impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z,   // 48 +0x180 0x15e730
    (void*)&impl__GetAccCount_CMFCToolBarButton__UEAAHXZ,   // 49 +0x188 0x15eab0
    (void*)&impl__SetImage_CMFCToolBarButton__UEAAXH_Z,   // 50 +0x190 0x15da20
    (void*)&in_27d0,   // 51 +0x198 inline RVA 0x27d0 void CMFCToolBarButton::SetRadio()
    (void*)&in_23970,   // 52 +0x1a0 inline RVA 0x23970 BOOL CMFCToolBarButton::IsExtraSize() const
};

// Retail vftable of CGlobalUtils: mfc140u RVA 0x2ea3b8, 1 slots.
extern "C" void MS_ABI impl___1CGlobalUtils__UEAA_XZ(void*);
static void* MS_ABI CGlobalUtils_DeletingDtor(void* p, unsigned int flags) { impl___1CGlobalUtils__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CGlobalUtils[1] = {
    (void*)&CGlobalUtils_DeletingDtor,   // 0 +0x0 CGlobalUtils::~CGlobalUtils() [vector deleting]
};

// Retail vftable of CMDIClientAreaWnd: mfc140u RVA 0x2ed5a8, 92 slots.
extern "C" void impl__CalcWindowRect_CMDIClientAreaWnd__MEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CMDIClientAreaWnd__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMDIClientAreaWnd__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CMDIClientAreaWnd__MEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__Serialize_CMDIClientAreaWnd__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMDIClientAreaWnd__UEAA_XZ(void*);
static void* MS_ABI CMDIClientAreaWnd_DeletingDtor(void* p, unsigned int flags) { impl___1CMDIClientAreaWnd__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMDIClientAreaWnd[92] = {
    (void*)&impl__GetRuntimeClass_CMDIClientAreaWnd__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x7c430
    (void*)&CMDIClientAreaWnd_DeletingDtor,   // 1 +0x8 CMDIClientAreaWnd::~CMDIClientAreaWnd() [vector deleting]
    (void*)&impl__Serialize_CMDIClientAreaWnd__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x82ac0
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMDIClientAreaWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x7d300
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CMDIClientAreaWnd__MEAAXXZ,   // 22 +0xb0 0x7e720
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CMDIClientAreaWnd__MEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x7d900
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__CreateTabGroup_CMDIClientAreaWnd__UEAAPEAVCMFCTabCtrl__PEAV2__Z,   // 91 +0x2d8 0x7e740
};

// Retail vftable of CMDITabProxyWnd: mfc140u RVA 0x2ed8c0, 91 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CMDITabProxyWnd__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMDITabProxyWnd__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMDITabProxyWnd__UEAA_XZ(void*);
static void* MS_ABI CMDITabProxyWnd_DeletingDtor(void* p, unsigned int flags) { impl___1CMDITabProxyWnd__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMDITabProxyWnd[91] = {
    (void*)&impl__GetRuntimeClass_CMDITabProxyWnd__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x86b90
    (void*)&CMDITabProxyWnd_DeletingDtor,   // 1 +0x8 CMDITabProxyWnd::~CMDITabProxyWnd() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMDITabProxyWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x86ba0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
};

// Retail vftable of CUserTool: mfc140u RVA 0x31c008, 9 slots.
extern "C" void impl__DeleteIcon_CUserTool__MEAAXXZ();
extern "C" void impl__GetRuntimeClass_CUserTool__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Invoke_CUserTool__UEAAHXZ();
extern "C" void impl__LoadDefaultIcon_CUserTool__MEAAPEAUHICON____XZ();
extern "C" void impl__Serialize_CUserTool__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetToolIcon_CUserTool__UEAAPEAUHICON____XZ();
extern "C" void MS_ABI impl___1CUserTool__UEAA_XZ(void*);
static void* MS_ABI CUserTool_DeletingDtor(void* p, unsigned int flags) { impl___1CUserTool__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CUserTool[9] = {
    (void*)&impl__GetRuntimeClass_CUserTool__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x182b10
    (void*)&CUserTool_DeletingDtor,   // 1 +0x8 CUserTool::~CUserTool() [vector deleting]
    (void*)&impl__Serialize_CUserTool__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x182d10
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Invoke_CUserTool__UEAAHXZ,   // 5 +0x28 0x182e80
    (void*)&impl__SetToolIcon_CUserTool__UEAAPEAUHICON____XZ,   // 6 +0x30 0x183410
    (void*)&impl__LoadDefaultIcon_CUserTool__MEAAPEAUHICON____XZ,   // 7 +0x38 0x183620
    (void*)&impl__DeleteIcon_CUserTool__MEAAXXZ,   // 8 +0x40 0x183710
};

// Retail vftable of CScrollBar: mfc140u RVA 0x2f82c8, 92 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CScrollBar__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CScrollBar__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CScrollBar__UEAA_XZ(void*);
// Retail vector deletion (0x2b08e9 / 0x2b1619): flag 2 uses the array cookie.
static void* MS_ABI CScrollBar_DeletingDtor(void* p, unsigned int flags) {
    if (flags & 2) {
        auto* cookie = static_cast<unsigned char*>(p) - 8;
        auto count = *reinterpret_cast<std::size_t*>(cookie);
        while (count) impl___1CScrollBar__UEAA_XZ(static_cast<unsigned char*>(p) + --count * 0xe8);
        if (flags & 1) ::operator delete[](cookie);
        return cookie;
    }
    impl___1CScrollBar__UEAA_XZ(p);
    if ((flags & 5) == 1) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CScrollBar[92] = {
    (void*)&impl__GetRuntimeClass_CScrollBar__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x294450
    (void*)&CScrollBar_DeletingDtor,   // 1 +0x8 CScrollBar::~CScrollBar() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x28d0e0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CScrollBar__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x2943a0
};

// Retail vftable of CToolTipCtrl: mfc140u RVA 0x331a30, 93 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CToolTipCtrl__UEAAHPEAVCWnd__KK_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CToolTipCtrl__UEAAHPEAVCWnd__K_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CToolTipCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CToolTipCtrl__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CToolTipCtrl__UEAA_XZ(void*);
// Retail vector deletion (0x2b08e9 / 0x2b1619): flag 2 uses the array cookie.
static void* MS_ABI CToolTipCtrl_DeletingDtor(void* p, unsigned int flags) {
    if (flags & 2) {
        auto* cookie = static_cast<unsigned char*>(p) - 8;
        auto count = *reinterpret_cast<std::size_t*>(cookie);
        while (count) impl___1CToolTipCtrl__UEAA_XZ(static_cast<unsigned char*>(p) + --count * 0x120);
        if (flags & 1) ::operator delete[](cookie);
        return cookie;
    }
    impl___1CToolTipCtrl__UEAA_XZ(p);
    if ((flags & 5) == 1) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CToolTipCtrl[93] = {
    (void*)&impl__GetRuntimeClass_CToolTipCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x180bc0
    (void*)&CToolTipCtrl_DeletingDtor,   // 1 +0x8 CToolTipCtrl::~CToolTipCtrl() [vector deleting]
    (void*)&in_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&in_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&in_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CToolTipCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x274c60
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x71e0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z,   // 41 +0x148 0x2904c0
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0x2904e0
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0x290520
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0x290560
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0x2905a0
    (void*)&impl__get_accRole_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x2905e0
    (void*)&impl__get_accState_CWnd__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x290620
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x290760
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&in_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&in_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&in_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z,   // 77 +0x268 0x71e0
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z,   // 78 +0x270 0x3a60
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z,   // 79 +0x278 0x71e0
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z,   // 80 +0x280 0x71e0
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z,   // 81 +0x288 0x71e0
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ,   // 85 +0x2a8 0x3a60
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x71e0
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CToolTipCtrl__UEAAHPEAVCWnd__K_Z,   // 91 +0x2d8 0x274ce0
    (void*)&impl__CreateEx_CToolTipCtrl__UEAAHPEAVCWnd__KK_Z,   // 92 +0x2e0 0x274d90
};

extern "C" SIZE openmfc_FrameToolbarButtonBaseSize(void* bar) {
    const bool large = field<int>(bar, 0x10bc) != FALSE;
    return field<int>(bar, 0x10b8) ? field<SIZE>(bar, large ? 0x1168 : 0x1158) :
        field<SIZE>(large ? impl__m_sizeCurButton_CMFCToolBar__1VCSize__A : impl__m_sizeButton_CMFCToolBar__1VCSize__A, 0);
}
