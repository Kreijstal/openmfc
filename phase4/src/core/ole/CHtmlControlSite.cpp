// Browser control site. The embedded IDocHostUIHandler shares the site's
// controlling IUnknown and forwards callbacks to the owning view.
#define OPENMFC_APPCORE_IMPL
#include "detail/HtmlControlSite.h"
#include "detail/OleSiteParts.h"
#include "detail/SdkVirtual.h"
#include "detail/InterfaceMapsSupport.h"

extern "C" HRESULT MS_ABI impl__OnShowContextMenu_CHtmlView__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    CHtmlView*, DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch);
extern "C" HRESULT MS_ABI impl__OnGetHostInfo_CHtmlView__UEAAJPEAU_DOCHOSTUIINFO___Z(
    CHtmlView*, DOCHOSTUIINFO* info);
extern "C" HRESULT MS_ABI impl__OnShowUI_CHtmlView__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    CHtmlView*, DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document);
extern "C" HRESULT MS_ABI impl__OnHideUI_CHtmlView__UEAAJXZ(
    CHtmlView*);
extern "C" HRESULT MS_ABI impl__OnUpdateUI_CHtmlView__UEAAJXZ(
    CHtmlView*);
extern "C" HRESULT MS_ABI impl__OnEnableModeless_CHtmlView__UEAAJH_Z(
    CHtmlView*, BOOL enable);
extern "C" HRESULT MS_ABI impl__OnDocWindowActivate_CHtmlView__UEAAJH_Z(
    CHtmlView*, BOOL active);
extern "C" HRESULT MS_ABI impl__OnFrameWindowActivate_CHtmlView__UEAAJH_Z(
    CHtmlView*, BOOL active);
extern "C" HRESULT MS_ABI impl__OnResizeBorder_CHtmlView__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    CHtmlView*, LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame);
extern "C" HRESULT MS_ABI impl__OnTranslateAccelerator_CHtmlView__UEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    CHtmlView*, MSG* message, const GUID* group, DWORD id);
extern "C" HRESULT MS_ABI impl__OnGetOptionKeyPath_CHtmlView__UEAAJPEAPEA_WK_Z(
    CHtmlView*, LPWSTR* path, DWORD reserved);
extern "C" HRESULT MS_ABI impl__OnGetDropTarget_CHtmlView__UEAAJPEAUIDropTarget__PEAPEAU2__Z(
    CHtmlView*, IDropTarget* target, IDropTarget** result);
extern "C" HRESULT MS_ABI impl__OnGetExternal_CHtmlView__UEAAJPEAPEAUIDispatch___Z(
    CHtmlView*, IDispatch** result);
extern "C" HRESULT MS_ABI impl__OnTranslateUrl_CHtmlView__UEAAJKPEA_WPEAPEA_W_Z(
    CHtmlView*, DWORD flags, LPWSTR url, LPWSTR* result);
extern "C" HRESULT MS_ABI impl__OnFilterDataObject_CHtmlView__UEAAJPEAUIDataObject__PEAPEAU2__Z(
    CHtmlView*, IDataObject* object, IDataObject** result);

namespace {
class CHtmlControlSite;

struct ViewHost final : openmfc::detail::olecore::ControlPart<CHtmlControlSite, IDocHostUIHandler, 0x180> {
    CHtmlView* Target();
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

class CHtmlControlSite final : public COleControlSite {
public:
    using COleControlSite::COleControlSite;
    const AFX_INTERFACEMAP* GetInterfaceMap() const override {
        return &openmfc::detail::interfacemaps::g_imap_CHtmlControlSite;
    }
    ViewHost host;
};
static_assert(offsetof(CHtmlControlSite, host) == 0x180);
static_assert(sizeof(CHtmlControlSite) == 0x188);

CHtmlView* ViewHost::Target() {
    auto* container = OwnerObject()->m_pCtrlCont;
    return container ? static_cast<CHtmlView*>(container->m_pWnd) : nullptr;
}

HRESULT ViewHost::ShowContextMenu(DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x388,
        impl__OnShowContextMenu_CHtmlView__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z)(owner, id, point, command, dispatch);
}

HRESULT ViewHost::GetHostInfo(DOCHOSTUIINFO* info) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x398,
        impl__OnGetHostInfo_CHtmlView__UEAAJPEAU_DOCHOSTUIINFO___Z)(owner, info);
}

HRESULT ViewHost::ShowUI(DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3a0,
        impl__OnShowUI_CHtmlView__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z)(owner, id, active, commands, frame, document);
}

HRESULT ViewHost::HideUI() {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3a8,
        impl__OnHideUI_CHtmlView__UEAAJXZ)(owner);
}

HRESULT ViewHost::UpdateUI() {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3b0,
        impl__OnUpdateUI_CHtmlView__UEAAJXZ)(owner);
}

HRESULT ViewHost::EnableModeless(BOOL enable) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3b8,
        impl__OnEnableModeless_CHtmlView__UEAAJH_Z)(owner, enable);
}

HRESULT ViewHost::OnDocWindowActivate(BOOL active) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3c0,
        impl__OnDocWindowActivate_CHtmlView__UEAAJH_Z)(owner, active);
}

HRESULT ViewHost::OnFrameWindowActivate(BOOL active) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3c8,
        impl__OnFrameWindowActivate_CHtmlView__UEAAJH_Z)(owner, active);
}

HRESULT ViewHost::ResizeBorder(LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3d0,
        impl__OnResizeBorder_CHtmlView__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z)(owner, rect, window, frame);
}

HRESULT ViewHost::TranslateAcceleratorW(MSG* message, const GUID* group, DWORD id) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3d8,
        impl__OnTranslateAccelerator_CHtmlView__UEAAJPEAUtagMSG__PEBU_GUID__K_Z)(owner, message, group, id);
}

HRESULT ViewHost::GetOptionKeyPath(LPWSTR* path, DWORD reserved) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3e0,
        impl__OnGetOptionKeyPath_CHtmlView__UEAAJPEAPEA_WK_Z)(owner, path, reserved);
}

HRESULT ViewHost::GetDropTarget(IDropTarget* target, IDropTarget** result) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3f8,
        impl__OnGetDropTarget_CHtmlView__UEAAJPEAUIDropTarget__PEAPEAU2__Z)(owner, target, result);
}

HRESULT ViewHost::GetExternal(IDispatch** result) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x390,
        impl__OnGetExternal_CHtmlView__UEAAJPEAPEAUIDispatch___Z)(owner, result);
}

HRESULT ViewHost::TranslateUrl(DWORD flags, LPWSTR url, LPWSTR* result) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3f0,
        impl__OnTranslateUrl_CHtmlView__UEAAJKPEA_WPEAPEA_W_Z)(owner, flags, url, result);
}

HRESULT ViewHost::FilterDataObject(IDataObject* object, IDataObject** result) {
    auto* owner = Target();
    if (!owner) return E_FAIL;
    return openmfc::detail::sdk::Callback(owner, 0x3e8,
        impl__OnFilterDataObject_CHtmlView__UEAAJPEAUIDataObject__PEAPEAU2__Z)(owner, object, result);
}
} // namespace

COleControlSite* openmfc::dhtml::NewViewSite(COleControlContainer* container) {
    return new CHtmlControlSite(container);
}

// Symbol: ??0CHtmlControlSite@@QEAA@PEAVCOleControlContainer@@@Z
extern "C" void* MS_ABI impl___0CHtmlControlSite__QEAA_PEAVCOleControlContainer___Z(
    void* storage, COleControlContainer* container) {
    return ::new (storage) CHtmlControlSite(container);
}
// Symbol: ??1CHtmlControlSite@@UEAA@XZ
extern "C" void MS_ABI impl___1CHtmlControlSite__UEAA_XZ(
    void* self) {
    static_cast<CHtmlControlSite*>(self)->CHtmlControlSite::~CHtmlControlSite();
}
// Symbol: ?ShowContextMenu@XDocHostUIHandler@CHtmlControlSite@@UEAAJKPEAUtagPOINT@@PEAUIUnknown@@PEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__ShowContextMenu_XDocHostUIHandler_CHtmlControlSite__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    void* self, DWORD id, POINT* point, IUnknown* command, IDispatch* dispatch) {
    return static_cast<ViewHost*>(self)->ViewHost::ShowContextMenu(id, point, command, dispatch);
}
// Symbol: ?GetHostInfo@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAU_DOCHOSTUIINFO@@@Z
extern "C" HRESULT MS_ABI impl__GetHostInfo_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAU_DOCHOSTUIINFO___Z(
    void* self, DOCHOSTUIINFO* info) {
    return static_cast<ViewHost*>(self)->ViewHost::GetHostInfo(info);
}
// Symbol: ?ShowUI@XDocHostUIHandler@CHtmlControlSite@@UEAAJKPEAUIOleInPlaceActiveObject@@PEAUIOleCommandTarget@@PEAUIOleInPlaceFrame@@PEAUIOleInPlaceUIWindow@@@Z
extern "C" HRESULT MS_ABI impl__ShowUI_XDocHostUIHandler_CHtmlControlSite__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    void* self, DWORD id, IOleInPlaceActiveObject* active, IOleCommandTarget* commands, IOleInPlaceFrame* frame, IOleInPlaceUIWindow* document) {
    return static_cast<ViewHost*>(self)->ViewHost::ShowUI(id, active, commands, frame, document);
}
// Symbol: ?HideUI@XDocHostUIHandler@CHtmlControlSite@@UEAAJXZ
extern "C" HRESULT MS_ABI impl__HideUI_XDocHostUIHandler_CHtmlControlSite__UEAAJXZ(
    void* self) {
    return static_cast<ViewHost*>(self)->ViewHost::HideUI();
}
// Symbol: ?UpdateUI@XDocHostUIHandler@CHtmlControlSite@@UEAAJXZ
extern "C" HRESULT MS_ABI impl__UpdateUI_XDocHostUIHandler_CHtmlControlSite__UEAAJXZ(
    void* self) {
    return static_cast<ViewHost*>(self)->ViewHost::UpdateUI();
}
// Symbol: ?EnableModeless@XDocHostUIHandler@CHtmlControlSite@@UEAAJH@Z
extern "C" HRESULT MS_ABI impl__EnableModeless_XDocHostUIHandler_CHtmlControlSite__UEAAJH_Z(
    void* self, BOOL enable) {
    return static_cast<ViewHost*>(self)->ViewHost::EnableModeless(enable);
}
// Symbol: ?OnDocWindowActivate@XDocHostUIHandler@CHtmlControlSite@@UEAAJH@Z
extern "C" HRESULT MS_ABI impl__OnDocWindowActivate_XDocHostUIHandler_CHtmlControlSite__UEAAJH_Z(
    void* self, BOOL active) {
    return static_cast<ViewHost*>(self)->ViewHost::OnDocWindowActivate(active);
}
// Symbol: ?OnFrameWindowActivate@XDocHostUIHandler@CHtmlControlSite@@UEAAJH@Z
extern "C" HRESULT MS_ABI impl__OnFrameWindowActivate_XDocHostUIHandler_CHtmlControlSite__UEAAJH_Z(
    void* self, BOOL active) {
    return static_cast<ViewHost*>(self)->ViewHost::OnFrameWindowActivate(active);
}
// Symbol: ?ResizeBorder@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" HRESULT MS_ABI impl__ResizeBorder_XDocHostUIHandler_CHtmlControlSite__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    void* self, LPCRECT rect, IOleInPlaceUIWindow* window, BOOL frame) {
    return static_cast<ViewHost*>(self)->ViewHost::ResizeBorder(rect, window, frame);
}
// Symbol: ?TranslateAcceleratorW@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAUtagMSG@@PEBU_GUID@@K@Z
extern "C" HRESULT MS_ABI impl__TranslateAcceleratorW_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    void* self, MSG* message, const GUID* group, DWORD id) {
    return static_cast<ViewHost*>(self)->ViewHost::TranslateAcceleratorW(message, group, id);
}
// Symbol: ?GetOptionKeyPath@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAPEA_WK@Z
extern "C" HRESULT MS_ABI impl__GetOptionKeyPath_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAPEA_WK_Z(
    void* self, LPWSTR* path, DWORD reserved) {
    return static_cast<ViewHost*>(self)->ViewHost::GetOptionKeyPath(path, reserved);
}
// Symbol: ?GetDropTarget@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAUIDropTarget@@PEAPEAU3@@Z
extern "C" HRESULT MS_ABI impl__GetDropTarget_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAUIDropTarget__PEAPEAU3__Z(
    void* self, IDropTarget* target, IDropTarget** result) {
    return static_cast<ViewHost*>(self)->ViewHost::GetDropTarget(target, result);
}
// Symbol: ?GetExternal@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__GetExternal_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAPEAUIDispatch___Z(
    void* self, IDispatch** result) {
    return static_cast<ViewHost*>(self)->ViewHost::GetExternal(result);
}
// Symbol: ?TranslateUrl@XDocHostUIHandler@CHtmlControlSite@@UEAAJKPEA_WPEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__TranslateUrl_XDocHostUIHandler_CHtmlControlSite__UEAAJKPEA_WPEAPEA_W_Z(
    void* self, DWORD flags, LPWSTR url, LPWSTR* result) {
    return static_cast<ViewHost*>(self)->ViewHost::TranslateUrl(flags, url, result);
}
// Symbol: ?FilterDataObject@XDocHostUIHandler@CHtmlControlSite@@UEAAJPEAUIDataObject@@PEAPEAU3@@Z
extern "C" HRESULT MS_ABI impl__FilterDataObject_XDocHostUIHandler_CHtmlControlSite__UEAAJPEAUIDataObject__PEAPEAU3__Z(
    void* self, IDataObject* object, IDataObject** result) {
    return static_cast<ViewHost*>(self)->ViewHost::FilterDataObject(object, result);
}
