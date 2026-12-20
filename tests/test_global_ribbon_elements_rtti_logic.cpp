// Exercise the x64 _AFXDLL runtime class records through the DLL's public API.
#include <windows.h>
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace {
struct RuntimeClass {
    const char* name;
    int size;
    unsigned schema;
    void* (*create)();
    RuntimeClass* (*base)();
    RuntimeClass* next;
    void* registration;
};
static_assert(offsetof(RuntimeClass, create) == 0x10 && sizeof(RuntimeClass) == 0x30);

struct ExpectedClass {
    const char* name;
    int size;
    const char* base;
    bool creatable;
};

constexpr ExpectedClass classes[] = {
    {"CMFCBaseAccessibleObject", 160, "CCmdTarget", false},
    {"CMFCRibbonApplicationButton", 1440, "CMFCRibbonButton", true},
    {"CMFCRibbonBar", 8400, "CPane", false},
    {"CMFCRibbonBaseElement", 384, "CMFCBaseAccessibleObject", false},
    {"CMFCRibbonButton", 624, "CMFCRibbonBaseElement", true},
    {"CMFCRibbonButtonsGroup", 1648, "CMFCRibbonBaseElement", true},
    {"CMFCRibbonCaptionButton", 632, "CMFCRibbonButton", true},
    {"CMFCRibbonCategory", 2864, "CMFCBaseAccessibleObject", true},
    {"CMFCRibbonCheckBox", 624, "CMFCRibbonButton", true},
    {"CMFCRibbonColorButton", 1496, "CMFCRibbonGallery", true},
    {"CMFCRibbonColorMenuButton", 640, "CMFCRibbonButton", true},
    {"CMFCRibbonComboBox", 816, "CMFCRibbonEdit", true},
    {"CMFCRibbonContextCaption", 640, "CMFCRibbonButton", true},
    {"CMFCRibbonCustomizeCategory", 72, "CObject", false},
    {"CMFCRibbonCustomizeDialog", 29240, "CMFCPropertySheet", false},
    {"CMFCRibbonCustomizePropertyPage", 7376, "CMFCPropertyPage", true},
    {"CMFCRibbonDefaultPanelButton", 640, "CMFCRibbonButton", true},
    {"CMFCRibbonEdit", 688, "CMFCRibbonButton", true},
    {"CMFCRibbonFontComboBox", 840, "CMFCRibbonComboBox", true},
    {"CMFCRibbonGallery", 1272, "CMFCRibbonButton", true},
    {"CMFCRibbonGalleryIcon", 656, "CMFCRibbonButton", true},
    {"CMFCRibbonGalleryMenuButton", 1568, "CMFCToolBarMenuButton", true},
    {"CMFCRibbonLabel", 624, "CMFCRibbonButton", true},
    {"CMFCRibbonLaunchButton", 632, "CMFCRibbonButton", true},
    {"CMFCRibbonLinkCtrl", 632, "CMFCRibbonButton", true},
    {"CMFCRibbonMainPanel", 1832, "CMFCRibbonPanel", true},
    {"CMFCRibbonMainPanelButton", 624, "CMFCRibbonButton", true},
    {"CMFCRibbonMiniToolBar", 12144, "CMFCRibbonPanelMenu", true},
    {"CMFCRibbonPanel", 1784, "CMFCBaseAccessibleObject", true},
    {"CMFCRibbonPanelMenu", 12128, "CMFCPopupMenu", false},
    {"CMFCRibbonPanelMenuBar", 5520, "CMFCPopupMenuBar", false},
    {"CMFCRibbonProgressBar", 408, "CMFCRibbonBaseElement", true},
    {"CMFCRibbonQuickAccessCustomizeButton", 672, "CMFCRibbonButton", true},
    {"CMFCRibbonQuickAccessToolBar", 1744, "CMFCRibbonButtonsGroup", true},
    {"CMFCRibbonRecentFilesList", 1648, "CMFCRibbonButtonsGroup", true},
    {"CMFCRibbonRichEditCtrl", 264, "CRichEditCtrl", false},
    {"CMFCRibbonSeparator", 392, "CMFCRibbonBaseElement", true},
    {"CMFCRibbonSlider", 480, "CMFCRibbonBaseElement", true},
    {"CMFCRibbonStatusBar", 8728, "CMFCRibbonBar", false},
    {"CMFCRibbonStatusBarCustomizeButton", 624, "CMFCRibbonButton", true},
    {"CMFCRibbonStatusBarPane", 1072, "CMFCRibbonButton", true},
    {"CMFCRibbonTab", 400, "CMFCRibbonBaseElement", false},
    {"CMFCRibbonTabsGroup", 1648, "CMFCRibbonButtonsGroup", true},
    {"CMFCRibbonUndoButton", 1352, "CMFCRibbonGallery", true},
    {"CRibbonUndoLabel", 624, "CMFCRibbonButton", true},
};

#define CHECK(cond) do { if (!(cond)) { std::printf("FAIL %s, line %d, %s\n", expected.name, __LINE__, #cond); return false; } } while (0)

bool CheckClass(HMODULE library, const ExpectedClass& expected) {
    auto entry = [&](const char* format) {
        char symbol[180];
        std::snprintf(symbol, sizeof symbol, format, expected.name);
        return ::GetProcAddress(library, symbol);
    };
    auto getType = reinterpret_cast<RuntimeClass* (*)()>(
        entry("?GetThisClass@%s@@SAPEAUCRuntimeClass@@XZ"));
    auto getRuntime = reinterpret_cast<RuntimeClass* (*)(const void*)>(
        entry("?GetRuntimeClass@%s@@UEBAPEAUCRuntimeClass@@XZ"));
    auto factory = reinterpret_cast<void* (*)()>(entry("?CreateObject@%s@@SAPEAVCObject@@XZ"));
    auto createObject = reinterpret_cast<void* (*)(RuntimeClass*)>(
        ::GetProcAddress(library, "?CreateObject@CRuntimeClass@@QEAAPEAVCObject@@XZ"));
    CHECK(getType && getRuntime && createObject);
    auto* type = getType();
    CHECK(type && std::strcmp(type->name, expected.name) == 0);
    CHECK(type->size == expected.size && type->schema == 0xffff);
    CHECK(type->base && type->base() && std::strcmp(type->base()->name, expected.base) == 0);
    CHECK((factory != nullptr) == expected.creatable);
    CHECK(type->create == factory);

    auto* object = createObject(type);
    CHECK((object != nullptr) == expected.creatable);
    CHECK(getRuntime(object) == type);
    if (object) {
        // CObject's first two virtual slots are GetRuntimeClass and the deleting destructor.
        auto** methods = *static_cast<void***>(object);
        auto runtime = reinterpret_cast<RuntimeClass* (*)(void*)>(methods[0]);
        auto destroy = reinterpret_cast<void* (*)(void*, unsigned)>(methods[1]);
        auto* actual = runtime(object);
        destroy(object, 1);
        CHECK(actual == type);
    }
    return true;
}
} // namespace

int main() {
    HMODULE library = ::LoadLibraryW(L"openmfc.dll");
    if (!library) return 2;
    int failed = 0;
    for (const auto& expected : classes)
        if (!CheckClass(library, expected)) ++failed;
    if (failed) return 1;
    std::puts("Ribbon runtime classes and factories passed");
}
