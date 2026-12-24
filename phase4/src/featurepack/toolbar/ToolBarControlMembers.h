#pragma once
// The members of the toolbar buttons with a combo or edit box, as the public
// headers declare them. openmfc/afxmfc.h only reserves the space for them.

#include "openmfc/afxmfc.h"

namespace openmfc::detail::toolbar {

struct ComboBoxButtonMembers : CMFCToolBarButton {
    int m_iWidth;
    int m_iSelIndex;
    int m_nDropDownHeight;
    BOOL m_bHorz;
    BOOL m_bIsHotEdit;
    BOOL m_bIsRibbon;
    UINT m_uiMenuResID;
    DWORD m_dwStyle;
    CRect m_rectCombo;
    CRect m_rectButton;
    CEdit* m_pWndEdit;
    CComboBox* m_pWndCombo;
    CString m_strEdit;
    // The lists of the items follow.
};
static_assert(sizeof(ComboBoxButtonMembers) < sizeof(CMFCToolBarComboBoxButton));

struct EditBoxButtonMembers : CMFCToolBarButton {
    int m_iWidth;
    DWORD m_dwStyle;
    CEdit* m_pWndEdit;
    CString m_strContents;
    BOOL m_bChangingText;
    BOOL m_bHorz;
    BOOL m_bIsHotEdit;
    UINT m_uiMenuResID;
};
static_assert(sizeof(EditBoxButtonMembers) == sizeof(CMFCToolBarEditBoxButton));

inline ComboBoxButtonMembers& MembersOf(CMFCToolBarComboBoxButton& button) {
    return reinterpret_cast<ComboBoxButtonMembers&>(button);
}
inline const ComboBoxButtonMembers& MembersOf(const CMFCToolBarComboBoxButton& button) {
    return reinterpret_cast<const ComboBoxButtonMembers&>(button);
}
inline EditBoxButtonMembers& MembersOf(CMFCToolBarEditBoxButton& button) {
    return reinterpret_cast<EditBoxButtonMembers&>(button);
}
inline const EditBoxButtonMembers& MembersOf(const CMFCToolBarEditBoxButton& button) {
    return reinterpret_cast<const EditBoxButtonMembers&>(button);
}

// Controls without a class definition in the headers of the library. Their
// constructors and destructors are exported functions.
struct SpinButtonCtrlMembers {
    CSpinButtonCtrl base;
    BOOL m_bIsButtonPressedUp;
    BOOL m_bIsButtonPressedDown;
    BOOL m_bIsButtonHighlightedUp;
    BOOL m_bIsButtonHighlightedDown;
    BOOL m_bTracked;
};

struct EditBrowseCtrlMembers {
    CEdit base;
    int m_nBrowseButtonWidth;
    BOOL m_bIsButtonPressed;
    BOOL m_bIsButtonHighlighted;
    BOOL m_bIsButtonCaptured;
    BOOL m_bDefaultImage;
    CRect m_rectBtn;
    CSize m_sizeImage;
    CString m_strDefFileExt;
    CString m_strFileFilter;
    DWORD m_dwFileDialogFlags;
    CString m_strBrowseFolderTitle;
    UINT m_ulBrowseFolderFlags;
    int m_Mode;
    CImageList m_ImageBrowse;
};

// new CMFCToolBarEditCtrl(button), for CMFCToolBarEditBoxButton::CreateEdit.
CEdit* NewToolBarEditCtrl(CMFCToolBarEditBoxButton& button);

// A member or base class of such a type.
template <class Members, void* (*Construct)(void*), void (*Destroy)(void*)>
class ControlPart {
public:
    ControlPart() { Construct(memory_); }
    ~ControlPart() { Destroy(memory_); }
    ControlPart(const ControlPart&) = delete;
    ControlPart& operator=(const ControlPart&) = delete;

    auto& Window() { return reinterpret_cast<Members*>(memory_)->base; }

private:
    alignas(Members) unsigned char memory_[sizeof(Members)];
};

}  // namespace openmfc::detail::toolbar
