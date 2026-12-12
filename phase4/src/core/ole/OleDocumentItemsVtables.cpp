#define OPENMFC_APPCORE_IMPL
#include "detail/OleDocumentItemsSupport.h"
#include <richole.h>
#include <new>
#define MS_ABI
// Retail inline slots at 0x27d0 / 0x3780 / 0x3790.
static void NoOp(void*, ...) {}
static void BeginModal(CWnd* wnd) { ::EnableWindow(wnd->m_hWnd, FALSE); }
static void EndModal(CWnd* wnd) { ::EnableWindow(wnd->m_hWnd, TRUE); }
// Retail vftable of CRichEditView: mfc140u RVA 0x335aa0, 122 slots.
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
extern "C" void impl__DeleteContents_CRichEditView__UEAAXXZ();

extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetClipboardData_CRichEditView__MEAAJPEAU_charrange__KPEAUIDataObject__PEAPEAU3__Z();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetContextMenu_CRichEditView__MEAAPEAUHMENU____GPEAUIOleObject__PEAU_charrange___Z();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CRichEditView__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CRichEditView__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CWnd__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CRichEditView__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CView__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsSelected_CRichEditView__MEBAHPEBVCObject___Z();
extern "C" void impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z();
extern "C" void impl__OnActivateView_CRichEditView__MEAAXHPEAVCView__0_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnBeginPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDragEnter_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragLeave_CView__UEAAXXZ();
extern "C" void impl__OnDragOver_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnDragScroll_CView__UEAAKKVCPoint___Z();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDraw_CCtrlView__MEAAXPEAVCDC___Z();
extern "C" void impl__OnDropEx_CView__UEAAKPEAVCOleDataObject__KKVCPoint___Z();
extern "C" void impl__OnDrop_CView__UEAAHPEAVCOleDataObject__KVCPoint___Z();
extern "C" void impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z();
extern "C" void impl__OnEndPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnFindNext_CRichEditView__MEAAXPEB_WHHH_Z();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitialUpdate_CRichEditView__MEAAXXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnPasteNativeObject_CRichEditView__MEAAHPEAUIStorage___Z();
extern "C" void impl__OnPrepareDC_CRichEditView__UEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnPreparePrinting_CView__MEAAHPEAUCPrintInfo___Z();
extern "C" void impl__OnPrint_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z();
extern "C" void impl__OnPrinterChanged_CRichEditView__MEAAXAEBVCDC___Z();
extern "C" void impl__OnReplaceAll_CRichEditView__MEAAXPEB_W0HH_Z();
extern "C" void impl__OnReplaceSel_CRichEditView__MEAAXPEB_WHHH0_Z();
extern "C" void impl__OnScrollBy_CView__UEAAHVCSize__H_Z();
extern "C" void impl__OnScroll_CView__UEAAHIIH_Z();
extern "C" void impl__OnTextNotFound_CRichEditView__MEAAXPEB_W_Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnUpdate_CView__MEAAXPEAV1__JPEAVCObject___Z();

extern "C" void impl__PostNcDestroy_CView__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CRichEditView__MEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z();
extern "C" void impl__QueryAcceptData_CRichEditView__MEAAJPEAUIDataObject__PEAGKHPEAX_Z();
extern "C" void impl__ResizeDynamicLayout_CWnd__MEAAXXZ();
extern "C" void impl__Serialize_CRichEditView__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z();
extern "C" void impl__SetOccDialogInfo_CWnd__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__SetProxy_CWnd__UEAAJPEAUIAccessibleProxy___Z();
extern "C" void impl__WinHelpInternal_CWnd__UEAAX_KI_Z();
extern "C" void impl__WinHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__WindowProc_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__WrapChanged_CRichEditView__MEAAXXZ();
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

// Retail 0x2b2550: arrays have an eight-byte cookie and a 0x2c8 stride.
static void* MS_ABI CRichEditView_DeletingDtor(void* p, unsigned int flags) {
    if (flags & 2) {
        auto* allocation = static_cast<BYTE*>(p) - sizeof(size_t);
        size_t count = *reinterpret_cast<size_t*>(allocation);
        while (count)
            reinterpret_cast<CRichEditView*>(static_cast<BYTE*>(p) + --count * 0x2c8)->CRichEditView::~CRichEditView();
        if (flags & 1) ::operator delete(allocation);
        return allocation;
    }
    static_cast<CRichEditView*>(p)->CRichEditView::~CRichEditView();
    // Retail bit 4 calls the no-op sized placement delete at 0x27d0.
    if ((flags & 1) && !(flags & 4)) ::operator delete(p);
    return p;
}
extern void* const g_retailVft_CRichEditView[122] = {
    (void*)&impl__GetRuntimeClass_CRichEditView__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x287870
    (void*)&CRichEditView_DeletingDtor,   // 1 +0x8 CRichEditView::~CRichEditView() [vector deleting]
    (void*)&impl__Serialize_CRichEditView__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x283720
    (void*)&NoOp,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&NoOp,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x277780
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CRichEditView__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x283370
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CRichEditView__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x283e20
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
    (void*)&impl__PreCreateWindow_CRichEditView__MEAAHAEAUtagCREATESTRUCTW___Z,   // 27 +0xd8 0x2834d0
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
    (void*)&NoOp,   // 66 +0x210 UNRESOLVED RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&BeginModal,   // 67 +0x218 UNRESOLVED RVA 0x3780 void CWnd::BeginModalState()
    (void*)&EndModal,   // 68 +0x220 UNRESOLVED RVA 0x3790 void CWnd::EndModalState()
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
    (void*)&impl__IsSelected_CRichEditView__MEBAHPEBVCObject___Z,   // 91 +0x2d8 0x286be0
    (void*)&impl__OnScroll_CView__UEAAHIIH_Z,   // 92 +0x2e0 0x71e0
    (void*)&impl__OnScrollBy_CView__UEAAHVCSize__H_Z,   // 93 +0x2e8 0x71e0
    (void*)&impl__OnDragEnter_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z,   // 94 +0x2f0 0x71e0
    (void*)&impl__OnDragOver_CView__UEAAKPEAVCOleDataObject__KVCPoint___Z,   // 95 +0x2f8 0x71e0
    (void*)&impl__OnDragLeave_CView__UEAAXXZ,   // 96 +0x300 0x27d0
    (void*)&impl__OnDrop_CView__UEAAHPEAVCOleDataObject__KVCPoint___Z,   // 97 +0x308 0x71e0
    (void*)&impl__OnDropEx_CView__UEAAKPEAVCOleDataObject__KKVCPoint___Z,   // 98 +0x310 0x88a0
    (void*)&impl__OnDragScroll_CView__UEAAKKVCPoint___Z,   // 99 +0x318 0x277a90
    (void*)&impl__OnPrepareDC_CRichEditView__UEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 100 +0x320 0x2839e0
    (void*)&impl__OnInitialUpdate_CRichEditView__MEAAXXZ,   // 101 +0x328 0x2835e0
    (void*)&impl__OnActivateView_CRichEditView__MEAAXHPEAVCView__0_Z,   // 102 +0x330 0x286b60
    (void*)&impl__OnActivateFrame_CView__MEAAXIPEAVCFrameWnd___Z,   // 103 +0x338 0x27d0
    (void*)&impl__OnUpdate_CView__MEAAXPEAV1__JPEAVCObject___Z,   // 104 +0x340 0x277920
    (void*)&impl__OnDraw_CCtrlView__MEAAXPEAVCDC___Z,   // 105 +0x348 0x27d0
    (void*)&impl__OnPreparePrinting_CView__MEAAHPEAUCPrintInfo___Z,   // 106 +0x350 0x3a60
    (void*)&impl__OnBeginPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 107 +0x358 0x283870
    (void*)&impl__OnPrint_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 108 +0x360 0x283d10
    (void*)&impl__OnEndPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z,   // 109 +0x368 0x283de0
    (void*)&impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z,   // 110 +0x370 0x277d30
    (void*)&impl__OnFindNext_CRichEditView__MEAAXPEB_WHHH_Z,   // 111 +0x378 0x286130
    (void*)&impl__OnReplaceSel_CRichEditView__MEAAXPEB_WHHH0_Z,   // 112 +0x380 0x286200
    (void*)&impl__OnReplaceAll_CRichEditView__MEAAXPEB_W0HH_Z,   // 113 +0x388 0x286330
    (void*)&impl__OnTextNotFound_CRichEditView__MEAAXPEB_W_Z,   // 114 +0x390 0x286b50
    (void*)&impl__OnPrinterChanged_CRichEditView__MEAAXAEBVCDC___Z,   // 115 +0x398 0x285b60
    (void*)&impl__WrapChanged_CRichEditView__MEAAXXZ,   // 116 +0x3a0 0x283660
    (void*)&impl__OnPasteNativeObject_CRichEditView__MEAAHPEAUIStorage___Z,   // 117 +0x3a8 0x71e0
    (void*)&impl__GetContextMenu_CRichEditView__MEAAPEAUHMENU____GPEAUIOleObject__PEAU_charrange___Z,   // 118 +0x3b0 0x71e0
    (void*)&impl__GetClipboardData_CRichEditView__MEAAJPEAU_charrange__KPEAUIDataObject__PEAPEAU3__Z,   // 119 +0x3b8 0xf4d0
    (void*)&impl__QueryAcceptData_CRichEditView__MEAAJPEAUIDataObject__PEAGKHPEAX_Z,   // 120 +0x3c0 0x285c30
    (void*)&impl__DeleteContents_CRichEditView__UEAAXXZ,   // 121 +0x3c8 0x283610
};

extern "C" unsigned long impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(CCmdTarget*, const void*, void**);
extern "C" unsigned long impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" unsigned long impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget*);
template<size_t Offset> static CCmdTarget* Parent(void* part) { return reinterpret_cast<CCmdTarget*>(static_cast<BYTE*>(part) - Offset); }
template<size_t Offset> static HRESULT Query(void* part, const IID& iid, void** out) { return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Parent<Offset>(part), &iid, out); }
template<size_t Offset> static ULONG AddRef(void* part) { return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Parent<Offset>(part)); }
template<size_t Offset> static ULONG Release(void* part) { return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Parent<Offset>(part)); }
using openmfc::detail::oledocitems::ViewParts;
using openmfc::detail::oledocitems::ServerParts;
extern "C" void impl__GetNewStorage_XRichEditOleCallback_CRichEditView__UEAAJPEAPEAUIStorage___Z();
extern "C" void impl__GetInPlaceContext_XRichEditOleCallback_CRichEditView__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagOIFI___Z();
extern "C" void impl__ShowContainerUI_XRichEditOleCallback_CRichEditView__UEAAJH_Z();
extern "C" void impl__QueryInsertObject_XRichEditOleCallback_CRichEditView__UEAAJPEAU_GUID__PEAUIStorage__J_Z();
extern "C" void impl__DeleteObject_XRichEditOleCallback_CRichEditView__UEAAJPEAUIOleObject___Z();
extern "C" void impl__QueryAcceptData_XRichEditOleCallback_CRichEditView__UEAAJPEAUIDataObject__PEAGKHPEAX_Z();
extern "C" void impl__ContextSensitiveHelp_XRichEditOleCallback_CRichEditView__UEAAJH_Z();
extern "C" void impl__GetClipboardData_XRichEditOleCallback_CRichEditView__UEAAJPEAU_charrange__KPEAPEAUIDataObject___Z();
extern "C" void impl__GetDragDropEffect_XRichEditOleCallback_CRichEditView__UEAAJHKPEAK_Z();
extern "C" void impl__GetContextMenu_XRichEditOleCallback_CRichEditView__UEAAJGPEAUIOleObject__PEAU_charrange__PEAPEAUHMENU_____Z();
extern "C" unsigned long impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(CCmdTarget*, const void*, void**);
extern "C" unsigned long impl__InternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget*);
// Retail 0x283e30/40/50: internal QI/Release and a direct owner refcount increment.
static HRESULT CallbackQuery(void* part, const IID& iid, void** out) {
    return impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Parent<0x2c0>(part), &iid, out);
}
static ULONG CallbackAddRef(void* part) {
    return ::InterlockedIncrement(reinterpret_cast<LONG*>(&Parent<0x2c0>(part)->m_dwRef));
}
static ULONG CallbackRelease(void* part) {
    return impl__InternalRelease_CCmdTarget__QEAAKXZ(Parent<0x2c0>(part));
}
// Retail callback vtable 0x335a30.
static void* const callbackTable[] = {
    (void*)&CallbackQuery, (void*)&CallbackAddRef, (void*)&CallbackRelease,
    (void*)&impl__GetNewStorage_XRichEditOleCallback_CRichEditView__UEAAJPEAPEAUIStorage___Z,
    (void*)&impl__GetInPlaceContext_XRichEditOleCallback_CRichEditView__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagOIFI___Z,
    (void*)&impl__ShowContainerUI_XRichEditOleCallback_CRichEditView__UEAAJH_Z,
    (void*)&impl__QueryInsertObject_XRichEditOleCallback_CRichEditView__UEAAJPEAU_GUID__PEAUIStorage__J_Z,
    (void*)&impl__DeleteObject_XRichEditOleCallback_CRichEditView__UEAAJPEAUIOleObject___Z,
    (void*)&impl__QueryAcceptData_XRichEditOleCallback_CRichEditView__UEAAJPEAUIDataObject__PEAGKHPEAX_Z,
    (void*)&impl__ContextSensitiveHelp_XRichEditOleCallback_CRichEditView__UEAAJH_Z,
    (void*)&impl__GetClipboardData_XRichEditOleCallback_CRichEditView__UEAAJPEAU_charrange__KPEAPEAUIDataObject___Z,
    (void*)&impl__GetDragDropEffect_XRichEditOleCallback_CRichEditView__UEAAJHKPEAK_Z,
    (void*)&impl__GetContextMenu_XRichEditOleCallback_CRichEditView__UEAAJGPEAUIOleObject__PEAU_charrange__PEAPEAUHMENU_____Z,
};
extern "C" void impl__SetClientSite_XOleObject_COleServerItem__UEAAJPEAUIOleClientSite___Z();
extern "C" void impl__GetClientSite_XOleObject_COleServerItem__UEAAJPEAPEAUIOleClientSite___Z();
extern "C" void impl__SetHostNames_XOleObject_COleServerItem__UEAAJPEB_W0_Z();
extern "C" void impl__Close_XOleObject_COleServerItem__UEAAJK_Z();
extern "C" void impl__SetMoniker_XOleObject_COleServerItem__UEAAJKPEAUIMoniker___Z();
extern "C" void impl__GetMoniker_XOleObject_COleServerItem__UEAAJKKPEAPEAUIMoniker___Z();
extern "C" void impl__InitFromData_XOleObject_COleServerItem__UEAAJPEAUIDataObject__HK_Z();
extern "C" void impl__GetClipboardData_XOleObject_COleServerItem__UEAAJKPEAPEAUIDataObject___Z();
extern "C" void impl__DoVerb_XOleObject_COleServerItem__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z();
extern "C" void impl__EnumVerbs_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumOLEVERB___Z();
extern "C" void impl__Update_XOleObject_COleServerItem__UEAAJXZ();
extern "C" void impl__IsUpToDate_XOleObject_COleServerItem__UEAAJXZ();
extern "C" void impl__GetUserClassID_XOleObject_COleServerItem__UEAAJPEAU_GUID___Z();
extern "C" void impl__GetUserType_XOleObject_COleServerItem__UEAAJKPEAPEA_W_Z();
extern "C" void impl__SetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z();
extern "C" void impl__GetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z();
extern "C" void impl__Advise_XOleObject_COleServerItem__UEAAJPEAUIAdviseSink__PEAK_Z();
extern "C" void impl__Unadvise_XOleObject_COleServerItem__UEAAJK_Z();
extern "C" void impl__EnumAdvise_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z();
extern "C" void impl__GetMiscStatus_XOleObject_COleServerItem__UEAAJKPEAK_Z();
extern "C" void impl__SetColorScheme_XOleObject_COleServerItem__UEAAJPEAUtagLOGPALETTE___Z();
// Retail IOleObject vtable 0x330f98; IUnknown forwards to the owning CCmdTarget.
static void* const objectTable[] = {
    (void*)&Query<0xd0>, (void*)&AddRef<0xd0>, (void*)&Release<0xd0>,
    (void*)&impl__SetClientSite_XOleObject_COleServerItem__UEAAJPEAUIOleClientSite___Z,
    (void*)&impl__GetClientSite_XOleObject_COleServerItem__UEAAJPEAPEAUIOleClientSite___Z,
    (void*)&impl__SetHostNames_XOleObject_COleServerItem__UEAAJPEB_W0_Z,
    (void*)&impl__Close_XOleObject_COleServerItem__UEAAJK_Z,
    (void*)&impl__SetMoniker_XOleObject_COleServerItem__UEAAJKPEAUIMoniker___Z,
    (void*)&impl__GetMoniker_XOleObject_COleServerItem__UEAAJKKPEAPEAUIMoniker___Z,
    (void*)&impl__InitFromData_XOleObject_COleServerItem__UEAAJPEAUIDataObject__HK_Z,
    (void*)&impl__GetClipboardData_XOleObject_COleServerItem__UEAAJKPEAPEAUIDataObject___Z,
    (void*)&impl__DoVerb_XOleObject_COleServerItem__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z,
    (void*)&impl__EnumVerbs_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumOLEVERB___Z,
    (void*)&impl__Update_XOleObject_COleServerItem__UEAAJXZ,
    (void*)&impl__IsUpToDate_XOleObject_COleServerItem__UEAAJXZ,
    (void*)&impl__GetUserClassID_XOleObject_COleServerItem__UEAAJPEAU_GUID___Z,
    (void*)&impl__GetUserType_XOleObject_COleServerItem__UEAAJKPEAPEA_W_Z,
    (void*)&impl__SetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z,
    (void*)&impl__GetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z,
    (void*)&impl__Advise_XOleObject_COleServerItem__UEAAJPEAUIAdviseSink__PEAK_Z,
    (void*)&impl__Unadvise_XOleObject_COleServerItem__UEAAJK_Z,
    (void*)&impl__EnumAdvise_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z,
    (void*)&impl__GetMiscStatus_XOleObject_COleServerItem__UEAAJKPEAK_Z,
    (void*)&impl__SetColorScheme_XOleObject_COleServerItem__UEAAJPEAUtagLOGPALETTE___Z,
};
extern "C" void impl__GetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__GetDataHere_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__QueryGetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC___Z();
extern "C" void impl__GetCanonicalFormatEtc_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__0_Z();
extern "C" void impl__SetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z();
extern "C" void impl__EnumFormatEtc_XDataObject_COleServerItem__UEAAJKPEAPEAUIEnumFORMATETC___Z();
extern "C" void impl__DAdvise_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z();
extern "C" void impl__DUnadvise_XDataObject_COleServerItem__UEAAJK_Z();
extern "C" void impl__EnumDAdvise_XDataObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z();
// Retail IDataObject vtable 0x330e58; IUnknown forwards to the owning CCmdTarget.
static void* const dataTable[] = {
    (void*)&Query<0xd8>, (void*)&AddRef<0xd8>, (void*)&Release<0xd8>,
    (void*)&impl__GetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,
    (void*)&impl__GetDataHere_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,
    (void*)&impl__QueryGetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC___Z,
    (void*)&impl__GetCanonicalFormatEtc_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__0_Z,
    (void*)&impl__SetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z,
    (void*)&impl__EnumFormatEtc_XDataObject_COleServerItem__UEAAJKPEAPEAUIEnumFORMATETC___Z,
    (void*)&impl__DAdvise_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z,
    (void*)&impl__DUnadvise_XDataObject_COleServerItem__UEAAJK_Z,
    (void*)&impl__EnumDAdvise_XDataObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z,
};

void OpenMFC_InstallRichEditViewInterfaces(CRichEditView* view) {
    *reinterpret_cast<void* const**>(view) = g_retailVft_CRichEditView;
    reinterpret_cast<ViewParts*>(view)->callback = const_cast<void**>(callbackTable);
}
void OpenMFC_InstallServerItemInterfaces(COleServerItem* item) {
    auto* parts = reinterpret_cast<ServerParts*>(item);
    parts->object = const_cast<void**>(objectTable);
    parts->data = const_cast<void**>(dataTable);
}
