#include "game/camera/tactical_runtime.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/graphics_startup.hpp"
// Recovery group nx. Original names unknown except RTTI classes noted below.
#include "core/hook.hpp"
#include "leaf_api_nx.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
// DynamicVectorClass storage, evidenced by allocation paths in all four routines.
template<class T> struct VectorNX { void* VTable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(VectorNX<int>,Data)==8 && offsetof(VectorNX<int>,Count)==0x10 && offsetof(VectorNX<int>,CapacityFlags)==0x14);
std::int32_t CapacityNX(std::uint32_t flags) { return std::bit_cast<std::int32_t>(flags<<1)>>1; }
void FreeNX(void* p,bool heap) {
    if(heap) HeapFree(GetProcessHeap(),0,p);else foundation::Deallocate(p);
}
void* AllocateNX(std::uint64_t count,std::uint64_t stride,bool heap,void* old=nullptr) {
    if(heap) {
        void* fresh=old?HeapReAlloc(GetProcessHeap(),0,old,count*stride):HeapAlloc(GetProcessHeap(),0,count*stride);
        if(!fresh)throw std::bad_alloc();
        return fresh;
    }
    return foundation::Allocate(count>std::numeric_limits<std::uint64_t>::max()/stride ? ~std::uint64_t{0} : count*stride);
}
// Lobby records have a 0x1d8 stride; value and key are compared by 140102320.
struct LobbyNX { std::uint8_t Pad00[0x94]; std::int32_t Value,Key; std::uint8_t Pad9c[0x13c]; };
static_assert(sizeof(LobbyNX)==0x1d8 && offsetof(LobbyNX,Value)==0x94 && offsetof(LobbyNX,Key)==0x98);
struct IntSetNX {
    std::int32_t* Data=nullptr; std::int32_t Count=0; std::uint32_t Flags=0x80000000u;
    void Add(std::int32_t value) {
        if(Data) for(std::int32_t i=0;i<Count;++i) if(Data[i]==value) return;
        const auto capacity=CapacityNX(Flags);
        if(Count>=capacity) {
            const auto requested=std::bit_cast<std::int32_t>(std::uint32_t(capacity)+std::uint32_t(std::max(capacity/10,10)));
            if(requested==0) {
                if(Data) { FreeNX(Data,(Flags>>31)!=0); Data=nullptr; Count=0; Flags&=0x80000000u; }
            } else {
                auto* fresh=static_cast<std::int32_t*>(AllocateNX(static_cast<std::uint64_t>(static_cast<std::int64_t>(requested)),4,(Flags>>31)!=0,Data));
                if(Data && !(Flags>>31)) { for(std::int32_t i=0;i<std::min(capacity,requested);++i) fresh[i]=Data[i]; FreeNX(Data,false); }
                Count=Data ? std::min(Count,requested) : 0;
                Data=fresh; Flags=(Flags&0x80000000u)|(std::uint32_t(requested)&0x7fffffffu);
            }
        }
        Data[Count++]=value;
    }
    void Release() { if(Data) FreeNX(Data,(Flags>>31)!=0); }
};
// 0x54-byte value record: constructor writes 20 dwords and three flag bytes;
// the final padding byte is never initialized or copied by the original.
struct StateNX { std::uint32_t Values[20]; std::uint8_t Flags[3]; std::uint8_t Padding53; };
static_assert(sizeof(StateNX)==0x54 && offsetof(StateNX,Values)==0 && offsetof(StateNX,Flags)==0x50);
void InitializeNX(StateNX& r) {
    for(auto& v:r.Values) v=0;
    r.Values[11]=0xffffffffu; r.Values[12]=0xffffffffu;
    r.Values[14]=0x3f000000u; r.Values[19]=300;
    for(auto& f:r.Flags) f=0;
}
void CopyNX(StateNX& to,const StateNX& from) {
    for(std::size_t j=0;j<20;++j) to.Values[j]=from.Values[j];
    for(std::size_t j=0;j<3;++j) to.Flags[j]=from.Flags[j];
}
}
namespace leaf {
bool Lobby_Has_Conflicting_Values_NX(void* first,void* second,std::int32_t* reason) {
    auto* a=static_cast<VectorNX<LobbyNX>*>(first); auto* b=static_cast<VectorNX<LobbyNX>*>(second);
    *reason=-1;
    if(*reimpl::at<std::uint8_t>(0x140a62283) && *reimpl::at<std::int32_t>(0x140a11f8c)!=1) {
        IntSetNX keys;
        for(auto* collection:{a,b}) for(std::int32_t i=0;i<collection->Count;++i) if(collection->Data[i].Key!=-1) keys.Add(collection->Data[i].Key);
        bool conflict=false;
        if(keys.Count<2) *reason=0;
        else {
            conflict=true;
            for(std::int32_t i=0;i<keys.Count;++i) if(Query_Common_Lobby_Record_Value_CW(keys.Data[i],a,b)==-1) { *reason=1; conflict=false; break; }
        }
        keys.Release(); return conflict;
    }
    if(*reimpl::at<std::int32_t>(0x140a11f8c)==1) {
        // The original constructs this local with reserve equal to a->Count.
        VectorNX<std::int32_t> values;
        reimpl::original<void*(*)(void*,bool,std::int32_t)>(0x14001e520)(&values,true,a->Count);
        for(std::int32_t i=0;i<a->Count;++i) {
            auto value=a->Data[i].Value;
            if(value==-1) continue;
            bool found=false;
            if(values.Data) for(std::int32_t j=0;j<values.Count;++j) if(values.Data[j]==value) { found=true; break; }
            if(found) continue;
            auto capacity=CapacityNX(values.CapacityFlags);
            if(values.Count>=capacity) foundation::set_dword_vector_capacity(&values,std::uint32_t(capacity+std::max(capacity/10,10)),0,1);
            values.Data[values.Count++]=value;
        }
        bool result=values.Count>1;
        if(values.Data) FreeNX(values.Data,(values.CapacityFlags>>31)!=0);
        return result;
    }
    bool zero=false,one=false;
    for(auto* collection:{a,b}) for(std::int64_t i=0,n=collection->Count;i<n;++i) {
        if(collection->Data[i].Value==0) zero=true;
        else if(collection->Data[i].Value==1) one=true;
    }
    return zero && one;
}
REIMPL_REPLACE(0x1400fddf0,leaf::Lobby_Has_Conflicting_Values_NX);

void Resize_State_Vector_NX(void* object,std::int32_t requested,std::uint8_t set_count,std::uint8_t copy_old) {
    auto* self=static_cast<VectorNX<StateNX>*>(object);
    if(!requested) foundation::free_dynamic_vector_storage(self);
    else {
        auto* old=self->Data;
        const bool heap=(self->CapacityFlags>>31)!=0;
        auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
        auto* fresh=static_cast<StateNX*>(AllocateNX(count,sizeof(StateNX),heap,old));
        if(!heap) {
            if(fresh) for(std::uint64_t i=0;i<count;++i) InitializeNX(fresh[i]);
            if(old) {
                if(copy_old) for(std::int32_t i=0,n=std::min(requested,CapacityNX(self->CapacityFlags));i<n;++i) CopyNX(fresh[i],self->Data[i]);
                FreeNX(self->Data,false);
            }
        }
        self->Data=fresh;
        self->CapacityFlags=(self->CapacityFlags&0x80000000u)|(std::uint32_t(requested)&0x7fffffffu);
        self->Count=old ? std::min(self->Count,requested) : 0;
    }
    if(set_count) self->Count=CapacityNX(self->CapacityFlags);
}
REIMPL_REPLACE(0x1404a9ec0,leaf::Resize_State_Vector_NX);


} // namespace leaf

namespace {
struct Vec3NX { float X,Y,Z; };
static_assert(sizeof(Vec3NX)==12 && offsetof(Vec3NX,X)==0 && offsetof(Vec3NX,Y)==4 && offsetof(Vec3NX,Z)==8);
// Formation fields evidenced by 140406510. Member positions are GameObjectClass +0x78.
struct MemberNX { std::uint8_t Pad00[0x78]; Vec3NX Position; };
static_assert(offsetof(MemberNX,Position)==0x78);
struct FormationNX {
    std::uint8_t Pad00[8]; VectorNX<MemberNX*> Members;
    std::uint8_t Pad20[0x30]; void* TripleTable;
    std::uint8_t Pad58[8]; Vec3NX Origin;
    std::uint8_t Pad6c[0xc]; Vec3NX* LocalPositions;
    std::uint8_t Pad80[8]; float MaximumDisplacement;
};
static_assert(offsetof(FormationNX,Members)==8 && offsetof(FormationNX,TripleTable)==0x50 && offsetof(FormationNX,Origin)==0x60 && offsetof(FormationNX,LocalPositions)==0x78 && offsetof(FormationNX,MaximumDisplacement)==0x88);
struct FormationOwnerNX { std::uint8_t Pad00[0x84]; Vec3NX Angles; std::uint8_t Pad90[0x80]; FormationNX* Formation; };
static_assert(offsetof(FormationOwnerNX,Angles)==0x84 && offsetof(FormationOwnerNX,Formation)==0x110);
struct FormationBehaviorNX { std::uint8_t Pad00[0x28]; FormationOwnerNX* Owner; };
static_assert(offsetof(FormationBehaviorNX,Owner)==0x28);
float SinNX(float a) { return static_cast<std::uint8_t>(std::bit_cast<std::uint32_t>(a)>>23)>0x3a ? foundation::Sine(a) : a; }
float CosNX(float a) { return static_cast<std::uint8_t>(std::bit_cast<std::uint32_t>(a)>>23)>0x3a ? foundation::Cosine(a) : 1.0f; }
// Shared borrowed-member cache. Acquire at the original guard point so its
// native exit lifetime follows the first formation transform, without original TLS.
struct FormationCacheNX {
    foundation::OwnedTrivialVector<MemberNX*> Value;
    void* const NativeTable;
    FormationCacheNX() noexcept : NativeTable(*reinterpret_cast<void**>(&Value)) {}
};
static_assert(sizeof(foundation::OwnedTrivialVector<MemberNX*>)==0x18);
FormationCacheNX& Formation_Cache_NX() {
    static FormationCacheNX cache;
    return cache;
}
}
namespace leaf {
void* Formation_Member_Cache_NX() { return &Formation_Cache_NX().Value; }
void Destroy_Formation_Member_Cache_NX() {
    auto& cache=Formation_Cache_NX();
    *reinterpret_cast<void**>(&cache.Value)=cache.NativeTable;
    cache.Value.Clear();
}
void Update_Formation_Local_Positions_NX(void* object) {
    auto* self=static_cast<FormationBehaviorNX*>(object);
    auto* formation=self->Owner->Formation;
    if(!formation) return;
    formation->MaximumDisplacement=0.0f;
    // .rdata 1408007dc = pi, 1408007d4 = 2, 1408007f4 = 360.
    constexpr float radians=(3.1415927410125732f*2.0f)/360.0f;
    float angle=self->Owner->Angles.Z*radians;
    float sn=SinNX(angle),cs=CosNX(angle);
    float b=cs-sn*0.0f, c=cs*0.0f-sn, d=cs*0.0f+sn;
    float e=sn*0.0f+cs, f=cs*0.0f+sn*0.0f, g=cs*0.0f-sn*0.0f;
    angle=self->Owner->Angles.Y*radians;
    sn=SinNX(angle); cs=CosNX(angle);
    float m00=e*cs-sn*0.0f, m20=e*sn+cs*0.0f;
    float m01=d*cs-sn*0.0f, m21=d*sn+cs*0.0f;
    float h=f*sn+cs, m02=f*cs-sn;
    angle=self->Owner->Angles.X*radians;
    sn=SinNX(angle); cs=CosNX(angle);
    float m10=m20*sn+c*cs, m12=m20*cs-c*sn;
    float m11=m21*sn+b*cs, m22=m21*cs-b*sn;
    float m23=h*cs-g*sn, m13=h*sn+g*cs;
    auto transform=[&](Vec3NX* dest,const Vec3NX& point) {
        const float y=point.Y-formation->Origin.Y;
        const float x=point.X-formation->Origin.X;
        const float z=point.Z-formation->Origin.Z;
        dest->Z=(m13*y+m02*x)+m23*z;
        dest->Y=(m11*y+m01*x)+m22*z;
        dest->X=(m10*y+m00*x)+m12*z;
    };
    // Native local rsp+0x28..0x40; callee writes precisely the first 12 bytes.
    struct TripleOutputNX { Vec3NX Point; std::uint8_t Padding[12]; } output;
    auto* dest=formation->LocalPositions;
    auto* point=static_cast<Vec3NX*>(Int_Triple_Table_Get(formation->TripleTable,&output,0));
    transform(dest,*point);
    const float forwardX=(m10*0.0f+m00)+m12*0.0f;
    const float forwardY=(m11*0.0f+m01)+m22*0.0f;
    const float forwardZ=(m13*0.0f+m02)+m23*0.0f;
    auto* cached=static_cast<VectorNX<MemberNX*>*>(Formation_Member_Cache_NX());
    if(cached!=&formation->Members) {
        if(cached->Data) { FreeNX(cached->Data,(cached->CapacityFlags>>31)!=0); cached->Data=nullptr; cached->Count=0; cached->CapacityFlags&=0x80000000u; }
        cached->CapacityFlags=formation->Members.CapacityFlags;
        auto capacity=CapacityNX(cached->CapacityFlags);
        if(capacity) {
            auto* old=cached->Data;
            auto* fresh=static_cast<MemberNX**>(AllocateNX(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)),8,(cached->CapacityFlags>>31)!=0,old));
            if(old && !(cached->CapacityFlags>>31)) {
                for(int i=0,n=std::min(capacity,CapacityNX(cached->CapacityFlags));i<n;++i) fresh[i]=cached->Data[i];
                FreeNX(cached->Data,false);
            }
            cached->Data=fresh;
            cached->CapacityFlags=(cached->CapacityFlags&0x80000000u)|(std::uint32_t(capacity)&0x7fffffffu);
            if(!old) cached->Count=0;
            else cached->Count=std::min(cached->Count,capacity);
            std::int32_t count=formation->Members.Count;
            for(std::int32_t i=0;i<count;++i) { cached->Data[i]=formation->Members.Data[i]; count=formation->Members.Count; }
            cached->Count=count;
        }
    }
    dest=formation->LocalPositions;
    for(int i=1;i<formation->Members.Count;++i) {
        point=static_cast<Vec3NX*>(Int_Triple_Table_Get(formation->TripleTable,&output,i));
        transform(dest+i,*point);
        dest=formation->LocalPositions;
        auto* first=formation->Members.Data[0]; auto* member=cached->Data[i];
        float dx=((member->Position.X-first->Position.X)+dest[0].X)-dest[i].X;
        float dy=((member->Position.Y-first->Position.Y)+dest[0].Y)-dest[i].Y;
        float dz=((member->Position.Z-first->Position.Z)+dest[0].Z)-dest[i].Z;
        float displacement=(forwardX*dx+dy*forwardY)+dz*forwardZ;
        if(std::fabs(displacement)>std::fabs(formation->MaximumDisplacement)) formation->MaximumDisplacement=displacement;
    }
}
REIMPL_REPLACE(0x140406510,leaf::Update_Formation_Local_Positions_NX);
}

namespace {
// TacticalCameraConstantsClass contains two embedded CubicInterpolator objects.
// Image vtables at a2a748/a2a770 are 14085c120 (RTTI confirmed).
struct CubicNX { void* VTable; std::uint8_t Rest[0x20]; };
static_assert(sizeof(CubicNX)==0x28 && offsetof(CubicNX,VTable)==0);
struct CameraConstantsNX {
    float DefaultPitch,MinPitch,MaxPitch; std::uint8_t Pad0c[8];
    float NearPitch,NearFraction; std::uint8_t Pad1c[4];
    float MinYaw,MaxYaw; std::uint8_t Pad28[8];
    float MinFov,MaxFov; std::uint8_t Pad38[0xc];
    float MinDistance,MaxDistance,ZoomRate; std::uint8_t Pad50[4];
    std::uint8_t UseCurves; std::uint8_t Pad55[3]; CubicNX PitchCurve,DistanceCurve;
    std::uint8_t Pada8[8]; float SpecialDistance,SpecialPitch,SpecialFov;
    std::uint8_t Padbc[0xc]; float AlternatePitch,AlternateFov;
    std::uint8_t Padd0[0xc]; float MinimumHeight;
    std::uint8_t Pade0[0x10]; float MarginX,MarginYUpper,MarginYLower;
};
static_assert(offsetof(CameraConstantsNX,DefaultPitch)==0 && offsetof(CameraConstantsNX,MinPitch)==4 && offsetof(CameraConstantsNX,MaxPitch)==8);
static_assert(offsetof(CameraConstantsNX,NearPitch)==0x14 && offsetof(CameraConstantsNX,NearFraction)==0x18 && offsetof(CameraConstantsNX,MinYaw)==0x20 && offsetof(CameraConstantsNX,MaxYaw)==0x24);
static_assert(offsetof(CameraConstantsNX,MinFov)==0x30 && offsetof(CameraConstantsNX,MaxFov)==0x34 && offsetof(CameraConstantsNX,MinDistance)==0x44 && offsetof(CameraConstantsNX,MaxDistance)==0x48 && offsetof(CameraConstantsNX,ZoomRate)==0x4c);
static_assert(offsetof(CameraConstantsNX,UseCurves)==0x54 && offsetof(CameraConstantsNX,PitchCurve)==0x58 && offsetof(CameraConstantsNX,DistanceCurve)==0x80);
static_assert(offsetof(CameraConstantsNX,SpecialDistance)==0xb0 && offsetof(CameraConstantsNX,SpecialPitch)==0xb4 && offsetof(CameraConstantsNX,SpecialFov)==0xb8 && offsetof(CameraConstantsNX,AlternatePitch)==0xc8 && offsetof(CameraConstantsNX,AlternateFov)==0xcc);
static_assert(offsetof(CameraConstantsNX,MinimumHeight)==0xdc && offsetof(CameraConstantsNX,MarginX)==0xf0 && offsetof(CameraConstantsNX,MarginYUpper)==0xf4 && offsetof(CameraConstantsNX,MarginYLower)==0xf8);
struct MatrixNX { float M[3][4]; };
static_assert(sizeof(MatrixNX)==0x30);
// TacticalCameraControllerClass, vtable 14085c3b0; only touched fields retained.
struct CameraNX {
    std::uint8_t Pad00[0x10]; float Pitch,Yaw; Vec3NX Position,Target;
    float Distance,DesiredDistance; std::uint8_t Pad38[0xc]; float Fov,DesiredFov;
    std::uint8_t Pad4c[0xc]; float GroundHeight; std::uint8_t Pad5c[0x2c];
    std::int32_t Mode; std::uint8_t Flat; std::uint8_t Pad8d[0x3b]; MatrixNX Transform;
    float CurveTime,Fraction; std::uint8_t Pad100[0xe]; std::uint8_t Locked;
    std::uint8_t Pad10f[0x19]; Vec3NX BoundsCenter,BoundsExtent;
    std::uint8_t Pad140[8]; CameraConstantsNX* Constants;
};
static_assert(offsetof(CameraNX,Pitch)==0x10 && offsetof(CameraNX,Yaw)==0x14 && offsetof(CameraNX,Position)==0x18 && offsetof(CameraNX,Target)==0x24);
static_assert(offsetof(CameraNX,Distance)==0x30 && offsetof(CameraNX,DesiredDistance)==0x34 && offsetof(CameraNX,Fov)==0x44 && offsetof(CameraNX,DesiredFov)==0x48 && offsetof(CameraNX,GroundHeight)==0x58);
static_assert(offsetof(CameraNX,Mode)==0x88 && offsetof(CameraNX,Flat)==0x8c && offsetof(CameraNX,Transform)==0xc8 && offsetof(CameraNX,CurveTime)==0xf8 && offsetof(CameraNX,Fraction)==0xfc && offsetof(CameraNX,Locked)==0x10e);
static_assert(offsetof(CameraNX,BoundsCenter)==0x128 && offsetof(CameraNX,BoundsExtent)==0x134 && offsetof(CameraNX,Constants)==0x148);
struct TerrainModeNX { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(TerrainModeNX,Terrain)==0x338);
float ClampNX(float value,float low,float high) { return low>value ? low : (high<value ? high : value); }
float CurveNX(CubicNX* curve,float time) {
    // CubicInterpolator slot 2: 1402c84b0 reads rcx/xmm1 and returns xmm0.
    using Fn=float(*)(CubicNX*,float);
    return (*reinterpret_cast<Fn**>(curve))[2](curve,time);
}
void TranslateNX(MatrixNX& m,float x,float y,float z) {
    for(auto& row:m.M) row[3]=((y*row[1]+x*row[0])+z*row[2])+row[3];
}
}
namespace leaf {
void TacticalCameraControllerClass_Update_Transform_NX(void* object) {
    auto* c=static_cast<CameraNX*>(object);
    auto* defaults=engine::camera::Tactical_Settings_As<CameraConstantsNX>(engine::camera::Tactical_Kind::Unlocked);
    auto* k=c->Locked ? c->Constants : defaults;
    c->Yaw=ClampNX(c->Yaw,k->MinYaw,k->MaxYaw);
    float pitchLow=k->MinPitch,pitchHigh=k->MaxPitch,fovLow=k->MinFov,fovHigh=k->MaxFov;
    float distanceLow=k->MinDistance,distanceHigh=k->MaxDistance;
    if(c->Mode==1) { distanceLow=distanceHigh=k->SpecialDistance; pitchLow=pitchHigh=k->SpecialPitch; fovLow=fovHigh=k->SpecialFov; }
    else if(c->Mode==2) { pitchLow=pitchHigh=k->AlternatePitch; fovLow=fovHigh=k->AlternateFov; }
    c->Fov=ClampNX(c->Fov,fovLow,fovHigh);
    c->DesiredFov=ClampNX(c->DesiredFov,fovLow,fovHigh);
    c->Pitch=ClampNX(c->Pitch,pitchLow,pitchHigh);
    if(c->Mode!=2) { c->Distance=ClampNX(c->Distance,distanceLow,distanceHigh); c->DesiredDistance=ClampNX(c->DesiredDistance,distanceLow,distanceHigh); }
    c->Fraction=ClampNX(c->Fraction,0.0f,1.0f);
    auto* mode=game::Active_Game_Mode();
    c->Transform={{{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},{0.0f,0.0f,1.0f,0.0f}}};
    c->Position.Z=c->Flat ? 0.0f : c->GroundHeight;
    c->Target=c->Position;
    TranslateNX(c->Transform,c->Position.X,c->Position.Y,c->Position.Z);
    // Constants pi (1408007dc), 2 (1408007d4), 360 (1408007f4), 90 (1408007ec).
    constexpr float radians=(3.1415927410125732f*2.0f)/360.0f;
    Rotate_Transform_X_BW(&c->Transform,radians*90.0f);
    Rotate_Matrix_Y_BT(&c->Transform,radians*(-c->Yaw));
    float pitch,distance;
    if(k->UseCurves && !c->Flat) { pitch=CurveNX(&k->PitchCurve,c->CurveTime); distance=CurveNX(&k->DistanceCurve,c->CurveTime); }
    else {
        auto* limits=c->Locked ? c->Constants : defaults;
        float fraction;
        if(limits->ZoomRate>0.0f) fraction=(c->Distance-limits->MinDistance)/(limits->MaxDistance-limits->MinDistance);
        else fraction=(c->Fov-limits->MinFov)/(limits->MaxFov-limits->MinFov);
        fraction=ClampNX(fraction,0.0f,1.0f);
        pitch=c->Pitch;
        if(k->NearFraction>fraction) pitch=pitch+(k->NearPitch-pitch)*((k->NearFraction-fraction)/k->NearFraction);
        distance=c->Distance;
    }
    Rotate_Transform_X_BW(&c->Transform,radians*(-pitch));
    TranslateNX(c->Transform,0.0f,0.0f,distance);
    if(c->Locked) {
        const float height=c->Transform.M[2][3]-c->Position.Z;
        float fov=(c->Fov / engine::graphics::Graphics_Aspect())*radians;
        // Both aspect getter calls are retained in source order.
        if(engine::graphics::Graphics_Aspect()>4.0f/3.0f) fov=fov*1.25f;
        float tangent=std::tan(radians*pitch);
        float second=std::tan(radians*pitch+fov*0.5f);
        float gap=height/tangent-height/second;
        float xMargin=c->Flat ? engine::graphics::Graphics_Aspect()*gap : gap;
        float yMargin=gap;
        // GameModeClass slot 28: shared header names Get_Sub_Mode_Type.
        if(mode && mode->Get_Sub_Mode_Type()==game::SubGameModeType::Space) { xMargin=0.0f; yMargin=0.0f; }
        float x=c->Position.X,y=c->Position.Y;
        if(!c->Flat) {
            float a=radians*(-c->Yaw),co=1.0f,si=a;
            if((std::bit_cast<std::uint32_t>(a)&0x7f800000u)>0x1d000000u) co=foundation::Cosine(a);
            if((std::bit_cast<std::uint32_t>(a)&0x7f800000u)>0x1d000000u) si=foundation::Sine(a);
            x=x+(co*0.0f-gap*0.5f*si);
            y=y+(gap*0.5f*co+si*0.0f);
        }
        auto* bounds=c->Constants;
        float dx=0.0f,dy=0.0f;
        float maximum=((c->BoundsExtent.X+c->BoundsCenter.X)-bounds->MarginX)-xMargin;
        float minimum=((c->BoundsCenter.X-c->BoundsExtent.X)+bounds->MarginX)+xMargin;
        if(x>maximum) dx=maximum-x;
        else if(minimum>x) dx=minimum-x;
        maximum=((c->BoundsExtent.Y+c->BoundsCenter.Y)-bounds->MarginYUpper)-yMargin;
        minimum=((c->BoundsCenter.Y-c->BoundsExtent.Y)+bounds->MarginYLower)+yMargin;
        if(y>maximum) dy=maximum-y;
        else if(minimum>y) dy=minimum-y;
        c->Transform.M[0][3]=dx+c->Transform.M[0][3];
        c->Transform.M[1][3]=dy+c->Transform.M[1][3];
        c->Position.Y=dy+c->Position.Y; c->Position.X=dx+c->Position.X;
        c->Target.X=dx+c->Target.X; c->Target.Y=dy+c->Target.Y;
    }
    if(mode && mode->Get_Sub_Mode_Type()==game::SubGameModeType::Land) {
        auto* terrain=reinterpret_cast<TerrainModeNX*>(mode)->Terrain;
        if(terrain) {
            float height=c->Transform.M[2][3];
            float ground=Terrain_Bilinear_Height_CE(terrain,c->Transform.M[0][3],c->Transform.M[1][3]);
            if(k->MinimumHeight>height-ground) {
                float delta=k->MinimumHeight-(height-ground);
                c->Transform.M[2][3]=delta+c->Transform.M[2][3]; c->Target.Z=delta+c->Target.Z;
            }
        }
    }
}
REIMPL_REPLACE(0x1402d0df0,leaf::TacticalCameraControllerClass_Update_Transform_NX);
}
