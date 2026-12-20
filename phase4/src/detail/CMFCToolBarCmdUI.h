#pragma once
#include "openmfc/afxmfc.h"

// Command updates handed to a target's CN_UPDATE_COMMAND_UI handlers.
class CMFCToolBarCmdUI : public CCmdUI {
public:
    explicit CMFCToolBarCmdUI(CMFCToolBar& toolbar);
    void Enable(BOOL enabled = TRUE) override;
    void SetCheck(int check = 1) override;
    void SetRadio(BOOL checked = TRUE) override;
    void SetText(const wchar_t* text) override;
    void Update(UINT index, CWnd* target, BOOL disableIfUnhandled);

private:
    CMFCToolBar& Toolbar() const;
};
static_assert(sizeof(CMFCToolBarCmdUI) == 64);
