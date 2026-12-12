#pragma once
#include <mutex>
namespace openmfc::ribbon_state {
inline std::mutex& RibbonMutex() { static std::mutex mutex; return mutex; }
}
