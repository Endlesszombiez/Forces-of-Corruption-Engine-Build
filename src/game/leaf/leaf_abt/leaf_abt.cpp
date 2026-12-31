#include <bit>
#include "game/simulation/behavior_profile.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/audio/animation_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/gameobject/delayed_damage.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/command_file.hpp"
// Leaf ABT. Original method names are unknown except for RTTI class names.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abt/leaf_api_abt.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {
template<class Fn> Fn Slot_ABT(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}

struct Refcount_ABT { void* Vtable; };
// PlanBehaviorClass has a RefCountClass base at +0x10 (ctor 1405f6870).
struct Plan_ABT { std::uint8_t Unknown[0x10]; Refcount_ABT Reference; };
static_assert(offsetof(Plan_ABT, Reference) == 0x10);

// SelectionBehaviorClass / RevealBehaviorClass: owner and initialization flag.
struct Behavior_ABT {
    std::uint8_t Pad00[0x28]; void* Owner;
    std::uint8_t Pad30[0x10]; std::uint8_t Displays_Created;
};
static_assert(offsetof(Behavior_ABT, Owner) == 0x28);
static_assert(offsetof(Behavior_ABT, Displays_Created) == 0x40);
struct Player_ABT {
    std::uint8_t Pad00[0x58]; std::int32_t Index;
    std::uint8_t Pad5c[0xc]; void* Type;
};
static_assert(offsetof(Player_ABT, Index) == 0x58);
static_assert(offsetof(Player_ABT, Type) == 0x68);
struct Player_Type_ABT { std::uint8_t Pad00[0x28b4]; float Color[4]; };
static_assert(offsetof(Player_Type_ABT, Color) == 0x28b4);
struct Type_ABT {
    std::uint8_t Pad00[0x3e]; std::uint8_t Alternate_Scene;
    std::uint8_t Alternate_Scene2; std::uint8_t Alternate_Scene3;
    std::uint8_t Pad41[0x28]; std::uint8_t Hold_Death_Animation;
    std::uint8_t Pad6a[0x38]; std::uint8_t Ignore_Player_Visibility;
    std::uint8_t Pada3[5]; std::uint8_t Scale_By_Hardpoints;
    std::uint8_t Pada9[0x2bf]; std::int32_t Selection_Size;
    std::uint8_t Pad36c[0x1fe0]; float Regeneration_Divisor;
};
static_assert(offsetof(Type_ABT, Alternate_Scene) == 0x3e);
static_assert(offsetof(Type_ABT, Alternate_Scene2) == 0x3f);
static_assert(offsetof(Type_ABT, Alternate_Scene3) == 0x40);
static_assert(offsetof(Type_ABT, Hold_Death_Animation) == 0x69);
static_assert(offsetof(Type_ABT, Ignore_Player_Visibility) == 0xa2);
static_assert(offsetof(Type_ABT, Scale_By_Hardpoints) == 0xa8);
static_assert(offsetof(Type_ABT, Selection_Size) == 0x368);
static_assert(offsetof(Type_ABT, Regeneration_Divisor) == 0x234c);
struct Selection_ABT {
    std::uint8_t Pad00[0x20]; void* Shadow;
    std::uint8_t Pad28[8]; void* Blob; std::uint8_t Visible;
};
static_assert(offsetof(Selection_ABT, Shadow) == 0x20);
static_assert(offsetof(Selection_ABT, Blob) == 0x30);
static_assert(offsetof(Selection_ABT, Visible) == 0x38);
struct Mode_ABT { std::uint8_t Pad00[0x20]; void* Scene; };
static_assert(offsetof(Mode_ABT, Scene) == 0x20);
// alTerrainShadowBlob, RTTI 140818e78; constructor 14012f3e0.
struct Shadow_ABT {
    std::uint8_t Pad00[0x94]; std::uint8_t Enabled;
    std::uint8_t Pad95[0x23]; float Color[4];
    std::uint8_t Padc8[0x18]; std::int32_t Size;
};
static_assert(offsetof(Shadow_ABT, Enabled) == 0x94);
static_assert(offsetof(Shadow_ABT, Color) == 0xb8);
static_assert(offsetof(Shadow_ABT, Size) == 0xe0);
// alBlob, RTTI 140819140; constructor 14013a2d0.
struct Blob_ABT {
    std::uint8_t Pad00[0xcc]; std::uint8_t Flag;
    std::uint8_t Padcd[0x4f]; float Color[4]; std::int32_t Size;
};
static_assert(offsetof(Blob_ABT, Flag) == 0xcc);
static_assert(offsetof(Blob_ABT, Color) == 0x11c);
static_assert(offsetof(Blob_ABT, Size) == 0x12c);
struct Object_ABT;
struct Delayed_Damage_ABT {
    std::uint32_t Cause; float Amount; std::uint32_t Variant;
    std::int32_t Frames; std::int32_t Damage_Group;
    std::uint32_t Padding14; game_stl::String Target;
};
static_assert(sizeof(Delayed_Damage_ABT) == 0x38);
static_assert(offsetof(Delayed_Damage_ABT, Cause) == 0);
static_assert(offsetof(Delayed_Damage_ABT, Amount) == 4);
static_assert(offsetof(Delayed_Damage_ABT, Variant) == 8);
static_assert(offsetof(Delayed_Damage_ABT, Frames) == 0xc);
static_assert(offsetof(Delayed_Damage_ABT, Damage_Group) == 0x10);
static_assert(offsetof(Delayed_Damage_ABT, Target) == 0x18);
struct Locomotor_ABT {
    std::uint8_t Pad00[0x164]; std::uint32_t Transform[12];
    std::uint32_t Previous_Transform[12];
    std::uint8_t Pad1c4[0x2c]; void* Plan;
};
static_assert(offsetof(Locomotor_ABT, Transform) == 0x164);
static_assert(offsetof(Locomotor_ABT, Previous_Transform) == 0x194);
static_assert(offsetof(Locomotor_ABT, Plan) == 0x1f0);
struct Tactical_ABT { std::uint8_t Pad00[0x138]; void* Lists; };
static_assert(offsetof(Tactical_ABT, Lists) == 0x138);
struct Special_ABT { std::uint8_t Pad00[8]; std::uint8_t Events[1]; };
static_assert(offsetof(Special_ABT, Events) == 8);
struct Timed_Behavior_ABT { std::uint8_t Pad00[0x30]; std::uint32_t Next_Frame; };
static_assert(offsetof(Timed_Behavior_ABT, Next_Frame) == 0x30);
struct Model_ABT { std::uint8_t Pad00[0x84]; std::int32_t Animation; };
static_assert(offsetof(Model_ABT, Animation) == 0x84);
struct Scene_ABT { std::uint8_t Pad00[0x10]; std::int32_t Frame; };
static_assert(offsetof(Scene_ABT, Frame) == 0x10);
struct Script_ABT { std::uint8_t Pad00[0x121]; std::uint8_t Finished; };
static_assert(offsetof(Script_ABT, Finished) == 0x121);
struct Lua_Number_ABT { void* Vtable; std::uint32_t References; std::uint32_t Padding0c; double Value; };
static_assert(sizeof(Lua_Number_ABT) == 0x18);
static_assert(offsetof(Lua_Number_ABT, References) == 8);
static_assert(offsetof(Lua_Number_ABT, Value) == 0x10);
struct Lua_Type_ABT { void* Unknown; Lua_Type_ABT* Parent; };
static_assert(offsetof(Lua_Type_ABT, Parent) == 8);
struct Hardpoint_Data_ABT { std::uint8_t Pad00[0x4d]; std::uint8_t Alive; };
static_assert(offsetof(Hardpoint_Data_ABT, Alive) == 0x4d);
struct Hardpoint_ABT { std::uint8_t Pad00[0x20]; Hardpoint_Data_ABT* Data; };
static_assert(offsetof(Hardpoint_ABT, Data) == 0x20);
struct Hardpoints_ABT { std::uint8_t Pad00[8]; Hardpoint_ABT** Items; std::int32_t Count; };
static_assert(offsetof(Hardpoints_ABT, Items) == 8);
static_assert(offsetof(Hardpoints_ABT, Count) == 0x10);
// GameObjectClass: offsets also agree with gameobject/game_object.hpp.
struct Object_ABT {
    void* Vtable; std::uint8_t Pad08[0x30]; std::uint8_t Signal_Generator[0x18];
    std::uint8_t Pad50[8]; std::int32_t Player;
    std::uint32_t Pad5c; game_stl::Vector<Delayed_Damage_ABT> Delayed_Damage;
    float Position[3]; std::uint8_t Pad84[0x14]; float Angle;
    std::uint8_t Pad9c[0xc]; Locomotor_ABT* Locomotor; Selection_ABT* Selection;
    std::uint8_t Padb8[0x38]; Tactical_ABT* Tactical;
    std::uint8_t Padf8[8]; Special_ABT* Special;
    std::uint8_t Pad108[0x140]; std::uint32_t Transform[12]; void** Behaviors;
    std::uint8_t Pad280[0x10]; std::int32_t Behavior_Count; std::uint32_t Pad294;
    Type_ABT* Type; void* Model;
    std::uint8_t Pad2a8[0x10]; Mode_ABT* Mode;
    std::uint8_t Pad2c0[0x10]; Hardpoints_ABT* Hardpoints; Script_ABT* Script;
    Object_ABT* Attached_To; std::uint8_t Pad2e8[8]; std::int32_t Bone;
    std::uint32_t Pad2f4; void* Attached_Model;
    std::uint8_t Pad300[0x20]; float Decaying_Value;
    std::uint8_t Pad324[0x7c]; std::uint8_t Flags; std::uint8_t Flags1;
    std::uint8_t Flags2; std::uint8_t Pad3a3[4]; std::uint8_t Pause_Animation;
};
static_assert(offsetof(Object_ABT, Signal_Generator) == 0x38);
static_assert(offsetof(Object_ABT, Player) == 0x58);
static_assert(offsetof(Object_ABT, Delayed_Damage) == 0x60);
static_assert(offsetof(Object_ABT, Position) == 0x78);
static_assert(offsetof(Object_ABT, Angle) == 0x98);
static_assert(offsetof(Object_ABT, Locomotor) == 0xa8);
static_assert(offsetof(Object_ABT, Selection) == 0xb0);
static_assert(offsetof(Object_ABT, Tactical) == 0xf0);
static_assert(offsetof(Object_ABT, Special) == 0x100);
static_assert(offsetof(Object_ABT, Transform) == 0x248);
static_assert(offsetof(Object_ABT, Behaviors) == 0x278);
static_assert(offsetof(Object_ABT, Behavior_Count) == 0x290);
static_assert(offsetof(Object_ABT, Type) == 0x298);
static_assert(offsetof(Object_ABT, Model) == 0x2a0);
static_assert(offsetof(Object_ABT, Mode) == 0x2b8);
static_assert(offsetof(Object_ABT, Hardpoints) == 0x2d0);
static_assert(offsetof(Object_ABT, Script) == 0x2d8);
static_assert(offsetof(Object_ABT, Attached_To) == 0x2e0);
static_assert(offsetof(Object_ABT, Bone) == 0x2f0);
static_assert(offsetof(Object_ABT, Attached_Model) == 0x2f8);
static_assert(offsetof(Object_ABT, Decaying_Value) == 0x320);
static_assert(offsetof(Object_ABT, Flags) == 0x3a0);
static_assert(offsetof(Object_ABT, Flags1) == 0x3a1);
static_assert(offsetof(Object_ABT, Flags2) == 0x3a2);
static_assert(offsetof(Object_ABT, Pause_Animation) == 0x3a7);

// Signature from call sites 1403a7075/708d/70a8/70b3 and
// 1403a70e1/70fd/710e/7116: RCX provider only; RAX is a pointer.
// RDX, when loaded here, holds the vtable used to address the call.
void* Object_Scene_ABT(Object_ABT* object) {
    auto* type = object->Type;
    if (!type) return nullptr;
    void* scene = object->Mode->Scene;
    const std::size_t slot = type->Alternate_Scene ? 33 :
        type->Alternate_Scene2 ? 34 : type->Alternate_Scene3 ? 35 : 32;
    return Slot_ABT<void* (*)(void*)>(scene, slot)(scene);
}

// LuaValue<double,4> query: signature from call sites 1403a7337/733f/
// 7363/7375 and 1403a739c/73a4/7489/73d0. Only RCX survives as a defined
// argument at each call. Slots 0/1 acquire/release; slot 4 returns RTTI chain.
Lua_Number_ABT* Get_Script_Number_ABT(void* script, const char* name) {
    void* value = leaf::Forward_Object58_Flag_Entry(script, const_cast<char*>(name), 0);
    if (!value) return nullptr;
    Slot_ABT<void (*)(void*)>(value, 0)(value);
    auto* type = Slot_ABT<Lua_Type_ABT* (*)(void*)>(value, 4)(value);
    Lua_Number_ABT* result = nullptr;
    while (type) {
        if (engine::lua::Type_Matches(type,0x140a157c0)) {
            Slot_ABT<void (*)(void*)>(value, 0)(value);
            result = static_cast<Lua_Number_ABT*>(value);
            break;
        }
        type = type->Parent;
    }
    Slot_ABT<void (*)(void*)>(value, 1)(value);
    return result;
}
}

namespace leaf {

bool Execute_Console_File_ABT(const char* filename) {
    return engine::console::Execute_Command_File(filename);
}
REIMPL_REPLACE(0x140060260, leaf::Execute_Console_File_ABT);

void RevealBehavior_Mark_Grid_ABT(void* self, void* object, void* player) {
    // Assignment ruling / rule 15: all return paths have only residual RAX.
    if (static_cast<Behavior_ABT*>(self)->Owner == object && player) {
        Mark_Object_Grid_Circle_ABP(*engine::modes::Manager_Field<void*,0x38>(),
            static_cast<Player_ABT*>(player)->Index, object, 0.0f);
    }
}
REIMPL_REPLACE(0x140537390, leaf::RevealBehavior_Mark_Grid_ABT);

std::uint32_t Load_Plan_List_ABT(void* self, void* input) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    std::uint32_t value = 0;
    void* token;
    while (List_Front_Value_Or_Null_LO_Entry(self)) {
        auto* plan = static_cast<Plan_ABT*>(Take_First_Membership(self, &token));
        if (plan) {
            // RefCountClass slot 1; signature from call site 14072598a:
            // RCX is the +0x10 base; no other argument is defined after Pop.
            Slot_ABT<void (*)(void*)>(&plan->Reference, 1)(&plan->Reference);
        }
    }
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 1: {
                    std::uint64_t identity = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&identity, 8, nullptr));
                    foundation::register_saved_identity(identity, reinterpret_cast<std::uint64_t>(self));
                    break;
                }
                case 2: reader->Read(&value, 4, nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 3: {
            void* storage = game_stl::Game_New(0xb0);
            auto* plan = static_cast<Plan_ABT*>(storage ? Construct_Plan_Behavior_QF(storage) : nullptr);
            // The callee's extra integer arguments are don't-care pass-throughs (rule 9).
            success &= static_cast<std::uint8_t>(Load_Script_State_ABR(plan, input, 0, 0));
            if (Prepend_Intrusive_Membership_BS(self, plan, 1)) {
                // RefCountClass slot 0, 140725a10: RCX +0x10 only, signature from call site.
                Slot_ABT<void (*)(void*)>(&plan->Reference, 0)(&plan->Reference);
            }
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return success; // movzx eax,sil.
}
REIMPL_REPLACE(0x140725940, leaf::Load_Plan_List_ABT);

void Create_Object_Ground_Displays_ABT(void* self, void* object) {
    // Rule 15: the routine only returns residual call/compare temporaries.
    auto* behavior = static_cast<Behavior_ABT*>(self);
    auto* obj = static_cast<Object_ABT*>(object);
    if (behavior->Displays_Created) return;
    behavior->Displays_Created = 1;
    auto* selection = obj->Selection;
    if (!selection) return;
    const auto size = obj->Type->Selection_Size;
    const bool special = leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), obj->Player);
    const float* source;
    if (special) {
        source = static_cast<const float*>(Lookup_Owner_Table_Element_SE(player));
    } else {
        // The original still forms +0x28b4 if player or its Type is null.
        auto* type = static_cast<Player_Type_ABT*>(player ? static_cast<Player_ABT*>(player)->Type : nullptr);
        source = type->Color;
    }
    float color[4];
    Copy_Float4(color, source);
    if (size > 0) {
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        // Mode slot 28: signature from call site 1403c1a6f, RCX only, EAX read.
        if (Slot_ABT<std::int32_t (*)(void*)>(mode, 28)(mode) == 1) {
            void* storage = game_stl::Game_New(0x148);
            void* shadow = storage ? Construct_Shadow_Blob_TY(storage) : nullptr;
            if (selection->Shadow != shadow) {
                if (selection->Shadow) {
                    // alTerrainShadowBlob RefCount slots 1/0; signature from call sites
                    // 1403c1aa9 and 1403c1abb: only RCX is defined; return ignored.
                    Slot_ABT<void (*)(void*)>(selection->Shadow, 1)(selection->Shadow);
                }
                selection->Shadow = shadow;
                if (shadow) Slot_ABT<void (*)(void*)>(shadow, 0)(shadow);
            }
            static_cast<Shadow_ABT*>(selection->Shadow)->Size = size;
            float copy[4];
            float* temporary = Copy_Float4(copy, color);
            std::memcpy(static_cast<Shadow_ABT*>(selection->Shadow)->Color, temporary, sizeof copy);

            static_cast<Shadow_ABT*>(selection->Shadow)->Enabled = 1;
            Set_Byte_2c_Unless_Owner_Thread(selection->Shadow, 0);
            void* scene = obj->Mode->Scene;
            // Scene-provider slot 32; signature from call site 1403c1b11:
            // RCX only; full RAX is used as a pointer.
            void* root = Slot_ABT<void* (*)(void*)>(scene, 32)(scene);
            if (root && SceneClass_Get_Root_LW(root)) {
                Append_Child_And_Set_Owner_BS(SceneClass_Get_Root_LW(root), selection->Shadow);
            }
        } else {
            mode = *engine::modes::Manager_Field<void*,0x38>();
            // Same slot/signature, second call at 1403c1b57 (not cached).
            if (Slot_ABT<std::int32_t (*)(void*)>(mode, 28)(mode) == 2) {
                void* storage = game_stl::Game_New(0x170);
                void* blob = storage ? Construct_Blob_QB(storage) : nullptr;
                if (selection->Blob != blob) {
                    if (selection->Blob) {
                        // alBlob RefCount slots 1/0; signature from call sites
                        // 1403c1b91 / 1403c1ba3: RCX only; result ignored.
                        Slot_ABT<void (*)(void*)>(selection->Blob, 1)(selection->Blob);
                    }
                    selection->Blob = blob;
                    if (blob) Slot_ABT<void (*)(void*)>(blob, 0)(blob);
                }
                static_cast<Blob_ABT*>(selection->Blob)->Size = size;
                float copy[4];
                float* temporary = Copy_Float4(copy, color);
                std::memcpy(static_cast<Blob_ABT*>(selection->Blob)->Color, temporary, sizeof copy);

                static_cast<Blob_ABT*>(selection->Blob)->Flag = 0;
                void* scene = obj->Mode->Scene;
                // Signature from call site 1403c1bee: slot 32, RCX only, pointer result.
                void* root = Slot_ABT<void* (*)(void*)>(scene, 32)(scene);
                if (root) {
                    // Signature from call site 1403c1bff: slot 15, RCX only;
                    // RDX is the vtable scratch, not an argument.
                    root = Slot_ABT<void* (*)(void*)>(root, 15)(root);
                    // Signature from call site 1403c1c0c: slot 21; RCX root,
                    // RDX blob; R8 holds the vtable scratch; return ignored.
                    Slot_ABT<void (*)(void*, void*)>(root, 21)(root, selection->Blob);
                }
            }
        }
        Update_Object_Ground_Displays_ABN(self, object);
    }

}
REIMPL_REPLACE(0x1403c19c0, leaf::Create_Object_Ground_Displays_ABT);

void Update_Game_Object_ABT(void* self, std::uint32_t frame, std::uint8_t animation_only) {
    // Rule 15: no path defines a deliberate integer return value.
    auto* obj = static_cast<Object_ABT*>(self);
    if (!animation_only && (!(obj->Flags & 8) || !obj->Type->Hold_Death_Animation)) {
        if (auto* locomotor = obj->Locomotor) {
            // Scalar dword copies preserve the original's overlap/order behavior.
            for (std::size_t i = 0; i < 12; ++i) locomotor->Previous_Transform[i] = locomotor->Transform[i];
            locomotor = obj->Locomotor;
            for (std::size_t i = 0; i < 12; ++i) locomotor->Transform[i] = obj->Transform[i];
            if (leaf_dh::Claim_Index_From_Manager(obj->Locomotor)) {
                if (obj->Locomotor && obj->Locomotor->Plan) {
                    void* receiver = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x220>(obj->Locomotor->Plan));
                    if (receiver) {
                        // Signature from call site 1403a6d3a, slot 4:
                        // RCX receiver, RDX object; R8 is the vtable scratch.
                        Slot_ABT<void (*)(void*, void*)>(receiver, 4)(receiver, obj);
                        // Signature from call site 1403a6d4a, slot 3:
                        // RCX receiver, RDX object, R8D zero; R9 is vtable scratch.
                        Slot_ABT<void (*)(void*, void*, std::uint32_t)>(receiver, 3)(receiver, obj, 0);
                    }
                }
                Dispatch_Optional_Signal_UB(statics::Signal_Generator(), obj->Signal_Generator, 0x17, 0);
            }
        }
        if (obj->Tactical) Prune_Eleven_Lists_LA_Entry(obj->Tactical->Lists);

        auto& pending = obj->Delayed_Damage;
        const auto count = [&pending]() {
            return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(pending.Last) -
                reinterpret_cast<std::intptr_t>(pending.First)) / 0x38);
        };
        std::uint32_t index = 0;
        if (count() != 0) {
            do {
                auto* damage = pending.First + index;
                if (damage->Frames <= 0) {
                    ++index;
                } else {
                    --damage->Frames;
                    damage = pending.First + index;
                    if (damage->Frames > 0) {
                        ++index;
                    } else {
                        const char* target = damage->Target.Size ? damage->Target.c_str() : nullptr;
                        Take_Damage_ZT(obj, damage->Cause, damage->Amount, nullptr, target,
                            nullptr, nullptr, 0, 0, damage->Variant, damage->Damage_Group, nullptr, 0, nullptr);
                        if (count() <= 1) {
                            gameobject::Clear_Delayed_Damage(&pending);
                            break;
                        }
                        auto* end = pending.Last;
                        auto* next = pending.First + index + 1;
                        if (next != end) {
                            auto* destination = next - 1;
                            do {
                                destination->Cause = next->Cause;
                                destination->Amount = next->Amount;
                                destination->Variant = next->Variant;
                                destination->Frames = next->Frames;
                                destination->Damage_Group = next->Damage_Group;
                                Move_Assign_String_KX_Entry(&destination->Target, &next->Target);
                                ++next;
                                ++destination;
                            } while (next != end);
                            end = pending.Last;
                        }
                        gameobject::Destroy_Delayed_Damage(end - 1);
                        --pending.Last;
                    }
                }
            } while (static_cast<std::uint64_t>(index) < count());
        }

        // The signed byte truncation of the array index is intentional.
        auto behavior_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(obj->Behavior_Count) - 1u);
        while (behavior_index >= 0) {
            void* behavior = obj->Behaviors[static_cast<std::int8_t>(behavior_index)];
            if (frame >= static_cast<Timed_Behavior_ABT*>(behavior)->Next_Frame &&
                tiny::Dword_Field_Equals<0x3c,0>(behavior)) {
                // BehaviorClass slot 6, signature from call site 1403a6f7d:
                // RCX behavior, RDX object, R8D frame; return ignored.
                const auto update=Slot_ABT<void (*)(void*, void*, std::uint32_t)>(behavior, 6);
                engine::simulation::Behavior_Profile::Span span(update);
                update(behavior, obj, frame);
            }
            behavior_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(behavior_index) - 1u);
        }
        if (obj->Flags1 & 1) {
            Update_Object_Transform_XK(obj, 0);
            if (obj->Selection && obj->Selection->Visible) {
                // GameObjectClass slot 2, signature from call site 1403a6fb5:
                // RCX object and EDX interface id 2; RAX pointer result.
                void* behavior = Slot_ABT<void* (*)(void*, std::uint32_t)>(obj, 2)(obj, 2);
                if (behavior) Update_Object_Ground_Displays_ABN(behavior, obj);
            }
        }
        if (obj->Model && static_cast<Model_ABT*>(obj->Model)->Animation != -1) {
            auto kind = static_cast<std::uint32_t>(statics::Field_If_Attached_Or_Minus_One<0xc4>(static_cast<const std::uint8_t*>(obj->Model)));
            if (Is_Projected_Scene_Type(kind)) {
                // Exact original binary32 pi, 2 and 360; retain the operation order.
                static_assert(std::bit_cast<std::uint32_t>(0x1.921fb6p+1f) == 0x40490fdbu);
                static_assert(std::bit_cast<std::uint32_t>(2.0f) == 0x40000000u);
                static_assert(std::bit_cast<std::uint32_t>(360.0f) == 0x43b40000u);
                float angle = 0x1.921fb6p+1f * 2.0f;
                angle = angle / 360.0f;
                angle = angle * obj->Angle;
                Update_Projected_Position_BZ(obj->Model, obj->Position, angle,
                    *engine::simulation::Synchronizer_Field<std::int32_t,0x0>(), 0);
            }
        }
    }

    if (obj->Model) {
        if (auto* attached = obj->Attached_To) {
            engine::simulation::Work_Profile::Span attachment_time(engine::simulation::Work_Profile::Attachments);
            void* attached_scene = Object_Scene_ABT(attached);
            void* scene = Object_Scene_ABT(obj);
            if (attached_scene != scene && obj->Attached_To->Model) {
                obj->Attached_Model = game::Get_Hierarchy_Model(obj->Attached_To->Model);
                if (obj->Attached_Model) {
                    // rsp+0x70..0x9f is a 0x30-byte Matrix3D; the query can
                    // leave it unwritten on failure, and its address is still passed.
                    float matrix[12];
                    alHModel_Copy_Matrix_NF(obj->Attached_Model, obj->Bone, matrix);
                    // Signature from call site 1403a716c, model slot 5:
                    // RCX model, RDX &matrix; no XMM register defined after query.
                    Slot_ABT<void (*)(void*, const float*)>(obj->Model, 5)(obj->Model, matrix);
                }
            }
        }
        if (!obj->Type->Ignore_Player_Visibility) {
            void* player = Current_Pointer(::players::Primary_Field<void>());
            // 1402824d0 has an existing typed header; RDX is the object's player id.
            const bool visible = leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(player), obj->Player);
            const bool old = ::leaf::Target48_Flag30_Or_True_J_Entry(obj->Model);
            if (visible != old) Set_Flag_Pair(obj->Model, static_cast<std::uint8_t>(visible));
        }
        if (!obj->Pause_Animation) {
            const float before = Gated_Float_Or_Minus1(obj->Model);
            // mov eax of the unsigned tick followed by cvtsi2ss xmm1,rax.
            const float elapsed = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            {
                engine::simulation::Work_Profile::Span animation_time(engine::simulation::Work_Profile::Animations);
                Update_Model_Animations_RS(obj->Model, elapsed, 0);
            }
            const float after = Gated_Float_Or_Minus1(obj->Model);
            if (after >= 0.0f && before >= 0.0f && after != before) {
                void* animation = obj->Model;
                if (animation) {
                    // alRenderObject slot 0 (AddRef), signature from call site
                    // 1403a7246: RCX model only; other volatile args undefined.
                    Slot_ABT<void (*)(void*)>(animation, 0)(animation);
                }
                Dispatch_Animation_Events_XJ(audio::Animation_Field<void,0x0>(), &animation,
                    before, after, obj->Position, obj);
            }
        }
        if (obj->Flags & 8) {
            float current;
            std::uint32_t frames;
            if (obj->Model) {
                current = Gated_Float_Or_Minus1(obj->Model);
                frames = obj->Model ? Model_Get_Animation_Frame_Count_LX(obj->Model) : 0;
            } else {
                current = (-0x1p+0f); // -1.
                frames = 0;
            }
            if (current + (0x1.4p+1f) >= static_cast<float>(static_cast<std::int32_t>(frames))) {
                obj->Flags &= 0xf7;
            }
        }
    }

    if (!animation_only) {
        if (obj->Special) Dispatch_Scheduled_Events_UM(obj->Special->Events, frame);
        if (obj->Script && !(obj->Flags & 2)) {
            // Both strings, the Lua RTTI token and vtable were checked against
            // the RIP-relative bytes at 1403a7316..1403a74a5.
            auto* rate = Get_Script_Number_ABT(obj->Script, engine::lua::binding_names::ServiceRate);
            auto* last = Get_Script_Number_ABT(obj->Script, engine::lua::binding_names::LastService);
            const float now = static_cast<float>(static_cast<Scene_ABT*>(obj->Mode->Scene)->Frame) *
                *engine::simulation::Synchronizer_Field<float,0x24>();
            if (rate && (!last || static_cast<double>(now) - last->Value > rate->Value)) {
                Resume_Script_Threads_YZ(obj->Script);
                if (!obj->Script->Finished) {
                    if (!last) {
                        void* storage = game_stl::Game_New(0x18);
                        if (storage) {
                            last = static_cast<Lua_Number_ABT*>(storage);
                            last->References = 0;
                            engine::lua::Initialize_Number_Header(last);
                            // LuaValue<double,4> slot 0 target 1401f92b0;
                            // signature from call site 1403a7455: RCX only.
                            (*reinterpret_cast<void(***)(void*)>(last))[0](last);
                        }
                        const float delay = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),
                            0.0f, static_cast<float>(rate->Value));
                        last->Value = static_cast<double>(-delay);
                    } else {
                        last->Value = static_cast<double>(now);
                    }
                    Forward_Object58_Two_Pointers_Entry(obj->Script, last, const_cast<char*>(engine::lua::binding_names::LastService));
                } else if (obj->Script) {
                    // LuaScriptClass slot 1; signature from call site
                    // 1403a74be: RCX script only; return ignored.
                    Slot_ABT<void (*)(void*)>(obj->Script, 1)(obj->Script);
                    obj->Script = nullptr;
                }
            }
            // LuaValue<double,4> slot 1; signatures from call sites
            // 1403a74d7 and 1403a74e5: RCX only; return ignored.
            if (last) Slot_ABT<void (*)(void*)>(last, 1)(last);
            if (rate) Slot_ABT<void (*)(void*)>(rate, 1)(rate);
        }
        if (obj->Hardpoints && !(obj->Flags & 0x40)) {
            const auto count = obj->Hardpoints->Count;
            if (count > 0) {
                std::int32_t alive = 0;
                auto** hardpoint = obj->Hardpoints->Items;
                for (std::int32_t i = 0; i < count; ++i, ++hardpoint) {
                    if (*hardpoint && (*hardpoint)->Data->Alive == 1) ++alive;
                }
                if (alive > 0 && obj->Type->Scale_By_Hardpoints == 1) {
                    float fraction = Get_Level_Hardpoint_Ratio_RO(obj) + *engine::config::Game_Constants_Field<float,0x1578>();
                    const float one = (1.0f);
                    if (!(one > fraction)) fraction = one; // Includes unordered COMISS.
                    if (Get_Speed_Fraction_RN(obj) > fraction) {
                        gameobject::Update_Scaled_Unknown5C(static_cast<GameObjectClass*>(self), fraction);
                    }
                }
            }
            engine::simulation::Work_Profile::Span hardpoint_time(engine::simulation::Work_Profile::Hardpoints);
            Update_Hardpoint_Damage_ABB(obj, frame);
        }
        obj->Decaying_Value = *engine::config::Game_Constants_Field<float,0x117a4>() * obj->Decaying_Value;
    }
    if ((obj->Flags2 & 4) && !(obj->Flags & 0x40) && obj->Type->Regeneration_Divisor > 0.0f) {
        float amount = Get_Modified_Speed_RJ(obj->Type, obj);
        amount = amount / obj->Type->Regeneration_Divisor;
        amount = amount / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        if (amount > 0.0f) {
            const float spread = amount / *reimpl::at<float>(0x140805898); // 10.
            amount = amount + foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), -spread, spread);
            if (amount > 0.0f) Damage_Object_ZI(obj, 0x11, amount, nullptr, nullptr, -1, -1);
        }
    }
}
REIMPL_REPLACE(0x1403a6b80, leaf::Update_Game_Object_ABT);

} // namespace leaf
