#include "game/players/control_source_query.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/net/broadcaster.hpp"
#include "game/maps/catalog.hpp"
#include "game/ui/control_images.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/render/player_palette.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include <cwchar>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// EnumConversionClass<UnitAbilityType>, RTTI 0x1408a6d88.
// Each hash table starts with load factor, sentinel/list size, and bucket vector.
struct Enum_Map_XG {
    std::uint8_t Unknown00;
    std::uint8_t Padding01[3];
    float Load_Factor;
    game_stl::ListNode* Head;
    std::uint64_t Count;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(sizeof(Enum_Map_XG) == 0x40);
static_assert(offsetof(Enum_Map_XG, Unknown00) == 0);
static_assert(offsetof(Enum_Map_XG, Load_Factor) == 4);
static_assert(offsetof(Enum_Map_XG, Head) == 8);
static_assert(offsetof(Enum_Map_XG, Count) == 0x10);
static_assert(offsetof(Enum_Map_XG, Buckets) == 0x18);
static_assert(offsetof(Enum_Map_XG, Mask) == 0x30);
static_assert(offsetof(Enum_Map_XG, Bucket_Count) == 0x38);
struct Ability_Registry_XG {
    void* Vtable;
    Enum_Map_XG Names;
    Enum_Map_XG IDs;
    std::uint64_t Maximum;
};
static_assert(sizeof(Ability_Registry_XG) == 0x90);
static_assert(offsetof(Ability_Registry_XG, Vtable) == 0);
static_assert(offsetof(Ability_Registry_XG, Names) == 8);
static_assert(offsetof(Ability_Registry_XG, IDs) == 0x48);
static_assert(offsetof(Ability_Registry_XG, Maximum) == 0x88);
void Construct_Enum_Map_XG(Enum_Map_XG& map) {
    map.Load_Factor = 0;
    map.Unknown00 = 0;
    map.Head = nullptr;
    map.Count = 0;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));
    head->Next = head;
    head->Prev = head;
    map.Head = head;
    map.Buckets.First = nullptr;
    map.Buckets.Last = nullptr;
    map.Buckets.End = nullptr;
    map.Mask = 7;
    map.Bucket_Count = 8;
    map.Load_Factor = 1.0f;
    leaf::Assign_Qword_Storage_KO(&map.Buckets, 16, reinterpret_cast<std::uint64_t>(map.Head));
}
// First six names are small-string stores in the original basic blocks.
void Register_Inline_Ability_XG(void* registry, std::int32_t id, const char* name, std::uint64_t size) {
    game_stl::String text;
    std::memcpy(text.Buffer, name, static_cast<std::size_t>(size + 1));
    text.Size = size;
    text.Capacity = 15;
    leaf::Register_Enum_Name_VU(registry, id, &text);
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
}
void Register_Assigned_Ability_XG(void* registry, std::int32_t id, std::uintptr_t address, std::uint64_t size) {
    game_stl::String text;
    text.Buffer[0] = 0;
    text.Size = 0;
    text.Capacity = 15;
    leaf::Assign_String_TA(&text, reimpl::at<const char>(address), size);
    leaf::Register_Enum_Name_VU(registry, id, &text);
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
}
void Register_Constructed_Ability_XG(void* registry, std::int32_t id, std::uintptr_t address) {
    game_stl::String text;
    leaf::Construct_C_String_TY(&text, reimpl::at<const char>(address));
    leaf::Register_Enum_Name_VU(registry, id, &text);
    leaf::Tidy_String_Member_Entry(&text);
}
} // namespace

namespace leaf {
// Original name unknown. Constructs both tables before registering names in original order.
void* Create_Unit_Ability_Registry_XG(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Unit_Ability);}
REIMPL_REPLACE(0x1405dea20, leaf::Create_Unit_Ability_Registry_XG);
} // namespace leaf

namespace {
struct Lobby_Player_XG {
    game_stl::WString Name;
    std::uint8_t Unknown20[0x70];
    std::int32_t Color;
    std::int32_t Faction;
    std::int32_t Team;
    std::uint8_t Unknown9c[4];
    std::int32_t Slot;
    std::uint8_t UnknownA4[0x20];
    std::uint8_t Local;
    std::uint8_t UnknownC5[0x113];
};
static_assert(sizeof(Lobby_Player_XG) == 0x1d8);
static_assert(offsetof(Lobby_Player_XG, Name) == 0);
static_assert(offsetof(Lobby_Player_XG, Color) == 0x90);
static_assert(offsetof(Lobby_Player_XG, Faction) == 0x94);
static_assert(offsetof(Lobby_Player_XG, Team) == 0x98);
static_assert(offsetof(Lobby_Player_XG, Slot) == 0xa0);
static_assert(offsetof(Lobby_Player_XG, Local) == 0xc4);
struct Lobby_Players_XG {
    std::uint8_t Unknown00[8];
    Lobby_Player_XG* Data;
    std::int32_t Count;
};
static_assert(offsetof(Lobby_Players_XG, Data) == 8);
static_assert(offsetof(Lobby_Players_XG, Count) == 0x10);
struct Lobby_Style_XG {
    game_stl::WString Text;
    std::uint64_t Unknown20;
    std::uint32_t Unknown28;
    float First_Color[4];
    float Second_Color[4];
    std::uint8_t Flag4c;
    std::uint8_t Flag4d;
    std::uint8_t Padding4e[2];
    std::uint32_t Value50;
    std::uint32_t Value54;
};
static_assert(sizeof(Lobby_Style_XG) == 0x58);
static_assert(offsetof(Lobby_Style_XG, Text) == 0);
static_assert(offsetof(Lobby_Style_XG, Unknown20) == 0x20);
static_assert(offsetof(Lobby_Style_XG, Unknown28) == 0x28);
static_assert(offsetof(Lobby_Style_XG, First_Color) == 0x2c);
static_assert(offsetof(Lobby_Style_XG, Second_Color) == 0x3c);
static_assert(offsetof(Lobby_Style_XG, Flag4c) == 0x4c);
static_assert(offsetof(Lobby_Style_XG, Flag4d) == 0x4d);
static_assert(offsetof(Lobby_Style_XG, Value50) == 0x50);
static_assert(offsetof(Lobby_Style_XG, Value54) == 0x54);
struct Lobby_Map_XG {
    std::uint8_t Unknown00[0xac];
    std::int32_t Slots;
};
static_assert(offsetof(Lobby_Map_XG, Slots) == 0xac);
struct Steam_Lobby_XG {
    std::uint8_t Unknown00[0x220];
    std::int32_t Slots;
};
static_assert(offsetof(Steam_Lobby_XG, Slots) == 0x220);
void* Dialog_Manager_XG() { return engine::ui::Primary_GUI_Field<void,0>(); }
const std::string* Native_String_XG(const game_stl::String& text) {
    return reinterpret_cast<const std::string*>(&text);
}
void Assign_Control_Name_XG(game_stl::String& name, std::uintptr_t table, std::int32_t index) {
    name.Buffer[0] = 0;
    name.Size = 0;
    name.Capacity = 15;
    const char* source = reimpl::at<const char*>(table)[index];
    leaf::Assign_String_TA(&name, source, std::strlen(source));
}
template<std::uintptr_t Target>
void Control_Action_XG(std::int32_t dialog, std::uintptr_t table, std::int32_t index) {
    static_assert(Target==0x1401c29e0 || Target==0x1401c2a40 || Target==0x1401c1320);
    game_stl::String name;
    Assign_Control_Name_XG(name, table, index);
    if constexpr(Target == 0x1401c29e0) leaf::Invoke_Named_Control_Slot12_RD(Dialog_Manager_XG(), dialog, Native_String_XG(name));
    else if constexpr(Target == 0x1401c2a40) leaf::Named_Control_Slot11_RA(Dialog_Manager_XG(), dialog, Native_String_XG(name));
    else engine::ui::Reset_Named_Combobox_Selection(Dialog_Manager_XG(), static_cast<std::uint32_t>(dialog), &name);
    game_stl::Tidy(&name);
}
template<std::uintptr_t Target>
void Control_Value_XG(std::int32_t dialog, std::uintptr_t table, std::int32_t index, std::uint32_t value) {
    static_assert(Target==0x1401c30d0 || Target==0x1401c1250 || Target==0x1401c1170);
    game_stl::String name;
    Assign_Control_Name_XG(name, table, index);
    if constexpr(Target==0x1401c30d0) leaf::Set_Gadget_Visible_NY(Dialog_Manager_XG(), dialog, Native_String_XG(name), static_cast<std::uint8_t>(value));
    else if constexpr(Target==0x1401c1250) engine::ui::Select_Named_Combobox_Item(Dialog_Manager_XG(), dialog, &name, value);
    else engine::ui::Remove_Named_Combobox_Item(Dialog_Manager_XG(), dialog, &name, value);
    game_stl::Tidy(&name);
}
void Copy_Lobby_Style_XG(Lobby_Style_XG& to, const Lobby_Style_XG& from) {
    leaf::Copy_Construct_WString(&to.Text, &from.Text);
    to.Unknown20 = from.Unknown20;
    to.Unknown28 = from.Unknown28;
    leaf::Copy_Float4(to.First_Color, from.First_Color);
    leaf::Copy_Float4(to.Second_Color, from.Second_Color);
    to.Flag4c = from.Flag4c;
    to.Flag4d = from.Flag4d;
    to.Value50 = from.Value50;
    to.Value54 = from.Value54;
}

void Destroy_Lobby_Style_XG(Lobby_Style_XG& style) {


    leaf::Tidy_WString_Member_Entry(&style.Text);
}
void Set_Lobby_Text_XG(std::int32_t dialog, const game_stl::String& name, const void* text,
                       std::int32_t state, Lobby_Style_XG& style, std::uint8_t final) {
    engine::ui::Add_Named_Combobox_Item
        (Dialog_Manager_XG(), dialog, &name, text, state, style.First_Color, style.Second_Color, 0, final);
}
// Original allocates these four strings directly (size includes the embedded NUL).
void Construct_Local_Control_Name_XG(game_stl::String& name) {
    name.Pointer = static_cast<char*>(game_stl::Game_New(32));
    std::memcpy(name.Pointer, "IDC_PLAYER_NAME_0\0", 18);
    name.Size = 17;
    name.Capacity = 31;
}
void Refresh_Empty_Lobby_Slot_XG(std::int32_t dialog, std::int32_t slot) {
    game_stl::WString text;
    text.Buffer[0] = 0; text.Size = 0; text.Capacity = 7;
    float color[4];
    ::Float4_Set_One(color);
    game_stl::String name;
    Assign_Control_Name_XG(name, 0x140a11f40, slot);
    const auto previous = static_cast<std::uint32_t>(leaf::Get_Dialog_Current_Text_US(Dialog_Manager_XG(), dialog, Native_String_XG(name), &text, color, color));
    game_stl::Tidy(&name);
    Control_Value_XG<0x1401c1170>(dialog, 0x140a11f40, slot, 1);
    Assign_Control_Name_XG(name, 0x140a11f40, slot);
    const auto* source = static_cast<Lobby_Style_XG*>(leaf::Find_Override_Record_KW(Dialog_Manager_XG(), engine::ui::Current_UI_Dialog(), &name, 12));
    Lobby_Style_XG style;
    Copy_Lobby_Style_XG(style, *source);
    game_stl::Tidy(&name);
    if (*reimpl::at<std::uint8_t>(0x140a62280) == 0) {
        game_stl::WString empty;
        empty.Buffer[0] = 0; empty.Size = 0; empty.Capacity = 7;
        reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&empty, reimpl::at<const wchar_t>(0x140800050), 2);
        Assign_Control_Name_XG(name, 0x140a11f40, slot);
        Set_Lobby_Text_XG(dialog, name, &empty, 1, style, 1);
        game_stl::Tidy(&name);
        if (empty.Capacity >= 8) game_stl::Deallocate_Bytes(empty.Pointer, empty.Capacity * 2 + 2);
    } else {
        Assign_Control_Name_XG(name, 0x140a11f40, slot);
        const void* open = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(0x140800028));
        Set_Lobby_Text_XG(dialog, name, open, 1, style, 1);
        game_stl::Tidy(&name);
    }
    if (previous < 2) {
        Control_Value_XG<0x1401c1250>(dialog, 0x140a11f40, slot, 0);
        Control_Action_XG<0x1401c1320>(dialog, 0x140a11fe0, slot);
        Control_Action_XG<0x1401c1320>(dialog, 0x140a11f90, slot);
        if (*reimpl::at<std::int32_t>(0x140a11f8c) != 1) Control_Action_XG<0x1401c1320>(dialog, 0x140a12030, slot);
        Control_Value_XG<0x1401c30d0>(dialog, 0x140a120d0, slot, 0);
        leaf::Set_Player_Status_Image_TN(dialog, static_cast<std::uint32_t>(slot), 0);
        Control_Action_XG<0x1401c29e0>(dialog, 0x140a12080, slot);
    }
    Destroy_Lobby_Style_XG(style);

    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
} // namespace

namespace leaf {
void Refresh_Lobby_Players_XG(void* first, void* second, std::int32_t mode, std::int32_t dialog, std::uint32_t extra) {
    auto* players = static_cast<Lobby_Players_XG*>(first);
    Lobby_Player_XG* local = nullptr;
    std::uint8_t used_colors[9]{};
    const auto initial_count = players->Count;
    for (std::int32_t i = 0; i < initial_count; ++i) if (players->Data[i].Local != 0) local = &players->Data[i];
    float colors[3][4];
    Copy_Float4(colors[0], static_cast<const float*>(engine::graphics::Palette_Color(5)));
    Copy_Float4(colors[1], static_cast<const float*>(engine::graphics::Palette_Color(15)));
    Copy_Float4(colors[2], static_cast<const float*>(engine::graphics::Palette_Color(2)));
    if (local != nullptr) {
        game_stl::String name;
        Construct_Local_Control_Name_XG(name);
        const auto* source = static_cast<const Lobby_Style_XG*>(Find_Override_Record_KW(Dialog_Manager_XG(), engine::ui::Current_UI_Dialog(), &name, 12));
        Lobby_Style_XG style;
        Copy_Lobby_Style_XG(style, *source);
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
        Construct_Local_Control_Name_XG(name);
        engine::ui::Clear_Named_Combobox_Items(Dialog_Manager_XG(), dialog, &name);
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
        Construct_Local_Control_Name_XG(name);
        Set_Lobby_Text_XG(dialog, name, local, 0, style, 0);
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
        Construct_Local_Control_Name_XG(name);
        engine::ui::Select_Named_Combobox_Item(Dialog_Manager_XG(), dialog, &name, 0);
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
        std::int32_t color = local->Color < 9 ? local->Color : 9;
        if (color < 1) color = 0;
        local->Color = color;
        Control_Value_XG<0x1401c1250>(dialog, 0x140a11f90, 0, static_cast<std::uint32_t>(local->Faction));
        Control_Value_XG<0x1401c1250>(dialog, 0x140a11fe0, 0, static_cast<std::uint32_t>(local->Color));
        if (*reimpl::at<std::int32_t>(0x140a11f8c) != 1) Control_Value_XG<0x1401c1250>(dialog, 0x140a12030, 0, static_cast<std::uint32_t>(local->Team));
        used_colors[local->Color] = 1;
        if (*reimpl::at<std::uint8_t>(0x140a62280) == 0) {
            Control_Action_XG<0x1401c29e0>(dialog, 0x140a11f40, 0);
            Control_Action_XG<0x1401c29e0>(dialog, 0x140a11fe0, 0);
            Control_Action_XG<0x1401c29e0>(dialog, 0x140a11f90, 0);
            Control_Action_XG<0x1401c29e0>(dialog, 0x140a12030, 0);
        } else {
            Control_Action_XG<0x1401c2a40>(dialog, 0x140a11f40, 0);
            Control_Action_XG<0x1401c2a40>(dialog, 0x140a11fe0, 0);
            Control_Action_XG<0x1401c2a40>(dialog, 0x140a11f90, 0);
            if (*reimpl::at<std::int32_t>(0x140a11f8c) != 1) Control_Action_XG<0x1401c2a40>(dialog, 0x140a12030, 0);
        }
        game_stl::String accept;
        accept.Buffer[0] = 0; accept.Size = 0; accept.Capacity = 15;
        Assign_String_TA(&accept, "IDC_ACCEPT_PLAYER_0", 19);
        Set_Gadget_Visible_NY(Dialog_Manager_XG(), dialog, Native_String_XG(accept), 1);
        game_stl::Tidy(&accept);
        Set_Player_Status_Image_TN(dialog, 0, 2);
        std::int32_t local_slot = 0;
        std::int32_t slots = 9;
        const auto map_slots = [&](void* map) { return map ? static_cast<Lobby_Map_XG*>(map)->Slots : 9; };
        if (*reimpl::at<std::uint8_t>(0x140a62280) == 0 && (mode == 4 || mode == 1)) {
            void* map;
            if (mode == 4) {
                void* steam = static_cast<void*>(engine::steam::Get_Lobby());
                local_slot = static_cast<std::int32_t>(Find_Local_Steam_Player_RG(steam));
                steam = static_cast<void*>(engine::steam::Get_Lobby());
                game_stl::WString wide;
                auto* text = reimpl::original<game_stl::WString*(*)(void*,void*)>(0x14006e210)(steam, &wide);
                game_stl::String narrow;
                void* key = Construct_Utf8_From_Wide_BV(&narrow, text->c_str());
                map = Find_Named_Record_KL(engine::maps::Get(), key);
                game_stl::Tidy(&narrow);
                game_stl::Tidy(&wide);
            } else {
                auto* player = static_cast<Lobby_Player_XG*>(Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0)));
                local_slot = player->Slot;
                game_stl::String narrow;
                void* key = Construct_Utf8_From_Wide_BV(&narrow, engine::net::Broadcaster_Field<game_stl::WString>(0x78)->c_str());
                map = Find_Named_Record_KL(engine::maps::Get(), key);
                Tidy_String_Member_Entry(&narrow);
            }
            slots = map_slots(map);
            if (local_slot < 0) local_slot = 0;
        } else if (*reimpl::at<std::uint8_t>(0x140a62280) != 0 && mode == 4) {
            auto* steam = static_cast<Steam_Lobby_XG*>(static_cast<void*>(engine::steam::Get_Lobby()));
            slots = steam->Slots;
        } else if (*reimpl::at<std::uint8_t>(0x140a62280) != 0 && mode == 1) {
            slots = *engine::net::Broadcaster_Field<std::int32_t>(0xc0);
        } else if (mode == 3) {
            auto* selected = player_profile::Field<game_stl::String>(*reimpl::at<std::int32_t>(0x140a11f8c) == 3 ? &PlayerProfileClass::LastInternetMapSpace : &PlayerProfileClass::LastInternetMapLand);
            game_stl::String copy; game_stl::Construct_Empty(&copy);
            Assign_String_TA(&copy, selected->c_str(), selected->Size);
            game_stl::String key; game_stl::Construct_Empty(&key);
            Assign_String_TA(&key, copy.c_str(), std::strlen(copy.c_str()));
            void* map = Find_Named_Record_KL(engine::maps::Get(), &key);
            game_stl::Tidy(&key);
            slots = map_slots(map);
            if (map && slots > 8) slots = 8;
            if (copy.Capacity >= 16) game_stl::Deallocate_Bytes(copy.Pointer, copy.Capacity + 1);
        }
        for (std::int32_t pass = 0; pass < 2; ++pass) {
            for (std::int32_t slot = 1; slot < 9; ++slot) {
                Assign_Control_Name_XG(name, 0x140a11f40, slot);
                const auto old = engine::ui::Named_Control_Active_Value(Dialog_Manager_XG(), dialog, &name);
                game_stl::Tidy(&name);
                bool reserve = false;
                bool active = old != 0;
                if (*reimpl::at<std::uint8_t>(0x140a62280) == 0) {
                    if (pass == 0) {
                        if (slot == local_slot) active = *reimpl::at<std::uint8_t>(0x140a62281) == 0;
                        else { active = false; reserve = slot < slots; }
                    }
                } else if (slot < slots) { if (old == 0) active = true; }
                else if (old != 0) active = false;
                if (mode == 3 && slot > 7) {
                    Control_Value_XG<0x1401c30d0>(dialog, 0x140a11f40, slot, 0);
                    Control_Value_XG<0x1401c30d0>(dialog, 0x140a11fe0, slot, 0);
                    Control_Value_XG<0x1401c30d0>(dialog, 0x140a11f90, slot, 0);
                    Control_Value_XG<0x1401c30d0>(dialog, 0x140a12030, slot, 0);
                }
                if (!active && old != 0) {
                    Control_Action_XG<0x1401c29e0>(dialog, 0x140a11f40, slot);
                    Control_Action_XG<0x1401c29e0>(dialog, 0x140a11fe0, slot);
                    Control_Action_XG<0x1401c29e0>(dialog, 0x140a11f90, slot);
                    Control_Action_XG<0x1401c29e0>(dialog, 0x140a12030, slot);
                    Control_Value_XG<0x1401c1250>(dialog, 0x140a11f40, slot, mode == 3 ? 1 : 0);
                } else if (active && old == 0) {
                    Control_Action_XG<0x1401c2a40>(dialog, 0x140a11f40, slot);
                    Control_Action_XG<0x1401c2a40>(dialog, 0x140a11fe0, slot);
                    Control_Action_XG<0x1401c2a40>(dialog, 0x140a11f90, slot);
                    if (*reimpl::at<std::int32_t>(0x140a11f8c) != 1) Control_Action_XG<0x1401c2a40>(dialog, 0x140a12030, slot);
                    Control_Value_XG<0x1401c1250>(dialog, 0x140a11f40, slot, 1);
                }
                if (*reimpl::at<std::uint8_t>(0x140a62280) == 0 && reserve) Control_Value_XG<0x1401c1250>(dialog, 0x140a11f40, slot, 0);
                Lobby_Player_XG* found = nullptr;
                for (std::int32_t i = 0; i < players->Count; ++i) {
                    if (players->Data[i].Slot == slot) { found = &players->Data[i]; break; }
                }
                if (found != nullptr) {
                    Refresh_Lobby_Player_TV(found, reinterpret_cast<std::uintptr_t>(local), dialog, slot, static_cast<std::uint32_t>(mode), extra, used_colors);
                    used_colors[found->Color] = 1;
                } else if (pass == 0) Refresh_Empty_Lobby_Slot_XG(dialog, slot);
            }
            players = static_cast<Lobby_Players_XG*>(second);
        }
        Destroy_Lobby_Style_XG(style);
    }

}
REIMPL_REPLACE(0x1400fe7c0, leaf::Refresh_Lobby_Players_XG);
} // namespace leaf

namespace {
// PlayersCommand vtable 0x1407ff988, slot 2. Layout from 0x14001fc40.
struct Players_Command_XG {
    std::uint8_t Unknown00[0x28];
    std::int32_t Mode;
    std::uint8_t Padding2c[4];
    game_stl::Vector<void*> Text;
    void* Extra;
};
static_assert(offsetof(Players_Command_XG, Mode) == 0x28);
static_assert(offsetof(Players_Command_XG, Text) == 0x30);
static_assert(offsetof(Players_Command_XG, Extra) == 0x48);
struct Player_Type_XG {
    std::uint8_t Unknown00[0x68];
    game_stl::WString Name;
};
static_assert(offsetof(Player_Type_XG, Name) == 0x68);
struct Command_Player_XG {
    std::uint8_t Unknown00[0x28];
    game_stl::WString Name;
    std::uint8_t Unknown48[0xc];
    std::int32_t Team;
    std::uint8_t Unknown58[0xa];
    std::uint8_t Human;
    std::uint8_t Unknown63[5];
    Player_Type_XG* Type;
    float Ping;
    std::uint8_t Unknown74[0x10c];
    std::uint8_t Active;
};
static_assert(offsetof(Command_Player_XG, Name) == 0x28);
static_assert(offsetof(Command_Player_XG, Team) == 0x54);
static_assert(offsetof(Command_Player_XG, Human) == 0x62);
static_assert(offsetof(Command_Player_XG, Type) == 0x68);
static_assert(offsetof(Command_Player_XG, Ping) == 0x70);
static_assert(offsetof(Command_Player_XG, Active) == 0x180);
struct Draw_Text_Reference_XG {
    std::uint8_t Unknown00[0x40];
    void** Vtable;
};
static_assert(offsetof(Draw_Text_Reference_XG, Vtable) == 0x40);
struct Player_Table_Bounds_XG { void** First; void** Last; };
static_assert(offsetof(Player_Table_Bounds_XG, First) == 0);
static_assert(offsetof(Player_Table_Bounds_XG, Last) == 8);
std::int32_t Command_Player_Count_XG() {
    auto* bounds = ::players::Primary_Field<Player_Table_Bounds_XG>();
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(bounds->Last) - reinterpret_cast<std::intptr_t>(bounds->First)) >> 3);
}
Command_Player_XG* Command_Player_At_XG(std::int32_t index) {
    return ::players::Native_Index_Lookup<Command_Player_XG*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(), index);
}
bool Player_Has_Peer_XG(Command_Player_XG* player) {
    return  ::players::Control_Source_Present<bool, void*>(player);
}
void* Process_Heap_XG() {
    return (*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
}
void* Heap_Allocate_XG(std::uint64_t bytes) {
    return (*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_XG(), 0, bytes);
}
void Heap_Free_XG(void* data) {
    (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_XG(), 0, data);
}
void* Heap_Reallocate_XG(void* data, std::uint64_t bytes) {
    return (*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_XG(), 0, data, bytes);
}
void* Array_New_XG(std::uint64_t bytes) {
    return reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes);
}
struct WString_Array_Block_XG {
    std::uint64_t Count;
    game_stl::WString First;
};
static_assert(offsetof(WString_Array_Block_XG, Count) == 0);
static_assert(offsetof(WString_Array_Block_XG, First) == 8);
game_stl::WString* Allocate_WString_Array_XG(std::uint64_t count) {
    const auto bytes = count > (UINT64_MAX - 8) / 32 ? UINT64_MAX : count * 32 + 8;
    auto* block = static_cast<WString_Array_Block_XG*>(Array_New_XG(bytes));
    if (!block) return nullptr;
    block->Count = count;
    auto* data = &block->First;
    for (std::uint64_t i = 0; i < count; ++i) {
        // The original clears a qword, rather than only the first wchar_t.
        std::memset(data[i].Buffer, 0, 8);
        data[i].Size = 0;
        data[i].Capacity = 7;
    }
    return data;
}
template<class T> struct Command_Array_XG {
    T* Data;
    std::int32_t Count;
    std::uint32_t Capacity;
};
// Capacity's high bit selects the process heap, as in DynamicVectorClass.
template<class T> void Free_Command_Array_XG(Command_Array_XG<T>& array) {
    if (array.Data) {
        if ((array.Capacity & 0x80000000u) != 0) Heap_Free_XG(array.Data);
        else if constexpr (std::is_same_v<T,game_stl::WString>) leaf::Delete_WStrings_KO(array.Data, 3);
        else game_stl::Game_Delete(array.Data, 0);
    }
}
template<class T> void Grow_Command_Array_XG(Command_Array_XG<T>& array) {
    const auto capacity = static_cast<std::int32_t>(array.Capacity & 0x7fffffffu);
    if (capacity > array.Count) return;
    const std::int32_t growth = capacity / 10 < 10 ? 10 : capacity / 10;
    const auto new_capacity = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth);
    if (new_capacity == 0) {
        if (array.Data) { Free_Command_Array_XG(array); array.Data = nullptr; array.Capacity &= 0x80000000u; array.Count = 0; }
        return;
    }
    const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(new_capacity)));
    T* replacement;
    if (array.Capacity & 0x80000000u) {
        const auto bytes = count * sizeof(T);
        replacement = static_cast<T*>(array.Data ? Heap_Reallocate_XG(array.Data, bytes) : Heap_Allocate_XG(bytes));
    } else {
        if constexpr (std::is_same_v<T,game_stl::WString>) replacement = Allocate_WString_Array_XG(count);
        else replacement = static_cast<T*>(Array_New_XG(count > UINT64_MAX / sizeof(T) ? UINT64_MAX : count * sizeof(T)));
        if (array.Data) {
            const auto copied = static_cast<std::int32_t>(new_capacity) < capacity ? static_cast<std::int32_t>(new_capacity) : capacity;
            for (std::int32_t i = 0; i < copied; ++i) {
                if constexpr (std::is_same_v<T,game_stl::WString>) {
                    if (&replacement[i] != &array.Data[i]) leaf::Assign_Wide_Text_TC(&replacement[i], array.Data[i].c_str(), array.Data[i].Size);
                } else replacement[i] = array.Data[i];
            }
            Free_Command_Array_XG(array);
        }
    }
    const bool existed = array.Data != nullptr;
    array.Data = replacement;
    array.Capacity = (array.Capacity & 0x80000000u) | (new_capacity & 0x7fffffffu);
    if (!existed) array.Count = 0;
    else if (array.Count > static_cast<std::int32_t>(new_capacity)) array.Count = static_cast<std::int32_t>(new_capacity);
}
template<class T> void Append_Command_Value_XG(Command_Array_XG<T>& array, T value) {
    Grow_Command_Array_XG(array);
    array.Data[array.Count++] = value;
}
void Append_Command_String_XG(Command_Array_XG<game_stl::WString>& array, const game_stl::WString& text) {
    Grow_Command_Array_XG(array);
    auto* destination = &array.Data[array.Count++];
    if (destination != &text) leaf::Assign_Wide_Text_TC(destination, text.c_str(), text.Size);
}
void Clear_Command_Text_XG(Players_Command_XG* command) {
    leaf::Resize_References_SU(&command->Text, 0);
    if (command->Extra != nullptr) {
        auto* object = command->Extra;
        // signature from call site 0x14001fd1d: rcx object, edx deleting flag 1, slot 0.
        using Delete_Fn_XG = void*(*)(void*,std::uint32_t);
        (*reinterpret_cast<Delete_Fn_XG* const*>(object))[0](object, 1);
        command->Extra = nullptr;
    }
}
void Reference_Draw_Text_XG(void* text, bool retain) {
    if (!text) return;
    auto* reference = static_cast<Draw_Text_Reference_XG*>(text);
    // signature from call sites 0x1400211e2 / 0x140021245: rcx member +0x40;
    // DrawTextClass reference-count interface slots 0 (retain) and 1 (release).
    reinterpret_cast<void(*)(void*)>(reference->Vtable[retain ? 0 : 1])(&reference->Vtable);
}
void Append_Command_Text_XG(Players_Command_XG* command, void* text) {
    if (command->Text.Last == command->Text.End) leaf::Insert_DrawText_Reference_SI(&command->Text, command->Text.Last, &text);
    else {
        *command->Text.Last = text;
        Reference_Draw_Text_XG(text, true);
        ++command->Text.Last;
    }
    Reference_Draw_Text_XG(text, false);
}
void* Construct_Command_Text_XG(void* storage, const void* text, float x, float y, float* color) {
    auto* result = leaf::Construct_Positioned_Draw_Text_TZ(storage, text, x, y, color, engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status), 0, 1);
    Reference_Draw_Text_XG(result, true);
    return result;
}
void Add_Player_Column_XG(Players_Command_XG* command, std::int32_t player, const game_stl::WString& text, float x, float y) {
    void* storage = game_stl::Game_New(200);
    void* result = nullptr;
    if (storage) {
        void* color = leaf::Lookup_Owner_Table_Element_SE(Command_Player_At_XG(player));
        float copied_color[4]; leaf::Copy_Float4(copied_color, static_cast<const float*>(color));
        result = Construct_Command_Text_XG(storage, &text, x, y, copied_color);
    }
    Append_Command_Text_XG(command, result);
}
void Add_Command_Header_XG(Players_Command_XG* command, std::uintptr_t key, float x, float y) {
    void* storage = game_stl::Game_New(200);
    void* result = nullptr;
    if (storage) {
        float color[4];
        leaf::Copy_Float4(color, static_cast<const float*>(engine::graphics::Palette_Color(1)));
        void* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(key));
        result = Construct_Command_Text_XG(storage, text, x, y, color);
    }
    Append_Command_Text_XG(command, result);
}
void Add_Command_Number_XG(Players_Command_XG* command, const wchar_t* text, void* color, float x, float y) {
    void* storage = game_stl::Game_New(200);
    void* result = nullptr;
    if (storage) {
        game_stl::WString label;
        std::memset(label.Buffer, 0, 8); label.Size = 0; label.Capacity = 7;
        leaf::Assign_Wide_Text_TC(&label, text, std::wcslen(text));
        float copied[4]; leaf::Copy_Float4(copied, static_cast<const float*>(color));
        result = leaf::Construct_Positioned_Draw_Text_TZ(storage, &label, x, y, copied, engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status), 0, 1);
        if (label.Capacity >= 8) game_stl::Deallocate_Bytes(label.Pointer, label.Capacity * 2 + 2);
    }
    Reference_Draw_Text_XG(result, true);
    Append_Command_Text_XG(command, result);
}
float Float_Global_XG(std::uintptr_t va) { return *reimpl::at<float>(va); }
} // namespace

namespace leaf {
void Refresh_Players_Command_XG(void* object) {
    auto* command = static_cast<Players_Command_XG*>(object);
    if (command->Mode == 0 || *engine::modes::Manager_Field<void*,0x38>() == nullptr || *engine::modes::Manager_Field<std::uint8_t,0x1e4>() != 0 ||
        !Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) || engine::ui::Dialog_Activity().Battle_Load != 0 || *engine::simulation::Synchronizer_Field<std::int32_t,0x0>() < 5) {
        Clear_Command_Text_XG(command); return;
    }
    const auto now = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    if (now - *reimpl::at<std::uint32_t>(0x140a60da4) <= 1000) return;
    *reimpl::at<std::uint32_t>(0x140a60da4) = now;
    Clear_Command_Text_XG(command);
    Command_Array_XG<game_stl::WString> names{Allocate_WString_Array_XG(9),0,9};
    Command_Array_XG<game_stl::WString> types{Allocate_WString_Array_XG(9),0,9};
    Command_Array_XG<float> widths{static_cast<float*>(Heap_Allocate_XG(36)),0,0x80000009u};
    Command_Array_XG<std::int32_t> indices{static_cast<std::int32_t*>(Heap_Allocate_XG(36)),0,0x80000009u};
    Command_Array_XG<std::int32_t> teams{static_cast<std::int32_t*>(Heap_Allocate_XG(36)),0,0x80000009u};
    float maximum = 0;
    for (std::int32_t i = 0; i < Command_Player_Count_XG(); ++i) {
        auto* player = Command_Player_At_XG(i);
        if ((player->Human != 0 && player->Active != 0) || (Player_Has_Peer_XG(player) == true && player->Human == 0)) {
            (void)engine::steam::Get_Lobby();
            auto* display = static_cast<game_stl::WString*>(Get_Account_Display_Name_TZ(static_cast<void*>(engine::steam::Get_Lobby()), *engine::modes::Manager_Field<std::int32_t,0x18>(), &player->Name));
            game_stl::WString name;
            Copy_Construct_WString(&name, display);
            const float width = leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&name), engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status), 1);
            Append_Command_Value_XG(widths, width);
            Append_Command_String_XG(names, name);
            Append_Command_Value_XG(indices, i);
            Append_Command_Value_XG(teams, player->Team);
            game_stl::WString type;
            Copy_Construct_WString(&type, &player->Type->Name);
            const float type_width = leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&type), engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status), 1);
            if (maximum <= type_width) maximum = type_width;
            Append_Command_String_XG(types, type);
            game_stl::Tidy(&type);
            if (name.Capacity >= 8) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity * 2 + 2);
        }
    }
    float name_edge = Float_Global_XG(0x1409cf060) - maximum;
    if (command->Mode == 2) name_edge += Float_Global_XG(0x1409cf070);
    const float name_x = name_edge - Float_Global_XG(0x1409cf064);
    float type_x = Float_Global_XG(0x1409cf064) + Float_Global_XG(0x1409cf060);
    if (command->Mode == 2) type_x += Float_Global_XG(0x1409cf070);
    const float ping_x = type_x + Float_Global_XG(0x1409cf068);
    const float fps_x = ping_x + Float_Global_XG(0x1409cf06c);
    game_stl::WString name_swap; std::memset(name_swap.Buffer,0,8); name_swap.Size=0; name_swap.Capacity=7;
    game_stl::WString type_swap; std::memset(type_swap.Buffer,0,8); type_swap.Size=0; type_swap.Capacity=7;
    bool changed;
    do {
        changed = false;
        for (std::int32_t i = 1; i < names.Count; ++i) if (teams.Data[i] < teams.Data[i-1]) {
            Assign_Wide_Text_TC(&name_swap, names.Data[i-1].c_str(), names.Data[i-1].Size);
            Assign_Wide_Text_TC(&names.Data[i-1], names.Data[i].c_str(), names.Data[i].Size);
            Assign_Wide_Text_TC(&names.Data[i], name_swap.c_str(), name_swap.Size);
            Assign_Wide_Text_TC(&type_swap, types.Data[i-1].c_str(), types.Data[i-1].Size);
            Assign_Wide_Text_TC(&types.Data[i-1], types.Data[i].c_str(), types.Data[i].Size);
            Assign_Wide_Text_TC(&types.Data[i], type_swap.c_str(), type_swap.Size);
            std::swap(widths.Data[i-1], widths.Data[i]); std::swap(indices.Data[i-1], indices.Data[i]); std::swap(teams.Data[i-1], teams.Data[i]);
            changed = true;
        }
    } while (changed);
    struct Unique_Teams_XG { void* Vtable; std::int32_t* Data; std::int32_t Count; std::uint32_t Capacity; } unique;
    static_assert(offsetof(Unique_Teams_XG, Data) == 8); static_assert(offsetof(Unique_Teams_XG, Count) == 0x10); static_assert(offsetof(Unique_Teams_XG, Capacity) == 0x14);
    reimpl::original<void*(*)(void*,std::uint8_t,std::int32_t)>(0x14001e520)(&unique,1,9);
    for (std::int32_t i=0;i<names.Count;++i) if (teams.Data[i] != -1) {
        bool present=false;
        if (unique.Count != 0 && unique.Data) for (std::int32_t j=0;j<unique.Count;++j) if(unique.Data[j]==teams.Data[i]) {present=true;break;}
        if (!present) {
            const auto capacity=static_cast<std::int32_t>(unique.Capacity&0x7fffffffu);
            if(capacity<=unique.Count) foundation::set_dword_vector_capacity(&unique,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
            unique.Data[unique.Count++]=teams.Data[i];
        }
    }
    const float line = Field_Over_Probe_Ratio(engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status),0,1) * (0x1.b33334p-1f);
    float y = Float_Global_XG(0x1409cf074) - static_cast<float>(names.Count) * line;
    if (unique.Count>1) y -= static_cast<float>(unique.Count-1) * (line * Float_Global_XG(0x1409cf078));
    for (std::int32_t i=0;i<names.Count;++i) {
        Add_Player_Column_XG(command,indices.Data[i],names.Data[i],name_x-widths.Data[i],y);
        Add_Player_Column_XG(command,indices.Data[i],types.Data[i],type_x,y);
        y += line;
        if(i!=names.Count-1 && teams.Data[i+1]!=teams.Data[i]) y += line * Float_Global_XG(0x1409cf078);
    }
    y = Float_Global_XG(0x1409cf074) - static_cast<float>(names.Count+1) * line;
    if(unique.Count>1) y -= static_cast<float>(unique.Count-1) * (line * Float_Global_XG(0x1409cf078));
    Add_Command_Header_XG(command,0x1407ff9d8,type_x,y);
    if(command->Mode==1) { Add_Command_Header_XG(command,0x1407ff9e8,ping_x,y); Add_Command_Header_XG(command,0x1407ffa08,fps_x,y); }
    y = Float_Global_XG(0x1409cf074) - static_cast<float>(names.Count) * line;
    if(unique.Count>1) y -= static_cast<float>(unique.Count-1) * (line * Float_Global_XG(0x1409cf078));
    for(std::int32_t i=0;i<names.Count;++i) {
        auto* player=Command_Player_At_XG(indices.Data[i]);
        if(player) {
            wchar_t buffer[128];
            void* current=Current_Pointer(::players::Primary_Field<void>());
            if(Flag_Table_Is_Clear_For_Entry(player,current)) Format_Wide_Counted_IY(buffer,128,L"%d",static_cast<std::int32_t>(player->Ping));
            else Format_Wide_Counted_IY(buffer,128,L"--");
            void* color=Lookup_Owner_Table_Element_SE(player);
            Add_Command_Number_XG(command,buffer,color,type_x,y);
            if(command->Mode==1) {
                if(Player_Has_Peer_XG(player) && player->Human==0) Format_Wide_Counted_IY(buffer,128,L"--");
                else Format_Wide_Counted_IY(buffer,128,L"%d",(*engine::simulation::Synchronizer_Field<std::uint32_t*,0xc78>())[indices.Data[i]*2]);
                Add_Command_Number_XG(command,buffer,color,ping_x,y);
                if(Player_Has_Peer_XG(player) && player->Human==0) Format_Wide_Counted_IY(buffer,128,L"--");
                else {
                    const auto fps=engine::simulation::Player_FPS(engine::simulation::Synchronizer_Field<void,0x0>(),indices.Data[i]);
                    Format_Wide_Counted_IY(buffer,128,L"%d",fps);
                }
                Add_Command_Number_XG(command,buffer,color,fps_x,y);
            }
        }
        y += line;
        if(i!=names.Count-1 && teams.Data[i+1]!=teams.Data[i]) y += line * Float_Global_XG(0x1409cf078);
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(command->Text.Last-command->Text.First);++i)
        engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),command->Text.First[i]);
    if(unique.Data) { if(unique.Capacity&0x80000000u) Heap_Free_XG(unique.Data); else game_stl::Game_Delete(unique.Data,0); }
    if(type_swap.Capacity>=8) game_stl::Deallocate_Bytes(type_swap.Pointer,type_swap.Capacity*2+2);
    if(name_swap.Capacity>=8) game_stl::Deallocate_Bytes(name_swap.Pointer,name_swap.Capacity*2+2);
    Free_Command_Array_XG(teams); Free_Command_Array_XG(indices); Free_Command_Array_XG(widths); Free_Command_Array_XG(types); Free_Command_Array_XG(names);
}
REIMPL_REPLACE(0x14001fc40, leaf::Refresh_Players_Command_XG);
} // namespace leaf
