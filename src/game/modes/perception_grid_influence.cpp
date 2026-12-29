#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/net/packet_pool.hpp"
#include "threat_players.hpp"
#include <xmmintrin.h>
namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
// Spatial influence grid: membership cells and two per-owner float layers.
struct GridLayer { float* Values; std::uint8_t Unknown[0x10]; };
struct InfluenceGrid {
    std::uint8_t Pad00[0x10]; void** Membership; std::uint8_t Pad18[0x10]; GridLayer* Primary;
    std::uint8_t Pad30[0x28]; GridLayer* Secondary; std::uint8_t Pad60[0x50];
    std::int32_t Width; std::int32_t Height; float CellWidth; float CellHeight;
};
struct InfluenceOwner { std::uint8_t Pad[0x348]; std::int8_t Flag348; std::uint8_t Pad349[2]; std::int8_t Flag34b; };
struct InfluenceEntry {
    std::uint8_t Pad[0x10]; InfluenceOwner* Owner; std::int32_t Index; float Radius; float X; float Y;
};
struct ElementValue { std::uint8_t Pad[0x88]; float Value; };
static_assert(sizeof(GridLayer)==0x18 && offsetof(GridLayer, Values)==0);
static_assert(offsetof(InfluenceGrid, Membership)==0x10 && offsetof(InfluenceGrid, Primary)==0x28 && offsetof(InfluenceGrid, Secondary)==0x58);
static_assert(offsetof(InfluenceGrid, Width)==0xb0 && offsetof(InfluenceGrid, Height)==0xb4 && offsetof(InfluenceGrid, CellWidth)==0xb8 && offsetof(InfluenceGrid, CellHeight)==0xbc);
static_assert(offsetof(InfluenceOwner, Flag348)==0x348 && offsetof(InfluenceOwner, Flag34b)==0x34b);
static_assert(offsetof(InfluenceEntry, Owner)==0x10 && offsetof(InfluenceEntry, Index)==0x18 && offsetof(InfluenceEntry, Radius)==0x1c);
static_assert(offsetof(InfluenceEntry, X)==0x20 && offsetof(InfluenceEntry, Y)==0x24);
static_assert(offsetof(ElementValue, Value)==0x88);
std::int32_t Table_Count(){return static_cast<std::int32_t>((*players::Primary_Field<std::intptr_t,8>()-*players::Primary_Field<std::intptr_t>())>>3);}
std::int32_t Truncate(float v){return _mm_cvttss_si32(_mm_set_ss(v));}
#undef FIELD
}
namespace leaf {
void Remove_Grid_Influence_MV(void* self,void* entry) {
    auto* grid=static_cast<InfluenceGrid*>(self); auto* item=static_cast<InfluenceEntry*>(entry);
    // COMISS 0,radius; JA rejects negative values but allows NaN.
    if(!item || 0.0f>item->Radius) return;
    const auto width=grid->Width;
    auto x0=Truncate((item->X-item->Radius)/grid->CellWidth); if(x0<0) x0=0;
    auto x1=Truncate((item->X+item->Radius)/grid->CellWidth); if(x1>=width-1) x1=width-1;
    auto y0=Truncate((item->Y-item->Radius)/grid->CellHeight); if(y0<0) y0=0;
    auto y1=Truncate((item->Radius+item->Y)/grid->CellHeight); if(y1>=grid->Height-1) y1=grid->Height-1;
    float rating;
    if(item->Index==-1) rating=Get_Type_Scaled_Value_MC(Query_Slot2_Then_Forward(item->Owner));
    else rating=static_cast<ElementValue*>(Vector_Element_Or_Null(item->Owner,item->Index))->Value;
    rating*= (grid->CellWidth*grid->CellHeight)/((item->Radius*4.0f)*item->Radius);
    const bool secondary=item->Owner->Flag34b==-1 && item->Owner->Flag348==-1;
    std::int64_t cell=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(y0)+static_cast<std::uint32_t>(x0));
    const std::int64_t row_skip=static_cast<std::int32_t>(static_cast<std::uint32_t>(x0)-1U+static_cast<std::uint32_t>(width)-static_cast<std::uint32_t>(x1));
    engine::modes::Threat_Players recipients;
    for(auto y=y0;y<=y1;++y) {
        if(y>=grid->Height) return;
        for(auto x=x0;x<=x1 && x<grid->Width;++x) {
            // An unlink observer can reenter the game. In that case keep the
            // original live lookup on every cell, even for small rosters.
            recipients.Visit(Table_Count(), !membership::Before_Unlink, [&](int i) {
                auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
                return player && Child_Id_Lookup_Then_Check(item->Owner,player,0);
            }, [&](int i) {
                auto* values=grid->Primary[i].Values;
                float v=values[cell]-rating; values[cell]=v>0.0f ? v : 0.0f;
                if(secondary) { values=grid->Secondary[i].Values; v=values[cell]-rating; values[cell]=v>0.0f ? v : 0.0f; }
            });
            net::Detach_Membership(grid->Membership[cell],item); ++cell;
        }
        cell+=row_skip;
    }
}
REIMPL_REPLACE(0x140656d10,leaf::Remove_Grid_Influence_MV);
}
