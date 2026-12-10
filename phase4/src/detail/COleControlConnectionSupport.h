#pragma once
// The event point published by GetExtraConnectionPoints needs its native
// outer vtable. Retail COleControl ctor 0x1df74a installs table 0x323c60.
extern "C" const void* MS_ABI impl__GetCommandMap_CCmdTarget__MEBAPEBUAFX_OLECMDMAP__XZ(const CCmdTarget* pThis);
extern "C" void* MS_ABI impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z(CCmdTarget* pThis, const void* iid);
extern "C" const void* MS_ABI impl__GetConnectionMap_CCmdTarget__MEBAPEBUAFX_CONNECTIONMAP__XZ(const CCmdTarget* pThis);
extern "C" IConnectionPointContainer* MS_ABI impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ(void* pThis);
extern "C" int MS_ABI impl__GetDispatchIID_CCmdTarget__UEAAHPEAU_GUID___Z(CCmdTarget* pThis, void* pIID);
extern "C" const void* MS_ABI impl__GetDispatchMap_CCmdTarget__MEBAPEBUAFX_DISPMAP__XZ(const CCmdTarget* pThis);
extern "C" const void* MS_ABI impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ(const CCmdTarget* pThis);
extern "C" int MS_ABI impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z(CCmdTarget* pThis, void* pConnPoints);
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z(CCmdTarget* pThis, const void* iid);
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CCmdTarget__MEBAPEBUAFX_INTERFACEMAP__XZ(const void* pThis);
extern "C" int MS_ABI impl__GetMaxConnections_CConnectionPoint__UEAAHXZ(void* pThis);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CCmdTarget__MEBAPEBUAFX_MSGMAP__XZ(const void*);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ(
        const CCmdTarget* pThis);
extern "C" unsigned int MS_ABI impl__GetTypeInfoCount_CCmdTarget__UEAAIXZ(CCmdTarget* pThis);
extern "C" void* MS_ABI impl__GetTypeLibCache_CCmdTarget__UEAAPEAVCTypeLibCache__XZ(CCmdTarget* pThis);
extern "C" long MS_ABI impl__GetTypeLib_CCmdTarget__UEAAJKPEAPEAUITypeLib___Z(CCmdTarget* pThis, unsigned long lcid, void** ppTypeLib);
extern "C" int MS_ABI impl__IsInvokeAllowed_CCmdTarget__UEAAHJ_Z(CCmdTarget* pThis, long dispid);
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);
extern "C" int MS_ABI impl__OnCreateAggregates_CCmdTarget__UEAAHXZ(CCmdTarget* pThis);
extern "C" void MS_ABI impl__OnFinalRelease_CCmdTarget__UEAAXXZ(CCmdTarget* pThis);
extern "C" const GUID* MS_ABI impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ(
    void* pConnPt);
extern "C" void MS_ABI impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z(void* pConnPt, int bAdvise);
extern "C" long MS_ABI impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z(
    void* pConnPt, IUnknown* pUnkSink, void** ppInterface);
extern "C" void MS_ABI impl___1CConnectionPoint__UEAA_XZ(void*);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
namespace {
static void MS_ABI CtlConnectionNoop(void*) {}
static void* MS_ABI CtlConnectionDeletingDtor(void* p, unsigned flags) {
    impl___1CConnectionPoint__UEAA_XZ(p);
    // Retail 0x1e2b2d: flag 4 selects the no-op sized-deletion hook.
    if ((flags & 1) && !(flags & 4)) impl___3_YAXPEAX_Z(p);
    return p;
}
static void* const kCtlEventConnectionVtable[27] = {
    (void*)&impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0xe290
    (void*)&CtlConnectionDeletingDtor,   // 1 +0x8 CConnectionPoint::~CConnectionPoint() [vector deleting]
    (void*)&CtlConnectionNoop,   // 2 +0x10 RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&CtlConnectionNoop,   // 3 +0x18 RVA 0x27d0 void CObject::AssertValid() const
    (void*)&CtlConnectionNoop,   // 4 +0x20 RVA 0x27d0 void CObject::Dump(CDumpContext &) const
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
    (void*)&impl__GetInterfaceMap_CCmdTarget__MEBAPEBUAFX_INTERFACEMAP__XZ,   // 16 +0x80 0x1de870
    (void*)&impl__GetEventSinkMap_CCmdTarget__MEBAPEBUAFX_EVENTSINKMAP__XZ,   // 17 +0x88 0x1de860
    (void*)&impl__OnCreateAggregates_CCmdTarget__UEAAHXZ,   // 18 +0x90 0x3a60
    (void*)&impl__GetInterfaceHook_CCmdTarget__UEAAPEAUIUnknown__PEBX_Z,   // 19 +0x98 0x71e0
    (void*)&impl__GetExtraConnectionPoints_CCmdTarget__MEAAHPEAVCPtrArray___Z,   // 20 +0xa0 0x71e0
    (void*)&impl__GetConnectionHook_CCmdTarget__MEAAPEAUIConnectionPoint__AEBU_GUID___Z,   // 21 +0xa8 0x71e0
    (void*)&impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ,   // 22 +0xb0 0x24b540
    (void*)&impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ,   // 23 +0xb8 RVA 0x1df210 const IID &CConnectionPoint::GetIID()
    (void*)&impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z,   // 24 +0xc0 RVA 0x1df1b0 void CConnectionPoint::OnAdvise(BOOL)
    (void*)&impl__GetMaxConnections_CConnectionPoint__UEAAHXZ,   // 25 +0xc8 0x88a0
    (void*)&impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z,   // 26 +0xd0 RVA 0x1df230 HRESULT CConnectionPoint::QuerySinkInterface(LPUNKNOWN, void **)
};

}
