#pragma once
#include "openmfc/afxmfc.h"
#include <windows.h>
#include <cstddef>
#ifndef MS_ABI
#define MS_ABI OPENMFC_MS_ABI
#endif
namespace openmfc { namespace detail { namespace cmfctaskspanetaskgroup {
using S_Cmfctaskspanetaskgroup = CMFCTasksPaneTaskGroup;
} } }
using namespace openmfc::detail::cmfctaskspanetaskgroup;
