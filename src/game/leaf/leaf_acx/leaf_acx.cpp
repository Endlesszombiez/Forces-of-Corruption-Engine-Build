#include "game/application/background_pointer.hpp"
#include "game/ui/object_diagnostics.hpp"
#include "game/foundation/wide_copy.hpp"
#include "game/ui/tooltip_query.hpp"
#include "game/leaf/leaf_fg/leaf_api_fg.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/corruption_choices.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include <algorithm>
#include <cwchar>
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/ui/tooltip.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/render/startup_window.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/input/mouse_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_acx/leaf_api_acx.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_xe/leaf_api_xe.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include <Windows.h>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace {
// Original class names unknown. Layouts follow 1402e0c20's accesses.
struct Control_ACX {
    void** Vtable;
    std::uint8_t Pad08[0x20];
    Control_ACX* Parent;
    std::uint8_t Pad30[0x78];
    std::int32_t Id;
    std::uint8_t PadAC[0x10];
    std::uint32_t Style;
    std::uint8_t Flags;
};
static_assert(offsetof(Control_ACX, Vtable) == 0);
static_assert(offsetof(Control_ACX, Parent) == 0x28);
static_assert(offsetof(Control_ACX, Id) == 0xa8);
static_assert(offsetof(Control_ACX, Flags) == 0xc0);
static_assert(offsetof(Control_ACX, Style) == 0xbc);
struct Type_ACX {
    std::uint8_t Pad00[0x140];
    game_stl::WString DisplayName;
    std::uint8_t Pad160[0x16c0];
    game_stl::String Icon;
    std::uint8_t Pad1840[0xf8];
    std::uint8_t GoodAgainst[0x18];
    std::uint8_t BadAgainst[0x18];
};
static_assert(offsetof(Type_ACX, DisplayName) == 0x140);
static_assert(offsetof(Type_ACX, Icon) == 0x1820);
static_assert(offsetof(Type_ACX, GoodAgainst) == 0x1938);
static_assert(offsetof(Type_ACX, BadAgainst) == 0x1950);
struct Selected_ACX {
    std::uint8_t Pad00[0x58];
    std::int32_t PlayerId;
    std::uint8_t Pad5C[0x5c];
    void* Type;
    std::uint8_t PadC0[0x1d8];
    void* Description;
};
static_assert(offsetof(Selected_ACX, PlayerId) == 0x58);
static_assert(offsetof(Selected_ACX, Type) == 0xb8);
static_assert(offsetof(Selected_ACX, Description) == 0x298);
struct FleetRow_ACX {
    Selected_ACX* Object;
    void* Fleets[48];
};
static_assert(offsetof(FleetRow_ACX, Object) == 0);
static_assert(offsetof(FleetRow_ACX, Fleets) == 8);
static_assert(sizeof(FleetRow_ACX) == 0x188);
struct Interface_ACX {
    std::uint8_t Pad00[8];
    DynamicVectorClass<void*> HelpRows;
    std::uint8_t HelpVisible;
    std::uint8_t Pad21[0x53f];
    DynamicVectorClass<void*> DetailRows;
    std::uint8_t Pad578[0x20];
    std::int32_t Delay;
    std::uint8_t Pad59C[5];
    std::uint8_t DetailVisible;
    std::uint8_t DetailLocked;
    std::uint8_t Pad5A3[0xd];
    float AmountColumn;
    std::uint8_t Pad5B4[0x1c];
    std::uint8_t DetailDirty;
    std::uint8_t Pad5D1[0x80f];
    FleetRow_ACX* FleetRows;
    std::int32_t FleetCount;
    std::uint8_t PadDEC[0x1254];
    std::uint8_t ToggleState;
    std::uint8_t ToggleEnabled;
    std::uint8_t ShowBuildTypes;
    std::uint8_t Pad2043[0x71];
    std::int32_t ViewKind;
    std::uint8_t Pad20B8[0x64];
    std::int32_t Mode;
    std::uint8_t Pad2120[0x18];
    Control_ACX* HelpControl;
    std::uint8_t Pad2140[4];
    std::int32_t HelpLock;
    std::uint8_t Pad2148[8];
    Selected_ACX* Selected;
    std::uint8_t Pad2158[8];
    Control_ACX* IgnoreControl;
    std::uint8_t Pad2168[0x538];
    std::int32_t DisabledCount;
    std::uint8_t ModeEnabled;
    std::uint8_t Pad26A5[0x43];
    game_stl::WString CustomHelp;
    game_stl::String FirstFaction;
    game_stl::String SecondFaction;
    std::uint8_t Pad2748[0x3e8];
    engine::ui::Corruption_Choice* CorruptionRows;
    std::int32_t CorruptionCount;
};
#define ACX_FIELD(field, offset) static_assert(offsetof(Interface_ACX, field) == offset)
ACX_FIELD(HelpRows, 8); ACX_FIELD(DetailRows, 0x560); ACX_FIELD(Delay, 0x598);
ACX_FIELD(HelpVisible, 0x20);
ACX_FIELD(DetailVisible, 0x5a1); ACX_FIELD(DetailLocked, 0x5a2);
ACX_FIELD(AmountColumn, 0x5b0); ACX_FIELD(DetailDirty, 0x5d0);
ACX_FIELD(FleetRows, 0xde0); ACX_FIELD(FleetCount, 0xde8);
ACX_FIELD(ToggleState, 0x2040); ACX_FIELD(ToggleEnabled, 0x2041);
ACX_FIELD(ShowBuildTypes, 0x2042); ACX_FIELD(ViewKind, 0x20b4);
ACX_FIELD(Mode, 0x211c); ACX_FIELD(HelpControl, 0x2138);
ACX_FIELD(HelpLock, 0x2144); ACX_FIELD(Selected, 0x2150);
ACX_FIELD(IgnoreControl, 0x2160); ACX_FIELD(DisabledCount, 0x26a0);
ACX_FIELD(ModeEnabled, 0x26a4); ACX_FIELD(CustomHelp, 0x26e8);
ACX_FIELD(FirstFaction, 0x2708); ACX_FIELD(SecondFaction, 0x2728);
ACX_FIELD(CorruptionRows, 0x2b30); ACX_FIELD(CorruptionCount, 0x2b38);
#undef ACX_FIELD
struct Player_ACX {
    std::uint8_t Pad00[0x4c];
    std::int32_t Id;
    std::uint8_t Pad50[0x18];
    void* Faction;
    float Credits;
    std::uint8_t Pad74[0x32c];
    void* CostModifiers;
};
static_assert(offsetof(Player_ACX, Faction) == 0x68);
static_assert(offsetof(Player_ACX, Credits) == 0x70);
static_assert(offsetof(Player_ACX, Id) == 0x4c);
static_assert(offsetof(Player_ACX, CostModifiers) == 0x3a0);
struct Faction_ACX { std::uint8_t Pad00[0x10b]; std::uint8_t Corrupt; };
static_assert(offsetof(Faction_ACX, Corrupt) == 0x10b);
struct Pair_ACX { void* First; void* Second; };
static_assert(offsetof(Pair_ACX, Second) == 8);
struct IncomeNode_ACX {
    IncomeNode_ACX* Next;
    IncomeNode_ACX* Previous;
    std::uint32_t Key;
    float Amount;
};
static_assert(offsetof(IncomeNode_ACX, Next) == 0);
static_assert(offsetof(IncomeNode_ACX, Previous) == 8);
static_assert(offsetof(IncomeNode_ACX, Key) == 0x10);
static_assert(offsetof(IncomeNode_ACX, Amount) == 0x14);
static_assert(sizeof(IncomeNode_ACX) == 0x18);
struct IncomeMap_ACX {
    std::uint8_t Tag;
    std::uint8_t Pad01[3];
    float MaxLoad;
    IncomeNode_ACX* Head;
    std::uint64_t Size;
    game_stl::Vector<IncomeNode_ACX*> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
static_assert(offsetof(IncomeMap_ACX, Tag) == 0);
static_assert(offsetof(IncomeMap_ACX, MaxLoad) == 4);
static_assert(offsetof(IncomeMap_ACX, Head) == 8);
static_assert(offsetof(IncomeMap_ACX, Size) == 0x10);
static_assert(offsetof(IncomeMap_ACX, Buckets) == 0x18);
static_assert(offsetof(IncomeMap_ACX, Mask) == 0x30);
static_assert(offsetof(IncomeMap_ACX, BucketCount) == 0x38);
static_assert(sizeof(IncomeMap_ACX) == 0x40);

std::uint64_t Root_Slot_ACX(void* control, std::int32_t index) {
    return leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control), index);
}
bool Hidden_ACX(void* control) { return leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(control)); }
void* Widget_ACX(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
const char* Text_Key_ACX(void* control, std::uint32_t index) {
    return ::statics::String_Element_Or_Null<0x228>(static_cast<const std::uint8_t*>(control), index);
}
Player_ACX* Current_Player_ACX() { return static_cast<Player_ACX*>(leaf::Current_Pointer(::players::Primary_Field<void>())); }
void* Localized_ACX(const char* key) { return leaf::Find_Localized_Text_UP(localization::Master_As<void>(), key); }
void* Localized_Name_ACX(const void* key) { return leaf::Find_Localized_Name_UQ(localization::Master_As<void>(), key, 1); }
void Assign_WString_ACX(game_stl::WString& text, void* source) {
    if (&text != source) {
        const auto* value = static_cast<game_stl::WString*>(source);
        leaf::Assign_Wide_Text_TC(&text, value->c_str(), value->Size);
    }
}
void Free_WString_ACX(game_stl::WString& text) {
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
void Wrapped_ACX(Interface_ACX* self, std::int32_t id, game_stl::WString& text,
                 void* rows, const float* color = nullptr, std::uint8_t trailing = 1,
                 std::int32_t x = 0, std::uint8_t adjust = 0, std::uint32_t width = 0) {
    leaf::Create_Wrapped_Text_YY(self, Widget_ACX(id), &text, rows, color, trailing, x, 0, adjust, width);
}
void Detail_ACX(Interface_ACX* self, const char* icon, game_stl::WString& title,
                std::int32_t amount = 0, std::int32_t credits = 0) {
    // The RIP constant at 1407ffaf8 is 1.0f in both scale positions.
    leaf::Populate_Detail_Panel_ZD(self, amount, icon, &title, nullptr, credits, nullptr, nullptr, 1.0f, 1.0f, 0, nullptr);
}
void Finish_Detail_ACX(Interface_ACX* self) {
    self->DetailVisible = 1;
    self->DetailDirty = 0;
    leaf::Layout_Panel_Rows_YW(self, 0);
}
void Hide_Detail_ACX(Interface_ACX* self) { leaf::Change_UI_Selection_CO(self, nullptr); }
template <std::size_t CountOffset, std::size_t ArrayOffset>
void* Corruption_Text_ACX(std::int32_t kind) {
    return statics::Element_Or_Null<CountOffset, ArrayOffset, 32>(engine::config::Game_Constants_Field<void,0x0>(), kind);
}
float* Widget_Size_ACX(void* widget) {
    return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
}
float* Widget_Position_ACX(void* widget) {
    return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(widget));
}
void Append_Row_ACX(DynamicVectorClass<void*>& rows, void* row) {
    if (rows.ActiveCount >= rows.VectorMax) {
        const auto capacity = rows.VectorMax;
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        leaf::Resize_Pointer_Vector_BV(&rows, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    rows.Vector[rows.ActiveCount] = row;
    ++rows.ActiveCount;
}
void Set_Texture_ACX(void* object, const char* texture) {
    // Signature from call site 1402e1324 (also 1402e140f/1583):
    // RCX receiver, RDX texture, R8D zero; R9 is the vtable scratch.
    auto* control = static_cast<Control_ACX*>(object);
    reinterpret_cast<void (*)(void*, const char*, std::uint32_t)>(control->Vtable[20])(object, texture, 0);
}
void Set_Opacity_ACX(void* object) {
    // Signature from call site 1402e133c (also 1402e141f/1593):
    // RCX receiver, XMM1=1.0f; RDX is the vtable scratch (rule 6).
    auto* control = static_cast<Control_ACX*>(object);
    reinterpret_cast<void (*)(void*, float)>(control->Vtable[8])(object, 1.0f);
}
void Position_Row_ACX(void* row, std::int32_t x) {
    leaf::Set_Pointer_Slot_RX(row, reinterpret_cast<void*>(static_cast<std::intptr_t>(x)), 1);
    leaf::Set_Pointer_Slot_RX(row, nullptr, 3);
}
void Build_Economy_ACX(Interface_ACX* self, Control_ACX* control) {
    game_stl::WString text;
    leaf::Copy_Construct_WString(&text, Localized_ACX(Text_Key_ACX(control, 0)));
    auto* faction = static_cast<Faction_ACX*>(Current_Player_ACX()->Faction);
    auto* first = leaf::Find_Named_Element_Entry((&engine::factions::Primary()), &self->FirstFaction);
    std::uint32_t index = 0;
    if (faction != first) {
        auto* second = leaf::Find_Named_Element_Entry((&engine::factions::Primary()), &self->SecondFaction);
        index = faction != second ? 2 : 1;
    }
    const auto* texture = statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(Widget_ACX(0x1f2)), index);
    void* reference = Widget_ACX(0x1e5);
    const float half_width = *Widget_Size_ACX(reference) / 2.0f; // 1408007d4 = 2.0f
    const auto half = _mm_cvttss_si32(_mm_set_ss(half_width));
    void* row = leaf::Clone_Component_YP(Widget_ACX(0x1ea), 0, nullptr, nullptr);
    Set_Texture_ACX(row, "e_topbar2.tga");
    Set_Opacity_ACX(row);
    const auto origin = _mm_cvttss_si32(_mm_set_ss(*Widget_Position_ACX(Widget_ACX(0x1e5))));
    Position_Row_ACX(row, half - origin);
    Append_Row_ACX(self->DetailRows, row);
    std::int32_t x;
    if (texture) {
        x = *engine::config::Game_Constants_Field<std::int32_t,0x13a8>() - *engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        row = leaf::Clone_Component_YP(Widget_ACX(0x1ea), 0, nullptr, nullptr);
        Set_Texture_ACX(row, texture);
        Set_Opacity_ACX(row);
        const auto origin2 = _mm_cvttss_si32(_mm_set_ss(*Widget_Position_ACX(Widget_ACX(0x1e5))));
        Position_Row_ACX(row, x - origin2);
        Append_Row_ACX(self->DetailRows, row);
        leaf::Set_Pointer_Slot_RX(row, reinterpret_cast<void*>(static_cast<std::intptr_t>(*engine::config::Game_Constants_Field<std::int32_t,0x13ac>())), 2);
        leaf::Set_Pointer_Slot_RX(row, reinterpret_cast<void*>(std::uintptr_t{1}), 3);
        x = *engine::config::Game_Constants_Field<std::int32_t,0x13a0>() - *engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    } else {
        x = *engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    }
    const auto width = _mm_cvttss_si32(_mm_set_ss(*Widget_Size_ACX(Widget_ACX(0x1e6)))) + 8;
    Wrapped_ACX(self, 0x1e6, text, &self->DetailRows, nullptr, 1, x, 1, static_cast<std::uint32_t>(width));
    if (texture) {
        Widget_Size_ACX(reference);
        Widget_Position_ACX(reference);
        row = leaf::Clone_Component_YP(Widget_ACX(0x1ea), 0, reinterpret_cast<void*>(std::uintptr_t{1}), nullptr);
        Set_Texture_ACX(row, "e_line.tga");
        Set_Opacity_ACX(row);
        const auto origin3 = _mm_cvttss_si32(_mm_set_ss(*Widget_Position_ACX(Widget_ACX(0x1e5))));
        Position_Row_ACX(row, half - origin3);
        Append_Row_ACX(self->DetailRows, row);
    }
    IncomeMap_ACX map;
    map.Size = 0;
    map.Tag = 0;
    map.Head = static_cast<IncomeNode_ACX*>(game_stl::Game_New(0x18));
    map.Head->Next = map.Head;
    map.Head->Previous = map.Head;
    map.Mask = 7;
    map.BucketCount = 8;
    map.MaxLoad = 1.0f;
    map.Buckets.First = static_cast<IncomeNode_ACX**>(game_stl::Game_New(0x80));
    map.Buckets.Last = map.Buckets.End = map.Buckets.First + 16;
    for (auto** p = map.Buckets.First; p != map.Buckets.Last; ++p) *p = map.Head;
    auto* player = Current_Player_ACX();
    float piracy = 0.0f;
    if (player) {
        void* planet = leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
        if (planet) piracy = leaf::Accumulate_Smuggling_Income_UO(planet, player, &map);
    }
    const auto piracy_key = leaf::crc32_bytes_Entry("TEXT_INCOME_PIRACY", 0x12, 0);
    float total = 0.0f;
    wchar_t buffer[536]; // rbp-20 through the saved-XMM area; formatter limit is 0x200.
    auto amount_text = [&](float amount) {
        const auto rounded = leaf::Round_Float_To_Int(amount);
        leaf::Format_Wide_Counted_IY(buffer, 0x200, L"%+d", rounded);
        std::uint64_t count = 0;
        while (buffer[count]) ++count;
        leaf::Assign_Wide_Text_TC(&text, buffer, count);
    };
    for (auto* node = map.Head->Next; node != map.Head; node = node->Next) {
        if (node->Key == piracy_key) continue;
        Assign_WString_ACX(text, leaf::Find_Localized_Text_UF(localization::Master_As<void>(), node->Key));
        Wrapped_ACX(self, 0x1e7, text, &self->DetailRows, nullptr, 0);
        amount_text(node->Amount);
        const auto column = _mm_cvttss_si32(_mm_set_ss(self->AmountColumn));
        Wrapped_ACX(self, 0x1e8, text, &self->DetailRows, nullptr, 1, column);
        total += node->Amount;
    }
    if (faction->Corrupt) {
        float color[4];
        leaf::Copy_Float4(color, static_cast<const float*>(leaf::Select_Field_By_Current(faction, 0)));
        Assign_WString_ACX(text, Localized_ACX("TEXT_ENCYCLOPEDIA_PLANET_CORRUPTION_INCOME"));
        Wrapped_ACX(self, 0x1e7, text, &self->DetailRows, color, 0);
        amount_text(piracy);
        const auto column = _mm_cvttss_si32(_mm_set_ss(self->AmountColumn));
        Wrapped_ACX(self, 0x1e8, text, &self->DetailRows, color, 1, column);
        total += piracy;
        const std::uint32_t value = (piracy_key ^ 0xdeadbeefU) & 0x7fffffff;
        const std::int32_t hash = static_cast<std::int32_t>((value % 0x1f31d) * 0x41a7 - (value / 0x1f31d) * 0xb14);
        const auto adjusted = hash < 0 ? static_cast<std::uint32_t>(hash) + 0x7fffffffU : static_cast<std::uint32_t>(hash);
        const auto bucket = (static_cast<std::uint64_t>(adjusted) & map.Mask) * 2;
        auto* node = map.Buckets.First[bucket + 1];
        if (node != map.Head) {
            while (piracy_key < node->Key) {
                if (node == map.Buckets.First[bucket]) { node = map.Head; break; }
                node = node->Previous;
            }
            if (node != map.Head && piracy_key <= node->Key) {
                const float amount = node->Amount; // XMM7 is captured before localization.
                if (amount > 0.0f) {
                    Assign_WString_ACX(text, leaf::Find_Localized_Text_UF(localization::Master_As<void>(), node->Key));
                    leaf::Append_WString_ST(&text, L":", 1);
                    Wrapped_ACX(self, 0x1e7, text, &self->DetailRows, color, 0);
                    amount_text(amount);
                    const auto column2 = _mm_cvttss_si32(_mm_set_ss(self->AmountColumn));
                    Wrapped_ACX(self, 0x1e8, text, &self->DetailRows, color, 1, column2);
                    total += amount;
                }
            }
        }

    }
    leaf::Format_Wide_Counted_IY(buffer, 0x200, L" ");
    std::uint64_t count = 0;
    while (buffer[count]) ++count;
    leaf::Assign_Wide_Text_TC(&text, buffer, count);
    Wrapped_ACX(self, 0x1e7, text, &self->DetailRows);
    Assign_WString_ACX(text, Localized_ACX("TEXT_ECONOMY_TOTAL_INCOME"));
    Wrapped_ACX(self, 0x1e7, text, &self->DetailRows, nullptr, 0);
    amount_text(total);
    const auto column = _mm_cvttss_si32(_mm_set_ss(self->AmountColumn));
    Wrapped_ACX(self, 0x1e8, text, &self->DetailRows, nullptr, 1, column);
    statics::Destroy_Hash_Map_Trivial<0x18>(reinterpret_cast<std::uint8_t*>(&map));
    Free_WString_ACX(text);
}
} // namespace

namespace leaf {
// The planet badge is informational. Use the same choices and requirement
// queries as the dialog, without opening it or dispatching a mission.
void Build_Corruption_Tooltip_ACX(void* object, GameObjectClass* planet) {
    auto* self = static_cast<Interface_ACX*>(object);
    auto* player = Current_Player_ACX();
    if (!player || !planet) return;
    engine::ui::Planet_Corruption_Choices choices(planet);
    constexpr float unavailable[] = {1.0f, 0.35f, 0.35f, 1.0f};
    constexpr float available[] = {0.55f, 1.0f, 0.55f, 1.0f};
    auto name = [](int kind) -> const game_stl::WString* {
        auto* key = Corruption_Text_ACX<0x11fa8, 0x11fa0>(kind);
        return key ? static_cast<const game_stl::WString*>(Localized_Name_ACX(key)) : nullptr;
    };
    auto line = [&](const game_stl::WString* label, const wchar_t* suffix, const float* color) {
        if (!label || !label->Size) return;
        game_stl::WString text;
        Copy_Construct_WString(&text, label);
        Append_WString_ST(&text, suffix, std::wcslen(suffix));
        Wrapped_ACX(self, 0x1e7, text, &self->DetailRows, color);
        Free_WString_ACX(text);
    };
    auto requirement = [&](const game_stl::WString* label, int present, int needed) {
        wchar_t count[40];
        Format_Wide_Counted_IY(count, 40, L"  %d/%d", (std::min)(present, needed), needed);
        line(label, count, present >= needed ? available : unavailable);
    };
    for (int i = 0; i < choices.Count(); ++i) {
        auto& choice = choices[i];
        if (choice.Kind < 0 || choice.Kind >= 8) continue;
        wchar_t price[32];
        Format_Wide_Counted_IY(price, 32, L"  $ %d", Round_Float_To_Int(choice.Cost));
        line(name(choice.Kind), price, player->Credits >= choice.Cost ? nullptr : unavailable);
        if (choice.Mission >= 0 && choice.RequiredMissions > 0)
            requirement(name(choice.Mission), Get_Dword_Entry_Or_Zero(player, choice.Mission), choice.RequiredMissions);
        if (auto* unit = static_cast<Type_ACX*>(Select_Type_With_Objects_CD(&choice))) {
            int present = 0;
            Check_Required_Object_Count_OO(&choice, player, &present);
            requirement(&unit->DisplayName, present, choice.RequiredUnits);
        }
        if (choice.Planets.Count() > 0) {
            // Any one of these planets satisfies the group prerequisite.
            const bool owned = Collect_Group_Player_Objects_CM(&choice, player, nullptr);
            game_stl::WString planets{};
            planets.Capacity = 7;
            for (int j = 0; j < choice.Planets.Count(); ++j) {
                auto* type = static_cast<Type_ACX*>(choice.Planets[j]);
                if (!type) continue;
                if (planets.Size) Append_WString_ST(&planets, L" / ", 3);
                Append_WString_ST(&planets, type->DisplayName.c_str(), type->DisplayName.Size);
            }
            requirement(&planets, owned ? 1 : 0, 1);
            Free_WString_ACX(planets);
        }
    }
}
REIMPL_REPLACE(0x1402ed780, leaf::Build_Corruption_Tooltip_ACX);

// Rule 15: all exits return only residual RAX. Original name unknown.
void Update_Detail_Tooltip_ACX(void* object, void* component) {
    auto* self = static_cast<Interface_ACX*>(object);
    auto* control = static_cast<Control_ACX*>(component);
    if (!control || (self->Mode == 1 && !self->ModeEnabled) ||
        (static_cast<std::uint32_t>(self->Mode - 2) <= 1 && self->DisabledCount > 0) || Hidden_ACX(control)) {
        if (self->DetailVisible && !self->DetailLocked) Hide_Detail_ACX(self);
        return;
    }
    const auto id = control->Id;
    const auto between = [id](std::int32_t first, std::uint32_t length) {
        return static_cast<std::uint32_t>(id) - static_cast<std::uint32_t>(first) < length;
    };
    auto type_tooltip = [&](void* type, std::uint8_t cost, void* target) {
        if (!type) { Hide_Detail_ACX(self); return; }
        if (Change_UI_Selection_CO(self, type)) {
            Populate_Type_Tooltip_ZX(self, type, cost, target);
            Finish_Detail_ACX(self);
        }
    };
    if ((id >= 10 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f4>() + 9) ||
        (between(0x211, 6) && self->ViewKind == 1) || between(0x50, 10) || between(0x1d5, 10) || between(0x246, 12)) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        if (index < 0) { Hide_Detail_ACX(self); return; }
        void* type = foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(), index);
        if (!type) return;
        type_tooltip(type, 1, nullptr);
        return;
    }
    if ((between(0x5d, 13) && ((0x1ffbU >> (static_cast<std::uint32_t>(id - 0x5d) & 31)) & 1)) || id == 0xf3) {
        if (!self->Selected) { Hide_Detail_ACX(self); return; }
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        if (!target) { Hide_Detail_ACX(self); return; }
        type_tooltip(GameObject_Get_Effective_Type_OV(target), 0, target);
        return;
    }
    if (between(0x6a, 9) || between(0x79, 0x68) || id == 0xf8) {
        if (between(0x79, 0x68) && !self->Selected) { Hide_Detail_ACX(self); return; }
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        if (!target) { Hide_Detail_ACX(self); return; }
        type_tooltip(GameObject_Get_Effective_Type_OV(target), 0, nullptr);
        return;
    }
    if (id >= 0x109 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f0>() + 0x108) {
        const auto slot = Root_Slot_ACX(control, 0);
        if (!self->ShowBuildTypes) { Populate_Object_Tooltip_AAO(self, reinterpret_cast<void*>(slot), 0); return; }
        const auto index = static_cast<std::int32_t>(slot);
        if (index <= 0) { Hide_Detail_ACX(self); return; }
        auto* type = static_cast<Type_ACX*>(foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(), index));
        if (!type) return;
        game_stl::WString title;
        Copy_Construct_WString(&title, &type->DisplayName);
        if (!Change_UI_Selection_CO(self, type)) { Free_WString_ACX(title); return; }
        // Signature from call site 1402e0e5a: RCX receiver and EDX zero,
        // pointer result consumed through +8; slot 78.
        auto* pair = reinterpret_cast<Pair_ACX* (*)(void*, std::uint32_t)>(control->Vtable[78])(control, 0);
        std::int32_t credits = 0;
        if (pair && pair->Second) {
            auto* player = Current_Player_ACX();
            credits = player->CostModifiers ? Round_Float_To_Int(Modified_Object_Cost_QL(player->CostModifiers, type)) : Int32_9F8_Or_9FC_Entry(type);
        }
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        std::int32_t player_id;
        if (!mode) player_id = *engine::modes::Manager_Field<std::int32_t,0x1c>();
        else {
            // Signature from call site 1402e0ebb: RCX only, EAX result;
            // slot 28, no other register survives the preceding call.
            player_id = reinterpret_cast<std::int32_t (*)(void*)>(static_cast<Control_ACX*>(mode)->Vtable[28])(mode);
        }
        game_stl::String icon;
        Copy_String_Construct(&icon, &type->Icon);
        const auto* icon_name = icon.c_str();
        const auto amount = Field_Pair_By_Index(type, player_id);
        Detail_ACX(self, icon_name, title, amount, credits);
        if (icon.Capacity >= 16) game_stl::Deallocate_Bytes(icon.Pointer, icon.Capacity + 1);
        Create_Localized_Type_Labels_ZG(self, type, 0);
        Build_Matchup_Tooltip_ZE(self, type->GoodAgainst, type->BadAgainst);
        Free_WString_ACX(title);
        Finish_Detail_ACX(self);
        return;
    }
    if (between(0x21a, 20) || id == 0x207 || between(0x27e, 11)) {
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        if (!target) { Hide_Detail_ACX(self); return; }
        const bool convert = between(0x27e, 11) && self->Mode != 1;
        type_tooltip(convert ? GameObject_Get_Effective_Type_OV(target) : target, 0, nullptr);
        return;
    }
    if ((static_cast<std::uint32_t>(id - 0x1f3) & 0xffffffefU) == 0) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        if (index < 0 || index >= self->FleetCount) { Hide_Detail_ACX(self); return; }
        Populate_Object_Tooltip_AAO(self, self->FleetRows[index].Object, 0);
        return;
    }
    if (id == 0x232) {
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        if (target) { type_tooltip(target, 0, nullptr); return; }
        if (!Change_UI_Selection_CO(self, control)) return;
        Build_Mission_Description_ZG(self);
    } else if (id == 0x20a || id == 0x2c1) {
        if (!Change_UI_Selection_CO(self, control)) return;
        Selected_ACX* selected = self->Selected;
        if (control->Id != 0x2c1) {
            const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
            selected = self->FleetRows[index].Object;
        }
        Populate_Type_Description_ZD(self, selected->Description);
    } else if (id == 0x1f2) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        const auto category = static_cast<std::int32_t>(Root_Slot_ACX(control, 1));
        if (!Change_UI_Selection_CO(self, self->FleetRows[index].Fleets[category])) return;
        Populate_Fleet_Icons_ZV(self, index, category, control);
        struct Mode_ACX { std::uint8_t Pad00[0xa0]; std::uint8_t Story; };
        static_assert(offsetof(Mode_ACX, Story) == 0xa0);
        Post_Generic_Story_Trigger_UR(&static_cast<Mode_ACX*>(*engine::modes::Manager_Field<void*,0x38>())->Story, "fleet_tooltip");
    } else if (id == 0x202) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        if (index < 0) { Hide_Detail_ACX(self); return; }
        if (!Change_UI_Selection_CO(self, self->FleetRows[index].Object)) return;
        const auto success = Populate_Ground_Detail_ZY(self, index, control);
        struct Mode_ACX { std::uint8_t Pad00[0xa0]; std::uint8_t Story; };
        static_assert(offsetof(Mode_ACX, Story) == 0xa0);
        Post_Generic_Story_Trigger_UR(&static_cast<Mode_ACX*>(*engine::modes::Manager_Field<void*,0x38>())->Story, "land_tooltip");
        if (!static_cast<std::uint8_t>(success)) { Hide_Detail_ACX(self); return; }
    } else if ((id > 0x1a4 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f0>() + 0x1a4) || between(0x278, 2)) {
        if (!Change_UI_Selection_CO(self, control)) return;
        const auto ability = static_cast<std::uint32_t>(Root_Slot_ACX(control, 0));
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 3));
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 2));
        Build_Ability_Tooltip_ZC(self, ability, target, index, 1);
    } else if (id == 0x3d) {
        if (!Change_UI_Selection_CO(self, control)) return;
        Build_Economy_ACX(self, control);
    } else if (id == 4 || id == 0x209 || id == 0x2c0) {
        if (!Change_UI_Selection_CO(self, control)) return;
        const auto success = id == 4 ? Build_Income_Tooltip_ZP(self, self->Selected) : static_cast<std::uint8_t>(Build_Object_Tooltip_ZE(self, control));
        if (!success) { Hide_Detail_ACX(self); return; }
    } else if (between(0xeb, 6)) {
        if (!Change_UI_Selection_CO(self, control)) return;
        game_stl::WString title, body;
        Copy_Construct_WString(&title, Localized_ACX(Text_Key_ACX(control, 0)));
        Copy_Construct_WString(&body, Localized_ACX(Text_Key_ACX(control, 1)));
        const auto* icon = ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(control));
        Detail_ACX(self, icon, title);
        Wrapped_ACX(self, 0x1e7, body, &self->DetailRows);
        Free_WString_ACX(body);
        Free_WString_ACX(title);
    } else if (id == 0x4e || id == 0xea) {
        if (id == 0xea && Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) { Hide_Detail_ACX(self); return; }
        if (!Change_UI_Selection_CO(self, control)) return;
        game_stl::WString text;
        Copy_Construct_WString(&text, Localized_ACX(Text_Key_ACX(control, 0)));
        Detail_ACX(self, nullptr, text);
        const bool first = Game_Strings_Equal_KT_Entry(Current_Player_ACX()->Faction, &self->FirstFaction);
        Assign_WString_ACX(text, Localized_ACX(Text_Key_ACX(control, first ? 1 : 2)));
        Wrapped_ACX(self, 0x1e7, text, &self->DetailRows);
        Free_WString_ACX(text);
    } else if (between(0x2cb, 0x35) || between(0x32f, 10)) {
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        void* type = target ? GameObject_Get_Effective_Type_OV(target) : reinterpret_cast<void*>(Root_Slot_ACX(control, 2));
        type_tooltip(type, 0, target);
        return;
    } else if (between(0x346, 5) || between(0x35b, 10)) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 1));
        if (index != -1) {
            if (!Change_UI_Selection_CO(self, control)) return;
            Build_Entry_Tooltip_ZE(self, static_cast<std::int32_t>(Root_Slot_ACX(control, 1)));
        } else {
            void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
            if (!target) { Finish_Detail_ACX(self); return; }
            type_tooltip(GameObject_Get_Effective_Type_OV(target), 0, target);
            return;
        }
    } else if (between(0x341, 5)) {
        if (!Change_UI_Selection_CO(self, control)) return;
        const auto level = static_cast<std::int32_t>(Root_Slot_ACX(control, 1));
        const auto faction = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        Create_Technology_Display_ZB(self, faction, level);
    } else if (between(0x3a1, 0x18)) {
        if (!Change_UI_Selection_CO(self, control)) return;
        Build_Corruption_Requirement_ZG(self, control);
    } else if (between(0x389, 3)) {
        if (!Change_UI_Selection_CO(self, control)) return;
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        if (index < 0 || index >= self->CorruptionCount) { Hide_Detail_ACX(self); return; }
        auto& entry = self->CorruptionRows[index];
        auto* icon = static_cast<game_stl::String*>(Corruption_Text_ACX<0x11fd8, 0x11fd0>(entry.Kind));
        game_stl::WString text;
        Copy_Construct_WString(&text, Localized_Name_ACX(Corruption_Text_ACX<0x11fa8, 0x11fa0>(entry.Kind)));
        Detail_ACX(self, icon->c_str(), text);
        game_stl::String key;
        Copy_String_Construct(&key, &entry.Text);
        void* name = key.Size ? &key : Corruption_Text_ACX<0x11ff0, 0x11fe8>(entry.Kind);
        if (name) {
            Assign_WString_ACX(text, Localized_Name_ACX(name));
            Wrapped_ACX(self, 0x1e7, text, &self->DetailRows);
        }
        Tidy_String_Member_Entry(&key);
        Free_WString_ACX(text);
    } else if (id == 0x20c) {
        if (!Change_UI_Selection_CO(self, control)) return;
        const auto kind = static_cast<std::int32_t>(Root_Slot_ACX(control, 1));
        game_stl::WString text;
        bool success = false;
        if (kind != -1) {
            auto* icon = static_cast<game_stl::String*>(Corruption_Text_ACX<0x11fd8, 0x11fd0>(kind));
            Copy_Construct_WString(&text, Localized_Name_ACX(Corruption_Text_ACX<0x12020, 0x12018>(kind)));
            Detail_ACX(self, icon->c_str(), text);
            if (void* name = Corruption_Text_ACX<0x12038, 0x12030>(kind)) {
                Assign_WString_ACX(text, Localized_Name_ACX(name));
                Wrapped_ACX(self, 0x1e7, text, &self->DetailRows);
            }
            success = true;
        } else {
            if (!static_cast<Faction_ACX*>(Current_Player_ACX()->Faction)->Corrupt) { Hide_Detail_ACX(self); return; }
            auto* icon = static_cast<game_stl::String*>(Corruption_Text_ACX<0x11fd8, 0x11fd0>(9));
            Copy_Construct_WString(&text, Localized_ACX("TEXT_CORRUPTION_ENCYCLOPEDIA_TITLE"));
            Detail_ACX(self, icon ? icon->c_str() : nullptr, text);
            const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
            if (self->FleetRows && index >= 0 && index < self->FleetCount && self->FleetRows[index].Object) {
                held::Build_Corruption_Tooltip_HELD(self, reinterpret_cast<GameObjectClass*>(self->FleetRows[index].Object));
                success = true;
            }
        }
        Free_WString_ACX(text);
        if (!success) { Hide_Detail_ACX(self); return; }
    } else if (id == 0x386) {
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 0));
        if (!target) { Hide_Detail_ACX(self); return; }
        Populate_Object_Tooltip_AAO(self, target, 0);
        return;
    } else {
        Hide_Detail_ACX(self);
        return;
    }
    Finish_Detail_ACX(self);
}
REIMPL_REPLACE(0x1402e0c20, leaf::Update_Detail_Tooltip_ACX);

// Rule 15: only residual RAX on every exit; original name unknown.
void Update_Control_Help_ACX(void* object, void* component) {
    auto* self = static_cast<Interface_ACX*>(object);
    auto* control = static_cast<Control_ACX*>(component);
    if (self->Mode == 1) {
        if (!self->ModeEnabled) return;
    } else if (static_cast<std::uint32_t>(self->Mode - 2) < 2 && self->DisabledCount > 0) return;
    if (control == self->IgnoreControl) return;
    if (self->Delay <= 0 && control && control->Id != 0x241) Update_Detail_Tooltip_ACX(self, control);
    if (self->HelpLock > 0) return;
    if (control && control->Parent) control = control->Parent;
    if ((!control || control->Id != 0x1ff) && control == self->HelpControl) return;
    if (control != self->HelpControl) {
        Debug_Printf("New tooltip object %p\012", control);
        if (control) Debug_Printf("Tooltip component name %s\012", Text_CStr_Or_Null_Entry(control));
    }
    Clear_Text_Button_Entries_VV(self, 0);
    self->HelpControl = control;
    if (control && Hidden_ACX(control)) return;
    auto finish = [&]() {
        struct Mode_ACX { std::uint8_t Pad00[0xa0]; std::uint8_t Story; };
        static_assert(offsetof(Mode_ACX, Story) == 0xa0);
        auto* mode = *engine::modes::Manager_Field<Mode_ACX*,0x38>();
        if (mode) Post_Generic_Story_Trigger_UR(&mode->Story, "tooltip");
        Build_Popup_Frame_ZA(self);
    };
    if (!self->HelpControl) { finish(); return; }
    const char* key = Text_Key_ACX(control, 0);
    if (self->Mode == 3 && Text_Key_ACX(control, 1)) key = Text_Key_ACX(control, 1);
    const auto id = control->Id;
    auto between = [id](std::int32_t first, std::uint32_t length) { return static_cast<std::uint32_t>(id) - static_cast<std::uint32_t>(first) < length; };
    auto localized = [&](const char* name) { Create_Localized_Text_ZF(self, name, &self->HelpRows, 0, nullptr, 1, 0, 0, 0, 0); };
    auto wide = [&](void* source, std::uint8_t trailing = 1) {
        game_stl::WString text;
        Copy_Construct_WString(&text, source);
        Wrapped_ACX(self, 0x1e4, text, &self->HelpRows, nullptr, trailing);
        Free_WString_ACX(text);
    };
    auto effective = [&](std::uint64_t target, bool convert) {
        void* value = reinterpret_cast<void*>(target);
        if (convert) value = GameObject_Get_Effective_Type_OV(value);
        if (!value) finish();
    };
    if ((id >= 10 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f4>() + 9) || (between(0x211, 6) && self->ViewKind == 1)) {
        const auto choice = static_cast<std::uint32_t>(Root_Slot_ACX(control, 2));
        if (choice <= 2) wide(Localized_ACX(Text_Key_ACX(control, choice)));
    } else if (id >= 0x109 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f0>() + 0x108) {
        if (self->ShowBuildTypes) {
            const auto choice = static_cast<std::uint32_t>(Root_Slot_ACX(control, 2));
            if (choice <= 2) wide(Localized_ACX(Text_Key_ACX(control, choice)));
        }
    } else if (between(0x60, 10) || id == 0xf3) {
        if (!self->Selected) { finish(); return; }
        const auto target = Root_Slot_ACX(control, 0);
        if (target) { effective(target, true); return; }
        if (!static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(self->Selected->Description, self->Selected))) localized("TEXT_TOOLTIP_GUI_UNAVAILABLE");
        else {
            const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 1));
            localized(index == 1 ? "TEXT_TOOLTIP_GUI_UNIDENTIFIED_UNIT" : key);
        }
    } else if (between(0x6a, 9)) {
        const auto target = Root_Slot_ACX(control, 0);
        if (target) { effective(target, true); return; }
        localized((control->Flags & 4) ? "TEXT_TOOLTIP_CLOSED_STRUCTURE_SLOT" : key);
    } else if (between(0x79, 0x68) && id != 0x9b && id != 0xbe) {
        if (!self->Selected) { finish(); return; }
        const auto target = Root_Slot_ACX(control, 0);
        if (!target) { finish(); return; }
        effective(target, true);
        return;
    } else if (id == 4 || id == 0x1f2 || id == 0x202) {
        finish(); return;
    } else if (id == 0x1fd) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        void* player = reinterpret_cast<void*>(Root_Slot_ACX(control, 1));
        if (index >= 0) { Collect_Space_Selection_Icons_YX(self, index, player); self->HelpVisible = 1; }
    } else if (id == 0x1fe || id == 0x1ff) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        if (index >= 0) {
            if (id == 0x1fe) Collect_Unknown_Selection_Icons_YX(self, index);
            else Update_Recharge_Labels_YY(self, index);
            self->HelpVisible = 1;
        }
    } else if (between(0x21a, 20) || id == 0xf8) {
        effective(Root_Slot_ACX(control, 0), false);
        return;
    } else if (id >= 0x1a5 && id <= *engine::config::Game_Constants_Field<std::int32_t,0x121f0>() + 0x1a4) {
        const auto ability = static_cast<std::uint32_t>(Root_Slot_ACX(control, 0));
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 3));
        void* target = reinterpret_cast<void*>(Root_Slot_ACX(control, 2));
        Build_Ability_Tooltip_ZC(self, ability, target, index, 0);
    } else if (id == 0x241) {
        wchar_t buffer[512];
        std::uint32_t start = 0, index = 0;
        std::uint64_t length = self->CustomHelp.Size;
        while (static_cast<std::uint64_t>(index) < length) {
            if ((self->CustomHelp.c_str()[index] == L'\n' || static_cast<std::uint64_t>(index) == length - 1) && start != index) {
                std::uint32_t count = index - start;
                if (static_cast<std::uint64_t>(index) == length - 1) ++count;
                foundation::Copy_Wide_Characters_Padded(buffer, self->CustomHelp.c_str() + start, count);
                buffer[count] = 0;
                start = index + 1;
                game_stl::WString text;
                text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
                std::uint64_t size = 0;
                while (buffer[size]) ++size;
                Assign_Wide_Text_TC(&text, buffer, size);
                Wrapped_ACX(self, 0x1e4, text, &self->HelpRows);
                Free_WString_ACX(text);
                length = self->CustomHelp.Size;
            }
            ++index;
        }
        for (std::int32_t i = 0; i < self->HelpRows.ActiveCount; ++i) static_cast<Control_ACX*>(self->HelpRows.Vector[i])->Style = 12;
    } else if (id == 6) {
        game_stl::WString text;
        text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
        if (key) {
            Assign_WString_ACX(text, Localized_ACX(key));
            Wrapped_ACX(self, 0x1e4, text, &self->HelpRows);
            Free_WString_ACX(text);
        }
    } else if (id == 0xe5) {
        std::uint32_t index = 3;
        if (self->Mode != 3) {
            auto* player = Current_Player_ACX();
            auto* mode = *engine::modes::Manager_Field<Control_ACX*,0x38>();
            // Signature from call site 1402e3a51: RCX mode and EDX player ID;
            // R8 is vtable scratch; returned pointer is tested/read at +2f0.
            struct Data_ACX { std::uint8_t Pad00[0x2f0]; std::uint8_t Disabled; };
            static_assert(offsetof(Data_ACX, Disabled) == 0x2f0);
            auto* data = reinterpret_cast<Data_ACX* (*)(void*, std::int32_t)>(mode->Vtable[68])(mode, player->Id);
            if (data && !data->Disabled) index = 4;
            else {
                auto* name = static_cast<game_stl::String*>(player->Faction);
                const auto capacity = name->Capacity;
                const char* first_name = capacity >= 16 ? name->Pointer : name->Buffer;
                if (leaf_fg::Game_String_Equals_CString_Entry(first_name, &self->FirstFaction)) index = 0;
                else {
                    const char* second_name = capacity >= 16 ? name->Pointer : name->Buffer;
                    index = leaf_fg::Game_String_Equals_CString_Entry(second_name, &self->SecondFaction) ? 1 : 2;
                }
            }
        }
        localized(Text_Key_ACX(control, index));
    } else if (between(0x274, 3)) {
        const auto index = static_cast<std::uint32_t>(Root_Slot_ACX(control, 0));
        if (index > 1) return;
        localized(Text_Key_ACX(control, index));
    } else if (id == 0x1ea) {
        auto matches = [&](void* candidate) {
            if (!candidate || !::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(candidate))) return false;
            // Signature from call sites 1402e3b31/3b42/3bab/3bc0: RCX only,
            // pointer result read as NUL-terminated bytes; slot 31.
            auto get = [&]() { return reinterpret_cast<const char* (*)(void*)>(control->Vtable[31])(control); };
            if (!get()) return false;
            const char* a = get();
            const char* b = ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(candidate));
            while (*b == *a) { if (!*a) return true; ++b; ++a; }
            return false;
        };
        void* candidate = Widget_ACX(0x1fa);
        if (matches(candidate)) localized(Text_Key_ACX(candidate, 0));
        else { candidate = Widget_ACX(0x1f7); if (matches(candidate)) localized(Text_Key_ACX(candidate, 0)); }
    } else if (id == 0x232) {
        if (Root_Slot_ACX(control, 2) == 1) wide(Localized_ACX("TEXT_ENCYCLOPEDIA_RETREAT_UNAVAILABLE"));
    } else if (id == 0x200) {
        const auto index = static_cast<std::int32_t>(Root_Slot_ACX(control, 0));
        struct TypeCost_ACX { std::uint8_t Pad00[0x20c]; float Cost; };
        static_assert(offsetof(TypeCost_ACX, Cost) == 0x20c);
        auto* type = static_cast<TypeCost_ACX*>(self->FleetRows[index].Object->Type);
        game_stl::WString text;
        Copy_Construct_WString(&text, Localized_ACX(key));
        const auto* format = text.c_str();
        const auto cost = Round_Float_To_Int(type->Cost);
        wchar_t buffer[512];
        Format_Wide_Counted_IY(buffer, 0x100, format, cost);
        std::uint64_t count = 0;
        while (buffer[count]) ++count;
        Assign_Wide_Text_TC(&text, buffer, count);
        Wrapped_ACX(self, 0x1e4, text, &self->HelpRows);
        Free_WString_ACX(text);
    } else if (id == 0xea) {
        if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return;
        localized(Text_Key_ACX(control, 0));
    } else if (id == 0x107) {
        const std::uint32_t index = self->ToggleEnabled ? (self->ToggleState ? 2 : 1) : 0;
        localized(Text_Key_ACX(control, index));
    } else if (id == 0x5f || id == 0x206) {
        const auto kind = static_cast<std::int32_t>(Root_Slot_ACX(control, id == 0x5f ? 2 : 1));
        if (kind == 7) {
            Selected_ACX* target;
            if (id == 0x5f) target = reinterpret_cast<Selected_ACX*>(Root_Slot_ACX(control, 1));
            else target = self->FleetRows[static_cast<std::int32_t>(Root_Slot_ACX(control, 0))].Object;
            if (target) {
                auto player_for = [&]() { return static_cast<Player_ACX*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), target->PlayerId)); };
                auto* player = player_for();
                void* faction = player ? player->Faction : nullptr;
                void* first = Find_Named_Element_Entry((&engine::factions::Primary()), &self->FirstFaction);
                if (faction == first) localized("TEXT_TOOLTIP_CORRUPT_GOOD_PLANET");
                else {
                    player = player_for();
                    faction = player ? player->Faction : nullptr;
                    void* second = Find_Named_Element_Entry((&engine::factions::Primary()), &self->SecondFaction);
                    if (faction == second) localized("TEXT_TOOLTIP_CORRUPT_EVIL_PLANET");
                }
            }
        }
    } else if (between(0x3a1, 0x18)) {
        if (static_cast<std::int32_t>(Root_Slot_ACX(control, 0)) == 3) {
            auto* type = reinterpret_cast<Type_ACX*>(Root_Slot_ACX(control, 1));
            if (type) wide(&type->DisplayName, 0);
        }
    } else if (id == 0x20c) {
        if (static_cast<std::int32_t>(Root_Slot_ACX(control, 1)) == -1) localized("TEXT_TOOLTIP_CLICK_FOR_INFO");
    } else if (key) localized(key);
    finish();
}
REIMPL_REPLACE(0x1402e32f0, leaf::Update_Control_Help_ACX);

// The initialization routine recovered in leaf_aby stores this callback at 140a79880.
std::uint32_t Update_Encyclopedia_Help_ACX() {
    game_stl::String first, second;
    game_stl::WString text;
    first.Pointer = nullptr; first.Size = 0; first.Capacity = 15;
    second.Pointer = nullptr; second.Size = 0; second.Capacity = 15;
    text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
    const auto kind = engine::ui::Query_Tooltip(engine::ui::Primary_GUI_Field<void,0>(), &first, &second, &text);
    std::uint32_t result = 1;
    if (kind != 0xffffffffu && text.Size) {
        Assign_Wide_Text_TC(engine::ui::Command_Bar_At<void,0x140b2a648>(), text.c_str(), text.Size);
        void* control = reinterpret_cast<void*>(leaf_fg::Find_Value_By_Name_Crc_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>(), "gui_dialog_tooltip"));
        if (control) {
            Update_Control_Help_ACX(engine::ui::Command_Bar_At<void,0x140b27f60>(), control);
            if (*engine::ui::Command_Bar_At<std::int32_t,0x140b2a0a4>() > 0) result = 0;
        }
    } else {
        Clear_Text_Button_Entries_VV(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0);
        game_stl::WString empty;
        empty.Pointer = nullptr; empty.Size = 0; empty.Capacity = 7;
        Assign_Wide_Text_TC(&empty, L"", 0);
        Assign_Wide_Text_TC(engine::ui::Command_Bar_At<void,0x140b2a648>(), empty.c_str(), empty.Size);
        Free_WString_ACX(empty);
    }
    game_stl::Tidy(&text);
    game_stl::Tidy(&second);
    if (first.Capacity >= 16) game_stl::Deallocate_Bytes(first.Pointer, first.Capacity + 1);
    return result;
}
REIMPL_REPLACE(0x140037eb0, leaf::Update_Encyclopedia_Help_ACX);
} // namespace leaf

namespace {
// Mouse controller, original name unknown; field evidence: 14002ee40.
struct Mouse_ACX {
    void* Outline;
    Control_ACX* Fill;
    std::uint8_t Pad10[0x20];
    float Scroll[2];
    std::uint8_t Pad38[0x20];
    std::int32_t Credits;
    std::uint8_t Pad5C[0x74];
    Control_ACX* Highlight;
    std::int32_t LastScrollTime;
    POINT Cursor;
    std::uint8_t PadE4[8];
    std::uint8_t DragRequested;
    std::uint8_t DragActive;
    std::uint8_t LeftHeld;
    std::uint8_t Selecting;
    std::uint32_t LeftTime;
    float LeftStart[2];
    std::uint8_t DragEnabled;
    std::uint8_t PadFD[0x13];
    std::uint8_t RightHeld;
    std::uint8_t RightDragging;
    std::uint8_t Pad112[2];
    std::uint32_t RightTime;
    float RightStart[2];
    std::uint8_t RightCommand;
    std::uint8_t LeftCommand;
    std::uint8_t Pad122[0x6fe];
    void* BuildType;
    std::uint8_t Pad828[0x28];
    void* GroundPreview;
    void* SpacePreview;
    void* TargetPreview;
    std::uint8_t Pad868[0x74];
    std::int32_t LastTime;
    std::uint8_t Keys[4];
    std::uint8_t Pad8E4[0x45];
    std::uint8_t PreviewEnabled;
    std::uint8_t Pad92A[0xe];
    void** Target;
    std::uint8_t Pad940[0x10];
    float TargetRadius;
    float PreviewRadius;
    std::uint8_t Pad958[8];
    void* Hover;
};
#define ACX_MOUSE_FIELD(field, offset) static_assert(offsetof(Mouse_ACX, field) == offset)
ACX_MOUSE_FIELD(Outline, 0); ACX_MOUSE_FIELD(Fill, 8); ACX_MOUSE_FIELD(Scroll, 0x30);
ACX_MOUSE_FIELD(Credits, 0x58); ACX_MOUSE_FIELD(Highlight, 0xd0);
ACX_MOUSE_FIELD(LastScrollTime, 0xd8); ACX_MOUSE_FIELD(Cursor, 0xdc);
ACX_MOUSE_FIELD(DragRequested, 0xec); ACX_MOUSE_FIELD(DragActive, 0xed);
ACX_MOUSE_FIELD(LeftHeld, 0xee); ACX_MOUSE_FIELD(Selecting, 0xef);
ACX_MOUSE_FIELD(LeftTime, 0xf0); ACX_MOUSE_FIELD(LeftStart, 0xf4);
ACX_MOUSE_FIELD(DragEnabled, 0xfc); ACX_MOUSE_FIELD(RightHeld, 0x110);
ACX_MOUSE_FIELD(RightDragging, 0x111); ACX_MOUSE_FIELD(RightTime, 0x114);
ACX_MOUSE_FIELD(RightStart, 0x118); ACX_MOUSE_FIELD(RightCommand, 0x120);
ACX_MOUSE_FIELD(LeftCommand, 0x121); ACX_MOUSE_FIELD(BuildType, 0x820);
ACX_MOUSE_FIELD(GroundPreview, 0x850); ACX_MOUSE_FIELD(SpacePreview, 0x858);
ACX_MOUSE_FIELD(TargetPreview, 0x860); ACX_MOUSE_FIELD(LastTime, 0x8dc);
ACX_MOUSE_FIELD(Keys, 0x8e0); ACX_MOUSE_FIELD(PreviewEnabled, 0x929);
ACX_MOUSE_FIELD(Target, 0x938); ACX_MOUSE_FIELD(TargetRadius, 0x950);
ACX_MOUSE_FIELD(PreviewRadius, 0x954); ACX_MOUSE_FIELD(Hover, 0x960);
#undef ACX_MOUSE_FIELD
// GameModeClass and its LandModeClass/SpaceModeClass/GalacticModeClass subclasses.
struct Mode_ACX {
    void** Vtable;
    std::uint8_t Pad08[0x20];
    void* State;
    std::uint8_t Pad30[0x60];
    void* Camera;
    std::uint8_t Active;
    std::uint8_t Pad99[0x238];
    std::uint8_t CameraLocked;
};
static_assert(offsetof(Mode_ACX, Vtable) == 0);
static_assert(offsetof(Mode_ACX, State) == 0x28);
static_assert(offsetof(Mode_ACX, Camera) == 0x90);
static_assert(offsetof(Mode_ACX, Active) == 0x98);
static_assert(offsetof(Mode_ACX, CameraLocked) == 0x2d1);
struct Hover_ACX {
    void** Vtable;
    std::uint8_t Pad08[0x70];
    float Position[3];
    std::uint8_t Pad84[0x22c];
    Hover_ACX* Parent;
    std::uint8_t Pad2B8[0x7d];
    std::int8_t Label;
    std::int8_t AlternateLabel;
    std::uint8_t Pad337[0x11];
    std::int8_t ParentLabel;
    std::uint8_t Pad349[0x51];
    std::int8_t Visible;
};
static_assert(offsetof(Hover_ACX, Vtable) == 0);
static_assert(offsetof(Hover_ACX, Position) == 0x78);
static_assert(offsetof(Hover_ACX, Parent) == 0x2b0);
static_assert(offsetof(Hover_ACX, Label) == 0x335);
static_assert(offsetof(Hover_ACX, AlternateLabel) == 0x336);
static_assert(offsetof(Hover_ACX, ParentLabel) == 0x348);
static_assert(offsetof(Hover_ACX, Visible) == 0x39a);
struct ReticleStyle_ACX {
    std::uint8_t Pad00[0x4c];
    std::uint8_t Enabled;
    std::uint8_t Timed;
};
static_assert(offsetof(ReticleStyle_ACX, Enabled) == 0x4c);
static_assert(offsetof(ReticleStyle_ACX, Timed) == 0x4d);
struct Reticle_ACX {
    std::uint8_t Pad00[0x10];
    Hover_ACX* Object;
    std::uint8_t Pad18[8];
    ReticleStyle_ACX* Style;
    float Time;
};
static_assert(offsetof(Reticle_ACX, Object) == 0x10);
static_assert(offsetof(Reticle_ACX, Style) == 0x20);
static_assert(offsetof(Reticle_ACX, Time) == 0x28);
struct PreviewFaction_ACX {
    std::uint8_t Pad00[0x2d30];
    float RadiusScale;
    std::uint8_t Pad2D34[0x34];
    float TargetScale;
};
static_assert(offsetof(PreviewFaction_ACX, RadiusScale) == 0x2d30);
static_assert(offsetof(PreviewFaction_ACX, TargetScale) == 0x2d68);
struct SpacePreview_ACX { std::uint8_t Pad00[0xcc]; std::uint8_t Visible; };
static_assert(offsetof(SpacePreview_ACX, Visible) == 0xcc);
struct CreditPlayer_ACX { std::uint8_t Pad00[0x70]; float Credits; };
static_assert(offsetof(CreditPlayer_ACX, Credits) == 0x70);
Mode_ACX* Current_Mode_ACX() { return *engine::modes::Manager_Field<Mode_ACX*,0x38>(); }
std::uint8_t Mode_Predicate_ACX(Mode_ACX* mode, std::size_t slot) {
    // GameModeClass slots 30/31: Land/Space 14017dc70/14013b7d0;
    // Galactic uses the inverse pair. Both implementations read no arguments.
    return reinterpret_cast<std::uint8_t (*)(void*)>(mode->Vtable[slot])(mode);
}
std::int32_t Mode_Kind_ACX() {
    auto* mode = Current_Mode_ACX();
    // GameModeClass slot 28: 14018ceb0/14018cec0/14017d070 return 1/2/0.
    return mode ? reinterpret_cast<std::int32_t (*)(void*)>(mode->Vtable[28])(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
}
void* Mode_Controller_ACX() {
    auto* mode = Current_Mode_ACX();
    // GameModeClass slot 61: 1403b8190 reads RCX only and returns +330;
    // Galactic's 14017d070 returns zero. XMM temporaries are not arguments.
    return reinterpret_cast<void* (*)(void*)>(mode->Vtable[61])(mode);
}
void* Label_ACX(Control_ACX* object) {
    // GameObjectClass's IRootClass slot 2, at 14002f64d/14002f7fe.
    return reinterpret_cast<GameObjectClass*>(object)->Get_Interface(3);
}
double Absolute_ACX(double value) { return foundation::Absolute(value); }
float Drag_Distance_ACX(const float* start, const float* point) {
    const auto x = static_cast<float>(Absolute_ACX(static_cast<double>(start[0] - point[0])));
    const auto y = static_cast<float>(Absolute_ACX(static_cast<double>(start[1] - point[1])));
    const auto component = x > y ? start[0] - point[0] : start[1] - point[1];
    return static_cast<float>(Absolute_ACX(static_cast<double>(component)));
}
void Update_Scroll_ACX(Mouse_ACX* self, float* delta) {
    if (delta[0] == 0.0f && delta[1] == 0.0f) {
        if (self->Scroll[0] != 0.0f || self->Scroll[1] != 0.0f) {
            const float decay = 1.0f / *engine::config::Game_Constants_Field<float,0x29c>();
            self->Scroll[0] = decay * self->Scroll[0];
            self->Scroll[1] = decay * self->Scroll[1];
            delta[0] = std::fabs(self->Scroll[0]);
            // 1408007b4 is 0.1f. The original also overwrites the output scratch.
            if (delta[0] < 0.1f) {
                delta[0] = std::fabs(self->Scroll[1]);
                if (delta[0] < 0.1f) self->Scroll[0] = self->Scroll[1] = 0.0f;
            }
        }
    } else {
        const float acceleration = *engine::config::Game_Constants_Field<float,0x2a0>();
        float x = acceleration * delta[0] + self->Scroll[0];
        float y = acceleration * delta[1] + self->Scroll[1];
        self->Scroll[0] = x; self->Scroll[1] = y;
        // minss/maxss choose their second operand for unordered comparisons.
        x = delta[0] < 0.0f || std::isnan(delta[0]) ? (x > delta[0] ? x : delta[0]) : (x < delta[0] ? x : delta[0]);
        self->Scroll[0] = x;
        y = delta[1] < 0.0f || std::isnan(delta[1]) ? (y > delta[1] ? y : delta[1]) : (y < delta[1] ? y : delta[1]);
        self->Scroll[1] = y;
    }
}
} // namespace

namespace leaf {
// Rule 15: all return paths leave only residual RAX.
void Update_Mouse_Interface_ACX(void* object, std::int32_t time) {
    auto* self = static_cast<Mouse_ACX*>(object);
    auto clear_hover = [&]() { Clear_Tooltip_Drawings_OH(engine::ui::Tooltip_Field<void>()); Clear_Targeting_Reticles_PA(self); };
    if ((*engine::camera::Motion_Field<std::uint8_t,0x34a>()) == 1 || *engine::ui::Modal_Field<std::uint8_t,0x20>()) {
        if (!*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()) Clear_Tooltip_Drawings_OH(engine::ui::Tooltip_Field<void>());
        Clear_Targeting_Reticles_PA(self);
        Reset_Command_Mode_ZW(self);
        Clear_Selection_Renderables_CW(self);
        float y = 0.0f;
        auto* mode = Current_Mode_ACX();
        if (mode) {
            if (Mode_Predicate_ACX(mode, 31) == 1) y = *engine::config::Game_Constants_Field<float,0x1238>();
            else if ((mode = Current_Mode_ACX()) && Mode_Predicate_ACX(mode, 30) == 1) y = *engine::config::Game_Constants_Field<float,0x122c>();
        }
        Draw_Object_Timer_Text_TO(reinterpret_cast<std::uintptr_t>(self), y, 0, 0);
        return;
    }
    auto* mode = Current_Mode_ACX();
    if (!mode) return;
    if (mode->State && leaf::Counts_Clear_And_Flag20_Set_R(mode->State) == 1) {
        Clear_Targeting_Reticles_PA(self);
        Reset_Command_Mode_ZW(self);
        Clear_Selection_Renderables_CW(self);
        Clear_Waypoint_References_UP(self, 0, 0, 0);
        reimpl::original<void (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(0x140038930)(self, 0, 0, 0);
    }
    if (*engine::ui::Modal_Field<std::uint8_t,0x81>()) return;
    const auto elapsed = static_cast<std::uint32_t>(time) - static_cast<std::uint32_t>(self->LastTime);
    self->LastTime = time;
    if (self->LeftHeld == 1) self->LeftTime += elapsed; else self->LeftTime = 0;
    if (self->RightHeld == 1) self->RightTime += elapsed; else self->RightTime = 0;
    if (self->DragEnabled == 1) {
        if (self->DragRequested == 1) {
            if (reimpl::original<std::uint8_t (*)()>(0x14020e2b0)() == 1) {
                Clear_Command_Mode_Flags_PG(self);
                mode = Current_Mode_ACX();
                if (mode && mode->CameraLocked == 1) goto cursor;
                if (mode && Mode_Predicate_ACX(mode, 30) == 1) ::tiny::Store_Byte_Field<0x10c, 0x1>(Mode_Controller_ACX());
                self->DragActive = 1;
            }
        } else if (self->DragActive == 1 && reimpl::original<std::uint8_t (*)()>(0x14020e2b0)() == 0) {
            mode = Current_Mode_ACX();
            if (mode && Mode_Predicate_ACX(mode, 30) == 1) tiny::Store_Byte_Field<0x10c,0>(Mode_Controller_ACX());
            self->DragActive = 0;
            Begin_Camera_Drag_CW(self);
        }
    }
cursor:
    CURSORINFO info;
    info.cbSize = 0x18; info.flags = 0;
    POINT point;
    HWND window = engine::graphics::Startup_Display_Window();
    if (!engine::application::Read_Background_Pointer(window, point)) {
        if ((*reimpl::at<BOOL (WINAPI *)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&info)) point = info.ptScreenPos;
        else point.x = point.y = 0;
        (*reimpl::at<BOOL (WINAPI *)(HWND, LPPOINT)>(reimpl::Import::USER32_ScreenToClient))(window, &point);
    }
    float screen[2] = {static_cast<float>(point.x), static_cast<float>(point.y)};
    float previous[2] = {static_cast<float>(self->Cursor.x), static_cast<float>(self->Cursor.y)};
    Project_Tactical_Cursor_XM(self, screen);
    Update_Tactical_Markers_AAK(self, screen, 0);
    if (self->RightCommand == 1 && self->RightDragging == 1) {
        const auto distance = Drag_Distance_ACX(self->RightStart, screen);
        if (distance > *engine::config::Game_Constants_Field<float,0x11f4>() && self->RightTime >= 500) {
            if (*engine::config::Game_Constants_Field<float,0x11f8>() > distance) {
                Create_Movement_Compass_ZX(self, self->RightStart, screen);
                Create_Tactical_Markers_AAS(self, reinterpret_cast<std::uintptr_t>(self->RightStart), screen);
            } else {
                Destroy_Pending_Game_Object(self);
                Flush_Resource_References_PB(self);
            }
        }
    }
    if (self->LeftCommand == 1 && self->Selecting == 1 && !self->Outline && !self->Fill) {
        const auto distance = Drag_Distance_ACX(self->LeftStart, screen);
        if (distance > *engine::config::Game_Constants_Field<float,0x11f4>() && self->LeftTime >= 500) {
            Create_Movement_Compass_ZX(self, self->LeftStart, screen);
            Create_Tactical_Markers_AAS(self, reinterpret_cast<std::uintptr_t>(self->LeftStart), screen);
        }
    }
    float delta[2];
    if (screen[0] != static_cast<float>(self->Cursor.x) || screen[1] != static_cast<float>(self->Cursor.y)) {
        self->Cursor = point;
        previous[0] = static_cast<float>(self->Cursor.x); previous[1] = static_cast<float>(self->Cursor.y);
        delta[0] = previous[0]; delta[1] = previous[1];
        Handle_Mouse_Command_ABC(self, 11, delta, 0, 0);
    }
    if (self->Selecting && self->Fill) {
        float color[4];
        Copy_Float4(color, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tactical_Fill));
        color[3] += static_cast<float>(foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), 0, 12)) / 100.0f; // 1408007f0
        // FillRectClass, slot 5, 14026f7d0: RCX object, RDX float4 pointer.
        // 140039540 stores the 140268200-constructed FillRectClass at self+8.
        reinterpret_cast<void (*)(void*, const float*)>(self->Fill->Vtable[5])(self->Fill, color);

    }
    float timer_y = 0.0f;
    mode = Current_Mode_ACX();
    if (mode && mode->Active) {
        if (!mode->CameraLocked) {
            if (Mode_Predicate_ACX(mode, 30) == 1) {
                Compute_Edge_Scroll_NK(self, delta, previous, static_cast<std::uint32_t>(time));
                Update_Scroll_ACX(self, delta);
                const float horizontal = -(self->Scroll[0] * 0.03f); // 1408007ac; sign mask 140800860
                const float vertical = self->Scroll[1] * 0.03f;
                Move_Camera_Plane_ND(Mode_Controller_ACX(), horizontal, vertical);
                self->LastScrollTime = time;
            } else {
                mode = Current_Mode_ACX();
                if (!mode) goto fallback;
                if (Mode_Predicate_ACX(mode, 31) == 1) {
                    Compute_Edge_Scroll_NK(self, delta, previous, static_cast<std::uint32_t>(time));
                    Update_Scroll_ACX(self, delta);
                    held::Pan_View_HELD(engine::graphics::Galactic_Camera<void>(), self->Scroll);
                    self->LastScrollTime = time;
                    reimpl::original<void (*)(void*, std::int32_t)>(0x1403c3bb0)(engine::graphics::Galactic_Camera<void>(), time);
                }
            }
        } else if (Mode_Predicate_ACX(mode, 31) == 1) {
            reimpl::original<void (*)(void*, std::int32_t)>(0x1403c3bb0)(engine::graphics::Galactic_Camera<void>(), time);
        }
    }
    mode = Current_Mode_ACX();
    if (!mode || !mode->Active || engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())) goto fallback;
    {
        void* widget = nullptr;
        if (self->Highlight) {
            Apply_Planet_Label_Color_RH(Label_ACX(self->Highlight), self->Highlight, 0);
            self->Highlight = nullptr;
        }
        float ray_origin[4]; // rbp-61 through -51: 16-byte out record before world.
        ray_origin[0] = previous[0]; ray_origin[1] = previous[1];
        Select_Mouse_Widget_XP(engine::ui::Command_Bar_At<void,0x140b27f60>(), ray_origin, &widget);
        Hover_ACX* hover = nullptr;
        if (!widget) {
            Update_Control_Help_ACX(engine::ui::Command_Bar_At<void,0x140b27f60>(), nullptr);
            ray_origin[0] = previous[0]; ray_origin[1] = previous[1];
            void* picked = nullptr;
            hover = static_cast<Hover_ACX*>(Pick_Object_At_Point_SO(self, ray_origin, &picked));
            if (hover != self->Hover) {
                if (self->Hover) Set_Group_Hover_Opacity_CW(self, self->Hover, 0.0f);
                if (hover) {
                    self->Hover = hover;
                    Set_Group_Hover_Opacity_CW(self, hover, 1.0f);
                } else self->Hover = nullptr;
            }
            *engine::ui::Command_Bar_At<void*,0x140b29f90>() = hover;
            *engine::camera::Motion_Field<void*,0x388>() = hover;
            auto* reticle = static_cast<Reticle_ACX*>(Hit_Test_Reticle_PO(self, previous));
            if (reticle) hover = reticle->Object;
            if (!hover) {
                if (!engine::ui::Tech_Tree().Active) leaf::Reset_Command_Counter_AA(engine::ui::Command_Bar_At<void,0x140b27f60>(), 1, 0);
                clear_hover();
            } else if (!gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(hover)) && hover->Visible == -1) {
                clear_hover();
            } else {
                Reticle_ACX* context = reticle;
                if (reticle) {
                    auto* style = reticle->Style;
                    if ((style && style->Timed == 1 && 0.0f >= reticle->Time) || !style->Enabled) context = nullptr;
                }
                mode = Current_Mode_ACX();
                if (mode && Mode_Predicate_ACX(mode, 31)) {
                    if (hover->Label != -1) {
                        Apply_Planet_Label_Color_RH(Label_ACX(reinterpret_cast<Control_ACX*>(hover)), hover, 1);
                        self->Highlight = reinterpret_cast<Control_ACX*>(hover);
                    } else if (hover->AlternateLabel == -1) goto diagnostics;
                    Populate_Object_Tooltip_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(), hover, 0);
                } else {
                    auto* parent = hover->Parent;
                    if (!parent || parent->ParentLabel == -1) parent = hover;
                    Refresh_Object_Tooltip_ACE(engine::ui::Tooltip_Field<void>(), parent, context);
                    Populate_Object_Tooltip_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(), hover, 0);
                    Build_Targeting_Reticles_PW(self, hover);
                }
            }
diagnostics:
            Draw_Object_Diagnostics_XE(engine::ui::Object_Diagnostics(), hover, previous);
        } else {
            // Galactic orbit and garrison widgets identify a planet even when
            // they occlude its mesh. Retain that current row's world target for
            // click, wheel and drag dispatch instead of the last exposed mesh.
            mode=Current_Mode_ACX();
            auto* control=static_cast<Control_ACX*>(widget);
            if(mode&&Mode_Predicate_ACX(mode,31)==1&&((control->Id-0x1f2)&0xffffffee)==0&&control->Id!=0x203){
                auto* bar=static_cast<Interface_ACX*>(engine::ui::Peek_Command_Bar());
                const auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0);
                if(bar&&bar->FleetRows&&row<static_cast<std::uint32_t>(bar->FleetCount))
                    *engine::ui::Command_Bar_Field<void*,0x2030>()=bar->FleetRows[row].Object;
            }
            Update_Control_Help_ACX(engine::ui::Command_Bar_At<void,0x140b27f60>(), widget);
            clear_hover();
        }
        float world[3] = {0.0f, 0.0f, 0.0f};
        if (Mode_Kind_ACX() == 1) {
            Screen_Terrain_Point_TA(Current_Mode_ACX(), engine::input::Mouse_Position()[0], engine::input::Mouse_Position()[1], world);
        } else if (Mode_Kind_ACX() == 2) {
            float direction[4]; // rbp-41 through -31: same 16-byte stack record as color.
            Camera_Pixel_Ray_RY(Current_Mode_ACX()->Camera, engine::input::Mouse_Position()[0], engine::input::Mouse_Position()[1], ray_origin, direction);
            const float end_z = ray_origin[2] + direction[2];
            world[1] = (((ray_origin[1] + direction[1]) - ray_origin[1]) / (end_z - ray_origin[2])) * (0.0f - ray_origin[2]) + ray_origin[1];
            world[0] = (((ray_origin[0] + direction[0]) - ray_origin[0]) / (end_z - ray_origin[2])) * (0.0f - ray_origin[2]) + ray_origin[0];
        }
        *engine::ui::Command_Bar_At<float,0x140b2a63c>() = world[0];
        *engine::ui::Command_Bar_At<float,0x140b2a644>() = world[2];
        *engine::ui::Command_Bar_At<float,0x140b2a640>() = world[1];
        Update_Formation_Preview_ABP(self, world);
        if (self->PreviewEnabled && (self->GroundPreview || self->SpacePreview) && !(0.0f > self->PreviewRadius)) {
            if (Mode_Kind_ACX() == 1) {
                if (Current_Mode_ACX() && self->GroundPreview) {
                    float radius = self->PreviewRadius * 2.0f; // 1408007d4
                    auto* faction = static_cast<PreviewFaction_ACX*>(Current_Player_ACX()->Faction);
                    if (faction) radius *= faction->RadiusScale;
                    float position[4];
                    std::memcpy(position, world, 12);
                    ray_origin[0] = ray_origin[1] = radius;
                    Update_Terrain_Shadow_Transform_TM(self->GroundPreview, position, 0.0f, ray_origin, 1.0f);
                    Set_Byte_2c_Unless_Owner_Thread(self->GroundPreview, 1);
                }
            } else if (Mode_Kind_ACX() == 2 && Current_Mode_ACX() && self->SpacePreview) {
                float radius = self->PreviewRadius * 2.0f;
                auto* faction = static_cast<PreviewFaction_ACX*>(Current_Player_ACX()->Faction);
                if (faction) radius *= faction->RadiusScale;
                float position[4];
                std::memcpy(position, world, 12);
                ray_origin[0] = ray_origin[1] = radius;
                alBlob_Set_Transform_PK(self->SpacePreview, position, 0.0f, ray_origin, 1.0f);
                static_cast<SpacePreview_ACX*>(self->SpacePreview)->Visible = 1;
            }
        }
        if (self->PreviewEnabled && self->TargetPreview && !(0.0f >= self->TargetRadius) && Mode_Kind_ACX() == 1 && Current_Mode_ACX() && self->TargetPreview) {
            auto* target = static_cast<Hover_ACX*>(*self->Target);
            if (target) {
                float radius = self->TargetRadius * 2.0f;
                auto* faction = static_cast<PreviewFaction_ACX*>(Current_Player_ACX()->Faction);
                if (faction) radius *= faction->TargetScale;
                float position[4];
                std::memcpy(position, target->Position, 12);
                ray_origin[0] = ray_origin[1] = radius;
                Update_Terrain_Shadow_Transform_TM(self->TargetPreview, position, 0.0f, ray_origin, 1.0f);
                Set_Byte_2c_Unless_Owner_Thread(self->TargetPreview, 1);
            }
        }
        auto* alternate = reinterpret_cast<std::uint8_t*>(delta);
        *alternate = 0;
        const auto command = Determine_Interaction_Cursor_ZR(self, hover, world, previous, self->BuildType, alternate);
        const auto cursor = Cursor_For_Command_YF(self, static_cast<std::uint32_t>(command), previous, *alternate);
        Select_Global_Cursor_UT(self, cursor, 0);
    }
    goto update_currency;
fallback:
    if (*reimpl::at<std::uint8_t>(0x140a61eb9)) reimpl::original<bool (*)(void*)>(0x1402e7430)(engine::ui::Command_Bar_At<void,0x140b27f60>());
update_currency:
    mode = Current_Mode_ACX();
    if (mode && mode->Active) {
        auto* player = static_cast<CreditPlayer_ACX*>(Current_Pointer(::players::Primary_Field<void>()));
        self->Credits = _mm_cvttss_si32(_mm_set_ss(player->Credits));
        Set_Currency_Component_Text_TZ(engine::ui::Command_Bar_At<void,0x140b27f60>(), self->Credits);
    }
    Clear_Selection_Renderables_CW(self);
    mode = Current_Mode_ACX();
    if (mode) {
        if (mode->Active == 1) {
            if (Mode_Predicate_ACX(mode, 31) == 1) timer_y = *engine::config::Game_Constants_Field<float,0x1238>();
            else if ((mode = Current_Mode_ACX())) {
                if (Mode_Predicate_ACX(mode, 30) == 1) timer_y = *engine::config::Game_Constants_Field<float,0x122c>();
            }
            mode = Current_Mode_ACX();
            if (mode && Mode_Predicate_ACX(mode, 30) == 1) {
                const float y = Draw_Object_Timer_Text_TO(reinterpret_cast<std::uintptr_t>(self), timer_y, 0, 0);
                Draw_Tactical_Timer_UZ(self, y);
            } else if (Mode_Kind_ACX() == 0) Draw_Recharge_Timers_UK(self, timer_y);
        }
        mode = Current_Mode_ACX();
        if (mode) {
            void* setup = reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(mode));
            if (setup) Update_Setup_Phase_Message_UV(setup, engine::ui::Primary_UI_Scene<void*>(), engine::ui::Gameplay_Font(1));
            mode = Current_Mode_ACX();
            if (mode && Mode_Predicate_ACX(mode, 30) == 1) {
                mode = Current_Mode_ACX();
                if (mode) {
                    const auto enabled = reimpl::original<std::uint8_t (*)()>(0x14020e2b0)() == 0;
                    // 14001fa90 is the original no-op; the getter call still occurs.
                    void* controller = reinterpret_cast<void* (*)(void*)>(mode->Vtable[61])(mode);
                    reimpl::original<void (*)(void*, std::uint32_t)>(0x14001fa90)(controller, enabled);
                }
            }
        }
    }
    Render_Forecast_Paths_YX(self, 0, 0, 0);
    for (std::int32_t i = 0; i < 4; ++i) {
        if (self->Keys[i]) {
            const auto* key = static_cast<std::uint32_t*>(Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettings), 0x45 + i));
            if (!reimpl::original<std::uint8_t (*)(std::uint32_t)>(0x14020e350)(*key)) self->Keys[i] = 0;
        }
    }
}
REIMPL_REPLACE(0x14002ee40, leaf::Update_Mouse_Interface_ACX);
} // namespace leaf
