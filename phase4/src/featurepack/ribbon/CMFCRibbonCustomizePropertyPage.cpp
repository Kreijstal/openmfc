
#include "detail/RibbonCustomizeSupport.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCustomizeCategory__SAPEAUCRuntimeClass__XZ();

using namespace openmfc::ribbon_customize;
namespace {
// Retail custom-category construction at 0xfa9a2: CObject, CString and UINT list.
struct CustomCategory : CObject {
    CString name;
    CList<UINT,UINT> commands;
    CRuntimeClass* GetRuntimeClass() const override {
        // Retail 0xf9750: GetRuntimeClass and GetThisClass return the same descriptor.
        return impl__GetThisClass_CMFCRibbonCustomizeCategory__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(sizeof(CustomCategory)==0x48);
static_assert(offsetof(CustomCategory,name)==8);
static_assert(offsetof(CustomCategory,commands)==0x10);

struct S_CMFCRibbonCustomizePropertyPage {
    unsigned char baseAndInherited[0x180];
    unsigned char m_wndAdd[0xe8];
    unsigned char m_wndRemove[0xe8];
    unsigned char m_wndCategoryCombo[0xe8];
    unsigned char m_wndUp[0xb20];
    unsigned char m_wndDown[0xb20];
    unsigned char m_wndCommandsList[0x108];
    unsigned char m_wndQATList[0x108];
    int m_nCategory;
    int m_bQAToolbarOnBottom;
    CMFCRibbonBar* m_pRibbonBar;
    CList<CustomCategory*,CustomCategory*> m_lstCustomCategories;
};
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndAdd) == 0x180);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndRemove) == 0x268);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndCategoryCombo) == 0x350);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndUp) == 0x438);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndDown) == 0xf58);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndCommandsList) == 0x1a78);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_wndQATList) == 0x1b80);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_nCategory) == 0x1c88);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage, m_bQAToolbarOnBottom) == 0x1c8c);

static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage,m_pRibbonBar)==0x1c90);
static_assert(offsetof(S_CMFCRibbonCustomizePropertyPage,m_lstCustomCategories)==0x1c98);
static_assert(sizeof(S_CMFCRibbonCustomizePropertyPage)==0x1cd0);
} // namespace

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(
    void* pDX, int nIDC, void* pWnd);
extern "C" void MS_ABI impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(
    void* pDX, int nIDC, int* pValue);
extern "C" void MS_ABI impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(
    void* pDX, int nIDC, int* pValue);
extern "C" int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable);
extern "C" int MS_ABI impl__GetCount_CListBox__QEBAHXZ(const CListBox* pThis);
extern "C" int MS_ABI impl__GetCurSel_CListBox__QEBAHXZ(const CListBox* pThis);
extern "C" int MS_ABI impl__SetCurSel_CListBox__QEAAHH_Z(CListBox* pThis, int nSelect);
extern "C" void* MS_ABI impl__GetSelected_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__XZ(
    void* pThis);
extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(
    void* pThis, unsigned int commandId);
extern "C" void MS_ABI impl__MoveItem_CMFCRibbonCustomizePropertyPage__IEAAXH_Z(
    void* pThis, int bMoveUp);
extern "C" void MS_ABI impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis);
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis);


extern "C" {
void* MS_ABI impl___0CMFCPropertyPage__QEAA_II_Z(void*,UINT,UINT);
void MS_ABI impl___1CMFCPropertyPage__UEAA_XZ(void*);
int MS_ABI impl__OnInitDialog_CMFCPropertyPage__MEAAHXZ(void*);
void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(void*,int,int,int);
void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*,void*);
void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*,void*);
void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(void*,void*,const void*,void*);
int MS_ABI impl__GetContextName_CMFCRibbonBar__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CMFCRibbonBar*,UINT,CString&);
void* MS_ABI impl___0CMFCRibbonKeyboardCustomizeDialog__QEAA_PEAVCMFCRibbonBar__PEAVCWnd___Z(void*,void*,void*);
void MS_ABI impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(void*);
INT_PTR MS_ABI impl__DoModal_CDialog__UEAA_JXZ(CDialog*);
void MS_ABI impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void*);
}

// Symbol: ??0CMFCRibbonCustomizePropertyPage@@QEAA@PEAVCMFCRibbonBar@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizePropertyPage__QEAA_PEAVCMFCRibbonBar___Z(
    void* pThis, void* pRibbonBar) {
    // Retail 0xf98c0.
    impl___0CMFCPropertyPage__QEAA_II_Z(pThis,0x42b2,0);
    Install(pThis,g_retailVft_CMFCRibbonCustomizePropertyPage);
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    unsigned constructed=0;
    try {
        Control(self->m_wndAdd,g_retailVft_CButton);
        constructed=1;
        Control(self->m_wndRemove,g_retailVft_CButton);
        constructed=2;
        Control(self->m_wndCategoryCombo,g_retailVft_CComboBox);
        constructed=3;
        impl___0CMFCButton__QEAA_XZ(self->m_wndUp);
        constructed=4;
        impl___0CMFCButton__QEAA_XZ(self->m_wndDown);
        constructed=5;
        impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(self->m_wndCommandsList,pRibbonBar,TRUE,FALSE,FALSE);
        constructed=6;
        impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(self->m_wndQATList,pRibbonBar,TRUE,TRUE,FALSE);
        constructed=7;
        new(&self->m_lstCustomCategories) CList<CustomCategory*,CustomCategory*>;
        constructed=8;
        self->m_nCategory=-1;
        self->m_bQAToolbarOnBottom=FALSE;
        self->m_pRibbonBar=static_cast<CMFCRibbonBar*>(pRibbonBar);
        self->m_bQAToolbarOnBottom=!(self->m_pRibbonBar->m_bQuickAccessToolbarOnTop && self->m_pRibbonBar->m_bReplaceFrameCaption);
    } catch(...) {
        // Retail unwind funclets 0x2bd0e1..0x2bd15a destroy completed subobjects.
        // In particular, 0x2bd14c releases the first list if the second throws.
        if(constructed>=8) self->m_lstCustomCategories.~CList();
        if(constructed>=7) impl___1CMFCRibbonCommandsListBox__UEAA_XZ(self->m_wndQATList);
        if(constructed>=6) impl___1CMFCRibbonCommandsListBox__UEAA_XZ(self->m_wndCommandsList);
        if(constructed>=5) impl___1CMFCButton__UEAA_XZ(self->m_wndDown);
        if(constructed>=4) impl___1CMFCButton__UEAA_XZ(self->m_wndUp);
        if(constructed>=3) impl___1CComboBox__UEAA_XZ(reinterpret_cast<CComboBox*>(self->m_wndCategoryCombo));
        if(constructed>=2) impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndRemove));
        if(constructed>=1) impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndAdd));
        impl___1CMFCPropertyPage__UEAA_XZ(pThis);
        throw;
    }
    return pThis;
}
// Symbol: ??1CMFCRibbonCustomizePropertyPage@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCustomizePropertyPage__UEAA_XZ(void* pThis) {
    // Retail 0xf9a50.
    Install(pThis,g_retailVft_CMFCRibbonCustomizePropertyPage);
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    while(!self->m_lstCustomCategories.IsEmpty()) {
        void* item=self->m_lstCustomCategories.RemoveHead();
        if(item) VSlot<void* (MS_ABI*)(void*,UINT)>(item,8)(item,1);
    }
    self->m_lstCustomCategories.~CList();
    impl___1CMFCRibbonCommandsListBox__UEAA_XZ(self->m_wndQATList);
    impl___1CMFCRibbonCommandsListBox__UEAA_XZ(self->m_wndCommandsList);
    impl___1CMFCButton__UEAA_XZ(self->m_wndDown);
    impl___1CMFCButton__UEAA_XZ(self->m_wndUp);
    impl___1CComboBox__UEAA_XZ(reinterpret_cast<CComboBox*>(self->m_wndCategoryCombo));
    impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndRemove));
    impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndAdd));
    impl___1CMFCPropertyPage__UEAA_XZ(pThis);
}

// Symbol: ?AddCustomCategory@CMFCRibbonCustomizePropertyPage@@QEAAXPEB_WAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__AddCustomCategory_CMFCRibbonCustomizePropertyPage__QEAAXPEB_WAEBV__CList_II___Z(
    void* pThis, const wchar_t* name, const void* commandIds) {
    // Retail 0xfa960: the zero ID prepended to every custom category is a separator.
    Ensure(name!=nullptr && W(pThis)->m_hWnd==nullptr);
    auto* category=new CustomCategory;
    category->name=name;
    category->commands.AddHead(UINT(0));
    auto& ids=*static_cast<const CList<UINT,UINT>*>(commandIds);
    auto pos=ids.GetHeadPosition();
    while(pos!=nullptr) category->commands.AddTail(ids.GetNext(pos));
    static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis)->m_lstCustomCategories.AddTail(category);
}

// Symbol: ?CreateObject@CMFCRibbonCustomizePropertyPage@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonCustomizePropertyPage__SAPEAVCObject__XZ() {
    // Retail 0xf9880. The factory passes a null ribbon to the public constructor.
    void* storage=impl___2_YAPEAX_K_Z(0x1cd0);
    if(!storage) return nullptr;
    try { return impl___0CMFCRibbonCustomizePropertyPage__QEAA_PEAVCMFCRibbonBar___Z(storage,nullptr); }
    catch(...) { impl___3_YAXPEAX_Z(storage); throw; }
}

// Symbol: ?DoDataExchange@CMFCRibbonCustomizePropertyPage@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCRibbonCustomizePropertyPage__MEAAXPEAVCDataExchange___Z(
    void* pThis, void* pDX) {
    auto* self = static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x42b3, self->m_wndAdd);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x4106, self->m_wndRemove);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x4101, self->m_wndCommandsList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x40d9, self->m_wndCategoryCombo);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x42b5, self->m_wndQATList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x4281, self->m_wndUp);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, 0x4282, self->m_wndDown);
    impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(pDX, 0x40d9, &self->m_nCategory);
    impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(pDX, 0x42b6, &self->m_bQAToolbarOnBottom);
}

// Symbol: ?MoveItem@CMFCRibbonCustomizePropertyPage@@IEAAXH@Z
extern "C" void MS_ABI impl__MoveItem_CMFCRibbonCustomizePropertyPage__IEAAXH_Z(
    void* pThis, int bMoveUp) {
    // Retail 0xfa620.
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    void* list=self->m_wndQATList;
    int index=static_cast<int>(Msg(list,LB_GETCURSEL));
    CString text;
    impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(static_cast<CListBox*>(list),index,&text);
    LPARAM item=Msg(list,LB_GETITEMDATA,index);
    Msg(list,LB_DELETESTRING,index);
    index=static_cast<int>(Msg(list,LB_INSERTSTRING,index+(bMoveUp?-1:1),reinterpret_cast<LPARAM>(text.GetString())));
    Msg(list,LB_SETITEMDATA,index,item);
    Msg(list,LB_SETCURSEL,index);
    impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
}

// Symbol: ?OnAdd@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void* pThis) {
    // Retail 0xf9d50.
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    void* selected=impl__GetSelected_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__XZ(self->m_wndCommandsList);
    if(!selected || !impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(self->m_wndQATList,selected,TRUE,FALSE)) return;
    int index=static_cast<int>(Msg(self->m_wndCommandsList,LB_GETCURSEL));
    if(index<Msg(self->m_wndCommandsList,LB_GETCOUNT)-1) Msg(self->m_wndCommandsList,LB_SETCURSEL,index+1);
    impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
    impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
}

// Symbol: ?OnCustomizeKeyboard@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis) {
    // Retail 0xfa8d0.
    alignas(8) unsigned char dialog[0xa30];
    impl___0CMFCRibbonKeyboardCustomizeDialog__QEAA_PEAVCMFCRibbonBar__PEAVCWnd___Z(dialog,static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis)->m_pRibbonBar,pThis);
    try { impl__DoModal_CDialog__UEAA_JXZ(reinterpret_cast<CDialog*>(dialog)); }
    catch(...) { impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(dialog); throw; }
    impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(dialog);
}

// Symbol: ?OnDown@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void* pThis) {
    impl__MoveItem_CMFCRibbonCustomizePropertyPage__IEAAXH_Z(pThis, 0);
}

// Symbol: ?OnInitDialog@CMFCRibbonCustomizePropertyPage@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCRibbonCustomizePropertyPage__MEAAHXZ(void* pThis) {
    // Retail 0xfa100.
    impl__OnInitDialog_CMFCPropertyPage__MEAAHXZ(pThis);
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(W(pThis)->m_hWnd));
    if(parent && openmfc::ribbon_side::IsKindOf(parent,"CMFCRibbonCustomizeDialog")) {
        int length=::GetWindowTextLengthW(W(pThis)->m_hWnd);
        std::vector<wchar_t> text(length+1);
        ::GetWindowTextW(W(pThis)->m_hWnd,text.data(),length+1);
        ::SetWindowTextW(parent->m_hWnd,text.data());
    }
    impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(self->m_wndUp,0x18,0,0);
    impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(self->m_wndDown,0xd,0,0);
    void* combo=self->m_wndCategoryCombo;
    auto add=[&](const wchar_t* name,void* data) {
        int index=static_cast<int>(Msg(combo,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(name)));
        Msg(combo,CB_SETITEMDATA,index,reinterpret_cast<LPARAM>(data));
    };
    auto pos=self->m_lstCustomCategories.GetHeadPosition();
    while(pos!=nullptr) { auto* category=self->m_lstCustomCategories.GetNext(pos); add(category->name,category); }
    if(Msg(combo,CB_GETCOUNT)>0) add(L"----------",nullptr);
    auto* bar=self->m_pRibbonBar;
    if(bar->m_pMainCategory) { add(bar->m_pMainCategory->m_strName,bar->m_pMainCategory); add(L"----------",nullptr); }
    bool context=false;
    for(auto* category:openmfc::ribbon::Array(bar->m_arCategories)) {
        if(category->m_uiContextID) context=true;
        else add(category->m_strName,category);
    }
    if(context) {
        add(L"----------",nullptr);
        for(auto* category:openmfc::ribbon::Array(bar->m_arCategories)) if(category->m_uiContextID) {
            CString name,contextName;
            if(impl__GetContextName_CMFCRibbonBar__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(bar,category->m_uiContextID,contextName)) name=contextName+L" | "+category->m_strName;
            else name=category->m_strName;
            add(name,category);
        }
    }
    if(Msg(combo,CB_GETCOUNT)>0) {
        self->m_nCategory=0;
        impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),FALSE);
        impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
    }
    CList<UINT,UINT> commands;
    impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(bar->m_QAToolbar,&commands);
    impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(self->m_wndQATList,&commands,FALSE);
    impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
    return TRUE;
}

// Symbol: ?OnOK@CMFCRibbonCustomizePropertyPage@@UEAAXXZ
extern "C" void MS_ABI impl__OnOK_CMFCRibbonCustomizePropertyPage__UEAAXXZ(void* pThis) {
    // Retail 0xfa760.
    impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),TRUE);
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    CList<UINT,UINT> commands;
    for(int i=0;i<Msg(self->m_wndQATList,LB_GETCOUNT);++i) {
        auto* element=reinterpret_cast<CMFCRibbonBaseElement*>(Msg(self->m_wndQATList,LB_GETITEMDATA,i));
        commands.AddTail(element->m_nID);
    }
    auto* bar=self->m_pRibbonBar;
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(bar->m_QAToolbar,Field<void*>(bar->m_QAToolbar,0xd8),&commands,nullptr);
    bar->m_bQuickAccessToolbarOnTop=!self->m_bQAToolbarOnBottom;
    openmfc::detail::FrameSlotCall<0x430>(bar);
    auto* frame=impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar);
    if(frame && frame->m_hWnd) {
        openmfc::detail::FrameSlotCall<0x300>(frame,TRUE);
        ::RedrawWindow(frame->m_hWnd,nullptr,nullptr,0x105);
    }
}

// Symbol: ?OnRemove@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void* pThis) {
    auto* self = static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    auto* qatList = reinterpret_cast<CListBox*>(self->m_wndQATList);
    const int selection = impl__GetCurSel_CListBox__QEBAHXZ(qatList);
    // Retail 0xf9e00.
    if (selection >= 0) {
        Msg(qatList,LB_DELETESTRING,selection);
        int count = impl__GetCount_CListBox__QEBAHXZ(qatList);
        int next = selection;
        if (selection >= count - 1) {
            count = impl__GetCount_CListBox__QEBAHXZ(qatList);
            next = count - 1;
        }
        if (next >= 0) impl__SetCurSel_CListBox__QEAAHH_Z(qatList, next);
    }
    impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
    impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
}

// Symbol: ?OnSelchangeCommandsList@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis) {
    auto* self = static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    void* selected = impl__GetSelected_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__XZ(
        self->m_wndCommandsList);
    int enableAdd = FALSE;
    if (selected != nullptr) {
        const unsigned int commandId =
            static_cast<const CMFCRibbonBaseElement*>(selected)->m_nID;
        enableAdd = commandId == 0 ||
            impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(
                self->m_wndQATList, commandId) < 0;
    }
    impl__EnableWindow_CWnd__QEAAHH_Z(
        reinterpret_cast<CWnd*>(self->m_wndAdd), enableAdd);
}

// Symbol: ?OnSelchangeQATCommands@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis) {
    auto* self = static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    auto* qatList = reinterpret_cast<CListBox*>(self->m_wndQATList);
    const int selection = impl__GetCurSel_CListBox__QEBAHXZ(qatList);
    const int count = impl__GetCount_CListBox__QEBAHXZ(qatList);
    impl__EnableWindow_CWnd__QEAAHH_Z(
        reinterpret_cast<CWnd*>(self->m_wndUp), selection > 0);
    impl__EnableWindow_CWnd__QEAAHH_Z(
        reinterpret_cast<CWnd*>(self->m_wndDown), selection < count - 1);
    impl__EnableWindow_CWnd__QEAAHH_Z(
        reinterpret_cast<CWnd*>(self->m_wndRemove), selection >= 0);
}

// Symbol: ?OnSelendokCategoryCombo@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ(
    void* pThis) {
    // Retail 0xf9c70.
    impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),TRUE);
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    void* data=reinterpret_cast<void*>(Msg(self->m_wndCategoryCombo,CB_GETITEMDATA,self->m_nCategory));
    if(!data) {
        if(self->m_nCategory!=Msg(self->m_wndCategoryCombo,CB_GETCOUNT)-1) {
            ++self->m_nCategory;
            impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),FALSE);
        }
        return;
    }
    if(openmfc::ribbon_side::IsKindOf(data,"CMFCRibbonCustomizeCategory"))
        impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(self->m_wndCommandsList,&static_cast<CustomCategory*>(data)->commands,FALSE);
    else if(openmfc::ribbon_side::IsKindOf(data,"CMFCRibbonCategory"))
        impl__FillFromCategory_CMFCRibbonCommandsListBox__QEAAXPEAVCMFCRibbonCategory___Z(self->m_wndCommandsList,data);
    else return;
    impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ(pThis);
}

// Symbol: ?OnToolbarReset@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void* pThis) {
    // Retail 0xf9ee0: Remove (0x12370) is called twice with the apostrophe character.
    CString prompt,format;
    Ensure(Load(format,0x3eef));
    prompt.Format(format.GetString(),L""); // CString::Format(UINT, ...) at 0x66db0.
    prompt.Remove(L'\'');
    prompt.Remove(L'\'');
    if(impl__AfxMessageBox__YAHPEB_WII_Z(prompt,0x31,0)!=IDOK) return;
    auto* self=static_cast<S_CMFCRibbonCustomizePropertyPage*>(pThis);
    CList<UINT,UINT> commands;
    impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(self->m_pRibbonBar->m_QAToolbar,&commands);
    impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(self->m_wndQATList,&commands,FALSE);
}

// Symbol: ?OnUp@CMFCRibbonCustomizePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ(void* pThis) {
    impl__MoveItem_CMFCRibbonCustomizePropertyPage__IEAAXH_Z(pThis, 1);
}
