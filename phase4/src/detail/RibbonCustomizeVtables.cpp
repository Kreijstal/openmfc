#include <windows.h>
#include <cstddef>
#include <new>
#ifndef MS_ABI
#define MS_ABI
#endif
// Retail controls (0x2af6c0, 0x2b0a80, 0x2afdb0) use iterator 0x2b7840
// to destroy 0xe8-byte elements backwards, then return/free the array cookie.
static void* CustomizeControlDeletingDtor(void* p, unsigned int flags, void (MS_ABI *destroy)(void*)) {
    if (flags & 2) {
        auto* cookie = static_cast<std::size_t*>(p) - 1;
        std::size_t remaining = *cookie;
        auto destroyRest = [&]() {
            while (remaining) destroy(static_cast<char*>(p) + --remaining * 0xe8);
        };
        try { destroyRest(); }
        catch (...) { [&]() noexcept { destroyRest(); }(); throw; }
        if (flags & 1) ::operator delete[](cookie);
        return cookie;
    }
    destroy(p);
    // Scalar flag 4 selects the no-op deallocator at retail 0x27d0.
    if ((flags & 5) == 1) ::operator delete(p);
    return p;
}
static void MS_ABI CustomizeNoop(void*) {} // retail 0x27d0
static void MS_ABI CustomizeBeginModal(void* p) { ::EnableWindow(*reinterpret_cast<HWND*>(static_cast<char*>(p)+0x40),FALSE); } // 0x3780
static void MS_ABI CustomizeEndModal(void* p) { ::EnableWindow(*reinterpret_cast<HWND*>(static_cast<char*>(p)+0x40),TRUE); } // 0x3790
extern "C" int MS_ABI impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z(void*,const wchar_t*,void*);
static int MS_ABI CustomizeCreate(void* p,UINT id,void* parent) { return impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z(p,MAKEINTRESOURCEW(WORD(id)),parent); } // 0x27f00

// Retail vftable of CMFCRibbonCommandsListBox: mfc140u RVA 0x303db8, 98 slots.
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
extern "C" void impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetMessageMap_CMFCRibbonCommandsListBox__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CListBox__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__MeasureItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagMEASUREITEMSTRUCT___Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CListBox__MEAAHI_K_JPEA_J_Z();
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
extern "C" void MS_ABI impl___1CMFCRibbonCommandsListBox__UEAA_XZ(void*);
// Retail 0xf76f0: scalar flag 4 selects the no-op deallocator at 0x27d0.
static void* MS_ABI CMFCRibbonCommandsListBox_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCRibbonCommandsListBox__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCRibbonCommandsListBox[98] = {
    (void*)&impl__GetRuntimeClass_CListBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x294430
    (void*)&CMFCRibbonCommandsListBox_DeletingDtor,   // 1 +0x8 CMFCRibbonCommandsListBox::~CMFCRibbonCommandsListBox() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCRibbonCommandsListBox__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xf7780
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
    (void*)&CustomizeNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CListBox__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293f60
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
    (void*)&impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ee0
    (void*)&impl__DrawItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0xf7790
    (void*)&impl__MeasureItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagMEASUREITEMSTRUCT___Z,   // 93 +0x2e8 0xf7aa0
    (void*)&impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z,   // 94 +0x2f0 0x71e0
    (void*)&impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z,   // 95 +0x2f8 0x27d0
    (void*)&impl__VKeyToItem_CListBox__UEAAHII_Z,   // 96 +0x300 0xda30
    (void*)&impl__CharToItem_CListBox__UEAAHII_Z,   // 97 +0x308 0xda30
};

// Retail vftable of CMFCRibbonCustomizePropertyPage: mfc140u RVA 0x304388, 111 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CDialog__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoDataExchange_CMFCRibbonCustomizePropertyPage__MEAAXPEAVCDataExchange___Z();
extern "C" void impl__DoModal_CDialog__UEAA_JXZ();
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
extern "C" void impl__GetMessageMap_CMFCRibbonCustomizePropertyPage__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetParentSheet_CPropertyPage__UEAAPEAVCPropertySheet__XZ();
extern "C" void impl__GetRuntimeClass_CMFCRibbonCustomizePropertyPage__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnApply_CPropertyPage__UEAAHXZ();
extern "C" void impl__OnCancel_CPropertyPage__UEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CMFCPropertyPage__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CMFCRibbonCustomizePropertyPage__MEAAHXZ();
extern "C" void impl__OnKillActive_CPropertyPage__UEAAHXZ();
extern "C" void impl__OnNotify_CPropertyPage__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnOK_CMFCRibbonCustomizePropertyPage__UEAAXXZ();
extern "C" void impl__OnQueryCancel_CPropertyPage__UEAAHXZ();
extern "C" void impl__OnReset_CPropertyPage__UEAAXXZ();
extern "C" void impl__OnSetActive_CMFCPropertyPage__UEAAHXZ();
extern "C" void impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWizardBack_CPropertyPage__UEAA_JXZ();
extern "C" void impl__OnWizardFinishEx_CPropertyPage__UEAAPEAUHWND____XZ();
extern "C" void impl__OnWizardFinish_CPropertyPage__UEAAHXZ();
extern "C" void impl__OnWizardNext_CPropertyPage__UEAA_JXZ();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreInitDialog_CDialog__MEAAXXZ();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CMFCPropertyPage__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CDialog__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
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
extern "C" void MS_ABI impl___1CMFCRibbonCustomizePropertyPage__UEAA_XZ(void*);
// Retail 0xf9a00: scalar flag 4 selects the no-op deallocator at 0x27d0.
static void* MS_ABI CMFCRibbonCustomizePropertyPage_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCRibbonCustomizePropertyPage__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCRibbonCustomizePropertyPage[111] = {
    (void*)&impl__GetRuntimeClass_CMFCRibbonCustomizePropertyPage__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xf98b0
    (void*)&CMFCRibbonCustomizePropertyPage_DeletingDtor,   // 1 +0x8 CMFCRibbonCustomizePropertyPage::~CMFCRibbonCustomizePropertyPage() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCRibbonCustomizePropertyPage__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0xf9c60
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
    (void*)&impl__OnCommand_CMFCPropertyPage__MEAAH_K_J_Z,   // 63 +0x1f8 0x3f400
    (void*)&impl__OnNotify_CPropertyPage__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x2166e0
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&impl__DoDataExchange_CMFCRibbonCustomizePropertyPage__MEAAXPEAVCDataExchange___Z,   // 66 +0x210 0xf9b90
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCPropertyPage__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0xcd140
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
    (void*)&impl__CheckAutoCenter_CDialog__UEAAHXZ,   // 85 +0x2a8 0x208df0
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CDialog__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x208680
    (void*)&impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x8760
    (void*)&CustomizeCreate,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CDialog__UEAA_JXZ,   // 95 +0x2f8 0x2088b0
    (void*)&impl__OnInitDialog_CMFCRibbonCustomizePropertyPage__MEAAHXZ,   // 96 +0x300 0xfa100
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CMFCRibbonCustomizePropertyPage__UEAAXXZ,   // 98 +0x310 0xfa760
    (void*)&impl__OnCancel_CPropertyPage__UEAAXXZ,   // 99 +0x318 0x27d0
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
    (void*)&impl__OnApply_CPropertyPage__UEAAHXZ,   // 101 +0x328 0x216400
    (void*)&impl__OnReset_CPropertyPage__UEAAXXZ,   // 102 +0x330 0x216420
    (void*)&impl__OnSetActive_CMFCPropertyPage__UEAAHXZ,   // 103 +0x338 0xcd180
    (void*)&impl__OnKillActive_CPropertyPage__UEAAHXZ,   // 104 +0x340 0x216550
    (void*)&impl__OnQueryCancel_CPropertyPage__UEAAHXZ,   // 105 +0x348 0x3a60
    (void*)&impl__OnWizardBack_CPropertyPage__UEAA_JXZ,   // 106 +0x350 0x71e0
    (void*)&impl__OnWizardNext_CPropertyPage__UEAA_JXZ,   // 107 +0x358 0x71e0
    (void*)&impl__OnWizardFinish_CPropertyPage__UEAAHXZ,   // 108 +0x360 0x2165a0
    (void*)&impl__OnWizardFinishEx_CPropertyPage__UEAAPEAUHWND____XZ,   // 109 +0x368 0x216570
    (void*)&impl__GetParentSheet_CPropertyPage__UEAAPEAVCPropertySheet__XZ,   // 110 +0x370 0x2168c0
};

// Retail vftable of CMFCRibbonKeyboardCustomizeDialog: mfc140u RVA 0x3062d8, 101 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CDialog__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoDataExchange_CMFCRibbonKeyboardCustomizeDialog__MEAAXPEAVCDataExchange___Z();
extern "C" void impl__DoModal_CDialog__UEAA_JXZ();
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
extern "C" void impl__GetMessageMap_CMFCRibbonKeyboardCustomizeDialog__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CDialogEx__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnCancel_CDialog__MEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CDialogEx__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CMFCRibbonKeyboardCustomizeDialog__MEAAHXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnOK_CDialog__MEAAXXZ();
extern "C" void impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreInitDialog_CDialog__MEAAXXZ();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CDialog__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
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
extern "C" void MS_ABI impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(void*);
// Retail 0x10cdf0: scalar flag 4 selects the no-op deallocator at 0x27d0.
static void* MS_ABI CMFCRibbonKeyboardCustomizeDialog_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCRibbonKeyboardCustomizeDialog[101] = {
    (void*)&impl__GetRuntimeClass_CDialogEx__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x3b5b0
    (void*)&CMFCRibbonKeyboardCustomizeDialog_DeletingDtor,   // 1 +0x8 CMFCRibbonKeyboardCustomizeDialog::~CMFCRibbonKeyboardCustomizeDialog() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCRibbonKeyboardCustomizeDialog__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x10d070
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
    (void*)&impl__OnCommand_CDialogEx__MEAAH_K_J_Z,   // 63 +0x1f8 0x3f400
    (void*)&impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z,   // 64 +0x200 0x28e150
    (void*)&impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ,   // 65 +0x208 0x28bbf0
    (void*)&impl__DoDataExchange_CMFCRibbonKeyboardCustomizeDialog__MEAAXPEAVCDataExchange___Z,   // 66 +0x210 0x10cf70
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x3f3b0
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
    (void*)&impl__CheckAutoCenter_CDialog__UEAAHXZ,   // 85 +0x2a8 0x208df0
    (void*)&impl__IsFrameWnd_CWnd__UEBAHXZ,   // 86 +0x2b0 0x71e0
    (void*)&impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z,   // 87 +0x2b8 0x291ef0
    (void*)&impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x291f10
    (void*)&impl__SetOccDialogInfo_CDialog__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x208680
    (void*)&impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x8760
    (void*)&CustomizeCreate,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CDialog__UEAA_JXZ,   // 95 +0x2f8 0x2088b0
    (void*)&impl__OnInitDialog_CMFCRibbonKeyboardCustomizeDialog__MEAAHXZ,   // 96 +0x300 0x10d080
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CDialog__MEAAXXZ,   // 98 +0x310 0x208db0
    (void*)&impl__OnCancel_CDialog__MEAAXXZ,   // 99 +0x318 0x208de0
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
};

// Retail vftable of CButton: mfc140u RVA 0x2df1b0, 93 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetRuntimeClass_CButton__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z();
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
extern "C" void MS_ABI impl___1CButton__UEAA_XZ(void*);
static void* MS_ABI CButton_DeletingDtor(void* p, unsigned int flags) { return CustomizeControlDeletingDtor(p, flags, impl___1CButton__UEAA_XZ); }
extern void* const g_retailVft_CButton[93] = {
    (void*)&impl__GetRuntimeClass_CButton__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x289f40
    (void*)&CButton_DeletingDtor,   // 1 +0x8 CButton::~CButton() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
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
    (void*)&CustomizeNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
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
    (void*)&impl__Create_CButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293b90
    (void*)&impl__DrawItem_CButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x27d0
};

// Retail vftable of CStatic: mfc140u RVA 0x2e1ca8, 93 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CWnd__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__Create_CStatic__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CStatic__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetRuntimeClass_CStatic__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnChildNotify_CStatic__MEAAHI_K_JPEA_J_Z();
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
extern "C" void MS_ABI impl___1CStatic__UEAA_XZ(void*);
static void* MS_ABI CStatic_DeletingDtor(void* p, unsigned int flags) { return CustomizeControlDeletingDtor(p, flags, impl___1CStatic__UEAA_XZ); }
extern void* const g_retailVft_CStatic[93] = {
    (void*)&impl__GetRuntimeClass_CStatic__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1c4b50
    (void*)&CStatic_DeletingDtor,   // 1 +0x8 CStatic::~CStatic() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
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
    (void*)&CustomizeNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CStatic__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293b60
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
    (void*)&impl__Create_CStatic__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ae0
    (void*)&impl__DrawItem_CStatic__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x27d0
};

// Retail vftable of CListBox: mfc140u RVA 0x2effe8, 98 slots.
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
extern "C" void impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DrawItem_CListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z();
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
extern "C" void impl__GetRuntimeClass_CListBox__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void impl__OnChildNotify_CListBox__MEAAHI_K_JPEA_J_Z();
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
extern "C" void MS_ABI impl___1CListBox__UEAA_XZ(void*);
static void* MS_ABI CListBox_DeletingDtor(void* p, unsigned int flags) { return CustomizeControlDeletingDtor(p, flags, impl___1CListBox__UEAA_XZ); }
extern void* const g_retailVft_CListBox[98] = {
    (void*)&impl__GetRuntimeClass_CListBox__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x294430
    (void*)&CListBox_DeletingDtor,   // 1 +0x8 CListBox::~CListBox() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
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
    (void*)&CustomizeNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x28bc00
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CWnd__MEAAXXZ,   // 74 +0x250 0x27d0
    (void*)&impl__OnChildNotify_CListBox__MEAAHI_K_JPEA_J_Z,   // 75 +0x258 0x293f60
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
    (void*)&impl__Create_CListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z,   // 91 +0x2d8 0x293ee0
    (void*)&impl__DrawItem_CListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z,   // 92 +0x2e0 0x27d0
    (void*)&impl__MeasureItem_CListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z,   // 93 +0x2e8 0x27d0
    (void*)&impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z,   // 94 +0x2f0 0x71e0
    (void*)&impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z,   // 95 +0x2f8 0x27d0
    (void*)&impl__VKeyToItem_CListBox__UEAAHII_Z,   // 96 +0x300 0xda30
    (void*)&impl__CharToItem_CListBox__UEAAHII_Z,   // 97 +0x308 0xda30
};

// Retail vftable of CMFCAcceleratorKeyAssignCtrl: mfc140u RVA 0x2da348, 91 slots.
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
extern "C" void impl__GetMessageMap_CMFCAcceleratorKeyAssignCtrl__MEBAPEBUAFX_MSGMAP__XZ();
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
extern "C" void impl__PreTranslateMessage_CMFCAcceleratorKeyAssignCtrl__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(void*);
// Retail 0x34a0: scalar flag 4 selects the no-op deallocator at 0x27d0.
static void* MS_ABI CMFCAcceleratorKeyAssignCtrl_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(p); if ((flags & 5) == 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCAcceleratorKeyAssignCtrl[91] = {
    (void*)&impl__GetRuntimeClass_CEdit__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x5f250
    (void*)&CMFCAcceleratorKeyAssignCtrl_DeletingDtor,   // 1 +0x8 CMFCAcceleratorKeyAssignCtrl::~CMFCAcceleratorKeyAssignCtrl() [vector deleting]
    (void*)&CustomizeNoop,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CustomizeNoop,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CustomizeNoop,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CMFCAcceleratorKeyAssignCtrl__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x3520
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
    (void*)&CustomizeNoop,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&CustomizeBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&CustomizeEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CMFCAcceleratorKeyAssignCtrl__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x3530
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
