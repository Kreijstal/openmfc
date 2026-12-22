// The virtual functions that COleControl adds to CWnd, in the declaration order
// of the public afxctl.h, as the exported base implementations.
//
// Controls are reached through the vtable their client's compiler laid out from
// that header. While ~COleControl runs, and for a control built by this DLL,
// the vtable is the native one, whose order and length differ. CtlBaseFunction
// then answers for the same position. The addresses are only stored here, so
// the functions are declared without their parameters.
#include <cstddef>

extern "C" {
void impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z();
void impl__DoPropExchange_COleControl__UEAAXPEAVCPropExchange___Z();
void impl__OnResetState_COleControl__UEAAXXZ();
void impl__OnDraw_COleControl__UEAAXPEAVCDC__AEBVCRect__1_Z();
void impl__OnDrawMetafile_COleControl__UEAAXPEAVCDC__AEBVCRect___Z();
void impl__GetMessageString_COleControl__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
void impl__DisplayError_COleControl__UEAAXJPEB_W00I_Z();
void impl__OnSetClientSite_COleControl__UEAAXXZ();
void impl__OnSetExtent_COleControl__UEAAHPEAUtagSIZE___Z();
void impl__OnClose_COleControl__UEAAXK_Z();
void impl__OnSetObjectRects_COleControl__UEAAHPEBUtagRECT__0_Z();
void impl__OnEventAdvise_COleControl__UEAAXH_Z();
void impl__OnClick_COleControl__UEAAXG_Z();
void impl__OnKeyDownEvent_COleControl__UEAAXGG_Z();
void impl__OnKeyUpEvent_COleControl__UEAAXGG_Z();
void impl__OnKeyPressEvent_COleControl__UEAAXG_Z();
void impl__OnAppearanceChanged_COleControl__UEAAXXZ();
void impl__OnBackColorChanged_COleControl__UEAAXXZ();
void impl__OnBorderStyleChanged_COleControl__UEAAXXZ();
void impl__OnEnabledChanged_COleControl__UEAAXXZ();
void impl__OnTextChanged_COleControl__UEAAXXZ();
void impl__OnFontChanged_COleControl__UEAAXXZ();
void impl__OnForeColorChanged_COleControl__UEAAXXZ();
void impl__OnGetControlInfo_COleControl__UEAAXPEAUtagCONTROLINFO___Z();
void impl__OnMnemonic_COleControl__UEAAXPEAUtagMSG___Z();
void impl__OnAmbientPropertyChange_COleControl__UEAAXJ_Z();
void impl__OnFreezeEvents_COleControl__UEAAXH_Z();
void impl__OnGetInPlaceMenu_COleControl__UEAAPEAUHMENU____XZ();
void impl__OnShowToolBars_COleControl__UEAAXXZ();
void impl__OnHideToolBars_COleControl__UEAAXXZ();
void impl__OnGetColorSet_COleControl__UEAAHPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z();
void impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z();
void impl__OnGetViewRect_COleControl__UEAAHKPEAU_RECTL___Z();
void impl__OnGetViewStatus_COleControl__UEAAKXZ();
void impl__OnQueryHitPoint_COleControl__UEAAHKPEBUtagRECT__UtagPOINT__JPEAK_Z();
void impl__OnQueryHitRect_COleControl__UEAAHKPEBUtagRECT__0JPEAK_Z();
void impl__OnGetNaturalExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z();
void impl__OnRenderGlobalData_COleControl__UEAAHPEAUtagFORMATETC__PEAPEAX_Z();
void impl__OnRenderFileData_COleControl__UEAAHPEAUtagFORMATETC__PEAVCFile___Z();
void impl__OnRenderData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z();
void impl__OnSetData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z();
void impl__OnEnumVerbs_COleControl__UEAAHPEAPEAUIEnumOLEVERB___Z();
void impl__OnDoVerb_COleControl__UEAAHJPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z();
void impl__OnEdit_COleControl__UEAAHPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z();
void impl__OnProperties_COleControl__UEAAHPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z();
void impl__OnGetDisplayString_COleControl__UEAAHJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
void impl__OnMapPropertyToPage_COleControl__UEAAHJPEAU_GUID__PEAH_Z();
void impl__OnGetPredefinedStrings_COleControl__UEAAHJPEAVCStringArray__PEAVCDWordArray___Z();
void impl__OnGetPredefinedValue_COleControl__UEAAHJKPEAUtagVARIANT___Z();
void impl__IsSubclassedControl_COleControl__UEAAHXZ();
void impl__ReparentControlWindow_COleControl__UEAAXPEAUHWND____0_Z();
void impl__GetControlFlags_COleControl__UEAAKXZ();
void impl__GetActivationPolicy_COleControl__UEAAKXZ();
void impl__OnInactiveSetCursor_COleControl__UEAAHPEBUtagRECT__JJKH_Z();
void impl__OnInactiveMouseMove_COleControl__UEAAXPEBUtagRECT__JJK_Z();
void impl__OnWindowlessMessage_COleControl__UEAAHI_K_JPEA_J_Z();
void impl__GetWindowlessDropTarget_COleControl__UEAAPEAUIDropTarget__XZ();
void impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z();
void impl__ParentToClient_COleControl__UEBAIPEBUtagRECT__PEAUtagPOINT__H_Z();
void impl__ClientToParent_COleControl__UEBAXPEBUtagRECT__PEAUtagPOINT___Z();
void impl__CreateControlWindow_COleControl__MEAAHPEAUHWND____AEBVCRect__PEBUtagRECT___Z();
void impl__SetInitialDataFormats_COleControl__MEAAXXZ();
void impl__GetEventMap_COleControl__MEBAPEBUAFX_EVENTMAP__XZ();
void impl__OnReflectorDestroyed_COleControl__MEAAXXZ();
void impl__OnOpen_COleControl__MEAAJHPEAUtagMSG___Z();
void impl__CreateFrameWindow_COleControl__MEAAPEAVCControlFrameWnd__XZ();
void impl__ResizeFrameWindow_COleControl__MEAAXHH_Z();
void impl__OnFrameClose_COleControl__MEAAXXZ();
void impl__OnHide_COleControl__MEAAJXZ();
void impl__OnActivateInPlace_COleControl__MEAAJHPEAUtagMSG___Z();
void impl__AddFrameLevelUI_COleControl__MEAAXXZ();
void impl__RemoveFrameLevelUI_COleControl__MEAAXXZ();
void impl__BuildSharedMenu_COleControl__MEAAHXZ();
void impl__DestroySharedMenu_COleControl__MEAAXXZ();
void impl__GetPropPageIDs_COleControl__MEAAPEAU_GUID__AEAK_Z();
}

namespace {
using Function = void (*)();
void Unimplemented() {}

const Function functions[] = {
    &impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z,
    &impl__DoPropExchange_COleControl__UEAAXPEAVCPropExchange___Z,
    &impl__OnResetState_COleControl__UEAAXXZ,
    &impl__OnDraw_COleControl__UEAAXPEAVCDC__AEBVCRect__1_Z,
    &impl__OnDrawMetafile_COleControl__UEAAXPEAVCDC__AEBVCRect___Z,
    &Unimplemented,   // GetClassID is pure virtual
    &impl__GetMessageString_COleControl__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,
    &impl__DisplayError_COleControl__UEAAXJPEB_W00I_Z,
    &impl__OnSetClientSite_COleControl__UEAAXXZ,
    &impl__OnSetExtent_COleControl__UEAAHPEAUtagSIZE___Z,
    &impl__OnClose_COleControl__UEAAXK_Z,
    &impl__OnSetObjectRects_COleControl__UEAAHPEBUtagRECT__0_Z,
    &impl__OnEventAdvise_COleControl__UEAAXH_Z,
    &impl__OnClick_COleControl__UEAAXG_Z,
    &impl__OnKeyDownEvent_COleControl__UEAAXGG_Z,
    &impl__OnKeyUpEvent_COleControl__UEAAXGG_Z,
    &impl__OnKeyPressEvent_COleControl__UEAAXG_Z,
    &impl__OnAppearanceChanged_COleControl__UEAAXXZ,
    &impl__OnBackColorChanged_COleControl__UEAAXXZ,
    &impl__OnBorderStyleChanged_COleControl__UEAAXXZ,
    &impl__OnEnabledChanged_COleControl__UEAAXXZ,
    &impl__OnTextChanged_COleControl__UEAAXXZ,
    &impl__OnFontChanged_COleControl__UEAAXXZ,
    &impl__OnForeColorChanged_COleControl__UEAAXXZ,
    &impl__OnGetControlInfo_COleControl__UEAAXPEAUtagCONTROLINFO___Z,
    &impl__OnMnemonic_COleControl__UEAAXPEAUtagMSG___Z,
    &impl__OnAmbientPropertyChange_COleControl__UEAAXJ_Z,
    &impl__OnFreezeEvents_COleControl__UEAAXH_Z,
    &impl__OnGetInPlaceMenu_COleControl__UEAAPEAUHMENU____XZ,
    &impl__OnShowToolBars_COleControl__UEAAXXZ,
    &impl__OnHideToolBars_COleControl__UEAAXXZ,
    &impl__OnGetColorSet_COleControl__UEAAHPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z,
    &impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z,
    &impl__OnGetViewRect_COleControl__UEAAHKPEAU_RECTL___Z,
    &impl__OnGetViewStatus_COleControl__UEAAKXZ,
    &impl__OnQueryHitPoint_COleControl__UEAAHKPEBUtagRECT__UtagPOINT__JPEAK_Z,
    &impl__OnQueryHitRect_COleControl__UEAAHKPEBUtagRECT__0JPEAK_Z,
    &impl__OnGetNaturalExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z,
    &impl__OnRenderGlobalData_COleControl__UEAAHPEAUtagFORMATETC__PEAPEAX_Z,
    &impl__OnRenderFileData_COleControl__UEAAHPEAUtagFORMATETC__PEAVCFile___Z,
    &impl__OnRenderData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z,
    &impl__OnSetData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z,
    &impl__OnEnumVerbs_COleControl__UEAAHPEAPEAUIEnumOLEVERB___Z,
    &impl__OnDoVerb_COleControl__UEAAHJPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z,
    &impl__OnEdit_COleControl__UEAAHPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z,
    &impl__OnProperties_COleControl__UEAAHPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z,
    &impl__OnGetDisplayString_COleControl__UEAAHJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,
    &impl__OnMapPropertyToPage_COleControl__UEAAHJPEAU_GUID__PEAH_Z,
    &impl__OnGetPredefinedStrings_COleControl__UEAAHJPEAVCStringArray__PEAVCDWordArray___Z,
    &impl__OnGetPredefinedValue_COleControl__UEAAHJKPEAUtagVARIANT___Z,
    &impl__IsSubclassedControl_COleControl__UEAAHXZ,
    &impl__ReparentControlWindow_COleControl__UEAAXPEAUHWND____0_Z,
    &impl__GetControlFlags_COleControl__UEAAKXZ,
    &impl__GetActivationPolicy_COleControl__UEAAKXZ,
    &impl__OnInactiveSetCursor_COleControl__UEAAHPEBUtagRECT__JJKH_Z,
    &impl__OnInactiveMouseMove_COleControl__UEAAXPEBUtagRECT__JJK_Z,
    &impl__OnWindowlessMessage_COleControl__UEAAHI_K_JPEA_J_Z,
    &impl__GetWindowlessDropTarget_COleControl__UEAAPEAUIDropTarget__XZ,
    &impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z,
    &impl__ParentToClient_COleControl__UEBAIPEBUtagRECT__PEAUtagPOINT__H_Z,
    &impl__ClientToParent_COleControl__UEBAXPEBUtagRECT__PEAUtagPOINT___Z,
    &impl__CreateControlWindow_COleControl__MEAAHPEAUHWND____AEBVCRect__PEBUtagRECT___Z,
    &impl__SetInitialDataFormats_COleControl__MEAAXXZ,
    &impl__GetEventMap_COleControl__MEBAPEBUAFX_EVENTMAP__XZ,
    &impl__OnReflectorDestroyed_COleControl__MEAAXXZ,
    &impl__OnOpen_COleControl__MEAAJHPEAUtagMSG___Z,
    &impl__CreateFrameWindow_COleControl__MEAAPEAVCControlFrameWnd__XZ,
    &impl__ResizeFrameWindow_COleControl__MEAAXHH_Z,
    &impl__OnFrameClose_COleControl__MEAAXXZ,
    &impl__OnHide_COleControl__MEAAJXZ,
    &impl__OnActivateInPlace_COleControl__MEAAJHPEAUtagMSG___Z,
    &impl__AddFrameLevelUI_COleControl__MEAAXXZ,
    &impl__RemoveFrameLevelUI_COleControl__MEAAXXZ,
    &impl__BuildSharedMenu_COleControl__MEAAHXZ,
    &impl__DestroySharedMenu_COleControl__MEAAXXZ,
    &impl__GetPropPageIDs_COleControl__MEAAPEAU_GUID__AEAK_Z,
    &Unimplemented,   // GetUserTypeNameID is pure virtual
    &Unimplemented,   // GetMiscStatus is pure virtual
};
constexpr std::size_t firstSlot = 91;   // GetClientRect
static_assert(firstSlot + sizeof(functions) / sizeof(functions[0]) == 169, "afxctl.h vtable");
}

const void* CtlBaseFunction(std::size_t byteOffset) {
    const std::size_t slot = byteOffset / sizeof(void*);
    if (slot < firstSlot || slot - firstSlot >= sizeof(functions) / sizeof(functions[0])) return nullptr;
    return reinterpret_cast<const void*>(functions[slot - firstSlot]);
}
