#include "detail/CRibbonCategoryScrollSupport.h"
#include "detail/VirtualCall.h"

int OpenMfcScrollRibbonCategory(CMFCRibbonCategory* category, BOOL left) {
    if (!category) return FALSE;
    if (!openmfc::ribbon_side::IsOwnObject(category)) {
        // A category provided by an application can override OnScrollHorz.
        using Scroll = BOOL (*)(void*, BOOL, int);
        return openmfc::ribbon_side::VSlot<Scroll>(category, 0x1d0)(category, left, 0);
    }
    return openmfc::detail::Virtual<58>(impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z)(category, left, 0);
}
