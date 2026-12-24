#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/application/development_session.hpp"
#include "game/config/game_constants.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_access.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/terrain_baking.hpp"
#include "game/render/render_target_state.hpp"
#include "game/render/device_state.hpp"
// Recovery group pb. Names describe behavior where original names are unknown.
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "leaf_api_pb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <immintrin.h>

namespace {
#define PB_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object, std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
// RefCountClass primary slots 0/1, confirmed in 1401f92b0/1401f92c0.
using Ref = std::uint32_t(*)(void*);
void Add(void* p) { Slot<Ref>(p,0)(p); }
void Release(void* p) { Slot<Ref>(p,1)(p); }
// GameObjectClass primary slot 2, 140395ac0: (this,int32) -> interface pointer.
void* Query(void* p, std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(p,2)(p,id); }
struct Mode_Manager { std::uint8_t Pad[0x18]; void* Mode; };
PB_FIELD(Mode_Manager,Mode,0x18);
struct Mode_Scene { std::uint8_t Pad[0x20]; void* Mode; };
PB_FIELD(Mode_Scene,Mode,0x20);
struct Resource_Node { Resource_Node* Next; std::uint8_t Pad[0x10]; void* Resource; };
PB_FIELD(Resource_Node,Next,0); PB_FIELD(Resource_Node,Resource,0x18);
struct Resource_Owner { std::uint8_t Pad[0x898]; void* Hash; Resource_Node* Head; std::uint64_t Count; };
PB_FIELD(Resource_Owner,Hash,0x898); PB_FIELD(Resource_Owner,Head,0x8a0); PB_FIELD(Resource_Owner,Count,0x8a8);
struct Texture_Resource { std::int32_t Kind; std::uint8_t Pad[4]; void* Data; std::int32_t Size; };
PB_FIELD(Texture_Resource,Kind,0); PB_FIELD(Texture_Resource,Data,8); PB_FIELD(Texture_Resource,Size,0x10);
struct Resource_Texture { std::uint8_t Pad[0x68]; std::uint8_t Option; std::uint8_t Pad69[7]; Texture_Resource* Resource; };
PB_FIELD(Resource_Texture,Option,0x68); PB_FIELD(Resource_Texture,Resource,0x70);
// alD3dRenderTarget, constructor 140197f80, vtable 14081ba58.
struct Render_Target { std::uint8_t Pad[0x50]; std::int32_t Width; };
PB_FIELD(Render_Target,Width,0x50);
struct Target_Owner { std::uint8_t Pad[0x3f0]; std::int32_t Size; std::uint8_t Pad3f4[4]; Render_Target* Target; };
PB_FIELD(Target_Owner,Size,0x3f0); PB_FIELD(Target_Owner,Target,0x3f8);
// TextureRectClass, 0x90 bytes, constructor 140260490.
struct Texture_Rect { void* Vtable; std::uint8_t Rest[0x88]; };
PB_FIELD(Texture_Rect,Vtable,0); static_assert(sizeof(Texture_Rect)==0x90);
struct Combo { std::uint8_t Pad[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x67]; void* Child; std::uint8_t PadE8[8]; Texture_Rect Rects[3]; };
PB_FIELD(Combo,Dirty,0x78); PB_FIELD(Combo,Child,0xe0); PB_FIELD(Combo,Rects,0xf0);
struct Pushbutton { std::uint8_t Pad[0x98]; std::int32_t Kind; std::uint8_t Pad9c[4]; Texture_Rect Rects[3]; std::uint64_t States[24]; void* Textures[3]; std::uint64_t State328; std::uint8_t Text[0xc8]; float Colors[2][4]; void* Final; };
PB_FIELD(Pushbutton,Kind,0x98); PB_FIELD(Pushbutton,Rects,0xa0); PB_FIELD(Pushbutton,States,0x250); PB_FIELD(Pushbutton,Textures,0x310); PB_FIELD(Pushbutton,State328,0x328); PB_FIELD(Pushbutton,Text,0x330); PB_FIELD(Pushbutton,Colors,0x3f8); PB_FIELD(Pushbutton,Final,0x418);
struct Animation_Owner { std::uint8_t Pad[0xb0]; void* Table; std::uint8_t PadB8[0x60]; void* Animation; std::int32_t Value; std::int32_t Group; std::int32_t Position; std::uint32_t Index; std::int32_t Time; float Rate; std::uint8_t Flag; std::uint8_t Pad139[3]; std::uint32_t Triple[3]; };
PB_FIELD(Animation_Owner,Table,0xb0); PB_FIELD(Animation_Owner,Animation,0x118); PB_FIELD(Animation_Owner,Value,0x120); PB_FIELD(Animation_Owner,Group,0x124); PB_FIELD(Animation_Owner,Position,0x128); PB_FIELD(Animation_Owner,Index,0x12c); PB_FIELD(Animation_Owner,Time,0x130); PB_FIELD(Animation_Owner,Rate,0x134); PB_FIELD(Animation_Owner,Flag,0x138); PB_FIELD(Animation_Owner,Triple,0x13c);
struct Matrix { float Rows[3][4]; }; static_assert(sizeof(Matrix)==0x30);
struct Scale_Owner { std::uint8_t Pad[0x40]; float Scale; std::uint8_t Pad44[4]; void* Renderable; };
PB_FIELD(Scale_Owner,Scale,0x40); PB_FIELD(Scale_Owner,Renderable,0x48);
struct Type_Link { void* Name; Type_Link* Parent; }; PB_FIELD(Type_Link,Parent,8);
// GameObjectClass fields from constructor 140388720; interface map starts +332.
struct Object { void* Vtable; std::uint8_t Pad8[0x30]; void* Signal; std::uint8_t Pad40[0x18]; std::int32_t Owner; std::uint8_t Pad5c[0x94]; void* Targeting; std::uint8_t PadF8[8]; void* Abilities; std::uint8_t Pad108[8]; void* Team; std::uint8_t Pad118[0xf8]; void* Garrison; std::uint8_t Pad218[0x80]; void* Type; std::uint8_t Pad2a0[0x10]; Object* Parent; std::uint8_t Pad2b8[0x7a]; std::int8_t Interfaces[0x57]; };
PB_FIELD(Object,Vtable,0); PB_FIELD(Object,Signal,0x38); PB_FIELD(Object,Owner,0x58); PB_FIELD(Object,Targeting,0xf0); PB_FIELD(Object,Abilities,0x100); PB_FIELD(Object,Team,0x110); PB_FIELD(Object,Garrison,0x210); PB_FIELD(Object,Type,0x298); PB_FIELD(Object,Parent,0x2b0); PB_FIELD(Object,Interfaces,0x332);

struct Behavior { std::uint8_t Pad[0x28]; Object* Owner; };
PB_FIELD(Behavior,Owner,0x28);
struct Recharge_Result { std::uint32_t Kind; float Fraction; };
PB_FIELD(Recharge_Result,Kind,0); PB_FIELD(Recharge_Result,Fraction,4);
struct Dynamic_Pointers { void* Vtable; Object** Data; std::int32_t Count; };
PB_FIELD(Dynamic_Pointers,Data,8); PB_FIELD(Dynamic_Pointers,Count,0x10);
// LuaScriptClass thread record: 140244740 assigns LuaVar at +8 and +38.
struct Lua_Thread_Record { void* State; void* Function; game_stl::String Name; std::uint32_t Id; std::uint8_t Flag; std::uint8_t Pad35[3]; void* Argument; };
PB_FIELD(Lua_Thread_Record,State,0); PB_FIELD(Lua_Thread_Record,Function,8); PB_FIELD(Lua_Thread_Record,Name,0x10); PB_FIELD(Lua_Thread_Record,Id,0x30); PB_FIELD(Lua_Thread_Record,Flag,0x34); PB_FIELD(Lua_Thread_Record,Argument,0x38);
struct Interpolator { void* Vtable; std::uint8_t Storage[0x20]; }; PB_FIELD(Interpolator,Vtable,0); static_assert(sizeof(Interpolator)==0x28);
// FactionClass constructor in chunk_00078 sets LinearInterpolator vtable at +2cd8.
struct Faction { std::uint8_t Pad[0x2cd0]; std::int32_t Limit; std::uint8_t Pad2cd4[4]; Interpolator Limit_Curve; };
PB_FIELD(Faction,Limit,0x2cd0); PB_FIELD(Faction,Limit_Curve,0x2cd8);
struct Player { std::uint8_t Pad[0x68]; Faction* Faction_Type; std::uint8_t Pad70[0x394]; std::int32_t Limit; };
PB_FIELD(Player,Faction_Type,0x68); PB_FIELD(Player,Limit,0x404);
struct Player_Mode { std::uint8_t Pad[0x20]; void* Mode; }; PB_FIELD(Player_Mode,Mode,0x20);
struct Type_Id { std::uint8_t Pad[0xc]; std::int32_t Id; }; PB_FIELD(Type_Id,Id,0xc);
struct Garrison_Data { std::uint8_t Pad[8]; std::int32_t State; std::int32_t Object_Id; };
PB_FIELD(Garrison_Data,State,8); PB_FIELD(Garrison_Data,Object_Id,0xc);
struct Member_Node { Member_Node* Next; Member_Node* Prev; Object* Value; }; PB_FIELD(Member_Node,Next,0); PB_FIELD(Member_Node,Value,0x10);
struct Object_List { void* Vtable; Member_Node* Head; }; PB_FIELD(Object_List,Head,8);
struct Owner_Type { std::uint8_t Pad[0x28]; void* Type; }; PB_FIELD(Owner_Type,Type,0x28);
struct List_Owner { std::uint8_t Pad[0x38]; Owner_Type* Owner; Object_List* List; }; PB_FIELD(List_Owner,Owner,0x38); PB_FIELD(List_Owner,List,0x40);
struct Count_Type { std::uint8_t Pad[0x34]; std::int32_t Index; }; PB_FIELD(Count_Type,Index,0x34);
struct Targeting_Data { std::uint8_t Pad[8]; Object* Target; std::uint8_t Pad10[0x138]; Object* Previous; std::int32_t Ability_Id; std::uint8_t Pad154[4]; float Maximum; };
PB_FIELD(Targeting_Data,Target,8); PB_FIELD(Targeting_Data,Previous,0x148); PB_FIELD(Targeting_Data,Ability_Id,0x150); PB_FIELD(Targeting_Data,Maximum,0x158);
struct Ability_Data { void* Vtable; std::uint8_t Index[0x20]; }; PB_FIELD(Ability_Data,Index,8);
struct Recovery_Type { std::uint8_t Pad[0x528]; float Maximum; }; PB_FIELD(Recovery_Type,Maximum,0x528);
struct Signal_Behavior { std::uint8_t Pad[0x18]; void* Listener; std::uint8_t Pad20[8]; Object* Owner; }; PB_FIELD(Signal_Behavior,Listener,0x18); PB_FIELD(Signal_Behavior,Owner,0x28);
void* Player_At(std::int32_t index) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index); }
// Explicit development policy: create only the mapped directory, with no
// ancestor attribute changes or FindFirst handles. Exceptions remain visible.
std::size_t Prepare_Development_Path(const char* name,bool final_component) {
 const auto length=std::strlen(name);
 if(!length)return final_component?1:0;
 const std::filesystem::path requested(name);
 if(!final_component&&std::strpbrk(name,"/\\\\")==nullptr)return length;
 const auto selected=final_component?requested:requested.parent_path();
 if(!selected.empty()){
  const auto mapped=engine::development::Write_Path(selected,false);
  std::filesystem::create_directories(engine::development::Extended_Path(mapped));
 }
 return length+(final_component?1:0);
}
std::size_t Prepare_Path(char* path, bool final_component) {
    std::uint32_t index=0;
    std::size_t length=std::strlen(path);
    if (!final_component && length==0) return 0;
    do {
        const char ch=path[index];
        if(ch=='/' || ch=='\\' || (final_component && ch==0)) {
            path[index]=0;
            (*reimpl::at<decltype(&CreateDirectoryA)>(reimpl::Import::KERNEL32_CreateDirectoryA))(path,nullptr);
            WIN32_FIND_DATAA data;
            // The native test is against NULL, not INVALID_HANDLE_VALUE; no FindClose.
            if((*reimpl::at<decltype(&FindFirstFileA)>(reimpl::Import::KERNEL32_FindFirstFileA))(path,&data)!=nullptr)
                (*reimpl::at<decltype(&SetFileAttributesA)>(reimpl::Import::KERNEL32_SetFileAttributesA))(path,data.dwFileAttributes & ~DWORD{3});
            path[index]=ch;
        }
        ++index;
        length=std::strlen(path);
    } while(index < length+(final_component?1:0));
    return length+(final_component?1:0);
}
}
namespace leaf {
bool Flush_Resource_References_PB(void* self) {
    auto* s=static_cast<Resource_Owner*>(self);
    if(!s->Count) return false;
    auto* manager=*engine::modes::Manager_Field<Mode_Manager*,0x38>();
    auto* mode=static_cast<Mode_Scene*>(manager->Mode)->Mode;
    // GameModeClass slot 32, Land/Space implementation 1403b81a0 returns SceneClass*.
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    if(!scene || !SceneClass_Get_Root_LW(scene)) { Clear_Resource_Hash_NT(&s->Hash); return false; }
    for(auto* node=s->Head->Next;node!=s->Head;node=node->Next) {
        void* item=node->Resource;
        // alRenderable/RefCountClass slots 0,1 (1401f92b0,1401f92c0).
        if(item) Add(item);
        Remove_Reference_NT(SceneClass_Get_Root_LW(scene),item);
        if(item) Release(item);
    }
    Clear_Resource_Hash_NT(&s->Hash);
    return true;
}
REIMPL_REPLACE(0x140041680,leaf::Flush_Resource_References_PB);
void* Ensure_Render_Target_PB(void* self){return engine::graphics::Ensure_Terrain_Bake_Target(self);}
REIMPL_REPLACE(0x140193e70,leaf::Ensure_Render_Target_PB);
std::size_t Create_Path_Prefixes_PB(const char* name) { if(engine::development::Current().Enabled)return Prepare_Development_Path(name,false); char path[0x110]; std::strcpy(path,name); return Prepare_Path(path,false); }
REIMPL_REPLACE(0x1401be150,leaf::Create_Path_Prefixes_PB);
std::uintptr_t GUIGadgetComboboxClass_Reset_Colors_PB(void* self) {
    auto* s=static_cast<Combo*>(self);
    // Child is GUIGadgetListboxClass (1401e8f60 creates 1401cad80), slot 11 (1401ce400); TextureRectClass slot 5, 14026f7d0.
    if(s->Child) Slot<std::uintptr_t(*)(void*)>(s->Child,11)(s->Child);
    std::uintptr_t result=0;
    for(auto& rect:s->Rects) {
        auto fn=Slot<std::uintptr_t(*)(void*,const float*)>(&rect,5);
        float color[4]; float* value=Float4_Set_One(color);
        result=fn(&rect,value);
         // Empty destructor preserves RAX.
    }
    s->Dirty=1; return result;
}
REIMPL_REPLACE(0x1401e83b0,leaf::GUIGadgetComboboxClass_Reset_Colors_PB);
void Bind_Gadget_Production_Sound_PB(){engine::ui::Pushbutton_Sound_Service()=+[](const game_stl::String& name,std::uint32_t flags){leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0>(),&name,0.f,0,flags);};}
void* GUIGadgetPushbuttonClass_Construct_PB(void* self){Bind_Gadget_Production_Sound_PB();return engine::ui::Construct_Pushbutton(self);}
REIMPL_REPLACE(0x1401ee950,leaf::GUIGadgetPushbuttonClass_Construct_PB);
std::size_t Create_Path_All_PB(const char* name) { if(engine::development::Current().Enabled)return Prepare_Development_Path(name,true); char path[0x110]; std::strcpy(path,name); return Prepare_Path(path,true); }
REIMPL_REPLACE(0x140216500,leaf::Create_Path_All_PB);
bool Select_Animation_PB(void* self,std::int32_t group,std::uint32_t index,float rate) {
    auto* s=static_cast<Animation_Owner*>(self);
    // alAnimation RefCountClass slots 0/1, 1401f92b0/1401f92c0.
    if(group==-1) { if(s->Animation) { Release(s->Animation); s->Animation=nullptr; } return true; }
    if(index>=static_cast<std::uint32_t>(Pointer_Range_Count(s->Table,group)) || !s->Table) return false;
    void* animation=Slot_Pointer_At_Or_Null(s->Table,group,index);
    auto value=leaf::Get_Int_From_Table24(s->Table,group,index);
    if(s->Animation!=animation) { if(s->Animation) Release(s->Animation); s->Animation=animation; if(animation) Add(animation); }
    s->Time=0; s->Flag=0; s->Triple[0]=0; s->Triple[1]=0; s->Triple[2]=0; s->Position=0;
    s->Value=value; s->Rate=rate; s->Group=group; s->Index=index; return true;
}
REIMPL_REPLACE(0x140265be0,leaf::Select_Animation_PB);
std::uintptr_t Set_Renderable_Scale_PB(void* self,float scale) {
    auto* s=static_cast<Scale_Owner*>(self); void* renderable=s->Renderable;
    std::uintptr_t result=0;
    if(renderable) {
        // alRenderable slot 4 type chain (14013b810); alHModel recognizes 140a16d30.
        for(auto* type=Slot<Type_Link*(*)(void*)>(renderable,4)(renderable);type;type=type->Parent) {
            if(type==engine::graphics::Model_Gate_Type<Type_Link>()) { result=alRenderable_Scale_Matrix_OJ(renderable,scale); s->Scale=scale; return result; }
        }
    }
    renderable=s->Renderable;
    // UCOMISS/JE also bypasses scaling for unordered values.
    if(renderable && !std::isnan(scale) && scale!=1.0f) {
        // alRenderable slots 12/11: 14013f890 getter and 14013f7c0 setter.
        const Matrix* source=Slot<const Matrix*(*)(void*)>(renderable,12)(renderable);
        renderable=s->Renderable;
        Matrix matrix=*source;
        for(auto& row:matrix.Rows) for(int i=0;i<3;++i) row[i]=row[i]*scale;
        result=Slot<std::uintptr_t(*)(void*,const Matrix*)>(renderable,11)(renderable,&matrix);
    }
    s->Scale=scale; return result;
}
REIMPL_REPLACE(0x140265d80,leaf::Set_Renderable_Scale_PB);
void* Create_Texture_Rect_From_Name_PB(const char* name) {
    void* texture=Load_Texture_Wrapper_BT(name,1,0);
    // TextureClass RefCountClass primary slots 0/1, 1401f92b0/1401f92c0.
    if(texture) Add(texture);
    auto height=leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(texture));
    const float h=static_cast<float>(height)/1024.0f; // 14084e0ac
    auto width=leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(texture));
    const float w=static_cast<float>(width)/768.0f; // 14085d698
    void* block=reimpl::call<void*>(0x140769c58,std::size_t{0x90});
    void* result=block?Construct_Texture_Rect_OW(block,0,0,h,w,texture):nullptr;
    if(texture) Release(texture);
    return result;
}
REIMPL_REPLACE(0x14044d860,leaf::Create_Texture_Rect_From_Name_PB);
void* Create_Evaluator_By_Kind_PB(std::uint32_t kind,void* value) {
    // 13 RVA table entries at 14064d700 decoded against the image.
    switch(kind) {
    case 1: return reimpl::original<void*(*)()>(0x14066e1d0)();
    case 2: return Create_Galactic_Player_Evaluator_NM(value);
    case 3: return Create_Planet_Perceptual_Evaluator_MS(value);
    case 4: return Create_Space_Location_Evaluator_OT();
    case 5: return Create_Space_Unit_Evaluator_CX(value);
    case 6: return statics::Create_Three_VTables_Initialized<0x140734730,0x1408c0b30,0x1408c0b90,0x1408c0ba8>(value);
    case 7: return Create_Space_Player_Evaluator_CX(value);
    case 8: return Create_Space_Game_Evaluator_OT();
    case 9: return Create_Land_Player_Evaluator_CX(value);
    case 10: return Create_Land_Location_Evaluator_OS();
    case 11: return Create_Unbound_Land_Unit_CX(value);
    case 12: return statics::Create_Three_VTables_Initialized<0x140734730,0x1408c1188,0x1408c11e8,0x1408c1200>(value);
    case 13: return Create_Land_Game_Evaluator_OS();
    default: return nullptr;
    }
}
REIMPL_REPLACE(0x14064d610,leaf::Create_Evaluator_By_Kind_PB);

void* Move_Lua_Thread_Record_PB(void* self,void* source) {
    auto* to=static_cast<Lua_Thread_Record*>(self); auto* from=static_cast<Lua_Thread_Record*>(source);
    to->State=from->State;
    // LuaVar RefCountClass slots 1 and 0, 1401f92c0 / 1401f92b0.
    if(to->Function!=from->Function) { if(to->Function) Release(to->Function); to->Function=from->Function; if(to->Function) Add(to->Function); }
    Move_Assign_String_KX_Entry(&to->Name,&from->Name);
    to->Id=from->Id; to->Flag=from->Flag;
    if(to->Argument!=from->Argument) { if(to->Argument) Release(to->Argument); to->Argument=from->Argument; if(to->Argument) Add(to->Argument); }
    return self;
}
REIMPL_REPLACE(0x140242aa0,leaf::Move_Lua_Thread_Record_PB);
std::int32_t Player_Population_Limit_PB(void* self,std::int32_t index) {
    auto* s=static_cast<Player_Mode*>(self);
    const bool tactical=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    auto* player=static_cast<Player*>(Player_At(index));
    if(!player) return 0;
    // GameModeClass slot 28, Land 14018ceb0 and Space 14018cec0 return int32.
    auto kind=Slot<std::int32_t(*)(void*)>(s->Mode,28)(s->Mode);
    if(tactical) {
        if(kind==1) {
            const auto limit=player->Limit;
            const auto count=Count_Active_Players_BT(::players::Primary_Field<void>());
            // LinearInterpolator slot 2, 1402c8660: (this,float)->float.
            auto* curve=&player->Faction_Type->Limit_Curve;
            const float value=Slot<float(*)(void*,float)>(curve,2)(curve,static_cast<float>(count));
            const auto evaluated=_mm_cvttss_si32(_mm_set_ss(value));
            return limit<evaluated?limit:evaluated;
        }
        return player->Faction_Type->Limit;
    }
    if(kind==1) {
        std::int32_t limit=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>();
        if(index!=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>()) && player->Limit<limit) limit=player->Limit;
        return limit;
    }
    player=static_cast<Player*>(Player_At(index));
    return player?player->Faction_Type->Limit:0;
}
REIMPL_REPLACE(0x1402ac5c0,leaf::Player_Population_Limit_PB);
bool Can_Affect_Contained_Object_PB(void*,void* container,void* target) {
    auto* object=static_cast<Object*>(container); auto* other=static_cast<Object*>(target);
    if(!object || !other || object->Interfaces[4]==-1) return false;
    if(object->Parent && object->Parent->Interfaces[3]!=-1 && object->Parent==other) return false;
    void* fleet=Query(object,4);
    if(!fleet || !(Selection_Matches_Masks_OW(fleet,object)&0xff)) return false;
    if(!(Flag_B9_Or_Linked_2C8_Entry(other->Type,other)&0xff)) return false;
    void* player=Player_At(object->Owner); if(!player) return false;
    auto* owner=static_cast<Type_Id*>(Get_Cached_Owner_Value_KR(other));
    if(Flag_Table_Is_Clear(player,owner->Id)) return false;
    if(Any_Contained_Type_Matches_CR(fleet,object,other)) return false;
    player=Player_At(object->Owner);
    auto* members=static_cast<Dynamic_Pointers*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(other));
    for(std::int32_t i=0;i<members->Count;++i) {
        Object* member=members->Data[i];
        if(Child_Id_Lookup_Then_Check(member,player,0) && !(Get_Object_Gate(member)&0xff)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402e5eb0,leaf::Can_Affect_Contained_Object_PB);
bool Get_Ability_Recharge_PB(void*,void* object,std::int32_t index,void* output) {
    auto* s=static_cast<Object*>(object); auto* out=static_cast<Recharge_Result*>(output);
    void* ability=nullptr;
    if(s->Interfaces[0x46]!=-1 && (engine::ability::Flag2a(engine::ability::Table_As<void>(),index) || s->Interfaces[0x16]==-1)) {
        ability=Query(s,0x46);
    } else {
        if(!Query(s,0x16) || !s->Team) return false;
        auto* member=static_cast<Object*>(Get_First_Node_Link(s->Team));
        if(member->Interfaces[0x46]==-1) return false;
        ability=Query(member,0x46);
    }
    if(!ability || Slot_Value_Nonpositive(ability,index)) return false;
    out->Kind=3; out->Fraction=Ability_Recharge_Fraction_Remaining(ability,index); return true;
}
REIMPL_REPLACE(0x1402f9870,leaf::Get_Ability_Recharge_PB);
std::uintptr_t Disconnect_Garrison_Target_PB(void* self) {
    auto* s=static_cast<Signal_Behavior*>(self); auto* owner=s->Owner;
    auto* data=static_cast<Garrison_Data*>(owner->Garrison);
    if(!data) return 0;
    void* signals=engine::signals::Get_Dispatcher();
    Find_Dword_Key_Or_Return_Self_JZ(signals,owner?&owner->Signal:nullptr,&s->Listener,10);
    owner=s->Owner;
    signals=engine::signals::Get_Dispatcher();
    Find_Dword_Key_Or_Return_Self_JZ(signals,owner?&owner->Signal:nullptr,&s->Listener,16);
    if(data->Object_Id!=0x3fffff) {
        auto* manager=*engine::modes::Manager_Field<Mode_Manager*,0x38>();
        auto* target=static_cast<Object*>(::collision::Find_Object_By_Id(manager->Mode,static_cast<std::uint32_t>(data->Object_Id)));
        if(target) {
            void* garrison=nullptr;
            if(target->Interfaces[0x50]!=-1) garrison=Query(target,0x50);
            else if(target->Interfaces[0x4f]!=-1) garrison=Query(target,0x4f);
            else if(target->Interfaces[0x56]!=-1) garrison=Query(target,0x56);
            Ensure_Garrison_Pack_And_Release_Entry(s->Owner);
            // GarrisonableBehaviorClass slot 31: 14001fa90; vehicle/hover 1406360b0.
            // No arguments beyond this; raw RAX passes through the void stub.
            if(garrison && (data->State==2 || data->State==4)) Slot<std::uintptr_t(*)(void*)>(garrison,31)(garrison);
        }
    }
    return reimpl::original<std::uint32_t(*)(void*)>(0x140563d00)(data);
}
REIMPL_REPLACE(0x140443560,leaf::Disconnect_Garrison_Target_PB);
std::uint32_t Sum_List_Object_Values_PB(void* self) {
    auto* s=static_cast<List_Owner*>(self); if(!s->List) return 0;
    auto index=static_cast<Count_Type*>(s->Owner->Type)->Index;
    std::uint32_t total=0;
    for(auto* node=s->List->Head->Next;node!=s->List->Head;node=node->Next) {
        Object* object=node->Value; if(!object) continue;
        Object* parent=object;
        while(parent && parent->Interfaces[3]==-1) parent=parent->Parent;
        if(parent) {
            void* behavior=Query(parent,3);
            if(behavior && !Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior),parent)) continue;
        }
        total+=static_cast<std::uint32_t>(Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object),index));
    }
    return total;
}
REIMPL_REPLACE(0x1404d3990,leaf::Sum_List_Object_Values_PB);
bool Recovery_Cost_Fits_PB(void* self,void* target) {
    auto* s=static_cast<Behavior*>(self); auto* object=static_cast<Object*>(target);
    if(!object) return false;
    float cost=0;
    if(object->Interfaces[0x16]!=-1) {
        void* team=Query(object,0x16); if(!team) return false;
        for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            auto* member=static_cast<Object*>(collision::Interface_Member_At(team,i));
            if(member && member->Interfaces[0x3e]!=-1) { void* recovery=Query(member,0x3e); if(recovery) cost=cost+Object_Recovery_Duration_CS(recovery); }
        }
    } else {
        if(object->Interfaces[0x3e]==-1) return false;
        void* recovery=Query(object,0x3e); if(!recovery) return false;
        cost=Object_Recovery_Duration_CS(recovery);
    }
    auto* owner=s->Owner; auto* data=static_cast<Targeting_Data*>(owner->Targeting);
    if(!data) return false;
    float maximum=data->Maximum;
    if(maximum<0) {
        void* type=owner->Type;
        if(owner->Interfaces[0x16]!=-1) {
            if(!owner->Team || !Get_First_Node_Link(owner->Team)) return false;
            auto* member=static_cast<Object*>(Get_First_Node_Link(s->Owner->Team));
            type=member->Type;
        }
        maximum=static_cast<Recovery_Type*>(type)->Maximum;
    }
    return maximum>=cost;
}
REIMPL_REPLACE(0x140569000,leaf::Recovery_Cost_Fits_PB);

std::uintptr_t Refresh_Targeting_Target_PB(void* self) {
    auto* s=static_cast<Behavior*>(self);
    auto* data=static_cast<Targeting_Data*>(s->Owner->Targeting);
    Object* target=data->Target;
    if(!target && !data->Previous) return 0; // Inactive path has residual RAX (indirect rule 5).
    // Previous is captured before the owner lookup, which may mutate the datapack.
    Object* previous=data->Previous;
    bool friendly=false;
    if(target) friendly=Child_Id_Lookup_Then_Check(target,Player_At(s->Owner->Owner),0);
    if(!friendly && target) friendly=Query(target,0x11)!=nullptr;
    const bool changed=data->Previous!=data->Target && !friendly;
    bool invalid=false;
    auto* abilities=static_cast<Ability_Data*>(s->Owner->Abilities);
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(s->Owner);
    if(abilities && previous) {
        void* ability=Find_Entry_By_Id_38(abilities->Index,data->Ability_Id);
        result=reinterpret_cast<std::uintptr_t>(ability);
        if(ability) {
            // SpecialAbilityClass slot 5, bool(this,source,target); implementations
            // 14052be20, 1406eef00 and CancelSpecialAbilityClass 1406f4060 agree.
            // Only AL is consumed; implementations may leave upper RAX residual.
            result=Slot<std::uintptr_t(*)(void*,void*,void*)>(ability,5)(ability,s->Owner,previous);
            invalid=(result&0xff)==0;
        }
    }
    // TargetingBehaviorClass and TeamTargetingBehaviorClass slot 27 both use
    // 140565f90(this,uint8); return/tail-forward raw RAX per indirect rule 5.
    if(changed) return Slot<std::uintptr_t(*)(void*,std::uint8_t)>(self,27)(self,invalid?1:0);
    return result;
}
REIMPL_REPLACE(0x140565e50,leaf::Refresh_Targeting_Target_PB);
} // namespace leaf
