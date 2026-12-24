#include <cmath>
#include "game/render/atlas_index.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/io/dynamic_vector.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include "game/lua/lua_d/leaf_api_lua_d.hpp"

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
namespace {
struct GridCO { std::uint8_t Unknown00[0x1000];float CellWidth,CellHeight; };
static_assert(offsetof(GridCO, CellWidth)==0x1000);
static_assert(offsetof(GridCO, CellHeight)==0x1004);
struct RegistryCO { std::uint8_t Unknown00[0x430];DynamicVectorClass<void*> Objects; };
static_assert(offsetof(RegistryCO, Objects)==0x430);
struct PathCO { std::uint8_t Unknown00[0x140];float Extent; };
static_assert(offsetof(PathCO, Extent)==0x140);
struct RelatedObjectCO { std::uint8_t Unknown00[0x10];void* Handle; };
static_assert(offsetof(RelatedObjectCO, Handle)==0x10);
}
namespace leaf {
// Original name unknown. The native jump table returns an AL boolean.
bool Is_Special_Render_Mode_CO(std::int32_t mode) {
    switch (mode) {
    case 3:case 4:case 0x15:case 0x16:case 0x17:case 0x18:case 0x48:case 0x49:return true;
    default:return false;
    }
}
REIMPL_REPLACE(0x14027b670, Is_Special_Render_Mode_CO);

// Original name unknown. X is loaded before the Z reset, and both cell sizes
// are reloaded after the original floor callback to retain alias behavior.
void Snap_Position_To_Cell_CO(void* self,float* position,float width,float height) {
    auto* grid=static_cast<GridCO*>(self);
    const float x=position[0];
    const float half_width=width/2.0f;
    position[2]=0.0f;
    const float first=std::floor((x-half_width)/grid->CellWidth+0.5f);
    position[0]=(first-0.5f)*grid->CellWidth+width/2.0f;
    const float second=std::floor((height/2.0f+position[1])/grid->CellHeight+0.5f);
    position[1]=(second-0.5f)*grid->CellHeight-height/2.0f;
}
REIMPL_REPLACE(0x14030f0c0, Snap_Position_To_Cell_CO);

// Original name unknown. Capture the count and storage for the duplicate scan.
void Add_Unique_Registry_Object_CO(void* self,void* object) {
    auto& vector=static_cast<RegistryCO*>(self)->Objects;
    const auto count=vector.ActiveCount;
    auto* storage=vector.Vector;
    for (std::int64_t i=0;i<count;++i) if (storage[i]==object) return;
    const auto capacity=vector.VectorMax;
    if (vector.ActiveCount>=capacity) {
        const auto growth=capacity/10<10?10:capacity/10;
        Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
    }
    vector.Vector[vector.ActiveCount]=object;
    vector.ActiveCount=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(vector.ActiveCount)+1U);
}
REIMPL_REPLACE(0x14027f2d0, Add_Unique_Registry_Object_CO);

// Original name unknown. Outputs are unsigned32 converted to float, with null
// outputs skipped after the query; the query initializes all four locals.
void Query_Texture_Region_CO(const char* name,float* first,float* second,float* third,float* fourth) {
    std::uint32_t a,b,c,d;
    static_cast<bool>(leaf::Find_Name_Values_KQ(atlas::Command_Bar_As<void>(),name,&a,&b,&c,&d));
    if (first) *first=static_cast<float>(a);
    if (second) *second=static_cast<float>(b);
    if (third) *third=static_cast<float>(c);
    if (fourth) *fourth=static_cast<float>(d);
}
REIMPL_REPLACE(0x14034c460, Query_Texture_Region_CO);

// Original name unknown. Context is forwarded unchanged to the handle query.
bool Objects_Have_Related_Handles_CO(void* context,void* first,void* second) {
    if (!first || !second) return false;
    void* a=static_cast<RelatedObjectCO*>(first)->Handle;
    if (!a) return false;
    void* b=static_cast<RelatedObjectCO*>(second)->Handle;
    return b && static_cast<std::int32_t>(leaf::Petroglyph_Same_Closure_Key(static_cast<lua50::lua_State*>(context),static_cast<const lua50::Closure*>(a), static_cast<const lua50::Closure*>(b)))!=0;
}
REIMPL_REPLACE(0x1402440b0, Objects_Have_Related_Handles_CO);
}
