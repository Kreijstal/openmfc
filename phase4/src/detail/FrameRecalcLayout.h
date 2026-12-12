#pragma once
#include "openmfc/afxmfc.h"
#include "detail/FrameVirtualCall.h"
extern "C" void impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd*, int);
extern "C" void impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void*);
extern "C" CRuntimeClass* impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ();
namespace openmfc::detail {
template<std::size_t ItemSlot, std::size_t AdjustSlot, class Frame, class ActiveLayout>
void RecalcNativeFrame(Frame* frame, BOOL notify, ActiveLayout activeLayout) {
    // Retail 0x68180 / 0x893a0. These methods choose one layout path.
    if (frame->m_retailTail.m_bInRecalcLayout) return;
    auto& impl = frame->m_Impl;
    auto& dock = frame->m_dockManager;
    const BOOL wasInPlace = impl.m_bIsOleInPlaceActive;
    frame->m_retailTail.m_bInRecalcLayout = TRUE;
    impl.m_bIsOleInPlaceActive = FALSE;
    void* item = FrameSlotCall<ItemSlot, void*>(frame);
    if (item && *reinterpret_cast<void**>(static_cast<unsigned char*>(item) + 0xa8) &&
        *reinterpret_cast<int*>(static_cast<unsigned char*>(item) + 0x90) == 4) {
        impl.m_bIsOleInPlaceActive = TRUE;
        impl.m_bHadCaption = (::GetWindowLongW(frame->m_hWnd, GWL_STYLE) & WS_CAPTION) != 0;
    }
    if (!frame->m_bIsMinimized) {
        auto* hook = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(frame) + 0x120);
        bool hasHook = hook != nullptr;
        if constexpr (ItemSlot == 0x468) {
            void* inPlaceFrame = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(&dock) + 0x1b0);
            hasHook = inPlaceFrame && *reinterpret_cast<HWND*>(static_cast<unsigned char*>(inPlaceFrame) + 0x40) &&
                *reinterpret_cast<void**>(static_cast<unsigned char*>(inPlaceFrame) + 0x120);
        }
        if (!*reinterpret_cast<BOOL*>(reinterpret_cast<unsigned char*>(&dock) + 0x208) && !hasHook) {
            FrameDockingRecalc(&dock, notify);
            FrameSlotCall<AdjustSlot>(frame);
        } else {
            auto* view = *reinterpret_cast<CWnd**>(reinterpret_cast<unsigned char*>(frame) + 0x170);
            if (view && view->IsKindOf(impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ())) {
                FrameDockingRecalc(&dock, notify);
                const RECT& rect = *reinterpret_cast<RECT*>(reinterpret_cast<unsigned char*>(&dock) + 0x1c8);
                ::SetWindowPos(view->m_hWnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0x14);
            } else if (notify && hasHook) activeLayout(frame);
            else {
                frame->m_retailTail.m_bInRecalcLayout = FALSE;
                impl__RecalcLayout_CFrameWnd__UEAAXH_Z(frame, notify);
                FrameSlotCall<AdjustSlot>(frame);
            }
        }
    }
    frame->m_retailTail.m_bInRecalcLayout = FALSE;
    if (wasInPlace != impl.m_bIsOleInPlaceActive) {
        if (!impl.m_bHadCaption) {
            LONG style = ::GetWindowLongW(frame->m_hWnd, GWL_STYLE);
            ::SetWindowLongW(frame->m_hWnd, GWL_STYLE, impl.m_bIsOleInPlaceActive ? style | WS_CAPTION : style & ~WS_CAPTION);
        }
        impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(&impl);
        ::SetWindowPos(frame->m_hWnd, nullptr, -1, -1, -1, -1, 0x37);
    }
}
}
