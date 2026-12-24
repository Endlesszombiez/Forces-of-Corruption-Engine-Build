#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

#include "game/camera/effect_parameters.hpp"
#include "game/leaf/leaf_ke/image_pixels.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/render/plane_dispatch.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "game/render/lightning.hpp"
#include "game/render/renderable.hpp"
#include "game/foundation/random_state.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/cable_color.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include "game/render/color_conversion.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/threading/thread_identity.hpp"
// Closure group ach. Layouts and names follow the instructions at each registered VA.
#include "core/hook.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

// CODEX_READY's uninitialized-stack ruling: the original copies these unwritten fields.
#pragma warning(push)
#pragma warning(disable: 4700 4701)
#pragma float_control(precise, on, push)

namespace {
using I = std::int32_t;
using U = std::uint32_t;
using Q = std::uint64_t;
struct Vec3_ACH { float X, Y, Z; };
static_assert(offsetof(Vec3_ACH,X)==0 && offsetof(Vec3_ACH,Y)==4 && offsetof(Vec3_ACH,Z)==8);
struct Color_ACH { float Values[4]; };
static_assert(offsetof(Color_ACH,Values)==0 && sizeof(Color_ACH)==16);
// The 15 dwords copied by 7b7ff0; only Position, Weight and Segment_Length are
// initialized by Add_Cable_Point. Other vectors retain their original stack bytes.
struct Cable_Point_ACH {
    Vec3_ACH Position, Tangent, Normal;
    float Weight;
    Vec3_ACH Color;
    float Coordinate, Segment_Length;
};
static_assert(sizeof(Cable_Point_ACH)==0x3c);
#define ACH_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
ACH_FIELD(Cable_Point_ACH,Position,0); ACH_FIELD(Cable_Point_ACH,Tangent,0xc);
ACH_FIELD(Cable_Point_ACH,Normal,0x18); ACH_FIELD(Cable_Point_ACH,Weight,0x24);
ACH_FIELD(Cable_Point_ACH,Color,0x28); ACH_FIELD(Cable_Point_ACH,Coordinate,0x34);
ACH_FIELD(Cable_Point_ACH,Segment_Length,0x38);
using Point_Vector_ACH = game_stl::Vector<Cable_Point_ACH>;
struct Vertex80_ACH { std::uint8_t Bytes[0x50]; };
// Cable rendering parameters: established by 7b3300, 7b35c0 and 7b4450.
struct Cable_Settings_ACH {
    void* Texture;
    game_stl::String Texture_Name;
    float Width, Total_Length;
    U Mode;
    std::uint8_t Pad34[4];
    Point_Vector_ACH Points;
    game_stl::Vector<Vertex80_ACH> Vertices0, Vertices1;
    std::uint8_t Pad80[0x18];
    I Selected_Point;
    std::uint8_t Pad9c[4];
    float Transform[14];
    std::uint8_t Padd8[0xc];
    float Parameter1, Parameter2, Parameter3;
    float Basis[12];
    Color_ACH Start_Color, End_Color;
    std::uint8_t Pad140[4];
    float Detail;
    std::uint8_t Flag148, Dirty;
};
ACH_FIELD(Cable_Settings_ACH,Texture,0); ACH_FIELD(Cable_Settings_ACH,Texture_Name,8);
ACH_FIELD(Cable_Settings_ACH,Width,0x28); ACH_FIELD(Cable_Settings_ACH,Total_Length,0x2c);
ACH_FIELD(Cable_Settings_ACH,Mode,0x30); ACH_FIELD(Cable_Settings_ACH,Points,0x38);
ACH_FIELD(Cable_Settings_ACH,Vertices0,0x50); ACH_FIELD(Cable_Settings_ACH,Vertices1,0x68);
ACH_FIELD(Cable_Settings_ACH,Selected_Point,0x98); ACH_FIELD(Cable_Settings_ACH,Transform,0xa0);
ACH_FIELD(Cable_Settings_ACH,Parameter1,0xe4); ACH_FIELD(Cable_Settings_ACH,Parameter2,0xe8);
ACH_FIELD(Cable_Settings_ACH,Parameter3,0xec); ACH_FIELD(Cable_Settings_ACH,Basis,0xf0);
ACH_FIELD(Cable_Settings_ACH,Start_Color,0x120); ACH_FIELD(Cable_Settings_ACH,End_Color,0x130);
ACH_FIELD(Cable_Settings_ACH,Detail,0x144); ACH_FIELD(Cable_Settings_ACH,Flag148,0x148);
ACH_FIELD(Cable_Settings_ACH,Dirty,0x149);
struct Constraint_ACH;
struct Particle_ACH {
    Vec3_ACH Position, Previous_Position, Acceleration;
    std::uint8_t Fixed;
    std::uint8_t Pad25[3];
    U Index;
    std::uint8_t Pad2c[4];
    game_stl::Vector<Constraint_ACH*> Constraints;
};
ACH_FIELD(Particle_ACH,Position,0); ACH_FIELD(Particle_ACH,Previous_Position,0xc);
ACH_FIELD(Particle_ACH,Acceleration,0x18); ACH_FIELD(Particle_ACH,Fixed,0x24);
ACH_FIELD(Particle_ACH,Index,0x28); ACH_FIELD(Particle_ACH,Constraints,0x30);
static_assert(sizeof(Particle_ACH)==0x48);
// DistanceConstraintClass, vtable 1408fcd88 (RTTI checked).
struct Constraint_ACH { void* Vtable; Particle_ACH* First; Particle_ACH* Second; float Distance; };
ACH_FIELD(Constraint_ACH,Vtable,0); ACH_FIELD(Constraint_ACH,First,8);
ACH_FIELD(Constraint_ACH,Second,0x10); ACH_FIELD(Constraint_ACH,Distance,0x18);
// al3DCable: the constructor at 7b2f10 fixes all three base vtables.
struct Cable_ACH {
    void* Vtable;
    std::uint8_t Pad08[8]; void* Vtable10;
    std::uint8_t Pad18[8]; void* Vtable20;
    std::uint8_t Pad28[8]; std::uint8_t Flags;
    std::uint8_t Pad31[0x97];
    Vec3_ACH Force;
    float Damping;
    game_stl::Vector<Particle_ACH*> Particles;
    game_stl::Vector<Constraint_ACH*> Constraints;
    game_stl::Vector<void*> Collision_Bodies;
    Cable_Settings_ACH Settings;
};
ACH_FIELD(Cable_ACH,Vtable,0); ACH_FIELD(Cable_ACH,Vtable10,0x10); ACH_FIELD(Cable_ACH,Vtable20,0x20);
ACH_FIELD(Cable_ACH,Flags,0x30); ACH_FIELD(Cable_ACH,Force,0xc8); ACH_FIELD(Cable_ACH,Damping,0xd4);
ACH_FIELD(Cable_ACH,Particles,0xd8); ACH_FIELD(Cable_ACH,Constraints,0xf0);
ACH_FIELD(Cable_ACH,Collision_Bodies,0x108); ACH_FIELD(Cable_ACH,Settings,0x120);
// The tail is accessed through a separate constructor view below, because
// Settings' last flag at +149 is the cable's +269.
struct Cable_Tail_ACH {
    std::uint8_t Pad[0x240]; Color_ACH Color240, Color250;
    U Packed_Color; float Value264; std::uint8_t Pad268[0x20];
    std::uint8_t Flag288; std::uint8_t Pad289[3]; I Value28c;
};
ACH_FIELD(Cable_Tail_ACH,Color240,0x240); ACH_FIELD(Cable_Tail_ACH,Color250,0x250);
ACH_FIELD(Cable_Tail_ACH,Packed_Color,0x260); ACH_FIELD(Cable_Tail_ACH,Value264,0x264);
ACH_FIELD(Cable_Tail_ACH,Flag288,0x288); ACH_FIELD(Cable_Tail_ACH,Value28c,0x28c);
struct Parameter_ACH { std::uint8_t Pad[0x10]; const char* Name; };
ACH_FIELD(Parameter_ACH,Name,0x10);
struct Parameter_Vector_ACH { void* Vtable; Parameter_ACH** Data; I Count; U Capacity; };
ACH_FIELD(Parameter_Vector_ACH,Vtable,0); ACH_FIELD(Parameter_Vector_ACH,Data,8); ACH_FIELD(Parameter_Vector_ACH,Count,0x10);
struct Fog_Owner_ACH { std::uint8_t Pad[0x350]; void* Fog; };
ACH_FIELD(Fog_Owner_ACH,Fog,0x350);
struct Iteration_Owner_ACH { std::uint8_t Pad[0x120]; I Iterations; };
ACH_FIELD(Iteration_Owner_ACH,Iterations,0x120);
// alRenderablePlane destructor 7de1b0; member vectors have strides 24 and 12.
struct Plane_Pair_ACH { Vec3_ACH First, Second; };
ACH_FIELD(Plane_Pair_ACH,First,0); ACH_FIELD(Plane_Pair_ACH,Second,0xc);
static_assert(sizeof(Plane_Pair_ACH)==0x18);
struct Plane_ACH {
    void* Vtable; std::uint8_t Pad08[8]; void* Vtable10;
    std::uint8_t Pad18[8]; void* Vtable20;
    std::uint8_t Pad28[0xe0]; void* Material; void* Texture;
    game_stl::Vector<Plane_Pair_ACH> Pairs; game_stl::Vector<Vec3_ACH> Triples;
};
ACH_FIELD(Plane_ACH,Vtable,0); ACH_FIELD(Plane_ACH,Vtable10,0x10); ACH_FIELD(Plane_ACH,Vtable20,0x20);
ACH_FIELD(Plane_ACH,Material,0x108); ACH_FIELD(Plane_ACH,Texture,0x110);
ACH_FIELD(Plane_ACH,Pairs,0x118); ACH_FIELD(Plane_ACH,Triples,0x130);
struct Root_Result_ACH { float Root; I Status, Iterations; };
ACH_FIELD(Root_Result_ACH,Root,0); ACH_FIELD(Root_Result_ACH,Status,4); ACH_FIELD(Root_Result_ACH,Iterations,8);
struct Image_ACH { I Format, Width, Height; std::uint8_t Pad[4]; std::uint8_t* Pixels; };
ACH_FIELD(Image_ACH,Format,0); ACH_FIELD(Image_ACH,Width,4); ACH_FIELD(Image_ACH,Height,8); ACH_FIELD(Image_ACH,Pixels,0x10);

bool Editing_Blocked_ACH() {
    // Import 1407fd358 is GetCurrentThreadId (PE import table checked).
    return (*reimpl::at<U(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<U>() &&
           *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0;
}
void Copy_Point_ACH(Cable_Point_ACH* d,const Cable_Point_ACH* s) {
    d->Position.X=s->Position.X; d->Position.Y=s->Position.Y; d->Position.Z=s->Position.Z;
    d->Tangent.X=s->Tangent.X; d->Tangent.Y=s->Tangent.Y; d->Tangent.Z=s->Tangent.Z;
    d->Normal.X=s->Normal.X; d->Normal.Y=s->Normal.Y; d->Normal.Z=s->Normal.Z;
    d->Weight=s->Weight; d->Color.X=s->Color.X; d->Color.Y=s->Color.Y; d->Color.Z=s->Color.Z;
    d->Coordinate=s->Coordinate; d->Segment_Length=s->Segment_Length;
}
float Squared_Distance_ACH(const Vec3_ACH& a,const Vec3_ACH& b) {
    float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;
    x=x*x; y=y*y; z=z*z; return (y+x)+z;
}
void Release_ACH(void* object) {
    // signature from call site: e.g. 7b35f6, only rcx is live; slot 1 releases a reference.
    (*static_cast<void(***)(void*)>(object))[1](object);
}
void Retain_ACH(void* object) {
    // signature from call site: e.g. 7b442e, only rcx is live; slot 0 adds a reference.
    (*static_cast<void(***)(void*)>(object))[0](object);
}
void Assign_Text_ACH(game_stl::String* text,const char* bytes,Q size) {
    leaf::Assign_String_TA(text,bytes,size);
}
void Make_Color_ACH(Color_ACH* out,I r,I g,I b,I a) {
    engine::graphics::Color_Constructor<float*(*)(float*,I,I,I,I)>(out->Values,r,g,b,a);
}

void Reset_Settings_Fields_ACH(Cable_Settings_ACH* s) {
    s->Width=12.0f; s->Total_Length=0.0f;
    // The qword/dword stores at a0..d4 and f0..11c (including their zero halves).
    for(I i=0;i<14;++i)s->Transform[i]=0.0f;
    s->Transform[2]=1.0f; s->Transform[7]=1.0f; s->Transform[12]=1.0f;
    s->Parameter1=0.0f; s->Parameter2=0.0f; s->Parameter3=0.0f;
    for(I i=0;i<12;++i)s->Basis[i]=0.0f;
    s->Basis[0]=1.0f; s->Basis[5]=1.0f; s->Basis[10]=1.0f;
    Color_ACH color;
    Make_Color_ACH(&color,100,100,255,255);s->Start_Color=color;
    Make_Color_ACH(&color,0,0,0,0);s->End_Color=color;
}
Q Grow_Capacity_ACH(Q old,Q required) {
    constexpr Q max=0x444444444444444;
    return old>max-(old>>1)?max:((old+(old>>1))<required?required:old+(old>>1));
}
void Append_Pointer_ACH(void* vector,void* value) {
    auto* v=static_cast<game_stl::Vector<void*>*>(vector);
    if(v->Last!=v->End){*v->Last=value;++v->Last;}
    else { Q entry=reinterpret_cast<Q>(value);leaf::Insert_Qword_Vector_TB(v,v->Last,&entry); }
}
} // namespace

namespace leaf {
void Refresh_Fog_Handles_ACH(void* self) {
    // 7da500 -> 7dab80: private Refresh_Cached_Handles(Fow_Grid_Object*).
    Refresh_Fog_Cached_Handles_Entry(self);
}
REIMPL_REPLACE(0x1407da500,leaf::Refresh_Fog_Handles_ACH);
void Destroy_Root_Solver_ACH(void*) {}
REIMPL_REPLACE(0x1407d6730,leaf::Destroy_Root_Solver_ACH);
void Clear_Parameter_References_ACH(void* self) { DynamicVectorRefClass_Clear_OY(self); }
REIMPL_REPLACE(0x1407d6460,leaf::Clear_Parameter_References_ACH);
std::uintptr_t Tidy_Parameter_References_ACH(void* self) { return Tidy_Reference_Vector_MC(self); }
REIMPL_REPLACE(0x1407d90e0,leaf::Tidy_Parameter_References_ACH);
bool alRenderablePlane_False_ACH() { return false; }
REIMPL_REPLACE(0x1407de520,leaf::alRenderablePlane_False_ACH);
void Set_Cable_Parameter3_ACH(void* self,float value) { static_cast<Cable_Settings_ACH*>(self)->Parameter3=value; }
REIMPL_REPLACE(0x1407b44b0,leaf::Set_Cable_Parameter3_ACH);
const char* alRenderablePlane_Name_ACH() { return engine::graphics::Plane_Name(); }
REIMPL_REPLACE(0x1407de3e0,leaf::alRenderablePlane_Name_ACH);
void* Get_Fog_Record_ACH(void* self) { return static_cast<Fog_Owner_ACH*>(self)->Fog; }
REIMPL_REPLACE(0x1407dac70,leaf::Get_Fog_Record_ACH);
void Set_Lightning_Iterations_ACH(void* self,I value) { static_cast<Iteration_Owner_ACH*>(self)->Iterations=value; }
REIMPL_REPLACE(0x1407dd5f0,leaf::Set_Lightning_Iterations_ACH);
const char* Get_Parameter_Name_ACH(void* self) { return static_cast<Parameter_ACH*>(self)->Name; }
REIMPL_REPLACE(0x1407d8ce0,leaf::Get_Parameter_Name_ACH);
void Reset_Cable_Basis_ACH(void* self,float a,float b) {
    auto* s=static_cast<Cable_Settings_ACH*>(self);s->Parameter1=a;
    s->Basis[2]=0;s->Basis[3]=0;s->Basis[4]=0;s->Basis[7]=0;s->Basis[8]=0;s->Basis[9]=0;
    s->Parameter2=b;s->Basis[0]=1;s->Basis[1]=0;s->Basis[5]=1;s->Basis[6]=0;s->Basis[10]=1;s->Basis[11]=0;
    // rule 15: xor eax supplies stores, not a return value.
}
REIMPL_REPLACE(0x1407b4450,leaf::Reset_Cable_Basis_ACH);
void Destroy_Parameter_Vector_ACH(void* self) {
    DynamicVectorRefClass_Clear_OY(self);*static_cast<void***>(self)=engine::camera::Parameter_Vector_Table(true);
    DynamicVectorRefClass_Clear_OY(self);engine::camera::Destroy_Parameter_Vector_Base(self);
}
REIMPL_REPLACE(0x1407d6420,leaf::Destroy_Parameter_Vector_ACH);
void Reset_Cable_Point_Storage_ACH(void* self,void* storage,Q count,Q capacity) {
    auto* v=static_cast<Point_Vector_ACH*>(self);
    if(v->First)game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Cable_Point_ACH));
    v->First=static_cast<Cable_Point_ACH*>(storage);v->Last=v->First+count;v->End=v->First+capacity;
}
REIMPL_REPLACE(0x1407b7d40,leaf::Reset_Cable_Point_Storage_ACH);
void Move_Cable_Point_Range_ACH(void*,const void* first,const void* last,void* destination) {
    auto* s=static_cast<const Cable_Point_ACH*>(first);auto* end=static_cast<const Cable_Point_ACH*>(last);
    auto* d=static_cast<Cable_Point_ACH*>(destination);for(;s!=end;++s,++d)Copy_Point_ACH(d,s);
    // rule 15: rax is a loop temporary, not a deliberate result.
}
REIMPL_REPLACE(0x1407b7ff0,leaf::Move_Cable_Point_Range_ACH);
void Grow_Cable_Points_ACH(void* self,Q count) {
    auto* v=static_cast<Point_Vector_ACH*>(self);
    if(count>0x444444444444444){leaf::Throw_Container_Length_RX();__assume(0);}
    const Q size=v->size(),capacity=Grow_Capacity_ACH(v->capacity(),count);
    auto* storage=static_cast<Cable_Point_ACH*>(statics::Allocate<60>(v,capacity));
    // Funclet 1407e63d0 covers the initialized tail and relocation, after allocation.
    // Its identity call obtains the allocator, then 7b8160 frees the whole block.
    try {
        for(Q i=size;i<count;++i)std::memset(storage+i,0,sizeof(Cable_Point_ACH));
        Move_Cable_Point_Range_ACH(v,v->First,v->Last,storage);
    } catch(...) {
        void* allocator=Identity_SE(v);
        reimpl::original<void(*)(void*,void*,Q)>(0x1407b8160)(allocator,storage,capacity);
        throw;
    }
    Reset_Cable_Point_Storage_ACH(v,storage,count,capacity);
}
REIMPL_REPLACE(0x1407b7b50,leaf::Grow_Cable_Points_ACH);
void Resize_Cable_Points_ACH(void* self,Q count) {
    auto* v=static_cast<Point_Vector_ACH*>(self);const Q size=v->size();
    if(count<size){v->Last=v->First+count;return;}
    if(count>size){if(count>v->capacity()){Grow_Cable_Points_ACH(v,count);return;}
        auto* end=v->Last;if(count-size){const Q bytes=(count-size)*sizeof(Cable_Point_ACH);
            foundation::Fill_Bytes(end,0,bytes);end+=count-size;}v->Last=end;}
}
REIMPL_REPLACE(0x1407b8260,leaf::Resize_Cable_Points_ACH);
bool Clear_Cable_Points_ACH(void* self) {
    if(Editing_Blocked_ACH())return false;auto* s=static_cast<Cable_Settings_ACH*>(self);
    s->Selected_Point=-1;Resize_Cable_Points_ACH(&s->Points,0);s->Dirty=1;return true;
}
REIMPL_REPLACE(0x1407b47e0,leaf::Clear_Cable_Points_ACH);
void Set_Cable_Particle_Fixed_ACH(void* self,I index,std::uint8_t fixed) {
    if(Editing_Blocked_ACH())return;auto* c=static_cast<Cable_ACH*>(self);
    // Deliberate original <= count, including its one-past-end case.
    if(index<=static_cast<I>(c->Particles.size()) && index>=0)c->Particles.First[index]->Fixed=fixed;
}
REIMPL_REPLACE(0x1407b0450,leaf::Set_Cable_Particle_Fixed_ACH);
I Find_Parameter_ACH(void* self,const char* name) {
    auto* v=static_cast<Parameter_Vector_ACH*>(self);
    for(I i=0;i<v->Count;++i)if(Find_Text_TQ(name,Get_Parameter_Name_ACH(v->Data[i]),1,0)==0)return i;
    return -1;
}
REIMPL_REPLACE(0x1407d6520,leaf::Find_Parameter_ACH);
void* Erase_Cable_Point_ACH(void* self,void* result,void* position) {
    auto* v=static_cast<Point_Vector_ACH*>(self);auto* p=static_cast<Cable_Point_ACH*>(position);
    for(auto* next=p+1;next!=v->Last;++p,++next)Copy_Point_ACH(p,next);
    *static_cast<void**>(result)=position;--v->Last;return result;
}
REIMPL_REPLACE(0x1407b81a0,leaf::Erase_Cable_Point_ACH);
bool Remove_Selected_Cable_Point_ACH(void* self) {
    if(Editing_Blocked_ACH())return false;auto* s=static_cast<Cable_Settings_ACH*>(self);
    const I i=s->Selected_Point,count=static_cast<I>(s->Points.size());if(i<0||i>=count)return false;
    if(i==count-1)--s->Vertices1.Last;
    void* next;Erase_Cable_Point_ACH(&s->Points,&next,s->Points.First+i);--s->Selected_Point;s->Dirty=1;return true;
}
REIMPL_REPLACE(0x1407b4690,leaf::Remove_Selected_Cable_Point_ACH);
void Set_Cable_Texture_ACH(void* self,const void* name) {
    auto* s=static_cast<Cable_Settings_ACH*>(self);auto* text=static_cast<const game_stl::String*>(name);
    if(&s->Texture_Name!=text)Assign_Text_ACH(&s->Texture_Name,text->c_str(),text->Size);
    void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),s->Texture_Name.c_str(),1,1,0);
    if(s->Texture!=texture){if(s->Texture)Release_ACH(s->Texture);s->Texture=texture;if(texture)Retain_ACH(texture);}
    // rule 15: only residual call results are returned by the original.
}
REIMPL_REPLACE(0x1407b43b0,leaf::Set_Cable_Texture_ACH);
void* Destroy_Renderable_Plane_ACH(void* self) {
    auto* p=static_cast<Plane_ACH*>(self);engine::graphics::Install_Plane_Tables(p);
    if(p->Material){Release_ACH(p->Material);p->Material=nullptr;}
    leaf::Resize_Plane_Vertices_ADE(&p->Pairs,0);Resize_Uninitialized_Triples_SV(&p->Triples,0);
    foundation::Tidy_Trivial_Vector12(&p->Triples);statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(&p->Pairs));
    if(p->Texture)Release_ACH(p->Texture);if(p->Material)Release_ACH(p->Material);
    return Destroy_Al_Renderable_LK(self); // Preserve the recovered base destructor's rax.
}
REIMPL_REPLACE(0x1407de1b0,leaf::Destroy_Renderable_Plane_ACH);
void* Copy_Cable_Point_Range_ACH(void*,const void* first,const void* last,void* destination) {
    auto* s=static_cast<const Cable_Point_ACH*>(first);auto* end=static_cast<const Cable_Point_ACH*>(last);
    auto* d=static_cast<Cable_Point_ACH*>(destination);for(;s!=end;++s,++d)Copy_Point_ACH(d,s);return d;
}
REIMPL_REPLACE(0x1407b7ea0,leaf::Copy_Cable_Point_Range_ACH);
bool Get_Cable_Point_Position_ACH(void* self,U index,void* out,std::uint8_t force) {
    if(!force && Editing_Blocked_ACH())return false;auto* s=static_cast<Cable_Settings_ACH*>(self);
    const U count=static_cast<U>(s->Points.size());if(!count||index>count)return false;
    *static_cast<Vec3_ACH*>(out)=s->Points.First[index].Position;return true;
}
REIMPL_REPLACE(0x1407b48f0,leaf::Get_Cable_Point_Position_ACH);
void Reset_Cable_Settings_ACH(void* self) {
    if(Editing_Blocked_ACH())return;auto* s=static_cast<Cable_Settings_ACH*>(self);
    if(s->Texture){Release_ACH(s->Texture);s->Texture=nullptr;}
    Assign_Text_ACH(&s->Texture_Name,"lightning_default.tga",0x15);
    Resize_Cable_Points_ACH(&s->Points,0);Reset_Settings_Fields_ACH(s);s->Flag148=0;s->Dirty=0;s->Detail=5.0f;s->Mode=1;
}
REIMPL_REPLACE(0x1407b35c0,leaf::Reset_Cable_Settings_ACH);
void* Construct_Cable_Settings_ACH(void* self) {
    auto* s=static_cast<Cable_Settings_ACH*>(self);s->Texture=nullptr;s->Texture_Name.Pointer=nullptr;
    s->Texture_Name.Size=0;s->Texture_Name.Capacity=15;s->Points={nullptr,nullptr,nullptr};
    s->Vertices0={nullptr,nullptr,nullptr};s->Vertices1={nullptr,nullptr,nullptr};
    Float4_Set_One(s->Start_Color.Values);
    Float4_Set_One(s->End_Color.Values);
    if(!Editing_Blocked_ACH()){
        if(s->Texture){Release_ACH(s->Texture);s->Texture=nullptr;}
        Assign_Text_ACH(&s->Texture_Name,"lightning_default.tga",0x15);
        Resize_Cable_Points_ACH(&s->Points,0);Reset_Settings_Fields_ACH(s);s->Detail=5.0f;s->Flag148=0;s->Dirty=0;s->Mode=1;
    }return self;
}
REIMPL_REPLACE(0x1407b3300,leaf::Construct_Cable_Settings_ACH);
void* Create_Cable_ACH() {
    auto* c=static_cast<Cable_ACH*>(game_stl::Game_New(0x298));if(!c)return nullptr;
    Construct_Al_Renderable_LK(c);reimpl::use_original_vtable(&c->Vtable,0x1408fce48);
    c->Particles={nullptr,nullptr,nullptr};reimpl::use_original_vtable(&c->Vtable10,0x1408fcee0);
    reimpl::use_original_vtable(&c->Vtable20,0x1408fcef0);c->Constraints={nullptr,nullptr,nullptr};c->Collision_Bodies={nullptr,nullptr,nullptr};
    Construct_Cable_Settings_ACH(&c->Settings);c->Force={0.0f,0.0f,-15.0f};
    auto* tail=reinterpret_cast<Cable_Tail_ACH*>(c);tail->Value264=0.0f;
    Color_ACH color;Make_Color_ACH(&color,255,255,255,255);tail->Color240=color;
    std::uint8_t r,g,b,a;engine::graphics::Float_Color_To_Bytes(color.Values,&r,&g,&b,&a);
    tail->Packed_Color=(((static_cast<U>(a)*256+r)*256+g)*256+b);
    engine::graphics::Set_Color_Alpha(&color,0);
    tail->Flag288=0;tail->Value28c=0;tail->Color250=color;return c;
}
REIMPL_REPLACE(0x1407b2f10,leaf::Create_Cable_ACH);
void* Bisect_Root_ACH(void*,void* result,float(*callback)(float),float lower,float upper,float tolerance,I limit) {
    auto* out=static_cast<Root_Result_ACH*>(result);out->Root=0;out->Iterations=-1;out->Status=5;
    // signature from call sites 7d6790, 7d679a, 7d6820: xmm0 argument and xmm0 result.
    float f_lower=callback(lower);const float f_upper=callback(upper);
    if(static_cast<double>(f_upper*f_lower)>0.0){out->Status=4;return out;}
    for(I i=1;i<=limit;++i){const float middle=(upper+lower)/2.0f;const float f=callback(middle);
        float span;if(static_cast<double>(f*f_lower)<=0.0){upper=middle;span=middle-lower;}
        else {span=upper-middle;f_lower=f;lower=middle;}
        if(tolerance>span/2.0f){out->Root=middle;out->Iterations=i;out->Status=0;return out;}
    }out->Iterations=limit;out->Status=3;return out;
}
REIMPL_REPLACE(0x1407d6740,leaf::Bisect_Root_ACH);
void* Iterate_Root_ACH(void*,void* result,float(*function)(float),float(*derivative)(float),float initial,float tolerance,I limit) {
    I status=3;float answer=0.0f,current=initial;
    // signature from call sites 7d6ca1/7d6cec/7d6d0c: xmm0 in and out.
    // The original initially calls derivative, and never increments the iteration counter.
    float value=derivative(current);
    if(limit>0)while(status==3){const float slope=derivative(current);if(slope==0.0f){status=2;break;}
        const float step=value/slope;answer=current-step;value=function(answer);
        float relative=static_cast<float>(foundation::Absolute(static_cast<double>(step)));
        relative=relative*2.0f;
        const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(answer)));
        relative=relative/(absolute+tolerance);
        if(tolerance>relative && static_cast<double>(tolerance)>foundation::Absolute(static_cast<double>(value)))status=0;
        current=answer;
    }auto* out=static_cast<Root_Result_ACH*>(result);out->Root=answer;out->Status=status;out->Iterations=0;return out;
}
REIMPL_REPLACE(0x1407d6c50,leaf::Iterate_Root_ACH);
void* Insert_Cable_Point_ACH(void* self,void* position,const void* value) {
    auto* v=static_cast<Point_Vector_ACH*>(self);auto* where=static_cast<Cable_Point_ACH*>(position);
    const Q index=static_cast<Q>(where-v->First),size=v->size();if(size==0x444444444444444){leaf::Throw_Container_Length_RX();__assume(0);}
    const Q count=size+1,capacity=Grow_Capacity_ACH(v->capacity(),count);
    auto* storage=static_cast<Cable_Point_ACH*>(statics::Allocate<60>(v,capacity));auto* inserted=storage+index;
    // Funclet 1407e63a0 releases storage if construction or either relocation throws.
    try {
        Copy_Point_ACH(inserted,static_cast<const Cable_Point_ACH*>(value));
        if(where==v->Last)Move_Cable_Point_Range_ACH(v,v->First,v->Last,storage);
        else {Copy_Cable_Point_Range_ACH(v,v->First,where,storage);Copy_Cable_Point_Range_ACH(v,where,v->Last,inserted+1);}
    } catch(...) {
        reimpl::original<void(*)(void*,void*,Q)>(0x1407b8160)(v,storage,capacity);
        throw;
    }
    Reset_Cable_Point_Storage_ACH(v,storage,count,capacity);return inserted;
}
REIMPL_REPLACE(0x1407b7820,leaf::Insert_Cable_Point_ACH);
void Add_Cable_Point_ACH(void* self,const void* position) {
    if(Editing_Blocked_ACH())return;auto* s=static_cast<Cable_Settings_ACH*>(self);
    Cable_Point_ACH point;point.Position=*static_cast<const Vec3_ACH*>(position);point.Weight=1.0f;
    const I count=static_cast<I>(s->Points.size());point.Segment_Length=count?std::sqrt(Squared_Distance_ACH(s->Points.First[static_cast<U>(count-1)].Position,point.Position)):0.0f;
    s->Total_Length=point.Segment_Length+s->Total_Length;
    if(s->Points.Last!=s->Points.End){Copy_Point_ACH(s->Points.Last,&point);++s->Points.Last;}
    else Insert_Cable_Point_ACH(&s->Points,s->Points.Last,&point);s->Dirty=1;
}
REIMPL_REPLACE(0x1407b44c0,leaf::Add_Cable_Point_ACH);
I Add_Cable_Particle_ACH(void* self,const void* position,float scale,std::uint8_t fixed) {
    if(Editing_Blocked_ACH())return -1;auto* c=static_cast<Cable_ACH*>(self);const auto* p=static_cast<const Vec3_ACH*>(position);
    const Q size=c->Particles.size();if(size){const float distance=std::sqrt(Squared_Distance_ACH(*p,c->Particles.First[size-1]->Position));
        // comiss; jae allocates: unordered follows the duplicate-point return.
        if(!(distance>=5.0f))return static_cast<I>(size-1);}
    auto* particle=static_cast<Particle_ACH*>(game_stl::Game_New(0x48));if(particle)particle->Constraints={nullptr,nullptr,nullptr};
    particle->Previous_Position=*p;particle->Position=particle->Previous_Position;particle->Fixed=fixed;particle->Index=static_cast<U>(c->Particles.size());
    Append_Pointer_ACH(&c->Particles,particle);
    if(c->Particles.size()>1){auto* constraint=static_cast<Constraint_ACH*>(game_stl::Game_New(0x20));
        if(constraint){constraint->Second=nullptr;reimpl::use_original_vtable(constraint,0x1408fcd88);constraint->First=nullptr;constraint->Distance=0;}
        constraint->First=c->Particles.First[c->Particles.size()-1];constraint->Second=c->Particles.First[c->Particles.size()-2];
        constraint->Distance=std::sqrt(Squared_Distance_ACH(constraint->Second->Position,constraint->First->Position))*scale;
        Append_Pointer_ACH(&constraint->First->Constraints,constraint);Append_Pointer_ACH(&constraint->Second->Constraints,constraint);Append_Pointer_ACH(&c->Constraints,constraint);
    }Vec3_ACH point=particle->Position;Add_Cable_Point_ACH(&c->Settings,&point);c->Flags|=0x10;return static_cast<I>(c->Particles.size()-1);
}
REIMPL_REPLACE(0x1407b0180,leaf::Add_Cable_Particle_ACH);
float Average_Cable_Constraint_Ratio_ACH(void* self) {
    auto* c=static_cast<Cable_ACH*>(self);const I count=static_cast<I>(c->Constraints.size());if(!count)return 1.0f;
    float sum=0.0f;for(I i=0;i<count;++i){auto* constraint=c->Constraints.First[i];float ratio=1.0f;
        if(constraint->First && constraint->Second){const float square=Squared_Distance_ACH(constraint->First->Position,constraint->Second->Position);
            // ucomiss; jne treats unordered as equal. The second ucomiss does too.
            if(square!=0.0f && !std::isnan(square))ratio=(constraint->Distance*constraint->Distance)/square;
            else if(constraint->Distance!=0.0f && !std::isnan(constraint->Distance))ratio=0.0f;
        }sum=sum+ratio;
    }return sum/static_cast<float>(count);
}
REIMPL_REPLACE(0x1407b28e0,leaf::Average_Cable_Constraint_Ratio_ACH);
} // namespace leaf

namespace {
// LightningEffectClass, RTTI vtables 8ff0c0 / 8ff158 / 8ff168.
struct Lightning_ACH {
    void* Vtable; std::uint8_t Pad08[8]; void* Vtable10;
    std::uint8_t Pad18[8]; void* Vtable20;
    std::uint8_t Pad28[0xa0];
    Vec3_ACH Start, End;
    float Width;
    Vec3_ACH Noise;
    float Lifetime_Min, Lifetime_Max, Scale_Min, Scale_Max;
    Color_ACH Start_Color, End_Color;
    I Count;
    float Delay_Min, Delay_Max;
    std::uint8_t Pad12c[4];
    game_stl::String Texture_Name;
    float Texture_Parameter, Basis_Parameter;
    float Extra_Parameter;
    I Child_Mode;
    float Child_Parameter;
    std::uint8_t Random_Flag, Remove_When_Done, Done, Flag167;
    game_stl::String Name;
    game_stl::Vector<void*> Children;
    float Time, Next_Time;
    std::uint8_t Prune_Children;
};
ACH_FIELD(Lightning_ACH,Vtable,0);ACH_FIELD(Lightning_ACH,Vtable10,0x10);ACH_FIELD(Lightning_ACH,Vtable20,0x20);
ACH_FIELD(Lightning_ACH,Start,0xc8);ACH_FIELD(Lightning_ACH,End,0xd4);ACH_FIELD(Lightning_ACH,Width,0xe0);
ACH_FIELD(Lightning_ACH,Noise,0xe4);ACH_FIELD(Lightning_ACH,Lifetime_Min,0xf0);ACH_FIELD(Lightning_ACH,Lifetime_Max,0xf4);
ACH_FIELD(Lightning_ACH,Scale_Min,0xf8);ACH_FIELD(Lightning_ACH,Scale_Max,0xfc);
ACH_FIELD(Lightning_ACH,Start_Color,0x100);ACH_FIELD(Lightning_ACH,End_Color,0x110);
ACH_FIELD(Lightning_ACH,Count,0x120);ACH_FIELD(Lightning_ACH,Delay_Min,0x124);ACH_FIELD(Lightning_ACH,Delay_Max,0x128);
ACH_FIELD(Lightning_ACH,Texture_Name,0x130);ACH_FIELD(Lightning_ACH,Texture_Parameter,0x150);ACH_FIELD(Lightning_ACH,Basis_Parameter,0x154);
ACH_FIELD(Lightning_ACH,Extra_Parameter,0x158);ACH_FIELD(Lightning_ACH,Child_Mode,0x15c);ACH_FIELD(Lightning_ACH,Child_Parameter,0x160);
ACH_FIELD(Lightning_ACH,Random_Flag,0x164);ACH_FIELD(Lightning_ACH,Remove_When_Done,0x165);ACH_FIELD(Lightning_ACH,Done,0x166);
ACH_FIELD(Lightning_ACH,Flag167,0x167);ACH_FIELD(Lightning_ACH,Name,0x168);ACH_FIELD(Lightning_ACH,Children,0x188);
ACH_FIELD(Lightning_ACH,Time,0x1a0);ACH_FIELD(Lightning_ACH,Next_Time,0x1a4);ACH_FIELD(Lightning_ACH,Prune_Children,0x1a8);
// The concrete lightning child uses Cable_Settings at c8 (constructor 7e01f0).
struct Lightning_Child_ACH {
    std::uint8_t Pad[0xc8]; Cable_Settings_ACH Settings;
    // Settings ends at +212 but has alignment padding to +218; flags reside in it.
};
ACH_FIELD(Lightning_Child_ACH,Settings,0xc8);
struct Lightning_Child_Flags_ACH {
    std::uint8_t Pad[0x210]; std::uint8_t Finished, Flag211;
    std::uint8_t Pad212[0x3a]; I Mode;
    std::uint8_t Pad250[4];std::uint8_t Random_Flag;
};
ACH_FIELD(Lightning_Child_Flags_ACH,Finished,0x210);ACH_FIELD(Lightning_Child_Flags_ACH,Flag211,0x211);
ACH_FIELD(Lightning_Child_Flags_ACH,Mode,0x24c);ACH_FIELD(Lightning_Child_Flags_ACH,Random_Flag,0x254);
struct Collision_Body_ACH { void* Vtable; U References; std::uint8_t Pad0c[0x64]; I Kind; };
ACH_FIELD(Collision_Body_ACH,Vtable,0);ACH_FIELD(Collision_Body_ACH,References,8);ACH_FIELD(Collision_Body_ACH,Kind,0x70);

I Truncate_ACH(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
I Truncate_Double_ACH(double value) { return _mm_cvttsd_si32(_mm_set_sd(value)); }
float Random_Unit_ACH(float scale) {
    return static_cast<float>(foundation::Next_Free_Random_Sample())*scale;
}
void Update_Lightning_Child_ACH(void* child,float delta) {
    // signature from call site 7dcdeb / 7dcf4a: rcx receiver, xmm1 delta, slot 7;
    // rdx/r8/r9 are volatile results of earlier calls, not defined arguments.
    // alLightningBolt slot 7 = 1407e07a0 (vtable 1408ffc58), reads rcx/xmm1.
    auto fn=(*static_cast<void(***)(void*,float)>(child))[7];fn(child,delta);
}
void Append_Reference_ACH(game_stl::Vector<void*>* vector,void** value) {
    if(vector->Last!=vector->End){*vector->Last=*value;if(*value)Retain_ACH(*value);++vector->Last;}
    else leaf::Insert_Reference_SV(vector,vector->Last,value);
}
} // namespace

namespace leaf {
void* Construct_Lightning_Effect_ACH(void* self) {
    auto* s=static_cast<Lightning_ACH*>(self);Construct_Al_Renderable_LK(s);
    engine::graphics::Install_Lightning_Tables(s);
    Float4_Set_One(s->Start_Color.Values);
    Float4_Set_One(s->End_Color.Values);
    s->Texture_Name.Capacity=15;s->Texture_Name.Pointer=nullptr;s->Texture_Name.Size=0;
    s->Name.Pointer=nullptr;s->Children={nullptr,nullptr,nullptr};s->Name.Capacity=15;s->Name.Size=15;
    std::memcpy(s->Name.Buffer,"LightningEffect",15);
    s->Name.Buffer[15]=0;
    try{Assign_Text_ACH(&s->Texture_Name,"lightning_default.tga",0x15);}
    catch(...){game_stl::Tidy(&s->Texture_Name);game_stl::Tidy(&s->Name);Destroy_Al_Renderable_LK(s);throw;}
    s->Texture_Parameter=0;s->Basis_Parameter=0;s->End={0,0,0};s->Start={0,0,0};
    s->Width=15.0f;s->Noise={0.4f,0.4f,0.4f};s->Lifetime_Min=5.0f;s->Lifetime_Max=20.0f;s->Scale_Min=1.0f;s->Scale_Max=3.0f;
    Color_ACH color;Make_Color_ACH(&color,100,100,255,255);s->Start_Color=color;
    Make_Color_ACH(&color,0,0,0,0);s->End_Color=color;
    s->Count=10;s->Delay_Min=0.01f;s->Delay_Max=0.3f;s->Random_Flag=0;s->Remove_When_Done=1;s->Done=0;s->Flag167=0;
    s->Time=0;s->Extra_Parameter=0;s->Child_Mode=0;s->Child_Parameter=0;s->Prune_Children=0;return self;
}
REIMPL_REPLACE(0x1407dc420,leaf::Construct_Lightning_Effect_ACH);
std::uint8_t Draw_Image_Circle_ACH(void* self,float center_x,float center_y,float radius,const float* color,std::uint8_t outline) {
    I q=Truncate_ACH(radius),p=0,decision=static_cast<I>(3U-static_cast<U>(q)*2U),step=0;std::uint8_t result=0;
    const I x=Truncate_ACH(center_x),y=Truncate_ACH(center_y);
    auto plot=[&](I xp,I yp,const float* c){return static_cast<std::uint8_t>(Set_Image_Pixel_KE(self,xp,yp,c));};
    auto span=[&](I left,I right,I row,const float* c){return static_cast<std::uint8_t>(Fill_Image_Row_Span_KE(self,left,right,row,c));};
    if(q>0)do {
        Color_ACH local;const float* copy=engine::graphics::Color_Copy<float*(*)(float*,const float*)>(local.Values,color);
        std::uint8_t hit;
        if(outline){hit=plot(x+p,y+q,copy);hit|=plot(x-p,y+q,copy);hit|=plot(x+p,y-q,copy);hit|=plot(x-p,y-q,copy);
            hit|=plot(x+q,y+p,copy);hit|=plot(x-q,y+p,copy);hit|=plot(x+q,y-p,copy);hit|=plot(x-q,y-p,copy);}
        else {hit=span(x-p,x+p,y+q,copy);hit|=span(x-p,x+p,y-q,copy);hit|=span(x-q,x+q,y+p,copy);hit|=span(x-q,x+q,y-p,copy);}
        result|=hit;
        if(decision<0)decision=decision+6+step;else {decision=decision+(p-q)*4+10;--q;}++p;step+=4;
    }while(p<q);
    if(p==q){Color_ACH local;const float* copy=engine::graphics::Color_Copy<float*(*)(float*,const float*)>(local.Values,color);
        result|=static_cast<std::uint8_t>(reimpl::original<U(*)(void*,I,I,I,I,const float*,std::uint8_t)>(0x1407d60d0)(self,x,y,p,q,copy,outline));}
    return result;
}
REIMPL_REPLACE(0x1407d59d0,leaf::Draw_Image_Circle_ACH);
bool Box_Filter_Image_ACH(void* self,U requested) {
    auto* image=static_cast<Image_ACH*>(self);const I kernel=static_cast<I>((requested&1)?requested:requested+1);
    const double n=static_cast<double>(kernel),normalization=1.0/(n*n); // 854f30 = double 1.
    double weights[102];for(I row=0;row<kernel;++row)for(I col=0;col<kernel;++col)weights[row*10+col]=1.0;
    const I width=image->Width,height=image->Height;auto* source=image->Pixels;
    const Q bytes=static_cast<Q>(static_cast<std::int64_t>(static_cast<I>(static_cast<U>(width)*static_cast<U>(height))));
    auto* destination=reimpl::original<std::uint8_t*(*)(Q)>(0x140769c9c)(bytes);
    foundation::Fill_Bytes(destination,0,bytes);
    const I half=kernel/2;
    for(I row=half;row<=height-half-1;++row)for(I col=half;col<=width-half-1;++col){double sum=0.0;
        for(I dy=-half;dy<=half;++dy)for(I dx=-half;dx<=half;++dx){const I index=(row+dy)*width+dx+col;
            const double sample=static_cast<double>(source[index])*weights[(half+dy)*10+(half+dx)];sum=sum+sample;}
        destination[row*width+col]=static_cast<std::uint8_t>(Truncate_Double_ACH(sum*normalization));
    }
    reimpl::original<void*(*)(void*,const void*,Q)>(0x14076bd80)(source,destination,bytes);game_stl::Game_Delete(destination,0);return true;
}
REIMPL_REPLACE(0x1407d4a20,leaf::Box_Filter_Image_ACH);
bool Weighted_Filter_Image_ACH(void* self) {
    auto* image=static_cast<Image_ACH*>(self);const I width=image->Width,height=image->Height;auto* source=image->Pixels;
    const Q bytes=static_cast<Q>(static_cast<std::int64_t>(static_cast<I>(static_cast<U>(width)*static_cast<U>(height))));
    const float normalization=1.0f/16.0f; // 7ffaf8 / 8526bc, rounded in single precision.
    auto* destination=static_cast<std::uint8_t*>(game_stl::Game_New(bytes));
    foundation::Fill_Bytes(destination,0,bytes);
    // 854f38 = double 2; 86b830 = double 4. All nine adds are addsd,
    // including the first +0. The source window starts at col, not col-1.
    for(I row=1;row<height-1;++row)for(I col=1;col<width-1;++col){
        const I top=(row-1)*width+col,middle=row*width+col,bottom=(row+1)*width+col;
        double sum=static_cast<double>(source[top])+0.0;
        sum=sum+static_cast<double>(source[top+1])*2.0;sum=sum+static_cast<double>(source[top+2]);
        sum=sum+static_cast<double>(source[middle])*2.0;sum=sum+static_cast<double>(source[middle+1])*4.0;
        sum=sum+static_cast<double>(source[middle+2])*2.0;sum=sum+static_cast<double>(source[bottom]);
        // The original's last pixel reads source[height*width], one byte
        // past the image (a bug in the game, fatal under page heap); that
        // byte is whatever follows the allocation, here 0.
        const double last=static_cast<Q>(bottom+2)<bytes?static_cast<double>(source[bottom+2]):0.0;
        sum=sum+static_cast<double>(source[bottom+1])*2.0;sum=sum+last;
        destination[middle]=static_cast<std::uint8_t>(Truncate_Double_ACH(static_cast<double>(normalization)*sum));
    }
    foundation::Move_Bytes(source,destination,bytes);game_stl::Game_Delete(destination,0);return true;
}
REIMPL_REPLACE(0x1407d4d20,leaf::Weighted_Filter_Image_ACH);
void Update_Lightning_Effect_ACH(void* self,float delta) {
    auto* s=static_cast<Lightning_ACH*>(self);
    // ucomiss; je returns for zero OR unordered, before updating Time.
    if(delta==0.0f||std::isnan(delta))return;s->Time=delta+s->Time;if(s->Count<=0)return;
    std::uint8_t done;
    if(s->Prune_Children){
        game_stl::Vector<void*> remaining{nullptr,nullptr,nullptr};
        if(s->Children.size())for(U i=0;;++i){Update_Lightning_Child_ACH(s->Children.First[i],delta);
            void** entry=s->Children.First+i;
            if(static_cast<Lightning_Child_Flags_ACH*>(*entry)->Finished==0)Append_Reference_ACH(&remaining,entry);
            if(static_cast<Q>(i+1)>=s->Children.size())break;
        }
        // The original compares byte lengths via xor/test -8 before swapping.
        const auto old_bytes=reinterpret_cast<Q>(s->Children.Last)-reinterpret_cast<Q>(s->Children.First);
        const auto new_bytes=reinterpret_cast<Q>(remaining.Last)-reinterpret_cast<Q>(remaining.First);
        if(((old_bytes^new_bytes)&~Q{7})!=0){auto saved=s->Children;s->Children=remaining;remaining=saved;}
        if(remaining.First){for(auto** p=remaining.First;p!=remaining.Last;++p)if(*p)Release_ACH(*p);
            game_stl::Deallocate_Bytes(remaining.First,static_cast<Q>(reinterpret_cast<Q>(remaining.End)-reinterpret_cast<Q>(remaining.First))&~Q{7});}
        done=s->Done;
    }else{
        done=s->Done;if(!done){done=static_cast<std::uint8_t>(s->Children.size()==static_cast<Q>(s->Count));
            if(s->Children.size())for(U i=0;;++i){Update_Lightning_Child_ACH(s->Children.First[i],delta);
                done&=static_cast<Lightning_Child_Flags_ACH*>(s->Children.First[i])->Finished;
                if(static_cast<Q>(i+1)>=s->Children.size())break;
            }s->Done=done;
        }
    }
    if(done){if(s->Remove_When_Done){void* owner=engine::graphics::Find_Renderable_Scene_As<>(self);
        // signature from call site 7dcfa5: rcx owner, rdx self, r8d zero; r9 is vtable scratch.
        auto fn=(*static_cast<void(***)(void*,void*,U)>(owner))[0xd8/8];fn(owner,self,0);}return;}
    if(s->Children.size()==static_cast<Q>(s->Count))return;
    delta=delta+s->Next_Time;if(delta>s->Time)return;
    const float random_scale=(0x1.0002p-15f);
    float difference=s->Delay_Max-s->Delay_Min;float delay=Random_Unit_ACH(random_scale)*difference;
    delay=delay+s->Delay_Min;delay=delay+s->Time;s->Next_Time=delay;
    difference=s->Lifetime_Max-s->Lifetime_Min;float lifetime=Random_Unit_ACH(random_scale)*difference;lifetime=lifetime+s->Lifetime_Min;
    difference=s->Scale_Max-s->Scale_Min;float scale=Random_Unit_ACH(random_scale)*difference;scale=scale+s->Scale_Min;
    void* child=nullptr;if(void* storage=game_stl::Game_New(0x3b0)){
        // Each lea points at a complete 12-byte local; stack arg 5 is Noise.
        Vec3_ACH noise=s->Noise,end=s->End,start=s->Start;
        child=reimpl::original<void*(*)(void*,const Vec3_ACH*,const Vec3_ACH*,float,const Vec3_ACH*,float,float,float)>(0x1407e01f0)
            (storage,&start,&end,lifetime,&noise,s->Extra_Parameter,s->Child_Parameter,s->Width);
    }
    auto* child_settings=&static_cast<Lightning_Child_ACH*>(child)->Settings;
    // Original deliberately dereferences the null child if allocation returned null.
    child_settings->Width=lifetime;auto* flags=static_cast<Lightning_Child_Flags_ACH*>(child);flags->Flag211=1;
    Set_Cable_Texture_ACH(child_settings,&s->Texture_Name);Set_Cable_Parameter3_ACH(child_settings,s->Texture_Parameter);
    Reset_Cable_Basis_ACH(child_settings,0.0f,s->Basis_Parameter);
    Color_ACH color;float* copied=engine::graphics::Color_Copy<float*(*)(float*,const float*)>(color.Values,s->Start_Color.Values);
    leaf::Set_Cable_Color_ADD(child,copied);
    copied=engine::graphics::Color_Copy<float*(*)(float*,const float*)>(color.Values,s->End_Color.Values);
    leaf::Set_Color_ADB(child,copied);
    engine::graphics::Set_Cable_Scale(child,scale);
    flags->Mode=s->Child_Mode;flags->Random_Flag=s->Random_Flag;
    Retain_ACH(child);Append_Reference_ACH(&s->Children,&child);Release_ACH(child);
    // rule 15: no deliberate rax on any return path.
}
REIMPL_REPLACE(0x1407dcd40,leaf::Update_Lightning_Effect_ACH);
U Load_Cable_ACH(void* self,void* input) {
    if(!input)return 0;auto* c=static_cast<Cable_ACH*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    c->Flags|=0x10;std::uint8_t ok=1;
    if(reader->Open_Chunk())do {
        switch(reader->Cur_Chunk_Id()) {
        case 0: {
            float width=10.0f,detail=0.0f;U mode=1;
            game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
            if(reader->Open_Micro_Chunk())do {
                // Image-relative table at 7b12b8 checked: ids 0..7 target
                // 7b1130,117d,1197,11af,11b8,11be,11ca,11c4 respectively.
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    ok&=static_cast<std::uint8_t>(reader->Read(&c->Force.X,4,nullptr));
                    ok&=static_cast<std::uint8_t>(reader->Read(&c->Force.Y,4,nullptr));
                    ok&=static_cast<std::uint8_t>(reader->Read(&c->Force.Z,4,nullptr));break;
                case 1:reader->Read(&c->Damping,4,nullptr);break;
                case 2:reader->Read(&reinterpret_cast<Cable_Tail_ACH*>(c)->Flag288,1,nullptr);break;
                case 3:reader->Read(&reinterpret_cast<Cable_Tail_ACH*>(c)->Value28c,4,nullptr);break;
                case 4:reader->Read(&detail,4,nullptr);break;
                case 5:reader->Read(&width,4,nullptr);break;
                case 6:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
                case 7:reader->Read(&mode,4,nullptr);break;
                default:break;
                }
                ok&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
            }while(reader->Open_Micro_Chunk());
            c->Settings.Width=width;reinterpret_cast<Cable_Tail_ACH*>(c)->Value264=detail;
            c->Settings.Dirty=1;c->Settings.Mode=mode;Set_Cable_Texture_ACH(&c->Settings,&name);
            if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
            break;
        }
        case 1:
            if(reader->Open_Chunk())do {
                if(reader->Cur_Chunk_Id()==0){auto* particle=static_cast<Particle_ACH*>(game_stl::Game_New(0x48));
                    if(particle)particle->Constraints={nullptr,nullptr,nullptr};
                    if(reader->Open_Micro_Chunk())do {
                        switch(reader->Cur_Micro_Chunk_Id()){
                        case 1:reader->Read(&particle->Index,4,nullptr);break;
                        case 2:reader->Read(&particle->Position,12,nullptr);break;
                        case 3:reader->Read(&particle->Previous_Position,12,nullptr);break;
                        case 4:reader->Read(&particle->Fixed,1,nullptr);break;
                        case 5:reader->Read(&particle->Acceleration,12,nullptr);break;
                        default:break;}
                        ok&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
                    }while(reader->Open_Micro_Chunk());
                    Append_Pointer_ACH(&c->Particles,particle);Vec3_ACH point=particle->Position;Add_Cable_Point_ACH(&c->Settings,&point);
                }ok&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }while(reader->Open_Chunk());
            break;
        case 2:
            if(reader->Open_Chunk())do {
                if(reader->Cur_Chunk_Id()==0){auto* constraint=static_cast<Constraint_ACH*>(game_stl::Game_New(0x20));
                    if(constraint){reimpl::use_original_vtable(constraint,0x1408fcd88);constraint->Second=nullptr;constraint->First=nullptr;constraint->Distance=0;}
                    U first=0,second=0;
                    if(reader->Open_Micro_Chunk())do {
                        switch(reader->Cur_Micro_Chunk_Id()){
                        case 1:reader->Read(&first,4,nullptr);break;
                        case 2:reader->Read(&second,4,nullptr);break;
                        case 3:reader->Read(&constraint->Distance,4,nullptr);break;
                        default:break;}
                        ok&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
                    }while(reader->Open_Micro_Chunk());
                    constraint->First=c->Particles.First[first];constraint->Second=c->Particles.First[second];
                    Append_Pointer_ACH(&c->Constraints,constraint);
                }ok&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }while(reader->Open_Chunk());
            break;
        case 3: {
            I kind=0;
            if(reader->Open_Chunk())do {
                switch(reader->Cur_Chunk_Id()){
                case 0:
                    reader->Open_Micro_Chunk();reader->Read(&kind,4,nullptr);
                    ok&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());break;
                case 1: {
                    Collision_Body_ACH* body=nullptr;
                    if(kind==1){body=static_cast<Collision_Body_ACH*>(game_stl::Game_New(0xf0));
                        if(body){body->References=0;reimpl::use_original_vtable(body,0x1408fcd98);body->Kind=1;}}
                    else if(kind==2){body=static_cast<Collision_Body_ACH*>(game_stl::Game_New(0x88));
                        if(body){body->References=0;reimpl::use_original_vtable(body,0x1408fcdf0);body->Kind=2;}}
                    // signature from call site 7b0dd0: rcx body, rdx reader;
                    // PlaneCollisionBodyClass / BoxCollisionBodyClass slot 5, bool result ignored;
                    // implementations 1407af960 and 1407ae830 both read only rcx/rdx.
                    auto load=(*reinterpret_cast<bool(***)(void*,void*)>(body))[5];load(body,reader);
                    Retain_ACH(body);void* entry=body;Append_Reference_ACH(&c->Collision_Bodies,&entry);Release_ACH(body);break;
                }
                default:break;}
                ok&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }while(reader->Open_Chunk());
            break;
        }
        default:break;
        }
        ok&=static_cast<std::uint8_t>(reader->Close_Chunk());
    }while(reader->Open_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1407b0ca0,leaf::Load_Cable_ACH);
} // namespace leaf
#pragma float_control(pop)
#pragma warning(pop)
