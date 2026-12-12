#pragma once
#include "openmfc/afxmfc.h"
#include "detail/RetailControlDispatch.h"
#include <cstddef>

// Retail member views from layout.py (MSVC x64), including fields absent
// from the public OpenMFC declarations.
struct VisualTabState {
    unsigned char prefix[0xf8]; int location;
    unsigned char gap[0x1fc-0xfc]; BOOL dialog;
};
static_assert(offsetof(VisualTabState,location)==0xf8);
static_assert(offsetof(VisualTabState,dialog)==0x1fc);
struct VisualAutoHideState {
    unsigned char prefix[0x14]; DWORD alignment;
    unsigned char gap[0x30-0x18]; CWnd* parent;
};
static_assert(offsetof(VisualAutoHideState,alignment)==0x14);
static_assert(offsetof(VisualAutoHideState,parent)==0x30);
struct VisualPaneState { unsigned char prefix[0x1b4]; BOOL active; };
static_assert(offsetof(VisualPaneState,active)==0x1b4);
struct VisualCustomizeState {
    unsigned char prefix[0x128]; int command; CSize extra;
    unsigned char gap[0x140-0x134]; CWnd* toolbar;
    BOOL empty, defaultDraw, pipeStyle, onRebar;
    unsigned char gap2[0x178-0x158]; INT_PTR invisibleCount;
};
static_assert(offsetof(VisualCustomizeState,command)==0x128);
static_assert(offsetof(VisualCustomizeState,extra)==0x12c);
static_assert(offsetof(VisualCustomizeState,toolbar)==0x140);
static_assert(offsetof(VisualCustomizeState,defaultDraw)==0x14c);
static_assert(offsetof(VisualCustomizeState,pipeStyle)==0x150);
static_assert(offsetof(VisualCustomizeState,onRebar)==0x154);
static_assert(offsetof(VisualCustomizeState,invisibleCount)==0x178);
struct VisualRibbonPopupState {
    unsigned char prefix[0x1428]; BOOL menuMode; BOOL defaultMenuLook;
    BOOL qat; BOOL customize; BOOL floaty;
    unsigned char gap[0x1560-0x143c]; void* panel;
    unsigned char gap2[0x1580-0x1568]; void* category;
};
static_assert(offsetof(VisualRibbonPopupState,menuMode)==0x1428);
static_assert(offsetof(VisualRibbonPopupState,qat)==0x1430);
static_assert(offsetof(VisualRibbonPopupState,floaty)==0x1438);
static_assert(offsetof(VisualRibbonPopupState,panel)==0x1560);
static_assert(offsetof(VisualRibbonPopupState,category)==0x1580);
struct VisualCaptionButtonState {
    void* vtable; BOOL pushed,focused,hidden,enabled,dropped,left;
    UINT hit; COLORREF foreground; CPoint point; CWnd* miniFrame;
};
static_assert(offsetof(VisualCaptionButtonState,pushed)==8);
static_assert(offsetof(VisualCaptionButtonState,focused)==0xc);
static_assert(offsetof(VisualCaptionButtonState,hit)==0x20);
struct VisualListNode { VisualListNode* next; VisualListNode* prev; void* data; };
struct VisualListState { void* vtable; VisualListNode* head; };
static_assert(offsetof(VisualListState,head)==8);
static_assert(offsetof(VisualListNode,data)==0x10);
struct VisualFrameState { unsigned char prefix[0x370]; CMFCRibbonBar* ribbon; };
struct VisualMDIFrameState { unsigned char prefix[0x710]; CMFCRibbonBar* ribbon; };
static_assert(offsetof(VisualFrameState,ribbon)==0x370);
static_assert(offsetof(VisualMDIFrameState,ribbon)==0x710);
struct VisualModuleThreadState { void* previous; void* thread; };
static_assert(offsetof(VisualModuleThreadState,thread)==8);

struct VisualImagesState {
    void* vtable; int count; unsigned char gap[0x68-0xc];
    CSize imageSize; unsigned char gap2[0xa0-0x70]; HBITMAP bitmap;
};
static_assert(offsetof(VisualImagesState,count)==8);
static_assert(offsetof(VisualImagesState,imageSize)==0x68);
static_assert(offsetof(VisualImagesState,bitmap)==0xa0);
inline const VisualImagesState& VisualImages(const CMFCToolBarImages& images) {
    return reinterpret_cast<const VisualImagesState&>(images);
}
