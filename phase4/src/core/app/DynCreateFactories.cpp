// DynCreateFactories — OpenMFC implementation.
// Sources: global_dyncreate_factories.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/SettingsStore.h"

// Symbol: ?CreateObject@CSettingsStore@@SAPEAVCObject@@XZ
extern "C" CObject* __cdecl impl__CreateObject_CSettingsStore__SAPEAVCObject__XZ()
{ return new CSettingsStore; }
