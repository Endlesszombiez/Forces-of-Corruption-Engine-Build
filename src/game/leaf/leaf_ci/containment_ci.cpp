#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <windows.h>
#include <cstddef>
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
namespace {
struct ContainedTypeCI { std::uint8_t Pad0[0x82]; std::uint8_t CanLeave; };
static_assert(offsetof(ContainedTypeCI, CanLeave) == 0x82);
struct ContainedObjectCI {
    std::uint8_t Pad0[0x298];
    ContainedTypeCI* Type;
    std::uint8_t Pad2a0[0x337-0x2a0];
    std::int8_t AttachmentTag;
};
static_assert(offsetof(ContainedObjectCI, Type) == 0x298);
static_assert(offsetof(ContainedObjectCI, AttachmentTag) == 0x337);
struct ContainmentBehaviorCI { std::uint8_t Pad0[0x28]; void* Owner; };
static_assert(offsetof(ContainmentBehaviorCI, Owner) == 0x28);
void Release_Temporary_Vector(DynamicVectorClass<void*>& list) {
    engine::modes::Install_Vector_Table(&list,engine::modes::Vector_Kind::Object_Pointers);
    if (!list.Vector) return;
    if (list.IsAllocated) {
        using HeapFn = HANDLE (WINAPI*)();
        using FreeFn = BOOL (WINAPI*)(HANDLE,DWORD,LPVOID);
        HANDLE heap = (*reimpl::at<HeapFn>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<FreeFn>(reimpl::Import::KERNEL32_HeapFree))(heap,0,list.Vector);
    } else {
        reimpl::call<void>(0x140769c94,list.Vector);
    }
}
DynamicVectorClass<void*> Make_Temporary_Vector() {
    DynamicVectorClass<void*> list;
    engine::modes::Install_Vector_Table(&list,engine::modes::Vector_Kind::Object_Pointers);
    list.Vector = nullptr;
    list.ActiveCount = 0;
    list.VectorMax = 0;
    list.IsAllocated = -1;
    return list;
}
}
namespace leaf {
// Original name unknown. Empty containment succeeds, as does any eligible child.
std::uint32_t Containment_Can_Leave_CI(void* behavior) {
    void* owner = static_cast<ContainmentBehaviorCI*>(behavior)->Owner;
    if (!owner) return 0;
    auto list = Make_Temporary_Vector();
    Append_Contained_Objects_CF(owner,&list,1);
    std::uint32_t result = list.ActiveCount == 0 ? 1u : 0u;
    auto** cursor = list.Vector;
    const auto count = list.ActiveCount;
    for (std::int32_t i=0;i<count;++i) {
        auto* object=static_cast<ContainedObjectCI*>(cursor[i]);
        if (object && object->AttachmentTag == -1 && object->Type->CanLeave == 1) { result=1;break; }
    }
    Release_Temporary_Vector(list);
    return result;
}
REIMPL_REPLACE(0x140431590, Containment_Can_Leave_CI);
std::uint32_t Containment_Has_Active_Child_CI(void*,void* owner) {
    if (!owner) return 0;
    auto list=Make_Temporary_Vector();
    Append_Contained_Objects_CF(owner,&list,1);
    std::uint32_t result=0;
    for (std::int32_t i=0;i<list.ActiveCount;++i) {
        void* object=list.Vector[i];
        if (object && static_cast<std::uint8_t>(Dispatch_By_Flags_Or_Vcall(object))==1) { result=1;break; }
    }
    Release_Temporary_Vector(list);
    return result;
}
REIMPL_REPLACE(0x140431680, Containment_Has_Active_Child_CI);
}
