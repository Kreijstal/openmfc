#pragma once
// Calls of virtual functions through the object.
//
// Most virtual functions of this library are exported C functions that take
// the object as first argument. Calling such a function by its name ignores an
// override in the program, so code that means "the function of this object"
// writes
//
//     Virtual<116>(impl__OnDrawSplitter_CSplitterWnd__...)(splitter, dc, type, rect);
//
// with the slot number of the function. A direct call is right only for the
// inherited implementation inside an override of the same function.
// tests/check_virtual_calls.py compares the numbers with the public headers.

namespace openmfc::detail {
template<unsigned Slot, class Result, class Object, class... Arguments>
class VirtualCall {
public:
    using Function = Result (*)(Object*, Arguments...);
    explicit VirtualCall(Function inherited) : inherited_(inherited) {}

    Result operator()(Object* object, Arguments... arguments) const {
        // The named function decides what happens without an object.
        void* const* table = object ? *reinterpret_cast<void* const* const*>(object) : nullptr;
        const Function function = table ? reinterpret_cast<Function>(table[Slot]) : inherited_;
        return function(object, arguments...);
    }

private:
    Function inherited_;
};

template<unsigned Slot, class Result, class Object, class... Arguments>
VirtualCall<Slot, Result, Object, Arguments...> Virtual(Result (*inherited)(Object*, Arguments...)) {
    return VirtualCall<Slot, Result, Object, Arguments...>(inherited);
}
}
