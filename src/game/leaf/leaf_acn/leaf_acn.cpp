#include "game/saves/space_visibility.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/saves/space_behavior_order.hpp"
#include "game/saves/space_target.hpp"
#include "game/saves/space_trees.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/modes/score_list.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/modes/movement_system.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/modes/victory_state.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/render/game_scene.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/weather_system.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/render/laser_beam.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/modes/group_storage.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/time_scale.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include <cstdio>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_case.hpp"
#include "game/io/logging.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_acn/leaf_api_acn.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <Windows.h>

namespace {

// HardPointClass, fields read by the micro-chunk loader at 0x1403863c0.
struct Hard_Point_ACN {
    std::uint8_t Pad00[0x10];
    std::uint64_t Object;
    std::uint8_t Pad18[8];
    void* Type;
    std::uint32_t State;
    std::uint8_t Pad2c[0x14];
    std::uint64_t Target;
    std::uint8_t Pad48[8];
    std::uint64_t Owner;
    std::uint32_t Values[5];
    std::uint8_t Enabled;
    std::uint8_t Active;
    std::uint8_t Pad6e[0x1e];
    std::uint32_t Loaded_State;
    std::uint8_t Pad90[0x30];
    std::uint64_t Linked_Object;
    std::uint32_t ValuesC8[2];
};
static_assert(offsetof(Hard_Point_ACN, Object) == 0x10);
static_assert(offsetof(Hard_Point_ACN, Type) == 0x20);
static_assert(offsetof(Hard_Point_ACN, State) == 0x28);
static_assert(offsetof(Hard_Point_ACN, Target) == 0x40);
static_assert(offsetof(Hard_Point_ACN, Owner) == 0x50);
static_assert(offsetof(Hard_Point_ACN, Values) == 0x58);
static_assert(offsetof(Hard_Point_ACN, Enabled) == 0x6c);
static_assert(offsetof(Hard_Point_ACN, Active) == 0x6d);
static_assert(offsetof(Hard_Point_ACN, Loaded_State) == 0x8c);
static_assert(offsetof(Hard_Point_ACN, Linked_Object) == 0xc0);
static_assert(offsetof(Hard_Point_ACN, ValuesC8) == 0xc8);

struct Named_Record_ACN {
    std::uint32_t Values[5];
    std::uint32_t Padding;
    game_stl::String Name;
};
static_assert(offsetof(Named_Record_ACN, Values) == 0);
static_assert(offsetof(Named_Record_ACN, Name) == 0x18);
static_assert(sizeof(Named_Record_ACN) == 0x38);
struct Ability_State_ACN { void* Ability; std::uint8_t Active; std::uint8_t Pad09[7]; };
static_assert(offsetof(Ability_State_ACN, Ability) == 0);
static_assert(offsetof(Ability_State_ACN, Active) == 8);
static_assert(sizeof(Ability_State_ACN) == 0x10);
struct Hard_Point_Vector_ACN {
    void* Vtable;
    Hard_Point_ACN** Items;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(offsetof(Hard_Point_Vector_ACN, Items) == 8);
static_assert(offsetof(Hard_Point_Vector_ACN, Count) == 0x10);

// GameObjectClass: loader fields, matched to the stores at 0x14039c3a0.
struct Loaded_Object_ACN {
    std::uint8_t Pad00[0x60];
    game_stl::Vector<Named_Record_ACN> Names;
    std::uint32_t Position[3];
    std::uint8_t Pad84[0x21c];
    void* Model;
    std::uint8_t Pad2a8[0x28];
    Hard_Point_Vector_ACN* Hard_Points;
    void* Script;
    std::uint8_t Pad2e0[0xf0];
    Ability_State_ACN Abilities[0x4d];
};
static_assert(offsetof(Loaded_Object_ACN, Names) == 0x60);
static_assert(offsetof(Loaded_Object_ACN, Position) == 0x78);
static_assert(offsetof(Loaded_Object_ACN, Model) == 0x2a0);
static_assert(offsetof(Loaded_Object_ACN, Hard_Points) == 0x2d0);
static_assert(offsetof(Loaded_Object_ACN, Script) == 0x2d8);
static_assert(offsetof(Loaded_Object_ACN, Abilities) == 0x3d0);
struct Hard_Point_Type_ACN {
    std::uint8_t Pad00[0x20];
    std::int32_t Id;
    std::uint8_t Pad24[0x3c];
    game_stl::String Name;
};
static_assert(offsetof(Hard_Point_Type_ACN, Id) == 0x20);
static_assert(offsetof(Hard_Point_Type_ACN, Name) == 0x60);
struct Model_Index_ACN { std::uint8_t Pad00[0xa8]; std::int32_t Index; };
static_assert(offsetof(Model_Index_ACN, Index) == 0xa8);
struct Model_Flags_ACN { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
static_assert(offsetof(Model_Flags_ACN, Flags) == 0x30);

void Set_Model_Flag_ACN(void* record, std::uint8_t flag) {
    auto* state = static_cast<Model_Flags_ACN*>(record);
    state->Flags &= 0xfe;
    state->Flags |= flag;
}
}

namespace leaf {

std::uint32_t Load_Hard_Point_ACN(void* self, void* input) {
    auto* point = static_cast<Hard_Point_ACN*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    point->Loaded_State = 0;
    std::uint8_t success = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto tag = reader->Cur_Micro_Chunk_Id();
        std::uint64_t* reference = nullptr;
        void* value = nullptr;
        switch (tag) {
        case 0: reference = &point->Object; break;
        case 1: value = &point->State; break;
        case 2: reference = &point->Target; break;
        case 3: value = &point->Loaded_State; break;
        case 4: reference = &point->Owner; break;
        case 5: case 6: case 7: value = &point->Values[tag - 5]; break;
        case 8: case 12: {
            std::uint64_t identity = 0;
            success &= static_cast<std::uint8_t>(reader->Read(&identity, 8, nullptr));
            foundation::register_saved_identity(identity, reinterpret_cast<std::uint64_t>(point));
            break;
        }
        case 9: reader->Read(&point->Enabled, 1, nullptr); break;
        case 10: value = &point->Values[3]; break;
        case 11: reader->Read(&point->Active, 1, nullptr); break;
        case 16: reference = &point->Linked_Object; break;
        case 17: value = &point->Values[4]; break;
        case 18: case 19: value = &point->ValuesC8[tag - 18]; break;
        default: break;
        }
        if (reference) {
            success &= static_cast<std::uint8_t>(reader->Read(reference, 8, nullptr));
            if (*reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(reference), *reference, 0, 0);
        } else if (value) {
            reader->Read(value, 4, nullptr);
        }
        success &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
    }
    return success;
}
REIMPL_REPLACE(0x1403863c0, leaf::Load_Hard_Point_ACN);

static std::uint32_t Load_Object_State_ACN(void* self, void* input, std::uint8_t compact, bool freshSpace) {
    auto* object = static_cast<Loaded_Object_ACN*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    game_stl::String scriptName;
    // The original clears the first qword as well as size and capacity.
    scriptName.Pointer = nullptr;
    game_stl::Construct_Empty(&scriptName);
    std::uint8_t success = 1;
    bool aborted = false;
    // The five scalar slots remain live across every 0x4b9 chunk.
    Named_Record_ACN record;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0x4b0:
            success &= static_cast<std::uint8_t>(Load_Object_Core_ZY(object, reader, compact, 0));
            if (!success) { reader->Close_Chunk(); aborted = true; }
            break;
        case 0x4b1: {
            std::int32_t id = 0;
            std::uint8_t loaded = static_cast<std::uint8_t>(reader->Open_Chunk()) & 1;
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) reader->Read(&id, 4, nullptr);
                reader->Close_Micro_Chunk();
            }
            loaded &= static_cast<std::uint8_t>(reader->Close_Chunk());
            if (loaded && id) {
                auto* points = object->Hard_Points;
                if (!points) {
                    gameobject::Create_Hard_Point_Vector_Data(static_cast<GameObjectClass*>(self));
                    points = object->Hard_Points;
                }
                if (points) {
                    const auto count = points->Count;
                    for (std::int32_t i = 0; i < count; ++i) {
                        auto* point = points->Items[i];
                        if (point && static_cast<Hard_Point_Type_ACN*>(point->Type)->Id == id) {
                            loaded &= static_cast<std::uint8_t>(reader->Open_Chunk());
                            loaded &= static_cast<std::uint8_t>(Load_Hard_Point_ACN(point, reader));
                            loaded &= static_cast<std::uint8_t>(reader->Close_Chunk());
                            break;
                        }
                    }
                }
            }
            success &= loaded;
            break;
        }
        case 0x4b5:
            if (!gameobject::Sync_Inspection()) {
                Attach_Object_Lua_Script_ZM(object, scriptName.c_str(), 1);
                success &= static_cast<std::uint8_t>(Load_Script_ZF(object->Script, reader));
            }
            break;
        case 0x4b6:
            success &= static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&scriptName), nullptr));
            break;
        case 0x4b7:
            success &= static_cast<std::uint8_t>(Load_Object_Behaviors_PW(object, reader, compact));
            if (freshSpace && success) success &= static_cast<std::uint8_t>(Restore_Space_Behaviors_PU(object));
            break;
        case 0x4b9: {
            // These five stack dwords persist across micro chunks and start unwritten.
            while (reader->Open_Micro_Chunk()) {
                record.Name.Pointer = nullptr;
                game_stl::Construct_Empty(&record.Name);
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0x2e: reader->Read(&record.Values[0], 4, nullptr); break;
                case 0x2f: reader->Read(&record.Values[1], 4, nullptr); break;
                case 0x30: reader->Read(&record.Values[2], 4, nullptr); break;
                case 0x31: reader->Read(&record.Values[3], 4, nullptr); break;
                case 0x38: reader->Read_String(reinterpret_cast<std::string*>(&record.Name), nullptr); break;
                case 0x3a: reader->Read(&record.Values[4], 4, nullptr); break;
                default: break;
                }
                success &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
                auto* last = object->Names.Last;
                if (last == object->Names.End) {
                    Insert_Name56_SM(&object->Names, last, &record);
                } else {
                    std::memcpy(last->Values, record.Values, sizeof(record.Values));
                    Copy_String_Construct(&last->Name, &record.Name);
                    ++object->Names.Last;
                }
                if (record.Name.Capacity >= 16) game_stl::Deallocate_Bytes(record.Name.Pointer, record.Name.Capacity + 1);
            }
            break;
        }
        case 0x4ba: {
            std::uint8_t loaded = 1;
            for (std::int32_t i = 0; i < 0x4d; ++i) {
                loaded &= static_cast<std::uint8_t>(Load_Ability_State_MY(&object->Abilities[i], reader));
                if (!loaded) break;
            }
            success &= loaded;
            break;
        }
        case 0x4bb:
            if (object->Model) {
                if (!static_cast<std::uint8_t>(Load_Animated_Model_VX(object->Model, reader))) success = 0;
                else {
                    const auto frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
                    const auto rate = *engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
                    const float time = static_cast<float>(frame) / static_cast<float>(rate);
                    if (freshSpace) Restore_Model_Animations_RS(object->Model, time);
                    else Update_Model_Animations_RS(object->Model, time, 1);
                }
            }
            break;
        default: break;
        }
        if (aborted) break;
        reader->Close_Chunk();
    }
    if (!aborted) {
        if (success) {
            // Preserve the explicit position stores at 14039c574/57f/58a.
            auto* position = static_cast<volatile std::uint32_t*>(object->Position);
            position[0] = position[0];
            position[1] = position[1];
            position[2] = position[2];
            Update_Object_Transform_XK(object, 1);
        }
        void* model = object->Model;
        if (object->Abilities[1].Ability && model) {
            const auto index = static_cast<Model_Index_ACN*>(model)->Index;
            if (index != -1) {
                void* hierarchy = game::Get_Hierarchy_Model(model);
                if (hierarchy) {
                    void* modelRecord = Pair16_Value_At(hierarchy, index);
                    if (modelRecord) Set_Model_Flag_ACN(modelRecord, static_cast<std::uint8_t>(!object->Abilities[1].Ability || !object->Abilities[1].Active));
                }
            }
        }
        if ((object->Abilities[54].Ability || object->Abilities[48].Ability) && model) {
            const auto hidden = static_cast<std::uint8_t>((object->Abilities[54].Ability && object->Abilities[54].Active) ||
                                                        (object->Abilities[48].Ability && object->Abilities[48].Active));
            if (object->Model) {
                Set_Model_Item_Flags_UU(object->Model, engine::graphics::model_names::BaseMesh, hidden);
            }
            model = object->Model;
            if (object->Hard_Points && model) {
                void* hierarchy = game::Get_Hierarchy_Model(model);
                if (hierarchy) {
                    for (std::int32_t i = 0; i < object->Hard_Points->Count; ++i) {
                        auto* type = static_cast<Hard_Point_Type_ACN*>(object->Hard_Points->Items[i]->Type);
                        if (type && type->Name.Size) {
                            char name[0x110];
                            const char* source = type->Name.c_str();
                            char* destination = name;
                            do { *destination++ = *source; } while (*source++);
                            foundation::Uppercase(name);
                            char* extension = foundation::Find_Substring(name, ".ALO");
                            if (extension) *extension = 0;
                            const auto index = Find_Resource_Name_Index_BS(hierarchy, name);
                            if (index != 0xffffffffu) {
                                void* modelRecord = Pair16_Value_At(hierarchy, static_cast<std::int32_t>(index));
                                if (modelRecord) Set_Model_Flag_ACN(modelRecord, hidden);
                            }
                        }
                    }
                }
            }
            if (object->Model) Set_Model_Item_Flags_UU(object->Model, engine::graphics::model_names::Stealth, hidden ^ 1);
        }
    }
    if (scriptName.Capacity >= 16) game_stl::Deallocate_Bytes(scriptName.Pointer, scriptName.Capacity + 1);
    return success;
}
std::uint32_t Load_Game_Object_ACN(void* self, void* input, std::uint8_t compact) {
    return Load_Object_State_ACN(self, input, compact, false);
}
REIMPL_REPLACE(0x14039c3a0, leaf::Load_Game_Object_ACN);
}

namespace {
struct Mode_Registries_ACN {
    std::uint8_t Pad00[0x18];
    void* Primary;
    void* Secondary;
};
static_assert(offsetof(Mode_Registries_ACN, Primary) == 0x18);
static_assert(offsetof(Mode_Registries_ACN, Secondary) == 0x20);
struct Load_Registry_ACN {
    std::uint8_t Pad00[0x20];
    Mode_Registries_ACN* Mode;
    std::uint8_t Pad28[0x518];
    void* Records;
};
static_assert(offsetof(Load_Registry_ACN, Mode) == 0x20);
static_assert(offsetof(Load_Registry_ACN, Records) == 0x540);
struct Player_Type_ACN {
    std::uint8_t Pad00[0x109];
    std::uint8_t Filtered;
};
static_assert(offsetof(Player_Type_ACN, Filtered) == 0x109);
struct Player_ACN {
    std::uint8_t Pad00[0x18];
    void** Reference_Vtable;
    std::uint8_t Pad20[0x2c];
    std::int32_t Id;
    std::uint8_t Pad50[0x18];
    Player_Type_ACN* Type;
};
static_assert(offsetof(Player_ACN, Reference_Vtable) == 0x18);
static_assert(offsetof(Player_ACN, Id) == 0x4c);
static_assert(offsetof(Player_ACN, Type) == 0x68);
struct Player_Selection_ACN {
    game_stl::Vector<Player_ACN*> Selected;
    struct Dynamic_Players {
        void* Vtable;
        Player_ACN** Items;
        std::int32_t Count;
        std::uint32_t Capacity;
    } Players;
    std::uint32_t Current;
};
static_assert(offsetof(Player_Selection_ACN, Current) == 0x30);
static_assert(offsetof(Player_Selection_ACN, Selected) == 0);
static_assert(offsetof(Player_Selection_ACN, Players) == 0x18);
static_assert(offsetof(Player_Selection_ACN::Dynamic_Players, Vtable) == 0);
static_assert(offsetof(Player_Selection_ACN::Dynamic_Players, Items) == 8);
static_assert(offsetof(Player_Selection_ACN::Dynamic_Players, Count) == 0x10);
static_assert(offsetof(Player_Selection_ACN::Dynamic_Players, Capacity) == 0x14);
static_assert(sizeof(Player_Selection_ACN) == 0x38);
struct Composite_Entry_ACN { std::uint8_t Bytes[0x18]; };
struct Registry_Object_Type_ACN {
    std::uint8_t Pad00[0x11];
    std::uint8_t Ignore_Filter;
    std::uint8_t Pad12[0x29];
    std::uint8_t Use_Secondary;
    std::uint8_t Pad3c[0x39];
    std::uint8_t Allow_Alternate;
    std::uint8_t Pad76[0x29];
    std::uint8_t Filter_By_Player;
    std::uint8_t Pada0[0xe50];
    game_stl::Vector<void*> Player_Types;
    std::uint8_t Padf08[0x11a8];
    game_stl::Vector<Composite_Entry_ACN> Composite_Types;
};
static_assert(offsetof(Registry_Object_Type_ACN, Ignore_Filter) == 0x11);
static_assert(offsetof(Registry_Object_Type_ACN, Use_Secondary) == 0x3b);
static_assert(offsetof(Registry_Object_Type_ACN, Allow_Alternate) == 0x75);
static_assert(offsetof(Registry_Object_Type_ACN, Filter_By_Player) == 0x9f);
static_assert(offsetof(Registry_Object_Type_ACN, Player_Types) == 0xef0);
static_assert(offsetof(Registry_Object_Type_ACN, Composite_Types) == 0x20b0);
struct Deferred_Object_ACN {
    void* Type;
    std::int32_t Owner;
    float Position[3];
    float Orientation[3];
    std::uint32_t Padding;
};
static_assert(offsetof(Deferred_Object_ACN, Type) == 0);
static_assert(offsetof(Deferred_Object_ACN, Owner) == 8);
static_assert(offsetof(Deferred_Object_ACN, Position) == 0xc);
static_assert(offsetof(Deferred_Object_ACN, Orientation) == 0x18);
static_assert(sizeof(Deferred_Object_ACN) == 0x28);

// Signature from call sites 1402b0f60, 1402b10bc/10d9, 1402b11a8/11c5,
// and 1402b1595/15b8/15db/15fe: RCX pack, RDX reader, R8D zero or R8B compact;
// AL is folded into the success byte. BaseDataPackClass slot 1 is Load.
std::uint8_t Load_Data_Pack_ACN(void* pack, void* input, std::uint32_t compact) {
    using Load = std::uint8_t (*)(void*, void*, std::uint32_t);
    return (*static_cast<Load**>(pack))[1](pack, input, compact);
}

void Discard_Loaded_Object_ACN(void* registry, GameObjectClass* object) {
    leaf::Mark_Object_For_Removal_ZJ(object);
    object->AddRef();
    // 1402a6a00 ignores R8 (the source sets it to 1 here, 0 in inspect mode).
    leaf::Remove_Registry_Object_AAA(registry, object);
    object->Release();
}
}

namespace leaf {
std::uint32_t Load_Object_Registry_ACN(void* self, void* input, std::uint8_t compact,
                                    std::int32_t maximumCategory, std::int32_t player,
                                    std::uint8_t inspectOnly, void (*callback)(void*)) {
    auto* registry = static_cast<Load_Registry_ACN*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    if (!inspectOnly) {
        Clear_Object_Registry_AAI(registry);
        foundation::free_dynamic_vector_storage(registry->Records);
    }
    // A full space load creates empty per-player command lists. The save
    // contains the old display bit but no live selection decal. Leaving it
    // set makes the first real click skip Create_Object_Ground_Displays_ABU.
    const bool freshSpace = !inspectOnly && !compact && registry->Mode &&
        reinterpret_cast<game::GameModeClass*>(registry->Mode)->Get_Sub_Mode_Type() == game::SubGameModeType::Space;
    Player_Selection_ACN selection;
    Initialize_Player_Selection(&selection);
    Create_Default_Players_AAP(&selection, 1);
    std::int32_t alternatePlayer = -1;
    Player_Type_ACN* requestedType = nullptr;
    Player_Type_ACN* alternateType = nullptr;
    if (player != -1) {
        alternatePlayer = leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>());
        requestedType = static_cast<Player_ACN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), player))->Type;
        alternateType = static_cast<Player_ACN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), alternatePlayer))->Type;
    }
    const bool fullPrimary = freshSpace && player == -1 && registry->Mode->Primary == registry;
    engine::saves::Space_Trees spatial;
    game_stl::Vector<Deferred_Object_ACN> deferred{nullptr, nullptr, nullptr};
    std::uint8_t success = 1;
    while (reader->Open_Chunk()) {
        GameObjectClass* object = nullptr;
        std::uint64_t identity = 0;
        std::uint64_t signalIdentity = 0;
        const auto block = reader->Cur_Chunk_Id();
        if (block == 0xb) {
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 0xc) Load_Record52_MZ(registry, reader);
                else success = 0;
                reader->Close_Chunk();
            }
        } else if (block == engine::saves::Space_Visibility::Tag) {
            auto* load=engine::saves::Visibility_Load::Current;
            if (fullPrimary && load) {
                load->Mode=registry->Mode;
                if (!load->Snapshot.Read(*reader)) success=0;
            }
        } else if (block == engine::saves::Space_Trees::Tag) {
            if (fullPrimary && !spatial.Read(*reader)) success = 0;
        } else if (block == 0x460) {
            Load_Object_Persistence_TP(registry, reader);
        } else if (block == 0x44c) {
            engine::saves::Saved_Space_Target target;
            while (reader->Open_Chunk()) {
                const auto tag = reader->Cur_Chunk_Id();
                void* pack = nullptr;
                switch (tag) {
                case 0x44d: case 0x459: {
                    void* memory = game_stl::Game_New(0x8a0);
                    object = memory ? static_cast<GameObjectClass*>(Construct_Game_Object_QK(memory, registry)) : nullptr;
                    const auto loaded = tag == 0x459 ? Load_Object_State_ACN(object, reader, compact, freshSpace) : Load_Object_Core_ZY(object, reader, compact, 1);
                    if (!static_cast<std::uint8_t>(loaded)) {
                        if (tag == 0x459) object->AddRef();
                        if (object) {
                            // GameObjectClass RefCountClass secondary vtable slot 2, deleting destructor.
                            // Signature from call site 1402b0ed8: RCX object+8, EDX flags=1.
                            auto* reference = static_cast<RefCountClass*>(object);
                            using Delete = void* (*)(void*, std::uint32_t);
                            (*reinterpret_cast<Delete**>(reference))[2](reference, 1);
                        }
                        object = nullptr;
                    } else if (tag == 0x459) {
                        if (static_cast<std::int8_t>(object->Unknown39C) > maximumCategory && compact) {
                            Discard_Loaded_Object_ACN(registry, object);
                            object = nullptr;
                        } else {
                            auto* type = static_cast<Registry_Object_Type_ACN*>(object->Type);
                            bool discard = false;
                            if (player != -1 && type->Filter_By_Player) {
                                if (reimpl::original<bool (*)(void*)>(0x14028af30)(engine::modes::Manager_Field<void,0x0>())) {
                                    auto* owner = static_cast<Player_ACN*>(collision::Find_Owner_By_Index(&selection, object->OwnerIndex));
                                    if (!owner) discard = true;
                                    else {
                                        auto* ownerType = owner->Type;
                                        type = static_cast<Registry_Object_Type_ACN*>(object->Type);
                                        if (ownerType != requestedType && !(type->Allow_Alternate && ownerType == alternateType) &&
                                            ownerType->Filtered && !type->Ignore_Filter &&
                                            !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), 0x11, -1)) {
                                            discard = *engine::modes::Manager_Field<std::int32_t,0x1f8>() == -1 || ownerType != alternateType;
                                        }
                                    }
                                } else if (object->OwnerIndex != player &&
                                           !(static_cast<Registry_Object_Type_ACN*>(object->Type)->Allow_Alternate && object->OwnerIndex == alternatePlayer)) {
                                    auto* owner = static_cast<Player_ACN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex));
                                    auto* ownerType = owner ? owner->Type : nullptr;
                                    type = static_cast<Registry_Object_Type_ACN*>(object->Type);
                                    if (ownerType->Filtered && !type->Ignore_Filter &&
                                        !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), 0x11, -1)) {
                                        discard = *engine::modes::Manager_Field<std::int32_t,0x1f8>() == -1 || object->OwnerIndex != alternatePlayer;
                                    }
                                }
                            }
                            type = static_cast<Registry_Object_Type_ACN*>(object->Type);
                            if (discard) {
                                Discard_Loaded_Object_ACN(registry, object);
                                object = nullptr;
                            } else if (!*engine::modes::Manager_Field<std::uint8_t,0xb0>() && static_cast<std::int32_t>(type->Composite_Types.size()) > 0) {
                                auto* replacementType = reimpl::original<Registry_Object_Type_ACN* (*)(void*)>(0x140378d40)(type);
                                if (replacementType) {
                                    auto owner = object->OwnerIndex;
                                    const auto count = static_cast<std::int32_t>(replacementType->Player_Types.size());
                                    for (std::int64_t i = 0; i < count; ++i) {
                                        auto* matching = leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(), replacementType->Player_Types.First[i]);
                                        if (matching) { owner = reinterpret_cast<Player_ACN*>(matching)->Id; break; }
                                    }
                                    if (owner != -1) {
                                        Deferred_Object_ACN record;
                                        record.Type = replacementType;
                                        record.Owner = owner;
                                        std::memcpy(record.Position, &object->PositionX, 12);
                                        std::memcpy(record.Orientation, &object->Unknown84, 12);
                                        if (deferred.Last == deferred.End) Insert_Record40_TE(&deferred, deferred.Last, &record);
                                        else {
                                            deferred.Last->Type = record.Type;
                                            deferred.Last->Owner = record.Owner;
                                            std::memcpy(deferred.Last->Position, record.Position, 12);
                                            std::memcpy(deferred.Last->Orientation, record.Orientation, 12);
                                            ++deferred.Last;
                                        }
                                    }
                                }
                                Discard_Loaded_Object_ACN(registry, object);
                                object = nullptr;
                            }
                        }
                    }
                    break;
                }
                case 0x454:
                    while (reader->Open_Micro_Chunk()) {
                        switch (reader->Cur_Micro_Chunk_Id()) {
                        case 0: reader->Read(&identity, 8, nullptr); break;
                        case 1: reader->Read(&signalIdentity, 8, nullptr); break;
                        case engine::saves::Space_Target::Tag:
                            if (freshSpace) target.Read(*reader);
                            break;
                        default: break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    break;
                case 0x45a:
                    if (object && !compact) {
                        if (!object->FlagshipData) {
                            void* memory = game_stl::Game_New(0x38);
                            object->FlagshipData = memory ? ::new (memory) FlagshipDataPackClass : nullptr;
                        }
                        success &= Load_Data_Pack_ACN(object->FlagshipData, reader, 0);
                    }
                    break;
                case 0x46c:
                    if (object && !compact) {
                        if (!object->LightEffectData) {
                            void* memory = game_stl::Game_New(0x40);
                            object->LightEffectData = memory ? ::new (memory) LightEffectDataPackClass : nullptr;
                        }
                        success &= Load_Data_Pack_ACN(object->LightEffectData, reader, 0);
                    }
                    break;
                case 0x46e: if (object) pack = object->MarkerData; break;
                case 0x476: if (object) pack = object->TacticalBuildObjectsData; break;
                case 0x47a: if (object) pack = object->TeamData; break;
                case 0x482: if (object) pack = object->HintData; break;
                default:
                    if (!compact && object) {
                        switch (tag) {
                        case 0x44e: pack = object->LocomotorData; break;
                        case 0x44f: pack = object->SelectionData; break;
                        case 0x450: pack = object->PlanetaryData; break;
                        case 0x451: pack = object->FleetData; break;
                        case 0x452: pack = object->TransportData; break;
                        case 0x453: pack = object->ProductionData; break;
                        case 0x455: pack = object->IdleData; break;
                        case 0x456: pack = object->SquadLeaderData; break;
                        case 0x457: pack = object->ProjectileData; break;
                        case 0x458: pack = object->TacticalCombatantData; break;
                        case 0x45b: pack = object->SpecialAbilityData; break;
                        case 0x45c: pack = object->AIData; break;
                        case 0x45e: pack = object->SpawnSquadronData; break;
                        case 0x45f: pack = object->AmbientSFXData; break;
                        case 0x46d:
                            // A fleet slot is event data, created lazily by the organiser.
                            // Fresh objects can have a saved slot without a GUI pack yet.
                            pack = gameobject::Create_Set_GUI_Index_Event_Data(object);
                            if (!pack) success = 0;
                            break;
                        case 0x46f: pack = object->BombData; break;
                        case 0x470: pack = object->CashPointData; break;
                        case 0x471: pack = object->DamageTrackingData; break;
                        case 0x472: pack = object->DebrisData; break;
                        case 0x473: pack = object->DemolitionData; break;
                        case 0x474: pack = object->SpawnIndigenousUnitsData; break;
                        case 0x475: pack = object->SpecialWeaponData; break;
                        case 0x477: pack = object->TacticalSellData; break;
                        case 0x478: pack = object->TacticalSuperWeaponData; break;
                        case 0x479: pack = object->TacticalUnderConstructionData; break;
                        case 0x47b: pack = object->TelekinesisData; break;
                        case 0x47c: pack = object->VehicleThiefData; break;
                        case 0x47d: pack = object->DeathData; break;
                        case 0x47e: pack = object->CapturePointData; break;
                        case 0x47f: pack = object->AffectedByShieldData; break;
                        case 0x483: pack = object->BaseShieldData; break;
                        case 0x484: pack = object->LandObstacleData; break;
                        case 0x485: pack = object->BarrageAreaData; break;
                        case 0x486: pack = object->AbilityCountdownData; break;
                        case 0x487: pack = object->DeployTroopersData; break;
                        case 0x488: pack = object->InvulnerableData; break;
                        case 0x489: pack = object->LureData; break;
                        case 0x48a: pack = object->RadarMapData; break;
                        case 0x48b: pack = object->EarthquakeData; break;
                        case 0x48c: pack = object->GarrisonData; break;
                        case 0x48d: pack = object->InfectionData; break;
                        case 0x48e: pack = object->ProximityMineData; break;
                        case 0x48f: pack = object->BuzzDroidsData; break;
                        case 0x490: pack = object->CorruptSystemsData; break;
                        case 0x495: pack = object->DynamicTransformData; break;
                        default: reader->Cur_Chunk_Id(); break;
                        }
                    } else {
                        // The default repeats Cur_Chunk_Id even when no object is present.
                        const bool known = (tag >= 0x44e && tag <= 0x458) || tag == 0x45b || tag == 0x45c || tag == 0x45e || tag == 0x45f ||
                            (tag >= 0x46d && tag <= 0x47f) || (tag >= 0x483 && tag <= 0x490) || tag == 0x495;
                        if (!known) reader->Cur_Chunk_Id();
                    }
                    break;
                }
                if (pack) success &= Load_Data_Pack_ACN(pack, reader, (tag == 0x46e || tag == 0x476 || tag == 0x47a || tag == 0x482) ? compact : 0);
                reader->Close_Chunk();
            }
            if (object && !inspectOnly) {
                if (freshSpace && success) target.Restore(object->Unknown50, object->TacticalCombatantData);
                if (freshSpace && object->SelectionData) object->SelectionData->Flag08 = false;
                // Field 20 in the combat pack is the next muzzle, not a
                // resource handle. Reattach rebuilds the model's bone array
                // and resets this index. Retain only a valid rebuilt slot.
                auto* combat = freshSpace && success
                    ? reinterpret_cast<std::uint8_t*>(object->TacticalCombatantData) : nullptr;
                std::int32_t nextMuzzle = -1;
                if (combat) std::memcpy(&nextMuzzle, combat + 0xf0, sizeof nextMuzzle);
                Post_Load_Object_ZG(object, compact);
                if (combat && nextMuzzle > 0 &&
                    combat == reinterpret_cast<std::uint8_t*>(object->TacticalCombatantData) &&
                    nextMuzzle < static_cast<std::int8_t>(combat[0xa0]))
                    std::memcpy(combat + 0xf0, &nextMuzzle, sizeof nextMuzzle);
            }
        }
        reader->Close_Chunk();
        if (inspectOnly && object) {
            // Signature from call site 1402b18db: RCX object is the sole defined argument; result unused.
            if (callback) callback(object);
            Discard_Loaded_Object_ACN(registry, object);
            continue;
        }
        if (!success) break;
        if (object) {
            bool restored = false;
            if (static_cast<Registry_Object_Type_ACN*>(object->Type)->Use_Secondary && compact &&
                !*engine::modes::Manager_Field<std::uint8_t,0xb0>() && registry->Mode) {
                void* secondary = registry->Mode->Secondary;
                GameMode_Reserve_Object_Id(engine::modes::Manager_Field<void,0x0>(), object->Unknown50);
                Restore_Object_Lists_QN(secondary, object);
                restored = true;
            }
            if (identity && !gameobject::Sync_Inspection()) foundation::register_saved_identity(identity, reinterpret_cast<std::uint64_t>(object));
            if (signalIdentity && !gameobject::Sync_Inspection()) foundation::register_saved_identity(signalIdentity, reinterpret_cast<std::uint64_t>(static_cast<SignalGeneratorClass*>(object)));
            if (!restored) Restore_Object_Lists_QN(registry, object);
        }
    }
    for (std::uint64_t i = 0; i < deferred.size(); ++i) {
        auto* record = deferred.First + i;
        void* mode = (*engine::modes::Manager_Field<Mode_Registries_ACN*,0x38>())->Primary;
        Create_Object_ZI(mode, record->Type, record->Owner, record->Position, record->Orientation, 1, 0);
        *engine::tutorial::Field<void*>(0x220) = record->Type;
    }
    // 1402ab060 ignores the source caller's EDX=compact.
    Rebuild_Composite_Objects_AAG(registry);
    if (freshSpace && success && registry->Mode->Primary == registry)
        engine::application::space_trace::Observe_Player_Trees(registry->Mode, "attached");
    if (fullPrimary && success && spatial.Present()) {
        const bool restored = spatial.Restore(registry);
        std::fprintf(stderr, "Fork space trees: layout=%s\n", restored ? "restored" : "fallback");
    }
    if (!inspectOnly) {
        auto* refresh = reinterpret_cast<void*>(&leaf::Update_Object_Target_Effects_Thunk_AAL);
        foundation::enqueue_completion_callback(refresh, registry);
        // The compact base map can queue a refresh of this same registry
        // before the full space load clears and repopulates it. Running both
        // callbacks on the replacement objects consumes targeting field 19
        // twice and reapplies hardpoint health scaling. Keep the save's own
        // callback in order. Only retire the superseded base-map refresh.
        if (freshSpace && success && !foundation::reference_fixup_mode()) {
            const auto& map = foundation::completion_callbacks(true);
            unsigned retired = 0;
            for (auto* entry = map.First; entry != map.Last; ++entry) {
                if (entry->Function == refresh && entry->Context == registry) {
                    *entry = {};
                    ++retired;
                }
            }
            std::fprintf(stderr, "Fork space registry: superseded_map_refreshes=%u\n", retired);
        }
    }
    if (deferred.First) game_stl::Free_Storage(&deferred);
    engine::players::Destroy_Borrowed_Player_Vector(&selection.Players);
    if (selection.Selected.First) {
        auto* end = selection.Selected.Last;
        for (auto* item = selection.Selected.First; item != end; ++item) {
            auto* owner = *item;
            if (owner) {
                // Signature from call site 1402b1940: RCX player+0x18; release slot 1; result unused.
                reinterpret_cast<void (*)(void*)>(owner->Reference_Vtable[1])(&owner->Reference_Vtable);
            }
        }
        game_stl::Free_Storage(&selection.Selected);
    }
    return success;
}
REIMPL_REPLACE(0x1402b0a20, leaf::Load_Object_Registry_ACN);
}

namespace {
struct Sync_Registry_ACN {
    std::uint8_t Pad00[0x608];
    char* Output;
    std::int32_t Remaining;
    std::int32_t Written;
};
static_assert(offsetof(Sync_Registry_ACN, Output) == 0x608);
static_assert(offsetof(Sync_Registry_ACN, Remaining) == 0x610);
static_assert(offsetof(Sync_Registry_ACN, Written) == 0x614);
struct Player_Name_ACN { std::uint8_t Pad00[0x28]; game_stl::WString Name; };
static_assert(offsetof(Player_Name_ACN, Name) == 0x28);
struct Sync_Frame_ACN { std::uint32_t Frame; std::uint32_t Other[2]; };
static_assert(sizeof(Sync_Frame_ACN) == 0xc);
static_assert(offsetof(Sync_Frame_ACN, Frame) == 0);
struct Sync_Stream_ACN { std::uint8_t Storage[0xa0]; };
static_assert(sizeof(Sync_Stream_ACN) == 0xa0);
struct Sync_History_ACN {
    std::uint32_t Current;
    std::uint8_t Pad04[0x50];
    Sync_Frame_ACN Frames[0x100];
    std::uint8_t Padc54[0x3c];
    Sync_Stream_ACN Streams[0x100];
};
static_assert(offsetof(Sync_History_ACN, Current) == 0);
static_assert(offsetof(Sync_History_ACN, Frames) == 0x54);
static_assert(offsetof(Sync_History_ACN, Streams) == 0xc90);
void Append_Sync_Text_ACN(char* destination, const char* source) {
    while (*destination) ++destination;
    do { *destination++ = *source; } while (*source++);
}
std::uint64_t Sync_Array_Bytes_ACN(std::int32_t count) {
    const auto elements = static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    return elements > std::numeric_limits<std::uint64_t>::max() / 4 ? std::numeric_limits<std::uint64_t>::max() : elements * 4;
}
}

namespace leaf {
// Rule 15: the original returns residual allocator/cleanup RAX only.
void Describe_Sync_State_ACN(void* self, void* file, char* output, std::int32_t capacity) {
    auto* registry = static_cast<Sync_Registry_ACN*>(self);
    registry->Output = output;
    registry->Remaining = capacity;
    registry->Written = 0;
    std::uint32_t seed = 0;
    auto* credits = static_cast<float*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(Sync_Array_Bytes_ACN(*::players::Primary_Field<std::int32_t, 0x28>())));
    auto* technology = static_cast<std::int32_t*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(Sync_Array_Bytes_ACN(*::players::Primary_Field<std::int32_t, 0x28>())));
    void* memory = game_stl::Game_New(0x38);
    auto* reader = memory ? ::new (memory) ChunkReaderClass(static_cast<FileClass*>(file)) : nullptr;
    while (reader->Open_Chunk()) {
        const auto block = reader->Cur_Chunk_Id();
        if (block == 0) {
            float credit;
            std::int32_t tech;
            while (reader->Open_Micro_Chunk()) {
                const auto tag = static_cast<std::int32_t>(reader->Cur_Micro_Chunk_Id());
                const auto count = *::players::Primary_Field<std::int32_t, 0x28>();
                if (tag >= 100 && tag < static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 100u)) {
                    reader->Read(&credit, 4, nullptr);
                    credits[tag - 100] = credit;
                } else if (tag >= 0x84) {
                    if (tag < static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 0x84u)) {
                        reader->Read(&tech, 4, nullptr);
                        technology[tag - 0x84] = tech;
                    }
                } else if (!tag) reader->Read(&seed, 4, nullptr);
                reader->Close_Micro_Chunk();
            }
            char text[0x100];
            Format_Narrow_Unbounded_Flagged_IY(text, "Random Seed: %08X\015\012\015\012", seed);
            Append_Sync_Text_ACN(registry->Output, text);
            for (std::int32_t i = 0; i < *::players::Primary_Field<std::int32_t, 0x28>(); ++i) {
                auto* owner = (*::players::Primary_Field<Player_Name_ACN**, 0x20>())[i];
                Format_Narrow_Unbounded_Flagged_IY(text, "Player %d (%ls)\015\012\011Credits:%f\015\012\011   Tech:%d\015\012", i, owner->Name.c_str(), static_cast<double>(credits[i]), technology[i]);
                Append_Sync_Text_ACN(registry->Output, text);
            }
            Append_Sync_Text_ACN(registry->Output, "\r\n\r\n");
            const auto length = static_cast<std::int32_t>(std::strlen(registry->Output));
            registry->Remaining -= length;
            registry->Output += length;
        } else if (block == 1) {
            Load_Object_Registry_ACN(self, reader, 0, -1, -1, 1, reimpl::original<void (*)(void*)>(0x1402b39d0));
        }
        reader->Close_Chunk();
    }
    if (reader) {
        // ChunkReaderClass deleting destructor slot 0, call site 1402b5109: RCX reader, EDX 1.
        using Delete = void* (*)(void*, std::uint32_t);
        (*reinterpret_cast<Delete**>(reader))[0](reader, 1);
    }
    game_stl::Game_Delete(credits, 0);
    game_stl::Game_Delete(technology, 0);
}
REIMPL_REPLACE(0x1402b4d70, leaf::Describe_Sync_State_ACN);

// Rule 15: no deliberate return value. The original intentionally retains its output allocation.
void Dump_Sync_History_ACN(void* self) {
    auto* history = static_cast<Sync_History_ACN*>(self);
    auto current = history->Current;
    auto* output = static_cast<char*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(static_cast<std::int64_t>(*reimpl::at<std::int32_t>(0x140a16d40)))));
    output[0] = 0;
    char directory[0x110];
    using GetDirectory = DWORD (*)(DWORD, char*);
    const auto length = (*reimpl::at<GetDirectory>(reimpl::Import::KERNEL32_GetCurrentDirectoryA))(0x104, directory);
    if (length - 1u < 0x103u) {
        Append_Sync_Text_ACN(directory, "\\log");
        using MakeDirectory = BOOL (*)(const char*, LPSECURITY_ATTRIBUTES);
        (*reimpl::at<MakeDirectory>(reimpl::Import::KERNEL32_CreateDirectoryA))(directory, nullptr);
    }
    SYSTEMTIME time{};
    (*reimpl::at<void (*)(SYSTEMTIME*)>(reimpl::Import::KERNEL32_GetLocalTime))(&time);
    engine::logging::Set_Random_History(0);
    gameobject::Sync_Inspection() = 1;
    std::int32_t iterations = 0;
    do {
        output[0] = 0;
        const auto index = current & 0xff;
        Describe_Sync_State_ACN((*engine::modes::Manager_Field<Mode_Registries_ACN*,0x38>())->Primary, &history->Streams[index], output, *reimpl::at<std::int32_t>(0x140a16d40));
        const auto bytes = std::strlen(output);
        if (bytes) {
            char name[0x110];
            Format_Narrow_Unbounded_Flagged_IY(name, "log\\Sync_p%d_frame%d.txt", Current_Pointer_Field_4C(::players::Primary_Field<void>()), history->Frames[index].Frame);
            FileClass file(name);
            file.FileClass::Open(FILE_ACCESS_WRITE, false);
            file.FileClass::Write(output, static_cast<std::uint32_t>(bytes));
            file.FileClass::Close();
        }
        --current;
        if (static_cast<std::int32_t>(current) < 0) break;
        ++iterations;
    } while (iterations < 0x80);
    gameobject::Sync_Inspection() = 0;
}
REIMPL_REPLACE(0x14027c9c0, leaf::Dump_Sync_History_ACN);
}

namespace {
struct Vector3_ACN { float X, Y, Z; };
static_assert(offsetof(Vector3_ACN, X) == 0);
static_assert(offsetof(Vector3_ACN, Y) == 4);
static_assert(offsetof(Vector3_ACN, Z) == 8);
static_assert(sizeof(Vector3_ACN) == 0xc);
struct Dynamic_References_ACN {
    void* Vtable;
    void** Items;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(offsetof(Dynamic_References_ACN, Items) == 8);
static_assert(offsetof(Dynamic_References_ACN, Count) == 0x10);
static_assert(offsetof(Dynamic_References_ACN, Capacity) == 0x14);
static_assert(sizeof(Dynamic_References_ACN) == 0x18);
struct Nested_References_ACN {
    void* Vtable;
    Dynamic_References_ACN* Items;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(offsetof(Nested_References_ACN, Items) == 8);
static_assert(offsetof(Nested_References_ACN, Count) == 0x10);
static_assert(offsetof(Nested_References_ACN, Capacity) == 0x14);
static_assert(sizeof(Nested_References_ACN) == 0x18);
struct Setup_Manager_ACN {
    std::uint8_t Pad00[0x10];
    void** Reference_Vtable;
};
static_assert(offsetof(Setup_Manager_ACN, Reference_Vtable) == 0x10);
// GameModeClass (RTTI at vtable 0x1408651c8), slot 13 save-state loader.
struct Game_Mode_ACN {
    void** Vtable;
    std::uint8_t Pad08[4];
    std::int32_t Kind;
    std::uint32_t State;
    std::uint8_t Pad14[4];
    void* Primary;
    void* Secondary;
    void* Victory;
    void* Retreat;
    void* Bombers;
    void* Reinforcements;
    void* Scene2d;
    game_stl::String Map_Name;
    std::uint8_t Pad70[0x20];
    void* Camera;
    std::uint8_t Flag98;
    std::uint8_t Flag99;
    std::uint8_t Pad9a[2];
    std::uint32_t Random_State;
    std::uint8_t Story[0x118];
    DynamicVectorClass<std::int32_t> Player_Ids;
    std::uint8_t Pad1d0[8];
    Nested_References_ACN Groups;
    Setup_Manager_ACN* Setup;
    std::uint32_t Value1f8;
    std::uint8_t Pad1fc[0x34];
    float Scaled_Time;
    float Time_Scale;
    std::uint8_t Identity_Map[0x40];
    std::uint8_t Flag278;
    std::uint8_t Pad279[7];
    DynamicVectorClass<Vector3_ACN> Positions;
    void* Special;
    void* Active_Mode_Tree;
    void* Loaded_Type;
    std::uint8_t Pad2b0[0xc];
    std::uint32_t Values2bc[4];
    std::uint8_t Pad2cc[3];
    std::uint8_t Flag2cf;
    std::uint8_t Flag2d0;
    std::uint8_t Flag2d1;
    std::uint8_t Pad2d2[2];
    std::uint32_t Value2d4;
    std::uint8_t Pad2d8[0x28];
    game_stl::String Text300;
};
static_assert(offsetof(Game_Mode_ACN, Vtable) == 0);
static_assert(offsetof(Game_Mode_ACN, Kind) == 0xc);
static_assert(offsetof(Game_Mode_ACN, State) == 0x10);
static_assert(offsetof(Game_Mode_ACN, Primary) == 0x18);
static_assert(offsetof(Game_Mode_ACN, Secondary) == 0x20);
static_assert(offsetof(Game_Mode_ACN, Victory) == 0x28);
static_assert(offsetof(Game_Mode_ACN, Retreat) == 0x30);
static_assert(offsetof(Game_Mode_ACN, Bombers) == 0x38);
static_assert(offsetof(Game_Mode_ACN, Reinforcements) == 0x40);
static_assert(offsetof(Game_Mode_ACN, Scene2d) == 0x48);
static_assert(offsetof(Game_Mode_ACN, Map_Name) == 0x50);
static_assert(offsetof(Game_Mode_ACN, Camera) == 0x90);
static_assert(offsetof(Game_Mode_ACN, Flag98) == 0x98);
static_assert(offsetof(Game_Mode_ACN, Flag99) == 0x99);
static_assert(offsetof(Game_Mode_ACN, Random_State) == 0x9c);
static_assert(offsetof(Game_Mode_ACN, Story) == 0xa0);
static_assert(offsetof(Game_Mode_ACN, Player_Ids) == 0x1b8);
static_assert(offsetof(Game_Mode_ACN, Groups) == 0x1d8);
static_assert(offsetof(Game_Mode_ACN, Setup) == 0x1f0);
static_assert(offsetof(Game_Mode_ACN, Value1f8) == 0x1f8);
static_assert(offsetof(Game_Mode_ACN, Scaled_Time) == 0x230);
static_assert(offsetof(Game_Mode_ACN, Time_Scale) == 0x234);
static_assert(offsetof(Game_Mode_ACN, Identity_Map) == 0x238);
static_assert(offsetof(Game_Mode_ACN, Flag278) == 0x278);
static_assert(offsetof(Game_Mode_ACN, Positions) == 0x280);
static_assert(offsetof(Game_Mode_ACN, Special) == 0x298);
static_assert(offsetof(Game_Mode_ACN, Active_Mode_Tree) == 0x2a0);
static_assert(offsetof(Game_Mode_ACN, Loaded_Type) == 0x2a8);
static_assert(offsetof(Game_Mode_ACN, Values2bc) == 0x2bc);
static_assert(offsetof(Game_Mode_ACN, Flag2cf) == 0x2cf);
static_assert(offsetof(Game_Mode_ACN, Flag2d0) == 0x2d0);
static_assert(offsetof(Game_Mode_ACN, Flag2d1) == 0x2d1);
static_assert(offsetof(Game_Mode_ACN, Value2d4) == 0x2d4);
static_assert(offsetof(Game_Mode_ACN, Text300) == 0x300);
struct Quit_Handler_ACN { std::uint8_t Pad00[0x19]; std::uint8_t Loading; };
static_assert(offsetof(Quit_Handler_ACN, Loading) == 0x19);
struct Global_Players_ACN {
    Player_Selection_ACN Selection;
};
static_assert(offsetof(Global_Players_ACN, Selection) == 0);
static_assert(offsetof(Global_Players_ACN, Selection) + offsetof(Player_Selection_ACN, Current) == 0x30);
static_assert(sizeof(Global_Players_ACN) == 0x38);
struct Array_Cookie_ACN { std::uint64_t Count; };
static_assert(sizeof(Array_Cookie_ACN) == 8);
struct Byte_Map_Node_ACN { std::uint8_t Pad00[0x14]; std::uint8_t Value; };
static_assert(offsetof(Byte_Map_Node_ACN, Value) == 0x14);
struct Byte_Map_Result_ACN { Byte_Map_Node_ACN* Node; std::uintptr_t Other; };
static_assert(sizeof(Byte_Map_Result_ACN) == 0x10);
static_assert(offsetof(Byte_Map_Result_ACN, Node) == 0);

std::int32_t Capacity_ACN(std::uint32_t bits) {
    return static_cast<std::int32_t>(bits << 1) >> 1;
}
void* Allocate_Object_ACN(std::uint64_t bytes, void* (*construct)(void*)) {
    void* memory = game_stl::Game_New(bytes);
    return memory ? construct(memory) : nullptr;
}
void Reference_ACN(void* object, std::size_t slot) {
    // IRootClass AddRef/Release slots 0/1; signatures also fixed by the call sites below.
    using Reference = std::uint32_t (*)(void*);
    (*static_cast<Reference**>(object))[slot](object);
}
void Setup_Reference_ACN(Setup_Manager_ACN* manager, std::size_t slot) {
    // Signature from 140360647/140360661: RCX is manager+0x10, result unused.
    reinterpret_cast<void (*)(void*)>(manager->Reference_Vtable[slot])(&manager->Reference_Vtable);
}
void Release_Player_ACN(Player_ACN* player, std::size_t slot) {
    // Signature from 140360116/1403602f0: RCX is player+0x18, result unused.
    reinterpret_cast<void (*)(void*)>(player->Reference_Vtable[slot])(&player->Reference_Vtable);
}

void Resize_Mode_Groups_ACN(Nested_References_ACN* groups,std::int32_t count){
    engine::modes::Reset_Mode_Groups_For_Load(groups,count);
}

void Reload_Mode_Players_ACN(Game_Mode_ACN* mode, std::uint8_t success) {
    auto* quit = static_cast<Quit_Handler_ACN*>(statics::Quit_Handler_Singleton());
    quit->Loading = 1;
    auto* globals = ::players::Primary_Field<Global_Players_ACN>();
    auto* begin = globals->Selection.Selected.First;
    auto* end = globals->Selection.Selected.Last;
    game_stl::Vector<Player_ACN*> saved{nullptr, nullptr, nullptr};
    Player_ACN** copiedEnd;
    if (begin == end) copiedEnd = saved.Last;
    else {
        reimpl::original<void (*)(void*, std::uint64_t)>(0x140365c00)(&saved, static_cast<std::uint64_t>(end - begin));
        copiedEnd = saved.First;
        do {
            auto* player = *begin;
            *copiedEnd = player;
            if (player) Release_Player_ACN(player, 0);
            ++copiedEnd;
            ++begin;
        } while (begin != end);
    }
    auto capacityBits = globals->Selection.Players.Capacity;
    const auto capacity = Capacity_ACN(capacityBits);
    Player_ACN** players = nullptr;
    std::int32_t count = 0;
    if (capacity) {
        const auto bytes = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)) * 8;
        if (capacityBits & 0x80000000u) {
            HANDLE heap = (*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            players = static_cast<Player_ACN**>((*reimpl::at<void* (*)(HANDLE, DWORD, SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap, 0, bytes));
        } else {
            const auto allocation = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)) > std::numeric_limits<std::uint64_t>::max() / 8 ? std::numeric_limits<std::uint64_t>::max() : bytes;
            players = static_cast<Player_ACN**>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(allocation));
        }
        capacityBits = (capacityBits & 0x80000000u) | (static_cast<std::uint32_t>(capacity) & 0x7fffffffu);
        count = globals->Selection.Players.Count;
        for (std::int32_t i = 0; i < globals->Selection.Players.Count; ++i) {
            players[i] = globals->Selection.Players.Items[i];
            count = globals->Selection.Players.Count;
        }
    }
    const auto cursor = globals->Selection.Current;
    leaf::Create_Default_Players_AAP(globals, 0);
    // GameModeClass slot 18 (140360970), RCX mode only; return ignored.
    reinterpret_cast<void (*)(void*)>(mode->Vtable[18])(mode);
    leaf::Reset_Players_And_Colors_AAP(globals, 0);
    // The original also defines R9B=success. 140291420 does not read it.
    (void)success;
    leaf::Assign_References18_SH(globals, reinterpret_cast<void**>(saved.First), reinterpret_cast<void**>(copiedEnd));
    foundation::free_dynamic_vector_storage(&globals->Selection.Players);
    globals->Selection.Players.Capacity = capacityBits;
    const auto restoredCapacity = Capacity_ACN(capacityBits);
    if (restoredCapacity) {
        leaf::Resize_Pointer_Vector_BV(&globals->Selection.Players, static_cast<std::uint32_t>(restoredCapacity), 0, 1);
        for (std::int32_t i = 0; i < count; ++i) globals->Selection.Players.Items[i] = players[i];
        globals->Selection.Players.Count = count;
    }
    globals->Selection.Current = cursor;
    static_cast<Quit_Handler_ACN*>(statics::Quit_Handler_Singleton())->Loading = 0;
    if (players) {
        if (capacityBits & 0x80000000u) {
            HANDLE heap = (*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL (*)(HANDLE, DWORD, void*)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, players);
        } else game_stl::Game_Delete(players, 0);
    }
    if (saved.First) {
        for (auto** item = saved.First; item != copiedEnd; ++item) if (*item) Release_Player_ACN(*item, 1);
        game_stl::Free_Storage(&saved);
    }
}
}

namespace leaf {
std::uint32_t Load_Game_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player) {
    auto* mode = static_cast<Game_Mode_ACN*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    Resize_Vector3_Vector_CE(&mode->Positions, ::players::kPlayerCapacity, true, true);
    if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) == 1 && !mode->Special) {
        mode->Special = engine::modes::Create_Score_List();
    }
    std::uint32_t groupCount = 0;
    const auto category = maximumCategory >= 0 ? maximumCategory : 5;
    void* loadedType = nullptr;
    std::uint64_t groupIndex = 0;
    while (reader->Open_Chunk()) {
        const auto block = reader->Cur_Chunk_Id();
        switch (block) {
        case 0:
            if (!compact) {
                bool reloadPlayers = false;
                std::uint64_t positionIndex = 0;
                while (reader->Open_Micro_Chunk()) {
                    const auto tag = reader->Cur_Micro_Chunk_Id();
                    void* dword = nullptr;
                    void* byte = nullptr;
                    switch (tag) {
                    case 0: dword = &mode->Kind; break;
                    case 3: byte = &mode->Flag98; break;
                    case 4: byte = &mode->Flag99; break;
                    case 5: dword = &mode->State; break;
                    case 6: {
                        success &= static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&mode->Map_Name), nullptr));
                        void* camera = Allocate_Object_ACN(0x48, Construct_Camera_BT);
                        void* argument = mode->Camera;
                        if (argument != camera) {
                            if (argument) Reference_ACN(argument, 1);
                            mode->Camera = camera;
                            argument = camera;
                            if (camera) { Reference_ACN(camera, 0); argument = mode->Camera; }
                        }
                        // GameModeClass slot 24 (140364ea0; overrides 1403bb6a0,
                        // 1404b32e0, 1404d9710): RCX mode, RDX camera; return unused.
                        reinterpret_cast<void (*)(void*, void*)>(mode->Vtable[24])(mode, argument);
                        if (mode->Scene2d) {
                            // Signature from call site 14035fb24: RCX scene, EDX flags=1, deleting destructor slot 0.
                            using Delete = void* (*)(void*, std::uint32_t);
                            (*reinterpret_cast<Delete**>(mode->Scene2d))[0](mode->Scene2d, 1);
                        }
                        mode->Scene2d = Allocate_Object_ACN(0xa8, Scene2dClass_Construct_RO);
                        mode->Primary = Allocate_Object_ACN(0x640, Construct_Game_Object_Manager_LR);
                        Initialize_Spatial_Arrays_XS(mode->Primary, ::players::kPlayerCapacity, mode, 1);
                        mode->Secondary = Allocate_Object_ACN(0x640, Construct_Game_Object_Manager_LR);
                        Initialize_Spatial_Arrays_XS(mode->Secondary, ::players::kPlayerCapacity, mode, 0);
                        reloadPlayers = true;
                        break;
                    }
                    case 7: dword = &mode->Value1f8; break;
                    case 8:
                        success &= static_cast<std::uint8_t>(reader->Read(&mode->Time_Scale, sizeof(float), nullptr));
                        break;
                    case 9: byte = &mode->Flag278; break;
                    case 10: byte = &mode->Flag2d0; break;
                    case 11: byte = &mode->Flag2cf; break;
                    case 12: dword = &mode->Value2d4; break;
                    case 13: {
                        std::int32_t id = -1;
                        success &= static_cast<std::uint8_t>(reader->Read(&id, 4, nullptr));
                        loadedType = id ? Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), static_cast<std::uint32_t>(id)) : nullptr;
                        break;
                    }
                    case 14: byte = &mode->Flag2d1; break;
                    case 17: case 18: case 19: case 20: dword = &mode->Values2bc[tag - 17]; break;
                    case 21: dword = &groupCount; break;
                    case 22: reader->Read_String(reinterpret_cast<std::string*>(&mode->Text300), nullptr); break;
                    case 23: {
                        std::int32_t id = -1;
                        success &= static_cast<std::uint8_t>(reader->Read(&id, 4, nullptr));
                        if (id != -1) {
                            const auto capacity = mode->Player_Ids.VectorMax;
                            if (mode->Player_Ids.ActiveCount >= capacity) {
                                auto growth = capacity / 10;
                                if (growth < 10) growth = 10;
                                foundation::set_dword_vector_capacity(&mode->Player_Ids, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
                            }
                            mode->Player_Ids.Vector[mode->Player_Ids.ActiveCount] = id;
                            ++mode->Player_Ids.ActiveCount;
                        }
                        break;
                    }
                    case 24: {
                        Vector3_ACN value{0, 0, 0};
                        success &= static_cast<std::uint8_t>(reader->Read(&value, 12, nullptr));
                        mode->Positions.Vector[positionIndex++] = value;
                        break;
                    }
                    default: break;
                    }
                    if (dword) reader->Read(dword, 4, nullptr);
                    else if (byte) reader->Read(byte, 1, nullptr);
                    reader->Close_Micro_Chunk();
                }
                Resize_Mode_Groups_ACN(&mode->Groups, static_cast<std::int32_t>(groupCount));
                if (reloadPlayers && mode->Map_Name.Size) Reload_Mode_Players_ACN(mode, success);
            } else if (!foundation::load_flag()) mode->State = 0;
            break;
        case 1: success &= static_cast<std::uint8_t>(Load_Object_Registry_ACN(mode->Primary, reader, compact, category, player, 0, nullptr)); break;
        case 2:
            if (!compact) {
                mode->Victory = engine::modes::Replace_Victory_State(mode->Victory,mode,0);
                success &= static_cast<std::uint8_t>(Load_Animation_State_TX(mode->Victory, reader));
            }
            break;
        case 3: if (!compact) success &= static_cast<std::uint8_t>(reimpl::original<std::uint32_t (*)(void*, void*)>(0x140490490)(&mode->Random_State, reader)); break;
        case 4: if (!compact) success &= Load_Story_Manager_AAU(mode->Story, reader); break;
        case 5:
            if (!compact) success &= static_cast<std::uint8_t>(Load_Formation_List_VA(reinterpret_cast<game::GameModeClass*>(mode)->Get_Movement_Coordinator_System(), reader));
            break;
        case 6:
            if (!compact) {
                auto* interface = reinterpret_cast<game::GameModeClass*>(mode);
                success &= static_cast<std::uint8_t>(Load_Collision_System_UF(interface->VTable->Unknown_Slot_70(interface), reader));
            }
            break;
        case 7:
            if (!compact) {
                // GameModeClass slot 71, implementations 1403b8080/1403b8070/14017d070: pointer(RCX).
                void* owner = reinterpret_cast<void* (*)(void*)>(mode->Vtable[71])(mode);
                success &= static_cast<std::uint8_t>(Load_Waypoint_Collections_WG(owner, reader));
            }
            break;
        case 8:
            // Signature from call site 1403603b9: RCX mode, RDX reader, R8B compact,
            // R9D category. GameModeClass slot 17, implementations 1403b9ed0/1404d8750/14017dc70.
            success &= reinterpret_cast<std::uint8_t (*)(void*, void*, std::uint8_t, std::int32_t)>(mode->Vtable[17])(mode, reader, compact, category);
            break;
        case 9: case 10:
            if (!compact) {
                struct Retreat_Load {void* Reader;std::uint8_t Success;};Retreat_Load load{reader,0};
                mode->Retreat=engine::modes::Replace_Retreat(mode->Retreat,block==9?engine::modes::Retreat_Kind::Space:engine::modes::Retreat_Kind::Land,
                    +[](void* fresh,void* context){auto& load=*static_cast<Retreat_Load*>(context);load.Success=static_cast<std::uint8_t>(Load_Saved_State_NU(fresh,load.Reader));},&load);
                success &= load.Success;
            }
            break;
        case 11:
            if (!compact) {
                mode->Bombers = Allocate_Object_ACN(0x30, reimpl::original<void* (*)(void*)>(0x1404922d0));
                success &= static_cast<std::uint8_t>(Load_Bomber_Manager_PX(mode->Bombers, reader));
            }
            break;
        case 13: if (!compact) success &= static_cast<std::uint8_t>(Load_Global_References_TY(reader)); break;
        case 14: {
            mode->Setup=static_cast<Setup_Manager_ACN*>(engine::modes::Replace_Setup_Phase(mode->Setup,mode));
            auto* argument=mode->Setup;
            success &= static_cast<std::uint8_t>(Load_Owner_Groups_XV(argument, reader));
            break;
        }
        case 15: {
            std::uint8_t loaded = 0;
            if (reinterpret_cast<std::uintptr_t>(mode->Identity_Map) != 0 && input) {
                Clear_Identity_Map_Node18(mode->Identity_Map);
                loaded = 1;
                while (reader->Open_Chunk()) {
                    std::uint32_t key = 0;
                    std::uint8_t value = 0;
                    while (reader->Open_Micro_Chunk()) {
                        const auto tag = reader->Cur_Micro_Chunk_Id();
                        if (tag == 1) reader->Read(&key, 4, nullptr);
                        else if (tag == 2) reader->Read(&value, 1, nullptr);
                        reader->Close_Micro_Chunk();
                    }
                    if (loaded) {
                        Byte_Map_Result_ACN result;
                        auto* inserted = static_cast<Byte_Map_Result_ACN*>(Insert_Signed_Default_Byte_NG(mode->Identity_Map, &result, &key));
                        inserted->Node->Value = value;
                    }
                    loaded &= static_cast<std::uint8_t>(reader->Close_Chunk());
                }
            }
            success &= loaded;
            break;
        }
        case 17:
            if (!mode->Active_Mode_Tree) {
                mode->Active_Mode_Tree = engine::modes::fog::Create();
            }
            // Original sets R8B to compact; 1404eb520 reads RCX/RDX only.
            success &= static_cast<std::uint8_t>(Load_Model_Record_Map_YY(mode->Active_Mode_Tree, reader));
            break;
        case 18:
            if (!compact) {
                // GameModeClass slot 61, implementation 1403b8190 (pointer at +0x330),
                // GalacticModeClass 14017d070 and abstract purecall: RCX receiver only.
                using Get = void* (*)(void*);
                if (reinterpret_cast<Get>(mode->Vtable[61])(mode)) {
                    void* environment = reinterpret_cast<Get>(mode->Vtable[61])(mode);
                    success &= static_cast<std::uint8_t>(Load_Environment_Micros_MZ(environment, reader));
                }
            }
            break;
        case 19: {
            auto* group = &mode->Groups.Items[groupIndex];
            const auto loaded = reimpl::original<bool (*)(ChunkReaderClass*, void*)>(0x14033f6e0)(reader, group);
            if (loaded) {
                for (std::int32_t i = 0; i < group->Count; ++i) {
                    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&group->Items[i]), reinterpret_cast<std::uint64_t>(group->Items[i]), 0, 0);
                }
            }
            success &= static_cast<std::uint8_t>(loaded);
            ++groupIndex;
            break;
        }
        case 20: success &= static_cast<std::uint8_t>(Load_Weather_State_AAE(static_cast<void*>(&engine::graphics::Weather_System()), reader)); break;
        case 21:
            if (!compact) {
                mode->Reinforcements = Allocate_Object_ACN(0x58, reimpl::original<void* (*)(void*)>(0x140527f30));
                success &= static_cast<std::uint8_t>(Load_Record_Owner_OC(mode->Reinforcements, reader));
            }
            break;
        default: break;
        }
        reader->Close_Chunk();
    }
    mode->Loaded_Type = loadedType;
    const auto color = static_cast<std::uint8_t>(mode->Kind == 3);
    Set_Contained_Render_Color_XA(mode->Primary, color);
    Set_Contained_Render_Color_XA(mode->Secondary, color);
    // GameModeClass slot 85 (14035e7f0): RCX mode, DL populate=1; return unused.
    reinterpret_cast<void (*)(void*, std::uint8_t)>(mode->Vtable[85])(mode, 1);
    return success;
}
REIMPL_REPLACE(0x14035f970, leaf::Load_Game_Mode_ACN);
}

namespace {
// GalacticModeClass (vtable 0x1408762c0), slot 13 loader fields.
struct Galactic_Mode_ACN {
    Game_Mode_ACN Base;
    std::uint8_t Pad320[0x20];
    std::uint8_t Flag340;
    std::uint8_t Pad341[7];
    game_stl::String Text348;
    std::uint32_t Values368[3];
};
static_assert(offsetof(Galactic_Mode_ACN, Base) == 0);
static_assert(offsetof(Galactic_Mode_ACN, Flag340) == 0x340);
static_assert(offsetof(Galactic_Mode_ACN, Text348) == 0x348);
static_assert(offsetof(Galactic_Mode_ACN, Values368) == 0x368);

// LandModeClass (vtable 0x1408673a0) and SpaceModeClass (0x1408792f8).
// Their shared scene/camera members and their distinct subsystem slots.
struct Tactical_Mode_ACN {
    Game_Mode_ACN Base;
    void* Simple_Scene;
    void* Scene;
    void* Environment;
    std::uint8_t Pad338[0x48];
    void* Space_Formation;
    void* Land_Formation_Or_Space_Waypoints;
    void* Land_Collision;
    void* Land_Waypoints;
    std::uint8_t Pad3a0[0x20];
    void* Space_Pending;
    std::uint8_t Pad3c8[0x48];
    void* Land_Pending;
};
static_assert(offsetof(Tactical_Mode_ACN, Base) == 0);
static_assert(offsetof(Tactical_Mode_ACN, Simple_Scene) == 0x320);
static_assert(offsetof(Tactical_Mode_ACN, Scene) == 0x328);
static_assert(offsetof(Tactical_Mode_ACN, Environment) == 0x330);
static_assert(offsetof(Tactical_Mode_ACN, Space_Formation) == 0x380);
static_assert(offsetof(Tactical_Mode_ACN, Land_Formation_Or_Space_Waypoints) == 0x388);
static_assert(offsetof(Tactical_Mode_ACN, Land_Collision) == 0x390);
static_assert(offsetof(Tactical_Mode_ACN, Land_Waypoints) == 0x398);
static_assert(offsetof(Tactical_Mode_ACN, Space_Pending) == 0x3c0);
static_assert(offsetof(Tactical_Mode_ACN, Land_Pending) == 0x410);
struct Mode_Progress_ACN { std::uint8_t Pad00[0x200]; void* Callback; };
static_assert(offsetof(Mode_Progress_ACN, Callback) == 0x200);
struct Tactical_Environment_ACN { std::uint8_t Pad00[0x148]; void* Limits; };
static_assert(offsetof(Tactical_Environment_ACN, Limits) == 0x148);

void Assign_Tactical_Reference_ACN(void*& member, void* object) {
    // Signature from call sites 1403b89bc/1403b89d1 and 1404d7e0c/1404d7e21:
    // smart-pointer IRootClass slots 1/0, only RCX defined, result unused.
    if (member != object) {
        if (member) Reference_ACN(member, 1);
        member = object;
        if (object) Reference_ACN(object, 0);
    }
}
void Create_Tactical_Environment_ACN(Tactical_Mode_ACN* mode) {
    mode->Environment=engine::camera::Replace_Tactical_Controller(mode->Environment);
}
void Initialize_Loaded_Camera_ACN(Game_Mode_ACN* mode) {
    // RIP floats checked: 1408054ec=-.25, 1408054d0=.25, 1408181ec=.1875,
    // 1408181f0=-.1875, 140805898=10, 1408007fc=10000, 1407ffaf8=1.
    leaf::Set_Interval_Ratio_And_Refresh(mode->Camera, -0.25f, 0.25f, 0.1875f, -0.1875f, 10.0f, 10000.0f);
    leaf::Set_Transform_Tail(mode->Camera, 0.0f, 1.0f, 1.0f, 0.0f);
}
}

namespace leaf {
std::uint32_t Load_Galactic_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player) {
    auto* mode = static_cast<Galactic_Mode_ACN*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    Initialize_Scene_Layers_UZ(mode);
    while (reader->Open_Chunk()) {
        const auto block = reader->Cur_Chunk_Id();
        if (block == 0) success &= static_cast<std::uint8_t>(Load_Game_Mode_ACN(mode, reader, compact, maximumCategory, player));
        else if (block == 1) {
            while (reader->Open_Micro_Chunk()) {
                const auto tag = reader->Cur_Micro_Chunk_Id();
                switch (tag) {
                case 0: reader->Read(&mode->Flag340, 1, nullptr); break;
                case 1: reader->Read_String(reinterpret_cast<std::string*>(&mode->Text348), nullptr); break;
                case 2: case 3: case 4: reader->Read(&mode->Values368[tag - 2], 4, nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    // Only the base factor is serialized. A campaign beneath a loaded
    // battle can dispatch a retreat before its first normal update, and
    // the fleet retains the speed computed at departure for the whole leg.
    if (success && !compact)
        mode->Base.Scaled_Time = engine::modes::Scaled_Time(mode->Base.Time_Scale);
    // 14086769c checked as -60.0f; stack Vector3 at rsp+0x40 is 12 bytes.
    Vector3_ACN offset{-60.0f, 0.0f, 0.0f};
    Translate_Camera_Local_BT(mode->Base.Camera, &offset.X);
    Initialize_Loaded_Camera_ACN(&mode->Base);
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(), 1);
    Reset_Selection_Display_ZD(engine::ui::Command_Bar_At<void,0x140b27f60>());
    return success;
}
REIMPL_REPLACE(0x1404b23c0, leaf::Load_Galactic_Mode_ACN);

std::uint32_t Load_Land_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player) {
    auto* mode = static_cast<Tactical_Mode_ACN*>(self);
    const auto category = maximumCategory >= 0 ? maximumCategory : 5;
    if (!compact) {
        Assign_Tactical_Reference_ACN(mode->Scene, Allocate_Object_ACN(0x140, Construct_Rts_Scene_US));
        if (mode->Base.Camera) {
            // Signature from 1403b89e2: IRootClass slot 1, RCX camera only.
            Reference_ACN(mode->Base.Camera, 1);
            mode->Base.Camera = nullptr;
        }
        Create_Tactical_Environment_ACN(mode);
        mode->Land_Formation_Or_Space_Waypoints=engine::modes::Replace_Movement_System(mode->Land_Formation_Or_Space_Waypoints,1);
        mode->Land_Collision = Allocate_Object_ACN(0xe8, Construct_Collision_System_LA);
        mode->Land_Waypoints = engine::modes::tracking::Replace(mode->Land_Waypoints);
    }
    const auto success = Load_Game_Mode_ACN(mode, input, compact, category, player) & 1;
    Enable_Model_Cull_Trees_UR(mode->Scene, 1);
    // RIP constants 14085d694=64.0f and 1408007f8=1000.0f.
    Expand_Scene_Bounds_QJ(mode->Scene, 64.0f, 1000.0f);
    if (!compact) {
        Apply_Tactical_Camera_RP(mode->Environment, mode->Base.Camera);
        Initialize_Loaded_Camera_ACN(&mode->Base);
        engine::graphics::Laser_Beam_Alternate() = 1;
        mode->Land_Pending = nullptr;
    }
    return success;
}
REIMPL_REPLACE(0x1403b8950, leaf::Load_Land_Mode_ACN);

std::uint32_t Load_Space_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player) {
    auto* mode = static_cast<Tactical_Mode_ACN*>(self);
    const auto category = maximumCategory >= 0 ? maximumCategory : 5;
    if (!compact) {
        Assign_Tactical_Reference_ACN(mode->Scene, Allocate_Object_ACN(0x140, Construct_Rts_Scene_US));
        Assign_Tactical_Reference_ACN(mode->Simple_Scene, engine::graphics::Create_Simple_Game_Scene());
        if (mode->Base.Camera) {
            // Signature from 1404d7e7b: IRootClass slot 1, RCX camera only.
            Reference_ACN(mode->Base.Camera, 1);
            mode->Base.Camera = nullptr;
        }
        Create_Tactical_Environment_ACN(mode);
        // Seed defaults before reading mode chunk 18. Saves with no camera
        // fields still have a valid view, and saved values can replace it.
        static_cast<Tactical_Environment_ACN*>(mode->Environment)->Limits = engine::camera::Tactical_Settings_As<void>(engine::camera::Tactical_Kind::Space);
        Select_Camera_Limits_CB(mode->Environment, *engine::config::Game_Constants_Field<std::uint8_t,0x48>(), 1);
        mode->Space_Formation=engine::modes::Replace_Movement_System(mode->Space_Formation,2);
        mode->Land_Formation_Or_Space_Waypoints = engine::modes::tracking::Replace(mode->Land_Formation_Or_Space_Waypoints);
    }
    const auto success = Load_Game_Mode_ACN(mode, input, compact, category, player) & 1;
    auto* progress = static_cast<Mode_Progress_ACN*>(self);
    if (progress->Callback) Invoke_Load_Progress_Callback_AAX(mode, 0.25f);
    Enable_Model_Cull_Trees_UR(mode->Scene, 1);
    // RIP constants 1408007f0=100.0f and 1408007f8=1000.0f.
    Expand_Scene_Bounds_QJ(mode->Scene, 100.0f, 1000.0f);
    if (progress->Callback) Invoke_Load_Progress_Callback_AAX(mode, 0.5f);
    if (!compact) {
        Initialize_Loaded_Camera_ACN(&mode->Base);
        // Clamp the saved view to the current settings before projection.
        Select_Camera_Limits_CB(mode->Environment, *engine::config::Game_Constants_Field<std::uint8_t,0x48>(), 0);
        Apply_Tactical_Camera_RP(mode->Environment, mode->Base.Camera);
        engine::graphics::Laser_Beam_Alternate() = compact;
        mode->Space_Pending = nullptr;
    }
    return success;
}
REIMPL_REPLACE(0x1404d7da0, leaf::Load_Space_Mode_ACN);
}
