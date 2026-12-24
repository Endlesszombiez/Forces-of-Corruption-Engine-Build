#include "game/story/event_runtime.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/render/weather_system.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abg/leaf_api_abg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"

#include "game/collision/collision_common.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/statics/static_templates.hpp"
#include <cstring>

namespace {
using String_ABG = game_stl::String;
using Strings_ABG = game_stl::Vector<String_ABG>;

// StoryModeClass: 0x14032bd10 reads the mode, sandbox subplot and text context.
struct Story_Mode_ABG {
    std::uint8_t Pad_00[0x40];
    void* Mode;
    std::uint8_t Pad_48[0x90];
    void* Subplot;
    std::uintptr_t Text_Context;
};
static_assert(offsetof(Story_Mode_ABG, Mode) == 0x40);
static_assert(offsetof(Story_Mode_ABG, Subplot) == 0xd8);
static_assert(offsetof(Story_Mode_ABG, Text_Context) == 0xe0);

// PlayerClass: the current player's faction-name string is indirect at +0x68.
struct Player_ABG {
    std::uint8_t Pad_00[0x68];
    String_ABG* Faction_Name;
};
static_assert(offsetof(Player_ABG, Faction_Name) == 0x68);

// GameModeClass and manager result: object registry at +0x18.
struct Registry_Holder_ABG {
    std::uint8_t Pad_00[0x18];
    void* Registry;
};
static_assert(offsetof(Registry_Holder_ABG, Registry) == 0x18);

// GameObjectClass: type pointer at +0x298; checked against leader types.
struct Typed_Object_ABG {
    std::uint8_t Pad_00[0x298];
    void* Type;
};
static_assert(offsetof(Typed_Object_ABG, Type) == 0x298);

// GameObjectTypeClass: display name at +0xf8 and tactical objective at +0x19b0.
struct Objective_Type_ABG {
    std::uint8_t Pad_00[0xf8];
    String_ABG Name;
    std::uint8_t Pad_118[0x1898];
    String_ABG Objective;
};
static_assert(offsetof(Objective_Type_ABG, Name) == 0xf8);
static_assert(offsetof(Objective_Type_ABG, Objective) == 0x19b0);

// Battle record: the two participating player indices at +4 and +8.
struct Battle_ABG {
    std::uint32_t Tag;
    std::int32_t First_Player;
    std::int32_t Second_Player;
};
static_assert(offsetof(Battle_ABG, First_Player) == 4);
static_assert(offsetof(Battle_ABG, Second_Player) == 8);
struct Mode_Events_ABG {
    std::uint8_t Pad_00[0x28];
    void* Events;
};
static_assert(offsetof(Mode_Events_ABG, Events) == 0x28);
struct Battle_Event_ABG {
    std::uint8_t Pad_00[0x18];
    Strings_ABG Leader_Names;
};
static_assert(offsetof(Battle_Event_ABG, Leader_Names) == 0x18);

// StoryEventClass: name, reward type, parameter flag, reward text and subplot.
struct Story_Event_ABG {
    void** VTable;
    std::uint8_t Pad_08[0x10];
    String_ABG Name;
    std::uint8_t Pad_38[4];
    std::int32_t Reward_Type;
    std::uint8_t Pad_40[0xd];
    std::uint8_t Perpetual;
    std::uint8_t Pad_4e[2];
    String_ABG Reward_Text;
    std::uint8_t Pad_70[0x1b8];
    void* Subplot;
};
static_assert(offsetof(Story_Event_ABG, VTable) == 0);
static_assert(offsetof(Story_Event_ABG, Name) == 0x18);
static_assert(offsetof(Story_Event_ABG, Reward_Type) == 0x3c);
static_assert(offsetof(Story_Event_ABG, Perpetual) == 0x4d);
static_assert(offsetof(Story_Event_ABG, Reward_Text) == 0x50);
static_assert(offsetof(Story_Event_ABG, Subplot) == 0x228);

void Assign_Text_ABG(String_ABG* destination, const String_ABG* source) {
    if (destination != source) leaf::Assign_String_TA(destination, source->c_str(), source->Size);
}

Story_Event_ABG* Find_Event_ABG(Story_Mode_ABG* story, const char* name) {
    return reinterpret_cast<Story_Event_ABG*>(leaf::Find_Upper_Name_Entry(
        story->Subplot, name));
}

void Set_Event_Parameter_ABG(Story_Event_ABG* event, std::uint32_t index, Strings_ABG* values) {
    // StoryEventClass slot 2; signature from call sites 0x14032d020,
    // 0x14032d0ee/0x14032d10e, 0x14032d1f2/0x14032d205,
    // 0x14032d2de/0x14032d2f1 and 0x14032d7ff/0x14032d827/0x14032d858:
    // rcx = event, edx = index, r8 = vector; no return value is consumed.
    using Set_Parameter_ABG = void (*)(void*, std::uint32_t, void*);
    reinterpret_cast<Set_Parameter_ABG>(event->VTable[2])(event, index, values);
}
// GameObjectClass owner index and type, used for the planetary credit bonus.
struct Planet_Object_ABG {
    std::uint8_t Pad_00[0x58];
    std::int32_t Owner;
    std::uint8_t Pad_5c[0x23c];
    void* Type;
};
static_assert(offsetof(Planet_Object_ABG, Owner) == 0x58);
static_assert(offsetof(Planet_Object_ABG, Type) == 0x298);
struct Credit_Type_ABG {
    std::uint8_t Pad_00[0x7d0];
    std::int32_t Credit_Bonus;
};
static_assert(offsetof(Credit_Type_ABG, Credit_Bonus) == 0x7d0);
struct Subplot_ABG {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Event_Map[0x40];
};
static_assert(offsetof(Subplot_ABG, Event_Map) == 0x18);
struct Event_Node_ABG {
    Event_Node_ABG* Next;
    Event_Node_ABG* Previous;
    std::uint32_t Key;
    std::uint32_t Padding;
    Story_Event_ABG* Event;
};
static_assert(offsetof(Event_Node_ABG, Event) == 0x18);
struct Insert_Result_ABG {
    Event_Node_ABG* Node;
    std::uint8_t Inserted;
    std::uint8_t Padding[7];
};
static_assert(sizeof(Insert_Result_ABG) == 0x10);
static_assert(offsetof(Insert_Result_ABG, Node) == 0);

template<class T> struct Dynamic_Array_ABG {
    void** VTable;
    T* Data;
    std::int32_t Count;
    std::uint32_t Capacity_And_Heap;
};
using Dynamic_Strings_ABG = Dynamic_Array_ABG<String_ABG>;
using Nested_Strings_ABG = Dynamic_Array_ABG<Dynamic_Strings_ABG>;
using Dynamic_Objects_ABG = Dynamic_Array_ABG<Typed_Object_ABG*>;
static_assert(sizeof(Dynamic_Strings_ABG) == 0x18);
static_assert(offsetof(Dynamic_Strings_ABG, VTable) == 0);
static_assert(offsetof(Dynamic_Strings_ABG, Data) == 8);
static_assert(offsetof(Dynamic_Strings_ABG, Count) == 0x10);
static_assert(offsetof(Dynamic_Strings_ABG, Capacity_And_Heap) == 0x14);
static_assert(sizeof(Nested_Strings_ABG) == 0x18);
static_assert(offsetof(Nested_Strings_ABG, Data) == 8);
static_assert(offsetof(Nested_Strings_ABG, Count) == 0x10);
static_assert(offsetof(Nested_Strings_ABG, Capacity_And_Heap) == 0x14);
static_assert(offsetof(Dynamic_Objects_ABG, Data) == 8);
static_assert(offsetof(Dynamic_Objects_ABG, Count) == 0x10);
static_assert(offsetof(Dynamic_Objects_ABG, Capacity_And_Heap) == 0x14);

void Insert_Event_ABG(Story_Mode_ABG* story, Story_Event_ABG* event, Insert_Result_ABG* result) {
    const auto key = leaf::crc32_bytes_Entry(event->Name.c_str(), static_cast<std::uint32_t>(event->Name.Size), 0);
    leaf::Insert_Unsigned_Zero_QP(&static_cast<Subplot_ABG*>(story->Subplot)->Event_Map, result, &key);
    result->Node->Event = event;
}
void Append_String_ABG(Strings_ABG* list, const String_ABG* source) {
    if (list->Last == list->End) {
        leaf::Insert_String_Copy_Reallocate_TD(list, list->Last, source);
    } else {
        leaf::Copy_String_Construct(list->Last, source);
        ++list->Last;
    }
}

void Copy_Strings_ABG(Strings_ABG* output, const Strings_ABG* input) {
    output->First = nullptr;
    output->Last = nullptr;
    output->End = nullptr;
    auto* first = input->First;
    auto* last = input->Last;
    if (first == last) return;
    const auto count = static_cast<std::uint64_t>(last - first);
    if (count > 0x7ffffffffffffffULL) leaf::Throw_Bad_Array_New_Length_Entry();
    output->First = static_cast<String_ABG*>(game_stl::Allocate_Bytes(count * sizeof(String_ABG)));
    output->End = output->First + count;
    auto* destination = output->First;
    for (auto* source = first; source != last; ++source, ++destination) {
        leaf::Copy_String_Construct(destination, source);
    }
    output->Last = destination;
}

void Tidy_Strings_ABG(Strings_ABG* list) {
    if (!list->First) return;
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(list->First),
        reinterpret_cast<std::uint8_t*>(list->Last));
    game_stl::Free_Storage(list);
}

bool Equal_String_ABG(const String_ABG* first, const String_ABG* second) {
    return first->Size == second->Size &&
        std::memcmp(first->c_str(), second->c_str(), first->Size) == 0;
}

void* Find_Type_ABG(const String_ABG* name) {
    return leaf::Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),
        reinterpret_cast<const std::string*>(name));
}

void* Registry_ABG() {
    return (*engine::modes::Manager_Field<Registry_Holder_ABG*,0x38>())->Registry;
}

} // namespace

namespace leaf {

// Original name unknown. Builds the sandbox objectives and their story events.
// The sole direct caller, 0x140459063 in 0x140456970, ignores the return value.
// The chained unwind records cover saved registers only; there are no EH funclets.
void Set_Sandbox_Objectives_ABG(void* self) {
    auto* story = static_cast<Story_Mode_ABG*>(self);
    if (!story->Subplot) {
        Story_Log_Printf_NL("STORY MODE - Unable to set sandbox objectives due to missing subplot.\015\012");
        return;
    }
    String_ABG primary, secondary;
    game_stl::Construct_Empty(&primary);
    game_stl::Construct_Empty(&secondary);
    // The original clears the first qword, not only the first byte.
    primary.Pointer = nullptr;
    secondary.Pointer = nullptr;
    Strings_ABG secondary_targets{}, secondary_players{}, current_players{};
    auto* player = static_cast<Player_ABG*>(Current_Pointer(::players::Primary_Field<void>()));
    String_ABG good_faction, evil_faction, corrupt_faction;
    Copy_String_Construct(&good_faction, engine::config::Game_Constants_Field<void,0x12e0>());
    Copy_String_Construct(&evil_faction, engine::config::Game_Constants_Field<void,0x1320>());
    Copy_String_Construct(&corrupt_faction, engine::config::Game_Constants_Field<void,0x1360>());
    const bool is_good = Equal_String_ABG(player->Faction_Name, &good_faction);
    const bool is_evil = Equal_String_ABG(player->Faction_Name, &evil_faction);
    const bool is_corrupt = Equal_String_ABG(player->Faction_Name, &corrupt_faction);
    bool good_present = false, evil_present = false, corrupt_present = false;
    bool use_player_faction = true;
    bool land_mode = true;
    String_ABG good_leader, evil_leader;
    Copy_String_Construct(&good_leader, engine::config::Game_Constants_Field<void,0x1300>());
    Copy_String_Construct(&evil_leader, engine::config::Game_Constants_Field<void,0x1340>());
    Strings_ABG corrupt_leaders;
    Copy_Strings_ABG(&corrupt_leaders, engine::config::Game_Constants_Field<Strings_ABG,0x1380>());
    void* good_type = Find_Type_ABG(&good_leader);
    void* evil_type = Find_Type_ABG(&evil_leader);
    String_ABG protect_key, kill_key;
    game_stl::Construct_Empty(&protect_key);
    game_stl::Construct_Empty(&kill_key);
    protect_key.Pointer = nullptr;
    kill_key.Pointer = nullptr;
    Strings_ABG protect_targets{}, kill_targets{}, leader_counts{};
    // GameModeClass slot 28, signature from call site 0x14032c0c2: rcx is the receiver, eax is compared.
    // No other argument register survives the preceding Find_Type call.
    using Mode_Kind_ABG = std::int32_t (*)(void*);
    auto mode_kind = (*static_cast<Mode_Kind_ABG**>(story->Mode))[0xe0 / 8];
    const auto kind = mode_kind(story->Mode);
    auto* holder = static_cast<Registry_Holder_ABG*>(leaf_c::Item_After_Match(
        engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), story->Mode));
    void* battle = nullptr;
    if (kind == 2) {
        battle = Get_Item_470_If_Count_Positive_Entry(holder->Registry);
        land_mode = false;
        float origin[3] = {0.0f, 0.0f, 0.0f};
        auto* objects = static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(
            Registry_ABG(), 5, -1, -1, origin, 0.0f, 0x7fffffff, -1));
        for (std::int32_t i = 0; i < objects->ActiveCount; ++i) {
            void* object = objects->Vector[i];
            if (!object) continue;
            auto* children = static_cast<DynamicVectorClass<Typed_Object_ABG*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            for (std::int32_t j = 0; j < children->ActiveCount; ++j) {
                void* type = children->Vector[j]->Type;
                if (type == good_type) good_present = true;
                else if (type == evil_type) evil_present = true;
                else {
                    const auto count = corrupt_leaders.size();
                    for (std::uint32_t k = 0; k < count; ++k) {
                        String_ABG name;
                        Copy_String_Construct(&name, corrupt_leaders.First + k);
                        void* candidate = Find_Type_ABG(&name);
                        const bool match = candidate && type == candidate;
                        game_stl::Tidy(&name);
                        if (match) { corrupt_present = true; break; }
                    }
                }
            }
        }
    } else {
        battle = Get_Head_If_Count_Entry(holder->Registry);
        auto* objective_type = *engine::tutorial::Field<Objective_Type_ABG*>(0x220);
        if (objective_type) {
            use_player_faction = leaf_c::Bit_Test_Table(
                reinterpret_cast<leaf_c::BitTableOwner*>(objective_type), 0x3d, -1);
            if (use_player_faction) Append_String_ABG(&secondary_players, player->Faction_Name);
            else {
                String_ABG one;
                game_stl::Construct_Empty(&one);
                one.Pointer = nullptr;
                one.Buffer[0] = '1';
                one.Size = 1;
                Append_String_ABG(&secondary_players, &one);
                game_stl::Tidy(&one);
            }
            Append_String_ABG(&secondary_targets, &objective_type->Name);
            String_ABG objective;
            Copy_String_Construct(&objective, &objective_type->Objective);
            Assign_String_TA(&secondary, objective.c_str(), objective.Size);
            game_stl::Tidy(&objective);
        }
        auto* evil_objects = static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(Registry_ABG(), evil_type, nullptr));
        evil_present = evil_objects->ActiveCount > 0;
        const auto count = corrupt_leaders.size();
        for (std::uint32_t k = 0; k < count; ++k) {
            String_ABG name;
            Copy_String_Construct(&name, corrupt_leaders.First + k);
            void* type = Find_Type_ABG(&name);
            auto* objects = static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(Registry_ABG(), type, nullptr));
            const bool match = objects->ActiveCount > 0;
            game_stl::Tidy(&name);
            if (match) { corrupt_present = true; break; }
        }
    }
    if (good_present || evil_present || corrupt_present) {
        bool good_allowed = false, evil_allowed = false, corrupt_allowed = false;
        if (battle) {
            auto* participants = static_cast<Battle_ABG*>(battle);
            auto other = participants->First_Player;
            const auto second = participants->Second_Player;
            if (Current_Pointer_Field_4C(::players::Primary_Field<void>()) == other) other = second;
            auto* event = reimpl::original<Battle_Event_ABG* (*)(void*, std::int32_t, std::int32_t)>(0x140342d10)(
                static_cast<Mode_Events_ABG*>(story->Mode)->Events, 0x11, other);
            if (event) {
                Strings_ABG names;
                Copy_Strings_ABG(&names, &event->Leader_Names);
                const auto count = names.size();
                if (count == 0) good_allowed = evil_allowed = corrupt_allowed = true;
                else {
                    for (std::uint32_t i = 0; i < count; ++i) {
                        const auto* name = names.First + i;
                        if (good_present && !good_allowed && Equal_String_ABG(name, &good_leader)) {
                            good_allowed = true;
                            continue;
                        }
                        if (evil_present && !evil_allowed && Equal_String_ABG(name, &evil_leader)) {
                            evil_allowed = true;
                            continue;
                        }
                        if (corrupt_present && !corrupt_allowed) {
                            const auto corrupt_count = corrupt_leaders.size();
                            for (std::uint32_t j = 0; j < corrupt_count; ++j) {
                                if (Equal_String_ABG(corrupt_leaders.First + j, name)) {
                                    corrupt_allowed = true;
                                    break;
                                }
                            }
                        }
                    }
                }
                for (auto* name = names.First; name != names.Last; ++name) Tidy_String_Member_Entry(name);
                if (names.First) game_stl::Free_Storage(&names);
            }
        }
        String_ABG target;
        game_stl::Construct_Empty(&target);
        target.Pointer = nullptr;
        target.Buffer[0] = '1';
        target.Size = 1;
        Append_String_ABG(&leader_counts, &target);
        auto protect = [&](const char* key, const String_ABG* name) {
            Assign_String_TA(&protect_key, key, std::strlen(key));
            Assign_Text_ABG(&target, name);
            Append_String_ABG(&protect_targets, &target);
        };
        auto kill = [&](const char* key, const String_ABG* name) {
            Assign_String_TA(&kill_key, key, std::strlen(key));
            Assign_Text_ABG(&target, name);
            Append_String_ABG(&kill_targets, &target);
        };
        if (is_good) {
            if (good_present && good_allowed) protect("TEXT_TACTICAL_PRIMARY_PROTECT_GOOD_LEADER", &good_leader);
            if (evil_present) kill("TEXT_TACTICAL_PRIMARY_KILL_EVIL_LEADER", &evil_leader);
            if (corrupt_present) kill("TEXT_TACTICAL_PRIMARY_KILL_CORRUPT_LEADER", corrupt_leaders.First);
        } else if (is_evil) {
            if (evil_present && evil_allowed) protect("TEXT_TACTICAL_PRIMARY_PROTECT_EVIL_LEADER", &evil_leader);
            // The original uses KILL_EVIL_LEADER even for the good leader.
            if (good_present) kill("TEXT_TACTICAL_PRIMARY_KILL_EVIL_LEADER", &good_leader);
            if (corrupt_present) kill("TEXT_TACTICAL_PRIMARY_KILL_CORRUPT_LEADER", corrupt_leaders.First);
        } else {
            if (corrupt_present && corrupt_allowed) protect("TEXT_TACTICAL_PRIMARY_PROTECT_CORUPT_LEADER", corrupt_leaders.First);
            if (good_present) kill("TEXT_TACTICAL_PRIMARY_KILL_EVIL_LEADER", &good_leader);
            if (evil_present) kill("TEXT_TACTICAL_PRIMARY_KILL_EVIL_LEADER", &evil_leader);
        }
        game_stl::Tidy(&target);
    }
    auto* event = Find_Event_ABG(story, "Sandbox_Objective_1");
    if (event) {
        Make_Tactical_Primary_Text_Key_TO(self, &primary, story->Text_Context,
            reinterpret_cast<std::uintptr_t>(player));
        Assign_Text_ABG(&event->Reward_Text, &primary);
        Story_Log_Printf_NL("STORY MODE - Sandbox primary objective %s.\r\n", primary.c_str());
    }
    event = Find_Event_ABG(story, "Sandbox_Objective_1_Complete");
    if (event) {
        Assign_Text_ABG(&event->Reward_Text, &primary);
        Append_String_ABG(&current_players, player->Faction_Name);
        Set_Event_Parameter_ABG(event, 0, &current_players);
    }
    if (secondary.Size != 0) {
        event = Find_Event_ABG(story, "Sandbox_Objective_2");
        if (event) Assign_Text_ABG(&event->Reward_Text, &secondary);
        event = Find_Event_ABG(story, "Sandbox_Objective_2_Complete");
        if (event) {
            Assign_Text_ABG(&event->Reward_Text, &secondary);
            Set_Event_Parameter_ABG(event, 0, &secondary_targets);
            Set_Event_Parameter_ABG(event, use_player_faction ? 1u : 2u, &secondary_players);
        }
    }
    if (protect_key.Size != 0) {
        event = Find_Event_ABG(story, "Sandbox_Objective_3");
        if (event) Assign_Text_ABG(&event->Reward_Text, &protect_key);
        event = Find_Event_ABG(story, "Sandbox_Objective_3_Complete");
        if (event) Assign_Text_ABG(&event->Reward_Text, &protect_key);
        event = Find_Event_ABG(story, "Sandbox_Objective_3_Failed");
        if (event) {
            Assign_Text_ABG(&event->Reward_Text, &protect_key);
            Set_Event_Parameter_ABG(event, 0, &protect_targets);
            Set_Event_Parameter_ABG(event, 2, &leader_counts);
        }
        event = Find_Event_ABG(story, "Sandbox_Objective_3_Enable");
        if (event) Trigger_Story_Event_AAN(event, nullptr, 0);
    }
    if (kill_key.Size != 0) {
        event = Find_Event_ABG(story, "Sandbox_Objective_4");
        if (event) Assign_Text_ABG(&event->Reward_Text, &kill_key);
        event = Find_Event_ABG(story, "Sandbox_Objective_4_Complete");
        if (event) {
            Assign_Text_ABG(&event->Reward_Text, &kill_key);
            Set_Event_Parameter_ABG(event, 0, &kill_targets);
            Set_Event_Parameter_ABG(event, 2, &leader_counts);
        }
        event = Find_Event_ABG(story, "Sandbox_Objective_4_Enable");
        if (event) Trigger_Story_Event_AAN(event, nullptr, 0);
    }
    if (land_mode) {
        String_ABG land_key;
        auto* selected_key = reimpl::original<const String_ABG* (*)(void*)>(0x140468940)(static_cast<void*>(&engine::graphics::Weather_System()));
        Copy_String_Construct(&land_key, selected_key);
        Add_Objective_ZR(self, &land_key, nullptr, 1, -1);
        auto* planet = *engine::tutorial::Field<Planet_Object_ABG*>(0xd8);
        if (planet && collision::Find_Owner_By_Index(::players::Primary_Field<void>(), planet->Owner) != player &&
            !statics::Contains_Pointer<0x298, 0x2a0>(player, planet->Type)) {
            const auto credits = static_cast<Credit_Type_ABG*>(planet->Type)->Credit_Bonus;
            game_stl::WString text;
            String_ABG primary_text;
            game_stl::Construct_Empty(&primary_text);
            primary_text.Pointer = nullptr;
            text.Pointer = nullptr;
            text.Size = 0;
            text.Capacity = 7;
            Assign_String_TA(&primary_text, "TEXT_TACTICAL_PLANETARY_CREDIT_BONUS", 0x24);
            Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(), &primary_text, &text, 1);
            // [rbp+0x240, rbp+0x348) is the original 0x108-byte stack buffer.
            wchar_t buffer[132];
            Format_Wide_Counted_IY(buffer, 0x80, text.c_str(), credits);
            std::uint64_t length = 0;
            while (buffer[length] != 0) ++length;
            Assign_Wide_Text_TC(&text, buffer, length);
            Add_Objective_ZR(self, &primary_text, &text, 1, -1);
            game_stl::Tidy(&primary_text);
            game_stl::Tidy(&text);
        }
        Dynamic_Objects_ABG objects{};
        engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
        reimpl::original<void (*)(void*)>(0x1405315e0)(&objects);
        bool added_events = false;
        // ebx is initially zero. Every completed iteration restores it to zero.
        std::int32_t faction_index = 0;
        for (std::int32_t i = 0; i < objects.Count; ++i) {
            auto* object = objects.Data[i];
            auto* type = static_cast<Objective_Type_ABG*>(object->Type);
            String_ABG objective;
            game_stl::Construct_Empty(&objective);
            objective.Pointer = nullptr;
            if (!is_good) faction_index = is_corrupt ? 2 : 1;
            void* current = Current_Pointer(::players::Primary_Field<void>());
            const bool friendly = Child_Id_Lookup_Then_Flag_Clear(object, current, 0);
            String_ABG copied_text;
            auto* source = friendly
                ? reimpl::original<String_ABG* (*)(void*, void*, std::int32_t)>(0x140371b20)(type, &copied_text, faction_index)
                : reimpl::original<String_ABG* (*)(void*, void*, std::int32_t)>(0x140371a90)(type, &copied_text, faction_index);
            Assign_Text_ABG(&objective, source);
            leaf::Tidy_String_Member_Entry(&copied_text);
            if (objective.Size != 0) {
                const bool allied = Child_Id_Lookup_Then_Check(object, player, 0);
                Add_Objective_ZR(self, &objective, nullptr, allied ? 0 : 1, -1);
                if (allied) {
                    String_ABG event_name;
                    game_stl::Construct_Empty(&event_name);
                    event_name.Pointer = nullptr;
                    Strings_ABG parameters{};
                    parameters.First = static_cast<String_ABG*>(game_stl::Game_New(0x20));
                    parameters.End = parameters.First + 1;
                    game_stl::Construct_Empty(parameters.First);
                    parameters.First->Pointer = nullptr;
                    parameters.Last = parameters.End;
                    auto* trigger = static_cast<Story_Event_ABG*>(Create_Story_Event_QH(0x2e));
                    if (trigger) {
                        Format_String_UA(&event_name, "%s_00", type->Name.c_str());
                        Assign_Text_ABG(&trigger->Name, &event_name);
                        trigger->Subplot = story->Subplot;
                        trigger->Perpetual = 1;
                        Assign_Text_ABG(parameters.First, player->Faction_Name);
                        Set_Event_Parameter_ABG(trigger, 0, &parameters);
                        Assign_String_TA(parameters.First, "DESTROY_ALL_INDIGENOUS_SPAWNERS", 0x1f);
                        Set_Event_Parameter_ABG(trigger, 1, &parameters);
                        Assign_Text_ABG(parameters.First, &type->Name);
                        Set_Event_Parameter_ABG(trigger, 2, &parameters);
                        trigger->Reward_Type = 0x55;
                        Assign_Text_ABG(&trigger->Reward_Text, &objective);
                        Insert_Result_ABG inserted;
                        Insert_Event_ABG(story, trigger, &inserted);
                        Dynamic_Strings_ABG prerequisites{};
                        engine::modes::Install_Vector_Table(&prerequisites,engine::modes::Vector_Kind::Strings);
                        foundation::set_string_vector_capacity(
                            reinterpret_cast<DynamicVectorClass<std::string>*>(&prerequisites), 10, 0, 1);
                        const auto prerequisite_index = prerequisites.Count++;
                        Assign_Text_ABG(prerequisites.Data + prerequisite_index, &event_name);
                        Nested_Strings_ABG nested{};
                        engine::story::Install_Event_Nested_Vector(&nested,false);
                        Resize_Nested_Strings_UM(&nested, 10, 0, 1);
                        const auto nested_index = nested.Count++;
                        Assign_Dynamic_Strings_UC(nested.Data + nested_index, &prerequisites);
                        auto* reward = static_cast<Story_Event_ABG*>(Create_Story_Event_QH(0x22));
                        if (reward) {
                            Format_String_UA(&event_name, "%s_01", type->Name.c_str());
                            Assign_Text_ABG(&reward->Name, &event_name);
                            reward->Subplot = story->Subplot;
                            Format_String_UA(&event_name, "%d", *engine::config::Game_Constants_Field<std::int32_t,0x11e34>());
                            reward->Reward_Type = 4;
                            Assign_Text_ABG(&reward->Reward_Text, &event_name);
                            Append_Nested_Strings_UP(reward, &nested);
                            Insert_Result_ABG reward_inserted;
                            Insert_Event_ABG(story, reward, &reward_inserted);
                            added_events = true;
                        }
                        engine::story::Delete_Event_Strings(&nested,0);
                        String_DynamicVector_Delete_MW(&prerequisites,0);
                    }
                    Tidy_Strings_ABG(&parameters);
                    game_stl::Tidy(&event_name);
                    // Original trigger/reward allocation failure paths reset ebx too.
                    faction_index = 0;
                }
            }
            game_stl::Tidy(&objective);
            faction_index = 0;
        }
        if (added_events) Rebuild_Event_Buckets_TB(story->Subplot);
        engine::modes::Delete_Object_Pointers(&objects,0);
        leaf::Tidy_String_Member_Entry(&land_key);
    }
    Tidy_Strings_ABG(&leader_counts);
    Tidy_Strings_ABG(&kill_targets);
    Tidy_Strings_ABG(&protect_targets);
    game_stl::Tidy(&kill_key);
    game_stl::Tidy(&protect_key);
    Tidy_Strings_ABG(&corrupt_leaders);
    Tidy_String_Member_Entry(&evil_leader);
    Tidy_String_Member_Entry(&good_leader);
    Tidy_String_Member_Entry(&corrupt_faction);
    Tidy_String_Member_Entry(&evil_faction);
    Tidy_String_Member_Entry(&good_faction);
    Tidy_Strings_ABG(&current_players);
    Tidy_Strings_ABG(&secondary_players);
    Tidy_Strings_ABG(&secondary_targets);
    game_stl::Tidy(&secondary);
    game_stl::Tidy(&primary);
}

REIMPL_REPLACE(0x14032bd10, leaf::Set_Sandbox_Objectives_ABG);

} // namespace leaf
