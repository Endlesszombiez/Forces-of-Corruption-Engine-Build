#include "game/render/mesh_additive.hpp"
#include "game/modes/planet_connections.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/modes/victory_state.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/anim/skeleton.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/effect_techniques.hpp"
#include "game/render/model_access.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/render/callback_queue.hpp"
#include "game/render/device_state.hpp"
#include "game/net/connection.hpp"
// Recovery group pg. Partial layouts are supported by the assigned disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "leaf_api_pg.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/render/model_hierarchy.hpp"

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object, std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
// RefCountClass slot 1, 1401f92c0, shared by LineSubClass, ModelClass,
// alSkeletonConstants and alD3dTexture. No parameters beyond this; eax result.
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
// GameModeClass: 30 tactical (14017dc70/14013b7d0), 31 galactic
// (14013b7d0/14017dc70), 61 tactical interface (1403b8190/14017d070).
void* Mode() { return *engine::modes::Manager_Field<void*,0x38>(); }
bool Tactical(void* p) { return Slot<bool(*)(void*)>(p,30)(p); }
void* Tactical_Interface(void* p) { return Slot<void*(*)(void*)>(p,61)(p); }
// GameObjectClass primary slot 2, 140395ac0: integer behavior id -> pointer.
void* Query(void* p, std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(p,2)(p,id); }
struct Command_Flags { std::uint8_t Pad[0xec]; std::uint8_t Active; std::uint8_t Secondary; };
FIELD(Command_Flags,Active,0xec); FIELD(Command_Flags,Secondary,0xed);
// Line holder (original name unknown), constructed by 140046350/140047370:
// LineSubClass +0, SceneClass +8, ModelClass +10.
struct Line_Holder { void* Line; void* Scene; void* Model; std::uint8_t Pad[8]; };
FIELD(Line_Holder,Line,0); FIELD(Line_Holder,Scene,8); FIELD(Line_Holder,Model,0x10);
// Skeleton animation data, constructed by 140145720; 140145ab0 creates
// alSkeletonConstants at +0, and three matrix vectors at +28/+40/+58.
struct Skeleton_Data { void* Constants; std::uint8_t Pad8[8]; game_stl::Vector<std::uint8_t> Flags; game_stl::Vector<std::uint8_t> Transforms[3]; void* Cached; };
FIELD(Skeleton_Data,Constants,0); FIELD(Skeleton_Data,Flags,0x10); FIELD(Skeleton_Data,Transforms,0x28); FIELD(Skeleton_Data,Cached,0x70);
// alD3dTextureCube, constructor 140198de0 and base 140185d30.
struct Cube_Texture { std::uint8_t Pad[0x20]; game_stl::String Name; std::uint8_t Pad40[8]; game_stl::String Label; std::uint8_t Pad68[0x10]; IDirect3DCubeTexture9* Texture; };
FIELD(Cube_Texture,Name,0x20); FIELD(Cube_Texture,Label,0x48); FIELD(Cube_Texture,Texture,0x78);
// alD3dEffect::EffectTex, array stride from imul 38 at 1401afc70.
struct Effect_Texture { void* Texture; std::uint8_t Pad8[0x20]; const char* Handle; std::uint8_t Pad30[8]; };
FIELD(Effect_Texture,Texture,0); FIELD(Effect_Texture,Handle,0x28); static_assert(sizeof(Effect_Texture)==0x38);
struct Effect { std::uint8_t Pad[0x68]; void* D3DXEffect; std::uint8_t Pad70[0xe8]; Effect_Texture* Textures; std::int32_t Count; };
FIELD(Effect,D3DXEffect,0x68); FIELD(Effect,Textures,0x158); FIELD(Effect,Count,0x160);
// DynamicVector storage tail: data/count/capacity with heap-ownership bit.
struct Dynamic_Storage { void* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Dynamic_Storage,Data,0); FIELD(Dynamic_Storage,Count,8); FIELD(Dynamic_Storage,Capacity,0xc);
void Free_Dynamic(Dynamic_Storage& v) {
    if (!v.Data) return;
    if(v.Capacity & 0x80000000u) {
        auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Data);
    } else reimpl::original<void(*)(void*)>(0x140769c94)(v.Data);
    v.Capacity &= 0x80000000u; v.Data=nullptr; v.Count=0;
}
// Reset record at 1403409f0, original class name unknown.
struct Reset_State { std::uint8_t Pad[0x18]; std::int64_t Id; void* Target; std::uint32_t State; std::uint8_t Pad2c[0xc]; Dynamic_Storage First; std::uint8_t Pad48[8]; Dynamic_Storage Second; void* Link; void* Owner; std::uint64_t Time; std::uint32_t Count; std::uint16_t Flags; std::uint8_t Enabled; std::uint8_t Pad7f; void* Extra; };
FIELD(Reset_State,Id,0x18); FIELD(Reset_State,Target,0x20); FIELD(Reset_State,State,0x28); FIELD(Reset_State,First,0x38); FIELD(Reset_State,Second,0x50); FIELD(Reset_State,Link,0x60); FIELD(Reset_State,Owner,0x68); FIELD(Reset_State,Time,0x70); FIELD(Reset_State,Count,0x78); FIELD(Reset_State,Flags,0x7c); FIELD(Reset_State,Enabled,0x7e); FIELD(Reset_State,Extra,0x80);
// VictoryMonitorClass member record, 30-byte stride; string vector at +18.
struct Victory_Record { std::uint8_t Pad[0x18]; game_stl::Vector<game_stl::String> Names; };
FIELD(Victory_Record,Names,0x18); static_assert(sizeof(Victory_Record)==0x30);
struct Victory_Monitor { void* Owner; game_stl::Vector<Victory_Record> Records; std::uint8_t Enabled; std::uint8_t Pad21[3]; std::uint32_t State; std::int64_t Id; void* Target; std::uint32_t Count; std::uint8_t Flag; std::uint8_t Pad3d[3]; game_stl::Vector<game_stl::String> Names; void* Pending; void* Vtable; Dynamic_Storage Awaiting; };
FIELD(Victory_Monitor,Owner,0); FIELD(Victory_Monitor,Records,8); FIELD(Victory_Monitor,Enabled,0x20); FIELD(Victory_Monitor,State,0x24); FIELD(Victory_Monitor,Id,0x28); FIELD(Victory_Monitor,Target,0x30); FIELD(Victory_Monitor,Count,0x38); FIELD(Victory_Monitor,Flag,0x3c); FIELD(Victory_Monitor,Names,0x40); FIELD(Victory_Monitor,Pending,0x58); FIELD(Victory_Monitor,Vtable,0x60); FIELD(Victory_Monitor,Awaiting,0x68);
// GameObjectClass position, locomotor data, type and behavior tag fields.
struct Object_Type { std::uint8_t Pad[0xad]; std::uint8_t Ground; std::uint8_t PadAe[0x23]; std::uint8_t Can_Move; std::uint8_t PadD2[0x22de]; float Threshold; };
FIELD(Object_Type,Ground,0xad); FIELD(Object_Type,Can_Move,0xd1); FIELD(Object_Type,Threshold,0x23b0);
struct Locomotor_Data { std::uint8_t Pad[0x2b3]; std::uint8_t Pending; };
FIELD(Locomotor_Data,Pending,0x2b3);
struct Object { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x24]; Locomotor_Data* Locomotor; std::uint8_t PadB0[0x1e8]; Object_Type* Type; std::uint8_t Pad2a0[0x93]; std::int8_t Locomotor_Tag; };
FIELD(Object,Position,0x78); FIELD(Object,Locomotor,0xa8); FIELD(Object,Type,0x298); FIELD(Object,Locomotor_Tag,0x333);
struct Pointer_Array { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Pointer_Array,Data,8); FIELD(Pointer_Array,Count,0x10); FIELD(Pointer_Array,Capacity,0x14); static_assert(sizeof(Pointer_Array)==0x18);
struct Distance_Policy { std::uint8_t Pad[0x84]; std::uint8_t Both; };
FIELD(Distance_Policy,Both,0x84);
// Renderable manager: two DynamicVectorClass<alRenderable*> subobjects.
struct Renderable_Manager { std::uint8_t Pad[8]; Pointer_Array Loaded; std::uint8_t Pad20[0x18]; Pointer_Array Cached; };
FIELD(Renderable_Manager,Loaded,8); FIELD(Renderable_Manager,Cached,0x38);
// PacketClass's secondary RefCountClass is +60 (RTTI subobject_offset 96).
struct Packet { std::uint8_t Pad[0x60]; void* Ref_Vtable; };
FIELD(Packet,Ref_Vtable,0x60);
struct Packet_Node { Packet_Node* Next; Packet_Node* Prev; Packet* Value; };
FIELD(Packet_Node,Next,0); FIELD(Packet_Node,Prev,8); FIELD(Packet_Node,Value,0x10); static_assert(sizeof(Packet_Node)==0x18);
struct Packet_Channel { std::uint32_t State; std::uint8_t Pad4[0x44]; Packet_Node* Head; std::uint64_t Count; std::uint8_t Pad58[0x10]; CRITICAL_SECTION Lock; };
FIELD(Packet_Channel,State,0); FIELD(Packet_Channel,Head,0x48); FIELD(Packet_Channel,Count,0x50); FIELD(Packet_Channel,Lock,0x68);
struct Type_Link { void* Id; Type_Link* Parent; }; FIELD(Type_Link,Parent,8);
struct Shader_Binding { void* Part; void* Shader; }; FIELD(Shader_Binding,Shader,8); static_assert(sizeof(Shader_Binding)==0x10);
struct Mesh { std::uint8_t Pad[0xf0]; Shader_Binding* Materials; std::int32_t Count; };
FIELD(Mesh,Materials,0xf0); FIELD(Mesh,Count,0xf8);
struct Render_Object { std::uint8_t Pad[0x2a0]; void* Hierarchy; }; FIELD(Render_Object,Hierarchy,0x2a0);
struct Mesh_Behavior { std::uint8_t Pad[0x28]; Render_Object* Owner; }; FIELD(Mesh_Behavior,Owner,0x28);
struct UI_Owner { std::uint8_t Pad[0x2968]; std::int32_t State; }; FIELD(UI_Owner,State,0x2968);
// ConnectionClass, constructor 1402096a0; PacketHandlerClass at +28.
struct Connection { std::uint8_t Pad[8]; void* Name; void* Description; std::uint8_t Pad18[8]; void* Reliable; void* Handler; std::uint8_t Owns_Handler; std::uint8_t Pad31[0x17]; game_stl::List Packets; std::uint8_t Pad58[0x10]; CRITICAL_SECTION Lock; };
FIELD(Connection,Name,8); FIELD(Connection,Description,0x10); FIELD(Connection,Reliable,0x20); FIELD(Connection,Handler,0x28); FIELD(Connection,Owns_Handler,0x30); FIELD(Connection,Packets,0x48); FIELD(Connection,Lock,0x68);
#undef FIELD
}
namespace leaf {
void Clear_Command_Mode_Flags_PG(void* self) {
    auto* s=static_cast<Command_Flags*>(self);
    void* mode=Mode();
    if(mode) {
        if(Tactical(mode)) {
            void* p=Tactical_Interface(Mode());
            tiny::Store_Byte_Field<0x10d,0>(p);
            mode=Mode();
            if(mode && Tactical(mode)) {
                p=Tactical_Interface(Mode());
                tiny::Store_Byte_Field<0x10c,0>(p);
            }
            s->Active=0; s->Secondary=0; return;
        }
        mode=Mode();
        if(mode && Slot<bool(*)(void*)>(mode,31)(mode))
            tiny::Store_Byte_Field<0x48,0>(engine::graphics::Galactic_Camera<void>());
    }
    s->Active=0;
}
REIMPL_REPLACE(0x140039220,leaf::Clear_Command_Mode_Flags_PG);
void* Delete_Line_Holder_PG(void* self,std::uint32_t flags) {
    auto* s=static_cast<Line_Holder*>(self);
    // SceneClass slot 6, 140267c10: (this, ModelClass*) -> residual rax.
    if(s->Model && s->Scene) Slot<std::uintptr_t(*)(void*,void*)>(s->Scene,6)(s->Scene,s->Model);
    s->Scene=nullptr;s->Pad[0]=0;
    auto release=[](void*& reference){if(reference){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(reference));reference=nullptr;}};
    release(s->Model);release(s->Line);
    if(flags&1) game_stl::Game_Delete(self,0x20);
    return self;
}
REIMPL_REPLACE(0x140046f10,leaf::Delete_Line_Holder_PG);

void Destroy_Skeleton_Data_PG(void* self) {
    engine::animation::Destroy_Skeleton(self);
}
// Registration moved to anim/skeleton.cpp.

std::uintptr_t Load_Cube_Texture_PG(void* self,const char* name) {
    auto* s=static_cast<Cube_Texture*>(self);
    // IDirect3DCubeTexture9 slot 2 Release.
    if(s->Texture) s->Texture->Release();
    s->Texture=nullptr;
    s->Name.Size=0; (s->Name.Capacity>=16?s->Name.Pointer:s->Name.Buffer)[0]=0;
    s->Label.Size=0; (s->Label.Capacity>=16?s->Label.Pointer:s->Label.Buffer)[0]=0;
    Load_Texture_Resource_PB(self,name,0,1);
    if(engine::graphics::Is_Render_Thread()) {
        // alD3dTextureCube slot 8, 140199320: HRESULT in eax.
        return Slot<std::uintptr_t(*)(void*)>(self,8)(self);
    }
    engine::graphics::Enqueue_Before(+[](void* object) { (void)leaf::Refresh_Texture_RW(object,0,0,0); },self);
    return 0;
}
REIMPL_REPLACE(0x1401991e0,leaf::Load_Cube_Texture_PG);
std::uintptr_t Set_Effect_Texture_PG(void* self,std::int32_t index,void* texture) {
    return engine::graphics::Set_Effect_Texture(self,index,texture);
}
// Native texture assignment is registered by render/effect_techniques.cpp.
void Reset_State_Storage_PG(void* self) {
    engine::modes::Reset_Retreat(self);
}
REIMPL_REPLACE(0x1403409f0,leaf::Reset_State_Storage_PG);
void Destroy_Victory_Monitor_PG(void* self) {
    engine::modes::Destroy_Victory_State(self);
}
REIMPL_REPLACE(0x140341af0,leaf::Destroy_Victory_Monitor_PG);
std::uintptr_t Face_Object_Toward_PG(void* self,const float* destination) {
    auto* s=static_cast<Object*>(self);
    // Native frame reserves 10 bytes for the Euler result at rsp+20.
    float angles[4]; Direction_To_Euler_BV(angles,s->Position,destination);
    void* mode=Mode();
    auto type=mode?Slot<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(type==1 && s->Type->Ground==1) angles[1]=0;
    Set_Object_Position_Pair(self,angles);
    mode=Mode();
    type=mode?Slot<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(type==1 && s->Type->Ground==0) {
        void* locomotor=Query(self,1);
        // LocomotorBehaviorClass slot 95, 14042d6a0 (Fleet 14001fa90).
        if(locomotor) return Slot<std::uintptr_t(*)(void*,const float*)>(locomotor,95)(locomotor,s->Position);
    }
    return 0;
}
REIMPL_REPLACE(0x140394440,leaf::Face_Object_Toward_PG);
std::uintptr_t Set_Movement_Threshold_PG(void* self,float value) {
    auto* s=static_cast<Object*>(self);
    if(!s->Type || !s->Type->Can_Move || s->Locomotor_Tag==-1) return 0;
    auto* data=s->Locomotor;
    const float threshold=s->Type->Threshold;
    bool enabled=false;
    if(data && value>=0) {
        bool moving=leaf::GameObject_Can_Move_OT(self);
        if(moving) enabled=threshold>0 && threshold>value;
        else if(s->Type && s->Type->Can_Move && s->Locomotor_Tag!=-1) {
            void* locomotor=Query(self,1);
            // LocomotorBehaviorClass slot 38 bool (14013b7d0; overrides checked).
            if(locomotor && Slot<bool(*)(void*)>(locomotor,38)(locomotor)) enabled=threshold>0 && threshold>value;
        }
    }
    if(enabled) { data->Pending=1; return 0; }
    void* locomotor=Query(self,1);
    // LocomotorBehaviorClass slot 35 setter, base 14001fa90 (residual rax).
    if(locomotor) return Slot<std::uintptr_t(*)(void*,std::uint32_t)>(locomotor,35)(locomotor,0);
    return 0;
}
REIMPL_REPLACE(0x1403ac100,leaf::Set_Movement_Threshold_PG);
void* Find_Special_Contained_Object_PG(void* self) {
    if(!self) return nullptr;
    auto* type=*engine::config::Game_Constants_Field<Object_Type*,0x12048>();
    if(!type) return nullptr;
    auto* groups=static_cast<Pointer_Array*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(self));
    if(!groups || !groups->Data) return nullptr;
    // The ability query only needs the first direct match. The group owns
    // its members throughout this read, so no temporary vector is needed.
    for(std::int32_t i=0;i<groups->Count;++i) {
        if(auto* found=Find_Direct_Contained_Type_CF(groups->Data[i],type)) return found;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14061b610,leaf::Find_Special_Contained_Object_PG);
double Planet_Travel_Distance_PG(void* self,void* from,void* to,void* filter) {
    if(from==to) return 0;
    void* source=Query(from,3);
    // PlanetaryBehaviorClass slot 19: 1404c3090 -> 1403956c0, pointer result.
    void* source_record=Slot<void*(*)(void*)>(source,19)(source);
    void* destination=Query(to,3);
    void* target_record=Slot<void*(*)(void*)>(destination,19)(destination);
    if(!leaf::Flag_Clear_And_Value_Positive_Entry(source_record,filter)) return -1;
    if(static_cast<Distance_Policy*>(self)->Both && !leaf::Flag_Clear_And_Value_Positive_Entry(target_record,filter)) return -1;
    const auto* a=static_cast<Object*>(from); const auto* b=static_cast<Object*>(to);
    const float x=a->Position[0]-b->Position[0], y=a->Position[1]-b->Position[1], z=a->Position[2]-b->Position[2];
    const float distance=foundation::Square_Root((x*x+y*y)+z*z);
    const double result=distance;
    if(engine::modes::Planet_Connection_Contains(destination,from,to)) return result/static_cast<double>(*engine::config::Game_Constants_Field<float,0x10c>());
    if(*engine::config::Game_Constants_Field<float,0x108>()>=distance) return result;
    return -1;
}
REIMPL_REPLACE(0x140662b30,leaf::Planet_Travel_Distance_PG);
}

namespace leaf {
void* Clone_Renderable_By_Name_PG(void* self,const char* name) { return engine::graphics::Clone_Asset_Renderable(self,name); }

// Entry implemented by game/net/connection.cpp.
std::uintptr_t Clone_Additive_Mesh_Shaders_PG(void* self) {
    auto* owner=static_cast<Mesh_Behavior*>(self)->Owner;
    if(!owner->Hierarchy) return 0;
    void* model=game::Get_Hierarchy_Model(owner->Hierarchy); if(!model) return 0;
    auto count=engine::graphics::Hierarchy_Count_As<std::int32_t>(model);
    if(count<=0) return static_cast<std::uint32_t>(count);
    for(std::int32_t i=0;;++i) {
        void* object=Pair16_Value_At(model,i);
        if(object) {
            // alRenderable slot 4 type descriptor; alRenderableMesh 14014e0f0.
            auto* type=Slot<Type_Link*(*)(void*)>(object,4)(object);
            while(type && type!=engine::graphics::Mesh_Type<Type_Link>()) type=type->Parent;
            if(type) {
                auto* mesh=static_cast<Mesh*>(object);
                for(std::int32_t k=0;k<mesh->Count;++k) {
                    void* shader=mesh->Materials[k].Shader; if(!shader) continue;
                    const auto length=std::strlen(engine::graphics::Mesh_Additive_Prefix);
                    // alShaderInstance slot 6: 1401b5780, alD3dEffect 1401b1580,
                    // alD3dEffectInstance 14018ce50. All return const char*.
                    const char* name=Slot<const char*(*)(void*)>(shader,6)(shader);
                    if(foundation::Compare_Case_Insensitive_Bounded(name,engine::graphics::Mesh_Additive_Prefix,length)==0) Clone_Material_Shader_OY(object,k);
                }
            }
        }
        count=engine::graphics::Hierarchy_Count_As<std::int32_t>(model);
        if(i+1>=count) return static_cast<std::uint32_t>(count);
    }
}
REIMPL_REPLACE(0x140501710,leaf::Clone_Additive_Mesh_Shaders_PG);
void Reset_Mode_Button_Color_PG(void* self) {
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    void* mode=Mode();
    const auto id=0x26b+((mode && Tactical(mode))?1:0);
    void* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
    if(component) {
        // BaseComponentClass slots 59 state and 58 set-state; ButtonComponentClass
        // implementations 14034bee0 and 1403515f0, base 14006c530/14001fa90.
        if(Slot<std::int32_t(*)(void*)>(component,59)(component)==3)
            Slot<std::uintptr_t(*)(void*,std::int32_t)>(component,58)(component,1);
        // ColorClass is 10 bytes (1401f93e0 constructs four floats).
        float color[4];
        engine::graphics::Color_Constructor<void(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);
        // Slot 2 color pointer: Icon 140351930, Button 140351750, Bar 140351600.
        Slot<std::uintptr_t(*)(void*,const float*)>(component,2)(component,color);

    }
    auto* s=static_cast<UI_Owner*>(self);
    if(s->State==2) { s->State=1; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0; }
}
REIMPL_REPLACE(0x1402f4a80,leaf::Reset_Mode_Button_Color_PG);
}

namespace leaf {

// Entry implemented by game/net/connection.cpp.
}
