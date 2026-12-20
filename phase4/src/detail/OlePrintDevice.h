#pragma once
#include "openmfc/afxole.h"
#include <cstring>
#include <cwchar>
#include <memory>

namespace openmfc::detail::storage {
struct FreeTargetDevice {
    void operator()(DVTARGETDEVICE* device) const { ::CoTaskMemFree(device); }
};
using TargetDevice = std::unique_ptr<DVTARGETDEVICE, FreeTargetDevice>;

// DEVNAMES offsets are in WCHARs, DVTARGETDEVICE offsets are in bytes.
// Keep both PRINTDLG handles locked while copying all driver data.
inline TargetDevice PrintTarget(const PRINTDLGW* dialog) {
    if (!dialog || !dialog->hDevNames || !dialog->hDevMode) return {};
    struct Locked {
        HGLOBAL handle;
        void* data;
        explicit Locked(HGLOBAL h) : handle(h), data(::GlobalLock(h)) {}
        ~Locked() { if (data) ::GlobalUnlock(handle); }
    } names(dialog->hDevNames), mode(dialog->hDevMode);
    const auto* dn = static_cast<const DEVNAMES*>(names.data);
    const auto* dm = static_cast<const DEVMODEW*>(mode.data);
    const auto nameBytes = ::GlobalSize(names.handle);
    const auto modeBytes = ::GlobalSize(mode.handle);
    if (!dn || !dm || nameBytes < sizeof(*dn) || modeBytes < offsetof(DEVMODEW, dmFields))
        return {};
    const size_t modeLength = size_t(dm->dmSize) + dm->dmDriverExtra;
    if (dm->dmSize < offsetof(DEVMODEW, dmFields) || modeLength > modeBytes) return {};
    const auto* base = static_cast<const wchar_t*>(names.data);
    const WORD offsets[] = {dn->wDriverOffset, dn->wDeviceOffset, dn->wOutputOffset};
    const size_t count = nameBytes / sizeof(*base);
    size_t cursor = sizeof(DVTARGETDEVICE);
    WORD positions[4];
    for (size_t i = 0; i < 3; ++i) {
        const auto start = offsets[i];
        if (start < sizeof(DEVNAMES) / sizeof(*base) || start >= count) return {};
        const auto* end = std::wmemchr(base + start, 0, count - start);
        if (!end) return {};
        positions[i] = static_cast<WORD>(cursor);
        cursor += (end - (base + start) + 1) * sizeof(*base);
        if (cursor > USHRT_MAX) return {};
    }
    positions[3] = static_cast<WORD>(cursor);
    TargetDevice target(static_cast<DVTARGETDEVICE*>(::CoTaskMemAlloc(cursor + modeLength)));
    if (!target) return {};
    std::memset(target.get(), 0, sizeof(*target));
    target->tdSize = static_cast<DWORD>(cursor + modeLength);
    target->tdDriverNameOffset = positions[0];
    target->tdDeviceNameOffset = positions[1];
    target->tdPortNameOffset = positions[2];
    target->tdExtDevmodeOffset = positions[3];
    auto* bytes = reinterpret_cast<BYTE*>(target.get());
    for (size_t i = 0; i < 3; ++i)
        std::memcpy(bytes + positions[i], base + offsets[i], positions[i + 1] - positions[i]);
    std::memcpy(bytes + cursor, dm, modeLength);
    return target;
}
}
