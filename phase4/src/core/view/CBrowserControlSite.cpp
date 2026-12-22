// Browser control site. The embedded IDocHostUIHandler shares the site's
// controlling IUnknown and forwards callbacks to the owning dialog.
#define OPENMFC_APPCORE_IMPL
#include "detail/HtmlControlSite.h"
#include "detail/OleSiteParts.h"
#include "detail/SdkVirtual.h"
#include "detail/InterfaceMapsSupport.h"

extern "C" HRESULT MS_ABI impl__ShowContextMenu_CDHtmlDialog__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    CDHtmlDialog*, DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch);
extern "C" HRESULT MS_ABI impl__GetHostInfo_CDHtmlDialog__UEAAJPEAU_DOCHOSTUIINFO___Z(
    CDHtmlDialog*, DOCHOSTUIINFO* info);
extern "C" HRESULT MS_ABI impl__ShowUI_CDHtmlDialog__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    CDHtmlDialog*, DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document);
extern "C" HRESULT MS_ABI impl__HideUI_CDHtmlDialog__UEAAJXZ(
    CDHtmlDialog*);
extern "C" HRESULT MS_ABI impl__UpdateUI_CDHtmlDialog__UEAAJXZ(
    CDHtmlDialog*);
extern "C" HRESULT MS_ABI impl__EnableModeless_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog*, BOOL enable);
extern "C" HRESULT MS_ABI impl__OnDocWindowActivate_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog*, BOOL active);
extern "C" HRESULT MS_ABI impl__OnFrameWindowActivate_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog*, BOOL active);
extern "C" HRESULT MS_ABI impl__ResizeBorder_CDHtmlDialog__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    CDHtmlDialog*, LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame);
extern "C" HRESULT MS_ABI impl__TranslateAcceleratorW_CDHtmlDialog__UEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    CDHtmlDialog*, MSG* message, const GUID* group, DWORD id);
extern "C" HRESULT MS_ABI impl__GetOptionKeyPath_CDHtmlDialog__UEAAJPEAPEA_WK_Z(
    CDHtmlDialog*, LPWSTR* path, DWORD reserved);
extern "C" HRESULT MS_ABI impl__GetDropTarget_CDHtmlDialog__UEAAJPEAUIDropTarget__PEAPEAU2__Z(
    CDHtmlDialog*, IDropTarget* target, IDropTarget** result);
extern "C" HRESULT MS_ABI impl__GetExternal_CDHtmlDialog__UEAAJPEAPEAUIDispatch___Z(
    CDHtmlDialog*, IDispatch** result);
extern "C" HRESULT MS_ABI impl__TranslateUrl_CDHtmlDialog__UEAAJKPEA_WPEAPEA_W_Z(
    CDHtmlDialog*, DWORD flags, LPWSTR url, LPWSTR* result);
extern "C" HRESULT MS_ABI impl__FilterDataObject_CDHtmlDialog__UEAAJPEAUIDataObject__PEAPEAU2__Z(
    CDHtmlDialog*, IDataObject* object, IDataObject** result);

namespace {
class CBrowserControlSite;

struct DialogHost final : openmfc::detail::olecore::ControlPart<CBrowserControlSite, IDocHostUIHandler, 0x180> {
    CDHtmlDialog* Target();
    HRESULT STDMETHODCALLTYPE ShowContextMenu(DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch) override;
    HRESULT STDMETHODCALLTYPE GetHostInfo(DOCHOSTUIINFO* info) override;
    HRESULT STDMETHODCALLTYPE ShowUI(DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document) override;
    HRESULT STDMETHODCALLTYPE HideUI() override;
    HRESULT STDMETHODCALLTYPE UpdateUI() override;
    HRESULT STDMETHODCALLTYPE EnableModeless(BOOL enable) override;
    HRESULT STDMETHODCALLTYPE OnDocWindowActivate(BOOL active) override;
    HRESULT STDMETHODCALLTYPE OnFrameWindowActivate(BOOL active) override;
    HRESULT STDMETHODCALLTYPE ResizeBorder(LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame) override;
    HRESULT STDMETHODCALLTYPE TranslateAcceleratorW(MSG* message, const GUID* group, DWORD id) override;
    HRESULT STDMETHODCALLTYPE GetOptionKeyPath(LPWSTR* path, DWORD reserved) override;
    HRESULT STDMETHODCALLTYPE GetDropTarget(IDropTarget* target, IDropTarget** result) override;
    HRESULT STDMETHODCALLTYPE GetExternal(IDispatch** result) override;
    HRESULT STDMETHODCALLTYPE TranslateUrl(DWORD flags, LPWSTR url, LPWSTR* result) override;
    HRESULT STDMETHODCALLTYPE FilterDataObject(IDataObject* object, IDataObject** result) override;
};

class CBrowserControlSite final : public COleControlSite {
public:
    CBrowserControlSite(COleControlContainer* container, CDHtmlDialog* handler)
        : COleControlSite(container), dialog(handler) {}
    IUnknown* GetInterfaceHook(const void* iid) override {
        return iid && *static_cast<const IID*>(iid) == IID_IDocHostUIHandler ? &host : nullptr;
    }
    DialogHost host;
    CDHtmlDialog* dialog;
};
static_assert(offsetof(CBrowserControlSite, host) == 0x180);
static_assert(offsetof(CBrowserControlSite, dialog) == 0x188);
static_assert(sizeof(CBrowserControlSite) == 0x190);

CDHtmlDialog* DialogHost::Target() { return OwnerObject()->dialog; }

HRESULT DialogHost::ShowContextMenu(DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x350,
        impl__ShowContextMenu_CDHtmlDialog__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z)(owner, id, point, command, dispatch);
}

HRESULT DialogHost::GetHostInfo(DOCHOSTUIINFO* info) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x358,
        impl__GetHostInfo_CDHtmlDialog__UEAAJPEAU_DOCHOSTUIINFO___Z)(owner, info);
}

HRESULT DialogHost::ShowUI(DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x360,
        impl__ShowUI_CDHtmlDialog__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z)(owner, id, active, commands, frame, document);
}

HRESULT DialogHost::HideUI() {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x368,
        impl__HideUI_CDHtmlDialog__UEAAJXZ)(owner);
}

HRESULT DialogHost::UpdateUI() {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x370,
        impl__UpdateUI_CDHtmlDialog__UEAAJXZ)(owner);
}

HRESULT DialogHost::EnableModeless(BOOL enable) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x378,
        impl__EnableModeless_CDHtmlDialog__UEAAJH_Z)(owner, enable);
}

HRESULT DialogHost::OnDocWindowActivate(BOOL active) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x380,
        impl__OnDocWindowActivate_CDHtmlDialog__UEAAJH_Z)(owner, active);
}

HRESULT DialogHost::OnFrameWindowActivate(BOOL active) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x388,
        impl__OnFrameWindowActivate_CDHtmlDialog__UEAAJH_Z)(owner, active);
}

HRESULT DialogHost::ResizeBorder(LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x390,
        impl__ResizeBorder_CDHtmlDialog__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z)(owner, rect, window, frame);
}

HRESULT DialogHost::TranslateAcceleratorW(MSG* message, const GUID* group, DWORD id) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x398,
        impl__TranslateAcceleratorW_CDHtmlDialog__UEAAJPEAUtagMSG__PEBU_GUID__K_Z)(owner, message, group, id);
}

HRESULT DialogHost::GetOptionKeyPath(LPWSTR* path, DWORD reserved) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x3a0,
        impl__GetOptionKeyPath_CDHtmlDialog__UEAAJPEAPEA_WK_Z)(owner, path, reserved);
}

HRESULT DialogHost::GetDropTarget(IDropTarget* target, IDropTarget** result) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x3a8,
        impl__GetDropTarget_CDHtmlDialog__UEAAJPEAUIDropTarget__PEAPEAU2__Z)(owner, target, result);
}

HRESULT DialogHost::GetExternal(IDispatch** result) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x3b0,
        impl__GetExternal_CDHtmlDialog__UEAAJPEAPEAUIDispatch___Z)(owner, result);
}

HRESULT DialogHost::TranslateUrl(DWORD flags, LPWSTR url, LPWSTR* result) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x3b8,
        impl__TranslateUrl_CDHtmlDialog__UEAAJKPEA_WPEAPEA_W_Z)(owner, flags, url, result);
}

HRESULT DialogHost::FilterDataObject(IDataObject* object, IDataObject** result) {
    auto* owner = Target();
    if (!owner) return E_POINTER;
    return openmfc::detail::sdk::Callback(owner, 0x3c0,
        impl__FilterDataObject_CDHtmlDialog__UEAAJPEAUIDataObject__PEAPEAU2__Z)(owner, object, result);
}
} // namespace

COleControlSite* openmfc::dhtml::NewDialogSite(COleControlContainer* container, CDHtmlDialog* dialog) {
    return new CBrowserControlSite(container, dialog);
}

// Symbol: ??0CBrowserControlSite@@QEAA@PEAVCOleControlContainer@@PEAVCDHtmlDialog@@@Z
extern "C" void* MS_ABI impl___0CBrowserControlSite__QEAA_PEAVCOleControlContainer__PEAVCDHtmlDialog___Z(
    void* storage, COleControlContainer* container, CDHtmlDialog* dialog) {
    return ::new (storage) CBrowserControlSite(container, dialog);
}
// Symbol: ?QueryInterface@CBrowserControlSite@@MEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" HRESULT MS_ABI impl__QueryInterface_CBrowserControlSite__MEAAJAEBU_GUID__PEAPEAX_Z(
    void* self, const GUID* iid, void** object) {
    return static_cast<DialogHost*>(self)->DialogHost::QueryInterface(*iid, object);
}
// Symbol: ?AddRef@CBrowserControlSite@@MEAAKXZ
extern "C" ULONG MS_ABI impl__AddRef_CBrowserControlSite__MEAAKXZ(
    void* self) {
    return static_cast<DialogHost*>(self)->DialogHost::AddRef();
}
// Symbol: ?Release@CBrowserControlSite@@MEAAKXZ
extern "C" ULONG MS_ABI impl__Release_CBrowserControlSite__MEAAKXZ(
    void* self) {
    return static_cast<DialogHost*>(self)->DialogHost::Release();
}
// Symbol: ?GetInterfaceHook@CBrowserControlSite@@MEAAPEAUIUnknown@@PEBX@Z
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_CBrowserControlSite__MEAAPEAUIUnknown__PEBX_Z(
    void* self, const void* iid) {
    return static_cast<CBrowserControlSite*>(self)->CBrowserControlSite::GetInterfaceHook(iid);
}
// Symbol: ?ShowContextMenu@CBrowserControlSite@@MEAAJKPEAUtagPOINT@@PEAUIUnknown@@PEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__ShowContextMenu_CBrowserControlSite__MEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    void* self, DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch) {
    return static_cast<DialogHost*>(self)->DialogHost::ShowContextMenu(id, point, command, dispatch);
}
// Symbol: ?GetHostInfo@CBrowserControlSite@@MEAAJPEAU_DOCHOSTUIINFO@@@Z
extern "C" HRESULT MS_ABI impl__GetHostInfo_CBrowserControlSite__MEAAJPEAU_DOCHOSTUIINFO___Z(
    void* self, DOCHOSTUIINFO* info) {
    return static_cast<DialogHost*>(self)->DialogHost::GetHostInfo(info);
}
// Symbol: ?ShowUI@CBrowserControlSite@@MEAAJKPEAUIOleInPlaceActiveObject@@PEAUIOleCommandTarget@@PEAUIOleInPlaceFrame@@PEAUIOleInPlaceUIWindow@@@Z
extern "C" HRESULT MS_ABI impl__ShowUI_CBrowserControlSite__MEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    void* self, DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document) {
    return static_cast<DialogHost*>(self)->DialogHost::ShowUI(id, active, commands, frame, document);
}
// Symbol: ?HideUI@CBrowserControlSite@@MEAAJXZ
extern "C" HRESULT MS_ABI impl__HideUI_CBrowserControlSite__MEAAJXZ(
    void* self) {
    return static_cast<DialogHost*>(self)->DialogHost::HideUI();
}
// Symbol: ?UpdateUI@CBrowserControlSite@@MEAAJXZ
extern "C" HRESULT MS_ABI impl__UpdateUI_CBrowserControlSite__MEAAJXZ(
    void* self) {
    return static_cast<DialogHost*>(self)->DialogHost::UpdateUI();
}
// Symbol: ?EnableModeless@CBrowserControlSite@@MEAAJH@Z
extern "C" HRESULT MS_ABI impl__EnableModeless_CBrowserControlSite__MEAAJH_Z(
    void* self, BOOL enable) {
    return static_cast<DialogHost*>(self)->DialogHost::EnableModeless(enable);
}
// Symbol: ?OnDocWindowActivate@CBrowserControlSite@@MEAAJH@Z
extern "C" HRESULT MS_ABI impl__OnDocWindowActivate_CBrowserControlSite__MEAAJH_Z(
    void* self, BOOL active) {
    return static_cast<DialogHost*>(self)->DialogHost::OnDocWindowActivate(active);
}
// Symbol: ?OnFrameWindowActivate@CBrowserControlSite@@MEAAJH@Z
extern "C" HRESULT MS_ABI impl__OnFrameWindowActivate_CBrowserControlSite__MEAAJH_Z(
    void* self, BOOL active) {
    return static_cast<DialogHost*>(self)->DialogHost::OnFrameWindowActivate(active);
}
// Symbol: ?ResizeBorder@CBrowserControlSite@@MEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" HRESULT MS_ABI impl__ResizeBorder_CBrowserControlSite__MEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    void* self, LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame) {
    return static_cast<DialogHost*>(self)->DialogHost::ResizeBorder(rect, window, frame);
}
// Symbol: ?TranslateAcceleratorW@CBrowserControlSite@@MEAAJPEAUtagMSG@@PEBU_GUID@@K@Z
extern "C" HRESULT MS_ABI impl__TranslateAcceleratorW_CBrowserControlSite__MEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    void* self, MSG* message, const GUID* group, DWORD id) {
    return static_cast<DialogHost*>(self)->DialogHost::TranslateAcceleratorW(message, group, id);
}
// Symbol: ?GetOptionKeyPath@CBrowserControlSite@@MEAAJPEAPEA_WK@Z
extern "C" HRESULT MS_ABI impl__GetOptionKeyPath_CBrowserControlSite__MEAAJPEAPEA_WK_Z(
    void* self, LPWSTR* path, DWORD reserved) {
    return static_cast<DialogHost*>(self)->DialogHost::GetOptionKeyPath(path, reserved);
}
// Symbol: ?GetDropTarget@CBrowserControlSite@@MEAAJPEAUIDropTarget@@PEAPEAU2@@Z
extern "C" HRESULT MS_ABI impl__GetDropTarget_CBrowserControlSite__MEAAJPEAUIDropTarget__PEAPEAU2__Z(
    void* self, IDropTarget* target, IDropTarget** result) {
    return static_cast<DialogHost*>(self)->DialogHost::GetDropTarget(target, result);
}
// Symbol: ?GetExternal@CBrowserControlSite@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__GetExternal_CBrowserControlSite__MEAAJPEAPEAUIDispatch___Z(
    void* self, IDispatch** result) {
    return static_cast<DialogHost*>(self)->DialogHost::GetExternal(result);
}
// Symbol: ?TranslateUrl@CBrowserControlSite@@MEAAJKPEA_WPEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__TranslateUrl_CBrowserControlSite__MEAAJKPEA_WPEAPEA_W_Z(
    void* self, DWORD flags, LPWSTR url, LPWSTR* result) {
    return static_cast<DialogHost*>(self)->DialogHost::TranslateUrl(flags, url, result);
}
// Symbol: ?FilterDataObject@CBrowserControlSite@@MEAAJPEAUIDataObject@@PEAPEAU2@@Z
extern "C" HRESULT MS_ABI impl__FilterDataObject_CBrowserControlSite__MEAAJPEAUIDataObject__PEAPEAU2__Z(
    void* self, IDataObject* object, IDataObject** result) {
    return static_cast<DialogHost*>(self)->DialogHost::FilterDataObject(object, result);
}
