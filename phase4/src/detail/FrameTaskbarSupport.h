#pragma once
#include "openmfc/afxmfc.h"
#include <cstddef>
namespace openmfc::detail {
// CMDITabProxyWnd's only member follows its CWnd base (retail ctor 0x86bb0).
struct TaskbarProxyView { unsigned char base[0xe8]; CMDIChildWndEx* child; };
static_assert(offsetof(TaskbarProxyView, child) == sizeof(CWnd));
static_assert(sizeof(TaskbarProxyView) == sizeof(CMDIChildWndEx::m_tabProxyWnd));
// CFrameWnd::m_strTitle: retail header, SetTaskbarTabText RVA 0x8482a.
struct TaskbarFrameTitleView { unsigned char base[0x198]; CString title; };
static_assert(offsetof(TaskbarFrameTitleView, title) == 0x198);
}
