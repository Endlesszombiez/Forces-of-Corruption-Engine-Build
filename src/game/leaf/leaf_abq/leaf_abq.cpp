#include "game/io/verbose_log.hpp"
#include "game/ai/decision_trace.hpp"
#include <chrono>
#include "game/video/playback.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/localization/database.hpp"
// Leaf group abq. Original names are unknown except where RTTI identifies them.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abq/leaf_api_abq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/collision/collision_common.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U8 = std::uint8_t;
using U64 = std::uint64_t;
template<class Fn> Fn Slot_ABQ(void* object, std::size_t index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}
struct Vector3_ABQ { float X, Y, Z; };
static_assert(sizeof(Vector3_ABQ)==0xc);
struct Vector3_Local_ABQ { Vector3_ABQ Value; U8 Tail[4]; };
static_assert(offsetof(Vector3_Local_ABQ,Value)==0 && sizeof(Vector3_Local_ABQ)==0x10);
static_assert(offsetof(Vector3_ABQ,X)==0 && offsetof(Vector3_ABQ,Y)==4 && offsetof(Vector3_ABQ,Z)==8);
// GameModeClass prefix and per-player orientation table, from 140722f78 and mode queries.
struct Mode_ABQ {
    void* VTable;
    U8 Pad08[8];
    I32 Frame;
    U8 Pad14[4];
    void* Objects;
    U8 Pad20[0x268];
    Vector3_ABQ* Orientations;
};
static_assert(offsetof(Mode_ABQ,VTable)==0);
static_assert(offsetof(Mode_ABQ,Frame)==0x10);
static_assert(offsetof(Mode_ABQ,Objects)==0x18);
static_assert(offsetof(Mode_ABQ,Orientations)==0x288);
Mode_ABQ* Current_Mode_ABQ() { return *engine::modes::Manager_Field<Mode_ABQ*,0x38>(); }
// signature from call sites 140287f53, 140288005, 140288110, 14028843a,
// 140722ea7, 14031f8b8 and 14031f908: only rcx receiver; eax is tested as mode.
// GameModeClass slot 28: Land 14018ceb0 returns 1, Space 14018cec0 returns 2,
// Galactic 14017d070 returns 0; none reads another argument register.
I32 Mode_Kind_ABQ() {
    auto* mode=Current_Mode_ABQ();
    return mode ? Slot_ABQ<I32(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<I32,0x1c>();
}
// signature from call sites 14031f990/14031f9e4/14031faf0: rcx only, al tested.
// GameModeClass slots 30/31 use 14017dc70 (true) and 14013b7d0 (false),
// swapped between tactical and Galactic modes; both return only al.
bool Mode_Is_Space_ABQ() {
    auto* mode=Current_Mode_ABQ();
    return mode && Slot_ABQ<bool(*)(void*)>(mode,30)(mode);
}
void* Control_ABQ(I32 id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
I32 Truncate_ABQ(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
void Free_Wide_ABQ(game_stl::WString& text) {
    if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}

float* Color_ABQ(float* out,I32 r,I32 g,I32 b,I32 a) {
    return engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(out,r,g,b,a);
}
// Tooltip grid, evidenced by 1403b0b30's vectors and sizing stores.
struct Grid_Cell_ABQ { I32 Column, Row; };
static_assert(sizeof(Grid_Cell_ABQ)==8);
static_assert(offsetof(Grid_Cell_ABQ,Column)==0 && offsetof(Grid_Cell_ABQ,Row)==4);
struct Tooltip_ABQ {
    U8 Pad00[0x10];
    void* Background;
    void* Border;
    U8 Pad20[0x30];
    DynamicVectorClass<void*> Images;
    DynamicVectorClass<Grid_Cell_ABQ> Cells;
    U8 Pad80[0x20];
    void* Scene;
    U8 PadA8[4];
    float Width, Height, Cell_Width, Cell_Height;
    U8 PadBC[4];
    void* Font;
};
static_assert(offsetof(Tooltip_ABQ,Background)==0x10 && offsetof(Tooltip_ABQ,Border)==0x18);
static_assert(offsetof(Tooltip_ABQ,Images)==0x50 && offsetof(Tooltip_ABQ,Cells)==0x68);
static_assert(offsetof(Tooltip_ABQ,Scene)==0xa0);
static_assert(offsetof(Tooltip_ABQ,Width)==0xac && offsetof(Tooltip_ABQ,Height)==0xb0);
static_assert(offsetof(Tooltip_ABQ,Cell_Width)==0xb4 && offsetof(Tooltip_ABQ,Cell_Height)==0xb8);
static_assert(offsetof(Tooltip_ABQ,Font)==0xc0);
struct Pause_UI_ABQ { U8 Pad00[0xffc]; float Height; U8 Pad1000[0x1968]; I32 Pending; };
static_assert(offsetof(Pause_UI_ABQ,Height)==0xffc && offsetof(Pause_UI_ABQ,Pending)==0x2968);
struct Planet_ABQ { U8 Pad00[0x58]; I32 Owner; };
static_assert(offsetof(Planet_ABQ,Owner)==0x58);
struct Planet_UI_ABQ { U8 Pad00[0x2150]; Planet_ABQ* Selected; };
static_assert(offsetof(Planet_UI_ABQ,Selected)==0x2150);
struct Player_Id_ABQ { U8 Pad00[0x48]; I32 Color_Index, Id; };
static_assert(offsetof(Player_Id_ABQ,Color_Index)==0x48 && offsetof(Player_Id_ABQ,Id)==0x4c);
}

namespace leaf {
bool Select_Previous_Planet_By_Owner_ABQ(void* self) {
    auto* ui=static_cast<Planet_UI_ABQ*>(self);
    if(ui->Selected) {
        auto* player=static_cast<Player_Id_ABQ*>(First_Player_With_Flag_OS(Current_Pointer(::players::Primary_Field<void>())));
        // ASSIGNMENT ruling: both tail targets return bool.
        if(ui->Selected->Owner==player->Id) return Select_Previous_Planet_ABM(self);
    }
    return Select_Previous_Owned_Planet_CQ(self);
}
REIMPL_REPLACE(0x1403cd410,leaf::Select_Previous_Planet_By_Owner_ABQ);

// AIDiagsNode vtable 1408a8a68, slot 6. Rule 15 and ASSIGNMENT: void.
void AIDiagsNode_Set_Text_ABQ(void* self,void* text,U8* handled) {
    *handled=0;
    void* manager=engine::ai::Get_Diagnostics_Manager();
    reimpl::original<void(*)(void*,void*,void*)>(0x140476600)(manager,self,text);
}
REIMPL_REPLACE(0x1405f61e0,leaf::AIDiagsNode_Set_Text_ABQ);

// Rule 15: only residual rax values, including the final Layout_Tooltip call.
void Add_Tooltip_Grid_Image_ABQ(void* self,const void* name,I32 row,I32 column,void* color,void* texture) {
    auto* ui=static_cast<Tooltip_ABQ*>(self);
    if(ui->Cell_Width==0.0f) {
        game_stl::WString probe;
        probe.Pointer=nullptr; probe.Size=0; probe.Capacity=7;
        Assign_Wide_Text_TC(&probe,L"W",1); // L"W"
        ui->Cell_Width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&probe),ui->Font,0);
        Free_Wide_ABQ(probe);
        ui->Cell_Height=Field_Over_Probe_Ratio(ui->Font,0,0);
    }
    void* image=nullptr;
    void* storage=game_stl::Game_New(0x90);
    if(texture) {
        if(storage) image=Construct_Texture_Rect_OW(storage,0.0f,0.0f,ui->Cell_Width,ui->Cell_Height,texture);
    } else if(storage) {
        image=Construct_Pixel_Texture_Rect_TT(storage,0.0f,0.0f,ui->Cell_Width,ui->Cell_Height,static_cast<const game_stl::String*>(name)->c_str());
    }
    // signature from call site 1403b0ca3: rcx image, rdx incoming fifth argument.
    Slot_ABQ<void(*)(void*,void*)>(image,5)(image,color);
    if(void* scene=engine::ui::Tooltip_Scene_For(self))engine::ui::Append_UI_Primitive(scene,image);
    auto capacity=ui->Images.VectorMax;
    if(ui->Images.ActiveCount>=capacity) Resize_Pointer_Vector_BV(&ui->Images,static_cast<U32>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    ui->Images.Vector[ui->Images.ActiveCount]=image;
    ++ui->Images.ActiveCount;
    const Grid_Cell_ABQ cell{column,row};
    capacity=ui->Cells.VectorMax;
    if(ui->Cells.ActiveCount>=capacity) Resize_Pointer_Vector_BV(&ui->Cells,static_cast<U32>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    ui->Cells.Vector[ui->Cells.ActiveCount]=cell;
    ++ui->Cells.ActiveCount;
    const float width=static_cast<float>(static_cast<I32>(static_cast<U32>(column)+1u))*ui->Cell_Width;
    if(width>ui->Width) ui->Width=static_cast<float>(static_cast<I32>(static_cast<U32>(column)+1u))*ui->Cell_Width;
    const float height=static_cast<float>(row)*ui->Cell_Height;
    if(height>ui->Height) ui->Height=static_cast<float>(row)*ui->Cell_Height;
    const float margin=(0x1.cac084p-9f); // 0.0035f, verified .rdata.
    // ASSIGNMENT ruling at 1403b0dfe: slot 4 takes rcx,xmm1,xmm2.
    Slot_ABQ<void(*)(void*,float,float)>(ui->Border,4)(ui->Border,(ui->Width+margin)+margin,(ui->Height+margin)+margin);
    // signature from call site 1403b0e28: rcx,xmm1,xmm2, same slot 4.
    Slot_ABQ<void(*)(void*,float,float)>(ui->Background,4)(ui->Background,(ui->Width+margin)+margin,(ui->Height+margin)+margin);
    Layout_Tooltip_PU(self);
}
REIMPL_REPLACE(0x1403b0b30,leaf::Add_Tooltip_Grid_Image_ABQ);

void Apply_Pending_Pause_UI_ABQ(void* self) {
    auto* ui=static_cast<Pause_UI_ABQ*>(self);
    if(ui->Pending==0 || leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    if(Mode_Kind_ABQ()==0 && *engine::modes::Manager_Field<I32,0x2c>()>0) return;
    if(ui->Pending==2) Reset_Mode_Button_Color_PG(self);
    ui->Pending=0;
    if(Mode_Kind_ABQ()==0) reimpl::original<I32(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
    else if(*engine::simulation::Synchronizer_Field<U8,0xb0b0>()==0) {
        *engine::simulation::Synchronizer_Field<U8,0xb0b0>()=1;
        *engine::simulation::Synchronizer_Field<U8,0xb0b5>()=0;
    }
    Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),1);
    Call_Pending_Handles(audio::Primary_Audio_Field<void,0x490>());
    Stop_Finished_Voice_Slots(audio::Primary_Audio_Field<void,0x68>());
    Pause_Streams_Nested_CB(audio::Primary_Audio_Field<void,0xf40>());
    Increment_Enabled_Counter_RV(audio::Speech_Field<void,0x0>());
    Increment_Enabled_Counter_RV(static_cast<void*>(&audio::Weather_Audio()));
    void* widget=Control_ABQ(Mode_Is_Space_ABQ()?0x26d:0x26a);
    if(widget) {
        // signature from call site 14031f9ce: rcx,edx=0,r8b=1,xmm3=.5,stack dword=3.
        Slot_ABQ<void(*)(void*,U32,U8,float,U32)>(widget,36)(widget,0,1,0.5f,3);
    }
    widget=Control_ABQ(Mode_Is_Space_ABQ()?0x26c:0x26b);
    if(widget) {
        // signature from call site 14031fa10: rcx,dl=1 (r8 is vtable scratch).
        Slot_ABQ<void(*)(void*,U8)>(widget,16)(widget,1);
        float color[8]; // Original local occupies rbp-30..-10; constructor writes 16 bytes.
        Color_ABQ(color,128,128,128,255);
        // signature from call site 14031fa3d: rcx,rdx=&color.
        Slot_ABQ<void(*)(void*,const void*)>(widget,2)(widget,color);

    }
    Vector3_Local_ABQ position; // rbp-10..0; the unwritten fourth dword stays unwritten.
    position.Value.X=0.0f; position.Value.Y=ui->Height/2.0f; position.Value.Z=0.0f;
    widget=Control_ABQ(0x2ab);
    if(widget && leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))) {
        // signature from call sites 14031fa8e/14031fa9d: rcx,edx=0; r8 is vtable scratch.
        Slot_ABQ<void(*)(void*,U32)>(widget,16)(widget,0);
        Slot_ABQ<void(*)(void*,U32)>(widget,15)(widget,0);
        float scale[8]; scale[0]=1.0f; scale[1]=1.0f; scale[2]=1.0f;
        // signature from call site 14031fac4: rcx,rdx=&position,r8=&scale.
        Slot_ABQ<void(*)(void*,const void*,const void*)>(widget,25)(widget,&position,scale);
        Restart_Slot_Animation_RU(0x2ab,0,0,0); // Fifth stack byte in original is unused by the callee.
        if(Mode_Is_Space_ABQ()) reimpl::original<void(*)(I32)>(0x140347c70)(0x2ab);
    }
    widget=Control_ABQ(0x2ac);
    if(widget) {
        game_stl::WString text;
        text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_GAME_PAUSED",&text);
        // signature from call site 14031fb51: rcx,rdx=&text,r8b=1,r9d=0.
        Slot_ABQ<void(*)(void*,const void*,U8,U32)>(widget,41)(widget,&text,1,0);
        const U8 alpha=static_cast<U8>(Truncate_ABQ(*engine::config::Game_Constants_Field<float,0x540>()*255.0f));
        const U32 green=static_cast<U8>(Truncate_ABQ(*engine::config::Game_Constants_Field<float,0x538>()*255.0f));
        const I32 blue=Truncate_ABQ(*engine::config::Game_Constants_Field<float,0x53c>()*255.0f);
        const I32 red=Truncate_ABQ(*engine::config::Game_Constants_Field<float,0x534>()*255.0f);
        // ASSIGNMENT ruling at 14031fbb6: integer colors, xmm2=255 is a multiplier.
        Slot_ABQ<void(*)(void*,I32,U32,I32,U8,U8)>(widget,37)(widget,red,green,blue,alpha,1);
        Free_Wide_ABQ(text);
    }
    widget=Control_ABQ(0x2ad);
    if(widget) {
        game_stl::WString text;
        text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_BUTTON_RESUME_GAME",&text);
        // signature from call site 14031fc4a: rcx,rdx=&text,r8b=1,r9d=0.
        Slot_ABQ<void(*)(void*,const void*,U8,U32)>(widget,41)(widget,&text,1,0);
        // Slot is loaded before the direct call, as at 14031fc51.
        auto set_image=Slot_ABQ<void(*)(void*,const char*)>(widget,23);
        const char* image=reimpl::original<const char*(*)(const U8*,U32)>(0x14034c5e0)(static_cast<const U8*>(widget),0);
        // signature from call site 14031fc64: rcx,rdx=result of 14034c5e0.
        set_image(widget,image);
        Free_Wide_ABQ(text);
    }
}
REIMPL_REPLACE(0x14031f870,leaf::Apply_Pending_Pause_UI_ABQ);
} // namespace leaf

namespace {
// PlayerClass update fields, from 140287e70. Type/event names describe their use.
struct Player_Type_ABQ {
    U8 Pad00[0x700]; void* Population_Sound;
    U8 Pad708[8]; void* Capacity_Sound;
    U8 Pad718[0x1b88]; void* Unlock_Sound;
    U8 Pad22A8[0xcd0]; void* Notice_Voice;
};
static_assert(offsetof(Player_Type_ABQ,Population_Sound)==0x700);
static_assert(offsetof(Player_Type_ABQ,Capacity_Sound)==0x710);
static_assert(offsetof(Player_Type_ABQ,Unlock_Sound)==0x22a0);
static_assert(offsetof(Player_Type_ABQ,Notice_Voice)==0x2f78);
// AIPlayerClass RTTI at 1408761f8; constructor 1404af810 writes r8 at +30.
struct AI_Player_ABQ { void* VTable; U8 Pad08[0x28]; void* Context; };
static_assert(offsetof(AI_Player_ABQ,VTable)==0 && offsetof(AI_Player_ABQ,Context)==0x30);
struct Statistics_ABQ { I32 Frame; float Credits; I32 Fleets; I32 Resource; float Fleet_Size; };
static_assert(sizeof(Statistics_ABQ)==0x14);
struct Statistics_Local_ABQ { Statistics_ABQ Value; U8 Tail[4]; };
static_assert(offsetof(Statistics_Local_ABQ,Value)==0 && sizeof(Statistics_Local_ABQ)==0x18);
static_assert(offsetof(Statistics_ABQ,Frame)==0 && offsetof(Statistics_ABQ,Credits)==4);
static_assert(offsetof(Statistics_ABQ,Fleets)==8 && offsetof(Statistics_ABQ,Resource)==0xc && offsetof(Statistics_ABQ,Fleet_Size)==0x10);
struct Player_ABQ {
    U8 Pad00[0x48]; I32 Color_Index, Id;
    U8 Pad50[0x10]; U8 Local; U8 Pad61; U8 Show_Notices; U8 Pad63[5];
    Player_Type_ABQ* Type;
    float Credits; U8 Pad74[0x10]; I32 Resource;
    U8 Pad88[0x220]; DynamicVectorClass<void*> Unlocks;
    DynamicVectorClass<void*> Available_Unlocks;
    DynamicVectorClass<void*> Pending_Unlocks;
    leaf_h::IntSpan Unlock_Timer; U8 Unlock_Active;
    U8 Pad2F9[0x67]; AI_Player_ABQ* AI;
    U8 Pad368[0x38]; void* Production;
    U8 Pad3A8[0x20]; game_stl::Vector<Statistics_ABQ> Statistics;
    I32 Notice_Frame[3]; I32 Notice_Index[3]; U8 Notice_Enabled[3]; U8 Pad3FB;
    I32 Last_Population; U8 Capacity_Exceeded;
};
static_assert(offsetof(Player_ABQ,Color_Index)==0x48 && offsetof(Player_ABQ,Id)==0x4c);
static_assert(offsetof(Player_ABQ,Local)==0x60 && offsetof(Player_ABQ,Show_Notices)==0x62);
static_assert(offsetof(Player_ABQ,Type)==0x68 && offsetof(Player_ABQ,Credits)==0x70 && offsetof(Player_ABQ,Resource)==0x84);
static_assert(offsetof(Player_ABQ,Unlocks)==0x2a8 && offsetof(Player_ABQ,Available_Unlocks)==0x2c0 && offsetof(Player_ABQ,Pending_Unlocks)==0x2d8);
static_assert(offsetof(Player_ABQ,Unlock_Timer)==0x2f0 && offsetof(Player_ABQ,Unlock_Active)==0x2f8);
static_assert(offsetof(Player_ABQ,AI)==0x360 && offsetof(Player_ABQ,Production)==0x3a0);
static_assert(offsetof(Player_ABQ,Statistics)==0x3c8);
static_assert(offsetof(Player_ABQ,Notice_Frame)==0x3e0 && offsetof(Player_ABQ,Notice_Index)==0x3ec && offsetof(Player_ABQ,Notice_Enabled)==0x3f8);
static_assert(offsetof(Player_ABQ,Last_Population)==0x3fc && offsetof(Player_ABQ,Capacity_Exceeded)==0x400);
struct Controller_Owner_ABQ { U8 Pad00[0x38]; void* Controller; };
static_assert(offsetof(Controller_Owner_ABQ,Controller)==0x38);
struct AI_Child_ABQ { U8 Pad00[0x50]; Controller_Owner_ABQ* Owner; };
static_assert(offsetof(AI_Child_ABQ,Owner)==0x50);
// Intrusive fleet list: sentinel is the record's +8 subobject; next is link+8.
struct Fleet_ABQ { U8 Pad00[0x18]; U8 List_Link[0x18]; U8 Pad30[0x305]; U8 Kind; };
static_assert(offsetof(Fleet_ABQ,List_Link)==0x18 && offsetof(Fleet_ABQ,Kind)==0x335);
struct Fleet_Link_ABQ { void* Previous; Fleet_Link_ABQ* Next; U64 Unknown10; void* Object_Link; };
static_assert(offsetof(Fleet_Link_ABQ,Next)==8 && offsetof(Fleet_Link_ABQ,Object_Link)==0x18);
struct Fleet_Record_ABQ { U64 Unknown00; Fleet_Link_ABQ Sentinel; };
static_assert(offsetof(Fleet_Record_ABQ,Sentinel)==8);
void Append_Statistics_ABQ(game_stl::Vector<Statistics_ABQ>& values,const Statistics_ABQ& value) {
    if(values.Last!=values.End) { *values.Last=value; ++values.Last; }
    else leaf::Insert_Record20_Reallocate_SS(&values,values.Last,&value);
}
I32 Average_ABQ(I32 a,I32 b) { return static_cast<I32>(static_cast<U32>(a)+static_cast<U32>(b))/2; }
}

namespace leaf {
// Rule 15: the update returns only residual rax values.
void Update_Player_State_ABQ(void* self) {
    auto* player=static_cast<Player_ABQ*>(self);
    const bool trace = engine::verbose::Enabled();
    const auto start = trace ? std::chrono::steady_clock::now() : std::chrono::steady_clock::time_point{};
    if(engine::ai::Trace_Decisions())
        std::fprintf(stderr,"AI trace player=%d credits=%.9g rng=%u\n",player->Id,double(player->Credits),engine::simulation::Random_State());
    if(player->AI) {
        if(player->AI->Context==nullptr) {
            // signature from call site 140287ea6: slot 0 deleting destructor, rcx,edx=1.
            Slot_ABQ<void*(*)(void*,U32)>(player->AI,0)(player->AI,1);
            player->AI=nullptr;
        } else leaf::Call_Slot3_Of_Matching_Element_EG(player->AI);
    }
    const auto ai_done = trace ? std::chrono::steady_clock::now() : start;
    if(player->Production) Update_Production_Queues_ZW(player->Production);
    if (trace) {
        using namespace std::chrono;
        const auto end = steady_clock::now();
        if (end-start >= milliseconds(10))
            engine::verbose::Log("slow player", "id=%d ai_us=%lld production_us=%lld", player->Id,
                duration_cast<microseconds>(ai_done-start).count(), duration_cast<microseconds>(end-ai_done).count());
    }
    if(player->Unlock_Active) {
        if(leaf_h::Span_Sum_Within_Global_Limit(&player->Unlock_Timer)) {
            if(player->Pending_Unlocks.ActiveCount==0) {
                Assign_Pointer_Vector_BP(&player->Pending_Unlocks,&player->Unlocks);
                if(Mode_Kind_ABQ()==1) {
                    for(I32 i=0;i<player->Pending_Unlocks.ActiveCount;++i) {
                        void* unlock=player->Pending_Unlocks.Vector[i];
                        const I32 capacity=player->Available_Unlocks.VectorMax;
                        if(player->Available_Unlocks.ActiveCount>=capacity) Resize_Pointer_Vector_BV(&player->Available_Unlocks,static_cast<U32>(capacity+(capacity/10<10?10:capacity/10)),0,1);
                        player->Available_Unlocks.Vector[player->Available_Unlocks.ActiveCount]=unlock;
                        ++player->Available_Unlocks.ActiveCount;
                        if(player->AI) {
                            void* ai=player->AI;
                            auto* mode=Current_Mode_ABQ();
                            I32 kind;
                            if(mode) { kind=Slot_ABQ<I32(*)(void*)>(mode,28)(mode); ai=player->AI; }
                            else kind=*engine::modes::Manager_Field<I32,0x1c>();
                            auto* child=static_cast<AI_Child_ABQ*>(Find_Current_Global_Child_ST(ai,kind));
                            if(child && child->Owner && child->Owner->Controller) {
                                Push_Value_Vector_88_AF(child->Owner->Controller,static_cast<U32>(player->Available_Unlocks.ActiveCount)-1u,0);
                            }
                        }
                        if(Current_Pointer(::players::Primary_Field<void>())==self) {
                            Flash_Command_Component_By_Id(engine::ui::Command_Bar_At<void,0x140b27f60>(),0xe7,0,-1.0f,*engine::config::Game_Constants_Field<U32,0x1248>(),nullptr);
                        }
                    }
                }
                if(player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
                    Show_Stored_UI_Component_LY(engine::ui::Command_Bar_At<void,0x140b27f60>());
                    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),player->Type->Unlock_Sound,0.0f,0,0);
                }
            }
            player->Unlock_Active=0;
        } else if(player->Local) {
            const float progress=reimpl::original<float(*)(void*)>(0x1404ad2a0)(&player->Unlock_Timer);
            Set_Command_Widget_Value_ZE(engine::ui::Command_Bar_At<void,0x140b27f60>(),progress,0,0);
        }
    }
    if(Mode_Kind_ABQ()==0) {
        auto* mode=Current_Mode_ABQ(); // Original reloads after the virtual mode query.
        const I32 frame=mode?mode->Frame:0;
        if(frame%30==0 || frame<3) {
            const auto stats_start=trace ? std::chrono::steady_clock::now() : start;
            Statistics_Local_ABQ local; auto& record=local.Value;
            record.Frame=frame; record.Credits=player->Credits; record.Resource=player->Resource;
            auto* fleets=static_cast<Fleet_Record_ABQ*>(Record72_At_Index_Entry(mode->Objects,player->Id));
            record.Fleets=0; record.Fleet_Size=0.0f;
            for(auto* link=fleets->Sentinel.Next;link!=&fleets->Sentinel;link=link->Next) {
                auto* fleet=link->Object_Link ? reinterpret_cast<Fleet_ABQ*>(static_cast<U8*>(link->Object_Link)-offsetof(Fleet_ABQ,List_Link)) : nullptr;
                if(fleet) {
                    if(fleet->Kind!=0xff) ++record.Fleets;
                    const float first=Get_Fleet_Size_VO(fleet,1);
                    const float second=Get_Fleet_Size_VO(fleet,0);
                    record.Fleet_Size+=second+first;
                }
            }
            if(engine::ai::Trace_Decisions())
                std::fprintf(stderr,"AI trace stats frame=%d fleets=%d size=%.9g\n",frame,record.Fleets,double(record.Fleet_Size));
            Append_Statistics_ABQ(player->Statistics,record);
            if(trace) {
                const auto us=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-stats_start).count();
                if(us>=1000) engine::verbose::Log("fleet statistics","player=%d frame=%d fleets=%d elapsed_us=%lld",player->Id,frame,record.Fleets,us);
            }
        }
        const U32 count=static_cast<U32>(player->Statistics.Last-player->Statistics.First);
        if(count>=100 && (count&1)==0) {
            game_stl::Vector<Statistics_ABQ> reduced{nullptr,nullptr,nullptr};
            for(U32 i=0;i<count;i+=2) {
                auto* data=player->Statistics.First;
                Statistics_Local_ABQ local; auto& record=local.Value;
                const float credits=data[i].Credits+data[i+1].Credits;
                const float fleet_size=data[i].Fleet_Size+data[i+1].Fleet_Size;
                record.Frame=Average_ABQ(data[i].Frame,data[i+1].Frame);
                record.Fleets=Average_ABQ(data[i].Fleets,data[i+1].Fleets);
                record.Resource=Average_ABQ(data[i].Resource,data[i+1].Resource);
                record.Credits=credits/2.0f; record.Fleet_Size=fleet_size/2.0f;
                Append_Statistics_ABQ(reduced,record);
            }
            auto* old_data=player->Statistics.First;
            auto* old_end=player->Statistics.End;
            player->Statistics.First=reduced.First;
            player->Statistics.End=reduced.End;
            player->Statistics.Last=reduced.Last;
            if(old_data) game_stl::Deallocate_Bytes(old_data,static_cast<U64>(old_end-old_data)*sizeof(Statistics_ABQ));
        }
    }
    if(player->Local && player->Show_Notices && ModeManager_Has_Galactic_Parent_MS(engine::modes::Manager_Field<void,0x0>()) && player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        auto* mode=Current_Mode_ABQ();
        I32 kind,frame;
        if(mode) { frame=mode->Frame; kind=Slot_ABQ<I32(*)(void*)>(mode,28)(mode); }
        else { kind=*engine::modes::Manager_Field<I32,0x1c>(); frame=0; }
        if(kind!=-1 && player->Notice_Enabled[kind] && frame>=player->Notice_Frame[kind]) {
            const void* source=Guarded_Record32_KK(player->Type,static_cast<U32>(kind),player->Notice_Index[kind]);
            game_stl::String text;
            Copy_String_Construct(&text,source);
            auto* type=player->Type;
            float color[6]; // rbp-39..-21, constructor writes 16 bytes.
            float* rgba=Color_ABQ(color,0,193,91,255);
            void* localized=Find_Localized_Name_UQ(localization::Master_As<void>(),&text,1);
            Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),localized,rgba,0,type->Notice_Voice);

            const float wait=static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>()) * *engine::config::Game_Constants_Field<float,0x11e38>();
            ++player->Notice_Index[kind];
            player->Notice_Frame[kind]=static_cast<I32>(static_cast<U32>(Truncate_ABQ(wait+0.5f))+static_cast<U32>(frame));
            // ASSIGNMENT ruling: edx is explicitly reloaded from r15d at 1402884f3.
            const I32 notice_count=static_cast<I32>(reimpl::original<std::int64_t(*)(void*,U32)>(0x14033e2e0)(player->Type,static_cast<U32>(kind)));
            if(player->Notice_Index[kind]>=notice_count) player->Notice_Index[kind]=0;
            if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
        }
    }
    const I32 id=player->Id;
    if(id!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return;
    auto* mode=Current_Mode_ABQ();
    if(!mode || !mode->Objects) return;
    void* objects=mode->Objects;
    // signature from call site 1402885b2: rcx receiver, al compared exactly with 1.
    if(Slot_ABQ<U8(*)(void*)>(mode,31)(mode)==1) {
        const I32 population=Sum_Player_Production_PC(objects,id,1);
        if(player->Last_Population>0 && population>player->Last_Population && population>=Count_Player_Population_OW(objects,id)) {
            if(void* sound=player->Type->Population_Sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        }
        player->Last_Population=population;
    } else {
        // signature from call site 140288620: rcx receiver, al compared exactly with 1.
        if(Slot_ABQ<U8(*)(void*)>(mode,30)(mode)==1) {
            const bool exceeded=!Has_Population_Headroom_PE(objects,id,nullptr);
            if(player->Capacity_Exceeded==0 && exceeded) {
                if(void* sound=player->Type->Capacity_Sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
            }
            player->Capacity_Exceeded=static_cast<U8>(exceeded);
        }
    }
}
REIMPL_REPLACE(0x140287e70,leaf::Update_Player_State_ABQ);
} // namespace leaf

namespace {
// Reinforcement task prefix; positions and queue cursors are read by 140722e80.
struct Reinforcement_Task_ABQ {
    U8 Pad00[0x30]; U8 Signal_Listener[0x20];
    I32* Queue_Begin; I32* Queue_End; U8 Pad60[8];
    Vector3_ABQ Origin; U8 Pad74[4]; I32 Placed; float Radius;
    U32 Player; U8 Find_Position;
};
static_assert(offsetof(Reinforcement_Task_ABQ,Signal_Listener)==0x30);
static_assert(offsetof(Reinforcement_Task_ABQ,Queue_Begin)==0x50 && offsetof(Reinforcement_Task_ABQ,Queue_End)==0x58);
static_assert(offsetof(Reinforcement_Task_ABQ,Origin)==0x68 && offsetof(Reinforcement_Task_ABQ,Placed)==0x78);
static_assert(offsetof(Reinforcement_Task_ABQ,Radius)==0x7c && offsetof(Reinforcement_Task_ABQ,Player)==0x80 && offsetof(Reinforcement_Task_ABQ,Find_Position)==0x84);
struct Placement_Bounds_ABQ { Vector3_ABQ Center, Extent; U8 Pad18[8]; };
static_assert(offsetof(Placement_Bounds_ABQ,Center)==0 && offsetof(Placement_Bounds_ABQ,Extent)==0xc);
static_assert(sizeof(Placement_Bounds_ABQ)==0x20); // rsp+40..60; slot writes through +14.
struct Persistent_Mode_ABQ { U8 Pad00[0x40]; U8 Units_Map[0x40]; };
static_assert(offsetof(Persistent_Mode_ABQ,Units_Map)==0x40);
struct Persistent_Node_ABQ { U8 Pad00[0x20]; I32* Ids; };
static_assert(offsetof(Persistent_Node_ABQ,Ids)==0x20);
struct Persistent_Result_ABQ { Persistent_Node_ABQ* Node; U8 Tail[0x18]; };
static_assert(offsetof(Persistent_Result_ABQ,Node)==0 && sizeof(Persistent_Result_ABQ)==0x20);
struct Placed_Object_ABQ { U8 Pad00[0x38]; U8 Signal_Generator[0x20]; I32 Owner; };
static_assert(offsetof(Placed_Object_ABQ,Signal_Generator)==0x38 && offsetof(Placed_Object_ABQ,Owner)==0x58);
struct Script_Type_ABQ { void* Unknown00; Script_Type_ABQ* Parent; };
static_assert(offsetof(Script_Type_ABQ,Parent)==8);
bool Use_Trig_ABQ(float angle) {
    U32 bits; std::memcpy(&bits,&angle,sizeof(bits));
    return (bits&0x7f800000u)>0x1d000000u;
}
float Clamp_Placement_ABQ(float center,float extent,float value) {
    const float lower=center-extent;
    if(lower>value) return lower;
    // MINSS selects its second operand for equality and unordered comparisons.
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(center+extent),_mm_set_ss(value)));
}
}
namespace leaf {
// Rule 15: no deliberate return value.
void Place_Next_Reinforcement_ABQ(void* self) {
    auto* task=static_cast<Reinforcement_Task_ABQ*>(self);
    I32 kind=Mode_Kind_ABQ();
    auto* mode=Current_Mode_ABQ();
    if(kind!=2 || !mode) return;
    auto* player=static_cast<Player_ABQ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<I32>(task->Player)));
    if(!player) return;
    void* type=Resolve_Indexed_Object_Type_RG(Current_Mode_ABQ()->Objects,task->Queue_End[-1],task->Player);
    if(!type) { --task->Queue_End; return; }
    if(task->Find_Position && !Has_Population_Headroom_PE(Current_Mode_ABQ()->Objects,static_cast<I32>(task->Player),type)) return;
    // .rdata constants: pi at 1408007dc, two at 1408007d4, 360 at 1408007f4.
    const float orientation=mode->Orientations[player->Color_Index].Z;
    const float pi=(0x1.921fb6p+1f);
    const float two=(2.0f);
    const float full_circle=(360.0f);
    float angle=pi*two; angle/=full_circle; angle*=orientation;
    // These first two calls deliberately discard their results in the original.
    if(Use_Trig_ABQ(angle)) foundation::Sine(angle);
    if(Use_Trig_ABQ(angle)) foundation::Cosine(angle);
    const float radius_step=(500.0f); // 500.
    Vector3_Local_ABQ position_storage; // rsp+30..40, including the unwritten fourth dword.
    auto& position=position_storage.Value;
    if(!task->Find_Position) {
        position=task->Origin;
        task->Radius+=radius_step;
    } else {
        angle=pi*two; angle/=full_circle; angle*=orientation;
        float y_direction=Use_Trig_ABQ(angle)?foundation::Sine(angle):angle;
        float x_direction=Use_Trig_ABQ(angle)?foundation::Cosine(angle):1.0f;
        y_direction=-y_direction; x_direction=-x_direction;
        Placement_Bounds_ABQ bounds;
        // GameModeClass slot 65 Get_Bounds: Land 1403b8150 and Space 1404d77e0
        // read rcx/rdx, write six floats, return rdx (unused here).
        Slot_ABQ<void*(*)(void*,void*)>(mode,65)(mode,&bounds);
        const float negative_zero=(-0.0f);
        const float sectors=(10.0f); // 10.
        const float circle=pi*two;
        I32 attempt=0;
        bool found=false;
        do {
            const float radius=task->Radius;
            const float x=x_direction*radius+task->Origin.X;
            const float y=y_direction*radius+task->Origin.Y;
            position.Z=radius*negative_zero+task->Origin.Z;
            position.X=Clamp_Placement_ABQ(bounds.Center.X,bounds.Extent.X,x);
            position.Y=Clamp_Placement_ABQ(bounds.Center.Y,bounds.Extent.Y,y);
            // ASSIGNMENT ruling at 1407231dd: slot 80 uses integer r9=type;
            // xmm3 is a temporary. rcx,edx,r8,r9, stack byte 0, stack byte 1.
            if(Slot_ABQ<bool(*)(void*,I32,const void*,void*,U8,U8)>(mode,80)(mode,player->Id,&position,type,0,1)) { found=true; break; }
            if(task->Radius==0.0f) break; // NaN continues, as ucomiss/jp in the original.
            const float step=circle/sectors;
            const float cosine=Use_Trig_ABQ(step)?foundation::Cosine(step):1.0f;
            const float sine=Use_Trig_ABQ(step)?foundation::Sine(step):step;
            const float y_sine=y_direction*sine;
            const float x_cosine=x_direction*cosine;
            const float x_sine=x_direction*sine;
            const float y_cosine=y_direction*cosine;
            ++attempt;
            x_direction=x_cosine-y_sine;
            y_direction=x_sine+y_cosine;
        } while(attempt<10);
        if(!found) { task->Radius+=radius_step; return; }
    }
    I32 id=task->Queue_End[-1];
    if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        auto* persistent=static_cast<Persistent_Mode_ABQ*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),mode));
        if(!persistent) return;
        const U32 key=task->Player;
        I32* queue_end=task->Queue_End;
        Persistent_Result_ABQ result;
        auto* inserted=static_cast<Persistent_Result_ABQ*>(Insert_Persistent_Units_QP(&persistent->Units_Map,&result,&key));
        id=inserted->Node->Ids[queue_end[-1]];
    }
    auto* object=static_cast<Placed_Object_ABQ*>(Place_Reinforcement_Group_AAI(Current_Mode_ABQ()->Objects,id,&position.X,task->Player));
    if(!object) return;
    void* script=static_cast<engine::lua::Space_Reinforcement_Status*>(self)->Source;
    bool suppress_ai=false;
    if(script) {
        // signature from call site 140723352: rcx receiver, rdx is vtable scratch;
        // full rax is consumed as the type-chain head.
        auto* node=Slot_ABQ<Script_Type_ABQ*(*)(void*)>(script,4)(script);
        for(;node;node=node->Parent) {
            if(engine::lua::Type_Matches(node,0x140a441e0)) { suppress_ai=true; break; }
        }
    }
    if(!suppress_ai) {
        auto* owner=static_cast<Player_ABQ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
        if(owner->AI) {
            AI_Child_ABQ** child_slot;
            auto* result=static_cast<AI_Child_ABQ***>(Find_Element_Iterator_By_Key_Entry(owner->AI,&child_slot,reinterpret_cast<U64>(Current_Mode_ABQ())));
            auto* child=**result;
            if(child && child->Owner && child->Owner->Controller) {
                void* controller=child->Owner->Controller;
                // signature from call site 1407233c1: rcx controller, rdx placed object.
                Slot_ABQ<void(*)(void*,void*)>(controller,20)(controller,object);
            }
        }
    }
    void* dispatcher=engine::signals::Get_Dispatcher();
    // Original LEAs are exactly object+38 and task+30, the embedded signal members.
    Attach_Signal_If_Present_QP(dispatcher,&object->Signal_Generator,&task->Signal_Listener,0x19);
    ++task->Placed;
    --task->Queue_End;
    if(task->Queue_End-task->Queue_Begin!=0) {
        task->Radius=Any_Unrelated_Object_In_Radius_KL(mode,task->Player,&task->Origin.X)?two*radius_step:0.0f;
    }
}
REIMPL_REPLACE(0x140722e80,leaf::Place_Next_Reinforcement_ABQ);
} // namespace leaf
