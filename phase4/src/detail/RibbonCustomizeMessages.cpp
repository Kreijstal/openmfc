#include "Ribbon19MsgmapSupport.h"
extern "C" void MS_ABI impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
namespace {
struct CMFCRibbonCustomizePropertyPageMessages : CWnd {
    void OnAdd() { impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnRemove() { impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnUp() { impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnDown() { impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnToolbarReset() { impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnCustomizeKeyboard() { impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnSelendokCategoryCombo() { impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnSelchangeQATCommands() { impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
    void OnSelchangeCommandsList() { impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(this); }
};
}
namespace openmfc::detail::ribbon19msgmap {
// Retail message entries at 0x304200.
extern const AFX_MSGMAP_ENTRY CMFCRibbonCustomizePropertyPageEntries[] = {
    {0x111,0x0,0x42b3,0x42b3,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnAdd)},
    {0x111,0x0,0x4106,0x4106,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnRemove)},
    {0x111,0x0,0x4281,0x4281,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnUp)},
    {0x111,0x0,0x4282,0x4282,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnDown)},
    {0x111,0x0,0x40e5,0x40e5,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnToolbarReset)},
    {0x111,0x0,0x42b7,0x42b7,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnCustomizeKeyboard)},
    {0x111,0x9,0x40d9,0x40d9,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnSelendokCategoryCombo)},
    {0x111,0x1,0x42b5,0x42b5,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnSelchangeQATCommands)},
    {0x111,0x1,0x4101,0x4101,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnSelchangeCommandsList)},
    {0x111,0x2,0x4101,0x4101,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnAdd)},
    {0x111,0x2,0x42b5,0x42b5,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonCustomizePropertyPageMessages::OnRemove)},
    {0,0,0,0,AfxSig_end,nullptr}
};
}
extern "C" void MS_ABI impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
namespace {
struct CMFCRibbonKeyboardCustomizeDialogMessages : CWnd {
    void OnAssign() { impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnRemove() { impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnResetAll() { impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnSelchangeCategory() { impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnSelchangeCommandsList() { impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnSelchangeCurrentKeysList() { impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnSelchangeViewType() { impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
    void OnUpdateNewShortcutKey() { impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(this); }
};
}
namespace openmfc::detail::ribbon19msgmap {
// Retail message entries at 0x3061b0.
extern const AFX_MSGMAP_ENTRY CMFCRibbonKeyboardCustomizeDialogEntries[] = {
    {0x111,0x0,0x4105,0x4105,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnAssign)},
    {0x111,0x0,0x4106,0x4106,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnRemove)},
    {0x111,0x0,0x4107,0x4107,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnResetAll)},
    {0x111,0x1,0x40d9,0x40d9,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnSelchangeCategory)},
    {0x111,0x1,0x4101,0x4101,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnSelchangeCommandsList)},
    {0x111,0x1,0x4103,0x4103,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnSelchangeCurrentKeysList)},
    {0x111,0x1,0x4102,0x4102,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnSelchangeViewType)},
    {0x111,0x400,0x4104,0x4104,AfxSig_vv,static_cast<AFX_PMSG>(&CMFCRibbonKeyboardCustomizeDialogMessages::OnUpdateNewShortcutKey)},
    {0,0,0,0,AfxSig_end,nullptr}
};
}
