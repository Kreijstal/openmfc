// Retail-layout dispatch for dynamically created CTabView objects.
#include "detail/CollectionsStringsSupport.h"
#include <cstdint>
#include <typeinfo>
#ifndef MS_ABI
#define MS_ABI
#endif
namespace {
// Folded inline bodies at RVAs 0x27d0, 0x71e0, 0x3780 and 0x3790.
static void MS_ABI TabViewNoop() {}
static BOOL MS_ABI TabViewFalse() { return FALSE; }
static void MS_ABI TabViewBeginModal(BYTE* p) { ::EnableWindow(*reinterpret_cast<HWND*>(p+0x40), FALSE); }
static void MS_ABI TabViewEndModal(BYTE* p) { ::EnableWindow(*reinterpret_cast<HWND*>(p+0x40), TRUE); }
}
// Retail vftable of CTabView: mfc140u RVA 0x312ce8, 113 slots.
extern "C" void impl__CalcWindowRect_CView__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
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
extern "C" void impl__GetMessageMap_CTabView__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CTabView__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CView__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsSelected_CView__UEBAHPEBVCObject___Z();
extern "C" void impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z();
extern "C" void impl__OnActivateView_CView__MEAAXHPEAV1_0_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBeginPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDragEnter_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragLeave_CView__UEAAXXZ();
extern "C" void impl__OnDragOver_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragScroll_CView__UEAAKKVCPoint___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDraw_CTabView__MEAAXPEAVCDC___Z();
extern "C" void impl__OnDropEx_CView__UEAAKPEAVCOleDataObject__KKVCPoint___Z();
extern "C" void impl__OnDrop_CView__UEAAHPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z();
extern "C" void impl__OnEndPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitialUpdate_CTabView__UEAAXXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPrepareDC_CView__UEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnPreparePrinting_CView__MEAAHPEAUCPrintInfo___Z();
extern "C" void impl__OnPrint_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnScrollBy_CView__UEAAHVCSize__H_Z();
extern "C" void impl__OnScroll_CView__UEAAHIIH_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdate_CView__MEAAXPEAV1__JPEAVCObject___Z();
extern "C" void impl__PostNcDestroy_CView__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z();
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
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void MS_ABI impl___1CTabView__MEAA_XZ(void*);
// Scalar deleting destructor, retail RVA 0x13d150 (flag 4 selects no-op delete).
static void* MS_ABI CTabView_DeletingDtor(void* p, unsigned int flags) { impl___1CTabView__MEAA_XZ(p); if ((flags & 1) && !(flags & 4)) impl___3_YAXPEAX_Z(p); return p; }
void* g_retailVft_CTabView[114] = {
    nullptr, // Complete-object locator, initialized below.
    (void*)&impl__GetRuntimeClass_CTabView__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x13d0f0
    (void*)&CTabView_DeletingDtor,   // 1 +0x8 CTabView::~CTabView() [vector deleting]
    (void*)&TabViewNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&TabViewNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&TabViewNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x277780
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CTabView__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x13d1d0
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
    (void*)&impl__PreCreateWindow_CView__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x277610
    (void*)&impl__CalcWindowRect_CView__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x2776f0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CView__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x277b30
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
    (void*)&TabViewNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&TabViewBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&TabViewEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CView__MEAAXXZ,   // 74 +0x250 0x20f410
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
    (void*)&impl__IsSelected_CView__UEBAHPEBVCObject___Z,   // 91 +0x2d8 0x71e0
    (void*)&impl__OnScroll_CView__UEAAHIIH_Z,   // 92 +0x2e0 0x71e0
    (void*)&impl__OnScrollBy_CView__UEAAHVCSize__H_Z,   // 93 +0x2e8 0x71e0
    (void*)&impl__OnDragEnter_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z,   // 94 +0x2f0 0x71e0
    (void*)&impl__OnDragOver_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z,   // 95 +0x2f8 0x71e0
    (void*)&impl__OnDragLeave_CView__UEAAXXZ,   // 96 +0x300 0x27d0
    (void*)&impl__OnDrop_CView__UEAAHPEAVCOleDataObject__KVCPoint___Z,   // 97 +0x308 0x71e0
    (void*)&impl__OnDropEx_CView__UEAAKPEAVCOleDataObject__KKVCPoint___Z,   // 98 +0x310 0x88a0
    (void*)&impl__OnDragScroll_CView__UEAAKKVCPoint___Z,   // 99 +0x318 0x277a90
    (void*)&impl__OnPrepareDC_CView__UEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 100 +0x320 0x277d00
    (void*)&impl__OnInitialUpdate_CTabView__UEAAXXZ,   // 101 +0x328 0x13d790
    (void*)&impl__OnActivateView_CView__MEAAXHPEAV1_0_Z,   // 102 +0x330 0x2779d0
    (void*)&impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z,   // 103 +0x338 0x27d0
    (void*)&impl__OnUpdate_CView__MEAAXPEAV1__JPEAVCObject___Z,   // 104 +0x340 0x277920
    (void*)&impl__OnDraw_CTabView__MEAAXPEAVCDC___Z,   // 105 +0x348 0x27d0
    (void*)&impl__OnPreparePrinting_CView__MEAAHPEAUCPrintInfo___Z,   // 106 +0x350 0x3a60
    (void*)&impl__OnBeginPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 107 +0x358 0x27d0
    (void*)&impl__OnPrint_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 108 +0x360 0x277940
    (void*)&impl__OnEndPrinting_CView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 109 +0x368 0x27d0
    (void*)&impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z,   // 110 +0x370 0x277d30
    (void*)&TabViewNoop,   // 111 +0x378 inline RVA 0x27d0 void CTabView::OnActivateView(CView *)
    (void*)&TabViewFalse,   // 112 +0x380 inline RVA 0x71e0 BOOL CTabView::IsScrollBar() const
};


extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace {
// MSVC image-relative RTTI, as in core/runtime/RetailCoreVtables.cpp.
// Retail CTabView locator at 0x35ee58 names the five-class single-inheritance chain.
struct TabLocator { uint32_t signature, offset, constructionOffset, type, hierarchy, self; };
struct TabHierarchy { uint32_t signature, attributes, count, bases; };
struct TabBase { uint32_t type, contained; int32_t memberOffset, vbptrOffset, virtualOffset; uint32_t attributes, hierarchy; };
struct TabTypeDescriptor { const void* vptr; void* spare; char name[sizeof(".?AVCTabView@@")]; };
static_assert(sizeof(TabLocator)==24 && sizeof(TabHierarchy)==16 && sizeof(TabBase)==28, "MSVC RTTI layout");
uint32_t TabRva(const void* p) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)-reinterpret_cast<uintptr_t>(&__ImageBase));
}
struct TabRtti {
    TabTypeDescriptor type;
    TabLocator locator;
    TabHierarchy hierarchy[5];
    TabBase base[5];
    uint32_t bases[5];
    TabRtti() : type{*reinterpret_cast<const void* const*>(&typeid(CView)), nullptr, ".?AVCTabView@@"} {
        const void* types[] = {&type, &typeid(CView), &typeid(CWnd), &typeid(CCmdTarget), &typeid(CObject)};
        for (unsigned i=0; i!=5; ++i) {
            hierarchy[i]={0,0,5-i,TabRva(bases+i)};
            base[i]={TabRva(types[i]),4-i,0,-1,0,0x40,TabRva(hierarchy+i)};
            bases[i]=TabRva(base+i);
        }
        locator={1,0,0,TabRva(&type),TabRva(hierarchy),TabRva(&locator)};
    }
};
}
void* const* OpenMFC_RetailVft_CTabView() {
    static TabRtti records;
    ::InterlockedCompareExchangePointer(g_retailVft_CTabView, &records.locator, nullptr);
    return g_retailVft_CTabView+1;
}
