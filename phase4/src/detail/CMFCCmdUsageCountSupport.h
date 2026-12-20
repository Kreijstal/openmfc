#pragma once
#include "openmfc/afxmfc.h"
#include <cstdint>

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

extern "C" std::uint32_t impl__m_nStartCount_CMFCCmdUsageCount__1IA;
extern "C" std::uint32_t impl__m_nMinUsagePercentage_CMFCCmdUsageCount__1IA;

namespace openmfc::detail {
struct CommandUsageCount : public CObject {
    static bool Trackable(UINT id);
    void Serialize(CArchive& archive) override;
    void Reset() {
        counts.Clear();
        total = 0;
    }
    ButtonIndexMap counts;
    UINT total = 0;
};

static_assert(offsetof(CommandUsageCount, counts) == 8);
static_assert(offsetof(CommandUsageCount, total) == 0x40);
static_assert(sizeof(CommandUsageCount) == 0x48);
}
