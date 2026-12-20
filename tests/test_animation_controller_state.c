// Behaviour test for CAnimationController group and object ownership.
//
// This deliberately uses GetProcAddress from C: it exercises the Windows x64
// call ABI and MSVC export names without asking MinGW to emit C++ mangling.
#include <windows.h>
#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(condition, message) do {                                      \
    if (condition) {                                                        \
        printf("PASS: %s\n", message);                                     \
    } else {                                                               \
        printf("FAIL: %s\n", message);                                     \
        ++failures;                                                        \
    }                                                                      \
} while (0)

#define LOAD(name, type, symbol)                                            \
    type name = (type)GetProcAddress(module, symbol);                       \
    if (!(name)) {                                                         \
        printf("missing export: %s\n", symbol);                            \
        return 2;                                                          \
    }

typedef void* (WINAPI *AddAnimationObjectFn)(void*, void*);
typedef void* (WINAPI *FindGroupByIdFn)(void*, unsigned int);
typedef void* (WINAPI *ConstructFn)(void*);
typedef void* (WINAPI *ValueFn)(void*, double, UINT, UINT, DWORD_PTR);
typedef void  (WINAPI *DestroyFn)(void*);
typedef int   (WINAPI *FindObjectFn)(void*, void*, void**, void**);
typedef int   (WINAPI *AnimateGroupFn)(void*, unsigned int, int);
typedef int   (WINAPI *ScheduleGroupFn)(void*, unsigned int, double);
typedef int   (WINAPI *IsInProgressFn)(void*);
typedef void  (WINAPI *UpdateManagerFn)(void*);
typedef void* (WINAPI *GetServiceFn)(void*);
typedef void* (WINAPI *GetStaticKeyframeFn)(void);
typedef void  (WINAPI *RemoveAllFn)(void*);

int main(void) {
    HMODULE module = LoadLibraryA("openmfc.dll");
    if (!module) {
        printf("LoadLibrary(openmfc.dll) failed: %lu\n", GetLastError());
        return 2;
    }

    LOAD(addObject, AddAnimationObjectFn,
         "?AddAnimationObject@CAnimationController@@QEAAPEAVCAnimationGroup@@PEAVCAnimationBaseObject@@@Z");
    LOAD(findGroupById, FindGroupByIdFn,
         "?FindAnimationGroup@CAnimationController@@QEAAPEAVCAnimationGroup@@I@Z");
    LOAD(construct, ConstructFn, "??0CAnimationController@@QEAA@XZ");
    LOAD(destroy, DestroyFn, "??1CAnimationController@@UEAA@XZ");
    LOAD(value, ValueFn, "??0CAnimationValue@@QEAA@NII_K@Z");
    LOAD(destroyVariable, DestroyFn, "??1CAnimationVariable@@UEAA@XZ");
    LOAD(destroyBase, DestroyFn, "??1CAnimationBaseObject@@UEAA@XZ");
    LOAD(findObject, FindObjectFn,
         "?FindAnimationObject@CAnimationController@@QEAAHPEAUIUIAnimationVariable@@PEAPEAVCAnimationBaseObject@@PEAPEAVCAnimationGroup@@@Z");
    LOAD(animateGroup, AnimateGroupFn,
         "?AnimateGroup@CAnimationController@@QEAAHIH@Z");
    LOAD(scheduleGroup, ScheduleGroupFn,
         "?ScheduleGroup@CAnimationController@@QEAAHIN@Z");
    LOAD(isInProgress, IsInProgressFn,
         "?IsAnimationInProgress@CAnimationController@@UEAAHXZ");
    LOAD(updateManager, UpdateManagerFn,
         "?UpdateAnimationManager@CAnimationController@@UEAAXXZ");
    LOAD(getManager, GetServiceFn,
         "?GetUIAnimationManager@CAnimationController@@QEAAPEAUIUIAnimationManager@@XZ");
    LOAD(getTimer, GetServiceFn,
         "?GetUIAnimationTimer@CAnimationController@@QEAAPEAUIUIAnimationTimer@@XZ");
    LOAD(getFactory, GetServiceFn,
         "?GetUITransitionFactory@CAnimationController@@QEAAPEAUIUIAnimationTransitionFactory@@XZ");
    LOAD(getLibrary, GetServiceFn,
         "?GetUITransitionLibrary@CAnimationController@@QEAAPEAUIUIAnimationTransitionLibrary@@XZ");
    LOAD(getStartKeyframe, GetStaticKeyframeFn,
         "?GetKeyframeStoryboardStart@CAnimationController@@SAPEAVCBaseKeyFrame@@XZ");
    LOAD(removeAll, RemoveAllFn,
         "?RemoveAllAnimationGroups@CAnimationController@@QEAAXXZ");

    // Real x64 class storage. The exported constructors initialize the vtables,
    // lists, and COM slots just as they would for an SDK C++ client.
    UINT_PTR controller[112 / sizeof(UINT_PTR)];
    UINT_PTR other[112 / sizeof(UINT_PTR)];
    UINT_PTR animationObject[136 / sizeof(UINT_PTR)];
    UINT_PTR second[136 / sizeof(UINT_PTR)];
    const UINT groupId = 27;
    construct(controller);
    construct(other);
    value(animationObject, 1.5, groupId, 42, 0);
    value(second, 2.5, groupId, 43, 0);
    void* group = addObject(controller, animationObject);
    CHECK(group && findGroupById(controller, groupId) == group, "uses the object's group ID");
    CHECK(addObject(controller, animationObject) == group, "repeat registration reuses the group");
    CHECK(!addObject(other, animationObject), "two controllers cannot own the same object");
    void* peer = addObject(other, second);
    CHECK(peer && peer != group && findGroupById(other, groupId) == peer, "group IDs are per controller");

    // ContainsVariable compares identity. No COM method is invoked on the token.
    // CAnimationValue embeds its CAnimationVariable at +40, the interface at +48.
    int token;
    void* variable = &token;
    void* found = NULL;
    void* container = NULL;
    CHECK(!findObject(controller, variable, &found, &container), "unknown variable is absent");
    memcpy((char*)animationObject + 48, &variable, sizeof(variable));
    CHECK(findObject(controller, variable, &found, &container) &&
          found == animationObject && container == group, "finds the variable in the owning object");
    CHECK(!findObject(other, variable, &found, &container), "variable search respects controller ownership");
    memset((char*)animationObject + 48, 0, sizeof(variable));

    // This process has not initialized COM. Animation requests must propagate
    // service failure rather than recording a fictitious active storyboard.
    CHECK(!getManager(controller) && !getTimer(controller) &&
          !getFactory(controller) && !getLibrary(controller), "COM services require initialization");
    CHECK(!isInProgress(controller), "controller starts idle");
    CHECK(!animateGroup(controller, groupId, TRUE), "AnimateGroup requires a real manager and timer");
    CHECK(!scheduleGroup(controller, groupId, 1.0), "ScheduleGroup requires a storyboard");
    updateManager(controller);
    CHECK(!isInProgress(controller), "failed scheduling leaves the controller idle");
    CHECK(getStartKeyframe() && getStartKeyframe() == getStartKeyframe(), "stable start sentinel");

    removeAll(controller);
    CHECK(!findGroupById(controller, groupId) && findGroupById(other, groupId) == peer,
          "clearing one controller preserves the other");
    destroyVariable((char*)animationObject + 40);
    destroyBase(animationObject);
    destroyVariable((char*)second + 40);
    destroyBase(second);
    destroy(controller);
    destroy(other);

    FreeLibrary(module);
    printf("animation controller checks: %d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
