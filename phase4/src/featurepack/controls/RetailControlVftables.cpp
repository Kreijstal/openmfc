#include <windows.h>
#include <new>
#include <cstdlib>
#define MS_ABI
#include "detail/RetailControlInlines.h"

// Retail vftable of CDragListBox: mfc140u RVA 0x339168, 103 slots.
extern "C" void impl__BeginDrag_CDragListBox__UEAAHVCPoint___Z();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CancelDrag_CDragListBox__UEAAXVCPoint___Z();
extern "C" void impl__CharToItem_CListBox__UEAAHII_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__Dragging_CDragListBox__UEAAIVCPoint___Z();
extern "C" void impl__DrawInsert_CDragListBox__UEAAXH_Z();
extern "C" void impl__DrawItem_CListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__Dropped_CDragListBox__UEAAXHVCPoint___Z();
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
extern "C" void impl__GetRuntimeClass_CDragListBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__MeasureItem_CListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CDragListBox__MEAAHI_K_JPEA_J_Z();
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
extern "C" void impl__PreSubclassWindow_CDragListBox__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__VKeyToItem_CListBox__UEAAHII_Z();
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
extern "C" void MS_ABI impl___1CDragListBox__UEAA_XZ(void*);
static void* MS_ABI CDragListBox_DeletingDtor(void* p, unsigned int flags) {
    // Retail 0x2b10f0: vector cookie precedes the first 0xf0-byte element.
    if (flags & 2) {
        auto* allocation = static_cast<unsigned char*>(p) - 8;
        const size_t count = *reinterpret_cast<size_t*>(allocation);
        for (size_t i = count; i; --i) impl___1CDragListBox__UEAA_XZ(static_cast<unsigned char*>(p) + (i - 1) * 0xf0);
        if (flags & 1) ::operator delete[](allocation);
        return allocation;
    }
    impl___1CDragListBox__UEAA_XZ(p);
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CDragListBox[103] = {
    (void*)&impl__GetRuntimeClass_CDragListBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x296f20
    (void*)&CDragListBox_DeletingDtor,   // 1 +0x8 CDragListBox::~CDragListBox() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x28d0e0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CDragListBox__UEAAXXZ,   // 22 +0xb0 0x2944e0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CDragListBox__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x294880
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ee0
    (void*)&inline_27d0,   // 92 +0x2e0 0x27d0
    (void*)&inline_27d0,   // 93 +0x2e8 0x27d0
    (void*)&inline_71e0,   // 94 +0x2f0 0x71e0
    (void*)&inline_27d0,   // 95 +0x2f8 0x27d0
    (void*)&impl__VKeyToItem_CListBox__UEAAHII_Z,   // 96 +0x300 0xda30
    (void*)&impl__CharToItem_CListBox__UEAAHII_Z,   // 97 +0x308 0xda30
    (void*)&impl__DrawInsert_CDragListBox__UEAAXH_Z,   // 98 +0x310 0x294700
    (void*)&impl__BeginDrag_CDragListBox__UEAAHVCPoint___Z,   // 99 +0x318 0x2944f0
    (void*)&impl__CancelDrag_CDragListBox__UEAAXVCPoint___Z,   // 100 +0x320 0x294540
    (void*)&impl__Dragging_CDragListBox__UEAAIVCPoint___Z,   // 101 +0x328 0x294560
    (void*)&impl__Dropped_CDragListBox__UEAAXHVCPoint___Z,   // 102 +0x330 0x2945c0
};

// Retail vftable of CShellManager: mfc140u RVA 0x30ebc0, 5 slots.
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CShellManager__UEAA_XZ(void*);
static void* MS_ABI CShellManager_DeletingDtor(void* p, unsigned int flags) { impl___1CShellManager__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CShellManager[5] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CShellManager_DeletingDtor,   // 1 +0x8 CShellManager::~CShellManager() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
};

// Retail vftable of CMFCHeaderCtrl: mfc140u RVA 0x2ea548, 97 slots.
extern "C" void impl__CreateEx_CHeaderCtrl__UEAAHKKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CHeaderCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__DrawItem_CHeaderCtrl__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__GetMessageMap_CMFCHeaderCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CMFCHeaderCtrl__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnChildNotify_CHeaderCtrl__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnDrawItem_CMFCHeaderCtrl__MEAAXPEAVCDC__HVCRect__HH_Z();
extern "C" void impl__OnDrawSortArrow_CMFCHeaderCtrl__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillBackground_CMFCHeaderCtrl__MEAAXPEAVCDC___Z();
extern "C" void impl__PreSubclassWindow_CMFCHeaderCtrl__MEAAXXZ();
extern "C" void MS_ABI impl___1CMFCHeaderCtrl__UEAA_XZ(void*);
static void* MS_ABI CMFCHeaderCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCHeaderCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCHeaderCtrl[97] = {
    (void*)&impl__GetRuntimeClass_CMFCHeaderCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x6e1f0
    (void*)&CMFCHeaderCtrl_DeletingDtor,   // 1 +0x8 CMFCHeaderCtrl::~CMFCHeaderCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCHeaderCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x6e320
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CMFCHeaderCtrl__MEAAXXZ,   // 22 +0xb0 0x6f040
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CHeaderCtrl__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x296400
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CHeaderCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x296360
    (void*)&impl__CreateEx_CHeaderCtrl__UEAAHKKAEBUtagRECT__PEAVCWnd__I_Z,   // 92 +0x2e0 0x295fd0
    (void*)&inline_27d0,   // 93 +0x2e8 0x27d0
    (void*)&impl__OnDrawItem_CMFCHeaderCtrl__MEAAXPEAVCDC__HVCRect__HH_Z,   // 94 +0x2f0 0x6e330
    (void*)&impl__OnFillBackground_CMFCHeaderCtrl__MEAAXPEAVCDC___Z,   // 95 +0x2f8 0x6eb90
    (void*)&impl__OnDrawSortArrow_CMFCHeaderCtrl__MEAAXPEAVCDC__VCRect___Z,   // 96 +0x300 0x6ecd0
};

// Retail vftable of CVSListBoxEditCtrl: mfc140u RVA 0x320188, 96 slots.
extern "C" void impl__GetMessageMap_CVSListBoxEditCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CVSListBoxEditCtrl__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ();
extern "C" void impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z();
extern "C" void MS_ABI impl___1CVSListBoxEditCtrl__UEAA_XZ(void*);
static void* MS_ABI CVSListBoxEditCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CVSListBoxEditCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CVSListBoxEditCtrl[96] = {
    (void*)&impl__GetRuntimeClass_CVSListBoxEditCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c4b70
    (void*)&CVSListBoxEditCtrl_DeletingDtor,   // 1 +0x8 CVSListBoxEditCtrl::~CVSListBoxEditCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CVSListBoxEditCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1c4c30
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x60ad0
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_1c4b00,   // 91 +0x2d8 inline RVA 0x1c4b00 void CVSListBoxEditCtrl::OnBrowse()
    (void*)&impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z,   // 92 +0x2e0 0x5f800
    (void*)&impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ,   // 93 +0x2e8 0x5fb00
    (void*)&impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ,   // 94 +0x2f0 0x60870
    (void*)&impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x60140
};

// Retail vftable of CMFCButton: mfc140u RVA 0x2dee68, 104 slots.
extern "C" void impl__CleanUp_CMFCButton__UEAAXXZ();
extern "C" void impl__Create_CButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__DrawItem_CMFCButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__GetImageHorzMargin_CMFCButton__MEBAHXZ();
extern "C" void impl__GetMessageMap_CMFCButton__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CMFCButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetVertMargin_CMFCButton__MEBAHXZ();
extern "C" void impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnDrawBorder_CMFCButton__MEAAXPEAVCDC__AEAVCRect__I_Z();
extern "C" void impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnDrawParentBackground_CMFCButton__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawText_CMFCButton__MEAAXPEAVCDC__AEBVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z();
extern "C" void impl__OnDraw_CMFCButton__MEAAXPEAVCDC__AEBVCRect__I_Z();
extern "C" void impl__OnFillBackground_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__PreCreateWindow_CMFCButton__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CMFCButton__MEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z();
extern "C" void impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z();
extern "C" void impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z();
extern "C" void impl__get_accState_CMFCButton__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void MS_ABI impl___1CMFCButton__UEAA_XZ(void*);
static void* MS_ABI CMFCButton_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCButton__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCButton[104] = {
    (void*)&impl__GetRuntimeClass_CMFCButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c920
    (void*)&CMFCButton_DeletingDtor,   // 1 +0x8 CMFCButton::~CMFCButton() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCButton__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1cbc0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CMFCButton__MEAAXXZ,   // 22 +0xb0 0x1cd00
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CMFCButton__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x1cd30
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&impl__get_accState_CMFCButton__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x1fb00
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x1e560
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293b90
    (void*)&impl__DrawItem_CMFCButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x1cbd0
    (void*)&impl__CleanUp_CMFCButton__UEAAXXZ,   // 93 +0x2e8 0x1cb50
    (void*)&impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z,   // 94 +0x2f0 0x1e280
    (void*)&impl__OnDrawParentBackground_CMFCButton__UEAAXPEAVCDC__VCRect___Z,   // 95 +0x2f8 0x1e9b0
    (void*)&impl__OnFillBackground_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z,   // 96 +0x300 0x1ce40
    (void*)&impl__OnDrawBorder_CMFCButton__MEAAXPEAVCDC__AEAVCRect__I_Z,   // 97 +0x308 0x1ec30
    (void*)&impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x1e8d0
    (void*)&impl__OnDraw_CMFCButton__MEAAXPEAVCDC__AEBVCRect__I_Z,   // 99 +0x318 0x1cf60
    (void*)&impl__OnDrawText_CMFCButton__MEAAXPEAVCDC__AEBVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z,   // 100 +0x320 0x1d590
    (void*)&impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z,   // 101 +0x328 0x1eaa0
    (void*)&impl__GetImageHorzMargin_CMFCButton__MEBAHXZ,   // 102 +0x330 0x1f4a0
    (void*)&impl__GetVertMargin_CMFCButton__MEBAHXZ,   // 103 +0x338 0x1f4b0
};

// Retail vftable of CMFCDesktopAlertWndButton: mfc140u RVA 0x2e4630, 104 slots.
extern "C" void impl__OnDrawBorder_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEAVCRect__I_Z();
extern "C" void impl__OnDraw_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect__I_Z();
extern "C" void impl__OnFillBackground_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void MS_ABI openmfcDestroy_CMFCDesktopAlertWndButton(void*);
static void* MS_ABI CMFCDesktopAlertWndButton_DeletingDtor(void* p, unsigned int flags) { openmfcDestroy_CMFCDesktopAlertWndButton(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCDesktopAlertWndButton[104] = {
    (void*)&impl__GetRuntimeClass_CMFCButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c920
    (void*)&CMFCDesktopAlertWndButton_DeletingDtor,   // 1 +0x8 CMFCDesktopAlertWndButton::~CMFCDesktopAlertWndButton() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCButton__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1cbc0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CMFCButton__MEAAXXZ,   // 22 +0xb0 0x1cd00
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CMFCButton__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x1cd30
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&impl__get_accState_CMFCButton__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x1fb00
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x1e560
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293b90
    (void*)&impl__DrawItem_CMFCButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x1cbd0
    (void*)&impl__CleanUp_CMFCButton__UEAAXXZ,   // 93 +0x2e8 0x1cb50
    (void*)&impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z,   // 94 +0x2f0 0x1e280
    (void*)&impl__OnDrawParentBackground_CMFCButton__UEAAXPEAVCDC__VCRect___Z,   // 95 +0x2f8 0x1e9b0
    (void*)&impl__OnFillBackground_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect___Z,   // 96 +0x300 0x3c7f0
    (void*)&impl__OnDrawBorder_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEAVCRect__I_Z,   // 97 +0x308 0x3c850
    (void*)&impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x1e8d0
    (void*)&impl__OnDraw_CMFCDesktopAlertWndButton__MEAAXPEAVCDC__AEBVCRect__I_Z,   // 99 +0x318 0x3c8b0
    (void*)&impl__OnDrawText_CMFCButton__MEAAXPEAVCDC__AEBVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z,   // 100 +0x320 0x1d590
    (void*)&impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z,   // 101 +0x328 0x1eaa0
    (void*)&impl__GetImageHorzMargin_CMFCButton__MEBAHXZ,   // 102 +0x330 0x1f4a0
    (void*)&impl__GetVertMargin_CMFCButton__MEBAHXZ,   // 103 +0x338 0x1f4b0
};

// Retail vftable of CMFCPropertyGridProperty: mfc140u RVA 0x2fb460, 50 slots.
extern "C" void impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z();
extern "C" void impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z();
extern "C" void impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z();
extern "C" void impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z();
extern "C" void impl__FormatProperty_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetRuntimeClass_CMFCPropertyGridProperty__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ();
extern "C" void impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ();
extern "C" void impl__IsValueChanged_CMFCPropertyGridProperty__MEBAHXZ();
extern "C" void impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ();
extern "C" void impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z();
extern "C" void impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z();
extern "C" void impl__OnCloseCombo_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z();
extern "C" void impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z();
extern "C" void impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ();
extern "C" void impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z();
extern "C" void impl__OnEndEdit_CMFCPropertyGridProperty__UEAAHXZ();
extern "C" void impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z();
extern "C" void impl__OnSelectCombo_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ();
extern "C" void impl__OnUpdateValue_CMFCPropertyGridProperty__UEAAHXZ();
extern "C" void impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z();
extern "C" void impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__SetOriginalValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z();
extern "C" void impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z();
extern "C" void impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void MS_ABI impl___1CMFCPropertyGridProperty__UEAA_XZ(void*);
static void* MS_ABI CMFCPropertyGridProperty_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPropertyGridProperty__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPropertyGridProperty[50] = {
    (void*)&impl__GetRuntimeClass_CMFCPropertyGridProperty__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xc0ab0
    (void*)&CMFCPropertyGridProperty_DeletingDtor,   // 1 +0x8 CMFCPropertyGridProperty::~CMFCPropertyGridProperty() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__ResetOriginalValue_CMFCPropertyGridProperty__UEAAXXZ,   // 5 +0x28 0xc16e0
    (void*)&impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 6 +0x30 0xc2070
    (void*)&impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 7 +0x38 0xc2470
    (void*)&impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 8 +0x40 0xc27b0
    (void*)&impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 9 +0x48 0xc25b0
    (void*)&impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 10 +0x50 0xc2a10
    (void*)&impl__FormatProperty_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 11 +0x58 0xc1e50
    (void*)&impl__OnUpdateValue_CMFCPropertyGridProperty__UEAAHXZ,   // 12 +0x60 0xc2ad0
    (void*)&impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z,   // 13 +0x68 0xc3100
    (void*)&impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z,   // 14 +0x70 0xc3590
    (void*)&impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z,   // 15 +0x78 0xc3700
    (void*)&impl__OnEndEdit_CMFCPropertyGridProperty__UEAAHXZ,   // 16 +0x80 0xc37e0
    (void*)&impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z,   // 17 +0x88 0xc3920
    (void*)&impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z,   // 18 +0x90 0xc3a10
    (void*)&impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z,   // 19 +0x98 0xc3b70
    (void*)&impl__OnSelectCombo_CMFCPropertyGridProperty__UEAAXXZ,   // 20 +0xa0 0xc3d90
    (void*)&impl__OnCloseCombo_CMFCPropertyGridProperty__UEAAXXZ,   // 21 +0xa8 0xc3e50
    (void*)&impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ,   // 22 +0xb0 0xc3e80
    (void*)&impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z,   // 23 +0xb8 0xc3f00
    (void*)&impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 24 +0xc0 0xc4270
    (void*)&impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 25 +0xc8 0xc4270
    (void*)&inline_27d0,   // 26 +0xd0 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnClickName(CPoint)
    (void*)&inline_27d0,   // 27 +0xd8 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnRClickName(CPoint)
    (void*)&inline_27d0,   // 28 +0xe0 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnRClickValue(CPoint, BOOL)
    (void*)&inline_27d0,   // 29 +0xe8 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnPosSizeChanged(CRect)
    (void*)&inline_27d0,   // 30 +0xf0 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnSetSelection(CMFCPropertyGridProperty *)
    (void*)&inline_27d0,   // 31 +0xf8 inline RVA 0x27d0 void CMFCPropertyGridProperty::OnKillSelection(CMFCPropertyGridProperty *)
    (void*)&impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ,   // 32 +0x100 0xc3480
    (void*)&impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z,   // 33 +0x108 0xc34b0
    (void*)&impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z,   // 34 +0x110 0xc42a0
    (void*)&impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z,   // 35 +0x118 0xc3810
    (void*)&impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ,   // 36 +0x120 0xc10a0
    (void*)&inline_3a60,   // 37 +0x128 inline RVA 0x3a60 BOOL CMFCPropertyGridProperty::OnKillFocus(CWnd *)
    (void*)&inline_3a60,   // 38 +0x130 inline RVA 0x3a60 BOOL CMFCPropertyGridProperty::OnEditKillFocus()
    (void*)&impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ,   // 39 +0x138 0xc11a0
    (void*)&inline_3a60,   // 40 +0x140 inline RVA 0x3a60 BOOL CMFCPropertyGridProperty::IsProcessFirstClick() const
    (void*)&inline_3a60,   // 41 +0x148 inline RVA 0x3a60 BOOL CMFCPropertyGridProperty::HasValueField() const
    (void*)&impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 42 +0x150 0xc2d70
    (void*)&impl__IsValueChanged_CMFCPropertyGridProperty__MEBAHXZ,   // 43 +0x158 0xc2f90
    (void*)&impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ,   // 44 +0x160 0xc46f0
    (void*)&impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z,   // 45 +0x168 0xc47e0
    (void*)&inline_c09e0,   // 46 +0x170 inline RVA 0xc09e0 const COleVariant &CMFCPropertyGridProperty::GetValue() const
    (void*)&impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z,   // 47 +0x178 0xc18c0
    (void*)&impl__SetOriginalValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z,   // 48 +0x180 0xc1950
    (void*)&impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ,   // 49 +0x188 0xc1840
};

// Retail vftable of CSplitButton: mfc140u RVA 0x337598, 93 slots.
extern "C" void impl__Create_CSplitButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__DrawItem_CButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__GetMessageMap_CSplitButton__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CSplitButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CSplitButton__UEAA_XZ(void*);
static void* MS_ABI CSplitButton_DeletingDtor(void* p, unsigned int flags) { impl___1CSplitButton__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CSplitButton[93] = {
    (void*)&impl__GetRuntimeClass_CSplitButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x294420
    (void*)&CSplitButton_DeletingDtor,   // 1 +0x8 CSplitButton::~CSplitButton() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CSplitButton__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x293c60
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CSplitButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293c70
    (void*)&inline_27d0,   // 92 +0x2e0 0x27d0
};

// Retail vftable of CMFCTasksPaneTask: mfc140u RVA 0x314c48, 6 slots.
extern "C" void impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void MS_ABI openmfcDestroy_CMFCTasksPaneTask(void*);
static void* MS_ABI CMFCTasksPaneTask_DeletingDtor(void* p, unsigned int flags) { openmfcDestroy_CMFCTasksPaneTask(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCTasksPaneTask[6] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CMFCTasksPaneTask_DeletingDtor,   // 1 +0x8 CMFCTasksPaneTask::~CMFCTasksPaneTask() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z,   // 5 +0x28 0x143460
};

// Retail vftable of CVSListBoxBase: mfc140u RVA 0x31fc78, 118 slots.
extern "C" void impl__CreateNewItem_CVSListBoxBase__MEAAXXZ();
extern "C" void impl__Create_CStatic__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__DrawItem_CStatic__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__GetMessageMap_CVSListBoxBase__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CVSListBoxBase__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnChildNotify_CStatic__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnClickButton_CVSListBoxBase__UEAAXH_Z();
extern "C" void impl__OnCommand_CVSListBoxBase__MEAAH_K_J_Z();
extern "C" void impl__OnEndEditLabel_CVSListBoxBase__UEAAXPEB_W_Z();
extern "C" void impl__OnKey_CVSListBoxBase__UEAAXGE_Z();
extern "C" void impl__PreSubclassWindow_CVSListBoxBase__MEAAXXZ();
extern "C" void MS_ABI impl___1CVSListBoxBase__UEAA_XZ(void*);
static void* MS_ABI CVSListBoxBase_DeletingDtor(void* p, unsigned int flags) { impl___1CVSListBoxBase__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CVSListBoxBase[118] = {
    (void*)&impl__GetRuntimeClass_CVSListBoxBase__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c4b60
    (void*)&CVSListBoxBase_DeletingDtor,   // 1 +0x8 CVSListBoxBase::~CVSListBoxBase() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CVSListBoxBase__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1c4ff0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CVSListBoxBase__MEAAXXZ,   // 22 +0xb0 0x1c5000
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&impl__OnCommand_CVSListBoxBase__MEAAH_K_J_Z,   // 63 +0x1f8 0x1c5c00
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CStatic__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CStatic__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ae0
    (void*)&inline_27d0,   // 92 +0x2e0 0x27d0
    (void*)&inline_2b8170,   // 93 +0x2e8 inline RVA 0x2b8170 int CVSListBoxBase::AddItem(const CString &, DWORD_PTR, int)
    (void*)&inline_2b8170,   // 94 +0x2f0 inline RVA 0x2b8170 BOOL CVSListBoxBase::RemoveItem(int)
    (void*)&inline_2b8170,   // 95 +0x2f8 inline RVA 0x2b8170 int CVSListBoxBase::GetCount() const
    (void*)&inline_2b8170,   // 96 +0x300 inline RVA 0x2b8170 int CVSListBoxBase::GetSelItem() const
    (void*)&inline_2b8170,   // 97 +0x308 inline RVA 0x2b8170 BOOL CVSListBoxBase::SelectItem(int)
    (void*)&inline_2b8170,   // 98 +0x310 inline RVA 0x2b8170 CString CVSListBoxBase::GetItemText(int) const
    (void*)&inline_2b8170,   // 99 +0x318 inline RVA 0x2b8170 void CVSListBoxBase::SetItemText(int, const CString &)
    (void*)&inline_2b8170,   // 100 +0x320 inline RVA 0x2b8170 DWORD_PTR CVSListBoxBase::GetItemData(int) const
    (void*)&inline_2b8170,   // 101 +0x328 inline RVA 0x2b8170 void CVSListBoxBase::SetItemData(int, DWORD_PTR)
    (void*)&inline_2b8170,   // 102 +0x330 inline RVA 0x2b8170 BOOL CVSListBoxBase::EditItem(int)
    (void*)&impl__OnClickButton_CVSListBoxBase__UEAAXH_Z,   // 103 +0x338 0x1c5cc0
    (void*)&impl__OnKey_CVSListBoxBase__UEAAXGE_Z,   // 104 +0x340 0x1c5fe0
    (void*)&impl__OnEndEditLabel_CVSListBoxBase__UEAAXPEB_W_Z,   // 105 +0x348 0x1c6150
    (void*)&inline_88a0,   // 106 +0x350 inline RVA 0x88a0 int CVSListBoxBase::OnGetImage(LVITEMW *)
    (void*)&inline_27d0,   // 107 +0x358 inline RVA 0x27d0 void CVSListBoxBase::OnSelectionChanged()
    (void*)&inline_3a60,   // 108 +0x360 inline RVA 0x3a60 BOOL CVSListBoxBase::OnBeforeRemoveItem(int)
    (void*)&inline_27d0,   // 109 +0x368 inline RVA 0x27d0 void CVSListBoxBase::OnAfterAddItem(int)
    (void*)&inline_27d0,   // 110 +0x370 inline RVA 0x27d0 void CVSListBoxBase::OnAfterRenameItem(int)
    (void*)&inline_27d0,   // 111 +0x378 inline RVA 0x27d0 void CVSListBoxBase::OnAfterMoveItemUp(int)
    (void*)&inline_27d0,   // 112 +0x380 inline RVA 0x27d0 void CVSListBoxBase::OnAfterMoveItemDown(int)
    (void*)&inline_27d0,   // 113 +0x388 inline RVA 0x27d0 void CVSListBoxBase::OnBrowse()
    (void*)&impl__CreateNewItem_CVSListBoxBase__MEAAXXZ,   // 114 +0x390 0x1c5f40
    (void*)&inline_2b8170,   // 115 +0x398 inline RVA 0x2b8170 HWND CVSListBoxBase::GetListHwnd() const
    (void*)&inline_2b8170,   // 116 +0x3a0 inline RVA 0x2b8170 CWnd *CVSListBoxBase::OnCreateList()
    (void*)&inline_2b8170,   // 117 +0x3a8 inline RVA 0x2b8170 void CVSListBoxBase::OnSizeList()
};

// Retail vftable of CMFCPropertyGridCtrl: mfc140u RVA 0x2fab48, 113 slots.
extern "C" void impl__AdjustLayout_CMFCPropertyGridCtrl__UEAAXXZ();
extern "C" void impl__CloseColorPopup_CMFCPropertyGridCtrl__UEAAXXZ();
extern "C" void impl__CompareProps_CMFCPropertyGridCtrl__MEBAHPEBVCMFCPropertyGridProperty__0_Z();
extern "C" void impl__Create_CMFCPropertyGridCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z();
extern "C" void impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z();
extern "C" void impl__GetMessageMap_CMFCPropertyGridCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CMFCPropertyGridCtrl__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CMFCPropertyGridCtrl__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ();
extern "C" void impl__Init_CMFCPropertyGridCtrl__MEAAXXZ();
extern "C" void impl__NotifyAccessibility_CMFCPropertyGridCtrl__MEAAXPEAVCMFCPropertyGridProperty___Z();
extern "C" void impl__OnClickButton_CMFCPropertyGridCtrl__UEAAXVCPoint___Z();
extern "C" void impl__OnDrawBorder_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z();
extern "C" void impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawList_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z();
extern "C" void impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z();
extern "C" void impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z();
extern "C" void impl__OnFillBackground_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z();
extern "C" void impl__PreSubclassWindow_CMFCPropertyGridCtrl__MEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z();
extern "C" void impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z();
extern "C" void impl__accHitTest_CMFCPropertyGridCtrl__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CMFCPropertyGridCtrl__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accSelect_CMFCPropertyGridCtrl__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CMFCPropertyGridCtrl__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CMFCPropertyGridCtrl__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accRole_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void MS_ABI impl___1CMFCPropertyGridCtrl__UEAA_XZ(void*);
static void* MS_ABI CMFCPropertyGridCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPropertyGridCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPropertyGridCtrl[113] = {
    (void*)&impl__GetRuntimeClass_CMFCPropertyGridCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xc5ee0
    (void*)&CMFCPropertyGridCtrl_DeletingDtor,   // 1 +0x8 CMFCPropertyGridCtrl::~CMFCPropertyGridCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCPropertyGridCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xc6310
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CMFCPropertyGridCtrl__MEAAXXZ,   // 22 +0xb0 0xc6320
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CMFCPropertyGridCtrl__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0xc9fb0
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z,   // 33 +0x108 0x28ce40
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z,   // 34 +0x110 0x28ced0
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z,   // 35 +0x118 0x28d050
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ,   // 36 +0x120 0x291820
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z,   // 37 +0x128 0x291830
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z,   // 38 +0x130 0x291870
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ,   // 39 +0x138 0x290460
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z,   // 40 +0x140 0x2904a0
    (void*)&impl__get_accChildCount_CMFCPropertyGridCtrl__UEAAJPEAJ_Z,   // 41 +0x148 0xcf50
    (void*)&impl__get_accChild_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z,   // 42 +0x150 0xcbb30
    (void*)&impl__get_accName_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 43 +0x158 0xcbb50
    (void*)&impl__get_accValue_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 44 +0x160 0xcbcf0
    (void*)&impl__get_accDescription_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 45 +0x168 0xcbd90
    (void*)&impl__get_accRole_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0xcbe40
    (void*)&impl__get_accState_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0xcbe80
    (void*)&inline_3a60,   // 48 +0x180 0x3a60
    (void*)&inline_3a60,   // 49 +0x188 0x3a60
    (void*)&inline_3a60,   // 50 +0x190 0x3a60
    (void*)&impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0xd360
    (void*)&impl__get_accSelection_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0xd360
    (void*)&impl__get_accDefaultAction_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0xcbf20
    (void*)&impl__accSelect_CMFCPropertyGridCtrl__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0xd4a0
    (void*)&impl__accLocation_CMFCPropertyGridCtrl__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0xcbf30
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CMFCPropertyGridCtrl__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0xcbff0
    (void*)&impl__accDoDefaultAction_CWnd__UEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2908a0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0xcb1a0
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0xc91b0
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_c0aa0,   // 91 +0x2d8 inline RVA 0xc0aa0 CMFCHeaderCtrl &CMFCPropertyGridCtrl::GetHeaderCtrl()
    (void*)&impl__CloseColorPopup_CMFCPropertyGridCtrl__UEAAXXZ,   // 92 +0x2e0 0xcadc0
    (void*)&impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z,   // 93 +0x2e8 0xcad10
    (void*)&impl__AdjustLayout_CMFCPropertyGridCtrl__UEAAXXZ,   // 94 +0x2f0 0xc6730
    (void*)&impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z,   // 95 +0x2f8 0xc79c0
    (void*)&impl__Create_CMFCPropertyGridCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 96 +0x300 0xc8e70
    (void*)&inline_27d0,   // 97 +0x308 inline RVA 0x27d0 void CMFCPropertyGridCtrl::OnChangeSelection(CMFCPropertyGridProperty *, CMFCPropertyGridProperty *)
    (void*)&impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z,   // 98 +0x310 0xc8f30
    (void*)&impl__OnClickButton_CMFCPropertyGridCtrl__UEAAXVCPoint___Z,   // 99 +0x318 0xc8fd0
    (void*)&impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z,   // 100 +0x320 0xc9100
    (void*)&inline_3a60,   // 101 +0x328 inline RVA 0x3a60 BOOL CMFCPropertyGridCtrl::ValidateItemData(CMFCPropertyGridProperty *)
    (void*)&impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z,   // 102 +0x330 0xc7400
    (void*)&impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ,   // 103 +0x338 0xc66c0
    (void*)&impl__Init_CMFCPropertyGridCtrl__MEAAXXZ,   // 104 +0x340 0xc6390
    (void*)&impl__OnFillBackground_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z,   // 105 +0x348 0xc7090
    (void*)&impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z,   // 106 +0x350 0xc6ee0
    (void*)&inline_27d0,   // 107 +0x358 0x27d0
    (void*)&impl__OnDrawList_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z,   // 108 +0x360 0xc7100
    (void*)&impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z,   // 109 +0x368 0xc7250
    (void*)&impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z,   // 110 +0x370 0xcb870
    (void*)&impl__CompareProps_CMFCPropertyGridCtrl__MEBAHPEBVCMFCPropertyGridProperty__0_Z,   // 111 +0x378 0xcb950
    (void*)&impl__NotifyAccessibility_CMFCPropertyGridCtrl__MEAAXPEAVCMFCPropertyGridProperty___Z,   // 112 +0x380 0xcb9f0
};

// Retail vftable of CMFCDesktopAlertWnd: mfc140u RVA 0x2e4318, 98 slots.
extern "C" void impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__AEAVCMFCDesktopAlertWndInfo__PEAUHMENU____VCPoint___Z();
extern "C" void impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__IPEAUHMENU____VCPoint__PEAUCRuntimeClass___Z();
extern "C" void impl__GetCaptionHeight_CMFCDesktopAlertWnd__UEAAHXZ();
extern "C" void impl__GetDialogSize_CMFCDesktopAlertWnd__UEAA_AVCSize__XZ();
extern "C" void impl__GetMessageMap_CMFCDesktopAlertWnd__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CMFCDesktopAlertWnd__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnCommand_CMFCDesktopAlertWnd__UEAAH_K_J_Z();
extern "C" void impl__OnDraw_CMFCDesktopAlertWnd__UEAAXPEAVCDC___Z();
extern "C" void MS_ABI impl___1CMFCDesktopAlertWnd__UEAA_XZ(void*);
static void* MS_ABI CMFCDesktopAlertWnd_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCDesktopAlertWnd__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCDesktopAlertWnd[98] = {
    (void*)&impl__GetRuntimeClass_CMFCDesktopAlertWnd__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x3c7e0
    (void*)&CMFCDesktopAlertWnd_DeletingDtor,   // 1 +0x8 CMFCDesktopAlertWnd::~CMFCDesktopAlertWnd() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCDesktopAlertWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x3cb20
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&impl__OnCommand_CMFCDesktopAlertWnd__UEAAH_K_J_Z,   // 63 +0x1f8 0x3da30
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__AEAVCMFCDesktopAlertWndInfo__PEAUHMENU____VCPoint___Z,   // 91 +0x2d8 0x3cb90
    (void*)&impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__IPEAUHMENU____VCPoint__PEAUCRuntimeClass___Z,   // 92 +0x2e0 0x3cb30
    (void*)&impl__GetDialogSize_CMFCDesktopAlertWnd__UEAA_AVCSize__XZ,   // 93 +0x2e8 0x3d220
    (void*)&inline_3a60,   // 94 +0x2f0 inline RVA 0x3a60 BOOL CMFCDesktopAlertWnd::OnBeforeShow(CPoint &)
    (void*)&impl__OnDraw_CMFCDesktopAlertWnd__UEAAXPEAVCDC___Z,   // 95 +0x2f8 0x3db10
    (void*)&impl__GetCaptionHeight_CMFCDesktopAlertWnd__UEAAHXZ,   // 96 +0x300 0x3e7f0
    (void*)&inline_71e0,   // 97 +0x308 inline RVA 0x71e0 BOOL CMFCDesktopAlertWnd::OnClickLinkButton(UINT)
};

// Retail vftable of CMFCTasksPane: mfc140u RVA 0x3135b8, 252 slots.
extern "C" void impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z();
extern "C" void impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z();
extern "C" void impl__AdjustSizeImmediate_CPane__UEAAXH_Z();
extern "C" void impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z();
extern "C" void impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z();
extern "C" void impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z();
extern "C" void impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z();
extern "C" void impl__CanAutoHide_CDockablePane__UEBAHXZ();
extern "C" void impl__CanBeTabbedDocument_CPane__UEBAHXZ();
extern "C" void impl__CanFloat_CBasePane__UEBAHXZ();
extern "C" void impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ();
extern "C" void impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z();
extern "C" void impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z();
extern "C" void impl__CopyState_CBasePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CDockablePane__UEAAXPEAV1__Z();
extern "C" void impl__CopyState_CPane__UEAAXPEAV1__Z();
extern "C" void impl__CreateDefaultMiniframe_CMFCTasksPane__UEAAPEAVCPaneFrameWnd__VCRect___Z();
extern "C" void impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z();
extern "C" void impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ();
extern "C" void impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z();
extern "C" void impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z();
extern "C" void impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z();
extern "C" void impl__DoPaint_CMFCTasksPane__MEAAXPEAVCDC___Z();
extern "C" void impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z();
extern "C" void impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z();
extern "C" void impl__DockPaneStandard_CDockablePane__UEAAPEAVCPane__AEAH_Z();
extern "C" void impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z();
extern "C" void impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z();
extern "C" void impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__DrawCaption_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__EnableGripper_CDockablePane__UEAAXH_Z();
extern "C" void impl__EnterDragMode_CDockablePane__MEAAXH_Z();
extern "C" void impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z();
extern "C" void impl__GetAvailableExpandSize_CPane__UEBAHXZ();
extern "C" void impl__GetAvailableStretchSize_CPane__UEBAHXZ();
extern "C" void impl__GetCaptionHeight_CDockablePane__UEBAHXZ();
extern "C" void impl__GetCurrentAlignment_CBasePane__UEBAKXZ();
extern "C" void impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ();
extern "C" void impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ();
extern "C" void impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z();
extern "C" void impl__GetMRUFileName_CMFCTasksPane__MEAAHPEAVCRecentFileList__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetMessageMap_CMFCTasksPane__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z();
extern "C" void impl__GetRuntimeClass_CMFCTasksPane__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CMFCTasksPane__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetTasksGroupBorders_CMFCTasksPane__MEBA_AVCSize__XZ();
extern "C" void impl__GroupCaptionHitTest_CMFCTasksPane__MEBAPEAVCMFCTasksPaneTaskGroup__VCPoint___Z();
extern "C" void impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z();
extern "C" void impl__IsChangeState_CDockablePane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z();
extern "C" void impl__IsDocked_CDockablePane__UEBAHXZ();
extern "C" void impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ();
extern "C" void impl__IsMDITabbed_CBasePane__UEBAHXZ();
extern "C" void impl__IsTabbed_CPane__UEBAHXZ();
extern "C" void impl__IsVisible_CDockablePane__UEBAHXZ();
extern "C" void impl__LoadState_CMFCTasksPane__UEAAHPEB_WHI_Z();
extern "C" void impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z();
extern "C" void impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z();
extern "C" void impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnAfterFloat_CPane__UEAAXXZ();
extern "C" void impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnBeforeFloat_CDockablePane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnCancel_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__OnClickTask_CMFCTasksPane__UEAAXHHI_K_Z();
extern "C" void impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z();
extern "C" void impl__OnDrawTasks_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillBackground_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnOK_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnPressBackButton_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__OnPressButtons_CMFCTasksPane__MEAAXI_Z();
extern "C" void impl__OnPressCloseButton_CDockablePane__MEAAXXZ();
extern "C" void impl__OnPressForwardButton_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__OnPressHomeButton_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__OnPressOtherButton_CMFCTasksPane__UEAAXPEAVCMFCCaptionMenuButton__PEAVCWnd___Z();
extern "C" void impl__OnProcessDblClk_CPane__UEAAXXZ();
extern "C" void impl__OnRTLChanged_CPane__MEAAXH_Z();
extern "C" void impl__OnSetAccData_CMFCTasksPane__UEAAHJ_Z();
extern "C" void impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z();
extern "C" void impl__OnSlide_CDockablePane__MEAAXH_Z();
extern "C" void impl__OnTrackCaptionButtons_CMFCTasksPane__MEAAXVCPoint___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCTasksPane__UEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__PreTranslateMessage_CMFCTasksPane__UEAAHPEAUtagMSG___Z();
extern "C" void impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__RecalcLayout_CPane__UEAAXXZ();
extern "C" void impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__ReposTasks_CMFCTasksPane__MEAAHH_Z();
extern "C" void impl__SaveState_CMFCTasksPane__UEAAHPEB_WHI_Z();
extern "C" void impl__Serialize_CMFCTasksPane__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetActiveInGroup_CPane__UEAAXH_Z();
extern "C" void impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z();
extern "C" void impl__SetCaptionButtons_CMFCTasksPane__MEAAXXZ();
extern "C" void impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z();
extern "C" void impl__SetDragMode_CPane__MEAAXH_Z();
extern "C" void impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z();
extern "C" void impl__ShowCommandMessageString_CMFCTasksPane__UEAAXI_Z();
extern "C" void impl__ShowPane_CDockablePane__UEAAXHHH_Z();
extern "C" void impl__Slide_CDockablePane__UEAAXHH_Z();
extern "C" void impl__StopCaptionButtonsTracking_CMFCTasksPane__MEAAXXZ();
extern "C" void impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ();
extern "C" void impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ();
extern "C" void impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z();
extern "C" void impl__ToggleAutoHide_CDockablePane__UEAAXXZ();
extern "C" void impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z();
extern "C" void impl__UndockPane_CDockablePane__UEAAXH_Z();
extern "C" void impl__Update_CMFCTasksPane__UEAAXXZ();
extern "C" void impl__WindowProc_CBasePane__MEAA_JI_K_J_Z();
extern "C" void impl__accHitTest_CBasePane__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z();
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
extern "C" void MS_ABI impl___1CMFCTasksPane__UEAA_XZ(void*);
static void* MS_ABI CMFCTasksPane_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCTasksPane__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCTasksPane[252] = {
    (void*)&impl__GetRuntimeClass_CMFCTasksPane__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x144000
    (void*)&CMFCTasksPane_DeletingDtor,   // 1 +0x8 CMFCTasksPane::~CMFCTasksPane() [vector deleting]
    (void*)&impl__Serialize_CMFCTasksPane__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x148f80
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCTasksPane__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x144520
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&impl__GetScrollBarCtrl_CMFCTasksPane__UEBAPEAVCScrollBar__H_Z,   // 32 +0x100 0x147f00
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
    (void*)&inline_3a60,   // 49 +0x188 0x3a60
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCTasksPane__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x149780
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CDockablePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&inline_8700,   // 94 +0x2f0 inline RVA 0x8700 BOOL CBasePane::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&inline_3a60,   // 96 +0x300 inline RVA 0x3a60 BOOL CDockablePane::IsResizable() const
    (void*)&impl__IsVisible_CDockablePane__UEBAHXZ,   // 97 +0x308 0x454e0
    (void*)&inline_8730,   // 98 +0x310 inline RVA 0x8730 BOOL CBasePane::DoesAllowDynInsertBefore() const
    (void*)&inline_12dc0,   // 99 +0x318 inline RVA 0x12dc0 BOOL CDockablePane::CanAcceptPane(const CBasePane *) const
    (void*)&inline_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&inline_3a60,   // 101 +0x328 inline RVA 0x3a60 BOOL CDockablePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&inline_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&inline_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&impl__GetCaptionHeight_CDockablePane__UEBAHXZ,   // 107 +0x358 0x466d0
    (void*)&impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ,   // 108 +0x360 0x460a0
    (void*)&inline_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&inline_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&inline_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ,   // 112 +0x380 0xc7a0
    (void*)&inline_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&inline_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&inline_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&inline_87e0,   // 116 +0x3a0 inline RVA 0x87e0 BOOL CBasePane::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&inline_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&impl__CanAutoHide_CDockablePane__UEBAHXZ,   // 119 +0x3b8 0x46500
    (void*)&inline_3a60,   // 120 +0x3c0 inline RVA 0x3a60 BOOL CBasePane::CanFocus() const
    (void*)&inline_12e30,   // 121 +0x3c8 inline RVA 0x12e30 BOOL CDockablePane::IsAutoHideMode() const
    (void*)&inline_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&inline_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&inline_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&inline_8850,   // 125 +0x3e8 inline RVA 0x8850 void CBasePane::EnableDocking(DWORD)
    (void*)&impl__EnableGripper_CDockablePane__UEAAXH_Z,   // 126 +0x3f0 0x40310
    (void*)&inline_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z,   // 130 +0x410 0x44090
    (void*)&inline_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&inline_88e0,   // 132 +0x420 inline RVA 0x88e0 CSize CBasePane::StretchPane(int, BOOL)
    (void*)&inline_27d0,   // 133 +0x428 inline RVA 0x27d0 void CBasePane::AdjustLayout()
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CMFCTasksPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0x149870
    (void*)&inline_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z,   // 137 +0x448 0x404f0
    (void*)&impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z,   // 138 +0x450 0x405b0
    (void*)&impl__ShowPane_CDockablePane__UEAAXHHH_Z,   // 139 +0x458 0x44b90
    (void*)&impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z,   // 140 +0x460 0xb3e0
    (void*)&impl__LoadState_CMFCTasksPane__UEAAHPEB_WHI_Z,   // 141 +0x468 0x149ec0
    (void*)&impl__SaveState_CMFCTasksPane__UEAAHPEB_WHI_Z,   // 142 +0x470 0x149c30
    (void*)&impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z,   // 143 +0x478 0xb500
    (void*)&impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z,   // 144 +0x480 0xb620
    (void*)&impl__CopyState_CBasePane__UEAAXPEAV1__Z,   // 145 +0x488 0xcdc0
    (void*)&impl__UndockPane_CDockablePane__UEAAXH_Z,   // 146 +0x490 0x44ed0
    (void*)&impl__OnUpdateCmdUI_CMFCTasksPane__UEAAXPEAVCFrameWnd__H_Z,   // 147 +0x498 0x14a710
    (void*)&impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z,   // 148 +0x4a0 0xced0
    (void*)&inline_3a60,   // 149 +0x4a8 inline RVA 0x3a60 BOOL CBasePane::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&impl__OnSetAccData_CMFCTasksPane__UEAAHJ_Z,   // 151 +0x4b8 0x14bb50
    (void*)&inline_3a60,   // 152 +0x4c0 inline RVA 0x3a60 BOOL CMFCTasksPane::IsAccessibilityCompatible()
    (void*)&inline_27d0,   // 153 +0x4c8 inline RVA 0x27d0 void CBasePane::AccNotifyObjectFocusEvent(int)
    (void*)&impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x92b0
    (void*)&impl__DoPaint_CMFCTasksPane__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0x148690
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&inline_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&inline_8890,   // 158 +0x4f0 inline RVA 0x8890 void CPane::GetMinSize(CSize &) const
    (void*)&inline_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&inline_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&inline_3a60,   // 164 +0x520 inline RVA 0x3a60 BOOL CPane::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&inline_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&inline_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&inline_88e0,   // 171 +0x558 inline RVA 0x88e0 CSize CPane::CalcSize(BOOL)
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
    (void*)&inline_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&inline_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&inline_27d0,   // 190 +0x5f0 inline RVA 0x27d0 void CDockablePane::OnContinueMoving()
    (void*)&impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z,   // 191 +0x5f8 0x40ef0
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x40460
    (void*)&inline_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
    (void*)&inline_27d0,   // 195 +0x618 inline RVA 0x27d0 void CPane::OnAfterStretch(int)
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x43d10
    (void*)&impl__EnterDragMode_CDockablePane__MEAAXH_Z,   // 199 +0x638 0x41fd0
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ,   // 201 +0x648 0x41410
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z,   // 202 +0x650 0x40100
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 203 +0x658 0x400a0
    (void*)&impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 204 +0x660 0x40190
    (void*)&inline_3fdd0,   // 205 +0x668 inline RVA 0x3fdd0 void CDockablePane::GetTabArea(CRect &, CRect &) const
    (void*)&inline_3a60,   // 206 +0x670 inline RVA 0x3a60 BOOL CDockablePane::IsTabLocationBottom() const
    (void*)&impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z,   // 207 +0x678 0x40fd0
    (void*)&impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z,   // 208 +0x680 0x46080
    (void*)&inline_3a60,   // 209 +0x688 inline RVA 0x3a60 BOOL CDockablePane::HasAutoHideMode() const
    (void*)&inline_12e40,   // 210 +0x690 inline RVA 0x12e40 BOOL CDockablePane::IsAutohideAllEnabled() const
    (void*)&impl__Slide_CDockablePane__UEAAXHH_Z,   // 211 +0x698 0x42ee0
    (void*)&impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z,   // 212 +0x6a0 0x45ec0
    (void*)&impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z,   // 213 +0x6a8 0x436e0
    (void*)&impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ,   // 214 +0x6b0 0x43be0
    (void*)&impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z,   // 215 +0x6b8 0x443d0
    (void*)&impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z,   // 216 +0x6c0 0x44540
    (void*)&inline_12e50,   // 217 +0x6c8 inline RVA 0x12e50 void CDockablePane::OnAfterDockFromMiniFrame()
    (void*)&impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z,   // 218 +0x6d0 0x42300
    (void*)&inline_12e80,   // 219 +0x6d8 inline RVA 0x12e80 BOOL CDockablePane::DockToRecentPos()
    (void*)&impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z,   // 220 +0x6e0 0x41fe0
    (void*)&inline_12eb0,   // 221 +0x6e8 inline RVA 0x12eb0 BOOL CDockablePane::IsHideInAutoHideMode() const
    (void*)&inline_12ec0,   // 222 +0x6f0 inline RVA 0x12ec0 UINT CDockablePane::GetAHSlideMode() const
    (void*)&impl__CopyState_CDockablePane__UEAAXPEAV1__Z,   // 223 +0x6f8 0x465c0
    (void*)&impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ,   // 224 +0x700 0x41500
    (void*)&impl__OnPressButtons_CMFCTasksPane__MEAAXI_Z,   // 225 +0x708 0x148ce0
    (void*)&impl__DrawCaption_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z,   // 226 +0x710 0x148e60
    (void*)&impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z,   // 227 +0x718 0x44a30
    (void*)&impl__OnTrackCaptionButtons_CMFCTasksPane__MEAAXVCPoint___Z,   // 228 +0x720 0x1498d0
    (void*)&impl__StopCaptionButtonsTracking_CMFCTasksPane__MEAAXXZ,   // 229 +0x728 0x1498f0
    (void*)&impl__SetCaptionButtons_CMFCTasksPane__MEAAXXZ,   // 230 +0x730 0x148b60
    (void*)&impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ,   // 231 +0x738 0x42570
    (void*)&impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z,   // 232 +0x740 0x42720
    (void*)&impl__OnSlide_CDockablePane__MEAAXH_Z,   // 233 +0x748 0x42950
    (void*)&impl__OnPressBackButton_CMFCTasksPane__UEAAXXZ,   // 234 +0x750 0x148d60
    (void*)&impl__OnPressForwardButton_CMFCTasksPane__UEAAXXZ,   // 235 +0x758 0x148d90
    (void*)&impl__OnPressHomeButton_CMFCTasksPane__UEAAXXZ,   // 236 +0x760 0x148dc0
    (void*)&impl__OnPressOtherButton_CMFCTasksPane__UEAAXPEAVCMFCCaptionMenuButton__PEAVCWnd___Z,   // 237 +0x768 0x148e00
    (void*)&impl__OnClickTask_CMFCTasksPane__UEAAXHHI_K_Z,   // 238 +0x770 0x147aa0
    (void*)&impl__OnOK_CMFCTasksPane__UEAAXXZ,   // 239 +0x778 0x1499f0
    (void*)&impl__OnCancel_CMFCTasksPane__UEAAXXZ,   // 240 +0x780 0x149aa0
    (void*)&impl__ShowCommandMessageString_CMFCTasksPane__UEAAXI_Z,   // 241 +0x788 0x14a8d0
    (void*)&impl__Update_CMFCTasksPane__UEAAXXZ,   // 242 +0x790 0x14b8e0
    (void*)&inline_71e0,   // 243 +0x798 inline RVA 0x71e0 BOOL CMFCTasksPane::IsToolBox() const
    (void*)&impl__OnFillBackground_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z,   // 244 +0x7a0 0x1457d0
    (void*)&impl__OnDrawTasks_CMFCTasksPane__MEAAXPEAVCDC__VCRect___Z,   // 245 +0x7a8 0x145360
    (void*)&inline_27d0,   // 246 +0x7b0 inline RVA 0x27d0 void CMFCTasksPane::OnActivateTasksPanePage()
    (void*)&impl__GetMRUFileName_CMFCTasksPane__MEAAHPEAVCRecentFileList__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 247 +0x7b8 0x147e20
    (void*)&impl__GetTasksGroupBorders_CMFCTasksPane__MEBA_AVCSize__XZ,   // 248 +0x7c0 0x14bad0
    (void*)&inline_27d0,   // 249 +0x7c8 inline RVA 0x27d0 void CMFCTasksPane::ScrollChild(HWND, int)
    (void*)&impl__ReposTasks_CMFCTasksPane__MEAAHH_Z,   // 250 +0x7d0 0x144840
    (void*)&impl__GroupCaptionHitTest_CMFCTasksPane__MEBAPEAVCMFCTasksPaneTaskGroup__VCPoint___Z,   // 251 +0x7d8 0x147160
};

// Retail vftable of CTagManager: mfc140u RVA 0x3130a8, 5 slots.
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void*);
static void* MS_ABI CTagManager_DeletingDtor(void* p, unsigned int flags) { impl___1CTagManager__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CTagManager[5] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CTagManager_DeletingDtor,   // 1 +0x8 CTagManager::~CTagManager() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
};

// Retail vftable of CMFCTasksPaneTaskGroup: mfc140u RVA 0x314c80, 6 slots.
extern "C" void impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void MS_ABI openmfcDestroy_CMFCTasksPaneTaskGroup(void*);
static void* MS_ABI CMFCTasksPaneTaskGroup_DeletingDtor(void* p, unsigned int flags) { openmfcDestroy_CMFCTasksPaneTaskGroup(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCTasksPaneTaskGroup[6] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CMFCTasksPaneTaskGroup_DeletingDtor,   // 1 +0x8 CMFCTasksPaneTaskGroup::~CMFCTasksPaneTaskGroup() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z,   // 5 +0x28 0x1433b0
};

extern "C" void impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
extern "C" void impl__GetMessageMap_CCheckListBox__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z();
extern "C" void impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z();
extern "C" void impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z();
extern "C" void impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void MS_ABI openmfcDestroy_CCheckListBox(void*);
static void* MS_ABI CCheckListBox_DeletingDtor(void* p,unsigned flags) { openmfcDestroy_CCheckListBox(p); if(flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CCheckListBox[] = {
    (void*)&impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ, // 0
    (void*)&CCheckListBox_DeletingDtor, // 1
    (void*)&inline_27d0, // 2 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0, // 3 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0, // 4 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z, // 5
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ, // 6
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z, // 7
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z, // 8
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ, // 9
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ, // 10
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z, // 11
    (void*)&impl__GetMessageMap_CCheckListBox__MEBAPEBUAFX_MSGMAP__XZ, // 12
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ, // 13
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ, // 14
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ, // 15
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ, // 16
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ, // 17
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ, // 18
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z, // 19
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z, // 20
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z, // 21
    (void*)&impl__PreSubclassWindow_CWnd__UEAAXXZ, // 22
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z, // 23
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z, // 24
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z, // 25
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ, // 26
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z, // 27
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z, // 28
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ, // 29
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z, // 30
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z, // 31
    (void*)&impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z, // 32
    (void*)&impl__WinHelpW_CWnd__UEAAX_KI_Z, // 33
    (void*)&impl__HtmlHelpW_CWnd__UEAAX_KI_Z, // 34
    (void*)&impl__WinHelpInternal_CWnd__UEAAX_KI_Z, // 35
    (void*)&impl__ContinueModal_CWnd__UEAAHXZ, // 36
    (void*)&impl__EndModalLoop_CWnd__UEAAXH_Z, // 37
    (void*)&impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z, // 38
    (void*)&impl__EnsureStdObj_CWnd__UEAAJXZ, // 39
    (void*)&impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z, // 40
    (void*)&impl__get_accChildCount_CWnd__UEAAJPEAJ_Z, // 41
    (void*)&impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z, // 42
    (void*)&impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z, // 43
    (void*)&impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z, // 44
    (void*)&impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z, // 45
    (void*)&impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z, // 46
    (void*)&impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z, // 47
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z, // 48
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z, // 49
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z, // 50
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z, // 51
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z, // 52
    (void*)&impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z, // 53
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z, // 54
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z, // 55
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z, // 56
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z, // 57
    (void*)&impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z, // 58
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z, // 59
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z, // 60
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z, // 61
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z, // 62
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z, // 63
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z, // 64
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ, // 65
    (void*)&inline_27d0, // 66 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780, // 67 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790, // 68 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z, // 69
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z, // 70
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z, // 71
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z, // 72
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z, // 73
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ, // 74
    (void*)&impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z, // 75
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z, // 76
    (void*)&impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z, // 77
    (void*)&impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z, // 78
    (void*)&impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z, // 79
    (void*)&impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z, // 80
    (void*)&impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z, // 81
    (void*)&impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z, // 82
    (void*)&impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z, // 83
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ, // 84
    (void*)&impl__CheckAutoCenter_CWnd__UEAAHXZ, // 85
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ, // 86
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z, // 87
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z, // 88
    (void*)&impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z, // 89
    (void*)&impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ, // 90
    (void*)&impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z, // 91
    (void*)&impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z, // 92
    (void*)&impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z, // 93
    (void*)&impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z, // 94
    (void*)&impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z, // 95
    (void*)&impl__VKeyToItem_CListBox__UEAAHII_Z, // 96
    (void*)&impl__CharToItem_CListBox__UEAAHII_Z, // 97
    (void*)&impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z, // 98
};

// Retail vftable of CMFCStatusBar: mfc140u RVA 0x3110d8, 205 slots.
extern "C" void impl__CalcFixedLayout_CMFCStatusBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__ConvertToTabbedDocument_CPane__UEAAXH_Z();
extern "C" void impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z();
extern "C" void impl__DoPaint_CMFCStatusBar__MEAAXPEAVCDC___Z();
extern "C" void impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__EnterDragMode_CPane__MEAAXH_Z();
extern "C" void impl__GetExtendedArea_CMFCStatusBar__UEBAHAEAVCRect___Z();
extern "C" void impl__GetMessageMap_CMFCStatusBar__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CMFCStatusBar__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z();
extern "C" void impl__IsDocked_CBasePane__UEBAHXZ();
extern "C" void impl__IsVisible_CBasePane__UEBAHXZ();
extern "C" void impl__LoadState_CPane__UEAAHPEB_WHI_Z();
extern "C" void impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z();
extern "C" void impl__OnContinueMoving_CPane__MEAAXXZ();
extern "C" void impl__OnDrawPane_CMFCStatusBar__MEAAXPEAVCDC__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__OnPressCloseButton_CPane__UEAAXXZ();
extern "C" void impl__OnSetAccData_CBasePane__UEAAHJ_Z();
extern "C" void impl__OnToolHitTest_CMFCStatusBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCStatusBar__MEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__PreCreateWindow_CMFCStatusBar__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RecalcLayout_CMFCStatusBar__MEAAXXZ();
extern "C" void impl__SaveState_CPane__UEAAHPEB_WHI_Z();
extern "C" void impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetPaneText_CMFCStatusBar__UEAAHHPEB_WH_Z();
extern "C" void impl__ShowPane_CBasePane__UEAAXHHH_Z();
extern "C" void impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ();
extern "C" void impl__UndockPane_CPane__UEAAXH_Z();
extern "C" void MS_ABI impl___1CMFCStatusBar__UEAA_XZ(void*);
static void* MS_ABI CMFCStatusBar_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCStatusBar__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCStatusBar[205] = {
    (void*)&impl__GetRuntimeClass_CMFCStatusBar__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x136110
    (void*)&CMFCStatusBar_DeletingDtor,   // 1 +0x8 CMFCStatusBar::~CMFCStatusBar() [vector deleting]
    (void*)&impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z,   // 2 +0x10 0xc2e0
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCStatusBar__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1351a0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CMFCStatusBar__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x133dd0
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CMFCStatusBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x135ea0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_3a60,   // 49 +0x188 0x3a60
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0xcb30
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CBasePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&inline_8700,   // 94 +0x2f0 inline RVA 0x8700 BOOL CBasePane::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&inline_71e0,   // 96 +0x300 inline RVA 0x71e0 BOOL CPane::IsResizable() const
    (void*)&impl__IsVisible_CBasePane__UEBAHXZ,   // 97 +0x308 0xb310
    (void*)&inline_71e0,   // 98 +0x310 inline RVA 0x71e0 BOOL CMFCStatusBar::DoesAllowDynInsertBefore() const
    (void*)&inline_71e0,   // 99 +0x318 inline RVA 0x71e0 BOOL CBasePane::CanAcceptPane(const CBasePane *) const
    (void*)&inline_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&inline_71e0,   // 101 +0x328 inline RVA 0x71e0 BOOL CBasePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&inline_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&inline_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&inline_71e0,   // 107 +0x358 inline RVA 0x71e0 int CBasePane::GetCaptionHeight() const
    (void*)&inline_71e0,   // 108 +0x360 inline RVA 0x71e0 BOOL CPane::IsInFloatingMultiPaneFrameWnd() const
    (void*)&inline_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&inline_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&inline_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ,   // 112 +0x380 0xc7a0
    (void*)&inline_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&inline_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&inline_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&inline_87e0,   // 116 +0x3a0 inline RVA 0x87e0 BOOL CBasePane::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&inline_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&inline_8800,   // 119 +0x3b8 inline RVA 0x8800 BOOL CBasePane::CanAutoHide() const
    (void*)&inline_3a60,   // 120 +0x3c0 inline RVA 0x3a60 BOOL CBasePane::CanFocus() const
    (void*)&inline_71e0,   // 121 +0x3c8 inline RVA 0x71e0 BOOL CBasePane::IsAutoHideMode() const
    (void*)&inline_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&inline_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&inline_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&inline_8850,   // 125 +0x3e8 inline RVA 0x8850 void CBasePane::EnableDocking(DWORD)
    (void*)&inline_27d0,   // 126 +0x3f0 inline RVA 0x27d0 void CBasePane::EnableGripper(BOOL)
    (void*)&inline_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&inline_71e0,   // 130 +0x410 inline RVA 0x71e0 BOOL CPane::DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL)
    (void*)&inline_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&inline_88e0,   // 132 +0x420 inline RVA 0x88e0 CSize CBasePane::StretchPane(int, BOOL)
    (void*)&inline_27d0,   // 133 +0x428 inline RVA 0x27d0 void CBasePane::AdjustLayout()
    (void*)&impl__RecalcLayout_CMFCStatusBar__MEAAXXZ,   // 134 +0x430 0x1359d0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&inline_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z,   // 137 +0x448 0xa09c0
    (void*)&impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z,   // 138 +0x450 0xa09f0
    (void*)&impl__ShowPane_CBasePane__UEAAXHHH_Z,   // 139 +0x458 0xbf90
    (void*)&impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z,   // 140 +0x460 0xb3e0
    (void*)&impl__LoadState_CPane__UEAAHPEB_WHI_Z,   // 141 +0x468 0xa1ca0
    (void*)&impl__SaveState_CPane__UEAAHPEB_WHI_Z,   // 142 +0x470 0xa1f20
    (void*)&impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z,   // 143 +0x478 0xb500
    (void*)&impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z,   // 144 +0x480 0xb620
    (void*)&impl__CopyState_CBasePane__UEAAXPEAV1__Z,   // 145 +0x488 0xcdc0
    (void*)&impl__UndockPane_CPane__UEAAXH_Z,   // 146 +0x490 0xa2440
    (void*)&impl__OnUpdateCmdUI_CMFCStatusBar__MEAAXPEAVCFrameWnd__H_Z,   // 147 +0x498 0x135d50
    (void*)&impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z,   // 148 +0x4a0 0xced0
    (void*)&inline_71e0,   // 149 +0x4a8 inline RVA 0x71e0 BOOL CMFCStatusBar::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&inline_3a60,   // 151 +0x4b8 0x3a60
    (void*)&inline_3a60,   // 152 +0x4c0 inline RVA 0x3a60 BOOL CBasePane::IsAccessibilityCompatible()
    (void*)&inline_27d0,   // 153 +0x4c8 inline RVA 0x27d0 void CBasePane::AccNotifyObjectFocusEvent(int)
    (void*)&impl__CalcFixedLayout_CMFCStatusBar__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x134e40
    (void*)&impl__DoPaint_CMFCStatusBar__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0x134f60
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&inline_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&inline_8890,   // 158 +0x4f0 inline RVA 0x8890 void CPane::GetMinSize(CSize &) const
    (void*)&inline_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&inline_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&inline_71e0,   // 164 +0x520 inline RVA 0x71e0 BOOL CMFCStatusBar::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&inline_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&inline_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&inline_88e0,   // 171 +0x558 inline RVA 0x88e0 CSize CPane::CalcSize(BOOL)
    (void*)&impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z,   // 172 +0x560 0xa0b80
    (void*)&impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z,   // 173 +0x568 0xa0cf0
    (void*)&inline_88f0,   // 174 +0x570 inline RVA 0x88f0 CPane *CPane::DockPaneStandard(BOOL &)
    (void*)&impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z,   // 175 +0x578 0xa1150
    (void*)&impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z,   // 176 +0x580 0xa2290
    (void*)&impl__OnProcessDblClk_CPane__UEAAXXZ,   // 177 +0x588 0xa1ac0
    (void*)&inline_3a60,   // 178 +0x590 0x3a60
    (void*)&impl__OnAfterFloat_CPane__UEAAXXZ,   // 179 +0x598 0xa0380
    (void*)&impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 180 +0x5a0 0x9f4f0
    (void*)&impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 181 +0x5a8 0x9f540
    (void*)&impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z,   // 182 +0x5b0 0xa0fd0
    (void*)&impl__AdjustSizeImmediate_CPane__UEAAXH_Z,   // 183 +0x5b8 0xa24a0
    (void*)&inline_27d0,   // 184 +0x5c0 inline RVA 0x27d0 void CPane::ToggleAutoHide()
    (void*)&impl__OnPressCloseButton_CPane__UEAAXXZ,   // 185 +0x5c8 0xa3010
    (void*)&inline_27d0,   // 186 +0x5d0 0x27d0
    (void*)&impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z,   // 187 +0x5d8 0xa2730
    (void*)&inline_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&inline_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&impl__OnContinueMoving_CPane__MEAAXXZ,   // 190 +0x5f0 0xa0410
    (void*)&inline_27d0,   // 191 +0x5f8 inline RVA 0x27d0 void CPane::OnDrawDragRect(LPCRECT, LPCRECT)
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&inline_27d0,   // 193 +0x608 inline RVA 0x27d0 void CPane::OnAfterDock(CBasePane *, LPCRECT, AFX_DOCK_METHOD)
    (void*)&inline_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
    (void*)&inline_27d0,   // 195 +0x618 inline RVA 0x27d0 void CPane::OnAfterStretch(int)
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x9ff80
    (void*)&impl__EnterDragMode_CPane__MEAAXH_Z,   // 199 +0x638 0x9f960
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ,   // 201 +0x648 0x9fa30
    (void*)&impl__SetPaneText_CMFCStatusBar__UEAAHHPEB_WH_Z,   // 202 +0x650 0x134720
    (void*)&impl__GetExtendedArea_CMFCStatusBar__UEBAHAEAVCRect___Z,   // 203 +0x658 0x136120
    (void*)&impl__OnDrawPane_CMFCStatusBar__MEAAXPEAVCDC__PEAVCMFCStatusBarPaneInfo___Z,   // 204 +0x660 0x1356d0
};

// Retail vftable of CVSListBox: mfc140u RVA 0x31f748, 118 slots.
extern "C" void impl__AddItem_CVSListBox__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z();
extern "C" void impl__EditItem_CVSListBox__UEAAHH_Z();
extern "C" void impl__GetCount_CVSListBox__UEBAHXZ();
extern "C" void impl__GetItemData_CVSListBox__UEBA_KH_Z();
extern "C" void impl__GetItemText_CVSListBox__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z();
extern "C" void impl__GetMessageMap_CVSListBox__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CVSListBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetSelItem_CVSListBox__UEBAHXZ();
extern "C" void impl__OnCreateList_CVSListBox__MEAAPEAVCWnd__XZ();
extern "C" void impl__OnSizeList_CVSListBox__MEAAXXZ();
extern "C" void impl__PreTranslateMessage_CVSListBox__UEAAHPEAUtagMSG___Z();
extern "C" void impl__RemoveItem_CVSListBox__UEAAHH_Z();
extern "C" void impl__SelectItem_CVSListBox__UEAAHH_Z();
extern "C" void impl__SetItemData_CVSListBox__UEAAXH_K_Z();
extern "C" void impl__SetItemText_CVSListBox__MEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void MS_ABI impl___1CVSListBox__UEAA_XZ(void*);
static void* MS_ABI CVSListBox_DeletingDtor(void* p, unsigned int flags) { impl___1CVSListBox__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CVSListBox[118] = {
    (void*)&impl__GetRuntimeClass_CVSListBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c4b80
    (void*)&CVSListBox_DeletingDtor,   // 1 +0x8 CVSListBox::~CVSListBox() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CVSListBox__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1c65a0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&impl__PreSubclassWindow_CVSListBoxBase__MEAAXXZ,   // 22 +0xb0 0x1c5000
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&impl__OnCommand_CVSListBoxBase__MEAAH_K_J_Z,   // 63 +0x1f8 0x1c5c00
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CVSListBox__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x1c6f80
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CStatic__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CStatic__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ae0
    (void*)&inline_27d0,   // 92 +0x2e0 0x27d0
    (void*)&impl__AddItem_CVSListBox__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z,   // 93 +0x2e8 0x1c66e0
    (void*)&impl__RemoveItem_CVSListBox__UEAAHH_Z,   // 94 +0x2f0 0x1c6b00
    (void*)&impl__GetCount_CVSListBox__UEBAHXZ,   // 95 +0x2f8 0x1c67e0
    (void*)&impl__GetSelItem_CVSListBox__UEBAHXZ,   // 96 +0x300 0x1c69c0
    (void*)&impl__SelectItem_CVSListBox__UEAAHH_Z,   // 97 +0x308 0x1c6a00
    (void*)&impl__GetItemText_CVSListBox__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z,   // 98 +0x310 0x1c6820
    (void*)&impl__SetItemText_CVSListBox__MEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 99 +0x318 0x1c6f30
    (void*)&impl__GetItemData_CVSListBox__UEBA_KH_Z,   // 100 +0x320 0x1c6870
    (void*)&impl__SetItemData_CVSListBox__UEAAXH_K_Z,   // 101 +0x328 0x1c6890
    (void*)&impl__EditItem_CVSListBox__UEAAHH_Z,   // 102 +0x330 0x1c6ce0
    (void*)&impl__OnClickButton_CVSListBoxBase__UEAAXH_Z,   // 103 +0x338 0x1c5cc0
    (void*)&impl__OnKey_CVSListBoxBase__UEAAXGE_Z,   // 104 +0x340 0x1c5fe0
    (void*)&impl__OnEndEditLabel_CVSListBoxBase__UEAAXPEB_W_Z,   // 105 +0x348 0x1c6150
    (void*)&inline_88a0,   // 106 +0x350 inline RVA 0x88a0 int CVSListBoxBase::OnGetImage(LVITEMW *)
    (void*)&inline_27d0,   // 107 +0x358 inline RVA 0x27d0 void CVSListBoxBase::OnSelectionChanged()
    (void*)&inline_3a60,   // 108 +0x360 inline RVA 0x3a60 BOOL CVSListBoxBase::OnBeforeRemoveItem(int)
    (void*)&inline_27d0,   // 109 +0x368 inline RVA 0x27d0 void CVSListBoxBase::OnAfterAddItem(int)
    (void*)&inline_27d0,   // 110 +0x370 inline RVA 0x27d0 void CVSListBoxBase::OnAfterRenameItem(int)
    (void*)&inline_27d0,   // 111 +0x378 inline RVA 0x27d0 void CVSListBoxBase::OnAfterMoveItemUp(int)
    (void*)&inline_27d0,   // 112 +0x380 inline RVA 0x27d0 void CVSListBoxBase::OnAfterMoveItemDown(int)
    (void*)&inline_27d0,   // 113 +0x388 inline RVA 0x27d0 void CVSListBoxBase::OnBrowse()
    (void*)&impl__CreateNewItem_CVSListBoxBase__MEAAXXZ,   // 114 +0x390 0x1c5f40
    (void*)&inline_17fc70,   // 115 +0x398 inline RVA 0x17fc70 HWND CVSListBox::GetListHwnd() const
    (void*)&impl__OnCreateList_CVSListBox__MEAAPEAVCWnd__XZ,   // 116 +0x3a0 0x1c65b0
    (void*)&impl__OnSizeList_CVSListBox__MEAAXXZ,   // 117 +0x3a8 0x1c6e70
};

// Retail vftable of CMFCEditBrowseCtrl: mfc140u RVA 0x2e8798, 96 slots.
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
extern "C" void impl__GetMessageMap_CMFCEditBrowseCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMFCEditBrowseCtrl__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBrowse_CMFCEditBrowseCtrl__UEAAXXZ();
extern "C" void impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI impl___1CMFCEditBrowseCtrl__UEAA_XZ(void*);
static void* MS_ABI CMFCEditBrowseCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCEditBrowseCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCEditBrowseCtrl[96] = {
    (void*)&impl__GetRuntimeClass_CMFCEditBrowseCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x5f260
    (void*)&CMFCEditBrowseCtrl_DeletingDtor,   // 1 +0x8 CMFCEditBrowseCtrl::~CMFCEditBrowseCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCEditBrowseCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x5f480
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x60ad0
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__OnBrowse_CMFCEditBrowseCtrl__UEAAXXZ,   // 91 +0x2d8 0x5fbc0
    (void*)&impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z,   // 92 +0x2e0 0x5f800
    (void*)&impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ,   // 93 +0x2e8 0x5fb00
    (void*)&impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ,   // 94 +0x2f0 0x60870
    (void*)&impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 95 +0x2f8 0x60140
};

// Retail vftable of CMFCPropertyGridToolTipCtrl: mfc140u RVA 0x2fb6e8, 92 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CMFCPropertyGridToolTipCtrl__UEAAHPEAVCWnd___Z();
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
extern "C" void impl__GetMessageMap_CMFCPropertyGridToolTipCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMFCPropertyGridToolTipCtrl__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void impl__PreTranslateMessage_CMFCPropertyGridToolTipCtrl__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(void*);
static void* MS_ABI CMFCPropertyGridToolTipCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPropertyGridToolTipCtrl[92] = {
    (void*)&impl__GetRuntimeClass_CMFCPropertyGridToolTipCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xcc4f0
    (void*)&CMFCPropertyGridToolTipCtrl_DeletingDtor,   // 1 +0x8 CMFCPropertyGridToolTipCtrl::~CMFCPropertyGridToolTipCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCPropertyGridToolTipCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xcc620
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCPropertyGridToolTipCtrl__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0xcce10
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CMFCPropertyGridToolTipCtrl__UEAAHPEAVCWnd___Z,   // 91 +0x2d8 0xcc630
};

// Retail vftable of CMFCTasksPaneToolBar: mfc140u RVA 0x3143c8, 271 slots.
extern "C" void impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ();
extern "C" void impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z();
extern "C" void impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z();
extern "C" void impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z();
extern "C" void impl__AdjustLayout_CMFCTasksPaneToolBar__MEAAXXZ();
extern "C" void impl__AdjustLocations_CMFCTasksPaneToolBar__MEAAXXZ();
extern "C" void impl__AdjustSizeImmediate_CPane__UEAAXH_Z();
extern "C" void impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z();
extern "C" void impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z();
extern "C" void impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z();
extern "C" void impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ();
extern "C" void impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z();
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CanBeRestored_CMFCToolBar__UEBAHXZ();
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
extern "C" void impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z();
extern "C" void impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z();
extern "C" void impl__EnableDocking_CMFCToolBar__UEAAXK_Z();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__EnterDragMode_CPane__MEAAXH_Z();
extern "C" void impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z();
extern "C" void impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z();
extern "C" void impl__GetAvailableExpandSize_CPane__UEBAHXZ();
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
extern "C" void impl__GetMessageMap_CMFCTasksPaneToolBar__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z();
extern "C" void impl__GetRowHeight_CMFCToolBar__UEBAHXZ();
extern "C" void impl__GetRuntimeClass_CMFCTasksPaneToolBar__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void impl__OnChangeHot_CMFCToolBar__UEAAXH_Z();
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
extern "C" void impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z();
extern "C" void impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z();
extern "C" void impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__OnUserToolTip_CMFCTasksPaneToolBar__MEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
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
extern "C" void impl__RestoreFocus_CMFCToolBar__UEAAXXZ();
extern "C" void impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ();
extern "C" void impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z();
extern "C" void impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z();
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
extern "C" void MS_ABI openmfcDestroy_CMFCTasksPaneToolBar(void*);
static void* MS_ABI CMFCTasksPaneToolBar_DeletingDtor(void* p, unsigned int flags) { openmfcDestroy_CMFCTasksPaneToolBar(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCTasksPaneToolBar[271] = {
    (void*)&impl__GetRuntimeClass_CMFCTasksPaneToolBar__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x143ae0
    (void*)&CMFCTasksPaneToolBar_DeletingDtor,   // 1 +0x8 CMFCTasksPaneToolBar::~CMFCTasksPaneToolBar() [vector deleting]
    (void*)&impl__Serialize_CMFCToolBar__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x153070
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCTasksPaneToolBar__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x143b20
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x14ff80
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_3a60,   // 49 +0x188 0x3a60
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
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z,   // 69 +0x228 0x154940
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_8860,   // 91 +0x2d8 inline RVA 0x8860 BOOL CBasePane::IsHorizontal() const
    (void*)&impl__IsDocked_CBasePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&inline_23a50,   // 94 +0x2f0 inline RVA 0x23a50 BOOL CMFCToolBar::IsFloating() const
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&inline_71e0,   // 96 +0x300 inline RVA 0x71e0 BOOL CPane::IsResizable() const
    (void*)&impl__IsVisible_CBasePane__UEBAHXZ,   // 97 +0x308 0xb310
    (void*)&inline_8730,   // 98 +0x310 inline RVA 0x8730 BOOL CBasePane::DoesAllowDynInsertBefore() const
    (void*)&inline_71e0,   // 99 +0x318 inline RVA 0x71e0 BOOL CBasePane::CanAcceptPane(const CBasePane *) const
    (void*)&inline_8900,   // 100 +0x320 inline RVA 0x8900 BOOL CPane::CanBeDocked(CBasePane *) const
    (void*)&inline_71e0,   // 101 +0x328 inline RVA 0x71e0 BOOL CBasePane::CanBeAttached() const
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&inline_8750,   // 104 +0x340 inline RVA 0x8750 DWORD CBasePane::GetEnabledAlignment() const
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&inline_8760,   // 106 +0x350 inline RVA 0x8760 CDockSite *CBasePane::GetParentDockSite() const
    (void*)&inline_71e0,   // 107 +0x358 inline RVA 0x71e0 int CBasePane::GetCaptionHeight() const
    (void*)&inline_71e0,   // 108 +0x360 inline RVA 0x71e0 BOOL CPane::IsInFloatingMultiPaneFrameWnd() const
    (void*)&inline_8770,   // 109 +0x368 inline RVA 0x8770 BOOL CBasePane::GetRecentVisibleState() const
    (void*)&inline_8780,   // 110 +0x370 inline RVA 0x8780 BOOL CBasePane::IsRestoredFromRegistry() const
    (void*)&inline_8790,   // 111 +0x378 inline RVA 0x8790 void CBasePane::SetRestoredFromRegistry(BOOL)
    (void*)&inline_3a60,   // 112 +0x380 inline RVA 0x3a60 AFX_DOCK_TYPE CMFCBaseToolBar::GetDockingMode() const
    (void*)&inline_87a0,   // 113 +0x388 inline RVA 0x87a0 HICON CBasePane::GetPaneIcon(BOOL)
    (void*)&inline_87c0,   // 114 +0x390 inline RVA 0x87c0 DWORD CBasePane::GetPaneStyle() const
    (void*)&inline_87d0,   // 115 +0x398 inline RVA 0x87d0 DWORD CBasePane::GetControlBarStyle() const
    (void*)&inline_23a60,   // 116 +0x3a0 inline RVA 0x23a60 BOOL CMFCToolBar::CanBeClosed() const
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&inline_87f0,   // 118 +0x3b0 inline RVA 0x87f0 BOOL CBasePane::CanBeResized() const
    (void*)&inline_8800,   // 119 +0x3b8 inline RVA 0x8800 BOOL CBasePane::CanAutoHide() const
    (void*)&inline_71e0,   // 120 +0x3c0 inline RVA 0x71e0 BOOL CMFCToolBar::CanFocus() const
    (void*)&inline_71e0,   // 121 +0x3c8 inline RVA 0x71e0 BOOL CBasePane::IsAutoHideMode() const
    (void*)&inline_8810,   // 122 +0x3d0 inline RVA 0x8810 void CBasePane::SetPaneAlignment(DWORD)
    (void*)&inline_8830,   // 123 +0x3d8 inline RVA 0x8830 void CBasePane::SetPaneStyle(DWORD)
    (void*)&inline_8840,   // 124 +0x3e0 inline RVA 0x8840 void CBasePane::SetControlBarStyle(DWORD)
    (void*)&impl__EnableDocking_CMFCToolBar__UEAAXK_Z,   // 125 +0x3e8 0x15a600
    (void*)&inline_27d0,   // 126 +0x3f0 inline RVA 0x27d0 void CBasePane::EnableGripper(BOOL)
    (void*)&inline_27d0,   // 127 +0x3f8 inline RVA 0x27d0 void CBasePane::OnDrawCaption()
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&inline_71e0,   // 130 +0x410 inline RVA 0x71e0 BOOL CPane::DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL)
    (void*)&inline_27d0,   // 131 +0x418 inline RVA 0x27d0 void CBasePane::OnMovePaneDivider(CPaneDivider *)
    (void*)&impl__StretchPane_CMFCToolBar__UEAA_AVCSize__HH_Z,   // 132 +0x420 0x154c40
    (void*)&impl__AdjustLayout_CMFCTasksPaneToolBar__MEAAXXZ,   // 133 +0x428 0x143f80
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&inline_27d0,   // 136 +0x440 inline RVA 0x27d0 void CBasePane::OnRemoveFromMiniFrame(CPaneFrameWnd *)
    (void*)&impl__OnBeforeChangeParent_CMFCToolBar__MEAAXPEAVCWnd__H_Z,   // 137 +0x448 0x15a140
    (void*)&inline_27d0,   // 138 +0x450 0x27d0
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
    (void*)&inline_3a60,   // 149 +0x4a8 inline RVA 0x3a60 BOOL CBasePane::HideInPrintPreviewMode() const
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z,   // 151 +0x4b8 0x15a190
    (void*)&inline_3a60,   // 152 +0x4c0 inline RVA 0x3a60 BOOL CBasePane::IsAccessibilityCompatible()
    (void*)&impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z,   // 153 +0x4c8 0x15a560
    (void*)&impl__CalcFixedLayout_CMFCToolBar__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x14f0b0
    (void*)&impl__DoPaint_CMFCToolBar__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0x14f290
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&inline_8880,   // 157 +0x4e8 inline RVA 0x8880 BOOL CPane::IsDragMode() const
    (void*)&inline_1c740,   // 158 +0x4f0 inline RVA 0x1c740 void CMFCBaseToolBar::GetMinSize(CSize &) const
    (void*)&inline_88a0,   // 159 +0x4f8 inline RVA 0x88a0 int CPane::GetResizeStep() const
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&inline_88b0,   // 162 +0x510 inline RVA 0x88b0 BOOL CPane::DoesAllowSiblingBars() const
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&inline_71e0,   // 164 +0x520 inline RVA 0x71e0 BOOL CMFCTasksPaneToolBar::AllowShowOnPaneMenu() const
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&inline_88c0,   // 167 +0x538 inline RVA 0x88c0 void CPane::SetExclusiveRowMode(BOOL)
    (void*)&inline_88d0,   // 168 +0x540 inline RVA 0x88d0 BOOL CPane::GetExclusiveRowMode() const
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z,   // 171 +0x558 0x154f90
    (void*)&impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z,   // 172 +0x560 0xa0b80
    (void*)&impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z,   // 173 +0x568 0xa0cf0
    (void*)&inline_88f0,   // 174 +0x570 inline RVA 0x88f0 CPane *CPane::DockPaneStandard(BOOL &)
    (void*)&impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z,   // 175 +0x578 0xa1150
    (void*)&impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z,   // 176 +0x580 0xa2290
    (void*)&impl__OnProcessDblClk_CPane__UEAAXXZ,   // 177 +0x588 0xa1ac0
    (void*)&inline_3a60,   // 178 +0x590 0x3a60
    (void*)&impl__OnAfterFloat_CMFCToolBar__MEAAXXZ,   // 179 +0x598 0x15a030
    (void*)&impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 180 +0x5a0 0x9f4f0
    (void*)&impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 181 +0x5a8 0x9f540
    (void*)&impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z,   // 182 +0x5b0 0xa0fd0
    (void*)&impl__AdjustSizeImmediate_CPane__UEAAXH_Z,   // 183 +0x5b8 0xa24a0
    (void*)&inline_27d0,   // 184 +0x5c0 inline RVA 0x27d0 void CPane::ToggleAutoHide()
    (void*)&impl__OnPressCloseButton_CPane__UEAAXXZ,   // 185 +0x5c8 0xa3010
    (void*)&inline_27d0,   // 186 +0x5d0 0x27d0
    (void*)&inline_71e0,   // 187 +0x5d8 inline RVA 0x71e0 BOOL CMFCBaseToolBar::OnShowControlBarMenu(CPoint)
    (void*)&inline_3a60,   // 188 +0x5e0 inline RVA 0x3a60 BOOL CPane::OnBeforeShowPaneMenu(CMenu &)
    (void*)&inline_3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CPane::OnAfterShowPaneMenu(int)
    (void*)&impl__OnContinueMoving_CPane__MEAAXXZ,   // 190 +0x5f0 0xa0410
    (void*)&inline_27d0,   // 191 +0x5f8 inline RVA 0x27d0 void CPane::OnDrawDragRect(LPCRECT, LPCRECT)
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CMFCToolBar__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x15a0a0
    (void*)&inline_27d0,   // 194 +0x610 inline RVA 0x27d0 void CPane::OnBeforeStretch(int &)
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
    (void*)&inline_23980,   // 216 +0x6c0 inline RVA 0x23980 int CMFCToolBar::GetColumnWidth() const
    (void*)&inline_71e0,   // 217 +0x6c8 inline RVA 0x71e0 BOOL CMFCTasksPaneToolBar::IsButtonExtraSizeAvailable() const
    (void*)&impl__Deactivate_CMFCToolBar__UEAAXXZ,   // 218 +0x6d0 0x157fc0
    (void*)&impl__RestoreFocus_CMFCToolBar__UEAAXXZ,   // 219 +0x6d8 0x158720
    (void*)&inline_23a40,   // 220 +0x6e0 inline RVA 0x23a40 BOOL CMFCToolBar::IsResourceChanged() const
    (void*)&impl__GetItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 221 +0x6e8 0x14ef30
    (void*)&impl__GetInvalidateItemRect_CMFCToolBar__UEBAXHPEAUtagRECT___Z,   // 222 +0x6f0 0x14ef70
    (void*)&impl__SetButtonStyle_CMFCToolBar__UEAAXHI_Z,   // 223 +0x6f8 0x14f040
    (void*)&inline_3a60,   // 224 +0x700 inline RVA 0x3a60 BOOL CMFCToolBar::AllowChangeTextLabels() const
    (void*)&inline_3a60,   // 225 +0x708 inline RVA 0x3a60 BOOL CMFCToolBar::OnBeforeRemoveButton(CMFCToolBarButton *, DROPEFFECT)
    (void*)&impl__RemoveStateFromRegistry_CMFCToolBar__UEAAHPEB_WHI_Z,   // 226 +0x710 0x153880
    (void*)&impl__CanBeRestored_CMFCToolBar__UEBAHXZ,   // 227 +0x718 0x156950
    (void*)&impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ,   // 228 +0x720 0x156520
    (void*)&inline_27d0,   // 229 +0x728 inline RVA 0x27d0 void CMFCToolBar::OnReset()
    (void*)&impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z,   // 230 +0x730 0x150390
    (void*)&impl__TranslateChar_CMFCToolBar__UEAAHI_Z,   // 231 +0x738 0x159570
    (void*)&impl__PrevMenu_CMFCToolBar__UEAAHXZ,   // 232 +0x740 0x157ae0
    (void*)&impl__NextMenu_CMFCToolBar__UEAAHXZ,   // 233 +0x748 0x157c30
    (void*)&impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z,   // 234 +0x750 0x1572f0
    (void*)&inline_27d0,   // 235 +0x758 inline RVA 0x27d0 void CMFCToolBar::OnFillBackground(CDC *)
    (void*)&impl__OnGlobalFontsChanged_CMFCToolBar__UEAAXXZ,   // 236 +0x760 0x15b360
    (void*)&impl__OnUserToolTip_CMFCTasksPaneToolBar__MEBAHPEAVCMFCToolBarButton__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 237 +0x768 0x143ec0
    (void*)&impl__OnChangeHot_CMFCToolBar__UEAAXH_Z,   // 238 +0x770 0x1576f0
    (void*)&impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ,   // 239 +0x778 0x15b6d0
    (void*)&impl__CalcLayout_CMFCToolBar__MEAA_AVCSize__KH_Z,   // 240 +0x780 0x154d70
    (void*)&impl__DrawButton_CMFCToolBar__MEAAHPEAVCDC__PEAVCMFCToolBarButton__PEAVCMFCToolBarImages__HH_Z,   // 241 +0x788 0x14fd00
    (void*)&impl__DrawDragCursor_CMFCToolBar__MEAAXPEAVCDC___Z,   // 242 +0x790 0x152db0
    (void*)&inline_5cbd0,   // 243 +0x798 inline RVA 0x5cbd0 CWnd *CMFCToolBar::GetCommandTarget() const
    (void*)&impl__AccGetButtonsCount_CMFCToolBar__MEAAHXZ,   // 244 +0x7a0 0x15ba50
    (void*)&impl__OnDrop_CMFCToolBar__MEAAHPEAVCOleDataObject__KVCPoint___Z,   // 245 +0x7a8 0x152520
    (void*)&impl__OnDragEnter_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 246 +0x7b0 0x152250
    (void*)&impl__OnDragLeave_CMFCToolBar__MEAAXXZ,   // 247 +0x7b8 0x152290
    (void*)&impl__OnDragOver_CMFCToolBar__MEAAKPEAVCOleDataObject__KVCPoint___Z,   // 248 +0x7c0 0x152340
    (void*)&impl__NotifyControlCommand_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__HH_K_J_Z,   // 249 +0x7c8 0x154b80
    (void*)&impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z,   // 250 +0x7d0 0x152a10
    (void*)&impl__AdjustLocations_CMFCTasksPaneToolBar__MEAAXXZ,   // 251 +0x7d8 0x143ba0
    (void*)&inline_71e0,   // 252 +0x7e0 inline RVA 0x71e0 BOOL CMFCToolBar::OnSendCommand(const CMFCToolBarButton *)
    (void*)&inline_71e0,   // 253 +0x7e8 inline RVA 0x71e0 BOOL CMFCToolBar::AllowSelectDisabled() const
    (void*)&inline_71e0,   // 254 +0x7f0 inline RVA 0x71e0 BOOL CMFCTasksPaneToolBar::AllowShowOnList() const
    (void*)&inline_71e0,   // 255 +0x7f8 inline RVA 0x71e0 BOOL CMFCToolBar::AlwaysSaveSelection() const
    (void*)&impl__DrawSeparator_CMFCToolBar__MEAAXPEAVCDC__AEBVCRect__H_Z,   // 256 +0x800 0x1561a0
    (void*)&impl__CreateDroppedButton_CMFCToolBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z,   // 257 +0x808 0x1561f0
    (void*)&inline_71e0,   // 258 +0x810 inline RVA 0x71e0 BOOL CMFCToolBar::OnKey(UINT)
    (void*)&impl__OnCustomizeMode_CMFCToolBar__MEAAXH_Z,   // 259 +0x818 0x156490
    (void*)&impl__EnableContextMenuItems_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z,   // 260 +0x820 0x157550
    (void*)&inline_23a70,   // 261 +0x828 inline RVA 0x23a70 BOOL CMFCToolBar::IsPureMenuButton(CMFCToolBarButton *) const
    (void*)&impl__OnCalcSeparatorRect_CMFCToolBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z,   // 262 +0x830 0x15ac70
    (void*)&impl__AddRemoveSeparator_CMFCToolBar__MEAAXPEBVCMFCToolBarButton__AEBVCPoint__1_Z,   // 263 +0x838 0x155fd0
    (void*)&impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z,   // 264 +0x840 0x1566f0
    (void*)&impl__CalcMaxButtonHeight_CMFCToolBar__MEAAHXZ,   // 265 +0x848 0x1590b0
    (void*)&inline_3a60,   // 266 +0x850 inline RVA 0x3a60 BOOL CMFCToolBar::AllowAltCustomization() const
    (void*)&impl__OnAfterButtonDelete_CMFCToolBar__MEAAXXZ,   // 267 +0x858 0x154260
    (void*)&impl__SaveOriginalState_CMFCToolBar__MEAAXAEAVCSettingsStore___Z,   // 268 +0x860 0x15a620
    (void*)&impl__LoadLastOriginalState_CMFCToolBar__MEAAHAEAVCSettingsStore___Z,   // 269 +0x868 0x15a660
    (void*)&impl__SmartUpdate_CMFCToolBar__MEAAHAEBVCObList___Z,   // 270 +0x870 0x159950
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
static void* MS_ABI CDockablePane_DeletingDtor(void* p, unsigned int flags) { impl___1CDockablePane__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CDockablePane[234] = {
    (void*)&impl__GetRuntimeClass_CDockablePane__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x12f60
    (void*)&CDockablePane_DeletingDtor,   // 1 +0x8 CDockablePane::~CDockablePane() [vector deleting]
    (void*)&impl__Serialize_CDockablePane__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x45810
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDockablePane__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x40090
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_3a60,   // 49 +0x188 0x3a60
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
    (void*)&inline_27d0,   // 66 +0x210 0x27d0
    (void*)&inline_3780,   // 67 +0x218 0x3780
    (void*)&inline_3790,   // 68 +0x220 0x3790
    (void*)&impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x45550
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CBasePane__MEAA_JI_K_J_Z,   // 71 +0x238 0xca20
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&inline_8860,   // 91 +0x2d8 0x8860
    (void*)&impl__IsDocked_CDockablePane__UEBAHXZ,   // 92 +0x2e0 0xb280
    (void*)&impl__IsTabbed_CPane__UEBAHXZ,   // 93 +0x2e8 0xa1b40
    (void*)&inline_8700,   // 94 +0x2f0 0x8700
    (void*)&impl__IsMDITabbed_CBasePane__UEBAHXZ,   // 95 +0x2f8 0xb300
    (void*)&inline_3a60,   // 96 +0x300 0x3a60
    (void*)&impl__IsVisible_CDockablePane__UEBAHXZ,   // 97 +0x308 0x454e0
    (void*)&inline_8730,   // 98 +0x310 0x8730
    (void*)&inline_12dc0,   // 99 +0x318 0x12dc0
    (void*)&inline_8900,   // 100 +0x320 0x8900
    (void*)&inline_3a60,   // 101 +0x328 0x3a60
    (void*)&impl__CanBeTabbedDocument_CPane__UEBAHXZ,   // 102 +0x330 0xa3100
    (void*)&impl__GetCurrentAlignment_CBasePane__UEBAKXZ,   // 103 +0x338 0xcdb0
    (void*)&inline_8750,   // 104 +0x340 0x8750
    (void*)&impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ,   // 105 +0x348 0xc6f0
    (void*)&inline_8760,   // 106 +0x350 0x8760
    (void*)&impl__GetCaptionHeight_CDockablePane__UEBAHXZ,   // 107 +0x358 0x466d0
    (void*)&impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ,   // 108 +0x360 0x460a0
    (void*)&inline_8770,   // 109 +0x368 0x8770
    (void*)&inline_8780,   // 110 +0x370 0x8780
    (void*)&inline_8790,   // 111 +0x378 0x8790
    (void*)&impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ,   // 112 +0x380 0xc7a0
    (void*)&inline_87a0,   // 113 +0x388 0x87a0
    (void*)&inline_87c0,   // 114 +0x390 0x87c0
    (void*)&inline_87d0,   // 115 +0x398 0x87d0
    (void*)&inline_87e0,   // 116 +0x3a0 0x87e0
    (void*)&impl__CanFloat_CBasePane__UEBAHXZ,   // 117 +0x3a8 0xc7c0
    (void*)&inline_87f0,   // 118 +0x3b0 0x87f0
    (void*)&impl__CanAutoHide_CDockablePane__UEBAHXZ,   // 119 +0x3b8 0x46500
    (void*)&inline_3a60,   // 120 +0x3c0 0x3a60
    (void*)&inline_12e30,   // 121 +0x3c8 0x12e30
    (void*)&inline_8810,   // 122 +0x3d0 0x8810
    (void*)&inline_8830,   // 123 +0x3d8 0x8830
    (void*)&inline_8840,   // 124 +0x3e0 0x8840
    (void*)&inline_8850,   // 125 +0x3e8 0x8850
    (void*)&impl__EnableGripper_CDockablePane__UEAAXH_Z,   // 126 +0x3f0 0x40310
    (void*)&inline_27d0,   // 127 +0x3f8 0x27d0
    (void*)&impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 128 +0x400 0x9fef0
    (void*)&impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z,   // 129 +0x408 0xa0430
    (void*)&impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z,   // 130 +0x410 0x44090
    (void*)&inline_27d0,   // 131 +0x418 0x27d0
    (void*)&inline_88e0,   // 132 +0x420 0x88e0
    (void*)&inline_27d0,   // 133 +0x428 0x27d0
    (void*)&impl__RecalcLayout_CPane__UEAAXXZ,   // 134 +0x430 0x9fde0
    (void*)&impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z,   // 135 +0x438 0xa1440
    (void*)&inline_27d0,   // 136 +0x440 0x27d0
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
    (void*)&inline_3a60,   // 149 +0x4a8 0x3a60
    (void*)&impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z,   // 150 +0x4b0 0xaef0
    (void*)&inline_3a60,   // 151 +0x4b8 0x3a60
    (void*)&inline_71e0,   // 152 +0x4c0 0x71e0
    (void*)&inline_27d0,   // 153 +0x4c8 0x27d0
    (void*)&impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z,   // 154 +0x4d0 0x92b0
    (void*)&impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z,   // 155 +0x4d8 0xb1b0
    (void*)&impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z,   // 156 +0x4e0 0xbd30
    (void*)&inline_8880,   // 157 +0x4e8 0x8880
    (void*)&inline_8890,   // 158 +0x4f0 0x8890
    (void*)&inline_88a0,   // 159 +0x4f8 0x88a0
    (void*)&impl__GetAvailableExpandSize_CPane__UEBAHXZ,   // 160 +0x500 0xa0e40
    (void*)&impl__GetAvailableStretchSize_CPane__UEBAHXZ,   // 161 +0x508 0xa0f30
    (void*)&inline_88b0,   // 162 +0x510 0x88b0
    (void*)&impl__CopyState_CPane__UEAAXPEAV1__Z,   // 163 +0x518 0xa3050
    (void*)&inline_3a60,   // 164 +0x520 0x3a60
    (void*)&impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 165 +0x528 0xa30e0
    (void*)&impl__SetActiveInGroup_CPane__UEAAXH_Z,   // 166 +0x530 0xa2430
    (void*)&inline_88c0,   // 167 +0x538 0x88c0
    (void*)&inline_88d0,   // 168 +0x540 0x88d0
    (void*)&impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z,   // 169 +0x548 0xa0150
    (void*)&impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z,   // 170 +0x550 0x9fe60
    (void*)&inline_88e0,   // 171 +0x558 0x88e0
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
    (void*)&inline_3a60,   // 188 +0x5e0 0x3a60
    (void*)&inline_3a60,   // 189 +0x5e8 0x3a60
    (void*)&inline_27d0,   // 190 +0x5f0 0x27d0
    (void*)&impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z,   // 191 +0x5f8 0x40ef0
    (void*)&impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 192 +0x600 0xa0340
    (void*)&impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 193 +0x608 0x40460
    (void*)&inline_27d0,   // 194 +0x610 0x27d0
    (void*)&inline_27d0,   // 195 +0x618 0x27d0
    (void*)&impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z,   // 196 +0x620 0xa0230
    (void*)&impl__SetDragMode_CPane__MEAAXH_Z,   // 197 +0x628 0xa1be0
    (void*)&impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z,   // 198 +0x630 0x43d10
    (void*)&impl__EnterDragMode_CDockablePane__MEAAXH_Z,   // 199 +0x638 0x41fd0
    (void*)&impl__OnRTLChanged_CPane__MEAAXH_Z,   // 200 +0x640 0xa2670
    (void*)&impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ,   // 201 +0x648 0x41410
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z,   // 202 +0x650 0x40100
    (void*)&impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 203 +0x658 0x400a0
    (void*)&impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z,   // 204 +0x660 0x40190
    (void*)&inline_3fdd0,   // 205 +0x668 0x3fdd0
    (void*)&inline_3a60,   // 206 +0x670 0x3a60
    (void*)&impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z,   // 207 +0x678 0x40fd0
    (void*)&impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z,   // 208 +0x680 0x46080
    (void*)&inline_3a60,   // 209 +0x688 0x3a60
    (void*)&inline_12e40,   // 210 +0x690 0x12e40
    (void*)&impl__Slide_CDockablePane__UEAAXHH_Z,   // 211 +0x698 0x42ee0
    (void*)&impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z,   // 212 +0x6a0 0x45ec0
    (void*)&impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z,   // 213 +0x6a8 0x436e0
    (void*)&impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ,   // 214 +0x6b0 0x43be0
    (void*)&impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z,   // 215 +0x6b8 0x443d0
    (void*)&impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z,   // 216 +0x6c0 0x44540
    (void*)&inline_12e50,   // 217 +0x6c8 0x12e50
    (void*)&impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z,   // 218 +0x6d0 0x42300
    (void*)&inline_12e80,   // 219 +0x6d8 0x12e80
    (void*)&impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z,   // 220 +0x6e0 0x41fe0
    (void*)&inline_12eb0,   // 221 +0x6e8 0x12eb0
    (void*)&inline_12ec0,   // 222 +0x6f0 0x12ec0
    (void*)&impl__CopyState_CDockablePane__UEAAXPEAV1__Z,   // 223 +0x6f8 0x465c0
    (void*)&impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ,   // 224 +0x700 0x41500
    (void*)&inline_27d0,   // 225 +0x708 0x27d0
    (void*)&impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z,   // 226 +0x710 0x446a0
    (void*)&impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z,   // 227 +0x718 0x44a30
    (void*)&impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z,   // 228 +0x720 0x450b0
    (void*)&impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ,   // 229 +0x728 0x451e0
    (void*)&impl__SetCaptionButtons_CDockablePane__MEAAXXZ,   // 230 +0x730 0x460e0
    (void*)&impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ,   // 231 +0x738 0x42570
    (void*)&impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z,   // 232 +0x740 0x42720
    (void*)&impl__OnSlide_CDockablePane__MEAAXH_Z,   // 233 +0x748 0x42950
};

// Retail vftable of CEdit: mfc140u RVA 0x2da628, 91 slots.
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
extern "C" void impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CEdit__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void MS_ABI impl___1CEdit__UEAA_XZ(void*);
static void* MS_ABI CEdit_DeletingDtor(void* p, unsigned int flags) {
    // Retail vector-deleting destructor: cookie and reverse element destruction.
    if (flags & 2) {
        auto* allocation = static_cast<BYTE*>(p) - 8;
        size_t count = *reinterpret_cast<size_t*>(allocation);
        while (count) impl___1CEdit__UEAA_XZ(static_cast<BYTE*>(p) + --count * 0xe8);
        if (flags & 1) ::operator delete[](allocation);
        return allocation;
    }
    impl___1CEdit__UEAA_XZ(p);
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CEdit[91] = {
    (void*)&impl__GetRuntimeClass_CEdit__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x5f250
    (void*)&CEdit_DeletingDtor,   // 1 +0x8 CEdit::~CEdit() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x28d0e0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 0x27d0
    (void*)&inline_3780,   // 67 +0x218 0x3780
    (void*)&inline_3790,   // 68 +0x220 0x3790
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
};

// Retail vftable of CComboBox: mfc140u RVA 0x2e8ea0, 96 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__CompareItem_CComboBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CComboBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DeleteItem_CComboBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CComboBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetRuntimeClass_CComboBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__MeasureItem_CComboBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CComboBox__MEAAHI_K_JPEA_J_Z();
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
extern "C" void MS_ABI impl___1CComboBox__UEAA_XZ(void*);
static void* MS_ABI CComboBox_DeletingDtor(void* p, unsigned int flags) {
    // Retail vector-deleting destructor: cookie and reverse element destruction.
    if (flags & 2) {
        auto* allocation = static_cast<BYTE*>(p) - 8;
        size_t count = *reinterpret_cast<size_t*>(allocation);
        while (count) impl___1CComboBox__UEAA_XZ(static_cast<BYTE*>(p) + --count * 0xe8);
        if (flags & 1) ::operator delete[](allocation);
        return allocation;
    }
    impl___1CComboBox__UEAA_XZ(p);
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CComboBox[96] = {
    (void*)&impl__GetRuntimeClass_CComboBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x294440
    (void*)&CComboBox_DeletingDtor,   // 1 +0x8 CComboBox::~CComboBox() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x28d0e0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 0x27d0
    (void*)&inline_3780,   // 67 +0x218 0x3780
    (void*)&inline_3790,   // 68 +0x220 0x3790
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CComboBox__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x2941d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CComboBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x294150
    (void*)&inline_27d0,   // 92 +0x2e0 0x27d0
    (void*)&inline_27d0,   // 93 +0x2e8 0x27d0
    (void*)&inline_71e0,   // 94 +0x2f0 0x71e0
    (void*)&inline_27d0,   // 95 +0x2f8 0x27d0
};

// Retail vftable of CMFCMaskedEdit: mfc140u RVA 0x2ece78, 92 slots.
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
extern "C" void impl__GetMessageMap_CMFCMaskedEdit__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CMFCMaskedEdit__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z();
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
extern "C" void MS_ABI impl___1CMFCMaskedEdit__UEAA_XZ(void*);
static void* MS_ABI CMFCMaskedEdit_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCMaskedEdit__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCMaskedEdit[92] = {
    (void*)&impl__GetRuntimeClass_CMFCMaskedEdit__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x78d50
    (void*)&CMFCMaskedEdit_DeletingDtor,   // 1 +0x8 CMFCMaskedEdit::~CMFCMaskedEdit() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCMaskedEdit__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x78d60
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 0x27d0
    (void*)&inline_3780,   // 67 +0x218 0x3780
    (void*)&inline_3790,   // 68 +0x220 0x3790
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z,   // 91 +0x2d8 0x790b0
};

// Retail vftable of CMFCSpinButtonCtrl: mfc140u RVA 0x30ffe8, 94 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CSpinButtonCtrl__UEAAHKKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CSpinButtonCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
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
extern "C" void impl__GetMessageMap_CMFCSpinButtonCtrl__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CSpinButtonCtrl__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void impl__OnDraw_CMFCSpinButtonCtrl__UEAAXPEAVCDC___Z();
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
extern "C" void MS_ABI impl___1CMFCSpinButtonCtrl__UEAA_XZ(void*);
static void* MS_ABI CMFCSpinButtonCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCSpinButtonCtrl__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCSpinButtonCtrl[94] = {
    (void*)&impl__GetRuntimeClass_CSpinButtonCtrl__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x296f30
    (void*)&CMFCSpinButtonCtrl_DeletingDtor,   // 1 +0x8 CMFCSpinButtonCtrl::~CMFCSpinButtonCtrl() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&inline_3a60,   // 7 +0x38 0x3a60
    (void*)&inline_71e0,   // 8 +0x40 0x71e0
    (void*)&inline_71e0,   // 9 +0x48 0x71e0
    (void*)&inline_71e0,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCSpinButtonCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1325c0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&inline_3a60,   // 18 +0x90 0x3a60
    (void*)&inline_71e0,   // 19 +0x98 0x71e0
    (void*)&inline_71e0,   // 20 +0xa0 0x71e0
    (void*)&inline_71e0,   // 21 +0xa8 0x71e0
    (void*)&inline_27d0,   // 22 +0xb0 0x27d0
    (void*)&impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z,   // 23 +0xb8 0x28b690
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z,   // 24 +0xc0 0x28b440
    (void*)&impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z,   // 25 +0xc8 0x28b500
    (void*)&impl__DestroyWindow_CWnd__UEAAHXZ,   // 26 +0xd0 0x28baf0
    (void*)&impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x28b640
    (void*)&impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z,   // 28 +0xe0 0x28edc0
    (void*)&impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ,   // 29 +0xe8 0x28aeb0
    (void*)&impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z,   // 30 +0xf0 0x28aed0
    (void*)&impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z,   // 31 +0xf8 0x28bcc0
    (void*)&inline_71e0,   // 32 +0x100 0x71e0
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
    (void*)&inline_27d0,   // 66 +0x210 0x27d0
    (void*)&inline_3780,   // 67 +0x218 0x3780
    (void*)&inline_3790,   // 68 +0x220 0x3790
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&inline_27d0,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x28f0d0
    (void*)&impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z,   // 76 +0x260 0x28c960
    (void*)&inline_71e0,   // 77 +0x268 0x71e0
    (void*)&inline_3a60,   // 78 +0x270 0x3a60
    (void*)&inline_71e0,   // 79 +0x278 0x71e0
    (void*)&inline_71e0,   // 80 +0x280 0x71e0
    (void*)&inline_71e0,   // 81 +0x288 0x71e0
    (void*)&inline_71e0,   // 82 +0x290 0x71e0
    (void*)&inline_71e0,   // 83 +0x298 0x71e0
    (void*)&impl__ResizeDynamicLayout_CWnd__MEAAXXZ,   // 84 +0x2a0 0x2923d0
    (void*)&inline_3a60,   // 85 +0x2a8 0x3a60
    (void*)&inline_71e0,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&inline_71e0,   // 89 +0x2c8 0x71e0
    (void*)&inline_71e0,   // 90 +0x2d0 0x71e0
    (void*)&impl__Create_CSpinButtonCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x295f60
    (void*)&impl__CreateEx_CSpinButtonCtrl__UEAAHKKAEBUtagRECT__PEAVCWnd__I_Z,   // 92 +0x2e0 0x295fd0
    (void*)&impl__OnDraw_CMFCSpinButtonCtrl__UEAAXPEAVCDC___Z,   // 93 +0x2e8 0x132670
};

// Retail vftable of CMFCPropertyGridColorProperty: mfc140u RVA 0x2fb298, 50 slots.
extern "C" void impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__AdjustInPlaceEditRect_CMFCPropertyGridColorProperty__MEAAXAEAVCRect__0_Z();
extern "C" void impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z();
extern "C" void impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z();
extern "C" void impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z();
extern "C" void impl__FormatProperty_CMFCPropertyGridColorProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetRuntimeClass_CMFCPropertyGridColorProperty__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ();
extern "C" void impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ();
extern "C" void impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ();
extern "C" void impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z();
extern "C" void impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z();
extern "C" void impl__OnCloseCombo_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z();
extern "C" void impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z();
extern "C" void impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ();
extern "C" void impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawValue_CMFCPropertyGridColorProperty__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnEdit_CMFCPropertyGridColorProperty__UEAAHPEAUtagPOINT___Z();
extern "C" void impl__OnEndEdit_CMFCPropertyGridProperty__UEAAHXZ();
extern "C" void impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z();
extern "C" void impl__OnSelectCombo_CMFCPropertyGridProperty__UEAAXXZ();
extern "C" void impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ();
extern "C" void impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ();
extern "C" void impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z();
extern "C" void impl__ResetOriginalValue_CMFCPropertyGridColorProperty__MEAAXXZ();
extern "C" void impl__SetOriginalValue_CMFCPropertyGridColorProperty__UEAAXAEBVCOleVariant___Z();
extern "C" void impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z();
extern "C" void impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void MS_ABI impl___1CMFCPropertyGridColorProperty__UEAA_XZ(void*);
static void* MS_ABI CMFCPropertyGridColorProperty_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCPropertyGridColorProperty__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCPropertyGridColorProperty[50] = {
    (void*)&impl__GetRuntimeClass_CMFCPropertyGridColorProperty__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xc4950
    (void*)&CMFCPropertyGridColorProperty_DeletingDtor,   // 1 +0x8 CMFCPropertyGridColorProperty::~CMFCPropertyGridColorProperty() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__ResetOriginalValue_CMFCPropertyGridColorProperty__MEAAXXZ,   // 5 +0x28 0xc50f0
    (void*)&impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 6 +0x30 0xc2070
    (void*)&impl__OnDrawValue_CMFCPropertyGridColorProperty__UEAAXPEAVCDC__VCRect___Z,   // 7 +0x38 0xc4b90
    (void*)&impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 8 +0x40 0xc27b0
    (void*)&impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 9 +0x48 0xc25b0
    (void*)&impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z,   // 10 +0x50 0xc2a10
    (void*)&impl__FormatProperty_CMFCPropertyGridColorProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 11 +0x58 0xc5110
    (void*)&impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ,   // 12 +0x60 0xc53a0
    (void*)&impl__OnEdit_CMFCPropertyGridColorProperty__UEAAHPEAUtagPOINT___Z,   // 13 +0x68 0xc4e70
    (void*)&impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z,   // 14 +0x70 0xc3590
    (void*)&impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z,   // 15 +0x78 0xc3700
    (void*)&impl__OnEndEdit_CMFCPropertyGridProperty__UEAAHXZ,   // 16 +0x80 0xc37e0
    (void*)&impl__OnClickButton_CMFCPropertyGridColorProperty__UEAAXVCPoint___Z,   // 17 +0x88 0xc4c60
    (void*)&impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z,   // 18 +0x90 0xc3a10
    (void*)&impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z,   // 19 +0x98 0xc3b70
    (void*)&impl__OnSelectCombo_CMFCPropertyGridProperty__UEAAXXZ,   // 20 +0xa0 0xc3d90
    (void*)&impl__OnCloseCombo_CMFCPropertyGridProperty__UEAAXXZ,   // 21 +0xa8 0xc3e50
    (void*)&impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ,   // 22 +0xb0 0xc3e80
    (void*)&impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z,   // 23 +0xb8 0xc3f00
    (void*)&impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 24 +0xc0 0xc4270
    (void*)&impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 25 +0xc8 0xc4270
    (void*)&inline_27d0,   // 26 +0xd0 0x27d0
    (void*)&inline_27d0,   // 27 +0xd8 0x27d0
    (void*)&inline_27d0,   // 28 +0xe0 0x27d0
    (void*)&inline_27d0,   // 29 +0xe8 0x27d0
    (void*)&inline_27d0,   // 30 +0xf0 0x27d0
    (void*)&inline_27d0,   // 31 +0xf8 0x27d0
    (void*)&impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ,   // 32 +0x100 0xc3480
    (void*)&impl__AdjustInPlaceEditRect_CMFCPropertyGridColorProperty__MEAAXAEAVCRect__0_Z,   // 33 +0x108 0xc5020
    (void*)&impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z,   // 34 +0x110 0xc42a0
    (void*)&impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z,   // 35 +0x118 0xc3810
    (void*)&impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ,   // 36 +0x120 0xc10a0
    (void*)&inline_c09f0,   // 37 +0x128 0xc09f0
    (void*)&inline_c0a20,   // 38 +0x130 0xc0a20
    (void*)&impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ,   // 39 +0x138 0xc11a0
    (void*)&inline_3a60,   // 40 +0x140 0x3a60
    (void*)&inline_3a60,   // 41 +0x148 0x3a60
    (void*)&impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 42 +0x150 0xc2d70
    (void*)&inline_c0a30,   // 43 +0x158 0xc0a30
    (void*)&impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ,   // 44 +0x160 0xc46f0
    (void*)&impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z,   // 45 +0x168 0xc47e0
    (void*)&inline_c09e0,   // 46 +0x170 0xc09e0
    (void*)&impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z,   // 47 +0x178 0xc18c0
    (void*)&impl__SetOriginalValue_CMFCPropertyGridColorProperty__UEAAXAEBVCOleVariant___Z,   // 48 +0x180 0xc50c0
    (void*)&impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ,   // 49 +0x188 0xc1840
};

// Retail vftable of CMFCVisualManager: mfc140u RVA 0x31c128, 194 slots.
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManager__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManager_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManager__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManager[194] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x184020
    (void*)&CMFCVisualManager_DeletingDtor,   // 1 +0x8 CMFCVisualManager::~CMFCVisualManager() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 0x27d0
    (void*)&inline_27d0,   // 3 +0x18 0x27d0
    (void*)&inline_27d0,   // 4 +0x20 0x27d0
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&inline_71e0,   // 13 +0x68 0x71e0
    (void*)&inline_27d0,   // 14 +0x70 0x27d0
    (void*)&impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1845c0
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x1847e0
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x184a50
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x184b30
    (void*)&impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x184470
    (void*)&impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x185140
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x185270
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x185360
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x185450
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x187890
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x187ca0
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x1889b0
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x188e80
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x187910
    (void*)&impl__OnDrawComboBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x187b80
    (void*)&impl__OnDrawEditBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x188ff0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x187660
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x187730
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x187780
    (void*)&impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 35 +0x118 0x184bb0
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 36 +0x120 0x184ff0
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z,   // 37 +0x128 0x1850d0
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x184d60
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x184db0
    (void*)&inline_71e0,   // 40 +0x140 0x71e0
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x184e10
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&inline_183f50,   // 45 +0x168 0x183f50
    (void*)&inline_71e0,   // 46 +0x170 0x71e0
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z,   // 47 +0x178 0x188220
    (void*)&inline_88a0,   // 48 +0x180 0x88a0
    (void*)&inline_71e0,   // 49 +0x188 0x71e0
    (void*)&impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ,   // 50 +0x190 0x184d00
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&inline_71e0,   // 52 +0x1a0 0x71e0
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x188700
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1885f0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x188810
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1888d0
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x188380
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x188400
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x18ae30
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x18aee0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x185680
    (void*)&impl__OnDrawTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1856d0
    (void*)&impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x186b00
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x187040
    (void*)&impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x185680
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x187170
    (void*)&impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x18a9d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x186c10
    (void*)&inline_71e0,   // 71 +0x238 0x71e0
    (void*)&inline_71e0,   // 72 +0x240 0x71e0
    (void*)&inline_88a0,   // 73 +0x248 0x88a0
    (void*)&inline_71e0,   // 74 +0x250 0x71e0
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&inline_27d0,   // 76 +0x260 0x27d0
    (void*)&inline_88a0,   // 77 +0x268 0x88a0
    (void*)&inline_88a0,   // 78 +0x270 0x88a0
    (void*)&inline_3a60,   // 79 +0x278 0x3a60
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x187320
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1874a0
    (void*)&inline_88e0,   // 82 +0x290 0x88e0
    (void*)&inline_88e0,   // 83 +0x298 0x88e0
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x187d80
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x187eb0
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1880e0
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x188c40
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x188cc0
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x18f2f0
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x189020
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x189070
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&inline_27d0,   // 94 +0x2f0 0x27d0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x1895f0
    (void*)&impl__OnDrawTask_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1896e0
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x189b00
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x18a6d0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x18b700
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x18b760
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x189e70
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x189f60
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x18a090
    (void*)&impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x18a7f0
    (void*)&inline_71e0,   // 109 +0x368 0x71e0
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x185680
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x18ad00
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x18ae00
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z,   // 113 +0x388 0x18af60
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x18a360
    (void*)&inline_71e0,   // 115 +0x398 0x71e0
    (void*)&inline_71e0,   // 116 +0x3a0 0x71e0
    (void*)&inline_71e0,   // 117 +0x3a8 0x71e0
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z,   // 118 +0x3b0 0x18b080
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ,   // 119 +0x3b8 0x18b0f0
    (void*)&inline_3a60,   // 120 +0x3c0 0x3a60
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x185680
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x18b120
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x18b200
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x18b2a0
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x18b3a0
    (void*)&inline_71e0,   // 126 +0x3f0 0x71e0
    (void*)&inline_71e0,   // 127 +0x3f8 0x71e0
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&inline_27d0,   // 129 +0x408 0x27d0
    (void*)&inline_71e0,   // 130 +0x410 0x71e0
    (void*)&inline_71e0,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x18c4f0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x18c340
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x18d090
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x18d560
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x18d8e0
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&inline_71e0,   // 151 +0x4b8 0x71e0
    (void*)&inline_71e0,   // 152 +0x4c0 0x71e0
    (void*)&inline_183f90,   // 153 +0x4c8 0x183f90
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&inline_88a0,   // 155 +0x4d8 0x88a0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x18da70
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x18dac0
    (void*)&inline_27d0,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x18dd80
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x18de40
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x18dfa0
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x18e0a0
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x18e270
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x18e350
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x18e510
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&inline_183fb0,   // 172 +0x560 0x183fb0
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x18e6c0
    (void*)&inline_71e0,   // 174 +0x570 0x71e0
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x18eb30
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&inline_71e0,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x18f0c0
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&inline_f3790,   // 185 +0x5c8 0xf3790
    (void*)&inline_3a60,   // 186 +0x5d0 0x3a60
    (void*)&inline_183fc0,   // 187 +0x5d8 0x183fc0
    (void*)&inline_f3790,   // 188 +0x5e0 0xf3790
    (void*)&inline_3a60,   // 189 +0x5e8 0x3a60
    (void*)&inline_183fe0,   // 190 +0x5f0 0x183fe0
    (void*)&inline_183fb0,   // 191 +0x5f8 0x183fb0
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x18a9b0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 193 +0x608 0x18a980
};

// Retail CTasksPaneNavigateButton table at 0x314218.
extern "C" void impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z();
extern "C" void impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z();
extern "C" void impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetAccCount_CMFCToolBarButton__UEAAHXZ();
extern "C" void impl__GetRuntimeClass_CTasksPaneNavigateButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetVersion_CDockState__QEAAKXZ();
extern "C" void impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z();
extern "C" void impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z();
extern "C" void impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z();
extern "C" void impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z();
extern "C" void impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ();
extern "C" void impl__Serialize_CMFCToolBarButton__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void impl__SetImage_CMFCToolBarButton__UEAAXH_Z();
extern "C" void MS_ABI impl___1CMFCToolBarButton__UEAA_XZ(void*);
static void* MS_ABI CTasksPaneNavigateButton_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCToolBarButton__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CTasksPaneNavigateButton[53] = {
    (void*)&impl__GetRuntimeClass_CTasksPaneNavigateButton__UEBAPEAUCRuntimeClass__XZ, // 0 +0x0 0x143600,
    (void*)&CTasksPaneNavigateButton_DeletingDtor, // 1 +0x8 0x143560,
    (void*)&impl__Serialize_CMFCToolBarButton__UEAAXAEAVCArchive___Z, // 2 +0x10 0x15c240,
    (void*)&inline_27d0, // 3 +0x18 0x27d0,
    (void*)&inline_27d0, // 4 +0x20 0x27d0,
    (void*)&impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z, // 5 +0x28 0x15d900,
    (void*)&inline_3a60, // 6 +0x30 0x3a60,
    (void*)&impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z, // 7 +0x38 0x15c1a0,
    (void*)&impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z, // 8 +0x40 0x15c910,
    (void*)&impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z, // 9 +0x48 0x15d680,
    (void*)&inline_71e0, // 10 +0x50 0x71e0,
    (void*)&inline_71e0, // 11 +0x58 0x71e0,
    (void*)&impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z, // 12 +0x60 0x15e570,
    (void*)&impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z, // 13 +0x68 0x15e140,
    (void*)&inline_27d0, // 14 +0x70 0x27d0,
    (void*)&inline_27d0, // 15 +0x78 0x27d0,
    (void*)&inline_71e0, // 16 +0x80 0x71e0,
    (void*)&inline_71e0, // 17 +0x88 0x71e0,
    (void*)&inline_71e0, // 18 +0x90 0x71e0,
    (void*)&inline_27d0, // 19 +0x98 0x27d0,
    (void*)&inline_71e0, // 20 +0xa0 0x71e0,
    (void*)&inline_27d0, // 21 +0xa8 0x27d0,
    (void*)&inline_3a60, // 22 +0xb0 0x3a60,
    (void*)&inline_3a60, // 23 +0xb8 0x3a60,
    (void*)&inline_27d0, // 24 +0xc0 0x27d0,
    (void*)&inline_27d0, // 25 +0xc8 0x27d0,
    (void*)&inline_23760, // 26 +0xd0 0x23760,
    (void*)&inline_71e0, // 27 +0xd8 0x71e0,
    (void*)&inline_71e0, // 28 +0xe0 0x71e0,
    (void*)&impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z, // 29 +0xe8 0x15db10,
    (void*)&inline_71e0, // 30 +0xf0 0x71e0,
    (void*)&inline_3a60, // 31 +0xf8 0x3a60,
    (void*)&inline_3a60, // 32 +0x100 0x3a60,
    (void*)&impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z, // 33 +0x108 0x15e070,
    (void*)&inline_27d0, // 34 +0x110 0x27d0,
    (void*)&inline_27d0, // 35 +0x118 0x27d0,
    (void*)&inline_237d0, // 36 +0x120 0x237d0,
    (void*)&inline_237e0, // 37 +0x128 0x237e0,
    (void*)&impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ, // 38 +0x130 0x15e3b0,
    (void*)&impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z, // 39 +0x138 0x15e560,
    (void*)&inline_237f0, // 40 +0x140 0x237f0,
    (void*)&inline_23840, // 41 +0x148 0x23840,
    (void*)&inline_238a0, // 42 +0x150 0x238a0,
    (void*)&inline_23920, // 43 +0x158 0x23920,
    (void*)&inline_71e0, // 44 +0x160 0x71e0,
    (void*)&inline_71e0, // 45 +0x168 0x71e0,
    (void*)&impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ, // 46 +0x170 0x15e5d0,
    (void*)&impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ, // 47 +0x178 0x15e680,
    (void*)&impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z, // 48 +0x180 0x15e730,
    (void*)&impl__GetAccCount_CMFCToolBarButton__UEAAHXZ, // 49 +0x188 0x15eab0,
    (void*)&impl__SetImage_CMFCToolBarButton__UEAAXH_Z, // 50 +0x190 0x15da20,
    (void*)&inline_27d0, // 51 +0x198 0x27d0,
    (void*)&inline_23970, // 52 +0x1a0 0x23970
};

// Retail CTasksPaneMenuButton table at 0x313df8.
extern "C" void impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z();
extern "C" void impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z();
extern "C" void impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z();
extern "C" void impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetAccCount_CMFCToolBarButton__UEAAHXZ();
extern "C" void impl__GetRuntimeClass_CTasksPaneMenuButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetVersion_CDockState__QEAAKXZ();
extern "C" void impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ();
extern "C" void impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z();
extern "C" void impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z();
extern "C" void impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OpenPopupMenu_CMFCShowAllButton__UEAAHPEAVCWnd___Z();
extern "C" void impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z();
extern "C" void impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z();
extern "C" void impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void impl__SetImage_CMFCToolBarButton__UEAAXH_Z();
extern "C" void impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z();
extern "C" void MS_ABI impl___1CMFCToolBarMenuButton__UEAA_XZ(void*);
static void* MS_ABI CTasksPaneMenuButton_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCToolBarMenuButton__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CTasksPaneMenuButton[65] = {
    (void*)&impl__GetRuntimeClass_CTasksPaneMenuButton__UEBAPEAUCRuntimeClass__XZ, // 0 +0x0 0x143a40,
    (void*)&CTasksPaneMenuButton_DeletingDtor, // 1 +0x8 0x143980,
    (void*)&impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z, // 2 +0x10 0x172dd0,
    (void*)&inline_27d0, // 3 +0x18 0x27d0,
    (void*)&inline_27d0, // 4 +0x20 0x27d0,
    (void*)&impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z, // 5 +0x28 0x15d900,
    (void*)&inline_3a60, // 6 +0x30 0x3a60,
    (void*)&impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z, // 7 +0x38 0x172ca0,
    (void*)&impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z, // 8 +0x40 0x173010,
    (void*)&impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z, // 9 +0x48 0x173560,
    (void*)&impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z, // 10 +0x50 0x173990,
    (void*)&inline_71e0, // 11 +0x58 0x71e0,
    (void*)&inline_143780, // 12 +0x60 0x143780,
    (void*)&impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z, // 13 +0x68 0x15e140,
    (void*)&inline_27d0, // 14 +0x70 0x27d0,
    (void*)&inline_27d0, // 15 +0x78 0x27d0,
    (void*)&inline_71e0, // 16 +0x80 0x71e0,
    (void*)&inline_71e0, // 17 +0x88 0x71e0,
    (void*)&inline_71e0, // 18 +0x90 0x71e0,
    (void*)&inline_27d0, // 19 +0x98 0x27d0,
    (void*)&inline_71e0, // 20 +0xa0 0x71e0,
    (void*)&inline_27d0, // 21 +0xa8 0x27d0,
    (void*)&inline_3a60, // 22 +0xb0 0x3a60,
    (void*)&inline_71e0, // 23 +0xb8 0x71e0,
    (void*)&impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ, // 24 +0xc0 0x175820,
    (void*)&inline_27d0, // 25 +0xc8 0x27d0,
    (void*)&inline_23760, // 26 +0xd0 0x23760,
    (void*)&impl__OpenPopupMenu_CMFCShowAllButton__UEAAHPEAVCWnd___Z, // 27 +0xd8 0x2a4a0,
    (void*)&inline_71e0, // 28 +0xe0 0x71e0,
    (void*)&impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z, // 29 +0xe8 0x175d00,
    (void*)&inline_2a4c0, // 30 +0xf0 0x2a4c0,
    (void*)&impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ, // 31 +0xf8 0x175d80,
    (void*)&inline_3a60, // 32 +0x100 0x3a60,
    (void*)&impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z, // 33 +0x108 0x15e070,
    (void*)&impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ, // 34 +0x110 0x175e00,
    (void*)&inline_27d0, // 35 +0x118 0x27d0,
    (void*)&inline_237d0, // 36 +0x120 0x237d0,
    (void*)&inline_237e0, // 37 +0x128 0x237e0,
    (void*)&impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ, // 38 +0x130 0x176000,
    (void*)&impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z, // 39 +0x138 0x176040,
    (void*)&inline_237f0, // 40 +0x140 0x237f0,
    (void*)&inline_23840, // 41 +0x148 0x23840,
    (void*)&inline_238a0, // 42 +0x150 0x238a0,
    (void*)&inline_23920, // 43 +0x158 0x23920,
    (void*)&inline_71e0, // 44 +0x160 0x71e0,
    (void*)&inline_71e0, // 45 +0x168 0x71e0,
    (void*)&impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ, // 46 +0x170 0x15e5d0,
    (void*)&impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ, // 47 +0x178 0x15e680,
    (void*)&impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z, // 48 +0x180 0x176100,
    (void*)&impl__GetAccCount_CMFCToolBarButton__UEAAHXZ, // 49 +0x188 0x15eab0,
    (void*)&impl__SetImage_CMFCToolBarButton__UEAAXH_Z, // 50 +0x190 0x15da20,
    (void*)&impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ, // 51 +0x198 0x175f80,
    (void*)&inline_23970, // 52 +0x1a0 0x23970,
    (void*)&impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z, // 53 +0x1a8 0x1759d0,
    (void*)&impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z, // 54 +0x1b0 0x173d20,
    (void*)&inline_143920, // 55 +0x1b8 0x143920,
    (void*)&inline_143940, // 56 +0x1c0 0x143940,
    (void*)&inline_27d0, // 57 +0x1c8 0x27d0,
    (void*)&inline_71e0, // 58 +0x1d0 0x71e0,
    (void*)&inline_3a60, // 59 +0x1d8 0x3a60,
    (void*)&inline_71e0, // 60 +0x1e0 0x71e0,
    (void*)&inline_71e0, // 61 +0x1e8 0x71e0,
    (void*)&inline_71e0, // 62 +0x1f0 0x71e0,
    (void*)&inline_2a4d0, // 63 +0x1f8 0x2a4d0,
    (void*)&impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z, // 64 +0x200 0x175f10
};

// Retail CTasksPaneHistoryButton table at 0x314008.
extern "C" void impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z();
extern "C" void impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z();
extern "C" void impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z();
extern "C" void impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ();
extern "C" void impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetAccCount_CMFCToolBarButton__UEAAHXZ();
extern "C" void impl__GetRuntimeClass_CTasksPaneHistoryButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetVersion_CDockState__QEAAKXZ();
extern "C" void impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ();
extern "C" void impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ();
extern "C" void impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z();
extern "C" void impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z();
extern "C" void impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z();
extern "C" void impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OpenPopupMenu_CMFCShowAllButton__UEAAHPEAVCWnd___Z();
extern "C" void impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z();
extern "C" void impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z();
extern "C" void impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z();
extern "C" void impl__SetImage_CMFCToolBarButton__UEAAXH_Z();
extern "C" void impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ();
extern "C" void impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z();
extern "C" void MS_ABI impl___1CMFCToolBarMenuButton__UEAA_XZ(void*);
static void* MS_ABI CTasksPaneHistoryButton_DeletingDtor(void* p, unsigned int flags) { openmfcDestroyTasksHistoryList(p); impl___1CMFCToolBarMenuButton__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* const g_retailVft_CTasksPaneHistoryButton[65] = {
    (void*)&impl__GetRuntimeClass_CTasksPaneHistoryButton__UEBAPEAUCRuntimeClass__XZ, // 0 +0x0 0x1438e0,
    (void*)&CTasksPaneHistoryButton_DeletingDtor, // 1 +0x8 0x1437d0,
    (void*)&impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z, // 2 +0x10 0x172dd0,
    (void*)&inline_27d0, // 3 +0x18 0x27d0,
    (void*)&inline_27d0, // 4 +0x20 0x27d0,
    (void*)&impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z, // 5 +0x28 0x15d900,
    (void*)&inline_3a60, // 6 +0x30 0x3a60,
    (void*)&impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z, // 7 +0x38 0x172ca0,
    (void*)&impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z, // 8 +0x40 0x173010,
    (void*)&impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z, // 9 +0x48 0x173560,
    (void*)&impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z, // 10 +0x50 0x173990,
    (void*)&inline_71e0, // 11 +0x58 0x71e0,
    (void*)&inline_143780, // 12 +0x60 0x143780,
    (void*)&impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z, // 13 +0x68 0x15e140,
    (void*)&inline_27d0, // 14 +0x70 0x27d0,
    (void*)&inline_27d0, // 15 +0x78 0x27d0,
    (void*)&inline_71e0, // 16 +0x80 0x71e0,
    (void*)&inline_71e0, // 17 +0x88 0x71e0,
    (void*)&inline_71e0, // 18 +0x90 0x71e0,
    (void*)&inline_27d0, // 19 +0x98 0x27d0,
    (void*)&inline_71e0, // 20 +0xa0 0x71e0,
    (void*)&inline_27d0, // 21 +0xa8 0x27d0,
    (void*)&inline_3a60, // 22 +0xb0 0x3a60,
    (void*)&inline_71e0, // 23 +0xb8 0x71e0,
    (void*)&impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ, // 24 +0xc0 0x175820,
    (void*)&inline_27d0, // 25 +0xc8 0x27d0,
    (void*)&inline_23760, // 26 +0xd0 0x23760,
    (void*)&impl__OpenPopupMenu_CMFCShowAllButton__UEAAHPEAVCWnd___Z, // 27 +0xd8 0x2a4a0,
    (void*)&inline_71e0, // 28 +0xe0 0x71e0,
    (void*)&impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z, // 29 +0xe8 0x175d00,
    (void*)&inline_2a4c0, // 30 +0xf0 0x2a4c0,
    (void*)&impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ, // 31 +0xf8 0x175d80,
    (void*)&inline_3a60, // 32 +0x100 0x3a60,
    (void*)&impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z, // 33 +0x108 0x15e070,
    (void*)&impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ, // 34 +0x110 0x175e00,
    (void*)&inline_27d0, // 35 +0x118 0x27d0,
    (void*)&inline_237d0, // 36 +0x120 0x237d0,
    (void*)&inline_237e0, // 37 +0x128 0x237e0,
    (void*)&impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ, // 38 +0x130 0x176000,
    (void*)&impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z, // 39 +0x138 0x176040,
    (void*)&inline_237f0, // 40 +0x140 0x237f0,
    (void*)&inline_23840, // 41 +0x148 0x23840,
    (void*)&inline_238a0, // 42 +0x150 0x238a0,
    (void*)&inline_23920, // 43 +0x158 0x23920,
    (void*)&inline_71e0, // 44 +0x160 0x71e0,
    (void*)&inline_71e0, // 45 +0x168 0x71e0,
    (void*)&impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ, // 46 +0x170 0x15e5d0,
    (void*)&impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ, // 47 +0x178 0x15e680,
    (void*)&impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z, // 48 +0x180 0x176100,
    (void*)&impl__GetAccCount_CMFCToolBarButton__UEAAHXZ, // 49 +0x188 0x15eab0,
    (void*)&impl__SetImage_CMFCToolBarButton__UEAAXH_Z, // 50 +0x190 0x15da20,
    (void*)&impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ, // 51 +0x198 0x175f80,
    (void*)&inline_23970, // 52 +0x1a0 0x23970,
    (void*)&impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z, // 53 +0x1a8 0x1759d0,
    (void*)&impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z, // 54 +0x1b0 0x173d20,
    (void*)&impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ, // 55 +0x1b8 0x173ef0,
    (void*)&inline_34d00, // 56 +0x1c0 0x34d00,
    (void*)&inline_27d0, // 57 +0x1c8 0x27d0,
    (void*)&inline_71e0, // 58 +0x1d0 0x71e0,
    (void*)&inline_3a60, // 59 +0x1d8 0x3a60,
    (void*)&inline_71e0, // 60 +0x1e0 0x71e0,
    (void*)&inline_71e0, // 61 +0x1e8 0x71e0,
    (void*)&inline_71e0, // 62 +0x1f0 0x71e0,
    (void*)&inline_2a4d0, // 63 +0x1f8 0x2a4d0,
    (void*)&impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z, // 64 +0x200 0x175f10
};

// Retail vftable of CMFCToolBarsListCheckBox: mfc140u RVA 0x319a58, 99 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CharToItem_CListBox__UEAAHII_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetMessageMap_CMFCToolBarsListCheckBox__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z();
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
extern "C" void impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z();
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
extern "C" void impl__VKeyToItem_CListBox__UEAAHII_Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z();
extern "C" void impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z();
extern "C" void impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z();
extern "C" void impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z();
extern "C" void impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z();
extern "C" void impl__get_accChildCount_CWnd__UEAAJPEAJ_Z();
extern "C" void impl__get_accChild_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z();
extern "C" void impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accDescription_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
extern "C" void impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accName_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__get_accParent_CWnd__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z();
extern "C" void impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z();
extern "C" void impl__get_accValue_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern "C" void impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z();
extern "C" void MS_ABI impl___1CMFCToolBarsListCheckBox__UEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCToolBarsListCheckBox__UEAA_XZ(void*);
static void* MS_ABI CMFCToolBarsListCheckBox_DeletingDtor(void* p, unsigned int flags) {
    if (flags & 2) {
        auto* allocation = static_cast<BYTE*>(p) - 8;
        size_t count = *reinterpret_cast<size_t*>(allocation);
        while (count) impl___1CMFCToolBarsListCheckBox__UEAA_XZ(static_cast<BYTE*>(p) + --count * 0x118);
        if (flags & 1) ::operator delete[](allocation);
        return allocation;
    }
    impl___1CMFCToolBarsListCheckBox__UEAA_XZ(p);
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CMFCToolBarsListCheckBox[99] = {
    (void*)&impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x2995f0
    (void*)&CMFCToolBarsListCheckBox_DeletingDtor,   // 1 +0x8 CMFCToolBarsListCheckBox::~CMFCToolBarsListCheckBox() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCToolBarsListCheckBox__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x17b2b0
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
    (void*)&impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z,   // 46 +0x170 0x299300
    (void*)&impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z,   // 47 +0x178 0x299290
    (void*)&impl__get_accHelp_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 48 +0x180 0x290660
    (void*)&impl__get_accHelpTopic_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z,   // 49 +0x188 0x2906a0
    (void*)&impl__get_accKeyboardShortcut_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z,   // 50 +0x190 0x2906e0
    (void*)&impl__get_accFocus_CWnd__UEAAJPEAUtagVARIANT___Z,   // 51 +0x198 0x290720
    (void*)&impl__get_accSelection_CWnd__UEAAJPEAUtagVARIANT___Z,   // 52 +0x1a0 0x290740
    (void*)&impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z,   // 53 +0x1a8 0x299380
    (void*)&impl__accSelect_CWnd__UEAAJJUtagVARIANT___Z,   // 54 +0x1b0 0x2907a0
    (void*)&impl__accLocation_CWnd__UEAAJPEAJ000UtagVARIANT___Z,   // 55 +0x1b8 0x2907e0
    (void*)&impl__accNavigate_CWnd__UEAAJJUtagVARIANT__PEAU2__Z,   // 56 +0x1c0 0x290840
    (void*)&impl__accHitTest_CWnd__UEAAJJJPEAUtagVARIANT___Z,   // 57 +0x1c8 0x290880
    (void*)&impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z,   // 58 +0x1d0 0x2994c0
    (void*)&impl__put_accName_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 59 +0x1d8 0x2908e0
    (void*)&impl__put_accValue_CWnd__UEAAJUtagVARIANT__PEA_W_Z,   // 60 +0x1e0 0x2908e0
    (void*)&impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z,   // 61 +0x1e8 0x290920
    (void*)&impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z,   // 62 +0x1f0 0x290930
    (void*)&impl__OnCommand_CWnd__MEAAH_K_J_Z,   // 63 +0x1f8 0x28e040
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&inline_27d0,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&inline_3780,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&inline_3790,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x2984e0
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
    (void*)&impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x297790
    (void*)&impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x2979d0
    (void*)&impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z,   // 93 +0x2e8 0x27d0
    (void*)&impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z,   // 94 +0x2f0 0x71e0
    (void*)&impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z,   // 95 +0x2f8 0x27d0
    (void*)&impl__VKeyToItem_CListBox__UEAAHII_Z,   // 96 +0x300 0xda30
    (void*)&impl__CharToItem_CListBox__UEAAHII_Z,   // 97 +0x308 0xda30
    (void*)&impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z,   // 98 +0x310 0x2979c0
};

extern "C" void MS_ABI impl___1CStdioFile__UEAA_XZ(void*);
extern "C" void OpenMFCStdioSetFilePath(void*, const wchar_t*);
static void* MS_ABI CStdioFile_DeletingDtor(void* p, unsigned int flags) {
    if (flags & 2) { auto* base = static_cast<BYTE*>(p) - 8; size_t count = *reinterpret_cast<size_t*>(base);
        while (count) impl___1CStdioFile__UEAA_XZ(static_cast<BYTE*>(p) + --count * 0x30);
        if (flags & 1) ::operator delete[](base); return base; }
    impl___1CStdioFile__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p;
}
// Retail vftable of CStdioFile: mfc140u RVA 0x329df8, 27 slots.
extern "C" void impl__Abort_CStdioFile__UEAAXXZ();
extern "C" void impl__Close_CStdioFile__UEAAXXZ();
extern "C" void impl__Duplicate_CStdioFile__UEBAPEAVCFile__XZ();
extern "C" void impl__Flush_CStdioFile__UEAAXXZ();
extern "C" void impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z();
extern "C" void impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLength_CStdioFile__UEBA_KXZ();
extern "C" void impl__GetPosition_CStdioFile__UEBA_KXZ();
extern "C" void impl__GetRuntimeClass_CStdioFile__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LockRange_CStdioFile__UEAAX_K0_Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z();
extern "C" void impl__ReadString_CStdioFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__ReadString_CStdioFile__UEAAPEA_WPEA_WI_Z();
extern "C" void impl__Read_CStdioFile__UEAAIPEAXI_Z();
extern "C" void impl__Seek_CStdioFile__UEAA_K_JI_Z();
extern "C" void impl__SetLength_CFile__UEAAX_K_Z();
extern "C" void impl__UnlockRange_CStdioFile__UEAAX_K0_Z();
extern "C" void impl__WriteString_CStdioFile__UEAAXPEB_W_Z();
extern "C" void impl__Write_CStdioFile__UEAAXPEBXI_Z();
extern "C" void MS_ABI impl___1CStdioFile__UEAA_XZ(void*);
extern void* const g_retailVft_CStdioFile[27] = {
    (void*)&impl__GetRuntimeClass_CStdioFile__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x22cc30
    (void*)&CStdioFile_DeletingDtor,   // 1 +0x8 CStdioFile::~CStdioFile() [vector deleting]
    (void*)&inline_27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&inline_27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&inline_27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetPosition_CStdioFile__UEBA_KXZ,   // 5 +0x28 0x22caf0
    (void*)&impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b660
    (void*)&impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b760
    (void*)&impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b860
    (void*)&OpenMFCStdioSetFilePath,   // 9 +0x48 inline RVA 0x21e530 void CFile::SetFilePath(LPCTSTR)
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z,   // 10 +0x50 0x227c30
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z,   // 11 +0x58 0x22c460
    (void*)&impl__Duplicate_CStdioFile__UEBAPEAVCFile__XZ,   // 12 +0x60 0x22b370
    (void*)&impl__Seek_CStdioFile__UEAA_K_JI_Z,   // 13 +0x68 0x22c970
    (void*)&impl__SetLength_CFile__UEAAX_K_Z,   // 14 +0x70 0x2281c0
    (void*)&impl__GetLength_CStdioFile__UEBA_KXZ,   // 15 +0x78 0x22c9f0
    (void*)&impl__Read_CStdioFile__UEAAIPEAXI_Z,   // 16 +0x80 0x22c5b0
    (void*)&impl__Write_CStdioFile__UEAAXPEBXI_Z,   // 17 +0x88 0x22c670
    (void*)&impl__LockRange_CStdioFile__UEAAX_K0_Z,   // 18 +0x90 0x22b370
    (void*)&impl__UnlockRange_CStdioFile__UEAAX_K0_Z,   // 19 +0x98 0x22b370
    (void*)&impl__Abort_CStdioFile__UEAAXXZ,   // 20 +0xa0 0x22cbf0
    (void*)&impl__Flush_CStdioFile__UEAAXXZ,   // 21 +0xa8 0x22cb40
    (void*)&impl__Close_CStdioFile__UEAAXXZ,   // 22 +0xb0 0x22cb90
    (void*)&impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z,   // 23 +0xb8 0x71e0
    (void*)&impl__WriteString_CStdioFile__UEAAXPEB_W_Z,   // 24 +0xc0 0x22c6e0
    (void*)&impl__ReadString_CStdioFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 25 +0xc8 0x22c7c0
    (void*)&impl__ReadString_CStdioFile__UEAAPEA_WPEA_WI_Z,   // 26 +0xd0 0x22c740
};
