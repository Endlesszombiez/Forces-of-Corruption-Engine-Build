#include "game/statics/tiny_templates.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/scene.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/memory_usage.hpp"
#include "game/render/device_state.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_mn.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <Windows.h>
#include "game/render/texture_pipeline.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown for the non-RTTI records. Fields follow the disassembly.
struct Ring_Buffer {
    std::uint32_t Capacity; std::uint8_t Pad4[8]; std::uint32_t Read_Position;
    std::uint32_t Write_Position; std::uint32_t Used; std::uint8_t Data[1];
};
static_assert(offsetof(Ring_Buffer, Capacity) == 0);
static_assert(offsetof(Ring_Buffer, Read_Position) == 0xc);
static_assert(offsetof(Ring_Buffer, Used) == 0x14);
static_assert(offsetof(Ring_Buffer, Data) == 0x18);
struct Shared_Buffer { std::uint8_t Pad[8]; HANDLE Mutex; Ring_Buffer* Buffer; };
static_assert(offsetof(Shared_Buffer, Mutex) == 8);
static_assert(offsetof(Shared_Buffer, Buffer) == 0x10);
struct Timed_Record { std::uint8_t Pad[0x80]; std::uint32_t ID; std::uint8_t Pad84[8]; std::uint32_t Time; };
static_assert(offsetof(Timed_Record, ID) == 0x80);
static_assert(offsetof(Timed_Record, Time) == 0x8c);
struct Timed_Node { Timed_Node* Next; Timed_Node* Previous; Timed_Record* Record; };
static_assert(offsetof(Timed_Node, Next) == 0);
static_assert(offsetof(Timed_Node, Record) == 0x10);
struct Timed_Owner { std::uint8_t Pad[0x10]; Timed_Node* Head; std::uint8_t Pad18[0xa0]; CRITICAL_SECTION Lock; };
static_assert(offsetof(Timed_Owner, Head) == 0x10);
static_assert(offsetof(Timed_Owner, Lock) == 0xb8);
// alD3dTexture2D: 0x14018d9f0 fills Native via D3DXCreateTextureFromFileInMemoryEx.
struct Texture { void* VTable; std::uint8_t Pad8[8]; void* Link_VTable; std::uint8_t Pad18[0x60]; IDirect3DTexture9* Native; };
static_assert(offsetof(Texture, Link_VTable) == 0x10);
static_assert(offsetof(Texture, Native) == 0x78);
// DynamicVectorClass<T>, the capacity word includes the process-heap flag.
struct Dynamic_Vector { void* VTable; void* Data; std::uint32_t Count; std::uint32_t Capacity_Flags; };
static_assert(sizeof(Dynamic_Vector) == 0x18);
static_assert(offsetof(Dynamic_Vector, Data) == 8);
static_assert(offsetof(Dynamic_Vector, Count) == 0x10);
static_assert(offsetof(Dynamic_Vector, Capacity_Flags) == 0x14);
struct Vector_Array { std::uint64_t Count; Dynamic_Vector Elements[1]; };
static_assert(offsetof(Vector_Array, Elements) == 8);
void* Delete_Vectors(void* self, std::uint32_t flags, std::uintptr_t vtable, std::uintptr_t destructor) {
    auto* vector = static_cast<Dynamic_Vector*>(self);
    if (!(flags & 2)) {
        reimpl::original<void (*)(void*)>(destructor)(self);
        if (flags & 1) reimpl::call<void>(0x140769c94, self, std::uint64_t{0x18});
        return self;
    }
    auto* array = reinterpret_cast<Vector_Array*>(reinterpret_cast<std::uint64_t*>(self) - 1);
    std::uint64_t count = array->Count;
    auto* end = vector + count;
    while (count--) {
        --end;
        void* data = end->Data;
        reimpl::use_original_vtable(end, vtable);
        if (data) {
            if (end->Capacity_Flags & 0x80000000u) {
                using Get_Heap = HANDLE (WINAPI*)();
                using Free = BOOL (WINAPI*)(HANDLE, DWORD, void*);
                HANDLE heap = (*reimpl::at<Get_Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
                (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, data);
            } else {
                reimpl::call<void>(0x140769c94, data);
            }
            end->Capacity_Flags &= 0x80000000u;
            end->Data = nullptr;
            end->Count = 0;
        }
    }
    if (flags & 1) reimpl::call<void>(0x140769ca4, array, array->Count * 0x18 + 8);
    return array;
}
// RefCountClass/IRefCountClass slot 1: 0x1401f92c0 returns the remaining count.
std::uint32_t Release(void* object) {
    using Fn = std::uint32_t (*)(void*);
    return (*static_cast<Fn**>(object))[1](object);
}
// alD3dRenderTarget. 0x140198260 obtains Surface from GetRenderTarget;
// 0x140198540 stores an alD3dTexture2D or alD3dTextureCube in Texture_Object.
struct Render_Target {
    void* VTable; std::uint8_t Pad8[8]; std::uint8_t Links[0x10];
    std::uint8_t Resource[0x18]; void* Texture_Object; IDirect3DSurface9* Surface;
};
static_assert(offsetof(Render_Target, Links) == 0x10);
static_assert(offsetof(Render_Target, Resource) == 0x20);
static_assert(offsetof(Render_Target, Texture_Object) == 0x38);
static_assert(offsetof(Render_Target, Surface) == 0x40);
// GUIGadgetPushbuttonClass: 0x1401eec40 stores textures from 0x1401c3280.
struct Pushbutton {
    std::uint8_t Pad[0xa0]; std::uint8_t Left[0x90]; std::uint8_t Middle[0x90];
    std::uint8_t Right[0x90]; std::uint8_t Pad250[0xc0]; void* Normal;
    void* Pressed; void* Highlight; std::uint8_t Pad328[8]; std::uint8_t Extra[0x90];
    std::uint8_t Pad3c0[0x58]; void* Cache;
};
static_assert(offsetof(Pushbutton, Left) == 0xa0);
static_assert(offsetof(Pushbutton, Middle) == 0x130);
static_assert(offsetof(Pushbutton, Right) == 0x1c0);
static_assert(offsetof(Pushbutton, Normal) == 0x310);
static_assert(offsetof(Pushbutton, Pressed) == 0x318);
static_assert(offsetof(Pushbutton, Highlight) == 0x320);
static_assert(offsetof(Pushbutton, Extra) == 0x330);
static_assert(offsetof(Pushbutton, Cache) == 0x418);
// ShellComponentClass vtable 0x140863540, timer/cycle fields in 0x140350780.
struct Shell {
    void* VTable; std::uint8_t Pad8[0xa4]; float Timer; float Fraction;
    std::int32_t Cycles; std::uint8_t Padb8[8]; std::uint8_t Flags;
};
static_assert(offsetof(Shell, Timer) == 0xac);
static_assert(offsetof(Shell, Fraction) == 0xb0);
static_assert(offsetof(Shell, Cycles) == 0xb4);
static_assert(offsetof(Shell, Flags) == 0xc0);
// LandModeClass slot 43, camera pointer and slot-61 position record.
struct Camera_Mode { void* VTable; std::uint8_t Pad8[0x88]; void* Camera; };
static_assert(offsetof(Camera_Mode, Camera) == 0x90);
struct Camera_Point { std::uint8_t Pad[0x18]; float Position[3]; };
static_assert(offsetof(Camera_Point, Position) == 0x18);
struct Reveal { std::uint8_t Pad[0x48]; float Radius_Squared; };
static_assert(offsetof(Reveal, Radius_Squared) == 0x48);
struct Player_Radius { std::uint8_t Pad[0x2c]; float Inner; float Outer; };
static_assert(offsetof(Player_Radius, Inner) == 0x2c);
static_assert(offsetof(Player_Radius, Outer) == 0x30);
struct Mode_ID { std::uint8_t Pad[0x10]; std::uint32_t ID; };
static_assert(offsetof(Mode_ID, ID) == 0x10);
// GameObjectClass/IRootClass slot 2: 0x140395ac0 and secondary thunk 0x14038a250.
void* Query(void* object, std::int32_t id) {
    using Fn = void* (*)(void*, std::int32_t);
    return (*static_cast<Fn**>(object))[2](object, id);
}
struct Target_Behavior { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Target_Behavior, Owner) == 0x28);
struct Object {
    std::uint8_t Pad[0x78]; float Position[3]; float Angles[3];
    std::uint8_t Pad90[0x60]; void* Parent; std::uint8_t Padf8[0x1a0];
    void* Type; std::uint8_t Pad2a0[0x9b]; std::uint8_t Unit_AI_Index;
    std::uint8_t Pad33c[0xc]; std::uint8_t Containment_Index;
};
static_assert(offsetof(Object, Position) == 0x78);
static_assert(offsetof(Object, Angles) == 0x84);
static_assert(offsetof(Object, Parent) == 0xf0);
static_assert(offsetof(Object, Type) == 0x298);
static_assert(offsetof(Object, Unit_AI_Index) == 0x33b);
static_assert(offsetof(Object, Containment_Index) == 0x348);
struct Transport { std::uint8_t Pad[0x148]; void* State; };
static_assert(offsetof(Transport, State) == 0x148);
struct Transport_State { std::uint8_t Pad[0x2b0]; void* Target; };
static_assert(offsetof(Transport_State, Target) == 0x2b0);
struct Evaluation { std::uint8_t Pad[0x98]; void* Owner; };
static_assert(offsetof(Evaluation, Owner) == 0x98);
struct Context { std::uint8_t Pad[0x58]; void* Player; };
static_assert(offsetof(Context, Player) == 0x58);
struct Player_Context { std::uint8_t Pad[0x50]; void* Data; };
static_assert(offsetof(Player_Context, Data) == 0x50);
struct Player_Data { std::uint8_t Pad[0x68]; void* Object; };
static_assert(offsetof(Player_Data, Object) == 0x68);
// AIBudgetClass::BudgetedGoalStruct, constructed by 0x140610d30, Goal is AIInstantiatedGoalClass.
struct Budget_Goal { std::uint8_t Pad[0x28]; std::uint32_t Values[7]; std::uint8_t Flag; std::uint8_t Pad45[3]; void* Goal; };
static_assert(offsetof(Budget_Goal, Values) == 0x28);
static_assert(offsetof(Budget_Goal, Flag) == 0x44);
static_assert(offsetof(Budget_Goal, Goal) == 0x48);
// SpaceReinforceBlockStatus, base BlockingStatus's result and the Lua reference at +0x40.
struct Reinforce {
    std::uint8_t Pad[0x28]; void* Result; std::uint8_t Listener[0x10]; void* Object;
    std::uint8_t Pad48[8]; game_stl::Vector<std::uint32_t> IDs;
};
static_assert(offsetof(Reinforce, Result) == 0x28);
static_assert(offsetof(Reinforce, Listener) == 0x30);
static_assert(offsetof(Reinforce, Object) == 0x40);
static_assert(offsetof(Reinforce, IDs) == 0x50);
// AIGoalSystemDiagnosticsNodeClass: 0x1406c8510 and 0x1406c7ff0 fill these
// with AIDiagnosticsClass objects made by 0x1405f64f0 (slot 0 = 0x1405f65a0).
struct Diagnostics_Node { void* VTable; game_stl::Vector<void*> Children; void* Proposed; };
static_assert(offsetof(Diagnostics_Node, Children) == 8);
static_assert(offsetof(Diagnostics_Node, Proposed) == 0x20);
// alScene's third MultiLinkedList ring: nodes carry the renderable's +0x10 base.
struct Scene_Node { Scene_Node* Previous; Scene_Node* Next; void* Chain; void* Member; };
static_assert(offsetof(Scene_Node, Next) == 8);
static_assert(offsetof(Scene_Node, Member) == 0x18);
struct Scene {
    std::uint8_t Pad[0x118]; Scene_Node Ring; std::uint8_t Pad138[0x70]; float Time;
    std::uint8_t Pad1ac[0x5c]; void* Terrain;
};
static_assert(offsetof(Scene, Ring) == 0x118);
static_assert(offsetof(Scene, Time) == 0x1a8);
static_assert(offsetof(Scene, Terrain) == 0x208);
struct Renderable_Base { void* VTable; std::uint8_t Pad8[8]; std::uint8_t Member[0x10]; };
static_assert(offsetof(Renderable_Base, Member) == 0x10);
struct Reference_Node { Reference_Node* Next; Reference_Node* Previous; void* Object; };
static_assert(offsetof(Reference_Node, Next) == 0);
static_assert(offsetof(Reference_Node, Previous) == 8);
static_assert(offsetof(Reference_Node, Object) == 0x10);
static_assert(sizeof(Reference_Node) == 0x18);
struct Reference_List { Reference_Node* Head; std::uint64_t Size; };
static_assert(offsetof(Reference_List, Head) == 0);
static_assert(offsetof(Reference_List, Size) == 8);
static_assert(sizeof(Reference_List) == 0x10);
// ServicedAISystemClass::manager assigned by 0x14064c250; TacticalAIManagerClass
// initializes Perception via slot 4 in 0x1405f55f0 (factory 0x1405f52e0).
struct Goal_System { std::uint8_t Pad[0x28]; void* Manager; };
static_assert(offsetof(Goal_System, Manager) == 0x28);
struct AI_Manager { std::uint8_t Pad[0x38]; void* Perception; };
static_assert(offsetof(AI_Manager, Perception) == 0x38);
}
namespace leaf {
std::uint32_t Read_Shared_Ring_MN(void* self, void* output, std::uint32_t bytes, std::uint32_t timeout) {
    auto* owner = static_cast<Shared_Buffer*>(self);
    if (!owner->Buffer) return 0;
    using Wait = DWORD (WINAPI*)(HANDLE, DWORD);
    const DWORD status = (*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(owner->Mutex, timeout);
    if (status == WAIT_TIMEOUT || status == WAIT_FAILED) return 0;
    std::uint32_t count = owner->Buffer->Used;
    if (bytes < count) count = bytes;
    if (count) {
        auto* data = owner->Buffer->Data;
        auto* source = data + owner->Buffer->Read_Position;
        if (owner->Buffer->Read_Position + count > owner->Buffer->Capacity) {
            const std::uint32_t first = owner->Buffer->Capacity - owner->Buffer->Read_Position;
            const std::uint32_t rest = count - first;
            std::memmove(output, source, first);
            std::memmove(static_cast<std::uint8_t*>(output) + first, data, rest);
            owner->Buffer->Read_Position = rest;
        } else {
            std::memmove(output, source, count);
            const auto position = owner->Buffer->Read_Position;
            owner->Buffer->Read_Position = position + count;
        }
        const auto used = owner->Buffer->Used;
        owner->Buffer->Used = used - count;
    }
    using Unlock = BOOL (WINAPI*)(HANDLE);
    (*reimpl::at<Unlock>(reimpl::Import::KERNEL32_ReleaseMutex))(owner->Mutex);
    return count;
}
REIMPL_REPLACE(0x140202130, leaf::Read_Shared_Ring_MN);


void* Company_Vector_Delete_MN(void* self, std::uint32_t flags) { return Delete_Vectors(self, flags, 0x14085ba10, 0x14029a810); }
REIMPL_REPLACE(0x14029b3c0, leaf::Company_Vector_Delete_MN);


void* GUIGadgetPushbutton_Clear_MN(void* self) {
    return engine::ui::Clear_Pushbutton(self);
}
REIMPL_REPLACE(0x1401efff0, leaf::GUIGadgetPushbutton_Clear_MN);
std::uintptr_t ShellComponent_Advance_MN(void* self, float elapsed) {
    auto* shell = static_cast<Shell*>(self);
    float timer = shell->Timer - elapsed;
    shell->Timer = timer;
    constexpr float interval = 0.5f; // 0x1408007c0
    if (timer <= 0.0f) {
        shell->Cycles = static_cast<std::int32_t>(static_cast<std::uint32_t>(shell->Cycles) - 1);
        if (shell->Cycles <= 0 && !(shell->Flags & 0x10)) { shell->Cycles = 0; shell->Timer = 0; }
        else shell->Timer = timer + interval;
    }
    if (!(shell->Timer > 0.0f)) return 0;
    float fraction = shell->Timer / interval;
    shell->Fraction = fraction;
    // ShellComponentClass slot 15, 0x14034cdb0: (this, byte), residual RAX.
    using Fn = std::uintptr_t (*)(void*, std::uint8_t);
    auto fn = (*static_cast<Fn**>(self))[15];
    std::uintptr_t result = fn(self, fraction > interval ? 1 : 0);
    auto& counter = *engine::ui::Input_Disable_Count_Field<std::int32_t>();
    if (fraction > interval) { if (counter == 0) counter = 1; }
    else { result = static_cast<std::uint32_t>(counter); if (counter != 0) { counter = counter - 1; if (counter < 0) counter = 0; result = static_cast<std::uint32_t>(counter); } }
    return result;
}
REIMPL_REPLACE(0x140350780, leaf::ShellComponent_Advance_MN);
std::uintptr_t LandMode_Get_Camera_Vectors_MN(void* self, float* point, float* origin, float* direction) {
    auto* mode = static_cast<Camera_Mode*>(self);
    void* camera = mode->Camera;
    if (!camera) {
        point[0] = point[1] = point[2] = 0; origin[0] = origin[1] = 0; origin[2] = 1;
        direction[0] = 0; direction[1] = 1; direction[2] = 0; return 0;
    }
    float local[3];
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) == 1) {
        reimpl::original<void (*)(void*, float*)>(0x140261a40)(camera, local);
        point[0] = local[0]; point[2] = local[2]; point[1] = local[1];
    } else {
        // LandModeClass slots 61 (0x1403b8190 -> pointer) and 42 (0x1403b7ff0 -> float).
        using Get_Point = Camera_Point* (*)(void*);
        auto* record = (*static_cast<Get_Point**>(self))[61](self);
        point[0] = record->Position[0]; point[1] = record->Position[1]; point[2] = record->Position[2];
        reimpl::original<void (*)(void*, float*)>(0x1402616d0)(camera, local);
        using Get_Depth = float (*)(void*);
        const float depth = (*static_cast<Get_Depth**>(self))[42](self);
        const float z = point[2] - depth * local[2];
        const float y = point[1] - local[1] * depth;
        const float x = point[0] - local[0] * depth;
        point[2] = z; point[0] = x; point[1] = y;
    }
    return reimpl::original<std::uintptr_t (*)(void*, float*, float*)>(0x140261690)(camera, origin, direction);
}
REIMPL_REPLACE(0x1403b5e20, leaf::LandMode_Get_Camera_Vectors_MN);
std::uintptr_t RevealBehavior_Attach_MN(void* self, void* object) {
    // Direct base call (0x1404c2f90): a virtual call would re-enter this slot.
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    const auto index = Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* player = static_cast<Player_Radius*>(Indexed_Element_Or_Null_Entry(*engine::modes::Manager_Field<void*,0x38>(), index));
    auto* reveal = static_cast<Reveal*>(self);
    if (!player) { const float radius = (10.0f); reveal->Radius_Squared = radius * radius; return 0; }
    float radius = (player->Outer + player->Inner) / 2.0f;
    reveal->Radius_Squared = radius * radius;
    auto* mode = *engine::modes::Manager_Field<Mode_ID*,0x38>();
    // RevealBehaviorClass slot 6, 0x1405373c0 reads this, GameObject*, uint32.
    using Fn = std::uintptr_t (*)(void*, void*, std::uint32_t);
    return (*static_cast<Fn**>(self))[6](self, object, mode ? mode->ID : 0);
}
REIMPL_REPLACE(0x1405370e0, leaf::RevealBehavior_Attach_MN);
bool TargetingBehavior_Is_Outside_Heading_MN(void* self, void* value) {
    auto* owner = static_cast<Object*>(static_cast<Target_Behavior*>(self)->Owner);
    auto* target = static_cast<Object*>(value);
    if (!owner || !target) return false;
    if (target->Containment_Index != 0xff && owner->Unit_AI_Index != 0xff) {
        auto* behavior = static_cast<Target_Behavior*>(Query(owner, 9));
        if (behavior) {
            Object* chosen = target;
            if (target->Containment_Index != 0xff) {
                auto* parent = static_cast<Transport*>(static_cast<Object*>(behavior->Owner)->Parent);
                if (parent) {
                    auto* state = static_cast<Transport_State*>(parent->State);
                    if (state && target == state->Target) chosen = reinterpret_cast<Object*>(state);
                    else {
                        auto* result = static_cast<Object*>(Nearest_Contained_Object_CF(Query(target, 0x16), static_cast<Object*>(behavior->Owner)->Position));
                        if (result) chosen = result;
                    }
                }
            }
            target = chosen;
        }
    }
    float angles[4];
    Direction_To_Euler_BV(angles, owner->Position, target->Position);
    const float threshold = Scaled_Field_38C_By_Mode(owner->Type) / 2.0f;
    return Heading_Difference_Within(angles, owner->Angles, threshold) != true;
}
REIMPL_REPLACE(0x140568230, leaf::TargetingBehavior_Is_Outside_Heading_MN);
bool Evaluate_Recharge_MN(void* self, void* context, double* result) {
    void* owner = static_cast<Evaluation*>(self)->Owner;
    if (!owner) return false;
    void* behavior = Query(owner, 3);
    void* object = reimpl::original<void* (*)(void*, void*)>(0x1403f85e0)(behavior, owner);
    auto* player = static_cast<Player_Context*>(static_cast<Context*>(context)->Player);
    if (object != static_cast<Player_Data*>(player->Data)->Object) { *result = 0; return true; }
    void* recharge = Query(static_cast<Evaluation*>(self)->Owner, 6);
    *result = 0;
    for (std::int32_t i = 0; i < 2; ++i) {
        if (Get_First_Recharge_Entry_BU(recharge, static_cast<Evaluation*>(self)->Owner, i, nullptr, nullptr, nullptr)) { *result = 1; break; }
    }
    return true;
}
REIMPL_REPLACE(0x14065d740, leaf::Evaluate_Recharge_MN);
std::uint32_t Read_Budget_Goal_MN(void* self, void* stream) {
    auto* goal = static_cast<Budget_Goal*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(stream);
    std::uint8_t success = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id >= 0x1f && id <= 0x25) reader->Read(&goal->Values[id - 0x1f], 4, nullptr);
        else if (id == 0x26) reader->Read(&goal->Flag, 1, nullptr);
        else if (id == 0x27) {
            // AIInstantiatedGoalClass / RefCountClass slot 1, 0x1401f92c0.
            if (goal->Goal) { Release(goal->Goal); goal->Goal = nullptr; }
            // The writer's identity cannot be released by a failed-load
            // destructor. Publish only the live goal during reference fixup.
            std::uint64_t saved = 0;
            const bool read = reader->Read(&saved, sizeof saved, nullptr);
            if (read && saved) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&goal->Goal), 0x10, saved, 0, 0);
            success &= static_cast<std::uint8_t>(read);
        } else success = 0;
        reader->Close_Micro_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1406141b0, leaf::Read_Budget_Goal_MN);
void* SpaceReinforceBlockStatus_Delete_MN(void* self, std::uint32_t flags) {
    return engine::lua::Delete_Space_Reinforcement_Status(self,flags);
}
REIMPL_REPLACE(0x140722dc0, leaf::SpaceReinforceBlockStatus_Delete_MN);
void* AIGoalSystemDiagnosticsNode_Delete_MN(void* self, std::uint32_t flags) {
    auto* node = static_cast<Diagnostics_Node*>(self);
    reimpl::use_original_vtable(self, 0x1408bf680);
    // AIDiagnosticsClass slot 0: scalar deleting destructor 0x1405f65a0.
    using Delete = void* (*)(void*, std::uint32_t);
    for (std::uint32_t index = 0; index < node->Children.size(); ++index) {
        void* child = node->Children.First[index];
        if (child) (*static_cast<Delete**>(child))[0](child, 1);
    }
    node->Children.Last = node->Children.First;
    if (node->Proposed) (*static_cast<Delete**>(node->Proposed))[0](node->Proposed, 1);
    if (node->Children.First) game_stl::Free_Storage(&node->Children);
    reimpl::use_original_vtable(self, 0x1408736f8);
    if (flags & 1) reimpl::call<void>(0x140769c94, self, std::uint64_t{0x30});
    return self;
}
REIMPL_REPLACE(0x1406c7c80, leaf::AIGoalSystemDiagnosticsNode_Delete_MN);
std::uintptr_t alScene_Advance_MN(void* self, float elapsed) {
 return engine::graphics::Advance_Scene(self,elapsed);
}
void Copy_Reference_Lists_MN(void* context, void* first, void* last, void* output) {
    auto* destination=static_cast<Reference_List*>(output);
    auto* completed=destination;
    try {
        for(auto* source=static_cast<Reference_List*>(first);source!=last;++source,++completed) {
            completed->Head=nullptr;completed->Size=0;
            Reference_Node* first_copy=nullptr;Reference_Node* tail=nullptr;std::uint64_t count=0;
            auto* sentinel=source->Head;
            try {
                for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
                    auto* copy=static_cast<Reference_Node*>(game_stl::Game_New(0x18));
                    copy->Object=node->Object;
                    if(copy->Object) {using Add=void(*)(void*);(*static_cast<Add**>(copy->Object))[0](copy->Object);}
                    if(!count)first_copy=copy;else{tail->Next=copy;copy->Previous=tail;}
                    tail=copy;++count;
                }
                auto* head=static_cast<Reference_Node*>(game_stl::Game_New(0x18));
                if(!count){head->Next=head;head->Previous=head;}
                else{head->Next=first_copy;head->Previous=tail;first_copy->Previous=head;tail->Next=head;}
                completed->Head=head;completed->Size=count;
            } catch(...) {
                // The partial chain has no sentinel yet. Keep the recovered
                // node-before-sentinel allocation order while owning it here.
                for(auto* node=first_copy;count;--count){auto* next=count>1?node->Next:nullptr;if(node->Object){using Release=void(*)(void*);(*static_cast<Release**>(node->Object))[1](node->Object);}game_stl::Game_Delete(node,0x18);node=next;}
                throw;
            }
        }
    } catch(...) {Destroy_Reference_List_Range_MC(destination,completed);throw;}
    (void)context;
}
REIMPL_REPLACE(0x14025ad60, leaf::Copy_Reference_Lists_MN);
void* LandGoalSystem_Find_Target_MN(void* self, void* object) {
    auto* manager = static_cast<AI_Manager*>(static_cast<Goal_System*>(self)->Manager);
    void* perception = manager->Perception;
    // AIPerceptionSystemClass slot 8: Land/Space 0x1406b9130 and Galactic
    // 0x1404e1e00 return a vector of AITargetLocationClass references.
    using Locations = game_stl::Vector<void*>* (*)(void*);
    auto* locations = (*static_cast<Locations**>(perception))[8](perception);
    for (std::uint32_t index = 0; index < locations->size(); ++index) {
        void* location = locations->First[index];
        // AITargetLocationClass slot 6: Planet/TacticalUnit 0x1406021a0
        // returns object at +0x28; TacticalRegion 0x14017d070 returns null.
        using Get_Object = void* (*)(void*);
        if ((*static_cast<Get_Object**>(location))[6](location) == object) return locations->First[index];
    }
    return nullptr;
}
REIMPL_REPLACE(0x1406c9a40, leaf::LandGoalSystem_Find_Target_MN);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65d740(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Recharge_MN(self,context,const_cast<double*>(output)))!=0;}
}
