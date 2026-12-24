#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_cn.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/io/dynamic_vector.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
namespace {
struct LobbyRecord { std::uint8_t Unknown00[0xa0];std::int32_t Category;std::uint8_t Unknowna4[0x1d8-0xa4]; };
static_assert(sizeof(LobbyRecord)==0x1d8);
static_assert(offsetof(LobbyRecord,Category)==0xa0);
struct Lobby { std::uint8_t Unknown00[0x2d0];LobbyRecord* Begin;LobbyRecord* End;std::uint8_t Unknown2e0[0x344-0x2e0];std::uint8_t Enabled; };
static_assert(offsetof(Lobby,Begin)==0x2d0);
static_assert(offsetof(Lobby,End)==0x2d8);
static_assert(offsetof(Lobby,Enabled)==0x344);
struct TechRange { std::uint8_t Unknown00[0x22c];std::int32_t Minimum,Maximum; };
static_assert(offsetof(TechRange,Minimum)==0x22c);
static_assert(offsetof(TechRange,Maximum)==0x230);
struct FactionTech { std::uint8_t Unknown00[0x2fb0];std::int32_t Offset; };
static_assert(offsetof(FactionTech,Offset)==0x2fb0);
struct Bounds { float Center[3],Extent[3]; };
static_assert(sizeof(Bounds)==0x18);
struct RenderChild { void* Object;std::uint64_t Unknown08; };
static_assert(sizeof(RenderChild)==0x10);
struct Renderable { std::uint8_t Unknown00[0x30];std::uint8_t Flags;std::uint8_t Unknown31[0xf0-0x31];RenderChild* Children;std::int32_t Count;std::uint32_t Unknownfc;Bounds Box; };
static_assert(offsetof(Renderable,Flags)==0x30);
static_assert(offsetof(Renderable,Children)==0xf0);
static_assert(offsetof(Renderable,Count)==0xf8);
static_assert(offsetof(Renderable,Box)==0x100);
struct SplineRender {
    std::uint8_t Unknown00[0xb0];std::uint8_t* RecordsBegin;std::uint8_t* RecordsEnd;
    std::uint8_t Unknownc0[0xfc-0xc0];std::uint8_t Flags;
    std::uint8_t Unknownfd[0x178-0xfd];std::uint32_t Vertices,Indices;
    std::uint8_t Unknown180[0x18c-0x180];std::uint32_t CachedA,CachedB,CachedC;
};
static_assert(offsetof(SplineRender,RecordsBegin)==0xb0);
static_assert(offsetof(SplineRender,RecordsEnd)==0xb8);
static_assert(offsetof(SplineRender,Flags)==0xfc);
static_assert(offsetof(SplineRender,Vertices)==0x178);
static_assert(offsetof(SplineRender,Indices)==0x17c);
static_assert(offsetof(SplineRender,CachedA)==0x18c);
static_assert(offsetof(SplineRender,CachedB)==0x190);
static_assert(offsetof(SplineRender,CachedC)==0x194);
struct ParallelLists { std::uint8_t Unknown00[0x58];DynamicVectorClass<void*> Callbacks,Contexts; };
static_assert(offsetof(ParallelLists,Callbacks)==0x58);
static_assert(offsetof(ParallelLists,Contexts)==0x70);
std::int32_t Subtract(std::int32_t a,std::int32_t b) { return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b)); }
std::int32_t Slider_Tech(const char* slider,std::int32_t minimum,std::int32_t maximum) {
    float value;
    { std::string name(slider);value=leaf::Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),&name); }
    const float interpolation=static_cast<float>(Subtract(maximum,minimum))*value+0.5f; // 1408007c0
    const auto rounded=_mm_cvttss_si32(_mm_set_ss(interpolation));
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(rounded)+static_cast<std::uint32_t>(minimum));
}
void Apply_Faction_Offset(std::int32_t& minimum,std::int32_t& maximum) {
    const auto selected=*reimpl::at<std::int32_t>(0x140a11d64);
    if(selected!=-1) if(const auto* faction=(reinterpret_cast<FactionTech**>(engine::factions::Primary().Objects.Vector))[selected]) {
        const auto offset=faction->Offset;minimum=Subtract(minimum,offset);maximum=Subtract(maximum,offset);
    }
}
}
namespace leaf {
// Original name unknown. Removing an entry deliberately does not rewind index.
void Kick_Players_By_Category_CN(void* self,std::int32_t category) {
    auto* lobby=static_cast<Lobby*>(self);
    if(!lobby->Enabled) return;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(lobby->End-lobby->Begin);i=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(i)+1U))
        if(lobby->Begin[i].Category==category) leaf::Kick_Lobby_Player_VR(self,lobby->Begin+i);
}
REIMPL_REPLACE(0x140070720,Kick_Players_By_Category_CN);

std::int32_t Starting_Tech_Level_CN() {
    const auto* range=*reimpl::at<TechRange*>(0x140a621e0);
    if(!range) return 0;
    auto minimum=range->Minimum,maximum=range->Maximum;
    Apply_Faction_Offset(minimum,maximum);
    const auto selected=Slider_Tech("IDC_SKIRMISH_STARTING_TECH_LEVEL_SLIDER",minimum,maximum);
    if(selected<minimum) return minimum;
    const auto limit=*reimpl::at<std::int32_t>(0x140a621f0);
    return selected>limit?limit:selected;
}
REIMPL_REPLACE(0x1400ed4b0,Starting_Tech_Level_CN);

std::int32_t Maximum_Tech_Level_CN() {
    const auto* range=*reimpl::at<TechRange*>(0x140a621e0);
    if(!range) return 0;
    auto minimum=range->Minimum,maximum=range->Maximum;
    Apply_Faction_Offset(minimum,maximum);
    const auto selected=Slider_Tech("IDC_SKIRMISH_MAX_TECH_LEVEL_SLIDER",minimum,maximum);
    const auto limit=*reimpl::at<std::int32_t>(0x140a621ec);
    if(selected<limit) return limit;
    return selected>maximum?maximum:selected;
}
REIMPL_REPLACE(0x1400ed610,Maximum_Tech_Level_CN);

void Aggregate_Renderable_Bounds_CN(void* self){engine::graphics::Aggregate_Renderable_Mesh_Bounds(self);}
void Spline_Render_Counts_CN(void* self,std::uint32_t* first,std::uint32_t* second,std::uint32_t* third) {
    engine::graphics::Count_Terrain_Spline(self,first,second,third,engine::graphics::Terrain_Spline_Surface_Only()!=0);
}
REIMPL_REPLACE(0x140155100,Spline_Render_Counts_CN);



}
