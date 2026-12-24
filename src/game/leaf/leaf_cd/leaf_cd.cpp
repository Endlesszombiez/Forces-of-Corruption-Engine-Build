#include "game/modes/path_fallback.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "leaf_api_cd.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include <cstddef>
#include <cstring>
#include <windows.h>
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace leaf {
namespace {
// Original names unknown. These layouts cover only fields established by the instructions.
struct TypeSelection { std::uint8_t Prefix[0x10]; void** Types; std::int32_t Count; };
struct TypeManager { std::uint8_t Prefix[0x18]; void* Objects; };
static_assert(offsetof(TypeSelection, Types)==0x10);
static_assert(offsetof(TypeSelection, Count)==0x18);
static_assert(offsetof(TypeManager, Objects)==0x18);
struct PathPoint { float Position[3]; std::uint8_t Rest[0x28]; };
static_assert(sizeof(PathPoint)==0x34);
struct PathPoints { PathPoint *Begin, *End, *Capacity; };
static_assert(offsetof(PathPoints,End)==8);
std::uint64_t Point_Count(const PathPoints& p) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(p.End)-reinterpret_cast<std::intptr_t>(p.Begin))/0x34); }
PathPoint* Point_Clamped(PathPoints& p, std::uint64_t i, std::uint64_t count) {
    if(i<count) return p.Begin+i;
    if(count) return p.Begin+count-1;
    return reinterpret_cast<PathPoint*>(&engine::modes::Empty_Path_Point);
}
float Distance(const float* a,const float* b) {
    const float x=a[0]-b[0], y=a[1]-b[1], z=a[2]-b[2];
    return foundation::Square_Root((x*x+y*y)+z*z);
}
struct ThreeBuffers { std::uint8_t Prefix[0x1c0]; DynamicVectorClass<void*> Buffers[3]; };
static_assert(offsetof(ThreeBuffers,Buffers)==0x1c0);
struct PathCursor { std::uint8_t Prefix[0x18]; PathPoints Points; std::uint8_t Gap30[0x30]; std::uint32_t Index; float Fraction; std::uint8_t Gap68[4]; bool Dirty; };
static_assert(offsetof(PathCursor,Points)==0x18);
static_assert(offsetof(PathCursor,Index)==0x60);
static_assert(offsetof(PathCursor,Fraction)==0x64);
static_assert(offsetof(PathCursor,Dirty)==0x6c);
struct EffectObject { std::uint8_t Prefix[0xcc]; float First[3],Second[3]; };
struct EffectReference { EffectObject* Object; void* Model; };
struct EffectOwner { std::uint8_t Prefix[0x3a8]; std::int32_t Index; std::uint32_t Padding; EffectReference* Effect; std::int32_t* Current; };
static_assert(offsetof(EffectObject,First)==0xcc);
static_assert(offsetof(EffectObject,Second)==0xd8);
static_assert(offsetof(EffectOwner,Effect)==0x3b0);
static_assert(offsetof(EffectOwner,Current)==0x3b8);
struct CostOwner { std::uint8_t Prefix[0x28]; void* Object; std::uint8_t Gap30[0x28]; void** Begin; void** End; std::uint8_t Gap68[0x130]; std::int32_t Mode; };
struct CostAdjustment { std::uint8_t Prefix[0x28]; float Mode0,Mode2,Mode1; };
static_assert(offsetof(CostOwner,Begin)==0x58);
static_assert(offsetof(CostOwner,End)==0x60);
static_assert(offsetof(CostOwner,Mode)==0x198);
static_assert(offsetof(CostAdjustment,Mode1)==0x30);
struct GridCell { GridCell *Next,*Previous; std::uint32_t Coordinates; };
struct CellList { void* Proxy; GridCell* Sentinel; };
struct ThreatGrid { std::uint8_t Prefix[0xa0]; float OriginX,OriginY; std::uint8_t GapA8[0x10]; float CellWidth,CellHeight; };
static_assert(offsetof(GridCell,Coordinates)==0x10);
static_assert(offsetof(CellList,Sentinel)==8);
static_assert(offsetof(ThreatGrid,OriginX)==0xa0);
static_assert(offsetof(ThreatGrid,CellWidth)==0xb8);
}
void* Select_Type_With_Objects_CD(void* raw) {
    auto& s=*static_cast<TypeSelection*>(raw);
    if(s.Count<1) return nullptr;
    if(s.Count!=1) for(std::int32_t i=0;i<s.Count;++i) {
        void* type=s.Types[i];
        auto* manager=*engine::modes::Manager_Field<TypeManager*,0x38>();
        auto* objects=static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(manager->Objects,type,nullptr));
        if(objects && objects->ActiveCount>0) return type;
    }
    return s.Types[0];
}
REIMPL_REPLACE(0x1405235b0,Select_Type_With_Objects_CD);
float Path_Length_After_CD(void* raw,std::uint32_t index) {
    auto& p=*static_cast<PathPoints*>(raw);
    const auto count=Point_Count(p);
    if(!count || index>=count-1) return 0.0f;
    std::uint32_t i=static_cast<std::uint32_t>(count)-2;
    float length=0.0f;
    while(i>=index) {
        const auto current=Point_Count(p);
        auto* a=Point_Clamped(p,i,current);
        auto* b=Point_Clamped(p,static_cast<std::uint32_t>(i+1),current);
        length+=Distance(a->Position,b->Position);
        if(i==0) break;
        --i;
    }
    return length;
}
REIMPL_REPLACE(0x14054f700,Path_Length_After_CD);
float Path_Length_Before_CD(void* raw,std::uint32_t index) {
    auto& p=*static_cast<PathPoints*>(raw);
    const auto count=Point_Count(p);
    if(!count) return 0.0f;
    if(index>=count) index=static_cast<std::uint32_t>(count)-1;
    float length=0.0f;
    for(std::uint64_t i=0;i<index;++i) {
        const auto current=Point_Count(p);
        auto* a=Point_Clamped(p,i,current);
        auto* b=Point_Clamped(p,i+1,current);
        length+=Distance(a->Position,b->Position);
    }
    return length;
}
REIMPL_REPLACE(0x14054f870,Path_Length_Before_CD);
void Release_Three_Dynamic_Buffers_CD(void* raw) {
    auto& s=*static_cast<ThreeBuffers*>(raw);
    for(auto& b:s.Buffers) if(b.Vector) {
        if(b.IsAllocated) {
            using GetHeap=HANDLE(WINAPI*)(); using FreeHeap=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
            const auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,b.Vector);
        } else reimpl::call<void>(0x140769c94,b.Vector);
        b.VectorMax=0; b.Vector=nullptr; b.ActiveCount=0;
    }
}
REIMPL_REPLACE(0x14055e1e0,Release_Three_Dynamic_Buffers_CD);
void Refresh_Effect_Index_CD(void* raw,std::int32_t index) {
    auto& s=*static_cast<EffectOwner*>(raw);
    if(s.Effect && (s.Index!=index || *s.Current!=s.Index)) {
        s.Index=index;
        auto* object=s.Effect->Object;
        const float* first=object ? object->First : nullptr;
        float a[3]{first[0],first[1],first[2]};
        object=s.Effect->Object;
        const float* second=object ? object->Second : nullptr;
        float b[3]{second[0],second[1],second[2]};
        static_cast<bool>(leaf::Apply_Line_Transition_TZ(raw,s.Effect->Model,a,b,index));
    }
}
REIMPL_REPLACE(0x1405c32a0,Refresh_Effect_Index_CD);
void Advance_Path_Distance_CD(void* raw,float distance) {
    auto& p=*static_cast<PathCursor*>(raw);
    while(distance>0.0f) {
        const auto next=p.Index+1;
        if(next>=static_cast<std::uint32_t>(Point_Count(p.Points))) return;
        auto* a=static_cast<PathPoint*>(Get_Entry_Clamped(&p.Points,p.Index));
        auto* b=static_cast<PathPoint*>(Get_Entry_Clamped(&p.Points,next));
        const float x=b->Position[0]-a->Position[0],y=b->Position[1]-a->Position[1],z=b->Position[2]-a->Position[2];
        const float length=foundation::Square_Root((x*x+y*y)+z*z);
        if(length!=0.0f) {
            const float remaining=(1.0f-p.Fraction)*length;
            if(remaining>distance) {
                const float again=foundation::Square_Root((x*x+y*y)+z*z);
                p.Fraction=distance/again+p.Fraction; return;
            }
            distance-=remaining;
        }
        ++p.Index; p.Fraction=0.0f; p.Dirty=false;
    }
}
REIMPL_REPLACE(0x1405c4760,Advance_Path_Distance_CD);
bool Get_Path_Position_And_Direction_CD(void* raw,float* position,float* direction) {
    auto& p=*static_cast<PathCursor*>(raw);
    float delta[3];
    if(!Get_Path_Segment_Delta(raw,p.Index,delta)) return false;
    const float x=delta[0],y=delta[1],z=delta[2];
    direction[0]=x; direction[1]=y; direction[2]=z;
    const float square=(x*x+y*y)+z*z;
    if(square>0.0f) {
        std::int32_t bits; std::memcpy(&bits,&square,4); bits=0x5f375a86-(bits>>1);
        float inverse; std::memcpy(&inverse,&bits,4);
        const float half=square*0.5f;
        inverse=inverse*(1.5f-(half*inverse)*inverse);
        inverse=(1.5f-(half*inverse)*inverse)*inverse;
        direction[0]=x*inverse; direction[1]=inverse*y; direction[2]=z*inverse;
    }
    auto* point=static_cast<PathPoint*>(Get_Entry_Clamped(&p.Points,p.Index));
    const float fraction=p.Fraction;
    const float px=point->Position[0],py=point->Position[1],pz=point->Position[2];
    position[1]=py+fraction*y; position[2]=pz+z*fraction; position[0]=px+x*fraction;
    return true;
}
REIMPL_REPLACE(0x1405c4ee0,Get_Path_Position_And_Direction_CD);
float Sum_Adjusted_Type_Cost_CD(void* raw) {
    auto& s=*static_cast<CostOwner*>(raw);
    float sum=0.0f;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s.End-s.Begin);++i) sum+=Slot2_Child_Or_Scaled_890(s.Begin[i],nullptr);
    const auto mode=s.Mode;
    if(s.Object && mode>=0 && mode<=2) {
        auto* a=static_cast<CostAdjustment*>(leaf::Get_Adjustment_KZ(s.Object));
        if(mode==0) sum*=a->Mode0;
        else if(mode==1) sum*=a->Mode1;
        else sum*=a->Mode2;
    }
    return sum;
}
REIMPL_REPLACE(0x1406c0450,Sum_Adjusted_Type_Cost_CD);
float* Least_Threat_Cell_Position_CD(void* raw,float* output,void* cells,std::uint64_t mask,void* player) {
    auto& grid=*static_cast<ThreatGrid*>(raw); auto& list=*static_cast<CellList*>(cells);
    std::uint32_t bestx=UINT32_MAX,besty=UINT32_MAX;
    float best=1.0e18f;
    for(auto* cell=list.Sentinel->Next;cell!=list.Sentinel;cell=cell->Next) {
        const std::uint32_t x=cell->Coordinates&0xffff,y=cell->Coordinates>>16;
        const float score=static_cast<float>(leaf::Score_Grid_Threats_RR(raw,static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),mask,player,std::uint8_t{0},0.0f,static_cast<void*>(nullptr),static_cast<void*>(nullptr)));
        if(best>score) { best=score; bestx=x; besty=y; }
    }
    if(bestx!=UINT32_MAX && besty!=UINT32_MAX) {
        const float origin_y=grid.OriginY;
        output[2]=0.0f;
        const float y=(static_cast<float>(besty)+0.5f)*grid.CellHeight;
        const float x=(static_cast<float>(bestx)+0.5f)*grid.CellWidth;
        output[1]=origin_y-y;
        output[0]=x+grid.OriginX;
    } else output[0]=output[1]=output[2]=1.0e18f;
    return output;
}
REIMPL_REPLACE(0x1406552a0,Least_Threat_Cell_Position_CD);
}
