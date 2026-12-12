#pragma once
#include "openmfc/afxmfc.h"
// The external tables contain retail slot order, including header-only virtuals.
extern void* const g_retailVft_CMFCBaseVisualManager[];
extern void* const g_retailVft_CMFCVisualManager[];
extern void* const g_retailVft_CMFCVisualManagerOfficeXP[];
extern void* const g_retailVft_CMFCVisualManagerOffice2003[];
extern void* const g_retailVft_CMFCVisualManagerOffice2007[];
extern void* const g_retailVft_CMFCVisualManagerVS2005[];
extern void* const g_retailVft_CMFCVisualManagerVS2008[];
extern void* const g_retailVft_CMFCVisualManagerWindows[];
extern void* const g_retailVft_CMFCVisualManagerWindows7[];
extern void* const g_retailVft_CMFCControlRenderer[];
extern void* const g_retailVft_CAnimationVariable[];
BOOL Visual2007Valid(CMFCVisualManagerOffice2007* manager);
BOOL VisualDwmCompositionEnabled();
template<class T> inline void InstallVisualVtable(T* p, void* const* table) {
    *reinterpret_cast<void* const**>(p) = table;
}
