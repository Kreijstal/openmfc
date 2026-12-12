#define OPENMFC_APPCORE_IMPL
#include "OleDialogNavigationSupport.h"
#include "OleDialogAbi.h"
extern "C" CWnd* impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
namespace openmfc { namespace detail { namespace occ {
HWND Handle(const COleControlSiteOrWnd* record) {return record?(record->m_pSite?record->m_pSite->m_hWnd:record->m_hWnd):nullptr;}
DWORD Style(const COleControlSiteOrWnd* record) {
    return record->m_pSite?ole_dialog_abi::Call<32,DWORD>(record->m_pSite):DWORD(::GetWindowLongW(record->m_hWnd,GWL_STYLE)); // 0x2a9e10
}
CPtrList::POSITION FocusPosition(const CWnd* window) {
    // Retail 0x2aa030: a windowless focus site also identifies the list node.
    auto* container=window->m_pCtrlCont;
    if(container) {
        auto pos=container->m_listSitesOrWnds.GetHeadPosition();
        while(pos!=nullptr) {
            auto current=pos;auto* record=static_cast<COleControlSiteOrWnd*>(container->m_listSitesOrWnds.GetNext(pos));
            HWND handle=Handle(record);
            if((handle && handle==::GetFocus()) || (record->m_pSite && record->m_pSite==container->m_pSiteFocus))return current;
        }
    }
    return nullptr;
}
COleControlSiteOrWnd* FindRecord(const CWnd* window,const CWnd* control) {
    // Retail _AfxFindSiteOrWnd 0x241b10.
    auto* container=window->m_pCtrlCont;if(!container)return nullptr;
    auto pos=container->m_listSitesOrWnds.GetHeadPosition();
    while(pos!=nullptr) {
        auto* record=static_cast<COleControlSiteOrWnd*>(container->m_listSitesOrWnds.GetNext(pos));
        if((record->m_pSite && record->m_pSite->m_hWnd==control->m_hWnd) || record->m_hWnd==control->m_hWnd)return record;
    }
    return nullptr;
}
COleControlSiteOrWnd* NextTab(const CWnd* window,COleControlSiteOrWnd* start,BOOL backward) {
    // Retail 0x2a9e40 lets USER32 handle visible enabled control-parent children.
    auto* container=window->m_pCtrlCont;if(!container)return nullptr;
    if(!(window->m_nFlags&0x800)) {
        for(HWND child=::GetWindow(window->m_hWnd,GW_CHILD);child;child=::GetWindow(child,GW_HWNDNEXT))
            if((::GetWindowLongW(child,GWL_EXSTYLE)&WS_EX_CONTROLPARENT) &&
               (::GetWindowLongW(child,GWL_STYLE)&(WS_VISIBLE|WS_DISABLED))==WS_VISIBLE)return nullptr;
    }
    auto& list=container->m_listSitesOrWnds;
    auto first=backward?list.GetTailPosition():list.GetHeadPosition();auto pos=first;
    COleControlSiteOrWnd* current=nullptr;
    auto advance=[&](){return static_cast<COleControlSiteOrWnd*>(backward?list.GetPrev(pos):list.GetNext(pos));};
    while(pos!=nullptr) {
        current=advance();
        if(start?current==start:((Handle(current) && Handle(current)==::GetFocus()) ||
            (current->m_pSite && current->m_pSite==container->m_pSiteFocus)))break;
        current=nullptr;
    }
    if(!current)return nullptr;
    for(;;) {
        if(pos==nullptr)pos=first;
        auto* next=advance();DWORD style=Style(next);
        if(next==current || (style&(WS_VISIBLE|WS_DISABLED|WS_TABSTOP))==(WS_VISIBLE|WS_TABSTOP))return next;
    }
}
COleControlSiteOrWnd* NextGroup(const CWnd* window,COleControlSiteOrWnd* start,BOOL backward) {
    // Retail 0x2aa0b0 / 0x2aa1b0: wrap inside the current WS_GROUP boundary.
    auto* container=window->m_pCtrlCont;if(!container)return nullptr;
    auto& list=container->m_listSitesOrWnds;
    auto origin=start?list.Find(start):FocusPosition(window);
    if(origin==nullptr)return nullptr;
    auto pos=origin;bool wrapped=false;
    for(;;) {
        bool wrap=false;
        if(backward) {
            if(pos!=nullptr && !(Style(static_cast<COleControlSiteOrWnd*>(list.GetAt(pos)))&WS_GROUP) && pos.pNode->pPrev)pos.pNode=pos.pNode->pPrev;
            else wrap=true;
        } else {
            if(pos!=nullptr && pos.pNode->pNext) {
                pos.pNode=pos.pNode->pNext;
                wrap=(Style(static_cast<COleControlSiteOrWnd*>(list.GetAt(pos)))&WS_GROUP)!=0;
            } else wrap=true;
        }
        if(wrap) {
            pos=origin;
            if(backward) {
                auto scan=origin;scan.pNode=scan.pNode->pNext;
                while(scan!=nullptr) {
                    if(Style(static_cast<COleControlSiteOrWnd*>(list.GetAt(scan)))&WS_GROUP)break;
                    scan.pNode=scan.pNode->pNext;
                    if(pos!=nullptr)pos.pNode=pos.pNode->pNext;
                }
            } else {
                auto scan=origin,last=origin;
                while(scan!=nullptr && !(Style(static_cast<COleControlSiteOrWnd*>(list.GetAt(scan)))&WS_GROUP)) {
                    last=pos;pos.pNode=scan.pNode->pPrev;scan=pos;
                }
                if(pos==nullptr)pos=last;
            }
            if(pos==nullptr || wrapped)return static_cast<COleControlSiteOrWnd*>(list.GetAt(origin));
            wrapped=true;
        }
        auto* record=static_cast<COleControlSiteOrWnd*>(list.GetAt(pos));
        if(record->m_hWnd && (::SendMessageW(record->m_hWnd,WM_GETDLGCODE,0,0)&DLGC_STATIC))continue;
        if((Style(record)&(WS_VISIBLE|WS_DISABLED))==WS_VISIBLE)return record;
    }
}
void RemoveRadioCheck(const CWnd* window,const COleControlSiteOrWnd* record) {
    // Retail 0x2aa2c0 clears the first checked auto-radio in the group.
    auto* container=window->m_pCtrlCont;if(!container || !record)return;
    auto clear=[](const COleControlSiteOrWnd* entry) {
        if(entry->m_bAutoRadioButton && ::SendMessageW(entry->m_hWnd,BM_GETCHECK,0,0)==BST_CHECKED) {
            ::SendMessageW(entry->m_hWnd,BM_SETCHECK,BST_UNCHECKED,0);return true;
        }return false;
    };
    if(clear(record))return;
    auto& list=container->m_listSitesOrWnds;auto origin=list.Find(const_cast<COleControlSiteOrWnd*>(record));
    if(origin==nullptr)AfxThrowInvalidArgException();
    auto pos=origin;pos.pNode=pos.pNode->pNext;
    while(pos!=nullptr) {
        auto* entry=static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        if(Style(entry)&WS_GROUP)break;
        if(clear(entry))return;
    }
    pos=origin;pos.pNode=pos.pNode->pPrev;
    while(pos!=nullptr) {
        auto* entry=static_cast<COleControlSiteOrWnd*>(list.GetPrev(pos));
        if(clear(entry))return;
        if(Style(entry)&WS_GROUP)break;
    }
}
CWnd* TopChild(CWnd* root,CWnd* child) {
    // Retail 0x241914 stops at a control-parent boundary.
    CWnd* last=nullptr;
    while(child && (DWORD(::GetWindowLongW(child->m_hWnd,GWL_STYLE))&(WS_CHILD|WS_POPUP))==WS_CHILD && child!=root) {
        last=child;child=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(child->m_hWnd));
        if(!child || (::GetWindowLongW(child->m_hWnd,GWL_EXSTYLE)&WS_EX_CONTROLPARENT))break;
    }
    return last;
}
CWnd* NextWindow(CWnd* root,CWnd* start,UINT flags) {
    // Retail 0x241990 recursively visits control-parent children.
    CWnd* current=start;
    if(current) {
        HWND next=::GetWindow(current->m_hWnd,GW_HWNDNEXT);
        while(!next) {
            current=TopChild(root,impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(current->m_hWnd)));
            if(!current || current==root)break;
            next=::GetWindow(current->m_hWnd,GW_HWNDNEXT);
        }
        current=next?impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(next):nullptr;
    }
    if(!current)current=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetTopWindow(root->m_hWnd));
    if(!current)return root;
    if(::GetWindowLongW(current->m_hWnd,GWL_EXSTYLE)&WS_EX_CONTROLPARENT) {
        bool enabled=current->m_pCtrlSite?ole_dialog_abi::Call<43,BOOL>(current->m_pCtrlSite)!=FALSE : ::IsWindowEnabled(current->m_hWnd)!=FALSE;
        if(((flags&1) && !::IsWindowVisible(current->m_hWnd)) || ((flags&2) && !enabled)) {
            if(current==start)return nullptr;
            return NextWindow(root,current,flags);
        }
        return NextWindow(current,nullptr,flags);
    }
    return current;
}
} } }

extern "C" CWnd* impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(const CWnd*,int);
extern "C" void* impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" DWORD impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(CWnd*);
extern "C" void impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(CWnd*,int);
extern "C" void impl__UIActivateControl_COccManager__KAXPEAVCWnd___Z(CWnd*);
extern "C" void impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(CWnd*,CWnd*);
extern "C" int impl__IsLabelControl_COccManager__SAHPEAUCOleControlSiteOrWnd___Z(COleControlSiteOrWnd*);
extern "C" int impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(COleControlSite*,MSG*);
extern "C" void impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(COleControlSite*,MSG*);
namespace openmfc { namespace detail { namespace occ {
namespace {
CWnd* Window(HWND handle) {return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(handle);}
bool Enabled(CWnd* window) {
    return window->m_pCtrlSite?ole_dialog_abi::Call<43,BOOL>(window->m_pCtrlSite)!=FALSE : ::IsWindowEnabled(window->m_hWnd)!=FALSE;
}
int ControlID(CWnd* window) {
    return window->m_pCtrlSite?ole_dialog_abi::Call<38,int>(window->m_pCtrlSite) : ::GetDlgCtrlID(window->m_hWnd);
}
bool Enabled(COleControlSiteOrWnd* record) {
    HWND handle=Handle(record);
    return handle?::IsWindowEnabled(handle)!=FALSE : !(Style(record)&WS_DISABLED);
}
UINT DefaultID(CWnd* root) {
    // Retail 0x241f60.
    LRESULT result=::SendMessageW(root->m_hWnd,DM_GETDEFID,0,0);
    return HIWORD(result)==DC_HASDEFID?LOWORD(result):IDOK;
}
CWnd* FindChild(CWnd* root,int id) {
    // Retail 0x241d9c also searches nested control-parent windows.
    if(auto* child=impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(root,id))return child;
    CWnd* first=NextWindow(root,nullptr,1);if(!first || first==root)return nullptr;
    CWnd* child=first;
    do {
        if(ControlID(child)==id)return child;
        child=NextWindow(root,child,1);
    }while(child && child!=first);
    return nullptr;
}
void ClearDefaultButtons(CWnd* root,CWnd* start) {
    // Retail 0x241ed4.
    CWnd* first=start && !(::GetWindowLongW(start->m_hWnd,GWL_EXSTYLE)&WS_EX_CONTROLPARENT)?TopChild(root,start):NextWindow(root,nullptr,3);
    if(!first)return;
    CWnd* current=first;
    do {
        impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(current,FALSE);
        current=NextWindow(root,current,0);
    }while(current && current!=first);
}
void SetFocus(CWnd* window) {
    // Retail 0x2418c8 selects the contents of edit controls before focusing.
    if(::SendMessageW(window->m_hWnd,WM_GETDLGCODE,0,0)&DLGC_HASSETSEL)
        ::SendMessageW(window->m_hWnd,EM_SETSEL,0,-1);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(window);
}
COleControlSiteOrWnd* FindMnemonic(CWnd* root,COleControlSiteOrWnd* origin,MSG* message) {
    // Retail 0x242374 first searches the current group, bounded at 60 records.
    auto* current=origin;
    if(HWND handle=Handle(origin)) {
        if(auto* top=TopChild(root,Window(handle)))current=FindRecord(root,top);
    }
    for(int count=0;;) {
        current=NextGroup(root,current,FALSE);
        if(!current || current==origin || ++count>60)break;
        if(current->m_pSite && impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(current->m_pSite,message))return current;
    }
    auto* container=root->m_pCtrlCont;if(!container)return nullptr;
    auto& list=container->m_listSitesOrWnds;auto pos=list.GetHeadPosition();
    if(origin) {
        while(pos!=nullptr)if(list.GetNext(pos)==origin)break;
    } else {
        if(pos==nullptr)AfxThrowInvalidArgException();
        origin=static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
    }
    if(!origin || list.IsEmpty())return nullptr;
    do {
        if(pos==nullptr)pos=list.GetHeadPosition();
        current=static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        if(!current)AfxThrowInvalidArgException();
        if(current->m_pSite && impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(current->m_pSite,message) && Enabled(current))return current;
    }while(current!=origin);
    return nullptr;
}
bool Mnemonic(CWnd* root,CWnd* messageWindow,MSG* message) {
    auto* current=FindRecord(root,messageWindow);
    if(!current && root->m_pCtrlCont) {
        auto pos=FocusPosition(root);
        if(pos!=nullptr)current=static_cast<COleControlSiteOrWnd*>(root->m_pCtrlCont->m_listSitesOrWnds.GetAt(pos));
    }
    COleControlSiteOrWnd* firstDisabled=nullptr;
    for(int retries=0;retries<512;++retries) {
        current=FindMnemonic(root,current,message);if(!current)return false;
        if(impl__IsLabelControl_COccManager__SAHPEAUCOleControlSiteOrWnd___Z(current)) {
            current=NextTab(root,current,FALSE);if(!current)return false;
        }
        if(Enabled(current)) {
            if(!current->m_pSite)return false;
            impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(current->m_pSite,message);return true;
        }
        if(firstDisabled==current)return false;
        if(!firstDisabled)firstDisabled=current;
    }
    return false;
}
}
BOOL DialogMessage(CWnd* root,MSG* message) {
    // Retail 0x241fa0. Early accelerator/eaten-key returns skip focus repair.
    HWND dialogHandle=root?root->m_hWnd:nullptr;
    HWND oldFocusHandle=::GetFocus();CWnd* oldFocus=Window(oldFocusHandle);
    UINT type=message->message;
    if((type-WM_KEYFIRST<=9 || type-WM_MOUSEFIRST<=9) && oldFocus) {
        CWnd* owner=oldFocus;
        while(!owner->m_pCtrlSite) {
            CWnd* parent=Window(::GetParent(owner->m_hWnd));
            if(parent==root)break;
            owner=parent;if(!owner)break;
        }
        auto* site=owner?owner->m_pCtrlSite:nullptr;
        if(site && site->m_pActiveObject && site->m_pActiveObject->TranslateAccelerator(message)==S_OK)return TRUE;
        if(type-WM_KEYFIRST<=2 && site) {
            WORD key=LOWORD(message->wParam);
            if((key==VK_RETURN && (site->m_ctlInfo.dwFlags&CTRLINFO_EATS_RETURN)) ||
               (key==VK_ESCAPE && (site->m_ctlInfo.dwFlags&CTRLINFO_EATS_ESCAPE)))return FALSE;
        }
    }
    CWnd* messageWindow=Window(message->hwnd);
    auto fallback=[&]() {
        BOOL handled=FALSE;
        if(!(root->m_nFlags&0x1000)) {
            handled=::IsDialogMessageW(root->m_hWnd,message);
            if(handled && Window(::GetFocus())!=oldFocus)
                impl__UIActivateControl_COccManager__KAXPEAVCWnd___Z(Window(::GetFocus()));
        }
        return handled;
    };
    bool immediateReturn=false;
    auto process=[&]() -> BOOL {
        auto code=[&](CWnd* window) -> LRESULT {
            return window?::SendMessageW(window->m_hWnd,WM_GETDLGCODE,message->wParam,reinterpret_cast<LPARAM>(message)):0;
        };
        WORD key=LOWORD(message->wParam);
        if(type==WM_KEYDOWN) {
            LRESULT dlgCode=code(messageWindow);
            if(key==VK_CANCEL || key==VK_ESCAPE || key==VK_RETURN || key==VK_EXECUTE) {
                CWnd* button=nullptr;
                if(key==VK_CANCEL || key==VK_ESCAPE)button=FindChild(root,IDCANCEL);
                else {
                    if(dlgCode&DLGC_WANTALLKEYS)return fallback();
                    if(impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(oldFocus)&DLGC_DEFPUSHBUTTON) {
                        button=oldFocus;ControlID(oldFocus);
                    } else button=FindChild(root,DefaultID(root));
                }
                if(!button)return fallback();
                if(!Enabled(button)){::MessageBeep(0);return fallback();}
                if(!button->m_pCtrlSite)return fallback();
                ole_dialog_abi::Call<26,void>(button->m_pCtrlSite,DISPID_DOCLICK,WORD(DISPATCH_METHOD),VARTYPE(VT_EMPTY),static_cast<void*>(nullptr),static_cast<const BYTE*>(nullptr),static_cast<char*>(nullptr));
                return TRUE;
            }
            if(key==VK_LEFT || key==VK_UP || key==VK_RIGHT || key==VK_DOWN) {
                if(code(oldFocus)&DLGC_WANTARROWS)return fallback();
                BOOL backward=key==VK_LEFT || key==VK_UP;
                auto* record=NextGroup(root,nullptr,backward);if(!record)return fallback();
                if(record->m_bAutoRadioButton)RemoveRadioCheck(root,record);
                if(record->m_pSite){ole_dialog_abi::Call<45,CWnd*>(record->m_pSite,message);return TRUE;}
                HWND handle=record->m_hWnd;
                if(!handle)handle=::GetNextDlgGroupItem(root->m_hWnd,oldFocus?oldFocus->m_hWnd:nullptr,backward);
                auto* next=Window(handle);if(!next)return fallback();
                root->m_pCtrlCont->m_pSiteFocus=nullptr;SetFocus(next);
                if(record->m_bAutoRadioButton) {
                    int id=::GetWindowLongW(next->m_hWnd,GWL_ID);
                    ::SendMessageW(next->m_hWnd,BM_SETCHECK,BST_CHECKED,0);
                    ::SendMessageW(root->m_hWnd,WM_COMMAND,LOWORD(id),reinterpret_cast<LPARAM>(next->m_hWnd));SetFocus(next);
                }
                return TRUE;
            }
            if(key==VK_TAB) {
                if(dlgCode&DLGC_WANTTAB)return fallback();
                BOOL backward=::GetKeyState(VK_SHIFT)<0;
                auto* record=NextTab(root,nullptr,backward);if(!record)return fallback();
                if(record->m_pSite){ole_dialog_abi::Call<45,CWnd*>(record->m_pSite,message);return TRUE;}
                HWND handle=record->m_hWnd;
                if(!handle)handle=::GetNextDlgTabItem(root->m_hWnd,messageWindow?messageWindow->m_hWnd:nullptr,backward);
                if(auto* next=Window(handle)) {
                    root->m_pCtrlCont->m_pSiteFocus=nullptr;SetFocus(next);
                    impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(oldFocus,next);
                }
                return TRUE;
            }
            return fallback();
        }
        if(type!=WM_CHAR && type!=WM_SYSCHAR)return fallback();
        if(type==WM_SYSCHAR && ((!oldFocus && ::GetKeyState(VK_MENU)>=0) || key==VK_SPACE))return fallback();
        LRESULT dlgCode=code(messageWindow);
        if(type==WM_CHAR && (dlgCode&(DLGC_WANTALLKEYS|DLGC_WANTCHARS)))return fallback();
        if(key==VK_TAB && (dlgCode&DLGC_WANTTAB))return fallback();
        if(key==VK_SPACE){immediateReturn=true;return FALSE;}
        return Mnemonic(root,messageWindow,message)?TRUE:fallback();
    };
    BOOL handled=process();if(immediateReturn)return handled;
    // Retail 0x2421a8 / 0x2428e3 repairs UI activation and the default button.
    if(!::IsWindow(oldFocusHandle))return handled;
    impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(oldFocus,Window(::GetFocus()));
    if(!::IsWindow(dialogHandle))return handled;
    CWnd* focus=Window(::GetFocus());
    if(!::IsChild(root->m_hWnd,focus?focus->m_hWnd:nullptr))return handled;
    DWORD defCode=0;
    if(focus) {
        if(::GetWindowLongW(focus->m_hWnd,GWL_EXSTYLE)&WS_EX_CONTROLPARENT)return handled;
        defCode=impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(focus);
    }
    if(oldFocus==focus) {
        if(!(defCode&DLGC_UNDEFPUSHBUTTON))return handled;
        if(oldFocus) {
            auto* previous=FindChild(root,DefaultID(root));
            if(previous && previous!=focus && (impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(previous)&DLGC_DEFPUSHBUTTON))ClearDefaultButtons(root,previous);
        }
        impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(focus,TRUE);
    } else {
        if((oldFocus && impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(oldFocus)) || (focus && defCode))ClearDefaultButtons(root,focus);
        if(defCode&(DLGC_DEFPUSHBUTTON|DLGC_UNDEFPUSHBUTTON))impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(focus,TRUE);
        else {
            auto* button=FindChild(root,DefaultID(root));
            if((impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(button)&DLGC_UNDEFPUSHBUTTON) && Enabled(button))
                impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(button,TRUE);
        }
    }
    return handled;
}
} } }
