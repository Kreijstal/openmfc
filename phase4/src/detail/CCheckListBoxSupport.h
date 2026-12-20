#pragma once

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include <oleacc.h>

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

namespace openmfc::detail::checklist {
// The control stores a pointer to this record in LB_SETITEMDATA. The public
// messages expose only the user value. The list box moves the record when
// a sorted insertion or a deletion changes its index.
struct Item {
    int check = 0;
    BOOL enabled = TRUE;
    DWORD_PTR userData = 0;
};
static_assert(sizeof(Item) == 16 && offsetof(Item, userData) == 8);
Item* Lookup(CCheckListBox& box, DWORD_PTR data);
Item* At(CCheckListBox& box, int index, bool create = false);
DWORD_PTR UserData(CCheckListBox& box, DWORD_PTR data);
LRESULT Add(CCheckListBox& box, UINT message, WPARAM wp, LPARAM lp);
LRESULT Find(CCheckListBox& box, UINT message, WPARAM wp, LPARAM lp);
void Forget(CCheckListBox& box, DWORD_PTR data);
void Clear(CCheckListBox& box);
bool HasStrings(CCheckListBox& box);
void Toggle(CCheckListBox& box, int index);
}
