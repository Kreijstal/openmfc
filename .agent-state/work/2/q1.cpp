#include "bed.h"
MAIN({ Bed b; b.d->SetModifiedFlag(TRUE); SAFE(SH(b.ps->Save(b.f.stg, TRUE))); })
