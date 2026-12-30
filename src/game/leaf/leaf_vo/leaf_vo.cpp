#include "game/lua/script/closure_fixups.hpp"
#include "game/behaviors/simple_d/transport_behavior.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/map_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/text/raster_font.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
// Original names unknown unless stated; layouts follow the assigned disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
namespace {
using String=game_stl::String;
using Vector=game_stl::Vector<void*>;
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
struct PairNode { PairNode* Left; PairNode* Parent; PairNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; void* First; void* Second; };
static_assert(offsetof(PairNode,Left)==0); static_assert(offsetof(PairNode,Right)==0x10); static_assert(offsetof(PairNode,Nil)==0x19); static_assert(offsetof(PairNode,First)==0x20); static_assert(offsetof(PairNode,Second)==0x28);
struct RecordNode { RecordNode* Left; RecordNode* Parent; RecordNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::uint8_t Value[24]; };
static_assert(offsetof(RecordNode,Left)==0); static_assert(offsetof(RecordNode,Parent)==8); static_assert(offsetof(RecordNode,Right)==0x10); static_assert(offsetof(RecordNode,Color)==0x18); static_assert(offsetof(RecordNode,Nil)==0x19); static_assert(offsetof(RecordNode,Value)==0x20); static_assert(sizeof(RecordNode)==0x38);
struct Rect { float X,Y,Width,Height; };
static_assert(offsetof(Rect,X)==0); static_assert(offsetof(Rect,Y)==4); static_assert(offsetof(Rect,Width)==8); static_assert(offsetof(Rect,Height)==12);
struct SpatialItem { std::uint8_t Pad[0x28]; Rect Bounds; std::uint8_t Pad38[0x20]; std::uint32_t Id; };
static_assert(offsetof(SpatialItem,Bounds)==0x28); static_assert(offsetof(SpatialItem,Id)==0x58);
struct SpatialNode { Rect Bounds; SpatialNode* Left; SpatialNode* Right; SpatialItem* Item; };
static_assert(offsetof(SpatialNode,Bounds)==0); static_assert(offsetof(SpatialNode,Left)==0x10); static_assert(offsetof(SpatialNode,Right)==0x18); static_assert(offsetof(SpatialNode,Item)==0x20);
struct RegistryOwner { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(RegistryOwner,Registry)==0x18);
struct ChildObject { void* Vtable; std::uint8_t Pad08[0x50]; std::uint32_t Id; std::uint8_t Pad5c[0xa4]; struct EventObject* Events; std::uint8_t Pad108[0x22e]; std::uint8_t Container; std::uint8_t Transport; std::uint8_t Pad338[0xa]; std::uint8_t Special; std::uint8_t Pad343[5]; std::uint8_t Team; };
static_assert(offsetof(ChildObject,Id)==0x58); static_assert(offsetof(ChildObject,Events)==0x100); static_assert(offsetof(ChildObject,Container)==0x336); static_assert(offsetof(ChildObject,Transport)==0x337); static_assert(offsetof(ChildObject,Special)==0x342); static_assert(offsetof(ChildObject,Team)==0x348);
struct EventObject { std::uint8_t Pad[8]; std::uint8_t Dispatcher; };
static_assert(offsetof(EventObject,Dispatcher)==8);
struct AbilityEntry { void* Value; std::uintptr_t Other; };
struct AbilityObject { std::uint8_t Pad[0x3d0]; AbilityEntry Abilities[0x4d]; };
static_assert(offsetof(AbilityObject,Abilities)==0x3d0);
using Objects=DynamicVectorClass<void*>;
void Free_Objects(Objects& v) {
    engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);
    if(v.Vector) {
        if(v.IsAllocated) {
            using GetHeap=HANDLE(*)(); using FreeHeap=BOOL(*)(HANDLE,DWORD,LPVOID);
            (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,v.Vector);
        } else game_stl::Game_Delete(v.Vector,0);
    }
}
bool Overlap(const Rect& a,const Rect& b) { return a.Width+a.X>b.X && a.Height+a.Y>b.Y && b.Width+b.X>a.X && b.Height+b.Y>a.Y; }
void Free_String_Buffer(String& s) { if(s.Capacity>=16) game_stl::Deallocate_Bytes(s.Pointer,s.Capacity+1); }
}
namespace leaf {
void Destroy_Owned_Pair_Tree_VO(void* self,void* allocator,void* root) {
    auto* node=static_cast<PairNode*>(root);
    while(!node->Nil) {
        Destroy_Owned_Pair_Tree_VO(self,allocator,node->Right);
        auto* old=node; node=node->Left;
        // signature from call sites 140241a51/140241a60: RCX smart pointer only, unused result, slot 1.
        if(old->Second) Slot<void(*)(void*)>(old->Second,1)(old->Second);
        if(old->First) Slot<void(*)(void*)>(old->First,1)(old->First);
        game_stl::Game_Delete(old,0x30);
    }
}
REIMPL_REPLACE(0x140241a00,leaf::Destroy_Owned_Pair_Tree_VO);
void* Copy_Record24_Tree_VO(void* self,void* source,void* parent,std::uint8_t tag) {
    auto* sentinel=*static_cast<RecordNode**>(self); auto* src=static_cast<RecordNode*>(source);
    auto* result=sentinel;
    if(!src->Nil) {
        auto* node=static_cast<RecordNode*>(game_stl::Game_New(0x38));
        std::memcpy(node->Value,src->Value,24);
        node->Left=sentinel; node->Right=sentinel; node->Color=0; node->Nil=0; node->Parent=static_cast<RecordNode*>(parent); node->Color=src->Color;
        if(sentinel->Nil) result=node;
        node->Left=static_cast<RecordNode*>(Copy_Record24_Tree_VO(self,src->Left,node,tag));
        node->Right=static_cast<RecordNode*>(Copy_Record24_Tree_VO(self,src->Right,node,tag));
    }
    return result;
}
REIMPL_REPLACE(0x14010c340,leaf::Copy_Record24_Tree_VO);
std::uintptr_t Search_Name_Recursive_VO(void* self,std::uint32_t kind,const char* name,std::uint32_t* found,std::uint32_t* index) {
    *found=0; *index=0xffffffff;
    if(!name) return 0;
    String text{}; text.Size=0; text.Capacity=15;
    const auto length=std::strlen(name);
    if(length<=15) { text.Size=length; std::memmove(text.Buffer,name,length); text.Buffer[length]=0; }
    else Grow_String_Append_SW(&text,length,0,name,length);
    // The original really recurses with the original char pointer, not the temporary string.
    const auto result=Search_Name_Recursive_VO(self,kind,name,found,index);
    Free_String_Buffer(text); return result;
}
REIMPL_REPLACE(0x140217c40,leaf::Search_Name_Recursive_VO);
void Gather_Overlapping_Objects_VO(void* self,const void* rectangle,void* output) {
    auto* node=static_cast<SpatialNode*>(self); const auto& area=*static_cast<const Rect*>(rectangle); auto* out=static_cast<Vector*>(output);
    while(!node->Item) {
        auto* left=node->Left;
        if(Overlap(area,left->Bounds)) Gather_Overlapping_Objects_VO(left,rectangle,output);
        node=node->Right;
        if(!Overlap(area,node->Bounds)) return;
    }
    auto* item=node->Item;
    if(!Overlap(item->Bounds,area)) return;
    auto* object=collision::Find_Object_By_Id((*engine::modes::Manager_Field<RegistryOwner*,0x38>())->Registry,item->Id);
    if(!object) return;
    for(auto* p=out->First;p!=out->Last;++p) if(*p==object) return;
    if(out->Last!=out->End) *out->Last++=object;
    else Insert_Qword_Vector_TB(out,out->Last,reinterpret_cast<const std::uint64_t*>(&object));
}
REIMPL_REPLACE(0x1406b0e60,leaf::Gather_Overlapping_Objects_VO);
void Gather_Eligible_Children_VO(void* self,void* objects,void* output) {
    if(!objects || !output) return; auto* list=static_cast<Objects*>(objects); auto* out=static_cast<Vector*>(output);
    for(std::int32_t i=0;i<list->ActiveCount;++i) {
        auto* object=static_cast<ChildObject*>(list->Vector[i]); if(!object) continue;
        if(object->Container!=0xff) {
            Objects children{}; engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);
            Append_Contained_Objects_CF(object,&children,0);
            Gather_Eligible_Children_VO(self,&children,output); Free_Objects(children);
        } else if(object->Transport!=0xff) {
            auto* children=static_cast<Objects*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            Gather_Eligible_Children_VO(self,children,output);
        } else if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object)) && static_cast<std::uint8_t>(Get_Object_Gate(object))) {
            void* value=object;
            if(out->Last!=out->End) *out->Last++=value;
            else Insert_Qword_Vector_TB(out,out->Last,reinterpret_cast<const std::uint64_t*>(&value));
        }
    }
}
REIMPL_REPLACE(0x1406f6c20,leaf::Gather_Eligible_Children_VO);
bool Dispatch_Child_Event_VO(void* self,void* target,void* argument,const void* name) {
    if(!target || !argument) return false; auto* object=static_cast<ChildObject*>(target);
    if(object->Container!=0xff) {
        Objects children{}; engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers); Append_Contained_Objects_CF(object,&children,0);
        if(children.ActiveCount>1) { Free_Objects(children); return false; }
        for(std::int32_t i=0;i<children.ActiveCount;++i) if(children.Vector[i] && Dispatch_Child_Event_VO(self,children.Vector[i],argument,name)) { Free_Objects(children); return true; }
        Free_Objects(children);
    }
    if(object->Transport!=0xff) {
        auto* children=static_cast<Objects*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
        if(children) for(std::int32_t i=0;i<children->ActiveCount;++i) if(children->Vector[i] && Dispatch_Child_Event_VO(self,children->Vector[i],argument,name)) return true;
    }
    return object->Events && static_cast<std::uint8_t>(Dispatch_Named_Event_UP(&object->Events->Dispatcher,static_cast<const String*>(name)->c_str(),argument,0))==1;
}
REIMPL_REPLACE(0x1402e6fe0,leaf::Dispatch_Child_Event_VO);


}

namespace {
// Lua value: nested pointer vector or scalar/string payload at +0x10.
struct Value { void* Vtable; std::uint8_t Pad08[8]; union { game_stl::Vector<void*> Children; String Text; double Number; std::uint32_t Integer; }; };
static_assert(offsetof(Value,Children)==0x10); static_assert(offsetof(Value,Text)==0x10); static_assert(offsetof(Value,Number)==0x10); static_assert(offsetof(Value,Integer)==0x10);
String Take(String& s) { String result=s; game_stl::Construct_Empty(&s); return result; }
void Append(String& s,const char* text,std::uint64_t length) {
    if(length>s.Capacity-s.Size) { leaf::Grow_String_Append_SW(&s,length,0,text,length); return; }
    auto* buffer=s.Capacity>=16?s.Pointer:s.Buffer; auto old=s.Size; s.Size+=length; std::memmove(buffer+old,text,length); buffer[old+length]=0;
}
template<std::uintptr_t Buffer,void(*Recurse)(void*,std::uint32_t,void*)>
void Print_Value(void* self,std::uint32_t key,void* raw) {
    auto* value=static_cast<Value*>(raw);
    // LuaVar slot 5: tag implementations 14018cec0/14018cee0/14018ceb0 return EAX and consume only RCX.
    const auto kind=Slot<std::uint32_t(*)(void*)>(raw,5)(raw);
    if(kind==2) {
        // LuaVar AddRef/Release slots 0/1 (1401f92b0/1401f92c0): RCX value, result ignored.
        Slot<void(*)(void*)>(raw,0)(raw);
        std::uint32_t i=0;
        if(value->Children.Last-value->Children.First!=0) do {
            auto* child=value->Children.First[i]; if(child) Recurse(self,key,child); ++i;
        } while(i<static_cast<std::uint64_t>(value->Children.Last-value->Children.First));
        Slot<void(*)(void*)>(raw,1)(raw); return;
    }
    if(kind!=4 && kind!=6 && kind!=10) return;
    String scalar{}; scalar.Capacity=15;
    if(kind==4 || kind==10) {
        char* buffer=reimpl::at<char>(Buffer);
        if(kind==4) leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Number);
        else leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value->Integer);
        leaf::Assign_String_TA(&scalar,buffer,std::strlen(buffer));
    }
    String separator{}; separator.Capacity=15; separator.Size=2; separator.Buffer[0]=':'; separator.Buffer[1]=' ';
    String key_text;
    void* symbols=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // signature from call sites 14064e6e9/1406d4729/1406e4139 and clones: RCX symbols, RDX string return buffer, R8D key; slot 5, pointer RAX.
    auto* name=Slot<void*(*)(void*,void*,std::uint32_t)>(symbols,5)(symbols,&key_text,key);
    String prefix; leaf::Concatenate_Moved_Strings_SV(&prefix,0,name,&separator);
    // RDX's uninitialized home byte is an unused allocator tag in 140058010.
    if(kind==6) {
        Append(prefix,value->Text.c_str(),value->Text.Size);
        String line=Take(prefix);
        leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&line);
        game_stl::Tidy(&line); game_stl::Tidy(&prefix); game_stl::Tidy(&key_text); Free_String_Buffer(separator);
    } else {
        String line; leaf::Concatenate_Moved_Strings_SV(&line,0,&prefix,&scalar);
        leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&line);
        game_stl::Tidy(&line); Free_String_Buffer(prefix); game_stl::Tidy(&key_text); game_stl::Tidy(&separator); Free_String_Buffer(scalar);
    }
}
}
namespace leaf {
void Print_Task_Value_VO(void* self,std::uint32_t key,void* value) { Print_Value<0x140b39980,Print_Task_Value_VO>(self,key,value); }
REIMPL_REPLACE(0x14064e620,leaf::Print_Task_Value_VO);
void Print_Goal_Value_VO(void* self,std::uint32_t key,void* value) { Print_Value<0x140b3a930,Print_Goal_Value_VO>(self,key,value); }
REIMPL_REPLACE(0x1406d4660,leaf::Print_Goal_Value_VO);
void Print_Plan_Value_VO(void* self,std::uint32_t key,void* value) { Print_Value<0x140b3ad70,Print_Plan_Value_VO>(self,key,value); }
REIMPL_REPLACE(0x1406e4070,leaf::Print_Plan_Value_VO);
void Sort_Reverse_Goal_Weights_VO(std::uint32_t* end,std::uint32_t* begin,std::int64_t budget,void* weights) {
    while(end-begin>32) {
        if(budget<=0) {
            reimpl::original<void(*)(std::uint32_t*,std::uint32_t*,const void*)>(0x1406c6fa0)(end,begin,weights);
            while(end-begin>=2) { auto value=*begin; *begin=end[-1]; Sift_Reverse_Goal_Heap_LB(end,0,static_cast<std::uint64_t>(end-(begin+1)),&value,weights); ++begin; }
            return;
        }
        struct Partition { std::uint32_t* First; std::uint32_t* Last; } part;
        Partition_Goal_Weights_OF(&part,end,begin,weights); budget=(budget>>1)+(budget>>2);
        if(end-part.First<part.Last-begin) { Sort_Reverse_Goal_Weights_VO(end,part.First,budget,weights); end=part.Last; }
        else { Sort_Reverse_Goal_Weights_VO(part.Last,begin,budget,weights); begin=part.First; }
    }
    if(end==begin || end-1==begin) return;
    for(auto* p=end-2;;--p) {
        auto value=*p; auto* next=p+1;
        const float a=Query_Goal_Record_Weight_CX(weights,value);
        const float b=Query_Goal_Record_Weight_CX(weights,end[-1]);
        if(b>a) {
            for(auto* q=p;q+1!=end;++q) *q=q[1]; end[-1]=value;
        } else {
            auto neighbor=*next;
            float left=Query_Goal_Record_Weight_CX(weights,value);
            float right=Query_Goal_Record_Weight_CX(weights,neighbor);
            while(right>left) {
                next[-1]=*next; ++next; neighbor=*next;
                left=Query_Goal_Record_Weight_CX(weights,value); right=Query_Goal_Record_Weight_CX(weights,neighbor);
            }
            next[-1]=value;
        }
        if(p==begin) break;
    }
}
REIMPL_REPLACE(0x1406c76f0,leaf::Sort_Reverse_Goal_Weights_VO);
void Gather_Matching_Files_VO(void* output,const char* directory,const char* pattern) {
    char search[0x110]; char path[0x110];
    // Original frame reserves 0x140 bytes for the find record; filename begins at +0x2c.
    struct FindData { std::uint32_t Attributes; std::uint8_t Pad04[0x28]; char Name[0x114]; } data;
    static_assert(offsetof(FindData,Attributes)==0); static_assert(offsetof(FindData,Name)==0x2c); static_assert(sizeof(FindData)==0x140);
    std::strcpy(search,directory); std::strcat(search,pattern);
    void* state=Find_First_Archive_File_UL(The_Archive_Manager(),search,&data);
    if(state==reinterpret_cast<void*>(~std::uintptr_t{})) return;
    struct SearchGuard {void* State;~SearchGuard(){engine_io::Close_Search(The_Archive_Manager(),State);}} guard{state};
    auto* out=static_cast<game_stl::Vector<String>*>(output);
    do {
        if(data.Name[0]=='.' && (data.Name[1]==0 || (data.Name[1]=='.' && data.Name[2]==0))) continue;
        std::strcpy(path,directory); std::strcat(path,data.Name);
        if(data.Attributes&0x10) { std::memcpy(path+std::strlen(path),"\\",2); Gather_Matching_Files_VO(output,path,pattern); }
        else {
            String text{}; text.Capacity=15; struct TextGuard{String& Text;~TextGuard(){game_stl::Tidy(&Text);}} textGuard{text}; Assign_String_TA(&text,path,std::strlen(path));
            if(out->Last!=out->End) { auto* slot=out->Last; slot->Pointer=nullptr; slot->Size=0; slot->Capacity=0; *slot=text; game_stl::Construct_Empty(&text); ++out->Last; }
            else { Insert_String_Move_Reallocate_TD(out,out->Last,&text); }
        }
    } while(Find_Next_Archive_Or_Disk_File_UO(The_Archive_Manager(),state,&data));

}
REIMPL_REPLACE(0x14004f350,leaf::Gather_Matching_Files_VO);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/core/debug.hpp"
namespace {
struct NamedRecord { String Name; std::uint32_t Crc; std::uint32_t Pad24; std::uint8_t FromPreset; };
static_assert(offsetof(NamedRecord,Name)==0); static_assert(offsetof(NamedRecord,Crc)==0x20); static_assert(offsetof(NamedRecord,FromPreset)==0x28);
struct MarketItem { void* Vtable; String Name; std::uint8_t Pad28[0x38]; DynamicVectorClass<String> Names; DynamicVectorClass<std::uint32_t> Hashes; std::uint8_t Pad90[0x28]; std::uint32_t Crc; };
static_assert(offsetof(MarketItem,Name)==8); static_assert(offsetof(MarketItem,Names)==0x60); static_assert(offsetof(MarketItem,Hashes)==0x78); static_assert(offsetof(MarketItem,Crc)==0xb8);
void Empty(String& s) { s.Pointer=nullptr; s.Size=0; s.Capacity=15; }
void Cursor_Name(void* cursor,String& out) { leaf::Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&out)); }
void Cursor_Text(void* cursor,String& out) { leaf::Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&out)); }
bool Children(void* cursor) { return engine_xml::Has_Children(cursor); }
std::int32_t Enter(void* cursor) { return static_cast<std::int32_t>(engine_xml::Enter(cursor)); }
void Exit(void* cursor) { engine_xml::Leave(cursor); }
bool Dispatch_Property(std::uintptr_t address,String& key,String& value,void* self,void* cursor) {
    using Fn=std::uint64_t(*)(void*,std::uint64_t,std::uint64_t,std::uint64_t,std::uint64_t,bool);
    return static_cast<std::uint8_t>(reimpl::original<Fn>(address)(static_cast<void*>(foundation::Property_Indexes()),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false))!=0;
}
bool Is_TBD(const String& s) { return s.Size==3 && s.c_str()[0]=='T' && s.c_str()[1]=='B' && s.c_str()[2]=='D'; }
void Clear_Text(String& s) { s.Size=0; (s.Capacity>=16?s.Pointer:s.Buffer)[0]=0; }
void Upper_Small(String& s,char (&buffer)[1024]) {
    if(s.Size>=1024) return; std::strcpy(buffer,s.c_str());
    foundation::Uppercase(buffer);
    leaf::Assign_String_TA(&s,buffer,std::strlen(buffer));
}
}
namespace leaf {
void Parse_Terrain_Decal_FX_VO(void* self,void* cursor){engine::graphics::Parse_Decal_FX_Definition(self,cursor);}
REIMPL_REPLACE(0x1405f0880,leaf::Parse_Terrain_Decal_FX_VO);

void Parse_Black_Market_Item_VO(void* self,void* cursor) {
    engine::resources::Parse_Black_Market_Item(self,cursor);
}
REIMPL_REPLACE(0x1405b0170,leaf::Parse_Black_Market_Item_VO);
}

namespace {
struct CrcNode { CrcNode* Left; CrcNode* Parent; CrcNode* Right; std::uint8_t Color,Nil,Pad1a[6]; std::uint32_t Crc; std::uint8_t Pad24[4]; String Name; };
static_assert(offsetof(CrcNode,Left)==0); static_assert(offsetof(CrcNode,Parent)==8); static_assert(offsetof(CrcNode,Right)==0x10); static_assert(offsetof(CrcNode,Color)==0x18); static_assert(offsetof(CrcNode,Nil)==0x19); static_assert(offsetof(CrcNode,Crc)==0x20); static_assert(offsetof(CrcNode,Name)==0x28); static_assert(sizeof(CrcNode)==0x48);
struct CrcTree { CrcNode* Head; std::uint64_t Size; };
static_assert(offsetof(CrcTree,Head)==0); static_assert(offsetof(CrcTree,Size)==8);
// The adjacent interface indices at +336 and +337 share one word.
bool Has_Fleet(const GameObjectClass* object) {
    return static_cast<std::uint8_t>(object->Unknown330[3]) != 0xff;
}
bool Has_Transport(const GameObjectClass* object) {
    return (static_cast<std::uint16_t>(object->Unknown330[3]) >> 8) != 0xff;
}
struct Record16 { std::uint64_t First,Second; };
static_assert(sizeof(Record16)==16);
}
namespace leaf {
void Parse_Hero_Clash_Type_VO(void* self,void* cursor) {
engine::modes::Parse_Hero_Clash_Type(*static_cast<engine::modes::Hero_Clash_Type*>(self),cursor);
}
REIMPL_REPLACE(0x140480f00,leaf::Parse_Hero_Clash_Type_VO);
float Get_Fleet_Size_VO(void* self, std::uint8_t include) {
    auto* object = static_cast<GameObjectClass*>(self);
    if (!include && Has_Transport(object)) {
        auto* transport = static_cast<TransportBehaviorClass*>(object->Get_Interface(TransportBehaviorClass::kBehaviorType));
        if (transport && transport->Owner && transport->Owner->TransportData) {
            if (auto* type = gameobject::Transport_Definition(transport, transport->Owner))
                return Get_Type_Scaled_Value_MC(type);
        }
    }
    if (!Has_Fleet(object)) return Get_Type_Scaled_Value_MC(object->Type);
    if (!object->FleetData) return 0;

    // Snapshot before querying any child behavior. A nested squadron contributes
    // its own definition once, never the individual ratings of its members.
    foundation::OwnedTrivialVector<GameObjectClass*> members;
    const auto& source = object->FleetData->Objects;
    if (source.Count() > 0) {
        foundation::resize_trivial_vector(members.Storage(),source.Count(),true,false);
        std::memcpy(members.Vector,source.Vector,sizeof(GameObjectClass*)*source.Count());
    }
    float sum = 0;
    for (int i = 0; i < members.Count(); ++i) {
        auto* child = members[i];
        if (!Has_Fleet(child)) {
            if (include || Has_Transport(child)) sum += Get_Fleet_Size_VO(child, include);
        } else if (include && child->FleetData && child->FleetData->Type) {
            sum += Get_Type_Scaled_Value_MC(child->FleetData->Type);
        }
    }
    return sum;
}
REIMPL_REPLACE(0x140395d10,leaf::Get_Fleet_Size_VO);
void Sort_Records16_VO(void* first,void* last,std::int64_t budget,std::uintptr_t (*compare)(const void*,const void*)) {
    auto* begin=static_cast<Record16*>(first); auto* end=static_cast<Record16*>(last);
    // signature from call sites 1402d9263, 1402d9306, 1402d9379, 1402d9429, 1402d9446:
    // RCX/RDX record pointers, AL predicate. Upper RAX bits are ignored.
    auto less=[compare](const Record16* a,const Record16* b) { return static_cast<std::uint8_t>(compare(a,b))!=0; };
    while(end-begin>32) {
        if(budget<=0) {
            const auto count=end-begin; auto parent=count/2; const auto bottom=(count-1)/2;
            while(parent>0) {
                --parent; Record16 value=begin[parent]; auto hole=parent;
                while(hole<bottom) { auto child=2*hole+2; if(less(begin+child,begin+child-1)) --child; begin[hole]=begin[child]; hole=child; }
                if(hole==bottom && (count&1)==0) { begin[hole]=begin[count-1]; hole=count-1; }
                while(parent<hole) { auto up=(hole-1)/2; if(!less(begin+up,&value)) break; begin[hole]=begin[up]; hole=up; }
                begin[hole]=value;
            }
            while(end-begin>=2) { --end; Record16 value=*end; *end=*begin; Sift_Record_Heap_OU(begin,0,static_cast<std::uint64_t>(end-begin),&value,compare); }
            return;
        }
        struct Partition { Record16* First; Record16* Last; } part;
        Partition_Records16_PR(&part,begin,end,compare); budget=(budget>>1)+(budget>>2);
        if(part.First-begin<end-part.Last) { Sort_Records16_VO(begin,part.First,budget,compare); begin=part.Last; }
        else { Sort_Records16_VO(part.Last,end,budget,compare); end=part.First; }
    }
    if(begin==end) return;
    for(auto* p=begin+1;p!=end;++p) {
        Record16 value=*p;
        if(less(&value,begin)) { std::memmove(begin+1,begin,static_cast<std::size_t>(p-begin)*16); *begin=value; }
        else { auto* q=p; auto* prev=p-1; while(less(&value,prev)) { *q=*prev; q=prev; --prev; } *q=value; }
    }
}
REIMPL_REPLACE(0x1402d9170,leaf::Sort_Records16_VO);
}

#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
namespace {
struct LobbyPanel { std::uint32_t Unknown; std::int32_t Dialog; std::uint32_t NextLine; };
static_assert(offsetof(LobbyPanel,Dialog)==4); static_assert(offsetof(LobbyPanel,NextLine)==8);
void Free_Wide_Buffer(game_stl::WString& s) { if(s.Capacity>=8) game_stl::Deallocate_Bytes(s.Pointer,(s.Capacity+1)*2); }
}
namespace leaf {
void Join_Selected_Lobby_VO(void* self) {
    auto* panel=static_cast<LobbyPanel*>(self);
    String name{}; name.Capacity=15; name.Size=13; std::memcpy(name.Buffer,"IDC_GAME_LIST",14);
    game_stl::WString selected{}; selected.Capacity=7;
    const auto id=static_cast<std::int64_t>(static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),panel->Dialog,reinterpret_cast<const std::string*>(&name),&selected,nullptr,nullptr,nullptr)));
    Free_String_Buffer(name);
    if(id==(std::int32_t{-1})) {
        float color[4]; Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(10)));
        String chat; chat.Pointer=static_cast<char*>(game_stl::Game_New(32)); chat.Size=22; chat.Capacity=31;
        std::memcpy(chat.Pointer,reimpl::at<const void>(0x1407ffd10),22); chat.Pointer[22]=0;
        const auto line=panel->NextLine++;
        void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LAN_LOBBY_SELECT_GAME_FIRST");
        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),panel->Dialog,reinterpret_cast<const std::string*>(&chat),text,line,color,color,0,0,1,0);
        Free_String_Buffer(chat);
    } else {
        void* network=static_cast<void*>(engine::steam::Get_Lobby());
        const auto password_required=reimpl::original<std::uint8_t(*)(void*,std::int64_t)>(0x14006d690)(network,id);
        game_stl::WString password{}; password.Capacity=7; Assign_Wide_Text_TC(&password,L"",0);
        if(password_required) { Show_Enter_Password_VC(static_cast<std::uintptr_t>(id),&password); Free_Wide_Buffer(password); }
        else {
            std::uint32_t reason;
            network=static_cast<void*>(engine::steam::Get_Lobby());
            const auto joined=Join_Cached_Lobby_NO(network,id,&password,&reason); Free_Wide_Buffer(password);
            if(!joined) Report_Join_Failure_VK(self,static_cast<std::int32_t>(reason));
            else { game_stl::WString empty{}; empty.Capacity=7; Assign_Wide_Text_TC(&empty,L"",0); Show_Internet_Wait_Dialog_VG(&empty,3,5000); }
        }
    }
    Free_Wide_Buffer(selected);
}
REIMPL_REPLACE(0x1400266c0,leaf::Join_Selected_Lobby_VO);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <memory>
#include <stdexcept>
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct LuaHeader { void* Vtable; std::uint32_t Refs; std::uint32_t Pad; };
static_assert(offsetof(LuaHeader,Refs)==8); static_assert(sizeof(LuaHeader)==16);
struct LuaScalar { LuaHeader Header; std::uint64_t Data; };
static_assert(offsetof(LuaScalar,Data)==0x10);
struct LuaArray { LuaHeader Header; Vector Items; };
static_assert(offsetof(LuaArray,Items)==0x10);
struct LuaString { LuaHeader Header; String Text; };
static_assert(offsetof(LuaString,Text)==0x10);
struct RefPair { void* Key; void* Value; };
static_assert(sizeof(RefPair)==16); static_assert(offsetof(RefPair,Key)==0); static_assert(offsetof(RefPair,Value)==8);
struct PendingMap { void* Map; game_stl::Vector<RefPair> Pairs; };
static_assert(sizeof(PendingMap)==0x20); static_assert(offsetof(PendingMap,Map)==0); static_assert(offsetof(PendingMap,Pairs)==8);
using LuaFixup=engine::lua::Closure_Fixup;
// LuaVar slots 0/1 AddRef/Release. Signatures from the call sites in 14024ab30:
// only RCX is consumed; results are ignored. Implementations increment/decrement Refs.
void Release_Lua(void* p) { if(p) Slot<void(*)(void*)>(p,1)(p); }
void Assign_Lua(void** out,void* p) { if(*out!=p) { Release_Lua(*out); *out=p; if(p) Slot<void(*)(void*)>(p,0)(p); } }
// A collection may own further arrays with deferred writes. On parse or enqueue
// failure, retire the whole subtree before releasing any of its storage. Keep
// foundation indices stable for notification records and preserve older loads.
struct Lua_Collection_Load {
    game_stl::Vector<LuaFixup>& Closures=engine::lua::Closure_Fixups();
    std::uint64_t FirstClosure=Closures.size();
    std::int32_t References[2]{foundation::reference_fixup_queue(false).ActiveCount,
                               foundation::reference_fixup_queue(true).ActiveCount};
    std::int32_t Notifications[2]{foundation::reference_notification_queue(false).ActiveCount,
                                  foundation::reference_notification_queue(true).ActiveCount};
    bool Published=false;
    ~Lua_Collection_Load() {
        if(Published)return;
        if(Closures.size()>FirstClosure)Closures.Last=Closures.First+FirstClosure;
        for(int mode=0;mode<2;++mode) {
            auto& refs=foundation::reference_fixup_queue(mode!=0);
            auto& notices=foundation::reference_notification_queue(mode!=0);
            for(auto i=References[mode];i<refs.ActiveCount;++i)refs.Vector[i].destination=0;
            for(auto i=Notifications[mode];i<notices.ActiveCount;++i)notices.Vector[i].destination=0;
        }
    }
};
bool Read_Lua_Count(ChunkReaderClass* reader,std::uint32_t kind,std::int32_t& count) {
    if(!reader->Open_Chunk())return false;
    const bool read=reader->Cur_Chunk_Id()==kind && reader->Read(&count,4,nullptr);
    if(!reader->Close_Chunk() || !read || count<0)return false;
    // Even a nil value needs a chunk header, mode and saved identity.
    const auto remaining=reader->Cur_Chunk_Length()-reader->Counters[reader->Depth-1];
    return static_cast<std::uint32_t>(count)<=remaining/(kind==1?40u:20u);
}
void Queue_Lua_Closure(std::uint64_t identity,std::uint32_t type,void** out) {
    auto& queue=engine::lua::Closure_Fixups();
    if(queue.Last==queue.End) {
        const auto count=queue.size();
        if(count>=INT32_MAX)throw std::length_error("Lua closure queue too large");
        const auto capacity=count?count+count/2+1:0x1000;
        auto* data=static_cast<LuaFixup*>(game_stl::Allocate_Bytes(capacity*sizeof(LuaFixup)));
        if(count) {
            const auto bytes=count*sizeof(LuaFixup);
            std::memcpy(data,queue.First,bytes);
            foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(queue.First),
                                                              bytes,reinterpret_cast<std::uintptr_t>(data));
            game_stl::Free_Storage(&queue);
        }
        queue={data,data+count,data+capacity};
    }
    // Both modes resolve their identities before the alternate completion pass.
    // Run the shared resolver there so neither mode can free its map pairs first.
    if(queue.Last==queue.First)
        foundation::append_completion_callback(true,reinterpret_cast<void*>(&leaf::Resolve_Lua_Closure_Fixups_MO),nullptr);
    *queue.Last={reinterpret_cast<void*>(identity),type,0,out,nullptr};
    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(queue.Last),identity,0,0);
    ++queue.Last;
}
}
namespace leaf {
std::uint8_t Load_Lua_Value_VO(void* source,void** out,void* script) {
    auto* reader=static_cast<ChunkReaderClass*>(source); std::uint64_t saved=0; std::uint32_t mode=0;
    if(!reader->Open_Chunk())return 0;
    const bool header=reader->Cur_Chunk_Id()==6 && reader->Read(&mode,4,nullptr) && reader->Read(&saved,8,nullptr);
    if(!reader->Close_Chunk() || !header)return 0;
    if(mode==3)return 1;
    if(mode==1) { if(*out) { Release_Lua(*out); *out=nullptr; } Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(out),0x10,saved,0,0); return 1; }
    if(mode!=2 || !reader->Open_Chunk()) return 0;
    const auto kind=reader->Cur_Chunk_Id(); void* registered=nullptr;
    if(kind==8) {
        std::uint32_t type=0; std::uint64_t identity=0;
        const bool read=reader->Read(&type,4,nullptr) && reader->Read(&identity,8,nullptr);
        if(!reader->Close_Chunk() || !read)return 0;
        Queue_Lua_Closure(identity,type,out);
        return 1;
    }
    if(kind==9) {
        const auto loaded=Load_Lua_User_Value_NO(reader,script,out,nullptr);
        return reader->Close_Chunk() && loaded;
    }
    if(kind==1 || kind==2) {
        std::int32_t count=0;
        if(!Read_Lua_Count(reader,kind,count)) { reader->Close_Chunk(); return 0; }
        if(kind==1) {
            std::unique_ptr<PendingMap,decltype(&Destroy_Pending_Lua_Pairs_WD)> pending(
                static_cast<PendingMap*>(game_stl::Game_New(sizeof(PendingMap))),Destroy_Pending_Lua_Pairs_WD);
            *pending={};
            Lua_Collection_Load load;
            Assign_Lua(&pending->Map,engine::lua::New_Map_Value());
            if(count)Resize_RefPair_Reallocate_SS(&pending->Pairs,count);
            for(auto* pair=pending->Pairs.First;pair!=pending->Pairs.Last;++pair) {
                if(!Load_Lua_Value_VO(reader,&pair->Key,script) || !Load_Lua_Value_VO(reader,&pair->Value,script)) {
                    reader->Close_Chunk();
                    return 0;
                }
            }
            if(!reader->Close_Chunk())return 0;
            // Children must commit first. Keep local ownership until append succeeds.
            registered=pending->Map;
            Queue_Pending_Lua_Pairs_WD(pending.get());
            pending.release();
            load.Published=true;
            Assign_Lua(out,registered);
        } else {
            auto destroy=[](LuaArray* array) noexcept { engine::lua::Delete_Table_Value(array,1); };
            std::unique_ptr<LuaArray,decltype(destroy)> array(
                static_cast<LuaArray*>(game_stl::Game_New(sizeof(LuaArray))),destroy);
            engine::lua::Initialize_Table_Header(array.get());
            array->Items={};
            Lua_Collection_Load load;
            Resize_Reference_Vector_TX(&array->Items,count,0,0);
            for(auto** item=array->Items.First;item!=array->Items.Last;++item) {
                if(!Load_Lua_Value_VO(reader,item,script)) { reader->Close_Chunk(); return 0; }
            }
            if(!reader->Close_Chunk())return 0;
            Assign_Lua(out,array.get());
            registered=array.release();
            load.Published=true;
        }
        foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(registered));
        return 1;
    } else if(kind==6) {
        std::int32_t count=0;
        if(!reader->Read(&count,4,nullptr) || count<0 || static_cast<std::uint32_t>(count)>reader->Cur_Chunk_Length()-4) {
            reader->Close_Chunk();
            return 0;
        }
        auto destroy=[](LuaString* value) noexcept { engine::lua::Delete_String_Value(value,1); };
        std::unique_ptr<LuaString,decltype(destroy)> value(
            static_cast<LuaString*>(game_stl::Game_New(sizeof(LuaString))),destroy);
        engine::lua::Initialize_String_Header(value.get());
        auto& text=value->Text; Empty(text);
        const auto size=static_cast<std::uint64_t>(count);
        if(size>text.Size) { const auto extra=size-text.Size; if(extra>text.Capacity-text.Size) Grow_String_Fill_SX(&text,extra,0,extra,0); else { auto* buffer=text.Capacity>=16?text.Pointer:text.Buffer; const auto old=text.Size; text.Size=size; std::memset(buffer+old,0,static_cast<std::size_t>(extra)); buffer[size]=0; } }
        else { text.Size=size; (text.Capacity>=16?text.Pointer:text.Buffer)[size]=0; }
        if(!reader->Read(text.Capacity>=16?text.Pointer:text.Buffer,count,nullptr)) { reader->Close_Chunk(); return 0; }
        Assign_Lua(out,value.get());
        registered=value.release();
    } else if(kind==3 || kind==4 || kind==5 || kind==10) {
        std::uint64_t payload=0;
        if(kind!=3 && !reader->Read(&payload,kind==5?1:8,nullptr)) { reader->Close_Chunk(); return 0; }
        auto* value=static_cast<LuaScalar*>(game_stl::Game_New(0x18));
        if(value) {
            value->Header.Refs=0;
            if(kind==5)engine::lua::Initialize_Bool_Header(value);else if(kind==4)engine::lua::Initialize_Number_Header(value);else engine::lua::Initialize_Pointer_Header(value,kind==3?engine::lua::Pointer_Kind::Pointer:engine::lua::Pointer_Kind::Void_Pointer);
            value->Data=payload;
        }
        Assign_Lua(out,value); registered=*out;
    } else { return reader->Close_Chunk(); }
    foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(registered)); return reader->Close_Chunk();
}
REIMPL_REPLACE(0x14024ab30,leaf::Load_Lua_Value_VO);
}

// Font selection policy is owned by game/text/font_policy.cpp.
