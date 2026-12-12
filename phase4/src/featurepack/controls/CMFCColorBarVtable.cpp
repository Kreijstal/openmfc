// Retail CMFCColorBar primary vftable, RVA 0x2e0498.
#include "detail/FrameFamilyVtables.h"
#include <windows.h>
#include <array>
#include <algorithm>
#include <cstdlib>
#ifndef MS_ABI
#define MS_ABI
#endif
extern "C" void impl__GetRuntimeClass_CMFCColorBar__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Serialize_CMFCColorBar__MEAAXAEAVCArchive___Z();
extern "C" void impl__GetMessageMap_CMFCColorBar__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__PreTranslateMessage_CMFCColorBar__MEAAHPEAUtagMSG___Z();
extern "C" void impl__OnUpdateCmdUI_CMFCColorBar__MEAAXPEAVCFrameWnd__H_Z();
extern "C" void impl__DoPaint_CMFCColorBar__MEAAXPEAVCDC___Z();
extern "C" void impl__CalcSize_CMFCColorBar__MEAA_AVCSize__H_Z();
extern "C" void impl__OnChangeHot_CMFCColorBar__MEAAXH_Z();
extern "C" void impl__AdjustLocations_CMFCColorBar__MEAAXXZ();
extern "C" void impl__OnSendCommand_CMFCColorBar__MEAAHPEBVCMFCToolBarButton___Z();
extern "C" void impl__OnKey_CMFCColorBar__MEAAHI_Z();
extern "C" void impl__ShowCommandMessageString_CMFCColorBar__MEAAXI_Z();
extern "C" void impl__Create_CMFCColorBar__UEAAHPEAVCWnd__KIPEAVCPalette__HHH_Z();
extern "C" void impl__CreateControl_CMFCColorBar__UEAAHPEAVCWnd__AEBVCRect__IHPEAVCPalette___Z();
extern "C" void impl__OpenColorDialog_CMFCColorBar__MEAAHKAEAK_Z();
extern "C" void impl__Rebuild_CMFCColorBar__MEAAXXZ();
extern "C" void MS_ABI impl___1CMFCColorBar__UEAA_XZ(void*);
namespace {
static BOOL MS_ABI ColorBarFalse(const void*) { return FALSE; }
static BOOL MS_ABI ColorBarTrue(const void*) { return TRUE; }
// Retail deleting destructor, RVA 0x246e0.
static void* MS_ABI DeleteColorBar(void* p, unsigned int flags) {
    impl___1CMFCColorBar__UEAA_XZ(p);
    if ((flags & 5u) == 1u) std::free(p);
    return p;
}
}
void* const* RetailColorBarVft() {
    static const std::array<void*, 282> table = [] {
        std::array<void*, 282> result{};
        std::copy_n(g_retailVft_CMFCPopupMenuBar, 278, result.begin());
        result[0] = reinterpret_cast<void*>(&impl__GetRuntimeClass_CMFCColorBar__UEBAPEAUCRuntimeClass__XZ); // RVA 0x24510
        result[1] = reinterpret_cast<void*>(&DeleteColorBar); // RVA 0x246e0
        result[2] = reinterpret_cast<void*>(&impl__Serialize_CMFCColorBar__MEAAXAEAVCArchive___Z); // RVA 0x266b0
        result[12] = reinterpret_cast<void*>(&impl__GetMessageMap_CMFCColorBar__MEBAPEBUAFX_MSGMAP__XZ); // RVA 0x25420
        result[69] = reinterpret_cast<void*>(&impl__PreTranslateMessage_CMFCColorBar__MEAAHPEAUtagMSG___Z); // RVA 0x27270
        result[147] = reinterpret_cast<void*>(&impl__OnUpdateCmdUI_CMFCColorBar__MEAAXPEAVCFrameWnd__H_Z); // RVA 0x25d00
        result[155] = reinterpret_cast<void*>(&impl__DoPaint_CMFCColorBar__MEAAXPEAVCDC___Z); // RVA 0x25e70
        result[171] = reinterpret_cast<void*>(&impl__CalcSize_CMFCColorBar__MEAA_AVCSize__H_Z); // RVA 0x25200
        result[224] = reinterpret_cast<void*>(&ColorBarFalse); // RVA 0x71e0
        result[238] = reinterpret_cast<void*>(&impl__OnChangeHot_CMFCColorBar__MEAAXH_Z); // RVA 0x274a0
        result[251] = reinterpret_cast<void*>(&impl__AdjustLocations_CMFCColorBar__MEAAXXZ); // RVA 0x24eb0
        result[252] = reinterpret_cast<void*>(&impl__OnSendCommand_CMFCColorBar__MEAAHPEBVCMFCToolBarButton___Z); // RVA 0x25f60
        result[254] = reinterpret_cast<void*>(&ColorBarTrue); // RVA 0x3a60
        result[258] = reinterpret_cast<void*>(&impl__OnKey_CMFCColorBar__MEAAHI_Z); // RVA 0x273e0
        result[264] = reinterpret_cast<void*>(&impl__ShowCommandMessageString_CMFCColorBar__MEAAXI_Z); // RVA 0x26cc0
        result[278] = reinterpret_cast<void*>(&impl__Create_CMFCColorBar__UEAAHPEAVCWnd__KIPEAVCPalette__HHH_Z); // RVA 0x26380
        result[279] = reinterpret_cast<void*>(&impl__CreateControl_CMFCColorBar__UEAAHPEAVCWnd__AEBVCRect__IHPEAVCPalette___Z); // RVA 0x263f0
        result[280] = reinterpret_cast<void*>(&impl__OpenColorDialog_CMFCColorBar__MEAAHKAEAK_Z); // RVA 0x26d20
        result[281] = reinterpret_cast<void*>(&impl__Rebuild_CMFCColorBar__MEAAXXZ); // RVA 0x25880
        return result;
    }();
    return table.data();
}
