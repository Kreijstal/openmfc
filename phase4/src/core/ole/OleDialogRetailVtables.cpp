// Retail tables generated with vtgen.py; inline entries verified from headers
// and retail RVAs 0x27d0, 0x3780, 0x3790, 0x27f00 and 0x25ca00.
#include <new>
#include <windows.h>
#define MS_ABI __cdecl
static void MS_ABI OleDialogEmpty(void*) {} // 0x27d0
static void MS_ABI OleDialogBeginModal(BYTE* p) { ::EnableWindow(*reinterpret_cast<HWND*>(p+0x40), FALSE); }
static void MS_ABI OleDialogEndModal(BYTE* p) { ::EnableWindow(*reinterpret_cast<HWND*>(p+0x40), TRUE); }
static int MS_ABI OleFactoryIsRegistered(BYTE* p) { return *reinterpret_cast<DWORD*>(p+0x48)!=0; }
extern "C" int impl__Create_CDialog__UEAAHIPEAVCWnd___Z(void*, UINT, void*);

// Retail vector deleting wrappers (e.g. RVA 0x2b2300) own the cookie at p-8.
static void* OleDialogVectorDelete(void* object,unsigned flags,size_t stride,void (__cdecl* destroy)(void*)) {
    if(flags&2) {
        auto* cookie=static_cast<BYTE*>(object)-sizeof(size_t);
        size_t count=*reinterpret_cast<size_t*>(cookie);
        while(count)destroy(static_cast<BYTE*>(object)+(--count)*stride);
        if(flags&1)::operator delete(cookie);
        return cookie;
    }
    destroy(object);
    if((flags&1) && !(flags&4))::operator delete(object);
    return object;
}

// Retail vftable of COleObjectFactory: mfc140u RVA 0x32fa10, 29 slots.
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleObjectFactory__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetLicenseKey_COleObjectFactory__MEAAHKPEAPEA_W_Z();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_COleObjectFactory__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateObject_COleObjectFactory__MEAAPEAVCCmdTarget__XZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__Register_COleObjectFactory__UEAAHXZ();
extern "C" void impl__UpdateRegistry_COleObjectFactory__MEAAHH_Z();
extern "C" void impl__VerifyLicenseKey_COleObjectFactory__MEAAHPEA_W_Z();
extern "C" void impl__VerifyUserLicense_COleObjectFactory__MEAAHXZ();
extern "C" void MS_ABI impl___1COleObjectFactory__UEAA_XZ(void*);
static void* MS_ABI COleObjectFactory_DeletingDtor(void* p, unsigned int flags) { impl___1COleObjectFactory__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleObjectFactory[30] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_COleObjectFactory__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x25c9f0
    (void*)&COleObjectFactory_DeletingDtor,   // 1 +0x8 COleObjectFactory::~COleObjectFactory() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleObjectFactory__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x25bae0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&OleFactoryIsRegistered,   // 22 +0xb0 inline RVA 0x25ca00 BOOL COleObjectFactory::IsRegistered() const
    (void*)&impl__Register_COleObjectFactory__UEAAHXZ,   // 23 +0xb8 0x25bd90
    (void*)&impl__UpdateRegistry_COleObjectFactory__MEAAHH_Z,   // 24 +0xc0 0x25c190
    (void*)&impl__OnCreateObject_COleObjectFactory__MEAAPEAVCCmdTarget__XZ,   // 25 +0xc8 0x25c130
    (void*)&impl__VerifyUserLicense_COleObjectFactory__MEAAHXZ,   // 26 +0xd0 0x3a60
    (void*)&impl__GetLicenseKey_COleObjectFactory__MEAAHKPEAPEA_W_Z,   // 27 +0xd8 0x71e0
    (void*)&impl__VerifyLicenseKey_COleObjectFactory__MEAAHPEA_W_Z,   // 28 +0xe0 0x25c560
};

// Retail vftable of COleTemplateServer: mfc140u RVA 0x331060, 29 slots.
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleObjectFactory__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetLicenseKey_COleObjectFactory__MEAAHKPEAPEA_W_Z();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_COleObjectFactory__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnCmdMsg_COleTemplateServer__MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreateObject_COleTemplateServer__MEAAPEAVCCmdTarget__XZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__Register_COleTemplateServer__UEAAHXZ();
extern "C" void impl__UpdateRegistry_COleObjectFactory__MEAAHH_Z();
extern "C" void impl__VerifyLicenseKey_COleObjectFactory__MEAAHPEA_W_Z();
extern "C" void impl__VerifyUserLicense_COleObjectFactory__MEAAHXZ();
extern "C" void MS_ABI openmfcDestroyCOleTemplateServer(void*);
static void* MS_ABI COleTemplateServer_DeletingDtor(void* p, unsigned int flags) { return OleDialogVectorDelete(p,flags,0x90,openmfcDestroyCOleTemplateServer); }
extern void* g_retailVft_COleTemplateServer[30] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_COleObjectFactory__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x25c9f0
    (void*)&COleTemplateServer_DeletingDtor,   // 1 +0x8 COleTemplateServer::~COleTemplateServer() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_COleTemplateServer__MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x26b920
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleObjectFactory__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x25bae0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&OleFactoryIsRegistered,   // 22 +0xb0 inline RVA 0x25ca00 BOOL COleObjectFactory::IsRegistered() const
    (void*)&impl__Register_COleTemplateServer__UEAAHXZ,   // 23 +0xb8 0x26b910
    (void*)&impl__UpdateRegistry_COleObjectFactory__MEAAHH_Z,   // 24 +0xc0 0x25c190
    (void*)&impl__OnCreateObject_COleTemplateServer__MEAAPEAVCCmdTarget__XZ,   // 25 +0xc8 0x26bef0
    (void*)&impl__VerifyUserLicense_COleObjectFactory__MEAAHXZ,   // 26 +0xd0 0x3a60
    (void*)&impl__GetLicenseKey_COleObjectFactory__MEAAHKPEAPEA_W_Z,   // 27 +0xd8 0x71e0
    (void*)&impl__VerifyLicenseKey_COleObjectFactory__MEAAHPEA_W_Z,   // 28 +0xe0 0x25c560
};

// Retail vftable of COleControlContainer: mfc140u RVA 0x32ada8, 42 slots.
extern "C" void impl__BroadcastAmbientPropertyChange_COleControlContainer__UEAAXJ_Z();
extern "C" void impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z();
extern "C" void impl__CheckRadioButton_COleControlContainer__UEAAXHHH_Z();
extern "C" void impl__FillListSitesOrWnds_COleControlContainer__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z();
extern "C" void impl__FindItem_COleControlContainer__UEBAPEAVCOleControlSite__I_Z();
extern "C" void impl__GetAmbientProp_COleControlContainer__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_COleControlContainer__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDlgItemInt_COleControlContainer__UEBAIHPEAHH_Z();
extern "C" void impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z();
extern "C" void impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z();
extern "C" void impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleControlContainer__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HandleSetFocus_COleControlContainer__UEAAHXZ();
extern "C" void impl__HandleWindowlessMessage_COleControlContainer__UEAAHI_K_JPEA_J_Z();
extern "C" void impl__IsDlgButtonChecked_COleControlContainer__UEBAIH_Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__OnPaint_COleControlContainer__UEAAHPEAVCDC___Z();
extern "C" void impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z();
extern "C" void impl__OnUIDeactivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z();
extern "C" void impl__ScrollChildren_COleControlContainer__UEAAXHH_Z();
extern "C" void impl__SendDlgItemMessageW_COleControlContainer__UEAA_JHI_K_J_Z();
extern "C" void impl__SetDlgItemInt_COleControlContainer__UEAAXHIH_Z();
extern "C" void impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z();
extern "C" void MS_ABI impl___1COleControlContainer__UEAA_XZ(void*);
static void* MS_ABI COleControlContainer_DeletingDtor(void* p, unsigned int flags) { impl___1COleControlContainer__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleControlContainer[43] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xe290
    (void*)&COleControlContainer_DeletingDtor,   // 1 +0x8 COleControlContainer::~COleControlContainer() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_COleControlContainer__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x235270
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleControlContainer__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x235260
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__BroadcastAmbientPropertyChange_COleControlContainer__UEAAXJ_Z,   // 22 +0xb0 0x2355a0
    (void*)&impl__FindItem_COleControlContainer__UEBAPEAVCOleControlSite__I_Z,   // 23 +0xb8 0x235a90
    (void*)&impl__GetAmbientProp_COleControlContainer__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 24 +0xc0 0x235b00
    (void*)&impl__ScrollChildren_COleControlContainer__UEAAXHH_Z,   // 25 +0xc8 0x236000
    (void*)&impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z,   // 26 +0xd0 0x236070
    (void*)&impl__OnUIDeactivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z,   // 27 +0xd8 0x2360c0
    (void*)&impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z,   // 28 +0xe0 0x2360f0
    (void*)&impl__CheckRadioButton_COleControlContainer__UEAAXHHH_Z,   // 29 +0xe8 0x236160
    (void*)&impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z,   // 30 +0xf0 0x2361e0
    (void*)&impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z,   // 31 +0xf8 0x2361b0
    (void*)&impl__GetDlgItemInt_COleControlContainer__UEBAIHPEAHH_Z,   // 32 +0x100 0x236240
    (void*)&impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z,   // 33 +0x108 0x236320
    (void*)&impl__SendDlgItemMessageW_COleControlContainer__UEAA_JHI_K_J_Z,   // 34 +0x110 0x236360
    (void*)&impl__SetDlgItemInt_COleControlContainer__UEAAXHIH_Z,   // 35 +0x118 0x2363b0
    (void*)&impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z,   // 36 +0x120 0x236450
    (void*)&impl__IsDlgButtonChecked_COleControlContainer__UEBAIH_Z,   // 37 +0x128 0x236480
    (void*)&impl__HandleSetFocus_COleControlContainer__UEAAHXZ,   // 38 +0x130 0x2364f0
    (void*)&impl__HandleWindowlessMessage_COleControlContainer__UEAAHI_K_JPEA_J_Z,   // 39 +0x138 0x236500
    (void*)&impl__OnPaint_COleControlContainer__UEAAHPEAVCDC___Z,   // 40 +0x140 0x236730
    (void*)&impl__FillListSitesOrWnds_COleControlContainer__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 41 +0x148 0x2368c0
};

// Retail vftable of COleMessageFilter: mfc140u RVA 0x330900, 28 slots.
extern "C" void impl__BeginBusyState_COleMessageFilter__UEAAXXZ();
extern "C" void impl__EndBusyState_COleMessageFilter__UEAAXXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleMessageFilter__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsSignificantMessage_COleMessageFilter__UEAAHPEAUtagMSG___Z();
extern "C" void impl__OnBusyDialog_COleMessageFilter__UEAAHPEAUHTASK_____Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__OnMessagePending_COleMessageFilter__UEAAHPEBUtagMSG___Z();
extern "C" void impl__OnNotRespondingDialog_COleMessageFilter__UEAAHPEAUHTASK_____Z();
extern "C" void MS_ABI impl___1COleMessageFilter__UEAA_XZ(void*);
static void* MS_ABI COleMessageFilter_DeletingDtor(void* p, unsigned int flags) { impl___1COleMessageFilter__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleMessageFilter[29] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xe290
    (void*)&COleMessageFilter_DeletingDtor,   // 1 +0x8 COleMessageFilter::~COleMessageFilter() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleMessageFilter__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x2614a0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__BeginBusyState_COleMessageFilter__UEAAXXZ,   // 22 +0xb0 0x261260
    (void*)&impl__EndBusyState_COleMessageFilter__UEAAXXZ,   // 23 +0xb8 0x261270
    (void*)&impl__OnMessagePending_COleMessageFilter__UEAAHPEBUtagMSG___Z,   // 24 +0xc0 0x2612e0
    (void*)&impl__IsSignificantMessage_COleMessageFilter__UEAAHPEAUtagMSG___Z,   // 25 +0xc8 0x261330
    (void*)&impl__OnBusyDialog_COleMessageFilter__UEAAHPEAUHTASK_____Z,   // 26 +0xd0 0x2613a0
    (void*)&impl__OnNotRespondingDialog_COleMessageFilter__UEAAHPEAUHTASK_____Z,   // 27 +0xd8 0x261420
};

// Retail vftable of CRichEditCntrItem: mfc140u RVA 0x335818, 58 slots.
extern "C" void impl__ActivateAs_CRichEditCntrItem__UEAAHPEB_WAEBU_GUID__1_Z();
extern "C" void impl__CanActivate_CRichEditCntrItem__UEAAHXZ();
extern "C" void impl__CheckGeneral_COleClientItem__MEAAXJ_Z();
extern "C" void impl__CommitItem_COleClientItem__UEAAXH_Z();
extern "C" void impl__ConvertTo_CRichEditCntrItem__UEAAHAEBU_GUID___Z();
extern "C" void impl__DoVerb_COleClientItem__UEAAHJPEAVCView__PEAUtagMSG___Z();
extern "C" void impl__FinishCreate_COleClientItem__MEAAHJ_Z();
extern "C" void impl__FreezeLink_COleClientItem__UEAAHXZ();
extern "C" void impl__GetClientSite_CRichEditCntrItem__UEAAPEAUIOleClientSite__XZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleClientItem__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetItemStorage_COleClientItem__UEAAXXZ();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_CRichEditCntrItem__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsBlank_CDocItem__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnActivateUI_COleClientItem__UEAAXXZ();
extern "C" void impl__OnActivate_COleClientItem__UEAAXXZ();
extern "C" void impl__OnChangeItemPosition_CRichEditCntrItem__MEAAHAEBVCRect___Z();
extern "C" void impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ();
extern "C" void impl__OnDeactivateUI_CRichEditCntrItem__UEAAXH_Z();
extern "C" void impl__OnDeactivate_COleClientItem__UEAAXXZ();
extern "C" void impl__OnDiscardUndoState_COleClientItem__MEAAXXZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z();
extern "C" void impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z();
extern "C" void impl__OnGetItemPosition_COleClientItem__MEAAXAEAVCRect___Z();
extern "C" void impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z();
extern "C" void impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z();
extern "C" void impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z();
extern "C" void impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z();
extern "C" void impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z();
extern "C" void impl__OnShowControlBars_COleClientItem__UEAAHPEAVCFrameWnd__H_Z();
extern "C" void impl__OnShowItem_COleClientItem__MEAAXXZ();
extern "C" void impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ();
extern "C" void impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z();
extern "C" void impl__ReportError_COleClientItem__UEBAHJ_Z();
extern "C" void impl__Serialize_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetDrawAspect_CRichEditCntrItem__UEAAXW4tagDVASPECT___Z();
extern "C" void impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1CRichEditCntrItem__UEAA_XZ(void*);
static void* MS_ABI CRichEditCntrItem_DeletingDtor(void* p, unsigned int flags) { return OleDialogVectorDelete(p,flags,0x100,impl___1CRichEditCntrItem__UEAA_XZ); }
extern void* g_retailVft_CRichEditCntrItem[59] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CRichEditCntrItem__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x2877f0
    (void*)&CRichEditCntrItem_DeletingDtor,   // 1 +0x8 CRichEditCntrItem::~CRichEditCntrItem() [vector deleting]
    (void*)&impl__Serialize_COleClientItem__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x246170
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleClientItem__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x2475b0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__IsBlank_CDocItem__UEBAHXZ,   // 22 +0xb0 0x71e0
    (void*)&impl__SetDrawAspect_CRichEditCntrItem__UEAAXW4tagDVASPECT___Z,   // 23 +0xb8 0x2876b0
    (void*)&impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z,   // 24 +0xc0 0x244500
    (void*)&impl__DoVerb_COleClientItem__UEAAHJPEAVCView__PEAUtagMSG___Z,   // 25 +0xc8 0x26c520
    (void*)&impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z,   // 26 +0xd0 0x24a520
    (void*)&impl__ConvertTo_CRichEditCntrItem__UEAAHAEBU_GUID___Z,   // 27 +0xd8 0x2875a0
    (void*)&impl__ActivateAs_CRichEditCntrItem__UEAAHPEB_WAEBU_GUID__1_Z,   // 28 +0xe0 0x287660
    (void*)&impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z,   // 29 +0xe8 0x246540
    (void*)&impl__OnGetItemPosition_COleClientItem__MEAAXAEAVCRect___Z,   // 30 +0xf0 0x27d0
    (void*)&impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z,   // 31 +0xf8 0x248a30
    (void*)&impl__OnDiscardUndoState_COleClientItem__MEAAXXZ,   // 32 +0x100 0x27d0
    (void*)&impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ,   // 33 +0x108 0x248e50
    (void*)&impl__OnDeactivateUI_CRichEditCntrItem__UEAAXH_Z,   // 34 +0x110 0x2873d0
    (void*)&impl__OnShowItem_COleClientItem__MEAAXXZ,   // 35 +0x118 0x246590
    (void*)&impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z,   // 36 +0x120 0x246570
    (void*)&impl__CanActivate_CRichEditCntrItem__UEAAHXZ,   // 37 +0x128 0x2874b0
    (void*)&impl__OnActivate_COleClientItem__UEAAXXZ,   // 38 +0x130 0x248700
    (void*)&impl__OnActivateUI_COleClientItem__UEAAXXZ,   // 39 +0x138 0x248760
    (void*)&impl__OnDeactivate_COleClientItem__UEAAXXZ,   // 40 +0x140 0x248d70
    (void*)&impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z,   // 41 +0x148 0x248970
    (void*)&impl__OnChangeItemPosition_CRichEditCntrItem__MEAAHAEBVCRect___Z,   // 42 +0x150 0x71e0
    (void*)&impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z,   // 43 +0x158 0x248f00
    (void*)&impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z,   // 44 +0x160 0x248f50
    (void*)&impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z,   // 45 +0x168 0x249010
    (void*)&impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ,   // 46 +0x170 0x71e0
    (void*)&impl__OnShowControlBars_COleClientItem__UEAAHPEAVCFrameWnd__H_Z,   // 47 +0x178 0x2488b0
    (void*)&impl__ReportError_COleClientItem__UEBAHJ_Z,   // 48 +0x180 0x26c4c0
    (void*)&impl__FreezeLink_COleClientItem__UEAAHXZ,   // 49 +0x188 0x24afb0
    (void*)&impl__GetClientSite_CRichEditCntrItem__UEAAPEAUIOleClientSite__XZ,   // 50 +0x190 0x287720
    (void*)&impl__FinishCreate_COleClientItem__MEAAHJ_Z,   // 51 +0x198 0x244ba0
    (void*)&impl__CheckGeneral_COleClientItem__MEAAXJ_Z,   // 52 +0x1a0 0x24a4c0
    (void*)&impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,   // 53 +0x1a8 0x27d0
    (void*)&impl__GetItemStorage_COleClientItem__UEAAXXZ,   // 54 +0x1b0 0x246060
    (void*)&impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z,   // 55 +0x1b8 0x246080
    (void*)&impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z,   // 56 +0x1c0 0x2460a0
    (void*)&impl__CommitItem_COleClientItem__UEAAXH_Z,   // 57 +0x1c8 0x2460c0
};

// Retail vftable of CDHtmlDialog: mfc140u RVA 0x326e88, 101 slots.
extern "C" void impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z();
extern "C" void impl__CheckAutoCenter_CDialog__UEAAHXZ();
extern "C" void impl__ContinueModal_CWnd__UEAAHXZ();
extern "C" void impl__CreateAccessibleProxy_CWnd__UEAAJ_K_JPEA_J_Z();
extern "C" void impl__CreateControlContainer_CWnd__MEAAHPEAPEAVCOleControlContainer___Z();
extern "C" void impl__CreateControlSite_CDHtmlDialog__UEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z();
extern "C" void impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z();
extern "C" void impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z();
extern "C" void impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoModal_CDialog__UEAA_JXZ();
extern "C" void impl__EndModalLoop_CWnd__UEAAXH_Z();
extern "C" void impl__EnsureStdObj_CWnd__UEAAJXZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CDHtmlDialog__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ();
extern "C" void impl__GetMessageMap_CDHtmlDialog__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CDHtmlDialog__UEBAPEAUCRuntimeClass__XZ();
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
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CDHtmlDialog__UEAAHXZ();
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
extern "C" void impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI impl___1CDHtmlDialog__UEAA_XZ(void*);
static void* MS_ABI CDHtmlDialog_DeletingDtor(void* p, unsigned int flags) { impl___1CDHtmlDialog__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern "C" void impl__CanAccessExternal_CDHtmlDialog__UEAAHXZ();
extern "C" void impl__OnBeforeNavigate_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z();
extern "C" void impl__OnNavigateComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z();
extern "C" void impl__OnDocumentComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z();
extern "C" void impl__IsExternalDispatchSafe_CDHtmlDialog__UEAAHXZ();
extern "C" void impl__ShowContextMenu_CDHtmlDialog__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z();
extern "C" void impl__GetHostInfo_CDHtmlDialog__UEAAJPEAU_DOCHOSTUIINFO___Z();
extern "C" void impl__ShowUI_CDHtmlDialog__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z();
extern "C" void impl__HideUI_CDHtmlDialog__UEAAJXZ();
extern "C" void impl__UpdateUI_CDHtmlDialog__UEAAJXZ();
extern "C" void impl__EnableModeless_CDHtmlDialog__UEAAJH_Z();
extern "C" void impl__OnDocWindowActivate_CDHtmlDialog__UEAAJH_Z();
extern "C" void impl__OnFrameWindowActivate_CDHtmlDialog__UEAAJH_Z();
extern "C" void impl__ResizeBorder_CDHtmlDialog__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z();
extern "C" void impl__TranslateAcceleratorW_CDHtmlDialog__UEAAJPEAUtagMSG__PEBU_GUID__K_Z();
extern "C" void impl__GetOptionKeyPath_CDHtmlDialog__UEAAJPEAPEA_WK_Z();
extern "C" void impl__GetDropTarget_CDHtmlDialog__UEAAJPEAUIDropTarget__PEAPEAU2__Z();
extern "C" void impl__GetExternal_CDHtmlDialog__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__TranslateUrl_CDHtmlDialog__UEAAJKPEA_WPEAPEA_W_Z();
extern "C" void impl__FilterDataObject_CDHtmlDialog__UEAAJPEAUIDataObject__PEAPEAU2__Z();
extern void* g_retailVft_CDHtmlDialog[122] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CDHtmlDialog__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x20f770
    (void*)&CDHtmlDialog_DeletingDtor,   // 1 +0x8 CDialog::~CDialog() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDHtmlDialog__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x20f750
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CWnd__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x28f600
    (void*)&impl__GetEventSinkMap_CDHtmlDialog__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x20f760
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
    (void*)&OleDialogEmpty,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&OleDialogBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&OleDialogEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x207c40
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
    (void*)&impl__CreateControlSite_CDHtmlDialog__UEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z,   // 88 +0x2c0 0x211510
    (void*)&impl__SetOccDialogInfo_CDialog__MEAAHPEAU_AFX_OCC_DIALOG_INFO___Z,   // 89 +0x2c8 0x208680
    (void*)&impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ,   // 90 +0x2d0 0x8760
    (void*)&impl__Create_CDialog__UEAAHIPEAVCWnd___Z,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CDialog__UEAA_JXZ,   // 95 +0x2f8 0x2088b0
    (void*)&impl__OnInitDialog_CDHtmlDialog__UEAAHXZ,   // 96 +0x300 0x211e20
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CDialog__MEAAXXZ,   // 98 +0x310 0x208db0
    (void*)&impl__OnCancel_CDialog__MEAAXXZ,   // 99 +0x318 0x208de0
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
    (void*)&impl__CanAccessExternal_CDHtmlDialog__UEAAHXZ, // 101 +0x328 retail 0x2115e0
    (void*)&impl__OnBeforeNavigate_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z, // 102 +0x330 retail 0x2116b0
    (void*)&impl__OnNavigateComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z, // 103 +0x338 retail 0x211700
    (void*)&impl__OnDocumentComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z, // 104 +0x340 retail 0x2118d0
    (void*)&impl__IsExternalDispatchSafe_CDHtmlDialog__UEAAHXZ, // 105 +0x348 retail 0x71e0
    (void*)&impl__ShowContextMenu_CDHtmlDialog__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z, // 106 +0x350 retail 0x3a60
    (void*)&impl__GetHostInfo_CDHtmlDialog__UEAAJPEAU_DOCHOSTUIINFO___Z, // 107 +0x358 retail 0x2151d0
    (void*)&impl__ShowUI_CDHtmlDialog__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z, // 108 +0x360 retail 0x3a60
    (void*)&impl__HideUI_CDHtmlDialog__UEAAJXZ, // 109 +0x368 retail 0xf4d0
    (void*)&impl__UpdateUI_CDHtmlDialog__UEAAJXZ, // 110 +0x370 retail 0xf4d0
    (void*)&impl__EnableModeless_CDHtmlDialog__UEAAJH_Z, // 111 +0x378 retail 0xf4d0
    (void*)&impl__OnDocWindowActivate_CDHtmlDialog__UEAAJH_Z, // 112 +0x380 retail 0xf4d0
    (void*)&impl__OnFrameWindowActivate_CDHtmlDialog__UEAAJH_Z, // 113 +0x388 retail 0xf4d0
    (void*)&impl__ResizeBorder_CDHtmlDialog__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z, // 114 +0x390 retail 0xf4d0
    (void*)&impl__TranslateAcceleratorW_CDHtmlDialog__UEAAJPEAUtagMSG__PEBU_GUID__K_Z, // 115 +0x398 retail 0x3a60
    (void*)&impl__GetOptionKeyPath_CDHtmlDialog__UEAAJPEAPEA_WK_Z, // 116 +0x3a0 retail 0xf4d0
    (void*)&impl__GetDropTarget_CDHtmlDialog__UEAAJPEAUIDropTarget__PEAPEAU2__Z, // 117 +0x3a8 retail 0x2151e0
    (void*)&impl__GetExternal_CDHtmlDialog__UEAAJPEAPEAUIDispatch___Z, // 118 +0x3b0 retail 0x2151f0
    (void*)&impl__TranslateUrl_CDHtmlDialog__UEAAJKPEA_WPEAPEA_W_Z, // 119 +0x3b8 retail 0x215270
    (void*)&impl__FilterDataObject_CDHtmlDialog__UEAAJPEAUIDataObject__PEAPEAU2__Z, // 120 +0x3c0 retail 0x215290

};

// Retail vftable of CColorDialog: mfc140u RVA 0x325268, 102 slots.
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
extern "C" void impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoModal_CColorDialog__UEAA_JXZ();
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
extern "C" void impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CColorDialog__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnCancel_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnColorOK_CColorDialog__MEAAHXZ();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CDialog__UEAAHXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnOK_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreInitDialog_CDialog__MEAAXXZ();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI openmfcDestroyCColorDialog(void*);
static void* MS_ABI CColorDialog_DeletingDtor(void* p, unsigned int flags) { openmfcDestroyCColorDialog(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_CColorDialog[103] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CColorDialog__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x207810
    (void*)&CColorDialog_DeletingDtor,   // 1 +0x8 CColorDialog::~CColorDialog() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x207930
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
    (void*)&OleDialogEmpty,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&OleDialogBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&OleDialogEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x207c40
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
    (void*)&impl__Create_CDialog__UEAAHIPEAVCWnd___Z,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CColorDialog__UEAA_JXZ,   // 95 +0x2f8 0x207760
    (void*)&impl__OnInitDialog_CDialog__UEAAHXZ,   // 96 +0x300 0x208d10
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CCommonDialog__MEAAXXZ,   // 98 +0x310 0x207b80
    (void*)&impl__OnCancel_CCommonDialog__MEAAXXZ,   // 99 +0x318 0xda30
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
    (void*)&impl__OnColorOK_CColorDialog__MEAAHXZ,   // 101 +0x328 0x71e0
};

// Retail vftable of CPageSetupDialog: mfc140u RVA 0x3283e8, 103 slots.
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
extern "C" void impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
extern "C" void impl__DoModal_CPageSetupDialog__UEAA_JXZ();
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
extern "C" void impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CPageSetupDialog__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnCancel_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CDialog__UEAAHXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnOK_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CWnd__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z();
extern "C" void impl__PreInitDialog_CDialog__MEAAXXZ();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI openmfcDestroyCPageSetupDialog(void*);
static void* MS_ABI CPageSetupDialog_DeletingDtor(void* p, unsigned int flags) { return OleDialogVectorDelete(p,flags,0x1b0,openmfcDestroyCPageSetupDialog); }
extern void* g_retailVft_CPageSetupDialog[104] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CPageSetupDialog__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x219410
    (void*)&CPageSetupDialog_DeletingDtor,   // 1 +0x8 CPageSetupDialog::~CPageSetupDialog() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x207930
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
    (void*)&OleDialogEmpty,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&OleDialogBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&OleDialogEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x207c40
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
    (void*)&impl__Create_CDialog__UEAAHIPEAVCWnd___Z,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CPageSetupDialog__UEAA_JXZ,   // 95 +0x2f8 0x218a70
    (void*)&impl__OnInitDialog_CDialog__UEAAHXZ,   // 96 +0x300 0x208d10
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CCommonDialog__MEAAXXZ,   // 98 +0x310 0x207b80
    (void*)&impl__OnCancel_CCommonDialog__MEAAXXZ,   // 99 +0x318 0xda30
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
    (void*)&impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z,   // 101 +0x328 0x71e0
    (void*)&impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z,   // 102 +0x330 0x71e0
};

// Retail vftable of CFindReplaceDialog: mfc140u RVA 0x3266c8, 102 slots.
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
extern "C" void impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z();
extern "C" void impl__Create_CFindReplaceDialog__UEAAHHPEB_W0KPEAVCWnd___Z();
extern "C" void impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z();
extern "C" void impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z();
extern "C" void impl__DestroyWindow_CWnd__UEAAHXZ();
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
extern "C" void impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetOccDialogInfo_CDialog__MEAAPEAU_AFX_OCC_DIALOG_INFO__XZ();
extern "C" void impl__GetRuntimeClass_CFindReplaceDialog__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetScrollBarCtrl_CWnd__UEBAPEAVCScrollBar__H_Z();
extern "C" void impl__GetSuperWndProcAddr_CWnd__MEAAPEAP6A_JPEAUHWND____I_K_J_ZXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__HtmlHelpW_CWnd__UEAAX_KI_Z();
extern "C" void impl__IsFrameWnd_CWnd__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z();
extern "C" void impl__OnCancel_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCommand_CWnd__MEAAH_K_J_Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z();
extern "C" void impl__OnFinalRelease_CWnd__UEAAXXZ();
extern "C" void impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z();
extern "C" void impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z();
extern "C" void impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z();
extern "C" void impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z();
extern "C" void impl__OnInitDialog_CDialog__UEAAHXZ();
extern "C" void impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z();
extern "C" void impl__OnOK_CCommonDialog__MEAAXXZ();
extern "C" void impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z();
extern "C" void impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z();
extern "C" void impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z();
extern "C" void impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z();
extern "C" void impl__PostNcDestroy_CFindReplaceDialog__MEAAXXZ();
extern "C" void impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z();
extern "C" void impl__PreInitDialog_CDialog__MEAAXXZ();
extern "C" void impl__PreSubclassWindow_CWnd__UEAAXXZ();
extern "C" void impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z();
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
extern "C" void MS_ABI openmfcDestroyCFindReplaceDialog(void*);
static void* MS_ABI CFindReplaceDialog_DeletingDtor(void* p, unsigned int flags) { openmfcDestroyCFindReplaceDialog(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_CFindReplaceDialog[103] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CFindReplaceDialog__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x20f5a0
    (void*)&CFindReplaceDialog_DeletingDtor,   // 1 +0x8 CFindReplaceDialog::~CFindReplaceDialog() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x207d80
    (void*)&impl__OnFinalRelease_CWnd__UEAAXXZ,   // 6 +0x30 0x28bac0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x207930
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
    (void*)&OleDialogEmpty,   // 66 +0x210 inline RVA 0x27d0 void CWnd::DoDataExchange(CDataExchange *)
    (void*)&OleDialogBeginModal,   // 67 +0x218 inline RVA 0x3780 void CWnd::BeginModalState()
    (void*)&OleDialogEndModal,   // 68 +0x220 inline RVA 0x3790 void CWnd::EndModalState()
    (void*)&impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z,   // 69 +0x228 0x207c40
    (void*)&impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z,   // 70 +0x230 0x2a92a0
    (void*)&impl__WindowProc_CWnd__MEAA_JI_K_J_Z,   // 71 +0x238 0x28d140
    (void*)&impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z,   // 72 +0x240 0x28d1b0
    (void*)&impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z,   // 73 +0x248 0x28bb80
    (void*)&impl__PostNcDestroy_CFindReplaceDialog__MEAAXXZ,   // 74 +0x250 0x20f410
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
    (void*)&impl__Create_CDialog__UEAAHIPEAVCWnd___Z,   // 91 +0x2d8 inline RVA 0x27f00 BOOL CDialog::Create(UINT, CWnd *)
    (void*)&impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z,   // 92 +0x2e0 0x208070
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z,   // 93 +0x2e8 0x208140
    (void*)&impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z,   // 94 +0x2f0 0x208230
    (void*)&impl__DoModal_CDialog__UEAA_JXZ,   // 95 +0x2f8 0x2088b0
    (void*)&impl__OnInitDialog_CDialog__UEAAHXZ,   // 96 +0x300 0x208d10
    (void*)&impl__OnSetFont_CDialog__UEAAXPEAVCFont___Z,   // 97 +0x308 0x27d0
    (void*)&impl__OnOK_CCommonDialog__MEAAXXZ,   // 98 +0x310 0x207b80
    (void*)&impl__OnCancel_CCommonDialog__MEAAXXZ,   // 99 +0x318 0xda30
    (void*)&impl__PreInitDialog_CDialog__MEAAXXZ,   // 100 +0x320 0x27d0
    (void*)&impl__Create_CFindReplaceDialog__UEAAHHPEB_W0KPEAVCWnd___Z,   // 101 +0x328 0x20f430
};

// Retail vftable of CTaskDialog: mfc140u RVA 0x313108, 19 slots.
extern "C" void impl__GetCommonButtonCount_CTaskDialog__MEBAHXZ();
extern "C" void impl__GetCommonButtonFlag_CTaskDialog__MEBAHH_Z();
extern "C" void impl__GetCommonButtonId_CTaskDialog__MEBAHH_Z();
extern "C" void impl__GetRuntimeClass_CTaskDialog__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnCommandControlClick_CTaskDialog__MEAAJH_Z();
extern "C" void impl__OnCreate_CTaskDialog__MEAAJXZ();
extern "C" void impl__OnDestroy_CTaskDialog__MEAAJXZ();
extern "C" void impl__OnExpandButtonClick_CTaskDialog__MEAAJH_Z();
extern "C" void impl__OnHelp_CTaskDialog__MEAAJXZ();
extern "C" void impl__OnHyperlinkClick_CTaskDialog__MEAAJAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnInit_CTaskDialog__MEAAJXZ();
extern "C" void impl__OnNavigatePage_CTaskDialog__MEAAJXZ();
extern "C" void impl__OnRadioButtonClick_CTaskDialog__MEAAJH_Z();
extern "C" void impl__OnTimer_CTaskDialog__MEAAJJ_Z();
extern "C" void impl__OnVerificationCheckboxClick_CTaskDialog__MEAAJH_Z();
extern "C" void MS_ABI impl___1CTaskDialog__UEAA_XZ(void*);
static void* MS_ABI CTaskDialog_DeletingDtor(void* p, unsigned int flags) { impl___1CTaskDialog__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_CTaskDialog[20] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_CTaskDialog__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x140e10
    (void*)&CTaskDialog_DeletingDtor,   // 1 +0x8 CTaskDialog::~CTaskDialog() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCreate_CTaskDialog__MEAAJXZ,   // 5 +0x28 0x71e0
    (void*)&impl__OnInit_CTaskDialog__MEAAJXZ,   // 6 +0x30 0x71e0
    (void*)&impl__OnDestroy_CTaskDialog__MEAAJXZ,   // 7 +0x38 0x71e0
    (void*)&impl__OnCommandControlClick_CTaskDialog__MEAAJH_Z,   // 8 +0x40 0x71e0
    (void*)&impl__OnRadioButtonClick_CTaskDialog__MEAAJH_Z,   // 9 +0x48 0x71e0
    (void*)&impl__OnVerificationCheckboxClick_CTaskDialog__MEAAJH_Z,   // 10 +0x50 0x71e0
    (void*)&impl__OnExpandButtonClick_CTaskDialog__MEAAJH_Z,   // 11 +0x58 0x71e0
    (void*)&impl__OnHyperlinkClick_CTaskDialog__MEAAJAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 12 +0x60 0x142910
    (void*)&impl__OnHelp_CTaskDialog__MEAAJXZ,   // 13 +0x68 0x3a60
    (void*)&impl__OnTimer_CTaskDialog__MEAAJJ_Z,   // 14 +0x70 0x71e0
    (void*)&impl__OnNavigatePage_CTaskDialog__MEAAJXZ,   // 15 +0x78 0x71e0
    (void*)&impl__GetCommonButtonId_CTaskDialog__MEBAHH_Z,   // 16 +0x80 0x142680
    (void*)&impl__GetCommonButtonFlag_CTaskDialog__MEBAHH_Z,   // 17 +0x88 0x1426d0
    (void*)&impl__GetCommonButtonCount_CTaskDialog__MEBAHXZ,   // 18 +0x90 0x142720
};

extern "C" unsigned long impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(void*,const void*,void**);
extern "C" unsigned long impl__InternalRelease_CCmdTarget__QEAAKXZ(void*);
static long ContainerFrameQI(BYTE* p,const void* iid,void** out) { return impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(p-0xe8,iid,out); }
static unsigned long ContainerFrameAddRef(BYTE* p) { return InterlockedIncrement(reinterpret_cast<LONG*>(p-0xe0)); }
static unsigned long ContainerFrameRelease(BYTE* p) { return impl__InternalRelease_CCmdTarget__QEAAKXZ(p-0xe8); }
static long ContainerQI(BYTE* p,const void* iid,void** out) { return impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(p-0xf0,iid,out); }
static unsigned long ContainerAddRef(BYTE* p) { return InterlockedIncrement(reinterpret_cast<LONG*>(p-0xe8)); }
static unsigned long ContainerRelease(BYTE* p) { return impl__InternalRelease_CCmdTarget__QEAAKXZ(p-0xf0); }

extern "C" void impl__GetWindow_XOleIPFrame_COleControlContainer__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__SetActiveObject_XOleIPFrame_COleControlContainer__UEAAJPEAUIOleInPlaceActiveObject__PEB_W_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__EnableModeless_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z();
extern void* const g_retailVft_ContainerOleIPFrame[] = {
(void*)&ContainerFrameQI,
(void*)&ContainerFrameAddRef,
(void*)&ContainerFrameRelease,
(void*)&impl__GetWindow_XOleIPFrame_COleControlContainer__UEAAJPEAPEAUHWND_____Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__SetActiveObject_XOleIPFrame_COleControlContainer__UEAAJPEAUIOleInPlaceActiveObject__PEB_W_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__EnableModeless_XOleIPFrame_COleControlContainer__UEAAJH_Z,
(void*)&impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z
};
extern "C" void impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z();
extern "C" void impl__EnumObjects_XOleContainer_COleControlContainer__UEAAJKPEAPEAUIEnumUnknown___Z();
extern "C" void impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z();
extern void* const g_retailVft_ContainerOleContainer[] = {
(void*)&ContainerQI,
(void*)&ContainerAddRef,
(void*)&ContainerRelease,
(void*)&impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z,
(void*)&impl__EnumObjects_XOleContainer_COleControlContainer__UEAAJKPEAPEAUIEnumUnknown___Z,
(void*)&impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z
};

extern "C" void impl__CDHtmlSinkHandlerQueryInterface_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEAX_Z();
extern "C" void impl__GetTypeInfoCount_CDHtmlEventSink__UEAAJPEAI_Z();
extern "C" void impl__GetTypeInfo_CDHtmlEventSink__UEAAJIKPEAPEAUITypeInfo___Z();
extern "C" void impl__GetIDsOfNames_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z();
extern "C" void impl__Invoke_CDHtmlEventSink__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z();
extern "C" void impl__GetDHtmlEventMap_CDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ();
extern "C" void impl__GetDHtmlDocument_CDHtmlDialog__UEAAJPEAPEAUIHTMLDocument2___Z();
static unsigned long DHtmlSinkRef(void*) { return 1; } // retail folded 0x3a60
static int DHtmlSinkHook(void*) { return 0; } // retail folded 0x71e0
extern void* const g_retailVft_DHtmlEventSink[10] = {
    (void*)&impl__CDHtmlSinkHandlerQueryInterface_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEAX_Z,
    (void*)&DHtmlSinkRef, (void*)&DHtmlSinkRef,
    (void*)&impl__GetTypeInfoCount_CDHtmlEventSink__UEAAJPEAI_Z,
    (void*)&impl__GetTypeInfo_CDHtmlEventSink__UEAAJIKPEAPEAUITypeInfo___Z,
    (void*)&impl__GetIDsOfNames_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z,
    (void*)&impl__Invoke_CDHtmlEventSink__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z,
    (void*)&impl__GetDHtmlEventMap_CDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ,
    (void*)&DHtmlSinkHook,
    (void*)&impl__GetDHtmlDocument_CDHtmlDialog__UEAAJPEAPEAUIHTMLDocument2___Z
};

// Retail vftable of COleClientItem: mfc140u RVA 0x32be58, 58 slots.
extern "C" void impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z();
extern "C" void impl__CanActivate_COleClientItem__MEAAHXZ();
extern "C" void impl__CheckGeneral_COleClientItem__MEAAXJ_Z();
extern "C" void impl__CommitItem_COleClientItem__UEAAXH_Z();
extern "C" void impl__ConvertTo_COleClientItem__UEAAHAEBU_GUID___Z();
extern "C" void impl__DoVerb_COleClientItem__UEAAHJPEAVCView__PEAUtagMSG___Z();
extern "C" void impl__FinishCreate_COleClientItem__MEAAHJ_Z();
extern "C" void impl__FreezeLink_COleClientItem__UEAAHXZ();
extern "C" void impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleClientItem__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetItemStorage_COleClientItem__UEAAXXZ();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetRuntimeClass_COleClientItem__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsBlank_CDocItem__UEBAHXZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__OnActivateUI_COleClientItem__UEAAXXZ();
extern "C" void impl__OnActivate_COleClientItem__UEAAXXZ();
extern "C" void impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z();
extern "C" void impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ();
extern "C" void impl__OnDeactivateUI_COleClientItem__UEAAXH_Z();
extern "C" void impl__OnDeactivate_COleClientItem__UEAAXXZ();
extern "C" void impl__OnDiscardUndoState_COleClientItem__MEAAXXZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z();
extern "C" void impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z();
extern "C" void impl__OnGetItemPosition_COleClientItem__MEAAXAEAVCRect___Z();
extern "C" void impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z();
extern "C" void impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z();
extern "C" void impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z();
extern "C" void impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z();
extern "C" void impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z();
extern "C" void impl__OnShowControlBars_COleClientItem__UEAAHPEAVCFrameWnd__H_Z();
extern "C" void impl__OnShowItem_COleClientItem__MEAAXXZ();
extern "C" void impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ();
extern "C" void impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z();
extern "C" void impl__ReportError_COleClientItem__UEBAHJ_Z();
extern "C" void impl__Serialize_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z();
extern "C" void impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1COleClientItem__UEAA_XZ(void*);
static void* MS_ABI COleClientItem_DeletingDtor(void* p, unsigned int flags) { impl___1COleClientItem__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleClientItem[59] = {
    nullptr, // MSVC complete-object locator; captured from the native C++ table.
    (void*)&impl__GetRuntimeClass_COleClientItem__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x255690
    (void*)&COleClientItem_DeletingDtor,   // 1 +0x8 COleClientItem::~COleClientItem() [vector deleting]
    (void*)&impl__Serialize_COleClientItem__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x246170
    (void*)&OleDialogEmpty,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleClientItem__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x2475b0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__IsBlank_CDocItem__UEBAHXZ,   // 22 +0xb0 0x71e0
    (void*)&impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z,   // 23 +0xb8 0x246c20
    (void*)&impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z,   // 24 +0xc0 0x244500
    (void*)&impl__DoVerb_COleClientItem__UEAAHJPEAVCView__PEAUtagMSG___Z,   // 25 +0xc8 0x26c520
    (void*)&impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z,   // 26 +0xd0 0x24a520
    (void*)&impl__ConvertTo_COleClientItem__UEAAHAEBU_GUID___Z,   // 27 +0xd8 0x24a940
    (void*)&impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z,   // 28 +0xe0 0x24aba0
    (void*)&impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z,   // 29 +0xe8 0x246540
    (void*)&impl__OnGetItemPosition_COleClientItem__MEAAXAEAVCRect___Z,   // 30 +0xf0 0x27d0
    (void*)&impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z,   // 31 +0xf8 0x248a30
    (void*)&impl__OnDiscardUndoState_COleClientItem__MEAAXXZ,   // 32 +0x100 0x27d0
    (void*)&impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ,   // 33 +0x108 0x248e50
    (void*)&impl__OnDeactivateUI_COleClientItem__UEAAXH_Z,   // 34 +0x110 0x248ab0
    (void*)&impl__OnShowItem_COleClientItem__MEAAXXZ,   // 35 +0x118 0x246590
    (void*)&impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z,   // 36 +0x120 0x246570
    (void*)&impl__CanActivate_COleClientItem__MEAAHXZ,   // 37 +0x128 0x2485e0
    (void*)&impl__OnActivate_COleClientItem__UEAAXXZ,   // 38 +0x130 0x248700
    (void*)&impl__OnActivateUI_COleClientItem__UEAAXXZ,   // 39 +0x138 0x248760
    (void*)&impl__OnDeactivate_COleClientItem__UEAAXXZ,   // 40 +0x140 0x248d70
    (void*)&impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z,   // 41 +0x148 0x248970
    (void*)&impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z,   // 42 +0x150 0x248e60
    (void*)&impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z,   // 43 +0x158 0x248f00
    (void*)&impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z,   // 44 +0x160 0x248f50
    (void*)&impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z,   // 45 +0x168 0x249010
    (void*)&impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ,   // 46 +0x170 0x71e0
    (void*)&impl__OnShowControlBars_COleClientItem__UEAAHPEAVCFrameWnd__H_Z,   // 47 +0x178 0x2488b0
    (void*)&impl__ReportError_COleClientItem__UEBAHJ_Z,   // 48 +0x180 0x26c4c0
    (void*)&impl__FreezeLink_COleClientItem__UEAAHXZ,   // 49 +0x188 0x24afb0
    (void*)&impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ,   // 50 +0x190 0x24a350
    (void*)&impl__FinishCreate_COleClientItem__MEAAHJ_Z,   // 51 +0x198 0x244ba0
    (void*)&impl__CheckGeneral_COleClientItem__MEAAXJ_Z,   // 52 +0x1a0 0x24a4c0
    (void*)&impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,   // 53 +0x1a8 0x27d0
    (void*)&impl__GetItemStorage_COleClientItem__UEAAXXZ,   // 54 +0x1b0 0x246060
    (void*)&impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z,   // 55 +0x1b8 0x246080
    (void*)&impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z,   // 56 +0x1c0 0x2460a0
    (void*)&impl__CommitItem_COleClientItem__UEAAXH_Z,   // 57 +0x1c8 0x2460c0
};

namespace openmfc { namespace ole_dialog_abi {
namespace {
struct DestructorFrame {
    void* object;
    void* const* table;
    DestructorFrame* previous;
};
thread_local DestructorFrame* activeDestructor = nullptr;
}
void DestroyWithRetailVptr(void* object, void (__cdecl* destroy)(void*)) {
    DestructorFrame frame{object,*static_cast<void* const**>(object),activeDestructor};
    struct Reset {
        DestructorFrame* previous;
        ~Reset() { activeDestructor=previous; }
    } reset{activeDestructor};
    activeDestructor=&frame;
    destroy(object);
}
bool RestoreDestructorVptr(void* object) {
    if(!activeDestructor || activeDestructor->object!=object)return false;
    *static_cast<void* const**>(object)=activeDestructor->table;
    return true;
}
void Install(void* object,void* const* table) {
    // Keep the compiler's complete-object locator so dynamic_cast within the
    // DLL can still identify objects after installing their retail slots.
    auto* native=*static_cast<void* const**>(object);
    if(native)InterlockedCompareExchangePointer(const_cast<void**>(table),native[-1],nullptr);
    *static_cast<void* const**>(object)=table+1;
    if(activeDestructor && activeDestructor->object==object)activeDestructor->table=table+1;
}
} }

// Retail vftable of COleControlSite: mfc140u RVA 0x32b308, 54 slots.
extern "C" void impl__BindDefaultProperty_COleControlSite__UEAAXJGPEB_WPEAVCWnd___Z();
extern "C" void impl__BindProperty_COleControlSite__UEAAXJPEAVCWnd___Z();
extern "C" void impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z();
extern "C" void impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_W_Z();
extern "C" void impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z();
extern "C" void impl__CreateOrLoad_COleControlSite__MEAAJAEBU_GUID__PEAVCFile__HPEA_W_Z();
extern "C" void impl__CreateOrLoad_COleControlSite__MEAAJAEBVCControlCreationInfo___Z();
extern "C" void impl__DestroyControl_COleControlSite__UEAAHXZ();
extern "C" void impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z();
extern "C" void impl__EnableDSC_COleControlSite__UEAAXXZ();
extern "C" void impl__EnableWindow_COleControlSite__UEAAHH_Z();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetDlgCtrlID_COleControlSite__UEBAHXZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExStyle_COleControlSite__UEBAKXZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleControlSite__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z();
extern "C" void impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetStyle_COleControlSite__UEBAKXZ();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__GetWindowTextW_COleControlSite__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__InvokeHelperV_COleControlSite__UEAAXJGGPEAXPEBEPEAD_Z();
extern "C" void impl__InvokeHelper_COleControlSite__UEAAXJGGPEAXPEBEZZ();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__IsWindowEnabled_COleControlSite__UEBAHXZ();
extern "C" void impl__ModifyStyleEx_COleControlSite__UEAAHKKI_Z();
extern "C" void impl__ModifyStyle_COleControlSite__UEAAHKKI_Z();
extern "C" void impl__MoveWindow_COleControlSite__UEAAXHHHH_Z();
extern "C" void impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnFinalRelease_CCmdTarget__UEAAXXZ();
extern "C" void impl__QuickActivate_COleControlSite__UEAAHXZ();
extern "C" void impl__SafeSetProperty_COleControlSite__UEAAHJGZZ();
extern "C" void impl__SetDlgCtrlID_COleControlSite__UEAAHH_Z();
extern "C" void impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z();
extern "C" void impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ();
extern "C" void impl__SetPropertyV_COleControlSite__UEAAXJGPEAD_Z();
extern "C" void impl__SetProperty_COleControlSite__UEAAXJGZZ();
extern "C" void impl__SetWindowPos_COleControlSite__UEAAHPEBVCWnd__HHHHI_Z();
extern "C" void impl__SetWindowTextW_COleControlSite__UEAAXPEB_W_Z();
extern "C" void impl__ShowWindow_COleControlSite__UEAAHH_Z();
extern "C" void MS_ABI impl___1COleControlSite__UEAA_XZ(void*);
static void* MS_ABI COleControlSite_DeletingDtor(void* p, unsigned int flags) { impl___1COleControlSite__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleControlSite[55] = {
    nullptr, // Complete-object locator, installed before the 54 retail slots.
    (void*)&impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xe290
    (void*)&COleControlSite_DeletingDtor,   // 1 +0x8 COleControlSite::~COleControlSite() [vector deleting]
    (void*)&OleDialogEmpty,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&OleDialogEmpty,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x1de460
    (void*)&impl__OnFinalRelease_CCmdTarget__UEAAXXZ,   // 6 +0x30 0x1de880
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x1de840
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleControlSite__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x2394d0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z,   // 22 +0xb0 0x239b30
    (void*)&impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_W_Z,   // 23 +0xb8 0x239a50
    (void*)&impl__DestroyControl_COleControlSite__UEAAHXZ,   // 24 +0xc0 0x23a3d0
    (void*)&impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z,   // 25 +0xc8 0x23acb0
    (void*)&impl__InvokeHelperV_COleControlSite__UEAAXJGGPEAXPEBEPEAD_Z,   // 26 +0xd0 0x23b5f0
    (void*)&impl__SetPropertyV_COleControlSite__UEAAXJGPEAD_Z,   // 27 +0xd8 0x23b6a0
    (void*)&impl__InvokeHelper_COleControlSite__UEAAXJGGPEAXPEBEZZ,   // 28 +0xe0 0x23b730
    (void*)&impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z,   // 29 +0xe8 0x23b770
    (void*)&impl__SetProperty_COleControlSite__UEAAXJGZZ,   // 30 +0xf0 0x23b7b0
    (void*)&impl__SafeSetProperty_COleControlSite__UEAAHJGZZ,   // 31 +0xf8 0x23b7e0
    (void*)&impl__GetStyle_COleControlSite__UEBAKXZ,   // 32 +0x100 0x23b820
    (void*)&impl__GetExStyle_COleControlSite__UEBAKXZ,   // 33 +0x108 0x23b910
    (void*)&impl__ModifyStyle_COleControlSite__UEAAHKKI_Z,   // 34 +0x110 0x23b980
    (void*)&impl__ModifyStyleEx_COleControlSite__UEAAHKKI_Z,   // 35 +0x118 0x23ba60
    (void*)&impl__SetWindowTextW_COleControlSite__UEAAXPEB_W_Z,   // 36 +0x120 0x23bae0
    (void*)&impl__GetWindowTextW_COleControlSite__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 37 +0x128 0x23bb60
    (void*)&impl__GetDlgCtrlID_COleControlSite__UEBAHXZ,   // 38 +0x130 0x23bba0
    (void*)&impl__SetDlgCtrlID_COleControlSite__UEAAHH_Z,   // 39 +0x138 0x23bbb0
    (void*)&impl__MoveWindow_COleControlSite__UEAAXHHHH_Z,   // 40 +0x140 0x23bbc0
    (void*)&impl__SetWindowPos_COleControlSite__UEAAHPEBVCWnd__HHHHI_Z,   // 41 +0x148 0x23bc80
    (void*)&impl__ShowWindow_COleControlSite__UEAAHH_Z,   // 42 +0x150 0x23bd80
    (void*)&impl__IsWindowEnabled_COleControlSite__UEBAHXZ,   // 43 +0x158 0x23bdf0
    (void*)&impl__EnableWindow_COleControlSite__UEAAHH_Z,   // 44 +0x160 0x23be50
    (void*)&impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z,   // 45 +0x168 0x23bf60
    (void*)&impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ,   // 46 +0x170 0x23bed0
    (void*)&impl__EnableDSC_COleControlSite__UEAAXXZ,   // 47 +0x178 0x23c000
    (void*)&impl__BindDefaultProperty_COleControlSite__UEAAXJGPEB_WPEAVCWnd___Z,   // 48 +0x180 0x23c050
    (void*)&impl__BindProperty_COleControlSite__UEAAXJPEAVCWnd___Z,   // 49 +0x188 0x23c170
    (void*)&impl__QuickActivate_COleControlSite__UEAAHXZ,   // 50 +0x190 0x23a470
    (void*)&impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z,   // 51 +0x198 0x239c90
    (void*)&impl__CreateOrLoad_COleControlSite__MEAAJAEBU_GUID__PEAVCFile__HPEA_W_Z,   // 52 +0x1a0 0x23a750
    (void*)&impl__CreateOrLoad_COleControlSite__MEAAJAEBVCControlCreationInfo___Z,   // 53 +0x1a8 0x23a740
};

extern "C" void impl__SetModifiedFlag_CDocument__UEAAXH_Z();
extern "C" void impl__IsModified_CDocument__UEBAHXZ();
extern "C" void impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ();
// Retail vftable of COleDocument: mfc140u RVA 0x32e7f0, 82 slots.
extern "C" void impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z();
extern "C" void impl__BeginReadChunks_CDocument__UEAAXXZ();
extern "C" void impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z();
extern "C" void impl__ClearChunkList_CDocument__UEAAXXZ();
extern "C" void impl__ClearPathName_CDocument__UEAAXXZ();
extern "C" void impl__DeleteContents_COleDocument__UEAAXXZ();
extern "C" void impl__DoFileSave_CDocument__UEAAHXZ();
extern "C" void impl__DoSave_COleDocument__UEAAHPEB_WH_Z();
extern "C" void impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetContainer_COleDocument__UEAAPEAUIOleItemContainer__XZ();
extern "C" void impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z();
extern "C" void impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ();
extern "C" void impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_CDocument__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMoniker_COleDocument__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z();
extern "C" void impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z();
extern "C" void impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAU__POSITION___Z();
extern "C" void impl__GetPrimarySelectedItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCView___Z();
extern "C" void impl__GetRuntimeClass_COleDocument__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ();
extern "C" void impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z();
extern "C" void impl__LoadFromStorage_COleDocument__MEAAXXZ();
extern "C" void impl__OnChangedViewList_CDocument__UEAAXXZ();
extern "C" void impl__OnCloseDocument_COleDocument__UEAAXXZ();
extern "C" void impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreatePreviewFrame_CDocument__UEAAHXZ();
extern "C" void impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z();
extern "C" void impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z();
extern "C" void impl__OnFinalRelease_CDocument__UEAAXXZ();
extern "C" void impl__OnIdle_COleDocument__UEAAXXZ();
extern "C" void impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z();
extern "C" void impl__OnNewDocument_COleDocument__UEAAHXZ();
extern "C" void impl__OnOpenDocument_COleDocument__UEAAHPEB_W_Z();
extern "C" void impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z();
extern "C" void impl__OnRichPreviewUnload_CDocument__UEAAXXZ();
extern "C" void impl__OnSaveDocument_COleDocument__UEAAHPEB_W_Z();
extern "C" void impl__OnShowViews_COleDocument__UEAAXH_Z();
extern "C" void impl__OnUnloadHandler_CDocument__UEAAXXZ();
extern "C" void impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z();
extern "C" void impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z();
extern "C" void impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z();
extern "C" void impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z();
extern "C" void impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z();
extern "C" void impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z();
extern "C" void impl__SaveModified_COleDocument__UEAAHXZ();
extern "C" void impl__SaveToStorage_COleDocument__MEAAXPEAVCObject___Z();
extern "C" void impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z();
extern "C" void impl__SetPathName_COleDocument__UEAAXPEB_WH_Z();
extern "C" void impl__SetTitle_CDocument__UEAAXPEB_W_Z();
extern "C" void impl__UpdateFrameCounts_CDocument__UEAAXXZ();
extern "C" void impl__UpdateModifiedFlag_COleDocument__UEAAXXZ();
extern "C" void MS_ABI impl___1COleDocument__UEAA_XZ(void*);
static void* MS_ABI COleDocument_DeletingDtor(void* p, unsigned int flags) { impl___1COleDocument__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleDocument[83] = {
    nullptr, // native complete-object locator
    (void*)&impl__GetRuntimeClass_COleDocument__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x247c80
    (void*)&COleDocument_DeletingDtor,   // 1 +0x8 COleDocument::~COleDocument() [vector deleting]
    (void*)&impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x254390
    (void*)&OleDialogEmpty,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x26c540
    (void*)&impl__OnFinalRelease_CDocument__UEAAXXZ,   // 6 +0x30 0x21acb0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x21a9a0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CDocument__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x21a9b0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ,   // 22 +0xb0 UNRESOLVED RVA 0x96a60 ATL::IDocument *CDocument::GetAdapter()
    (void*)&impl__SetTitle_CDocument__UEAAXPEB_W_Z,   // 23 +0xb8 0x21ad60
    (void*)&impl__SetPathName_COleDocument__UEAAXPEB_WH_Z,   // 24 +0xc0 0x254260
    (void*)&impl__ClearPathName_CDocument__UEAAXXZ,   // 25 +0xc8 0x21b100
    (void*)&impl__IsModified_CDocument__UEBAHXZ,   // 26 +0xd0 UNRESOLVED RVA 0x96780 BOOL CDocument::IsModified()
    (void*)&impl__SetModifiedFlag_CDocument__UEAAXH_Z,   // 27 +0xd8 UNRESOLVED RVA 0x96770 void CDocument::SetModifiedFlag(BOOL)
    (void*)&impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ,   // 28 +0xe0 0x21c730
    (void*)&impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAU__POSITION___Z,   // 29 +0xe8 0x21c740
    (void*)&impl__OnChangedViewList_CDocument__UEAAXXZ,   // 30 +0xf0 0x21adb0
    (void*)&impl__DeleteContents_COleDocument__UEAAXXZ,   // 31 +0xf8 0x2541a0
    (void*)&impl__OnNewDocument_COleDocument__UEAAHXZ,   // 32 +0x100 0x254a40
    (void*)&impl__OnOpenDocument_COleDocument__UEAAHPEB_W_Z,   // 33 +0x108 0x254ab0
    (void*)&impl__OnSaveDocument_COleDocument__UEAAHPEB_W_Z,   // 34 +0x110 0x254d20
    (void*)&impl__OnCloseDocument_COleDocument__UEAAXXZ,   // 35 +0x118 0x254f30
    (void*)&impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z,   // 36 +0x120 0x21b8b0
    (void*)&impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z,   // 37 +0x128 0x21bf10
    (void*)&impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z,   // 38 +0x130 0x21c010
    (void*)&OleDialogEmpty,   // 39 +0x138 UNRESOLVED RVA 0x27d0 void CDocument::OnBeforeRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 40 +0x140 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 41 +0x148 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewTextColorChanged()
    (void*)&OleDialogEmpty,   // 42 +0x150 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewBackColorChanged()
    (void*)&OleDialogEmpty,   // 43 +0x158 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewSiteChanged()
    (void*)&impl__OnRichPreviewUnload_CDocument__UEAAXXZ,   // 44 +0x160 0x21ce10
    (void*)&impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z,   // 45 +0x168 0x21c8b0
    (void*)&impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z,   // 46 +0x170 0x21cbf0
    (void*)&OleDialogEmpty,   // 47 +0x178 UNRESOLVED RVA 0x27d0 void CDocument::InitializeSearchContent()
    (void*)&impl__ClearChunkList_CDocument__UEAAXXZ,   // 48 +0x180 0x21dcf0
    (void*)&impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z,   // 49 +0x188 0x21dd50
    (void*)&impl__BeginReadChunks_CDocument__UEAAXXZ,   // 50 +0x190 0x21dde0
    (void*)&impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z,   // 51 +0x198 0x21ddf0
    (void*)&impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z,   // 52 +0x1a0 0x21de20
    (void*)&impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z,   // 53 +0x1a8 0x21de70
    (void*)&impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z,   // 54 +0x1b0 0x21c580
    (void*)&impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z,   // 55 +0x1b8 0x21af60
    (void*)&impl__SaveModified_COleDocument__UEAAHXZ,   // 56 +0x1c0 0x254700
    (void*)&impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z,   // 57 +0x1c8 0x254690
    (void*)&impl__DoSave_COleDocument__UEAAHPEB_WH_Z,   // 58 +0x1d0 0x2546d0
    (void*)&impl__DoFileSave_CDocument__UEAAHXZ,   // 59 +0x1d8 0x21b190
    (void*)&impl__UpdateFrameCounts_CDocument__UEAAXXZ,   // 60 +0x1e0 0x21ade0
    (void*)&impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ,   // 61 +0x1e8 0x71e0
    (void*)&impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ,   // 62 +0x1f0 0x71e0
    (void*)&impl__OnIdle_COleDocument__UEAAXXZ,   // 63 +0x1f8 0x2548a0
    (void*)&impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z,   // 64 +0x200 0x2552e0
    (void*)&impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z,   // 65 +0x208 0x21c9a0
    (void*)&impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z,   // 66 +0x210 0x21c9f0
    (void*)&impl__OnCreatePreviewFrame_CDocument__UEAAHXZ,   // 67 +0x218 0x21ca20
    (void*)&impl__OnUnloadHandler_CDocument__UEAAXXZ,   // 68 +0x220 0x27d0
    (void*)&impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z,   // 69 +0x228 0x27d0
    (void*)&impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z,   // 70 +0x230 0x26c6b0
    (void*)&impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ,   // 71 +0x238 0x254110
    (void*)&impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z,   // 72 +0x240 0x21c740
    (void*)&impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z,   // 73 +0x248 0x2540a0
    (void*)&impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z,   // 74 +0x250 0x2540d0
    (void*)&impl__UpdateModifiedFlag_COleDocument__UEAAXXZ,   // 75 +0x258 0x254620
    (void*)&impl__GetPrimarySelectedItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCView___Z,   // 76 +0x260 0x26c630
    (void*)&impl__OnShowViews_COleDocument__UEAAXH_Z,   // 77 +0x268 0x27d0
    (void*)&impl__GetMoniker_COleDocument__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z,   // 78 +0x270 0x2549d0
    (void*)&impl__GetContainer_COleDocument__UEAAPEAUIOleItemContainer__XZ,   // 79 +0x278 0x71e0
    (void*)&impl__LoadFromStorage_COleDocument__MEAAXXZ,   // 80 +0x280 0x255150
    (void*)&impl__SaveToStorage_COleDocument__MEAAXPEAVCObject___Z,   // 81 +0x288 0x254fb0
};

extern "C" void impl__SetModifiedFlag_CDocument__UEAAXH_Z();
extern "C" void impl__IsModified_CDocument__UEBAHXZ();
extern "C" void impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ();
// Retail vftable of COleLinkingDoc: mfc140u RVA 0x330560, 85 slots.
extern "C" void impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z();
extern "C" void impl__BeginReadChunks_CDocument__UEAAXXZ();
extern "C" void impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z();
extern "C" void impl__ClearChunkList_CDocument__UEAAXXZ();
extern "C" void impl__ClearPathName_CDocument__UEAAXXZ();
extern "C" void impl__DeleteContents_COleDocument__UEAAXXZ();
extern "C" void impl__DoFileSave_CDocument__UEAAHXZ();
extern "C" void impl__DoSave_COleDocument__UEAAHPEB_WH_Z();
extern "C" void impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z();
extern "C" void impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ();
extern "C" void impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z();
extern "C" void impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" void impl__GetContainer_COleLinkingDoc__UEAAPEAUIOleItemContainer__XZ();
extern "C" void impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ();
extern "C" void impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ();
extern "C" void impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z();
extern "C" void impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ();
extern "C" void impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z();
extern "C" void impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z();
extern "C" void impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ();
extern "C" void impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z();
extern "C" void impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z();
extern "C" void impl__GetInterfaceMap_COleLinkingDoc__MEBAPEBUAFX_INTERFACEMAP__XZ();
extern "C" void impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__GetMoniker_COleLinkingDoc__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z();
extern "C" void impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z();
extern "C" void impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAU__POSITION___Z();
extern "C" void impl__GetPrimarySelectedItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCView___Z();
extern "C" void impl__GetRuntimeClass_COleLinkingDoc__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ();
extern "C" void impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z();
extern "C" void impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ();
extern "C" void impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ();
extern "C" void impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z();
extern "C" void impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z();
extern "C" void impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z();
extern "C" void impl__LoadFromStorage_COleDocument__MEAAXXZ();
extern "C" void impl__OnChangedViewList_CDocument__UEAAXXZ();
extern "C" void impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ();
extern "C" void impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__OnCreateAggregates_CCmdTarget__UEAAHXZ();
extern "C" void impl__OnCreatePreviewFrame_CDocument__UEAAHXZ();
extern "C" void impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z();
extern "C" void impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z();
extern "C" void impl__OnFinalRelease_CDocument__UEAAXXZ();
extern "C" void impl__OnFindEmbeddedItem_COleLinkingDoc__MEAAPEAVCOleClientItem__PEB_W_Z();
extern "C" void impl__OnGetLinkedItem_COleLinkingDoc__MEAAPEAVCOleServerItem__PEB_W_Z();
extern "C" void impl__OnIdle_COleDocument__UEAAXXZ();
extern "C" void impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z();
extern "C" void impl__OnNewDocument_COleLinkingDoc__UEAAHXZ();
extern "C" void impl__OnOpenDocument_COleLinkingDoc__UEAAHPEB_W_Z();
extern "C" void impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z();
extern "C" void impl__OnRichPreviewUnload_CDocument__UEAAXXZ();
extern "C" void impl__OnSaveDocument_COleLinkingDoc__UEAAHPEB_W_Z();
extern "C" void impl__OnShowViews_COleLinkingDoc__MEAAXH_Z();
extern "C" void impl__OnUnloadHandler_CDocument__UEAAXXZ();
extern "C" void impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z();
extern "C" void impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z();
extern "C" void impl__RegisterIfServerAttached_COleLinkingDoc__MEAAHPEB_WH_Z();
extern "C" void impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z();
extern "C" void impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z();
extern "C" void impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z();
extern "C" void impl__ReportSaveLoadException_COleLinkingDoc__UEAAXPEB_WPEAVCException__HI_Z();
extern "C" void impl__SaveModified_COleDocument__UEAAHXZ();
extern "C" void impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z();
extern "C" void impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z();
extern "C" void impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z();
extern "C" void impl__SetPathName_COleDocument__UEAAXPEB_WH_Z();
extern "C" void impl__SetTitle_CDocument__UEAAXPEB_W_Z();
extern "C" void impl__UpdateFrameCounts_CDocument__UEAAXXZ();
extern "C" void impl__UpdateModifiedFlag_COleDocument__UEAAXXZ();
extern "C" void MS_ABI impl___1COleLinkingDoc__UEAA_XZ(void*);
static void* MS_ABI COleLinkingDoc_DeletingDtor(void* p, unsigned int flags) { impl___1COleLinkingDoc__UEAA_XZ(p); if ((flags & 1) && !(flags & 4)) ::operator delete(p); return p; }
extern void* g_retailVft_COleLinkingDoc[86] = {
    nullptr, // native complete-object locator
    (void*)&impl__GetRuntimeClass_COleLinkingDoc__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x247c90
    (void*)&COleLinkingDoc_DeletingDtor,   // 1 +0x8 COleLinkingDoc::~COleLinkingDoc() [vector deleting]
    (void*)&impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x254390
    (void*)&OleDialogEmpty,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z,   // 5 +0x28 0x26c540
    (void*)&impl__OnFinalRelease_CDocument__UEAAXXZ,   // 6 +0x30 0x21acb0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x21a9a0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_COleLinkingDoc__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x25e6b0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ,   // 22 +0xb0 UNRESOLVED RVA 0x96a60 ATL::IDocument *CDocument::GetAdapter()
    (void*)&impl__SetTitle_CDocument__UEAAXPEB_W_Z,   // 23 +0xb8 0x21ad60
    (void*)&impl__SetPathName_COleDocument__UEAAXPEB_WH_Z,   // 24 +0xc0 0x254260
    (void*)&impl__ClearPathName_CDocument__UEAAXXZ,   // 25 +0xc8 0x21b100
    (void*)&impl__IsModified_CDocument__UEBAHXZ,   // 26 +0xd0 UNRESOLVED RVA 0x96780 BOOL CDocument::IsModified()
    (void*)&impl__SetModifiedFlag_CDocument__UEAAXH_Z,   // 27 +0xd8 UNRESOLVED RVA 0x96770 void CDocument::SetModifiedFlag(BOOL)
    (void*)&impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ,   // 28 +0xe0 0x21c730
    (void*)&impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAU__POSITION___Z,   // 29 +0xe8 0x21c740
    (void*)&impl__OnChangedViewList_CDocument__UEAAXXZ,   // 30 +0xf0 0x21adb0
    (void*)&impl__DeleteContents_COleDocument__UEAAXXZ,   // 31 +0xf8 0x2541a0
    (void*)&impl__OnNewDocument_COleLinkingDoc__UEAAHXZ,   // 32 +0x100 0x25e150
    (void*)&impl__OnOpenDocument_COleLinkingDoc__UEAAHPEB_W_Z,   // 33 +0x108 0x25e1c0
    (void*)&impl__OnSaveDocument_COleLinkingDoc__UEAAHPEB_W_Z,   // 34 +0x110 0x25e250
    (void*)&impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ,   // 35 +0x118 0x25e2e0
    (void*)&impl__ReportSaveLoadException_COleLinkingDoc__UEAAXPEB_WPEAVCException__HI_Z,   // 36 +0x120 0x25e630
    (void*)&impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z,   // 37 +0x128 0x21bf10
    (void*)&impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z,   // 38 +0x130 0x21c010
    (void*)&OleDialogEmpty,   // 39 +0x138 UNRESOLVED RVA 0x27d0 void CDocument::OnBeforeRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 40 +0x140 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 41 +0x148 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewTextColorChanged()
    (void*)&OleDialogEmpty,   // 42 +0x150 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewBackColorChanged()
    (void*)&OleDialogEmpty,   // 43 +0x158 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewSiteChanged()
    (void*)&impl__OnRichPreviewUnload_CDocument__UEAAXXZ,   // 44 +0x160 0x21ce10
    (void*)&impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z,   // 45 +0x168 0x21c8b0
    (void*)&impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z,   // 46 +0x170 0x21cbf0
    (void*)&OleDialogEmpty,   // 47 +0x178 UNRESOLVED RVA 0x27d0 void CDocument::InitializeSearchContent()
    (void*)&impl__ClearChunkList_CDocument__UEAAXXZ,   // 48 +0x180 0x21dcf0
    (void*)&impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z,   // 49 +0x188 0x21dd50
    (void*)&impl__BeginReadChunks_CDocument__UEAAXXZ,   // 50 +0x190 0x21dde0
    (void*)&impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z,   // 51 +0x198 0x21ddf0
    (void*)&impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z,   // 52 +0x1a0 0x21de20
    (void*)&impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z,   // 53 +0x1a8 0x21de70
    (void*)&impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z,   // 54 +0x1b0 0x21c580
    (void*)&impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z,   // 55 +0x1b8 0x21af60
    (void*)&impl__SaveModified_COleDocument__UEAAHXZ,   // 56 +0x1c0 0x254700
    (void*)&impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z,   // 57 +0x1c8 0x254690
    (void*)&impl__DoSave_COleDocument__UEAAHPEB_WH_Z,   // 58 +0x1d0 0x2546d0
    (void*)&impl__DoFileSave_CDocument__UEAAHXZ,   // 59 +0x1d8 0x21b190
    (void*)&impl__UpdateFrameCounts_CDocument__UEAAXXZ,   // 60 +0x1e0 0x21ade0
    (void*)&impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ,   // 61 +0x1e8 0x71e0
    (void*)&impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ,   // 62 +0x1f0 0x71e0
    (void*)&impl__OnIdle_COleDocument__UEAAXXZ,   // 63 +0x1f8 0x2548a0
    (void*)&impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z,   // 64 +0x200 0x2552e0
    (void*)&impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z,   // 65 +0x208 0x21c9a0
    (void*)&impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z,   // 66 +0x210 0x21c9f0
    (void*)&impl__OnCreatePreviewFrame_CDocument__UEAAHXZ,   // 67 +0x218 0x21ca20
    (void*)&impl__OnUnloadHandler_CDocument__UEAAXXZ,   // 68 +0x220 0x27d0
    (void*)&impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z,   // 69 +0x228 0x27d0
    (void*)&impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z,   // 70 +0x230 0x26c6b0
    (void*)&impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ,   // 71 +0x238 0x254110
    (void*)&impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z,   // 72 +0x240 0x21c740
    (void*)&impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z,   // 73 +0x248 0x2540a0
    (void*)&impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z,   // 74 +0x250 0x2540d0
    (void*)&impl__UpdateModifiedFlag_COleDocument__UEAAXXZ,   // 75 +0x258 0x254620
    (void*)&impl__GetPrimarySelectedItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCView___Z,   // 76 +0x260 0x26c630
    (void*)&impl__OnShowViews_COleLinkingDoc__MEAAXH_Z,   // 77 +0x268 0x25e3d0
    (void*)&impl__GetMoniker_COleLinkingDoc__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z,   // 78 +0x270 0x25de80
    (void*)&impl__GetContainer_COleLinkingDoc__UEAAPEAUIOleItemContainer__XZ,   // 79 +0x278 0x25e4e0
    (void*)&impl__LoadFromStorage_COleDocument__MEAAXXZ,   // 80 +0x280 0x255150
    (void*)&impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z,   // 81 +0x288 0x25e3f0
    (void*)&impl__OnGetLinkedItem_COleLinkingDoc__MEAAPEAVCOleServerItem__PEB_W_Z,   // 82 +0x290 0x71e0
    (void*)&impl__OnFindEmbeddedItem_COleLinkingDoc__MEAAPEAVCOleClientItem__PEB_W_Z,   // 83 +0x298 0x25e500
    (void*)&impl__RegisterIfServerAttached_COleLinkingDoc__MEAAHPEB_WH_Z,   // 84 +0x2a0 0x25e440
};

extern "C" unsigned long impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(void*,const void*,void**);
// CDocument's five nested COM parts: retail constructor RVA 0x21a9c0.
extern "C" unsigned long impl__ExternalAddRef_CCmdTarget__QEAAKXZ(void*);
extern "C" unsigned long impl__ExternalRelease_CCmdTarget__QEAAKXZ(void*);
extern "C" void* impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(void*);
class OleDialogModuleScope {
    void* previous;
public:
    explicit OleDialogModuleScope(void* state):previous(impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(state)){}
    ~OleDialogModuleScope(){impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(previous);}
};
template<size_t offset> static long DocPartQI(BYTE* p,const void* iid,void** out) {
    OleDialogModuleScope scope(*reinterpret_cast<void**>(p-offset+0x38));
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(p-offset,iid,out);
}
template<size_t offset> static unsigned long DocPartAddRef(BYTE* p) { OleDialogModuleScope scope(*reinterpret_cast<void**>(p-offset+0x38)); return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(p-offset); }
template<size_t offset> static unsigned long DocPartRelease(BYTE* p) { OleDialogModuleScope scope(*reinterpret_cast<void**>(p-offset+0x38)); return impl__ExternalRelease_CCmdTarget__QEAAKXZ(p-offset); }
extern "C" void impl__Initialize_XInitializeWithStream_CDocument__UEAAJPEAUIStream__K_Z();
extern void* const g_retailVft_CDocument_XInitializeWithStream[4] = {(void*)&DocPartQI<336>,(void*)&DocPartAddRef<336>,(void*)&DocPartRelease<336>,(void*)&impl__Initialize_XInitializeWithStream_CDocument__UEAAJPEAUIStream__K_Z};
extern "C" void impl__SetWindow_XPreviewHandler_CDocument__UEAAJPEAUHWND____PEBUtagRECT___Z();
extern "C" void impl__SetRect_XPreviewHandler_CDocument__UEAAJPEBUtagRECT___Z();
extern "C" void impl__DoPreview_XPreviewHandler_CDocument__UEAAJXZ();
extern "C" void impl__Unload_XPreviewHandler_CDocument__UEAAJXZ();
extern "C" void impl__SetFocus_XPreviewHandler_CDocument__UEAAJXZ();
extern "C" void impl__QueryFocus_XPreviewHandler_CDocument__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__TranslateAcceleratorW_XPreviewHandler_CDocument__UEAAJPEAUtagMSG___Z();
extern void* const g_retailVft_CDocument_XPreviewHandler[10] = {(void*)&DocPartQI<344>,(void*)&DocPartAddRef<344>,(void*)&DocPartRelease<344>,(void*)&impl__SetWindow_XPreviewHandler_CDocument__UEAAJPEAUHWND____PEBUtagRECT___Z,(void*)&impl__SetRect_XPreviewHandler_CDocument__UEAAJPEBUtagRECT___Z,(void*)&impl__DoPreview_XPreviewHandler_CDocument__UEAAJXZ,(void*)&impl__Unload_XPreviewHandler_CDocument__UEAAJXZ,(void*)&impl__SetFocus_XPreviewHandler_CDocument__UEAAJXZ,(void*)&impl__QueryFocus_XPreviewHandler_CDocument__UEAAJPEAPEAUHWND_____Z,(void*)&impl__TranslateAcceleratorW_XPreviewHandler_CDocument__UEAAJPEAUtagMSG___Z};
extern "C" void impl__SetBackgroundColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z();
extern "C" void impl__SetFont_XPreviewHandlerVisuals_CDocument__UEAAJPEBUtagLOGFONTW___Z();
extern "C" void impl__SetTextColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z();
extern void* const g_retailVft_CDocument_XPreviewHandlerVisuals[6] = {(void*)&DocPartQI<352>,(void*)&DocPartAddRef<352>,(void*)&DocPartRelease<352>,(void*)&impl__SetBackgroundColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z,(void*)&impl__SetFont_XPreviewHandlerVisuals_CDocument__UEAAJPEBUtagLOGFONTW___Z,(void*)&impl__SetTextColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z};
extern "C" void impl__SetSite_XObjectWithSite_CDocument__UEAAJPEAUIUnknown___Z();
extern "C" void impl__GetSite_XObjectWithSite_CDocument__UEAAJAEBU_GUID__PEAPEAX_Z();
extern void* const g_retailVft_CDocument_XObjectWithSite[5] = {(void*)&DocPartQI<360>,(void*)&DocPartAddRef<360>,(void*)&DocPartRelease<360>,(void*)&impl__SetSite_XObjectWithSite_CDocument__UEAAJPEAUIUnknown___Z,(void*)&impl__GetSite_XObjectWithSite_CDocument__UEAAJAEBU_GUID__PEAPEAX_Z};
extern "C" void impl__GetWindow_XOleWindow_CDocument__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__ContextSensitiveHelp_XOleWindow_CDocument__UEAAJH_Z();
extern void* const g_retailVft_CDocument_XOleWindow[5] = {(void*)&DocPartQI<368>,(void*)&DocPartAddRef<368>,(void*)&DocPartRelease<368>,(void*)&impl__GetWindow_XOleWindow_CDocument__UEAAJPEAPEAUHWND_____Z,(void*)&impl__ContextSensitiveHelp_XOleWindow_CDocument__UEAAJH_Z};

// COleServerDoc abstract constructor installs both non-C++ interface parts.
extern "C" void impl__GetClassID_XPersistStorage_COleServerDoc__UEAAJPEAU_GUID___Z();
extern "C" void impl__IsDirty_XPersistStorage_COleServerDoc__UEAAJXZ();
extern "C" void impl__InitNew_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z();
extern "C" void impl__Load_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z();
extern "C" void impl__Save_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage__H_Z();
extern "C" void impl__SaveCompleted_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z();
extern "C" void impl__HandsOffStorage_XPersistStorage_COleServerDoc__UEAAJXZ();
extern void* const g_retailVft_CServerDoc_XPersistStorage[10] = {(void*)&DocPartQI<624>,(void*)&DocPartAddRef<624>,(void*)&DocPartRelease<624>,(void*)&impl__GetClassID_XPersistStorage_COleServerDoc__UEAAJPEAU_GUID___Z,(void*)&impl__IsDirty_XPersistStorage_COleServerDoc__UEAAJXZ,(void*)&impl__InitNew_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z,(void*)&impl__Load_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z,(void*)&impl__Save_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage__H_Z,(void*)&impl__SaveCompleted_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z,(void*)&impl__HandsOffStorage_XPersistStorage_COleServerDoc__UEAAJXZ};
extern "C" void impl__GetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__GetDataHere_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
extern "C" void impl__QueryGetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC___Z();
extern "C" void impl__GetCanonicalFormatEtc_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__0_Z();
extern "C" void impl__SetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z();
extern "C" void impl__EnumFormatEtc_XDataObject_COleServerDoc__UEAAJKPEAPEAUIEnumFORMATETC___Z();
extern "C" void impl__DAdvise_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z();
extern "C" void impl__DUnadvise_XDataObject_COleServerDoc__UEAAJK_Z();
extern "C" void impl__EnumDAdvise_XDataObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z();
extern void* const g_retailVft_CServerDoc_XDataObject[12] = {(void*)&DocPartQI<640>,(void*)&DocPartAddRef<640>,(void*)&DocPartRelease<640>,(void*)&impl__GetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,(void*)&impl__GetDataHere_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,(void*)&impl__QueryGetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC___Z,(void*)&impl__GetCanonicalFormatEtc_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__0_Z,(void*)&impl__SetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z,(void*)&impl__EnumFormatEtc_XDataObject_COleServerDoc__UEAAJKPEAPEAUIEnumFORMATETC___Z,(void*)&impl__DAdvise_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z,(void*)&impl__DUnadvise_XDataObject_COleServerDoc__UEAAJK_Z,(void*)&impl__EnumDAdvise_XDataObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z};

// CDocument is AFX_NOVTABLE in the retail header. DLL-created CDocuments still
// need its complete 70-slot release interface (layout.py CDocument --vt).
extern "C" void impl___1CDocument__UEAA_XZ(void*);
static void* CDocument_DeletingDtor(void* p,unsigned flags) {
    impl___1CDocument__UEAA_XZ(p);if((flags&1) && !(flags&4))::operator delete(p);return p;
}
extern "C" void impl__GetRuntimeClass_CDocument__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z();
extern "C" void impl__SetPathName_CDocument__UEAAXPEB_WH_Z();
extern "C" void impl__DeleteContents_CDocument__UEAAXXZ();
extern "C" void impl__OnNewDocument_CDocument__UEAAHXZ();
extern "C" void impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z();
extern "C" void impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z();
extern "C" void impl__OnCloseDocument_CDocument__UEAAXXZ();
extern "C" void impl__SaveModified_CDocument__UEAAHXZ();
extern "C" void impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z();
extern "C" void impl__DoSave_CDocument__UEAAHPEB_WH_Z();
extern "C" void impl__OnIdle_CDocument__UEAAXXZ();
extern "C" void impl__OnLoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z();
extern void* g_retailVft_CDocument[71] = {
    nullptr, // native complete-object locator
    (void*)&impl__GetRuntimeClass_CDocument__UEBAPEAUCRuntimeClass__XZ, // 0 CDocument final overrider
    (void*)&CDocument_DeletingDtor, // 1 CDocument final overrider
    (void*)&OleDialogEmpty, // 2 CDocument final overrider
    (void*)&OleDialogEmpty,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&OleDialogEmpty,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z, // 5 CDocument final overrider
    (void*)&impl__OnFinalRelease_CDocument__UEAAXXZ,   // 6 +0x30 0x21acb0
    (void*)&impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z,   // 7 +0x38 0x3a60
    (void*)&impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z,   // 8 +0x40 0x71e0
    (void*)&impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ,   // 9 +0x48 0x71e0
    (void*)&impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ,   // 10 +0x50 0x71e0
    (void*)&impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z,   // 11 +0x58 0x1de7a0
    (void*)&impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ,   // 12 +0x60 0x21a9a0
    (void*)&impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ,   // 13 +0x68 0x1de8f0
    (void*)&impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ,   // 14 +0x70 0x1de850
    (void*)&impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ,   // 15 +0x78 0x1de8e0
    (void*)&impl__GetInterfaceMap_CDocument__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x21a9b0
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ,   // 22 +0xb0 UNRESOLVED RVA 0x96a60 ATL::IDocument *CDocument::GetAdapter()
    (void*)&impl__SetTitle_CDocument__UEAAXPEB_W_Z,   // 23 +0xb8 0x21ad60
    (void*)&impl__SetPathName_CDocument__UEAAXPEB_WH_Z, // 24 CDocument final overrider
    (void*)&impl__ClearPathName_CDocument__UEAAXXZ,   // 25 +0xc8 0x21b100
    (void*)&impl__IsModified_CDocument__UEBAHXZ,   // 26 +0xd0 UNRESOLVED RVA 0x96780 BOOL CDocument::IsModified()
    (void*)&impl__SetModifiedFlag_CDocument__UEAAXH_Z,   // 27 +0xd8 UNRESOLVED RVA 0x96770 void CDocument::SetModifiedFlag(BOOL)
    (void*)&impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ,   // 28 +0xe0 0x21c730
    (void*)&impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAU__POSITION___Z,   // 29 +0xe8 0x21c740
    (void*)&impl__OnChangedViewList_CDocument__UEAAXXZ,   // 30 +0xf0 0x21adb0
    (void*)&impl__DeleteContents_CDocument__UEAAXXZ, // 31 CDocument final overrider
    (void*)&impl__OnNewDocument_CDocument__UEAAHXZ, // 32 CDocument final overrider
    (void*)&impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z, // 33 CDocument final overrider
    (void*)&impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z, // 34 CDocument final overrider
    (void*)&impl__OnCloseDocument_CDocument__UEAAXXZ, // 35 CDocument final overrider
    (void*)&impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z,   // 36 +0x120 0x21b8b0
    (void*)&impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z,   // 37 +0x128 0x21bf10
    (void*)&impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z,   // 38 +0x130 0x21c010
    (void*)&OleDialogEmpty,   // 39 +0x138 UNRESOLVED RVA 0x27d0 void CDocument::OnBeforeRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 40 +0x140 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewFontChanged()
    (void*)&OleDialogEmpty,   // 41 +0x148 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewTextColorChanged()
    (void*)&OleDialogEmpty,   // 42 +0x150 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewBackColorChanged()
    (void*)&OleDialogEmpty,   // 43 +0x158 UNRESOLVED RVA 0x27d0 void CDocument::OnRichPreviewSiteChanged()
    (void*)&impl__OnRichPreviewUnload_CDocument__UEAAXXZ,   // 44 +0x160 0x21ce10
    (void*)&impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z,   // 45 +0x168 0x21c8b0
    (void*)&impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z,   // 46 +0x170 0x21cbf0
    (void*)&OleDialogEmpty,   // 47 +0x178 UNRESOLVED RVA 0x27d0 void CDocument::InitializeSearchContent()
    (void*)&impl__ClearChunkList_CDocument__UEAAXXZ,   // 48 +0x180 0x21dcf0
    (void*)&impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z,   // 49 +0x188 0x21dd50
    (void*)&impl__BeginReadChunks_CDocument__UEAAXXZ,   // 50 +0x190 0x21dde0
    (void*)&impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z,   // 51 +0x198 0x21ddf0
    (void*)&impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z,   // 52 +0x1a0 0x21de20
    (void*)&impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z,   // 53 +0x1a8 0x21de70
    (void*)&impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z,   // 54 +0x1b0 0x21c580
    (void*)&impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z,   // 55 +0x1b8 0x21af60
    (void*)&impl__SaveModified_CDocument__UEAAHXZ, // 56 CDocument final overrider
    (void*)&impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z, // 57 CDocument final overrider
    (void*)&impl__DoSave_CDocument__UEAAHPEB_WH_Z, // 58 CDocument final overrider
    (void*)&impl__DoFileSave_CDocument__UEAAHXZ,   // 59 +0x1d8 0x21b190
    (void*)&impl__UpdateFrameCounts_CDocument__UEAAXXZ,   // 60 +0x1e0 0x21ade0
    (void*)&impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ,   // 61 +0x1e8 0x71e0
    (void*)&impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ,   // 62 +0x1f0 0x71e0
    (void*)&impl__OnIdle_CDocument__UEAAXXZ, // 63 CDocument final overrider
    (void*)&impl__OnLoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z, // 64 CDocument final overrider
    (void*)&impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z,   // 65 +0x208 0x21c9a0
    (void*)&impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z,   // 66 +0x210 0x21c9f0
    (void*)&impl__OnCreatePreviewFrame_CDocument__UEAAHXZ,   // 67 +0x218 0x21ca20
    (void*)&impl__OnUnloadHandler_CDocument__UEAAXXZ,   // 68 +0x220 0x27d0
    (void*)&impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z,   // 69 +0x228 0x27d0
};


extern "C" unsigned long impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(void*,const void*,void**);
extern "C" unsigned long impl__ExternalAddRef_CCmdTarget__QEAAKXZ(void*);
extern "C" unsigned long impl__ExternalRelease_CCmdTarget__QEAAKXZ(void*);
template<size_t offset> static long SitePartQI(BYTE* p,const GUID* iid,void** out) {
    auto* owner=p-offset; OleDialogModuleScope scope(*reinterpret_cast<void**>(owner+0x38));
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(owner,iid,out);
}
template<size_t offset> static unsigned long SitePartAddRef(BYTE* p) {
    auto* owner=p-offset; OleDialogModuleScope scope(*reinterpret_cast<void**>(owner+0x38));
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(owner);
}
template<size_t offset> static unsigned long SitePartRelease(BYTE* p) {
    auto* owner=p-offset; OleDialogModuleScope scope(*reinterpret_cast<void**>(owner+0x38));
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(owner);
}
static unsigned long SiteSinkAddRef(void*){return 1;} // retail 0x3a60
static unsigned long SiteSinkRelease(void*){return 0;} // retail 0x71e0
static long SitePropertyNotifySinkQI(BYTE* p,const GUID* iid,void** out) {
 static const GUID id={0x9bfbbc02,0xeff1,0x101a,{0x84,0xed,0x0,0xaa,0x0,0x34,0x1d,0x7}};
 if(!IsEqualGUID(*iid,IID_IUnknown) && !IsEqualGUID(*iid,id))return E_NOINTERFACE;
 *out=p; reinterpret_cast<unsigned long(__cdecl*)(void*)>((*reinterpret_cast<void***>(p))[1])(p);return 0;
}
static long SiteEventSinkQI(BYTE* p,const GUID* iid,void** out) {
 static const GUID id={0x20400,0x0,0x0,{0xc0,0x0,0x0,0x0,0x0,0x0,0x0,0x46}};
 if(!IsEqualGUID(*iid,IID_IUnknown) && !IsEqualGUID(*iid,id) && !IsEqualGUID(*iid,*reinterpret_cast<const GUID*>(p-0xf4)))return E_NOINTERFACE;
 *out=p; reinterpret_cast<unsigned long(__cdecl*)(void*)>((*reinterpret_cast<void***>(p))[1])(p);return 0;
}
static long SiteNotifyDBEventsQI(BYTE* p,const GUID* iid,void** out) {
 static const GUID id={0xdb526cc0,0xd188,0x11cd,{0xad,0x48,0x0,0xaa,0x0,0x3c,0x9c,0xb6}};
 if(!IsEqualGUID(*iid,IID_IUnknown) && !IsEqualGUID(*iid,id))return E_NOINTERFACE;
 *out=p; reinterpret_cast<unsigned long(__cdecl*)(void*)>((*reinterpret_cast<void***>(p))[1])(p);return 0;
}
static long SiteRowsetNotifyQI(BYTE* p,const GUID* iid,void** out) {
 static const GUID id={0xc733a83,0x2a1c,0x11ce,{0xad,0xe5,0x0,0xaa,0x0,0x44,0x77,0x3d}};
 if(!IsEqualGUID(*iid,IID_IUnknown) && !IsEqualGUID(*iid,id))return E_NOINTERFACE;
 *out=p; reinterpret_cast<unsigned long(__cdecl*)(void*)>((*reinterpret_cast<void***>(p))[1])(p);return 0;
}

extern "C" void impl__AboutToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z();
extern "C" void impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__Cancelled_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__ContextSensitiveHelp_XOleIPSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__DeactivateAndUndo_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__DidEvent_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__FailedToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__GetCapture_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__GetContainer_XOleClientSite_COleControlSite__UEAAJPEAPEAUIOleContainer___Z();
extern "C" void impl__GetCursor_XBoundObjectSite_COleControlSite__UEAAJJPEAPEAUICursor__PEAPEAX_Z();
extern "C" void impl__GetDC_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__KPEAPEAUHDC_____Z();
extern "C" void impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z();
extern "C" void impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z();
extern "C" void impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z();
extern "C" void impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z();
extern "C" void impl__GetWindowContext_XOleIPSite_COleControlSite__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z();
extern "C" void impl__GetWindow_XOleIPSite_COleControlSite__UEAAJPEAPEAUHWND_____Z();
extern "C" void impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z();
extern "C" void impl__InvalidateRgn_XOleIPSite_COleControlSite__UEAAJPEAUHRGN____H_Z();
extern "C" void impl__Invoke_XAmbientProps_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z();
extern "C" void impl__Invoke_XEventSink_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z();
extern "C" void impl__OKToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__OnChanged_XPropertyNotifySink_COleControlSite__UEAAJJ_Z();
extern "C" void impl__OnControlInfoChanged_XOleControlSite_COleControlSite__UEAAJXZ();
extern "C" void impl__OnFieldChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___K1QEA_KKKH_Z();
extern "C" void impl__OnFocus_XOleControlSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__OnInPlaceActivateEx_XOleIPSite_COleControlSite__UEAAJPEAHK_Z();
extern "C" void impl__OnInPlaceDeactivateEx_XOleIPSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__OnPosRectChange_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT___Z();
extern "C" void impl__OnRequestEdit_XPropertyNotifySink_COleControlSite__UEAAJJ_Z();
extern "C" void impl__OnRowChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___KQEB_KKKH_Z();
extern "C" void impl__OnRowsetChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset__KKH_Z();
extern "C" void impl__OnShowWindow_XOleClientSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__OnUIActivate_XOleIPSite_COleControlSite__UEAAJXZ();
extern "C" void impl__OnUIDeactivate_XOleIPSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__ReleaseDC_XOleIPSite_COleControlSite__UEAAJPEAUHDC_____Z();
extern "C" void impl__Scroll_XOleIPSite_COleControlSite__UEAAJUtagSIZE___Z();
extern "C" void impl__SetCapture_XOleIPSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__SetFocus_XOleIPSite_COleControlSite__UEAAJH_Z();
extern "C" void impl__ShowObject_XOleClientSite_COleControlSite__UEAAJXZ();
extern "C" void impl__SyncAfter_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__SyncBefore_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z();
extern "C" void impl__TransformCoords_XOleControlSite_COleControlSite__UEAAJPEAU_POINTL__PEAUtagPOINTF__K_Z();
extern void* const g_retailVft_SiteOleClientSite[] = {
 (void*)&SitePartQI<312>, // 0 0x23c2d0
 (void*)&SitePartAddRef<312>, // 1 0x23c2b0
 (void*)&SitePartRelease<312>, // 2 0x23c2c0
 (void*)&impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z, // 3 0xf4d0
 (void*)&impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z, // 4 0xf4d0
 (void*)&impl__GetContainer_XOleClientSite_COleControlSite__UEAAJPEAPEAUIOleContainer___Z, // 5 0x23c2e0
 (void*)&impl__ShowObject_XOleClientSite_COleControlSite__UEAAJXZ, // 6 0x23c300
 (void*)&impl__OnShowWindow_XOleClientSite_COleControlSite__UEAAJH_Z, // 7 0x71e0
 (void*)&impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z, // 8 0xf4d0
};
extern void* const g_retailVft_SiteOleIPSite[] = {
 (void*)&SitePartQI<320>, // 0 0x23c360
 (void*)&SitePartAddRef<320>, // 1 0x23c340
 (void*)&SitePartRelease<320>, // 2 0x23c350
 (void*)&impl__GetWindow_XOleIPSite_COleControlSite__UEAAJPEAPEAUHWND_____Z, // 3 0x23c370
 (void*)&impl__ContextSensitiveHelp_XOleIPSite_COleControlSite__UEAAJH_Z, // 4 0xf4d0
 (void*)&impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 5 0x71e0
 (void*)&impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 6 0x71e0
 (void*)&impl__OnUIActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 7 0x23c3a0
 (void*)&impl__GetWindowContext_XOleIPSite_COleControlSite__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z, // 8 0x23c3e0
 (void*)&impl__Scroll_XOleIPSite_COleControlSite__UEAAJUtagSIZE___Z, // 9 0x3a60
 (void*)&impl__OnUIDeactivate_XOleIPSite_COleControlSite__UEAAJH_Z, // 10 0x23c4b0
 (void*)&impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ, // 11 0x23c4e0
 (void*)&impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 12 0x71e0
 (void*)&impl__DeactivateAndUndo_XOleIPSite_COleControlSite__UEAAJXZ, // 13 0x23c560
 (void*)&impl__OnPosRectChange_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT___Z, // 14 0x23c590
 (void*)&impl__OnInPlaceActivateEx_XOleIPSite_COleControlSite__UEAAJPEAHK_Z, // 15 0x23c640
 (void*)&impl__OnInPlaceDeactivateEx_XOleIPSite_COleControlSite__UEAAJH_Z, // 16 0x129d90
 (void*)&impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 17 0x23c6e0
 (void*)&impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ, // 18 0x23c6e0
 (void*)&impl__GetCapture_XOleIPSite_COleControlSite__UEAAJXZ, // 19 0x23c750
 (void*)&impl__SetCapture_XOleIPSite_COleControlSite__UEAAJH_Z, // 20 0x23cb30
 (void*)&impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z, // 21 0x23c710
 (void*)&impl__SetFocus_XOleIPSite_COleControlSite__UEAAJH_Z, // 22 0x23cbb0
 (void*)&impl__GetDC_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__KPEAPEAUHDC_____Z, // 23 0x23c7a0
 (void*)&impl__ReleaseDC_XOleIPSite_COleControlSite__UEAAJPEAUHDC_____Z, // 24 0x23cad0
 (void*)&impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z, // 25 0x23c8f0
 (void*)&impl__InvalidateRgn_XOleIPSite_COleControlSite__UEAAJPEAUHRGN____H_Z, // 26 0x23c9c0
 (void*)&impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z, // 27 0x23c710
 (void*)&impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z, // 28 0x23c710
 (void*)&impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z, // 29 0x23c710
};
extern void* const g_retailVft_SiteOleControlSite[] = {
 (void*)&SitePartQI<328>, // 0 0x23cc40
 (void*)&SitePartAddRef<328>, // 1 0x23cc20
 (void*)&SitePartRelease<328>, // 2 0x23cc30
 (void*)&impl__OnControlInfoChanged_XOleControlSite_COleControlSite__UEAAJXZ, // 3 0x23cc50
 (void*)&impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z, // 4 0xf4d0
 (void*)&impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z, // 5 0xf4d0
 (void*)&impl__TransformCoords_XOleControlSite_COleControlSite__UEAAJPEAU_POINTL__PEAUtagPOINTF__K_Z, // 6 0x23cc70
 (void*)&impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z, // 7 0xf4d0
 (void*)&impl__OnFocus_XOleControlSite_COleControlSite__UEAAJH_Z, // 8 0x71e0
 (void*)&impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z, // 9 0xf4d0
};
extern void* const g_retailVft_SiteAmbientProps[] = {
 (void*)&SitePartQI<336>, // 0 0x23cdd0
 (void*)&SitePartAddRef<336>, // 1 0x23cdb0
 (void*)&SitePartRelease<336>, // 2 0x23cdc0
 (void*)&impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 3 0xf4d0
 (void*)&impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 4 0xf4d0
 (void*)&impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 5 0xf4d0
 (void*)&impl__Invoke_XAmbientProps_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z, // 6 0x23cde0
};
extern void* const g_retailVft_SitePropertyNotifySink[] = {
 (void*)&SitePropertyNotifySinkQI, // 0 0x23ce60
 (void*)&SiteSinkAddRef, // 1 0x3a60
 (void*)&SiteSinkRelease, // 2 0x71e0
 (void*)&impl__OnChanged_XPropertyNotifySink_COleControlSite__UEAAJJ_Z, // 3 0x23cee0
 (void*)&impl__OnRequestEdit_XPropertyNotifySink_COleControlSite__UEAAJJ_Z, // 4 0x23d0c0
};
extern void* const g_retailVft_SiteEventSink[] = {
 (void*)&SiteEventSinkQI, // 0 0x23d160
 (void*)&SiteSinkAddRef, // 1 0x3a60
 (void*)&SiteSinkRelease, // 2 0x71e0
 (void*)&impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 3 0xf4d0
 (void*)&impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 4 0xf4d0
 (void*)&impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z, // 5 0xf4d0
 (void*)&impl__Invoke_XEventSink_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z, // 6 0x23d1f0
};
extern void* const g_retailVft_SiteBoundObjectSite[] = {
 (void*)&SitePartQI<360>, // 0 0x21d940
 (void*)&SitePartAddRef<360>, // 1 0x21d8a0
 (void*)&SitePartRelease<360>, // 2 0x21d8e0
 (void*)&impl__GetCursor_XBoundObjectSite_COleControlSite__UEAAJJPEAPEAUICursor__PEAPEAX_Z, // 3 0x240330
};
extern void* const g_retailVft_SiteNotifyDBEvents[] = {
 (void*)&SiteNotifyDBEventsQI, // 0 0x240390
 (void*)&SiteSinkAddRef, // 1 0x3a60
 (void*)&SiteSinkRelease, // 2 0x71e0
 (void*)&impl__OKToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 3 0x240410
 (void*)&impl__Cancelled_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 4 0x2404c0
 (void*)&impl__SyncBefore_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 5 0x240530
 (void*)&impl__AboutToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 6 0x2405c0
 (void*)&impl__FailedToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 7 0x240630
 (void*)&impl__SyncAfter_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 8 0x2406a0
 (void*)&impl__DidEvent_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z, // 9 0x240760
};
extern void* const g_retailVft_SiteRowsetNotify[] = {
 (void*)&SiteRowsetNotifyQI, // 0 0x240940
 (void*)&SiteSinkAddRef, // 1 0x3a60
 (void*)&SiteSinkRelease, // 2 0x71e0
 (void*)&impl__OnFieldChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___K1QEA_KKKH_Z, // 3 0x2409c0
 (void*)&impl__OnRowChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___KQEB_KKKH_Z, // 4 0x240ac0
 (void*)&impl__OnRowsetChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset__KKH_Z, // 5 0x240c60
};
