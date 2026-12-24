#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/saves/path_storage.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/combobox.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/cleanup.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/application/startup_settings.hpp"
#include "game/gui/resource_script.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/terrain_overlay.hpp"
#include <stdexcept>
#include <cstdlib>
#include "game/render/terrain_spline.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_decal_tasks.hpp"
#include "game/render/terrain_tasks.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/render_features.hpp"
#include "game/localization/database.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "core/hook.hpp"
#include "game/audio/audition_name.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

namespace {
// Original names unknown. Layouts follow the fields accessed by these routines.
struct Selection_State_UG { std::uint8_t Padding[0x2e8]; std::uint32_t Mask; };
static_assert(offsetof(Selection_State_UG, Mask) == 0x2e8);
struct Selection_Object_UG { std::uint8_t Prefix[0x38]; std::uint8_t Signal_Object[0xc8]; Selection_State_UG* State; };
static_assert(offsetof(Selection_Object_UG, Signal_Object) == 0x38);
static_assert(offsetof(Selection_Object_UG, State) == 0x100);
struct Cull_Link_UG { void* Previous; Cull_Link_UG* Next; void* Unknown; void* Item_Member; };
static_assert(offsetof(Cull_Link_UG, Next) == 8);
static_assert(offsetof(Cull_Link_UG, Item_Member) == 0x18);
struct Cull_Item_UG { std::uint8_t Prefix[0x20]; std::uint8_t Bounds[0x12]; std::uint8_t Flags; };
static_assert(offsetof(Cull_Item_UG, Bounds) == 0x20);
static_assert(offsetof(Cull_Item_UG, Flags) == 0x32);
struct Cull_Owner_UG { std::uint8_t Prefix[0x228]; Cull_Link_UG Sentinel; std::uint8_t Padding[0x28]; void* Normal_Tree; void* Flagged_Tree; };
static_assert(offsetof(Cull_Owner_UG, Sentinel) == 0x228);
static_assert(offsetof(Cull_Owner_UG, Normal_Tree) == 0x270);
static_assert(offsetof(Cull_Owner_UG, Flagged_Tree) == 0x278);
struct Story_Name_Owner_UG { std::uint8_t Prefix[0x18]; game_stl::String Name; std::uint8_t Padding[0x328]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Story_Name_Owner_UG, Name) == 0x18);
static_assert(offsetof(Story_Name_Owner_UG, Names) == 0x360);
struct Story_Planet_Name_Owner_UG { std::uint8_t Prefix[0x18]; game_stl::String Name; std::uint8_t Padding[0x330]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Story_Planet_Name_Owner_UG, Name) == 0x18);
static_assert(offsetof(Story_Planet_Name_Owner_UG, Names) == 0x368);
}
namespace leaf {
// RIP targets verified from instruction end plus displacement and image bytes.
void Register_Ground_Conflict_Callback_UG() { Set_Deferred_Callback_UB(9,const_cast<char*>("Ground_Conflict_End")); }
REIMPL_REPLACE(0x14001a190, leaf::Register_Ground_Conflict_Callback_UG);
void Register_Unit_Diversion_Callback_UG() { Set_Deferred_Callback_UB(20,const_cast<char*>("Unit_Diversion_Finished")); }
REIMPL_REPLACE(0x14001b2e0, leaf::Register_Unit_Diversion_Callback_UG);
void Register_Unit_Damaged_Callback_UG() { Set_Deferred_Callback_UB(14,const_cast<char*>("Unit_Damaged")); }
REIMPL_REPLACE(0x14001ce60, leaf::Register_Unit_Damaged_Callback_UG);

// Callback pointer at 0x1408cc098. Null paths leave an unspecified RAX.
void Reset_Object_Selection_Mask_UG(void*, void* object) {
    auto* obj = static_cast<Selection_Object_UG*>(object);
    if (!obj || !obj->State) return;
    obj->State->Mask = 0x3fffff;
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher, obj->Signal_Object, 0x29, 0);
    Count_Selected_Behaviors_PU(obj, 0, 1);
}
REIMPL_REPLACE(0x140714620, leaf::Reset_Object_Selection_Mask_UG);

void Construct_Partitioned_Cull_Trees_UG(void* self) {return engine::graphics::Construct_Simple_Scene_Culling(self);}

void Replace_Story_Name_List_UG(void* self, const void* match, const void* replacement) {
    auto* owner = static_cast<Story_Planet_Name_Owner_UG*>(self);
    auto* from = static_cast<const game_stl::String*>(match);
    auto* to = static_cast<const game_stl::String*>(replacement);
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < owner->Names.size(); ++i) {
        auto* text = owner->Names.First + i;
        if (text->Size == from->Size && std::memcmp(text->c_str(), from->c_str(), text->Size) == 0) {
            if (text != to) Assign_String_TA(text, to->c_str(), to->Size);
            Story_Log_Printf_NL("EVENT %s, replacing %s with %s\015\012", owner->Name.c_str(), from->c_str(), to->c_str());
        }
    }
    Replace_Story_Parameters_UC(self, match, replacement);
}
REIMPL_REPLACE(0x14045e230, leaf::Replace_Story_Name_List_UG);

void Set_Uppercase_Story_Names_UG(void* self, std::int32_t index, const void* source) {
    if (index != 0) return;
    auto* owner = static_cast<Story_Name_Owner_UG*>(self);
    auto* input = static_cast<const game_stl::Vector<game_stl::String>*>(source);
    Resize_Strings_UA(&owner->Names, 0);
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < input->size(); ++i) {
        if (input->First[i].Size == 0) continue;
        char uppercase[256];
        std::strcpy(uppercase, input->First[i].c_str());
        foundation::Uppercase(uppercase);
        game_stl::String text;
        text.Pointer = nullptr;
        text.Size = 0;
        text.Capacity = 15;
        engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
            Assign_String_TA(&text, uppercase, std::strlen(uppercase));
            if (owner->Names.Last == owner->Names.End) Insert_String_Copy_Reallocate_TD(&owner->Names, owner->Names.Last, &text);
            else { Copy_String_Construct(owner->Names.Last, &text); ++owner->Names.Last; }
        });
    }
}
REIMPL_REPLACE(0x140466ce0, leaf::Set_Uppercase_Story_Names_UG);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Object_Name_Event_UG { Story_Name_Owner_UG Base; void* Faction; };
static_assert(offsetof(Object_Name_Event_UG, Faction) == 0x378);
struct Pair_Name_Event_UG { Story_Name_Owner_UG Base; game_stl::Vector<game_stl::String> Other_Names; float Value; };
static_assert(offsetof(Pair_Name_Event_UG, Other_Names) == 0x378);
static_assert(offsetof(Pair_Name_Event_UG, Value) == 0x390);
struct Planet_Name_Event_UG { std::uint8_t Prefix[0x18]; game_stl::String Name; std::uint8_t Padding[0x328]; std::uint32_t Location; std::uint32_t Unknown; game_stl::Vector<game_stl::String> Names; std::uint32_t Hash; };
static_assert(offsetof(Planet_Name_Event_UG, Name) == 0x18);
static_assert(offsetof(Planet_Name_Event_UG, Location) == 0x360);
static_assert(offsetof(Planet_Name_Event_UG, Names) == 0x368);
static_assert(offsetof(Planet_Name_Event_UG, Hash) == 0x380);
struct Hash_Node_UG { Hash_Node_UG* Left; Hash_Node_UG* Parent; Hash_Node_UG* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Padding[2]; std::uint32_t Key; std::uint32_t Value; };
static_assert(offsetof(Hash_Node_UG, Left) == 0);
static_assert(offsetof(Hash_Node_UG, Parent) == 8);
static_assert(offsetof(Hash_Node_UG, Right) == 0x10);
static_assert(offsetof(Hash_Node_UG, Nil) == 0x19);
static_assert(offsetof(Hash_Node_UG, Key) == 0x1c);
static_assert(offsetof(Hash_Node_UG, Value) == 0x20);
const Hash_Node_UG* Find_Location_UG(const char* name) {
    if (!name) return nullptr;
    const auto key = leaf::crc32_bytes_Entry(name, static_cast<std::uint32_t>(std::strlen(name)), 0);
    auto* head = *engine::story::Name_Registry_As<Hash_Node_UG*>();
    auto* candidate = head;
    for (auto* node = head->Parent; !node->Nil;) {
        if (node->Key < key) node = node->Right;
        else { candidate = node; node = node->Left; }
    }
    return !candidate->Nil && candidate->Key <= key && candidate != head ? candidate : nullptr;
}
void Copy_Validated_Names_UG(game_stl::Vector<game_stl::String>* output, const game_stl::Vector<game_stl::String>* input, const game_stl::String* name, const char* error) {
    leaf::Resize_Strings_UA(output, 0);
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < input->size(); ++i) {
        if (input->First[i].Size == 0) continue;
        char uppercase[256];
        std::strcpy(uppercase, input->First[i].c_str());
        foundation::Uppercase(uppercase);
        game_stl::String text;
        text.Pointer = nullptr; text.Size = 0; text.Capacity = 15;
        engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
            leaf::Assign_String_TA(&text, uppercase, std::strlen(uppercase));
            if (output->Last == output->End) leaf::Insert_String_Copy_Reallocate_TD(output, output->Last, &text);
            else { leaf::Copy_String_Construct(output->Last, &text); ++output->Last; }
            if (!leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), uppercase))
                leaf::Story_Log_Printf_NL(error, name->c_str(), uppercase);
        });
    }
}
struct Map_Reward_UG { std::uint8_t Prefix[0x50]; game_stl::String Map; game_stl::String Location; game_stl::String Faction; };
static_assert(offsetof(Map_Reward_UG, Map) == 0x50);
static_assert(offsetof(Map_Reward_UG, Location) == 0x70);
static_assert(offsetof(Map_Reward_UG, Faction) == 0x90);
}
namespace leaf {
void Set_Object_Name_Event_UG(void* self, std::int32_t index, const void* source) {
    auto* event = static_cast<Object_Name_Event_UG*>(self);
    auto* input = static_cast<const game_stl::Vector<game_stl::String>*>(source);
    if (index == 0) Copy_Validated_Names_UG(&event->Base.Names, input, &event->Base.Name, "Error!  Story Mode - Event %s, invalid object name %s\r\n");
    else if (index == 1 && input->size() != 0) event->Faction = Find_Named_Element_Entry(&engine::factions::Primary(), input->First);
}
REIMPL_REPLACE(0x1404641e0, leaf::Set_Object_Name_Event_UG);
void Set_Paired_Object_Names_UG(void* self, std::int32_t index, const void* source) {
    auto* event = static_cast<Pair_Name_Event_UG*>(self);
    auto* input = static_cast<const game_stl::Vector<game_stl::String>*>(source);
    if (index == 0) Copy_Validated_Names_UG(&event->Base.Names, input, &event->Base.Name, "Error!  Story Mode - Event %s, invalid object name %s\r\n");
    else if (index == 1) Copy_Validated_Names_UG(&event->Other_Names, input, &event->Base.Name, "Error!  Story Mode - Event %s, invalid object name %s\r\n");
    else if (index == 2 && input->First->Size != 0)
        event->Value = static_cast<float>(std::atof(input->First->c_str()));
}
REIMPL_REPLACE(0x1404643f0, leaf::Set_Paired_Object_Names_UG);
void Set_Planet_Name_Event_UG(void* self, std::int32_t index, const void* source) {
    auto* event = static_cast<Planet_Name_Event_UG*>(self);
    auto* input = static_cast<const game_stl::Vector<game_stl::String>*>(source);
    if (index == 0) Copy_Validated_Names_UG(&event->Names, input, &event->Name, "Error!  Story Mode - Event %s, invalid planet name %s\r\n");
    else if (index == 1) { auto* found = Find_Location_UG(input->First->c_str()); event->Location = found ? found->Value : 0; }
    else if (index == 2) event->Hash = leaf_h::Hashed_Name_Value(input->First->c_str());
}
REIMPL_REPLACE(0x140464bf0, leaf::Set_Planet_Name_Event_UG);
void Set_Tactical_Map_Reward_UG(void* self) {
    auto* reward = static_cast<Map_Reward_UG*>(self);
    if (!reward->Map.Size || !reward->Location.Size) return;
    auto* location = Find_Location_UG(reward->Location.c_str());
    const auto kind = location ? location->Value : 0;
    std::uintptr_t format;
    if (kind <= 1) {
        auto* target = engine::tutorial::Field<game_stl::String>(kind == 1 ? 0xe0 : 0x100);
        if (target != &reward->Map) Assign_String_TA(target, reward->Map.c_str(), reward->Map.Size);
        format = kind == 1 ? 0x14086eb58 : 0x14086eb28;
    } else format = 0x14086eb90;
    Story_Log_Printf_NL(reimpl::at<const char>(format), reward->Map.c_str());
    std::int32_t faction = -1;
    if (reward->Faction.Size) {
        constexpr std::uintptr_t names[] = {0x14085b044, 0x140802918, 0x14085b050, 0x14085b058, 0x14085b064};
        constexpr std::int32_t values[] = {0, 1, 2, 4, 5};
        for (unsigned i = 0; i < 5; ++i) {
            if (foundation::Compare_Case_Insensitive(reimpl::at<const char>(names[i]), reward->Faction.c_str()) == 0) { faction = values[i]; break; }
        }
    }
    *engine::tutorial::Field<std::int32_t>(0x218) = faction;
}
REIMPL_REPLACE(0x140461d90, leaf::Set_Tactical_Map_Reward_UG);
}

#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <intrin.h>
namespace {
// Copy-assignment record, original name unknown: strings and string vectors,
// followed by scalar/render parameter blocks. Evidence: 0x1402db9a0.
struct Settings_Record_UG {
    game_stl::String Name;
    game_stl::String Description;
    game_stl::Vector<game_stl::String> Values_A;
    game_stl::Vector<game_stl::String> Values_B;
    game_stl::String Label;
    game_stl::Vector<game_stl::String> Values_C;
    game_stl::Vector<game_stl::String> Values_D;
    game_stl::String Text_C0;
    game_stl::String Text_E0;
    game_stl::String Text_100;
    game_stl::Vector<game_stl::String> Values_E;
    game_stl::Vector<game_stl::String> Values_F;
    game_stl::String Text_150;
    game_stl::String Text_170;
    game_stl::Vector<game_stl::String> Values_G;
    game_stl::Vector<game_stl::String> Values_H;
    game_stl::Vector<game_stl::String> Values_I;
    game_stl::Vector<game_stl::String> Values_J;
    game_stl::String Text_1F0;
    game_stl::Vector<game_stl::String> Values_K;
    game_stl::Vector<game_stl::String> Values_L;
    game_stl::String Text_240;
    game_stl::String Text_260;
    game_stl::String Text_280;
    game_stl::String Text_2A0;
    game_stl::String Text_2C0;
    std::uint32_t Scalars[30];
    std::uint64_t Quadwords[6];
    std::uint32_t More_Scalars[14];
    game_stl::String Final_Text;
    std::uint8_t Flags[7];
};
static_assert(offsetof(Settings_Record_UG, Name) == 0x0);
static_assert(offsetof(Settings_Record_UG, Description) == 0x20);
static_assert(offsetof(Settings_Record_UG, Values_A) == 0x40);
static_assert(offsetof(Settings_Record_UG, Values_B) == 0x58);
static_assert(offsetof(Settings_Record_UG, Label) == 0x70);
static_assert(offsetof(Settings_Record_UG, Values_C) == 0x90);
static_assert(offsetof(Settings_Record_UG, Values_D) == 0xa8);
static_assert(offsetof(Settings_Record_UG, Text_C0) == 0xc0);
static_assert(offsetof(Settings_Record_UG, Text_E0) == 0xe0);
static_assert(offsetof(Settings_Record_UG, Text_100) == 0x100);
static_assert(offsetof(Settings_Record_UG, Values_E) == 0x120);
static_assert(offsetof(Settings_Record_UG, Values_F) == 0x138);
static_assert(offsetof(Settings_Record_UG, Text_150) == 0x150);
static_assert(offsetof(Settings_Record_UG, Text_170) == 0x170);
static_assert(offsetof(Settings_Record_UG, Values_G) == 0x190);
static_assert(offsetof(Settings_Record_UG, Values_H) == 0x1a8);
static_assert(offsetof(Settings_Record_UG, Values_I) == 0x1c0);
static_assert(offsetof(Settings_Record_UG, Values_J) == 0x1d8);
static_assert(offsetof(Settings_Record_UG, Text_1F0) == 0x1f0);
static_assert(offsetof(Settings_Record_UG, Values_K) == 0x210);
static_assert(offsetof(Settings_Record_UG, Values_L) == 0x228);
static_assert(offsetof(Settings_Record_UG, Text_240) == 0x240);
static_assert(offsetof(Settings_Record_UG, Text_260) == 0x260);
static_assert(offsetof(Settings_Record_UG, Text_280) == 0x280);
static_assert(offsetof(Settings_Record_UG, Text_2A0) == 0x2a0);
static_assert(offsetof(Settings_Record_UG, Text_2C0) == 0x2c0);
static_assert(offsetof(Settings_Record_UG, Scalars) == 0x2e0);
static_assert(offsetof(Settings_Record_UG, Quadwords) == 0x358);
static_assert(offsetof(Settings_Record_UG, More_Scalars) == 0x388);
static_assert(offsetof(Settings_Record_UG, Final_Text) == 0x3c0);
static_assert(offsetof(Settings_Record_UG, Flags) == 0x3e0);
struct Named_Type_UG { std::uint8_t Prefix[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_UG, Name) == 0xf8);
struct Named_Type_Holder_UG { std::uint8_t Prefix[0x88]; Named_Type_UG* Type; };
static_assert(offsetof(Named_Type_Holder_UG, Type) == 0x88);
// This evaluator owns the gathered strings and retains only their backing
// between calls. Register native cleanup after the null-type gate on first use.
game_stl::Vector<game_stl::String> Script_Type_Names_Storage_UG{};
void Destroy_Script_Type_Names_UG() {
    if(Script_Type_Names_Storage_UG.First) {
        auto* end=Script_Type_Names_Storage_UG.Last;
        for(auto* p=Script_Type_Names_Storage_UG.First;p!=end;++p) game_stl::Tidy(p);
        game_stl::Free_Storage(&Script_Type_Names_Storage_UG);
    }
}
struct Script_Type_Names_Lifetime_UG {
    ~Script_Type_Names_Lifetime_UG() { Destroy_Script_Type_Names_UG(); }
};
game_stl::Vector<game_stl::String>* Script_Type_Names_UG() {
    static Script_Type_Names_Lifetime_UG lifetime;
    return &Script_Type_Names_Storage_UG;
}
std::int32_t Thread_Epoch_UG() {
    const auto index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto* blocks = reinterpret_cast<std::uint8_t* const*>(__readgsqword(0x58));
    struct Epoch_Block { std::uint8_t Prefix[0xd4]; std::int32_t Epoch; };
    static_assert(offsetof(Epoch_Block, Epoch) == 0xd4);
    return reinterpret_cast<const Epoch_Block*>(blocks[index])->Epoch;
}
}
namespace leaf {
void* Assign_Settings_Record_UG(void* self, const void* source) {
    auto* dest = static_cast<Settings_Record_UG*>(self);
    auto* src = static_cast<const Settings_Record_UG*>(source);
    if (&dest->Name != &src->Name) Assign_String_TA(&dest->Name, src->Name.c_str(), src->Name.Size);
    if (&dest->Description != &src->Description) Assign_String_TA(&dest->Description, src->Description.c_str(), src->Description.Size);
    if (&dest->Values_A != &src->Values_A) Assign_String_Range_TZ(&dest->Values_A, src->Values_A.First, src->Values_A.Last);
    if (&dest->Values_B != &src->Values_B) Assign_String_Range_TZ(&dest->Values_B, src->Values_B.First, src->Values_B.Last);
    if (&dest->Label != &src->Label) Assign_String_TA(&dest->Label, src->Label.c_str(), src->Label.Size);
    if (&dest->Values_C != &src->Values_C) Assign_String_Range_TZ(&dest->Values_C, src->Values_C.First, src->Values_C.Last);
    if (&dest->Values_D != &src->Values_D) Assign_String_Range_TZ(&dest->Values_D, src->Values_D.First, src->Values_D.Last);
    if (&dest->Text_C0 != &src->Text_C0) Assign_String_TA(&dest->Text_C0, src->Text_C0.c_str(), src->Text_C0.Size);
    if (&dest->Text_E0 != &src->Text_E0) Assign_String_TA(&dest->Text_E0, src->Text_E0.c_str(), src->Text_E0.Size);
    if (&dest->Text_100 != &src->Text_100) Assign_String_TA(&dest->Text_100, src->Text_100.c_str(), src->Text_100.Size);
    if (&dest->Values_E != &src->Values_E) Assign_String_Range_TZ(&dest->Values_E, src->Values_E.First, src->Values_E.Last);
    if (&dest->Values_F != &src->Values_F) Assign_String_Range_TZ(&dest->Values_F, src->Values_F.First, src->Values_F.Last);
    if (&dest->Text_150 != &src->Text_150) Assign_String_TA(&dest->Text_150, src->Text_150.c_str(), src->Text_150.Size);
    if (&dest->Text_170 != &src->Text_170) Assign_String_TA(&dest->Text_170, src->Text_170.c_str(), src->Text_170.Size);
    if (&dest->Values_G != &src->Values_G) Assign_String_Range_TZ(&dest->Values_G, src->Values_G.First, src->Values_G.Last);
    if (&dest->Values_H != &src->Values_H) Assign_String_Range_TZ(&dest->Values_H, src->Values_H.First, src->Values_H.Last);
    if (&dest->Values_I != &src->Values_I) Assign_String_Range_TZ(&dest->Values_I, src->Values_I.First, src->Values_I.Last);
    if (&dest->Values_J != &src->Values_J) Assign_String_Range_TZ(&dest->Values_J, src->Values_J.First, src->Values_J.Last);
    if (&dest->Text_1F0 != &src->Text_1F0) Assign_String_TA(&dest->Text_1F0, src->Text_1F0.c_str(), src->Text_1F0.Size);
    if (&dest->Values_K != &src->Values_K) Assign_String_Range_TZ(&dest->Values_K, src->Values_K.First, src->Values_K.Last);
    if (&dest->Values_L != &src->Values_L) Assign_String_Range_TZ(&dest->Values_L, src->Values_L.First, src->Values_L.Last);
    if (&dest->Text_240 != &src->Text_240) Assign_String_TA(&dest->Text_240, src->Text_240.c_str(), src->Text_240.Size);
    if (&dest->Text_260 != &src->Text_260) Assign_String_TA(&dest->Text_260, src->Text_260.c_str(), src->Text_260.Size);
    if (&dest->Text_280 != &src->Text_280) Assign_String_TA(&dest->Text_280, src->Text_280.c_str(), src->Text_280.Size);
    if (&dest->Text_2A0 != &src->Text_2A0) Assign_String_TA(&dest->Text_2A0, src->Text_2A0.c_str(), src->Text_2A0.Size);
    if (&dest->Text_2C0 != &src->Text_2C0) Assign_String_TA(&dest->Text_2C0, src->Text_2C0.c_str(), src->Text_2C0.Size);
    for (unsigned i = 0; i < 30; ++i) dest->Scalars[i] = src->Scalars[i];
    // Original loads/stores each adjacent qword pair together.
    for (unsigned i = 0; i < 6; i += 2) {
        const auto a = src->Quadwords[i], b = src->Quadwords[i + 1];
        dest->Quadwords[i] = a; dest->Quadwords[i + 1] = b;
    }
    for (unsigned i = 0; i < 4; ++i) {
        const auto a = src->More_Scalars[i];
        // The first four dwords are loaded together before any store.
        if (i == 0) {
            const auto b = src->More_Scalars[1], c = src->More_Scalars[2], d = src->More_Scalars[3];
            dest->More_Scalars[0] = a; dest->More_Scalars[1] = b;
            dest->More_Scalars[2] = c; dest->More_Scalars[3] = d;
            break;
        }
    }
    for (unsigned i = 4; i < 14; ++i) dest->More_Scalars[i] = src->More_Scalars[i];
    if (&dest->Final_Text != &src->Final_Text) Assign_String_TA(&dest->Final_Text, src->Final_Text.c_str(), src->Final_Text.Size);
    for (unsigned i = 0; i < 6; ++i) {
        for (unsigned bit = 0; bit < 8; ++bit) {
            const auto mask = static_cast<std::uint8_t>(1u << bit);
            dest->Flags[i] ^= (dest->Flags[i] ^ src->Flags[i]) & mask;
        }
    }
    for (unsigned bit = 0; bit < 2; ++bit) {
        const auto mask = static_cast<std::uint8_t>(1u << bit);
        dest->Flags[6] ^= (dest->Flags[6] ^ src->Flags[6]) & mask;
    }
    return self;
}
REIMPL_REPLACE(0x1402db9a0, leaf::Assign_Settings_Record_UG);

bool Check_Script_Type_Name_UG(void* self, void* script, double* result) {
    auto* holder = static_cast<Named_Type_Holder_UG*>(self);
    if (!holder->Type) return false;
    auto* names = Script_Type_Names_UG();
    auto* begin = names->First;
    auto* end = names->Last;
    if (end != begin) {
        for (auto* name = begin; name != end; ++name) game_stl::Tidy(name);
        names->Last = begin;
    }
    if (!Gather_Script_Strings_TX(script, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(), names)) return false;
    *result = 0.0;
    const auto count = names->size();
    if (count) {
        auto* type = holder->Type;
        auto* data = names->First;
        const auto capacity = type->Name.Capacity;
        for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < count; ++i) {
            const char* key = capacity >= 16 ? type->Name.Pointer : type->Name.Buffer;
            if (data[i].Size == type->Name.Size && std::memcmp(data[i].c_str(), key, data[i].Size) == 0) { *result = 1.0; break; }
        }
    }
    return true;
}
REIMPL_REPLACE(0x14064fd60, leaf::Check_Script_Type_Name_UG);
REIMPL_REPLACE(0x1407f6410, Destroy_Script_Type_Names_UG);
}

#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include <cmath>
namespace {
struct Render_List_UG {
    Cull_Link_UG* Head;
    std::uint8_t Padding[0x18];
    std::uint32_t Count;
    std::uint32_t Unknown;
    std::uint32_t Cached_Index;
    std::uint32_t Unknown2;
    Cull_Link_UG* Cached_Node;
};
static_assert(offsetof(Render_List_UG, Head) == 0);
static_assert(offsetof(Render_List_UG, Count) == 0x20);
static_assert(offsetof(Render_List_UG, Cached_Index) == 0x28);
static_assert(offsetof(Render_List_UG, Cached_Node) == 0x30);
struct Terrain_Lists_UG {
    std::uint8_t Prefix[0x130];
    void** Models;
    std::uint32_t Model_Count;
    std::uint8_t Padding[0x44];
    Render_List_UG Splines;
    std::uint8_t Gap[0x10];
    Render_List_UG Ribbons;
};
static_assert(offsetof(Terrain_Lists_UG, Models) == 0x130);
static_assert(offsetof(Terrain_Lists_UG, Model_Count) == 0x138);
static_assert(offsetof(Terrain_Lists_UG, Splines) == 0x180);
static_assert(offsetof(Terrain_Lists_UG, Ribbons) == 0x1c8);
struct Render_Bucket_UG { game_stl::Vector<std::uint64_t> Items; std::uint32_t Vertices; std::uint32_t Indices; std::uint8_t Padding[0x10]; };
static_assert(sizeof(Render_Bucket_UG) == 0x30);
static_assert(offsetof(Render_Bucket_UG, Items) == 0);
static_assert(offsetof(Render_Bucket_UG, Vertices) == 0x18);
static_assert(offsetof(Render_Bucket_UG, Indices) == 0x1c);
struct Terrain_Owner_UG { void* Vtable; Terrain_Lists_UG* Lists; std::uint8_t Padding[0x140]; Render_Bucket_UG Buckets[14]; };
static_assert(offsetof(Terrain_Owner_UG, Lists) == 8);
static_assert(offsetof(Terrain_Owner_UG, Buckets) == 0x150);
struct Model_UG { std::uint8_t Prefix[0x21c]; std::int32_t Bucket; };
static_assert(offsetof(Model_UG, Bucket) == 0x21c);
struct Ribbon_UG { std::uint8_t Prefix[0x59]; std::uint8_t Dead; std::uint8_t Padding[0xe6]; std::uint8_t Visible; };
static_assert(offsetof(Ribbon_UG, Dead) == 0x59);
static_assert(offsetof(Ribbon_UG, Visible) == 0x140);
struct Primitive_Totals_UG { std::uint32_t Unknown; std::uint32_t Vertices; std::uint32_t Indices; };
static_assert(offsetof(Primitive_Totals_UG, Vertices) == 4);
static_assert(offsetof(Primitive_Totals_UG, Indices) == 8);
struct Decoration_Task_UG { std::uint8_t Prefix[0x58]; std::uint32_t Vertices; std::uint32_t Primitives; std::uint32_t Indices; std::uint32_t Unknown; Terrain_Owner_UG* Owner; std::int32_t Mode; };
static_assert(offsetof(Decoration_Task_UG, Vertices) == 0x58);
static_assert(offsetof(Decoration_Task_UG, Primitives) == 0x5c);
static_assert(offsetof(Decoration_Task_UG, Indices) == 0x60);
static_assert(offsetof(Decoration_Task_UG, Owner) == 0x68);
static_assert(offsetof(Decoration_Task_UG, Mode) == 0x70);
void Populate_Models_UG(Terrain_Owner_UG* owner, const void* view, std::uint32_t& vertices, std::uint32_t& indices) {
    engine::graphics::Collect_Terrain_Decal_Buckets(owner,**static_cast<engine::graphics::Camera_Geometry* const*>(view),&vertices,&indices,engine::graphics::Decal_Source_Requires_Quality(owner)?engine::graphics::Shader_Quality():1);
}
void* Render_List_Element_UG(Render_List_UG& list, std::uint32_t index) {
    if (index == list.Cached_Index + 1) { list.Cached_Index = index; list.Cached_Node = list.Cached_Node->Next; }
    else if (index != list.Cached_Index) {
        list.Cached_Node = list.Head; list.Cached_Index = 0;
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(index); ++i) { list.Cached_Node = list.Cached_Node->Next; ++list.Cached_Index; }
    }
    return list.Cached_Node->Item_Member ? static_cast<std::uint8_t*>(list.Cached_Node->Item_Member) - 0x10 : nullptr;
}
struct Camera_Limits_UG { float Unknown; float Pitch_Min; float Pitch_Max; float Pitch_Scale; float Padding[4]; float Yaw_Min; float Yaw_Max; float Yaw_Scale; float Unknown2; float Zoom_Min; float Zoom_Max; float Zoom_Scale; };
static_assert(offsetof(Camera_Limits_UG, Pitch_Min) == 4);
static_assert(offsetof(Camera_Limits_UG, Pitch_Max) == 8);
static_assert(offsetof(Camera_Limits_UG, Pitch_Scale) == 0xc);
static_assert(offsetof(Camera_Limits_UG, Yaw_Min) == 0x20);
static_assert(offsetof(Camera_Limits_UG, Yaw_Max) == 0x24);
static_assert(offsetof(Camera_Limits_UG, Yaw_Scale) == 0x28);
static_assert(offsetof(Camera_Limits_UG, Zoom_Min) == 0x30);
static_assert(offsetof(Camera_Limits_UG, Zoom_Max) == 0x34);
static_assert(offsetof(Camera_Limits_UG, Zoom_Scale) == 0x38);
struct Camera_UG { std::uint8_t Prefix[0x10]; float Pitch; float Yaw; std::uint8_t Gap[0x30]; float Zoom; std::uint8_t Gap2[0x40]; std::uint8_t Mode; std::uint8_t Gap3[0x7f]; std::uint8_t Rotate; std::uint8_t Pan; std::uint8_t Custom_Limits; std::uint8_t Gap4[0x39]; Camera_Limits_UG* Limits; };
static_assert(offsetof(Camera_UG, Pitch) == 0x10);
static_assert(offsetof(Camera_UG, Yaw) == 0x14);
static_assert(offsetof(Camera_UG, Zoom) == 0x48);
static_assert(offsetof(Camera_UG, Mode) == 0x8c);
static_assert(offsetof(Camera_UG, Rotate) == 0x10c);
static_assert(offsetof(Camera_UG, Pan) == 0x10d);
static_assert(offsetof(Camera_UG, Custom_Limits) == 0x10e);
static_assert(offsetof(Camera_UG, Limits) == 0x148);
float Clamp_Camera_UG(float value, float low, float high) { return low > value ? low : (high < value ? high : value); }
}
namespace leaf {
void Populate_Terrain_Model_Buckets_UG(void* self, const void* view, void* output) {
    auto* totals = static_cast<Primitive_Totals_UG*>(output);
    // Accumulate per bucket, preserving additions to the caller's counters.
    auto* owner = static_cast<Terrain_Owner_UG*>(self);
    Populate_Models_UG(owner, view, totals->Vertices, totals->Indices);
}
REIMPL_REPLACE(0x1401919b0, leaf::Populate_Terrain_Model_Buckets_UG);
void* Construct_Terrain_Decoration_Task_UG(void* self, std::int32_t mode, void* view, void* terrain, void* argument) {
    if(mode==3||mode==5)return engine::graphics::Construct_Terrain_Spline_Task(self,view,terrain,argument,mode,engine::graphics::Terrain_Spline_Surface_Only()!=0);
    if(mode==2)return engine::graphics::Construct_Terrain_Ribbon_Task(self,view,terrain,argument,engine::graphics::Terrain_Ribbon_Debug()!=0,engine::graphics::Ribbon_Source_Requires_Quality(terrain)?engine::graphics::Shader_Quality():0);
    if(mode==1)return engine::graphics::Construct_Terrain_Decal_Task(self,view,terrain,argument,engine::graphics::Decal_Source_Requires_Quality(terrain)?engine::graphics::Shader_Quality():1);
    if(mode==0) {
        const auto quality=(engine::graphics::Shadow_Source_Requires_Quality(terrain)||engine::graphics::Render_Features().Stencil)?engine::graphics::Shader_Quality():1;
        return engine::graphics::Construct_Terrain_Shadow_Task(self,view,terrain,argument,quality);
    }
    if(mode==4)return engine::graphics::Construct_Terrain_Overlay_Task(self,view,terrain,argument);
    throw std::invalid_argument("Unknown terrain decoration task mode");
}
REIMPL_REPLACE(0x140194080, leaf::Construct_Terrain_Decoration_Task_UG);
bool Apply_Camera_Mouse_Delta_UG(void* self, float horizontal, float vertical, std::uint8_t zoom) {
    auto* camera = static_cast<Camera_UG*>(self);
    vertical *= 100.0f; horizontal *= 100.0f; // 0x1408007f0
    if (!camera->Rotate) {
        if (!camera->Pan) return false;
        Move_Camera_Plane_ND(self, -horizontal, -vertical); return true;
    }
    if (zoom) {
        Scroll_Camera_TX(self, vertical);
        auto* limits = camera->Custom_Limits ? camera->Limits : engine::camera::Tactical_Settings_As<Camera_Limits_UG>(engine::camera::Tactical_Kind::Unlocked);
        camera->Zoom = vertical * limits->Zoom_Scale + camera->Zoom;
        camera->Zoom = Clamp_Camera_UG(camera->Zoom, limits->Zoom_Min, limits->Zoom_Max);
        return true;
    }
    if (camera->Mode == 1) return true;
    auto* limits = camera->Custom_Limits ? camera->Limits : engine::camera::Tactical_Settings_As<Camera_Limits_UG>(engine::camera::Tactical_Kind::Unlocked);
    camera->Yaw = horizontal * limits->Yaw_Scale + camera->Yaw;
    if (camera->Mode == 0) {
        camera->Pitch = vertical * limits->Pitch_Scale + camera->Pitch;
        camera->Pitch = Clamp_Camera_UG(camera->Pitch, limits->Pitch_Min, limits->Pitch_Max);
    }
    float angle = camera->Yaw;
    if (angle > 180.0f) angle = reimpl::original<float (*)(float,float)>(0x140782638)(angle - 180.0f, 360.0f) - 180.0f;
    else if (angle < -180.0f) angle = 180.0f - reimpl::original<float (*)(float,float)>(0x140782638)(-180.0f - angle, 360.0f);
    camera->Yaw = angle;
    camera->Yaw = Clamp_Camera_UG(angle, limits->Yaw_Min, limits->Yaw_Max);
    // COMISS/JBE treats unordered absolute deltas as within the threshold.
    constexpr float threshold = 0.001f; // 0x14080350c
    if (std::fabs(horizontal) > threshold || (!(std::fabs(horizontal) > threshold) && std::fabs(vertical) > threshold)) {
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        if (mode) {
            // Signature from call site 0x1402cf0e6: RCX mode, XMM1 threshold,
            // XMM2 wrapped angle, R9 is zero (zoom false); RDX/R8 are float positions.
            using Notify = void (*)(void*, float, float, std::uintptr_t);
            (*static_cast<Notify**>(mode))[0x298 / 8](mode, threshold, angle, 0);
        }
    }
    return true;
}
REIMPL_REPLACE(0x1402cef10, leaf::Apply_Camera_Mouse_Delta_UG);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
struct Text_Pool_UG { void* Vtable; void* Source; void* Vector_Vtable; void** Objects; std::int32_t Count; std::uint32_t Capacity_Flags; std::int32_t Cursor; };
static_assert(offsetof(Text_Pool_UG, Source) == 8);
static_assert(offsetof(Text_Pool_UG, Vector_Vtable) == 0x10);
static_assert(offsetof(Text_Pool_UG, Objects) == 0x18);
static_assert(offsetof(Text_Pool_UG, Count) == 0x20);
static_assert(offsetof(Text_Pool_UG, Capacity_Flags) == 0x24);
static_assert(offsetof(Text_Pool_UG, Cursor) == 0x28);
struct Positioned_Text_UG { std::uint8_t Prefix[0x70]; game_stl::WString Text; };
static_assert(offsetof(Positioned_Text_UG, Text) == 0x70);
struct Teletype_UG {
    void* Vtable; std::uint8_t Gap[0x38]; void* Secondary_Vtable;
    std::uint8_t Gap2[0x1c]; std::int32_t Pixel_Height; void* Font;
    std::uint8_t Gap3[0x30]; float Color_A[4]; float Color_B[4];
    std::uint8_t Gap4[8]; float Rate; float Current_Rate; std::uint8_t White;
    std::uint8_t Gap5[3]; float Delay; float Current_Delay; float Color_C[4]; float Color_D[4];
    std::uint8_t Gap6[4]; game_stl::WString Text; std::uint8_t Primitive[0x40]; std::uint8_t Active;
};
static_assert(offsetof(Teletype_UG, Secondary_Vtable) == 0x40);
static_assert(offsetof(Teletype_UG, Pixel_Height) == 0x64);
static_assert(offsetof(Teletype_UG, Font) == 0x68);
static_assert(offsetof(Teletype_UG, Color_A) == 0xa0);
static_assert(offsetof(Teletype_UG, Color_B) == 0xb0);
static_assert(offsetof(Teletype_UG, Rate) == 0xc8);
static_assert(offsetof(Teletype_UG, Current_Rate) == 0xcc);
static_assert(offsetof(Teletype_UG, White) == 0xd0);
static_assert(offsetof(Teletype_UG, Delay) == 0xd4);
static_assert(offsetof(Teletype_UG, Current_Delay) == 0xd8);
static_assert(offsetof(Teletype_UG, Color_C) == 0xdc);
static_assert(offsetof(Teletype_UG, Color_D) == 0xec);
static_assert(offsetof(Teletype_UG, Text) == 0x100);
static_assert(offsetof(Teletype_UG, Primitive) == 0x120);
static_assert(offsetof(Teletype_UG, Active) == 0x160);
}
namespace leaf {
// The caller 0x1400503d0 ignores RAX; terminal 0x1401f9440 is a no-op destructor.
void Cache_Positioned_Text_UG(void* self, const void* text, std::int32_t x, std::int32_t y, float* color) {
    auto* pool = static_cast<Text_Pool_UG*>(self);
    auto* string = static_cast<const game_stl::WString*>(text);
    const float normalized_x = static_cast<float>(x) / static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float normalized_y = static_cast<float>(y) / static_cast<float>(Read_Second_Of_Zeroed_Pair());
    if (pool->Cursor < pool->Count) {
        auto* old = static_cast<Positioned_Text_UG*>(pool->Objects[pool->Cursor]);
        bool same = string->Size == old->Text.Size;
        if (same) same = std::memcmp(string->c_str(), old->Text.c_str(), string->Size * 2) == 0;
        if (same) {
            // Signatures from call sites 0x14005159a and 0x1400515b2: RCX receiver,
            // return XMM0. The implementations are pixel coordinate getters.
            using Get = float (*)(void*);
            if ((*reinterpret_cast<Get**>(old))[14](old) == static_cast<float>(x) &&
                (*reinterpret_cast<Get**>(old))[15](old) == static_cast<float>(y)) {
                ++pool->Cursor;
                 return;
            }
        }
        void* previous = pool->Objects[pool->Cursor];
        if (previous) { using Destroy = void* (*)(void*, std::uint32_t); (*static_cast<Destroy**>(previous))[0](previous, 1); }
        void* storage = game_stl::Game_New(0xc8);
        void* object = nullptr;
        if (storage) { float copy[4]; Copy_Float4(copy, color); object = Construct_Positioned_Draw_Text_TZ(storage, text, normalized_x, normalized_y, copy, pool->Source, 0, 0); }
        pool->Objects[pool->Cursor] = object;
    } else {
        void* storage = game_stl::Game_New(0xc8);
        void* object = nullptr;
        if (storage) { float copy[4]; Copy_Float4(copy, color); object = Construct_Positioned_Draw_Text_TZ(storage, text, normalized_x, normalized_y, copy, pool->Source, 0, 0); }
        const auto capacity = static_cast<std::int32_t>(pool->Capacity_Flags << 1) >> 1;
        if (pool->Count >= capacity) Resize_Pointer_Vector_BV(&pool->Vector_Vtable, static_cast<std::uint32_t>(capacity + (capacity / 10 < 10 ? 10 : capacity / 10)), 0, 1);
        pool->Objects[pool->Count] = object; ++pool->Count;
    }
    engine::ui::Append_UI_Primitive(engine::ui::Overlay_UI_Scene<void*>(), pool->Objects[pool->Cursor]);
    ++pool->Cursor;

}
REIMPL_REPLACE(0x1400514d0, leaf::Cache_Positioned_Text_UG);

bool Delete_Save_File_UG(void*, const void* wide_name) {
    auto* wide = static_cast<const game_stl::WString*>(wide_name);
    game_stl::String filename;
    Construct_Utf8_From_Wide_BV(&filename, wide->c_str());
    const char* narrowed = filename.c_str();
    game_stl::String suffix; suffix.Pointer = nullptr; suffix.Size = 0; suffix.Capacity = 15;
    const char* extension = *engine::application::Startup_Field<const char* >(&engine::application::Startup().Save_Extension);
    Assign_String_TA(&suffix, extension, std::strlen(extension));
    game_stl::String pattern;
    pattern.Size = 4; pattern.Capacity = 15;
    std::memcpy(pattern.Buffer, "\\%s.", 5); // immediate bytes in original
    game_stl::String prefix;
    Prepend_And_Move_Text_TZ(&prefix, engine::saves::Path_Text(engine::saves::Path_Kind::Directory), &pattern);
    game_stl::String combined;
    Concatenate_Moved_Strings_SV(&combined, 0, &prefix, &suffix); // dummy second argument is ignored by callee
    char path[272];
    Format_Narrow_Unbounded_Flagged_IY(path, combined.c_str(), narrowed);
    game_stl::Tidy(&combined); game_stl::Tidy(&prefix); game_stl::Tidy(&pattern);
    if (suffix.Capacity >= 16) game_stl::Deallocate_Bytes(suffix.Pointer, suffix.Capacity + 1);
    using Delete_File = BOOL (WINAPI*)(LPCSTR);
    const bool result = (*reimpl::at<Delete_File>(reimpl::Import::KERNEL32_DeleteFileA))(path) != 0; // IAT verified below
    if (filename.Capacity >= 16) game_stl::Deallocate_Bytes(filename.Pointer, filename.Capacity + 1);
    return result;
}
REIMPL_REPLACE(0x1400548d0, leaf::Delete_Save_File_UG);

void* Construct_Teletype_Text_UG(void* self, const void* text, float x, float y, float* color, void* source, std::uint8_t image, std::uint8_t flag, float rate, std::uint8_t white, float delay) {return engine::graphics::Construct_Teletype_Text(self,text,x,y,color,source,image,flag,rate,white,delay);}
REIMPL_REPLACE(0x140278010, leaf::Construct_Teletype_Text_UG);
}

#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/core/debug.hpp"
namespace {
struct Token_UG { std::uint32_t Kind; std::uint32_t Padding; game_stl::String Text; std::uint32_t Number; std::uint8_t End_Line; };
static_assert(offsetof(Token_UG, Kind) == 0);
static_assert(offsetof(Token_UG, Text) == 8);
static_assert(offsetof(Token_UG, Number) == 0x28);
static_assert(offsetof(Token_UG, End_Line) == 0x2c);
struct Token_Node_UG { Token_Node_UG* Next; Token_Node_UG* Prev; Token_UG Token; };
static_assert(offsetof(Token_Node_UG, Next) == 0);
static_assert(offsetof(Token_Node_UG, Token) == 0x10);
struct Child_Node_UG { Child_Node_UG* Next; Child_Node_UG* Prev; void* Value; };
static_assert(offsetof(Child_Node_UG, Next) == 0);
static_assert(offsetof(Child_Node_UG, Prev) == 8);
static_assert(offsetof(Child_Node_UG, Value) == 0x10);
struct Gadget_Children_UG { std::uint8_t Prefix[0xc8]; Child_Node_UG* Head; std::uint64_t Count; };
static_assert(offsetof(Gadget_Children_UG, Head) == 0xc8);
static_assert(offsetof(Gadget_Children_UG, Count) == 0xd0);
struct Text_Gadget_UG { void* Vtable; std::uint32_t Id; std::uint32_t Unknown; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Normalized[4]; std::uint8_t Padding[4]; game_stl::WString Text; };
static_assert(offsetof(Text_Gadget_UG, Id) == 8);
static_assert(offsetof(Text_Gadget_UG, Name) == 0x10);
static_assert(offsetof(Text_Gadget_UG, Kind) == 0x30);
static_assert(offsetof(Text_Gadget_UG, Pixels) == 0x34);
static_assert(offsetof(Text_Gadget_UG, Normalized) == 0x44);
static_assert(offsetof(Text_Gadget_UG, Text) == 0x58);
void Append_Gadget_UG(Gadget_Children_UG* parent, void* child, std::uintptr_t message) {
    auto* head = parent->Head;
    if (parent->Count == 0xaaaaaaaaaaaaaaa) { reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(message)); __assume(0); }
    auto* node = static_cast<Child_Node_UG*>(game_stl::Game_New(0x18));
    node->Value = child; ++parent->Count;
    auto* prev = head->Prev;
    node->Next = head; node->Prev = prev; head->Prev = node; prev->Next = node;
}
void Copy_Token_UG(Token_UG& output, const Token_UG& input) {
    output.Kind = input.Kind;
    if (&output.Text != &input.Text) leaf::Assign_String_TA(&output.Text, input.Text.c_str(), input.Text.Size);
    output.Number = input.Number; output.End_Line = input.End_Line;
}
}
namespace leaf {
bool Build_GUI_Token_UG(void*, void* result, const void* source, std::uint32_t limit, const std::uint32_t* position) {
    return engine::gui::script::Build_Token(*static_cast<engine::gui::script::Token*>(result),*static_cast<const game_stl::String*>(source),limit,*position);
}
REIMPL_REPLACE(0x1401df3e0, leaf::Build_GUI_Token_UG);
void Parse_Text_Gadget_UG(void*,void* parent,void* input) {
    engine::ui::Parse_RC_Text(*static_cast<engine::ui::Dialog*>(parent),*static_cast<engine::gui::script::Token_Node**>(input));
}
REIMPL_REPLACE(0x1401decf0, leaf::Parse_Text_Gadget_UG);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
namespace {
struct Pair_UG { std::uint32_t Words[2]; };
struct Triple_UG { std::uint32_t Words[3]; };
struct Loaded_State_UG {
    std::uint8_t Prefix[0x10]; std::uint64_t Object; std::uint32_t Value_A; std::uint32_t Value_B;
    std::uint64_t Value_C; Triple_UG Position; std::uint32_t Value_D; std::uint32_t Value_E; std::uint32_t Unknown;
    game_stl::Vector<std::uint32_t> First; game_stl::Vector<Pair_UG> Pairs; game_stl::Vector<Triple_UG> Triples;
    game_stl::Vector<std::uint32_t> Second; game_stl::Vector<std::uint32_t> Third;
};
static_assert(offsetof(Loaded_State_UG, Object) == 0x10);
static_assert(offsetof(Loaded_State_UG, Value_A) == 0x18);
static_assert(offsetof(Loaded_State_UG, Value_B) == 0x1c);
static_assert(offsetof(Loaded_State_UG, Value_C) == 0x20);
static_assert(offsetof(Loaded_State_UG, Position) == 0x28);
static_assert(offsetof(Loaded_State_UG, Value_D) == 0x34);
static_assert(offsetof(Loaded_State_UG, Value_E) == 0x38);
static_assert(offsetof(Loaded_State_UG, First) == 0x40);
static_assert(offsetof(Loaded_State_UG, Pairs) == 0x58);
static_assert(offsetof(Loaded_State_UG, Triples) == 0x70);
static_assert(offsetof(Loaded_State_UG, Second) == 0x88);
static_assert(offsetof(Loaded_State_UG, Third) == 0xa0);
}
namespace leaf {
std::uint32_t Load_Nested_State_UG(void* self, void* source) {
    auto* state = static_cast<Loaded_State_UG*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(source);
    std::uint8_t okay = 1;
    while (reader->Open_Chunk()) {
        const auto chunk = reader->Cur_Chunk_Id();
        if (chunk == 0) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                    case 1: { std::uint64_t saved = 0; okay &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr)); foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self)); break; }
                    case 2: okay &= static_cast<std::uint8_t>(reader->Read(&state->Object, 8, nullptr)); if (state->Object) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&state->Object), state->Object, 0, 0); break;
                    case 3: reader->Read(&state->Value_A, 4, nullptr); break;
                    case 4: reader->Read(&state->Value_C, 8, nullptr); break;
                    case 5: reader->Read(&state->Value_B, 4, nullptr); break;
                    case 6: reader->Read(&state->Position, 12, nullptr); break;
                    case 7: reader->Read(&state->Value_D, 4, nullptr); break;
                    case 8: reader->Read(&state->Value_E, 4, nullptr); break;
                    default: okay = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
        } else if (chunk == 9) {
            while (reader->Open_Chunk()) {
                switch (reader->Cur_Chunk_Id()) {
                    case 10: okay &= static_cast<std::uint8_t>(Read_Dword_Vector_TX(reader, &state->First)); break;
                    case 11: {
                        state->Pairs.Last = state->Pairs.First;
                        std::uint8_t valid = 1;
                        while (reader->Open_Micro_Chunk()) {
                            Pair_UG pair{};
                            if (reader->Cur_Micro_Chunk_Id() == 3) {
                                valid &= static_cast<std::uint8_t>(reader->Read(&pair, 8, nullptr));
                                if (valid) {
                                    if (state->Pairs.Last == state->Pairs.End) Insert_Pair32_Allocated_SY(&state->Pairs, state->Pairs.Last, &pair);
                                    else *state->Pairs.Last++ = pair;
                                }
                            }
                            reader->Close_Micro_Chunk();
                        }
                        okay &= valid; break;
                    }
                    case 12: {
                        state->Triples.Last = state->Triples.First;
                        std::uint8_t valid = 1;
                        while (reader->Open_Micro_Chunk()) {
                            Triple_UG triple{};
                            if (reader->Cur_Micro_Chunk_Id() == 3) {
                                valid &= static_cast<std::uint8_t>(reader->Read(&triple, 12, nullptr));
                                if (valid) {
                                    if (state->Triples.Last == state->Triples.End) Insert_Triple_SJ(&state->Triples, state->Triples.Last, &triple);
                                    else *state->Triples.Last++ = triple;
                                }
                            }
                            reader->Close_Micro_Chunk();
                        }
                        okay &= valid; break;
                    }
                    case 13: okay &= static_cast<std::uint8_t>(Read_Dword_Vector_TX(reader, &state->Second)); break;
                    case 14: okay &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader, &state->Third)); break;
                    default: okay = 0; break;
                }
                reader->Close_Chunk();
            }
        } else okay = 0;
        reader->Close_Chunk();
    }
    // Jump-table RVAs at 0x140657450 decoded and checked against cases 1..8.
    return okay;
}
REIMPL_REPLACE(0x1406570e0, leaf::Load_Nested_State_UG);
}

#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/net/bit_stream.hpp"
namespace {
struct Key_List_UG { void* Head; std::uint64_t Count; std::uint8_t Unknown[8]; };
struct Player_Key_Node_UG { Player_Key_Node_UG* Next; Player_Key_Node_UG* Prev; std::uint8_t Unknown[0x10]; std::uint8_t Key[0x20]; };
static_assert(offsetof(Player_Key_Node_UG, Next) == 0);
static_assert(offsetof(Player_Key_Node_UG, Prev) == 8);
static_assert(offsetof(Player_Key_Node_UG, Key) == 0x20);
struct Player_Filters_UG {
    std::uint8_t Prefix[0x1b0]; Key_List_UG Flags_A; Key_List_UG Flags_B; Key_List_UG Flags_C;
    std::uint8_t Value_A[0x38]; Player_Key_Node_UG* Special_Head; std::uint64_t Special_Count;
    std::uint8_t Padding[0x10]; Key_List_UG Flags_D; std::uint8_t Value_B[0x20]; std::uint8_t Value_C[0x20]; std::uint8_t Value_D[0x20]; Key_List_UG Flags_E;
};
static_assert(offsetof(Player_Filters_UG, Flags_A) == 0x1b0);
static_assert(offsetof(Player_Filters_UG, Flags_B) == 0x1c8);
static_assert(offsetof(Player_Filters_UG, Flags_C) == 0x1e0);
static_assert(offsetof(Player_Filters_UG, Value_A) == 0x1f8);
static_assert(offsetof(Player_Filters_UG, Special_Head) == 0x230);
static_assert(offsetof(Player_Filters_UG, Special_Count) == 0x238);
static_assert(offsetof(Player_Filters_UG, Flags_D) == 0x250);
static_assert(offsetof(Player_Filters_UG, Value_B) == 0x268);
static_assert(offsetof(Player_Filters_UG, Value_C) == 0x288);
static_assert(offsetof(Player_Filters_UG, Value_D) == 0x2a8);
static_assert(offsetof(Player_Filters_UG, Flags_E) == 0x2c8);
struct Filter_Effect_UG { std::uint8_t Prefix[0x178]; std::int32_t Index; float Values[5]; std::uint8_t Flags[5]; };
static_assert(offsetof(Filter_Effect_UG, Index) == 0x178);
static_assert(offsetof(Filter_Effect_UG, Values) == 0x17c);
static_assert(offsetof(Filter_Effect_UG, Flags) == 0x190);
struct Profile_UG { std::uint8_t Prefix[0x20]; game_stl::WString Name; std::uint8_t Gap[0x50]; std::uint32_t Color; std::uint32_t Faction; std::uint32_t Team; std::uint32_t Unknown; std::int32_t Location; std::uint8_t Gap2[0x14]; std::int32_t State; std::uint8_t Rest[0x11c]; };
static_assert(sizeof(Profile_UG) == 0x1d8);
static_assert(offsetof(Profile_UG, Name) == 0x20);
static_assert(offsetof(Profile_UG, Color) == 0x90);
static_assert(offsetof(Profile_UG, Faction) == 0x94);
static_assert(offsetof(Profile_UG, Team) == 0x98);
static_assert(offsetof(Profile_UG, Location) == 0xa0);
static_assert(offsetof(Profile_UG, State) == 0xb8);
struct Profile_Owner_UG { std::uint8_t Prefix[0xc4]; std::uint8_t Sent; std::uint8_t Gap[0xb]; Profile_UG* Profiles; std::int32_t Count; std::uint8_t Gap2[0x13c]; std::uint32_t Sequence; std::uint32_t Session; };
static_assert(offsetof(Profile_Owner_UG, Sent) == 0xc4);
static_assert(offsetof(Profile_Owner_UG, Profiles) == 0xd0);
static_assert(offsetof(Profile_Owner_UG, Count) == 0xd8);
static_assert(offsetof(Profile_Owner_UG, Sequence) == 0x218);
static_assert(offsetof(Profile_Owner_UG, Session) == 0x21c);
struct Profile_Packet_UG { BitStreamClass Base; std::uint8_t Gap[0x28]; std::uint32_t Kind; std::uint32_t Unknown; std::uint32_t Sequence; };
static_assert(offsetof(Profile_Packet_UG, Kind) == 0x78);
static_assert(offsetof(Profile_Packet_UG, Sequence) == 0x80);
struct Listbox_UG {
    void* Vtable; std::uint32_t Id; std::uint32_t Unknown; game_stl::String Name;
    std::uint32_t Kind; std::uint32_t Pixel_X; std::uint32_t Pixel_Y; std::int32_t Pixel_Width; std::int32_t Pixel_Height;
    float Normalized[4]; std::uint8_t Gap[0x7c]; void* Owner; std::uint8_t Gap2[8]; void* Child;
    std::uint8_t Gap3[0xb8]; std::uint16_t Flags;
};
static_assert(offsetof(Listbox_UG, Name) == 0x10);
static_assert(offsetof(Listbox_UG, Kind) == 0x30);
static_assert(offsetof(Listbox_UG, Pixel_X) == 0x34);
static_assert(offsetof(Listbox_UG, Pixel_Y) == 0x38);
static_assert(offsetof(Listbox_UG, Pixel_Width) == 0x3c);
static_assert(offsetof(Listbox_UG, Pixel_Height) == 0x40);
static_assert(offsetof(Listbox_UG, Normalized) == 0x44);
static_assert(offsetof(Listbox_UG, Owner) == 0xd0);
static_assert(offsetof(Listbox_UG, Child) == 0xe0);
static_assert(offsetof(Listbox_UG, Flags) == 0x1a0);
}
namespace leaf {
bool Clear_Player_Effect_Filters_UG(void* self, void* object) {
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!object || !mode) return false;
    // Signature from call site 0x1406f13eb: only RCX is defined, AL tested.
    using Enabled = bool (*)(void*);
    if (!(*static_cast<Enabled**>(mode))[0xf0 / 8](mode)) return false;
    foundation::OwnedTrivialVector<std::int32_t> players;
    players.IsAllocated=-1;
    Collect_Related_Player_IDs_CP(self, object, players.Storage());
    auto* effect = static_cast<Filter_Effect_UG*>(self);
    const auto count = players.Count();
    for (std::int32_t i = 0; i < count; ++i) {
        const auto id = players[i];
        // Signature from call site 0x1406f147b: RCX mode, EDX player id, RAX pointer.
        using Get_Player = void* (*)(void*, std::int32_t);
        auto* player = static_cast<Player_Filters_UG*>((*static_cast<Get_Player**>(mode))[0x220 / 8](mode, id));
        if (!player) continue;
        auto clear_value = [&](void* field) {
            std::uint8_t key[0x38];
            void* value = Init_Object_Key_From_Name(self, key, object, 0);
            Remove_Matching_Keys_TZ(field, value, &effect->Index);
            Clear_Object_Key_Record(key);
        };
        if (effect->Values[0] != 1.0f) { clear_value(player->Value_A); Mark_Filtered_Objects_MC(self, id); }
        if (effect->Values[1] != 1.0f) {
            std::uint8_t key[0x38];
            auto* value = static_cast<const leaf_h::RecordKey*>(Init_Object_Key_From_Name(self, key, object, 0));
            for (auto* node = player->Special_Head->Next; node != player->Special_Head;) {
                const bool match = leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(node->Key), value);
                auto* next = node->Next;
                if (match) { node->Prev->Next = next; node->Next->Prev = node->Prev; --player->Special_Count; Clear_Object_Key_Record(node->Key); game_stl::Game_Delete(node, 0x40); }
                node = next;
            }
            Clear_Object_Key_Record(key);
        }
        if (effect->Values[2] != 1.0f) clear_value(player->Value_B);
        if (effect->Values[3] != 1.0f) clear_value(player->Value_C);
        if (effect->Values[4] != 1.0f) clear_value(player->Value_D);
        Key_List_UG* lists[] = {&player->Flags_A, &player->Flags_B, &player->Flags_C, &player->Flags_D, &player->Flags_E};
        for (unsigned j = 0; j < 5; ++j) if (effect->Flags[j] == 1) {
            std::uint8_t key[0x38]; void* value = Init_Object_Key_From_Name(self, key, object, 0);
            reimpl::original<bool (*)(void*, const void*)>(0x1403a5920)(lists[j], value); Clear_Object_Key_Record(key);
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406f13b0, leaf::Clear_Player_Effect_Filters_UG);

void Broadcast_Local_Profile_UG(void* self) {
    void* sender = net::Primary_Handler_As<void>();
    if (!sender) return;
    auto* local = static_cast<Profile_UG*>(Get_Local_Player_Locked_BQ(self));
    if (!local) return;
    auto* packet = static_cast<Profile_Packet_UG*>(Acquire_Packet_PO(net::Primary_Packet_Pool(), 0));
    if (!packet) return;
    // BitStreamClass slot 0 Reset, call site 0x14033990f has only RCX defined.
    packet->Base.Reset(); packet->Kind = 1;
    auto* owner = static_cast<Profile_Owner_UG*>(self);
    const auto sequence = owner->Sequence++; packet->Sequence = sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4), packet);
    packet->Base.Write_Bits(owner->Session, 32);
    packet->Base.Write_Bits(9, 8);
    packet->Base.Write_Bits(static_cast<std::uint8_t>(owner->Count), 8);
    game_stl::String description; description.Pointer = nullptr; description.Size = 0; description.Capacity = 15;
    for (std::int32_t i = 0; i < owner->Count; ++i) {
        auto& profile = owner->Profiles[i];
        if (profile.State != 2 || profile.Name.Size != local->Name.Size || std::memcmp(profile.Name.c_str(), local->Name.c_str(), profile.Name.Size * 2)) continue;
        char formatted[256];
        Format_Narrow_Unbounded_Flagged_IY(formatted, ";L%02XC%02XF%02XT%01X", profile.Location == -1 ? 15 : profile.Location, profile.Color, profile.Faction, profile.Team);
        Append_String_TY(&description, formatted, std::strlen(formatted));
    }
    packet->Base.Write_String(*reinterpret_cast<std::string*>(&description));
    Broadcast_And_Remove_Packet_TC(self, packet, sender);
    owner->Sent = 1; local->State = 3;
    Copy_Local_Profile_UB(self);
    if (description.Capacity >= 16) game_stl::Deallocate_Bytes(description.Pointer, description.Capacity + 1);
}
REIMPL_REPLACE(0x1403398a0, leaf::Broadcast_Local_Profile_UG);

void Create_Child_Listbox_UG(void* self, void* parent) {engine::ui::Attach_Combobox(self,parent);}
REIMPL_REPLACE(0x1401e8f60, leaf::Create_Child_Listbox_UG);
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Visibility_Node_UG { Visibility_Node_UG* Next; Visibility_Node_UG* Prev; std::uint32_t Level; std::int32_t Expiry; std::uint32_t Hash; std::uint32_t Padding; leaf_h::RecordKey Key; };
static_assert(sizeof(Visibility_Node_UG) == 0x40);
static_assert(offsetof(Visibility_Node_UG, Next) == 0);
static_assert(offsetof(Visibility_Node_UG, Prev) == 8);
static_assert(offsetof(Visibility_Node_UG, Level) == 0x10);
static_assert(offsetof(Visibility_Node_UG, Expiry) == 0x14);
static_assert(offsetof(Visibility_Node_UG, Hash) == 0x18);
static_assert(offsetof(Visibility_Node_UG, Key) == 0x20);
struct Visibility_List_UG { Visibility_Node_UG* Head; std::uint64_t Count; std::int32_t Minimum; std::int32_t Maximum; std::uint8_t Has_Minimum; std::uint8_t Has_Maximum; };
static_assert(offsetof(Visibility_List_UG, Head) == 0);
static_assert(offsetof(Visibility_List_UG, Count) == 8);
static_assert(offsetof(Visibility_List_UG, Minimum) == 0x10);
static_assert(offsetof(Visibility_List_UG, Maximum) == 0x14);
static_assert(offsetof(Visibility_List_UG, Has_Minimum) == 0x18);
static_assert(offsetof(Visibility_List_UG, Has_Maximum) == 0x19);
struct Visibility_Owner_UG { std::uint8_t Prefix[0xc8]; void** Allies; std::int32_t Ally_Count; std::uint8_t Gap[0xc]; void** Others; std::int32_t Other_Count; std::uint8_t Gap2[0xcc]; Visibility_List_UG** Lists; };
static_assert(offsetof(Visibility_Owner_UG, Allies) == 0xc8);
static_assert(offsetof(Visibility_Owner_UG, Ally_Count) == 0xd0);
static_assert(offsetof(Visibility_Owner_UG, Others) == 0xe0);
static_assert(offsetof(Visibility_Owner_UG, Other_Count) == 0xe8);
static_assert(offsetof(Visibility_Owner_UG, Lists) == 0x1b8);
struct Visibility_Object_UG { std::uint8_t Prefix[0x38]; std::uint8_t Signal_Object[0x80]; Visibility_Owner_UG* Visibility; };
static_assert(offsetof(Visibility_Object_UG, Signal_Object) == 0x38);
static_assert(offsetof(Visibility_Object_UG, Visibility) == 0xb8);
struct Visibility_Behavior_UG { void* Vtable; std::uint8_t Gap[0x20]; Visibility_Object_UG* Object; };
static_assert(offsetof(Visibility_Behavior_UG, Object) == 0x28);
struct Visibility_Player_UG { std::uint8_t Prefix[0x48]; std::int32_t Index; std::int32_t Id; std::uint8_t Gap[0x18]; void* Faction; };
static_assert(offsetof(Visibility_Player_UG, Index) == 0x48);
static_assert(offsetof(Visibility_Player_UG, Id) == 0x4c);
static_assert(offsetof(Visibility_Player_UG, Faction) == 0x68);
struct Visibility_Id_UG { std::uint8_t Prefix[4]; std::int32_t Id; };
static_assert(offsetof(Visibility_Id_UG, Id) == 4);
struct Owner_Id_UG { std::uint8_t Prefix[0xc]; std::int32_t Id; };
static_assert(offsetof(Owner_Id_UG, Id) == 0xc);
struct Visibility_Signal_UG { void* Vtable; std::int32_t Level; std::uint32_t Padding; void* Player; };
static_assert(offsetof(Visibility_Signal_UG, Level) == 8);
static_assert(offsetof(Visibility_Signal_UG, Player) == 0x10);
}
namespace leaf {
void Update_Player_Visibility_UG(void* self, void* player_object) {
    auto* behavior = static_cast<Visibility_Behavior_UG*>(self);
    auto* player = static_cast<Visibility_Player_UG*>(player_object);
    auto* visibility = behavior->Object->Visibility;
    // Signature from call site 0x1403fd0b5: RCX behavior, RDX player survives entry.
    using Get_Owner = Owner_Id_UG* (*)(void*,void*);
    auto* owner = (*reinterpret_cast<Get_Owner**>(self))[0x98 / 8](self, player_object);
    std::int32_t level = -1;
    if (owner->Id != player->Id) {
        std::uint32_t flags = 0;
        game_stl::String faction;
        auto match_faction = [&](const char* name, std::uint64_t size) {
            faction.Pointer = nullptr; faction.Size = size; faction.Capacity = 15;
            std::memcpy(faction.Buffer, name, static_cast<std::size_t>(size)); faction.Buffer[size] = 0;
            void* found = Find_Named_Element_Entry((&engine::factions::Primary()), &faction);
            const bool equal = player->Faction == found;
            if (faction.Capacity >= 16) game_stl::Deallocate_Bytes(faction.Pointer, faction.Capacity + 1);
            return equal;
        };
        if (match_faction("Rebel", 5)) flags = 0x11;
        else if (!match_faction("Empire", 6) && match_faction("Underworld", 10)) flags = 0x11;
        for (std::int32_t i = 0; i < visibility->Ally_Count; ++i) {
            void* ally = visibility->Allies[i]; if (!ally) return;
            if (static_cast<Visibility_Id_UG*>(Get_Cached_Owner_Value_KR(ally))->Id == player->Id) { flags = 0x71; break; }
        }
        for (std::int32_t i = 0; i < visibility->Other_Count; ++i) {
            if (static_cast<Visibility_Id_UG*>(Get_Cached_Owner_Value_KR(visibility->Others[i]))->Id == player->Id) { flags |= 0x191; break; }
        }
        Prune_Key_Record_List_JK(visibility->Lists[player->Index]);
        leaf_h::RecordKey key;
        auto* identity = leaf_h::Key_Init_From_Source(&key, reinterpret_cast<const leaf_h::RecordSource*>(behavior->Object), 1, 0);
        auto* list = visibility->Lists[player->Index];
        const float duration = (-1.0f);
        std::int32_t expiry = 0;
        if (duration > 0.0f) {
            const auto frame = Get_Registry_Value10();
            const float count = Get_Global_Count_As_Float_RV();
            expiry = static_cast<std::int32_t>(static_cast<std::int64_t>(count * duration + *reimpl::at<float>(0x1408007c0))) + frame;
        } else if (duration == (-0x1p+0f)) expiry = -1;
        Visibility_Node_UG* found = nullptr;
        for (auto* node = list->Head->Next; node != list->Head; node = node->Next) if (!leaf_h::Record_Key_Not_Equal(&node->Key, identity)) { found = node; break; }
        if (found) {
            found->Level = flags; found->Expiry = expiry;
            found->Hash = crc32_bytes_Entry("", 0, 0);
        } else {
            leaf_h::RecordKey copied;
            Copy_Object_Key_Record_Entry(&copied, identity);
            const auto hash = crc32_bytes_Entry("", 0, 0);
            auto* head = list->Head;
            if (list->Count == 0x3ffffffffffffff) { reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0)); __assume(0); }
            auto* node = static_cast<Visibility_Node_UG*>(game_stl::Game_New(0x40));
            node->Level = flags; node->Expiry = expiry; node->Hash = hash;
            Copy_Object_Key_Record_Entry(&node->Key, &copied);
            ++list->Count; auto* prev = head->Prev;
            node->Prev = prev; node->Next = head; head->Prev = node; prev->Next = node;
            Clear_Object_Key_Record(&copied);
        }
        Clear_Object_Key_Record(&key);
        // Stateless native dword OR; no original functor table is needed.
        level = 0;
        list = visibility->Lists[player->Index];
        for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
            if (node == list->Head->Next) level = static_cast<std::int32_t>(node->Level);
            else {
                // BitwiseOr<tVisibilityLevelType> slot 0 (0x1403f3780).
                // Signature from call site 0x1403fd4a6: RCX reducer, RDX current, R8 value.
                level = static_cast<std::int32_t>(leaf::Or_Dword_Inputs_RX(nullptr,reinterpret_cast<const std::uint32_t*>(&level),&node->Level));
            }
        }
        if (list->Has_Minimum == 1 && level < list->Minimum) level = list->Minimum;
        if (list->Has_Maximum == 1 && level > list->Maximum) level = list->Maximum;
    }
    Visibility_Signal_UG signal;
    engine::signals::Install_Visibility_Data(&signal);
    signal.Level = level; signal.Player = player_object;
    void* object = behavior->Object;
    void* receiver = object ? static_cast<Visibility_Object_UG*>(object)->Signal_Object : nullptr;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(), receiver, 14, reinterpret_cast<std::uintptr_t>(&signal));
}
REIMPL_REPLACE(0x1403fd080, leaf::Update_Player_Visibility_UG);
}

#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
namespace {
struct Cell_UG { std::int32_t X; std::int32_t Y; };
static_assert(sizeof(Cell_UG) == 8);
struct Grid_Path_Node_UG { Cell_UG Cell; std::uint64_t Unknown; Grid_Path_Node_UG* Previous; };
static_assert(sizeof(Grid_Path_Node_UG) == 0x18);
static_assert(offsetof(Grid_Path_Node_UG, Cell) == 0);
static_assert(offsetof(Grid_Path_Node_UG, Previous) == 0x10);
struct Search_Node_UG { Grid_Path_Node_UG* Node; float Cost; float Score; std::uint32_t Depth; std::uint32_t Unknown; };
static_assert(sizeof(Search_Node_UG) == 0x18);
static_assert(offsetof(Search_Node_UG, Node) == 0);
static_assert(offsetof(Search_Node_UG, Cost) == 8);
static_assert(offsetof(Search_Node_UG, Score) == 0xc);
static_assert(offsetof(Search_Node_UG, Depth) == 0x10);
struct Grid_Search_UG {
    void* Vtable; game_stl::Vector<Search_Node_UG> Search_Nodes; std::uint32_t Search_Used; std::uint32_t Unknown;
    game_stl::Vector<Search_Node_UG*> Heap; std::uint32_t Heap_Count; std::uint32_t Unknown2;
    game_stl::Vector<Grid_Path_Node_UG> Path_Nodes; std::uint32_t Path_Used; std::uint32_t Unknown3;
    float* Costs; std::uint8_t Gap[0x10]; std::uint32_t* Closed; std::uint8_t Gap2[0x68]; std::uint32_t* Stamps;
    std::uint8_t Gap3[0x1c]; float Target_X; float Target_Y; std::uint8_t Gap4[4]; void* Object;
    std::uint8_t Gap5[0x20]; std::uint8_t Use_Threat; std::uint8_t Gap6[7]; Cell_UG Start; Cell_UG Goal; std::uint32_t Stamp;
};
static_assert(offsetof(Grid_Search_UG, Search_Nodes) == 0x8);
static_assert(offsetof(Grid_Search_UG, Search_Used) == 0x20);
static_assert(offsetof(Grid_Search_UG, Heap) == 0x28);
static_assert(offsetof(Grid_Search_UG, Heap_Count) == 0x40);
static_assert(offsetof(Grid_Search_UG, Path_Nodes) == 0x48);
static_assert(offsetof(Grid_Search_UG, Path_Used) == 0x60);
static_assert(offsetof(Grid_Search_UG, Costs) == 0x68);
static_assert(offsetof(Grid_Search_UG, Closed) == 0x80);
static_assert(offsetof(Grid_Search_UG, Stamps) == 0xf0);
static_assert(offsetof(Grid_Search_UG, Target_X) == 0x114);
static_assert(offsetof(Grid_Search_UG, Target_Y) == 0x118);
static_assert(offsetof(Grid_Search_UG, Object) == 0x120);
static_assert(offsetof(Grid_Search_UG, Use_Threat) == 0x148);
static_assert(offsetof(Grid_Search_UG, Start) == 0x150);
static_assert(offsetof(Grid_Search_UG, Goal) == 0x158);
static_assert(offsetof(Grid_Search_UG, Stamp) == 0x160);
struct Grid_Cell_Record_UG { std::uint8_t Data[0x1c]; };
static_assert(sizeof(Grid_Cell_Record_UG) == 0x1c);
Grid_Path_Node_UG* Allocate_Path_Node_UG(Grid_Search_UG* search) {
    const auto index = search->Path_Used;
    if (static_cast<std::uint64_t>(index) >= search->Path_Nodes.size()) return nullptr;
    ++search->Path_Used; return search->Path_Nodes.First + index;
}
Search_Node_UG* Allocate_Search_Node_UG(Grid_Search_UG* search) { const auto index = search->Search_Used++; return search->Search_Nodes.First + index; }
void Push_Search_UG(Grid_Search_UG* search, Search_Node_UG* node) {
    if (static_cast<std::uint64_t>(search->Heap_Count) >= search->Heap.size() - 1) return;
    std::uint32_t index = ++search->Heap_Count;
    while (index > 1) {
        auto* parent = search->Heap.First[index >> 1];
        if (!(parent->Score > node->Score)) break;
        search->Heap.First[index] = parent; index >>= 1;
    }
    search->Heap.First[index] = node;
}
Search_Node_UG* Pop_Search_UG(Grid_Search_UG* search) {
    auto* result = search->Heap.First[1];
    search->Heap.First[1] = search->Heap.First[search->Heap_Count]; --search->Heap_Count;
    std::uint32_t index = 1;
    for (;;) {
        const auto left = index * 2, right = left + 1;
        auto best = index;
        if (left <= search->Heap_Count && search->Heap.First[best]->Score > search->Heap.First[left]->Score) best = left;
        if (right <= search->Heap_Count && search->Heap.First[best]->Score > search->Heap.First[right]->Score) best = right;
        if (best == index) break;
        auto* old = search->Heap.First[index]; search->Heap.First[index] = search->Heap.First[best]; search->Heap.First[best] = old; index = best;
    }
    return result;
}
}
namespace leaf {
bool Find_Grid_Path_UG(void* self, void* output) {
    auto* search = static_cast<Grid_Search_UG*>(self);
    const auto width = engine::modes::Terrain_Grid().Width;
    const auto height = engine::modes::Terrain_Grid().Height;
    if (search->Start.X == search->Goal.X && search->Start.Y == search->Goal.Y) {
        float point[3] = {static_cast<float>(search->Start.X) * engine::modes::Terrain_Grid().Cell_Width, static_cast<float>(search->Start.Y) * engine::modes::Terrain_Grid().Cell_Height, 0};
        std::uint32_t second[3] = {};
        // Original frame reserves 0x70 bytes for the returned 0x34-byte record.
        alignas(8) std::uint8_t temporary[0x70];
        auto* record = reinterpret_cast<leaf_h::ToolTipInfo*>(leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(temporary), reinterpret_cast<const std::uint32_t*>(point), second));
        auto* vector = static_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(output);
        if (vector->Last == vector->End) Insert_Record52_SZ(output, vector->Last, record);
        else { leaf_h::ToolTipInfo_Assign(vector->Last, record); ++vector->Last; }
        return true;
    }
    auto* path = Allocate_Path_Node_UG(search);
    auto* node = Allocate_Search_Node_UG(search);
    path->Cell = search->Start; path->Previous = nullptr;
    node->Node = path; node->Cost = 0; node->Score = 0; node->Depth = 1;
    Push_Search_UG(search, node);
    while (search->Heap_Count) {
        node = Pop_Search_UG(search);
        if (!node || !node->Node) break;
        path = node->Node;
        if (path->Cell.X == search->Goal.X && path->Cell.Y == search->Goal.Y) return Convert_Grid_Path_TQ(self, node, output);
        const auto current = static_cast<std::uint32_t>(width * path->Cell.Y + path->Cell.X);
        search->Closed[current >> 5] |= 1u << (current & 31);
        auto* directions = reimpl::at<Cell_UG>(0x140a43bc0);
        for (unsigned d = 0; d < 4; ++d) {
            Cell_UG neighbor = {directions[d].X + path->Cell.X, directions[d].Y + path->Cell.Y};
            if (neighbor.X < 0 || neighbor.X >= width || neighbor.Y < 0 || neighbor.Y >= height) continue;
            const auto stamp = search->Stamp;
            const auto index = static_cast<std::uint32_t>(neighbor.Y * width + neighbor.X);
            const auto old_stamp = search->Stamps[index];
            if (old_stamp == stamp && (search->Closed[index >> 5] & (1u << (index & 31)))) continue;
            std::uint32_t mask = 0;
            Cell_UG query = neighbor;
            const auto query_index = static_cast<std::uint32_t>(query.X + query.Y * engine::modes::Terrain_Grid().Width);
            auto* cells = reinterpret_cast<Grid_Cell_Record_UG*>(engine::modes::Terrain_Grid().Cells);
            if (!Match_Faction_Mask_UB(cells + query_index, &mask, search->Object)) continue;
            float step = 1.0f; // 0x1407ffaf8
            if (search->Use_Threat) step = Path_Cell_Threat_Multiplier_CM(self, &query.X);
            // MAXSS step, zero selects zero for NaN as well.
            if (!(step > 0.0f)) step = 0.0f;
            const float cost = step + node->Cost;
            if (old_stamp == stamp && cost >= search->Costs[index]) continue;
            auto* next_path = Allocate_Path_Node_UG(search);
            auto* next = Allocate_Search_Node_UG(search);
            next_path->Cell = neighbor; next_path->Previous = path;
            next->Node = next_path; next->Cost = step + node->Cost;
            const float target_x = (engine::modes::Terrain_Grid().Offset_X + search->Target_X) / engine::modes::Terrain_Grid().Cell_Width;
            const float target_y = (engine::modes::Terrain_Grid().Offset_Y + search->Target_Y) / engine::modes::Terrain_Grid().Cell_Height;
            // CVTDQ2PS rounds the integer delta to single before the double fabs helper.
            const float dx = static_cast<float>(static_cast<std::int32_t>(target_x) - neighbor.X);
            const float dy = static_cast<float>(static_cast<std::int32_t>(target_y) - neighbor.Y);
            const float ax = static_cast<float>(foundation::Absolute(static_cast<double>(dx)));
            const float ay = static_cast<float>(foundation::Absolute(static_cast<double>(dy)));
            next->Score = (ay + ax) + next->Cost; next->Depth = node->Depth + 1;
            Push_Search_UG(search, next);
            search->Stamps[index] = search->Stamp; search->Costs[index] = cost;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1405a2200, leaf::Find_Grid_Path_UG);
}


#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_api.hpp"
#include <bit>
namespace {
// Placement search: layouts from 0x1406eaf60; pointer chains retain their
// intermediate owners because virtual callbacks can change the global mode.
struct Placement_Type_UG { std::uint8_t Prefix[0x1e20]; float Diameter; };
static_assert(offsetof(Placement_Type_UG, Diameter) == 0x1e20);
struct Placement_Object_UG { std::uint8_t Prefix[0x78]; float Position[3]; std::uint8_t Gap[0x214]; Placement_Type_UG* Type; };
static_assert(offsetof(Placement_Object_UG, Position) == 0x78);
static_assert(offsetof(Placement_Object_UG, Type) == 0x298);
struct Placement_List_UG { std::uint8_t Prefix[0x2f0]; Cull_Link_UG Sentinel; };
static_assert(offsetof(Placement_List_UG, Sentinel) == 0x2f0);
struct Placement_Mode_UG { void** VTable; std::uint8_t Gap[0x10]; Placement_List_UG* Objects; };
static_assert(offsetof(Placement_Mode_UG, Objects) == 0x18);
struct Placement_Radius_UG { std::uint8_t Prefix[0x2c]; std::uint32_t Radius_Bits; };
static_assert(offsetof(Placement_Radius_UG, Radius_Bits) == 0x2c);
struct Placement_Radius_Holder_UG { std::uint8_t Prefix[0x48]; Placement_Radius_UG** Radius; };
static_assert(offsetof(Placement_Radius_Holder_UG, Radius) == 0x48);
struct Placement_Context_UG { std::uint8_t Prefix[0x88]; Placement_Radius_Holder_UG* Radius_Holder; };
static_assert(offsetof(Placement_Context_UG, Radius_Holder) == 0x88);
struct Placement_Task_UG { std::uint8_t Prefix[0xe8]; void* Path_Argument; Placement_Context_UG* Context; };
static_assert(offsetof(Placement_Task_UG, Path_Argument) == 0xe8);
static_assert(offsetof(Placement_Task_UG, Context) == 0xf0);
struct Placement_Spatial_Holder_UG { std::uint8_t Prefix[0x38]; void* Spatial; };
static_assert(offsetof(Placement_Spatial_Holder_UG, Spatial) == 0x38);
struct Placement_Context_Value_UG { std::uint8_t Prefix[0x28]; Placement_Spatial_Holder_UG* Holder; };
static_assert(offsetof(Placement_Context_Value_UG, Holder) == 0x28);
struct Placement_Player_UG { std::uint8_t Prefix[0x4c]; std::int32_t Id; };
static_assert(offsetof(Placement_Player_UG, Id) == 0x4c);
struct Placement_Node_UG { Placement_Node_UG* Left; Placement_Node_UG* Parent; Placement_Node_UG* Right; std::uint8_t Color, Nil; std::uint8_t Gap[6]; float Distance; std::uint32_t Padding; Placement_Object_UG* Object; };
static_assert(sizeof(Placement_Node_UG) == 0x30);
static_assert(offsetof(Placement_Node_UG, Left) == 0);
static_assert(offsetof(Placement_Node_UG, Parent) == 8);
static_assert(offsetof(Placement_Node_UG, Right) == 0x10);
static_assert(offsetof(Placement_Node_UG, Color) == 0x18);
static_assert(offsetof(Placement_Node_UG, Distance) == 0x20);
static_assert(offsetof(Placement_Node_UG, Object) == 0x28);
static_assert(offsetof(Placement_Node_UG, Nil) == 0x19);
struct Placement_Tree_UG { Placement_Node_UG* Head; std::uint64_t Size; };
struct Placement_Location_UG { Placement_Node_UG* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(Placement_Tree_UG, Head) == 0);
static_assert(offsetof(Placement_Tree_UG, Size) == 8);
static_assert(offsetof(Placement_Location_UG, Parent) == 0);
static_assert(offsetof(Placement_Location_UG, Left) == 8);
struct Placement_Point_UG { float X,Y,Z; };
static_assert(sizeof(Placement_Point_UG) == 0xc);
Placement_Player_UG* Placement_Player_Value_UG(Placement_Task_UG* task) { return static_cast<Placement_Player_UG*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context)); }
}
namespace leaf {
bool Place_Units_Around_Candidates_UG(void* self, const float* position, std::uintptr_t, void* unit_vector, void* point_vector) {
    auto* task = static_cast<Placement_Task_UG*>(self);
    auto* units = static_cast<game_stl::Vector<void*>*>(unit_vector);
    auto* points = static_cast<game_stl::Vector<Placement_Point_UG>*>(point_vector);
    auto* guard = reimpl::at<std::int32_t>(0x140b3adbc);
    if (*guard > Thread_Epoch_UG()) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            *reimpl::at<float>(0x140b3adb8) = *reimpl::at<float>(0x1408007dc) / *reimpl::at<float>(0x1408007e0);
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
    auto* mode = *engine::modes::Manager_Field<Placement_Mode_UG*,0x38>();
    // Signature from call site 0x1406eafc9: RCX mode, untouched RDX/R9
    // position/units and R8 TLS block on the fast guard path; EAX compared.
    const auto tls_index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    const auto tls_block = reinterpret_cast<void**>(__readgsqword(0x58))[tls_index];
    using Mode_Kind_Fn = std::int32_t(*)(void*,const float*,void*,void*);
    const auto kind = mode ? reinterpret_cast<Mode_Kind_Fn>(mode->VTable[0xe0/8])(mode,position,tls_block,unit_vector) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    mode = *engine::modes::Manager_Field<Placement_Mode_UG*,0x38>();
    if (kind != 1 || !mode) return false;
    auto* player = Placement_Player_Value_UG(task);
    auto budget = Index_Result_Minus_Clamped_Entry((*engine::modes::Manager_Field<Placement_Mode_UG*,0x38>())->Objects, player->Id);
    if (static_cast<std::int32_t>(units->Last - units->First) == 0) return true;
    bool all_valid = true;
    auto trim = [&] {
        while (units->Last != units->First) {
            auto* last = units->Last[-1];
            if (last && Field_Pair_By_Index(last,1) <= budget) break;
            --units->Last; all_valid = false;
        }
    };
    trim();
    auto* objects = (*engine::modes::Manager_Field<Placement_Mode_UG*,0x38>())->Objects;
    auto* link = objects->Sentinel.Next;
    auto* value = static_cast<Placement_Context_Value_UG*>(Get_Target_Child_Value_UB(task->Context));
    auto* spatial = value->Holder->Spatial;
    // Signature from call site 0x1406eb0c9 / 0x1406eb1b0: rcx,rdx; rax region.
    using Region_Fn = void*(*)(void*, const float*);
    auto* region = (*reinterpret_cast<Region_Fn**>(spatial))[0x48/8](spatial,position);
    const auto radius_bits = (*task->Context->Radius_Holder->Radius)->Radius_Bits;
    void* path = nullptr;
    // Signature from call site 0x1406eb0f8: rcx only (rdx holds vtable).
    using Get_Path_Fn = void*(*)(void*);
    if (region) path = (*reinterpret_cast<Get_Path_Fn**>(region))[0x38/8](region);
    Placement_Tree_UG tree{};
    tree.Head = static_cast<Placement_Node_UG*>(game_stl::Game_New(0x30));
    tree.Head->Left = tree.Head->Parent = tree.Head->Right = tree.Head;
    tree.Head->Color = tree.Head->Nil = 1;
    for (; link != &objects->Sentinel; link = link->Next) {
        auto* object = link->Item_Member ? reinterpret_cast<Placement_Object_UG*>(static_cast<std::uint8_t*>(link->Item_Member)-0x18) : nullptr;
        // COMISS zero,diameter; JAE skips <=0, but accepts unordered values.
        if (!object || object->Type->Diameter <= 0.0f) continue;
        if (!Child_Id_Lookup_Then_Flag_Clear(object,Placement_Player_Value_UG(task),0)) continue;
        auto* other_region = (*reinterpret_cast<Region_Fn**>(spatial))[0x48/8](spatial,object->Position);
        float distance;
        if (path && other_region) {
            // Signature from call site 0x1406eb1d4: rcx,rdx,r8d(radius bits),r9d=0.
            using Reach_Fn = bool(*)(void*,void*,std::uint32_t,std::uint32_t);
            if (!(*reinterpret_cast<Reach_Fn**>(path))[0x28/8](path,other_region,radius_bits,0)) continue;
            // Signature from call site 0x1406eb1f8: r8d integer bits, r9 task+e8; xmm0 result.
            using Distance_Fn = float(*)(void*,void*,std::uint32_t,void*);
            distance = (*reinterpret_cast<Distance_Fn**>(path))[0x38/8](path,other_region,radius_bits,task->Path_Argument);
        } else {
            const float dy = position[1]-object->Position[1], dx = position[0]-object->Position[0];
            distance = foundation::Square_Root(dy*dy+dx*dx);
        }
        auto* node = static_cast<Placement_Node_UG*>(game_stl::Game_New(0x30));
        node->Distance=distance; node->Object=object;
        node->Left=node->Parent=node->Right=tree.Head; node->Color=node->Nil=0;
        Placement_Location_UG location{tree.Head->Parent,0,0};
        auto* cursor=tree.Head->Parent;
        while (!cursor->Nil) {
            location.Parent=cursor; location.Left=cursor->Distance > distance;
            cursor=location.Left ? cursor->Left : cursor->Right;
        }
        if (tree.Size == 0x555555555555555) leaf::Throw_Vector_Too_Long_RZ();
        Insert_Tree_Node_QI(&tree,&location,node);
    }
    auto* cursor=tree.Head->Left;
    while (cursor != tree.Head) {
        if (budget < 1 || units->Last == units->First) break;
        auto* object=cursor->Object;
        const float radius=object->Type->Diameter / (2.0f);
        float angle=0;
        do {
            if (budget < 1 || units->Last == units->First) break;
            const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000;
            const float cosine=exponent<=0x1d000000 ? 1.0f : foundation::Cosine(angle);
            const float sine=exponent<=0x1d000000 ? angle : foundation::Sine(angle);
            Placement_Point_UG point{(1.0f*cosine-0.0f*sine)*radius+object->Position[0], (1.0f*sine+0.0f*cosine)*radius+object->Position[1], 0.0f*radius+object->Position[2]};
            auto* unit_end=units->Last;
            // Signature from call site 0x1406eb4b6: rcx,edx,r8,r9 and two byte stack flags; AL result.
            using Place_Fn = bool(*)(void*,std::int32_t,const Placement_Point_UG*,void*,std::uint8_t,std::uint8_t);
            auto place=reinterpret_cast<Place_Fn>(mode->VTable[0x280/8]);
            auto* current_player=Placement_Player_Value_UG(task);
            if (place(mode,current_player->Id,&point,unit_end[-1],0,0)) {
                budget-=Field_Pair_By_Index(units->Last[-1],1); --units->Last;
                if (points->Last==points->End) Insert_Triple_Vector_TB(points,points->Last,&point);
                else *points->Last++=point;
                trim();
            }
            angle+=*reimpl::at<float>(0x140b3adb8);
        } while (angle < (0x1.921fb6p+2f));
        if (!cursor->Right->Nil) { cursor=cursor->Right; while (!cursor->Left->Nil) cursor=cursor->Left; }
        else { auto* parent=cursor->Parent; while (!parent->Nil && cursor==parent->Right) { cursor=parent; parent=parent->Parent; } cursor=parent; }
    }
    const bool result=units->Last==units->First && all_valid;
    auto* node=tree.Head->Parent;
    while (!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);
        auto* left=node->Left; game_stl::Game_Delete(node,0x30); node=left;
    }
    game_stl::Game_Delete(tree.Head,0x30);
    return result;
}
REIMPL_REPLACE(0x1406eaf60, leaf::Place_Units_Around_Candidates_UG);
}


#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <new>
namespace {
// Audio event records, field evidence: 0x14005c1f7, c563, c8d3,
// 0x14005cce4 (music), and 0x14005d0d4 (speech).
struct Audio_Event_UG { std::uint8_t Prefix[0x58]; game_stl::Vector<game_stl::String> Samples; game_stl::Vector<game_stl::String> Alternate; game_stl::Vector<game_stl::String> Tail; };
static_assert(offsetof(Audio_Event_UG, Samples) == 0x58);
static_assert(offsetof(Audio_Event_UG, Alternate) == 0x70);
static_assert(offsetof(Audio_Event_UG, Tail) == 0x88);
struct Music_Event_UG { std::uint8_t Prefix[0x20]; game_stl::Vector<game_stl::String> Samples; };
static_assert(offsetof(Music_Event_UG, Samples) == 0x20);
struct Speech_Event_UG { std::uint8_t Prefix[0x40]; game_stl::Vector<game_stl::String> Samples; };
static_assert(offsetof(Speech_Event_UG, Samples) == 0x40);
void Init_Audio_String_UG(game_stl::String& s,const char* text,std::uint64_t count) {
    game_stl::Construct_Empty(&s); leaf::Assign_String_TA(&s,text,count);
}
void Localize_Audio_Name_UG(char* text) {
    audio::Localize_Audition_Name(text,localization::Current_As<std::int32_t>());
}
void Append_Audio_String_UG(game_stl::String& s,const char* text,std::uint64_t count) {
    if (count>s.Capacity-s.Size) leaf::Grow_String_Append_SW(&s,count,0,text,count);
    else {
        auto* dest=(s.Capacity>=16?s.Pointer:s.Buffer)+s.Size;
        s.Size+=count; std::memcpy(dest,text,count); dest[count]=0;
    }
}
void Set_Audio_Preview_Text_UG(FileClass* file,const char* control,game_stl::WString& wide) {
    const bool exists=file->FileClass::Open(0,false);
    if (exists) file->FileClass::Close();
    game_stl::String key;
    Init_Audio_String_UG(key,control,std::strlen(control));
    const auto* color=static_cast<const float*>(engine::graphics::Palette_Color(exists?1:10));
    leaf::Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::wstring*>(&wide),color);
    game_stl::Tidy(&key);
}
void Populate_Audio_Samples_UG(game_stl::Vector<game_stl::String>& samples,std::int32_t first_control,std::int32_t category) {
    auto count=static_cast<std::int32_t>(samples.Last-samples.First);
    if (count<=0) return;
    if (count>10) count=10;
    for (std::int32_t i=0;i<count;++i) {
        char control[128], filename[128];
        leaf::Format_Narrow_Unbounded_Flagged_IY(control,"IDC_SFXEVENT_SAMPLE%d",first_control+i);
        const char* sample=samples.First[i].c_str();
        if (category!=1) { std::strcpy(filename,sample); Localize_Audio_Name_UG(filename); sample=filename; }
        game_stl::String narrow;
        Init_Audio_String_UG(narrow,sample,std::strlen(sample));
        game_stl::WString wide;
        leaf::Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
        game_stl::Tidy(&narrow);
        game_stl::String full_path;
        // The original allocates a 0x20-byte music prefix and appends inline.
        if (category==1) {
            full_path.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
            full_path.Size=0x11; full_path.Capacity=0x1f;
            std::memcpy(full_path.Pointer,"Data\\Audio\\Music\\\000",0x12);
            Append_Audio_String_UG(full_path,sample,std::strlen(sample));
        } else if (category==2) {
            Init_Audio_String_UG(full_path,reimpl::at<const char>(0x140802c20),0x12);
            const auto& language=localization::Names_As<game_stl::String>()[localization::Current_As<std::int32_t>()];
            leaf::Append_String_TY(&full_path,language.c_str(),language.Size);
            Append_Audio_String_UG(full_path,reimpl::at<const char>(0x140802234),1);
            Append_Audio_String_UG(full_path,sample,std::strlen(sample));
        }
        // The original frame reserves 0x90 bytes for FileClass (0x88).
        alignas(FileClass) std::uint8_t storage[0x90];
        auto* file=category==0 ? new(storage) FileClass(sample) : new(storage) FileClass(*reinterpret_cast<const std::string*>(&full_path));
        Set_Audio_Preview_Text_UG(file,control,wide);
        file->FileClass::~FileClass();
        if (category!=0) game_stl::Tidy(&full_path);
        if (category==2) {
            if (wide.Capacity>=8) reimpl::original<void(*)(void*,void*,std::uint64_t)>(0x14002d600)(&wide,wide.Pointer,wide.Capacity+1);
        } else game_stl::Tidy(&wide);
    }
}
}
namespace leaf {
void Update_Audio_Event_Previews_UG() {
    // RIP data checked in the image: sample format, one-wide-character space,
    // list key (original size 18 includes its terminating NUL), and path prefixes.
    for (std::int32_t i=0;i<30;++i) {
        char control[128];
        Format_Narrow_Unbounded_Flagged_IY(control,"IDC_SFXEVENT_SAMPLE%d",i);
        game_stl::WString wide{}; wide.Capacity=7;
        Assign_Wide_Text_TC(&wide,L" ",1);
        game_stl::String key;
        Init_Audio_String_UG(key,control,std::strlen(control));
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&key),&wide);
        game_stl::Tidy(&key); game_stl::Tidy(&wide);
    }
    game_stl::WString list_text{}; list_text.Capacity=7;
    game_stl::String key;
    key.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); key.Size=0x12; key.Capacity=0x1f;
    std::memcpy(key.Pointer,"IDC_SFXEVENTS_LIST",0x12); key.Pointer[0x12]=0;
    const auto index=Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&key),&list_text,nullptr,nullptr,nullptr);
    game_stl::Tidy(&key);
    if (index!=0xffffffff) {
        using Lookup_Fn=void*(*)(void*,std::uint32_t);
        if (*reimpl::at<std::uint8_t>(0x140a10ba0)==1) {
            auto* event=static_cast<Audio_Event_UG*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),index));
            if (event) {
                Populate_Audio_Samples_UG(event->Samples,0,0);
                Populate_Audio_Samples_UG(event->Alternate,10,0);
                Populate_Audio_Samples_UG(event->Tail,20,0);
            }
        } else if (*reimpl::at<std::uint8_t>(0x140a61a91)==1) {
            auto* event=static_cast<Music_Event_UG*>(foundation::Pointer_Vector_50_Element(audio::Music_Field<void,0x0>(),index));
            if (event) Populate_Audio_Samples_UG(event->Samples,0,1);
        } else if (*reimpl::at<std::uint8_t>(0x140a61a92)==1) {
            auto* event=static_cast<Speech_Event_UG*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),static_cast<std::int32_t>(index)));
            if (event) Populate_Audio_Samples_UG(event->Samples,0,2);
        }
    }
    game_stl::Tidy(&list_text);
}
REIMPL_REPLACE(0x14005bf90, leaf::Update_Audio_Event_Previews_UG);
}
