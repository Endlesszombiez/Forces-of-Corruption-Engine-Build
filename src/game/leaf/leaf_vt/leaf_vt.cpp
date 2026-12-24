#include "game/modes/mode_vectors.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/particle_geometry.hpp"
// Original names unknown unless identified by RTTI. Layouts are from the
// named original functions' loads and stores, not host STL object layouts.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <limits>

namespace {
using U64=std::uint64_t;
using I32=std::int32_t;
// GameObjectClass fields used by the action predicates and event walkers.
struct Object {
    void** Vtable; std::uint8_t Pad08[0x50]; I32 Owner;
    std::uint8_t Pad5c[0x94]; void* Locomotion; std::uint8_t Padf8[8];
    struct EventOwner { std::uint8_t Pad00[8]; std::uint8_t Dispatcher; } *Events;
    std::uint8_t Pad108[0x190]; struct Type { std::uint8_t Pad00[0x1648]; U64 Categories; } *ObjectType;
    void* Attachment; std::uint8_t Pad2a8[0x8e]; std::int8_t ContainedIndex,TransportIndex;
    std::uint8_t Pad338[0xa]; std::int8_t SpecialIndex;
    std::uint8_t Pad343[0x5d]; std::uint8_t Flags;
    std::uint8_t Pad3a1[0x13]; std::uint8_t HeroClash;
};
static_assert(offsetof(Object,Owner)==0x58);
static_assert(offsetof(Object,Locomotion)==0xf0);
static_assert(offsetof(Object,Events)==0x100);
static_assert(offsetof(Object::EventOwner,Dispatcher)==8);
static_assert(offsetof(Object,ObjectType)==0x298);
static_assert(offsetof(Object,Attachment)==0x2a0);
static_assert(offsetof(Object,ContainedIndex)==0x336);
static_assert(offsetof(Object,TransportIndex)==0x337);
static_assert(offsetof(Object,SpecialIndex)==0x342);
static_assert(offsetof(Object,Flags)==0x3a0);
static_assert(offsetof(Object,HeroClash)==0x3b4);
static_assert(offsetof(Object::Type,Categories)==0x1648);
struct Objects { void* Vtable; Object** Data; I32 Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Objects,Data)==8);
static_assert(offsetof(Objects,Count)==0x10);
static_assert(offsetof(Objects,CapacityFlags)==0x14);
void Release_Objects(Objects& objects) {
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    if(objects.Data) {
        if(objects.CapacityFlags&0x80000000u) HeapFree(GetProcessHeap(),0,objects.Data);
        else game_stl::Game_Delete(objects.Data,0);
    }
}
// PerceptionParameterBindingsClass's hash-map nodes: value at +0x18.
struct BindingNode { BindingNode* Next; BindingNode* Prev; std::uint64_t Key; void* Value; };
static_assert(offsetof(BindingNode,Next)==0);
static_assert(offsetof(BindingNode,Value)==0x18);
struct Bindings {
    void* Vtable; std::uint8_t HashPrefix[8]; BindingNode* Head; U64 Count;
    std::uint8_t Pad20[0x28]; double Value; I32 Frame;
};
static_assert(offsetof(Bindings,HashPrefix)==8);
static_assert(offsetof(Bindings,Head)==0x10);
static_assert(offsetof(Bindings,Count)==0x18);
static_assert(offsetof(Bindings,Value)==0x48);
static_assert(offsetof(Bindings,Frame)==0x50);
struct TreeNode {
    TreeNode* Left; TreeNode* Parent; TreeNode* Right;
    std::uint8_t Color,Nil,Pad1a[6]; std::uint8_t Value[0x20];
};
static_assert(offsetof(TreeNode,Left)==0);
static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==0x10);
static_assert(offsetof(TreeNode,Color)==0x18);
static_assert(offsetof(TreeNode,Nil)==0x19);
static_assert(sizeof(TreeNode)==0x40);
struct KeyMap { TreeNode* Head; U64 Count; I32 A,B; std::uint8_t C,D; };
static_assert(offsetof(KeyMap,Head)==0);
static_assert(offsetof(KeyMap,Count)==8);
static_assert(offsetof(KeyMap,A)==0x10);
static_assert(offsetof(KeyMap,B)==0x14);
static_assert(offsetof(KeyMap,C)==0x18);
static_assert(offsetof(KeyMap,D)==0x19);
struct CullEntry { std::uint8_t Pad00[8]; void* List; };
static_assert(offsetof(CullEntry,List)==8);
struct CullStorage { std::uint8_t Pad00[0x18]; CullEntry** First; CullEntry** Last; };
static_assert(offsetof(CullStorage,First)==0x18);
static_assert(offsetof(CullStorage,Last)==0x20);
struct TreeCull { void* Vtable; void* Root; CullStorage* Storage; U64 Count; };
static_assert(offsetof(TreeCull,Root)==8);
static_assert(offsetof(TreeCull,Storage)==0x10);
static_assert(offsetof(TreeCull,Count)==0x18);
struct CullRegistry { TreeCull** First; TreeCull** Last; };
static_assert(offsetof(CullRegistry,First)==0);
static_assert(offsetof(CullRegistry,Last)==8);

// Construct literals with the original small/heap capacity and game allocator.
game_stl::String Text(const char* value) {
    game_stl::String text; text.Size=std::strlen(value);
    text.Capacity=text.Size<16?15:(text.Size|15);
    if(text.Capacity>=16) text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(text.Capacity+1));
    std::memcpy(text.Capacity>=16?text.Pointer:text.Buffer,value,text.Size+1);
    return text;
}
void Print_Text(game_stl::String& text) {
    leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
    game_stl::Tidy(&text);
}
template<std::uintptr_t Buffer,void (*PrintValue)(void*,std::uint32_t,void*)>
void Print_Bindings(void* self,Bindings* bindings) {
    auto line=Text(reimpl::at<char>(0x1408b4100)); Print_Text(line);
    line=Text(reimpl::at<char>(0x1408b4118)); Print_Text(line);
    if(bindings->Count==0) { line=Text(reimpl::at<char>(0x1408b4130)); Print_Text(line); }
    else for(auto* node=bindings->Head->Next;node!=bindings->Head;node=node->Next)
        if(node->Value) PrintValue(self,static_cast<std::uint32_t>(node->Key),node->Value);
    auto* buffer=reimpl::at<char>(Buffer);
    const I32 frames=static_cast<I32>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<I32,0x0>())-static_cast<std::uint32_t>(bindings->Frame));
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",static_cast<double>(static_cast<float>(frames)/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())));
    line=Text(reimpl::at<char>(0x1408b4140));
    leaf::Append_String_TY(&line,buffer,std::strlen(buffer));
    Print_Text(line);
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",bindings->Value);
    line=Text(reimpl::at<char>(0x1408b4148));
    leaf::Append_String_TY(&line,buffer,std::strlen(buffer));
    Print_Text(line);
    line=Text(reimpl::at<char>(0x1408b4100)); Print_Text(line);
}

// Two saved Lua state records, fields read by the chunk loaders.
struct TargetState { std::uint8_t Pad00[0x30]; U64 Identity; std::uint8_t Pad38[8]; std::uint8_t Flag40,Flag41; std::uint8_t Pad42[6]; void* Value48; void* Value50; I32 Value58; };
static_assert(offsetof(TargetState,Identity)==0x30);
static_assert(offsetof(TargetState,Flag40)==0x40);
static_assert(offsetof(TargetState,Flag41)==0x41);
static_assert(offsetof(TargetState,Value48)==0x48);
static_assert(offsetof(TargetState,Value50)==0x50);
static_assert(offsetof(TargetState,Value58)==0x58);
struct PathState { std::uint8_t Pad00[0x30]; U64 Identity; std::uint8_t Pad38[8]; I32 Value40; std::uint8_t Flag44,Flag45; std::uint8_t Pad46[2]; void* Value48; void* Context; };
static_assert(offsetof(PathState,Identity)==0x30);
static_assert(offsetof(PathState,Value40)==0x40);
static_assert(offsetof(PathState,Flag44)==0x44);
static_assert(offsetof(PathState,Flag45)==0x45);
static_assert(offsetof(PathState,Value48)==0x48);
static_assert(offsetof(PathState,Context)==0x50);
}

namespace leaf {
void Destroy_Perception_Bindings_VT(void* self) {
    auto* bindings=static_cast<Bindings*>(self);
    engine::ai::Install_Parameter_Bindings_Table(bindings);
    for(auto* node=bindings->Head->Next;node!=bindings->Head;node=node->Next) {
        // signature from call site 0x1403ef257: rcx loaded from node value;
        // eax is compared with 2. Slot 5 is the perception value kind.
        using Kind=I32(*)(void*);
        if((*reinterpret_cast<Kind**>(node->Value))[5](node->Value)==2)
            Queue_Sole_Reference_UQ(&node->Value,0,0,0);
    }
    engine::ai::Destroy_Parameter_Bindings_Map(&bindings->HashPrefix);
}
REIMPL_REPLACE(0x1403ef220,leaf::Destroy_Perception_Bindings_VT);

void Format_Command_Message_VT(void* self,const char* prefix,const char* format,char* arguments) {
    // Stack local starts at rsp+30, frame ends at rsp+430: 0x400 bytes.
    char buffer[0x400];
    Format_Narrow_Unbounded_Flagged_IY(buffer,"%s: ",prefix);
    auto* options=(&foundation::formatting::Printf_Options());
    foundation::formatting::Narrow(*options|1,buffer+std::strlen(buffer),~U64{0},format,nullptr,arguments);
    Append_Formatted_Text_UU(self,buffer);
}
REIMPL_REPLACE(0x14007dbf0,leaf::Format_Command_Message_VT);

void Destroy_Tree_Cull_VT(void* self) {engine::graphics::Destroy_Cull_Tree(self);}

void* Copy_Object_Key_Map_VT(void* self,const void* source) {
    auto* map=static_cast<KeyMap*>(self); const auto* other=static_cast<const KeyMap*>(source);
    map->Head=nullptr; map->Count=0;
    auto* head=static_cast<TreeNode*>(game_stl::Game_New(0x40));
    head->Left=head; head->Parent=head; head->Right=head; head->Color=1; head->Nil=1; map->Head=head;
    // 0x140496661 reads an uninitialized allocator-tag byte. Copy_Object_Key_Tree_VN
    // only forwards this empty tag recursively; it never examines it. Pass 0.
    map->Head->Parent=static_cast<TreeNode*>(Copy_Object_Key_Tree_VN(map,other->Head->Parent,head,0));
    head=map->Head; map->Count=other->Count;
    auto* root=head->Parent;
    if(!root->Nil) {
        auto* node=root; while(!node->Left->Nil) node=node->Left; head->Left=node;
        node=map->Head->Parent; while(!node->Right->Nil) node=node->Right; map->Head->Right=node;
    } else { head->Left=head; map->Head->Right=map->Head; }
    map->A=other->A; map->B=other->B; map->C=other->C; map->D=other->D;
    return map;
}
REIMPL_REPLACE(0x140496640,leaf::Copy_Object_Key_Map_VT);

bool Can_Apply_Special_Action_VT(void* self,void* source,void* target) {
    auto* a=static_cast<Object*>(source); auto* b=static_cast<Object*>(target);
    if(!a||!b||!Relate_Related_Owner_Pair_Entry(b,static_cast<std::uint32_t>(a->Owner),0)||!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b)) return false;
    if((a->HeroClash||b->HeroClash)&&!GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    if(!Can_Perform_Object_Action_VN(a,0x3a,1,1)) return false;
    if(b->Locomotion&&::leaf::Ratio_104_Below_Limit_Entry(b->Locomotion)) return false;
    // comiss zero,value; jae: unordered passes, as in the original.
    return b->SpecialIndex!=-1 && !(0.0f>=Clamped_Ratio_Of_Child_Value_Entry(b)) && b->Attachment;
}
REIMPL_REPLACE(0x140717b50,leaf::Can_Apply_Special_Action_VT);
bool Can_Apply_Attached_Action_VT(void* self,void* source,void* target) {
    auto* a=static_cast<Object*>(source); auto* b=static_cast<Object*>(target);
    if(!a||!b||!Relate_Related_Owner_Pair_Entry(b,static_cast<std::uint32_t>(a->Owner),0)||!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b)) return false;
    if((a->HeroClash==1||b->HeroClash==1)&&!GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    if(!Can_Perform_Object_Action_VN(a,0x22,1,0)) return false;
    if(b->Locomotion&&::leaf::Ratio_104_Below_Limit_Entry(b->Locomotion)) return false;
    return b->Attachment!=nullptr;
}
REIMPL_REPLACE(0x140706410,leaf::Can_Apply_Attached_Action_VT);

std::uint32_t All_Contained_Noncombat_Heroes_VT(void*,void* object) {
    if(!object) return 0;
    Objects entries{nullptr,nullptr,0,0x80000000u};engine::modes::Install_Vector_Table(&entries,engine::modes::Vector_Kind::Object_Pointers);
    Append_Contained_Objects_CF(object,&entries,1);
    std::uint32_t result=0;
    I32 count=entries.Count;
    if(count>0) {
        result=1;
        for(I32 i=0;i<count;++i) if(entries.Data[i]) {
            if((Is_Noncombat_Hero_VT(entries.Data[i])&0xff)==0) { result=0; break; }
            count=entries.Count;
        }
    }
    Release_Objects(entries); return result;
}
REIMPL_REPLACE(0x140434630,leaf::All_Contained_Noncombat_Heroes_VT);
std::uintptr_t Is_Noncombat_Hero_VT(void* object) {
    auto* self=static_cast<Object*>(object);
    if(self->Flags&2) return 0;
    // signature from call sites 0x14039ae5e/82: rcx receiver, edx kind;
    // full rax is tested. GameObjectClass slot 2 retrieves behavior.
    using Get=void*(*)(void*,std::uint32_t);
    auto* behavior=(*reinterpret_cast<Get**>(self))[2](self,4);
    if(behavior) return All_Contained_Noncombat_Heroes_VT(behavior,self);
    behavior=(*reinterpret_cast<Get**>(self))[2](self,5);
    if(behavior) return reimpl::original<bool(*)(void*,const void*)>(0x1404f3f50)(behavior,self);
    auto text=Text(reimpl::at<char>(0x140866860));
    // Home area at original rsp+50 has 0x20 bytes available. Slot 1 writes a mask.
    U64 categories[4]; void* database=*reimpl::at<void*>(0x140b31020);
    // signature from call site 0x14039aee9: rcx database, rdx string, r8 out mask.
    using Lookup=void(*)(void*,void*,U64*);
    (*reinterpret_cast<Lookup**>(database))[1](database,&text,categories);
    game_stl::Tidy(&text);
    const auto type=reinterpret_cast<std::uintptr_t>(self->ObjectType);
    return (type&~std::uintptr_t{0xff}) | ((categories[0]&self->ObjectType->Categories)?1u:0u);
}
REIMPL_REPLACE(0x14039ae40,leaf::Is_Noncombat_Hero_VT);

void Print_Task_Bindings_VT(void* self,void* bindings) { Print_Bindings<0x140b39960,Print_Task_Value_VO>(self,static_cast<Bindings*>(bindings)); }
REIMPL_REPLACE(0x14064cc50,leaf::Print_Task_Bindings_VT);
void Print_Lua_Bindings_C_VT(void* self,void* bindings) { Print_Bindings<0x140b3a150,Print_Lua_Value_C_VM>(self,static_cast<Bindings*>(bindings)); }
REIMPL_REPLACE(0x14066da80,leaf::Print_Lua_Bindings_C_VT);
void Print_Lua_Bindings_B_VT(void* self,void* bindings) { Print_Bindings<0x140b3b0a8,Print_Lua_Value_B_VM>(self,static_cast<Bindings*>(bindings)); }
REIMPL_REPLACE(0x140730670,leaf::Print_Lua_Bindings_B_VT);

std::uint32_t Load_Target_State_VT(void* object,void* context,void* input) {
    auto* self=static_cast<TargetState*>(object); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t good=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) good&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,reader));
        else if(id==1) while(reader->Open_Micro_Chunk()) {
            switch(reader->Cur_Micro_Chunk_Id()) {
            case 2: reader->Read(&self->Flag41,1,nullptr); break;
            case 3: reader->Read(&self->Flag40,1,nullptr); break;
            case 6: { U64 identity=0; good&=static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,self?reinterpret_cast<U64>(&self->Identity):0); break; }
            case 7: reader->Read(&self->Value58,4,nullptr); break;
            default: break;
            }
            reader->Close_Micro_Chunk();
        } else if(id==4) good&=Load_Lua_Value_VO(reader,&self->Value48,context);
        else if(id==5) good&=Load_Lua_Value_VO(reader,&self->Value50,context);
        reader->Close_Chunk();
    }
    return good;
}
REIMPL_REPLACE(0x1406af4e0,leaf::Load_Target_State_VT);
std::uint32_t Load_Path_State_VT(void* object,void* context,void* input) {
    auto* self=static_cast<PathState*>(object); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t good=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) good&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,reader));
        else if(id==1) while(reader->Open_Micro_Chunk()) {
            switch(reader->Cur_Micro_Chunk_Id()) {
            case 2: { U64 identity=0; good&=static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,self?reinterpret_cast<U64>(&self->Identity):0); break; }
            case 3: reader->Read(&self->Value40,4,nullptr); break;
            case 4: reader->Read(&self->Flag44,1,nullptr); break;
            case 5: reader->Read(&self->Flag45,1,nullptr); break;
            default: break;
            }
            reader->Close_Micro_Chunk();
        } else if(id==6) good&=Load_Lua_Value_VO(reader,&self->Value48,context);
        reader->Close_Chunk();
    }
    self->Context=context; return good;
}
REIMPL_REPLACE(0x1406a12f0,leaf::Load_Path_State_VT);
}

namespace {
template<std::uintptr_t Names,std::uintptr_t Count>
bool Dispatch_Events(void* self,Object* object,void* argument) {
    for(I32 index=0;index<*engine::config::Game_Constants_Field<I32,Count>();++index) {
        auto* name=*engine::config::Game_Constants_Field<game_stl::String*,Names>()+index;
        if(!object||!argument) continue;
        if(object->ContainedIndex!=-1) {
            Objects entries{};engine::modes::Install_Vector_Table(&entries,engine::modes::Vector_Kind::Object_Pointers);
            leaf::Append_Contained_Objects_CF(object,&entries,0);
            if(entries.Count>1) { Release_Objects(entries); continue; }
            I32 count=entries.Count;
            for(I32 i=0;i<count;++i) if(entries.Data[i]) {
                if(leaf::Dispatch_Child_Event_VO(self,entries.Data[i],argument,name)) { Release_Objects(entries); return true; }
                count=entries.Count;
            }
            Release_Objects(entries);
        }
        if(object->TransportIndex!=-1) {
            auto* children=static_cast<Objects*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            if(children) for(I32 i=0;i<children->Count;++i)
                if(children->Data[i]&&leaf::Dispatch_Child_Event_VO(self,children->Data[i],argument,name)) return true;
        }
        if(object->Events && (leaf::Dispatch_Named_Event_UP(&object->Events->Dispatcher,name->c_str(),argument,0)&0xff)==1) return true;
    }
    return false;
}
struct SceneNode {
    void** Vtable; std::uint8_t Pad08[8]; SceneNode* Parent; SceneNode** First; SceneNode** Last;
    std::uint8_t Pad28[8]; std::intptr_t TreeItem;
};
static_assert(offsetof(SceneNode,Parent)==0x10);
static_assert(offsetof(SceneNode,First)==0x18);
static_assert(offsetof(SceneNode,Last)==0x20);
static_assert(offsetof(SceneNode,TreeItem)==0x30);
struct SceneWindow { std::uint8_t Pad00[0x38]; HWND Window; };
static_assert(offsetof(SceneWindow,Window)==0x38);
// BroadcasterClass player descriptors, stride 0x1d8, game name at +0x20.
struct Player { std::uint8_t Pad00[0x20]; game_stl::WString Game; std::uint8_t Pad40[0x78]; std::uint32_t State; std::uint8_t Padbc[0x11c]; };
static_assert(offsetof(Player,Game)==0x20);
static_assert(offsetof(Player,State)==0xb8);
static_assert(sizeof(Player)==0x1d8);
struct PlayerVector { void* Vtable; Player* Data; I32 Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(PlayerVector,Data)==8);
static_assert(offsetof(PlayerVector,Count)==0x10);
static_assert(offsetof(PlayerVector,CapacityFlags)==0x14);
struct Broadcaster {
    std::uint8_t Pad00[0xc8]; PlayerVector Players;
    std::uint8_t Pade0[0x18]; PlayerVector Result;
    std::uint8_t Pad110[0x20]; HANDLE Mutex; const char* MutexOwner;
};
static_assert(offsetof(Broadcaster,Players)==0xc8);
static_assert(offsetof(Broadcaster,Result)==0xf8);
static_assert(offsetof(Broadcaster,Mutex)==0x130);
static_assert(offsetof(Broadcaster,MutexOwner)==0x138);
// Path display map keyed by signed object id: hash head +18, buckets +28.
struct DisplayNode { DisplayNode* Next; DisplayNode* Prev; I32 Key; std::uint8_t Pad14[4]; void* Display; };
static_assert(offsetof(DisplayNode,Next)==0);
static_assert(offsetof(DisplayNode,Prev)==8);
static_assert(offsetof(DisplayNode,Key)==0x10);
static_assert(offsetof(DisplayNode,Display)==0x18);
struct DisplayBucket { DisplayNode* First; DisplayNode* Last; };
static_assert(offsetof(DisplayBucket,First)==0);
static_assert(offsetof(DisplayBucket,Last)==8);
struct DisplayOwner { std::uint8_t Pad00[0x18]; DisplayNode* Head; U64 Size; DisplayBucket* Buckets; std::uint8_t Pad30[0x10]; U64 Mask; };
static_assert(offsetof(DisplayOwner,Head)==0x18);
static_assert(offsetof(DisplayOwner,Buckets)==0x28);
static_assert(offsetof(DisplayOwner,Mask)==0x40);
struct ActivePlayer { std::uint8_t Pad00[0x4c]; I32 Index; };
static_assert(offsetof(ActivePlayer,Index)==0x4c);
struct ObjectManager { std::uint8_t Pad00[0x18]; void* Registry; };
static_assert(offsetof(ObjectManager,Registry)==0x18);
struct ObjectIdentity { std::uint8_t Pad00[0x18]; std::uint8_t Identity[0x38]; I32 Key; };
static_assert(offsetof(ObjectIdentity,Identity)==0x18);
static_assert(offsetof(ObjectIdentity,Key)==0x50);
struct MemberNode { MemberNode* Next; MemberNode* Prev; std::uint8_t Pad10[8]; void* Identity; };
static_assert(offsetof(MemberNode,Prev)==8);
static_assert(offsetof(MemberNode,Identity)==0x18);
struct MemberList { std::uint8_t Pad00[8]; MemberNode Head; };
static_assert(offsetof(MemberList,Head)==8);
}
namespace leaf {
bool Dispatch_Primary_Events_VT(void* self,void* object,void* argument) {
    if(statics::Contains_Pointer<0x2d8,0x2e0>(engine::tutorial::Field<std::uint8_t>(0x0),argument)) return 0;
    return Dispatch_Events<0xff8,0x1000>(self,static_cast<Object*>(object),argument);
}
REIMPL_REPLACE(0x1402e5740,leaf::Dispatch_Primary_Events_VT);
bool Dispatch_Secondary_Events_VT(void* self,void* object,void* argument) { return Dispatch_Events<0xfe0,0xfe8>(self,static_cast<Object*>(object),argument); }
REIMPL_REPLACE(0x1402e6b20,leaf::Dispatch_Secondary_Events_VT);

std::uintptr_t Remove_Scene_Node_VT(void* owner,void* object) {
    auto* self=static_cast<SceneNode*>(object);
    // signature from call site 0x14047fc00: rcx and rdx both contain object.
    // SceneClass slot 0 adds a reference (not a deleting destructor).
    using AddRef=void(*)(void*,void*);
    if(self) (*reinterpret_cast<AddRef**>(self))[0](self,self);
    if(self->TreeItem) {
        SendMessageA(static_cast<SceneWindow*>(owner)->Window,0x1101,0,self->TreeItem); self->TreeItem=0;
    }
    Clear_Child_Tree_VL(self);
    auto* parent=self->Parent;
    if(parent) {
        auto** end=parent->Last;
        for(auto** p=parent->First;p!=end;++p) if(*p==self) {
            auto** next=p+1;
            for(;next!=end;++next) {
                auto* old=next[-1]; auto* replacement=*next;
                if(old!=replacement) {
                    // signature from call site 0x14047fc87: rcx=old, rdx=old.
                    if(old) { (*reinterpret_cast<AddRef**>(old))[1](old,old); replacement=*next; }
                    next[-1]=replacement;
                    // signature from call site 0x14047fc99: only rcx is defined.
                    if(replacement) { using Ref=void(*)(void*); (*reinterpret_cast<Ref**>(replacement))[0](replacement); }
                }
            }
            if(p+1!=end) end=parent->Last;
            // signature from call site 0x14047fcb4: only rcx is defined.
            if(end[-1]) { using Ref=void(*)(void*); (*reinterpret_cast<Ref**>(end[-1]))[1](end[-1]); }
            --parent->Last; break;
        }
    }
    SceneClass_Set_Parent_OP(self,nullptr);
    // signature from call site 0x14047fcd1: rcx receiver, other registers volatile.
    using Notify=void(*)(void*); (*reinterpret_cast<Notify**>(self))[9](self);
    // signature from call site 0x14047fce9: tail release, rax forwarded. All
    // integer positions retained per indirect rule 9; volatile leftovers are 0.
    using Release=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    return (*reinterpret_cast<Release**>(self))[1](self,0,0,0);
}
REIMPL_REPLACE(0x14047fbe0,leaf::Remove_Scene_Node_VT);

void* Get_Players_In_Game_VT(void* object,void* input) {
    auto* self=static_cast<Broadcaster*>(object); auto* name=static_cast<game_stl::WString*>(input);
    if(self->Result.Data) {
        if(self->Result.CapacityFlags&0x80000000u) HeapFree(GetProcessHeap(),0,self->Result.Data);
        else Delete_Internet_Player_PC(self->Result.Data,3);
        self->Result.CapacityFlags&=0x80000000u; self->Result.Data=nullptr; self->Result.Count=0;
    }
    if(WaitForSingleObject(self->Mutex,10000)==WAIT_OBJECT_0) self->MutexOwner=reimpl::at<char>(0x14085ecb0);
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<char>(0x14085ecb0),self->MutexOwner?self->MutexOwner:"Unknown");
    for(I32 i=0;i<self->Players.Count;++i) {
        auto* player=self->Players.Data+i;
        if(player->State-1u>=2||player->Game.Size!=name->Size) continue;
        bool same=true;
        for(U64 j=0;j<name->Size;++j) if(player->Game.c_str()[j]!=name->c_str()[j]) { same=false; break; }
        if(!same) continue;
        I32 count=self->Result.Count;
        const auto capacity=static_cast<I32>(self->Result.CapacityFlags<<1)>>1;
        if(count>=capacity) { Resize_Internet_Players_UP(&self->Result,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1); count=self->Result.Count; }
        self->Result.Count=count+1; Assign_Configuration_TR(self->Result.Data+count,player);
    }
    const char* previous=self->MutexOwner; self->MutexOwner=nullptr;
    if(!ReleaseMutex(self->Mutex)) Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",previous);
    game_stl::Tidy(name); return &self->Result;
}
REIMPL_REPLACE(0x140335ae0,leaf::Get_Players_In_Game_VT);

void Update_Path_Displays_VT(void* object) {
    auto* self=static_cast<DisplayOwner*>(object);
    auto* player=static_cast<ActivePlayer*>(Current_Pointer(::players::Primary_Field<void>()));
    if(!player) return;
    auto* registry=(*engine::modes::Manager_Field<ObjectManager*,0x38>())->Registry;
    auto* members=reinterpret_cast<MemberList*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(registry),player->Index));
    if(!members) return;
    for(auto* member=members->Head.Prev;member!=&members->Head;member=member->Prev) if(member->Identity) {
        auto* unit=reinterpret_cast<ObjectIdentity*>(static_cast<std::uint8_t*>(member->Identity)-offsetof(ObjectIdentity,Identity));
        const auto key=static_cast<std::uint32_t>(unit->Key);
        const auto seed=(key^0xdeadbeefu)&0x7fffffffu;
        const auto raw=static_cast<I32>((seed%0x1f31du)*0x41a7u-(seed/0x1f31du)*0xb14u);
        const I32 hash=raw<0?static_cast<I32>(static_cast<std::uint32_t>(raw)+0x7fffffffu):raw;
        auto& bucket=self->Buckets[static_cast<U64>(static_cast<std::int64_t>(hash))&self->Mask];
        auto* node=bucket.Last;
        if(node==self->Head) continue;
        while(node->Key>unit->Key) { if(node==bucket.First) { node=nullptr; break; } node=node->Prev; }
        if(node&&node->Key>=unit->Key&&node!=self->Head) Set_Path_Display_Visible_UV(node->Display,1);
    }
    for(auto* node=self->Head->Next;node!=self->Head;node=node->Next) {
        auto* unit=static_cast<ObjectIdentity*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<ObjectManager*,0x38>())->Registry,static_cast<std::uint32_t>(node->Key)));
        if(unit&&!Value_List_Contains(members,&unit->Identity)) Set_Path_Display_Visible_UV(node->Display,0);
    }
}
REIMPL_REPLACE(0x1405392d0,leaf::Update_Path_Displays_VT);
}

namespace {
struct SortRecord { std::uint32_t Key; float Value; };
static_assert(offsetof(SortRecord,Key)==0);
static_assert(offsetof(SortRecord,Value)==4);
static_assert(sizeof(SortRecord)==8);
struct Partition { SortRecord* First; SortRecord* Last; };
static_assert(offsetof(Partition,First)==0);
static_assert(offsetof(Partition,Last)==8);
// The heap path uses seta (strict ordered >). Insertion uses jb for its
// comparison, so unordered values move just as they do in the machine code.
void Sift_Heap(SortRecord* first,std::int64_t hole,std::int64_t count,SortRecord value) {
    const auto top=hole; const auto bottom=(count-1)>>1;
    while(hole<bottom) {
        auto child=hole*2+2;
        if(first[child-1].Value>first[child].Value) --child;
        first[hole]=first[child]; hole=child;
    }
    if(hole==bottom&&(count&1)==0) { first[hole]=first[count-1]; hole=count-1; }
    while(top<hole) {
        const auto parent=(hole-1)>>1;
        if(!(value.Value>first[parent].Value)) break;
        first[hole]=first[parent]; hole=parent;
    }
    first[hole]=value;
}
}
namespace leaf {
void Sort_Ascending_Values_VT(void* begin,void* end,std::int64_t budget,std::uint8_t unused) {
    auto* first=static_cast<SortRecord*>(begin); auto* last=static_cast<SortRecord*>(end);
    while(last-first>32) {
        if(budget<=0) {
            const auto count=last-first;
            for(auto parent=count>>1;parent>0;) { --parent; const auto value=first[parent]; Sift_Heap(first,parent,count,value); }
            if(count<2) return;
            for(auto* final=last-1;final!=first;--final) {
                const auto value=*final; *final=*first; Sift_Heap(first,0,final-first,value);
            }
            return;
        }
        Partition middle;
        Partition_Ascending_Values_LI(&middle,first,last);
        budget=(budget>>1)+(budget>>2);
        if(middle.First-first<last-middle.Last) {
            Sort_Ascending_Values_VT(first,middle.First,budget,unused); first=middle.Last;
        } else { Sort_Ascending_Values_VT(middle.Last,last,budget,unused); last=middle.First; }
    }
    if(first==last) return;
    for(auto* current=first+1;current!=last;++current) {
        const auto value=*current;
        if(!(value.Value>=first->Value)) {
            std::memmove(first+1,first,static_cast<std::size_t>(current-first)*sizeof(SortRecord)); *first=value;
        } else {
            auto* hole=current;
            while(!(value.Value>=(hole-1)->Value)) { *hole=*(hole-1); --hole; }
            *hole=value;
        }
    }
}
REIMPL_REPLACE(0x14016e840,leaf::Sort_Ascending_Values_VT);
}

namespace {
struct LuaNameNode { LuaNameNode* Next; LuaNameNode* Prev; game_stl::String Name; void* Value; };
static_assert(offsetof(LuaNameNode,Next)==0);
static_assert(offsetof(LuaNameNode,Prev)==8);
static_assert(offsetof(LuaNameNode,Name)==0x10);
static_assert(offsetof(LuaNameNode,Value)==0x30);
static_assert(sizeof(LuaNameNode)==0x38);
struct LuaNameBucket { LuaNameNode* First; LuaNameNode* Last; };
static_assert(offsetof(LuaNameBucket,First)==0);
static_assert(offsetof(LuaNameBucket,Last)==8);
struct LuaNameTable { std::uint32_t Prefix; float Load; LuaNameNode* Head; U64 Count; LuaNameBucket* Buckets; void* Last; void* Capacity; U64 Mask; U64 BucketCount; };
static_assert(offsetof(LuaNameTable,Load)==4);
static_assert(offsetof(LuaNameTable,Head)==8);
static_assert(offsetof(LuaNameTable,Count)==0x10);
static_assert(offsetof(LuaNameTable,Buckets)==0x18);
static_assert(offsetof(LuaNameTable,Mask)==0x30);
static_assert(offsetof(LuaNameTable,BucketCount)==0x38);
struct HashPosition { LuaNameNode* Position; LuaNameNode* Found; };
static_assert(offsetof(HashPosition,Position)==0);
static_assert(offsetof(HashPosition,Found)==8);
float Unsigned_Float(U64 value) {
    if(value<=static_cast<U64>(std::numeric_limits<std::int64_t>::max())) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1))); return half+half;
}
struct NamedText { void* Button; std::uint8_t Pad08[8]; game_stl::String Name; std::uint8_t Pad30[0x40]; };
static_assert(offsetof(NamedText,Button)==0);
static_assert(offsetof(NamedText,Name)==0x10);
static_assert(sizeof(NamedText)==0x70);
struct TextOwner { std::uint8_t Pad00[0x1170]; NamedText** Data; I32 Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(TextOwner,Data)==0x1170);
static_assert(offsetof(TextOwner,Count)==0x1178);
static_assert(offsetof(TextOwner,CapacityFlags)==0x117c);
struct Slice { U64 Object; std::uint32_t Value; std::uint8_t Flag,Pad0d[3]; };
static_assert(sizeof(Slice)==0x10);
struct SliceOwner {
    std::uint8_t Pad00[0x28c0]; game_stl::Vector<Slice> Slices; float Scale; std::uint32_t Flags; void* Object;
    std::uint8_t Pad28e8[0x58]; void** Buttons; I32 ButtonCount;
};
static_assert(offsetof(SliceOwner,Slices)==0x28c0);
static_assert(offsetof(SliceOwner,Scale)==0x28d8);
static_assert(offsetof(SliceOwner,Flags)==0x28dc);
static_assert(offsetof(SliceOwner,Object)==0x28e0);
static_assert(offsetof(SliceOwner,Buttons)==0x2940);
static_assert(offsetof(SliceOwner,ButtonCount)==0x2948);
struct GameMode { std::uint8_t Pad00[0xa0]; std::uint8_t Story[1]; };
static_assert(offsetof(GameMode,Story)==0xa0);
}
namespace leaf {
std::uint32_t Load_Global_Lua_Names_VT(void* input) {return engine::lua::Load_Global_Values(input);}
REIMPL_REPLACE(0x1402563a0,leaf::Load_Global_Lua_Names_VT);

void Remove_Named_Text_VT(void* object,const char* name) {
    if(!name) return;
    auto* self=static_cast<TextOwner*>(object);
    Debug_Printf("Removing text %s, # strings %d\012",name,self->Count);
    I32 nextIndex=self->Count;
    for(I32 index=nextIndex-1;index>=0;--index,--nextIndex) {
        auto* record=self->Data[index];
        // Copy the string with exactly the original rounded capacity.
        game_stl::String text; text.Size=record->Name.Size;
        if(text.Size<16) { text.Capacity=15; std::memcpy(text.Buffer,record->Name.c_str(),16); }
        else {
            text.Capacity=(text.Size|15)>0x7fffffffffffffffull?0x7fffffffffffffffull:(text.Size|15);
            text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(text.Capacity+1));
            std::memcpy(text.Pointer,record->Name.c_str(),static_cast<std::size_t>(text.Size+1));
        }
        if(text.Size==std::strlen(name)&&std::memcmp(text.c_str(),name,static_cast<std::size_t>(text.Size))==0) {
            record=self->Data[index];
            if(record->Button) { Destroy_Text_Button_VM(record->Button); game_stl::Game_Delete(record->Button,0x7e8); }
            record->Button=nullptr; Destroy_Named_Record_LU(record); game_stl::Game_Delete(record,0x70);
            if(index<self->Count) {
                const I32 moving=self->Count-index-1;
                if(moving!=0) {
                    if(self->CapacityFlags&0x80000000u) std::memmove(self->Data+index,self->Data+nextIndex,static_cast<std::size_t>(moving)*8);
                    else if(moving>0) {
                        if(index>nextIndex) for(I32 i=0;i<moving;++i) self->Data[index-1+moving-i]=self->Data[self->Count-1-i];
                        else for(I32 i=0;i<moving;++i) self->Data[index+i]=self->Data[index+i+1];
                    }
                }
                --self->Count;
            }
        }
        game_stl::Tidy(&text);
    }
}
REIMPL_REPLACE(0x1402ff290,leaf::Remove_Named_Text_VT);

void Commit_Slice_VT(void* object,I32 index) {
    if(index<0) return; auto* self=static_cast<SliceOwner*>(object);
    const auto count=self->Slices.Last-self->Slices.First;
    if(index>=static_cast<I32>(count)||!self->Object) return;
    auto* allocation=game_stl::Game_New(0x158);
    void* event=allocation?SpecialAbilityEvent_Construct_QE(allocation):nullptr;
    reimpl::original<void(*)(void*,const void*,std::uint8_t,std::uint32_t,float,void*)>(0x1404b5480)(event,self->Slices.First+index,count==1,self->Flags,self->Scale,self->Object);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    auto* mode=*engine::modes::Manager_Field<GameMode*,0x38>(); Post_Generic_Story_Trigger_UR(mode->Story,"slice");
    if(!self->Object) return;
    void* gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x242));
    if(!gadget) return;
    // signature from call sites 0x1403e4550/455c: rcx gadget, dl=1;
    // r8 is only the dispatch table scratch, so is not an argument.
    using Flag=void(*)(void*,std::uint8_t);
    (*reinterpret_cast<Flag**>(gadget))[15](gadget,1);
    (*reinterpret_cast<Flag**>(gadget))[16](gadget,1);
    for(I32 i=0;i<self->ButtonCount;++i) if(self->Buttons[i]) { Destroy_Text_Button_VM(self->Buttons[i]); game_stl::Game_Delete(self->Buttons[i],0x7e8); }
    self->ButtonCount=0;
    const auto* last=self->Slices.Last;
    for(auto* item=self->Slices.First;item!=last;++item) Clear_Qword_Pair_RV(item);
    self->Slices.Last=self->Slices.First; self->Scale=0; self->Object=nullptr; self->Flags=0x3fffff;
    for(I32 id=0x35b;id<=0x364;++id) {
        gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
        if(gadget) { Set_Pointer_Slot_RX(gadget,nullptr,0); Set_Pointer_Slot_RX(gadget,reinterpret_cast<void*>(~std::uintptr_t{0}),1); }
    }
}
REIMPL_REPLACE(0x1403e4450,leaf::Commit_Slice_VT);
}

namespace {
struct Particle { std::int16_t Vertex,ColorIndex; float Scale,X,Y,Z; std::uint32_t Color; float Distance; };
static_assert(offsetof(Particle,Vertex)==0);
static_assert(offsetof(Particle,ColorIndex)==2);
static_assert(offsetof(Particle,Scale)==4);
static_assert(offsetof(Particle,X)==8);
static_assert(offsetof(Particle,Y)==0xc);
static_assert(offsetof(Particle,Z)==0x10);
static_assert(offsetof(Particle,Color)==0x14);
static_assert(offsetof(Particle,Distance)==0x18);
static_assert(sizeof(Particle)==0x1c);
struct ParticleType { std::uint8_t Pad00[0x418]; std::uint32_t Kind; std::uint8_t Pad41c[0x454]; I32 Vertices; std::uint8_t Pad874[8]; std::uint8_t Sort; };
static_assert(offsetof(ParticleType,Kind)==0x418);
static_assert(offsetof(ParticleType,Vertices)==0x870);
static_assert(offsetof(ParticleType,Sort)==0x87c);
struct UV { std::uint32_t U,V; };
static_assert(sizeof(UV)==8);
struct ParticleOwner { std::uint8_t Pad00[0x118]; ParticleType* Type; std::uint8_t Pad120[0x150]; game_stl::Vector<Particle> Particles; UV* Coordinates; };
static_assert(offsetof(ParticleOwner,Type)==0x118);
static_assert(offsetof(ParticleOwner,Particles)==0x270);
static_assert(offsetof(ParticleOwner,Coordinates)==0x288);
struct CameraMatrix { float Values[12]; };
static_assert(sizeof(CameraMatrix)==0x30);
struct ParticleVertex { float X,Y,Z; std::uint32_t Color,U,V; };
static_assert(offsetof(ParticleVertex,X)==0);
static_assert(offsetof(ParticleVertex,Y)==4);
static_assert(offsetof(ParticleVertex,Z)==8);
static_assert(offsetof(ParticleVertex,Color)==0xc);
static_assert(offsetof(ParticleVertex,U)==0x10);
static_assert(offsetof(ParticleVertex,V)==0x14);
static_assert(sizeof(ParticleVertex)==0x18);
struct ParticleStat { float Count; std::uint8_t Pad04[0x2c]; };
static_assert(offsetof(ParticleStat,Count)==0);
static_assert(sizeof(ParticleStat)==0x30);
struct ColorRGB { std::uint8_t R,G,B; };
static_assert(sizeof(ColorRGB)==3);

}
namespace leaf {
void Write_Particle_Vertices_VT(void* object,const void* camera,void* destination) {
    auto* self=static_cast<ParticleOwner*>(object); auto* output=static_cast<ParticleVertex*>(destination);
    auto& stat=engine::graphics::Statistics_Field<ParticleStat,40>()[*engine::graphics::Statistics_Field<I32,0>()];
    stat.Count=stat.Count+static_cast<float>(static_cast<I32>(self->Particles.Last-self->Particles.First));
    // RIP constants 0x140800820/830/840 are the identity 3x4 matrix.
    const std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
    Set_Matrix_And_Enable_SQ(identity);
    game_stl::Vector<Particle> sorted{nullptr,nullptr,nullptr};
    const auto count=static_cast<std::uint32_t>(self->Particles.Last-self->Particles.First);
    if(self->Type->Sort && self->Type->Kind<=5 && ((0x25u>>self->Type->Kind)&1)) {
        const auto* matrix=*static_cast<const CameraMatrix* const*>(camera);
        const float x=matrix->Values[3],y=matrix->Values[7],z=matrix->Values[11];
        if(count) {
            Reserve_Records28_QI(&sorted,count);
            for(std::uint32_t i=0;i<count;++i) {
                if(i+1<count) Prefetch_If_Enabled_RX(self->Particles.First+i+1);
                auto* particle=self->Particles.First+i;
                const float dx=particle->X-x,dy=particle->Y-y,dz=particle->Z-z;
                particle->Distance=(dy*dy+dx*dx)+dz*dz;
                if(sorted.Last==sorted.End) Insert_Record28_SY(&sorted,sorted.Last,particle);
                else { *sorted.Last=*particle; ++sorted.Last; }
            }
        }
        // The byte at original entry rsp+8 is an empty comparator tag only;
        // Sort_Keyed_Records_VM and Assign_Records28_SL do not inspect it.
        Sort_Keyed_Records_VM(sorted.First,sorted.Last,sorted.Last-sorted.First,0);
        Assign_Records28_SL(&self->Particles,sorted.First,sorted.Last);
    }
    auto* coordinates=self->Coordinates;
    const bool recolor=self->Type->Kind==0xb&&Check_Global_Kind_SG(0xb);
    for(std::uint32_t i=0;i<count;++i) {
        if(i+2<count) { Prefetch_If_Enabled_RX(self->Particles.First+i+1); Prefetch_If_Enabled_RX(self->Particles.First+i+2); }
        for(I32 vertex=0;vertex<self->Type->Vertices;++vertex) {
            float position[4]; // rsp+28 through next local rsp+38: 0x10 bytes.
            Read_Transformed_Vertex_KO(self,static_cast<I32>(self->Particles.First[i].Vertex)+vertex,position);
            const auto* particle=self->Particles.First+i;
            const float x=position[0]*particle->Scale+particle->X;
            const float y=position[1]*particle->Scale+particle->Y;
            const float z=position[2]*particle->Scale+particle->Z;
            std::uint32_t color=particle->Color;
            if(recolor) { const auto c=engine::graphics::Particle_Color_Table<ColorRGB>()[particle->ColorIndex]; color=(color&0xff000000u)|(static_cast<std::uint32_t>(c.R)<<16)|(static_cast<std::uint32_t>(c.G)<<8)|c.B; }
            output->X=x; output->Y=y; output->Z=z; output->Color=color;
            output->U=coordinates->U; output->V=coordinates->V; ++coordinates; ++output;
        }
    }
    if(sorted.First) game_stl::Free_Storage(&sorted);
}
REIMPL_REPLACE(0x140170130,leaf::Write_Particle_Vertices_VT);

}
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/gameobject/go_c/go_c.hpp"
namespace {
// GUIDataPackClass and GameObjectClass fields read by 1403e2cf0.
struct SelectionGUI { std::uint8_t Pad00[8]; I32 Index; std::uint8_t Pad0c[0x25]; std::uint8_t Hidden,Notify; };
static_assert(offsetof(SelectionGUI,Index)==8);
static_assert(offsetof(SelectionGUI,Hidden)==0x31);
static_assert(offsetof(SelectionGUI,Notify)==0x32);
struct SelectionObject {
    std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x15c]; SelectionGUI* GUI;
    std::uint8_t Pad1b8[0xe0]; void* Type; std::uint8_t Pad2a0[0x10]; void* Parent;
    std::uint8_t Pad2b8[0x7f]; std::int8_t Transport; std::uint8_t Pad338[0x68]; std::uint8_t Flags;
};
static_assert(offsetof(SelectionObject,Id)==0x50);
static_assert(offsetof(SelectionObject,GUI)==0x1b0);
static_assert(offsetof(SelectionObject,Type)==0x298);
static_assert(offsetof(SelectionObject,Parent)==0x2b0);
static_assert(offsetof(SelectionObject,Transport)==0x337);
static_assert(offsetof(SelectionObject,Flags)==0x3a0);
struct SelectionState { std::uint8_t Pad00[8]; void* Selected[3]; std::uint8_t Pad20[0x18]; I32 Current[3]; };
static_assert(offsetof(SelectionState,Selected)==8);
static_assert(offsetof(SelectionState,Current)==0x38);
struct SelectionControl { void** Vtable; std::uint8_t Pad08[0xb0]; void* Table; };
static_assert(offsetof(SelectionControl,Vtable)==0);
static_assert(offsetof(SelectionControl,Table)==0xb8);
struct SelectionOwner { std::uint8_t Pad00[0xdf0]; SelectionState* State; std::uint8_t Paddf8[0x1358]; SelectionControl* Control; std::uint8_t Pad2158[8]; void* Mode; };
static_assert(offsetof(SelectionOwner,State)==0xdf0);
static_assert(offsetof(SelectionOwner,Control)==0x2150);
static_assert(offsetof(SelectionOwner,Mode)==0x2160);
struct SelectionPlayer { std::uint8_t Pad00[4]; I32 Owner; };
static_assert(offsetof(SelectionPlayer,Owner)==4);
struct SelectionNode { statics::TreeNodeLayout Links; std::uintptr_t Key; SelectionObject* Object; I32 Count; std::uint8_t Pad34[4]; };
static_assert(offsetof(SelectionNode,Links)==0);
static_assert(offsetof(SelectionNode,Key)==0x20);
static_assert(offsetof(SelectionNode,Object)==0x28);
static_assert(offsetof(SelectionNode,Count)==0x30);
static_assert(sizeof(SelectionNode)==0x38);
struct SelectionMap { SelectionNode* Head; U64 Count; };
static_assert(offsetof(SelectionMap,Head)==0);
static_assert(offsetof(SelectionMap,Count)==8);
struct SelectionLocation { statics::TreeNodeLayout* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(SelectionLocation,Parent)==0);
static_assert(offsetof(SelectionLocation,Left)==8);
SelectionNode* Selection_Find(SelectionMap& map,std::uintptr_t key) {
    auto* result=map.Head; auto* node=reinterpret_cast<SelectionNode*>(map.Head->Links.Parent);
    while(!node->Links.IsNil) { if(node->Key<key) node=reinterpret_cast<SelectionNode*>(node->Links.Right); else { result=node; node=reinterpret_cast<SelectionNode*>(node->Links.Left); } }
    return result==map.Head || key<result->Key?map.Head:result;
}
SelectionNode* Selection_Value(SelectionMap& map,std::uintptr_t key) {
    auto* node=reinterpret_cast<SelectionNode*>(map.Head->Links.Parent); auto* bound=map.Head;
    SelectionLocation location{&node->Links,0,0};
    while(!node->Links.IsNil) { location.Parent=&node->Links; location.Left=key<=node->Key; if(location.Left) { bound=node; node=reinterpret_cast<SelectionNode*>(node->Links.Left); } else node=reinterpret_cast<SelectionNode*>(node->Links.Right); }
    if(bound!=map.Head && !(key<bound->Key)) return bound;
    if(map.Count==0x492492492492492ULL) leaf::Throw_Vector_Too_Long_RZ();
    auto* value=static_cast<SelectionNode*>(game_stl::Game_New(0x38));
    value->Key=key; value->Object=nullptr; value->Count=0; std::memset(value->Pad34,0,4);
    value->Links.Left=&map.Head->Links; value->Links.Parent=&map.Head->Links; value->Links.Right=&map.Head->Links; value->Links.Color=0; value->Links.IsNil=0;
    return static_cast<SelectionNode*>(leaf::Insert_Tree_Node_QI(&map,&location,value));
}
void Selection_Clear(SelectionMap& map) {
    auto* node=map.Head->Links.Parent;
    while(!node->IsNil) { statics::Erase_Tree_Trivial<0x38>(&map,&map,node->Right); auto* next=node->Left; game_stl::Game_Delete(node,0x38); node=next; }
    map.Head->Links.Parent=&map.Head->Links; map.Head->Links.Left=&map.Head->Links; map.Head->Links.Right=&map.Head->Links; map.Count=0;
}
SelectionNode* Selection_Next(SelectionNode* value) {
    auto* node=&value->Links;
    if(!node->Right->IsNil) { node=node->Right; while(!node->Left->IsNil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->IsNil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return reinterpret_cast<SelectionNode*>(node);
}
I32 Selection_Index(SelectionObject* object) { return object->GUI?object->GUI->Index:-1; }
void Selection_Post(SelectionObject* object,I32 index) {
    void* memory=game_stl::Game_New(0x50); void* event=memory?leaf::Construct_SetGuiIndex_Event(memory):nullptr;
    leaf::Set_Dword_Pair_RV(event,object->Id,static_cast<std::uint32_t>(index)); leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
void Selection_Release(Objects& objects) {
    if(objects.Data) { if(objects.CapacityFlags&0x80000000u) HeapFree(GetProcessHeap(),0,objects.Data); else game_stl::Game_Delete(objects.Data,0); objects.Data=nullptr; objects.Count=0; objects.CapacityFlags&=0x80000000u; }
}
template<std::size_t Slot,class... Args> void Selection_Call(void* widget,Args... args) { using Fn=void(*)(void*,Args...); (*static_cast<Fn**>(widget))[Slot](widget,args...); }
void* Selection_Widget(I32 id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
I32 Selection_Slots(I32 id) { return Owned_Named_Category_Count(id); }
}
namespace leaf {
void Refresh_Contained_Controls_VT(void* self) {
    auto* owner=static_cast<SelectionOwner*>(self);
    SelectionMap map{static_cast<SelectionNode*>(game_stl::Game_New(0x38)),0};
    map.Head->Links.Left=&map.Head->Links; map.Head->Links.Parent=&map.Head->Links; map.Head->Links.Right=&map.Head->Links; map.Head->Links.Color=1; map.Head->Links.IsNil=1;
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Objects objects{}; engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    if(owner->State) for(I32 group=0;group<3;++group) {
        auto* bases=engine::ui::Contained_Widget_Bases; const auto slots=Selection_Slots(bases[group]); I32 output=0;
        for(I32 i=0;i<slots;++i) if(void* widget=Selection_Widget(bases[group]+i)) {
            Set_Pointer_Slot_RX(widget,nullptr,0);
            // Signatures from call sites 1403e2dde..1403e2e7d: rcx receiver,
            // edx/r8d/r9d zeros, except r8b=1 at 2e1d and dl=1 at 2e7d.
            if(!owner->Mode) Selection_Call<15>(widget,std::uint8_t{1});
            else {
                Selection_Call<15>(widget,std::uint32_t{0}); Selection_Call<16>(widget,std::uint32_t{0});
                Selection_Call<20>(widget,std::uint32_t{0},std::uint32_t{0}); Selection_Call<22>(widget,std::uint32_t{0});
                Selection_Call<41>(widget,std::uint32_t{0},std::uint8_t{1},std::uint32_t{0});
                Selection_Call<41>(widget,std::uint32_t{0},std::uint32_t{0},std::uint32_t{0}); Selection_Call<27>(widget,std::uint32_t{0});
                reimpl::original<void(*)(void*,void*)>(0x1403534a0)(widget,nullptr);
                // signature from call site 1403e2e62: rcx widget, rdx accessor result; saved vtable.
                using Set=void(*)(void*,const char*); auto set=(*static_cast<Set**>(widget))[23];
                const auto* text=reimpl::original<const char*(*)(void*,I32)>(0x14034c5e0)(widget,0); set(widget,text);
                Set_Pointer_Slot_RX(widget,nullptr,0);
            }
        }
        if(void* widget=Selection_Widget(bases[group]-1)) {
            // Signatures from call sites 1403e2eb2/2ec1/2ed0/2edf/2eea:
            // rcx widget, edx=0 (dl=1 at 2eea), r8d=0 only at 2eb2.
            Selection_Call<20>(widget,std::uint32_t{0},std::uint32_t{0}); Selection_Call<27>(widget,std::uint32_t{0});
            Selection_Call<26>(widget,std::uint32_t{0}); Selection_Call<15>(widget,std::uint32_t{0}); Selection_Call<16>(widget,std::uint8_t{1});
            // signature from call site 1403e2f03: rcx widget, rdx accessor result.
            using Set=void(*)(void*,const char*); auto set=(*static_cast<Set**>(widget))[22];
            const auto* text=reimpl::original<const char*(*)(void*,I32)>(0x14034be00)(widget,0); set(widget,text); Set_Pointer_Slot_RX(widget,nullptr,0);
        }
        SelectionObject* special=nullptr; I32 origin=0;
        auto collect=[&](void* parent,bool first)->bool {
            Append_Contained_Objects_CF(parent,&objects,1); if(!first) origin=bases[group]; I32 added=0;
            for(I32 i=0;i<objects.Count;++i) {
                auto* object=reinterpret_cast<SelectionObject*>(objects.Data[i]);
                if((object->Flags&2) || object->Parent!=parent || (object->GUI && object->GUI->Hidden)) continue;
                const auto key=reinterpret_cast<std::uintptr_t>(Tail_To_1403973b0_If_Nonnull(self,object)); auto index=Selection_Index(object);
                if(index==*engine::config::Game_Constants_Field<I32,0x120b0>()) {
                    if(!special) { special=object; continue; }
                    if(*engine::config::Game_Constants_Field<I32,0x120b0>()==-1 || (object->GUI && object->GUI->Notify)) Selection_Post(object,-1);
                    gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),-1); index=-1;
                }
                auto* node=Selection_Find(map,key);
                if(node==map.Head) {
                    Selection_Value(map,key)->Count=1; Selection_Value(map,key)->Object=object;
                    if(++added>=slots) return false;
                } else {
                    ++node->Count;
                    if(index!=*engine::config::Game_Constants_Field<I32,0x120b0>()) {
                        const auto previous=Selection_Index(node->Object); node->Object=object;
                        if(first) reimpl::original<void(*)(void*,void*,I32)>(0x1403df5a0)(self,object,previous);
                        else {
                            if(previous==*engine::config::Game_Constants_Field<I32,0x120b0>() || (object->GUI && object->GUI->Notify)) Selection_Post(object,previous);
                            gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),previous);
                        }
                    }
                }
            }
            return true;
        };
        if(group==0) {
            Objects parents{}; engine::modes::Install_Vector_Table(&parents,engine::modes::Vector_Kind::Object_Pointers);
            // signature from call site 1403e3530: rcx control, edx=3; rax consumed as pointer.
            using Get=void*(*)(void*,std::uint32_t); void* behavior=(*reinterpret_cast<Get**>(owner->Control))[2](owner->Control,3);
            Collect_Objects_By_Tag_BU(behavior,owner->Control,0,&parents);
            for(I32 p=0;p<parents.Count;++p) {
                if(static_cast<SelectionPlayer*>(Get_Cached_Owner_Value_KR(parents.Data[p]))->Owner!=player) continue;
                if(collect(parents.Data[p],true)) Assign_GUI_Grid_Recursive_VN(self,&map,&objects,slots,0x79,0);
            }
            output=Create_Selection_Controls_PL(self,&map,bases[group],1,special); Release_Objects(parents);
        } else {
            void* parent=owner->State->Selected[group]; Selection_Clear(map);
            if(parent) {
                if(collect(parent,false) && origin!=0x3c6) Assign_GUI_Grid_Recursive_VN(self,&map,&objects,slots,origin,0);
                const auto base=bases[group]; const auto available=Selection_Slots(base);
                auto* control=owner->Control;
                if(control->Table && !Object_Is_Visible_To_Owner_BU(control,-1)) Flag_Bit16_With_Entry_Check_Entry(control,-1);
                (+[](void*, std::int32_t) -> bool { return ::folded::Return_True(); })(owner->Control,-1);
                for(auto* node=reinterpret_cast<SelectionNode*>(map.Head->Links.Left);node!=map.Head;node=Selection_Next(node)) {
                    auto* object=node->Object; const auto index=Selection_Index(object); output=index==-1?0:index;
                    if(output>=available) continue;
                    const auto key=node->Key; const auto count=node->Count; Has_Super_Category_NF(object->Type);
                    reimpl::original<void(*)(void*,I32,std::uintptr_t,std::uintptr_t,I32,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,output+base,reinterpret_cast<std::uintptr_t>(object),key,count,1,1,0);
                    void* widget=Selection_Widget(output+base);
                    // signature from call site 1403e3411: rcx widget, rdx null or returned text; saved vtable.
                    using Set=void(*)(void*,const char*); auto set=(*static_cast<Set**>(widget))[22]; const char* text=nullptr;
                    if(object->Transport!=-1) text=reimpl::original<const char*(*)(void*,I32)>(0x14034be00)(widget,0); set(widget,text);
                }
                if(special) {
                    void* type=GameObject_Get_Effective_Type_OV(special);
                    reimpl::original<void(*)(void*,I32,std::uintptr_t,std::uintptr_t,I32,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,base-1,reinterpret_cast<std::uintptr_t>(special),reinterpret_cast<std::uintptr_t>(type),1,1,1,1);
                }
            }
        }
        owner->State->Current[group]=bases[group]+output; Selection_Release(objects);
    }
    Release_Objects(objects); Selection_Clear(map); game_stl::Game_Delete(map.Head,0x38);
}
REIMPL_REPLACE(0x1403e2cf0,leaf::Refresh_Contained_Controls_VT);
}
