#include "detail/AnimationObjects.h"

// Symbol: ??0CAnimationColor@@QEAA@XZ
CAnimationColor::CAnimationColor() = default;
// Symbol: ??0CAnimationColor@@QEAA@KII_K@Z
CAnimationColor::CAnimationColor(COLORREF color, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationBaseObject(groupId, objectId, userData),
      red(GetRValue(color)), green(GetGValue(color)), blue(GetBValue(color)) {}

// Symbol: ?AddTransition@CAnimationColor@@QEAAXPEAVCBaseTransition@@00@Z
void CAnimationColor::AddTransition(CBaseTransition* r, CBaseTransition* g, CBaseTransition* b) {
    red.AddTransition(r);
    green.AddTransition(g);
    blue.AddTransition(b);
}

// Symbol: ?GetAnimationVariableList@CAnimationColor@@MEAAXAEAV?$CList@PEAVCAnimationVariable@@PEAV1@@@@Z
void CAnimationColor::GetAnimationVariableList(AnimationVariables& list) {
    list.AddTail(&red);
    list.AddTail(&green);
    list.AddTail(&blue);
}

// Symbol: ?GetDefaultValue@CAnimationColor@@QEAAKXZ
COLORREF CAnimationColor::GetDefaultValue() {
    return RGB(static_cast<int>(red.GetDefaultValue()), static_cast<int>(green.GetDefaultValue()),
               static_cast<int>(blue.GetDefaultValue()));
}

// Symbol: ?SetDefaultValue@CAnimationColor@@QEAAXK@Z
void CAnimationColor::SetDefaultValue(COLORREF color) {
    red.SetDefaultValue(GetRValue(color));
    green.SetDefaultValue(GetGValue(color));
    blue.SetDefaultValue(GetBValue(color));
}

// Symbol: ?GetValue@CAnimationColor@@QEAAHAEAK@Z
BOOL CAnimationColor::GetValue(COLORREF& result) {
    int r, g, b;
    if (FAILED(red.GetValue(r)) || FAILED(green.GetValue(g)) || FAILED(blue.GetValue(b))) {
        result = GetDefaultValue();
        return FALSE;
    }
    result = RGB(r, g, b);
    return TRUE;
}
