#include "game/ui/contained_widget_slots.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

#include "game/core/folded_stubs.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/render/visibility_prefixes.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/production/faction_factors.hpp"
#include <limits>
#include "game/leaf/leaf_jo/leaf_api_jo.hpp"
#include "game/lua/script/map_value.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/raster_font.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>

namespace {
// Original names unknown. These layouts follow the member accesses in the
// assigned routines; game-owned STL storage always uses the game's allocator.
struct Tree_Node_VS { Tree_Node_VS* Left; Tree_Node_VS* Parent; Tree_Node_VS* Right; std::uint8_t Color; std::uint8_t Nil; };
static_assert(offsetof(Tree_Node_VS, Parent)==8);
static_assert(offsetof(Tree_Node_VS, Nil)==0x19);
struct Tree_Owner_VS { void* Vtable; std::uint8_t Pad08[8]; Tree_Node_VS* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_Owner_VS, Head)==0x10);
struct Waypoints_VS { std::int32_t Index; std::uint8_t Pad04[4]; game_stl::Vector<float> Triples; game_stl::Vector<void*> Points; game_stl::Vector<void*> Pairs; std::uint32_t Count; std::uint8_t Active; };
static_assert(offsetof(Waypoints_VS, Triples)==8);
static_assert(offsetof(Waypoints_VS, Points)==0x20);
static_assert(offsetof(Waypoints_VS, Pairs)==0x38);
static_assert(offsetof(Waypoints_VS, Count)==0x50);
static_assert(offsetof(Waypoints_VS, Active)==0x54);
struct Configuration_VS { std::uint8_t Pad00[0xe0]; game_stl::String Result; game_stl::String Filename; };
static_assert(offsetof(Configuration_VS, Result)==0xe0);
static_assert(offsetof(Configuration_VS, Filename)==0x100);
struct Type_Link_VS { void* Data; Type_Link_VS* Next; };
static_assert(offsetof(Type_Link_VS, Next)==8);
struct Visibility_VS { std::uint8_t Pad00[0x20]; std::uint32_t States[10]; void* Object; };
static_assert(offsetof(Visibility_VS, States)==0x20);
static_assert(offsetof(Visibility_VS, Object)==0x48);
struct Patch_Bounds_VS { std::int32_t Values[2]; std::int32_t First; std::int32_t Last; float Scale; };
static_assert(offsetof(Patch_Bounds_VS, First)==8);
static_assert(offsetof(Patch_Bounds_VS, Last)==0xc);
static_assert(offsetof(Patch_Bounds_VS, Scale)==0x10);
struct Patch_Tree_VS { std::uint8_t Pad00[0x1c]; std::uint32_t Plane; float Normal[2]; float Split; std::uint8_t Pad2c[4]; void* Upper; void* Lower; };
static_assert(offsetof(Patch_Tree_VS, Plane)==0x1c);
static_assert(offsetof(Patch_Tree_VS, Normal)==0x20);
static_assert(offsetof(Patch_Tree_VS, Split)==0x28);
static_assert(offsetof(Patch_Tree_VS, Upper)==0x30);
static_assert(offsetof(Patch_Tree_VS, Lower)==0x38);
struct Cost_Type_VS { std::uint8_t Pad00[0x86c]; std::uint32_t Base_Cost; std::uint8_t Pad870[0x24]; std::uint32_t Modifier_Count; };
static_assert(offsetof(Cost_Type_VS, Base_Cost)==0x86c);
static_assert(offsetof(Cost_Type_VS, Modifier_Count)==0x894);
struct Cost_Object_VS { std::uint8_t Pad00[0x58]; std::uint32_t Owner_Id; std::uint8_t Pad5c[0x74]; void* Modifiers; };
static_assert(offsetof(Cost_Object_VS, Owner_Id)==0x58);
static_assert(offsetof(Cost_Object_VS, Modifiers)==0xd0);
struct Player_Type_VS { std::uint8_t Pad00[0x68]; void* Type; };
static_assert(offsetof(Player_Type_VS, Type)==0x68);
struct Cost_Player_Type_VS { std::uint8_t Pad00[0x10b]; std::uint8_t Disabled; };
static_assert(offsetof(Cost_Player_Type_VS, Disabled)==0x10b);
struct Binding_Node_VS { Binding_Node_VS* Next; Binding_Node_VS* Previous; std::uint32_t Id; std::uint8_t Pad14[4]; void* Value; };
static_assert(offsetof(Binding_Node_VS, Next)==0);
static_assert(offsetof(Binding_Node_VS, Id)==0x10);
static_assert(offsetof(Binding_Node_VS, Value)==0x18);
struct Binding_Value_VS { std::uint8_t Pad00[0x10]; Binding_Node_VS* Head; std::uint64_t Count; std::uint8_t Pad20[0x28]; double Value; std::int32_t Timestamp; };
static_assert(offsetof(Binding_Value_VS, Head)==0x10);
static_assert(offsetof(Binding_Value_VS, Count)==0x18);
static_assert(offsetof(Binding_Value_VS, Value)==0x48);
static_assert(offsetof(Binding_Value_VS, Timestamp)==0x50);
void Print_String_VS(game_stl::String* text) {
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),text);
}
void Print_Constant_VS(std::uintptr_t text_va,std::uint64_t length) {
    game_stl::String text;
    text.Size=length;
    if(length>15) { text.Capacity=31; text.Pointer=static_cast<char*>(game_stl::Game_New(32)); std::memcpy(text.Pointer,reimpl::at<char>(text_va),length+1); }
    else { text.Capacity=15; std::memcpy(text.Buffer,reimpl::at<char>(text_va),length+1); }
    Print_String_VS(&text);
    game_stl::Tidy(&text);
}
void Print_Number_VS(char* buffer,std::uintptr_t prefix_va,std::uint64_t prefix_length) {
    game_stl::String text;
    text.Size=prefix_length; text.Capacity=15;
    // The original zeroes the first qword before storing either short prefix.
    std::memset(text.Buffer,0,8);
    std::memcpy(text.Buffer,reimpl::at<char>(prefix_va),prefix_length+1);
    const auto length=static_cast<std::uint64_t>(std::strlen(buffer));
    game_stl::String* result=&text;
    if(length<=15-prefix_length) { text.Size+=length; std::memmove(text.Buffer+prefix_length,buffer,length); text.Buffer[text.Size]=0; }
    else result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&text,length,0,buffer,length));
    game_stl::String moved=*result;
    game_stl::Construct_Empty(result);
    Print_String_VS(&moved);
    game_stl::Tidy(&moved);
    game_stl::Tidy(&text);
}
template<std::uintptr_t Buffer, class Print>
void Print_Bindings_VS(void* owner,void* input,Print print) {
    auto* value=static_cast<Binding_Value_VS*>(input);
    // RIP targets in all three instantiations: separator 8b4100, heading
    // 8b4118, empty 8b4130, Age 8b4140, Value 8b4148, format 803a5c.
    Print_Constant_VS(0x1408b4100,20);
    Print_Constant_VS(0x1408b4118,20);
    if(value->Count==0) Print_Constant_VS(0x1408b4130,13);
    else for(auto* node=value->Head->Next;node!=value->Head;node=node->Next) if(node->Value) print(owner,node->Id,node->Value);
    auto* buffer=reimpl::at<char>(Buffer);
    const auto age=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(value->Timestamp));
    const float seconds=static_cast<float>(age)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",static_cast<double>(seconds));
    Print_Number_VS(buffer,0x1408b4140,5);
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Value);
    Print_Number_VS(buffer,0x1408b4148,7);
    Print_Constant_VS(0x1408b4100,20);
}
} // namespace

namespace {
static_assert(offsetof(Tree_Node_VS, Left)==0x0);
static_assert(offsetof(Tree_Node_VS, Right)==0x10);
static_assert(offsetof(Tree_Node_VS, Color)==0x18);
static_assert(offsetof(Tree_Owner_VS, Vtable)==0x0);
static_assert(offsetof(Tree_Owner_VS, Size)==0x18);
static_assert(offsetof(Waypoints_VS, Index)==0x0);
static_assert(offsetof(Type_Link_VS, Data)==0x0);
static_assert(offsetof(Patch_Bounds_VS, Values)==0x0);
static_assert(offsetof(Binding_Node_VS, Previous)==0x8);
}

namespace leaf {
void* RefCount_Tree_Delete_VS(void* self,std::uint32_t flags) {return engine::lua::Delete_Map_Value(self,flags);}
REIMPL_REPLACE(0x140242c20,leaf::RefCount_Tree_Delete_VS);
void Set_Visibility_State_VS(void* self,std::int32_t index,std::uint8_t visible) {
    auto* holder=static_cast<Visibility_VS*>(self);
    void* object=holder->Object;
    if(!object) return;
    // signature from call site 140265b0d: rcx is receiver; no other defined argument.
    using Get_Type=Type_Link_VS*(*)(void*);
    auto* type=(*static_cast<Get_Type**>(object))[4](object);
    for(;type;type=type->Next) if(type==engine::graphics::Hierarchy_Type<Type_Link_VS>()) {
        Set_Resource_Prefix_Visibility_VN(object,engine::graphics::Visibility_Prefix(index),visible);
        holder->States[index]=(static_cast<std::uint32_t>(visible)^1)+1;
        return;
    }
}
REIMPL_REPLACE(0x140265ae0,leaf::Set_Visibility_State_VS);
void* Get_Configuration_Result_VS(void* self,const void* filename) {
    self=events::Resolve_Scheduled_Instance(self);
    auto* object=static_cast<Configuration_VS*>(self);
    auto* name=static_cast<const game_stl::String*>(filename);
    if(name->Size && (object->Filename.Size!=name->Size || std::memcmp(object->Filename.c_str(),name->c_str(),object->Filename.Size)!=0)) {
        Assign_String_TA(&object->Result,"",0);
        Read_Configuration_UZ(self,filename,1,0);
        if(&object->Filename!=name) Assign_String_TA(&object->Filename,name->c_str(),name->Size);
    }
    return &object->Result;
}
REIMPL_REPLACE(0x1402c0f30,leaf::Get_Configuration_Result_VS);
void* Destroy_Waypoints_VS(void* self,std::uint32_t flags) {return engine::modes::tracking::Delete_Path(self,flags);}
REIMPL_REPLACE(0x140537c60,leaf::Destroy_Waypoints_VS);
void* Split_Patch_Tree_VS(void* self,const void* bounds) {
    auto* object=static_cast<Patch_Tree_VS*>(self);
    auto* input=static_cast<const Patch_Bounds_VS*>(bounds);
    const auto difference=static_cast<std::int32_t>(static_cast<std::uint32_t>(input->Last)-static_cast<std::uint32_t>(input->First));
    const auto middle=static_cast<std::int32_t>(static_cast<std::uint32_t>(input->First)+static_cast<std::uint32_t>(difference/2));
    object->Plane=0; object->Normal[0]=1.0f; object->Normal[1]=0.0f;
    object->Split=static_cast<float>(middle)*input->Scale;
    Patch_Bounds_VS lower=*input; lower.Last=middle;
    void* memory=game_stl::Game_New(0x40);
    void* result=memory?Construct_Patch_Tree_VM(memory,reinterpret_cast<const std::int32_t*>(&lower)):nullptr;
    object->Lower=result;
    Patch_Bounds_VS upper=*input; upper.First=middle;
    memory=game_stl::Game_New(0x40);
    result=memory?Construct_Patch_Tree_VM(memory,reinterpret_cast<const std::int32_t*>(&upper)):nullptr;
    object->Upper=result;
    return result; // rax is the second constructor's result on both exits.
}
REIMPL_REPLACE(0x1401ba390,leaf::Split_Patch_Tree_VS);
std::uint32_t Get_Type_Cost_VS(void* self,void* object) {
    if(object) {
        // signature from call site 1403711e0: rcx receiver, edx=6; rax read as pointer.
        using Get_Behavior=void*(*)(void*,std::uint32_t);
        void* behavior=(*static_cast<Get_Behavior**>(object))[2](object,6);
        if(behavior) {
            float cost=Calculate_Type_Cost_VS(behavior,self,object);
            if(cost>0.0f && cost<1.0f) cost=1.0f;
            return static_cast<std::uint32_t>(Round_Float_To_Int(cost));
        }
    }
    return static_cast<Cost_Type_VS*>(self)->Base_Cost;
}
REIMPL_REPLACE(0x1403711c0,leaf::Get_Type_Cost_VS);
float Calculate_Type_Cost_VS(void*,void* type,void* object) {
    if(!type) return (std::numeric_limits<float>::max)(); // checked FLT_MAX bytes.
    const auto cost=static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr));
    const float one=(1.0f);
    float factor=one;
    auto* target=static_cast<Cost_Object_VS*>(object);
    if(target && target->Modifiers) factor=Calculate_Modifier_Complement_TU(target->Modifiers,object,reinterpret_cast<std::uint64_t>(type));
    float player_factor=one;
    const bool special=Target_Field_2f4_Not_Minus_One(object);
    auto* player=static_cast<Player_Type_VS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<std::int32_t>(target->Owner_Id)));
    if(player && player->Type && !static_cast<Cost_Player_Type_VS*>(player->Type)->Disabled)
        player_factor=engine::production::Faction_Cost_Factor(player->Type,special?1:0);
    float final_factor=one;
    if(static_cast<Cost_Type_VS*>(type)->Modifier_Count>0) {
        player=static_cast<Player_Type_VS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<std::int32_t>(target->Owner_Id)));
        if(player) final_factor=Evaluate_Float_Modifiers_NT(player);
    }
    return ((factor*static_cast<float>(cost))*player_factor)*final_factor;
}
REIMPL_REPLACE(0x140400240,leaf::Calculate_Type_Cost_VS);
void Print_Script_Bindings_VS(void* self,void* value) { Print_Bindings_VS<0x140b39c90>(self,value,[](void* owner,std::uint32_t id,void* input){ reimpl::original<void(*)(std::uintptr_t,std::uint32_t,void*)>(0x1406611a0)(reinterpret_cast<std::uintptr_t>(owner),id,input); }); }
REIMPL_REPLACE(0x14065a030,leaf::Print_Script_Bindings_VS);
void Print_Plan_Bindings_VS(void* self,void* value) { Print_Bindings_VS<0x140b3ad50>(self,value,Print_Plan_Value_VO); }
REIMPL_REPLACE(0x1406e2e90,leaf::Print_Plan_Bindings_VS);
void Print_Lua_Bindings_VS(void* self,void* value) { Print_Bindings_VS<0x140b3b3e8>(self,value,Print_Lua_Value_A_VM); }
REIMPL_REPLACE(0x140737790,leaf::Print_Lua_Bindings_VS);
} // namespace leaf

#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <windows.h>
#include <cmath>

namespace {
// ChunkReaderClass methods retain the original direct calls.
bool Open_Chunk_VS(void* reader) { return static_cast<ChunkReaderClass*>(reader)->Open_Chunk(); }
void Close_Chunk_VS(void* reader) { static_cast<ChunkReaderClass*>(reader)->Close_Chunk(); }
std::uint32_t Chunk_Id_VS(void* reader) { return static_cast<ChunkReaderClass*>(reader)->Cur_Chunk_Id(); }
bool Open_Micro_VS(void* reader) { return static_cast<ChunkReaderClass*>(reader)->Open_Micro_Chunk(); }
void Close_Micro_VS(void* reader) { static_cast<ChunkReaderClass*>(reader)->Close_Micro_Chunk(); }
std::uint32_t Micro_Id_VS(void* reader) { return static_cast<ChunkReaderClass*>(reader)->Cur_Micro_Chunk_Id(); }
std::uint8_t Read_Chunk_VS(void* reader,void* output,std::uint32_t length) { return static_cast<ChunkReaderClass*>(reader)->Read(output,static_cast<std::int32_t>(length),nullptr); }
void Free_Object_Vector_VS(DynamicVectorClass<void*>& vector) {
    engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers); // DynamicVectorClass<GameObjectClass*>, checked RTTI.
    if(vector.Vector) {
        if(vector.IsAllocated) {
            using GetHeap=HANDLE(WINAPI*)(); using FreeHeap=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
            HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
        } else game_stl::Game_Delete(vector.Vector,0); // sized delete ignores rdx.
    }
}
DynamicVectorClass<void*> Empty_Object_Vector_VS() {
    DynamicVectorClass<void*> vector{};
    engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers);
    return vector;
}
struct Dispatch_Object_VS { std::uint8_t Pad00[0x100]; struct Dispatch_State_VS* Script; std::uint8_t Pad108[0x22e]; std::uint8_t Has_Children; std::uint8_t Has_Transport; };
static_assert(offsetof(Dispatch_Object_VS, Script)==0x100);
static_assert(offsetof(Dispatch_Object_VS, Has_Children)==0x336);
static_assert(offsetof(Dispatch_Object_VS, Has_Transport)==0x337);
struct Dispatch_State_VS { std::uint8_t Pad00[8]; std::uint8_t State; };
static_assert(offsetof(Dispatch_State_VS, State)==8);
struct Type_Owner_VS { std::uint8_t Pad00[0x298]; void* Type; };
static_assert(offsetof(Type_Owner_VS, Type)==0x298);
struct Traversal_Player_VS { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x278]; void** Objects; std::int32_t Count; std::uint8_t Pad2d4[0x9c]; std::int32_t* Excluded; };
static_assert(offsetof(Traversal_Player_VS, Id)==0x4c);
static_assert(offsetof(Traversal_Player_VS, Objects)==0x2c8);
static_assert(offsetof(Traversal_Player_VS, Count)==0x2d0);
static_assert(offsetof(Traversal_Player_VS, Excluded)==0x370);
struct Type_Record_VS { std::uint64_t Key; void* Type; };
static_assert(offsetof(Type_Record_VS, Key)==0x0);
static_assert(sizeof(Type_Record_VS)==0x10);
static_assert(offsetof(Type_Record_VS, Type)==8);
struct Traversal_Type_VS { std::uint8_t Pad00[0x938]; Type_Record_VS* Parent; std::int32_t Parent_Count; std::uint8_t Pad944[0x14]; Type_Record_VS* Children; std::int32_t Child_Count; std::uint8_t Pad964[0x14]; Type_Record_VS* Alternatives; std::int32_t Alternative_Count; };
static_assert(offsetof(Traversal_Type_VS, Parent)==0x938);
static_assert(offsetof(Traversal_Type_VS, Parent_Count)==0x940);
static_assert(offsetof(Traversal_Type_VS, Children)==0x958);
static_assert(offsetof(Traversal_Type_VS, Child_Count)==0x960);
static_assert(offsetof(Traversal_Type_VS, Alternatives)==0x978);
static_assert(offsetof(Traversal_Type_VS, Alternative_Count)==0x980);
struct Object_Link_VS { std::uint8_t Pad00[8]; Object_Link_VS* Next; std::uint8_t Pad10[8]; struct Linked_Object_VS* Object; };
static_assert(offsetof(Object_Link_VS, Next)==8);
static_assert(offsetof(Object_Link_VS, Object)==0x18);
struct Object_Record_VS { std::uint8_t Pad00[8]; Object_Link_VS Sentinel; };
static_assert(offsetof(Object_Record_VS, Sentinel)==8);
struct Linked_Object_VS { std::uint8_t Pad00[0x18]; std::uint8_t Link; };
static_assert(offsetof(Linked_Object_VS, Link)==0x18);
struct Object_Manager_VS { std::uint8_t Pad00[0x18]; void* Records; };
static_assert(offsetof(Object_Manager_VS, Records)==0x18);
std::uint32_t Count_Player_Objects_VS(Traversal_Player_VS* player,void* type,std::int32_t id) {
    auto* manager=*engine::modes::Manager_Field<Object_Manager_VS*,0x38>();
    auto* record=static_cast<Object_Record_VS*>(leaf::Record72_At_Index_Entry(manager->Records,id));
    std::uint32_t count=0;
    for(auto* link=record->Sentinel.Next;link!=&record->Sentinel;link=link->Next) {
        auto* object=link->Object?reinterpret_cast<Linked_Object_VS*>(reinterpret_cast<std::uint8_t*>(link->Object)-offsetof(Linked_Object_VS,Link)):nullptr;
        if(object && leaf::GameObject_Get_Effective_Type_OV(object)==type) ++count;
    }
    // The array count is captured once, as in the original.
    const auto size=player->Count;
    for(std::int32_t i=0;i<size;++i) if(player->Objects[i]==type) ++count;
    return count;
}
struct Weighted_Reference_VS { void* Value; float Weight; std::uint8_t Pad0c[4]; };
static_assert(offsetof(Weighted_Reference_VS, Value)==0x0);
static_assert(sizeof(Weighted_Reference_VS)==0x10);
static_assert(offsetof(Weighted_Reference_VS, Weight)==8);
struct Weighted_Owner_VS { std::uint8_t Pad00[0x28]; game_stl::Vector<Weighted_Reference_VS> Values; };
static_assert(offsetof(Weighted_Owner_VS, Values)==0x28);
struct Lua_Vectors_VS { game_stl::Vector<game_stl::Vector<void*>>* Values; void* Script_Holder; };
static_assert(offsetof(Lua_Vectors_VS, Values)==0);
static_assert(offsetof(Lua_Vectors_VS, Script_Holder)==8);
struct Skeleton_Constants_VS { void* Vtable; std::uint32_t Ref_Count; std::uint8_t Pad0c[4]; std::uint32_t Animated; std::uint8_t Pad14[4]; std::uint64_t Storage[15]; };
static_assert(offsetof(Skeleton_Constants_VS, Vtable)==0x0);
static_assert(offsetof(Skeleton_Constants_VS, Ref_Count)==8);
static_assert(offsetof(Skeleton_Constants_VS, Animated)==0x10);
static_assert(offsetof(Skeleton_Constants_VS, Storage)==0x18);
static_assert(sizeof(Skeleton_Constants_VS)==0x90);
struct Matrix_VS { float Data[12]; };
static_assert(offsetof(Matrix_VS, Data)==0x0);
static_assert(sizeof(Matrix_VS)==0x30);
struct Skeleton_VS { Skeleton_Constants_VS* Constants; std::int32_t Count; std::uint8_t Pad0c[4]; game_stl::Vector<std::uint8_t> Flags; game_stl::Vector<Matrix_VS> Matrices[3]; };
static_assert(offsetof(Skeleton_VS, Constants)==0);
static_assert(offsetof(Skeleton_VS, Count)==8);
static_assert(offsetof(Skeleton_VS, Flags)==0x10);
static_assert(offsetof(Skeleton_VS, Matrices)==0x28);
struct Font_Node_VS { Font_Node_VS* Next; Font_Node_VS* Previous; void* Font; game_stl::String Name; std::int32_t Height; std::uint32_t References; float Stretch; std::uint8_t Pixels; std::uint8_t Bold; std::uint8_t Italic; };
static_assert(offsetof(Font_Node_VS, Previous)==0x8);
static_assert(offsetof(Font_Node_VS, Next)==0x0);
static_assert(sizeof(Font_Node_VS)==0x48);
static_assert(offsetof(Font_Node_VS, Font)==0x10);
static_assert(offsetof(Font_Node_VS, Name)==0x18);
static_assert(offsetof(Font_Node_VS, Height)==0x38);
static_assert(offsetof(Font_Node_VS, References)==0x3c);
static_assert(offsetof(Font_Node_VS, Stretch)==0x40);
static_assert(offsetof(Font_Node_VS, Pixels)==0x44);
static_assert(offsetof(Font_Node_VS, Bold)==0x45);
static_assert(offsetof(Font_Node_VS, Italic)==0x46);
struct Font_Cache_VS { std::uint8_t Pad00[8]; Font_Node_VS* Head; std::uint64_t Size; };
static_assert(offsetof(Font_Cache_VS, Head)==8);
static_assert(offsetof(Font_Cache_VS, Size)==0x10);
} // namespace
namespace leaf {
std::int32_t Count_Type_Objects_VS(void* self,void* type,std::uint8_t all_players) {
    auto* player=static_cast<Traversal_Player_VS*>(self);
    std::uint32_t count=0;
    if(!all_players || !player->Excluded) count=Count_Player_Objects_VS(player,type,player->Id);
    else for(std::int32_t i=0;i<::players::kPlayerCapacity;++i) {
        if(player->Excluded[i]==0) {
            auto* current=static_cast<Traversal_Player_VS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(current) count+=Count_Player_Objects_VS(current,type,i);
        }
    }
    auto* target=static_cast<Traversal_Type_VS*>(type);
    std::int32_t maximum=0;
    for(std::int32_t i=0;i<target->Child_Count;++i) { const auto value=Count_Type_Objects_VS(self,target->Children[i].Type,0); if(value>maximum) maximum=value; }
    if(target->Parent_Count>0 && target->Parent->Type) { const auto value=Count_Type_Objects_VS(self,target->Parent->Type,0); if(value>maximum) maximum=value; }
    for(std::int32_t i=0;i<target->Alternative_Count;++i) { const auto value=Count_Type_Objects_VS(self,target->Alternatives[i].Type,0); if(value>maximum) maximum=value; }
    return static_cast<std::int32_t>(count+static_cast<std::uint32_t>(maximum));
}
REIMPL_REPLACE(0x140281df0,leaf::Count_Type_Objects_VS);
bool Dispatch_Object_Events_VS(void* self,void* object,void* argument) {
    auto* target=static_cast<Dispatch_Object_VS*>(object);
    for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x1048>();++i) {
        auto* name=*engine::config::Game_Constants_Field<game_stl::String*,0x1040>()+i;
        if(!object || !argument) continue;
        if(target->Has_Children!=0xff) {
            auto children=Empty_Object_Vector_VS();
            Append_Contained_Objects_CF(object,&children,0);
            if(children.ActiveCount>1) { Free_Object_Vector_VS(children); continue; }
            bool matched=false;
            for(std::int32_t j=0;j<children.ActiveCount;++j) if(children.Vector[j] && Dispatch_Child_Event_VO(self,children.Vector[j],argument,name)==true) { matched=true; break; }
            Free_Object_Vector_VS(children);
            if(matched) return true;
        }
        if(target->Has_Transport!=0xff) {
            auto* children=gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(object));
            // GameObjectVectorClass has the same leading vtable/data/count layout.
            auto* vector=reinterpret_cast<DynamicVectorClass<void*>*>(children);
            if(vector) for(std::int32_t j=0;j<vector->ActiveCount;++j) if(vector->Vector[j] && Dispatch_Child_Event_VO(self,vector->Vector[j],argument,name)==true) return true;
        }
        if(target->Script && static_cast<std::uint8_t>(Dispatch_Named_Event_UP(&target->Script->State,name->c_str(),argument,0))==1) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402e68c0,leaf::Dispatch_Object_Events_VS);
bool Dispatch_Events_For_Selected_Type_VS(void* self,void* object,void* argument) {
    for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x10c0>();++i) {
        if(!Dispatch_Child_Event_VO(self,object,argument,*engine::config::Game_Constants_Field<game_stl::String*,0x10b8>()+i)) continue;
        void* selected=*engine::config::Game_Constants_Field<void*,0x12048>();
        if(!selected) return false;
        auto* list=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(argument));
        for(std::int32_t j=0;j<list->ActiveCount;++j) {
            auto children=Empty_Object_Vector_VS();
            Append_Contained_Objects_CF(list->Vector[j],&children,0);
            bool matched=false;
            for(std::int32_t k=0;k<children.ActiveCount;++k) if(static_cast<Type_Owner_VS*>(children.Vector[k])->Type==selected) { matched=true; break; }
            Free_Object_Vector_VS(children);
            if(matched) return true;
        }
        return false;
    }
    return false;
}
REIMPL_REPLACE(0x1402e6110,leaf::Dispatch_Events_For_Selected_Type_VS);
void Delete_Matching_Files_VS(const char* directory,const char* extension,std::uint8_t recurse) {
    game_stl::Vector<game_stl::String> files{};
    Enumerate_Files_Recursive_VL(directory,extension,recurse,&files);
    for(std::uint32_t i=0;i<files.size();++i) {
        const char* name=files.First[i].c_str();
        using GetAttributes=DWORD(WINAPI*)(LPCSTR); using SetAttributes=BOOL(WINAPI*)(LPCSTR,DWORD); using Delete=BOOL(WINAPI*)(LPCSTR);
        const DWORD flags=(*reimpl::at<GetAttributes>(reimpl::Import::KERNEL32_GetFileAttributesA))(name);
        (*reimpl::at<SetAttributes>(reimpl::Import::KERNEL32_SetFileAttributesA))(name,flags&~DWORD{3});
        Write_Art_Process_Log_PN(reimpl::at<char>(0x14084ea38),name);
        (*reimpl::at<Delete>(reimpl::Import::KERNEL32_DeleteFileA))(name);
    }
    if(files.First) { for(auto* text=files.First;text!=files.Last;++text) game_stl::Tidy(text); game_stl::Free_Storage(&files); }
}
REIMPL_REPLACE(0x1401bd760,leaf::Delete_Matching_Files_VS);
std::uint32_t Load_Weighted_References_VS(void* self,void* script,void* reader) {
    auto* owner=static_cast<Weighted_Owner_VS*>(self);
    std::uint8_t success=1;
    while(Open_Chunk_VS(reader)) {
        const auto id=Chunk_Id_VS(reader);
        if(id==0) {
            std::int32_t count=0;
            while(Open_Micro_VS(reader)) { if(Micro_Id_VS(reader)==1) Read_Chunk_VS(reader,&count,4); else success=0; Close_Micro_VS(reader); }
            const auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            if(owner->Values.capacity()<requested) { if(requested>0xfffffffffffffff) leaf::Throw_Container_Length_RX(); Reserve_Weighted_Lua_OQ(&owner->Values,requested); }
        } else if(id==2) {
            const auto index=static_cast<std::int32_t>(owner->Values.size());
            Weighted_Reference_VS value; value.Value=nullptr; value.Weight=(index?owner->Values.First[static_cast<std::uint32_t>(index-1)].Weight:0.0f)+::engine::constants::Scalar_One;
            if(owner->Values.Last==owner->Values.End) Insert_Reference_Value_SR(&owner->Values,owner->Values.Last,&value);
            else { auto* destination=owner->Values.Last; destination->Value=nullptr; ++owner->Values.Last; destination->Weight=value.Weight; }
            float weight=1.0f;
            while(Open_Chunk_VS(reader)) {
                const auto nested=Chunk_Id_VS(reader);
                if(nested==3) success&=Load_Lua_Value_VO(reader,&owner->Values.First[index].Value,script);
                else if(nested==4) { while(Open_Micro_VS(reader)) { if(Micro_Id_VS(reader)==5) Read_Chunk_VS(reader,&weight,4); else success=0; Close_Micro_VS(reader); } }
                else success=0;
                Close_Chunk_VS(reader);
            }
            if(weight>0.0f && owner->Values.size()!=0) {
                const auto last=static_cast<std::int32_t>(owner->Values.size())-1;
                const float delta=last?owner->Values.First[last].Weight-owner->Values.First[last-1].Weight:owner->Values.First[0].Weight;
                owner->Values.First[last].Weight=(weight-delta)+owner->Values.First[last].Weight;
            }
        } else success=0;
        Close_Chunk_VS(reader);
    }
    return success;
}
REIMPL_REPLACE(0x1406a3cc0,leaf::Load_Weighted_References_VS);
std::uint32_t Load_Lua_Vectors_VS(void* self,void* reader) {
    auto* owner=static_cast<Lua_Vectors_VS*>(self);
    std::int32_t count=0,entry_count=0,index=0;
    std::ptrdiff_t row=-1;
    std::uint8_t success=1;
    while(Open_Chunk_VS(reader)) {
        if(!owner->Values) { auto* memory=static_cast<game_stl::Vector<game_stl::Vector<void*>>*>(game_stl::Game_New(0x18)); if(memory) *memory={}; owner->Values=memory; }
        const auto id=Chunk_Id_VS(reader);
        if(id==0) {
            while(Open_Micro_VS(reader)) {
                const auto micro=Micro_Id_VS(reader);
                if(micro==4) Read_Chunk_VS(reader,&count,4);
                else if(micro==5) { std::uint64_t saved=0; success&=Read_Chunk_VS(reader,&saved,8); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); }
                Close_Micro_VS(reader);
            }
            auto& values=*owner->Values;
            const auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            if(requested<values.size()) { auto* end=values.First+requested; Destroy_Lua_Function_Vectors_MT(end,values.Last); values.Last=end; }
            else if(values.size()<requested) {
                if(values.capacity()<requested) Grow_Lua_Vectors_SJ(&values,requested);
                else { auto* end=values.Last; for(auto n=requested-values.size();n;--n) *end++={}; Destroy_Lua_Function_Vectors_MT(end,end); values.Last=end; }
            }
        } else if(id==1) {
            ++row; index=0; entry_count=0;
            while(Open_Micro_VS(reader)) { if(Micro_Id_VS(reader)==6) Read_Chunk_VS(reader,&entry_count,4); Close_Micro_VS(reader); }
            auto& values=owner->Values->First[row];
            const auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(entry_count));
            if(requested<values.size()) {
                auto* end=values.First+requested;
                for(auto* p=end;p!=values.Last;++p) if(*p) { // signature from call site 14068904b: rcx receiver only; slot 1 release.
                    using Release=void(*)(void*); (*static_cast<Release**>(*p))[1](*p);
                }
                values.Last=end;
            } else if(values.size()<requested) {
                if(values.capacity()<requested) Grow_Intrusive_Pointer_Vector_SN(&values,requested);
                else { const auto extra=requested-values.size(); if(extra) std::memset(values.Last,0,extra*8); values.Last=values.First+requested; }
            }
        } else if(id==7) {
            void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner->Script_Holder));
            success&=Load_Lua_Value_VO(reader,&owner->Values->First[row].First[index],script); ++index;
        }
        Close_Chunk_VS(reader);
    }
    return success;
}
REIMPL_REPLACE(0x140688ec0,leaf::Load_Lua_Vectors_VS);
// Complete skeleton load entry is owned by anim/skeleton.cpp.

// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
} // namespace leaf

#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
namespace {
struct Named_Button_VS { void* Button; std::uint8_t Pad08[8]; game_stl::String Name; };
static_assert(offsetof(Named_Button_VS, Button)==0);
static_assert(offsetof(Named_Button_VS, Name)==0x10);
struct Named_Buttons_VS { std::uint8_t Pad00[0x1168]; DynamicVectorClass<Named_Button_VS*> Buttons; };
static_assert(offsetof(Named_Buttons_VS, Buttons)==0x1168);
struct String_Map_Node_VS { Tree_Node_VS Links; game_stl::String Key; void* Value; };
static_assert(offsetof(String_Map_Node_VS, Links)==0x0);
static_assert(offsetof(String_Map_Node_VS, Key)==0x20);
static_assert(offsetof(String_Map_Node_VS, Value)==0x40);
static_assert(sizeof(String_Map_Node_VS)==0x48);
struct String_Map_VS { String_Map_Node_VS* Head; std::uint64_t Size; };
static_assert(offsetof(String_Map_VS, Size)==0x8);
static_assert(offsetof(String_Map_VS, Head)==0x0);
struct Tree_Location_VS { Tree_Node_VS* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(Tree_Location_VS, Parent)==0x0);
static_assert(offsetof(Tree_Location_VS, Left)==8);
struct Build_Player_VS { std::uint8_t Pad00[0xb8]; struct Build_Table_VS* Table; std::uint8_t Padc0[0x2df]; std::uint8_t Filter; };
static_assert(offsetof(Build_Player_VS, Table)==0xb8);
static_assert(offsetof(Build_Player_VS, Filter)==0x39f);
struct Build_Table_VS { std::uint8_t Pad00[0xc8]; void** Objects; std::int32_t Count; };
static_assert(offsetof(Build_Table_VS, Objects)==0xc8);
static_assert(offsetof(Build_Table_VS, Count)==0xd0);
struct Build_Owner_VS { std::uint8_t Pad00[0x28]; Build_Player_VS* Player; };
static_assert(offsetof(Build_Owner_VS, Player)==0x28);
int Compare_Strings_VS(const game_stl::String& a,const game_stl::String& b) {
    const auto length=a.Size<b.Size?a.Size:b.Size;
    const int result=std::memcmp(a.c_str(),b.c_str(),length);
    if(result) return result;
    return a.Size<b.Size?-1:a.Size>b.Size?1:0;
}
String_Map_Node_VS* Find_Or_Insert_String_VS(String_Map_VS& map,game_stl::String* key) {
    auto* head=map.Head; auto* current=reinterpret_cast<String_Map_Node_VS*>(head->Links.Parent); auto* candidate=head;
    Tree_Location_VS location{head->Links.Parent,0,0};
    while(!current->Links.Nil) {
        location.Parent=&current->Links;
        if(Compare_Strings_VS(current->Key,*key)>=0) { candidate=current; location.Left=1; current=reinterpret_cast<String_Map_Node_VS*>(current->Links.Left); }
        else { location.Left=0; current=reinterpret_cast<String_Map_Node_VS*>(current->Links.Right); }
    }
    if(!candidate->Links.Nil && Compare_Strings_VS(*key,candidate->Key)>=0) return candidate;
    if(map.Size==0x38e38e38e38e38e) leaf::Throw_Vector_Too_Long_RZ();
    auto* node=static_cast<String_Map_Node_VS*>(game_stl::Game_New(0x48));
    leaf::Copy_String_Construct(&node->Key,key);
    node->Value=nullptr; node->Links.Left=&head->Links; node->Links.Parent=&head->Links; node->Links.Right=&head->Links; node->Links.Color=0; node->Links.Nil=0;
    return static_cast<String_Map_Node_VS*>(leaf::Insert_Tree_Node_QI(&map,&location,node));
}
} // namespace
namespace leaf {
void Clear_Named_Buttons_VS(void* self) {
    auto* owner=static_cast<Named_Buttons_VS*>(self);
    const auto last=static_cast<std::int32_t>(static_cast<std::uint32_t>(owner->Buttons.ActiveCount)-1);
    for(std::int64_t i=last;i>=0;--i) {
        auto& source=owner->Buttons.Vector[i]->Name;
        game_stl::String copy;
        copy.Size=source.Size;
        if(source.Size<16) { copy.Capacity=15; std::memcpy(copy.Buffer,source.c_str(),16); }
        else { copy.Capacity=source.Size|15; if(copy.Capacity>0x7fffffffffffffff) copy.Capacity=0x7fffffffffffffff; copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1)); std::memmove(copy.Pointer,source.c_str(),source.Size+1); }
        auto* record=owner->Buttons.Vector[i];
        if(owner->Buttons.Vector) {
            const auto count=owner->Buttons.ActiveCount;
            for(std::int32_t j=0;j<count;++j) if(owner->Buttons.Vector[j]==record) { if(j!=-1) Erase_Pointer_Vector_BP(&owner->Buttons,j); break; }
        }
        void* button=record->Button;
        if(button) { Destroy_Text_Button_VM(button); game_stl::Game_Delete(button,0x7e8); }
        Destroy_Named_Record_LU(record); game_stl::Game_Delete(record,0x70);
        game_stl::Tidy(&copy);
    }
}
REIMPL_REPLACE(0x1402fefc0,leaf::Clear_Named_Buttons_VS);
void Refresh_Build_Entries_VS(void* self) {
    auto* owner=static_cast<Build_Owner_VS*>(self);
    auto* table=owner->Player->Table;
    if(!owner->Player->Filter) {
        for(std::int32_t i=0;i<engine::factions::Primary().Objects.ActiveCount;++i)
            leaf::Check_Faction_Named_Entries_JO(self,(reinterpret_cast<void**>(engine::factions::Primary().Objects.Vector))[i]);
        return;
    }
    String_Map_VS map{};
    auto* head=static_cast<String_Map_Node_VS*>(game_stl::Game_New(0x48));
    head->Links.Left=&head->Links; head->Links.Parent=&head->Links; head->Links.Right=&head->Links; head->Links.Color=1; head->Links.Nil=1; map.Head=head;
    void* player=Current_Pointer(::players::Primary_Field<void>());
    for(std::int32_t i=0;i<table->Count;++i) {
        void* object=table->Objects[i];
        if(!object) continue;
        auto* object_owner=static_cast<Player_Type_VS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<std::int32_t>(static_cast<Cost_Object_VS*>(object)->Owner_Id)));
        if(!object_owner || !object_owner->Type) continue;
        if(Child_Id_Lookup_Then_Flag_Clear(object,player,0) || (!Get_Object_Gate(object) && Can_Produce_Space_Fallback_QL(owner->Player,-1)))
            *static_cast<void**>(Get_Or_Insert_String_Value_SM(&map,object_owner->Type))=object;
    }
    for(std::int32_t i=0;i<engine::factions::Primary().Objects.ActiveCount;++i) {
        auto* name=(reinterpret_cast<game_stl::String**>(engine::factions::Primary().Objects.Vector))[i];
        if(!name) continue;
        (void)Find_Or_Insert_String_VS(map,name);
        // Both branches call the same native two-argument faction-name lookup helper;
        // r8 is unused there even when a map value was loaded into it.
        leaf::Check_Faction_Named_Entries_JO(self,name);
    }
    Erase_String_Tree48_VL(reinterpret_cast<std::uintptr_t>(&map),reinterpret_cast<std::uintptr_t>(&map),map.Head->Links.Parent);
    game_stl::Game_Delete(map.Head,0x48);
}
REIMPL_REPLACE(0x1403fd560,leaf::Refresh_Build_Entries_VS);
} // namespace leaf

#include "game/chunk/chunk_reader.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
namespace {
struct Selection_GUI_VS { std::uint8_t Pad00[8]; std::int32_t Index; std::uint8_t Pad0c[0x25]; std::uint8_t Hidden; std::uint8_t Notify; };
static_assert(offsetof(Selection_GUI_VS, Index)==8);
static_assert(offsetof(Selection_GUI_VS, Hidden)==0x31);
static_assert(offsetof(Selection_GUI_VS, Notify)==0x32);
struct Selection_Type_VS { std::uint8_t Pad00[0xdec]; float Priority; };
static_assert(offsetof(Selection_Type_VS, Priority)==0xdec);
struct Selection_Object_VS { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x15c]; Selection_GUI_VS* GUI; std::uint8_t Pad1b8[0xe0]; Selection_Type_VS* Type; std::uint8_t Pad2a0[0x10]; void* Parent; std::uint8_t Pad2b8[0x7f]; std::uint8_t Transport; std::uint8_t Pad338[0x68]; std::uint8_t Flags; };
static_assert(offsetof(Selection_Object_VS, Id)==0x50);
static_assert(offsetof(Selection_Object_VS, GUI)==0x1b0);
static_assert(offsetof(Selection_Object_VS, Type)==0x298);
static_assert(offsetof(Selection_Object_VS, Parent)==0x2b0);
static_assert(offsetof(Selection_Object_VS, Transport)==0x337);
static_assert(offsetof(Selection_Object_VS, Flags)==0x3a0);
struct Selection_Limits_VS { std::uint8_t Pad00[0x38]; std::int32_t Limits[3]; };
static_assert(offsetof(Selection_Limits_VS, Limits)==0x38);
struct Selection_Owner_VS { std::uint8_t Pad00[0xdf0]; Selection_Limits_VS* Limits; std::uint8_t PadDf8[0x1358]; Build_Player_VS* Player; std::uint8_t Pad2158[8]; void* Mode; };
static_assert(offsetof(Selection_Owner_VS, Limits)==0xdf0);
static_assert(offsetof(Selection_Owner_VS, Player)==0x2150);
static_assert(offsetof(Selection_Owner_VS, Mode)==0x2160);
struct Selection_Parent_VS { std::uint32_t Unknown; std::int32_t Owner; };
static_assert(offsetof(Selection_Parent_VS, Unknown)==0x0);
static_assert(offsetof(Selection_Parent_VS, Owner)==4);
struct Selection_Node_VS { Tree_Node_VS Links; std::uintptr_t Key; Selection_Object_VS* Object; std::uint32_t Count; std::uint32_t Padding; };
static_assert(offsetof(Selection_Node_VS, Links)==0x0);
static_assert(sizeof(Selection_Node_VS)==0x38);
static_assert(offsetof(Selection_Node_VS, Key)==0x20);
static_assert(offsetof(Selection_Node_VS, Object)==0x28);
static_assert(offsetof(Selection_Node_VS, Count)==0x30);
struct Selection_Map_VS { Selection_Node_VS* Head; std::uint64_t Size; };
static_assert(offsetof(Selection_Map_VS, Size)==0x8);
static_assert(offsetof(Selection_Map_VS, Head)==0x0);
Selection_Node_VS* Find_Selection_VS(Selection_Map_VS& map,std::uintptr_t key) {
    auto* current=reinterpret_cast<Selection_Node_VS*>(map.Head->Links.Parent); auto* candidate=map.Head;
    while(!current->Links.Nil) { if(current->Key<key) current=reinterpret_cast<Selection_Node_VS*>(current->Links.Right); else { candidate=current; current=reinterpret_cast<Selection_Node_VS*>(current->Links.Left); } }
    if(candidate->Links.Nil || key<candidate->Key) return map.Head;
    return candidate;
}
Selection_Node_VS* Selection_Value_VS(Selection_Map_VS& map,std::uintptr_t key) {
    auto* head=map.Head; auto* current=reinterpret_cast<Selection_Node_VS*>(head->Links.Parent); auto* candidate=head;
    Tree_Location_VS location{head->Links.Parent,0,0};
    while(!current->Links.Nil) { location.Parent=&current->Links; if(key<=current->Key) { location.Left=1; candidate=current; current=reinterpret_cast<Selection_Node_VS*>(current->Links.Left); } else { location.Left=0; current=reinterpret_cast<Selection_Node_VS*>(current->Links.Right); } }
    if(!candidate->Links.Nil && key>=candidate->Key) return candidate;
    if(map.Size==0x492492492492492) leaf::Throw_Vector_Too_Long_RZ();
    auto* node=static_cast<Selection_Node_VS*>(game_stl::Game_New(0x38)); node->Key=key; node->Object=nullptr; node->Count=0; node->Padding=0;
    node->Links.Left=&head->Links; node->Links.Parent=&head->Links; node->Links.Right=&head->Links; node->Links.Color=0; node->Links.Nil=0;
    return static_cast<Selection_Node_VS*>(leaf::Insert_Tree_Node_QI(&map,&location,node));
}
Selection_Node_VS* Next_Selection_VS(Selection_Node_VS* current) {
    auto* node=&current->Links;
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return reinterpret_cast<Selection_Node_VS*>(node);
}
std::int32_t GUI_Index_VS(Selection_Object_VS* object) { return object->GUI?object->GUI->Index:-1; }
void Post_GUI_Index_VS(Selection_Object_VS* object,std::int32_t index) {
    void* memory=game_stl::Game_New(0x50);
    void* event=memory?leaf::Construct_SetGuiIndex_Event(memory):nullptr;
    leaf::Set_Dword_Pair_RV(event,object->Id,static_cast<std::uint32_t>(index));
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
// All widget calls below use signatures from call sites in 1403e1b70.
// Slots 15 (0x78), 16 (0x80), 20 (0xa0), 22 (0xb0), 23 (0xb8),
// 26 (0xd0), 27 (0xd8), 41 (0x148): only the explicitly set argument
// registers are passed; vtable-address scratch registers are excluded.
template<std::size_t Slot,class... Args>
void Widget_Call_VS(void* object,Args... args) {
    using Fn=void(*)(void*,Args...);
    (*static_cast<Fn**>(object))[Slot](object,args...);
}
void* Widget_VS(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
std::int32_t Widget_Count_VS(std::int32_t id) { return Owned_Named_Category_Count(id); }
void Set_Widget_Image_VS(void* widget) {
    // 1403e1d2a..3d / 1403e23c5..3d8 / 1403e2b6a..b7d:
    // slot pointer is captured before calling the string accessor.
    using Set=void(*)(void*,const char*);
    auto fn=(*static_cast<Set**>(widget))[22];
    const char* text=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(widget,0);
    fn(widget,text);
}
void Reset_Widget_Header_VS(void* widget) {
    Widget_Call_VS<20>(widget,std::uint32_t{0},std::uint32_t{0}); // 1403e1cec / 1403e2b2c.
    Widget_Call_VS<27>(widget,std::uint32_t{0}); // 1403e1cfb / 1403e2b3b.
    Widget_Call_VS<26>(widget,std::uint32_t{0}); // 1403e1d0a / 1403e2b4a.
    Widget_Call_VS<15>(widget,std::uint32_t{0}); // 1403e1d19 / 1403e2b59.
    Widget_Call_VS<16>(widget,std::uint8_t{1}); // 1403e1d24 / 1403e2b64.
    Set_Widget_Image_VS(widget);
}
void Release_Selection_Vector_VS(DynamicVectorClass<void*>& vector) {
    // Mid-function releases keep the derived vtable until the final destructor.
    if(!vector.Vector) return;
    if(vector.IsAllocated) {
        using GetHeap=HANDLE(WINAPI*)(); using FreeHeap=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
        HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(); (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
    } else game_stl::Game_Delete(vector.Vector,0);
    vector.Vector=nullptr; vector.ActiveCount=0; vector.VectorMax=0;
}
} // namespace
namespace leaf {
void Refresh_Selection_Controls_VS(void* self) {
    auto* owner=static_cast<Selection_Owner_VS*>(self);
    if(!owner->Limits) return;
    const auto player_id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto parents=Empty_Object_Vector_VS();
    // signature from call site 1403e1bee: rcx receiver, edx=3; r8 is
    // only the vtable scratch, and rax is consumed as a behavior pointer.
    using Get_Behavior=void*(*)(void*,std::uint32_t);
    void* behavior=(*reinterpret_cast<Get_Behavior**>(owner->Player))[2](owner->Player,3);
    Selection_Map_VS maps[3];
    for(auto& map:maps) {
        map.Head=nullptr; map.Size=0;
        auto* head=static_cast<Selection_Node_VS*>(game_stl::Game_New(0x38));
        head->Links.Left=&head->Links; head->Links.Parent=&head->Links; head->Links.Right=&head->Links; head->Links.Color=1; head->Links.Nil=1; map.Head=head;
    }
    for(std::int32_t kind=0;kind<3;++kind) Collect_Objects_By_Tag_BU(behavior,owner->Player,kind,&parents);
    auto objects=Empty_Object_Vector_VS();
    const auto slots=Widget_Count_VS(0x79);
    bool active=false;
    for(std::int32_t i=0;i<slots;++i) if(void* widget=Widget_VS(i+0x79)) {
        Widget_Call_VS<15>(widget,std::uint8_t{1}); // 1403e1ca8, rcx + dl=1.
        Set_Pointer_Slot_RX(widget,nullptr,0);
        Widget_Call_VS<27>(widget,std::uint32_t{0}); // 1403e1cc1, rcx + edx=0.
    }
    if(void* widget=Widget_VS(0x78)) Reset_Widget_Header_VS(widget);
    for(std::int32_t p=0;p<parents.ActiveCount;++p) {
        void* parent=parents.Vector[p];
        const auto id=static_cast<Selection_Parent_VS*>(Get_Cached_Owner_Value_KR(parent))->Owner;
        void* current=parents.Vector[p];
        auto* player=owner->Player;
        if(!current || !player) continue;
        if(!(Relate_Flag_Owner_Pair_Entry(current,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()))),0) || (Object_Is_Visible_Or_Special_OR(player,-1)==1 && !Get_Object_Gate(current))) || id==player_id) continue;
        current=parents.Vector[p]; player=owner->Player;
        if(current && player && (Relate_Flag_Owner_Pair_Entry(current,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()))),0) || (Object_Is_Visible_To_Owner_BU(player,-1)==1 && !Get_Object_Gate(current)))) active=true;
        Clear_Contained_GUI_Indices_SZ(self,parents.Vector[p]);
        Append_Contained_Objects_CF(parents.Vector[p],&objects,0);
        const auto available=static_cast<std::int32_t>(static_cast<std::uint32_t>(slots)-static_cast<std::uint32_t>(maps[0].Size));
        void* parent_object=parents.Vector[p];
        std::int32_t added=0;
        bool full=false;
        for(std::int32_t i=0;i<objects.ActiveCount;++i) {
            auto* object=static_cast<Selection_Object_VS*>(objects.Vector[i]);
            if((object->Flags&2) || object->Parent!=parent_object || (object->GUI && object->GUI->Hidden)) continue;
            const auto key=reinterpret_cast<std::uintptr_t>(Tail_To_1403973b0_If_Nonnull(self,object));
            const auto index=GUI_Index_VS(object);
            auto* node=Find_Selection_VS(maps[0],key);
            if(node==maps[0].Head) {
                Selection_Value_VS(maps[0],key)->Count=1;
                Selection_Value_VS(maps[0],key)->Object=object;
                ++added;
                if(added>=available) { full=true; break; }
            } else {
                ++node->Count;
                if(index!=*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) {
                    const auto previous=GUI_Index_VS(node->Object);
                    node->Object=object;
                    if(previous==*engine::config::Game_Constants_Field<std::int32_t,0x120b0>() || (object->GUI && object->GUI->Notify)) Post_GUI_Index_VS(object,previous);
                    gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),previous);
                }
            }
        }
        if(!full) Assign_GUI_Grid_Recursive_VN(self,&maps[0],&objects,available,0x79,0);
        Release_Selection_Vector_VS(objects);
    }
    const auto object_slots=Widget_Count_VS(0x79);
    Selection_Object_VS* priority=nullptr;
    auto* player=owner->Player;
    if(player->Table && !Object_Is_Visible_To_Owner_BU(player,-1) && Flag_Bit16_With_Entry_Check_Entry(player,-1)) {
        float maximum=(-1.0f); // checked -1.0f.
        for(auto* node=reinterpret_cast<Selection_Node_VS*>(maps[0].Head->Links.Left);node!=maps[0].Head;node=Next_Selection_VS(node)) {
            auto* object=node->Object;
            if(object && object->Type && object->Type->Priority>maximum) { maximum=object->Type->Priority; priority=object; }
        }
    }
    const bool enabled=(+[](void*, std::int32_t) -> bool { return ::folded::Return_True(); })(owner->Player,-1);
    std::int32_t last_index=0;
    for(auto* node=reinterpret_cast<Selection_Node_VS*>(maps[0].Head->Links.Left);node!=maps[0].Head;node=Next_Selection_VS(node)) {
        auto* object=node->Object;
        const auto index=GUI_Index_VS(object);
        last_index=index==-1?0:index;
        if(last_index>=object_slots) continue;
        std::uint8_t selected=(object==priority)?1:static_cast<std::uint8_t>(active);
        const auto key=node->Key; const auto count=node->Count;
        if(Has_Super_Category_NF(object->Type) && enabled) selected=1;
        reimpl::original<void(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,last_index+0x79,reinterpret_cast<std::uintptr_t>(object),key,static_cast<std::int32_t>(count),selected,1,0);
        void* widget=Widget_VS(last_index+0x79);
        if(object->Transport==0xff || !selected) Widget_Call_VS<22>(widget,std::uint32_t{0}); // 1403e23e8, rcx+edx.
        else Set_Widget_Image_VS(widget);
    }
    owner->Limits->Limits[0]=last_index+0x79;
    Release_Selection_Vector_VS(parents);
    Selection_Object_VS* extras[3];
    for(std::int32_t kind=0;kind<3;++kind) {
        const auto map_index=kind==0?2:kind;
        Collect_Objects_By_Tag_BU(behavior,owner->Player,kind,&parents);
        const auto count=Widget_Count_VS(engine::ui::Contained_Widget_Bases[map_index]);
        auto** extra=&extras[kind]; *extra=nullptr;
        for(std::int32_t p=0;p<parents.ActiveCount;++p) {
            void* parent=parents.Vector[p];
            if(static_cast<Selection_Parent_VS*>(Get_Cached_Owner_Value_KR(parent))->Owner!=player_id) continue;
            Append_Contained_Objects_CF(parents.Vector[p],&objects,0);
            const auto origin=engine::ui::Contained_Widget_Bases[kind];
            auto& map=maps[map_index];
            const auto available=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-static_cast<std::uint32_t>(map.Size));
            void* parent_object=parents.Vector[p];
            std::int32_t added=0;
            bool full=false;
            for(std::int32_t i=0;i<objects.ActiveCount;++i) {
                auto* object=static_cast<Selection_Object_VS*>(objects.Vector[i]);
                if((object->Flags&2) || object->Parent!=parent_object || (object->GUI && object->GUI->Hidden)) continue;
                const auto key=reinterpret_cast<std::uintptr_t>(Tail_To_1403973b0_If_Nonnull(self,object));
                auto index=GUI_Index_VS(object);
                if(index==*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) {
                    if(!*extra) { *extra=object; continue; }
                    if(*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()==-1 || (object->GUI && object->GUI->Notify)) Post_GUI_Index_VS(object,-1);
                    gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),-1); index=-1;
                }
                auto* node=Find_Selection_VS(map,key);
                if(node==map.Head) {
                    Selection_Value_VS(map,key)->Count=1;
                    Selection_Value_VS(map,key)->Object=object;
                    ++added;
                    if(added>=available) { full=true; break; }
                } else {
                    ++node->Count;
                    if(index!=*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) {
                        const auto previous=GUI_Index_VS(node->Object);
                        node->Object=object;
                        reimpl::original<void(*)(void*,void*,std::int32_t)>(0x1403df5a0)(self,object,previous);
                    }
                }
            }
            if(!full && origin!=0x3c6) Assign_GUI_Grid_Recursive_VN(self,&map,&objects,available,origin,0);
            Release_Selection_Vector_VS(objects);
        }
        Release_Selection_Vector_VS(parents);
    }
    for(std::int32_t kind=1;kind<3;++kind) {
        const auto count=Widget_Count_VS(kind==1?0x9c:0xbf);
        for(std::int32_t i=0;i<count;++i) {
            void* widget=Widget_VS(engine::ui::Contained_Widget_Bases[kind]+i);
            if(!widget) continue;
            Set_Pointer_Slot_RX(widget,nullptr,0);
            if(!owner->Mode) Widget_Call_VS<15>(widget,std::uint8_t{1}); // 1403e2adf, rcx+dl.
            else {
                Widget_Call_VS<15>(widget,std::uint32_t{0}); // 1403e2a53, rcx+edx.
                Widget_Call_VS<16>(widget,std::uint32_t{0}); // 1403e2a5d, rcx+edx.
                Widget_Call_VS<20>(widget,std::uint32_t{0},std::uint32_t{0}); // 1403e2a6e, rcx+edx+r8d.
                Widget_Call_VS<22>(widget,std::uint32_t{0}); // 1403e2a7c, rcx+edx.
                Widget_Call_VS<41>(widget,std::uint32_t{0},std::uint8_t{1},std::uint32_t{0}); // 1403e2a90, rcx+edx+r8b+r9d.
                Widget_Call_VS<41>(widget,std::uint32_t{0},std::uint32_t{0},std::uint32_t{0}); // 1403e2aa4, rcx+edx+r8d+r9d.
                Widget_Call_VS<27>(widget,std::uint32_t{0}); // 1403e2ab2, rcx+edx.
                reimpl::original<void(*)(void*,void*)>(0x1403534a0)(widget,nullptr);
                using Set=void(*)(void*,const char*);
                auto fn=(*static_cast<Set**>(widget))[23];
                const char* text=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034c5e0)(widget,0);
                fn(widget,text); // 1403e2ad5, rcx+rdx returned by accessor.
            }
            Set_Pointer_Slot_RX(widget,nullptr,0);
        }
        if(void* header=Widget_VS(engine::ui::Contained_Widget_Bases[kind]-1)) { Reset_Widget_Header_VS(header); Set_Pointer_Slot_RX(header,nullptr,0); }
        const auto added=Create_Selection_Controls_PL(self,&maps[kind],engine::ui::Contained_Widget_Bases[kind],1,extras[kind]);
        owner->Limits->Limits[kind]=engine::ui::Contained_Widget_Bases[kind]+added;
    }
    Free_Object_Vector_VS(objects);
    for(std::int32_t i=2;i>=0;--i) reimpl::original<void(*)(void*)>(0x1403c5db0)(&maps[i]);
    Free_Object_Vector_VS(parents);
}
REIMPL_REPLACE(0x1403e1b70,leaf::Refresh_Selection_Controls_VS);
} // namespace leaf
