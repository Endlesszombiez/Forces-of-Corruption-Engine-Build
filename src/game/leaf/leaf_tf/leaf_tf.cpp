#include "game/render/particle_slots.hpp"
#include "game/render/effect_history.hpp"
#include "game/render/window_state.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include <bit>
#include "game/leaf/leaf_fk/leaf_api_fk.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/net/broadcaster.hpp"
#include "game/maps/catalog.hpp"
#include "game/modes/world_callbacks.hpp"
namespace leaf {void Restore_Fog_Cell_Codes(void*,void*);}
#include "game/text/text_crawl.hpp"
#include "game/ui/listbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/render/particle_sampling.hpp"
#include "game/render/particle_random_scale.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/frame_control.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/color_conversion.hpp"
#include "game/foundation/scanning.hpp"
#include "game/render/hardware_capture.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/multisample_quality.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/random_hash.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <immintrin.h>

namespace {
// Original names unknown. Layouts below follow the named instruction offsets.
struct Flag44 { std::uint8_t Pad[0x44]; std::uint8_t Flag; };
static_assert(offsetof(Flag44,Flag)==0x44);
struct DeadObject { std::uint8_t Pad[0x166]; std::uint8_t Dead; };
static_assert(offsetof(DeadObject,Dead)==0x166);
struct DeadOwner { std::uint8_t Pad[0x30]; DeadObject* Object; };
static_assert(offsetof(DeadOwner,Object)==0x30);
struct BudgetPlan { std::uint8_t Pad[0x88]; void* Budget; };
static_assert(offsetof(BudgetPlan,Budget)==0x88);
struct BudgetCondition { std::uint8_t Pad[0x30]; std::uint8_t Income; std::uint8_t Pad31[7]; BudgetPlan* Plan; float Threshold; };
static_assert(offsetof(BudgetCondition,Income)==0x30);
static_assert(offsetof(BudgetCondition,Plan)==0x38);
static_assert(offsetof(BudgetCondition,Threshold)==0x40);
// LuaValue<bool,5>, vtable 0x140855a60, slots 0/1 are AddRef/Release
// (implementations 0x1401f92b0/0x1401f92c0); luascript::Push preserves all three calls.
void* Return_Bool_TF(luascript::LuaBool* value) {
    auto* table=luascript::Alloc_Lua_Table();
    luascript::Push(table,value);
    return table;
}
struct IdLoader { std::uint8_t Pad[0x28]; game_stl::Vector<std::uint32_t> Ids; std::uint32_t Value; };
static_assert(offsetof(IdLoader,Ids)==0x28);
static_assert(offsetof(IdLoader,Value)==0x40);
struct RenderRect { std::uint8_t Storage[0x90]; };
static_assert(sizeof(RenderRect)==0x90);
struct Record50 { game_stl::WString Text; float ColorA[4]; float ColorB[4]; std::uint32_t Value; std::uint32_t Pad; void* Object; };
static_assert(offsetof(Record50,Text)==0);
static_assert(offsetof(Record50,ColorA)==0x20);
static_assert(offsetof(Record50,ColorB)==0x30);
static_assert(offsetof(Record50,Value)==0x40);
static_assert(offsetof(Record50,Object)==0x48);
static_assert(sizeof(Record50)==0x50);
struct RenderChild { std::uint8_t Pad[8]; void* RenderVtable; std::uint8_t Pad10[0x88]; game_stl::Vector<Record50> Records; };
static_assert(offsetof(RenderChild,RenderVtable)==8);
static_assert(offsetof(RenderChild,Records)==0x98);
struct RenderOwner { std::uint8_t Pad[0xa8]; RenderChild** Children; std::uint8_t PadB0[0x40]; game_stl::Vector<RenderRect> Rects; std::uint8_t Member108[0x40]; std::uint8_t Member148[0x40]; std::uint8_t Active; std::uint8_t Pad189[0xf]; std::int32_t Count; };
static_assert(offsetof(RenderOwner,Children)==0xa8);
static_assert(offsetof(RenderOwner,Rects)==0xf0);
static_assert(offsetof(RenderOwner,Member108)==0x108);
static_assert(offsetof(RenderOwner,Member148)==0x148);
static_assert(offsetof(RenderOwner,Active)==0x188);
static_assert(offsetof(RenderOwner,Count)==0x198);
struct EffectDefaults { std::uint32_t Kind; float ColorA[4]; float ColorB[4]; std::uint32_t Value; game_stl::String Blend; std::uint32_t Enabled; std::uint32_t Pad4c; game_stl::String Line; game_stl::String Dot; };
static_assert(offsetof(EffectDefaults,ColorA)==4);
static_assert(offsetof(EffectDefaults,ColorB)==0x14);
static_assert(offsetof(EffectDefaults,Value)==0x24);
static_assert(offsetof(EffectDefaults,Blend)==0x28);
static_assert(offsetof(EffectDefaults,Enabled)==0x48);
static_assert(offsetof(EffectDefaults,Line)==0x50);
static_assert(offsetof(EffectDefaults,Dot)==0x70);
const std::string* Std_String_TF(const game_stl::String* s) { return reinterpret_cast<const std::string*>(s); }
void Assign_Text_TF(game_stl::String* s,const char* text,std::uint64_t length) { leaf::Assign_String_TA(s,text,length); }
void Heap_Text_TF(game_stl::String* s,std::uintptr_t text,std::uint64_t length) {
    s->Pointer=static_cast<char*>(game_stl::Game_New(32)); s->Size=length; s->Capacity=31;
    std::memcpy(s->Pointer,(engine::ui::Video_Options_Text(text)?engine::ui::Video_Options_Text(text):reimpl::at<const char>(text)),static_cast<std::size_t>(length)); s->Pointer[length]=0;
}
}
namespace leaf {
void Set_Object_Float34_TF(float value) {
    return reimpl::original<void(*)(float)>(0x140181bb0)(value);
}
REIMPL_REPLACE(0x14013eba0,leaf::Set_Object_Float34_TF);
void* Return_Flag44_TF(void* self) {
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    value->RefCount=0;engine::lua::Initialize_Bool_Header(value);
    // Preserve byte values other than 0/1, as the original mov cl does.
    *reinterpret_cast<std::uint8_t*>(&value->Value)=static_cast<Flag44*>(self)->Flag;
    return Return_Bool_TF(value);
}
REIMPL_REPLACE(0x14073ade0,leaf::Return_Flag44_TF);
void* Return_Object_Dead_TF(void* self) {
    auto* object=static_cast<DeadOwner*>(self)->Object;
    return luascript::Return_Variable(nullptr,luascript::New_Bool(!object || object->Dead!=0));
}
REIMPL_REPLACE(0x1406a6210,leaf::Return_Object_Dead_TF);
void* Return_Budget_Threshold_TF(void* self) {
    auto* s=static_cast<BudgetCondition*>(self);const auto income=s->Income;
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    const float amount=income ? reimpl::original<float(*)(void*)>(0x140692ca0)(s->Plan->Budget) : reimpl::original<float(*)(void*)>(0x140692cf0)(s->Plan->Budget);
    const bool result=amount-s->Threshold>=(-0x1.a36e2ep-14f);
    value->RefCount=0; engine::lua::Initialize_Bool_Header(value); value->Value=result;
    return Return_Bool_TF(value);
}
REIMPL_REPLACE(0x1406bd300,leaf::Return_Budget_Threshold_TF);
std::uint32_t Load_Id_List_TF(void* self,void*,void* input) {
    auto* s=static_cast<IdLoader*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    engine::modes::Queue_World_Callback({leaf::Restore_Fog_Cell_Codes,self});
    std::uint8_t success=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==1) {
            std::uint8_t ok=1; s->Ids.Last=s->Ids.First;
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==3) {
                    std::uint32_t value;
                    ok &= static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));
                    if(ok) { if(s->Ids.Last!=s->Ids.End) { *s->Ids.Last=value; ++s->Ids.Last; } else Insert_Dword_Reallocate_TA(&s->Ids,s->Ids.Last,&value); }
                }
                reader->Close_Micro_Chunk();
            }
            success &= ok;
        } else if(id==0) {
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==2) reader->Read(&s->Value,4,nullptr);
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1406a55b0,leaf::Load_Id_List_TF);
void* Initialize_Effect_Defaults_TF(void* self) {
    auto* s=static_cast<EffectDefaults*>(self);
    Float4_Set_One(s->ColorA); Float4_Set_One(s->ColorB);
    s->Blend.Pointer=nullptr; s->Blend.Size=0; s->Blend.Capacity=15;
    s->Line.Pointer=nullptr; s->Line.Size=0; s->Line.Capacity=15;
    s->Dot.Pointer=nullptr; s->Dot.Size=0; s->Dot.Capacity=15;
    s->Kind=2;
    engine::graphics::Store_Four_Floats(s->ColorA,0.5f,0.5f,0.5f,1.0f);
    engine::graphics::Store_Four_Floats(s->ColorB,0.5f,0.5f,0.5f,1.0f);
    s->Value=0;
    // Capacity was just initialized to 15, so the original's growth branch is unreachable.
    s->Blend.Size=8; std::memcpy(s->Blend.Buffer,"ADDITIVE",9);
    s->Enabled=1;
    try {
        Assign_Text_TF(&s->Dot,"w_galaxy_dot.tga",0x10);
        Assign_Text_TF(&s->Line,"W_galaxy_line_alpha.tga",0x17);
    } catch(...) {game_stl::Tidy(&s->Blend);game_stl::Tidy(&s->Dot);game_stl::Tidy(&s->Line);throw;}
    return self;
}
REIMPL_REPLACE(0x1405c20b0,leaf::Initialize_Effect_Defaults_TF);
void* Reset_Render_Children_TF(void* self) {return engine::ui::Reset_Listbox(self);}
REIMPL_REPLACE(0x1401d0fe0,leaf::Reset_Render_Children_TF);
}

namespace {
struct RenderListNode { void* Pad; RenderListNode* Next; void* Pad10; void* Value; };
static_assert(offsetof(RenderListNode,Next)==8);
static_assert(offsetof(RenderListNode,Value)==0x18);
struct RenderList { std::uint8_t Pad[0x180]; RenderListNode* First; std::uint8_t Pad188[0x18]; std::uint32_t Count; std::uint32_t Pad1a4; std::int32_t Index; std::uint32_t Pad1ac; RenderListNode* Current; };
static_assert(offsetof(RenderList,First)==0x180);
static_assert(offsetof(RenderList,Count)==0x1a0);
static_assert(offsetof(RenderList,Index)==0x1a8);
static_assert(offsetof(RenderList,Current)==0x1b0);
struct RibbonOwner { void* Pad; RenderList* List; };
static_assert(offsetof(RibbonOwner,List)==8);
struct RenderFlags { std::uint8_t Pad[0x1c]; std::uint32_t Flags; };
static_assert(offsetof(RenderFlags,Flags)==0x1c);
struct TimingType { std::uint8_t Pad[0x86c]; std::int32_t Count; std::uint8_t Pad870[0x69c]; std::uint32_t SpecialCount; };
static_assert(offsetof(TimingType,Count)==0x86c);
static_assert(offsetof(TimingType,SpecialCount)==0xf0c);
struct TimingPlan { std::uint8_t Pad[0xd0]; void* Choices; };
static_assert(offsetof(TimingPlan,Choices)==0xd0);
struct TimingComponent { std::uint8_t Pad[0x28]; TimingPlan* Plan; };
static_assert(offsetof(TimingComponent,Plan)==0x28);
struct TimingLinkTarget { std::uint8_t Pad[0x88]; void* Key; };
static_assert(offsetof(TimingLinkTarget,Key)==0x88);
struct TimingLink { std::uint8_t Pad[0xf0]; TimingLinkTarget* Target; };
static_assert(offsetof(TimingLink,Target)==0xf0);
struct TimingObject { std::uint8_t Pad[0x88]; TimingType* Type; std::uint8_t Pad90[0x10]; TimingLink* Link; std::uint8_t PadA8[0x20]; TimingComponent* Component; };
static_assert(offsetof(TimingObject,Type)==0x88);
static_assert(offsetof(TimingObject,Link)==0xa0);
static_assert(offsetof(TimingObject,Component)==0xc8);
struct TimingTree { void* Pad; RenderListNode Sentinel; };
static_assert(offsetof(TimingTree,Sentinel)==8);
struct TimingOwner { std::uint8_t Pad[0x40]; TimingTree* Tree; };
static_assert(offsetof(TimingOwner,Tree)==0x40);
struct TimingKey { std::uint8_t Pad[0x7c]; float Time; };
static_assert(offsetof(TimingKey,Time)==0x7c);
}
namespace leaf {
void Draw_Ribbon_List_TF(void* self,void* flags,void*) {
    if(static_cast<RenderFlags*>(flags)->Flags&6) return;
    auto* s=static_cast<RibbonOwner*>(self); const auto count=s->List->Count;
    for(std::uint32_t i=0;i<count;++i) {
        const std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
        Set_Matrix_And_Enable_SQ(identity);
        auto* list=s->List;
        if(i==static_cast<std::uint32_t>(list->Index)+1) { ++list->Index; list->Current=list->Current->Next; }
        else if(i!=static_cast<std::uint32_t>(list->Index)) {
            list->Current=list->First; list->Index=0;
            for(std::int32_t j=0;j<static_cast<std::int32_t>(i);++j) { list->Current=list->Current->Next; list->Index=j+1; }
        }
        auto* embedded=static_cast<std::uint8_t*>(list->Current->Value);
        void* object=embedded ? embedded-0x10 : nullptr;
        if(!static_cast<const engine::graphics::Terrain_Spline*>(object)->Height_Mode) Draw_Ribbon_TA(object);
    }
}
REIMPL_REPLACE(0x140190db0,leaf::Draw_Ribbon_List_TF);
float Maximum_Production_Time_TF(void* self,void* key) {
    if(!key) return (0x1.bc16d6p+59f);
    if(!Has_Positive_Count_SG(key)) return static_cast<TimingKey*>(key)->Time;
    auto* tree=static_cast<TimingOwner*>(self)->Tree;
    float ordinary=0.0f,planned=0.0f;
    for(auto* node=tree->Sentinel.Next;node!=&tree->Sentinel;node=node->Next) {
        auto* embedded=static_cast<std::uint8_t*>(node->Value);
        auto* object=embedded ? reinterpret_cast<TimingObject*>(embedded-0x40) : nullptr;
        if(!object || !object->Component || (object->Link && object->Link->Target->Key!=key)) continue;
        auto* plan=object->Component->Plan;
        if(plan) {
            auto* type=object->Type;
            const std::int32_t choice=type->Count>0 && (type->SpecialCount>0 || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1)) ? 0 : 1;
            void* selected=Pointer_Pair_At_38(plan->Choices,choice);
            float total=Sum_Production_Timing_TC(selected,0,object);
            total+=Slot2_Child_Or_Scaled_890(object->Type,plan);
            if(!(planned>total)) planned=total;
        } else {
            const float value=Slot2_Child_Or_Scaled_890(object->Type,nullptr);
            if(!(ordinary>value)) ordinary=value;
        }
    }
    return ordinary+planned;
}
REIMPL_REPLACE(0x140525200,leaf::Maximum_Production_Time_TF);
void Update_Video_Option_Controls_TF() {
    const char* description=engine::graphics::Selected_Adapter_Description();
    game_stl::String narrow; narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15;
    Assign_Text_TF(&narrow,description,std::strlen(description));
    game_stl::WString wide;
    Construct_Wide_From_UTF8_BP(&wide,Std_String_TF(&narrow)); game_stl::Tidy(&narrow);
    Heap_Text_TF(&narrow,0x140818c50,0x16);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow),&wide);
    game_stl::Tidy(&narrow);
    const bool gamma=static_cast<bool>(leaf::Is_Render_Windowed());
    const std::uintptr_t gamma_names[4]={0x140818bd8,0x140818c08,0x140818c20,0x140818c38};
    const std::uint64_t gamma_lengths[4]={0x10,0x16,0x14,0x15};
    for(int i=0;i<4;++i) {
        if(!gamma) Heap_Text_TF(&narrow,gamma_names[i],gamma_lengths[i]);
        else { narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15; Assign_Text_TF(&narrow,engine::ui::Video_Options_Text(gamma_names[i]),gamma_lengths[i]); }
        if(gamma) Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow));
        else Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow));
        game_stl::Tidy(&narrow);
    }
    for(int i=0;i<4;++i) {
        if(!gamma && i<2) Heap_Text_TF(&narrow,gamma_names[i],gamma_lengths[i]);
        else { narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15; Assign_Text_TF(&narrow,engine::ui::Video_Options_Text(gamma_names[i]),gamma_lengths[i]); }
        Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow),static_cast<std::uint8_t>(!gamma));
        game_stl::Tidy(&narrow);
    }
    if(engine::graphics::Multisample_Quality_Levels()<=1) {
        const std::uintptr_t names[4]={0x140818ba8,0x140818c68,0x140818c80,0x140818ca0};
        const std::uint64_t lengths[4]={0x15,0x15,0x19,0x19};
        for(int i=0;i<4;++i) {
            narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15; Assign_Text_TF(&narrow,engine::ui::Video_Options_Text(names[i]),lengths[i]);
            Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow)); game_stl::Tidy(&narrow);
        }
        for(int i=0;i<4;++i) {
            narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15; Assign_Text_TF(&narrow,engine::ui::Video_Options_Text(names[i]),lengths[i]);
            Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,Std_String_TF(&narrow),0); game_stl::Tidy(&narrow);
        }
    }
    game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x140128130,leaf::Update_Video_Option_Controls_TF);
}


namespace {
// Steam matchmaking context, interface at +0x20. GetLobbyData is slot 19.
struct SteamContext { std::uint8_t Pad[0x20]; void* Matchmaking; };
static_assert(offsetof(SteamContext,Matchmaking)==0x20);
struct LobbyInfo {
    std::uint8_t Pad[0x10]; game_stl::String Name; game_stl::String Password; std::uint8_t Pad50[0x20];
    game_stl::String Map; game_stl::String CustomMap; std::uint32_t GameType; std::uint32_t Crc; std::uint32_t Version; std::uint32_t PadBc;
    std::uint32_t MaxPlayers; std::uint32_t Players; std::uint32_t SaveSlot; std::uint8_t Passworded;
};
static_assert(offsetof(LobbyInfo,Name)==0x10);
static_assert(offsetof(LobbyInfo,Password)==0x30);
static_assert(offsetof(LobbyInfo,Map)==0x70);
static_assert(offsetof(LobbyInfo,CustomMap)==0x90);
static_assert(offsetof(LobbyInfo,GameType)==0xb0);
static_assert(offsetof(LobbyInfo,Crc)==0xb4);
static_assert(offsetof(LobbyInfo,Version)==0xb8);
static_assert(offsetof(LobbyInfo,MaxPlayers)==0xc0);
static_assert(offsetof(LobbyInfo,Players)==0xc4);
static_assert(offsetof(LobbyInfo,SaveSlot)==0xc8);
static_assert(offsetof(LobbyInfo,Passworded)==0xcc);

// Particle at stride 0x70, initialized by 0x140164690.
struct Particle {
    std::uint8_t Pad[0xc]; float Position[3]; float OriginalPosition[3]; std::uint8_t Pad24[0x18];
    float Angle; std::uint32_t Frame; float Lifetime; std::uint32_t Pad48; std::uint8_t Random[4]; float RandomOffset; float InverseLifetime;
    std::uint64_t State; std::uint8_t Pad60[0xc]; std::uint8_t Flip; std::uint8_t Flag;
};
static_assert(sizeof(Particle)==0x70);
static_assert(offsetof(Particle,Position)==0xc);
static_assert(offsetof(Particle,OriginalPosition)==0x18);
static_assert(offsetof(Particle,Angle)==0x3c);
static_assert(offsetof(Particle,Frame)==0x40);
static_assert(offsetof(Particle,Lifetime)==0x44);
static_assert(offsetof(Particle,Random)==0x4c);
static_assert(offsetof(Particle,RandomOffset)==0x50);
static_assert(offsetof(Particle,InverseLifetime)==0x54);
static_assert(offsetof(Particle,State)==0x58);
static_assert(offsetof(Particle,Flip)==0x6c);
static_assert(offsetof(Particle,Flag)==0x6d);
struct ParticleType {
    std::uint8_t Pad[0x41c]; std::uint8_t PositionDistribution[0x90]; std::uint8_t LifetimeDistribution[0x39c];
    float RandomA; float RandomB; float RandomC; float RandomD; std::uint8_t SharedRandom; std::uint8_t Pad859[3];
    float RandomOffset; std::uint8_t Pad860[8]; std::uint8_t RandomFlip; std::uint8_t Phase; std::uint8_t Pad86a[0xe];
    float MaxAngle; std::uint8_t Pad87c[3]; std::uint8_t Independent; std::uint8_t Pad880[0x886]; std::uint8_t Transform;
};
static_assert(offsetof(ParticleType,PositionDistribution)==0x41c);
static_assert(offsetof(ParticleType,LifetimeDistribution)==0x4ac);
static_assert(offsetof(ParticleType,RandomA)==0x848);
static_assert(offsetof(ParticleType,RandomB)==0x84c);
static_assert(offsetof(ParticleType,RandomC)==0x850);
static_assert(offsetof(ParticleType,RandomD)==0x854);
static_assert(offsetof(ParticleType,SharedRandom)==0x858);
static_assert(offsetof(ParticleType,RandomOffset)==0x85c);
static_assert(offsetof(ParticleType,RandomFlip)==0x868);
static_assert(offsetof(ParticleType,Phase)==0x869);
static_assert(offsetof(ParticleType,MaxAngle)==0x878);
static_assert(offsetof(ParticleType,Independent)==0x87f);
static_assert(offsetof(ParticleType,Transform)==0x1106);
struct ParticleOwner {
    std::uint8_t Pad[0xc8]; Particle* Particles; std::uint8_t PadD0[0x28]; std::uint32_t Count; std::uint32_t PadFc;
    void* Scale; std::uint8_t Disabled; std::uint8_t Pad109[0xf]; ParticleType* Type; std::uint8_t Pad120[0x38];
    float Matrix[12]; std::uint8_t Pad188[0x144]; std::uint8_t Disabled2;
};
static_assert(offsetof(ParticleOwner,Particles)==0xc8);
static_assert(offsetof(ParticleOwner,Count)==0xf8);
static_assert(offsetof(ParticleOwner,Scale)==0x100);
static_assert(offsetof(ParticleOwner,Disabled)==0x108);
static_assert(offsetof(ParticleOwner,Type)==0x118);
static_assert(offsetof(ParticleOwner,Matrix)==0x158);
static_assert(offsetof(ParticleOwner,Disabled2)==0x2cc);
std::uint32_t Particle_Random_TF() {
    return foundation::Next_Free_Random_Sample();
}
std::int32_t Signed_Random_Byte_TF(float value) {
    const auto integer=_mm_cvttss_si32(_mm_set_ss(value*100.0f));
    return static_cast<std::int8_t>(integer);
}
}
namespace leaf {


void Initialize_Particle_TF(void* self,std::int32_t index,std::int32_t mesh_index) {
    auto* s=static_cast<ParticleOwner*>(self); if(s->Disabled || s->Disabled2) return;
    auto* particle=s->Particles+index;
    const float lifetime=Random_Between_Or_Fixed_FK(s->Type->LifetimeDistribution);
    particle->Lifetime=lifetime; particle->InverseLifetime=1.0f/lifetime;
    float position[4]; const float* result=Sample_Position_Distribution_ND(s->Type->PositionDistribution,position);
    particle->Position[0]=result[0]; float y=result[1];particle->Position[1]=y;float z=result[2];particle->Position[2]=z;
    particle->OriginalPosition[2]=z;particle->OriginalPosition[0]=particle->Position[0];particle->OriginalPosition[1]=y;
    if(!s->Type->Independent) {
        const float scale=*static_cast<float*>(Select_Slot_Address_By_Index_Entry(s->Scale,0));
        float x=scale*particle->Position[0];y=scale*particle->Position[1];z=scale*particle->Position[2];
        particle->Position[0]=x;particle->Position[1]=y;particle->Position[2]=z;
    }
    if(s->Type->Transform) {
        const float x=particle->Position[0];
        const float tx=(y*s->Matrix[1]+x*s->Matrix[0])+z*s->Matrix[2];
        const float ty=(y*s->Matrix[5]+x*s->Matrix[4])+z*s->Matrix[6];
        const float tz=(x*s->Matrix[8]+y*s->Matrix[9])+z*s->Matrix[10];
        particle->Position[0]=tx;particle->Position[2]=tz;particle->Position[1]=ty;
    }
    const float range=s->Type->RandomOffset;
    particle->RandomOffset=(static_cast<float>(Particle_Random_TF())*range)* engine::graphics::Particle_Random_Offset_Scale-range;
    auto* state=foundation::Free_Random_State_Field<std::uint32_t>();
    const auto a=Signed_Random_Byte_TF(s->Type->RandomA);
    std::int32_t last;
    if(!s->Type->SharedRandom) {
        const auto b=Signed_Random_Byte_TF(s->Type->RandomB);const auto c=Signed_Random_Byte_TF(s->Type->RandomC);
        particle->Random[0]=static_cast<std::uint8_t>(foundation::random_integer(state,0,a));
        particle->Random[1]=static_cast<std::uint8_t>(foundation::random_integer(state,0,b));
        last=foundation::random_integer(state,0,c);
    } else {
        last=foundation::random_integer(state,0,a);particle->Random[1]=static_cast<std::uint8_t>(last);particle->Random[0]=static_cast<std::uint8_t>(last);
    }
    particle->Random[2]=static_cast<std::uint8_t>(last);
    const auto d=Signed_Random_Byte_TF(s->Type->RandomD);
    particle->Random[3]=static_cast<std::uint8_t>(foundation::random_integer(state,-d,d));
    // The original field named Angle here aliases the particle age.
    engine::graphics::effects::Spawn(particle);
    engine::graphics::particle_slots::Index::Mark(s->Particles, index, true);
    particle->Angle=s->Type->Independent ? foundation::random_range(state,0.0f,s->Type->MaxAngle) : 0.0f;
    particle->Frame=0;particle->State=0;particle->Flag=0;
    particle->Flip=s->Type->RandomFlip && !(static_cast<float>(Particle_Random_TF())* engine::graphics::Particle_Random_Unit_Scale>=0.5f);
    if(s->Type->Phase) engine::graphics::Advance_Particle_Phase(self,index);
    ++s->Count; Initialize_Particle_Position_TC(self,index,mesh_index);
}
REIMPL_REPLACE(0x140164690,leaf::Initialize_Particle_TF);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct TreeLinks_TF { TreeLinks_TF* Left; TreeLinks_TF* Parent; TreeLinks_TF* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; };
static_assert(sizeof(TreeLinks_TF)==0x20);
struct Tree_TF { TreeLinks_TF* Head; std::uint64_t Size; }; 
static_assert(offsetof(TreeLinks_TF,Left)==0);
static_assert(offsetof(TreeLinks_TF,Parent)==8);
static_assert(offsetof(TreeLinks_TF,Right)==0x10);
static_assert(offsetof(TreeLinks_TF,Color)==0x18);
static_assert(offsetof(TreeLinks_TF,Nil)==0x19);
static_assert(offsetof(Tree_TF,Head)==0);
static_assert(offsetof(Tree_TF,Size)==8);
struct TreeLocation_TF { TreeLinks_TF* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(offsetof(TreeLocation_TF,Parent)==0);
static_assert(offsetof(TreeLocation_TF,Left)==8);
struct StringNode_TF { TreeLinks_TF Links; game_stl::String Key; std::int32_t Value; };
static_assert(sizeof(StringNode_TF)==0x48);
static_assert(offsetof(StringNode_TF,Key)==0x20);
static_assert(offsetof(StringNode_TF,Value)==0x40);
struct StringInput_TF { const char* Text; std::int32_t Value; };
static_assert(offsetof(StringInput_TF,Text)==0);
static_assert(offsetof(StringInput_TF,Value)==8);
struct InsertResult_TF { void* Node; std::uint8_t Inserted; };
static_assert(offsetof(InsertResult_TF,Node)==0);
static_assert(offsetof(InsertResult_TF,Inserted)==8);
struct CatalogRecord_TF { game_stl::String Name; game_stl::String File; std::uint32_t A; std::uint32_t B; std::uint8_t Flag; std::uint8_t Pad[7]; std::uint32_t C; std::uint32_t D; };
static_assert(sizeof(CatalogRecord_TF)==0x58);
static_assert(offsetof(CatalogRecord_TF,File)==0x20);
static_assert(offsetof(CatalogRecord_TF,A)==0x40);
static_assert(offsetof(CatalogRecord_TF,B)==0x44);
static_assert(offsetof(CatalogRecord_TF,Flag)==0x48);
static_assert(offsetof(CatalogRecord_TF,C)==0x50);
static_assert(offsetof(CatalogRecord_TF,D)==0x54);
struct CatalogNode_TF { TreeLinks_TF Links; std::uint32_t Key; std::uint32_t Pad; CatalogRecord_TF Record; };
static_assert(sizeof(CatalogNode_TF)==0x80);
static_assert(offsetof(CatalogNode_TF,Key)==0x20);
static_assert(offsetof(CatalogNode_TF,Record)==0x28);
struct Vertex_TF { std::uint32_t Words[6]; };
static_assert(sizeof(Vertex_TF)==0x18);
struct VertexOwner_TF { std::uint8_t Pad[0x140]; std::uint8_t Active; std::uint8_t Pad141[0xf]; std::uint64_t Storage; Vertex_TF* Vertices; std::int32_t Count; };
static_assert(offsetof(VertexOwner_TF,Active)==0x140);
static_assert(offsetof(VertexOwner_TF,Storage)==0x150);
static_assert(offsetof(VertexOwner_TF,Vertices)==0x158);
static_assert(offsetof(VertexOwner_TF,Count)==0x160);
struct CameraResource_TF { std::uint8_t Pad[0x40]; void* Camera; };
static_assert(offsetof(CameraResource_TF,Camera)==0x40);
struct CameraOwner_TF { std::uint8_t Pad[0x90]; CameraResource_TF* Resource; };
static_assert(offsetof(CameraOwner_TF,Resource)==0x90);
}
namespace leaf {
void* Insert_String_Integer_TF(void* self,void* result,void* input) {
    auto* tree=static_cast<Tree_TF*>(self);auto* out=static_cast<InsertResult_TF*>(result);auto* in=static_cast<StringInput_TF*>(input);
    auto* head=tree->Head;auto* node=static_cast<StringNode_TF*>(game_stl::Game_New(0x48));
    node->Key.Pointer=nullptr;node->Key.Size=0;node->Key.Capacity=15;
    Assign_Text_TF(&node->Key,in->Text,std::strlen(in->Text));node->Value=in->Value;
    node->Links.Left=head;node->Links.Parent=head;node->Links.Right=head;node->Links.Color=0;node->Links.Nil=0;
    auto* candidate=head;TreeLocation_TF location{head->Parent,0,0};
    for(auto* current=head->Parent;!current->Nil;) {
        location.Parent=current;auto* key=&reinterpret_cast<StringNode_TF*>(current)->Key;
        const auto length=key->Size<node->Key.Size?key->Size:node->Key.Size;
        const int compare=std::memcmp(key->c_str(),node->Key.c_str(),static_cast<std::size_t>(length));
        if(compare<0 || (compare==0 && key->Size<node->Key.Size)) {location.Left=0;current=current->Right;}
        else {location.Left=1;candidate=current;current=current->Left;}
    }
    if(!candidate->Nil && !String_Less_Skip_First_IY(self,&node->Key,&reinterpret_cast<StringNode_TF*>(candidate)->Key)) {
        out->Node=candidate;out->Inserted=0;game_stl::Tidy(&node->Key);game_stl::Game_Delete(node,0x48);
    } else {
        if(tree->Size==0x38e38e38e38e38eULL) Throw_Vector_Too_Long_RZ();
        out->Node=Insert_Tree_Node_QI(self,&location,node);out->Inserted=1;
    }
    return result;
}
REIMPL_REPLACE(0x14006ab50,leaf::Insert_String_Integer_TF);

void Draw_Cached_Vertices_TF(void* self) {
    auto* s=static_cast<VertexOwner_TF*>(self);if(!s->Active || !s->Count)return;
    const auto count=s->Count;auto* owner=*engine::modes::Manager_Field<CameraOwner_TF*,0x38>();
    if(!owner || !owner->Resource->Camera) {s->Active=0;foundation::free_dynamic_vector_storage(&s->Storage);return;}
    Apply_Camera_Range_TD(owner->Resource->Camera);
    const std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_Matrix_And_Enable_SQ(identity);
    std::uint64_t buffer;Add_Int_To_Indexed_Entry_And_Lock(count,&buffer);auto* output=reinterpret_cast<Vertex_TF*>(buffer);
    for(std::int64_t i=0;i<count;++i) {const Vertex_TF value=s->Vertices[i];output[i]=value;}
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,nullptr,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(3,0,0,0);
}
REIMPL_REPLACE(0x1402ce700,leaf::Draw_Cached_Vertices_TF);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct ActionEffect_TF { void** Vtable; std::uint8_t Pad[0x170]; std::uint8_t AllPlayers; };
static_assert(offsetof(ActionEffect_TF,AllPlayers)==0x178);
struct ActionObject_TF { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; void* Type; };
static_assert(offsetof(ActionObject_TF,Owner)==0x58);
static_assert(offsetof(ActionObject_TF,Type)==0x298);
struct PlayerType_TF { std::uint8_t Pad[0x20a8]; std::uint8_t Enabled; };
static_assert(offsetof(PlayerType_TF,Enabled)==0x20a8);
struct ActionPlayer_TF { std::uint8_t Pad[0x68]; PlayerType_TF* Type; std::uint8_t Pad70[0x3a0]; std::uint8_t Actions[1]; };
static_assert(offsetof(ActionPlayer_TF,Type)==0x68);
static_assert(offsetof(ActionPlayer_TF,Actions)==0x410);
struct PerceptionDescriptor_TF { std::uint8_t Pad[0x20]; std::uint8_t Flags; };
static_assert(offsetof(PerceptionDescriptor_TF,Flags)==0x20);
struct PerceptionSource_TF { PerceptionDescriptor_TF* Descriptor; };
static_assert(offsetof(PerceptionSource_TF,Descriptor)==0);
// AIGoalTargetPerceptionFunctionNodeClass, vtable 0x140879680.
struct PerceptionNode_TF { void* Vtable; void* Owner; void* Target; PerceptionSource_TF* Source; void* Next; };
static_assert(sizeof(PerceptionNode_TF)==0x28);
static_assert(offsetof(PerceptionNode_TF,Owner)==8);
static_assert(offsetof(PerceptionNode_TF,Target)==0x10);
static_assert(offsetof(PerceptionNode_TF,Source)==0x18);
static_assert(offsetof(PerceptionNode_TF,Next)==0x20);
struct PerceptionOwner_TF { void* Vtable; std::uint8_t Listener[0x10]; void* Owner; PerceptionSource_TF* Source; game_stl::Vector<std::uint64_t> Nodes; };
static_assert(offsetof(PerceptionOwner_TF,Listener)==8);
static_assert(offsetof(PerceptionOwner_TF,Owner)==0x18);
static_assert(offsetof(PerceptionOwner_TF,Source)==0x20);
static_assert(offsetof(PerceptionOwner_TF,Nodes)==0x28);
struct SignalObject_TF { std::uint8_t Pad[0x38]; std::uint8_t Generator[1]; };
static_assert(offsetof(SignalObject_TF,Generator)==0x38);
game_stl::Vector<void*>* Perception_Targets_TF(void* object,std::uintptr_t pass_rdx=0,std::uintptr_t pass_r8=0) {
    // signature from call sites 0x1404dbdad, 0x1404dbe05, 0x1404dbed2:
    // rcx is the receiver. Defined rdx/r8 values at 0x1404dbe05
    // are passed explicitly; registers volatile after calls are zero.
    using Fn=game_stl::Vector<void*>*(*)(void*,std::uintptr_t,std::uintptr_t);
    return (*reinterpret_cast<Fn**>(object))[8](object,pass_rdx,pass_r8);
}
void* Perception_Object_TF(void* object) {
    // signature from call sites 0x1404dbe12/0x1404dbe32: rcx target, rax read.
    using Fn=void*(*)(void*);return (*reinterpret_cast<Fn**>(object))[6](object);
}
}
namespace leaf {
std::uint32_t Append_Object_Action_TF(void* self,void* object) {
    // signature from call site 0x140711735: rcx self and incoming rdx object;
    // only al is tested after slot 5.
    using Check=bool(*)(void*,void*);
    if(!(*reinterpret_cast<Check**>(self))[5](self,object))return 0;
    auto* player=static_cast<ActionPlayer_TF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<ActionObject_TF*>(object)->Owner));
    if(!player)return 0;
    std::uint8_t success=0;
    const auto append=[&]() {
        const std::uint8_t kind=0;game_stl::String name;
        auto* text=Copy_Stored_Name_CA(static_cast<ActionObject_TF*>(object)->Type,reinterpret_cast<std::string*>(&name));
        const char* chars=reinterpret_cast<game_stl::String*>(text)->c_str();
        std::uint8_t key[0x20];auto* result=Init_Object_Key_From_Name(self,key,object,0);
        success|=static_cast<std::uint8_t>(Append_Timed_Action_SY(player->Actions,&kind,result,chars,-1.0f));
        Clear_Object_Key_Record(key);game_stl::Tidy(&name);
    };
    if(static_cast<ActionEffect_TF*>(self)->AllPlayers==1) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());++i) {
            auto* other=static_cast<ActionPlayer_TF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(other && Flag_Table_Is_Clear_For_Entry(player,other) && other->Type->Enabled)append();
        }
    }else append();
    if(success==1)Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
    return success;
}
REIMPL_REPLACE(0x140711720,leaf::Append_Object_Action_TF);
void Initialize_Perception_Nodes_TF(void* self) {
    auto* s=static_cast<PerceptionOwner_TF*>(self);if(s->Nodes.Last!=s->Nodes.First)return;
    const auto append=[&](PerceptionNode_TF* node) {
        const auto value=reinterpret_cast<std::uint64_t>(node);
        if(s->Nodes.Last==s->Nodes.End)Insert_Qword_Vector_TB(&s->Nodes,s->Nodes.Last,&value);
        else {*s->Nodes.Last=value;++s->Nodes.Last;}
    };
    if(s->Source->Descriptor->Flags&0x10) {
        auto* node=static_cast<PerceptionNode_TF*>(game_stl::Game_New(0x28));
        if(node){reimpl::use_original_vtable(node,0x140879680);node->Owner=s->Owner;node->Target=nullptr;node->Source=s->Source;node->Next=nullptr;}
        append(node);return;
    }
    // signature from call site 0x1404dbd65: rcx owner and rdx descriptor
    // loaded by the flag test; return rax points to the vector.
    using First=game_stl::Vector<void*>*(*)(void*,void*);
    auto* targets=(*reinterpret_cast<First**>(s->Owner))[8](s->Owner,s->Source->Descriptor);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(targets->size());++i) {
        auto* node=static_cast<PerceptionNode_TF*>(game_stl::Game_New(0x28));
        if(node){auto* list=Perception_Targets_TF(s->Owner);reimpl::use_original_vtable(node,0x140879680);node->Owner=s->Owner;node->Target=list->First[i];node->Source=s->Source;node->Next=nullptr;}
        auto* insertion=s->Nodes.Last;const bool fast=insertion!=s->Nodes.End;
        auto* source=node?node->Source:nullptr;append(node);
        // At 0x1404dbe05 the fast append preserves rdx=insertion and,
        // for a constructed node, r8=source. The reallocating path clobbers both.
        auto* current_targets=Perception_Targets_TF(s->Owner,fast?reinterpret_cast<std::uintptr_t>(insertion):0,fast?reinterpret_cast<std::uintptr_t>(source):0);
        if(Perception_Object_TF(current_targets->First[i])) {
            auto* object=static_cast<SignalObject_TF*>(Perception_Object_TF(Perception_Targets_TF(s->Owner)->First[i]));
            void* generator=object?object->Generator:nullptr;
            void* dispatcher=engine::signals::Get_Dispatcher();
            Attach_Signal_If_Present_QP(dispatcher,generator,s->Listener,0x10);
        }
        targets=Perception_Targets_TF(s->Owner);
    }
}
REIMPL_REPLACE(0x1404dbca0,leaf::Initialize_Perception_Nodes_TF);
}
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
namespace {
struct LanguageSample_TF { std::uint8_t Pad[0x58]; game_stl::Vector<game_stl::String> LocalSounds; std::uint8_t Pad70[0x30]; game_stl::Vector<game_stl::String> TextIds; };
static_assert(offsetof(LanguageSample_TF,LocalSounds)==0x58);
static_assert(offsetof(LanguageSample_TF,TextIds)==0xa0);
}
namespace leaf {
void Update_Language_Sample_Text_TF() {
    const auto index=*reimpl::at<std::int32_t>(0x140a11c8c);if(index<0)return;
    auto* sample=static_cast<LanguageSample_TF*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<std::uint32_t>(index)));if(!sample)return;
    game_stl::String name;Heap_Text_TF(&name,0x140816de0,0x10);
    auto selected=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name));game_stl::Tidy(&name);
    if(selected<0)selected=0;if(selected>=static_cast<std::int32_t>(sample->TextIds.size()))selected=0;
    game_stl::String narrow;game_stl::Construct_Empty(&narrow);narrow.Pointer=nullptr;
    const char* text=sample->TextIds.First[selected].c_str();Assign_Text_TF(&narrow,text,std::strlen(text));
    game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,Std_String_TF(&narrow));game_stl::Tidy(&narrow);
    Heap_Text_TF(&name,0x140816d40,0x16);auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name),reinterpret_cast<const std::wstring*>(&wide),color);game_stl::Tidy(&name);
    const auto sound=selected<static_cast<std::int32_t>(sample->LocalSounds.size())?selected:0;
    narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=15;text=sample->LocalSounds.First[sound].c_str();Assign_Text_TF(&narrow,text,std::strlen(text));
    game_stl::WString temporary;auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&temporary,Std_String_TF(&narrow)));
    if(&wide!=result){game_stl::Tidy(&wide);wide=*result;result->Size=0;result->Capacity=7;result->Buffer[0]=0;}
    game_stl::Tidy(&temporary);game_stl::Tidy(&narrow);
    Heap_Text_TF(&name,0x140816d90,0x18);color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name),reinterpret_cast<const std::wstring*>(&wide),color);
    game_stl::Tidy(&name);game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x1400e8990,leaf::Update_Language_Sample_Text_TF);
void Populate_Language_List_TF() {
    game_stl::String name;Heap_Text_TF(&name,0x140816db8,0x11);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name),0);game_stl::Tidy(&name);
    for(std::int32_t i=0;i<11;++i) {
        game_stl::Vector<Record50> records{};Record50 record;
        engine::ui::Construct_Listbox_Column(&record);
        auto* text=reimpl::at<game_stl::WString>(0x140a14030)+i;
        if(&record.Text!=text)Assign_Wide_Text_TC(&record.Text,text->c_str(),text->Size);
        record.Value=0;
        if(i==*reimpl::at<std::int32_t>(0x140a6219c)) {
            std::memcpy(record.ColorB,engine::graphics::Palette_Color(10),16);
            std::memcpy(record.ColorA,engine::graphics::Palette_Color(10),16);
        }
        if(records.Last==records.End)Insert_Record80_SU(&records,records.Last,&record);
        else {engine::ui::Copy_Listbox_Column(records.Last,&record);++records.Last;}
        Heap_Text_TF(&name,0x140816db8,0x11);
        engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name),&records,static_cast<std::uint32_t>(i),0,0,0,nullptr);
        game_stl::Tidy(&name);engine::ui::Destroy_Listbox_Column(&record);
        if(records.First){for(auto* r=records.First;r!=records.Last;++r)engine::ui::Destroy_Listbox_Column(r);game_stl::Free_Storage(&records);}
    }
    Heap_Text_TF(&name,0x140816db8,0x11);engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),Std_String_TF(&name));game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400e6ac0,leaf::Populate_Language_List_TF);
}
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
struct BorderParent_TF { std::uint8_t Pad[0xb8]; float X; float Y; };
static_assert(offsetof(BorderParent_TF,X)==0xb8);
static_assert(offsetof(BorderParent_TF,Y)==0xbc);
struct BorderOwner_TF { std::uint8_t Pad[0x10]; std::uint8_t Name[0x34]; float X; float Y; float Width; float Height; std::uint8_t Pad54[0x2c]; BorderParent_TF* Parent; std::uint8_t Pad88[0x10]; game_stl::Vector<RenderRect> Rects; };
static_assert(offsetof(BorderOwner_TF,Name)==0x10);
static_assert(offsetof(BorderOwner_TF,X)==0x44);
static_assert(offsetof(BorderOwner_TF,Y)==0x48);
static_assert(offsetof(BorderOwner_TF,Width)==0x4c);
static_assert(offsetof(BorderOwner_TF,Height)==0x50);
static_assert(offsetof(BorderOwner_TF,Parent)==0x80);
static_assert(offsetof(BorderOwner_TF,Rects)==0x98);
}
namespace leaf {
void Rebuild_Window_Border_TF(void* self) {
    engine::ui::Rebuild_Frame_Control(self);
}
REIMPL_REPLACE(0x1401f8660,leaf::Rebuild_Window_Border_TF);
}
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
namespace {
struct ProductionPlayer_TF { std::uint8_t Pad[0x3a0]; void* Production; };
static_assert(offsetof(ProductionPlayer_TF,Production)==0x3a0);
struct ProductionObject_TF { std::uint8_t Pad[0xf0]; std::int32_t Id; std::uint8_t PadF4[0x172c]; game_stl::String Icon; };
static_assert(offsetof(ProductionObject_TF,Id)==0xf0);
static_assert(offsetof(ProductionObject_TF,Icon)==0x1820);
struct AlphaObject_TF { std::uint8_t Pad[0x38]; std::uint8_t Alpha; };
static_assert(offsetof(AlphaObject_TF,Alpha)==0x38);
struct NetworkPlayer_TF { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x12]; std::uint8_t Remote; std::uint8_t Pad63[0x3a5]; std::uint8_t Download; };
static_assert(offsetof(NetworkPlayer_TF,Id)==0x4c);
static_assert(offsetof(NetworkPlayer_TF,Remote)==0x62);
static_assert(offsetof(NetworkPlayer_TF,Download)==0x408);
struct NetworkMap_TF { std::uint8_t Pad[0x11c]; std::uint32_t Id; };
static_assert(offsetof(NetworkMap_TF,Id)==0x11c);
}
namespace leaf {
void Update_Production_Icons_TF() {
    auto* manager=static_cast<ProductionPlayer_TF*>(Current_Pointer(::players::Primary_Field<void>()))->Production;if(!manager)return;
    for(std::int32_t group=2;group<4;++group) {
        const auto count=std::bit_cast<std::int32_t>(leaf::Production_Group_Count_AE(manager,group));
        const auto base=group==2?0x1da:0x1d5;
        auto limit=Owned_Named_Category_Count(base);if(count<limit)limit=count;
        for(std::int32_t i=0;i<limit;++i) {
            void* gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(base+i));if(!gadget)continue;
            auto* object=static_cast<ProductionObject_TF*>(reinterpret_cast<void*>(leaf::Production_Group_Value_AM(manager,group,i)));if(!object)continue;
            // Signatures from call sites 0x14031aa56/aaa7/aaba: slot 15
            // takes rcx, edx=0; slot 20 rcx, rdx text, r8d=0; slot 2 rcx, rdx color.
            using SetFlag=void(*)(void*,std::uint32_t);(*reinterpret_cast<SetFlag**>(gadget))[15](gadget,0);
            Set_Pointer_Slot_RX(gadget,reinterpret_cast<void*>(static_cast<std::intptr_t>(object->Id)),0);
            game_stl::String name;Copy_String_Construct(&name,&object->Icon);
            using SetIcon=void(*)(void*,const char*,std::uint32_t);
            (*reinterpret_cast<SetIcon**>(gadget))[20](gadget,name.Size?name.c_str():reimpl::at<const char>(0x140800888),0);
            using SetColor=void(*)(void*,void*);(*reinterpret_cast<SetColor**>(gadget))[2](gadget,engine::config::Game_Constants_Field<void,0x13d4>());
            // signature from call sites 0x14031aade/aba1: rcx, xmm1 ratio, r8d=0.
            using SetRatio=void(*)(void*,float,std::uint32_t);
            if(i==0) {
                const float ratio=leaf::Production_Group_Progress_AX(manager,group);
                (*reinterpret_cast<SetRatio**>(gadget))[30](gadget,ratio,0);
                wchar_t buffer[48];Format_Wide_Counted_IY(buffer,16,L"%d%%",_mm_cvttss_si32(_mm_set_ss(ratio*100.0f)));
                game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
                // signature from call site 0x14031ab4b: rcx, rdx text, r8b=1, r9d=0.
                using SetText=void(*)(void*,void*,std::uint8_t,std::uint32_t);(*reinterpret_cast<SetText**>(gadget))[41](gadget,&text,1,0);game_stl::Tidy(&text);
            }else (*reinterpret_cast<SetRatio**>(gadget))[30](gadget,1.0f,0);
            // signature from call site 0x14031abad: only rcx defined; full rax consumed.
            using Get=void*(*)(void*);auto* alpha=static_cast<AlphaObject_TF*>((*reinterpret_cast<Get**>(gadget))[77](gadget));
            if(alpha) {
                auto value=static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(*engine::config::Game_Constants_Field<float,0x13e0>()*255.0f)));
                auto* state=foundation::Free_Random_State_Field<std::uint32_t>();
                if(foundation::random_integer(state,1,100)<=5)value=static_cast<std::uint8_t>(foundation::random_integer(state,static_cast<int>(value)-25,static_cast<int>(value)-15));
                alpha->Alpha=value;
            }
            game_stl::Tidy(&name);
        }
    }
}
REIMPL_REPLACE(0x14031a940,leaf::Update_Production_Icons_TF);
void Broadcast_Map_Download_State_TF() {
    std::uint8_t download=0;
    if(!*reimpl::at<std::uint8_t>(0x140a62012)) {
        auto* source=reimpl::at<game_stl::WString>(0x140a11948);const auto size=source->Size;const auto* chars=source->c_str();
        game_stl::WString map;map.Pointer=nullptr;map.Size=0;map.Capacity=0;
        if(size<8){std::memcpy(map.Buffer,chars,16);map.Capacity=7;}
        else {auto capacity=size|7;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
            map.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&map,capacity+1));std::memmove(map.Pointer,chars,static_cast<std::size_t>(size*2+2));map.Capacity=capacity;}
        map.Size=size;std::uint32_t crc=0;std::uint8_t known=0;std::int32_t use;
        if(*reimpl::at<std::int32_t>(0x140a118fc)==1) {
            auto* other=engine::net::Broadcaster_Field<game_stl::WString>(0x78);Assign_Wide_Text_TC(&map,other->c_str(),other->Size);
            use=*reimpl::at<std::int32_t>(0x140a61f30);known=*engine::net::Broadcaster_Field<std::uint8_t>(0x228);crc=*engine::net::Broadcaster_Field<std::uint32_t>(0x220);
        }else {
            use=*reimpl::at<std::int32_t>(0x140a62024);
            if(*reimpl::at<std::int32_t>(0x140a118fc)==4){Assign_Wide_Text_TC(&map,source->c_str(),source->Size);crc=*reimpl::at<std::uint32_t>(0x140a62038);known=crc!=0;use=*reimpl::at<std::int32_t>(0x140a62024);}
        }
        if(use) {
            game_stl::String narrow;Construct_Utf8_From_Wide_BV(&narrow,map.c_str());std::uintptr_t message=0x140815ae8;
            if(known){void* record=Find_Named_Record_KL(engine::maps::Get(),&narrow);
                if(!record){download=1;message=0x140815a80;}else if(Cached_File_Crc_KL(engine::maps::Get(),record)!=crc){download=1;message=0x140815ab0;}}
            Debug_Printf(reimpl::at<const char>(message),narrow.c_str());game_stl::Tidy(&narrow);
        }
        game_stl::Tidy(&map);
    }
    static_cast<NetworkPlayer_TF*>(Current_Pointer(::players::Primary_Field<void>()))->Download=download;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());++i) {
        auto* player=static_cast<NetworkPlayer_TF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(!player || !player->Remote || player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))continue;
        auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));if(!packet)continue;
        // signature from call site 0x1400c906b: only rcx packet is defined, return ignored.
        using Reset=void(*)(void*);(*reinterpret_cast<Reset**>(packet))[0](packet);
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind6),packet);
        packet->Write_Bits(*engine::modes::Manager_Field<std::uint32_t,0xe0>(),32);packet->Write_Bits(download,1);
        const auto count=*reimpl::at<std::int32_t>(0x140a11db8);packet->Write_Bits(static_cast<std::uint32_t>(count),32);
        for(std::int32_t j=0;j<count;++j){const auto id=(*reimpl::at<NetworkMap_TF**>(0x140a11db0))[j]->Id;if(!packet->Can_Write_Bits(32))break;packet->Write_Bits(id,32);}
        void* connection=net::Manager_By_Id<void>(net::Primary_Connections(),player->Id);
        if(connection)leaf::Query_Connection_Reliable(connection,packet,nullptr);
    }
}
REIMPL_REPLACE(0x1400c8d80,leaf::Broadcast_Map_Download_State_TF);
}
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/anim/animation_math.hpp"
namespace {
struct CrawlItem_TF { std::uint8_t Pad[0x60]; std::int32_t Key; };
static_assert(offsetof(CrawlItem_TF,Key)==0x60);
struct CrawlNode_TF { TreeLinks_TF Links; std::int32_t Key; std::uint32_t Pad; CrawlItem_TF* Value; };
static_assert(sizeof(CrawlNode_TF)==0x30);
static_assert(offsetof(CrawlNode_TF,Key)==0x20);
static_assert(offsetof(CrawlNode_TF,Value)==0x28);
// Draw3DTextCrawlClass (RTTI vtable 0x1408a6818), copy constructor.
struct TextCrawl_TF {
    void* Vtable; std::uint32_t RefCount; std::uint32_t PadC; std::uint8_t Base[0x50];
    void* Texture; void* Font; void* Material; std::uint64_t Field78; void* Effect; void* Renderer;
    std::uint64_t Field90; std::uint64_t Field98; std::uint8_t Enabled; std::uint8_t PadA1[3]; std::uint32_t FieldA4;
    std::int32_t Key; std::uint8_t State[8]; std::uint32_t PadB4; game_stl::String Text; Tree_TF Items; void* Current; std::uint8_t Flag;
};
static_assert(offsetof(TextCrawl_TF,RefCount)==8);
static_assert(offsetof(TextCrawl_TF,Base)==0x10);
static_assert(offsetof(TextCrawl_TF,Texture)==0x60);
static_assert(offsetof(TextCrawl_TF,Font)==0x68);
static_assert(offsetof(TextCrawl_TF,Material)==0x70);
static_assert(offsetof(TextCrawl_TF,Field78)==0x78);
static_assert(offsetof(TextCrawl_TF,Effect)==0x80);
static_assert(offsetof(TextCrawl_TF,Renderer)==0x88);
static_assert(offsetof(TextCrawl_TF,Field90)==0x90);
static_assert(offsetof(TextCrawl_TF,Field98)==0x98);
static_assert(offsetof(TextCrawl_TF,Enabled)==0xa0);
static_assert(offsetof(TextCrawl_TF,FieldA4)==0xa4);
static_assert(offsetof(TextCrawl_TF,Key)==0xa8);
static_assert(offsetof(TextCrawl_TF,State)==0xac);
static_assert(offsetof(TextCrawl_TF,Text)==0xb8);
static_assert(offsetof(TextCrawl_TF,Items)==0xd8);
static_assert(offsetof(TextCrawl_TF,Current)==0xe8);
static_assert(offsetof(TextCrawl_TF,Flag)==0xf0);
void Release_Crawl_Member_TF(void*& member) {
    // Signatures from 0x1405d88d5/88ef/8902/8923/8943: rcx only,
    // slot 1; no return register consumed.
    if(member){using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(member))[1](member);member=nullptr;}
}
struct RangeType_TF {
    std::uint8_t Pad[0xe9]; std::uint8_t MovementAllowed; std::uint8_t PadEA[0x442]; float AttackRange; float MoveRange;
    std::uint32_t Pad534; float AlternateRange; std::uint8_t Pad53c[0x1be0]; float BonusRange; std::uint8_t Pad2120[0x290]; float MoveSpeed;
};
static_assert(offsetof(RangeType_TF,MovementAllowed)==0xe9);
static_assert(offsetof(RangeType_TF,AttackRange)==0x52c);
static_assert(offsetof(RangeType_TF,MoveRange)==0x530);
static_assert(offsetof(RangeType_TF,AlternateRange)==0x538);
static_assert(offsetof(RangeType_TF,BonusRange)==0x211c);
static_assert(offsetof(RangeType_TF,MoveSpeed)==0x23b0);
struct RangeController_TF { std::uint8_t Pad[0x1f0]; void* Owner; };
static_assert(offsetof(RangeController_TF,Owner)==0x1f0);
struct RangeObject_TF {
    std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x24]; RangeController_TF* Controller; std::uint8_t PadB0[0x60]; void* Links;
    std::uint8_t Pad118[0x180]; RangeType_TF* Type; std::uint8_t Pad2a0[0x93]; std::int8_t Flag333; std::uint8_t Pad334[3]; std::int8_t Flag337;
    std::uint8_t Pad338[3]; std::int8_t Flag33b; std::uint8_t Pad33c[0xc]; std::int8_t Flag348; std::uint8_t Pad349[0x27]; std::int8_t Flag370;
};
static_assert(offsetof(RangeObject_TF,Position)==0x78);
static_assert(offsetof(RangeObject_TF,Controller)==0xa8);
static_assert(offsetof(RangeObject_TF,Links)==0x110);
static_assert(offsetof(RangeObject_TF,Type)==0x298);
static_assert(offsetof(RangeObject_TF,Flag333)==0x333);
static_assert(offsetof(RangeObject_TF,Flag337)==0x337);
static_assert(offsetof(RangeObject_TF,Flag33b)==0x33b);
static_assert(offsetof(RangeObject_TF,Flag348)==0x348);
static_assert(offsetof(RangeObject_TF,Flag370)==0x370);
struct RangeStep_TF { std::uint8_t Pad[0x28]; RangeObject_TF* Object; std::uint8_t Pad30[0x18]; std::uint32_t Flags; std::uint8_t Pad4c[0x12]; std::uint8_t Special; std::uint8_t Pad5f[9]; };
static_assert(sizeof(RangeStep_TF)==0x68);
static_assert(offsetof(RangeStep_TF,Object)==0x28);
static_assert(offsetof(RangeStep_TF,Flags)==0x48);
static_assert(offsetof(RangeStep_TF,Special)==0x5e);
struct PathPoint_TF { float Position[3]; std::uint8_t Pad[0x28]; };
static_assert(sizeof(PathPoint_TF)==0x34);
struct RangePath_TF { std::uint8_t Pad[0x18]; game_stl::Vector<PathPoint_TF> Points; };
static_assert(offsetof(RangePath_TF,Points)==0x18);
struct RangeOwner_TF { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Objects; std::uint8_t Pad28[0xd0]; game_stl::Vector<RangeStep_TF> Steps; std::uint8_t Pad110[0xc0]; std::int32_t Mode; std::uint8_t Pad1d4[0x5c]; RangePath_TF* Path; std::uint8_t Pad238[8]; std::uint8_t AllowEmpty; };
static_assert(offsetof(RangeOwner_TF,Objects)==0x10);
static_assert(offsetof(RangeOwner_TF,Steps)==0xf8);
static_assert(offsetof(RangeOwner_TF,Mode)==0x1d0);
static_assert(offsetof(RangeOwner_TF,Path)==0x230);
static_assert(offsetof(RangeOwner_TF,AllowEmpty)==0x240);
float Horizontal_Distance_TF(const float* a,const float* b){const float y=a[1]-b[1],x=a[0]-b[0];return std::sqrt(y*y+x*x);}
}
namespace leaf {
void* Copy_Text_Crawl_TF(void* self,const void* source) {return engine::text::Copy_Text_Crawl(self,source);}
REIMPL_REPLACE(0x1405d8840,leaf::Copy_Text_Crawl_TF);
std::uint32_t Query_Order_Range_TF(void* self,void* object,void* target,float* range) {
    auto* s=static_cast<RangeOwner_TF*>(self);auto* obj=static_cast<RangeObject_TF*>(object);auto* tgt=static_cast<RangeObject_TF*>(target);*range=0.0f;
    if(!obj || !obj->Controller || obj->Controller->Owner!=self || static_cast<std::int32_t>(s->Objects.size())==0 || static_cast<std::int32_t>(s->Steps.size())==0)return 0;
    auto* first=s->Steps.First;auto* last=s->Steps.Last-1;
    if(target && (target==first->Object || target==last->Object))return 0;
    if(GameObject_Can_Move_OT(object) && obj->Type->MoveSpeed==0.0f)return 0;
    if(GameObject_Has_Active_Locomotion_PF(object)==1)return 0;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t level;
    if(!mode)level=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    else { // signature from call site 0x1404161e4: only rcx defined, eax compared.
        using Fn=std::int32_t(*)(void*);level=(*reinterpret_cast<Fn**>(mode))[28](mode);
    }
    if(level==2 && static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)))!=0 && !obj->Type->MovementAllowed)return 0;
    if(last->Flags&0x40)return 0;
    auto* type=obj->Flag337==-1?static_cast<RangeType_TF*>(GameObject_Get_Effective_Type_OV(object)):obj->Type;
    *range=(first->Flags&2)?type->AttackRange:((first->Flags&1)?type->AlternateRange:type->MoveRange);if(*range<0.0f)return 0;
    std::uint8_t adjusted=0;
    if(target){bool matched=false;
        if(Has_Mask_Bits_SD(last,2) && last->Object && last->Object->Flag370!=-1 && last->Object->Flag333!=-1){
            auto* other=last->Object;bool blocks=GameObjectClass_Has_Active_Orders_OI(other);if(blocks)blocks=!Path_Has_Flag16_TA(other);
            if(GameObjectClass_Cascade_Query_OJ(other,target)){*range=type->BonusRange+*range;adjusted=1;matched=true;}else if(blocks)return 0;
        }
        if(!matched && GameObjectClass_Cascade_Query_OJ(object,target)){*range=type->BonusRange+*range;adjusted=1;}
    }
    // Locals occupy separate 0x10-byte slots in the original stack frame.
    float first_position[4],direction[4],position[4];
    if(s->Mode!=3 && ((first->Flags&1) || last->Special)){
        auto* path=s->Path;if(path){if(!Get_Path_Position_And_Direction_CD(path,direction,position)){
            auto* point=static_cast<PathPoint_TF*>(Get_Entry_Clamped(&path->Points,static_cast<std::uint32_t>(path->Points.size()-1)));direction[0]=point->Position[0];direction[1]=point->Position[1];direction[2]=point->Position[2];}
            if(Horizontal_Distance_TF(direction,obj->Position)>*range)return 0;
        }return 2;
    }
    if(!(last->Flags&2) && (!s->AllowEmpty || first->Object))return 0;
    Clamp_Position_To_Mode_PT(first,first_position,object);auto* delta=static_cast<float*>(Record12_Copy_Current_Or_Default_Entry(obj->Controller,position));
    first_position[0]+=delta[0];first_position[1]+=delta[1];first_position[2]+=delta[2];
    if(s->Mode!=3 && Horizontal_Distance_TF(first_position,obj->Position)>*range)return 0;
    if(tgt){direction[0]=tgt->Position[0]-first_position[0];direction[1]=tgt->Position[1]-first_position[1];direction[2]=0.0f;
        const float distance=normalize_constraint_vector(direction);
        if(!(*range>=distance)){
            position[2]=first_position[2]+*range*direction[2];position[1]=first_position[1]+direction[1]* *range;position[0]=first_position[0]+direction[0]* *range;
            RangeObject_TF* query=obj;if(obj->Flag33b==-1){if(obj->Flag348==-1 || !Get_First_Node_Link(obj->Links) || static_cast<RangeObject_TF*>(Get_First_Node_Link(obj->Links))->Flag33b==-1)query=nullptr;else query=static_cast<RangeObject_TF*>(Get_First_Node_Link(obj->Links));}
            direction[0]=0;direction[1]=0;direction[2]=0;
            if(!Query_Targeting_Segment_OE(position,query,target,0,direction))return 0;return static_cast<std::uint32_t>(adjusted)+1;
        }
    }
    return 1;
}
REIMPL_REPLACE(0x1404160a0,leaf::Query_Order_Range_TF);
}
