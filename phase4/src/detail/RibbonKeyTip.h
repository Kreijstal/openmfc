#pragma once

#include "detail/RibbonElementSideState.h"

// The retail constructor stores pElement/rectScreen/bIsMenu at
// +0xe8/+0xf0/+0x100 (mfc140u RVA 0x10e010).
class CMFCRibbonKeyTip final : public CWnd {
public:
    CMFCRibbonKeyTip(CMFCRibbonBaseElement* element, BOOL menu)
        : pElement(element), bIsMenu(menu) {}
    ~CMFCRibbonKeyTip() override {
        if (m_hWnd) {
            ::DestroyWindow(m_hWnd);
            m_hWnd = nullptr;
        }
    }
    CMFCRibbonBaseElement* pElement;
    RECT rectScreen{};
    BOOL bIsMenu;

public:
    const AFX_MSGMAP *GetMessageMap() const override;
};
static_assert(offsetof(CMFCRibbonKeyTip, pElement) == 0xe8);
static_assert(offsetof(CMFCRibbonKeyTip, rectScreen) == 0xf0);
static_assert(offsetof(CMFCRibbonKeyTip, bIsMenu) == 0x100);
static_assert(sizeof(CMFCRibbonKeyTip) == 0x108);

extern "C" int MS_ABI impl__Show_CMFCRibbonKeyTip__QEAAHH_Z(void*, int);
extern "C" void MS_ABI impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(void*);
