#include "game/net/broadcaster.hpp"
#include "game/events/queue.hpp"
#include "game/console/commands.hpp"
#include "game/render/scene.hpp"
// Leaf group gd: object construction, a global initializer, a string member
// destructor and template instances for siblings with identical shapes.
// Original names are unknown for the hand-written routines; the names describe
// what each one does.

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"

namespace leaf_gd {
namespace {

// ---- 0x140018020 ----------------------------------------------------------
// Original name unknown. Runs the event queue constructor 0x1404b39e0 on the
// global at 0x140b2ed18 (its return value is ignored), stores the
// OutgoingEventQueueClass vtable 0x140866d68 over the first qword of that global,
// and registers the at-exit destructor 0x1407f0830. Returns the at-exit result.
std::int32_t Initialize_Global_Outgoing_Event_Queue() {
    events::Outgoing_Storage();
    return 0;
}

// ---- 0x14001ec70 ----------------------------------------------------------
// Original name unknown. Complete-object destructor body of the class with
// vtable 0x1407ff880 (RTTI name ConsoleCommand). Sets the vtable, then tidies the
// game std::string at +8 (the compiler-generated string destructor, inlined: the
// heap buffer is freed only when capacity >= 16, and the string is left empty).
void Destroy_Console_Command_Name_At_8(void* self) {
 engine::console::Destroy_Command(self);
}

// ---- 0x14013f3a0 ----------------------------------------------------------
// Original name unknown. Allocates 0x80 bytes and runs the constructor 0x140198de0
// (the object is its return value, or null when the allocation failed). Then calls
// 0x1401991e0 with (object, arg), also when the object is null, and returns the
// object. Same shape as leaf_fs::Create_Object_60_With_Arg with other sizes/calls.
void* Create_Object_128_With_Arg(std::uintptr_t arg) {
    void* object = nullptr;
    void* allocated = reimpl::call<void*>(0x140769c58, static_cast<std::uintptr_t>(0x80));
    if (allocated != nullptr) {
        object = static_cast<void*>(leaf::Construct_D3dTextureCube(allocated));
    }
    leaf::Load_Cube_Texture_PG(object, reinterpret_cast<const char*>(arg));
    return object;
}

}  // namespace
}  // namespace leaf_gd

// Dynamic initializer of one global (lea rcx, global; call ctor; atexit).
REIMPL_REPLACE(0x140017a80, (+[]()->std::int32_t {engine::net::Broadcaster();return 0;}));
REIMPL_REPLACE(0x140018020, leaf_gd::Initialize_Global_Outgoing_Event_Queue);
REIMPL_REPLACE(0x14001ec70, leaf_gd::Destroy_Console_Command_Name_At_8);
// `test rcx, rcx; jne Target; xor al, al` (returns Target's result when rcx is set).
REIMPL_REPLACE(0x14013f3a0, leaf_gd::Create_Object_128_With_Arg);
// Allocate 0x140, construct, Initialize, Assign, and destroy through slot 2 on failure.
REIMPL_REPLACE(0x140144570, (statics::Create_Initialize_Assign<0x140, 0x14014a0b0, 0x14014b300, 0x140149ea0>));
// `mov rcx, [rcx+0x208]; test; jne Target` with the member forwarded.
namespace leaf { void Destroy_Console_Command_Name_LK_Entry(void* self) { return leaf_gd::Destroy_Console_Command_Name_At_8(self); } }  // 0x14001ec70
