#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/render/game_scene.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/render/ref_count.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/manager.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/memory_usage.hpp"
// Original names are unknown except for RTTI class names. See REPORT.txt.
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include <Windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cmath>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// RefCountClass slots 0/1, 1401f92b0/1401f92c0: RCX only, uint32 EAX.
// The alRenderable, LuaVar, TextureClass and alSimpleScene tables share these entries.
void AddRef(void* object) { Slot<std::uint32_t (*)(void*)>(object, 0)(object); }
void Release(void* object) { Slot<std::uint32_t (*)(void*)>(object, 1)(object); }
// DrawTextClass constructor 14025b070 installs its RefCountClass at +0x40.
struct DrawText { std::uint8_t Unknown[0x40]; void* References; };
FIELD(DrawText, References, 0x40);
struct Reticle { std::uint64_t Object; DrawText* Text; std::uint8_t Unknown[0x10]; };
FIELD(Reticle, Object, 0); FIELD(Reticle, Text, 8); static_assert(sizeof(Reticle)==0x20);
struct Child { std::uint32_t Node; std::uint32_t Padding; void* Renderable; };
FIELD(Child, Node, 0); FIELD(Child, Renderable, 8); static_assert(sizeof(Child)==0x10);
struct WeightedLua { void* Variable; std::uint32_t Weight; std::uint32_t Padding; };
FIELD(WeightedLua, Variable, 0); FIELD(WeightedLua, Weight, 8); static_assert(sizeof(WeightedLua)==0x10);
// SimpleSceneClass constructor 140266940, including embedded ReferenceList<ModelClass>.
struct SimpleScene {
    void* VTable; std::uint32_t References; std::uint32_t Unknown0c; void* ReferenceLink;
    void* ListVTable; void* Head; void* Tail; void* Current; void* Previous; void* ListLink;
    std::uint32_t Count, Growth; std::int32_t Invalid; std::uint32_t Unknown54; void* Owner;
    float NearDistance, FarDistance, Red, Green, Blue; std::uint8_t Enabled; std::uint8_t Unknown75[3]; void* Scene;
};
FIELD(SimpleScene,VTable,0); FIELD(SimpleScene,References,8); FIELD(SimpleScene,ReferenceLink,0x10);
FIELD(SimpleScene,ListVTable,0x18); FIELD(SimpleScene,Head,0x20); FIELD(SimpleScene,Tail,0x28);
FIELD(SimpleScene,Current,0x30); FIELD(SimpleScene,Previous,0x38); FIELD(SimpleScene,ListLink,0x40);
FIELD(SimpleScene,Count,0x48); FIELD(SimpleScene,Growth,0x4c); FIELD(SimpleScene,Invalid,0x50);
FIELD(SimpleScene,Owner,0x58); FIELD(SimpleScene,NearDistance,0x60); FIELD(SimpleScene,FarDistance,0x64);
FIELD(SimpleScene,Red,0x68); FIELD(SimpleScene,Green,0x6c); FIELD(SimpleScene,Blue,0x70);
FIELD(SimpleScene,Enabled,0x74); FIELD(SimpleScene,Scene,0x78);
// DynamicVector<GameObject*> member of a 0x38-byte record; 1402dc750.
struct ObjectVector { void* VTable; void* Data; std::uint32_t Count, CapacityFlags; };
FIELD(ObjectVector,VTable,0); FIELD(ObjectVector,Data,8); FIELD(ObjectVector,Count,0x10); FIELD(ObjectVector,CapacityFlags,0x14);
struct VectorRecord { std::uint8_t Unknown[0x10]; ObjectVector Objects; std::uint8_t Tail[0x10]; };
FIELD(VectorRecord,Objects,0x10); static_assert(sizeof(VectorRecord)==0x38);
// UI style records: scalar fields copied in 14034b090; +40 is a retained TextureClass.
struct Style { std::uint64_t Key; std::uint32_t Scalars[12]; std::uint8_t Flags[4]; std::uint32_t Padding; void* Texture; std::uint8_t Enabled; };
FIELD(Style,Key,0); FIELD(Style,Scalars,8); FIELD(Style,Flags,0x38); FIELD(Style,Texture,0x40); FIELD(Style,Enabled,0x48);
struct ComponentType { std::uint8_t Unknown[0x3e3]; std::uint8_t Flags; };
FIELD(ComponentType,Flags,0x3e3);
struct ModelOwner { std::uint8_t Unknown[0xc8]; void* Model; };
FIELD(ModelOwner,Model,0xc8);
struct Component {
    std::uint8_t Unknown00[0x30]; float X,Y; std::uint8_t Unknown38[0x48]; ComponentType* Type; ModelOwner* Model;
    std::uint8_t Unknown90[0x10]; std::int32_t Bone; std::uint8_t Unknowna4[8]; std::uint32_t Fade;
    std::uint8_t Unknownb0[4]; std::uint32_t FadeMode; std::uint8_t Unknownb8[8]; std::uint8_t Flags;
};
FIELD(Component,X,0x30); FIELD(Component,Y,0x34); FIELD(Component,Type,0x80); FIELD(Component,Model,0x88);
FIELD(Component,Bone,0xa0); FIELD(Component,Fade,0xac); FIELD(Component,FadeMode,0xb4); FIELD(Component,Flags,0xc0);
struct ComponentRecord { void* Key; std::uint8_t Unknown08[0x130]; Component* Target; std::uint8_t Unknown140[0x48]; };
FIELD(ComponentRecord,Key,0); FIELD(ComponentRecord,Target,0x138); static_assert(sizeof(ComponentRecord)==0x188);
struct ComponentOwner { std::uint8_t Unknown[0xde0]; ComponentRecord* Records; std::int32_t Count; };
FIELD(ComponentOwner,Records,0xde0); FIELD(ComponentOwner,Count,0xde8);
struct ModeFlags { std::uint8_t Unknown; std::uint8_t Flags; };
FIELD(ModeFlags,Flags,1);
struct ObjectType { std::uint8_t Unknown00[0x3b4]; float Scale; std::uint8_t Unknown3b8[0x3d8]; ModeFlags* Mode; };
FIELD(ObjectType,Scale,0x3b4); FIELD(ObjectType,Mode,0x790);
struct Locomotor { std::uint8_t Unknown[0xd0]; std::uint8_t Flag; };
FIELD(Locomotor,Flag,0xd0);
struct Attachment { std::uint8_t Unknown[0x148]; void* Object; };
FIELD(Attachment,Object,0x148);
struct Transport { std::uint8_t Unknown[0x2b0]; void* Object; };
FIELD(Transport,Object,0x2b0);
struct Detail { std::uint8_t Unknown00[0x78]; float Position[3]; std::uint8_t Unknown84[0x6c]; Attachment* Attached; std::uint8_t Unknownf8[0xd0]; void* State; };
FIELD(Detail,Position,0x78); FIELD(Detail,Attached,0xf0); FIELD(Detail,State,0x1c8);
struct Interface { std::uint8_t Unknown[0x28]; Detail* Data; };
FIELD(Interface,Data,0x28);
struct Object {
    std::uint8_t Unknown00[0x78]; float Position[3]; float Angles[3]; std::uint8_t Unknown90[0x18]; Locomotor* LocomotorData;
    std::uint8_t Unknownb0[0x1e8]; void* Type; std::uint8_t Unknown2a0[0x9b]; std::uint8_t Interface9;
    std::uint8_t Unknown33c[0xc]; std::uint8_t Interface22;
};
FIELD(Object,Position,0x78); FIELD(Object,Angles,0x84); FIELD(Object,LocomotorData,0xa8); FIELD(Object,Type,0x298);
FIELD(Object,Interface9,0x33b); FIELD(Object,Interface22,0x348);
// GameObjectClass's IRootClass slot 2, 140395ac0: (this,int32)->interface pointer.
void* GetInterface(void* object, std::int32_t id) { return Slot<void* (*)(void*,std::int32_t)>(object,2)(object,id); }
struct RadiusType { std::uint8_t Unknown[0x21f4]; float Radius; };
FIELD(RadiusType,Radius,0x21f4);
struct ObjectList { void* VTable; Object** Data; std::int32_t Count; };
FIELD(ObjectList,Data,8); FIELD(ObjectList,Count,0x10);
struct ModeObjects { std::uint8_t Unknown[0x18]; void* Objects; };
FIELD(ModeObjects,Objects,0x18);
struct State { std::uint8_t Unknown[8]; std::int32_t Value; };
FIELD(State,Value,8);
struct Production {
    void* VTable; ObjectVector Queues[2]; void* Tasks[2]; std::uint8_t Map0[0x40]; std::uint8_t Map1[0x40];
};
FIELD(Production,VTable,0); FIELD(Production,Queues,8); FIELD(Production,Tasks,0x38); FIELD(Production,Map0,0x48); FIELD(Production,Map1,0x88);
// alD3dMesh: 140187d40 writes D3D index buffer at +70, vertex buffer at +78.
struct CpuBuffers { void* Indices; void* Vertices; };
FIELD(CpuBuffers,Indices,0); FIELD(CpuBuffers,Vertices,8);
struct Mesh {
    std::uint8_t Unknown00[0x20]; std::uint32_t Vertices,Triangles; std::uint8_t Unknown28[8]; std::uint32_t Stride;
    std::uint8_t Unknown34[0x3c]; IDirect3DIndexBuffer9* IndexBuffer; IDirect3DVertexBuffer9* VertexBuffer;
    std::uint8_t Unknown80[0x18]; void* Animation; void* Geometry; std::uint8_t Unknowna8[0x60]; CpuBuffers* Cpu;
};
FIELD(Mesh,Vertices,0x20); FIELD(Mesh,Triangles,0x24); FIELD(Mesh,Stride,0x30); FIELD(Mesh,IndexBuffer,0x70);
FIELD(Mesh,VertexBuffer,0x78); FIELD(Mesh,Animation,0x98); FIELD(Mesh,Geometry,0xa0); FIELD(Mesh,Cpu,0x108);
struct NamedReference { std::uint8_t Unknown[0x80]; void* Object; };
FIELD(NamedReference,Object,0x80);
struct DeletableObject { std::uint8_t Unknown[0x58]; std::uint8_t Delete; };
FIELD(DeletableObject,Delete,0x58);
struct ReferencePair { std::uint64_t Value; std::uint8_t Unknown08[0x10]; NamedReference* First; NamedReference* Second; std::uint32_t Unknown28; std::int32_t Index; };
FIELD(ReferencePair,Value,0); FIELD(ReferencePair,First,0x18); FIELD(ReferencePair,Second,0x20); FIELD(ReferencePair,Index,0x2c);
struct HashNode { HashNode* Next; HashNode* Previous; std::int32_t Key; std::uint32_t Padding; void* Value; };
FIELD(HashNode,Previous,8); FIELD(HashNode,Key,0x10); FIELD(HashNode,Value,0x18);
struct Bucket { HashNode* First; HashNode* Last; };
FIELD(Bucket,First,0); FIELD(Bucket,Last,8); static_assert(sizeof(Bucket)==0x10);
struct Hash { std::uint8_t Unknown00[0x10]; HashNode* Head; std::uint8_t Unknown18[8]; Bucket* Buckets; std::uint8_t Unknown28[0x10]; std::uint64_t Mask; };
FIELD(Hash,Head,0x10); FIELD(Hash,Buckets,0x20); FIELD(Hash,Mask,0x38);
struct Location { std::uint8_t Unknown[0x30]; float Position[3]; };
FIELD(Location,Position,0x30);
struct Evaluator { std::uint8_t Unknown00[0xa8]; Detail* Object; std::uint8_t Unknownb0[0x40]; Location* Hint; };
FIELD(Evaluator,Object,0xa8); FIELD(Evaluator,Hint,0xf0);
struct PlayerContext { std::uint8_t Unknown[0x50]; void* Player; };
FIELD(PlayerContext,Player,0x50);
struct Context { std::uint8_t Unknown[0x58]; PlayerContext* Player; };
FIELD(Context,Player,0x58);
// Dialog entry, 1401e03f0 constructor; 1401c1570 clones GUIGadgetClass values.
struct TextureRect { void* VTable; std::uint8_t Unknown[0x88]; };
FIELD(TextureRect,VTable,0); static_assert(sizeof(TextureRect)==0x90);
struct GadgetNode { GadgetNode* Next; GadgetNode* Previous; void* Gadget; };
FIELD(GadgetNode,Next,0); FIELD(GadgetNode,Gadget,0x10);
struct DialogEntry {
    std::uint8_t Unknown00[0xc8]; GadgetNode* Gadgets; std::uint8_t Unknownd0[0x10]; std::uint8_t Closing;
    std::uint8_t Unknowne1[0x3f]; TextureRect* First; TextureRect* Last; std::uint8_t Unknown130[8]; float Alpha;
};
FIELD(DialogEntry,Gadgets,0xc8); FIELD(DialogEntry,Closing,0xe0); FIELD(DialogEntry,First,0x120);
FIELD(DialogEntry,Last,0x128); FIELD(DialogEntry,Alpha,0x138);
#undef FIELD
} // namespace

namespace leaf {
void* Delete_Targeting_Reticles_OQ(void* self,std::uint32_t flags) {
    auto* first=static_cast<Reticle*>(self);
    const auto destroy=[](Reticle& record) { record.Object=0; if(record.Text) { Release(&record.Text->References); record.Text=nullptr; } };
    if(flags&2) {
        auto* count=static_cast<std::uint64_t*>(self)-1;
        for(auto* end=first+*count;end!=first;) destroy(*--end);
        if(flags&1) foundation::Deallocate_Sized(count,*count*0x20+8);
        return count;
    }
    destroy(*first);
    if(flags&1) game_stl::Game_Delete(first,0x20);
    return first;
}
REIMPL_REPLACE(0x140046cf0,leaf::Delete_Targeting_Reticles_OQ);
void Reserve_Renderable_Children_OQ(void* self,std::uint64_t capacity) {
    auto* vector=static_cast<game_stl::Vector<Child>*>(self);
    const auto count=vector->size();
    auto* storage=static_cast<Child*>(Allocate_Count_Records_16_IY(self,capacity));
    auto* last=vector->Last; auto* out=storage;
    for(auto* source=vector->First;source!=last;++source,++out) {
        out->Node=source->Node; out->Renderable=source->Renderable;
        if(out->Renderable) AddRef(out->Renderable);
    }
    // The emitted cleanup range is [out,out), empty on normal completion.
    Reset_Renderable_Children_MT(self,storage,count,capacity);
}
REIMPL_REPLACE(0x14012f260,leaf::Reserve_Renderable_Children_OQ);
std::uint32_t alD3dMesh_Release_Storage_OQ(void* self) { return engine::graphics::Release_Mesh_Storage(self); }
std::uintptr_t Update_Keyboard_Locale_OQ() {
    return engine::ime::Refresh_Shared_Locale();
}
void* Reserve_Lua_References_OQ(void* self,std::uint64_t capacity) {
    auto* vector=static_cast<game_stl::Vector<void*>*>(self); const auto count=vector->size();
    auto* storage=static_cast<void**>(Allocate_Count_Qwords_IY(self,capacity));
    auto* last=vector->Last; auto* out=storage;
    for(auto* source=vector->First;source!=last;++source,++out) { *out=*source; if(*out) AddRef(*out); }
    return Reset_RefCount_Vector_MT(self,storage,count,capacity);
}
REIMPL_REPLACE(0x14024c540,leaf::Reserve_Lua_References_OQ);
void* SimpleSceneClass_Construct_OQ(void* self) {
    return engine::graphics::Construct_Simple_Game_Scene(self);
}
REIMPL_REPLACE(0x140266940,leaf::SimpleSceneClass_Construct_OQ);
void* Delete_Object_Vector_Records_OQ(void* self,std::uint32_t flags) {
 auto destroy=[](VectorRecord& record){
  engine::modes::Install_Vector_Table(&record.Objects,engine::modes::Vector_Kind::Object_Pointers);
  foundation::Free_Dynamic_Vector_Storage(reinterpret_cast<foundation::AnyDynamicVector*>(&record.Objects),nullptr);
 };
 auto* first=static_cast<VectorRecord*>(self);
 if(flags&2){
  auto* cookie=static_cast<std::uint64_t*>(self)-1;
  for(auto* end=first+*cookie;end!=first;)destroy(*--end);
  if(flags&1)foundation::Deallocate_Sized(cookie,*cookie*0x38+8);
  return cookie;
 }
 destroy(*first);
 if(flags&1)foundation::Deallocate_Sized(first,0x38);
 return first;
}
namespace {
void* Delete_Ability_Group_Vector(void* self,std::uint32_t flags){
 Destroy_Ability_Group_Vector_OQ(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;
}
using Ability_Vector_Delete=void*(*)(void*,std::uint32_t);
const Ability_Vector_Delete ability_group_table[]={Delete_Ability_Group_Vector};
}
void Install_Ability_Group_Vector_Table_OQ(void* self) noexcept{*static_cast<const Ability_Vector_Delete**>(self)=ability_group_table;}
void Destroy_Ability_Group_Vector_OQ(void* self){
 Install_Ability_Group_Vector_Table_OQ(self);
 foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(self),[](void* p){Delete_Object_Vector_Records_OQ(p,3);});
}
REIMPL_REPLACE(0x1402da7f0,leaf::Destroy_Ability_Group_Vector_OQ);
REIMPL_REPLACE(0x1402dcb30,Delete_Ability_Group_Vector);
REIMPL_REPLACE(0x1402dc750,leaf::Delete_Object_Vector_Records_OQ);
void* Copy_Component_Style_OQ(void* self,void* source) {
    auto* out=static_cast<Style*>(self);auto* in=static_cast<Style*>(source);
    if(out->Texture!=in->Texture){
        auto* incoming=static_cast<RefCountClass*>(in->Texture);
        if(incoming)incoming->AddRef();
        try{if(out->Texture)engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(out->Texture));}
        catch(...){if(incoming)incoming->Release();throw;}
        out->Texture=incoming;
    }
    out->Key=in->Key;for(unsigned i=0;i<12;++i)out->Scalars[i]=in->Scalars[i];for(unsigned i=0;i<4;++i)out->Flags[i]=in->Flags[i];out->Enabled=in->Enabled;return self;
}
REIMPL_REPLACE(0x14034b090,leaf::Copy_Component_Style_OQ);
std::uintptr_t Set_Component_Position_OQ(void* self,const float* position,void* reference,std::uint8_t project) {
    auto* component=static_cast<Component*>(self); auto* other=static_cast<Component*>(reference);
    component->X=position[0]; component->Y=position[1]; component->Flags&=0xfe;
    if(!component->Type || !(component->Type->Flags&1)) return 0;
    if(!other) return 1;
    if(!other->Type) return 0;
    if(!(other->Type->Flags&2) || !project) return reinterpret_cast<std::uintptr_t>(other->Type);
    void* hierarchy=game::Get_Hierarchy_Model(other->Model->Model);
    float matrix[12]; alHModel_Copy_Matrix_NF(hierarchy,other->Bone,matrix);
    auto* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>(); float point[3]={matrix[3],matrix[7],matrix[11]};
    // CameraClass : RefCountClass, slots 0/1, same implementations as above.
    if(camera) AddRef(camera);
    Project_World_Point_BW(camera,point,&component->X,&component->Y,nullptr);
    component->X=static_cast<float>(Read_First_Of_Zeroed_Pair())*component->X;
    const auto height=Read_Second_Of_Zeroed_Pair(); component->Flags|=1;
    component->Y=static_cast<float>(height)*component->Y;
    if(camera) return Slot<std::uint32_t (*)(void*)>(camera,1)(camera);
    return static_cast<std::uint32_t>(height);
}
REIMPL_REPLACE(0x140352650,leaf::Set_Component_Position_OQ);
float Object_Type_Mode_Scale_OQ(void* self,void* object) {
    auto* type=static_cast<ObjectType*>(self); auto* unit=static_cast<Object*>(object);
    auto* mode=game::Active_Game_Mode(); float scale=1.0f, factor=1.0f;
    if(!(type->Mode->Flags&1)) {
        const auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(mode) mode=game::Active_Game_Mode();
        if(kind==2) scale=*engine::config::Game_Constants_Field<float,0x15c0>(); else if(kind==1) scale=*engine::config::Game_Constants_Field<float,0x15c4>(); else if(kind==0) scale=*engine::config::Game_Constants_Field<float,0x15bc>();
        scale*=*(&engine::gameobject::Definition_Scale());
    }
    if(unit) {
        const auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(kind==2) collision::Object_Behavior_Factor(reinterpret_cast<GameObjectClass*>(unit),6);
        if(unit->LocomotorData && !unit->LocomotorData->Flag) factor=*engine::config::Game_Constants_Field<float,0x1530>();
    }
    return (scale*type->Scale)*factor;
}
REIMPL_REPLACE(0x1403728f0,leaf::Object_Type_Mode_Scale_OQ);
std::uintptr_t Set_Matching_Component_Fade_OQ(void* self,void* key,std::uint8_t enabled,float duration) {
    auto* owner=static_cast<ComponentOwner*>(self);
    std::uintptr_t result=0;
    for(std::int32_t i=0;i<owner->Count;++i) {
        result=reinterpret_cast<std::uintptr_t>(owner->Records);
        auto& record=owner->Records[i]; if(record.Key!=key) continue; auto* target=record.Target; result=reinterpret_cast<std::uintptr_t>(target);
        if(enabled==1) {
            // BaseComponentClass slot 36: Shell/Icon/Button/Text/TextButton/Bar
            // 14034bc30/14034bb80/14034bac0/14034bd20/14034bc60/14034ba50.
            // All read byte R8, float XMM3, int32 stack argument; TextButton also reads DL.
            using Fade=std::uintptr_t (*)(void*,std::uint8_t,std::uint8_t,float,std::int32_t);
            if(duration>0.0f) result=Slot<Fade>(target,36)(target,1,0,duration,3);
            else result=Slot<Fade>(target,36)(target,1,1,0.5f,3);
        } else { target->Flags&=0xef; target->FadeMode=0; target->Fade=0; }
    }
    return result;
}
REIMPL_REPLACE(0x1403d01d0,leaf::Set_Matching_Component_Fade_OQ);
bool Point_Outside_Object_Radii_OQ(void*,std::int32_t player,const float* point) {
    if(GameModeClass_Grid_Point_OJ(game::Active_Game_Mode(),player,point,1)) return false;
    float origin[3]={0.0f,0.0f,0.0f};
    auto* mode=static_cast<ModeObjects*>(static_cast<void*>(game::Active_Game_Mode()));
    auto* list=static_cast<ObjectList*>(Filter_Objects_KX(mode->Objects,0x39,-1,-1,origin,0.0f,0x7fffffff,-1));
    if(list) for(std::int32_t i=0;i<list->Count;++i) {
        auto* object=list->Data[i]; if(!object) continue;
        const float radius=static_cast<RadiusType*>(object->Type)->Radius; if(!(radius>0.0f)) continue;
        auto* behavior=static_cast<Interface*>(GetInterface(object,0x39));
        if(!behavior || !behavior->Data || !behavior->Data->State || static_cast<State*>(behavior->Data->State)->Value!=1) continue;
        const float x=point[0]-object->Position[0], y=point[1]-object->Position[1], z=point[2]-object->Position[2];
        const float distance=foundation::Square_Root((x*x+y*y)+z*z);
        if(radius>distance) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140528a70,leaf::Point_Outside_Object_Radii_OQ);
bool Objects_Heading_Differs_OQ(void* self,void* target) {
    auto* object=static_cast<Object*>(self); auto* other=static_cast<Object*>(target);
    if(!object || !other) return false;
    if(other->Interface22!=0xff && object->Interface9!=0xff) {
        auto* behavior=static_cast<Interface*>(GetInterface(object,9));
        if(behavior) {
            void* replacement=other;
            if(other->Interface22!=0xff && behavior->Data->Attached) {
                auto* transport=static_cast<Transport*>(behavior->Data->Attached->Object);
                replacement=transport;
                if(!transport || transport->Object!=other) {
                    replacement=Nearest_Contained_Object_CF(GetInterface(other,0x16),behavior->Data->Position);
                    if(!replacement) replacement=other;
                }
            }
            other=static_cast<Object*>(replacement);
        }
    }
    // Direction_To_Euler writes a 12-byte triple into the original 16-byte local.
    float angles[4]; Direction_To_Euler_BV(angles,object->Position,other->Position);
    const float threshold=Scaled_Field_38C_By_Mode(object->Type)/2.0f;
    return Heading_Difference_Within(angles,object->Angles,threshold)!=1;
}
REIMPL_REPLACE(0x140568120,leaf::Objects_Heading_Differs_OQ);
void Clear_Surface_Reference_Pair_OQ(void* self) {
    auto* pair=static_cast<ReferencePair*>(self); void* root=nullptr;
    if(auto* mode=game::Active_Game_Mode()) {
        // GameModeClass slot 32: Land/Space 1403b81a0, Galactic 1404b2070 -> SceneClass*.
        void* scene=Slot<void* (*)(void*)>(mode,32)(mode);
        if(scene) {
            // SceneClass slot 15: SimpleScene 1401cec50, RtsScene 1402734b0 -> alScene*.
            void* alScene=Slot<void* (*)(void*)>(scene,15)(scene);
            root=engine::graphics::Scene_Root<void*>(alScene);
        }
    }
    auto clear=[root](NamedReference*& field) {
        auto* record=field; if(!record) return;
        if(root && record->Object) { static_cast<DeletableObject*>(record->Object)->Delete=1; record=field; }
        if(record) { Destroy_Named_Reference_NL(record); game_stl::Game_Delete(record,0x88); }
        field=nullptr;
    };
    clear(pair->First); clear(pair->Second); pair->Value=0; pair->Index=-1;
}
REIMPL_REPLACE(0x1405ee110,leaf::Clear_Surface_Reference_Pair_OQ);
bool Find_Lua_Hash_Reference_OQ(void* self,std::uint32_t key,void** result) {
    auto* table=static_cast<Hash*>(self);
    const auto seed=(key^0xdeadbeefu)&0x7fffffffu;
    const auto mixed=static_cast<std::int32_t>((seed%0x1f31du)*0x41a7u-(seed/0x1f31du)*0xb14u);
    const auto hash=mixed<0 ? static_cast<std::uint32_t>(mixed)+0x7fffffffu : static_cast<std::uint32_t>(mixed);
    auto& bucket=table->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&table->Mask];
    auto* node=bucket.Last; if(node==table->Head) return false;
    const auto signedKey=static_cast<std::int32_t>(key);
    if(node->Key>signedKey) { do { if(node==bucket.First) return false; node=node->Previous; } while(signedKey<node->Key); }
    if(node->Key<signedKey) return false;
    if(!node) node=table->Head; if(node==table->Head) return false;
    // LuaVar : RefCountClass, slots 0/1; caller 140652040 tests Lua type descriptors.
    if(*result!=node->Value) { if(*result) Release(*result); *result=node->Value; if(*result) AddRef(*result); }
    return true;
}
REIMPL_REPLACE(0x1405f40e0,leaf::Find_Lua_Hash_Reference_OQ);
void Reserve_Weighted_Lua_OQ(void* self,std::uint64_t capacity) {
    auto* vector=static_cast<game_stl::Vector<WeightedLua>*>(self); const auto count=vector->size();
    auto* storage=static_cast<WeightedLua*>(Allocate_Count_Records_16_IY(self,capacity));
    auto* last=vector->Last; auto* out=storage;
    for(auto* source=vector->First;source!=last;++source,++out) { out->Variable=source->Variable; if(out->Variable) AddRef(out->Variable); out->Weight=source->Weight; }
    Reset_Weighted_Lua_Vector_MT(self,storage,count,capacity);
}
REIMPL_REPLACE(0x1406a4370,leaf::Reserve_Weighted_Lua_OQ);
bool LandLocationPerceptualEvaluatorClass_Visible_OQ(void* self,void* context,double* result,std::uint8_t matches) {
    auto* evaluator=static_cast<Evaluator*>(self);
    auto* land=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1); if(!land) return false;
    if(evaluator->Object) {
        // GameModeClass slot 48, LandModeClass 1403b7f50, (this,position)->hint.
        void* hint=Slot<void* (*)(void*,const float*)>(land,48)(land,evaluator->Object->Position);
        if(hint && hint!=evaluator->Hint) {
            // LandLocationPerceptualEvaluatorClass slot 13, 1406d65d0: (this,hint).
            Slot<void (*)(void*,void*)>(self,13)(self,hint);
        }
        if(!evaluator->Hint) { *result=0.0; return true; }
    }
    if(!evaluator->Hint) return false;
    auto* player=static_cast<Context*>(context)->Player->Player;
    *result=In_Land_Object_Radius_NT(land,evaluator->Hint->Position,player,matches) ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x1406d5760,leaf::LandLocationPerceptualEvaluatorClass_Visible_OQ);
std::uintptr_t Update_Dialog_Fade_OQ(void* self) {
    auto* entry=static_cast<DialogEntry*>(self);
    const float previous=entry->Alpha;
    const float sum=previous+(entry->Closing ? -0.26666668f : 0.26666668f);
    const float alpha=!(sum>=0.0f) ? 0.0f : (sum<1.0f ? sum : 1.0f);
    entry->Alpha=alpha;
    // ucomiss/je considers an unordered previous value unchanged.
    if(alpha==previous || std::isnan(previous)) return 0;
    const auto count=[entry]() { return static_cast<std::uint64_t>((static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(entry->Last)-reinterpret_cast<std::uintptr_t>(entry->First)))/0x90); };
    if(count()!=0) {
        std::uint32_t i=0;
        do {
            // TextureRectClass slot 8, 1401d14a0: (this,float), residual RAX.
            Slot<std::uintptr_t (*)(void*,float)>(&entry->First[i],8)(&entry->First[i],entry->Alpha);
            ++i;
        } while(static_cast<std::uint64_t>(i)<count());
    }
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(entry->Gadgets);
    for(auto* node=entry->Gadgets->Next;node!=entry->Gadgets;node=node->Next) {
        // GUIGadgetClass slot 4. Checked every concrete GUI gadget table:
        // 1401d14b0,1401d7a10,1401f9120,1401e73d0,1401e9800,1401eb7e0,
        // 1401ed620,1401ee360,1401f00b0,1401f1040,1401f1f70,1401f2e60.
        // All consume only this/float and forward residual or heterogeneous RAX.
        result=Slot<std::uintptr_t (*)(void*,float)>(node->Gadget,4)(node->Gadget,entry->Alpha);
    }
    return result;
}
REIMPL_REPLACE(0x1401e3b00,leaf::Update_Dialog_Fade_OQ);
std::uint8_t Save_Collision_Record_OQ(void* self,void* output) {
    if(!self || !output) return 0;
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
    success&=static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    // CollisionClass slot 9: base 14017d070, MovingVsMoving 14001fc30,
    // MovingVsStopped 14018ced0, StoppedVsStopped 14018cec0, Terrain 14018ceb0.
    // All no-argument uint32 getters. 14050a570 saves the collision manager's list.
    std::uint32_t kind=Slot<std::uint32_t (*)(void*)>(self,9)(self);
    success&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    success&=static_cast<std::uint8_t>(writer->Write(&kind,4,nullptr));
    success&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    success&=static_cast<std::uint8_t>(writer->End_Chunk());
    success&=static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    // CollisionClass slot 13: base 1405c7d90, subclasses 140681210,
    // 140684be0,1406874c0 all (this,ChunkWriter*) -> byte AL.
    success&=Slot<std::uint8_t (*)(void*,void*)>(self,13)(self,output);
    success&=static_cast<std::uint8_t>(writer->End_Chunk());
    success&=static_cast<std::uint8_t>(writer->End_Chunk());
    return success;
}
REIMPL_REPLACE(0x1405c7ff0,leaf::Save_Collision_Record_OQ);
} // namespace leaf
