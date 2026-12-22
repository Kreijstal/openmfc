#pragma once

// The two ribbon customization dialogs contain these list boxes by value.
class CMFCRibbonCommandsListBox : public CListBox {
public:
    CMFCRibbonCommandsListBox(CMFCRibbonBar* ribbon, BOOL separator, BOOL defaultIcon, BOOL commandsOnly)
        : m_bDrawDefaultIcon(defaultIcon), m_bCommandsOnly(commandsOnly), m_pRibbonBar(ribbon),
          m_pSeparator(separator ? new CMFCRibbonSeparator() : nullptr) {}
    ~CMFCRibbonCommandsListBox() override { delete m_pSeparator; }

    CMFCRibbonBaseElement* Selected() const {
        const auto index = ::SendMessageW(m_hWnd, LB_GETCURSEL, 0, 0);
        if (!m_hWnd || index == LB_ERR) return nullptr;
        return At(static_cast<int>(index));
    }
    CMFCRibbonBaseElement* At(int index) const {
        const auto data = ::SendMessageW(m_hWnd, LB_GETITEMDATA, index, 0);
        return data == LB_ERR ? nullptr : reinterpret_cast<CMFCRibbonBaseElement*>(data);
    }
    void Fill(CMFCRibbonCategory* category);
    void Fill(const CUIntList& ids, bool deep = false);

    int m_nTextOffset = 0;
    BOOL m_bDrawDefaultIcon;
    BOOL m_bCommandsOnly;
    CMFCRibbonBar* m_pRibbonBar;
    CMFCRibbonSeparator* m_pSeparator;

public:
    const AFX_MSGMAP *GetMessageMap() const override;
    void DrawItem(DRAWITEMSTRUCT*) override;
    void MeasureItem(MEASUREITEMSTRUCT*) override;
};
static_assert(sizeof(CMFCRibbonCommandsListBox) == 0x108);
static_assert(offsetof(CMFCRibbonCommandsListBox, m_nTextOffset) == 0xe8);
static_assert(offsetof(CMFCRibbonCommandsListBox, m_pRibbonBar) == 0xf8);
static_assert(offsetof(CMFCRibbonCommandsListBox, m_pSeparator) == 0x100);

extern "C" int MS_ABI impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(
    void*, void*, int, int);
extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(void*, UINT);
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);

inline void OpenMfcBindRibbonControl(HWND parent, CWnd& control, int id) {
    if (!parent || control.GetSafeHwnd()) return;
    if (HWND child = ::GetDlgItem(parent, id)) control.Attach(child);
}

INT_PTR OpenMfcCustomizeRibbonKeyboard(CMFCRibbonBar*, CWnd*);
