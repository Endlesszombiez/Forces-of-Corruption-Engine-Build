#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_references.hpp"
#include "game/render/window_state.hpp"
#include "game/render/transform_state.hpp"
// leaf_pp recovery. Original names unknown; layouts follow the indicated accesses.
#include "core/hook.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstddef>
#include <cstring>
#include <bit>
#include <immintrin.h>

namespace {
// Terrain cache: 137390 dimensions, visitation vector, epoch and world-to-grid scale.
struct ByteVector { void* Vtable; std::uint8_t* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(ByteVector, Data)==8);
static_assert(offsetof(ByteVector, Count)==0x10);
struct TerrainCache {
    std::uint8_t Pad00[0x10]; std::int32_t Width, Height;
    std::uint8_t Pad18[0x48]; std::int32_t Epoch;
    std::uint8_t Pad64[4]; ByteVector Visited;
    std::uint8_t Pad80[0x20]; float Scale;
};
static_assert(offsetof(TerrainCache, Width)==0x10);
static_assert(offsetof(TerrainCache, Height)==0x14);
static_assert(offsetof(TerrainCache, Epoch)==0x60);
static_assert(offsetof(TerrainCache, Visited)==0x68);
static_assert(offsetof(TerrainCache, Scale)==0xa0);
// 21c140 constructs four opaque member objects, followed by four color records.
struct Color { float Red, Green, Blue, Untouched; std::uint32_t Flags; };
static_assert(sizeof(Color)==0x14);
static_assert(offsetof(Color, Red)==0);
static_assert(offsetof(Color, Green)==4);
static_assert(offsetof(Color, Blue)==8);
static_assert(offsetof(Color, Flags)==0x10);
struct Composite {
    std::uint8_t Enabled; std::uint8_t Pad01[3]; std::uint32_t Count;
    std::uint8_t Pad08[4]; std::uint32_t State;
    std::uint8_t Music[0x58], Records16[0x428], Blocks[0xab0], ListState[0x60];
    Color Colors[4]; std::uint64_t ZeroFF0, ZeroFF8;
    std::uint8_t Pad1000[0x24]; float ScaleX, ScaleY;
};
static_assert(offsetof(Composite, Enabled)==0);
static_assert(offsetof(Composite, Count)==4);
static_assert(offsetof(Composite, State)==0xc);
static_assert(offsetof(Composite, Music)==0x10);
static_assert(offsetof(Composite, Records16)==0x68);
static_assert(offsetof(Composite, Blocks)==0x490);
static_assert(offsetof(Composite, ListState)==0xf40);
static_assert(offsetof(Composite, Colors)==0xfa0);
static_assert(offsetof(Composite, ZeroFF0)==0xff0);
static_assert(offsetof(Composite, ZeroFF8)==0xff8);
static_assert(offsetof(Composite, ScaleX)==0x1024);
static_assert(offsetof(Composite, ScaleY)==0x1028);
struct TextPair { char* Text; std::uint64_t Extra; };
static_assert(sizeof(TextPair)==16);
static_assert(offsetof(TextPair, Text)==0);
static_assert(offsetof(TextPair, Extra)==8);
struct TextVector { void* Vtable; TextPair* Data; std::int32_t Count; std::uint32_t CapacityFlags; std::uint8_t PendingClear; };
static_assert(offsetof(TextVector, Data)==8);
static_assert(offsetof(TextVector, Count)==0x10);
static_assert(offsetof(TextVector, CapacityFlags)==0x14);
static_assert(offsetof(TextVector, PendingClear)==0x18);
struct SavedCollection {
    std::uint8_t Pad00[0x10]; game_stl::Vector<void*> Objects;
    game_stl::Vector<std::uint64_t> Identities;
    std::uint8_t FixedRecord[0x68]; std::uint32_t ValueA8;
    std::uint8_t PadAC[4]; std::uint32_t ValueB0;
};
static_assert(offsetof(SavedCollection, Objects)==0x10);
static_assert(offsetof(SavedCollection, Identities)==0x28);
static_assert(offsetof(SavedCollection, FixedRecord)==0x40);
static_assert(offsetof(SavedCollection, ValueA8)==0xa8);
static_assert(offsetof(SavedCollection, ValueB0)==0xb0);
struct PathQuery { std::uint8_t Pad00[0x13c]; float ThreatScale; std::uint8_t Pad140[8]; std::uint8_t CheckThreat; };
static_assert(offsetof(PathQuery, ThreatScale)==0x13c);
static_assert(offsetof(PathQuery, CheckThreat)==0x148);
struct ColorType { std::uint8_t Pad00[0x5b4]; std::uint32_t Normal[3], Moving[3]; };
static_assert(offsetof(ColorType, Normal)==0x5b4);
static_assert(offsetof(ColorType, Moving)==0x5c0);
struct ColorObject { std::uint8_t Pad00[0x298]; ColorType* Type; };
static_assert(offsetof(ColorObject, Type)==0x298);
struct ColorOwner { std::uint8_t Pad00[0x28]; ColorObject* Object; };
static_assert(offsetof(ColorOwner, Object)==0x28);
struct ColorOutput { std::uint8_t Pad00[0x54]; std::uint32_t Color[3]; std::uint8_t Pad60[0xc]; std::uint32_t State; };
static_assert(offsetof(ColorOutput, Color)==0x54);
static_assert(offsetof(ColorOutput, State)==0x6c);
struct Player { std::uint8_t Pad00[0x4c]; std::int32_t Index; };
static_assert(offsetof(Player, Index)==0x4c);
struct PlayerEvaluator { std::uint8_t Pad00[0x98]; Player* Subject; };
static_assert(offsetof(PlayerEvaluator, Subject)==0x98);
struct PopulationManager { std::uint8_t Pad00[0x18]; void* Data; };
static_assert(offsetof(PopulationManager, Data)==0x18);
struct PositionObject { std::uint8_t Pad00[0x78]; float Position[3]; };
static_assert(offsetof(PositionObject, Position)==0x78);
struct ThreatEvaluator {
    std::uint8_t Pad00[0x98]; float X,Y,Width,Height; PositionObject* Object;
    std::uint8_t Cells[0x40]; void* UseCells;
};
static_assert(offsetof(ThreatEvaluator, X)==0x98);
static_assert(offsetof(ThreatEvaluator, Y)==0x9c);
static_assert(offsetof(ThreatEvaluator, Width)==0xa0);
static_assert(offsetof(ThreatEvaluator, Height)==0xa4);
static_assert(offsetof(ThreatEvaluator, Object)==0xa8);
static_assert(offsetof(ThreatEvaluator, Cells)==0xb0);
static_assert(offsetof(ThreatEvaluator, UseCells)==0xf0);
struct ContextPlayer { std::uint8_t Pad00[0x50]; void* PlayerObject; };
static_assert(offsetof(ContextPlayer, PlayerObject)==0x50);
struct Context { std::uint8_t Pad00[0x58]; ContextPlayer* Link; };
static_assert(offsetof(Context, Link)==0x58);
int Floor_Cell(float value) {
    int result=_mm_cvttss_si32(_mm_set_ss(value));
    if(result!=(-2147483647-1) && static_cast<float>(result)!=value) {
        result-=static_cast<int>(std::bit_cast<std::uint32_t>(value)>>31);
        value=static_cast<float>(result);
    }
    return _mm_cvttss_si32(_mm_set_ss(value));
}

}
namespace leaf {
bool Has_No_Active_Locomotion_PP(void*, void* object) { return !GameObject_Has_Active_Locomotion_PF(object); }
REIMPL_REPLACE(0x14003b070, leaf::Has_No_Active_Locomotion_PP);
std::uint32_t Query_Nearest_Terrain_Ray_PP(void* self, const float* position, const float* matrix, void* scene) {
    auto* cache=static_cast<TerrainCache*>(self);
    if(!cache->Width || !cache->Height) return static_cast<std::uint32_t>(cache->Width)&0xffffff00u;
    const auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(cache->Width)*static_cast<std::uint32_t>(cache->Height));
    if(cache->Visited.Count!=count) {
        Resize_Byte_Vector_PF(&cache->Visited,count,1,1);
        const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(cache->Width)*static_cast<std::uint32_t>(cache->Height));
        std::memset(cache->Visited.Data,0,static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));
        cache->Epoch=1;
    }
    int x=Floor_Cell(cache->Scale*position[0]+0.5f); // .rdata 1408007c0
    if(x<0) x=0; else if(x>cache->Width-1) x=cache->Width-1;
    int y=Floor_Cell(cache->Scale*position[1]+0.5f);
    if(y<0) y=0; else if(y>cache->Height-1) y=cache->Height-1;
    auto result=Query_Terrain_Ray_Cache_MZ(self,x,y,matrix,scene);
    if(!(result&255)) result=Query_Terrain_Ray_Cache_MZ(self,x+1,y,matrix,scene); else return result;
    if(!(result&255)) result=Query_Terrain_Ray_Cache_MZ(self,x,y+1,matrix,scene); else return result;
    if(!(result&255)) result=Query_Terrain_Ray_Cache_MZ(self,x-1,y,matrix,scene); else return result;
    if(!(result&255)) result=Query_Terrain_Ray_Cache_MZ(self,x,y-1,matrix,scene);
    return result;
}
REIMPL_REPLACE(0x140137390, leaf::Query_Nearest_Terrain_Ray_PP);
std::uint32_t Release_Render_Resources_PP() {
    Destroy_Primitive_Renderer_Resources_OX(); Check_All_D3d_Resources_MM(); engine::graphics::Clear_Render_References(); return 0;
}
REIMPL_REPLACE(0x14017a420, leaf::Release_Render_Resources_PP);
std::uint64_t Set_Global_Stage_Transform_PP(std::int32_t stage, std::uint32_t mode, const float* matrix) {
    return Set_Stage_Transform_KW(engine::graphics::Transform_Field<void,0x0>(),stage,mode,matrix);
}
REIMPL_REPLACE(0x14017f6f0, leaf::Set_Global_Stage_Transform_PP);
std::uintptr_t Dispatch_Map_Button_One_PP() { return CommandBar_Map_Click_OR(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,1,1); }
REIMPL_REPLACE(0x140346880, leaf::Dispatch_Map_Button_One_PP);
extern "C" void* Owned_Named_Method_140346880() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Map_Button_One_PP);}
std::uintptr_t Dispatch_Map_Button_Zero_PP() { return CommandBar_Map_Click_OR(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,1); }
REIMPL_REPLACE(0x1403468d0, leaf::Dispatch_Map_Button_Zero_PP);
extern "C" void* Owned_Named_Method_1403468d0() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Map_Button_Zero_PP);}
void Append_Registered_Text_PP(void* self, const void* text) {
    foundation::Append_Name_Reference_Text(self,static_cast<const game_stl::String*>(text)->c_str());
}
REIMPL_REPLACE(0x1404c4bb0, leaf::Append_Registered_Text_PP);
std::uint8_t Save_Object_Collection_PP(void* self, ChunkWriterClass* writer) {
    auto* s=static_cast<SavedCollection*>(self);
    std::uint8_t result=1;
    for(std::uint32_t i=0; i<s->Objects.size(); ++i) {
        void* object=s->Objects.First[i];
        result&=static_cast<std::uint8_t>(writer->Begin_Chunk(0)); result&=Process_Object_With_Subobject(object,writer); result&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    const auto count=static_cast<std::uint32_t>(s->Identities.size());
    std::uint8_t nested=static_cast<std::uint8_t>(writer->Begin_Chunk(1))&1;
    for(std::uint64_t i=0;i<count;++i) {
        nested&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3)); nested&=static_cast<std::uint8_t>(writer->Write(s->Identities.First+i,8,nullptr)); nested&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    nested&=static_cast<std::uint8_t>(writer->End_Chunk()); nested&=static_cast<std::uint8_t>(writer->Begin_Chunk(2)); result&=nested;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); result&=static_cast<std::uint8_t>(writer->Write(&s->ValueA8,4,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    void* identity=self;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); result&=static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); result&=static_cast<std::uint8_t>(writer->Write(&s->ValueB0,4,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->End_Chunk()); result&=static_cast<std::uint8_t>(writer->Begin_Chunk(3));
    result&=static_cast<std::uint8_t>(Save_Fixed_Record_PI(s->FixedRecord,writer)); result&=static_cast<std::uint8_t>(writer->End_Chunk()); return result;
}
REIMPL_REPLACE(0x1404f7e80, leaf::Save_Object_Collection_PP);
bool Check_Offset_Path_Edges_PP(void* self, const float* start, const float* end) {
    auto* query=static_cast<PathQuery*>(self);
    const float offset=engine::modes::Terrain_Grid().Offset_X;
    const float step=engine::modes::Terrain_Grid().Cell_Width;
    float threat=-1.0f; // .rdata 14080080c
    if(query->CheckThreat) {
        const float a=Path_Position_Threat_Multiplier_CS(self,start);
        const float b=Path_Position_Threat_Multiplier_CS(self,end);
        threat=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)))*query->ThreatScale;
    }
    const float dx=end[0]-start[0],dy=end[1]-start[1];
    // Frame's output at entry rsp+8 spans eight bytes to the next local.
    float distance[2];
    auto check=[&](const float* first,const float* last) {
        if(query->CheckThreat && threat>=0.0f) return Check_Grid_Path_PI(self,first,last,threat,distance);
        const float y=first[1]-last[1],x=first[0]-last[0],z=first[2]-last[2];
        const float length=foundation::Square_Root((y*y+x*x)+z*z);
        distance[0]=length;
        if((std::bit_cast<std::uint32_t>(length)&0x7f800000u)==0x7f800000u) return false;
        // AF's r9 is dead: 50e6c0 overwrites it before its first read.
        const int a=Cell_Index_From_Position_AF(&engine::modes::Collision_Grid(),first,0,0);
        const int b=Cell_Index_From_Position_AF(&engine::modes::Collision_Grid(),last,0,0);
        return Check_Subdivided_Path_Segment_CJ(self,first,a,last,b,length,distance);
    };
    if(dx>0.0f || dx<0.0f) {
        const float x=dx>0.0f?offset:-offset;
        for(unsigned i=0;i<2;++i) {
            const float ox=i==1?x:x+0.0f;
            const float oy=i==1?offset:-offset+static_cast<float>(i)*step;
            const float oz=0.0f;
            const float first[3]={ox+start[0],oy+start[1],oz+start[2]};
            const float last[3]={ox+end[0],oy+end[1],oz+end[2]};
            if(!check(first,last)) return false;
        }
    }
    if(dy>0.0f || dy<0.0f) {
        const float y=dy>0.0f?offset:-offset;
        for(unsigned i=0;i<2;++i) {
            const float ox=i==1?offset:-offset+static_cast<float>(i)*step;
            const float oy=i==1?y:y+0.0f;
            const float first[3]={ox+start[0],oy+start[1],0.0f+start[2]};
            const float last[3]={ox+end[0],oy+end[1],0.0f+end[2]};
            if(!check(first,last)) return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1405a4c40, leaf::Check_Offset_Path_Edges_PP);
void Copy_Object_Color_PP(void* self, void* output) {
    if(!output) return;
    auto* owner=static_cast<ColorOwner*>(self); auto* dest=static_cast<ColorOutput*>(output);
    auto* type=owner->Object->Type;
    for(int i=0;i<3;++i) dest->Color[i]=type->Normal[i];
    if(Byte_D1_Of_Ptr_298_Or_Zero(owner->Object) && (GameObject_Can_Move_OT(owner->Object) || GameObjectClass_Is_Locomotor_State24_OI(owner->Object)))
        for(int i=0;i<3;++i) dest->Color[i]=type->Moving[i];
    dest->State=0;
}
REIMPL_REPLACE(0x140631de0, leaf::Copy_Object_Color_PP);
bool Evaluate_Threat_PP(void* self, void* context, double* output) {
    auto* s=static_cast<ThreatEvaluator*>(self);
    // Only X/Y are read by Sample_Threat_Grid_PH, including on the rectangle path.
    float position[4];
    if(s->Object) { position[0]=s->Object->Position[0]; position[1]=s->Object->Position[1]; position[2]=s->Object->Position[2]; }
    else if(!s->UseCells) { position[0]=s->Width/2.0f+s->X; position[1]=s->Height/2.0f+s->Y; }
    void* player=static_cast<Context*>(context)->Link->PlayerObject;
    float threat;
    if(s->UseCells) threat=Sum_Threat_Cells_PF(*engine::modes::Tactical_Perception_Grid_Field<void*>(),s->Cells,player);
    else threat=Sample_Threat_Grid_PH(*engine::modes::Tactical_Perception_Grid_Field<void*>(),position,player);
    *output=static_cast<double>(threat); return true;
}
REIMPL_REPLACE(0x14072cf10, leaf::Evaluate_Threat_PP);
bool Evaluate_Defender_PP(void* self, void*, double* output) {
    auto* s=static_cast<PlayerEvaluator*>(self);
    if(!s->Subject) return false;
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) { *output=0.0; return true; }
    *output=GameMode_Is_Attacker(engine::modes::Manager_Field<void,0x0>(),s->Subject->Index)?0.0:1.0;
    return true;
}
REIMPL_REPLACE(0x140735e10, leaf::Evaluate_Defender_PP);
bool Evaluate_Remaining_Population_PP(void* self, void*, double* output) {
    auto* s=static_cast<PlayerEvaluator*>(self);
    if(!s->Subject) return false;
    const auto limit=Player_Population_Limit_PB((*engine::modes::Manager_Field<PopulationManager*,0x38>())->Data,s->Subject->Index);
    const auto used=Rounded_Group_Float_Sum_JL((*engine::modes::Manager_Field<PopulationManager*,0x38>())->Data,s->Subject->Index);
    auto available=static_cast<std::int32_t>(static_cast<std::uint32_t>(limit)-static_cast<std::uint32_t>(used));
    if(available<0) available=0; else if(available>limit) available=limit;
    *output=static_cast<double>(available); return true;
}
REIMPL_REPLACE(0x140736700, leaf::Evaluate_Remaining_Population_PP);
}
