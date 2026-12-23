#include "detail/MenuFrame.h"

extern "C" {
CRuntimeClass* impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
int impl__ShowPopupMenu_CFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(CFrameWndEx*, CMFCPopupMenu*);
int impl__ShowPopupMenu_CMDIFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(CMDIFrameWndEx*, CMFCPopupMenu*);
int impl__ShowPopupMenu_COleIPFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(void*, void*);
int impl__ShowPopupMenu_COleDocIPFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(void*, void*);
}

namespace openmfc::detail::menu {
namespace {
template<class Function, class... Args>
auto Call(CFrameWnd* frame, unsigned slot, Function, Args... args) {
    return reinterpret_cast<Function>((*reinterpret_cast<void***>(frame))[slot])(frame, args...);
}
}

Frame::Frame(const CWnd& window) : frame_(window.GetTopLevelFrame()) {
    if (!frame_) return;
    using ShowFunction = decltype(show_);
    if (frame_->IsKindOf(RUNTIME_CLASS(CFrameWndEx))) {
        show_ = reinterpret_cast<ShowFunction>(&impl__ShowPopupMenu_CFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z);
        onShow_ = 118;
        onDrawLogo_ = 124;
    } else if (frame_->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) {
        show_ = reinterpret_cast<ShowFunction>(&impl__ShowPopupMenu_CMDIFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z);
        onShow_ = 123;
        onDrawLogo_ = 131;
    } else if (frame_->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        show_ = reinterpret_cast<ShowFunction>(&impl__ShowPopupMenu_COleIPFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z);
        onShow_ = 125;
        onDrawLogo_ = 131;
    } else if (frame_->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        show_ = reinterpret_cast<ShowFunction>(&impl__ShowPopupMenu_COleDocIPFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z);
        onShow_ = 125;
        onDrawLogo_ = 131;
    }
}

bool Frame::Show(CMFCPopupMenu& menu) const { return !*this || show_(frame_, &menu) != FALSE; }

void Frame::Closed(CMFCPopupMenu& menu) const {
    using OnClosePopupMenu = void (*)(CFrameWnd*, CMFCPopupMenu*);
    if (*this) Call(frame_, onShow_ + 2, OnClosePopupMenu{}, &menu);
}

bool Frame::DrawImage(CDC* dc, const CMFCToolBarMenuButton& item, const CRect& bounds) const {
    using OnDrawMenuImage = BOOL (*)(CFrameWnd*, CDC*, const CMFCToolBarMenuButton*, const CRect*);
    return *this && Call(frame_, onShow_ + 3, OnDrawMenuImage{}, dc, &item, &bounds);
}

void Frame::DrawLogo(CDC* dc, CMFCPopupMenu& menu, const CRect& bounds) const {
    using OnDrawMenuLogo = void (*)(CFrameWnd*, CDC*, CMFCPopupMenu*, const CRect*);
    if (*this) Call(frame_, onDrawLogo_, OnDrawMenuLogo{}, dc, &menu, &bounds);
}
}
