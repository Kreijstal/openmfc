#include "CMFCCmdUsageCountSupport.h"

void openmfc::detail::CommandUsageCount::Serialize(CArchive& archive) {
    if (archive.IsStoring()) archive << total;
    else archive >> total;
    counts.Serialize(archive);
}
