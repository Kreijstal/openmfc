#pragma once
// Shared internals of the former global_oleresidual_rtti.cpp translation unit.
// Definitions live in detail/COleControlModuleSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace colecontrolmodule {} } }
using namespace openmfc::detail::colecontrolmodule;
// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for a batch of OLE/HTML
// residual classes (16 exports, 8 classes).
//
// These are MFC classes with no separately-exported CRuntimeClass data symbol —
// only the two getters are exported. The repo has no class body for them, so each
// gets a file-internal CRuntimeClass descriptor following the repo's IMPLEMENT_*
// convention (the base link is the generated m_pfnGetBaseClass thunk). m_nObjectSize and m_wSchema are the real values read
// from mfc140u.dll (compile against mfc140u.lib, call the exported getter under
// Wine, read the raw descriptor): most are DECLARE_DYNAMIC/DYNCREATE (schema
// 0xFFFF), but CMouseManager and CUserTool are DECLARE_SERIAL and carry real schema
// versions (0x00000001 and 0x80000001 = VERSIONABLE_SCHEMA|1). m_pfnCreateObject is
// left null even for the DYNCREATE/SERIAL classes — OpenMFC has no class body to
// manufacture instances, and null honestly signals "not constructible".
//
// Each the base-class link chains to a descriptor consistent with the base's exported
// GetThisClass: CCmdTarget::classCCmdTarget / CWinApp::classCWinApp (appcore.cpp),
// CObject::classCObject (afx.h), CDialog::classCDialog (dlgcore.cpp), and the
// in-file CDHtmlDialog descriptor. GetRuntimeClass returns the static descriptor
// directly (never pThis->GetRuntimeClass(), which would recurse through this export).
//
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afxwin.h"   // CCmdTarget/CWinApp/CDialog/CObject + CRuntimeClass
#include "openmfc/afxole.h"   // COleControlModule class definition
#include "openmfc/afxdll_.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern CRuntimeClass classCDHtmlDialog;
extern CRuntimeClass classCMultiPageDHtmlDialog;
extern CRuntimeClass classCDocObjectServer;
extern CRuntimeClass classCOleControlModule;
extern CRuntimeClass classCSettingsStore;
extern CRuntimeClass classCMouseManager;
extern CRuntimeClass classCUserTool;

// Two exported getters per class via a macro; the literal "// Symbol:" marker
// lines stay in the source so build_phase4.sh's grep auto-excludes the weak stubs.
#define OR_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }



