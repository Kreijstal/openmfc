// The current event map belongs to the top-level page. Frame navigations
// leave it unchanged, and resource URLs use only their last component.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/SdkVirtual.h"

extern CRuntimeClass classCMultiPageDHtmlDialog;

class CMultiPageDHtmlDialog : public CDHtmlDialog {
public:
    using CDHtmlDialog::CDHtmlDialog;

    CRuntimeClass* GetRuntimeClass() const override { return &classCMultiPageDHtmlDialog; }
    const DHtmlEventMapEntry* GetDHtmlEventMap() override { return currentMap; }
    virtual const DHtmlEventMapEntry* GetEventMapForUrl(LPCWSTR) { return nullptr; }
    void OnNavigateComplete(IDispatch* source, LPCWSTR url) override {
        if (source != m_pBrowser) return;
        LPCWSTR key = url ? url : L"";
        if (::_wcsnicmp(key, L"res:", 4) == 0) {
            if (auto* slash = std::wcsrchr(key, L'/')) key = slash + 1;
        }
        auto getMap = openmfc::detail::sdk::Callback(this, 0x3c8,
            +[](CMultiPageDHtmlDialog* dialog, LPCWSTR page) { return dialog->GetEventMapForUrl(page); });
        currentMap = getMap(this, key);
        CDHtmlDialog::OnNavigateComplete(source, url);
    }

    const DHtmlEventMapEntry* currentMap = nullptr;
};
static_assert(offsetof(CMultiPageDHtmlDialog, currentMap) == 0x298);
static_assert(sizeof(CMultiPageDHtmlDialog) == 0x2a0);

// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@IIPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_IIPEAVCWnd___Z(
    void* storage, UINT dialog, UINT html, CWnd* parent) {
    return ::new (storage) CMultiPageDHtmlDialog(dialog, html, parent);
}
// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@PEB_W0PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_PEB_W0PEAVCWnd___Z(
    void* storage, LPCWSTR dialog, LPCWSTR html, CWnd* parent) {
    return ::new (storage) CMultiPageDHtmlDialog(dialog, html, parent);
}
// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_XZ(void* storage) {
    return ::new (storage) CMultiPageDHtmlDialog();
}
// Symbol: ??1CMultiPageDHtmlDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMultiPageDHtmlDialog__UEAA_XZ(CMultiPageDHtmlDialog* dialog) {
    dialog->CMultiPageDHtmlDialog::~CMultiPageDHtmlDialog();
}
// Symbol: ?GetDHtmlEventMap@CMultiPageDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@XZ
extern "C" const DHtmlEventMapEntry* MS_ABI impl__GetDHtmlEventMap_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ(
    CDHtmlEventSink* sink) {
    return static_cast<CMultiPageDHtmlDialog*>(sink)->currentMap;
}
// Symbol: ?GetEventMapForUrl@CMultiPageDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@PEB_W@Z
extern "C" const DHtmlEventMapEntry* MS_ABI impl__GetEventMapForUrl_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__PEB_W_Z(
    CMultiPageDHtmlDialog* dialog, LPCWSTR url) {
    return dialog->CMultiPageDHtmlDialog::GetEventMapForUrl(url);
}
// Symbol: ?OnNavigateComplete@CMultiPageDHtmlDialog@@MEAAXPEAUIDispatch@@PEB_W@Z
extern "C" void MS_ABI impl__OnNavigateComplete_CMultiPageDHtmlDialog__MEAAXPEAUIDispatch__PEB_W_Z(
    CMultiPageDHtmlDialog* dialog, IDispatch* source, LPCWSTR url) {
    dialog->CMultiPageDHtmlDialog::OnNavigateComplete(source, url);
}
