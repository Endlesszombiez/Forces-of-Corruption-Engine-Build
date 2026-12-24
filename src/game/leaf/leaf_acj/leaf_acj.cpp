#include "game/foundation/noise_permutation.hpp"
#include <array>
#include "game/camera/effect_parameters.hpp"
#include "game/statics/allocation.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/render/lightning.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/render/renderable.hpp"
#include "game/render/color_conversion.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Vec3_ACJ { float X, Y, Z; };
static_assert(sizeof(Vec3_ACJ) == 12);
static_assert(offsetof(Vec3_ACJ,X)==0);
static_assert(offsetof(Vec3_ACJ,Y)==4);
static_assert(offsetof(Vec3_ACJ,Z)==8);
struct Color_ACJ { float Component[4]; };
static_assert(offsetof(Color_ACJ,Component)==0);
struct Cable_Vertex_ACJ { Vec3_ACJ Position; std::uint8_t Unknown[0x30]; };
static_assert(sizeof(Cable_Vertex_ACJ) == 0x3c);
static_assert(offsetof(Cable_Vertex_ACJ,Position)==0);
// LightningEffectClass: destructor and clone, vtables verified with RTTI.
struct Lightning_ACJ {
    void* VTable; std::uint8_t Pad08[8]; void* VTable10; std::uint8_t Pad18[8]; void* VTable20;
    std::uint8_t Pad28[0xa0]; Vec3_ACJ Start,End; float Width; float Parameters[7]; Color_ACJ Colors[2]; std::uint32_t Segments; float Jitter,Taper; std::uint32_t Pad12c;
    game_stl::String Texture; std::uint32_t State[2]; Vec3_ACJ Extra; std::uint8_t FlagBytes[4]; game_stl::String Name;
    game_stl::Vector<void*> Children; std::uint32_t ChildState; std::uint32_t Pad1a4; std::uint8_t Enabled; std::uint8_t Pad1a9[7];
};
static_assert(offsetof(Lightning_ACJ,VTable)==0);
static_assert(offsetof(Lightning_ACJ,Start)==0xc8);
static_assert(offsetof(Lightning_ACJ,End)==0xd4);
static_assert(offsetof(Lightning_ACJ,Width)==0xe0);
static_assert(offsetof(Lightning_ACJ,Parameters)==0xe4);
static_assert(offsetof(Lightning_ACJ,Segments)==0x120);
static_assert(offsetof(Lightning_ACJ,Jitter)==0x124);
static_assert(offsetof(Lightning_ACJ,Taper)==0x128);
static_assert(offsetof(Lightning_ACJ,State)==0x150);
static_assert(offsetof(Lightning_ACJ,Extra)==0x158);
static_assert(offsetof(Lightning_ACJ,FlagBytes)==0x164);
static_assert(offsetof(Lightning_ACJ,ChildState)==0x1a0);
static_assert(offsetof(Lightning_ACJ,Enabled)==0x1a8);
static_assert(offsetof(Lightning_ACJ, VTable10) == 0x10);
static_assert(offsetof(Lightning_ACJ, VTable20) == 0x20);
static_assert(offsetof(Lightning_ACJ, Colors) == 0x100);
static_assert(offsetof(Lightning_ACJ, Texture) == 0x130);
static_assert(offsetof(Lightning_ACJ, Name) == 0x168);
static_assert(offsetof(Lightning_ACJ, Children) == 0x188);
static_assert(sizeof(Lightning_ACJ) == 0x1b0);
// Cable data member at al3DCable+0x120: inferred from 1407b34f0 and 1407b3b90.
struct Cable_Data_ACJ {
    void* Reference; game_stl::String Name; std::uint8_t Pad28[0x10];
    game_stl::Vector<Cable_Vertex_ACJ> Vertices; game_stl::Vector<Cable_Vertex_ACJ> Previous;
    std::uint8_t Auxiliary[0x30]; std::int32_t Selected; std::uint8_t Pad9c[0x84];
    Color_ACJ Colors[2]; std::uint8_t Pad140[9]; std::uint8_t Dirty;
};
static_assert(offsetof(Cable_Data_ACJ, Reference) == 0);
static_assert(offsetof(Cable_Data_ACJ, Name) == 8);
static_assert(offsetof(Cable_Data_ACJ, Vertices) == 0x38);
static_assert(offsetof(Cable_Data_ACJ, Previous) == 0x50);
static_assert(offsetof(Cable_Data_ACJ, Auxiliary) == 0x68);
static_assert(offsetof(Cable_Data_ACJ, Selected) == 0x98);
static_assert(offsetof(Cable_Data_ACJ, Colors) == 0x120);
static_assert(offsetof(Cable_Data_ACJ, Dirty) == 0x149);
struct Particle_ACJ { Vec3_ACJ Position; std::uint8_t Pad0c[0x18]; std::uint8_t Fixed; };
static_assert(offsetof(Particle_ACJ,Position)==0);
static_assert(offsetof(Particle_ACJ, Fixed) == 0x24);
struct Cable_ACJ {
    void* VTable; std::uint8_t Pad08[8]; void* VTable10; std::uint8_t Pad18[8]; void* VTable20;
    std::uint8_t Pad28[8]; std::uint8_t Flags; std::uint8_t Pad31[0x67];
    std::uint8_t RenderArgument[0x40]; game_stl::Vector<Particle_ACJ*> Particles;
    game_stl::Vector<void*> Constraints; game_stl::Vector<void*> Colliders; Cable_Data_ACJ Data;
};
static_assert(offsetof(Cable_ACJ,VTable)==0);
static_assert(offsetof(Cable_ACJ, VTable10) == 0x10);
static_assert(offsetof(Cable_ACJ, VTable20) == 0x20);
static_assert(offsetof(Cable_ACJ, Flags) == 0x30);
static_assert(offsetof(Cable_ACJ, RenderArgument) == 0x98);
static_assert(offsetof(Cable_ACJ, Particles) == 0xd8);
static_assert(offsetof(Cable_ACJ, Constraints) == 0xf0);
static_assert(offsetof(Cable_ACJ, Colliders) == 0x108);
static_assert(offsetof(Cable_ACJ, Data) == 0x120);
struct Render_State_ACJ { std::uint8_t Pad[0x14]; std::uint32_t Flags; };
static_assert(offsetof(Render_State_ACJ, Flags) == 0x14);
struct Cable_Task_ACJ {
    void* VTable; std::uint8_t Pad08[0x50]; std::uint32_t First, VertexCount, IndexCount;
    std::uint32_t Pad64; std::uint64_t Buffer; std::uint32_t BufferIndex; std::uint32_t Pad74;
};
static_assert(offsetof(Cable_Task_ACJ,VTable)==0);
static_assert(offsetof(Cable_Task_ACJ, First) == 0x58);
static_assert(offsetof(Cable_Task_ACJ, VertexCount) == 0x5c);
static_assert(offsetof(Cable_Task_ACJ, IndexCount) == 0x60);
static_assert(offsetof(Cable_Task_ACJ, Buffer) == 0x68);
static_assert(offsetof(Cable_Task_ACJ, BufferIndex) == 0x70);
static_assert(sizeof(Cable_Task_ACJ) == 0x78);
struct Lightning_Flag_ACJ { std::uint8_t Pad[0x167]; std::uint8_t Attached; };
static_assert(offsetof(Lightning_Flag_ACJ, Attached) == 0x167);
template<class Fn> Fn Slot_ACJ(void* self, std::size_t slot) { return (*static_cast<Fn**>(self))[slot]; }
bool Physics_Enabled_ACJ() {
    // 1407fd358 is GetCurrentThreadId's import slot (pseudo.py/import table).
    const auto thread = (*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return thread != *engine::threading::Main_Id_Field<std::uint32_t>() || *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0;
}
}
namespace leaf {
void* Lightning_Deleting_Destroy_ACJ(void* self, std::uint32_t flags) {
    auto* object = static_cast<Lightning_ACJ*>(self);
    engine::graphics::Install_Lightning_Tables(object);
    Release_Children_Or_Forward_To_Owner(self);
    Tidy_Reference_Vector_MC(&object->Children);
    game_stl::Tidy(&object->Name);
    game_stl::Tidy(&object->Texture);


    Destroy_Al_Renderable_LK(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1b0);
    return self;
}
REIMPL_REPLACE(0x1407dc660, leaf::Lightning_Deleting_Destroy_ACJ);
void* Lightning_Destroy_From_Interface10_ACJ(void* self, std::uint32_t flags) {
    return Lightning_Deleting_Destroy_ACJ(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x1407dc63c, leaf::Lightning_Destroy_From_Interface10_ACJ);
void* Lightning_Destroy_From_Interface20_ACJ(void* self, std::uint32_t flags) {
    return Lightning_Deleting_Destroy_ACJ(static_cast<std::uint8_t*>(self) - 0x20, flags);
}
REIMPL_REPLACE(0x1407dc648, leaf::Lightning_Destroy_From_Interface20_ACJ);
void Tidy_Cable_Vertex_Vector_ACJ(void* self) {
    auto* vector = static_cast<game_stl::Vector<Cable_Vertex_ACJ>*>(self);
    if (vector->First) game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x1407b7c90, leaf::Tidy_Cable_Vertex_Vector_ACJ);
void Destroy_Cable_Data_ACJ(void* self) {
    auto* data = static_cast<Cable_Data_ACJ*>(self);
    if (data->Reference) {
        // signature from call site 1407b3504: only rcx is defined; release slot 1.
        Slot_ACJ<void(*)(void*)>(data->Reference, 1)(data->Reference);
        data->Reference = nullptr;
    }


    reimpl::original<void(*)(void*)>(0x140596b20)(data->Auxiliary);
    Tidy_Cable_Vertex_Vector_ACJ(&data->Previous);
    Tidy_Cable_Vertex_Vector_ACJ(&data->Vertices);
    game_stl::Tidy(&data->Name);
    // Rule 15: only residual rax is returned. Re-read Reference after member cleanup.
    // signature from call site 1407b359c: rcx=reference, slot 1; no other defined arguments.
    if (data->Reference) Slot_ACJ<void(*)(void*)>(data->Reference, 1)(data->Reference);
}
REIMPL_REPLACE(0x1407b34f0, leaf::Destroy_Cable_Data_ACJ);
void* Cable_Deleting_Destroy_ACJ(void* self, std::uint32_t flags) {
    auto* cable = static_cast<Cable_ACJ*>(self);
    reimpl::use_original_vtable(cable, 0x1408fce48);
    reimpl::use_original_vtable(&cable->VTable10, 0x1408fcee0);
    reimpl::use_original_vtable(&cable->VTable20, 0x1408fcef0);
    reimpl::original<void(*)(void*,std::uint8_t)>(0x1407aff00)(self, 1);
    Destroy_Cable_Data_ACJ(&cable->Data);
    Tidy_Reference_Vector_MC(&cable->Colliders);
    if (cable->Constraints.First) game_stl::Free_Storage(&cable->Constraints);
    if (cable->Particles.First) game_stl::Free_Storage(&cable->Particles);
    Destroy_Al_Renderable_LK(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x298);
    return self;
}
REIMPL_REPLACE(0x1407b2dd0, leaf::Cable_Deleting_Destroy_ACJ);
void* Cable_Destroy_From_Interface10_ACJ(void* self, std::uint32_t flags) {
    return Cable_Deleting_Destroy_ACJ(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x1407b2d4c, leaf::Cable_Destroy_From_Interface10_ACJ);
void* Cable_Destroy_From_Interface20_ACJ(void* self, std::uint32_t flags) {
    return Cable_Deleting_Destroy_ACJ(static_cast<std::uint8_t*>(self) - 0x20, flags);
}
REIMPL_REPLACE(0x1407b2d58, leaf::Cable_Destroy_From_Interface20_ACJ);
void Detach_Lightning_From_Owner_ACJ(void* self) {
    // Rule 15: no deliberate return value on any path.
    if (!static_cast<Lightning_Flag_ACJ*>(self)->Attached) return;
    auto* owner = engine::graphics::Find_Renderable_Scene_As<>(self);
    // signature from call site 1407dcd2d: rcx=owner, rdx=self, r8d=0;
    // r9 is the vtable addressing scratch. Owner slot 27 removes the effect.
    if (owner) Slot_ACJ<void(*)(void*,void*,std::uint32_t)>(owner,27)(owner,self,0);
}
REIMPL_REPLACE(0x1407dcd00, leaf::Detach_Lightning_From_Owner_ACJ);
void Get_Cable_Mesh_Counts_ACJ(void* self, std::uint32_t* vertices, std::uint32_t* indices) {
    auto* data = static_cast<Cable_Data_ACJ*>(self);
    *indices = 0; *vertices = 0;
    const auto count = static_cast<std::uint32_t>(data->Vertices.Last - data->Vertices.First);
    if (count > 2) { *indices = count * 6; *vertices = count * 2 + 2; }
}
REIMPL_REPLACE(0x1407b3b90, leaf::Get_Cable_Mesh_Counts_ACJ);
void* Get_Cable_Path_Position_ACJ(void* self, void* output, std::int32_t index) {
    auto* cable = static_cast<Cable_ACJ*>(self); auto* result = static_cast<Vec3_ACJ*>(output);
    const auto count = static_cast<std::int32_t>(cable->Particles.Last - cable->Particles.First);
    // Original allows index == count.
    if (index <= count && index >= 0) *result = cable->Particles.First[index]->Position;
    else { result->X = 0; result->Y = 0; result->Z = 0; }
    return output;
}
REIMPL_REPLACE(0x1407b0540, leaf::Get_Cable_Path_Position_ACJ);
bool Set_Selected_Cable_Position_ACJ(void* self, const void* position) {
    auto* data = static_cast<Cable_Data_ACJ*>(self);
    if (!Physics_Enabled_ACJ() || data->Selected < 0) return false;
    if (static_cast<std::int32_t>(data->Vertices.Last - data->Vertices.First) <= 0) return false;
    data->Vertices.First[data->Selected].Position = *static_cast<const Vec3_ACJ*>(position);
    data->Dirty = 1; return true;
}
REIMPL_REPLACE(0x1407b4730, leaf::Set_Selected_Cable_Position_ACJ);
void Queue_Cable_Render_Task_ACJ(void* self, void* state) {
    auto* cable = static_cast<Cable_ACJ*>(self);
    if (engine::graphics::Refresh_Renderable_Parent_Flag(self) || (cable->Flags & 0xd) ||
        !(static_cast<Render_State_ACJ*>(state)->Flags & 0x100)) return;
    std::uint32_t vertices = 0, indices = 0;
    Get_Cable_Mesh_Counts_ACJ(&cable->Data, &vertices, &indices);
    if (!vertices) return;
    auto* task = static_cast<Cable_Task_ACJ*>(game_stl::Game_New(0x78));
    if (task) {
        Construct_Render_Task_LL(task, state, self, nullptr, cable->RenderArgument);
        task->Buffer = ~std::uint64_t{0}; reimpl::use_original_vtable(task,0x1408fcf18);
        task->BufferIndex = ~std::uint32_t{0};
    }
    // The original dereferences null if allocation returns null.
    task->First = 0; task->VertexCount = vertices; task->IndexCount = indices;
    Add_Indexed_Membership_BV(state,task,8); // Rule 15: return is ignored.
}
REIMPL_REPLACE(0x1407b1ae0, leaf::Queue_Cable_Render_Task_ACJ);
void Solve_Cable_Constraints_ACJ(void* self) {
    auto* cable = static_cast<Cable_ACJ*>(self);
    if (!Physics_Enabled_ACJ()) return;
    const auto particles = static_cast<std::int32_t>(cable->Particles.Last - cable->Particles.First);
    if (particles <= 0) return;
    const auto constraints = static_cast<std::int32_t>(cable->Constraints.Last - cable->Constraints.First);
    const auto colliders = static_cast<std::int32_t>(cable->Colliders.Last - cable->Colliders.First);
    for (int pass = 0; pass < 4; ++pass) {
        for (std::int64_t i = 0; i < constraints; ++i) {
            auto* constraint = cable->Constraints.First[i];
            // signature from call site 1407b270e: only rcx defined; slot 0 is Solve.
            Slot_ACJ<void(*)(void*)>(constraint,0)(constraint);
        }
        for (std::int64_t i = 0; i < colliders; ++i) {
            for (std::int64_t j = 0; j < particles; ++j) {
                auto* particle = cable->Particles.First[j];
                if (!particle->Fixed) {
                    auto* collider = cable->Colliders.First[i];
                    // signature from call site 1407b274f: rcx=collider, rdx=particle, slot 7.
                    Slot_ACJ<void(*)(void*,void*)>(collider,7)(collider,particle);
                }
            }
        }
    }
}
REIMPL_REPLACE(0x1407b2660, leaf::Solve_Cable_Constraints_ACJ);
} // namespace leaf

#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include <intrin.h>
#include <bit>
namespace {
// BlockingStatus and LuaMemberFunctionWrapper<BlockingStatus>, RTTI at 8febe8/8fec98.
struct Blocking_ACJ { void* VTable; std::uint8_t Pad08[0x18]; std::uint32_t Status; std::uint32_t Pad24; void* Result; };
static_assert(offsetof(Blocking_ACJ,VTable)==0);
static_assert(offsetof(Blocking_ACJ,Status)==0x20);
static_assert(offsetof(Blocking_ACJ,Result)==0x28);
static_assert(sizeof(Blocking_ACJ)==0x30);
struct Lua_Wrapper_ACJ { void* VTable; std::uint8_t Pad08[0x20]; void* Method; void* Object; std::uint8_t Flag; std::uint8_t Pad39[7]; };
static_assert(offsetof(Lua_Wrapper_ACJ,VTable)==0);
static_assert(offsetof(Lua_Wrapper_ACJ,Method)==0x28);
static_assert(offsetof(Lua_Wrapper_ACJ,Object)==0x30);
static_assert(offsetof(Lua_Wrapper_ACJ,Flag)==0x38);
static_assert(sizeof(Lua_Wrapper_ACJ)==0x40);
struct Root_Result_ACJ { float Root; std::int32_t Status, Iterations; };
static_assert(offsetof(Root_Result_ACJ,Root)==0);
static_assert(offsetof(Root_Result_ACJ,Status)==4);
static_assert(offsetof(Root_Result_ACJ,Iterations)==8);
// alRenderablePlane's position/color/UV vertex, stride from 1407df030.
struct Plane_Vertex_ACJ { float X,Y,Z; std::uint32_t Color; float U,V; };
static_assert(sizeof(Plane_Vertex_ACJ)==0x18);
static_assert(offsetof(Plane_Vertex_ACJ,X)==0);
static_assert(offsetof(Plane_Vertex_ACJ,Y)==4);
static_assert(offsetof(Plane_Vertex_ACJ,Z)==8);
static_assert(offsetof(Plane_Vertex_ACJ,Color)==0xc);
static_assert(offsetof(Plane_Vertex_ACJ,U)==0x10);
static_assert(offsetof(Plane_Vertex_ACJ,V)==0x14);
using Plane_Vector_ACJ = game_stl::Vector<Plane_Vertex_ACJ>;
struct Plane_ACJ {
    std::uint8_t Pad00[0xc8]; float TextureRows[2][4]; std::uint8_t PadE8[0x10];
    Vec3_ACJ Direction; float Scale; void* Texture; void* Material;
    Plane_Vector_ACJ Polygon; game_stl::Vector<Vec3_ACJ> Auxiliary;
};
static_assert(offsetof(Plane_ACJ,TextureRows)==0xc8);
static_assert(offsetof(Plane_ACJ,Direction)==0xf8);
static_assert(offsetof(Plane_ACJ,Scale)==0x104);
static_assert(offsetof(Plane_ACJ,Texture)==0x108);
static_assert(offsetof(Plane_ACJ,Material)==0x110);
static_assert(offsetof(Plane_ACJ,Polygon)==0x118);
static_assert(offsetof(Plane_ACJ,Auxiliary)==0x130);
struct Clip_Plane_ACJ { float X,Y,Z,Distance; };
static_assert(sizeof(Clip_Plane_ACJ)==0x10);
static_assert(offsetof(Clip_Plane_ACJ,X)==0);
static_assert(offsetof(Clip_Plane_ACJ,Y)==4);
static_assert(offsetof(Clip_Plane_ACJ,Z)==8);
static_assert(offsetof(Clip_Plane_ACJ,Distance)==12);
struct Clip_Context_ACJ {
    std::uint8_t Pad00[0x124]; Clip_Plane_ACJ Planes[4]; std::uint8_t Pad164[0x20]; Vec3_ACJ Corners[8];
};
static_assert(offsetof(Clip_Context_ACJ,Planes)==0x124);
static_assert(offsetof(Clip_Context_ACJ,Corners)==0x184);
struct Matrix_ACJ { float Row[3][4]; };
static_assert(sizeof(Matrix_ACJ)==0x30);
static_assert(offsetof(Matrix_ACJ,Row)==0);
float Transform_Component_ACJ(const float* row,const Vec3_ACJ& v) { return ((row[0]*v.X + row[1]*v.Y) + row[2]*v.Z) + row[3]; }
float Min_ACJ(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_ACJ(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
void Copy_Plane_Vertex_ACJ(Plane_Vertex_ACJ* to,const Plane_Vertex_ACJ* from) {
    to->X=from->X;to->Y=from->Y;to->Z=from->Z;to->Color=from->Color;to->U=from->U;to->V=from->V;
}
void Append_Plane_Vertex_ACJ(Plane_Vector_ACJ* vector,const Plane_Vertex_ACJ* value) {
    if(vector->Last==vector->End) leaf::Insert_Plane_Vertex_Reallocate_ACJ(vector,vector->Last,value);
    else {
        auto* to=vector->Last;to->X=value->X;to->Y=value->Y;to->Z=value->Z;to->Color=value->Color;
        const float u=value->U;vector->Last+=1;to->U=u;to->V=value->V;
    }
}
struct Owned_Clip_Buffer_ACJ {Plane_Vector_ACJ Values{};~Owned_Clip_Buffer_ACJ(){if(Values.First)game_stl::Free_Storage(&Values);}};
Owned_Clip_Buffer_ACJ& Clip_Buffer_Owner_ACJ(){static Owned_Clip_Buffer_ACJ owner;return owner;}
Plane_Vector_ACJ& Clip_Buffer_ACJ(){
    auto& buffer=Clip_Buffer_Owner_ACJ().Values;
    if(!buffer.First){
        buffer.First=static_cast<Plane_Vertex_ACJ*>(game_stl::Game_New(0x300));
        buffer.End=buffer.First+32;
        for(int i=0;i<32;++i)buffer.First[i]={0,0,0,0,0,0};
        buffer.Last=buffer.First+32;
    }
    return buffer;
}

}
namespace leaf {
void Destroy_Plane_Clip_Workspace_ACJ() noexcept{auto& buffer=Clip_Buffer_Owner_ACJ().Values;if(buffer.First)game_stl::Free_Storage(&buffer);}
void* Construct_Blocking_Status_ACJ(std::uint32_t status) {
    return engine::lua::New_Blocking_Status(status);
}
REIMPL_REPLACE(0x1407d8e60,leaf::Construct_Blocking_Status_ACJ);
void* Solve_Secant_Root_ACJ(void*,void* output,float(*evaluate)(float),float current,float previous,float tolerance,std::int32_t limit) {
    auto* result=static_cast<Root_Result_ACJ*>(output);std::int32_t iterations=0;result->Status=0;
    // Callback 1403aba90 (caller 140399c10) reads only xmm0 and returns xmm0.
    // Call sites 1407d6927/1407d6979 both pass the scalar in xmm0.
    float value=evaluate(previous);
    float distance=std::fabs(current-previous);
    if(distance>=tolerance) {
        while(iterations<limit) {
            ++iterations;const float next=evaluate(current);const float difference=next-value;
            if(static_cast<double>(difference)==0.0) {result->Status=2;break;}
            const float step=((current-previous)*next)/(next-value);
            previous=current;value=next;current=current-step;
            distance=std::fabs(current-previous);
            if(!(distance>=tolerance))break;
        }
    }
    if(iterations>=limit)result->Status=3;
    result->Root=current;result->Iterations=iterations;return output;
}
REIMPL_REPLACE(0x1407d68e0,leaf::Solve_Secant_Root_ACJ);
void* Insert_Plane_Vertex_Reallocate_ACJ(void* self,void* position,const void* value) {
    auto* vector=static_cast<Plane_Vector_ACJ*>(self);auto* where=static_cast<Plane_Vertex_ACJ*>(position);
    auto* source=static_cast<const Plane_Vertex_ACJ*>(value);
    const auto index=where-vector->First;const auto oldSize=vector->Last-vector->First;
    constexpr std::uint64_t maximum=0xaaaaaaaaaaaaaaa;
    if(static_cast<std::uint64_t>(oldSize)==maximum)Throw_Container_Length_RX();
    const auto newSize=static_cast<std::uint64_t>(oldSize)+1;
    const auto capacity=static_cast<std::uint64_t>(vector->End-vector->First);
    std::uint64_t newCapacity=maximum;
    if(capacity<=maximum-(capacity>>1)) {newCapacity=capacity+(capacity>>1);if(newCapacity<newSize)newCapacity=newSize;}
    auto* storage=static_cast<Plane_Vertex_ACJ*>(statics::Allocate<24>(self,newCapacity));
    auto* inserted=storage+index;
    // FH4 state 0 covers 1407df102..1407df1c4. Catch funclet 1407e3ce0
    // frees the allocated array with 14014edd0, then rethrows.
    try {
        Copy_Plane_Vertex_ACJ(inserted,source);
        if(where==vector->Last) {
            auto* to=storage;for(auto* from=vector->First;from!=vector->Last;++from,++to)Copy_Plane_Vertex_ACJ(to,from);
        } else {
            reimpl::original<void*(*)(void*,const void*,const void*,void*)>(0x1407e00b0)(self,vector->First,where,storage);
            reimpl::original<void*(*)(void*,const void*,const void*,void*)>(0x1407e00b0)(self,where,vector->Last,inserted+1);
        }
    } catch (...) {
        reimpl::original<void(*)(void*,void*,std::uint64_t)>(0x14014edd0)(self,storage,newCapacity);
        throw;
    }
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x1404bdda0)(self,storage,newSize,newCapacity);
    return inserted;
}
REIMPL_REPLACE(0x1407df030,leaf::Insert_Plane_Vertex_Reallocate_ACJ);
void Clip_Plane_Polygon_ACJ(void* self,const void* clippingPlane) {
    auto* vector=static_cast<Plane_Vector_ACJ*>(self);auto* plane=static_cast<const Clip_Plane_ACJ*>(clippingPlane);
    auto* buffer=&Clip_Buffer_ACJ();
    const auto count=static_cast<std::int32_t>(vector->Last-vector->First);
    reimpl::original<void(*)(void*,std::uint64_t)>(0x1407e0120)(buffer,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
    for(std::int64_t i=0;i<count;++i) {Plane_Vertex_ACJ copy=vector->First[i];Copy_Plane_Vertex_ACJ(buffer->First+i,&copy);}
    reimpl::original<void(*)(void*,std::uint64_t)>(0x1407e0120)(self,0);
    for(std::int32_t i=0;i<count;++i) {
        auto* a=buffer->First+i;auto* b=buffer->First+(i+1)%count;
        const float nx=plane->X,ny=plane->Y,nz=plane->Z,d=plane->Distance;
        const float ax=a->X,ay=a->Y,az=a->Z,bx=b->X,by=b->Y,bz=b->Z;
        // COMISS/SETB treats unordered as inside too.
        const bool insideA=!(((nx*ax+ny*ay)+nz*az)-d>=0.0f);
        const bool insideB=!(((nx*bx+ny*by)+nz*bz)-d>=0.0f);
        if(insideA&&insideB) {Append_Plane_Vertex_ACJ(vector,b);continue;}
        if(!insideA&&!insideB)continue;
        const float dx=bx-ax,dy=by-ay,dz=bz-az;
        // The exit edge accumulates Y before X; the entry edge accumulates X before Y.
        const float denominator=insideA ? ((ny*dy+nx*dx)+nz*dz) : ((dx*nx+dy*ny)+dz*nz);
        float t;
        if(!(std::fabs(denominator)>=(0x1.a36e2ep-14f)))t=0.0f;
        else t=(((nx*d-ax)*nx+(ny*d-ay)*ny)+(nz*d-az)*nz)/denominator;
        Plane_Vertex_ACJ intersection;
        intersection.X=dx*t+ax;intersection.Y=dy*t+ay;intersection.Z=dz*t+az;
        intersection.U=(b->U-a->U)*t+a->U;intersection.V=(b->V-a->V)*t+a->V;
        const auto weight=static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(t * engine::graphics::Color_Channel_Divisor)))&255;
        const auto inverse=255-weight;const auto first=a->Color,second=b->Color;
        std::uint32_t color=0;
        for(unsigned shift=0;shift<32;shift+=8)color|=((((first>>shift)&255)*inverse+((second>>shift)&255)*weight)>>8&255)<<shift;
        intersection.Color=color;Append_Plane_Vertex_ACJ(vector,&intersection);
        if(!insideA)Append_Plane_Vertex_ACJ(vector,buffer->First+(i+1)%count);
    }
}
REIMPL_REPLACE(0x1407df500,leaf::Clip_Plane_Polygon_ACJ);
void Build_Clipped_Plane_Polygon_ACJ(void* self,void* context) {
    auto* object=static_cast<Plane_ACJ*>(self);auto* clip=static_cast<Clip_Context_ACJ*>(context);
    const Vec3_ACJ start{object->Direction.X*object->Scale,object->Direction.Y*object->Scale,object->Direction.Z*object->Scale};
    const Vec3_ACJ end{object->Direction.X+start.X,object->Direction.Y+start.Y,object->Direction.Z+start.Z};
    Matrix_ACJ matrix;Look_At_Matrix_CH(&matrix.Row[0][0],&start.X,&end.X,0.0f);
    const Matrix_ACJ matrixCopy=matrix;Matrix_ACJ inverse;Invert_Affine_Matrix_RC(&matrixCopy,&inverse);
    Vec3_ACJ projected[8];
    for(int i=0;i<8;++i) {
        projected[i].X=Transform_Component_ACJ(inverse.Row[0],clip->Corners[i]);
        projected[i].Y=Transform_Component_ACJ(inverse.Row[1],clip->Corners[i]);projected[i].Z=0.0f;
    }
    float minX=Min_ACJ(projected[1].X,projected[0].X),maxX=Max_ACJ(projected[1].X,projected[0].X);
    float maxY=Max_ACJ(projected[1].Y,projected[0].Y),maxZ=Max_ACJ(projected[1].Z,projected[0].Z);
    for(int i=2;i<8;++i){minX=Min_ACJ(minX,projected[i].X);maxX=Max_ACJ(maxX,projected[i].X);maxY=Max_ACJ(maxY,projected[i].Y);maxZ=Max_ACJ(maxZ,projected[i].Z);}
    // Preserve the original's in-place corner writes during the minima reductions.
    projected[0].X=minX;projected[1].X=maxX;projected[2].X=maxX;projected[3].X=minX;
    float minY=Min_ACJ(projected[1].Y,projected[0].Y);
    minY=Min_ACJ(minY,projected[2].Y);projected[2].Y=maxY;
    minY=Min_ACJ(minY,projected[3].Y);projected[3].Y=maxY;
    for(int i=4;i<8;++i)minY=Min_ACJ(minY,projected[i].Y);
    float minZ=Min_ACJ(projected[1].Z,projected[0].Z);
    projected[1].Z=0;projected[0].Y=minY;projected[1].Y=minY;
    minZ=Min_ACJ(minZ,projected[2].Z);projected[2].Z=maxZ;
    minZ=Min_ACJ(minZ,projected[3].Z);projected[3].Z=0;
    for(int i=4;i<8;++i)minZ=Min_ACJ(minZ,projected[i].Z);
    projected[0].Z=minZ;
    reimpl::original<void(*)(void*,std::uint64_t)>(0x1407e0120)(&object->Polygon,0);
    Resize_Uninitialized_Triples_SV(&object->Auxiliary,0);
    for(int i=0;i<4;++i) {
        Plane_Vertex_ACJ vertex;
        vertex.X=Transform_Component_ACJ(matrix.Row[0],projected[i]);
        vertex.Y=Transform_Component_ACJ(matrix.Row[1],projected[i]);
        vertex.Z=Transform_Component_ACJ(matrix.Row[2],projected[i]);vertex.Color=0xffffffff;
        const auto& u=object->TextureRows[0];const auto& v=object->TextureRows[1];
        vertex.U=(vertex.X*u[0]+vertex.Y*u[1])+(vertex.Z*u[2]+u[3]);
        vertex.V=(vertex.Y*v[1]+vertex.X*v[0])+(vertex.Z*v[2]+v[3]);
        Append_Plane_Vertex_ACJ(&object->Polygon,&vertex);
    }
    for(int i=0;i<4;++i)Clip_Plane_Polygon_ACJ(&object->Polygon,&clip->Planes[i]);
}
REIMPL_REPLACE(0x1407de8d0,leaf::Build_Clipped_Plane_Polygon_ACJ);
void Render_Clipped_Plane_ACJ(void* self,void* contextPointer) {
    auto* object=static_cast<Plane_ACJ*>(self);Build_Clipped_Plane_Polygon_ACJ(self,*static_cast<void**>(contextPointer));
    const auto count=static_cast<std::uint32_t>(object->Polygon.Last-object->Polygon.First);
    if(count<3)return;
    std::uint32_t identity[12];std::memcpy(identity,engine::math::Identity_Affine_Data<0>(),sizeof identity);
    Set_Matrix_And_Enable_SQ(identity);
    Plane_Vertex_ACJ* vertices=nullptr;std::uint16_t* indices=nullptr;
    const auto triangles=static_cast<std::int32_t>(count-2);
    reimpl::original<bool(*)(std::uint32_t,void*,std::uint32_t,void*)>(0x14013d4a0)(count,&vertices,static_cast<std::uint32_t>(triangles)*3,&indices);
    for(std::int32_t i=0;i<triangles;++i){indices[i*3]=0;indices[i*3+1]=static_cast<std::uint16_t>(i+1);indices[i*3+2]=static_cast<std::uint16_t>(i+2);}
    if(static_cast<std::int32_t>(count)>0) for(std::uint32_t i=0;i<count;++i)Copy_Plane_Vertex_ACJ(vertices+i,object->Polygon.First+i);
    if(object->Material) reimpl::original<std::uint8_t(*)(std::int32_t,void*)>(0x14013d520)(0,object->Material);
    else {
        reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,object->Texture,0,0);
        reimpl::original<std::uint8_t(*)(std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(0x14013d4e0)(0,1,0,0);
    }
    // Rule 15: all paths return residual rax only.
}
REIMPL_REPLACE(0x1407de530,leaf::Render_Clipped_Plane_ACJ);
} // namespace leaf
namespace {
// CameraShakeEffectClass (vtable 1408fedb8, slot 4): seven indexed scalar controls.
// Field meanings follow 1407d97d0; the original member names are unknown.
struct Noise_Control_ACJ { std::uint8_t Pad[0x20]; float Value; };
static_assert(offsetof(Noise_Control_ACJ,Value)==0x20);
struct Noise_Controller_ACJ {
    std::uint8_t Pad00[0x10]; std::uint8_t Parameters[0x18]; Vec3_ACJ Offset; float Third;
    std::int32_t FadeIn,FadeOut,AmplitudeX,AmplitudeY,Frequency,Phase,AmplitudeZ;
};
static_assert(offsetof(Noise_Controller_ACJ,Parameters)==0x10);
static_assert(offsetof(Noise_Controller_ACJ,Offset)==0x28);
static_assert(offsetof(Noise_Controller_ACJ,Third)==0x34);
static_assert(offsetof(Noise_Controller_ACJ,FadeIn)==0x38);
static_assert(offsetof(Noise_Controller_ACJ,FadeOut)==0x3c);
static_assert(offsetof(Noise_Controller_ACJ,AmplitudeX)==0x40);
static_assert(offsetof(Noise_Controller_ACJ,AmplitudeY)==0x44);
static_assert(offsetof(Noise_Controller_ACJ,Frequency)==0x48);
static_assert(offsetof(Noise_Controller_ACJ,Phase)==0x4c);
static_assert(offsetof(Noise_Controller_ACJ,AmplitudeZ)==0x50);
struct Color_Transition_ACJ {
    std::uint8_t Pad00[0x120]; Color_ACJ Start,End;std::uint32_t Packed;float Duration;std::uint8_t Complete;
};
static_assert(offsetof(Color_Transition_ACJ,Start)==0x120);
static_assert(offsetof(Color_Transition_ACJ,End)==0x130);
static_assert(offsetof(Color_Transition_ACJ,Packed)==0x140);
static_assert(offsetof(Color_Transition_ACJ,Duration)==0x144);
static_assert(offsetof(Color_Transition_ACJ,Complete)==0x148);
float Smooth_Noise_Fraction_ACJ(float value) {
    // The first two COMISS branches choose the interior calculation for NaN.
    const float one=(1.0f);
    if(0.0f>=value)return 0.0f;
    if(!(value<one)) {
        if(!std::isnan(value))return one;
    }
    const float x=(value-0.0f)/(one-0.0f);
    const float square=x*x;
    return ((0x1.8p+1f)-x * (0x1p+1f))*square;
}
}
namespace leaf {
float Evaluate_Smooth_Noise_ACJ(const float* point) {
    const float floorX=std::floor(point[0]);
    const float floorY=std::floor(point[1]);
    const float floorZ=std::floor(point[2]);
    const float x=Smooth_Noise_Fraction_ACJ(point[0]-floorX),y=Smooth_Noise_Fraction_ACJ(point[1]-floorY);
    const float dz=point[2]-floorZ;
    // Z uses JAE for the lower clamp: unordered goes through the cubic too.
    const float z=Smooth_Noise_Fraction_ACJ(dz);
    const auto ix=static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(floorX)));
    const auto iy=static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(floorY)));
    const auto iz=static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(floorZ)));
    const auto* permutation=foundation::Noise_Permutation;
    // The fork uses signed, evenly spaced lattice values for particle flicker.
    // Reuse the noise permutation without advancing the simulation RNG.
    static constexpr auto values=[] {
        std::array<float,256> result{};
        for(std::size_t i=0;i<result.size();++i)
            result[i]=(2.0f*foundation::Noise_Permutation[i]-255.0f)/255.0f;
        return result;
    }();
    const auto a=static_cast<std::uint32_t>(permutation[ix])+iy;
    const auto b=static_cast<std::uint32_t>(permutation[static_cast<std::uint32_t>(ix)+1])+iy;
    const auto a1=static_cast<std::uint32_t>(permutation[a+1])+iz;
    const auto b1=static_cast<std::uint32_t>(permutation[b+1])+iz;
    const auto a0=static_cast<std::uint32_t>(permutation[a])+iz;
    const auto b0=static_cast<std::uint32_t>(permutation[b])+iz;
    const float upper1=(values[(b1+1)&255]-values[(a1+1)&255])*x+values[(a1+1)&255];
    const float upper0=(values[(b0+1)&255]-values[(a0+1)&255])*x+values[(a0+1)&255];
    const float lower1=(values[b1&255]-values[a1&255])*x+values[a1&255];
    const float lower0=(values[b0&255]-values[a0&255])*x+values[a0&255];
    const float upper=(upper1-upper0)*y+upper0;
    const float lower=(lower1-lower0)*y+lower0;
    return (upper-lower)*z+lower;
}
REIMPL_REPLACE(0x1407d8310,leaf::Evaluate_Smooth_Noise_ACJ);
void Update_Noise_Offset_ACJ(void* self,float time,const float* basis) {
    auto* controller=static_cast<Noise_Controller_ACJ*>(self);
    const auto lookup=[&](std::int32_t index) {return static_cast<Noise_Control_ACJ*>(engine::camera::Parameter_At(controller->Parameters,index))->Value;};
    const float amplitudeX=lookup(controller->AmplitudeX),amplitudeY=lookup(controller->AmplitudeY);
    const float fadeOut=lookup(controller->FadeOut),fadeIn=lookup(controller->FadeIn);
    const float frequency=lookup(controller->Frequency),phase=lookup(controller->Phase),amplitudeZ=lookup(controller->AmplitudeZ);
    const float coordinate=frequency*time;
    float point[3]={coordinate,phase,0.0f};
    const float envelope=Evaluate_Camera_Noise_Envelope_KG(time,fadeIn,fadeOut);
    float x=Accumulate_Scaled_Gradient_Noise_KF(point,3);x=x*amplitudeX;x=x*envelope;
    point[0]=coordinate;point[1]=phase;point[2]=100.0f;
    float y=Accumulate_Scaled_Gradient_Noise_KF(point,3);y=y*amplitudeY;y=y*envelope;
    point[0]=coordinate;point[1]=phase;point[2]=0x1.2f244p+8f;
    float z=Accumulate_Scaled_Gradient_Noise_KF(point,3);z=z*amplitudeZ;z=z*envelope;
    float ax=basis[0],ay=basis[4],az=basis[8],bx=basis[1],by=basis[5],bz=basis[9];
    const float aLength=std::sqrt((ax*ax+ay*ay)+az*az);
    if(aLength>0.0f){const float reciprocal=::engine::constants::Scalar_One/aLength;ax=ax*reciprocal;ay=ay*reciprocal;az=az*reciprocal;}
    const float bLength=std::sqrt((by*by+bx*bx)+bz*bz);
    if(bLength>0.0f){const float reciprocal=::engine::constants::Scalar_One/bLength;bx=bx*reciprocal;by=by*reciprocal;bz=bz*reciprocal;}
    controller->Third=z;controller->Offset.X=bx*y+ax*x;controller->Offset.Y=by*y+ay*x;controller->Offset.Z=bz*y+az*x;
}
REIMPL_REPLACE(0x1407d97d0,leaf::Update_Noise_Offset_ACJ);
void Update_Cable_Color_ACJ(void* self,float elapsed) {
    auto* transition=static_cast<Color_Transition_ACJ*>(self);
    std::uint8_t red,green,blue,alpha;
    const auto pack=[&](const float* color) {
        engine::graphics::Float_Color_To_Bytes(color,&red,&green,&blue,&alpha);
    };
    const auto store=[&] {transition->Packed=(((static_cast<std::uint32_t>(alpha)<<8|red)<<8|green)<<8)|blue;};
    if(transition->Duration>0.0f) {
        if(transition->Complete)return;
        if(!(elapsed>transition->Duration)) {
            const float fraction=elapsed/transition->Duration;
            Color_ACJ scaledEnd,scaledStart,mixed;
            auto* end=static_cast<float*>(Scale_And_Clamp_Color_BV(&transition->End,&scaledEnd,fraction));
            auto* start=static_cast<float*>(Scale_And_Clamp_Color_BV(&transition->Start,&scaledStart,::engine::constants::Scalar_One-fraction));
            Add_Saturated_Color_CK(start,mixed.Component,end);


            pack(mixed.Component);store();return;
        }
        pack(transition->End.Component);transition->Complete=1;
    } else pack(transition->Start.Component);
    store();
}
REIMPL_REPLACE(0x1407b6820,leaf::Update_Cable_Color_ACJ);
void* Clone_Lightning_Effect_ACJ(void* self) {
    auto* source=static_cast<Lightning_ACJ*>(self);
    auto* result=static_cast<Lightning_ACJ*>(game_stl::Game_New(0x1b0));
    try{Construct_Lightning_Effect_ACH(result);}catch(...){game_stl::Game_Delete(result,0x1b0);throw;}
    try {
    if(&result->Name!=&source->Name)Assign_String_TA(&result->Name,source->Name.c_str(),source->Name.Size);
    for(int i=0;i<7;++i)result->Parameters[i]=source->Parameters[i];
    result->Colors[0]=source->Colors[0];result->Colors[1]=source->Colors[1];
    result->Segments=source->Segments;result->Jitter=source->Jitter;result->Taper=source->Taper;
    result->Start.X=source->Start.X;result->Start.Y=source->Start.Y;result->Start.Z=source->Start.Z;
    result->End.X=source->End.X;result->End.Y=source->End.Y;result->End.Z=source->End.Z;result->Width=source->Width;
    if(&result->Texture!=&source->Texture)Assign_String_TA(&result->Texture,source->Texture.c_str(),source->Texture.Size);
    result->State[0]=source->State[0];result->State[1]=source->State[1];
    result->Extra.X=source->Extra.X;result->Extra.Y=source->Extra.Y;result->Extra.Z=source->Extra.Z;
    result->FlagBytes[0]=source->FlagBytes[0];result->Enabled=source->Enabled;return result;
    }catch(...){Lightning_Deleting_Destroy_ACJ(result,1);throw;}
}
REIMPL_REPLACE(0x1407dc7c0,leaf::Clone_Lightning_Effect_ACJ);
} // namespace leaf
