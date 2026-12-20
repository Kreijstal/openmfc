#include "ManualThunksSupport.h"

namespace openmfc { namespace detail { namespace manualthunks {
std::mutex g_manualThunkStateMutex;
std::unordered_map<void*, int> g_dataSourceControlState;
} } }
