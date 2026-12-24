#pragma once
#include "dock.h"
extern "C" {
void P_OffsetFromRect(CDockingPanesRow*, const CRect&, CPoint&, bool) __asm__("?OffsetFromRect@CDockingPanesRow@@AEAAXAEBVCRect@@AEAVCPoint@@_N@Z");
BOOL P_IsEnough(CDockingPanesRow*, CPane*, bool, int&) __asm__("?IsEnoughSpaceToMove@CDockingPanesRow@@AEAAHPEAVCPane@@_NAEAH@Z");
void P_MoveTrailing(CDockingPanesRow*, POSITION, POINT, bool, CPane*, HDWP&) __asm__("?MoveTrailingPanes@CDockingPanesRow@@AEAAXPEAU__POSITION@@VCPoint@@_NPEAVCPane@@AEAPEAX@Z");
void P_Resolve(CDockingPanesRow*, CPane*, bool, HDWP&) __asm__("?ResolveIntersection@CDockingPanesRow@@AEAAXPEAVCPane@@_NAEAPEAX@Z");
int P_OutOfBounds(CDockingPanesRow*, CPane*, BOOL) __asm__("?GetOutOfBoundsOffset@CDockingPanesRow@@AEAAHPEAVCPane@@H@Z");
void P_Shift(CDockingPanesRow*, CPane*, int, BOOL) __asm__("?ShiftPanes@CDockingPanesRow@@AEAAXPEAVCPane@@HH@Z");
}
