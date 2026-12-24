#include "game/ui/dialog_activity.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/ui/control_images.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/terrain_water.hpp"
#include "game/net/packet_sender.hpp"
// Leaf group aw: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aw/leaf_api_aw.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Owner whose +0x2d8 and +0x2dc are floats (scale and floor of a 0..1 ratio).
struct ScaledFloorRange {
    std::uint8_t Pad0[0x2d8];
    float Scale_2d8;
    float Floor_2dc;
};
static_assert(offsetof(ScaledFloorRange, Scale_2d8) == 0x2d8);
static_assert(offsetof(ScaledFloorRange, Floor_2dc) == 0x2dc);

// Holder of a 32-bit id at +4 and a held flag at +0xc.
struct SlotHolder {
    std::uint8_t Pad0[0x4];
    std::int32_t Id_4;
    std::uint8_t Pad8[0x4];
    std::uint8_t Held_c;
};
static_assert(offsetof(SlotHolder, Id_4) == 0x4);
static_assert(offsetof(SlotHolder, Held_c) == 0xc);

// Object with an int index at +0xd8 and an object pointer at +0xe0.
struct IndexedObject {
    std::uint8_t Pad0[0xd8];
    std::int32_t Index_d8;
    std::uint8_t Padde4[0x4];
    void* Object_e0;
};
static_assert(offsetof(IndexedObject, Index_d8) == 0xd8);
static_assert(offsetof(IndexedObject, Object_e0) == 0xe0);

// Global record whose int count sits at +0xc.
struct CountedRecord {
    std::uint8_t Pad0[0xc];
    std::int32_t Count_c;
};
static_assert(offsetof(CountedRecord, Count_c) == 0xc);

// Owner of a DynamicVectorClass of pointers at +0x30 (vtable, data, count and
// 31-bit capacity at +0x30, +0x38, +0x40, +0x44).
struct PointerVectorOwner {
    std::uint8_t Pad0[0x30];
    DynamicVectorClass<void*> Vector_30;
};
static_assert(offsetof(PointerVectorOwner, Vector_30) == 0x30);

// Owner with an int at +0x38 (passed as the second argument of a callee).
struct OwnerWithInt38 {
    std::uint8_t Pad0[0x38];
    std::int32_t Value_38;
};
static_assert(offsetof(OwnerWithInt38, Value_38) == 0x38);

// Object with a flag byte at +0x378 (0xff means unset).
struct ObjectWithFlag378 {
    std::uint8_t Pad0[0x378];
    std::uint8_t Flag_378;
};
static_assert(offsetof(ObjectWithFlag378, Flag_378) == 0x378);

// Object with a sub object pointer at +0x2b0.
struct ObjectWithSub2b0 {
    std::uint8_t Pad0[0x2b0];
    void* Sub_2b0;
};
static_assert(offsetof(ObjectWithSub2b0, Sub_2b0) == 0x2b0);

// Sub object with a flag byte at +0x348 (0xff means unset).
struct SubObjectWithFlag348 {
    std::uint8_t Pad0[0x348];
    std::uint8_t Flag_348;
};
static_assert(offsetof(SubObjectWithFlag348, Flag_348) == 0x348);

}  // namespace

// ---- 0x1400a6de0 -----------------------------------------------------------
// Original name unknown. Returns the entry of the global pointer table at
// 0x140a11458 indexed by the int argument. The entries point at narrow
// "TEXT_GAME_TYPE_..." string keys, so the result is a const char*.
const char* Get_Game_Type_Key(std::int32_t index) {
    return reimpl::at<const char*>(0x140a11458)[index];
}
REIMPL_REPLACE(0x1400a6de0, Get_Game_Type_Key);

// ---- 0x140101260 -----------------------------------------------------------
// Original name unknown. Maps 2 to 0, 4 to 2, and every other value (3
// included) to 1. Returns a 32-bit value.
std::int32_t Map_Code_From_Mode(std::int32_t value) {
    if (value == 2) {
        return 0;
    }
    if (value == 4) {
        return 2;
    }
    return 1;
}
REIMPL_REPLACE(0x140101260, Map_Code_From_Mode);

// ---- 0x140136ab0 -----------------------------------------------------------
// Original name unknown. Scales the argument by the float at +0x2d8, clamps
// the result to [0, 1], then interpolates from the floor at +0x2dc up to 1 by
// that clamped value and clamps the result again. The clamps match MINSS and
// the unordered-safe comparisons of the original (NaN takes the 0 branch).
float Scale_Clamp_Lerp_From_Floor(void* self, float value) {
    return engine::graphics::Terrain_Water_Alpha(self,value);
}

// ---- 0x1401378e0 -----------------------------------------------------------
// Original name unknown. Returns the byte flag at global 0x140a62649, zero
// extended into eax.
std::uint32_t Get_Global_Flag_A62649() {
    return engine::graphics::Get_Terrain_Baked_Mode();
}

// ---- 0x1401e84f0 (leaf::) --------------------------------------------------
// Original name unknown. Returns -1 when the object at +0xe0 is null, and the
// int at +0xd8 otherwise. The -1 is the .rdata constant at 0x14084ec78.
std::int32_t leaf::Get_Index_D8_Or_Minus_One(void* self) {
    auto* owner = static_cast<IndexedObject*>(self);
    if (owner->Object_e0 == nullptr) {
        return -1;
    }
    return owner->Index_d8;
}
REIMPL_REPLACE(0x1401e84f0, leaf::Get_Index_D8_Or_Minus_One);

// ---- 0x1400261e0 -----------------------------------------------------------
// Original name unknown. When the held flag at +0xc is set, releases the id at
// +4 from the slot table at 0x140a78510 (0x1401c1d20 with persistent = true),
// then sets the id to -1 and clears the flag.
void Release_Held_Slot_Id(void* self) {
    auto* holder = static_cast<SlotHolder*>(self);
    if (holder->Held_c != 0) {
        leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), holder->Id_4, true);
        holder->Id_4 = -1;
        holder->Held_c = 0;
    }
}
REIMPL_REPLACE(0x1400261e0, Release_Held_Slot_Id);

// ---- 0x14009b9f0 -----------------------------------------------------------
// Original name unknown. Shutdown step for the global flag at 0x140a61e70:
// deletes and clears the pointer at 0x140a61e80, releases the slot id at
// 0x140a112c0, and clears the flags at 0x140a61e70 and 0x140a7c479.
void Shutdown_Global_Slot_And_Pointer() {
    if (engine::ui::Dialog_Activity().Disconnect == 0) {
        return;
    }
    void** pointer = reimpl::at<void*>(0x140a61e80);
    if (*pointer != nullptr) {
        reimpl::call<void>(0x140769c94, *pointer);
        *pointer = nullptr;
    }
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *reimpl::at<std::int32_t>(0x140a112c0), true);
    *reimpl::at<std::int32_t>(0x140a112c0) = -1;
    engine::ui::Dialog_Activity().Disconnect = 0;
    net::Packet_Trace_Flag() = 0;
}
REIMPL_REPLACE(0x14009b9f0, Shutdown_Global_Slot_And_Pointer);

// ---- 0x140118390 -----------------------------------------------------------
// Original name unknown. When the flag at 0x140a62590 is set: releases the slot
// id at 0x140a12230 (0x1401c1d20 with persistent = true), sets the id to -1 and
// clears the flag. Then, if the count at +0xc of the object in 0x140b15418 is
// zero, clears the flag at 0x140b153d0 (and 0x140b153d5) when it equals 1, and
// tail-calls 0x14022a220 on the object at 0x140a7d530.
std::uint64_t Release_Global_Slot_And_Notify(void) {
    if (*reimpl::at<std::uint8_t>(0x140a62590) == 0) {
        return 0;  // rax is not set on this path
    }
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *reimpl::at<std::int32_t>(0x140a12230), true);
    *reimpl::at<std::int32_t>(0x140a12230) = -1;
    *reimpl::at<std::uint8_t>(0x140a62590) = 0;
    auto* owner = *engine::modes::Manager_Field<CountedRecord*,0x38>();
    if (owner->Count_c != 0) {
        return reinterpret_cast<std::uintptr_t>(owner);  // rax holds the global
    }
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() == 1) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 0;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
    }
    // Tail call to the recovered 0x14022a220 (void: its rax is not meaningful).
    leaf::Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>());
    return 0;
}
REIMPL_REPLACE(0x140118390, Release_Global_Slot_And_Notify);

// ---- 0x1400595a0 -----------------------------------------------------------
// Original name unknown. Shutdown step guarded by the flag at 0x140a61a90:
// calls 0x1402d6f20 on 0x140b27e60, 0x1402d2790 on 0x140b27dc0 and 0x140321830
// on 0x140b2b300 with 1, sets the byte at 0x140a79801, releases the slot id at
// 0x140a10b98 (0x1401c1d20 with persistent = true) and resets both ids at
// 0x140a10b98 and 0x140a10b9c to -1, then clears the guard flag.
void Shutdown_Guarded_Globals() {
    if (*reimpl::at<std::uint8_t>(0x140a61a90) == 0) {
        return;
    }
    leaf::Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());
    leaf::Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
    leaf::Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(), true);
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>() = 1;
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *reimpl::at<std::int32_t>(0x140a10b98), true);
    *reimpl::at<std::int32_t>(0x140a10b98) = -1;
    *reimpl::at<std::int32_t>(0x140a10b9c) = -1;
    *reimpl::at<std::uint8_t>(0x140a61a90) = 0;
}
REIMPL_REPLACE(0x1400595a0, Shutdown_Guarded_Globals);

// ---- 0x140102bd0 -----------------------------------------------------------
// Original name unknown. For each 16-byte entry of the global array at
// 0x140a62298 (end at 0x140a622a0), calls slot 11 (+0x58) of the object at
// entry +8 when that object is nonnull. The count is re-read every iteration,
// as the original reloads the bounds after each call.
namespace {
std::int32_t Entries16_Count() {
    auto& images=engine::ui::Control_Images();
    std::int64_t begin=reinterpret_cast<std::int64_t>(images.First);
    std::int64_t end=reinterpret_cast<std::int64_t>(images.Last);
    return static_cast<std::int32_t>((end - begin) >> 4);
}
}  // namespace

void Notify_Entries16_Objects_Slot11() {
    using Method = void (*)(void*);
    std::int32_t index = 0;
    while (index < Entries16_Count()) {
        std::uint8_t* base = reinterpret_cast<std::uint8_t*>(engine::ui::Control_Images().First);
        void* object = *reinterpret_cast<void**>(base + static_cast<std::size_t>(index) * 16 + 8);
        if (object != nullptr) {
            (*static_cast<Method**>(object))[11](object);
        }
        ++index;
    }
}
REIMPL_REPLACE(0x140102bd0, Notify_Entries16_Objects_Slot11);

// ---- 0x1401039f0 -----------------------------------------------------------
// Original name unknown. Calls slot 11 (+0x58) of every pointer in the array
// at 0x140a12150 (count int at 0x140a12158). No null check.
void Notify_Pointer_Array_A_Slot11() {
    using Method = void (*)(void*);
    std::int32_t index = 0;
    while (index < *(&engine::ui::Point_Label_Vector().ActiveCount)) {
        void** items = *(&engine::ui::Point_Label_Vector().Vector);
        void* object = items[index];
        (*static_cast<Method**>(object))[11](object);
        ++index;
    }
}
REIMPL_REPLACE(0x1401039f0, Notify_Pointer_Array_A_Slot11);

// ---- 0x140104290 -----------------------------------------------------------
// Original name unknown. Same as Notify_Pointer_Array_A_Slot11 for the array at
// 0x140a12168 with count int at 0x140a12170.
void Notify_Pointer_Array_B_Slot11() {
    using Method = void (*)(void*);
    std::int32_t index = 0;
    while (index < engine::ui::Minimap_Marker_Vector().ActiveCount) {
        void** items = engine::ui::Minimap_Marker_Vector().Vector;
        void* object = items[index];
        (*static_cast<Method**>(object))[11](object);
        ++index;
    }
}
REIMPL_REPLACE(0x140104290, Notify_Pointer_Array_B_Slot11);

// ---- 0x140149ea0 -----------------------------------------------------------
// Original name unknown. Appends a pointer to a DynamicVectorClass at +0x30.
// A nonnull object first gets its slot 0 called with itself (an AddRef-style
// call). When the count reaches the capacity, the vector grows by
// max(capacity / 10, 10) through 0x1401399c0(vector, new capacity, false,
// true). The object is then stored at the count and the count is incremented.
void Add_Pointer_With_Slot0_Call(void* self, void* object) {
    using Method = void (*)(void*);
    auto* owner = static_cast<PointerVectorOwner*>(self);
    if (object != nullptr) {
        (*static_cast<Method**>(object))[0](object);
    }
    DynamicVectorClass<void*>& vector = owner->Vector_30;
    std::int32_t capacity = static_cast<std::int32_t>(vector.VectorMax);
    if (vector.Count() >= capacity) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) {
            grow = 10;
        }
        leaf::Resize_Reference_Vector_BV(&vector, static_cast<std::uint32_t>(capacity + grow),
                           false, true);
    }
    vector[vector.Count()] = object;
    ++vector.ActiveCount;
}
REIMPL_REPLACE(0x140149ea0, Add_Pointer_With_Slot0_Call);

// ---- 0x14048a9c0 -----------------------------------------------------------
// Original name unknown. Reinitializes the global DynamicVectorClass at
// 0x140a2aa20: clears it with 0x14048a2d0, then calls 0x14048a690 with its
// current capacity (VectorMax), 0 and true. The capacity is read before the
// clear, as the original does.
std::uint64_t Reset_Global_Vector_A20() {
    auto* vector = engine::graphics::Occlusion_Field<DynamicVectorClass<void*>>();
    std::uint32_t capacity = static_cast<std::uint32_t>(vector->VectorMax);
    leaf::Destroy_Pass_Record_Array_OV(vector);
    return static_cast<std::uint64_t>(leaf::Resize_Pass_Cache_PU(vector, capacity, false, true));  // tail call
}
REIMPL_REPLACE(0x14048a9c0, Reset_Global_Vector_A20);

// ---- 0x14048d5a0 -----------------------------------------------------------
// Original name unknown. When the flag at +0x378 of obj is not 0xff, asks slot
// 2 (+0x10) of obj for a pointer with argument 0x46; a nonnull result is passed
// with the int at +0x38 of self to 0x14042f820 and its bool result returned.
// Otherwise (flag 0xff or null pointer) returns true.
bool Query_Object_Slot2_Or_True(void* self, void* object) {
    using Method = void* (*)(void*, std::uint32_t);
    auto* flagged = static_cast<ObjectWithFlag378*>(object);
    if (flagged->Flag_378 != 0xff) {
        void* result = (*static_cast<Method**>(object))[2](object, std::uint32_t{0x46});
        if (result != nullptr) {
            // The callee consumes only RCX and EDX; R8 is incidental.
            return static_cast<bool>(leaf::Type_Ability_Is_Available_CI(result,
                                      static_cast<OwnerWithInt38*>(self)->Value_38));
        }
    }
    return true;
}
REIMPL_REPLACE(0x14048d5a0, Query_Object_Slot2_Or_True);

// ---- 0x14048ce70 -----------------------------------------------------------
// Original name unknown. Ignores its first argument. Works on obj, or on the
// sub object at +0x2b0 of obj when 0x14039b1a0(obj) returns 1 (that sub object
// must be nonnull and its flag at +0x348 must not be 0xff, otherwise it
// returns). Then, if the global at 0x140b15418 is nonnull and its slot 69
// (+0x228) returns a nonnull hook, calls 0x140426d50(hook, subject) and
// 0x14039bcb0(subject).
void Forward_Subject_Through_Global_Hook(void* /*unused*/, void* object) {
    using Method = void* (*)(void*);
    if (object == nullptr) {
        return;
    }
    void* subject = object;
    // 0x14039b1a0 is recovered as gameobject::Has_Link_Object_With_Byte_348.
    if (gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(object))) {
        subject = static_cast<ObjectWithSub2b0*>(object)->Sub_2b0;
        if (subject == nullptr ||
            static_cast<SubObjectWithFlag348*>(subject)->Flag_348 == 0xff) {
            return;
        }
    }
    void* global = *engine::modes::Manager_Field<void*,0x38>();
    if (global == nullptr) {
        return;
    }
    void* hook = (*static_cast<Method**>(global))[69](global);
    if (hook == nullptr) {
        return;
    }
    leaf::Remove_Object_From_Coordinators_NM(hook, subject);
    leaf::Ensure_Movement_Coordinator_UQ(subject);
}
REIMPL_REPLACE(0x14048ce70, Forward_Subject_Through_Global_Hook);

// ---- 0x14013f1d0 -----------------------------------------------------------
// Original name unknown. When value is 1, keeps it only if the predicate
// 0x140177260(0x3c) returns true, otherwise uses 0. Tail-calls 0x140178a00 with
// the result.
void Apply_Mode_Gated_By_Predicate(std::int32_t value) {
    std::int32_t selected = value;
    if (value == 1) {
        if (!static_cast<bool>(leaf::Test_Global_Slot50_Result_Is_Zero(static_cast<std::int32_t>(value + 0x3b)))) {
            selected = 0;
        }
    }
    engine::graphics::Request_Water_Quality(selected);
}
REIMPL_REPLACE(0x14013f1d0, Apply_Mode_Gated_By_Predicate);
