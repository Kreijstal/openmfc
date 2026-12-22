#define OPENMFC_APPCORE_IMPL
#include "detail/CWinAppSupport.h"
#include "detail/RecentFileList.h"
#include "detail/RibbonElementSideState.h"

#include <memory>
#include <string>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];

extern CRuntimeClass classCMFCRibbonRecentFilesList;
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup*);

namespace rs = openmfc::ribbon_side;
namespace {

constexpr std::size_t kGlobalDataInitGate = 0x000;
constexpr std::size_t kGlobalDataRibbonScale = 0x2b8;
constexpr std::size_t kGlobalDataIsRibbonScale = 0x2c0;

int ReadGlobalDataInt(std::size_t offset) {
    int value;
    std::memcpy(&value, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + offset, sizeof(value));
    return value;
}

void EnsureGlobalDataInitialized() {
    if (ReadGlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        const int initialized = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataInitGate,
                    &initialized, sizeof(initialized));
    }
}

double RibbonImageScale() {
    if (ReadGlobalDataInt(kGlobalDataIsRibbonScale) == 0) {
        return 1.0;
    }
    double scale;
    std::memcpy(&scale, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataRibbonScale,
                sizeof(scale));
    return scale;
}

struct RecentFilesGroup final : CMFCRibbonButtonsGroup {
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCRibbonRecentFilesList; }

    // The virtual functions that this class overrides.
    CSize GetRegularSize(CDC* dc) override;
    void OnAfterChangeRect(CDC* dc) override;
    void OnDraw(CDC* dc) override;
    BOOL OnMenuKey(UINT key) override;
};
static_assert(sizeof(RecentFilesGroup) == 0x670);

std::wstring MenuText(size_t index, LPCWSTR name) {
    std::wstring label = std::to_wstring(index + 1);
    label.insert(label.size() - 1, 1, L'&');
    label.push_back(L' ');
    for (; *name; ++name) {
        if (*name == L'&') label.push_back(L'&');
        label.push_back(*name);
    }
    return label;
}
} // namespace

// Symbol: ?CreateObject@CMFCRibbonRecentFilesList@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ() {
    return new (std::nothrow) RecentFilesGroup;
}

// Symbol: ?FillList@CMFCRibbonRecentFilesList@@QEAAXXZ
extern "C" void MS_ABI impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(CMFCRibbonButtonsGroup* group) {
    if (!group) return;
    OpenMfcRibbonGroupRemoveAll(group);
    const auto add = [&](std::unique_ptr<CMFCRibbonBaseElement> button) {
        impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group, button.get());
        button.release();
    };
    add(std::make_unique<CMFCRibbonLabel>(group->GetText().GetString(), FALSE));
    const auto* app = AfxGetApp();
    const auto* list = app ? app->m_pRecentFileList : nullptr;
    if (!list) return;

    std::wstring directory;
    DWORD length = ::GetCurrentDirectoryW(0, nullptr);
    if (length) {
        directory.resize(length);
        const DWORD copied = ::GetCurrentDirectoryW(length, directory.data());
        directory.resize(copied < length ? copied : 0);
        if (!directory.empty() && directory.back() != L'\\') directory += L'\\';
    }
    for (int i = 0; i < list->m_nSize; ++i) {
        CString name;
        if (!list->GetDisplayName(name, i, directory.c_str(), static_cast<int>(directory.size()), TRUE)) continue;
        auto label = MenuText(i, name.GetString());
        add(std::make_unique<CMFCRibbonButton>(kDefaultRecentFileMenuFirstId + static_cast<UINT>(i), label.c_str()));
    }
}

// The list is 300 pixels wide, scaled like the ribbon images, and as high as its entries.
// Symbol: ?GetRegularSize@CMFCRibbonRecentFilesList@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonRecentFilesList__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonButtonsGroup* list, CSize* result, CDC* dc) {
    if (!result) return nullptr;
    *result = CSize(0, 0);
    if (!list) return result;
    int height = 4;
    for (auto* child : rs::Items(list)) height += rs::MeasureElement(child, dc).cy + 8;
    EnsureGlobalDataInitialized();
    const double width = RibbonImageScale() * 300.0;
    *result = CSize(width > 0 && width < INT_MAX ? static_cast<int>(width) : 300, height);
    return result;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonRecentFilesList@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* list, CDC* dc) {
    if (!list) return;
    auto bounds = list->rect;
    ++bounds.left;
    --bounds.right;
    bounds.top += 2;
    for (auto* child : rs::Items(list)) {
        rs::CallSetParentMenu(child, list->pParentMenu);
        bounds.bottom = bounds.top + rs::MeasureElement(child, dc).cy + 8;
        rs::PlaceElement(child, dc, bounds);
        bounds.top = bounds.bottom;
    }
}

// Symbol: ?OnDraw@CMFCRibbonRecentFilesList@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* list, CDC* dc) {
    if (!list || rs::RectIsEmpty(list->rect)) return;
    for (auto* child : rs::Items(list)) rs::DrawElement(child, dc);
}

// A key chooses the entry whose text marks it with an ampersand.
// Symbol: ?OnMenuKey@CMFCRibbonRecentFilesList@@MEAAHI@Z
extern "C" int MS_ABI impl__OnMenuKey_CMFCRibbonRecentFilesList__MEAAHI_Z(
    CMFCRibbonButtonsGroup* list, unsigned int nUpperChar) {
    if (!list) return FALSE;
    for (auto* child : rs::Items(list)) {
        const UINT id = child->GetID();
        if (id < kDefaultRecentFileMenuFirstId || id >= kDefaultRecentFileMenuFirstId + 16 ||
            child->bIsDisabled) continue;
        const auto text = child->GetText();
        const auto* key = std::wcschr(text.GetString(), L'&');
        if (!key || !key[1] || static_cast<UINT>(std::towupper(key[1])) != nUpperChar) continue;
        impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(child, TRUE);
        return TRUE;
    }
    return FALSE;
}

namespace {
CSize RecentFilesGroup::GetRegularSize(CDC* dc) {
    CSize result;
    impl__GetRegularSize_CMFCRibbonRecentFilesList__MEAA_AVCSize__PEAVCDC___Z(this, &result, dc);
    return result;
}

void RecentFilesGroup::OnAfterChangeRect(CDC* dc) {
    impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(this, dc);
}

void RecentFilesGroup::OnDraw(CDC* dc) {
    impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(this, dc);
}

BOOL RecentFilesGroup::OnMenuKey(UINT key) {
    return impl__OnMenuKey_CMFCRibbonRecentFilesList__MEAAHI_Z(this, key);
}
}
