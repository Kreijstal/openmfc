#pragma once
#include "openmfc/afxole.h"
namespace openmfc { namespace detail { namespace occ {
HWND Handle(const COleControlSiteOrWnd*);
DWORD Style(const COleControlSiteOrWnd*);
CPtrList::POSITION FocusPosition(const CWnd*);
COleControlSiteOrWnd* FindRecord(const CWnd*,const CWnd*);
COleControlSiteOrWnd* NextTab(const CWnd*,COleControlSiteOrWnd*,BOOL);
COleControlSiteOrWnd* NextGroup(const CWnd*,COleControlSiteOrWnd*,BOOL);
void RemoveRadioCheck(const CWnd*,const COleControlSiteOrWnd*);
CWnd* TopChild(CWnd*,CWnd*);
CWnd* NextWindow(CWnd*,CWnd*,UINT);
BOOL DialogMessage(CWnd*,MSG*);
} } }
