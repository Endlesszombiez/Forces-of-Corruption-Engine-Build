#include "game/story/dialog_runtime.hpp"
#include "game/leaf/leaf_gj/leaf_api_gj.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/foundation/campaign_record.hpp"
#include "game/io/verbose_log.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/retry_callbacks.hpp"
#include "game/story/name_registry.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_overlay.hpp"
// StoryEventClass reward dispatcher; original method name unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abj/leaf_api_abj.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_abg/leaf_api_abg.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
// Story-event owner: dispatcher loads its plot at +0x630 and player at +0x638.
struct Story_Owner_ABJ {
    std::uint8_t Unknown[0x630];
    void* Plot;
    void* Player;
};
static_assert(offsetof(Story_Owner_ABJ, Plot) == 0x630);
static_assert(offsetof(Story_Owner_ABJ, Player) == 0x638);
// StoryEventClass: offsets evidenced by the switch and its parameter checks.
struct Story_Event_ABJ {
    std::uint8_t Unknown00[0x18];
    game_stl::String Name;
    std::uint8_t Unknown38[4];
    std::uint32_t Reward;
    float Position[3];
    std::uint8_t Unknown4c[4];
    game_stl::String Parameters[10];
    std::uint8_t Unknown190[0x210 - 0x190];
    game_stl::Vector<game_stl::String> ResetEvents;
    Story_Owner_ABJ* Owner;
};
static_assert(offsetof(Story_Event_ABJ, Name) == 0x18);
static_assert(offsetof(Story_Event_ABJ, Reward) == 0x3c);
static_assert(offsetof(Story_Event_ABJ, Position) == 0x40);
static_assert(offsetof(Story_Event_ABJ, Parameters) == 0x50);
static_assert(offsetof(Story_Event_ABJ, Owner) == 0x228);
static_assert(offsetof(Story_Event_ABJ, ResetEvents) == 0x210);
struct Object_ABJ;
// Planet data reached through GameObjectClass +0xb8; reward cases establish these fields.
struct Planet_State_ABJ {
    std::uint8_t Unknown00[0x158];
    Object_ABJ** Structures;
    std::int32_t StructureCount;
    std::uint8_t Unknown164[0x228-0x164];
    std::int32_t BaseIncome;
    std::int32_t PoliticalControl;
    std::uint8_t Unknown230[8];
    std::int32_t MaxStarbaseLevel;
    std::uint8_t Unknown23c[0x2c9-0x23c];
    std::uint8_t Revealed;
    std::uint8_t Unknown2ca[0x2e4-0x2ca];
    std::uint8_t CorruptionHologram;
};
static_assert(offsetof(Planet_State_ABJ, BaseIncome) == 0x228);
static_assert(offsetof(Planet_State_ABJ, PoliticalControl) == 0x22c);
static_assert(offsetof(Planet_State_ABJ, MaxStarbaseLevel) == 0x238);
static_assert(offsetof(Planet_State_ABJ, Revealed) == 0x2c9);
static_assert(offsetof(Planet_State_ABJ, Structures) == 0x158);
static_assert(offsetof(Planet_State_ABJ, StructureCount) == 0x160);
static_assert(offsetof(Planet_State_ABJ, CorruptionHologram) == 0x2e4);
struct Named_Type_ABJ { std::uint8_t Unknown[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_ABJ, Name) == 0xf8);
// GameObjectClass: shared object/behavior offsets, virtual slot 2 at the two reward call sites.
struct Object_ABJ {
    void** Vtable;
    std::uint8_t Unknown08[0x58-8];
    std::int32_t OwnerId;
    std::uint8_t Unknown5c[0xb8-0x5c];
    Planet_State_ABJ* Planet;
    std::uint8_t UnknownC0[0x298-0xc0];
    Named_Type_ABJ* Type;
    void* Transform;
    std::uint8_t Unknown2a8[0x335-0x2a8];
    std::uint8_t PlanetBehaviorIndex;
    std::uint8_t Unknown336[0x36b-0x336];
    std::uint8_t SpecialStructureBehaviorIndex;
};
static_assert(offsetof(Object_ABJ, Vtable) == 0);
static_assert(offsetof(Object_ABJ, OwnerId) == 0x58);
static_assert(offsetof(Object_ABJ, Planet) == 0xb8);
static_assert(offsetof(Object_ABJ, Transform) == 0x2a0);
static_assert(offsetof(Object_ABJ, Type) == 0x298);
static_assert(offsetof(Object_ABJ, PlanetBehaviorIndex) == 0x335);
static_assert(offsetof(Object_ABJ, SpecialStructureBehaviorIndex) == 0x36b);
struct Object_List_ABJ {
    std::uint8_t Unknown00[8];
    Object_ABJ** Data;
    std::int32_t Count;
};
static_assert(offsetof(Object_List_ABJ, Data) == 8);
static_assert(offsetof(Object_List_ABJ, Count) == 0x10);
struct Player_Flag_ABJ {
    std::uint8_t Unknown[0x181];
    std::uint8_t IncomeChanged;
};
static_assert(offsetof(Player_Flag_ABJ, IncomeChanged) == 0x181);
struct Player_ABJ {
    std::uint8_t Unknown00[0x4c]; std::int32_t Id;
    std::uint8_t Unknown50[0x62-0x50]; std::uint8_t Human;
    std::uint8_t Unknown63[5]; void* Faction;
    std::uint8_t Unknown70[0x88-0x70]; std::int32_t MaxTechLevel;
    std::uint8_t Unknown8c[0x360-0x8c]; void* AI;
    std::uint8_t Unknown368[0x3c0-0x368]; std::uint8_t Tutorial;
    std::uint8_t Unknown3c1[0x3f8-0x3c1]; std::uint8_t Advisors[3];
};
static_assert(offsetof(Player_ABJ, Faction) == 0x68);
static_assert(offsetof(Player_ABJ, AI) == 0x360);
static_assert(offsetof(Player_ABJ, Id) == 0x4c);
static_assert(offsetof(Player_ABJ, Human) == 0x62);
static_assert(offsetof(Player_ABJ, MaxTechLevel) == 0x88);
static_assert(offsetof(Player_ABJ, Tutorial) == 0x3c0);
static_assert(offsetof(Player_ABJ, Advisors) == 0x3f8);
struct Mode_ABJ;
struct Bombard_ABJ;
// Manager at *0x140b15418: member loads in cases 0x1d, 0x43, 0x4e and 0x7a.
struct Mode_Manager_ABJ {
    std::uint8_t Unknown00[0x18]; void* Objects;
    std::uint8_t Unknown20[8]; Mode_ABJ* Mode;
    void* Retreat;
    std::uint8_t Unknown38[8]; Bombard_ABJ* Bombard;
    std::uint8_t Unknown48[0xa0-0x48]; std::uint8_t Story;
    std::uint8_t UnknownA1[0x2d1-0xa1]; std::uint8_t ScrollLocked;
};
static_assert(offsetof(Mode_Manager_ABJ, Objects) == 0x18);
static_assert(offsetof(Mode_Manager_ABJ, Mode) == 0x28);
static_assert(offsetof(Mode_Manager_ABJ, Retreat) == 0x30);
static_assert(offsetof(Mode_Manager_ABJ, Bombard) == 0x40);
static_assert(offsetof(Mode_Manager_ABJ, Story) == 0xa0);
static_assert(offsetof(Mode_Manager_ABJ, ScrollLocked) == 0x2d1);
struct Bombard_ABJ { std::uint8_t Unknown[0x50]; float Delay; };
static_assert(offsetof(Bombard_ABJ, Delay) == 0x50);
struct Market_Item_ABJ { std::uint8_t Unknown[8]; game_stl::String Name; };
static_assert(offsetof(Market_Item_ABJ, Name) == 8);
struct Mode_ABJ {
    std::uint8_t Unknown[0x5c]; std::int32_t DeferredCount;
    std::uint8_t Unknown60[0x78-0x60]; std::uint8_t RetryDialog;
    std::uint8_t Unknown79[0x340-0x79]; std::uint8_t Autoreveal;
};
static_assert(offsetof(Mode_ABJ, DeferredCount) == 0x5c);
static_assert(offsetof(Mode_ABJ, RetryDialog) == 0x78);
static_assert(offsetof(Mode_ABJ, Autoreveal) == 0x340);
struct Structure_Object_ABJ { std::uint8_t Unknown[0x3a1]; std::uint8_t Flags; };
static_assert(offsetof(Structure_Object_ABJ, Flags) == 0x3a1);
struct Owned_Behavior_ABJ { std::uint8_t Unknown[0x28]; Structure_Object_ABJ* Object; };
static_assert(offsetof(Owned_Behavior_ABJ, Object) == 0x28);
struct Event_Flag_ABJ { std::uint8_t Unknown[0x4f]; std::uint8_t Disabled; };
static_assert(offsetof(Event_Flag_ABJ, Disabled) == 0x4f);
struct Transform_ABJ {
    float Unknown00[3], X, Unknown10[3], Y, Unknown20[3], Z;
};
static_assert(offsetof(Transform_ABJ, X) == 0xc);
static_assert(offsetof(Transform_ABJ, Y) == 0x1c);
static_assert(offsetof(Transform_ABJ, Z) == 0x2c);
struct Name_Node_ABJ {
    Name_Node_ABJ *Left, *Parent, *Right;
    std::uint8_t Color, Nil;
    std::uint8_t Unknown1a[2];
    std::uint32_t Key, Value;
};
static_assert(offsetof(Name_Node_ABJ, Left) == 0);
static_assert(offsetof(Name_Node_ABJ, Parent) == 8);
static_assert(offsetof(Name_Node_ABJ, Right) == 0x10);
static_assert(offsetof(Name_Node_ABJ, Nil) == 0x19);
static_assert(offsetof(Name_Node_ABJ, Key) == 0x1c);
static_assert(offsetof(Name_Node_ABJ, Value) == 0x20);
template<class Fn> Fn Slot_ABJ(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
std::uint32_t Region_ABJ(const char* name) {
    if (!name) return 0;
    const auto hash = leaf::crc32_bytes_Entry(name, static_cast<std::uint32_t>(std::strlen(name)), 0);
    auto* head = *engine::story::Name_Registry_As<Name_Node_ABJ*>();
    auto* candidate = head;
    for (auto* node = head->Parent; !node->Nil;) {
        if (node->Key < hash) node = node->Right;
        else { candidate = node; node = node->Left; }
    }
    if (candidate->Nil || candidate->Key > hash || candidate == head) return 0;
    return candidate->Value;
}
void Construct_Text_ABJ(game_stl::String* text, const char* source) {
    text->Pointer = nullptr; text->Size = 0; text->Capacity = 15;
    leaf::Assign_String_TA(text, source, std::strlen(source));
}
void* Story_Faction_ABJ(const game_stl::String& name) {
    // The faction loader owns the uppercase name converter. Its lifetime
    // ends before the database records are released.
    auto* converter = engine::factions::Converter_Slot();
    return converter ? reinterpret_cast<void*>(leaf::Tree_Find_Value_Or_Zero(converter, &name)) : nullptr;
}
void* Find_Player_ABJ(void* faction) {
    return leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(), faction);
}
void* Object_Manager_ABJ() {
    return (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->Objects;
}
void* Find_Type_ABJ(const char* name) {
    return leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), name);
}
Object_List_ABJ* Find_Objects_ABJ(void* type) {
    return static_cast<Object_List_ABJ*>(leaf::Collect_Objects_Of_Type_BQ(Object_Manager_ABJ(), type, nullptr));
}
std::int32_t Integer_ABJ(const game_stl::String& text) {
    return foundation::Parse_Integer(text.c_str());
}
double Number_ABJ(const game_stl::String& text) {
    return foundation::Parse_Double(text.c_str());
}
} // namespace

namespace leaf {
// The sole direct caller at 0x140455e95 ignores rax; no vtable/data-pointer references.
void Dispatch_Story_Reward_ABJ(void* self, void* planet) {
    void* pending = nullptr;
    Dispatch_Chained_Reward_ABJ(self, planet, pending);
    Flush_Story_Victory_ABJ(pending);
}

void Flush_Story_Victory_ABJ(void* pendingVictory) {
    if (!pendingVictory) return;
    auto* active = *engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>();
    if (active && active->Mode == pendingVictory && !active->Mode->DeferredCount)
        Flush_Ready_Victory_Checks_YV(pendingVictory);
}

void Dispatch_Chained_Reward_ABJ(void* self, void* planet, void*& pendingVictory) {
    auto* event = static_cast<Story_Event_ABJ*>(self);
    auto& p = event->Parameters;
    switch (event->Reward) {
    case 0: case 6: return;
    case 1: Apply_Story_Unit_Unlock_TV(self); return;
    case 2: case 5: Reward_Unique_Unit_AAN(self, planet); return;
    case 3: Remove_Named_Objects_ZU(self); return;
    case 4: {
        const float amount = static_cast<float>(Number_ABJ(p[0]));
        void* player = event->Owner->Player;
        Story_Log_Printf_NL("STORY REWARD - CREDITS %f\015\012", static_cast<double>(amount));
        Player_Add_Credits_NF(player, amount, 1);
        Set_Component_Flash_ML(engine::ui::Command_Bar_At<void,0x140b27f60>(), 6, 1, 0, 0);
        Set_Component_Flash_ML(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0xf2, 1, 0, 0);
        return;
    }
    case 7: Reward_Story_Elements_SM(self); return;
    case 8: {
        if (!p[0].Size || !p[1].Size) return;
        auto* object = static_cast<Object_ABJ*>(planet);
        if (p[2].Size) {
            auto* objects = Find_Objects_ABJ(Find_Type_ABJ(p[2].c_str()));
            if (objects->Count != 0) object = objects->Data[0];
        }
        if (!object) {
            Story_Log_Printf_NL("Reward Statistic Change - No planet specified\015\012");
            return;
        }
        const auto statistic = leaf_h::Hashed_Name_Value(p[0].c_str());
        auto* state = object->Planet;
        const auto value = Integer_ABJ(p[1]);
        switch (statistic) {
        case 1:
            state->BaseIncome = value;
            if (collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerId)) {
                static_cast<Player_Flag_ABJ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerId))->IncomeChanged = 1;
            }
            break;
        case 2: state->PoliticalControl = value; break;
        case 4: state->MaxStarbaseLevel = value; break;
        case 5: reimpl::original<void (*)(void*, std::int32_t)>(0x14001fa90)(state, value); break;
        }
        return;
    }
    case 9: {
        if (!p[0].Size) return;
        game_stl::String text;
        Construct_Text_ABJ(&text, p[0].c_str());
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &text, 0.0f, 0, 0);
        game_stl::Tidy(&text);
        return;
    }
    case 0xa: Story_Play_Speech_WK(self, nullptr); return;
    case 0xb: {
        if (!p[0].Size) return;
        const char* text = p[1].Size ? p[1].c_str() : nullptr;
        if (*engine::tutorial::Field<std::uint8_t>(0x1d0))
            reimpl::original<void (*)(void*, const void*, std::int32_t, std::int32_t)>(0x140446180)(engine::tutorial::Field<void>(0x0), &p[0], 0, 0);
        else Dispatch_Named_Action_CO(engine::ui::Command_Bar_At<void,0x140b27f60>(), p[0].c_str(), 1, 0.5f, 3, text);
        return;
    }
    case 0xc: {
        if (!p[0].Size || !p[1].Size) return;
        const auto region = static_cast<std::int32_t>(Region_ABJ(p[1].c_str()));
        const auto index = p[2].Size ? Integer_ABJ(p[2]) : -1;
        const char* text = p[3].Size ? p[3].c_str() : nullptr;
        if (*engine::tutorial::Field<std::uint8_t>(0x1d0))
            reimpl::original<void (*)(void*, const void*, std::int32_t, std::int32_t)>(0x140446180)(engine::tutorial::Field<void>(0x0), &p[0], region, index);
        else Flash_Command_Component_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(), p[0].c_str(), region, static_cast<std::uint32_t>(index), text, 1, p[4].Size != 0);
        return;
    }
    case 0xd: {
        if (!p[0].Size) return;
        auto* objects = Find_Objects_ABJ(Find_Type_ABJ(p[0].c_str()));
        if (objects->Count > 0) game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(objects->Data[0]), 2);
        return;
    }
    case 0xe:
        Clear_Named_Slot_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(), p[0].Size ? p[0].c_str() : nullptr);
        Reset_Pending_State_RY(engine::tutorial::Field<void>(0x0)); return;
    case 0xf: Execute_Text_Command_ZQ(self); return;
    case 0x10: case 0x11:
        if (!p[0].Size) return;
        if (event->Reward == 0x10) Add_Named_Action_TO(engine::tutorial::Field<void>(0x0), static_cast<std::int32_t>(Region_ABJ(p[0].c_str())), &p[1], &p[2]);
        else Update_Named_Record_TL(engine::tutorial::Field<void>(0x0), static_cast<std::int32_t>(Region_ABJ(p[0].c_str())), &p[1], &p[2]);
        return;
    case 0x12: Replace_Story_Planet_Instances_TG(self); return;
    case 0x13: {
        if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
        if (!p[0].Size) Switch_Player_Side_XK(::players::Primary_Field<void>());
        else {
            void* initial = static_cast<Player_ABJ*>(Current_Pointer(::players::Primary_Field<void>()))->Faction;
            for (;;) {
                Switch_Player_Side_XK(::players::Primary_Field<void>());
                void* faction = static_cast<Player_ABJ*>(Current_Pointer(::players::Primary_Field<void>()))->Faction;
                if (initial == faction) break;
                game_stl::String text;
                Construct_Text_ABJ(&text, p[0].c_str());
                void* wanted = Find_Named_Element_Entry((&engine::factions::Primary()), &text);
                const bool again = faction != wanted;
                game_stl::Tidy(&text);
                if (!again) break;
            }
        }
        const auto count = static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x50>(engine::modes::Manager_Field<void,0x0>()));
        for (std::int32_t i = 0; i < count; ++i) {
            struct Child_ABJ { std::uint8_t Unknown[0x18]; void* Visibility; };
            static_assert(offsetof(Child_ABJ, Visibility) == 0x18);
            auto* child = static_cast<Child_ABJ*>(reimpl::original<void* (*)(void*, std::int32_t)>(0x14028a930)(engine::modes::Manager_Field<void,0x0>(), i));
            Refresh_List_Visibility_VZ(child->Visibility);
        }
        return;
    }
    case 0x14:
        Story_Log_Printf_NL("STORY REWARD - Zoom in on planet\015\012");
        Refresh_Campaign_Selection_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>()); return;
    case 0x15:
        Story_Log_Printf_NL("STORY REWARD - Zoom out of planet\015\012");
        Select_Campaign_Object_AAL(engine::ui::Command_Bar_At<void,0x140b27f60>()); return;
    case 0x16:
        Story_Log_Printf_NL("STORY REWARD - Pausing game\015\012");
        Invoke_Command_Bar_Options_LV(engine::ui::Command_Bar_At<void,0x140b27f60>()); return;
    case 0x17: {
        const auto value = p[1].Size ? Integer_ABJ(p[1]) : 0;
        Show_Tutorial_LZ(engine::tutorial::Field<void>(0x0), p[0].c_str(), value != 0); return;
    }
    case 0x18: Position_Story_Camera_RG(self); return;
    case 0x19:
        if (p[0].Size) *engine::tutorial::Field<std::uint8_t>(0x42) = Integer_ABJ(p[0]) != 0;
        return;
    case 0x1a: {
        float position[3] = {0.0f, 0.0f, 0.0f};
        if (!p[0].Size) std::memcpy(position, event->Position, sizeof position);
        else {
            void* type = Find_Type_ABJ(p[0].c_str());
            auto* objects = Find_Objects_ABJ(type);
            if (!objects->Count) {
                Story_Log_Printf_NL("STORY REWARD - Unable to find object %s\015\012", &static_cast<Named_Type_ABJ*>(type)->Name);
            } else {
                void* transform = objects->Data[0]->Transform;
                // Signature from call site 0x140457509: rcx receiver; rax matrix result.
                const auto* matrix = static_cast<Transform_ABJ*>(Slot_ABJ<void* (*)(void*)>(transform, 7)(transform));
                position[0] = matrix->X; position[1] = matrix->Y; position[2] = matrix->Z;
            }
        }
        Story_Log_Printf_NL("STORY REWARD - Positioning camera to (%f,%f,%f)\015\012", static_cast<double>(position[0]), static_cast<double>(position[1]), static_cast<double>(position[2]));
        Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0), position); return;
    }
    case 0x1b: {
        Story_Log_Printf_NL("STORY REWARD - FLASH OBJECT\015\012");
        if (!p[0].Size) return;
        void* type = Find_Type_ABJ(p[0].c_str());
        auto* objects = Find_Objects_ABJ(type);
        if (!objects->Count) {
            Story_Log_Printf_NL("STORY REWARD FLASH OBJECT- Unable to find object %s\015\012", &static_cast<Named_Type_ABJ*>(type)->Name);
        } else game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(objects->Data[0]), 2);
        return;
    }
    case 0x1c:
        if (!p[0].Size) engine::visibility::Fog_Of_War_Enabled() = 0;
        else if (!Integer_ABJ(p[0])) {
            engine::visibility::Fog_Of_War_Enabled() = 0;
            engine::graphics::Set_Fog_Of_War_Rendering(0);
            if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) *engine::camera::Motion_Field<std::uint8_t,0x311>() = 0;
        } else {
            engine::visibility::Fog_Of_War_Enabled() = 1;
            engine::graphics::Set_Fog_Of_War_Rendering(1);
        }
        return;
    case 0x1d:
        if (p[0].Size) {
            auto* mode = (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->Mode;
            if (!Integer_ABJ(p[0])) reimpl::original<void (*)(void*)>(0x140341fe0)(mode);
            else if (mode->DeferredCount > 0) {
                // A sibling reward can specify the winner of this same story event.
                // Resume checks now, but evaluate queued casualties after the chain.
                End_Deferred_Pairs_YV(mode, 0);
                if (!mode->DeferredCount) pendingVictory = mode;
            }
        }
        return;
    case 0x1e: Move_Story_Fleet_XA(self); return;
    case 0x1f: {
        Story_Log_Printf_NL("STORY REWARD - Triggering AI\015\012");
        if (!p[0].Size || !p[1].Size) return;
        void* faction = Story_Faction_ABJ(p[1]);
        if (!faction) { Story_Log_Printf_NL("STORY REWARD - Triggering AI: faction %s not found, trigger failed\015\012", p[1].c_str()); return; }
        auto* player = static_cast<Player_ABJ*>(Find_Player_ABJ(faction));
        if (!player) { Story_Log_Printf_NL("STORY REWARD - Triggering AI: cannot find player of faction %s, trigger failed\015\012", p[1].c_str()); return; }
        void* ai = player->AI;
        if (!ai) { Story_Log_Printf_NL("STORY REWARD - Triggering AI: player of faction %s has no AI, trigger failed\015\012", p[1].c_str()); return; }
        void* object = nullptr;
        if (p[2].Size) {
            void* type = Find_Type_ABJ(p[2].c_str());
            auto* objects = Find_Objects_ABJ(type);
            if (!objects || objects->Count <= 0 || !objects->Data) {
                Story_Log_Printf_NL("STORY REWARD TRIGGER AI- Unable to find planet %s\015\012", p[2].c_str());
            } else object = objects->Data[0];
        }
        Dispatch_To_Matching_Child(ai, reinterpret_cast<std::uintptr_t>(&p[0]), reinterpret_cast<std::uintptr_t>(object), 1); return;
    }
    case 0x20: {
        if (!p[0].Size || !p[1].Size) { Story_Log_Printf_NL("STORY REWARD DISABLE STORY EVENT- Missing parameter, ignoring reward"); return; }
        Story_Log_Printf_NL("STORY REWARD - Disable story event %s\015\012", p[0].c_str());
        const auto value = Integer_ABJ(p[1]);
        if (p[2].Size && Integer_ABJ(p[2])) {
            reimpl::original<void (*)(void*, const char*, std::uint8_t)>(0x140327170)(event->Owner->Plot, p[0].c_str(), value != 0);
        } else {
            auto* found = reinterpret_cast<Event_Flag_ABJ*>(Find_Upper_Name_Entry(event->Owner, p[0].c_str()));
            if (found) found->Disabled = value != 0;
        }
        return;
    }
    case 0x21:
        if (!p[0].Size || !p[1].Size) Story_Log_Printf_NL("STORY REWARD DISABLE BRANCH- Missing parameter, ignoring reward\015\012");
        else {
            Story_Log_Printf_NL("STORY REWARD - Disable story event %s\015\012", p[0].c_str());
            const auto value = Integer_ABJ(p[1]);
            Set_Event_Name_Flag_TZ(event->Owner, p[0].c_str(), value != 0);
        }
        return;
    case 0x22: Reward_Invade_Planet_SQ(self); return;
    case 0x23: {
        // LOAD_CAMPAIGN names a campaign set member and a faction database index.
        // Use the same non-inserting lookup as the menu (272-byte name buffer).
        if (!p[0].Size || p[0].Size >= 272 || !p[1].Size) {
            Story_Log_Printf_NL("STORY REWARD - LOAD_CAMPAIGN requires a campaign name and faction index\015\012");
            return;
        }
        char* end = nullptr;
        const std::int32_t side = std::strtol(p[1].c_str(), &end, 10);
        if (end == p[1].c_str() || *end || side < 0 || side >= engine::factions::Primary().Objects.Count()) {
            Story_Log_Printf_NL("STORY REWARD - LOAD_CAMPAIGN: invalid faction index %.64s\015\012", p[1].c_str());
            return;
        }
        const std::string name(p[0].c_str(), p[0].Size);
        auto* database = engine::resources::Campaigns();
        using engine::resources::Campaign_Record;
        auto* campaign = static_cast<Campaign_Record*>(Lookup_Uppercase_Name_CA(database, &name));
        auto* selected = campaign ? static_cast<Campaign_Record*>(Find_Selection_Type_SX(database, campaign->Crc, side)) : nullptr;
        if (!selected) {
            Story_Log_Printf_NL("STORY REWARD - Unable to find campaign %.192s for faction %d\015\012", name.c_str(), side);
            return;
        }
        Story_Log_Printf_NL("STORY REWARD - Loading campaign %.192s, faction %d\015\012", selected->Name.c_str(), side);
        engine::verbose::Log("story", "LOAD_CAMPAIGN selected=%s faction=%d", selected->Name.c_str(), side);
        engine::tutorial::State().Pending_Map = selected;
        if (p[2].Size) { auto value = static_cast<std::uint32_t>(Integer_ABJ(p[2])); if (value < 3) *engine::tutorial::Field<std::uint32_t>(0x88) = value; }
        if (p[3].Size) { auto value = static_cast<std::uint32_t>(Integer_ABJ(p[3])); if (value < 6) *engine::tutorial::Field<std::uint32_t>(0x8c) = value; }
        return;
    }
    case 0x24: {
        if (!p[0].Size) return;
        const float x = event->Position[0], y = event->Position[1], z = event->Position[2];
        const auto duration = static_cast<float>(Number_ABJ(p[0]));
        Story_Log_Printf_NL("STORY REWARD - Flash terrain position (%f,%f,%f), duration %f\015\012", static_cast<double>(x), static_cast<double>(y), static_cast<double>(z), static_cast<double>(duration));
        Create_UI_Effect_YX(engine::ui::Command_Bar_At<void,0x140b27f60>(), event->Position, duration, 0xffffffff, 1, nullptr); return;
    }
    case 0x25: {
        if (!p[0].Size || !p[1].Size) return;
        const auto percentage = Integer_ABJ(p[1]);
        const float fraction = static_cast<float>(percentage) / 100.0f;
        auto limit = p[2].Size ? Integer_ABJ(p[2]) : 1;
        std::string text(p[0].c_str(),p[0].Size);
        const char* name = foundation::Uppercase(text.data());
        Story_Log_Printf_NL("STORY REWARD - Set health of %s, to %d percent\015\012", name, percentage);
        void* type = Find_Type_ABJ(name);
        if (!type) { Story_Log_Printf_NL("STORY REWARD - Error!  Can't find type %s\015\012", name); return; }
        auto* objects = Find_Objects_ABJ(type);
        if (!limit) limit = objects->Count;
        for (std::int32_t i = 0; i < objects->Count; ++i) {
            gameobject::Update_Scaled_Unknown5C(reinterpret_cast<GameObjectClass*>(objects->Data[i]), fraction);
            limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(limit) - 1);
            if (limit < 1) return;
        }
        return;
    }
    case 0x26: case 0x27: {
        if (!p[0].Size || !p[1].Size) return;
        const bool remove = event->Reward == 0x27;
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) {
            if (remove) Story_Log_Printf_NL("Unable to remove power %s from %s.  Unknown object type.\015\012", p[1].c_str(), p[0].c_str());
            else Story_Log_Printf_NL("Unable to reward %s with power %s.  Unknown object type.\015\012", p[0].c_str(), p[1].c_str());
            return;
        }
        game_stl::String text;
        Construct_Text_ABJ(&text, p[1].c_str());
        const auto success = Set_Type_Special_Ability_ZM(event->Owner->Player, type, &text, remove);
        game_stl::Tidy(&text);
        if (!success) {
            if (remove) Story_Log_Printf_NL("Unable to remove power %s from %s.  It may already have been revoked.\015\012", p[1].c_str(), p[0].c_str());
            else Story_Log_Printf_NL("Unable to reward %s with power %s.  It may already have been granted.\015\012", p[0].c_str(), p[1].c_str());
        }
        return;
    }
    case 0x28: Set_Tactical_Map_Reward_UG(self); return;
    case 0x29: case 0x2a:
        Story_Log_Printf_NL("STORY REWARD - DISABLE AUTORESOLVE in no longer working.  This should not be used.\015\012"); return;
    case 0x2b:
        Story_Log_Printf_NL("STORY REWARD - DISABLE MOVIES\015\012");
        *engine::tutorial::Field<std::uint8_t>(0x120) = Integer_ABJ(p[0]) != 0; return;
    case 0x2c: case 0x38:
        if (!p[0].Size) return;
        if (event->Reward == 0x2c) reimpl::original<void (*)(const void*)>(0x14047eea0)(&p[0]);
        else reimpl::original<void (*)(const void*)>(0x14047f5b0)(&p[0]);
        Story_Log_Printf_NL("STORY REWARD - Removing story goal %s\015\012", p[0].c_str()); return;
    case 0x2d: Reward_Change_Owner_AAV(self); return;
    case 0x2e: {
        if (!p[0].Size) return;
        auto* objects = Find_Objects_ABJ(Find_Type_ABJ(p[0].c_str()));
        if (!objects->Count) { Story_Log_Printf_NL("STORY REWARD - Unable to find object %s to destroy\015\012", p[0].c_str()); return; }
        if (!objects->Data[0]) return;
        Take_Damage_ZT(objects->Data[0], 1, 1000000.0f, nullptr, nullptr, nullptr, nullptr, 0, 0, 0xffffffff, 0, nullptr, 0, nullptr);
        Story_Log_Printf_NL("STORY REWARD - Destroying object %s\015\012", p[0].c_str()); return;
    }
    case 0x2f: Force_Story_Victory_ZB(self); return;
    case 0x30: {
        if (!p[0].Size || !p[1].Size) return;
        void* faction = Find_Named_Element_Entry((&engine::factions::Primary()), &p[0]);
        if (!faction) return;
        auto* player = static_cast<Player_ABJ*>(Find_Player_ABJ(faction));
        if (!player) return;
        Set_AI_Player_Name_AAB(player, &p[1]);
        if (player->AI && !player->Human) Change_Player_Adjustment_AAA(player->AI, *engine::modes::Manager_Field<std::int32_t,0xb8>());
        return;
    }
    case 0x31: {
        if (!p[0].Size || !p[1].Size) return;
        void* faction = Find_Named_Element_Entry((&engine::factions::Primary()), &p[0]);
        if (!faction) { Story_Log_Printf_NL("STORY REWARD - Warning!  Can't find faction of %s\015\012", p[0].c_str()); return; }
        const auto enabled = Integer_ABJ(p[1]) != 0;
        reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x140446ab0)(engine::tutorial::Field<void>(0x0), faction, enabled); return;
    }
    case 0x32: {
        if (!p[0].Size || !p[1].Size) return;
        const auto region = static_cast<std::int32_t>(Region_ABJ(p[0].c_str()));
        if (!region) { Story_Log_Printf_NL("STORY REWARD FLASH UNIT - Warning!  Can't find region %s\015\012", p[0].c_str()); return; }
        void* type = Find_Type_ABJ(p[1].c_str());
        if (!type) { Story_Log_Printf_NL("STORY REWARD FLASH UNIT - Warning!  Can't find unit type %s\015\012", p[1].c_str()); return; }
        Story_Log_Printf_NL("STORY REWARD - Flashing unit %s, region %s\015\012", p[1].c_str(), p[0].c_str());
        Flash_Matching_Command_ZO(engine::ui::Command_Bar_At<void,0x140b27f60>(), region, type); return;
    }
    case 0x33: {
        if (!p[0].Size || !p[1].Size) return;
        const bool revealed = Integer_ABJ(p[1]) != 0;
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) return;
        auto* objects = Find_Objects_ABJ(type);
        for (std::int32_t i = 0; i < objects->Count; ++i) {
            auto* object = objects->Data[i];
            if (object && object->PlanetBehaviorIndex != 0xff && object->Planet) {
                object->Planet->Revealed = revealed;
                void* player = Current_Pointer(::players::Primary_Field<void>());
                Notify_Owner_Visibility_VR(object, player);
                Story_Log_Printf_NL("STORY REWARD - Revealing planet %s\015\012", object->Type->Name.c_str());
            }
        }
        return;
    }
    case 0x34: {
        if (!p[0].Size || !p[1].Size) return;
        const auto duration = static_cast<float>(Number_ABJ(p[0]));
        const auto rate = static_cast<float>(Number_ABJ(p[1]));
        Story_Log_Printf_NL("STORY REWARD - Starting a dual flash. Time %f, rate %f\015\012", static_cast<double>(duration), static_cast<double>(rate));
        reimpl::original<void (*)(void*, float, float)>(0x14044aea0)(engine::tutorial::Field<void>(0x0), duration, rate); return;
    }
    case 0x35:
        if (p[0].Size && p[1].Size) { const auto value = Integer_ABJ(p[1]); Set_Story_Flag_QB(p[0].c_str(), value); } return;
    case 0x36:
        if (p[0].Size && p[1].Size) {
            const auto value = Integer_ABJ(p[1]);
            if (Increment_Story_Flag_QK(p[0].c_str(), value) == static_cast<std::uint32_t>(-99999999)) Story_Log_Printf_NL("STORY REWARD - ERROR!  Attempting to increment undefined flag %s\015\012", p[0].c_str());
        }
        return;
    case 0x37: Reward_Object_Highlight_AAI(self); return;
    case 0x39: {
        float position[3] = {0.0f, 0.0f, 0.0f};
        auto* objects = static_cast<Object_List_ABJ*>(Filter_Objects_KX(Object_Manager_ABJ(), 3, -1, -1, position, 0.0f, 0x7fffffff, -1));
        for (std::int32_t i = 0; i < objects->Count; ++i) {
            auto* object = objects->Data[i];
            if (object->Planet) {
                object->Planet->Revealed = 1;
                void* player = Current_Pointer(::players::Primary_Field<void>());
                Notify_Owner_Visibility_VR(object, player);
            }
        }
        return;
    }
    case 0x3a: Reward_Reinforcements_TM(self); return;
    case 0x3c: {
        // RESET_BRANCH may immediately trigger another reset on this call stack.
        static thread_local unsigned depth = 0;
        if (depth >= 3) { Story_Log_Printf_NL("STORY ERROR - Event resets itself over and over forever: %s in branch %s\015\012", p[1].c_str(), p[0].c_str()); return; }
        if (!p[0].Size) return;
        struct Reset_Scope {
            Reset_Scope() { ++depth; }
            ~Reset_Scope() { --depth; }
        } scope;
        Reset_Story_Group_AAN(event->Owner, p[0].c_str());
        Story_Log_Printf_NL("STORY REWARD - Resetting branch %s\015\012", p[0].c_str());
        if (p[1].Size) {
            Lookup_Then_Call_Zero_Args(event->Owner, p[1].c_str());
            Story_Log_Printf_NL("STORY REWARD - Triggering event %s in branch %s\015\012", p[1].c_str(), p[0].c_str());
        }
        return;
    }
    case 0x3d: {
        if (p[0].Size) {
            Reset_Named_Story_Event_LY(event->Owner, p[0].c_str());
            Story_Log_Printf_NL("STORY REWARD - Resetting event %s\015\012", p[0].c_str());
        }
        auto& names = event->ResetEvents;
        for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(names.Last) - reinterpret_cast<std::uintptr_t>(names.First)) >> 5); ++i) {
            Reset_Named_Story_Event_LY(event->Owner, names.First[i].c_str());
            // The original logs parameter zero even for the additional event names.
            Story_Log_Printf_NL("STORY REWARD - Resetting event %s\015\012", p[0].c_str());
        }
        return;
    }
    case 0x3e: Reward_Link_Tactical_AAX(self); return;
    case 0x3f:
        Generate_Random_Story_Plot_WP(&engine::story::Random_Plot_Generator());
        Story_Log_Printf_NL("STORY REWARD - Generating random story\015\012"); return;
    case 0x40: {
        if (!p[0].Size || !p[1].Size) return;
        void* type = Find_Type_ABJ(p[0].c_str());
        Object_ABJ* object = nullptr;
        if (type) { auto* objects = Find_Objects_ABJ(type); if (objects->Count > 0) object = objects->Data[0]; }
        if (!object) { Story_Log_Printf_NL("STORY REWARD - ERROR! Invalid structure %s in DISABLE_SPECIAL_STRUCTURE\015\012", p[0].c_str()); return; }
        const bool disabled = Integer_ABJ(p[1]) != 0;
        if (object->SpecialStructureBehaviorIndex == 0xff) return;
        // GameObjectClass slot 2; signature from call site 0x140458557: rcx, edx=0x39, rax result.
        auto* behavior = static_cast<Owned_Behavior_ABJ*>(Slot_ABJ<void* (*)(void*, std::uint32_t)>(object, 2)(object, 0x39));
        if (behavior) {
            behavior->Object->Flags &= 0xfb;
            behavior->Object->Flags |= static_cast<std::uint8_t>(disabled << 2);
        }
        return;
    }
    case 0x41: Set_Story_Tech_Level_YN(self); return;
    case 0x42:
        if (!p[0].Size || !p[1].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  Set spawn failed due to incomplete parameters.\015\012");
        else { const float fraction = static_cast<float>(Number_ABJ(p[1])); Set_Named_Type_Fraction_TX(&p[0], fraction); }
        return;
    case 0x43:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  Trigger event failed due to incomplete parameters.\015\012");
        else {
            auto* manager = *engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>();
            reimpl::original<void (*)(void*, const char*)>(0x14032e960)(&manager->Story, p[0].c_str());
        }
        return;
    case 0x44:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  Galactic reveal failed due to incomplete parameters.\015\012");
        else if (auto* mode = static_cast<Mode_ABJ*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0))) {
            const bool reveal = Integer_ABJ(p[0]) != 0;
            mode->Autoreveal = reveal;
            if (reveal) Story_Log_Printf_NL("STORY REWARD - Turning galactic planet autoreveal ON\015\012");
            else Story_Log_Printf_NL("STORY REWARD - Turning galactic planet autoreveal OFF\015\012");
        }
        return;
    case 0x45: {
        Story_Log_Printf_NL("STORY REWARD - Activating retry dialog box\015\012");
        // Signatures from call sites 0x1404586b9/0x1404586d3. All argument registers are volatile after the log call; only al of the first callback is read.
        auto active = engine::ui::Retry_Callbacks().Ready;
        if (active && (active()&0xff)) return;
        auto retry = engine::ui::Retry_Callbacks().Open;
        if (retry) retry();
        return;
    }
    case 0x46:
        Story_Log_Printf_NL("STORY REWARD - Setting retry dialog box\015\012");
        (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->Mode->RetryDialog = 1; return;
    case 0x47:
        Story_Log_Printf_NL("*** START MOVIE ***");
        *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>() = 1;
        reimpl::original<bool (*)(void*, std::uint64_t)>(0x14028bc10)(engine::modes::Manager_Field<void,0x0>(), reinterpret_cast<std::uint64_t>(p[0].c_str())); return;
    case 0x48: {
        if (!p[0].Size || !p[1].Size || !p[2].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Set planet spawn failed due to incomplete parameters.\015\012"); return; }
        const float fraction = static_cast<float>(Number_ABJ(p[2]));
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) return;
        auto* objects = Find_Objects_ABJ(type);
        if (objects->Count > 0) reimpl::original<void (*)(void*, const char*, float)>(0x1404b6e00)(objects->Data[0]->Planet, p[1].c_str(), fraction);
        return;
    }
    case 0x49:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  Commandbar movie failed due to incomplete parameters.\015\012");
        else { const bool loop = p[1].Size ? Integer_ABJ(p[1]) != 0 : false; Play_Screen_Movie_WL(engine::ui::Command_Bar_At<void,0x140b27f60>(), p[0].c_str(), loop); }
        return;
    case 0x4a: Reset_Text_And_Flags_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>()); return;
    case 0x4b:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  Set weather failed due to incomplete parameters.\015\012"); return;
    case 0x4c: Reward_Change_Faction_AAV(self); return;
    case 0x4d: {
        void* player = event->Owner->Player;
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - Error! Lock Unit - No unit specified\015\012"); return; }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) return;
        Add_Unique_Pointer_1c0_CB(player, type);
        Story_Log_Printf_NL("STORY REWARD - Locking production of %s\015\012", p[0].c_str()); return;
    }
    case 0x4e: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Force retreat failed due to incomplete parameters.\015\012"); return; }
        game_stl::String text; Construct_Text_ABJ(&text, p[0].c_str());
        void* faction = Find_Named_Element_Entry((&engine::factions::Primary()), &text);
        game_stl::Tidy(&text);
        if (!faction) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Force retreat failed due to invalid faction %s.\015\012", p[0].c_str()); return; }
        auto* player = static_cast<Player_ABJ*>(Find_Player_ABJ(faction));
        if (!player) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Force retreat failed due to no player of faction %s.\015\012", p[0].c_str()); return; }
        void* retreat = (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->Retreat;
        if (!retreat) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Force retreat failed due to no retreat coordinator.\015\012"); return; }
        if (::collision::Session_Has_Owner(retreat)) return;
        Request_Retreat_TE(retreat, player->Id, 0);
        Story_Log_Printf_NL("STORY REWARD - Force retreat of player %s.\015\012", p[0].c_str()); return;
    }
    case 0x4f: Set_Planet_Restricted_NP(self); return;
    case 0x50: Execute_Story_Media_ZV(self); return;
    case 0x51: Set_Planet_Visibility_TN(self); return;
    case 0x52:
        if (p[0].Size && Integer_ABJ(p[0]) == 0) Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(), 1);
        else reimpl::original<std::int32_t (*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
        return;
    case 0x53:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  ADD_OBJECTIVE failed due to incomplete parameters.\015\012");
        else { Story_Log_Printf_NL("STORY REWARD - ADD_OBJECTIVE %s.\015\012", p[0].c_str()); Add_Objective_ZR(event->Owner->Plot, &p[0], nullptr, 0, -1); }
        return;
    case 0x54: case 0x55:
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  REMOVE_OBJECTIVE failed due to incomplete parameters.\015\012"); return; }
        if (event->Reward == 0x54) {
            Story_Log_Printf_NL("STORY REWARD - REMOVE_OBJECTIVE %s.\015\012", p[0].c_str());
            Remove_Objective_GP(event->Owner->Plot, &p[0], 1);
        } else {
            Story_Log_Printf_NL("STORY REWARD - OBJECTIVE_COMPLETE %s.\015\012", p[0].c_str());
            Complete_Objective_GJ(event->Owner->Plot, &p[0]);
        }
        return;
    case 0x56:
        Story_Log_Printf_NL("STORY REWARD - Removing all objectives.\015\012");
        Clear_Objective_Selection_ZN(event->Owner->Plot); return;
    case 0x57:
        if (!p[0].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  OBJECTIVE_FAILED failed due to incomplete parameters.\015\012");
        else {
            Story_Log_Printf_NL("STORY REWARD - OBJECTIVE_FAILED %s.\015\012", p[0].c_str());
            Fail_Objective_GJ(event->Owner->Plot, &p[0]);
        }
        return;
    case 0x58:
        Story_Log_Printf_NL("STORY REWARD - Direct invasion has been ENABLED.\015\012");
        *engine::tutorial::Field<std::uint8_t>(0x1e0) = 1; return;
    case 0x59:
        Story_Log_Printf_NL("STORY REWARD - Direct invasion has been DISABLED.\015\012");
        *engine::tutorial::Field<std::uint8_t>(0x1e0) = 0; return;
    case 0x5a: {
        const bool enabled = p[0].Size ? Integer_ABJ(p[0]) != 0 : true;
        Story_Log_Printf_NL("STORY REWARD - Objective display has been %s.\015\012", enabled ? "ENABLED" : "DISABLED");
        *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a078>() = enabled; return;
    }
    case 0x5b: Reward_Flash_Fleet_With_Unit_AAN(self); return;
    case 0x5c: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SELECT_PLANET failed due to incomplete parameters.\015\012"); return; }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SELECT_PLANET failed due to invalid unit %s.\015\012", p[0].c_str()); return; }
        auto* objects = Find_Objects_ABJ(type);
        if (!objects->Count) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SELECT_PLANET failed due to non-existent unit %s.\015\012", p[0].c_str()); return; }
        Story_Log_Printf_NL("STORY REWARD - Selecting planet %s.\015\012", p[0].c_str());
        Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(), objects->Data[0], 0); return;
    }
    case 0x5d: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FORCE_CLICK_GUI failed due to incomplete parameters.\015\012"); return; }
        void* component = Find_Named_Action_CO(engine::ui::Command_Bar_At<void,0x140b27f60>(), p[0].c_str());
        if (!component) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FORCE_CLICK_GUI failed due to invalid component name %s.\015\012", p[0].c_str()); return; }
        // Signature from call site 0x140458dae: rcx component, dl=1; result ignored (slot 65).
        Slot_ABJ<void (*)(void*, std::uint8_t)>(component, 65)(component, 1); return;
    }
    case 0x5e: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_PRODUCTION_CHOICE failed due to incomplete parameters.\015\012"); return; }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_PRODUCTION_CHOICE failed due to invalid unit type %s.\015\012", p[0].c_str()); return; }
        const char* text = p[1].Size ? p[1].c_str() : nullptr;
        Story_Log_Printf_NL("STORY REWARD - Flashing production choice %s.\015\012", p[0].c_str());
        reimpl::original<std::uintptr_t (*)(void*, const void*, std::uintptr_t)>(0x1402f58d0)(engine::ui::Command_Bar_At<void,0x140b27f60>(), type, reinterpret_cast<std::uintptr_t>(text)); return;
    }
    case 0x5f: case 0x60: {
        const bool tutorial = event->Reward == 0x60;
        if (!p[0].Size || (!tutorial && !p[1].Size)) {
            if (tutorial) Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_TUTORIAL_PLAYER needs param1 = player faction\015\012");
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_MAX_TECH_LEVEL failed due to incomplete parameters.\015\012");
            return;
        }
        void* faction = Story_Faction_ABJ(p[0]);
        if (!faction) {
            if (tutorial) Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_TUTORIAL_PLAYER failed because of unknown player faction %s.\015\012", p[0].c_str());
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_MAX_TECH_LEVEL failed because of unknown player faction %s.\015\012", p[0].c_str());
            return;
        }
        auto* player = static_cast<Player_ABJ*>(Find_Player_ABJ(faction));
        if (!player) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_MAX_TECH_LEVEL failed because no player exists for faction %s.\015\012", p[0].c_str()); return; }
        if (tutorial) player->Tutorial = 1;
        else player->MaxTechLevel = Integer_ABJ(p[1]);
        return;
    }
    case 0x61:
        Story_Log_Printf_NL("STORY REWARD - Pausing galactic mode.\015\012");
        reimpl::original<std::int32_t (*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>()); return;
    case 0x62:
        Story_Log_Printf_NL("STORY REWARD - Unpausing galactic mode.\015\012");
        Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(), 1); return;
    case 0x64: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_SPECIAL_ABILITY failed due to incomplete parameters.\015\012"); return; }
        std::uint32_t kind = 0;
        void* registry = *(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
        // Signature from call site 0x140458feb: rcx registry, rdx string, r8 address of the 8-byte home local, al success.
        // The output is a dword; the adjacent dword is reserved in the original home slot.
        std::uint32_t output[2]; output[0] = kind;
        const bool found = Slot_ABJ<bool (*)(void*, const void*, void*)>(registry, 4)(registry, &p[0], output);
        if (!found) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_SPECIAL_ABILITY failed due to invalid ability type %s.\015\012", p[0].c_str()); return; }
        const char* text = p[1].Size ? p[1].c_str() : nullptr;
        Story_Log_Printf_NL("STORY REWARD - Flashing special ability %s.\015\012", p[0].c_str());
        reimpl::original<std::uintptr_t (*)(void*, std::int32_t, std::uintptr_t)>(0x1402f5990)(engine::ui::Command_Bar_At<void,0x140b27f60>(), static_cast<std::int32_t>(output[0]), reinterpret_cast<std::uintptr_t>(text)); return;
    }
    case 0x65: Set_Sandbox_Objectives_ABG(event->Owner->Plot); return;
    case 0x66: Force_Hero_Respawn_TQ(self); return;
    case 0x67: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SCROLL_LOCK takes one parameter, and param = 0 or 1 \015\012"); return; }
        const bool locked = Integer_ABJ(p[0]) != 0;
        if (locked) Story_Log_Printf_NL("STORY REWARD - Locking user scrolling (SCROLL_LOCK = 1)\015\012");
        else Story_Log_Printf_NL("STORY REWARD - Unlocking user scrolling (SCROLL_LOCK = 0)\015\012");
        (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->ScrollLocked = locked; return;
    }
    case 0x68: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SKIRMISH_RULES takes one parameter, and param = 0 or 1 \015\012"); return; }
        const bool enabled = Integer_ABJ(p[0]) != 0;
        if (enabled) Story_Log_Printf_NL("STORY REWARD - Setting game to use Skirmish Rules.\015\012");
        else Story_Log_Printf_NL("STORY REWARD - Turning off skirmish rule override.\015\012");
        *engine::modes::Manager_Field<std::uint8_t,0x1e5>() = enabled; return;
    }
    case 0x69:
        Story_Log_Printf_NL("STORY REWARD - Resetting (turning OFF) all galactic filters");
        reimpl::original<void (*)(void*)>(0x1403ca430)(engine::ui::Command_Bar_At<void,0x140b27f60>()); return;
    case 0x6a: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_ADVISOR takes one parameter, and param = 0 or 1 \015\012"); return; }
        const bool enabled = Integer_ABJ(p[0]) != 0;
        Story_Log_Printf_NL("STORY REWARD - Setting on-screen advisor to %s.\015\012", enabled ? "ON" : "OFF");
        auto* player = static_cast<Player_ABJ*>(event->Owner->Player);
        void* manager = *engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x1404591be: rcx manager, eax signed mode index; no other argument is defined after the log call.
        const auto mode = Slot_ABJ<std::int32_t (*)(void*)>(manager, 28)(manager);
        player->Advisors[mode] = enabled; return;
    }
    case 0x6b:
        Story_Log_Printf_NL("STORY REWARD - Starting Cinematic Mode");
        Begin_Cursor_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(), 0); return;
    case 0x6c:
        Story_Log_Printf_NL("STORY REWARD - Stopping Cinematic Mode");
        Reset_State_Block(engine::camera::Motion_Field<void,0x0>()); return;
    case 0x6d: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_COMMAND_BAR takes one parameter, and param = 0 or 1 \015\012"); return; }
        const bool enabled = Integer_ABJ(p[0]) != 0;
        Story_Log_Printf_NL("STORY REWARD - Setting show-command-bar to %s.\015\012", enabled ? "ON" : "OFF");
        void* manager = *engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x14045926f: rcx manager, eax mode (slot 28).
        const auto mode = Slot_ABJ<std::int32_t (*)(void*)>(manager, 28)(manager);
        // r8/r9 are volatile after slot 28; the callee forwards them as don't-care values (rule 9).
        if (!mode) reimpl::original<void (*)(void*, std::uint8_t, std::uint64_t, std::uint64_t)>(0x14030ef20)(engine::ui::Command_Bar_At<void,0x140b27f60>(), enabled, 0, 0);
        else if (mode == 1 || mode == 2) {
            Change_Mode_Disable_Count_ZR(engine::ui::Command_Bar_At<void,0x140b27f60>(), enabled);
            auto* count = engine::ui::Input_Disable_Count_Field<std::int32_t>();
            if (enabled) { *count = static_cast<std::int32_t>(static_cast<std::uint32_t>(*count) - 1); if (*count < 0) *count = 0; }
            else *count = static_cast<std::int32_t>(static_cast<std::uint32_t>(*count) + 1);
        }
        return;
    }
    case 0x6e:
        Story_Log_Printf_NL("STORY REWARD - Hiding the autoresolve interface.");
        *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a991>() = 1; return;
    case 0x6f: case 0x70: {
        void* player = event->Owner->Player;
        const bool enable = event->Reward == 0x70;
        if (!p[0].Size) {
            if (enable) Story_Log_Printf_NL("STORY REWARD - Error! Enable Buildable - No unit specified\015\012");
            else Story_Log_Printf_NL("STORY REWARD - Error! Disable Buildable - No unit specified\015\012");
            return;
        }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) return;
        if (enable) {
            reimpl::original<bool (*)(std::uint8_t*, void*)>(0x1402860b0)(static_cast<std::uint8_t*>(player), type);
            Story_Log_Printf_NL("STORY REWARD - Re-enabling production of %s\015\012", p[0].c_str());
        } else {
            Add_Unique_Pointer_1d8(player, type);
            Story_Log_Printf_NL("STORY REWARD - Disabling production of %s\015\012", p[0].c_str());
        }
        return;
    }
    case 0x71: case 0x72: {
        const bool selection = event->Reward == 0x72;
        if (!p[0].Size) {
            if (selection) Story_Log_Printf_NL("STORY REWARD - ERROR!  LOCK_PLANET_SELECTION takes one parameter, param = 0 or 1 \015\012");
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  HIDE_CURSOR_ON_CLICK takes one parameter, param = 0 or 1 \015\012");
            return;
        }
        const bool enabled = Integer_ABJ(p[0]) != 0;
        if (selection) {
            Story_Log_Printf_NL("STORY REWARD - LOCK_PLANET_SELECTION set to %s\015\012", enabled ? "ON" : "OFF");
            *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>() = enabled;
        } else {
            Story_Log_Printf_NL("STORY REWARD - HIDE_CURSOR_ON_CLICK set to %s\015\012", enabled ? "ON" : "OFF");
            *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a992>() = enabled;
        }
        return;
    }
    case 0x73: case 0x75: case 0x77: {
        const auto reward = event->Reward;
        if (!p[0].Size) {
            if (reward == 0x73) Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_SMUGGLE_SLOT takes one parameter, a planet name \015\012");
            else if (reward == 0x75) Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_RAID_SLOT takes one parameter, a planet name \015\012");
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_STEAL_SLOT takes one parameter, a planet name \015\012");
            return;
        }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) {
            if (reward == 0x73) Story_Log_Printf_NL("STORY REWARD - ERROR!  SELECT_PLANET failed due to invalid unit %s.\015\012", p[0].c_str());
            else if (reward == 0x75) Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_RAID_SLOT failed due to invalid unit %s.\015\012", p[0].c_str());
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_STEAL_SLOT failed due to invalid unit %s.\015\012", p[0].c_str());
            return;
        }
        auto* objects = Find_Objects_ABJ(type);
        if (!objects->Count) {
            if (reward == 0x73) Story_Log_Printf_NL("STORY REWARD - ERROR!  SELECT_PLANET failed due to non-existent unit %s.\015\012", p[0].c_str());
            else if (reward == 0x75) Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_RAID_SLOT failed due to non-existent unit %s.\015\012", p[0].c_str());
            else Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_STEAL_SLOT failed due to non-existent unit %s.\015\012", p[0].c_str());
            return;
        }
        if (reward == 0x73) {
            *engine::tutorial::Field<void*>(0x228) = objects->Data[0];
            Story_Log_Printf_NL("STORY REWARD - Forcing smuggle slot to be shown at planet %s\015\012", p[0].c_str());
        } else if (reward == 0x75) {
            *engine::tutorial::Field<void*>(0x230) = objects->Data[0];
            Story_Log_Printf_NL("STORY REWARD - Forcing raid slot to be shown at planet %s\015\012", p[0].c_str());
        } else {
            *engine::tutorial::Field<void*>(0x238) = objects->Data[0];
            Story_Log_Printf_NL("STORY REWARD - Forcing steal slot to be shown at planet %s\015\012", p[0].c_str());
        }
        return;
    }
    case 0x74:
        *engine::tutorial::Field<void*>(0x228) = nullptr;
        Story_Log_Printf_NL("STORY REWARD - No longer forcing smuggle slot to be shown\015\012"); return;
    case 0x76:
        *engine::tutorial::Field<void*>(0x230) = nullptr;
        Story_Log_Printf_NL("STORY REWARD - No longer forcing raid slot to be shown\015\012"); return;
    case 0x78:
        *engine::tutorial::Field<void*>(0x238) = nullptr;
        Story_Log_Printf_NL("STORY REWARD - No longer forcing steal slot to be shown\015\012"); return;
    case 0x79: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FINISHED_TUTORIAL takes one parameter, name of the tutorial. \015\012"); return; }
        Story_Log_Printf_NL("STORY REWARD - Finished Tutorial %s\015\012", p[0].c_str());
        const auto hash = crc32_bytes_Entry(p[0].c_str(), static_cast<std::uint32_t>(p[0].Size), 0);
        Append_Numeric_Token_CU(static_cast<void*>(&player_profile::Global()), static_cast<std::int32_t>(hash));
        (&player_profile::Global())->PlayerProfileClass::Save(); return;
    }
    case 0x7a: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  BOMBARD_DELAY takes one parameter. \015\012"); return; }
        const float delay = static_cast<float>(Number_ABJ(p[0]));
        // Preserve the original mismatched %s format with a promoted float argument.
        Story_Log_Printf_NL("STORY REWARD - Setting planetary bombard delay %s\015\012", static_cast<double>(delay));
        auto* bombard = (*engine::modes::Manager_Field<Mode_Manager_ABJ*,0x38>())->Bombard;
        if (bombard) bombard->Delay = delay;
        return;
    }
    case 0x7b:
        Story_Log_Printf_NL("STORY REWARD - Enabling bounty collection\015\012");
        *engine::tutorial::Field<std::uint8_t>(0x299) = 1; return;
    case 0x7c:
        Story_Log_Printf_NL("STORY REWARD - Disabling bounty collection\015\012");
        *engine::tutorial::Field<std::uint8_t>(0x299) = 0; return;
    case 0x7d: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  REMOVE_CORRUPTION needs a planet name. \015\012"); return; }
        auto* type = static_cast<Named_Type_ABJ*>(Find_Type_ABJ(p[0].c_str()));
        if (!type) { Story_Log_Printf_NL("STORY REWARD - ERROR!  REMOVE_CORRUPTION failed due to invalid unit %s.\015\012", p[0].c_str()); return; }
        auto* objects = Find_Objects_ABJ(type);
        if (!objects->Count) { Story_Log_Printf_NL("STORY REWARD - ERROR!  REMOVE_CORRUPTION failed due to non-existent unit %s.\015\012", p[0].c_str()); return; }
        auto* object = objects->Data[0];
        if (object->PlanetBehaviorIndex == 0xff) { Story_Log_Printf_NL("STORY REWARD - ERROR!  REMOVE_CORRUPTION failed due to %s not being a planet.\015\012", p[0].c_str()); return; }
        const float delay = p[1].Size ? static_cast<float>(Number_ABJ(p[1])) : 10.0f;
        // GameObjectClass slot 2; signature from call site 0x140459894: rcx object, edx=3, rax behavior.
        void* behavior = Slot_ABJ<void* (*)(void*, std::uint32_t)>(object, 2)(object, 3);
        reimpl::original<bool (*)(void*, void*, void*, float)>(0x1403f6770)(behavior, object, nullptr, delay);
        // The original passes a double to a %d conversion as well.
        Story_Log_Printf_NL("STORY REWARD - Removing corruption on %s in %d seconds\015\012", type->Name.c_str(), static_cast<double>(delay)); return;
    }
    case 0x7e: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  GIVE_BLACK_MARKET needs an item name. \015\012"); return; }
        void* player = event->Owner->Player;
        for (std::int32_t i = 0; i < engine::resources::Black_Market_Items().ActiveCount; ++i) {
            auto* item = static_cast<Market_Item_ABJ*>(engine::resources::Black_Market_Item_At(static_cast<void*>(&engine::resources::Black_Market_Items()), i));
            if (item->Name.Size == p[0].Size && std::memcmp(item->Name.c_str(), p[0].c_str(), item->Name.Size) == 0) {
                Add_Unique_Registry_Object_CO(player, item);
                Story_Log_Printf_NL("STORY REWARD - Unlocking Black Market item %s\015\012", p[0].c_str()); return;
            }
        }
        return;
    }
    case 0x7f: Show_Special_Slot_NQ(self); return;
    case 0x81: {
        if (!p[0].Size || !p[1].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE takes two parameters, a planet name and building type \015\012"); return; }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE failed due to invalid planet %s.\015\012", p[0].c_str()); return; }
        auto* objects = Find_Objects_ABJ(type);
        if (!objects->Count) { Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE failed due to non-existent planet %s.\015\012", p[0].c_str()); return; }
        void* structureType = Find_Type_ABJ(p[1].c_str());
        auto* state = objects->Data[0]->Planet;
        const auto count = state->StructureCount;
        auto** structure = state->Structures;
        for (std::int32_t i = 0; i < count; ++i, ++structure) {
            if ((*structure)->Type == structureType) {
                Purchase_Production_Entry_AAL(*structure, 0.0f, 0.0f, 0xffffffff, objects->Data[0], 1);
                Story_Log_Printf_NL("STORY REWARD - SABOTAGE_STRUCTURE success at planet %s.\015\012", p[0].c_str()); return;
            }
        }
        Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE failed due to non-existent structure %s.\015\012", p[1].c_str()); return;
    }
    case 0x82: {
        const bool enabled = p[0].Size ? Integer_ABJ(p[0]) != 0 : true;
        *engine::tutorial::Field<std::uint8_t>(0x29a) = enabled;
        Story_Log_Printf_NL("STORY REWARD - ENABLE_SABOTAGE set to %s.\015\012", enabled ? "TRUE" : "FALSE"); return;
    }
    case 0x83: {
        if (!p[0].Size) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_ADVANCED_MAP_OBJECT takes a parameter, the object name\015\012"); return; }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) { Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_ADVANCED_MAP_OBJECT failed due to invalid object %s.\015\012", p[0].c_str()); return; }
        Story_Log_Printf_NL("STORY REWARD - FLASH_ADVANCED_MAP_OBJECT %s.\015\012", p[0].c_str());
        Flash_Type_Command_Button_SU(engine::ui::Command_Bar_At<void,0x140b27f60>(), type); return;
    }
    case 0x84: case 0x85: case 0x86: case 0x87: case 0x88: case 0x8b: case 0x8c: {
        const auto reward = event->Reward;
        if (!p[0].Size) {
            switch (reward) {
            case 0x84: Story_Log_Printf_NL("STORY REWARD - ERROR!  DISABLE_INVASION takes a parameter, the planet name\015\012"); break;
            case 0x85: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_ALL_ABILITIES takes a parameter, the planet name\015\012"); break;
            case 0x86: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_CORRUPTION takes a parameter, the planet name\015\012"); break;
            case 0x87: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_BLACK_MARKET takes a parameter, the planet name\015\012"); break;
            case 0x88: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_SABOTAGE takes a parameter, the planet name\015\012"); break;
            case 0x8b: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_AUTORESOLVE takes a parameter, the planet name\015\012"); break;
            case 0x8c: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_GALACTIC_CORRUPTION_HOLOGRAM takes the planet name as the first parameter.\015\012"); break;
            }
            return;
        }
        void* type = Find_Type_ABJ(p[0].c_str());
        if (!type) {
            switch (reward) {
            case 0x84: Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x85: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_ALL_ABILITIES failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x86: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_CORRUPTION failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x87: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_BLACK_MARKET failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x88: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_SABOTAGE failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x8b: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_AUTORESOLVE failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            case 0x8c: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_GALACTIC_CORRUPTION_HOLOGRAM failed due to invalid planet %s.\015\012", p[0].c_str()); break;
            }
            return;
        }
        auto* objects = Find_Objects_ABJ(type);
        Planet_State_ABJ* state = nullptr;
        if (objects->Count && reward == 0x8c && objects->Data[0]) state = objects->Data[0]->Planet;
        if (!objects->Count || (reward == 0x8c && !state)) {
            switch (reward) {
            case 0x84: Story_Log_Printf_NL("STORY REWARD - ERROR!  SABOTAGE_STRUCTURE failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x85: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_ALL_ABILITIES failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x86: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_CORRUPTION failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x87: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_BLACK_MARKET failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x88: Story_Log_Printf_NL("STORY REWARD - ERROR!  RESTRICT_SABOTAGE failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x8b: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_AUTORESOLVE failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            case 0x8c: Story_Log_Printf_NL("STORY REWARD - ERROR!  ENABLE_GALACTIC_CORRUPTION_HOLOGRAM failed due to non-existent planet %s.\015\012", p[0].c_str()); break;
            }
            return;
        }
        const bool enabled = p[1].Size ? Integer_ABJ(p[1]) != 0 : true;
        if (reward == 0x84) {
            Story_Log_Printf_NL("STORY REWARD - ENABLE_INVASION, Invasions %s at %s.\015\012", enabled ? "ENABLED" : "DISABLED", p[0].c_str());
            reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x140446f40)(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else if (reward == 0x85) {
            Story_Log_Printf_NL("STORY REWARD - RESTRICT_ALL_ABILITIES, Abilities %s at %s.\015\012", enabled ? "RESTRICTED" : "ENABLED", p[0].c_str());
            Set_Unique_Tracked_Object_CR(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else if (reward == 0x86) {
            Story_Log_Printf_NL("STORY REWARD - RESTRICT_CORRUPTION, Corruption %s at %s.\015\012", enabled ? "RESTRICTED" : "ENABLED", p[0].c_str());
            reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x14044ad20)(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else if (reward == 0x87) {
            Story_Log_Printf_NL("STORY REWARD - RESTRICT_BLACK_MARKET, Black market %s at %s.\015\012", enabled ? "RESTRICTED" : "ENABLED", p[0].c_str());
            reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x14044ac60)(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else if (reward == 0x88) {
            Story_Log_Printf_NL("STORY REWARD - RESTRICT_SABOTAGE, Sabotage %s at %s.\015\012", enabled ? "RESTRICTED" : "ENABLED", p[0].c_str());
            reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x14044ade0)(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else if (reward == 0x8b) {
            Story_Log_Printf_NL("STORY REWARD - ENABLE_AUTORESOLVE, Autoresolve %s at %s.\015\012", enabled ? "ENABLED" : "DISABLED", p[0].c_str());
            reimpl::original<void (*)(void*, void*, std::uint8_t)>(0x14044aba0)(engine::tutorial::Field<void>(0x0), objects->Data[0], enabled);
        } else {
            state->CorruptionHologram = enabled;
            Story_Log_Printf_NL("STORY REWARD - ENABLE_GALACTIC_CORRUPTION_HOLOGRAM, Hologram %s at %s.\015\012", enabled ? "ENABLED" : "DISABLED", p[0].c_str());
        }
        return;
    }
    case 0x89: case 0x8a: {
        const bool bombing = event->Reward == 0x89;
        const bool enabled = p[0].Size ? Integer_ABJ(p[0]) != 0 : true;
        if (bombing) {
            Story_Log_Printf_NL("STORY REWARD - ENABLE_FLEET_COMBINE, Fleet combining %s.\015\012", enabled ? "ENABLED" : "DISABLED");
            *engine::tutorial::Field<std::uint8_t>(0x29b) = enabled;
        } else {
            Story_Log_Printf_NL("STORY REWARD - ENABLE_COMBAT_CINEMATIC, Combat cinematic %s.\015\012", enabled ? "ENABLED" : "DISABLED");
            *engine::tutorial::Field<std::uint8_t>(0x29c) = enabled;
        }
        return;
    }
    case 0x8d:
        if (!p[0].Size || !p[1].Size) Story_Log_Printf_NL("STORY REWARD - ERROR!  REPLACE_OBJECTIVE takes two parameters.\015\012");
        else {
            Story_Log_Printf_NL("STORY REWARD - REPLACE_OBJECTIVE %s with %s.\015\012", p[0].c_str(), p[1].c_str());
            Rename_Command_Label_ZO(event->Owner->Plot, &p[0], &p[1]);
        }
        return;
    case 0x8e: {
        const bool enabled = p[0].Size ? Integer_ABJ(p[0]) != 0 : true;
        Story_Log_Printf_NL("STORY REWARD - Enable victory movies turned %s.\015\012", enabled ? "ON" : "OFF");
        *engine::tutorial::Field<std::uint8_t>(0x29e) = enabled; return;
    }
    default:
        Story_Log_Printf_NL("STORY REWARD - ERROR!  Reward for event %s needs some code support!\015\012", event->Name.c_str()); return;
    }
}
} // namespace leaf

REIMPL_REPLACE(0x140456970, leaf::Dispatch_Story_Reward_ABJ);
