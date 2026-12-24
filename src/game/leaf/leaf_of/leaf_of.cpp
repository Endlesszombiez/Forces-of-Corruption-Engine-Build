#include "game/foundation/angle_wrap.hpp"
#include "game/behaviors/squad_leader_runtime.hpp"
#include <memory>
#include <cmath>
#include <stdexcept>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group of. Original names unknown; layouts follow the assigned disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_d/leaf_api_d.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
struct Triple { float X, Y, Z; };
struct StackTripleOF { Triple Value; std::uint32_t Padding; };
static_assert(sizeof(StackTripleOF)==16);
static_assert(offsetof(StackTripleOF,Value)==0);
static_assert(sizeof(Triple)==12);
static_assert(offsetof(Triple,X)==0);
static_assert(offsetof(Triple,Y)==4);
static_assert(offsetof(Triple,Z)==8);
// Named payload writer: operations never short circuit after a failed write.
struct SaveOF {
    ChunkWriterClass* W;
    std::uint8_t Good;
    void Begin(std::uint32_t id) { Good &= static_cast<std::uint8_t>(W->Begin_Chunk(id)); }
    void End() { Good &= static_cast<std::uint8_t>(W->End_Chunk()); }
    void Micro(std::uint8_t id) { Good &= static_cast<std::uint8_t>(W->Begin_Micro_Chunk(id)); }
    void Close() { Good &= static_cast<std::uint8_t>(W->End_Micro_Chunk()); }
    void Data(const void* data, std::int32_t bytes) { Good &= static_cast<std::uint8_t>(W->Write(data,bytes,nullptr)); }
    void Field(std::uint8_t id,const void* data,std::int32_t bytes) { Micro(id); Data(data,bytes); Close(); }
    void Text(std::uint8_t id,const char* text) { Micro(id); Good &= static_cast<std::uint8_t>(W->Write_String(text,nullptr)); Close(); }
};
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct ManagerOF {
    std::uint8_t Pad0[0x30];
    game_stl::String* Name;
    void** First;
    void** Last;
    std::uint8_t Pad48[0x10];
    std::uint32_t Value;
};
static_assert(offsetof(ManagerOF,Name)==0x30);
static_assert(offsetof(ManagerOF,First)==0x38);
static_assert(offsetof(ManagerOF,Last)==0x40);
static_assert(offsetof(ManagerOF,Value)==0x58);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct IdentityOF {
    std::uint8_t Pad0[0x11c];
    std::uint32_t Id;
};
static_assert(offsetof(IdentityOF,Id)==0x11c);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct FlagsOF {
    std::uint8_t Flag0;
    std::uint8_t Flag1;
    std::uint8_t Pad2[0x2];
    std::uint32_t Value4;
    std::uint32_t Value8;
    std::uint32_t ValueC;
    std::uint32_t Value10;
    std::uint8_t Pad14[0x4];
    IdentityOF* Object;
    std::uint8_t Flag20;
    std::uint8_t Pad21[0x3];
    std::uint32_t Value24;
    std::uint32_t Value28;
    std::uint32_t Value2C;
    std::uint32_t Value30;
    std::uint32_t Value34;
    std::uint32_t Value38;
    std::uint32_t Value3C;
    std::uint8_t Flag40;
};
static_assert(offsetof(FlagsOF,Flag0)==0x0);
static_assert(offsetof(FlagsOF,Flag1)==0x1);
static_assert(offsetof(FlagsOF,Value4)==0x4);
static_assert(offsetof(FlagsOF,Value8)==0x8);
static_assert(offsetof(FlagsOF,ValueC)==0xc);
static_assert(offsetof(FlagsOF,Value10)==0x10);
static_assert(offsetof(FlagsOF,Object)==0x18);
static_assert(offsetof(FlagsOF,Flag20)==0x20);
static_assert(offsetof(FlagsOF,Value24)==0x24);
static_assert(offsetof(FlagsOF,Value28)==0x28);
static_assert(offsetof(FlagsOF,Value2C)==0x2c);
static_assert(offsetof(FlagsOF,Value30)==0x30);
static_assert(offsetof(FlagsOF,Value34)==0x34);
static_assert(offsetof(FlagsOF,Value38)==0x38);
static_assert(offsetof(FlagsOF,Value3C)==0x3c);
static_assert(offsetof(FlagsOF,Flag40)==0x40);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct CellLinkOF {
    std::uint8_t Pad0[0x8];
    CellLinkOF* Next;
    std::uint8_t Pad10[0x8];
    void* Object;
};
static_assert(offsetof(CellLinkOF,Next)==0x8);
static_assert(offsetof(CellLinkOF,Object)==0x18);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct CellOF {
    std::uint8_t Pad0[0x8];
    std::uint64_t Sentinel;
    CellLinkOF* First;
    std::uint8_t Pad18[0x18];
    std::uint32_t Count;
    std::uint8_t Pad34[0x14];
};
static_assert(offsetof(CellOF,Sentinel)==0x8);
static_assert(offsetof(CellOF,First)==0x10);
static_assert(offsetof(CellOF,Count)==0x30);
static_assert(sizeof(CellOF)==0x48);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct GridOF {
    CellOF* Cells;
    std::int32_t Width;
    std::int32_t Height;
    std::uint32_t Value10;
    std::uint32_t Value14;
    std::uint32_t Value18;
    std::uint32_t Value1C;
    std::uint32_t Value20;
    std::uint32_t Value24;
    std::uint32_t Value28;
    std::uint32_t Value2C;
    std::uint32_t Value30;
    std::uint8_t Flag;
};
static_assert(offsetof(GridOF,Cells)==0x0);
static_assert(offsetof(GridOF,Width)==0x8);
static_assert(offsetof(GridOF,Height)==0xc);
static_assert(offsetof(GridOF,Value10)==0x10);
static_assert(offsetof(GridOF,Value14)==0x14);
static_assert(offsetof(GridOF,Value18)==0x18);
static_assert(offsetof(GridOF,Value1C)==0x1c);
static_assert(offsetof(GridOF,Value20)==0x20);
static_assert(offsetof(GridOF,Value24)==0x24);
static_assert(offsetof(GridOF,Value28)==0x28);
static_assert(offsetof(GridOF,Value2C)==0x2c);
static_assert(offsetof(GridOF,Value30)==0x30);
static_assert(offsetof(GridOF,Flag)==0x34);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct HintNodeOF {
    HintNodeOF* Next;
    std::uint8_t Pad8[0x8];
    game_stl::String Name;
    std::uint32_t Value;
};
static_assert(offsetof(HintNodeOF,Next)==0x0);
static_assert(offsetof(HintNodeOF,Name)==0x10);
static_assert(offsetof(HintNodeOF,Value)==0x30);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct PairNodeOF {
    PairNodeOF* Next;
    std::uint8_t Pad8[0x8];
    std::uint64_t Key;
    std::uint32_t Value;
};
static_assert(offsetof(PairNodeOF,Next)==0x0);
static_assert(offsetof(PairNodeOF,Key)==0x10);
static_assert(offsetof(PairNodeOF,Value)==0x18);
// Fields evidenced by the loads, stores and write sources in the assigned routine.
struct HintsOF {
    std::uint8_t Pad0[0x10];
    game_stl::String Name;
    Triple Position;
    std::uint32_t Values[4];
    std::uint8_t Pad4c[0x4];
    std::uint8_t Flags50[16];
    std::uint32_t Value60;
    std::uint8_t Pad64[0x2c];
    std::uint8_t Flags90[16];
    std::uint8_t Pada0[0x38];
    HintNodeOF* Head;
    std::uint32_t ValueE0;
    std::uint8_t Pade4[0x34];
    PairNodeOF* Pairs;
    std::uint8_t Pad120[0x30];
    std::uint32_t Value150;
};
static_assert(offsetof(HintsOF,Name)==0x10);
static_assert(offsetof(HintsOF,Position)==0x30);
static_assert(offsetof(HintsOF,Values)==0x3c);
static_assert(offsetof(HintsOF,Flags50)==0x50);
static_assert(offsetof(HintsOF,Value60)==0x60);
static_assert(offsetof(HintsOF,Flags90)==0x90);
static_assert(offsetof(HintsOF,Head)==0xd8);
static_assert(offsetof(HintsOF,ValueE0)==0xe0);
static_assert(offsetof(HintsOF,Pairs)==0x118);
static_assert(offsetof(HintsOF,Value150)==0x150);
} // namespace
namespace leaf {
std::uint32_t Save_Manager_OF(void* object, void* writer, std::uint8_t flag) {
    auto* self=static_cast<ManagerOF*>(object);
    SaveOF save{static_cast<ChunkWriterClass*>(writer),1};
    save.Begin(0); save.Micro(0);
    game_stl::String name;
    Copy_String_Construct(&name,self->Name);
    save.Good &= static_cast<std::uint8_t>(save.W->Write_String(name.c_str(),nullptr));
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    save.Close();
    void* identity=object;
    save.Field(1,&identity,8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    save.Field(2,&self->Value,4); save.End();
    if(self->Last-self->First!=0) {
        std::uint32_t i=0;
        do {
            void* entry=self->First[i];
            save.Begin(1);
            save.Good &= Save_Tactical_AI_Manager_NU(entry,writer,flag);
            save.End(); ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(self->Last-self->First));
    }
    return save.Good;
}
REIMPL_REPLACE(0x1404b0af0,leaf::Save_Manager_OF);
std::uint8_t Save_Flags_OF(void* object,void* writer) {
    auto* self=static_cast<FlagsOF*>(object);
    SaveOF save{static_cast<ChunkWriterClass*>(writer),1};
    save.Begin(6);
    save.Field(7,&self->Flag0,1); save.Field(8,&self->Flag1,1); save.Field(9,&self->Flag20,1);
    save.Field(13,&self->Value10,4); save.Field(10,&self->Value4,4); save.Field(11,&self->Value8,4);
    std::uint32_t identity=self->Object ? self->Object->Id : 0;
    save.Field(12,&identity,4); save.Field(14,&self->Value24,4); save.Field(15,&self->Value28,4);
    save.Micro(16); save.Data(&self->Value30,4); save.Data(&self->Value34,4); save.Data(&self->Value38,4); save.Close();
    save.Field(18,&self->Value2C,4); save.Field(22,&self->Value3C,4); save.Field(23,&self->ValueC,4); save.Field(24,&self->Flag40,1);
    save.End(); return save.Good;
}
REIMPL_REPLACE(0x140529e00,leaf::Save_Flags_OF);
std::uint32_t Save_Grid_OF(void* object,void* writer) {
    auto* self=static_cast<GridOF*>(object);
    SaveOF save{static_cast<ChunkWriterClass*>(writer),1};
    save.Begin(5); save.Field(0,&self->Width,4); save.Field(1,&self->Height,4);
    save.Micro(2); save.Data(&self->Value10,4); save.Data(&self->Value14,4); save.Data(&self->Value18,4); save.Close();
    save.Micro(3); save.Data(&self->Value1C,4); save.Data(&self->Value20,4); save.Data(&self->Value24,4); save.Close();
    save.Field(6,&self->Value28,4); save.Field(7,&self->Value2C,4); save.Field(8,&self->Value30,4); save.Field(9,&self->Flag,1); save.End();
    for(std::int32_t i=0;i<static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Width)*static_cast<std::uint32_t>(self->Height));++i) {
        save.Begin(4);
        CellOF* cell=self->Cells+i;
        std::uint8_t good=1;
        if(cell) {
            std::uint32_t count=cell->Count;
            CellLinkOF* link=cell->First;
            SaveOF inner{save.W,1}; inner.Field(6,&count,4);
            while(link!=reinterpret_cast<CellLinkOF*>(&cell->Sentinel)) {
                void* identity=link->Object ? static_cast<void*>(static_cast<std::uint8_t*>(link->Object)-24) : nullptr;
                tiny::Do_Nothing();
                inner.Field(5,&identity,8);
                link=link->Next;
            }
            good=inner.Good;
        }
        save.End(); save.Good &= good;
    }
    return save.Good;
}
REIMPL_REPLACE(0x1404fa9e0,leaf::Save_Grid_OF);
} // namespace leaf

namespace {
// Movement queue record at rsp+0x30, with the next stack local at rsp+0x90.
struct MoveOF { Triple Position; Triple Zero; Triple Delta; std::int32_t Time; std::int32_t Mode, Identity, MinusOne, Zero34; float Blend[4]; float Weight; std::int32_t Duration; std::uint8_t Flag, Enabled, Extra; std::uint8_t Padding[13]; };
static_assert(sizeof(MoveOF)==0x60);
static_assert(offsetof(MoveOF,Position)==0); static_assert(offsetof(MoveOF,Zero)==12);
static_assert(offsetof(MoveOF,Delta)==24); static_assert(offsetof(MoveOF,Time)==36);
static_assert(offsetof(MoveOF,Mode)==40); static_assert(offsetof(MoveOF,Identity)==44);
static_assert(offsetof(MoveOF,MinusOne)==48); static_assert(offsetof(MoveOF,Zero34)==52);
static_assert(offsetof(MoveOF,Blend)==56); static_assert(offsetof(MoveOF,Weight)==72);
static_assert(offsetof(MoveOF,Duration)==76); static_assert(offsetof(MoveOF,Flag)==80);
static_assert(offsetof(MoveOF,Enabled)==81); static_assert(offsetof(MoveOF,Extra)==82);
struct MovingOF { std::uint8_t Pad[0xb4]; Triple Position; std::uint8_t PadC0[0x94]; std::int32_t Time; std::uint8_t Pad158[8]; void* Queue; };
static_assert(offsetof(MovingOF,Position)==0xb4); static_assert(offsetof(MovingOF,Time)==0x154); static_assert(offsetof(MovingOF,Queue)==0x160);
struct TargetOF { std::uint8_t Pad[0x50]; std::int32_t Identity; };
static_assert(offsetof(TargetOF,Identity)==0x50);
// Private recovered callees have no shared declaration; use their patched entry addresses.
void RotateOF(Triple* vector,float radians) { leaf::Rotate_Vec2_By_Angle_KS_Entry(&vector->X,radians); }
float WrapOF(float degrees) { return ::Wrap_Degrees_180(degrees); }
float RadiansOF(float degrees) { return ((3.1415927410125732f*2.0f)/360.0f)*degrees; }
std::uint32_t BitsOF(float x) { std::uint32_t u; std::memcpy(&u,&x,4); return u; }
float FloatOF(std::uint32_t u) { float x; std::memcpy(&x,&u,4); return x; }
float SinOF(float x) { return (BitsOF(x)&0x7f800000)>0x1d000000 ? foundation::Sine(x) : x; }
float CosOF(float x) { return (BitsOF(x)&0x7f800000)>0x1d000000 ? foundation::Cosine(x) : 1.0f; }
float SqrtOF(float x) { return foundation::Square_Root(x); }
float AcosOF(float x) { return foundation::Arc_Cosine(x); }
void NormalizeOF(Triple* v) { leaf::Normalize_Vector3_Fast_BP(v); }
float FullTurnOF(float x) { return static_cast<float>(3.141592653589793*2.0-static_cast<double>(x)); }
struct TurnOF { std::uint8_t Pad[0xc4]; Triple Destination; std::uint8_t PadD0[0x14]; Triple Direction; std::uint8_t PadF0[0x30]; std::uint8_t Active; std::uint8_t Pad121[0x7f]; float Radius; };
static_assert(offsetof(TurnOF,Destination)==0xc4); static_assert(offsetof(TurnOF,Direction)==0xe4); static_assert(offsetof(TurnOF,Active)==0x120); static_assert(offsetof(TurnOF,Radius)==0x1a0);
}
namespace leaf {
void Queue_Movement_OF(void* object,float* position,float seconds,float x,float y,float z,std::uint8_t polar,void* target,std::uint8_t disabled,std::uint8_t extra) {
    auto* self=static_cast<MovingOF*>(object);
    const bool longMove=!(1.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())>=seconds);
    if(!longMove && !self->Queue) return;
    foundation::free_dynamic_vector_storage(object);
    StackTripleOF deltaSlot{{x,y,z},0}; auto& delta=deltaSlot.Value;
    if(polar) { delta={0.0f,-x,0.0f}; Rotate_Float_Pair_By_Angle_KS_Entry(&delta,RadiansOF(-y)); RotateOF(&delta,RadiansOF(z)); }
    position[0]=delta.X+position[0]; position[1]=delta.Y+position[1]; position[2]=delta.Z+position[2];
    MoveOF record{};
    record.Position=longMove ? self->Position : Triple{position[0],position[1],position[2]};
    record.Delta=delta; record.Time=self->Time;
    record.Mode=longMove ? 1 : 2; record.Identity=longMove ? -1 : (target ? static_cast<TargetOF*>(target)->Identity : -1);
    record.MinusOne=-1; record.Blend[0]=0.5f; record.Blend[3]=longMove ? 0.5f : 0.0f;
    record.Weight=longMove ? 0.5f : 0.0f; record.Duration=300; record.Enabled=disabled^1;
    if(!longMove) { self->Position.X=position[0]; self->Position.Y=position[1]; self->Position.Z=position[2]; record.Extra=target ? extra : 0; }
    Insert_Position_Key(object,&record);
    if(longMove) {
        record.Position={position[0],position[1],position[2]};
        record.Identity=target ? static_cast<TargetOF*>(target)->Identity : -1;
        record.Time=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*seconds)))+static_cast<std::uint32_t>(self->Time));
        record.Extra=target ? extra : 0;
        Insert_Position_Key(object,&record);
    }
}
REIMPL_REPLACE(0x1404ab990,leaf::Queue_Movement_OF);
bool Tangent_From_Point_OF(void* object,const float* position,float heading,const float* point,std::uint8_t side,float* out,float* sweep) {
    auto* self=static_cast<TurnOF*>(object);
    float a=RadiansOF(heading),sn=SinOF(a),cs=CosOF(a),r=self->Radius;
    float cx,cy,cz;
    if(side) { cx=position[0]+r*(-sn); cy=position[1]+cs*r; cz=position[2]+r*0.0f; }
    else { cx=position[0]-r*(-sn); cy=position[1]-r*cs; cz=position[2]-r*0.0f; }
    r=self->Radius;
    float dx=point[0]-cx,dy=point[1]-cy,dz=point[2]-cz;
    float distance=SqrtOF((dx*dx+dy*dy)+dz*dz);
    float extent=r>distance ? r : distance; // MAXSS selects distance for unordered/equal.
    float tangent=SqrtOF(extent*extent-r*r);
    float angle=AcosOF(tangent/extent);
    StackTripleOF directionSlot{{cx-point[0],cy-point[1],cz-point[2]},0}; auto& direction=directionSlot.Value; NormalizeOF(&direction);
    if(!side) angle=-angle;
    cs=CosOF(angle); sn=SinOF(angle);
    float pz=point[2],py=point[1];
    out[0]=(direction.X*cs-direction.Y*sn)*tangent+point[0];
    out[2]=direction.Z*tangent+pz;
    out[1]=(direction.X*sn+direction.Y*cs)*tangent+py;
    StackTripleOF eulerSlot; auto& euler=eulerSlot.Value; Direction_To_Euler_BV(&euler,out,point);
    float difference=WrapOF(euler.Z-heading);
    a=RadiansOF(euler.Z); *sweep=RadiansOF(std::fabs(difference));
    sn=SinOF(a); cs=CosOF(a); a=RadiansOF(heading);
    float startSin=SinOF(a),startCos=CosOF(a);
    if((side ? 1.0f : -1.0f)*(startCos*sn-startSin*cs)<0.0f) *sweep=FullTurnOF(*sweep);
    return true;
}
REIMPL_REPLACE(0x14059c1c0,leaf::Tangent_From_Point_OF);
bool Tangent_To_Destination_OF(void* object,const float* position,float heading,std::uint8_t side,float* out,float* sweep) {
    auto* self=static_cast<TurnOF*>(object);
    if(!self->Active) { out[0]=self->Destination.X; out[1]=self->Destination.Y; out[2]=self->Destination.Z; return true; }
    StackTripleOF directionSlot{{self->Destination.X-position[0],self->Destination.Y-position[1],0.0f},0}; auto& direction=directionSlot.Value; NormalizeOF(&direction);
    float length=SqrtOF((direction.Y*direction.Y+direction.X*direction.X)+direction.Z*direction.Z);
    if(length==0.0f) { out[0]=position[0]; out[1]=position[1]; out[2]=position[2]; *sweep=WrapOF(heading-self->Direction.Z)*RadiansOF(1.0f); return true; }
    Degrees_To_Cos_Sin_LB_Entry(&self->Direction,&direction.X);
    float perpendicular=-direction.Y;
    float radians=RadiansOF(heading),sn=SinOF(radians),cs=CosOF(radians);
    StackTripleOF tempSlot{{cs,sn,0.0f},0}; auto& temp=tempSlot.Value; NormalizeOF(&temp);
    float r=self->Radius;
    float cx=self->Destination.X,cy=self->Destination.Y,cz=self->Destination.Z;
    if(side) { cx+=perpendicular*r; cy+=r*direction.X; cz+=r*0.0f; }
    else { cx-=perpendicular*r; cy-=r*direction.X; cz-=r*0.0f; }
    float dy=position[1]-cy,dx=position[0]-cx,dz=position[2]-cz;
    float distance=SqrtOF((dy*dy+dx*dx)+dz*dz),extent=r>distance ? r : distance;
    float tangent=SqrtOF(extent*extent-r*r),angle=AcosOF(tangent/extent);
    direction={cx-position[0],cy-position[1],cz-position[2]}; NormalizeOF(&direction);
    if(side) angle=-angle;
    RotateOF(&direction,angle);
    temp={direction.X*tangent+position[0],direction.Y*tangent+position[1],direction.Z*tangent+position[2]};
    out[2]=temp.Z; temp.Z-=cz; out[1]=temp.Y; temp.Y-=cy; out[0]=temp.X; temp.X-=cx;
    NormalizeOF(&temp);
    direction={self->Destination.X-cx,self->Destination.Y-cy,self->Destination.Z-cz}; NormalizeOF(&direction);
    float vy=direction.Y,vx=direction.X;
    angle=AcosOF((direction.Y*temp.Y+direction.X*temp.X)+direction.Z*temp.Z);
    *sweep=angle;
    if((side ? -1.0f : 1.0f)*(vy*temp.X-vx*temp.Y)>0.0f) *sweep=FullTurnOF(angle);
    return true;
}
REIMPL_REPLACE(0x14059c640,leaf::Tangent_To_Destination_OF);
}

namespace {
struct FloatPairOF { float First, Second; };
static_assert(sizeof(FloatPairOF)==8); static_assert(offsetof(FloatPairOF,First)==0); static_assert(offsetof(FloatPairOF,Second)==4);
struct IteratorPairOF { void* First; void* Last; };
static_assert(offsetof(IteratorPairOF,First)==0); static_assert(offsetof(IteratorPairOF,Last)==8);
void SwapOF(FloatPairOF* a,FloatPairOF* b) { float x=a->First,y=a->Second; a->First=b->First; a->Second=b->Second; b->First=x; b->Second=y; }
template<bool Second> float KeyOF(const FloatPairOF* p) { if constexpr(Second) return p->Second; else return p->First; }
// Scalar spelling of the original four-record-unrolled partition. Unordered keys
// follow the equal-key path, exactly as COMISS / JA does in both instantiations.
template<bool Second> void* PartitionOF(void* result,void* begin,void* end) {
    auto* first=static_cast<FloatPairOF*>(begin); auto* last=static_cast<FloatPairOF*>(end);
    auto* pivot=first+((last-first)>>1);
    reimpl::original<void (*)(void*,void*,void*)>(Second ? 0x1405a9e80 : 0x1405a9bf0)(first,pivot,last-1);
    auto* equalEnd=pivot+1;
    while(first<pivot && !(KeyOF<Second>(pivot-1)>KeyOF<Second>(pivot)) && !(KeyOF<Second>(pivot)>KeyOF<Second>(pivot-1))) --pivot;
    while(equalEnd<last && !(KeyOF<Second>(equalEnd)>KeyOF<Second>(pivot)) && !(KeyOF<Second>(pivot)>KeyOF<Second>(equalEnd))) ++equalEnd;
    auto* forward=equalEnd; auto* backward=pivot;
    for(;;) {
        for(;forward<last;++forward) {
            if(KeyOF<Second>(pivot)>KeyOF<Second>(forward)) continue;
            if(KeyOF<Second>(forward)>KeyOF<Second>(pivot)) break;
            if(equalEnd!=forward) SwapOF(equalEnd,forward);
            ++equalEnd;
        }
        for(;first<backward;--backward) {
            if(KeyOF<Second>(backward-1)>KeyOF<Second>(pivot)) continue;
            if(KeyOF<Second>(pivot)>KeyOF<Second>(backward-1)) break;
            --pivot; if(pivot!=backward-1) SwapOF(pivot,backward-1);
        }
        if(backward==first) {
            if(forward==last) { auto* out=static_cast<IteratorPairOF*>(result); out->First=pivot; out->Last=equalEnd; return result; }
            if(equalEnd!=forward) SwapOF(pivot,equalEnd);
            SwapOF(pivot,forward); ++forward; ++pivot; ++equalEnd;
        } else {
            --backward;
            if(forward==last) { --pivot; if(backward!=pivot) SwapOF(backward,pivot); --equalEnd; SwapOF(pivot,equalEnd); }
            else { SwapOF(forward,backward); ++forward; }
        }
    }
}
}
namespace leaf {
void* Partition_First_Float_OF(void* result,void* first,void* last) { return PartitionOF<false>(result,first,last); }
REIMPL_REPLACE(0x1405aa130,leaf::Partition_First_Float_OF);
void* Partition_Second_Float_OF(void* result,void* first,void* last) { return PartitionOF<true>(result,first,last); }
REIMPL_REPLACE(0x1405aa4d0,leaf::Partition_Second_Float_OF);
void* Partition_Goal_Weights_OF(void* result,std::uint32_t* firstEnd,std::uint32_t* lastBegin,void* weights) {
    auto* left=lastBegin+1;
    auto* middle=firstEnd-((firstEnd-lastBegin)>>1);
    auto span=firstEnd-left;
    auto* right=firstEnd;
    if(span>40) {
        auto step=(span+1)>>3;
        Sort_Three_Goal_Keys_KN(firstEnd,firstEnd-step,firstEnd-step*2,weights);
        Sort_Three_Goal_Keys_KN(middle+step,middle,middle-step,weights);
        Sort_Three_Goal_Keys_KN(left+step*2,left+step,left,weights);
        right=firstEnd-step; left+=step;
    }
    Sort_Three_Goal_Keys_KN(right,middle,left,weights);
    auto* equalBegin=middle-1;
    while(middle<firstEnd) {
        auto key=middle[-1]; float a=Query_Goal_Record_Weight_CX(weights,*middle); float b=Query_Goal_Record_Weight_CX(weights,key);
        if(b>a) break;
        key=*middle; a=Query_Goal_Record_Weight_CX(weights,middle[-1]); b=Query_Goal_Record_Weight_CX(weights,key);
        if(b>a) break;
        if(firstEnd<=++middle) break;
    }
    while(lastBegin<equalBegin) {
        auto key=middle[-1]; float a=Query_Goal_Record_Weight_CX(weights,equalBegin[-1]); float b=Query_Goal_Record_Weight_CX(weights,key);
        if(b>a) break;
        key=equalBegin[-1]; a=Query_Goal_Record_Weight_CX(weights,middle[-1]); b=Query_Goal_Record_Weight_CX(weights,key);
        if(b>a) break;
        if(--equalBegin<=lastBegin) break;
    }
    auto* backward=equalBegin; auto* forward=middle;
    for(;;) {
        while(lastBegin<backward) {
            auto key=backward[-1]; float a=Query_Goal_Record_Weight_CX(weights,middle[-1]); float b=Query_Goal_Record_Weight_CX(weights,key);
            if(!(b>a)) {
                key=middle[-1]; a=Query_Goal_Record_Weight_CX(weights,backward[-1]); b=Query_Goal_Record_Weight_CX(weights,key);
                if(b>a) break;
                if(equalBegin!=backward) std::swap(equalBegin[-1],backward[-1]);
                --equalBegin;
            }
            --backward;
        }
        while(forward<firstEnd) {
            auto key=middle[-1]; float a=Query_Goal_Record_Weight_CX(weights,*forward); float b=Query_Goal_Record_Weight_CX(weights,key);
            if(!(b>a)) {
                key=*forward; a=Query_Goal_Record_Weight_CX(weights,middle[-1]); b=Query_Goal_Record_Weight_CX(weights,key);
                if(b>a) break;
                ++middle; if(middle!=forward+1) std::swap(middle[-1],*forward);
            }
            ++forward;
        }
        if(forward==firstEnd) {
            if(backward==lastBegin) { auto* out=static_cast<IteratorPairOF*>(result); out->First=middle; out->Last=equalBegin; return result; }
            --middle; if(equalBegin!=backward) std::swap(*middle,equalBegin[-1]);
            std::swap(*middle,backward[-1]); --equalBegin; --backward;
        } else {
            auto* next=forward+1;
            if(backward==lastBegin) {
                if(next!=middle+1) std::swap(*forward,*middle);
                std::swap(*middle,*equalBegin); ++equalBegin; ++middle;
            } else { std::swap(backward[-1],*forward); --backward; }
            forward=next;
        }
    }
}
REIMPL_REPLACE(0x1406c7260,leaf::Partition_Goal_Weights_OF);
}

namespace {
struct StrideOF { std::uint8_t Pad[0x68]; std::uint32_t Stride; };
static_assert(offsetof(StrideOF,Stride)==0x68);
struct RectangleOF { std::uint32_t X,Y,Width,Height; };
static_assert(offsetof(RectangleOF,Width)==8); static_assert(offsetof(RectangleOF,Height)==12);
struct WeightOF { std::uint64_t Key; double Value; std::uint8_t Category; std::uint8_t Pad[7]; };
static_assert(sizeof(WeightOF)==24); static_assert(offsetof(WeightOF,Key)==0); static_assert(offsetof(WeightOF,Value)==8); static_assert(offsetof(WeightOF,Category)==16);
struct PathRecordOF { float X,Y; std::uint8_t Pad[44]; };
static_assert(sizeof(PathRecordOF)==52); static_assert(offsetof(PathRecordOF,X)==0); static_assert(offsetof(PathRecordOF,Y)==4);
struct PathOF { std::uint8_t Pad[0x18]; game_stl::Vector<PathRecordOF> Records; std::uint8_t Pad30[0x18]; std::int32_t Mode; std::uint8_t Pad4C[0x1c]; float Offset; };
static_assert(offsetof(PathOF,Records)==0x18); static_assert(offsetof(PathOF,Mode)==0x48); static_assert(offsetof(PathOF,Offset)==0x68);
void Normalize2OF(float& x,float& y,float squared) {
    if(squared>0.0f) {
        float half=squared*0.5f;
        auto bits=static_cast<std::uint32_t>(0x5f375a86-static_cast<std::int32_t>(BitsOF(squared))/2);
        float scale=FloatOF(bits);
        scale=scale*(1.5f-(half*scale)*scale);
        scale=scale*(1.5f-(half*scale)*scale);
        x=x*scale; y=y*scale;
    }
}
}
namespace leaf {
void* Grow_Grid_Rectangle_OF(void* object,const std::int32_t* values,const std::int32_t* occupied,std::uint32_t maxWidth,std::uint32_t maxHeight,void* result,std::uint8_t checkLeft,std::uint8_t checkTop) {
    const auto stride=static_cast<StrideOF*>(object)->Stride;
    const std::int32_t value=values[0];
    std::uint32_t width=1,height=1,chosenWidth=maxWidth,chosenHeight=maxHeight;
    bool columnBlocked=false,rowBlocked=false,cornerBlocked=false;
    if(maxWidth==0) goto limit;
    do {
        if(height>maxHeight) goto limit;
        {
            auto* v=values+width; auto* o=occupied+width;
            for(std::uint32_t j=0;j<height;++j,v+=stride,o+=stride) if(*v!=value || *o!=-1) { columnBlocked=true; break; }
            v=values+static_cast<std::uint32_t>(height*stride); o=occupied+static_cast<std::uint32_t>(height*stride);
            for(std::uint32_t j=0;j<width;++j,++v,++o) if(*v!=value || *o!=-1) { rowBlocked=true; break; }
            if(*v!=value || *o!=-1) cornerBlocked=true;
        }
        if(columnBlocked || cornerBlocked) {
            if(rowBlocked) goto limit;
            chosenWidth=std::min(width,maxWidth); chosenHeight=std::min(height+1,maxHeight);
            goto growRows;
        }
        ++width;
        if(rowBlocked) { chosenWidth=std::min(width,maxWidth); chosenHeight=std::min(height,maxHeight); goto growColumns; }
        ++height;
    } while(width<=maxWidth);
    chosenHeight=std::min(height,maxHeight); goto finish;
limit:
    chosenWidth=std::min(width,maxWidth); chosenHeight=std::min(height,maxHeight);
    if(rowBlocked) { if(!columnBlocked) goto growColumns; goto finish; }
    if(!(columnBlocked || cornerBlocked)) goto finish;
growRows:
    {
        bool blocked=false;
        while(chosenHeight<chosenWidth*2U) {
            if(maxHeight<chosenHeight) { chosenHeight=maxHeight; goto finish; }
            if(blocked) goto finish;
            const auto index=static_cast<std::uint32_t>(chosenHeight*stride);
            auto* o=occupied+index;
            if(checkLeft && o[-1]!=o[-static_cast<std::ptrdiff_t>(stride)-1]) goto finish;
            if(o[chosenWidth]!=o[static_cast<std::ptrdiff_t>(chosenWidth)-stride]) goto finish;
            for(std::uint32_t j=0;j<chosenWidth;++j) if(values[index+j]!=value || o[j]!=-1) { blocked=true; break; }
            if(!blocked) ++chosenHeight;
        }
        if(maxHeight<chosenHeight) chosenHeight=maxHeight;
        goto finish;
    }
growColumns:
    {
        bool blocked=false;
        while(chosenWidth<chosenHeight*2U) {
            if(maxWidth<chosenWidth) { chosenWidth=maxWidth; goto finish; }
            if(blocked) goto finish;
            auto* v=values+chosenWidth; auto* o=occupied+chosenWidth;
            if(checkTop && o[-static_cast<std::ptrdiff_t>(stride)]!=o[1-static_cast<std::ptrdiff_t>(stride)]) goto finish;
            for(std::uint32_t j=0;j<chosenHeight;++j,v+=stride,o+=stride) if(*v!=value || *o!=-1) { blocked=true; break; }
            if(!blocked) ++chosenWidth;
        }
        if(maxWidth<chosenWidth) chosenWidth=maxWidth;
    }
finish:
    auto* out=static_cast<RectangleOF*>(result);
    if((chosenWidth==2 && chosenHeight==1) || (chosenWidth==1 && chosenHeight==2)) { out->Width=1; out->Height=1; }
    else { out->Width=chosenWidth; out->Height=chosenHeight; }
    return result;
}
REIMPL_REPLACE(0x14050cf80,leaf::Grow_Grid_Rectangle_OF);
bool Compare_Weighted_Ratio_OF(const void* first,const void* second,float threshold,std::uint8_t category) {
    auto* a=static_cast<const game_stl::Vector<WeightOF>*>(first);
    auto* b=static_cast<const game_stl::Vector<WeightOF>*>(second);
    const auto countA=static_cast<std::int32_t>(a->Last-a->First),countB=static_cast<std::int32_t>(b->Last-b->First);
    float total=0.0f;
    for(std::int32_t i=0;i<countA;++i) if(a->First[i].Key && a->First[i].Category==category) total=total+static_cast<float>(a->First[i].Value);
    float ratio=0.0f;
    for(std::int32_t i=0;i<countB;++i) {
        if(b->First[i].Key && b->First[i].Category==category) {
            float av=static_cast<float>(a->First[i].Value);
            // JAE rejects nonpositive values but allows unordered operands.
            if(!(av<=0.0f)) {
                float bv=static_cast<float>(b->First[i].Value);
                if(!(bv<=0.0f)) ratio=ratio+(bv/av)*(av/total);
            }
        }
    }
    return !(ratio>threshold); // SETBE includes unordered.
}
REIMPL_REPLACE(0x14072ac70,leaf::Compare_Weighted_Ratio_OF);
float* Path_Bisector_OF(void* object,float* out,std::uint32_t index) {
    auto* self=static_cast<PathOF*>(object);
    auto count=static_cast<std::uint32_t>(self->Records.Last-self->Records.First);
    if(count<2) { out[0]=0.0f; out[1]=0.0f; out[2]=0.0f; out[3]=0.0f; return out; }
    if(count<index+2U) index=count-2;
    auto get=[&](std::uint32_t i) { return static_cast<PathRecordOF*>(Get_Entry_Clamped(&self->Records,i)); };
    float x,y,nextX,nextY;
    if(index+2U<count) {
        auto* a=get(index); auto* b=get(index+1); y=b->Y-a->Y; x=b->X-a->X;
        a=get(index+1); b=get(index+2); nextY=b->Y-a->Y; nextX=b->X-a->X;
    } else { auto* a=get(count-2); auto* b=get(count-1); y=b->Y-a->Y; x=b->X-a->X; nextY=y; nextX=x; }
    Normalize2OF(x,y,x*x+y*y); Normalize2OF(nextX,nextY,nextX*nextX+nextY*nextY);
    auto* point=get(index+1); float py=point->Y,px=point->X;
    float remaining=Path_Length_After_CD(&self->Records,index+1);
    if(std::fabs(self->Offset)>remaining && self->Mode==1) { remaining+=self->Offset; py=y*remaining+py; px=px+x*remaining; }
    nextY=y+nextY; nextX=x+nextX;
    float length=SqrtOF(nextY*nextY+nextX*nextX);
    float ox=x,oy=y;
    if(!(0.01f>length)) { ox=nextX; oy=nextY; Normalize2OF(ox,oy,nextY*nextY+nextX*nextX); }
    out[2]=ox; out[3]=oy; out[0]=px; out[1]=py;
    length=SqrtOF(ox*ox+oy*oy);
    if(length>0.0f) { float scale=1.0f/length; out[3]=scale*out[3]; out[2]=scale*out[2]; }
    return out;
}
REIMPL_REPLACE(0x1405c5060,leaf::Path_Bisector_OF);
}

namespace {
struct FormationListOF { std::uint8_t Pad[0x10]; void** Objects; std::int32_t Count; };
static_assert(offsetof(FormationListOF,Objects)==0x10); static_assert(offsetof(FormationListOF,Count)==0x18);
struct FormationOwnerOF { std::uint8_t Pad[0x110]; FormationListOF* List; };
static_assert(offsetof(FormationOwnerOF,List)==0x110);
struct TransformOF { Triple Position; Triple Angles; };
static_assert(sizeof(TransformOF)==0x18); static_assert(offsetof(TransformOF,Position)==0); static_assert(offsetof(TransformOF,Angles)==12);
struct HistoryOF { std::uint8_t Pad[0x10]; TransformOF* Records; std::uint8_t Pad18[8]; std::int32_t Index; std::uint8_t Wrapped; };
static_assert(offsetof(HistoryOF,Records)==0x10); static_assert(offsetof(HistoryOF,Index)==0x20); static_assert(offsetof(HistoryOF,Wrapped)==0x24);
struct FormationObjectOF { std::uint8_t Pad[0x78]; TransformOF Transform; std::uint8_t Pad90[0x50]; HistoryOF* History; std::uint8_t PadE8[0x1c8]; FormationOwnerOF* Formation; };
static_assert(offsetof(FormationObjectOF,Transform)==0x78); static_assert(offsetof(FormationObjectOF,History)==0xe0); static_assert(offsetof(FormationObjectOF,Formation)==0x2b0);
struct FormationBehaviorOF { std::uint8_t Pad[0x28]; FormationObjectOF* Object; };
static_assert(offsetof(FormationBehaviorOF,Object)==0x28);
struct NestedMapOF { std::uint8_t Flag; std::uint8_t Pad[3]; float Load; void* Head; std::uint64_t Count; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask, BucketCount; };
static_assert(sizeof(NestedMapOF)==0x40); static_assert(offsetof(NestedMapOF,Flag)==0); static_assert(offsetof(NestedMapOF,Load)==4); static_assert(offsetof(NestedMapOF,Head)==8); static_assert(offsetof(NestedMapOF,Count)==16); static_assert(offsetof(NestedMapOF,Buckets)==24); static_assert(offsetof(NestedMapOF,Mask)==48); static_assert(offsetof(NestedMapOF,BucketCount)==56);
struct NestedNodeOF { NestedNodeOF* Next; NestedNodeOF* Previous; std::int32_t Key; std::uint8_t Pad[4]; NestedMapOF Map; };
static_assert(sizeof(NestedNodeOF)==0x58); static_assert(offsetof(NestedNodeOF,Next)==0); static_assert(offsetof(NestedNodeOF,Previous)==8); static_assert(offsetof(NestedNodeOF,Key)==16); static_assert(offsetof(NestedNodeOF,Map)==24);
struct NestedBucketOF { NestedNodeOF* First; NestedNodeOF* Last; };
static_assert(sizeof(NestedBucketOF)==16); static_assert(offsetof(NestedBucketOF,First)==0); static_assert(offsetof(NestedBucketOF,Last)==8);
struct NestedTableOF { std::uint8_t Pad[4]; float Load; NestedNodeOF* Head; std::uint64_t Count; NestedBucketOF* Buckets; void* End; void* Capacity; std::uint64_t Mask,BucketCount; };
static_assert(offsetof(NestedTableOF,Load)==4); static_assert(offsetof(NestedTableOF,Head)==8); static_assert(offsetof(NestedTableOF,Count)==16); static_assert(offsetof(NestedTableOF,Buckets)==24); static_assert(offsetof(NestedTableOF,Mask)==48); static_assert(offsetof(NestedTableOF,BucketCount)==56);
struct InsertResultOF { NestedNodeOF* Node; std::uint8_t Inserted; };
static_assert(offsetof(InsertResultOF,Node)==0); static_assert(offsetof(InsertResultOF,Inserted)==8);
float UnsignedFloatOF(std::uint64_t x) { if(x>>63) { float a=static_cast<float>((x>>1)|(x&1)); return a+a; } return static_cast<float>(static_cast<std::int64_t>(x)); }
std::uint64_t FloatUnsignedOF(float x) {
    std::uint64_t high=0;
    if(x>=9223372036854775808.0f) { x-=9223372036854775808.0f; if(x<9223372036854775808.0f) high=0x8000000000000000ULL; }
    return static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(x)))+high;
}
}
namespace leaf {
float* Formation_Position_OF(void* behavior,void* object,float* angles,std::uint8_t* fallback) {
    auto* self=static_cast<FormationBehaviorOF*>(behavior);
    auto* leader=self->Object; auto* formation=leader->Formation; auto* history=leader->History;
    if(!formation) return reimpl::at<float>(0x140b395b8);
    *fallback=0;
    auto* list=formation->List;
    if(!list->Objects || list->Count<=0) return reimpl::at<float>(0x140b395b8);
    const std::int32_t count=list->Count;
    std::int32_t index=0;
    while(index<count && list->Objects[index]!=object) ++index;
    if(index==count || --index<0) return reimpl::at<float>(0x140b395b8);
    index=std::min(index,17);
    auto* offsets=reimpl::at<Triple>(0x140a44010);
    float scale=*reimpl::at<float>(0x140a440e8);
    float y=offsets[index].Y*scale,z=offsets[index].Z*scale,x=(offsets[index].X/2.0f)*scale;
    std::int32_t ringSize=behaviors::Squad_Leader_Trail_Size();
    std::int32_t sample=(history->Index-((ringSize-*reimpl::at<std::int32_t>(0x140a440f0))/9)*(index>>1))-20;
    bool historical=true;
    if(sample<0) { sample+=ringSize; if(sample>history->Index && !history->Wrapped) { sample=0; *fallback=1; historical=false; } }
    auto* transform=history->Records+sample;
    if(!transform) return reimpl::at<float>(0x140b395b8);
    TransformOF value=*transform;
    if(!historical) value=self->Object->Transform;
    float a=RadiansOF(value.Angles.Z),cs=CosOF(a),sn=SinOF(a);
    float rotatedY=sn*x+cs*y,rotatedX=cs*x-sn*y;
    a=RadiansOF(value.Angles.Y); cs=CosOF(a); sn=SinOF(a);
    float rotatedZ=cs*z-sn*rotatedX;
    a=RadiansOF(value.Angles.X); float finalCos=CosOF(a),finalSin=SinOF(a);
    auto* out=reimpl::at<Triple>(0x140b395c8);
    out->X=cs*rotatedX+sn*z+value.Position.X;
    out->Z=finalCos*rotatedZ+finalSin*rotatedY+value.Position.Z;
    out->Y=(finalCos*rotatedY-finalSin*rotatedZ)+value.Position.Y;
    if(angles) { angles[0]=value.Angles.X; angles[1]=value.Angles.Y; angles[2]=value.Angles.Z; }
    return &out->X;
}
REIMPL_REPLACE(0x1405c3d10,leaf::Formation_Position_OF);
void* Insert_Nested_Map_OF(void* object,void* result,const std::uint32_t* key) {
    auto* table=static_cast<NestedTableOF*>(object); auto* out=static_cast<InsertResultOF*>(result);
    const auto input=*key; auto hashInput=(input^0xdeadbeefU)&0x7fffffffU;
    auto raw=static_cast<std::int32_t>((hashInput%127773U)*16807U-(hashInput/127773U)*2836U);
    const auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(raw<0 ? raw+0x7fffffff : raw));
    auto bucket=table->Buckets[hash&table->Mask];
    auto* position=table->Head; auto* node=bucket.Last;
    if(node!=table->Head) {
        while(static_cast<std::int32_t>(input)<node->Key) { position=node; if(node==bucket.First) goto allocate; node=node->Previous; }
        position=node->Next;
        if(static_cast<std::int32_t>(input)<=node->Key) { out->Node=node; out->Inserted=0; return result; }
    }
allocate:
    if(table->Count==0x2e8ba2e8ba2e8baULL) throw std::length_error("Terrain map too large");
    auto* fresh=static_cast<NestedNodeOF*>(game_stl::Game_New(0x58));
    fresh->Map={};
    auto release=[](NestedNodeOF* n){if(n->Map.Buckets.First)game_stl::Deallocate_Bytes(n->Map.Buckets.First,(n->Map.Buckets.End-n->Map.Buckets.First)*8);if(n->Map.Head)game_stl::Game_Delete(n->Map.Head,0x20);game_stl::Game_Delete(n,0x58);};
    std::unique_ptr<NestedNodeOF,decltype(release)> pending(fresh,release);
    fresh->Key=static_cast<std::int32_t>(*key); fresh->Map.Flag=0; fresh->Map.Load=0.0f; fresh->Map.Head=nullptr; fresh->Map.Count=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20)); head->Next=head; head->Prev=head;
    fresh->Map.Head=head; fresh->Map.Buckets={}; fresh->Map.Mask=7; fresh->Map.BucketCount=8; fresh->Map.Load=1.0f;
    Assign_Qword_Storage_KO(&fresh->Map.Buckets,16,reinterpret_cast<std::uint64_t>(fresh->Map.Head));
    auto count=table->Count; auto buckets=table->BucketCount;
    float load=UnsignedFloatOF(count+1)/UnsignedFloatOF(buckets);
    if(load>table->Load) {
        float needed=std::ceil(UnsignedFloatOF(count+1)/table->Load);
        auto minimum=std::max<std::uint64_t>(8,FloatUnsignedOF(needed));
        auto requested=buckets;
        if(buckets<minimum) { if(buckets<512) requested=buckets*8; if(buckets>=512 || requested<minimum) requested=minimum; }
        Rehash_Integer_Table_KU(object,requested);
        bucket=table->Buckets[hash&table->Mask]; position=table->Head; node=bucket.Last;
        if(node!=position) {
            position=node;
            while(fresh->Key<node->Key) { if(node==bucket.First) goto link; node=node->Previous; position=node; }
            position=node->Next;
        }
link:
        count=table->Count;
    }
    auto* previous=position->Previous; table->Count=count+1;
    fresh->Next=position; fresh->Previous=previous; previous->Next=fresh; position->Previous=fresh;
    auto& destination=table->Buckets[hash&table->Mask];
    if(destination.First==table->Head) { destination.First=fresh; destination.Last=fresh; }
    else if(destination.First==position) destination.First=fresh;
    else if(destination.Last==previous) destination.Last=fresh;
    out->Node=pending.release(); out->Inserted=1; return result;
}
REIMPL_REPLACE(0x1405f12a0,leaf::Insert_Nested_Map_OF);
}
