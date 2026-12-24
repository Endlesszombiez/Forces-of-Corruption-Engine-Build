#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_decal.hpp"
#include "game/render/terrain_decal_projection.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/render/render_target_state.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xd/leaf_api_xd.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace { struct Triple_XD {float X,Y,Z;}; }
namespace leaf {
void Rebuild_Terrain_Shadow_XD(void* object,const float* position,float angle,const float* size){auto& d=*static_cast<engine::graphics::Terrain_Decal*>(object);const int quality=d.Terrain&&engine::graphics::Terrain_Decal_Projection_Requires_Quality(d)?engine::graphics::Shader_Quality():1;engine::graphics::Rebuild_Terrain_Decal(d,position,angle,size,quality);}
REIMPL_REPLACE(0x140150760, leaf::Rebuild_Terrain_Shadow_XD);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include <string>

namespace {
struct Chart_Record_XD { std::int32_t Time; float Economy; std::int32_t Planets, Technology; float Military; };
static_assert(sizeof(Chart_Record_XD) == 0x14);
static_assert(offsetof(Chart_Record_XD, Time) == 0);
static_assert(offsetof(Chart_Record_XD, Economy) == 4);
static_assert(offsetof(Chart_Record_XD, Planets) == 8);
static_assert(offsetof(Chart_Record_XD, Technology) == 12);
static_assert(offsetof(Chart_Record_XD, Military) == 16);
struct Chart_Player_XD { std::uint8_t Unknown00[0x3c8]; game_stl::Vector<Chart_Record_XD> History; };
static_assert(offsetof(Chart_Player_XD, History) == 0x3c8);
struct Chart_Faction_XD { std::uint8_t Unknown00[0x68]; game_stl::WString Name; };
static_assert(offsetof(Chart_Faction_XD, Name) == 0x68);
struct Chart_Primitive_XD {
    void** Vtable;
    std::uint8_t Unknown08[0x38];
    void** References;
};
static_assert(offsetof(Chart_Primitive_XD, Vtable) == 0);
static_assert(offsetof(Chart_Primitive_XD, References) == 0x40);
struct Chart_Mode_XD { void** Vtable; std::uint8_t Unknown08[0x10]; void* Objects; };
static_assert(offsetof(Chart_Mode_XD, Vtable) == 0);
static_assert(offsetof(Chart_Mode_XD, Objects) == 0x18);
struct Chart_Camera_XD { std::uint8_t Unknown00[0x40]; void* Projection; };
static_assert(offsetof(Chart_Camera_XD, Projection) == 0x40);
struct Chart_Projection_XD {
    std::uint8_t Unknown00[0x30];
    float Near, Far;
    std::uint8_t Unknown38[0xc];
    std::uint32_t Mode;
    std::uint8_t Unknown48[8];
    float Left, Right, Bottom, Top;
};
static_assert(offsetof(Chart_Projection_XD, Near) == 0x30);
static_assert(offsetof(Chart_Projection_XD, Far) == 0x34);
static_assert(offsetof(Chart_Projection_XD, Mode) == 0x44);
static_assert(offsetof(Chart_Projection_XD, Left) == 0x50);
static_assert(offsetof(Chart_Projection_XD, Right) == 0x54);
static_assert(offsetof(Chart_Projection_XD, Bottom) == 0x58);
static_assert(offsetof(Chart_Projection_XD, Top) == 0x5c);
struct Chart_Scene_XD { std::uint8_t Unknown00[0xa0]; void* Camera; };
static_assert(offsetof(Chart_Scene_XD, Camera) == 0xa0);

// Signature from call sites 0x140097d4c / 0x140097d62: only rcx is
// defined, the vtable addressing register is scratch; no return is read.
void Chart_Reference_XD(void* object, bool release) {
    auto table = *static_cast<void***>(object);
    reinterpret_cast<void(*)(void*)>(table[release ? 1 : 0])(object);
}
void Primitive_Reference_XD(Chart_Primitive_XD* object, bool release) {
    Chart_Reference_XD(&object->References, release);
}
// Signature from call sites 0x140099024 and 0x140099062: rcx is the
// primitive, scalar xmm0 is consumed as the position or width.
float Chart_Get_Float_XD(Chart_Primitive_XD* object, std::size_t slot) {
    return reinterpret_cast<float(*)(void*)>(object->Vtable[slot])(object);
}
// Signature from call site 0x140099091: rcx, xmm1=0, xmm2=delta.
void Chart_Translate_XD(Chart_Primitive_XD* object, float delta) {
    reinterpret_cast<void(*)(void*,float,float)>(object->Vtable[3])(object, 0.0f, delta);
}
void Set_Chart_Text_XD(std::uintptr_t name_va, std::uint64_t length, game_stl::WString* text) {
    game_stl::String name; game_stl::Construct_Empty(&name);
    leaf::Assign_String_TA(&name, reimpl::at<const char>(name_va), length);
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a112a8), reinterpret_cast<const std::string*>(&name), text);
    game_stl::Tidy(&name);
}
void Clear_Chart_Label_XD(std::uintptr_t name_va, std::uint64_t length) {
    game_stl::WString empty{}; empty.Capacity = 7;
    leaf::Assign_Wide_Text_TC(&empty, L"", 0);
    Set_Chart_Text_XD(name_va, length, &empty);
    game_stl::Tidy(&empty);
}
void Chart_Add_Child_XD(void* self, void* child, bool text) {
    reimpl::original<void(*)(void*,void*)>(text ? 0x14025c190 : 0x14025c080)(self, child);
}
bool Chart_Display_Player_XD(Chart_Player_XD* player, void* current) {
    return player && (player == current || !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()));
}
float Chart_Value_XD(const Chart_Record_XD& record, float economy, float military, std::int32_t planets) {
    if (*reimpl::at<std::uint8_t>(0x140a112ac)) return record.Economy / economy;
    if (*reimpl::at<std::uint8_t>(0x140a61e49)) return record.Military / military;
    if (*reimpl::at<std::uint8_t>(0x140a61e4a)) return static_cast<float>(record.Planets) / static_cast<float>(planets);
    if (*reimpl::at<std::uint8_t>(0x140a61e4b)) return static_cast<float>(record.Technology) / 5.0f;
    return record.Economy / economy;
}
void Chart_Draw_History_XD(Chart_Player_XD* player, Chart_Player_XD* x_player, Chart_Faction_XD* faction,
                          void* scene, game_stl::Vector<Chart_Primitive_XD*>& primitives,
                          std::int32_t minimum, std::int32_t maximum, float economy, float military,
                          std::int32_t planets, float& last_y, std::uintptr_t& saved_rsi) {
    auto& history = player->History;
    if (history.size() == 1) return;
    std::uint32_t i = 0;
    do {
        const auto& a = history.First[i];
        const auto& b = history.First[i + 1];
        const auto& xa = x_player->History.First[i];
        const auto& xb = x_player->History.First[i + 1];
        float x1 = static_cast<float>(xa.Time - minimum) / static_cast<float>(maximum);
        float x2 = static_cast<float>(xb.Time - minimum) / static_cast<float>(maximum);
        const float y1 = Chart_Value_XD(a, economy, military, planets);
        const float y2 = Chart_Value_XD(b, economy, military, planets);
        x1 *= 1.5f; x2 *= 1.5f;
        last_y = 1.0f - y2;
        auto* storage = reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x70);
        saved_rsi = ++i;
        Chart_Primitive_XD* line = nullptr;
        if (storage) {
            float color[4];
            leaf::Copy_Float4(color, static_cast<const float*>(leaf::Select_Field_By_Current(faction, 0)));
            line = static_cast<Chart_Primitive_XD*>(leaf::DrawLineSegmentClass_Construct_MP(storage, x1, 1.0f-y1, x2, last_y, color, 10.0f));
        }
        // Signature from call site 0x140098101: rcx=line, edx=1; return unused.
        reinterpret_cast<void(*)(void*,std::uint32_t)>(line->Vtable[12])(line, 1);
        Chart_Add_Child_XD(scene, line, false);
        Primitive_Reference_XD(line, false);
        if (primitives.Last == primitives.End) leaf::Insert_Reference_SH(&primitives, primitives.Last, &line);
        else {
            *primitives.Last = line;
            if (line) Primitive_Reference_XD(line, false);
            ++primitives.Last;
        }
        Primitive_Reference_XD(line, true);
    } while (static_cast<std::uint64_t>(i) < history.size() - 1);
}
// The original sorts retained references explicitly; preserve those add/release
// calls even when two entries hold the same object.
std::uintptr_t Arrange_Chart_Labels_XD(Chart_Primitive_XD* a, Chart_Primitive_XD* b, Chart_Primitive_XD* c) {
    float ya = a ? Chart_Get_Float_XD(a,15) : 0.0f;
    float yb = b ? Chart_Get_Float_XD(b,15) : 0.0f;
    float yc = c ? Chart_Get_Float_XD(c,15) : 0.0f;
    float height;
    if (a) {
        height = Chart_Get_Float_XD(a,17);
        if (height + ya > 1.0f) { Chart_Translate_XD(a, -height); ya += height; }
    } else if (b) height = Chart_Get_Float_XD(b,17);
    else height = Chart_Get_Float_XD(c,17);
    if (b && height + yb > 1.0f) { Chart_Translate_XD(b,-height); yb += height; }
    if (c && height + yc > 1.0f) { Chart_Translate_XD(c,-height); yc += height; }
    Chart_Primitive_XD* first = a;
    if (!a || !b || !c) {
        Chart_Primitive_XD* second = nullptr;
        if (a) {
            Primitive_Reference_XD(a,false);
            if (b) { Primitive_Reference_XD(b,false); second=b; yc=yb; }
            else if (c) { Primitive_Reference_XD(c,false); second=c; }
        } else {
            first=nullptr; ya=yb;
            if (b) { Primitive_Reference_XD(b,false); first=b; }
            if (c) { Primitive_Reference_XD(c,false); second=c; }
        }
        if (std::fabs(ya-yc) < height) Chart_Translate_XD(first,height-std::fabs(ya-yc));
        if (second) Primitive_Reference_XD(second,true);
        if (first) Primitive_Reference_XD(first,true);
        return reinterpret_cast<std::uintptr_t>(first);
    }
    Primitive_Reference_XD(a,false);
    Primitive_Reference_XD(b,false);
    Primitive_Reference_XD(c,false);
    Chart_Primitive_XD *middle=b, *third=c, *temporary=nullptr;
    float middle_y=yb, third_y=yc;
    if (ya < yb) {
        Primitive_Reference_XD(b,false);
        if (b!=a) { Primitive_Reference_XD(b,true); Primitive_Reference_XD(a,false); middle=a; }
        temporary=b; middle_y=ya; ya=yb;
        if (a!=b) { Primitive_Reference_XD(a,true); Primitive_Reference_XD(b,false); first=b; }
    }
    if (ya < yc) {
        if (temporary!=c) { if (temporary) Primitive_Reference_XD(temporary,true); Primitive_Reference_XD(c,false); temporary=c; }
        if (c!=first) { Primitive_Reference_XD(c,true); Primitive_Reference_XD(first,false); third=first; }
        third_y=ya; ya=yc;
        if (first!=temporary) { Primitive_Reference_XD(first,true); first=temporary; if (temporary) Primitive_Reference_XD(temporary,false); }
    }
    float final_middle_y=middle_y;
    if (middle_y < third_y) {
        if (temporary!=third) { if (temporary) Primitive_Reference_XD(temporary,true); Primitive_Reference_XD(third,false); temporary=third; }
        if (third!=middle) { Primitive_Reference_XD(third,true); Primitive_Reference_XD(middle,false); third=middle; }
        final_middle_y=third_y; third_y=middle_y;
        if (middle!=temporary) { Primitive_Reference_XD(middle,true); middle=temporary; if (temporary) Primitive_Reference_XD(temporary,false); }
    }
    if (std::fabs(ya-final_middle_y) < height) Chart_Translate_XD(first, height-std::fabs(ya-final_middle_y));
    if (std::fabs(final_middle_y-third_y) < height) Chart_Translate_XD(third, -(height-std::fabs(final_middle_y-third_y)));
    if (temporary) Primitive_Reference_XD(temporary,true);
    Primitive_Reference_XD(third,true);
    if (middle) Primitive_Reference_XD(middle,true);
    if (first) Primitive_Reference_XD(first,true);
    return reinterpret_cast<std::uintptr_t>(temporary);
}
}

namespace leaf {
// Original name unknown; refreshes the campaign history graph and its texture.
void Refresh_Campaign_Chart_XD() {
    // RIP targets checked against the original image: label keys at 0x1408057a0..5800.
    const std::uintptr_t keys[6]{0x1408057a0,0x1408057b8,0x1408057d0,0x1408057e0,0x1408057f0,0x140805800};
    const std::uint64_t lengths[6]{16,17,14,9,9,13};
    for (std::size_t i=0;i<6;++i) Clear_Chart_Label_XD(keys[i],lengths[i]);
    if (*reimpl::at<std::uint8_t>(0x140a112ac) && *reimpl::at<std::uint8_t>(0x140a61e49) &&
        *reimpl::at<std::uint8_t>(0x140a61e4a) && !*reimpl::at<std::uint8_t>(0x140a61e4b)) return;
    auto* mode=*engine::modes::Manager_Field<Chart_Mode_XD*,0x38>();
    if (!mode) return;
    // Signature from call site 0x140097743: rcx is mode; eax is tested.
    if (reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode)!=0) return;
    Chart_Faction_XD* factions[3];
    factions[0]=static_cast<Chart_Faction_XD*>(Find_Named_Element_Entry((&engine::factions::Primary()),engine::config::Game_Constants_Field<void,0x12e0>()));
    factions[1]=static_cast<Chart_Faction_XD*>(Find_Named_Element_Entry((&engine::factions::Primary()),engine::config::Game_Constants_Field<void,0x1320>()));
    factions[2]=static_cast<Chart_Faction_XD*>(Find_Named_Element_Entry((&engine::factions::Primary()),engine::config::Game_Constants_Field<void,0x1360>()));
    Chart_Player_XD* players[3];
    for (std::size_t i=0;i<3;++i)
        players[i]=reimpl::original<Chart_Player_XD*(*)(void*,void*)>(0x140294d30)(::players::Primary_Field<void>(),factions[i]);
    for (auto* player:players) if (player && player->History.size()<2) return;
    std::int32_t max_time=0,max_planets=0,min_time=INT32_MAX;
    float max_economy=0.0f,max_military=0.0f;
    for (std::size_t p=0;p<3;++p) {
        if (!players[p] || (p==2 && !players[1])) continue;
        const auto count=players[p]->History.size();
        for (std::uint32_t i=0;i<count;++i) {
            const auto& record=players[p]->History.First[i];
            max_economy = max_economy > record.Economy ? max_economy : record.Economy;
            max_military = max_military > record.Military ? max_military : record.Military;
            if (max_time<record.Time) max_time=record.Time;
            if (max_planets<record.Planets) max_planets=record.Planets;
            if (record.Time<=min_time) min_time=record.Time;
        }
    }
    game_stl::WString label{}; label.Capacity=7;
    const std::int32_t ticks=max_time/Refresh_Global_Scaled_Count_SP()+1;
    Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),0);
    Set_Chart_Text_XD(keys[0],lengths[0],&label);
    Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),ticks/2);
    Set_Chart_Text_XD(keys[1],lengths[1],&label);
    Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),ticks);
    Set_Chart_Text_XD(keys[2],lengths[2],&label);
    if (max_economy<=0.0f) max_economy=1.0f;
    if (max_military<=0.0f) max_military=1.0f;
    Triple_XD point{};
    auto* filtered=static_cast<game_stl::Vector<void*>*>(Collect_Filtered_Objects_TZ((*engine::modes::Manager_Field<Chart_Mode_XD*,0x38>())->Objects,3,-1,-1,&point.X,0.0f,UINT32_MAX));
    if (filtered && max_planets<=static_cast<std::int32_t>(filtered->size())) max_planets=static_cast<std::int32_t>(filtered->size());
    auto* texture=engine::graphics::Create_Render_Target(512,256);
    auto** texture_global=reimpl::at<void*>(0x140a61e58);
    if (*texture_global!=texture) { if (*texture_global) Chart_Reference_XD(*texture_global,true); *texture_global=texture; if(texture) Chart_Reference_XD(texture,false); }
    auto* depth=engine::graphics::Create_Depth_Buffer(512,256);
    auto** depth_global=reimpl::at<void*>(0x140a61e50);
    if (*depth_global!=depth) { if (*depth_global) Chart_Reference_XD(*depth_global,true); *depth_global=depth; if(depth) Chart_Reference_XD(depth,false); }
    auto* scene_storage=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0xa8);
    auto* scene=static_cast<Chart_Scene_XD*>(scene_storage ? Scene2dClass_Construct_RO(scene_storage) : nullptr);
    auto* camera_storage=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x48);
    auto* camera=static_cast<Chart_Camera_XD*>(camera_storage ? Construct_Camera_BT(camera_storage) : nullptr);
    if (camera) Chart_Reference_XD(camera,false);
    game_stl::Vector<Chart_Primitive_XD*> primitives{};
    game_stl::String font_name; game_stl::Construct_Empty(&font_name);
    Assign_String_TA(&font_name,"EmpireAtWar-Bold",16);
    void* font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&font_name,24,0,0,0,1.0f);
    game_stl::Tidy(&font_name);
    void* current=Current_Pointer(::players::Primary_Field<void>());
    float ys[3]{};
    std::uintptr_t saved_rsi=static_cast<std::uint32_t>(ticks);
    if (Chart_Display_Player_XD(players[0],current)) Chart_Draw_History_XD(players[0],players[0],factions[0],scene,primitives,min_time,static_cast<std::int32_t>(static_cast<std::uint32_t>(max_time)-static_cast<std::uint32_t>(min_time)),max_economy,max_military,max_planets,ys[0],saved_rsi);
    if (Chart_Display_Player_XD(players[1],current)) Chart_Draw_History_XD(players[1],players[0],factions[1],scene,primitives,min_time,static_cast<std::int32_t>(static_cast<std::uint32_t>(max_time)-static_cast<std::uint32_t>(min_time)),max_economy,max_military,max_planets,ys[1],saved_rsi);
    // Original quirk: both other graphs use player 0's horizontal coordinates.
    if (Chart_Display_Player_XD(players[2],current)) Chart_Draw_History_XD(players[2],players[0],factions[2],scene,primitives,min_time,static_cast<std::int32_t>(static_cast<std::uint32_t>(max_time)-static_cast<std::uint32_t>(min_time)),max_economy,max_military,max_planets,ys[2],saved_rsi);
    std::uintptr_t caption=0;
    if (*reimpl::at<std::uint8_t>(0x140a112ac)) {
        Assign_Wide_Text_TC(&label,L"0",1);
        Set_Chart_Text_XD(keys[3],lengths[3],&label);
        Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),static_cast<std::int32_t>(max_economy));
        caption=0x140805810;
    } else if (*reimpl::at<std::uint8_t>(0x140a61e49)) {
        Assign_Wide_Text_TC(&label,L"0%",2);
        Set_Chart_Text_XD(keys[3],lengths[3],&label);
        Assign_Wide_Text_TC(&label,L"100%",4);
        caption=0x140805838;
    } else if (*reimpl::at<std::uint8_t>(0x140a61e4a)) {
        Assign_Wide_Text_TC(&label,L"0",1);
        Set_Chart_Text_XD(keys[3],lengths[3],&label);
        Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),max_planets);
        caption=0x140805850;
    } else if (*reimpl::at<std::uint8_t>(0x140a61e4b)) {
        Assign_Wide_Text_TC(&label,L"0",1);
        Set_Chart_Text_XD(keys[3],lengths[3],&label);
        Format_Wide_String_TZ(&label,reimpl::at<const wchar_t>(0x1407ffa20),5);
        caption=0x140805868;
    }
    if (caption) {
        Set_Chart_Text_XD(keys[4],lengths[4],&label);
        auto* text=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(caption)));
        if (text!=&label) Assign_Wide_Text_TC(&label,text->c_str(),text->Size);
        Set_Chart_Text_XD(keys[5],lengths[5],&label);
    }
    Chart_Primitive_XD* texts[3]{};
    if (font) {
        for (std::size_t i=0;i<3;++i) {
            if (!factions[i]) continue;
            auto* block=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(200);
            saved_rsi=reinterpret_cast<std::uintptr_t>(block);
            if (!block) continue;
            float color[4];
            Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(factions[i],0)));
            texts[i]=static_cast<Chart_Primitive_XD*>(Construct_Positioned_Draw_Text_TZ(block,&factions[i]->Name,0.01f+1.5f,ys[i],color,font,0,0));
            if (texts[i]) Primitive_Reference_XD(texts[i],false);
        }
        saved_rsi=Arrange_Chart_Labels_XD(texts[0],texts[1],texts[2]);
        if (Chart_Display_Player_XD(players[0],current)) { saved_rsi=reinterpret_cast<std::uintptr_t>(scene); Chart_Add_Child_XD(scene,texts[0],true); }
        if (Chart_Display_Player_XD(players[1],current)) Chart_Add_Child_XD(reinterpret_cast<void*>(saved_rsi),texts[1],true);
        if (Chart_Display_Player_XD(players[2],current)) Chart_Add_Child_XD(reinterpret_cast<void*>(saved_rsi),texts[2],true);
    }
    Update_Scene_Primitives_PO(scene,0.1f);
    auto* projection=static_cast<Chart_Projection_XD*>(camera->Projection);
    projection->Mode=1;
    projection->Left=-1.0f; projection->Right=1.0f; projection->Bottom=-0.55f; projection->Top=0.55f;
    Dispatch_Box_Layout_By_Mode(projection); Update_Camera_Frusta_QP(projection);
    projection=static_cast<Chart_Projection_XD*>(camera->Projection);
    projection->Near=0.0f; projection->Far=1.0f;
    Dispatch_Box_Layout_By_Mode(projection); Update_Camera_Frusta_QP(projection);
    const float transform[12]{1,0,0,1,0,1,0,0.5f,0,0,1,1};
    Copy_Block48_LS_Entry(camera,reinterpret_cast<const std::uint32_t*>(transform));
    if (scene->Camera!=camera) { if(scene->Camera) Chart_Reference_XD(scene->Camera,true); scene->Camera=camera; Chart_Reference_XD(camera,false); }
    const auto began=reimpl::original<std::uint64_t(*)(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uint8_t)>(0x14013ce10)(reinterpret_cast<std::uintptr_t>(*texture_global),reinterpret_cast<std::uintptr_t>(*depth_global),1,1,1);
    if (static_cast<std::uint8_t>(began)) {
        Draw_All_Group_Members_UB(scene); End_Scene_RW();
        auto* resource=reimpl::original<void*(*)(void*)>(0x14013d250)(*texture_global);
        resource=Copy_Texture_For_Format_PS(resource,0);
        auto* block=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x20);
        auto* image=block ? TextureClass_Construct_OZ(block,resource) : nullptr;
        if (image) Chart_Reference_XD(image,false);
        game_stl::String name; game_stl::Construct_Empty(&name);
        Assign_String_TA(&name,"IDC_DATA_CHART_IMAGE",20);
        float white[4];
        auto* color=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
        engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112a8),&name,image,color,0,1);

        game_stl::Tidy(&name);
        if (image) Chart_Reference_XD(image,true);
    }
    for (auto** i=primitives.First;i!=primitives.Last;++i) if(*i) Primitive_Reference_XD(*i,true);
    primitives.Last=primitives.First;
    for (auto* text:texts) if(text) Primitive_Reference_XD(text,true);
    Scene2dClass_Clear_Primitives_NV(scene);
    if (scene) {
        // Signature from call site 0x1400997a3: rcx=scene, edx=1.
        reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(static_cast<void*>(scene)))[0])(scene,1);
    }
    Chart_Reference_XD(camera,true);
    Release_Cached_Raster_QJ(engine::text::Font_Manager(),font);
    if (*texture_global) { Chart_Reference_XD(*texture_global,true); *texture_global=nullptr; }
    if (*depth_global) { Chart_Reference_XD(*depth_global,true); *depth_global=nullptr; }
    if (primitives.First) {
        for (auto** i=primitives.First;i!=primitives.Last;++i) if(*i) Primitive_Reference_XD(*i,true);
        game_stl::Free_Storage(&primitives);
    }
    if (label.Capacity>7) game_stl::Deallocate_Bytes(label.Pointer,(label.Capacity+1)*2);
}
REIMPL_REPLACE(0x1400970b0, leaf::Refresh_Campaign_Chart_XD);
}
