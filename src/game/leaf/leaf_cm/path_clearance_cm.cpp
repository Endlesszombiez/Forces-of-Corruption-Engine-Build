#include "game/modes/collision_grid.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include <cstddef>
#include <cstring>
#include <bit>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
namespace {
struct PathClearanceCM {
    std::uint8_t Pad0[0x140];
    float RequiredClearance;
    std::uint8_t Pad144[4];
    std::uint8_t UseCellWalker;
};
static_assert(offsetof(PathClearanceCM, RequiredClearance)==0x140);
static_assert(offsetof(PathClearanceCM, UseCellWalker)==0x148);
float Sqrt_CM(float value) { return foundation::Square_Root(value); }
}
namespace leaf {
// Original names unknown. Keep both length calculations: the first call may
// affect the pointed-to positions and the original reloads their components.
float Sample_Minimum_Path_Clearance_CM(void* object, const float* start, const float* end) {
    const float dx=end[0]-start[0];
    const float dy=end[1]-start[1];
    const float dz=end[2]-start[2];
    const float distance=Sqrt_CM(dx*dx+dy*dy+dz*dz);
    float direction[3]={end[0]-start[0],end[1]-start[1],end[2]-start[2]};
    const float length=Sqrt_CM(direction[0]*direction[0]+direction[1]*direction[1]+direction[2]*direction[2]);
    if (length>0.0f) {
        const float reciprocal=1.0f/length;
        direction[0]*=reciprocal;
        direction[1]*=reciprocal;
        direction[2]*=reciprocal;
    }
    const float x=direction[0], y=direction[1], z=direction[2];
    float minimum=static_cast<PathClearanceCM*>(object)->RequiredClearance;
    if (distance>0.0f) {
        float travelled=0.0f;
        do {
            float point[3];
            point[2]=z*travelled+start[2];
            point[1]=y*travelled+start[1];
            point[0]=x*travelled+start[0];
            const float clearance=Probe_Perpendicular_Path_Clearance_CM(object,point,direction);
            travelled+=20.0f; // .rdata 1408007e8.
            // MINSS chooses its second operand for unordered or equal values.
            minimum=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(clearance),_mm_set_ss(minimum)));
        } while (distance>travelled);
    }
    return minimum;
}
REIMPL_REPLACE(0x1405a1490, Sample_Minimum_Path_Clearance_CM);
bool Segment_Has_Path_Clearance_CM(void* object, const float* start, const float* end) {
    auto* self=static_cast<PathClearanceCM*>(object);
    if (self->RequiredClearance!=0.0f) {
        float direction[3]={end[0]-start[0],end[1]-start[1],end[2]-start[2]};
        const float length=Sqrt_CM(direction[1]*direction[1]+direction[0]*direction[0]+direction[2]*direction[2]);
        if (length>0.0f) {
            const float reciprocal=1.0f/length;
            direction[0]*=reciprocal;
            direction[1]*=reciprocal;
            direction[2]*=reciprocal;
        }
        const float first=Probe_Perpendicular_Path_Clearance_CM(object,start,direction);
        const float second=Probe_Perpendicular_Path_Clearance_CM(object,end,direction);
        // Endpoint failures intentionally accept the segment; only two passing
        // endpoints cause the interior to be sampled.
        if (first>=self->RequiredClearance && second>=self->RequiredClearance)
            return Sample_Minimum_Path_Clearance_CM(object,start,end)>=self->RequiredClearance;
    }
    return true;
}
REIMPL_REPLACE(0x14059fd90, Segment_Has_Path_Clearance_CM);
bool Check_Path_Segment_CM(void* object, const float* start, const float* end, float distance, float* clear_distance) {
    auto* self=static_cast<PathClearanceCM*>(object);
    if (self->UseCellWalker && distance>=0.0f)
        return static_cast<bool>(leaf::Check_Grid_Path_PI(object,start,end,distance,clear_distance));
    const float x=start[0]-end[0], y=start[1]-end[1], z=start[2]-end[2];
    const float length=Sqrt_CM(x*x+y*y+z*z);
    std::uint32_t bits;
    std::memcpy(&bits,&length,sizeof(bits));
    if ((bits&0x7f800000u)==0x7f800000u) {
        *clear_distance=0.0f;
        return false;
    }
    auto* manager=&engine::modes::Collision_Grid();
    const auto start_cell=Cell_Index_From_Position_AF(manager,start,0,0);
    const auto end_cell=Cell_Index_From_Position_AF(manager,end,0,0);
    return Check_Subdivided_Path_Segment_CJ(object,start,start_cell,end,end_cell,length,clear_distance);
}
REIMPL_REPLACE(0x1405a50d0, Check_Path_Segment_CM);
float Probe_Perpendicular_Path_Clearance_CM(void* object, const float* position, const float* direction) {
    const float distance=static_cast<PathClearanceCM*>(object)->RequiredClearance*2.0f;
    const float x=direction[0];
    const float negative_y=std::bit_cast<float>(std::bit_cast<std::uint32_t>(direction[1])^0x80000000u);
    float endpoint[3];
    endpoint[2]=distance*0.0f+position[2];
    endpoint[1]=x*distance+position[1];
    endpoint[0]=negative_y*distance+position[0];
    float clear_distance=0.0f;
    Check_Path_Segment_CM(object,position,endpoint,-1.0f,&clear_distance);
    const float first=clear_distance+0.0f;
    endpoint[2]=position[2]-distance*0.0f;
    endpoint[1]=position[1]-x*distance;
    endpoint[0]=position[0]-negative_y*distance;
    clear_distance=0.0f;
    Check_Path_Segment_CM(object,position,endpoint,-1.0f,&clear_distance);
    return first+clear_distance;
}
REIMPL_REPLACE(0x1405a1660, Probe_Perpendicular_Path_Clearance_CM);
}
