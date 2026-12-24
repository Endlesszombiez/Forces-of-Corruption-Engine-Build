#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace leaf {
namespace {
// Original type names unknown. Matrices use consecutive row-major float rows.
struct ProjectionCB { std::uint8_t Pad00[0x84]; float View[3][4]; float Projection[4][4]; };
static_assert(offsetof(ProjectionCB, View)==0x84 && offsetof(ProjectionCB, Projection)==0xb4);
struct HeightCellCB { std::int16_t Height; std::uint16_t Flags; };
static_assert(sizeof(HeightCellCB)==4);
struct HeightmapCB { std::uint8_t Pad00[0x10]; std::int32_t Width, Height; std::uint8_t Pad18[8]; HeightCellCB* Cells; std::uint8_t Pad28[0x78]; float PositionScale, HeightScale; };
static_assert(offsetof(HeightmapCB,Cells)==0x20 && offsetof(HeightmapCB,PositionScale)==0xa0 && offsetof(HeightmapCB,HeightScale)==0xa4);
std::int32_t Truncate_CB(float x){return _mm_cvtt_ss2si(_mm_set_ss(x));}
std::int32_t Floor_CB(float x){
    auto i=Truncate_CB(x);
    if(i!=INT32_MIN && static_cast<float>(i)!=x){i-=static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(x)>>31);x=static_cast<float>(i);}
    return Truncate_CB(x);
}
std::int32_t Clamp_Index_CB(std::int32_t i,std::int32_t size){const auto last=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(size)-1);return i<0?0:(i>last?last:i);}
std::int32_t Cell_Index_CB(HeightmapCB* h,std::int32_t x,std::int32_t y){return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(h->Width)*static_cast<std::uint32_t>(y)+static_cast<std::uint32_t>(x));}
float Row_CB(const float* row,float x,float y,float z){return (y*row[1]+x*row[0])+(z*row[2]+row[3]);}
}
void Project_Position_CB(void* object,const float* input,float* output){
    auto* self=static_cast<ProjectionCB*>(object);
    const float ix=input[0],iy=input[1],iz=input[2];
    const float x=Row_CB(self->View[0],ix,iy,iz), y=Row_CB(self->View[1],ix,iy,iz), z=Row_CB(self->View[2],ix,iy,iz);
    const float px=Row_CB(self->Projection[0],x,y,z);output[0]=px;
    const float py=Row_CB(self->Projection[1],x,y,z);output[1]=py;
    const float pz=Row_CB(self->Projection[2],x,y,z);output[2]=pz;
    const float reciprocal=1.0f/Row_CB(self->Projection[3],x,y,z);
    output[0]=px*reciprocal;output[1]=py*reciprocal;output[2]=pz*reciprocal;
}
REIMPL_REPLACE(0x14012efa0,Project_Position_CB);
void* Heightmap_Cell_At_Position_CB(void* object,const float* position){
    auto* self=static_cast<HeightmapCB*>(object);
    const auto x=Clamp_Index_CB(Floor_CB(self->PositionScale*position[0]+0.5f),self->Width);
    const auto y=Clamp_Index_CB(Floor_CB(self->PositionScale*position[1]+0.5f),self->Height);
    return self->Cells+Cell_Index_CB(self,x,y);
}
REIMPL_REPLACE(0x140133b10,Heightmap_Cell_At_Position_CB);
float Heightmap_Height_Clamped_CB(void* object,std::int32_t x,std::int32_t y){
    auto* self=static_cast<HeightmapCB*>(object);
    return static_cast<float>(self->Cells[Cell_Index_CB(self,Clamp_Index_CB(x,self->Width),Clamp_Index_CB(y,self->Height))].Height)*self->HeightScale;
}
REIMPL_REPLACE(0x140135920,Heightmap_Height_Clamped_CB);




}
