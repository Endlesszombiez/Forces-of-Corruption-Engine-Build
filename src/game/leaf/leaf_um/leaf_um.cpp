#include "game/ai/player_restore.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/gameobject/aim_query.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/tick_attachments.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/ai/plan_save.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include <cstring>
#include <vector>
#include "game/modes/terrain_grid.hpp"
#include "game/ai/planet_target.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/leaf/leaf_ez/leaf_api_ez.hpp"
#include "game/story/queued_events.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/game_scene.hpp"
#include "game/audio/music_database.hpp"
#include <cstdlib>
#include "game/ai/plan_manager.hpp"
#include "game/story/definition_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/event_mutators.hpp"
#include "game/lua/cleanup.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/platform/steam_context.hpp"
#include "game/gui/resource_script.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/application/runtime.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/camera_geometry.hpp"
#include <stdexcept>
#include "game/render/terrain_shadow_resources.hpp"
#include "game/xml/document.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_um.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>

namespace {
// Original names unknown. Layouts established by the field accesses at
// 0x1406e0923 and 0x1404f6b60 respectively.
struct Flag_Evaluator_UM {
    std::uint8_t Padding[0xa0];
    void* Flags;
};
static_assert(offsetof(Flag_Evaluator_UM, Flags) == 0xa0);
struct Pending_Owner_UM {
    std::uint8_t Padding[0x28];
    game_stl::Vector<void*> Pending;
    std::uint8_t Padding40[0x68];
    std::int32_t State;
};
static_assert(offsetof(Pending_Owner_UM, Pending) == 0x28);
static_assert(offsetof(Pending_Owner_UM, State) == 0xa8);
struct Pending_Object_UM {
    std::uint8_t Padding[0x38];
    std::uint8_t Signal_Source[0xc8];
    void* List_User;
    std::uint8_t Padding108[0x22b];
    std::uint8_t Owner_Id;
    std::uint8_t Padding334[0x6c];
    std::uint8_t Flags;
};
static_assert(offsetof(Pending_Object_UM, Signal_Source) == 0x38);
static_assert(offsetof(Pending_Object_UM, List_User) == 0x100);
static_assert(offsetof(Pending_Object_UM, Owner_Id) == 0x333);
static_assert(offsetof(Pending_Object_UM, Flags) == 0x3a0);
struct List_User_Base_UM { std::uint8_t Padding[8]; std::uint8_t User; };
static_assert(offsetof(List_User_Base_UM, User) == 8);
}

namespace leaf {
// CRT table entries 0x1407ff158 and 0x1407ff450. RIP targets checked
// against the image strings Original_Target_Owner_Changed / Fleet_Destoyed.
void Register_Original_Target_Owner_Callback_UM() {
    Set_Deferred_Callback_UB(5,const_cast<char*>("Original_Target_Owner_Changed"));
}
REIMPL_REPLACE(0x14001b200, Register_Original_Target_Owner_Callback_UM);
void Register_Fleet_Destroyed_Callback_UM() {
    Set_Deferred_Callback_UB(3,const_cast<char*>("Fleet_Destoyed"));
}
REIMPL_REPLACE(0x14001cbe0, Register_Fleet_Destroyed_Callback_UM);
// Callback registered at 0x14072f966; target declaration fixes all arguments.
bool Find_Nearest_Allied_Distance_UM(void* self, void* script, double* distance) {
    return Find_Nearest_Matching_Distance_UD(self, script, distance, 1);
}
REIMPL_REPLACE(0x14072d5a0, Find_Nearest_Allied_Distance_UM);
std::uint32_t Evaluate_Composite_Flag_UM(void* self, void* context, double* output) {
    game_stl::String name;
    name.Pointer = nullptr;
    game_stl::Construct_Empty(&name);
    std::uint32_t result = 0;
    if (Find_Typed_Name_UC(context, *engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ec4>(), &name)) {
        auto* evaluator = static_cast<Flag_Evaluator_UM*>(self);
        // 0x140854f30 contains the original double constant 1.0.
        *output = (Lookup_Composite_Flag_KZ(evaluator->Flags, &name, 0) & 0xff) != 0 ? 1.0 : 0.0;
        result = 1;
    }
    game_stl::Tidy(&name);
    return result;
}
REIMPL_REPLACE(0x1406e08e0, Evaluate_Composite_Flag_UM);
void Add_Pending_Object_UM(void* self, void* object, std::uint8_t force) {
    if (object == nullptr) return;
    auto* item = static_cast<Pending_Object_UM*>(object);
    auto* owner = static_cast<Pending_Owner_UM*>(self);
    if ((item->Flags & 2) != 0 || item->Owner_Id == 0xff) return;
    if (force == 0 && Forward_Manager_Target_To_Tail(object) != 0) return;
    for (void** it = owner->Pending.First; it != owner->Pending.Last; ++it) {
        if (*it == object) return;
    }
    if (owner->Pending.Last == owner->Pending.End) {
        const auto value = reinterpret_cast<std::uint64_t>(object);
        Insert_Qword_Vector_TB(&owner->Pending, owner->Pending.Last, &value);
    } else {
        *owner->Pending.Last = object;
        ++owner->Pending.Last;
    }
    if (owner->State == 0) owner->State = 1;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), item->Signal_Source, self, 0x10);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(), item->Signal_Source, 9, 0);
    if (item->List_User != nullptr) {
        // Existing native visitor receives the adjusted ListUser owner.
        Visit_Listed_Objects_Slot22_EZ(&static_cast<List_User_Base_UM*>(item->List_User)->User);
    }
}
REIMPL_REPLACE(0x1404f6b60, Add_Pending_Object_UM);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include <cstring>
namespace {
// Chunk loader: reference state begins at +0x10, reset cursor at +0xd0.
struct Chunk_State_UM {
    std::uint8_t Padding[0x10];
    std::uint8_t Reference_State[0xb8];
    void* First;
    void* Cursor;
};
static_assert(offsetof(Chunk_State_UM, Reference_State) == 0x10);
static_assert(offsetof(Chunk_State_UM, First) == 0xc8);
static_assert(offsetof(Chunk_State_UM, Cursor) == 0xd0);
struct Steam_Context_UM {
    std::uint8_t Padding[0x10];
    void* Friends;
    void* Utils;
};
static_assert(offsetof(Steam_Context_UM, Friends) == 0x10);
static_assert(offsetof(Steam_Context_UM, Utils) == 0x18);
struct Story_Lists_UM {
    std::uint8_t Padding[0x18];
    game_stl::String Name;
    std::uint8_t Padding38[0x328];
    game_stl::Vector<game_stl::String> First;
    game_stl::Vector<game_stl::String> Second;
};
static_assert(offsetof(Story_Lists_UM, Name) == 0x18);
static_assert(offsetof(Story_Lists_UM, First) == 0x360);
static_assert(offsetof(Story_Lists_UM, Second) == 0x378);
// Lua table entries: two {type, string} descriptions, stride 0x50.
struct Lua_Description_UM {
    std::int32_t Type;
    std::uint32_t Padding;
    game_stl::String Text;
};
static_assert(offsetof(Lua_Description_UM, Type) == 0x0);
static_assert(offsetof(Lua_Description_UM, Text) == 8);
static_assert(sizeof(Lua_Description_UM) == 0x28);
struct Lua_Pair_UM { Lua_Description_UM Key; Lua_Description_UM Value; };
static_assert(offsetof(Lua_Pair_UM, Key) == 0x0);
static_assert(offsetof(Lua_Pair_UM, Value) == 0x28);
static_assert(sizeof(Lua_Pair_UM) == 0x50);
}
namespace leaf {
std::uint32_t Load_Object_Chunks_UM(void* self, void* input) {
    auto* state = static_cast<Chunk_State_UM*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: {
            state->Cursor = state->First;
            std::uint8_t references_ok = 1;
            std::int32_t reference_count = 0;
            std::int32_t reference_index = 0;
            while (reader->Open_Chunk()) {
                references_ok &= static_cast<std::uint8_t>(Load_Object_State_Chunk_UD(state->Reference_State, input, &reference_index, &reference_count));
                reader->Close_Chunk();
            }
            result &= references_ok;
            break;
        }
        case 1:
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self));
                } else result = 0;
                reader->Close_Micro_Chunk();
            }
            break;
        default: result = 0; break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14041d020, Load_Object_Chunks_UM);
bool Play_Selected_Sfx_Event_UM() {
    game_stl::WString text;
    text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
    game_stl::String control;
    control.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    control.Size = 0x12; control.Capacity = 0x1f;
    // RIP operands 0x14005bcf6 and 0x14005bd1c together copy 18 bytes.
    std::memcpy(control.Pointer, "IDC_SFXEVENTS_LIST", 18);
    control.Pointer[18] = 0;
    const auto selected = static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a10b98), reinterpret_cast<const std::string*>(&control), &text, nullptr, nullptr, nullptr));
    game_stl::Tidy(&control);
    if (selected != -1) {
        auto* event = foundation::Pointer_Vector_50_Element(audio::Music_Field<void,0x0>(), selected);
        if (event != nullptr) {
            Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
            Queue_Playback_TX(audio::Music_Field<void,0x0>(), event, 0, 0, 0);
        }
    }
    game_stl::Tidy(&text);
    return true;
}
REIMPL_REPLACE(0x14005bcd0, Play_Selected_Sfx_Event_UM);
void Open_Steam_Store_UM() {
    game_stl::String url;
    url.Pointer = nullptr; game_stl::Construct_Empty(&url);
    using Context_Init = Steam_Context_UM* (*)(void*);
    const auto init = &engine::steam::Context_Call<Context_Init>; // SteamInternal_ContextInit IAT.
    auto* context = init(nullptr);
    // ISteamUtils slot 9 GetAppID. Signature from call site 0x140071e3d:
    // rcx = utils, return read as eax; all other volatile registers undefined.
    const auto app = (*static_cast<std::uint32_t (***)(void*)>(context->Utils))[9](context->Utils);
    Format_String_UA(&url, "http://store.steampowered.com/app/%d/", app);
    context = init(nullptr);
    // ISteamFriends slot 30 ActivateGameOverlayToWebPage. Signature from
    // call site 0x140071e79: rcx = friends, rdx = URL, return unused.
    (*static_cast<void (***)(void*, const char*)>(context->Friends))[30](context->Friends, url.c_str());
    game_stl::Tidy(&url);
}
REIMPL_REPLACE(0x140071e10, Open_Steam_Store_UM);
void Replace_Story_List_Parameters_UM(void* self, const void* match, const void* replacement) {
    auto* story = static_cast<Story_Lists_UM*>(self);
    auto* from = static_cast<const game_stl::String*>(match);
    auto* to = static_cast<const game_stl::String*>(replacement);
    auto replace = [&](game_stl::Vector<game_stl::String>& list) {
        if (list.Last == list.First) return;
        std::uint32_t index = 0;
        do {
            auto* value = list.First + index;
            if (value->Size == from->Size && std::memcmp(value->c_str(), from->c_str(), value->Size) == 0) {
                if (value != to) Assign_String_TA(value, to->c_str(), to->Size);
                Story_Log_Printf_NL("EVENT %s, replacing %s with %s\015\012", story->Name.c_str(), from->c_str(), to->c_str());
            }
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(list.Last - list.First));
    };
    replace(story->First);
    replace(story->Second);
    Replace_Story_Parameters_UC(self, match, replacement);
}
REIMPL_REPLACE(0x14045e030, Replace_Story_List_Parameters_UM);
void Describe_Lua_Table_UM(void*, void* state, void* output) {
    auto* lua = static_cast<lua50::lua_State*>(state);
    auto* pairs = static_cast<game_stl::Vector<Lua_Pair_UM>*>(output);
    const auto top = lua_gettop(lua);
    lua_pushnil(lua);
    while (lua_next(lua, top) != 0) {
        const auto size = pairs->size();
        const auto count = size + 1;
        Lua_Pair_UM* end = pairs->Last;
        if (count < size) {
            end = pairs->First + count;
            statics::Destroy_Range_Two_Strings<0x30, 0x8, 0x50>(reinterpret_cast<std::uint8_t*>(end), reinterpret_cast<std::uint8_t*>(pairs->Last));
            pairs->Last = end;
        } else if (size < count) {
            if (count > pairs->capacity()) {
                // Original passes an uninitialized allocator tag byte. The
                // original 0x140250620 never reads r9b, so its value is immaterial.
                const std::uint8_t unused_tag = 0;
                Grow_Two_String_Vector_SR(output, count, &unused_tag);
                end = pairs->Last;
            } else {
                for (auto remaining = count - size; remaining != 0; --remaining, ++end) {
                    std::memset(end, 0, sizeof(*end));
                    game_stl::Construct_Empty(&end->Key.Text);
                    game_stl::Construct_Empty(&end->Value.Text);
                }
                statics::Destroy_Range_Two_Strings<0x30, 0x8, 0x50>(reinterpret_cast<std::uint8_t*>(end), reinterpret_cast<std::uint8_t*>(end));
                pairs->Last = end;
            }
        }
        Describe_Lua_Value_UF(state, &end[-1].Value.Type, &end[-1].Value.Text, 1);
        Describe_Lua_Value_UF(state, &pairs->Last[-1].Key.Type, &pairs->Last[-1].Key.Text, 0);
    }
}
REIMPL_REPLACE(0x140251ed0, Describe_Lua_Table_UM);
}

#include "game/core/debug.hpp"
namespace {
// SurfaceFXEventClass per-surface entry: 0x108-byte stride, fields established
// by 0x1405ec2e0's individual and bulk stores.
struct Surface_Fx_Entry_UM {
    game_stl::String Particle_Name;
    game_stl::String Sound_Name;
    game_stl::String Decal_Name;
    game_stl::String Track_Name;
    game_stl::String Left_Bone;
    game_stl::String Right_Bone;
    float Damage_Mod;
    float Defense_Mod;
    float Fow_Range_Mod;
    float Fire_Range_Mod;
    game_stl::String Status_Icon;
    float Speed_Mod;
    float Terrain_Damage;
    float Terrain_Delay;
    float Minimum_Energy;
    std::uint8_t Attach_To_Mesh;
    std::uint8_t Padding101[7];
};
static_assert(sizeof(Surface_Fx_Entry_UM) == 0x108);
static_assert(offsetof(Surface_Fx_Entry_UM, Particle_Name) == 0x0);
static_assert(offsetof(Surface_Fx_Entry_UM, Sound_Name) == 0x20);
static_assert(offsetof(Surface_Fx_Entry_UM, Decal_Name) == 0x40);
static_assert(offsetof(Surface_Fx_Entry_UM, Track_Name) == 0x60);
static_assert(offsetof(Surface_Fx_Entry_UM, Left_Bone) == 0x80);
static_assert(offsetof(Surface_Fx_Entry_UM, Right_Bone) == 0xa0);
static_assert(offsetof(Surface_Fx_Entry_UM, Damage_Mod) == 0xc0);
static_assert(offsetof(Surface_Fx_Entry_UM, Defense_Mod) == 0xc4);
static_assert(offsetof(Surface_Fx_Entry_UM, Fow_Range_Mod) == 0xc8);
static_assert(offsetof(Surface_Fx_Entry_UM, Fire_Range_Mod) == 0xcc);
static_assert(offsetof(Surface_Fx_Entry_UM, Status_Icon) == 0xd0);
static_assert(offsetof(Surface_Fx_Entry_UM, Speed_Mod) == 0xf0);
static_assert(offsetof(Surface_Fx_Entry_UM, Terrain_Damage) == 0xf4);
static_assert(offsetof(Surface_Fx_Entry_UM, Terrain_Delay) == 0xf8);
static_assert(offsetof(Surface_Fx_Entry_UM, Minimum_Energy) == 0xfc);
static_assert(offsetof(Surface_Fx_Entry_UM, Attach_To_Mesh) == 0x100);
struct Surface_Fx_UM {
    Surface_Fx_Entry_UM Entries[17];
    std::uint8_t Padding1188[0x108];
    std::int32_t Trigger;
};
static_assert(offsetof(Surface_Fx_UM, Entries) == 0x0);
static_assert(offsetof(Surface_Fx_UM, Trigger) == 0x1290);
}
namespace leaf {
void Parse_Surface_Fx_Entry_UM(void* self, const void* key_object, void* value_object, void* entry_object) {
    auto* owner = static_cast<Surface_Fx_UM*>(self);
    auto* key = static_cast<const game_stl::String*>(key_object);
    auto* value = static_cast<game_stl::String*>(value_object);
    auto* entry = static_cast<Surface_Fx_Entry_UM*>(entry_object);
    if (value->Size == 4 && std::memcmp(value->c_str(), "NONE", 4) == 0)
        Assign_String_TA(value, "", 0);
    const bool bulk = self == entry_object;
    auto is = [&](const char* text, std::size_t length) {
        return key->Size == length && std::memcmp(key->c_str(), text, length) == 0;
    };
    auto set_string = [&](game_stl::String Surface_Fx_Entry_UM::*field, bool assignment_helper) {
        if (bulk) {
            for (auto& record : owner->Entries) {
                auto* destination = &(record.*field);
                if (destination != value) Assign_String_TA(destination, value->c_str(), value->Size);
            }
        } else {
            auto* destination = &(entry->*field);
            if (assignment_helper) Assign_String_UA(destination, value);
            else if (destination != value) Assign_String_TA(destination, value->c_str(), value->Size);
        }
    };
    if (is("PARTICLE_NAME", 13)) { set_string(&Surface_Fx_Entry_UM::Particle_Name, false); return; }
    if (is("SOUNDFX_NAME", 12)) { set_string(&Surface_Fx_Entry_UM::Sound_Name, false); return; }
    if (is("DECAL_NAME", 10)) { set_string(&Surface_Fx_Entry_UM::Decal_Name, true); return; }
    if (is("DYNAMIC_TRACK_NAME", 18)) { set_string(&Surface_Fx_Entry_UM::Track_Name, true); return; }
    // Native key lengths exclude the terminating NUL.
    if (is("DYNAMIC_TRACK_LEFT_BONE", 23)) { set_string(&Surface_Fx_Entry_UM::Left_Bone, true); return; }
    if (is("DYNAMIC_TRACK_RIGHT_BONE", 24)) { set_string(&Surface_Fx_Entry_UM::Right_Bone, true); return; }
    const auto number = [&]() { return static_cast<float>(std::atof(value->c_str())); };
    if (is("PARTICLE_MIN_ENERGY", 19)) {
        const auto amount = number();
        if (bulk) for (auto& record : owner->Entries) record.Minimum_Energy = amount;
        else entry->Minimum_Energy = amount;
        return;
    }
    if (is("ATTACH_TO_SURFACEFX_MESH", 24)) {
        const auto* data = value->c_str();
        const std::uint8_t enabled = (value->Size == 1 && data[0] == '1') || data[0] == 'Y' || data[0] == 'y' || data[0] == 'T' || data[0] == 't';
        if (bulk) for (auto& record : owner->Entries) record.Attach_To_Mesh = enabled;
        else entry->Attach_To_Mesh = enabled;
        return;
    }
    auto numeric = [&](float Surface_Fx_Entry_UM::*field) {
        const auto amount = number();
        if (bulk) for (auto& record : owner->Entries) record.*field = amount;
        else entry->*field = amount;
    };
    bool handled = true;
    if (is("DEFENSE_MOD", 11)) numeric(&Surface_Fx_Entry_UM::Defense_Mod);
    else if (is("DAMAGE_MOD", 10)) numeric(&Surface_Fx_Entry_UM::Damage_Mod);
    else if (is("FOW_REVEAL_RANGE_MOD", 20)) numeric(&Surface_Fx_Entry_UM::Fow_Range_Mod);
    else if (is("FIRE_RANGE_MOD", 14)) numeric(&Surface_Fx_Entry_UM::Fire_Range_Mod);
    else if (is("STATUS_ICON_NAME", 16)) { set_string(&Surface_Fx_Entry_UM::Status_Icon, true); return; }
    else if (is("SPEED_MOD", 9)) numeric(&Surface_Fx_Entry_UM::Speed_Mod);
    else if (is("TERRAIN_DAMAGE", 14)) numeric(&Surface_Fx_Entry_UM::Terrain_Damage);
    else if (is("TERRAIN_DAMAGE_DELAY", 20)) numeric(&Surface_Fx_Entry_UM::Terrain_Delay);
    else handled = false;
    // Original bulk numeric cases fall through to this warning even on success.
    if (bulk || !handled) Debug_Printf("Warning: SurfaceFXEventClass::Parse_Database_Entry() - Unprocessed entry '%s' in SurfaceFXEvent object with trigger '%i'.\012", key->c_str(), owner->Trigger);
}
REIMPL_REPLACE(0x1405ec2e0, Parse_Surface_Fx_Entry_UM);
}

#include "game/leaf/leaf_api.hpp"
namespace {
struct Scheduled_Event_UM {
    void** Vtable;
    std::uint8_t Padding08[0x10];
    game_stl::String Name;
};
static_assert(offsetof(Scheduled_Event_UM, Vtable) == 0x0);
static_assert(offsetof(Scheduled_Event_UM, Name) == 0x18);
struct Named_Time_UM { game_stl::String Name; std::uint32_t Time; std::uint32_t Padding; };
static_assert(offsetof(Named_Time_UM, Name) == 0x0);
static_assert(offsetof(Named_Time_UM, Time) == 0x20);
static_assert(sizeof(Named_Time_UM) == 0x28);
struct Event_List_UM {
    std::uint8_t Padding[0x1a98];
    Scheduled_Event_UM** First;
    Scheduled_Event_UM** Last;
};
static_assert(offsetof(Event_List_UM, First) == 0x1a98);
static_assert(offsetof(Event_List_UM, Last) == 0x1aa0);
struct Event_Object_UM { std::uint8_t Padding[0x3a0]; std::uint8_t Flags; };
static_assert(offsetof(Event_Object_UM, Flags) == 0x3a0);
struct Event_Scheduler_UM {
    std::uint8_t Padding[0x10];
    Event_Object_UM* Object;
    Event_List_UM* Events;
    std::uint8_t Disabled;
    std::uint8_t Padding21[7];
    game_stl::Vector<Named_Time_UM> Times;
};
static_assert(offsetof(Event_Scheduler_UM, Object) == 0x10);
static_assert(offsetof(Event_Scheduler_UM, Events) == 0x18);
static_assert(offsetof(Event_Scheduler_UM, Disabled) == 0x20);
static_assert(offsetof(Event_Scheduler_UM, Times) == 0x28);
struct Reference_Node_UM { Reference_Node_UM* Next; Reference_Node_UM* Previous; void* Object; };
static_assert(offsetof(Reference_Node_UM, Next) == 0);
static_assert(offsetof(Reference_Node_UM, Previous) == 8);
static_assert(offsetof(Reference_Node_UM, Object) == 0x10);
static_assert(sizeof(Reference_Node_UM) == 0x18);
struct Reference_List_UM { Reference_Node_UM* Head; std::uint64_t Size; };
static_assert(offsetof(Reference_List_UM, Head) == 0);
static_assert(offsetof(Reference_List_UM, Size) == 8);
struct Reference_Pairs_UM {
    std::uint8_t Padding[0x28];
    game_stl::Vector<Reference_List_UM> First;
    game_stl::Vector<Reference_List_UM> Second;
};
static_assert(offsetof(Reference_Pairs_UM, First) == 0x28);
static_assert(offsetof(Reference_Pairs_UM, Second) == 0x40);
}
namespace leaf {
void Dispatch_Scheduled_Events_UM(void* self, std::uint32_t time) {
    auto* owner = static_cast<Event_Scheduler_UM*>(self);
    if (!owner->Object || !owner->Events || owner->Disabled == 1 || (owner->Object->Flags & 0x80) != 0 || *engine::modes::Manager_Field<std::uint8_t,0xb0>() == 1) return;
    auto* events = owner->Events;
    bool entry_time = true;
    for (auto it = events->First; it != events->Last; ++it) {
        auto* event = *it;
        if (!event) continue;
        // Signature from call site 0x14037db22: rcx event; edx still
        // carries the time until the first call; eax signed count.
        const auto duration = reinterpret_cast<std::int32_t (*)(void*, std::uint32_t)>(event->Vtable[3])(event, entry_time ? time : 0);
        entry_time = false;
        if (duration <= 0 || static_cast<std::int32_t>(Query_Event_State_UB(self, event)) != 1) continue;
        const auto* name = event->Name.c_str();
        std::uint32_t deadline = 0xffffffff;
        auto* const end = owner->Times.Last;
        for (auto* record = owner->Times.First; record != end; ++record) {
            const auto length = std::strlen(name);
            if (record->Name.Size == length && std::memcmp(record->Name.c_str(), name, length) == 0) { deadline = record->Time; break; }
        }
        if (deadline <= time) {
            // Signature from call site 0x14037dbb2: rcx event, rdx object,
            // r8d time; result unused. Slot 4.
            reinterpret_cast<void (*)(void*, void*, std::uint32_t)>(event->Vtable[4])(event, owner->Object, time);
            Set_Event_Value_UB(self, event, static_cast<std::uint32_t>(duration) + time);
        }
    }
}
REIMPL_REPLACE(0x14037da80, Dispatch_Scheduled_Events_UM);
bool Append_Reference_Pair_UM(void* self, void* first, std::int32_t index, void* second) {
    if (index < 0) return false;
    auto* owner = static_cast<Reference_Pairs_UM*>(self);
    const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1)));
    bool entry_args = true;
    if (static_cast<std::int32_t>(owner->First.size()) <= index) { Resize_Reference_Lists_UC(&owner->First, count); entry_args = false; }
    if (static_cast<std::int32_t>(owner->Second.size()) <= index) { Resize_Reference_Lists_UC(&owner->Second, count); entry_args = false; }
    auto append = [&](Reference_List_UM* list, void* object) {
        // Signature from call site 0x14025abe1: slot 0, rcx object,
        // with entry rdx/r8/r9 preserved only when neither vector resized.
        // Later retains (0x14025ac1b/56/7d) define only rcx.
        using Ref = void (*)(void*);
        using Entry_Ref = void (*)(void*, void*, std::int32_t, void*);
        if (object) (*static_cast<Entry_Ref**>(object))[0](object,
            entry_args ? first : nullptr, entry_args ? index : 0, entry_args ? second : nullptr);
        entry_args = false;
        auto* head = list->Head;
        if (list->Size == 0xaaaaaaaaaaaaaaa) {
            reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0));
            __assume(0);
        }
        auto* node = static_cast<Reference_Node_UM*>(game_stl::Game_New(0x18));
        node->Object = object;
        if (object) (*static_cast<Ref**>(object))[0](object);
        ++list->Size;
        auto* previous = head->Previous;
        node->Next = head; node->Previous = previous;
        head->Previous = node; previous->Next = node;
        // Signature from call sites 0x14025ac43 / 0x14025aca0: only rcx,
        // slot 1 release, return ignored.
        if (object) (*static_cast<Ref**>(object))[1](object);
    };
    append(owner->First.First + index, first);
    append(owner->Second.First + index, second);
    return true;
}
REIMPL_REPLACE(0x14025ab50, Append_Reference_Pair_UM);
bool Parse_Named_Tokens_UM(void* self,void* input) {
 if(!self||!input)return false;engine::ai::Personality_Cursor_Guard restore(input);
 if(static_cast<std::int32_t>(engine_xml::Enter(input))<0)return false;
 bool result=false;do{result=false;std::string name,text;
 if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(input,&name))>=0){
  auto* c=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);std::int32_t kind=-1;using Convert=bool(*)(void*,const void*,std::int32_t*);
  if(c&&(*static_cast<Convert**>(c))[4](c,&name,&kind)&&kind>=0&&kind<3&&static_cast<std::int32_t>(Xml_Cursor_Get_Text(input,&text))>=0)
   result=Append_Named_Tokens_UF(self,static_cast<std::uint32_t>(kind),&text)!=0;
 }
 }while(static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(input))>=0);
 return static_cast<std::int32_t>(engine_xml::Leave(input))>=0&&result;
}

REIMPL_REPLACE(0x140610100, Parse_Named_Tokens_UM);
}

#include "game/anim/animation_bits.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
namespace {
struct Hit_Control_UM {
    void** Vtable;
    std::uint8_t Padding08[8];
    game_stl::String Name;
    std::uint8_t Padding30[0x14];
    float X; float Y; float Width; float Height;
};
static_assert(offsetof(Hit_Control_UM, Vtable) == 0x0);
static_assert(offsetof(Hit_Control_UM, Name) == 0x10);
static_assert(offsetof(Hit_Control_UM, X) == 0x44);
static_assert(offsetof(Hit_Control_UM, Y) == 0x48);
static_assert(offsetof(Hit_Control_UM, Width) == 0x4c);
static_assert(offsetof(Hit_Control_UM, Height) == 0x50);
struct Control_Node_UM { Control_Node_UM* Next; Control_Node_UM* Previous; Hit_Control_UM* Control; };
static_assert(offsetof(Control_Node_UM, Next) == 0x0);
static_assert(offsetof(Control_Node_UM, Control) == 0x10);
struct Hit_Window_UM {
    std::int32_t Id;
    std::uint8_t Padding04[4];
    game_stl::String Name;
    std::uint8_t Padding28[0x90];
    float X; float Y; float Width; float Height;
    Control_Node_UM* Head;
    std::uint8_t PaddingD0[0x28];
    Control_Node_UM* Active;
};
static_assert(offsetof(Hit_Window_UM, Id) == 0);
static_assert(offsetof(Hit_Window_UM, Name) == 8);
static_assert(offsetof(Hit_Window_UM, X) == 0xb8);
static_assert(offsetof(Hit_Window_UM, Y) == 0xbc);
static_assert(offsetof(Hit_Window_UM, Width) == 0xc0);
static_assert(offsetof(Hit_Window_UM, Height) == 0xc4);
static_assert(offsetof(Hit_Window_UM, Head) == 0xc8);
static_assert(offsetof(Hit_Window_UM, Active) == 0xf8);
// PlanetReachabilityClass, RTTI at 0x1408b4720. Constructor leaves +0xc,
// +0x10, bitset reserved dwords and +0x1d0..+0x208 untouched.
struct Planet_Reachability_UM {
    void** Vtable;
    std::uint32_t References;
    std::uint8_t Padding0C[0xc];
    std::uint64_t State[33];
    AnimationBits Bits[11];
    std::uint8_t Padding1D0[0x38];
};
static_assert(offsetof(Planet_Reachability_UM, Vtable) == 0x0);
static_assert(sizeof(Planet_Reachability_UM) == 0x208);
static_assert(offsetof(Planet_Reachability_UM, References) == 8);
static_assert(offsetof(Planet_Reachability_UM, State) == 0x18);
static_assert(offsetof(Planet_Reachability_UM, Bits) == 0x120);
struct Reachability_Owner_UM {
    std::uint8_t Padding[0x18];
    std::uint8_t Identity_Base[0x10];
    std::uint64_t Saved;
    Planet_Reachability_UM* Reachability;
};
static_assert(offsetof(Reachability_Owner_UM, Identity_Base) == 0x18);
static_assert(offsetof(Reachability_Owner_UM, Saved) == 0x28);
static_assert(offsetof(Reachability_Owner_UM, Reachability) == 0x30);
}
namespace leaf {
bool Hit_Test_Window_UM(void* self, const float* point, std::int32_t* id, void* window_name, void* control_name) {
    auto* window = static_cast<Hit_Window_UM*>(self);
    auto clear = [](void* object) {
        auto* str = static_cast<game_stl::String*>(object);
        str->Size = 0;
        (str->Capacity >= 16 ? str->Pointer : str->Buffer)[0] = 0;
    };
    *id = -1; clear(window_name); clear(control_name);
    const auto x = point[0]; const auto y = point[1];
    if (x >= window->X && y >= window->Y && !(x > window->X + window->Width) && !(y > window->Y + window->Height)) {
        *id = window->Id;
        Assign_String_UA(window_name, &window->Name);
        for (auto* node = window->Head->Next; node != window->Head; node = node->Next) {
            auto* control = node->Control;
            // Signature from call site 0x1401e205a: rcx control, eax kind;
            // slot 7, all other volatile argument registers undefined.
            if (reinterpret_cast<std::int32_t (*)(void*)>(control->Vtable[7])(control) == 14) continue;
            const auto local_x = point[0] - window->X;
            const auto local_y = point[1] - window->Y;
            if (local_x >= control->X && local_y >= control->Y && !(local_x > control->X + control->Width) && !(local_y > control->Y + control->Height)) {
                Assign_String_UA(control_name, &control->Name);
                break;
            }
        }
        return true;
    }
    if (window->Active != window->Head) {
        auto* control = window->Active->Control;
        const auto left = window->X + control->X;
        if (x >= left && !(x > left + control->Width)) {
            const auto top = control->Y + window->Y;
            if (y >= top && !(y > top + control->Height)) {
                *id = window->Id;
                Assign_String_UA(window_name, &window->Name);
                Assign_String_UA(control_name, &window->Active->Control->Name);
                return true;
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x1401e1f80, Hit_Test_Window_UM);
std::uint32_t Load_Planet_Reachability_UM(void* self, void* input) {
    auto* owner = static_cast<Reachability_Owner_UM*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        const auto chunk = reader->Cur_Chunk_Id();
        if (chunk == 3) {
            while (reader->Open_Micro_Chunk()) {
                const auto micro = reader->Cur_Micro_Chunk_Id();
                if (micro == 0) {
                    result &= static_cast<std::uint8_t>(reader->Read(&owner->Saved, 8, nullptr));
                    if (owner->Saved) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&owner->Saved), owner->Saved, 0, 0);
                } else if (micro == 1 || micro == 2) {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    const auto live = micro == 1 ? reinterpret_cast<std::uint64_t>(self) : (self ? reinterpret_cast<std::uint64_t>(owner->Identity_Base) : 0);
                    foundation::register_saved_identity(saved, live);
                }
                reader->Close_Micro_Chunk();
            }
        } else if (chunk == 4) {
            auto* planet = static_cast<Planet_Reachability_UM*>(game_stl::Game_New(0x208));
            if (planet) {
                planet->References = 0;
                engine::ai::Install_Planet_Reachability_Table(planet);
                for (auto& word : planet->State) word = 0;
                for (auto& bits : planet->Bits) construct_animation_bits(&bits, 0);
            }
            auto* current = owner->Reachability;
            if (current != planet) {
                // Signature from call sites 0x1406658fa and 0x14066590c:
                // only rcx defined, slots 1 release / 0 addref, return unused.
                using Ref = void (*)(void*);
                if (current) reinterpret_cast<Ref>(current->Vtable[1])(current);
                owner->Reachability = planet;
                current = nullptr;
                if (planet) {
                    reinterpret_cast<Ref>(planet->Vtable[0])(planet);
                    current = owner->Reachability;
                }
            }
            result &= static_cast<std::uint8_t>(Load_Reference_Chunks_UE(current, input));
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140665780, Load_Planet_Reachability_UM);
}

#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
namespace leaf {
void Draw_Queued_Batches_UM(void*, void** view) {
    if(!view||!*view)throw std::invalid_argument("Shadow drawing requires a camera");
    const int quality=engine::graphics::Shadow_Draws_Require_Quality()?engine::graphics::Shader_Quality():0;
    engine::graphics::Draw_Terrain_Shadow_Batches(*static_cast<engine::graphics::Camera_Geometry*>(*view),quality);
}
REIMPL_REPLACE(0x140191720, Draw_Queued_Batches_UM);
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include <windows.h>
#include <limits>
namespace leaf {
void Resize_Nested_Strings_UM(void* self,std::uint32_t requested,std::uint8_t set_count,std::uint8_t preserve) {engine::story::Resize_String_Groups(self,requested,set_count,preserve);}
REIMPL_REPLACE(0x14032b0f0, Resize_Nested_Strings_UM);
}

#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <intrin.h>
namespace {
struct Formation_Pair_UM { void* First; void* Second; };
static_assert(offsetof(Formation_Pair_UM, First) == 0x0);
static_assert(sizeof(Formation_Pair_UM) == 0x10);
static_assert(offsetof(Formation_Pair_UM, Second) == 8);
struct Formation_List_UM { std::uint8_t Padding[0x10]; game_stl::Vector<void*> Formations; };
static_assert(offsetof(Formation_List_UM, Formations) == 0x10);
// Shared capacity survives each merge pass; elements remain borrowed.
struct Formation_Merge_Scratch_UM {
    game_stl::Vector<Formation_Pair_UM> Pairs{};
    void Release() { if (Pairs.First) game_stl::Free_Storage(&Pairs); }
    ~Formation_Merge_Scratch_UM() { Release(); }
};
Formation_Merge_Scratch_UM& Formation_Merge_Storage_UM() {
    static Formation_Merge_Scratch_UM storage;
    return storage;
}
void Release_Formation_Merge_Scratch_UM() { Formation_Merge_Storage_UM().Release(); }
REIMPL_REPLACE(0x1407f5890, Release_Formation_Merge_Scratch_UM);
// FactionTypeConverterClass / DatabaseObjectManagerClass<FactionClass>.
struct Faction_Converter_UM {
    void* Vtable;
    std::uint8_t Initialized;
    std::uint8_t Padding09[3];
    float Maximum_Load;
    game_stl::ListNode* Head;
    std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(sizeof(Faction_Converter_UM) == 0x48);
static_assert(offsetof(Faction_Converter_UM, Initialized) == 0x8);
static_assert(offsetof(Faction_Converter_UM, Maximum_Load) == 0xc);
static_assert(offsetof(Faction_Converter_UM, Head) == 0x10);
static_assert(offsetof(Faction_Converter_UM, Size) == 0x18);
static_assert(offsetof(Faction_Converter_UM, Buckets) == 0x20);
static_assert(offsetof(Faction_Converter_UM, Mask) == 0x38);
static_assert(offsetof(Faction_Converter_UM, Bucket_Count) == 0x40);
struct Faction_Pair_UM { game_stl::String Name; void* Faction; };
static_assert(offsetof(Faction_Pair_UM, Name) == 0x0);
static_assert(offsetof(Faction_Pair_UM, Faction) == 0x20);
}
namespace leaf {
void Merge_Compatible_Formations_UM(void* self) {
    auto* owner = static_cast<Formation_List_UM*>(self);
    const auto count = static_cast<std::int32_t>(owner->Formations.size());
    auto* pairs = &Formation_Merge_Storage_UM().Pairs;
    if (pairs->Last != pairs->First) pairs->Last = pairs->First;
    auto is_second = [&](void* formation) {
        const auto n = static_cast<std::int32_t>(pairs->size());
        std::int32_t index = 0;
        for (; index < n; ++index) if (pairs->First[index].Second == formation) break;
        return index != n;
    };
    for (std::int64_t i = 0; i < count; ++i) {
        void* first = owner->Formations.First[i];
        if (is_second(first)) continue;
        for (std::int64_t j = i + 1; j < count; ++j) {
            void* second = owner->Formations.First[j];
            if (is_second(second) || !Compatible_Path_Groups_PI(first, second)) continue;
            Formation_Pair_UM pair{first, second};
            if (pairs->Last == pairs->End) Insert_Quad_Vector_TB(pairs, pairs->Last, &pair);
            else { *pairs->Last = pair; ++pairs->Last; }
        }
    }
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(pairs->size()); ++i)
        Merge_Formation_UE(pairs->First[i].First, pairs->First[i].Second, 0);
}
REIMPL_REPLACE(0x1405d1dd0, Merge_Compatible_Formations_UM);
void* Create_Faction_Converter_UM(){return engine::factions::Create_Converter(engine::factions::Primary());}
REIMPL_REPLACE(0x1403301a0, Create_Faction_Converter_UM);
}

#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
namespace {
struct Environment_UM { std::uint8_t Storage[0x198]; };
static_assert(sizeof(Environment_UM) == 0x198);
struct Script_State_UM {
    std::uint8_t Padding[0x30];
    std::uint8_t Identity[0x10];
    std::uint8_t Flag40;
    std::uint8_t Padding41[7];
    void* Reference;
    std::uint32_t Value50;
    std::uint8_t Flag54; std::uint8_t Flag55; std::uint8_t Flag56; std::uint8_t Padding57;
    void* List58; void* List60;
    std::uint32_t Values68[3];
    std::uint8_t Padding74[4];
    void* Reference78; void* Reference80;
    std::uint32_t Value88;
};
static_assert(offsetof(Script_State_UM, Identity) == 0x30);
static_assert(offsetof(Script_State_UM, Flag40) == 0x40);
static_assert(offsetof(Script_State_UM, Reference) == 0x48);
static_assert(offsetof(Script_State_UM, Value50) == 0x50);
static_assert(offsetof(Script_State_UM, Flag54) == 0x54);
static_assert(offsetof(Script_State_UM, Flag55) == 0x55);
static_assert(offsetof(Script_State_UM, Flag56) == 0x56);
static_assert(offsetof(Script_State_UM, List58) == 0x58);
static_assert(offsetof(Script_State_UM, List60) == 0x60);
static_assert(offsetof(Script_State_UM, Values68) == 0x68);
static_assert(offsetof(Script_State_UM, Reference78) == 0x78);
static_assert(offsetof(Script_State_UM, Reference80) == 0x80);
static_assert(offsetof(Script_State_UM, Value88) == 0x88);
}
namespace leaf {
std::uint32_t Read_GUI_Token_File_UM(void* self, const char* filename, void* output, const void* names_object) {
    return engine::gui::script::Read_Tokens(filename,*static_cast<engine::gui::script::Token_List*>(output),*static_cast<const engine::gui::script::Define_List*>(names_object));
}
REIMPL_REPLACE(0x1401dfc50, Read_GUI_Token_File_UM);
void Reset_Environment_Array_UM(void* self) {
    engine::graphics::Reset_Environment_Vector(self);
}
REIMPL_REPLACE(0x140272e20, Reset_Environment_Array_UM);
std::uint32_t Load_Script_State_UM(void* self, void* context, void* input) {
    auto* state = static_cast<Script_State_UM*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        const auto chunk = reader->Cur_Chunk_Id();
        if (chunk == 0) result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self, context, input));
        else if (chunk == 13) result &= static_cast<std::uint8_t>(Load_Membership_List_UC(input, &state->List60));
        else if (chunk == 14) result &= static_cast<std::uint8_t>(Load_Membership_List_UC(input, &state->List58));
        else if (chunk == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: reader->Read(&state->Flag55, 1, nullptr); break;
                case 3: reader->Read(&state->Flag40, 1, nullptr); break;
                case 4: {
                    if (state->Reference) {
                        // Signature from call site 0x14073ccff: only rcx,
                        // slot 1 release, return unused.
                        using Release = void (*)(void*);
                        (*static_cast<Release**>(state->Reference))[1](state->Reference);
                        state->Reference = nullptr;
                    }
                    const auto read = reader->Read(&state->Reference, 8, nullptr);
                    if (state->Reference) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&state->Reference), 0x18, reinterpret_cast<std::uint64_t>(state->Reference), 0, 0);
                    result &= static_cast<std::uint8_t>(read) & 1;
                    break;
                }
                case 5: {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uint64_t>(state->Identity) : 0);
                    break;
                }
                case 6: reader->Read(&state->Value50, 4, nullptr); break;
                case 7: reader->Read(&state->Flag56, 1, nullptr); break;
                case 8: reader->Read(&state->Value88, 4, nullptr); break;
                case 9: reader->Read(&state->Flag54, 1, nullptr); break;
                case 10:
                    result &= static_cast<std::uint8_t>(reader->Read(&state->Values68[0], 4, nullptr));
                    result &= static_cast<std::uint8_t>(reader->Read(&state->Values68[1], 4, nullptr));
                    result &= static_cast<std::uint8_t>(reader->Read(&state->Values68[2], 4, nullptr));
                    break;
                case 11: result &= static_cast<std::uint8_t>(Read_Registered_Reference_RA(input, &state->Reference78)); break;
                case 12: result &= static_cast<std::uint8_t>(Read_Registered_Reference_RA(input, &state->Reference80)); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14073cbe0, Load_Script_State_UM);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <xmmintrin.h>
namespace {
struct Diagnostic_Font_UM { std::uint8_t Padding[0xc]; std::int32_t Height; };
static_assert(offsetof(Diagnostic_Font_UM, Height) == 0xc);
struct Diagnostic_Display_UM {
    std::uint8_t Enabled;
    std::uint8_t Padding01[7];
    Diagnostic_Font_UM* Font;
    std::uint8_t Padding10[0x1c];
    std::uint8_t Cells_Enabled;
};
static_assert(offsetof(Diagnostic_Display_UM, Enabled) == 0);
static_assert(offsetof(Diagnostic_Display_UM, Font) == 8);
static_assert(offsetof(Diagnostic_Display_UM, Cells_Enabled) == 0x2c);
struct Selection_Object_UM {
    void** Vtable;
    std::uint8_t Padding08[0x48];
    std::uint32_t Id;
    std::uint8_t Padding54[0x2e2];
    std::uint8_t Owner;
    std::uint8_t Padding337[0x69];
    std::uint8_t Flags;
};
static_assert(offsetof(Selection_Object_UM, Vtable) == 0x0);
static_assert(offsetof(Selection_Object_UM, Id) == 0x50);
static_assert(offsetof(Selection_Object_UM, Owner) == 0x336);
static_assert(offsetof(Selection_Object_UM, Flags) == 0x3a0);
struct Selection_Record_UM { Selection_Object_UM* Root; Selection_Object_UM* Components[48]; };
static_assert(offsetof(Selection_Record_UM, Root) == 0x0);
static_assert(sizeof(Selection_Record_UM) == 0x188);
static_assert(offsetof(Selection_Record_UM, Components) == 8);
struct Selection_Tree_UM { std::uint8_t Padding[0xa8]; std::uint32_t Kind; };
static_assert(offsetof(Selection_Tree_UM, Kind) == 0xa8);
struct Selection_State_UM {
    std::uint8_t Padding[0xde0];
    Selection_Record_UM* Records;
    std::uint8_t PaddingDE8[0x1378];
    Selection_Tree_UM* Tree;
    std::uint8_t Padding2168[0x40];
    std::uint8_t Selected;
    std::uint8_t Padding21A9[0x61f];
    void* Callback;
};
static_assert(offsetof(Selection_State_UM, Records) == 0xde0);
static_assert(offsetof(Selection_State_UM, Tree) == 0x2160);
static_assert(offsetof(Selection_State_UM, Selected) == 0x21a8);
static_assert(offsetof(Selection_State_UM, Callback) == 0x27c8);
struct Selection_Owner_UM { std::uint32_t Padding; std::int32_t Id; };
static_assert(offsetof(Selection_Owner_UM, Id) == 4);
}
namespace leaf {
void Draw_Cell_Diagnostics_UM(void* self, const float* position, std::int32_t y) {
    auto* display = static_cast<Diagnostic_Display_UM*>(self);
    if (!display->Enabled || !display->Cells_Enabled) return;
    auto* mode = *engine::modes::Manager_Field<void*,0x38>();
    std::int32_t kind;
    if (mode) {
        // Signature from call site 0x1403b48ca: rcx mode, eax kind,
        // slot 28; rdx position and r8d y remain the entry parameters.
        using Kind = std::int32_t (*)(void*, const float*, std::int32_t);
        kind = (*static_cast<Kind**>(mode))[28](mode, position, y);
        mode = *engine::modes::Manager_Field<void*,0x38>();
    } else kind = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (kind != 1 || !mode) return;
    // Stack reserves 16 bytes for the terrain point, rsp+0x50..+0x60.
    float point[4];
    Screen_Terrain_Point_TA(mode, _mm_cvtt_ss2si(_mm_load_ss(position)), _mm_cvtt_ss2si(_mm_load_ss(position + 1)), point);
    const auto cell_y = _mm_cvtt_ss2si(_mm_set_ss((point[1] + engine::modes::Terrain_Grid().Offset_Y) / engine::modes::Terrain_Grid().Cell_Height));
    const auto cell_x = _mm_cvtt_ss2si(_mm_set_ss((point[0] + engine::modes::Terrain_Grid().Offset_X) / engine::modes::Terrain_Grid().Cell_Width));
    float color[4];
    engine::graphics::Color_Set<float* (*)(float*, float, float, float, float)>(color, 0.0f, 1.0f, 0.0f, 1.0f); // constant 0x1407ffaf8.
    game_stl::WString heading;
    heading.Pointer = nullptr; heading.Size = 0; heading.Capacity = 7;
    Assign_Wide_Text_TC(&heading, L"Cell Diagnostics:", 17);
    float copy[4];
    y += 16;
    Cache_Draw_Text_UD(self, &heading, 8, y, Copy_Float4(copy, color));
    y += display->Font->Height;
    game_stl::Tidy(&heading);
    y += display->Font->Height;
    char buffer[256];
    Format_Narrow_Unbounded_Flagged_IY(buffer, "           PosX : %f, PosY: %f", static_cast<double>(point[0]), static_cast<double>(point[1]));
    auto draw_line = [&](bool advance) {
        game_stl::String narrow;
        narrow.Pointer = nullptr; game_stl::Construct_Empty(&narrow);
        Assign_String_TA(&narrow, buffer, std::strlen(buffer));
        game_stl::WString wide;
        Construct_Wide_From_UTF8_BP(&wide, reinterpret_cast<const std::string*>(&narrow));
        game_stl::Tidy(&narrow);
        Cache_Draw_Text_UD(self, &wide, 8, y, Copy_Float4(copy, color));
        if (advance) y += display->Font->Height;
        game_stl::Tidy(&wide);
    };
    draw_line(true);
    y += display->Font->Height;
    Format_Narrow_Unbounded_Flagged_IY(buffer, "           CellX : %d, CellY: %d", cell_x, cell_y);
    draw_line(false);

}
REIMPL_REPLACE(0x1403b4880, Draw_Cell_Diagnostics_UM);
bool Select_Root_Component_UM(void* self) {
    auto* state = static_cast<Selection_State_UM*>(self);
    using Slot = std::uint64_t (*)(void*, std::int32_t);
    if (state->Tree->Kind == 0x202) {
        const auto index = static_cast<std::int32_t>(reimpl::original<Slot>(0x14034c770)(state->Tree, 0));
        if (index < 0) return false;
        // Signature from call site 0x1403e40f9: rcx object, rdx record byte
        // displacement computed at 0x1403e40ee; no other defined arguments.
        reinterpret_cast<void (*)(void*, std::uint64_t)>(state->Callback)(state->Records[index].Root, static_cast<std::uint64_t>(index) * 0x188);
        state->Selected = 1;
        return true;
    }
    const auto index = static_cast<std::int32_t>(reimpl::original<Slot>(0x14034c770)(state->Tree, 0));
    const auto sub = static_cast<std::int32_t>(reimpl::original<Slot>(0x14034c770)(state->Tree, 1));
    const auto owner_id = Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if (index < 0) return false;
    auto* root = state->Records[index].Root;
    // Signature from call site 0x1403e419b: rcx root, edx=3,
    // full rax returned, slot 2.
    auto* planet = reinterpret_cast<void* (*)(void*, std::uint32_t)>(root->Vtable[2])(root, 3);
    auto* owner = Planetary_Find_Owner_NF(planet);
    auto* current_owner = Current_Pointer(::players::Primary_Field<void>());
    const auto get_owner = [](void* object) { return static_cast<Selection_Owner_UM*>(Get_Cached_Owner_Value_KR(object))->Id; };
    const auto select = [&](void* object) {
        // Signature from call sites 0x1403e4212 / 0x1403e4375:
        // rcx object, other argument registers volatile; no return read.
        reinterpret_cast<void (*)(void*)>(state->Callback)(object);
        state->Selected = 1;
    };
    if (sub != 0 && (sub != 2 || owner == current_owner)) {
        auto* object = state->Records[index].Components[sub];
        if (object && !(object->Flags & 2)) {
            const auto id = get_owner(object);
            if (object->Owner != 0xff && id == owner_id) { select(object); return true; }
            Select_Component_UC(self, nullptr, 0, 0);
        }
        Select_Component_UC(self, nullptr, 0, 0);
        return false;
    }
    DynamicVectorClass<Selection_Object_UM*> objects;
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    objects.Vector = nullptr; objects.ActiveCount = 0; objects.VectorMax = 0; objects.IsAllocated = 0;
    Collect_Objects_By_Tag_BU(planet, root, 0, &objects);
    if (sub == 2) Collect_Objects_By_Tag_BU(planet, root, 2, &objects);
    Selection_Object_UM* selected = nullptr;
    if (objects.ActiveCount != 0) {
        if (owner != current_owner && sub == 2) {
            auto* candidate = state->Records[index].Components[2];
            if (candidate && get_owner(candidate) == owner_id) selected = candidate;
        }
        for (std::int32_t i = 0; i < objects.ActiveCount; ++i) {
            auto* object = objects.Vector[i];
            if (get_owner(object) != owner_id) continue;
            if (!selected) selected = object;
            else if (object != selected) {
                auto* memory = game_stl::Game_New(0x68);
                auto* event = memory ? Construct_FleetManagementEvent_Entry(memory) : nullptr;
                Set_Object_Reference_Ids(event, root->Id, selected->Id, object->Id, 3, 0, 0x3fffff, 0x3fffff);
                Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
            }
        }
        if (selected) select(selected);
    }
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    if (objects.Vector) {
        if (objects.IsAllocated) {
            using Get = HANDLE (WINAPI*)(); using Free = BOOL (WINAPI*)(HANDLE, DWORD, LPVOID);
            const auto heap = (*reimpl::at<Get>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, objects.Vector);
        } else game_stl::Game_Delete(objects.Vector, 0);
    }
    if (selected) return true;
    Select_Component_UC(self, nullptr, 0, 0);
    return false;
}
REIMPL_REPLACE(0x1403e40b0, Select_Root_Component_UM);
}

#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <emmintrin.h>
namespace {
struct Lua_Type_Info_UM { void* Unknown; Lua_Type_Info_UM* Base; };
static_assert(offsetof(Lua_Type_Info_UM, Base) == 8);
struct Lua_Value_UM {
    void** Vtable;
    std::uint64_t Unknown08;
    union { game_stl::String Text; double Number; };
};
static_assert(offsetof(Lua_Value_UM, Vtable) == 0x0);
static_assert(offsetof(Lua_Value_UM, Text) == 0x10);
static_assert(offsetof(Lua_Value_UM, Number) == 0x10);
struct Named_Object_Type_UM { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Object_Type_UM, Name) == 0xf8);
}
namespace leaf {
void Set_Planet_Summary_Visible_UM(std::int32_t planet, std::uint8_t visible) {
    game_stl::String name;
    name.Pointer = nullptr; game_stl::Construct_Empty(&name);
    struct Control { std::uintptr_t Format; bool Clear; };
    // RIP targets read and checked against the IDC_* strings in the image.
    const Control controls[] = {
        {0x140816620,false},{0x140816638,false},{0x140816650,true},
        {0x140816668,false},{0x140816680,true},{0x140805c60,true},
        {0x140816690,true},{0x1408166a0,false},{0x1408166b8,true},
        {0x1408166c8,false},{0x1408166e0,true},{0x1408166f0,false},
        {0x140816708,true},{0x140816718,false},{0x140816730,true},
        {0x140816740,true},{0x140816750,false},{0x140816768,false}
    };
    using Action = std::uintptr_t (*)(void*, std::uint32_t, void*);
    auto* manager = engine::ui::Primary_GUI_Field<void,0>();
    for (const auto& control : controls) {
        Format_String_UA(&name, reimpl::at<const char>(control.Format), planet);
        Set_Gadget_Visible_NY(manager, *reimpl::at<std::int32_t>(0x140a11bbc), reinterpret_cast<const std::string*>(&name), visible);
        if (control.Clear) engine::ui::Clear_Named_Custom_Image_Border_Color(manager, *reimpl::at<std::uint32_t>(0x140a11bbc), &name);
    }
    for (std::int32_t i = 0; i < 8; ++i) {
        Format_String_UA(&name, "IDC_HERO%d_ICON%d", planet, i);
        Set_Gadget_Visible_NY(manager, *reimpl::at<std::int32_t>(0x140a11bbc), reinterpret_cast<const std::string*>(&name), 0);
        engine::ui::Clear_Named_Custom_Image_Tint(manager, *reimpl::at<std::uint32_t>(0x140a11bbc), &name);
        engine::ui::Clear_Named_Custom_Image_Border_Color(manager, *reimpl::at<std::uint32_t>(0x140a11bbc), &name);
    }
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400d9820, Set_Planet_Summary_Visible_UM);
void Collect_Lua_Value_Names_UM(void*, void** first, void** last, void* output) {
    engine::story::Collect_Parameter_Names(first,last,output);
}

REIMPL_REPLACE(0x14073e610, Collect_Lua_Value_Names_UM);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
namespace {
// Story event parameter storage, as accessed by 0x140464e70.
struct Story_Count_Event_UM {
    std::uint8_t Padding00[0x18];
    game_stl::String Name;
    std::uint8_t Padding38[0x328];
    game_stl::Vector<game_stl::String> Objects;
    game_stl::Vector<game_stl::String> Owners;
    game_stl::Vector<std::uint32_t> Required;
    game_stl::Vector<std::uint32_t> Remaining;
    std::uint32_t Filter;
};
static_assert(offsetof(Story_Count_Event_UM, Name) == 0x18);
static_assert(offsetof(Story_Count_Event_UM, Objects) == 0x360);
static_assert(offsetof(Story_Count_Event_UM, Owners) == 0x378);
static_assert(offsetof(Story_Count_Event_UM, Required) == 0x390);
static_assert(offsetof(Story_Count_Event_UM, Remaining) == 0x3a8);
static_assert(offsetof(Story_Count_Event_UM, Filter) == 0x3c0);
}
namespace leaf {
void Set_Story_Count_Parameters_UM(void* self, std::int32_t index, void* input) {
    auto* event = static_cast<Story_Count_Event_UM*>(self);
    auto* values = static_cast<game_stl::Vector<game_stl::String>*>(input);
    if (index == 0 || index == 1) {
        auto* output = index == 0 ? &event->Objects : &event->Owners;
        Resize_Strings_UA(output, 0);
        for (std::uint32_t i = 0; i < values->size(); ++i) {
            if (values->First[i].Size == 0) continue;
            char buffer[256];
            const char* source = values->First[i].c_str();
            char* destination = buffer;
            do { *destination = *source; } while (*source++ && ++destination);
            foundation::Uppercase(buffer);
            game_stl::String name;
            name.Pointer = nullptr; game_stl::Construct_Empty(&name);
            engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]{
                Assign_String_TA(&name, buffer, std::strlen(buffer));
                if (output->Last == output->End) Insert_String_Copy_Reallocate_TD(output, output->Last, &name);
                else { Copy_String_Construct(output->Last, &name); ++output->Last; }
                if (index == 0 && !Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), buffer))
                    Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid object name %s\015\012", event->Name.c_str(), buffer);
            });
        }
        if (index == 0) {
            const std::uint32_t one = 1;
            for (std::uint32_t i = 0; i < values->size(); ++i) {
                if (event->Required.Last == event->Required.End) Insert_Dword_Reallocate_TA(&event->Required, event->Required.Last, &one);
                else *event->Required.Last++ = 1;
                if (event->Remaining.Last == event->Remaining.End) Insert_Dword_Reallocate_TA(&event->Remaining, event->Remaining.Last, &one);
                else *event->Remaining.Last++ = 1;
            }
        }
    } else if (index == 2) {
        if (event->Required.size() < values->size()) {
            Resize_Zero_Dwords_UA(&event->Required, values->size());
            Resize_Zero_Dwords_UA(&event->Remaining, values->size());
        }
        for (std::uint32_t i = 0; i < values->size(); ++i) {
            const auto value = static_cast<std::uint32_t>(foundation::Parse_Integer(values->First[i].c_str()));
            event->Required.First[i] = value;
            event->Remaining.First[i] = value;
        }
    } else if (index == 3) event->Filter = leaf_h::Hashed_Name_Value(values->First->c_str());
}
REIMPL_REPLACE(0x140464e70, Set_Story_Count_Parameters_UM);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
namespace {
struct Spatial_Node_UM {
    float Bounds[4];
    Spatial_Node_UM* Left;
    Spatial_Node_UM* Right;
    struct Spatial_Leaf_UM* Leaf;
};
static_assert(offsetof(Spatial_Node_UM, Bounds) == 0);
static_assert(offsetof(Spatial_Node_UM, Left) == 0x10);
static_assert(offsetof(Spatial_Node_UM, Right) == 0x18);
static_assert(offsetof(Spatial_Node_UM, Leaf) == 0x20);
struct Spatial_Leaf_UM {
    std::uint32_t Unknown00;
    float Position[2];
    std::uint8_t Padding0C[0xc];
    float Extents[2];
    float Axis[2];
    std::uint8_t Padding28[0x30];
    std::uint32_t Id;
};
static_assert(offsetof(Spatial_Leaf_UM, Position) == 4);
static_assert(offsetof(Spatial_Leaf_UM, Extents) == 0x18);
static_assert(offsetof(Spatial_Leaf_UM, Axis) == 0x20);
static_assert(offsetof(Spatial_Leaf_UM, Id) == 0x58);
struct Spatial_Tree_UM { std::uint8_t Padding[0x18]; Spatial_Node_UM* Root; };
static_assert(offsetof(Spatial_Tree_UM, Root) == 0x18);
}
namespace leaf {
void Find_Intersecting_Spatial_Ids_UM(void* self, const void* shape, void* output) {
    auto* tree = static_cast<Spatial_Tree_UM*>(self);
    if (!tree->Root) return;
    float bounds[4];
    Compute_Oriented_Rect_Bounds_TV(shape, bounds);
    std::vector<Spatial_Node_UM*> pending{tree->Root};
    auto overlaps = [&](Spatial_Node_UM* node) {
        return node->Bounds[2] + node->Bounds[0] > bounds[0] &&
            node->Bounds[3] + node->Bounds[1] > bounds[1] &&
            bounds[2] + bounds[0] > node->Bounds[0] &&
            bounds[3] + bounds[1] > node->Bounds[1];
    };
    auto* ids = static_cast<game_stl::Vector<std::uint32_t>*>(output);
    while (!pending.empty()) {
        auto* node = pending.back();
        pending.pop_back();
        if (node->Leaf) {
            auto* leaf = node->Leaf;
            float perpendicular[2] = {-leaf->Axis[1], leaf->Axis[0]}; // XOR sign at 0x140800860.
            float oriented[10]; // original local rbp-9 through rbp+0x1f, 0x28 bytes.
            const auto id = leaf->Id;
            Construct_Four_Pairs_BS(oriented, leaf->Position, leaf->Extents, leaf->Axis, perpendicular);
            if (reimpl::original<bool (*)(const void*, const void*)>(0x14020d690)(oriented, shape)) {
                if (ids->Last == ids->End) Insert_Dword_Reallocate_TA(ids, ids->Last, &id);
                else *ids->Last++ = id;
            }
        } else {
            if (overlaps(node->Right)) pending.push_back(node->Right);
            if (overlaps(node->Left)) pending.push_back(node->Left);
        }
    }
}
REIMPL_REPLACE(0x1406b4cb0, Find_Intersecting_Spatial_Ids_UM);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
struct Story_Unit_Type_UM {
    std::uint8_t Padding00[0x13]; std::uint8_t Named_Hero; std::uint8_t Hero_Team;
    std::uint8_t Padding15[0xe3]; game_stl::String Name;
};
static_assert(offsetof(Story_Unit_Type_UM, Named_Hero) == 0x13);
static_assert(offsetof(Story_Unit_Type_UM, Hero_Team) == 0x14);
static_assert(offsetof(Story_Unit_Type_UM, Name) == 0xf8);
struct Story_Unit_UM {
    std::uint8_t Padding00[0x298]; Story_Unit_Type_UM* Type;
    std::uint8_t Padding2A0[0x97]; std::uint8_t Transport_Id;
};
static_assert(offsetof(Story_Unit_UM, Type) == 0x298);
static_assert(offsetof(Story_Unit_UM, Transport_Id) == 0x337);
struct Story_Listener_UM { std::uint8_t Padding[0x660]; std::uint8_t Active; };
static_assert(offsetof(Story_Listener_UM, Active) == 0x660);
struct Story_Listener_Node_UM {
    Story_Listener_Node_UM* Next; void* Previous; std::uint64_t Key; Story_Listener_UM* Listener;
};
static_assert(offsetof(Story_Listener_Node_UM, Next) == 0);
static_assert(offsetof(Story_Listener_Node_UM, Listener) == 0x18);
struct Delayed_Story_UM {
    std::uint32_t Kind; std::uint32_t Unknown04; void* Player; void* First; void* Second; game_stl::String Name;
};
static_assert(sizeof(Delayed_Story_UM) == 0x40);
static_assert(offsetof(Delayed_Story_UM, Kind) == 0);
static_assert(offsetof(Delayed_Story_UM, Player) == 8);
static_assert(offsetof(Delayed_Story_UM, First) == 0x10);
static_assert(offsetof(Delayed_Story_UM, Second) == 0x18);
static_assert(offsetof(Delayed_Story_UM, Name) == 0x20);
struct Story_System_UM {
    std::uint8_t Padding00[0x40]; void* Mode;
    std::uint8_t Padding48[0x20]; Story_Listener_Node_UM* Listeners;
    std::uint8_t Padding70[0x30]; DynamicVectorClass<Delayed_Story_UM*> Delayed;
};
static_assert(offsetof(Story_System_UM, Mode) == 0x40);
static_assert(offsetof(Story_System_UM, Listeners) == 0x68);
static_assert(offsetof(Story_System_UM, Delayed) == 0xa0);
// The inlined string copy uses source size (rather than its SSO capacity).
void Copy_Sized_String_UM(game_stl::String* out, const game_stl::String* source) {
    const auto size = source->Size;
    const char* data = source->c_str();
    if (size < 16) { std::memcpy(out->Buffer, data, 16); out->Capacity = 15; }
    else {
        auto capacity = size | 15;
        if (capacity > 0x7fffffffffffffffULL) capacity = 0x7fffffffffffffffULL;
        out->Pointer = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
        std::memmove(out->Pointer, data, size + 1); out->Capacity = capacity;
    }
    out->Size = size;
}
}
namespace leaf {
void Post_Entered_System_UM(void* self, void* planet, void* fleet) {
    auto* story = static_cast<Story_System_UM*>(self);
    auto* target = static_cast<Story_Unit_UM*>(planet);
    Log_Format_JL("STORY - ENTERED SYSTEM %s\015\012", target->Type->Name.c_str());
    Dispatch_Or_Queue_Story_Event_TY(self, 1, nullptr, planet, fleet);
    if (!fleet) return;
    DynamicVectorClass<void*> objects;
    engine::modes::Install_Vector_Table(&objects, engine::modes::Vector_Kind::Object_Pointers);
    objects.Vector = nullptr; objects.ActiveCount = 0; objects.VectorMax = 0; objects.IsAllocated = 0;
    Append_Contained_Objects_CF(fleet, &objects, 1);
    game_stl::String planet_name;
    Copy_String_Construct(&planet_name, &target->Type->Name);
    for (std::int32_t i = 0; i < objects.ActiveCount; ++i) {
        auto* unit = static_cast<Story_Unit_UM*>(objects.Vector[i]);
        auto* type = static_cast<Story_Unit_Type_UM*>(GameObject_Get_Effective_Type_OV(unit));
        if (type->Named_Hero) {
            game_stl::String name;
            Copy_Sized_String_UM(&name, &type->Name);
            Dispatch_Or_Queue_Story_Event_TY(self, 13, nullptr, &name, planet);
            game_stl::Tidy(&name);
        }
        if (unit->Transport_Id == 0xff) continue;
        using Get = DynamicVectorClass<Story_Unit_UM*>* (*)(void*);
        auto* members = static_cast<DynamicVectorClass<Story_Unit_UM*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(unit))));
        for (std::int32_t j = 0; j < members->ActiveCount; ++j) {
            auto* member_type = members->Vector[j]->Type;
            if (!member_type->Named_Hero && !member_type->Hero_Team) continue;
            game_stl::String name;
            Copy_Sized_String_UM(&name, &member_type->Name);
            Log_Format_JL("STORY - HERO %s ENTERED %s\015\012", name.c_str(), planet_name.c_str());
            engine::story::Post(story,13,nullptr,&name,planet);
            game_stl::Tidy(&name);
        }
    }
    game_stl::Tidy(&planet_name);
    engine::modes::Install_Vector_Table(&objects, engine::modes::Vector_Kind::Object_Pointers);
    if (objects.Vector) {
        if (objects.IsAllocated != 0) {
            HeapFree(GetProcessHeap(), 0, objects.Vector);
        } else game_stl::Game_Delete(objects.Vector, 0);
    }
    // Prevent the DLL-side automatic destructor from repeating game-owned cleanup.
    objects.Vector = nullptr;
}
REIMPL_REPLACE(0x140327560, Post_Entered_System_UM);
}

#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Music_Event_UM {
    std::uint8_t Padding00[0x20]; game_stl::Vector<game_stl::String> Tracks;
    std::int32_t Index; std::uint8_t Volume; std::uint8_t Repeat; std::uint8_t Loop;
    std::uint8_t Padding3F; float Fade_In; float Fade_Out;
};
static_assert(offsetof(Music_Event_UM, Tracks) == 0x20);
static_assert(offsetof(Music_Event_UM, Index) == 0x38);
static_assert(offsetof(Music_Event_UM, Volume) == 0x3c);
static_assert(offsetof(Music_Event_UM, Repeat) == 0x3d);
static_assert(offsetof(Music_Event_UM, Loop) == 0x3e);
static_assert(offsetof(Music_Event_UM, Fade_In) == 0x40);
static_assert(offsetof(Music_Event_UM, Fade_Out) == 0x44);
struct Music_Playback_UM {
    Music_Event_UM* Event; std::uint32_t Started; std::int32_t State;
    std::uint32_t Updated; std::uint32_t Stream; std::int32_t Track;
    std::uint32_t Padding1C; Music_Event_UM* Next; std::int32_t Next_Kind;
    std::uint32_t Padding2C;
};
static_assert(sizeof(Music_Playback_UM) == 0x30);
static_assert(offsetof(Music_Playback_UM, Event) == 0);
static_assert(offsetof(Music_Playback_UM, Started) == 8);
static_assert(offsetof(Music_Playback_UM, State) == 0xc);
static_assert(offsetof(Music_Playback_UM, Updated) == 0x10);
static_assert(offsetof(Music_Playback_UM, Stream) == 0x14);
static_assert(offsetof(Music_Playback_UM, Track) == 0x18);
static_assert(offsetof(Music_Playback_UM, Next) == 0x20);
static_assert(offsetof(Music_Playback_UM, Next_Kind) == 0x28);
struct Music_Manager_UM {
    std::uint8_t Enabled; std::uint8_t Padding01[3]; std::int32_t Paused;
    std::uint32_t Next_Id; std::int32_t Kind; std::uint8_t Padding10[0x58];
    game_stl::Vector<Music_Playback_UM*> Playing; std::uint8_t Suspended;
    std::uint8_t Padding81[7]; std::int32_t* Track_Indices;
};
static_assert(offsetof(Music_Manager_UM, Enabled) == 0);
static_assert(offsetof(Music_Manager_UM, Paused) == 4);
static_assert(offsetof(Music_Manager_UM, Next_Id) == 8);
static_assert(offsetof(Music_Manager_UM, Kind) == 0xc);
static_assert(offsetof(Music_Manager_UM, Playing) == 0x68);
static_assert(offsetof(Music_Manager_UM, Suspended) == 0x80);
static_assert(offsetof(Music_Manager_UM, Track_Indices) == 0x88);
}
namespace leaf {
void Update_Music_Playback_UM(void* self, std::uint32_t time) {
    auto* manager = static_cast<Music_Manager_UM*>(self);
    if (!manager->Enabled || manager->Paused > 0 || manager->Playing.First == manager->Playing.Last) return;
    Music_Event_UM* next = nullptr;
    std::int32_t next_kind = -1;
    for (auto** it = manager->Playing.First; it != manager->Playing.Last; ++it) {
        auto* playback = *it;
        auto* event = playback->Event;
        auto state = playback->State;
        const auto count = static_cast<std::int32_t>(event->Tracks.size());
        if (state == 1) {
            const auto track = manager->Track_Indices[event->Index];
            manager->Track_Indices[event->Index] = track + 1 >= count ? 0 : track + 1;
            game_stl::String name;
            Copy_Sized_String_UM(&name, &playback->Event->Tracks.First[track]);
            game_stl::String prefix;
            prefix.Pointer = nullptr; game_stl::Construct_Empty(&prefix);
            const auto* root = "./Data/Audio/Music/";
            Assign_String_TA(&prefix, root, std::strlen(root));
            if (0x7fffffffffffffffULL - prefix.Size < name.Size) {
                Throw_Vector_Too_Long_RW();
            }
            game_stl::String combined;
            combined.Pointer = nullptr;
            combined.Size = prefix.Size + name.Size;
            combined.Capacity = 15;
            char* destination = combined.Buffer;
            if (combined.Size > 15) {
                auto capacity = combined.Size | 15;
                if (capacity > 0x7fffffffffffffffULL) capacity = 0x7fffffffffffffffULL;
                else if (capacity < 22) capacity = 22;
                combined.Capacity = capacity;
                destination = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
                combined.Pointer = destination;
            }
            std::memmove(destination, prefix.c_str(), prefix.Size);
            std::memmove(destination + prefix.Size, name.c_str(), name.Size);
            destination[combined.Size] = 0;
            game_stl::Tidy(&prefix);
            prefix = combined;
            event = playback->Event;
            Debug_Printf("MusicEventManager: Starting stream %s (random index %d) - volume percent = %d, fade in = %.2f, fade out = %.2f, id = %d\012", prefix.c_str(), track,
                static_cast<std::uint32_t>(event->Volume), static_cast<double>(event->Fade_In),
                static_cast<double>(event->Fade_Out), manager->Next_Id);
            event = playback->Event;
            const auto opened = Open_Music_Stream_NU(audio::Primary_Audio_Field<void,0x10>(), &prefix,
                static_cast<float>(event->Volume) / 100.0f, event->Fade_In, event->Fade_Out,
                event->Loop, manager->Next_Id); // float constant 0x1408007f0 = 100.
            playback->Stream = manager->Next_Id++;
            if (!opened) {
                Debug_Printf("Warning - MusicEventManager: Can't start music %s\012", prefix.c_str()); state = 3;
            } else state = 2;
            game_stl::Tidy(&prefix);
            game_stl::Tidy(&name);
        } else if (state == 2) {
            if (!audio::Stream_Id_Is_Playing(audio::Primary_Audio_Field<void,0x10>(), static_cast<std::int32_t>(playback->Stream))) {
                Retarget_Stream_Fade(audio::Primary_Audio_Field<void,0x10>(), 0.0f);
                playback->Stream = 0; state = 3;
            }
        } else if (state == 3) {
            bool finish = event->Repeat != 1;
            if (!finish) {
                state = 1;
                if (count >= 1) {
                    const auto track = playback->Track + 1;
                    playback->Track = track >= count ? 0 : track;
                }
                finish = manager->Kind == 14 && manager->Track_Indices[event->Index] == 0 && count > 1;
            }
            if (finish) {
                next = playback->Next; next_kind = playback->Next_Kind;
                playback->Track = -1; state = 0;
            }
        }
        if (!manager->Next_Id) manager->Next_Id = 1;
        playback->State = state; playback->Updated = time;
    }
    auto** dead = manager->Playing.First;
    for (; dead != manager->Playing.Last; ++dead) if ((*dead)->State == 0) break;
    if (dead == manager->Playing.Last) {
        if (next && next_kind != -1) Queue_Playback_TX(self, next, next_kind, 0, 0);
        return;
    }
    auto* playback = *dead;
    playback->Track = -1; playback->Event = nullptr;
    playback->Started = 0; playback->State = 0; playback->Updated = 0; playback->Stream = 0;
    playback->Next = nullptr; playback->Next_Kind = -1;
    game_stl::Game_Delete(playback, 0x30);
    std::memmove(dead, dead + 1, static_cast<std::size_t>(manager->Playing.Last - (dead + 1)) * 8);
    --manager->Playing.Last;
    if (manager->Playing.First == manager->Playing.Last) manager->Kind = -1;
    if (!next || next_kind == -1 || !*audio::Primary_Audio_Field<std::uint8_t,0x0>() ||
        (manager->Kind == 13 && manager->Suspended == 1)) return;
    if (manager->Playing.size() && *manager->Playing.First && (*manager->Playing.First)->Event == next) return;
    Clear_Playback_Sequences(self);
    auto* record = static_cast<Music_Playback_UM*>(game_stl::Game_New(0x30));
    if (record) {
        using Clock = std::uint32_t (*)();
        const auto now = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
        record->Started = now; record->Updated = now; record->Event = next;
        record->State = 1; record->Stream = 0; record->Track = -1;
        record->Next = nullptr; record->Next_Kind = -1;
        const auto count = static_cast<std::int32_t>(next->Tracks.size());
        if (count >= 1) record->Track = foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), 0, count - 1);
    }
    if (manager->Playing.Last == manager->Playing.End) Insert_Qword_SV(&manager->Playing, manager->Playing.Last, &record);
    else *manager->Playing.Last++ = record;
    manager->Kind = next_kind;
}
REIMPL_REPLACE(0x1402d2ab0, Update_Music_Playback_UM);
}

#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Aim_Type_UM {
    std::uint8_t Padding00[0xc48]; std::int32_t Alternate_Count;
    std::uint8_t PaddingC4C[0x214]; DynamicVectorClass<std::int32_t> Bones;
};
static_assert(offsetof(Aim_Type_UM, Alternate_Count) == 0xc48);
// The original reads the count at +0xe70 (0x140383fed), so the vector starts at +0xe60.
static_assert(offsetof(Aim_Type_UM, Bones) == 0xe60);
struct Aim_Object_UM {
    std::uint8_t Padding00[0x298]; Aim_Type_UM* Type; void* Model;
    std::uint8_t Padding2A8[0x28]; DynamicVectorClass<void*>* Attachments;
    std::uint8_t Padding2D8[0x4c]; std::int32_t Variant;
};
static_assert(offsetof(Aim_Object_UM, Type) == 0x298);
static_assert(offsetof(Aim_Object_UM, Model) == 0x2a0);
static_assert(offsetof(Aim_Object_UM, Attachments) == 0x2d0);
static_assert(offsetof(Aim_Object_UM, Variant) == 0x324);
struct Aim_Attachment_Type_UM { std::uint8_t Padding[0x4d]; std::uint8_t Requires_Health; };
static_assert(offsetof(Aim_Attachment_Type_UM, Requires_Health) == 0x4d);
struct Aim_Attachment_UM {
    std::uint8_t Padding00[0x10]; Aim_Object_UM* Object; void* Unknown18;
    Aim_Attachment_Type_UM* Type; float Health; std::int32_t Bone;
    std::uint8_t Padding30[8]; std::int32_t Fallback_Bone;
};
static_assert(offsetof(Aim_Attachment_UM, Object) == 0x10);
static_assert(offsetof(Aim_Attachment_UM, Type) == 0x20);
static_assert(offsetof(Aim_Attachment_UM, Health) == 0x28);
static_assert(offsetof(Aim_Attachment_UM, Bone) == 0x2c);
static_assert(offsetof(Aim_Attachment_UM, Fallback_Bone) == 0x38);
struct Aim_Source_UM {
    std::uint8_t Padding00[0x10]; Aim_Object_UM* Object;
    std::uint8_t Padding18[0x20]; std::int32_t First_Bone; std::int32_t Second_Bone;
};
static_assert(offsetof(Aim_Source_UM, Object) == 0x10);
static_assert(offsetof(Aim_Source_UM, First_Bone) == 0x38);
static_assert(offsetof(Aim_Source_UM, Second_Bone) == 0x3c);
struct Aim_Matrix_UM { float Elements[3][4]; };
static_assert(sizeof(Aim_Matrix_UM) == 0x30);
static_assert(offsetof(Aim_Matrix_UM, Elements) == 0);
}
namespace leaf {
namespace {
enum class Aim_Mode { Serial, Prepared, Arc, Verify };
Aim_Mode Aim_Setting() {
    static const auto mode = [] {
        if (engine::development::Background()) {
            const auto value = engine::development::Environment("EAW_FORK_AIM");
            if (value == "0") return Aim_Mode::Serial;
            if (value == "verify" || value == "search-verify") return Aim_Mode::Verify;
            if (value == "arc" || value == "search") return Aim_Mode::Arc;
        }
        return Aim_Mode::Prepared;
    }();
    return mode;
}
using Aim_Model = engine::graphics::Hierarchy_Model;
inline bool Clean_Root(const Aim_Model* model) {
    return model && !model->Parent && !(model->Flags[0] & 0x20);
}
bool Clean_Source_Chain(Aim_Model* model) {
    static const auto base=engine::graphics::Base_Renderable_Table()[15];
    return engine::graphics::tick_attachments::Clean_Pose_Chain<engine::graphics::Renderable>(model,base);
}
bool Pose_Reads_Enabled() {
    static const bool enabled=engine::development::Background() &&
        engine::development::Environment("EAW_FORK_AIM_POSE")=="1";
    return enabled;
}
template<Aim_Mode Mode>
float* Reachable_Point(void* self, float* output, void* target, std::uint8_t* found, Search_Aim* search=nullptr) {
    auto* source = static_cast<Aim_Source_UM*>(self);
    auto* object = static_cast<Aim_Object_UM*>(target);
    *found = 0;
    float fallback[4]; // rsp+0x30 to next local at rsp+0x40.
    using Position = float* (*)(void*, float*);
     ::gameobject::Position_With_Type_Offset<float*, float*>(target, fallback);
    auto save = [&](const float* point, std::uint8_t success) -> float* {
        output[0] = point[0]; output[1] = point[1]; output[2] = point[2]; *found = success; return output;
    };
    auto* target_model = object->Model ? static_cast<Aim_Model*>(game::Get_Hierarchy_Model(object->Model)) : nullptr;
    if (!target_model) return save(fallback, 0);
    constexpr bool prepare = Mode != Aim_Mode::Serial;
    using Profile=engine::simulation::Work_Profile;
    const bool direct=(Mode==Aim_Mode::Arc || Mode==Aim_Mode::Verify) && Pose_Reads_Enabled();
    auto check = [](bool equal) {
        if constexpr (Mode == Aim_Mode::Verify) {
            if (!equal) {
                std::fprintf(stderr, "Fork aim mismatch=1\n");
                std::abort();
            }
        }
    };
    // Only call after proving every slot in the chain is a no-op. Read
    // live XYZ each time. Do not cache translations across callbacks.
    auto valid_bone=[](Aim_Model* model, int bone) {
        const auto* skeleton=model->Skeleton;
        return skeleton && bone>=0 && bone<skeleton->Count &&
            static_cast<unsigned>(bone)<engine::graphics::tick_attachments::Count(skeleton->Matrices[0]);
    };
    auto translation=[&](Aim_Model* model,int bone,float* xyz) {
        const auto& m=model->Skeleton->Matrices[0].First[bone];
        for (int k=0;k<3;++k) xyz[k]=m.Row[k][3];
        if constexpr (Mode==Aim_Mode::Verify) {
            Aim_Matrix_UM original;
            check(alHModel_Copy_Matrix_NF(model,bone,&original));
            for (int k=0;k<3;++k) check(!std::memcmp(xyz+k,&original.Elements[k][3],4));
        }
    };
    auto target_point = [&](Aim_Object_UM* owner, int bone, float* point) {
        if constexpr (prepare) {
            if (owner == object && Clean_Root(target_model) && bone >= 0 && bone < target_model->Skeleton->Count) {
                const auto& m = target_model->Skeleton->Matrices[0].First[bone];
                for (int k = 0; k < 3; ++k) point[k] = m.Row[k][3];
                if constexpr (Mode == Aim_Mode::Verify) {
                    Aim_Matrix_UM reference;
                    check(alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(owner->Model), bone, &reference));
                    for (int k = 0; k < 3; ++k) check(!std::memcmp(point+k, &reference.Elements[k][3], 4));
                }
                return true;
            }
        }
        auto* model=owner->Model ? static_cast<Aim_Model*>(game::Get_Hierarchy_Model(owner->Model)) : nullptr;
        if (!model) return false;
        if (direct && Clean_Source_Chain(model) && valid_bone(model,bone)) {
            translation(model,bone,point);
            Profile::Hit(Profile::PoseTargets);
            return true;
        }
        Aim_Matrix_UM matrix;
        if (!alHModel_Copy_Matrix_NF(model, bone, &matrix)) return false;
        for (int k = 0; k < 3; ++k) point[k] = matrix.Elements[k][3];
        return true;
    };
    // Original reuses the saved r9 home slot as float initialization. Its low
    // dword contains the found pointer, not a floating-point constant.
    const auto pointer_bits = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(found));
    float initial; std::memcpy(&initial, &pointer_bits, 4);
    // Scope is one weapon against one target. Keep the lazy first
    // resolution after the first valid target bone and before the range
    // read. Missing sources retain each loop's original pointer-bit seed.
    Aim_Model* prepared = nullptr;
    float origin[3];
    Aim_Angles angles;
    angles.Classify=Mode==Aim_Mode::Arc || Mode==Aim_Mode::Verify;
    angles.Verify=Mode==Aim_Mode::Verify;
    angles.Search=search;
    bool sample_chain=Profile::Enabled();
    auto resolve = [&](float* position) -> Aim_Model* {
        auto* model = static_cast<Aim_Model*>(Resolve_Model_Hierarchy_TC(self));
        Aim_Matrix_UM first, second;
        if (!model) return nullptr;
        const bool clean=(sample_chain || direct) && Clean_Source_Chain(model);
        if (direct && clean && valid_bone(model,source->First_Bone) &&
            (source->Second_Bone<0 || valid_bone(model,source->Second_Bone))) {
            translation(model,source->First_Bone,position);
            if (source->Second_Bone>=0) {
                float other[3];
                translation(model,source->Second_Bone,other);
                for (int k=0;k<3;++k) position[k]=(other[k]+position[k])*0.5f;
            }
            Profile::Hit(Profile::PoseSources);
        } else {
            if (!alHModel_Copy_Matrix_NF(model, source->First_Bone, &first)) return nullptr;
            if (source->Second_Bone < 0) {
                for (int k = 0; k < 3; ++k) position[k] = first.Elements[k][3];
            } else {
                if (!alHModel_Copy_Matrix_NF(model, source->Second_Bone, &second)) return nullptr;
                for (int k = 0; k < 3; ++k) position[k] = (second.Elements[k][3] + first.Elements[k][3]) * 0.5f;
            }
        }
        if (sample_chain) {
            Profile::Hit(clean ? Profile::CleanChain : Profile::DirtyChain);
            sample_chain=false;
        }
        return model;
    };
    auto source_position = [&](float* cached) {
        if (prepare && Clean_Root(prepared)) {
            if constexpr (Mode == Aim_Mode::Verify) {
                float reference[3];
                check(resolve(reference) == prepared && !std::memcmp(reference, origin, sizeof origin));
            }
            std::memcpy(cached, origin, sizeof origin);
        } else {
            auto* model = resolve(cached);
            if constexpr (prepare) {
                angles.Ready = false;
                angles.Bone_Ready = false;
                prepared = Clean_Root(model) ? model : nullptr;
                if (prepared) std::memcpy(origin, cached, sizeof origin);
            }
        }
    };
    auto distance = [](const float* a, const float* b) {
        const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
        return foundation::Square_Root((x*x + y*y) + z*z);
    };
    float base = 0, expanded = 0;
    bool has_base = false, has_expanded = false;
    auto range = [&](bool last) {
        auto* owner = source->Object;
        if (!prepare || !has_base) {
            base = Modified_Object_Value_RH(self);
            has_base = true;
        }
        const bool extend = last || (owner->Type->Alternate_Count > 0 && Entry_Value_At_Or_Null(owner->Type, owner->Variant));
        if (extend && (!prepare || !has_expanded)) {
            expanded = base + GameObject_Get_Bounds_Radius_OV(target);
            has_expanded = true;
        }
        const float value = extend ? expanded : base;
        if constexpr (Mode == Aim_Mode::Verify) {
            float reference = Modified_Object_Value_RH(self);
            if (extend) reference += GameObject_Get_Bounds_Radius_OV(target);
            check(!std::memcmp(&reference, &value, 4));
        }
        return value;
    };
    auto within = [&](const float* point) {
        if (!prepare || !Clean_Root(prepared))
            return search ? Test_Search_Angles(self, point, *search) : Within_Attachment_Angles_UC(self, point);
        const bool result = Test_Attachment_Angles(self, point, angles);
        if constexpr (Mode == Aim_Mode::Verify) {
            // Recheck inverse reuse independently from the arc classification.
            Aim_Angles reference;
            check(result == Test_Attachment_Angles(self,point,reference));
        }
        return result;
    };
    auto* type = object->Type;
    float cached[3] = {initial, initial, initial};
    for (std::int32_t i = 0; i < type->Bones.ActiveCount; ++i) {
        const auto bone = type->Bones.Vector[i];
        float point[4]{};
        if (!target_point(object, bone, point)) continue;
        source_position(cached);
        const float separation = distance(cached, point);
        const float reach = range(false);
        if (reach >= separation && within(point)) return save(point, 1);
    }
    if (object->Attachments && object->Attachments->ActiveCount > 0) {
        const auto count = object->Attachments->ActiveCount;
        auto index = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, count - 1);
        if(engine::application::space_trace::active) {
            using namespace engine::application::space_trace;
            std::fprintf(stderr,"Fork ion weapon aim: frame=%u actor=%u target=%u count=%d start=%d\n",
                         frame,Id(source->Object),Id(object),count,index);
        }
        float attachment_cached[3] = {initial, initial, initial};
        for (std::int32_t i = 0; i < count; ++i) {
            auto* attachment = static_cast<Aim_Attachment_UM*>(Vector_Element_Or_Null(target, index));
            if (!(attachment->Type && attachment->Type->Requires_Health == 1 && 0.0f >= attachment->Health)) {
                auto bone = attachment->Bone;
                if (bone < 0) bone = attachment->Fallback_Bone;
                float point[4]{};
                if (bone >= 0) target_point(attachment->Object, bone, point);
                source_position(attachment_cached);
                const float separation = distance(attachment_cached, point);
                const float reach = range(false);
                if (reach >= separation && within(point)) return save(point, 1);
            }
            index = index + 1 < count ? index + 1 : 0;
        }
    }
    float point[4];
     ::gameobject::Position_With_Type_Offset<float*, float*>(target, point);
    float last_cached[3] = {initial, initial, initial};
    source_position(last_cached);
    const float separation = distance(last_cached, point);
    const float reach = range(true);
    if (reach >= separation && within(point)) return save(point, 1);
    return save(fallback, 0);
}
}
float* Find_Search_Target_Point(void* self, float* output, void* target, std::uint8_t* found, Search_Aim& search) {
    engine::simulation::Work_Profile::Hit(engine::simulation::Work_Profile::Reaches);
    return search.Verify ? Reachable_Point<Aim_Mode::Verify>(self, output, target, found, &search)
                         : Reachable_Point<Aim_Mode::Arc>(self, output, target, found, &search);
}
float* Find_Reachable_Target_Point_UM(void* self, float* output, void* target, std::uint8_t* found) {
    engine::simulation::Work_Profile::Hit(engine::simulation::Work_Profile::Reaches);
    switch (Aim_Setting()) {
    case Aim_Mode::Arc: return Reachable_Point<Aim_Mode::Arc>(self, output, target, found);
    case Aim_Mode::Serial: return Reachable_Point<Aim_Mode::Serial>(self, output, target, found);
    case Aim_Mode::Verify: return Reachable_Point<Aim_Mode::Verify>(self, output, target, found);
    default: return Reachable_Point<Aim_Mode::Prepared>(self, output, target, found);
    }
}
REIMPL_REPLACE(0x140383f70, Find_Reachable_Target_Point_UM);
}

#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct Goal_Record_UM {
    void* Goal; std::uint64_t Unknown08; game_stl::Vector<std::uint32_t> Indices;
    std::uint32_t State; std::uint8_t Padding2C[0xc]; std::uint8_t Active;
    std::uint8_t Padding39[7]; std::uint64_t Object; std::uint32_t Value48; std::uint32_t Value4C;
};
static_assert(sizeof(Goal_Record_UM) == 0x50);
static_assert(offsetof(Goal_Record_UM, Goal) == 0);
static_assert(offsetof(Goal_Record_UM, Unknown08) == 8);
static_assert(offsetof(Goal_Record_UM, Indices) == 0x10);
static_assert(offsetof(Goal_Record_UM, State) == 0x28);
static_assert(offsetof(Goal_Record_UM, Active) == 0x38);
static_assert(offsetof(Goal_Record_UM, Object) == 0x40);
static_assert(offsetof(Goal_Record_UM, Value48) == 0x48);
static_assert(offsetof(Goal_Record_UM, Value4C) == 0x4c);
// Goal evaluator save state; all offsets from 0x1406c1450's micro switches.
struct Goal_State_UM {
    std::uint8_t Padding00[0x20]; std::uint64_t Owner; std::uint64_t Target;
    std::uint32_t State30; std::uint32_t State34; std::uint32_t State38;
    std::uint32_t State3C; std::uint32_t State40; std::uint32_t State44; std::uint32_t State48;
    std::uint8_t Flag4C; std::uint8_t Flag4D; std::uint8_t Flag4E; std::uint8_t Padding4F;
    void* Controller; game_stl::Vector<std::uint64_t> Objects;
    game_stl::Vector<std::uint32_t> Dwords70;
    game_stl::Vector<std::uint64_t> ExtraTypes;
    game_stl::Vector<std::uint32_t> ExtraCategories;
    game_stl::Vector<std::uint32_t> DwordsB8; game_stl::Vector<std::uint64_t> ObjectsD0;
    game_stl::Vector<Goal_Record_UM> Goals;
    std::uint8_t Flag100; std::uint8_t Padding101[3]; std::uint32_t State104;
    game_stl::Vector<std::uint64_t> References108;
    game_stl::Vector<std::uint32_t> Dwords120;
    game_stl::Vector<std::uint64_t> Objects138;
    game_stl::Vector<std::uint64_t> References150;
    game_stl::Vector<std::uint32_t> Dwords168;
    game_stl::Vector<std::uint64_t> References180;
    std::uint32_t State198; std::int32_t Environment;
    std::uint8_t Flag1A0; std::uint8_t Flag1A1; std::uint8_t Padding1A2[2];
    std::uint32_t State1A4; std::uint32_t State1A8;
};
static_assert(offsetof(Goal_State_UM, Owner) == 0x20);
static_assert(offsetof(Goal_State_UM, Target) == 0x28);
static_assert(offsetof(Goal_State_UM, State30) == 0x30);
static_assert(offsetof(Goal_State_UM, State34) == 0x34);
static_assert(offsetof(Goal_State_UM, State38) == 0x38);
static_assert(offsetof(Goal_State_UM, State3C) == 0x3c);
static_assert(offsetof(Goal_State_UM, State40) == 0x40);
static_assert(offsetof(Goal_State_UM, State44) == 0x44);
static_assert(offsetof(Goal_State_UM, State48) == 0x48);
static_assert(offsetof(Goal_State_UM, Flag4C) == 0x4c);
static_assert(offsetof(Goal_State_UM, Flag4D) == 0x4d);
static_assert(offsetof(Goal_State_UM, Flag4E) == 0x4e);
static_assert(offsetof(Goal_State_UM, Controller) == 0x50);
static_assert(offsetof(Goal_State_UM, Objects) == 0x58);
static_assert(offsetof(Goal_State_UM, Dwords70) == 0x70);
static_assert(offsetof(Goal_State_UM, ExtraTypes) == 0x88);
static_assert(offsetof(Goal_State_UM, ExtraCategories) == 0xa0);
static_assert(offsetof(Goal_State_UM, Environment) == 0x19c);
static_assert(offsetof(Goal_State_UM, DwordsB8) == 0xb8);
static_assert(offsetof(Goal_State_UM, ObjectsD0) == 0xd0);
static_assert(offsetof(Goal_State_UM, Goals) == 0xe8);
static_assert(offsetof(Goal_State_UM, Flag100) == 0x100);
static_assert(offsetof(Goal_State_UM, State104) == 0x104);
static_assert(offsetof(Goal_State_UM, References108) == 0x108);
static_assert(offsetof(Goal_State_UM, Dwords120) == 0x120);
static_assert(offsetof(Goal_State_UM, Objects138) == 0x138);
static_assert(offsetof(Goal_State_UM, References150) == 0x150);
static_assert(offsetof(Goal_State_UM, Dwords168) == 0x168);
static_assert(offsetof(Goal_State_UM, References180) == 0x180);
static_assert(offsetof(Goal_State_UM, State198) == 0x198);
static_assert(offsetof(Goal_State_UM, Flag1A0) == 0x1a0);
static_assert(offsetof(Goal_State_UM, Flag1A1) == 0x1a1);
static_assert(offsetof(Goal_State_UM, State1A4) == 0x1a4);
static_assert(offsetof(Goal_State_UM, State1A8) == 0x1a8);
}
namespace leaf {
std::uint32_t Load_Goal_State_UM(void* self, void* input) {
    engine::ai::Player_Restore::Loading_Plan(self);
    auto* state = static_cast<Goal_State_UM*>(self);
    bool has_plan_inputs = false;
    state->Environment = -1;
    state->ExtraTypes.Last = state->ExtraTypes.First;
    state->ExtraCategories.Last = state->ExtraCategories.First;
    auto* reader = static_cast<ChunkReaderClass*>(input);
    Resize_Qwords_Zero_TY(&state->Objects, 0);
    Resize_Qwords_Zero_TY(&state->ObjectsD0, 0);
    Resize_Lua80_SU(&state->Goals, 0);
    std::int64_t goal_index = -1;
    std::int32_t record_index = -1;
    std::uint8_t success = 1;
    auto fix = [](std::uint64_t* pointer) {
        if (*pointer) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(pointer), *pointer, 0, 0);
    };
    auto append = [](game_stl::Vector<std::uint64_t>* vector, std::uint64_t value) {
        if (value) {
            if (vector->Last == vector->End) Insert_Qword_Vector_TB(vector, vector->Last, &value);
            else *vector->Last++ = value;
        }
    };
    // Both switch tables decoded from image: 0x1406c1cd4/1cf8 and 0x1406c1d20.
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            while (reader->Open_Micro_Chunk()) {
                std::uint64_t object = 0, object_d0 = 0, object_138 = 0;
                std::uint64_t temporary = 0;
                std::int32_t count = 0;
                const auto micro = reader->Cur_Micro_Chunk_Id();
                auto read_dword = [&](void* destination) { reader->Read(destination, 4, nullptr); };
                auto read_byte = [&](void* destination) { reader->Read(destination, 1, nullptr); };
                auto read_id = [&]() -> std::uint64_t {
                    temporary = 0xffffffff;
                    success &= static_cast<std::uint8_t>(reader->Read(&temporary, 4, nullptr));
                    const auto id = static_cast<std::uint32_t>(temporary);
                    return id ? reinterpret_cast<std::uint64_t>(Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), id)) : 0;
                };
                switch (micro) {
                case 1: success &= static_cast<std::uint8_t>(reader->Read(&state->Owner, 8, nullptr)); fix(&state->Owner); break;
                case 2: success &= static_cast<std::uint8_t>(reader->Read(&state->Target, 8, nullptr)); fix(&state->Target); break;
                case 3: read_dword(&state->State30); break;
                case 4: read_dword(&state->State34); break;
                case 5: read_dword(&state->State38); break;
                case 6: read_dword(&state->State40); break;
                case 7: read_dword(&state->State44); break;
                case 8: read_dword(&state->State48); break;
                case 9: read_byte(&state->Flag4C); break;
                case 10: read_byte(&state->Flag4E); break;
                case 11: object = read_id(); break;
                case 12: {
                    game_stl::String name;
                    name.Pointer = nullptr; game_stl::Construct_Empty(&name);
                    const auto read = static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr));
                    state->Controller = reinterpret_cast<void*>(Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &name));
                    success = state->Controller ? success & read : 0;
                    game_stl::Tidy(&name); break;
                }
                case 13: object_d0 = read_id(); break;
                case 14:
                    success &= static_cast<std::uint8_t>(reader->Read(&temporary, 8, nullptr));
                    foundation::register_saved_identity(temporary, reinterpret_cast<std::uint64_t>(self)); break;
                case 16: read_byte(&state->Flag100); break;
                case 17: read_dword(&count); break;
                case 18: {
                    game_stl::String name;
                    name.Pointer = nullptr; game_stl::Construct_Empty(&name);
                    const auto read = static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr));
                    if (!state->Controller) success = 0;
                    else {
                        ++record_index; ++goal_index;
                        auto* record = &state->Goals.First[goal_index];
                        auto* goal = Find_Goal_By_Name_CP(state->Controller, &name);
                        if (record->Goal != goal) {
                            // Signature from call site 0x1406c1a51: slot 1,
                            // rcx old goal only; rdx holds the vtable scratch.
                            if (record->Goal) (*static_cast<void (***)(void*)>(record->Goal))[1](record->Goal);
                            record->Goal = goal;
                            // Signature from call site 0x1406c1a63: slot 0,
                            // rcx new goal only; all other registers volatile.
                            if (goal) (*static_cast<void (***)(void*)>(goal))[0](goal);
                        }
                        success = state->Goals.First[goal_index].Goal ? success & read : 0;
                    }
                    game_stl::Tidy(&name); break;
                }
                case 19: {
                    success &= static_cast<std::uint8_t>(reader->Read(&temporary, 4, nullptr));
                    auto* vector = &state->Goals.First[goal_index].Indices;
                    const auto value = static_cast<std::uint32_t>(temporary);
                    if (vector->Last == vector->End) Insert_Dword_Reallocate_TA(vector, vector->Last, &value);
                    else *vector->Last++ = value;
                    break;
                }
                case 20: read_dword(&state->Goals.First[record_index].State); break;
                case 24: read_dword(&state->State198); break;
                case 26: read_dword(&state->State3C); break;
                case 27: read_dword(&state->State104); break;
                case 28: {
                    auto* pointer = &state->Goals.First[goal_index].Object;
                    success &= static_cast<std::uint8_t>(reader->Read(pointer, 8, nullptr)); fix(pointer); break;
                }
                case 31: read_byte(&state->Flag4D); break;
                case 32: read_byte(&state->Flag1A1); break;
                case 33: read_byte(&state->Flag1A0); break;
                case 34: read_dword(&state->State1A4); break;
                case 35: object_138 = read_id(); break;
                case 37: read_dword(&state->State1A8); break;
                case 38: read_dword(&state->Goals.First[record_index].Value48); break;
                case 39: read_dword(&state->Goals.First[record_index].Value4C); break;
                default: break;
                }
                if (count) {
                    const auto size = static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
                    auto* last = state->Goals.Last;
                    if (size < state->Goals.size()) {
                        auto* new_last = state->Goals.First + size;
                        Destroy_Lua_Record_Range_MC(new_last, last); state->Goals.Last = new_last;
                    } else if (size > state->Goals.size()) {
                        if (size > state->Goals.capacity()) Resize_LuaRecord80_Reallocate_SS(&state->Goals, size);
                        else {
                            const auto remaining = size - state->Goals.size();
                            for (std::uint64_t i = 0; i < remaining; ++i, ++last) {
                                last->Goal = nullptr; last->Unknown08 = 0;
                                last->Indices.First = nullptr; last->Indices.Last = nullptr; last->Indices.End = nullptr;
                                last->State = 0; last->Active = 1; last->Object = 0;
                            }
                            Destroy_Lua_Record_Range_MC(last, last); state->Goals.Last = last;
                        }
                    }
                    record_index = -1; goal_index = -1;
                }
                append(&state->Objects, object); append(&state->ObjectsD0, object_d0); append(&state->Objects138, object_138);
                reader->Close_Micro_Chunk();
            }
            break;
        case 21: success &= static_cast<std::uint8_t>(Load_Qword_References_TY(input, &state->References108)); break;
        case 22: success &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader, &state->Dwords168)); break;
        case 23: success &= static_cast<std::uint8_t>(Load_Qword_References_TY(input, &state->References180)); break;
        case 25: success &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader, &state->Dwords70)); break;
        case 29: success &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader, &state->Dwords120)); break;
        case 30: success &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader, &state->DwordsB8)); break;
        case 36: success &= static_cast<std::uint8_t>(Load_Qword_References_TY(input, &state->References150)); break;
        case engine::ai::plan_save::Chunk: {
            using namespace engine::ai::plan_save;
            Header header{};
            const auto length = reader->Cur_Chunk_Length();
            if (has_plan_inputs || length < sizeof(header) || !reader->Read(&header, sizeof(header), nullptr)
                || header.version != Version || length != sizeof(header) + sizeof(Contribution)*header.count) {
                success = 0;
                break;
            }
            has_plan_inputs = true;
            state->Environment = header.environment;
            for (std::uint32_t i = 0; i < header.count; ++i) {
                Contribution entry{};
                if (!reader->Read(&entry, sizeof(entry), nullptr)) { success = 0; break; }
                auto* type = entry.type ? Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), entry.type) : nullptr;
                if (entry.type && !type) { success = 0; break; }
                const auto value = reinterpret_cast<std::uint64_t>(type);
                auto& types = state->ExtraTypes;
                if (types.Last == types.End) Insert_Qword_Vector_TB(&types, types.Last, &value);
                else *types.Last++ = value;
                const auto category = static_cast<std::uint32_t>(entry.category);
                auto& categories = state->ExtraCategories;
                if (categories.Last == categories.End) Insert_Dword_Reallocate_TA(&categories, categories.Last, &category);
                else *categories.Last++ = category;
            }
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    // Observe resolved inputs before the first simulation tick can reconsider a plan.
    // Read the type ID back from the live record, independent of the serialized ID.
    static const bool trace_inputs = engine::development::Background() &&
        engine::development::Environment("EAW_FORK_PLAN_INPUTS") == "1";
    if (trace_inputs && success) {
        std::fprintf(stderr, "Fork plan inputs: environment=%d types=%zu categories=%zu",
                     state->Environment, state->ExtraTypes.size(), state->ExtraCategories.size());
        for (std::size_t i = 0; i < state->ExtraTypes.size() && i < state->ExtraCategories.size(); ++i) {
            const auto* type = reinterpret_cast<const unsigned char*>(state->ExtraTypes.First[i]);
            std::uint32_t id = 0;
            if (type) std::memcpy(&id, type + 0x11c, sizeof id);
            std::fprintf(stderr, " %u/%d", id, static_cast<std::int32_t>(state->ExtraCategories.First[i]));
        }
        std::fputc('\n', stderr);
    }
    return success;
}
REIMPL_REPLACE(0x1406c1450, Load_Goal_State_UM);
}
