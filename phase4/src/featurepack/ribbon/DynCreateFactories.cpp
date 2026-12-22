// Factories for the ribbon classes declared in the OpenMFC headers.
#define OPENMFC_APPCORE_IMPL
#include "detail/RibbonMainPanel.h"

#include <new>

namespace {
// Allocate the full SDK object size for compact elements returned to a caller.
// Their methods and runtime descriptors come from the corresponding C++ class.
template<class T, size_t Size>
struct RibbonElementStorage final : T {
    BYTE reserved[Size - sizeof(T)]{};
};

template<class T, size_t Size>
CObject* MakeRibbonElement() {
    using Element = RibbonElementStorage<T, Size>;
    static_assert(sizeof(Element) == Size);
    return new (std::nothrow) Element;
}
} // namespace

CMFCRibbonEdit* OpenMfcMakeRibbonEdit(void*, UINT, int, LPCWSTR, int);

// Symbol: ?CreateObject@CMFCRibbonButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonButton__SAPEAVCObject__XZ()
{
    return MakeRibbonElement<CMFCRibbonButton, 0x270>();
}
// Symbol: ?CreateObject@CMFCRibbonButtonsGroup@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonButtonsGroup__SAPEAVCObject__XZ()
{
    return MakeRibbonElement<CMFCRibbonButtonsGroup, 0x670>();
}
// Symbol: ?CreateObject@CMFCRibbonCheckBox@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCheckBox__SAPEAVCObject__XZ()
{
    return MakeRibbonElement<CMFCRibbonCheckBox, 0x270>();
}
// Symbol: ?CreateObject@CMFCRibbonEdit@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonEdit__SAPEAVCObject__XZ()
{
    return OpenMfcMakeRibbonEdit(nullptr, 0, 0, nullptr, -1);
}
// Symbol: ?CreateObject@CMFCRibbonGallery@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonGallery__SAPEAVCObject__XZ()
{
    return new (std::nothrow) CMFCRibbonGallery();
}
// Symbol: ?CreateObject@CMFCRibbonLabel@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonLabel__SAPEAVCObject__XZ()
{
    return MakeRibbonElement<CMFCRibbonLabel, 0x270>();
}

// Symbol: ?CreateObject@CMFCRibbonMainPanel@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonMainPanel__SAPEAVCObject__XZ()
{
    return new (std::nothrow) openmfc::ribbon_bar::MainPanel;
}
// Symbol: ?CreateObject@CMFCRibbonProgressBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonProgressBar__SAPEAVCObject__XZ()
{
    return new (std::nothrow) CMFCRibbonProgressBar();
}
// Symbol: ?CreateObject@CMFCRibbonSeparator@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonSeparator__SAPEAVCObject__XZ()
{
    return new (std::nothrow) CMFCRibbonSeparator();
}
// Symbol: ?CreateObject@CMFCRibbonSlider@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonSlider__SAPEAVCObject__XZ()
{
    return new (std::nothrow) CMFCRibbonSlider();
}
// Symbol: ?CreateObject@CMFCRibbonStatusBarPane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonStatusBarPane__SAPEAVCObject__XZ()
{
    return new (std::nothrow) CMFCRibbonStatusBarPane();
}
