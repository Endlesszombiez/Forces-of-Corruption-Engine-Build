#include "game/foundation/byte_calculation.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/texture_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/config/perception.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/render/simple_scene.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/light_context.hpp"
#include "game/render/terrain_material.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_nh/leaf_api_nh.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
// DynamicVectorClass layout, established by the constructors and clear routines.
struct Dynamic_OJ { void* Vtable; void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_OJ, Vtable)==0);
static_assert(offsetof(Dynamic_OJ, Data)==8);
static_assert(offsetof(Dynamic_OJ, Count)==0x10);
static_assert(offsetof(Dynamic_OJ, Capacity)==0x14);
static_assert(sizeof(Dynamic_OJ)==0x18);
// Original class name unknown: resource-load context, 0x140149b40.
struct Load_Context_OJ { game_stl::String Name; void* Renderable; void* Animation; Dynamic_OJ Renderables; Dynamic_OJ Animations; Dynamic_OJ Emitters; };
static_assert(offsetof(Load_Context_OJ, Name)==0);
static_assert(offsetof(Load_Context_OJ, Renderable)==0x20);
static_assert(offsetof(Load_Context_OJ, Animation)==0x28);
static_assert(offsetof(Load_Context_OJ, Renderables)==0x30);
static_assert(offsetof(Load_Context_OJ, Animations)==0x48);
static_assert(offsetof(Load_Context_OJ, Emitters)==0x60);
// Registry reference pairs: the destructor calls the two members in reverse order.
struct Registry_Record50_OJ { std::uint8_t First[0x28]; std::uint8_t Second[0x28]; };
struct Registry_Record58_OJ { std::uint8_t First[0x10]; std::uint8_t Second[0x10]; std::uint8_t Third[0x10]; std::uint8_t Speech[0x28]; };
static_assert(sizeof(Registry_Record50_OJ)==0x50);
static_assert(offsetof(Registry_Record50_OJ, First)==0);
static_assert(offsetof(Registry_Record50_OJ, Second)==0x28);
static_assert(sizeof(Registry_Record58_OJ)==0x58);
static_assert(offsetof(Registry_Record58_OJ, First)==0);
static_assert(offsetof(Registry_Record58_OJ, Second)==0x10);
static_assert(offsetof(Registry_Record58_OJ, Third)==0x20);
static_assert(offsetof(Registry_Record58_OJ, Speech)==0x30);
template<class T> struct Array_Block_OJ { std::uint64_t Count; T Elements[1]; };
// RTTI RetreatCoordinatorClass, constructor 0x14033f930.
struct Retreat_OJ { void* Vtable; void* Ref_Vtable; std::int32_t Ref_Count; std::uint8_t Pad14[4]; std::int64_t Id; void* Owner; std::int32_t State; std::uint8_t Pad2c[4]; Dynamic_OJ Objects; Dynamic_OJ Pending; std::int32_t Count; std::uint8_t Pad64[4]; void* Target; void* Context; std::int32_t Flags; std::uint16_t State7c; std::uint8_t State7e; std::uint8_t Pad7f; void* Callback; };
static_assert(offsetof(Retreat_OJ, Vtable)==0x0);
static_assert(offsetof(Retreat_OJ, Ref_Vtable)==0x8);
static_assert(offsetof(Retreat_OJ, Ref_Count)==0x10);
static_assert(offsetof(Retreat_OJ, Id)==0x18);
static_assert(offsetof(Retreat_OJ, Owner)==0x20);
static_assert(offsetof(Retreat_OJ, State)==0x28);
static_assert(offsetof(Retreat_OJ, Objects)==0x30);
static_assert(offsetof(Retreat_OJ, Pending)==0x48);
static_assert(offsetof(Retreat_OJ, Count)==0x60);
static_assert(offsetof(Retreat_OJ, Target)==0x68);
static_assert(offsetof(Retreat_OJ, Context)==0x70);
static_assert(offsetof(Retreat_OJ, Flags)==0x78);
static_assert(offsetof(Retreat_OJ, State7c)==0x7c);
static_assert(offsetof(Retreat_OJ, State7e)==0x7e);
static_assert(offsetof(Retreat_OJ, Callback)==0x80);
// GameModeClass slot 68 returns this per-player state (Land/Space implementations).
struct Bitwise_And_OJ { void* Vtable; };
static_assert(offsetof(Bitwise_And_OJ,Vtable)==0);
struct Bool_Node_OJ { Bool_Node_OJ* Next; Bool_Node_OJ* Prev; std::uint8_t Value; };
struct Player_State_OJ { std::uint8_t Pad[0x180]; Bool_Node_OJ* Head; std::uint64_t Size; std::uint8_t Minimum; std::uint8_t Maximum; std::uint8_t Use_Minimum; std::uint8_t Use_Maximum; };
static_assert(offsetof(Bool_Node_OJ, Next)==0);
static_assert(offsetof(Bool_Node_OJ, Value)==0x10);
static_assert(offsetof(Player_State_OJ, Head)==0x180);
static_assert(offsetof(Player_State_OJ, Minimum)==0x190);
static_assert(offsetof(Player_State_OJ, Maximum)==0x191);
static_assert(offsetof(Player_State_OJ, Use_Minimum)==0x192);
static_assert(offsetof(Player_State_OJ, Use_Maximum)==0x193);
// Transport/fleet vectors have vptr, data, count; 0x1406c0020 reads only these.
struct Object_Vector_OJ { void* Vtable; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_Vector_OJ, Data)==8);
static_assert(offsetof(Object_Vector_OJ, Count)==0x10);
}
namespace leaf {
void* Construct_Model_Vector_OJ(void* self, std::uint8_t heap, std::int32_t count) {
    auto* v=static_cast<Dynamic_OJ*>(self);
    engine::graphics::Install_Texture_Reference_Table(v); v->Data=nullptr; v->Count=0; v->Capacity=static_cast<std::uint32_t>(heap)<<31;
    if(count!=0) {
        const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        void* data=nullptr;
        if(v->Capacity&0x80000000) data=HeapAlloc(GetProcessHeap(),0,n*8);
        else {
            const auto bytes=n>(std::numeric_limits<std::uint64_t>::max()-8)/8?std::numeric_limits<std::uint64_t>::max():n*8+8;
            auto* block=static_cast<Array_Block_OJ<void*>*>(game_stl::Game_New(bytes));
            if(block) { block->Count=n; data=block->Elements; std::memset(data,0,static_cast<std::size_t>(n*8)); }
        }
        v->Data=data; v->Capacity=(v->Capacity&0x80000000)|(static_cast<std::uint32_t>(count)&0x7fffffff); v->Count=0;
    }
    return self;
}
REIMPL_REPLACE(0x1402d97a0, leaf::Construct_Model_Vector_OJ);
void Clear_Registry_Record50_Vector_OJ(void* self) {
    auto* v=static_cast<Dynamic_OJ*>(self); auto* data=static_cast<Registry_Record50_OJ*>(v->Data);
    if(!data) return;
    if(v->Capacity&0x80000000) HeapFree(GetProcessHeap(),0,data);
    else {
        // The array allocation's cookie precedes its first element.
        auto* block=reinterpret_cast<Array_Block_OJ<Registry_Record50_OJ>*>(reinterpret_cast<std::uintptr_t>(data)-offsetof(Array_Block_OJ<Registry_Record50_OJ>,Elements));
        for(auto n=block->Count;n!=0;) { auto& r=data[--n]; audio::Destroy_Music_Reference(&r.Second); foundation::Destroy_Named_Reference(&r.First,foundation::Named_Reference_Kind::Faction); }
        game_stl::Game_Delete(block,block->Count*0x50+8);
    }
    v->Capacity&=0x80000000; v->Data=nullptr; v->Count=0;
}
REIMPL_REPLACE(0x14033dfc0, leaf::Clear_Registry_Record50_Vector_OJ);
void Clear_Registry_Record58_Vector_OJ(void* self) {
    auto* v=static_cast<Dynamic_OJ*>(self); auto* data=static_cast<Registry_Record58_OJ*>(v->Data);
    if(!data) return;
    if(v->Capacity&0x80000000) HeapFree(GetProcessHeap(),0,data);
    else {
        auto* block=reinterpret_cast<Array_Block_OJ<Registry_Record58_OJ>*>(reinterpret_cast<std::uintptr_t>(data)-offsetof(Array_Block_OJ<Registry_Record58_OJ>,Elements));
        for(auto n=block->Count;n!=0;) { auto& r=data[--n]; Unregister_From_Registry_C_And_Clear_String(&r.Speech); Release_Owned_Pointer_Base(reinterpret_cast<void**>(&r.Third)); Release_Owned_Pointer_Base(reinterpret_cast<void**>(&r.Second)); Release_Owned_Pointer_Base(reinterpret_cast<void**>(&r.First)); }
        game_stl::Game_Delete(block,block->Count*0x58+8);
    }
    v->Capacity&=0x80000000; v->Data=nullptr; v->Count=0;
}
REIMPL_REPLACE(0x14033e140, leaf::Clear_Registry_Record58_Vector_OJ);
void* RetreatCoordinatorClass_Construct_OJ(void* self) {
    return engine::modes::Construct_Retreat(self,engine::modes::Retreat_Kind::Base);
}
REIMPL_REPLACE(0x14033f930, leaf::RetreatCoordinatorClass_Construct_OJ);
std::uint32_t GameModeClass_Player_Boolean_OJ(void* self, std::int32_t player) {
    // GameModeClass slot 68: Land 0x1403b7d40, Space 0x1404d7610, Galactic null stub.
    using Lookup=Player_State_OJ*(*)(void*,std::int32_t);
    auto* state=(*reinterpret_cast<Lookup* const*>(self))[68](self,player);
    if(!state) return 0;
    return engine::calculation::And_Values(&state->Head);
}
REIMPL_REPLACE(0x14035f6d0, leaf::GameModeClass_Player_Boolean_OJ);
void* Resolve_Fleet_Transport_Object_OJ(void* self) {
    if(!self) return nullptr;
    auto* object=static_cast<IRootClass*>(self);
    void* fleet=object->Get_Interface(4);
    if(fleet && static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,object))!=0) {
        // Public entry's second parameter uses the owning group's private layout.
        object=static_cast<IRootClass*>(leaf_h::Holder_Pointer_At_Or_Null(fleet,reinterpret_cast<leaf_h::PointerHolderOwner*>(object),0));
        if(!object) return self;
    }
    if(object->Get_Interface(5)) {
        auto* list=gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object));
        if(list->ActiveCount!=0) return list->Vector[0];
    }
    return object;
}
REIMPL_REPLACE(0x1406c0020, leaf::Resolve_Fleet_Transport_Object_OJ);
}

namespace {
// alTerrain::Mtl: strings and RefCountClass handles initialized at 1401345f0.
struct Terrain_Material_OJ { RefCountClass* Texture; game_stl::String Texture_Name; std::uint8_t Pad28[0x60]; RefCountClass* Detail; game_stl::String Detail_Name; };
static_assert(offsetof(Terrain_Material_OJ, Texture)==0);
static_assert(offsetof(Terrain_Material_OJ, Texture_Name)==8);
static_assert(offsetof(Terrain_Material_OJ, Detail)==0x88);
static_assert(offsetof(Terrain_Material_OJ, Detail_Name)==0x90);
// Texture layer records built by 14014e540 (both handles derive RefCountClass).
struct Texture_Layer_OJ { RefCountClass* Texture; std::uint32_t Kind; std::uint32_t Pad; RefCountClass* Secondary; };
static_assert(sizeof(Texture_Layer_OJ)==0x18);
static_assert(offsetof(Texture_Layer_OJ, Texture)==0);
static_assert(offsetof(Texture_Layer_OJ, Secondary)==0x10);
// Lua map pending entries: LuaVar keys and values (14024b290/140249f10).
struct Lua_Pair_OJ { RefCountClass* Key; RefCountClass* Value; };
static_assert(sizeof(Lua_Pair_OJ)==0x10);
static_assert(offsetof(Lua_Pair_OJ, Key)==0);
static_assert(offsetof(Lua_Pair_OJ, Value)==8);
struct Matrix_OJ { float Rows[3][4]; };
static_assert(sizeof(Matrix_OJ)==0x30);
// alSimpleScene RTTI, 1401b2660 writes these fields after alScene construction.
struct Simple_Scene_OJ { void* Vtable; std::uint8_t Pad8[8]; void* Scene_Vtable; std::uint8_t Pad18[8]; void* Member_Vtable; std::uint8_t Pad28[0x1f8]; void* List_Vtable; void* Head; void* Next; void* Prev; void* Link; void* Sentinel_Data; std::int32_t Count; std::int32_t Enabled; std::int32_t Invalid_Id; std::uint8_t Pad25c[4]; void* Owner; std::uint16_t Flags; std::uint8_t Active; std::uint8_t Pad26b[5]; void* Scene_Data; void* Render_Data; RefCountClass* Light; };
static_assert(offsetof(Simple_Scene_OJ,Vtable)==0x0);
static_assert(offsetof(Simple_Scene_OJ,Scene_Vtable)==0x10);
static_assert(offsetof(Simple_Scene_OJ,Member_Vtable)==0x20);
static_assert(offsetof(Simple_Scene_OJ,List_Vtable)==0x220);
static_assert(offsetof(Simple_Scene_OJ,Head)==0x228);
static_assert(offsetof(Simple_Scene_OJ,Next)==0x230);
static_assert(offsetof(Simple_Scene_OJ,Prev)==0x238);
static_assert(offsetof(Simple_Scene_OJ,Link)==0x240);
static_assert(offsetof(Simple_Scene_OJ,Sentinel_Data)==0x248);
static_assert(offsetof(Simple_Scene_OJ,Count)==0x250);
static_assert(offsetof(Simple_Scene_OJ,Enabled)==0x254);
static_assert(offsetof(Simple_Scene_OJ,Invalid_Id)==0x258);
static_assert(offsetof(Simple_Scene_OJ,Owner)==0x260);
static_assert(offsetof(Simple_Scene_OJ,Flags)==0x268);
static_assert(offsetof(Simple_Scene_OJ,Active)==0x26a);
static_assert(offsetof(Simple_Scene_OJ,Scene_Data)==0x270);
static_assert(offsetof(Simple_Scene_OJ,Render_Data)==0x278);
static_assert(offsetof(Simple_Scene_OJ,Light)==0x280);
// GameObjectClass subset for the cascading interface query.
// 0x14039b230/0x14039b272: the child vector keeps its data at +0x10 and its count at +0x18.
struct Child_Vector_OJ { std::uint8_t Pad[0x10]; void** Data; std::int32_t Count; };
static_assert(offsetof(Child_Vector_OJ,Data)==0x10 && offsetof(Child_Vector_OJ,Count)==0x18);
struct Object_Query_OJ { std::uint8_t Pad[0x110]; Child_Vector_OJ* Children; std::uint8_t Pad118[0x230]; std::uint8_t Child_Interface; std::uint8_t Pad349[0x27]; std::uint8_t Direct_Interface; };
static_assert(offsetof(Object_Query_OJ,Children)==0x110);
static_assert(offsetof(Object_Query_OJ,Child_Interface)==0x348);
static_assert(offsetof(Object_Query_OJ,Direct_Interface)==0x370);
struct Range_Ability_OJ { std::uint8_t Pad[0x178]; float Minimum; float Maximum; };
static_assert(offsetof(Range_Ability_OJ,Minimum)==0x178);
static_assert(offsetof(Range_Ability_OJ,Maximum)==0x17c);
}
namespace leaf {
std::uintptr_t Destroy_Terrain_Material_OJ(void* self) {
 return engine::graphics::Destroy_Terrain_Material(self);
}
REIMPL_REPLACE(0x140138500, leaf::Destroy_Terrain_Material_OJ);
void Tidy_Texture_Layers_OJ(void* self) {
    auto* v=static_cast<game_stl::Vector<Texture_Layer_OJ>*>(self);
    if(!v->First) return;
    auto* end=v->Last;
    for(auto* p=v->First;p!=end;++p) { if(p->Secondary) p->Secondary->Release(); if(p->Texture) p->Texture->Release(); }
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x14014eb30, leaf::Tidy_Texture_Layers_OJ);
void* alSimpleScene_Construct_OJ(void* self){return engine::graphics::Construct_Simple_Scene_With_Frame(self,alSimpleScene_Render_ACP);}
REIMPL_REPLACE(0x1401b2660, leaf::alSimpleScene_Construct_OJ);
void Tidy_Lua_Pairs_OJ(void* self) {
    auto* v=static_cast<game_stl::Vector<Lua_Pair_OJ>*>(self);
    if(!v->First) return;
    auto* end=v->Last;
    for(auto* p=v->First;p!=end;++p) { if(p->Value) p->Value->Release(); if(p->Key) p->Key->Release(); }
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x140249e00, leaf::Tidy_Lua_Pairs_OJ);
std::uintptr_t alRenderable_Scale_Matrix_OJ(void* self, float scale) {
    // alRenderable slots 12/11: 14013f890 and 14013f7c0; alHModel setter 14012c6a0.
    using Get=const Matrix_OJ*(*)(void*); using Set=std::uintptr_t(*)(void*,const Matrix_OJ*);
    const auto* source=(*reinterpret_cast<Get* const*>(self))[12](self);
    Matrix_OJ matrix=*source;
    for(auto& row:matrix.Rows) for(int i=0;i<3;++i) row[i]=row[i]*scale;
    // Setter leaves residual RAX on some paths; indirect brief rule 5.
    return (*reinterpret_cast<Set* const*>(self))[11](self,&matrix);
}
REIMPL_REPLACE(0x14027ba30, leaf::alRenderable_Scale_Matrix_OJ);
bool GameObjectClass_Cascade_Query_OJ(void* self, void* argument) {
    if(!argument) return false;
    auto* object=static_cast<Object_Query_OJ*>(self);
    if(object->Direct_Interface!=0xff) {
        void* iface=static_cast<IRootClass*>(self)->Get_Interface(0x3e);
        return iface && Float_Map_Entry_Is_Positive_GL(iface,argument);
    }
    if(object->Child_Interface==0xff || !object->Children) return false;
    for(std::int32_t i=0;i<object->Children->Count;++i) {
        void* child=object->Children->Data[i];
        if(child && static_cast<Object_Query_OJ*>(child)->Direct_Interface!=0xff) {
            void* iface=static_cast<IRootClass*>(child)->Get_Interface(0x3e);
            if(iface && Float_Map_Entry_Is_Positive_GL(iface,argument)) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14039b1c0, leaf::GameObjectClass_Cascade_Query_OJ);
bool CableAttackAbilityClass_Range_Clear_OJ(void* self, void* first, void* second) {
    auto* ability=static_cast<Range_Ability_OJ*>(self); auto* a=static_cast<GameObjectClass*>(first); auto* b=static_cast<GameObjectClass*>(second);
    const float y=a->PositionY-b->PositionY; const float x=a->PositionX-b->PositionX; const float z=a->PositionZ-b->PositionZ;
    const float distance=(x*x+y*y)+z*z;
    if(ability->Minimum*ability->Minimum>distance || distance>ability->Maximum*ability->Maximum) return false;
    void* locomotor=a->Get_Interface(1); if(!locomotor) return false;
    // LocomotorBehaviorClass slot 78: false stub 14013b7d0, Flying 14063bfc0 (self, object, float).
    using Clear=bool(*)(void*,void*,float);
    return (*reinterpret_cast<Clear* const*>(locomotor))[78](locomotor,second,ability->Maximum);
}
REIMPL_REPLACE(0x1406f2940, leaf::CableAttackAbilityClass_Range_Clear_OJ);
}

namespace {
// alParticlesConstants owns a ReferenceListClass<alParticles> at +0x1360.
struct Particle_Constants_OJ { std::uint8_t Pad[0x1360]; std::uint8_t Particles[0x30]; std::int32_t Particle_Count; };
static_assert(offsetof(Particle_Constants_OJ,Particles)==0x1360);
static_assert(offsetof(Particle_Constants_OJ,Particle_Count)==0x1390);
struct Particle_Member_OJ { std::uint8_t Refcount_Base[0x10]; std::uint8_t Membership[0x10]; };
static_assert(offsetof(Particle_Member_OJ,Membership)==0x10);
// SpecialAbilityManagerClass: object and GameObjectTypeClass's ability vector.
struct Ability_Type_OJ { std::uint8_t Pad[0x1a98]; game_stl::Vector<void*> Abilities; };
struct Ability_User_OJ { std::uint8_t Pad[0x10]; void* Object; Ability_Type_OJ* Type; };
static_assert(offsetof(Ability_Type_OJ,Abilities)==0x1a98);
static_assert(offsetof(Ability_User_OJ,Object)==0x10);
static_assert(offsetof(Ability_User_OJ,Type)==0x18);
// GameObjectManagerClass has one 0x48-byte intrusive list per player.
struct Player_List_OJ { std::uint8_t Storage[0x48]; };
struct Object_Manager_OJ { std::uint8_t Pad[0x1c0]; Player_List_OJ* Players; };
struct Membership_Object_OJ { std::uint8_t Base[0x18]; std::uint8_t Membership[0x10]; std::uint8_t Pad28[0x30]; std::int32_t Owner; };
static_assert(sizeof(Player_List_OJ)==0x48);
static_assert(offsetof(Object_Manager_OJ,Players)==0x1c0);
static_assert(offsetof(Membership_Object_OJ,Membership)==0x18);
static_assert(offsetof(Membership_Object_OJ,Owner)==0x58);
// CommandBarClass text components; creation: 14034b350 -> 14034b3e0 factory.
struct Text_Component_OJ { void* Vtable; std::uint8_t Pad8[0xb4]; std::int32_t Font_Size; };
struct Text_Record_OJ { Text_Component_OJ* Component; };
struct Command_Bar_OJ { std::uint8_t Pad[0x1170]; Text_Record_OJ** Texts; std::int32_t Count; std::uint8_t Pad117c[4]; Text_Component_OJ* Main; };
static_assert(offsetof(Text_Component_OJ,Font_Size)==0xbc);
static_assert(offsetof(Text_Record_OJ,Component)==0);
static_assert(offsetof(Command_Bar_OJ,Texts)==0x1170);
static_assert(offsetof(Command_Bar_OJ,Count)==0x1178);
static_assert(offsetof(Command_Bar_OJ,Main)==0x1180);
}
namespace leaf {
bool SpecialAbilityManagerClass_Cancel_Named_OJ(void* self, const char* name, std::uint8_t erase) {
    auto* user=static_cast<Ability_User_OJ*>(self); auto* type=user->Type;
    for(auto* p=type->Abilities.First;p!=type->Abilities.Last;++p) {
        void* ability=*p; if(!ability) continue;
        // SpecialAbilityClass slot 2: name getters, e.g. Earthquake 1406f7500,
        // Corruption 14052bde0. Slot 15: 14048f1e0, Cable 1406f3aa0.
        using Name=const char*(*)(void*); using Cancel=std::uintptr_t(*)(void*,void*,std::int32_t);
        const char* candidate=(*reinterpret_cast<Name* const*>(ability))[2](ability);
        if(std::strcmp(candidate,name)==0) {
            // Slot 15 implementations have mixed/residual RAX; indirect brief rule 5.
            (*reinterpret_cast<Cancel* const*>(ability))[15](ability,user->Object,3);
            if(erase) Erase_Named_Record_KY(self,ability);
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14037ddc0, leaf::SpecialAbilityManagerClass_Cancel_Named_OJ);
std::uintptr_t CommandBarClass_Update_Font_Size_OJ(void* self) {
    auto* bar=static_cast<Command_Bar_OJ*>(self);
    const auto enabled=static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()));
    if(enabled && *engine::camera::Motion_Field<std::int32_t,0x37c>()!=4 && !*engine::camera::Motion_Field<std::uint8_t,0x350>()) return 0;
    auto* definition=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20e));
    auto size=statics::Field_Of_Member_Or_Zero<0x80,0x3b4>(static_cast<const std::uint8_t*>(definition));
    if(static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) || *engine::camera::Motion_Field<std::uint8_t,0x350>()) size=12;
    // BaseComponentClass slot 13: Text 14034f8f0, Button 14034e280,
    // Icon 14034edd0; no extra arguments, mixed/residual RAX (brief rule 5).
    using Update=std::uintptr_t(*)(void*); std::uintptr_t result=0;
    if(bar->Main && bar->Count>0) { bar->Main->Font_Size=size; auto* component=bar->Main; result=(*reinterpret_cast<Update* const*>(component))[13](component); }
    for(std::int32_t i=0;i<bar->Count;++i) {
        bar->Texts[i]->Component->Font_Size=size;
        auto* component=bar->Texts[i]->Component;
        result=(*reinterpret_cast<Update* const*>(component))[13](component);
    }
    return result;
}
REIMPL_REPLACE(0x140302520, leaf::CommandBarClass_Update_Font_Size_OJ);
}
