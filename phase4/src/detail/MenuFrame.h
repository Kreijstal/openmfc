#pragma once
// The frame window that is told about popup menus. Each extended frame class
// declares the functions itself, so their slots depend on the class.
#include "detail/VirtualCall.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

namespace openmfc::detail::menu {
class Frame {
public:
    // The top level frame above this window.
    explicit Frame(const CWnd& window) : Frame(window.GetTopLevelFrame()) {}
    explicit Frame(CFrameWnd* frame);
    explicit operator bool() const { return onShow_ != 0; }

    bool Show(CMFCPopupMenu* menu) const;    // false: the menu must not appear
    void Closed(CMFCPopupMenu& menu) const;
    bool DrawImage(CDC* dc, const CMFCToolBarMenuButton& item, const CRect& bounds) const;
    void DrawLogo(CDC* dc, CMFCPopupMenu& menu, const CRect& bounds) const;

private:
    CFrameWnd* frame_;
    int (*show_)(CFrameWnd*, CMFCPopupMenu*) = nullptr;
    unsigned onShow_ = 0;
    unsigned onDrawLogo_ = 0;
};
}
