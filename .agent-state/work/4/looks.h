#pragma once
#include "vmrec.h"
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagervs2005.h>
#include <afxvisualmanagervs2008.h>
#include <afxvisualmanagerwindows.h>
#include <afxvisualmanagerwindows7.h>
struct XP : CMFCVisualManagerOfficeXP { XP() : CMFCVisualManagerOfficeXP(TRUE) {} using CMFCVisualManagerOfficeXP::ExtendMenuButton; };
struct O3 : CMFCVisualManagerOffice2003 { }; struct V5 : CMFCVisualManagerVS2005 { }; struct V8 : CMFCVisualManagerVS2008 { }; struct WN : CMFCVisualManagerWindows { WN() : CMFCVisualManagerWindows(TRUE) {} };
inline void Use(CMFCVisualManager* m) { struct Q : CMFCVisualManager { using CMFCVisualManager::m_pVisManager; }; Q::m_pVisManager = m; }
struct Named { const char* n; CMFCVisualManager* m; };
inline std::vector<Named> Looks() { std::vector<Named> v; v.push_back({"xp", new XP}); v.push_back({"2003", new O3}); v.push_back({"vs2005", new V5}); v.push_back({"vs2008", new V8}); return v; }
