#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/component_tables.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/type_tag_registry.hpp"
#include <exception>
#include "game/foundation/property_registry.hpp"
#include "game/foundation/type_name_scratch.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/terrain_tree.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/xml/document.hpp"
#include "game/net/firewall.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include <winsock2.h>
#include <windows.h>
#include <oleauto.h>
#include "leaf_api_vm.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox_sort.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include <cstring>
#include <cstddef>

namespace {
// Original class names unknown: layouts follow the named instruction operands.
struct Hierarchy_Type_VM { std::uint8_t pad[0x410]; std::int32_t Id; };
static_assert(offsetof(Hierarchy_Type_VM, Id)==0x410);
struct Hierarchy_Metadata_VM { std::uint8_t pad[0x1107]; std::uint8_t Propagate; Hierarchy_Type_VM* Left; Hierarchy_Type_VM* Right; };
static_assert(offsetof(Hierarchy_Metadata_VM, Propagate)==0x1107);
static_assert(offsetof(Hierarchy_Metadata_VM, Left)==0x1108);
static_assert(offsetof(Hierarchy_Metadata_VM, Right)==0x1110);
struct Hierarchy_VM { std::uint8_t pad[0x100]; void* Owner; std::uint8_t gap[0x10]; Hierarchy_Metadata_VM* Type; std::uint8_t tail[0x1ac]; std::uint8_t Flag; };
static_assert(offsetof(Hierarchy_VM, Owner)==0x100);
static_assert(offsetof(Hierarchy_VM, Type)==0x118);
static_assert(offsetof(Hierarchy_VM, Flag)==0x2cc);
struct Binary_Index_VM { std::uint8_t pad[0x28]; game_stl::Vector<std::uint32_t> Indices; Binary_Index_VM* Left; Binary_Index_VM* Right; };
static_assert(offsetof(Binary_Index_VM, Indices)==0x28);
static_assert(offsetof(Binary_Index_VM, Left)==0x40);
static_assert(offsetof(Binary_Index_VM, Right)==0x48);
// TextButtonComponentClass (RTTI at vtable 0x140864180), destructor operands.
struct Text_Button_VM {
    void* Vtable; std::uint8_t base[0x5f8]; void* Child;
    game_stl::WString Text[3]; std::uint8_t gap668[8]; void* RecordA;
    std::uint8_t gap678[0xc]; std::uint8_t MemberA[0x3c]; void* RecordB;
    std::uint8_t gap6c8[0xc]; std::uint8_t MemberB[0x3c]; void* RecordC;
    std::uint8_t gap718[0xc]; std::uint8_t MemberC[0x74]; void* Resource;
    std::uint8_t gap7a0[8]; void* Raster;
};
static_assert(offsetof(Text_Button_VM, Child)==0x600);
static_assert(offsetof(Text_Button_VM, Text)==0x608);
static_assert(offsetof(Text_Button_VM, RecordA)==0x670);
static_assert(offsetof(Text_Button_VM, MemberA)==0x684);
static_assert(offsetof(Text_Button_VM, RecordB)==0x6c0);
static_assert(offsetof(Text_Button_VM, MemberB)==0x6d4);
static_assert(offsetof(Text_Button_VM, RecordC)==0x710);
static_assert(offsetof(Text_Button_VM, MemberC)==0x724);
static_assert(offsetof(Text_Button_VM, Resource)==0x798);
static_assert(offsetof(Text_Button_VM, Raster)==0x7a8);
struct Qword_Node_VM { Qword_Node_VM* Next; Qword_Node_VM* Prev; std::uint64_t Key; };
static_assert(offsetof(Qword_Node_VM, Next)==0);
static_assert(offsetof(Qword_Node_VM, Prev)==8);
static_assert(offsetof(Qword_Node_VM, Key)==0x10);
struct Patch_Node_VM {
    std::int32_t HeightIndex, X, Y; float Box[4]; float Plane[3]; float Split;
    std::uint32_t unused; Patch_Node_VM* Left; Patch_Node_VM* Right;
};
static_assert(offsetof(Patch_Node_VM, HeightIndex)==0);
static_assert(offsetof(Patch_Node_VM, X)==4);
static_assert(offsetof(Patch_Node_VM, Y)==8);
static_assert(offsetof(Patch_Node_VM, Box)==0xc);
static_assert(offsetof(Patch_Node_VM, Plane)==0x1c);
static_assert(offsetof(Patch_Node_VM, Split)==0x28);
static_assert(offsetof(Patch_Node_VM, Left)==0x30);
static_assert(offsetof(Patch_Node_VM, Right)==0x38);
static_assert(sizeof(Patch_Node_VM)==0x40);
struct Patch_Owner_VM { void* Terrain; std::uint8_t pad[0x28]; std::int32_t OffsetX, OffsetY; std::uint8_t gap[0x90]; float (*Heights)[2]; };
static_assert(offsetof(Patch_Owner_VM, Terrain)==0);
static_assert(offsetof(Patch_Owner_VM, OffsetX)==0x30);
static_assert(offsetof(Patch_Owner_VM, OffsetY)==0x34);
static_assert(offsetof(Patch_Owner_VM, Heights)==0xc8);
struct Patch_Ray_VM { std::uint8_t pad[0x24]; float Direction[3]; };
static_assert(offsetof(Patch_Ray_VM, Direction)==0x24);
struct Box_Item_VM { std::uint8_t pad[0x2c]; float Box[6]; };
static_assert(offsetof(Box_Item_VM, Box)==0x2c);
struct Box_Node_VM { float Box[6]; game_stl::Vector<std::uint64_t> Items; Box_Node_VM* Left; Box_Node_VM* Right; };
static_assert(offsetof(Box_Node_VM, Box)==0);
static_assert(offsetof(Box_Node_VM, Items)==0x18);
static_assert(offsetof(Box_Node_VM, Left)==0x30);
static_assert(offsetof(Box_Node_VM, Right)==0x38);
// LuaValue variants share a vtable and a payload beginning at +0x10.
struct Lua_Value_VM { void** Vtable; std::uint64_t unused; union { double Number; std::uint32_t Integer; game_stl::String Text; game_stl::Vector<void*> Children; }; };
static_assert(offsetof(Lua_Value_VM, Number)==0x10);
static_assert(offsetof(Lua_Value_VM, Integer)==0x10);
static_assert(offsetof(Lua_Value_VM, Text)==0x10);
static_assert(offsetof(Lua_Value_VM, Children)==0x10);
}
namespace leaf {
void Destroy_Binary_Index_VM(void* self) {
    auto* node=static_cast<Binary_Index_VM*>(self);
    if (auto* child=node->Left) { Destroy_Binary_Index_VM(child); game_stl::Game_Delete(child,0x50); node->Left=nullptr; }
    if (auto* child=node->Right) { Destroy_Binary_Index_VM(child); game_stl::Game_Delete(child,0x50); node->Right=nullptr; }
    if (node->Indices.First) game_stl::Free_Storage(&node->Indices);
}
REIMPL_REPLACE(0x1401a32d0, leaf::Destroy_Binary_Index_VM);
std::uintptr_t Destroy_Text_Button_VM(void* self) {
    auto* button=static_cast<Text_Button_VM*>(self);
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::TextButton);
    if (button->Raster) Release_Cached_Raster_QJ(engine::text::Font_Manager(),button->Raster);
    button->Raster=nullptr;
    if (void* child=button->Child) { Destroy_Text_Button_VM(child); game_stl::Game_Delete(child,0x7e8); button->Child=nullptr; }
    if (void* record=button->RecordA) { Destroy_Text_Record_OZ(record); game_stl::Game_Delete(record,0x50); button->RecordA=nullptr; }
    if (void* record=button->RecordB) { Destroy_Text_Record_OZ(record); game_stl::Game_Delete(record,0x50); button->RecordB=nullptr; }
    if (void* record=button->RecordC) { Destroy_Text_Record_OZ(record); game_stl::Game_Delete(record,0x50); button->RecordC=nullptr; }
    // Signature from call site 0x14034b02c: only rcx is defined; slot 1 releases the resource.
    if (void* resource=button->Resource) {(*static_cast<void (***)(void*)>(resource))[1](resource);button->Resource=nullptr;}



    Tidy_WString_Member_Entry(&button->Text[2]); Tidy_WString_Member_Entry(&button->Text[1]); Tidy_WString_Member_Entry(&button->Text[0]);
    return ButtonComponent_Destroy_PS(self);
}
REIMPL_REPLACE(0x14034af40, leaf::Destroy_Text_Button_VM);
void* Sort_Qword_List_VM(void* first, std::uint64_t count, std::uint8_t predicate) {
    auto** head=static_cast<Qword_Node_VM**>(first);
    if (!count) return *head;
    if (count==1) return (*head)->Next;
    auto* middle=static_cast<Qword_Node_VM*>(Sort_Qword_List_VM(head,count>>1,predicate));
    auto* end=static_cast<Qword_Node_VM*>(Sort_Qword_List_VM(&middle,count-(count>>1),predicate));
    auto* left=*head; auto* result=left;
    if (middle->Key<left->Key) result=middle;
    else { do { left=left->Next; if (left==middle) { *head=result; return end; } } while (middle->Key>=left->Key); }
    for (;;) {
        auto* run=middle;
        do { middle=middle->Next; } while (middle!=end && middle->Key<left->Key);
        auto* before=run->Prev; before->Next=middle;
        auto* last=middle->Prev; last->Next=left;
        auto* previous=left->Prev; previous->Next=run;
        left->Prev=last; middle->Prev=before; run->Prev=previous;
        if (middle==end) break;
        do { left=left->Next; if (left==middle) { *head=result; return end; } } while (middle->Key>=left->Key);
    }
    *head=result; return end;
}
REIMPL_REPLACE(0x14048c630, leaf::Sort_Qword_List_VM);
bool Trace_Patch_Tree_VM(void* self, void* raw_node, void* raw_ray, void* hit) { return engine::graphics::Trace_Terrain_Patch_Tree(self,raw_node,raw_ray,hit); }
void Collect_Box_Objects_VM(void* self,const void* box,void* output,std::uint8_t contained) {
    auto* node=static_cast<Box_Node_VM*>(self); auto* result=static_cast<game_stl::Vector<std::uint64_t>*>(output);
    for (;;) {
        auto* item=node->Items.First;
        if (item==node->Items.Last && !node->Left && !node->Right) return;
        std::uint32_t relation=contained?2:Classify_Box_Against_Box_BV(box,node->Box);
        if (relation==1) return;
        if (relation==2) {
            for (;item!=node->Items.Last;++item) {
                if (result->Last==result->End) Insert_Qword_Vector_TB(result,result->Last,item);
                else { *result->Last=*item; ++result->Last; }
            }
            if (node->Left) Collect_Box_Objects_VM(node->Left,box,output,1);
            node=node->Right; if (!node) return; contained=1;
        } else {
            const auto count=static_cast<std::uint32_t>(node->Items.Last-node->Items.First);
            for (std::uint64_t i=0;i<count;++i) {
                auto value=node->Items.First[i];
                if (i+1<count) Prefetch_If_Enabled_RW(reinterpret_cast<Box_Item_VM*>(node->Items.First[i+1])->Box);
                if (Classify_Box_Against_Box_BV(box,reinterpret_cast<Box_Item_VM*>(value)->Box)!=1) {
                    if (result->Last==result->End) Insert_Qword_Vector_TB(result,result->Last,&value);
                    else { *result->Last=value; ++result->Last; }
                }
            }
            if (node->Left) Collect_Box_Objects_VM(node->Left,box,output,0);
            node=node->Right; if (!node) return; contained=0;
        }
    }
}
REIMPL_REPLACE(0x14020fef0, leaf::Collect_Box_Objects_VM);
}

namespace {
// Each indirect signature follows the call site: type uses eax; begin/end
// use only rcx; label lookup defines rcx, rdx (string result), and r8d.
// A: 1407381a8/1407387ec/140738837/140738249 (slot 5/0/1/5).
// B: 140731838/140731e7c/140731ec7/1407318d9; C: 14066e558/
// 14066eb9c/14066ebe7/14066e5f9; D: 1406512e8/14065192c/
// 140651977/140651389. Signature from call site, no inferred class ABI.
template<std::uintptr_t Buffer, void (*Recurse)(void*,std::uint32_t,void*)>
void Print_Lua_Value_VM(void* self,std::uint32_t label,void* raw) {
    auto* value=static_cast<Lua_Value_VM*>(raw);
    auto type=reinterpret_cast<std::uint32_t (*)(void*)>(value->Vtable[5])(value);
    if (type==2) {
        reinterpret_cast<void (*)(void*)>(value->Vtable[0])(value);
        for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<value->Children.size();++i)
            if (void* child=value->Children.First[i]) Recurse(self,label,child);
        reinterpret_cast<void (*)(void*)>(value->Vtable[1])(value);
        return;
    }
    if (type!=4 && type!=6 && type!=10) return;
    game_stl::String formatted;
    if (type!=6) {
        char* buffer=reimpl::at<char>(Buffer);
        if (type==4) leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Number);
        else leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value->Integer);
        game_stl::Construct_Empty(&formatted);
        leaf::Assign_String_TA(&formatted,buffer,std::strlen(buffer));
    }
    game_stl::String separator; game_stl::Construct_Empty(&separator);
    separator.Buffer[0]=':'; separator.Buffer[1]=' '; separator.Buffer[2]=0; separator.Size=2;
    game_stl::String name;
    void* labels=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    using LabelFn=void* (*)(void*,void*,std::uint32_t);
    auto lookup=(*reinterpret_cast<LabelFn**>(labels))[5];
    void* title=lookup(labels,&name,label);
    game_stl::String prefix;
    // The second argument of 0x140058010 is unused (original reads an
    // uninitialized home byte); supplying zero preserves all observable work.
    leaf::Concatenate_Moved_Strings_SV(&prefix,0,title,&separator);
    game_stl::String line;
    if (type==6) {
        auto* appended=&prefix;
        const auto count=value->Text.Size;
        const char* text=value->Text.c_str();
        if (prefix.Capacity-prefix.Size<count) appended=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&prefix,count,0,text,count));
        else {
            char* dest=prefix.Capacity>=16?prefix.Pointer:prefix.Buffer;
            const auto old=prefix.Size; prefix.Size+=count;
            std::memmove(dest+old,text,count); dest[old+count]=0;
        }
        line=*appended; game_stl::Construct_Empty(appended);
    } else leaf::Concatenate_Moved_Strings_SV(&line,0,&prefix,&formatted);
    void* console=engine::ai::Get_Diagnostics_Manager();
    leaf::Append_Console_Line_UT(console,&line);
    game_stl::Tidy(&line); game_stl::Tidy(&prefix); game_stl::Tidy(&name);
    game_stl::Tidy(&separator);
    if (type!=6) game_stl::Tidy(&formatted);
}
}
namespace leaf {
void Print_Lua_Value_A_VM(void* self,std::uint32_t label,void* value) { Print_Lua_Value_VM<0x140b3b408,Print_Lua_Value_A_VM>(self,label,value); }
REIMPL_REPLACE(0x140738180,leaf::Print_Lua_Value_A_VM);
void Print_Lua_Value_B_VM(void* self,std::uint32_t label,void* value) { Print_Lua_Value_VM<0x140b3b0c8,Print_Lua_Value_B_VM>(self,label,value); }
REIMPL_REPLACE(0x140731810,leaf::Print_Lua_Value_B_VM);
void Print_Lua_Value_C_VM(void* self,std::uint32_t label,void* value) { Print_Lua_Value_VM<0x140b3a170,Print_Lua_Value_C_VM>(self,label,value); }
REIMPL_REPLACE(0x14066e530,leaf::Print_Lua_Value_C_VM);
void Print_Lua_Value_D_VM(void* self,std::uint32_t label,void* value) { Print_Lua_Value_VM<0x140b39a20,Print_Lua_Value_D_VM>(self,label,value); }
REIMPL_REPLACE(0x1406512c0,leaf::Print_Lua_Value_D_VM);
void* Construct_Patch_Tree_VM(void* self,const std::int32_t* bounds) {
    return engine::graphics::Construct_Terrain_Tree_Node(self,bounds);
}
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include <intrin.h>
namespace {
struct Moving_Type_VM { std::uint8_t pad[0x57]; std::uint8_t Blocks; };
static_assert(offsetof(Moving_Type_VM, Blocks)==0x57);
struct Moving_Object_VM {
    void** Vtable; std::uint8_t pad[0x70]; float Position[2];
    std::uint8_t gap80[0x70]; void* Locomotion; std::uint8_t gapf8[0x1a0]; Moving_Type_VM* Type;
    std::uint8_t gap2a0[0xa8]; std::int8_t Team; std::uint8_t gap349[0x31]; std::int8_t LocomotionIndex;
};
static_assert(offsetof(Moving_Object_VM, Vtable)==0);
static_assert(offsetof(Moving_Object_VM, Position)==0x78);
static_assert(offsetof(Moving_Object_VM, Locomotion)==0xf0);
static_assert(offsetof(Moving_Object_VM, Type)==0x298);
static_assert(offsetof(Moving_Object_VM, Team)==0x348);
static_assert(offsetof(Moving_Object_VM, LocomotionIndex)==0x37a);
struct Game_Registry_VM { void** Vtable; std::uint8_t pad[0x10]; void* Registry; };
static_assert(offsetof(Game_Registry_VM, Vtable)==0);
static_assert(offsetof(Game_Registry_VM, Registry)==0x18);
struct Keyed_Record_VM { std::uint16_t A,B; std::uint32_t Values[5]; float Key; };
static_assert(sizeof(Keyed_Record_VM)==0x1c);
static_assert(offsetof(Keyed_Record_VM, A)==0);
static_assert(offsetof(Keyed_Record_VM, B)==2);
static_assert(offsetof(Keyed_Record_VM, Values)==4);
static_assert(offsetof(Keyed_Record_VM, Key)==0x18);
struct Inspection_Record_VM { std::uint8_t Storage[0x1a8]; };
static_assert(sizeof(Inspection_Record_VM)==0x1a8);
// Signature from call sites 0x1401ca6bc, 1401ca734, 1401ca77e,
// 1401ca804, 1401ca84e, 1401ca893, 1401ca8b4: rcx/rdx qword values,
// eax tested with signed comparison. Reload the writable callback each time.
std::int32_t Compare_Slots_VM(void* a,void* b) {
    using Fn=std::int32_t (*)(void*,void*);
    return engine::ui::Listbox_Sort_Comparator()(a,b);
}
void Adjust_Slot_Heap_VM(void** first,std::int64_t hole,std::int64_t count,void* value) {
    const auto top=hole, bottom=(count-1)>>1;
    while (hole<bottom) {
        auto child=2*hole+2;
        if (Compare_Slots_VM(first[child],first[child-1])<0) --child;
        first[hole]=first[child]; hole=child;
    }
    if (hole==bottom && !(count&1)) { first[hole]=first[count-1]; hole=count-1; }
    while (hole>top) {
        const auto parent=(hole-1)>>1;
        if (Compare_Slots_VM(first[parent],value)>=0) break;
        first[hole]=first[parent]; hole=parent;
    }
    first[hole]=value;
}
}
namespace leaf {
bool Is_Recently_Moving_Hierarchy_VM(void* self) {
    auto* object=static_cast<Moving_Object_VM*>(self);
    if (object->Team!=-1) {
        // Signature from call site 0x14039aa7e: rcx receiver, edx=0x16, rax result; slot 2.
        void* team=reinterpret_cast<void* (*)(void*,std::uint32_t)>(object->Vtable[2])(self,0x16);
        if (team) for (std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            void* member=collision::Interface_Member_At(team,i);
            if (member && Is_Recently_Moving_Hierarchy_VM(member)) return true;
        }
        return false;
    }
    if (object->LocomotionIndex!=-1) return object->Locomotion?::leaf::Ratio_104_Below_Limit_Entry(object->Locomotion):false;
    auto* game=*engine::modes::Manager_Field<Game_Registry_VM*,0x38>();
    if (!game) return false;
    // Signature from call site 0x14039ab10: only rcx defined, rax receiver result; slot 71.
    if (!reinterpret_cast<void* (*)(void*)>(game->Vtable[71])(game)) return false;
    // The scratch vector owns only IDs. Use this engine's C++ static lifetime
    // and CRT storage cleanup; keep allocation capacity between queries.
    struct Id_Scratch {
        game_stl::Vector<std::uint32_t> Value{};
        ~Id_Scratch(){if(Value.First)game_stl::Free_Storage(&Value);}
    };
    static Id_Scratch scratch;
    auto* ids=&scratch.Value;
    const auto old_count=ids->First?ids->Last-ids->First:0;
    if (old_count) ids->Last=ids->First;
    // Signature from call site 0x14039ab6f: rcx, rdx count and r8 new end
    // are all explicitly defined after the preceding call. Return rax.
    void* query=reinterpret_cast<void* (*)(void*,std::int64_t,void*)>(game->Vtable[71])(game,old_count,ids->Last);
    Collect_Matching_Mask_Ids_TZ(query,8,ids);
    float position[2]={object->Position[0],object->Position[1]};
    for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<ids->size();++i) {
        auto* current=*engine::modes::Manager_Field<Game_Registry_VM*,0x38>();
        auto* candidate=static_cast<Moving_Object_VM*>(collision::Find_Object_By_Id(current->Registry,ids->First[i]));
        if (candidate && candidate->Type->Blocks) {
            std::uint8_t bounds[0x20]; Construct_Rotated_Bounds_KR(candidate,bounds);
            if (Oriented_Rect_Contains_Point_BV(bounds,position)) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14039aa60,leaf::Is_Recently_Moving_Hierarchy_VM);
void Sort_Keyed_Records_VM(void* raw_first,void* raw_last,std::int64_t budget,std::uint8_t unused) {
    auto* first=static_cast<Keyed_Record_VM*>(raw_first); auto* last=static_cast<Keyed_Record_VM*>(raw_last);
    while (last-first>32) {
        if (budget<=0) {
            Make_Heap_By_Keyed_Record_Entry(first,last);
            for (auto* end=last;end-first>=2;) {
                --end; const auto value=*end; *end=*first;
                Adjust_Min_Heap_Record28_KV(first,0,static_cast<std::uint64_t>(end-first),&value);
            }
            return;
        }
        Keyed_Record_VM* partition[2]; Partition_Keyed_Records_PZ(partition,first,last,unused);
        budget=(budget>>1)+(budget>>2);
        if (partition[0]-first<last-partition[1]) { Sort_Keyed_Records_VM(first,partition[0],budget,unused); first=partition[1]; }
        else { Sort_Keyed_Records_VM(partition[1],last,budget,unused); last=partition[0]; }
    }
    if (first==last) return;
    for (auto* current=first+1;current!=last;++current) {
        const auto value=*current; auto* hole=current;
        if (value.Key>first->Key) { for (;hole!=first;--hole) *hole=hole[-1]; }
        else { while (value.Key>hole[-1].Key) { *hole=hole[-1]; --hole; } }
        *hole=value;
    }
}
REIMPL_REPLACE(0x14016e4d0,leaf::Sort_Keyed_Records_VM);
void Sort_Inspection_Records_VM(void* raw_first,void* raw_last,std::int64_t budget,bool (*compare)(void*,void*)) {
    auto* first=static_cast<Inspection_Record_VM*>(raw_first); auto* last=static_cast<Inspection_Record_VM*>(raw_last);
    while (last-first>32) {
        if (budget<=0) {
            const auto count=last-first;
            // Original local is 0x1b0 bytes, although the record stride is 0x1a8.
            alignas(8) std::uint8_t value[0x1b0];
            for (auto top=count>>1;top>0;) {
                --top; Move_Inspection_Record_OK(value,first+top);
                auto hole=top; const auto bottom=(count-1)>>1;
                while (hole<bottom) {
                    auto child=2*hole+2;
                    // Signature from call site 0x14010dea9: rcx/rdx records, al bool.
                    if (compare(first+child,first+child-1)) --child;
                    Move_Inspect_Record_OW(first+hole,first+child); hole=child;
                }
                if (hole==bottom && !(count&1)) { Move_Inspect_Record_OW(first+hole,first+count-1); hole=count-1; }
                Sift_Inspect_Record_Up_PK(first,hole,top,value,compare);
                Destroy_Inspection_Record_OK(value);
            }
            for (auto* end=last;end-first>=2;) {
                --end; Move_Inspection_Record_OK(value,end); Move_Inspect_Record_OW(end,first);
                Adjust_Inspect_Heap_PT(first,0,end-first,value,compare); Destroy_Inspection_Record_OK(value);
            }
            return;
        }
        Inspection_Record_VM* partition[2]; Partition_Inspection_Records_RP(partition,first,last,compare);
        budget=(budget>>1)+(budget>>2);
        if (partition[0]-first<last-partition[1]) { Sort_Inspection_Records_VM(first,partition[0],budget,compare); first=partition[1]; }
        else { Sort_Inspection_Records_VM(partition[1],last,budget,compare); last=partition[0]; }
    }
    // The callee's comparator declaration is wider but consumes only AL.
    Insertion_Sort_Inspection_PR(first,last,reinterpret_cast<std::uintptr_t (*)(const void*,const void*)>(compare));
}
REIMPL_REPLACE(0x14010dcf0,leaf::Sort_Inspection_Records_VM);
void Sort_Element_Slots_VM(void** first,void** last,std::int64_t budget,std::uint8_t unused) {
    while (last-first>32) {
        if (budget<=0) {
            const auto count=last-first;
            for (auto top=count>>1;top>0;) { --top; void* value=first[top]; Adjust_Slot_Heap_VM(first,top,count,value); }
            for (auto* end=last;end-first>=2;) { --end; void* value=*end; *end=*first; Adjust_Slot_Heap_VM(first,0,end-first,value); }
            return;
        }
        void** partition[2]; Partition_Element_Slots_OB(partition,first,last,unused);
        budget=(budget>>1)+(budget>>2);
        if (partition[0]-first<last-partition[1]) { Sort_Element_Slots_VM(first,partition[0],budget,unused); first=partition[1]; }
        else { Sort_Element_Slots_VM(partition[1],last,budget,unused); last=partition[0]; }
    }
    if (first==last) return;
    for (auto* current=first+1;current!=last;++current) {
        void* value=*current;
        if (Compare_Slots_VM(value,*first)<0) { std::memmove(first+1,first,static_cast<std::size_t>(current-first)*8); *first=value; }
        else {
            auto* hole=current;
            // Original makes the final sentinel comparison before decrementing the hole.
            while (Compare_Slots_VM(value,hole[-1])<0) { *hole=hole[-1]; --hole; }
            *hole=value;
        }
    }
}
REIMPL_REPLACE(0x1401ca5c0,leaf::Sort_Element_Slots_VM);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/core/debug.hpp"
namespace leaf_dy {bool Lookup_Sorted_Table_Entry(void*,const void*,void*,void*,void*,std::uint8_t);}
namespace {
struct Parsed_Type_VM {
    std::uint8_t pad[0xf8]; game_stl::String Name; std::uint32_t NameCrc;
    std::uint8_t gap11c[0x5b4]; std::uint8_t BehaviorNames[0x18];
    std::uint8_t gap6e8[0xb8]; game_stl::String PoliticalFactionName; void* PoliticalFaction;
};
static_assert(offsetof(Parsed_Type_VM, Name)==0xf8);
static_assert(offsetof(Parsed_Type_VM, NameCrc)==0x118);
static_assert(offsetof(Parsed_Type_VM, BehaviorNames)==0x6d0);
static_assert(offsetof(Parsed_Type_VM, PoliticalFactionName)==0x7a0);
static_assert(offsetof(Parsed_Type_VM, PoliticalFaction)==0x7c0);
struct Name_Map_Node_VM { Name_Map_Node_VM* Left; Name_Map_Node_VM* Parent; Name_Map_Node_VM* Right; std::uint8_t Color,Nil; std::uint8_t pad[6]; std::uint32_t Crc; };
static_assert(offsetof(Name_Map_Node_VM, Left)==0);
static_assert(offsetof(Name_Map_Node_VM, Parent)==8);
static_assert(offsetof(Name_Map_Node_VM, Right)==0x10);
static_assert(offsetof(Name_Map_Node_VM, Nil)==0x19);
static_assert(offsetof(Name_Map_Node_VM, Crc)==0x20);
struct Owned_Text_VM {game_stl::String Value;Owned_Text_VM(){game_stl::Construct_Empty(&Value);}~Owned_Text_VM(){game_stl::Tidy(&Value);}};
void Read_Xml_Name_VM(void* cursor,game_stl::String* out) {std::string text;leaf::Xml_Cursor_Get_Name(cursor,&text);leaf::Assign_String_TA(out,text.data(),text.size());}
void Read_Xml_Text_VM(void* cursor,game_stl::String* out) {std::string text;leaf::Xml_Cursor_Get_Text(cursor,&text);leaf::Assign_String_TA(out,text.data(),text.size());}
bool Read_Xml_Attribute_VM(void* cursor,const char* key,game_stl::String* out){std::string text;if(!engine_xml::Lookup(cursor,key,&text))return false;leaf::Assign_String_TA(out,text.data(),text.size());return true;}
struct Cursor_Error_VM {engine_xml::Document* Cursor;engine_xml::Node* Selected;std::int32_t& Depth;std::int32_t Saved;int Exceptions=std::uncaught_exceptions();~Cursor_Error_VM(){Depth=Saved;if(std::uncaught_exceptions()>Exceptions)Cursor->Selected=Selected;}};
char* Mutable_String_VM(game_stl::String& text) { return text.Capacity>=16?text.Pointer:text.Buffer; }
bool Is_Three_Chars_VM(const game_stl::String& text,const char* literal) { return text.Size==3 && std::memcmp(text.c_str(),literal,3)==0; }
}
namespace leaf {
void Parse_Object_Type_Entry_VM(void* self,void* cursor,std::uint8_t flag) {
    if (!cursor) return;
    auto* object=static_cast<Parsed_Type_VM*>(self); auto& depth=foundation::Type_Parse_Depth();
    Cursor_Error_VM scope{static_cast<engine_xml::Document*>(cursor),static_cast<engine_xml::Document*>(cursor)->Selected,depth,depth};
    if (!depth) {
        Owned_Text_VM name_owner,attribute_owner;auto& name=name_owner.Value;auto& attribute=attribute_owner.Value;
        Read_Xml_Attribute_VM(cursor,"Name",&attribute);
        char upper[128]; std::strcpy(upper,attribute.c_str());
        foundation::Uppercase(upper);
        Read_Xml_Name_VM(cursor,&name);
        foundation::Uppercase(Mutable_String_VM(name));
        auto* global_name=foundation::Type_Name_Buffer(); std::strcpy(global_name,name.c_str());
        foundation::Uppercase(global_name);
        auto crc=crc32_bytes_Entry(global_name,static_cast<std::uint32_t>(name.Size),0);
        auto* head=reinterpret_cast<Name_Map_Node_VM*>(foundation::Type_Tags().Head); auto* candidate=head; auto* node=head->Parent;
        while (!node->Nil) { if (node->Crc<crc) node=node->Right; else { candidate=node; node=node->Left; } }
        if (candidate->Nil || crc<candidate->Crc || candidate==head) {
            void* text=Find_Or_Insert_String_SZ(&foundation::Type_Tags(),&crc);
            // Name already owns its allocation. Publish without a second allocation
            // so failed insertion cannot leave an incomplete tag string.
            if (text!=&name) std::swap(*static_cast<game_stl::String*>(text),name);
        }
        object->NameCrc=crc; Assign_String_TA(&object->Name,upper,std::strlen(upper));

    }
    for (;;) {
        Owned_Text_VM key_owner,value_owner;auto& key=key_owner.Value;auto& value=value_owner.Value;Read_Xml_Name_VM(cursor,&key);
        Read_Xml_Text_VM(cursor,&value);
        using Dispatch=bool (*)(void*,const void*,void*,void*,void*,std::uint8_t);
        auto dispatch=leaf_dy::Lookup_Sorted_Table_Entry;
        if (Is_Three_Chars_VM(value,"TBD")) {
            Debug_Printf("Warning: GameObjectTypeClass::Parse_Database_Entry() - %s key %s value is TBD.\012",object->Name.c_str(),key.c_str()); value.Size=0; Mutable_String_VM(value)[0]=0;
        } else dispatch(static_cast<void*>(foundation::Property_Indexes()),&key,&value,self,cursor,flag);
        if (engine_xml::Has_Children(cursor)) {
            bool list=Read_Xml_Attribute_VM(cursor,"SubObjectList",&value) && Is_Three_Chars_VM(value,"Yes");
            if (list) {
                if (!dispatch(static_cast<void*>(foundation::Property_Indexes()),&key,&key,self,cursor,flag)) Debug_Printf("Warning: GameObjectTypeClass::Parse_Database_Entry() - Unprocessed sub-object list '%s' in object '%s'.\012",key.c_str(),object->Name.c_str());
            } else {
                auto status=static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor));
                if (status>=0 && status!=1) { ++depth; Parse_Object_Type_Entry_VM(self,cursor,flag); Xml_Cursor_Exit_To_Parent_KS_Entry(cursor); --depth; }
            }
        }
        if (depth<1) break;
        auto next=Xml_Cursor_Next_Sibling(cursor);
        if (next) break;
    }
    if (!depth) {
        Collect_Behavior_Names_TP(self,object->BehaviorNames); Build_Behavior_Masks_MY(self);
        if (object->PoliticalFactionName.Size) object->PoliticalFaction=Find_Named_Element_Entry(&engine::factions::Primary(),&object->PoliticalFactionName);
    }
}
REIMPL_REPLACE(0x140376f90,leaf::Parse_Object_Type_Entry_VM);
void Parse_Text_Crawl_Entry_VM(void* self,void* cursor) {engine::text::Parse_Crawl_Data(self,cursor);}
REIMPL_REPLACE(0x1406b6970,leaf::Parse_Text_Crawl_Entry_VM);
}

namespace {
struct Hierarchy_Object_VM;
struct Object_Array_VM { std::uint8_t pad[0x10]; Hierarchy_Object_VM** Data; std::int32_t Count; };
static_assert(offsetof(Object_Array_VM, Data)==0x10);
static_assert(offsetof(Object_Array_VM, Count)==0x18);
struct Attached_Array_VM { std::uint8_t pad[0x20]; Hierarchy_Object_VM** Data; std::int32_t Count; };
static_assert(offsetof(Attached_Array_VM, Data)==0x20);
static_assert(offsetof(Attached_Array_VM, Count)==0x28);
struct Selectable_Type_VM { std::uint8_t pad[0x13]; std::uint8_t Selectable; };
static_assert(offsetof(Selectable_Type_VM, Selectable)==0x13);
struct Hierarchy_Object_VM {
    std::uint8_t pad[0xc0]; Object_Array_VM* Contained; Object_Array_VM* Members;
    std::uint8_t gapd0[0x28]; Attached_Array_VM* Attached;
    std::uint8_t gap100[0x198]; Selectable_Type_VM* Type;
    std::uint8_t gap2a0[0x96]; std::int8_t ContainedIndex,MemberIndex;
    std::uint8_t gap338[0x68]; std::uint8_t Flags;
};
static_assert(offsetof(Hierarchy_Object_VM, Contained)==0xc0);
static_assert(offsetof(Hierarchy_Object_VM, Members)==0xc8);
static_assert(offsetof(Hierarchy_Object_VM, Attached)==0xf8);
static_assert(offsetof(Hierarchy_Object_VM, Type)==0x298);
static_assert(offsetof(Hierarchy_Object_VM, ContainedIndex)==0x336);
static_assert(offsetof(Hierarchy_Object_VM, MemberIndex)==0x337);
static_assert(offsetof(Hierarchy_Object_VM, Flags)==0x3a0);
struct Child_Snapshot_VM {
    Hierarchy_Object_VM** Data=nullptr; std::int32_t Count=0; std::uint32_t Capacity=0;
    template<bool Native_Allocation=false> void Add(Hierarchy_Object_VM* value) {
        const auto capacity=static_cast<std::int32_t>(Capacity<<1)>>1;
        if (Count>=capacity) {
            const auto increment=capacity/10<10?10:capacity/10;
            const auto requested=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(increment));
            if (!requested) {
                if (Data) { game_stl::Game_Delete(Data,0); Data=nullptr; Capacity=0; Count=0; }
            } else {
                const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
                const auto bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
                auto* replacement=static_cast<Hierarchy_Object_VM**>(Native_Allocation ? game_stl::Game_New(bytes) : reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(bytes));
                if (!Data) Count=0;
                else {
                    const auto copied=requested<capacity?requested:capacity;
                    for (std::int32_t i=0;i<copied;++i) replacement[i]=Data[i];
                    game_stl::Game_Delete(Data,0);
                    if (requested<Count) Count=requested;
                }
                Data=replacement; Capacity=static_cast<std::uint32_t>(requested)&0x7fffffff;
            }
        }
        Data[Count]=value; ++Count;
    }
    void Free() { if (Data) game_stl::Game_Delete(Data,0); }
};
// The heap-allocation bit in these local vectors starts zero and is preserved
// by every capacity update, so the original HeapAlloc/HeapFree branches are
// unreachable. Only the selectable query uses native allocation; the type
// query retains original new[]. Preserve the copy-capacity loop and delete.
}
namespace leaf {
bool Find_Selectable_In_Hierarchy_VM(void* self,void** output) {
    auto* object=static_cast<Hierarchy_Object_VM*>(self);
    if (object->Flags&2) return false;
    if (object->Type->Selectable) { if (output) *output=self; return true; }
    if (object->Attached) for (std::int32_t i=0;i<object->Attached->Count;++i) {
        auto* child=object->Attached->Data[i];
        if (child && Find_Selectable_In_Hierarchy_VM(child,output)) { if (output) *output=child; return true; }
    }
    if (object->MemberIndex!=-1) {
        auto* members=object->Members;
        if (!members) return false;
        for (std::int32_t i=0;i<members->Count;++i) if (auto* child=members->Data[i]) if (Find_Selectable_In_Hierarchy_VM(child,output)) return true;
    }
    if (object->ContainedIndex!=-1) {
        Child_Snapshot_VM snapshot;
        if (object->Contained) for (std::int32_t i=0;i<object->Contained->Count;++i) snapshot.Add<true>(object->Contained->Data[i]);
        for (std::int32_t i=0;i<snapshot.Count;++i) if (auto* child=snapshot.Data[i]) if (Find_Selectable_In_Hierarchy_VM(child,output)) { snapshot.Free(); return true; }
        snapshot.Free();
    }
    return false;
}
REIMPL_REPLACE(0x14038fa20,leaf::Find_Selectable_In_Hierarchy_VM);
bool Hierarchy_Contains_Type_VM(void* self,const void* type) {
    auto* object=static_cast<Hierarchy_Object_VM*>(self);
    if (object->Type==type) return true;
    if (object->Attached) for (std::int32_t i=0;i<object->Attached->Count;++i) {
        auto* child=object->Attached->Data[i]; if (child && Hierarchy_Contains_Type_VM(child,type)) return true;
    }
    if (object->MemberIndex!=-1) {
        auto* members=object->Members; if (!members) return false;
        for (std::int32_t i=0;i<members->Count;++i) if (auto* child=members->Data[i]) if (Hierarchy_Contains_Type_VM(child,type)) return true;
    }
    if (object->ContainedIndex!=-1) {
        Child_Snapshot_VM snapshot;
        if (object->Contained) for (std::int32_t i=0;i<object->Contained->Count;++i) snapshot.Add(object->Contained->Data[i]);
        for (std::int32_t i=0;i<snapshot.Count;++i) if (auto* child=snapshot.Data[i]) if (Hierarchy_Contains_Type_VM(child,type)) { snapshot.Free(); return true; }
        snapshot.Free();
    }
    return false;
}
REIMPL_REPLACE(0x14038fdc0,leaf::Hierarchy_Contains_Type_VM);
}

#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
struct Port_Mapper_VM { void* Mappings; DynamicVectorClass<void*> OpenMappings; DynamicVectorClass<std::uint32_t> Ports; DynamicVectorClass<game_stl::WString> Protocols; };
static_assert(offsetof(Port_Mapper_VM, Mappings)==0);
static_assert(offsetof(Port_Mapper_VM, OpenMappings)==8);
static_assert(offsetof(Port_Mapper_VM, Ports)==0x20);
static_assert(offsetof(Port_Mapper_VM, Protocols)==0x38);
}
namespace leaf {
// Entry implemented by game/net/nat_mapping.cpp.

}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <xmmintrin.h>
namespace {
// Random-story generator: original class name unknown. Fields follow
// 1404bec90's object, type, player, event and generator operands.
struct Story_Type_VM { std::uint8_t pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Story_Type_VM, Name)==0xf8);
struct Story_Object_VM { void* Vtable; std::uint8_t pad[0x50]; std::int32_t PlayerId; std::uint8_t gap[0x23c]; Story_Type_VM* Type; };
static_assert(offsetof(Story_Object_VM, Vtable)==0);
static_assert(offsetof(Story_Object_VM, PlayerId)==0x58);
static_assert(offsetof(Story_Object_VM, Type)==0x298);
struct Story_Player_VM { std::uint8_t pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Story_Player_VM, Id)==0x4c);
struct Story_Current_VM { std::uint8_t pad[0x70]; float Time; };
static_assert(offsetof(Story_Current_VM, Time)==0x70);
struct Story_Event_VM { void* Vtable; std::uint8_t pad[0x10]; game_stl::String Name; };
static_assert(offsetof(Story_Event_VM, Vtable)==0);
static_assert(offsetof(Story_Event_VM, Name)==0x18);
struct Story_Generator_VM {
    std::uint8_t pad[8]; DynamicVectorClass<game_stl::String>* Triggers;
    std::uint8_t gap10[8]; DynamicVectorClass<game_stl::String>* Strings4;
    DynamicVectorClass<game_stl::String>* Strings6; std::uint8_t gap28[0x18];
    Story_Object_VM** Objects5; std::int32_t Count5; std::uint8_t gap4c[0xc];
    Story_Object_VM** Objects123; std::int32_t Count123; std::uint8_t gap64[0xc];
    Story_Object_VM** Objects12; std::int32_t Count12; std::uint8_t gap7c[0xc];
    Story_Object_VM** Objects18; std::int32_t Count18; std::uint8_t gap94[0xc];
    game_stl::String ChapterText; const char* Dialog; const char* Image; const char* Title;
};
static_assert(offsetof(Story_Generator_VM, Triggers)==8);
static_assert(offsetof(Story_Generator_VM, Strings4)==0x18);
static_assert(offsetof(Story_Generator_VM, Strings6)==0x20);
static_assert(offsetof(Story_Generator_VM, Objects5)==0x40);
static_assert(offsetof(Story_Generator_VM, Count5)==0x48);
static_assert(offsetof(Story_Generator_VM, Objects123)==0x58);
static_assert(offsetof(Story_Generator_VM, Count123)==0x60);
static_assert(offsetof(Story_Generator_VM, Objects12)==0x70);
static_assert(offsetof(Story_Generator_VM, Count12)==0x78);
static_assert(offsetof(Story_Generator_VM, Objects18)==0x88);
static_assert(offsetof(Story_Generator_VM, Count18)==0x90);
static_assert(offsetof(Story_Generator_VM, ChapterText)==0xa0);
static_assert(offsetof(Story_Generator_VM, Dialog)==0xc0);
static_assert(offsetof(Story_Generator_VM, Image)==0xc8);
static_assert(offsetof(Story_Generator_VM, Title)==0xd0);
void Story_Inline_Copy_VM(game_stl::String* destination,const game_stl::String* source) {
    const char* text=source->c_str(); const auto size=source->Size;
    destination->Pointer=nullptr; destination->Size=0; destination->Capacity=0;
    if (size<16) { std::memcpy(destination->Buffer,text,16); destination->Size=size; destination->Capacity=15; }
    else {
        auto capacity=size|15; if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        destination->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        std::memmove(destination->Pointer,text,size+1); destination->Size=size; destination->Capacity=capacity;
    }
}
}
namespace leaf {
void* Build_Random_Story_Event_VM(void* self,const void* raw_name,std::int32_t chapter) {
    auto* owner=static_cast<Story_Generator_VM*>(self);
    auto* name=static_cast<const game_stl::String*>(raw_name);
    auto random=[](std::int32_t low,std::int32_t high) { return foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),low,high); };
    auto* current=Current_Pointer(::players::Primary_Field<void>());
    const auto player_id=static_cast<Story_Player_VM*>(First_Player_With_Flag_OS(current))->Id;
    const auto index=random(0,owner->Triggers->ActiveCount-1);
    const auto type=leaf_h::Hashed_Name_Value(owner->Triggers->Vector[index].c_str());
    auto* event=static_cast<Story_Event_VM*>(Create_Story_Event_QH(type));
    if (&event->Name!=name) Assign_String_TA(&event->Name,name->c_str(),name->Size);
    Debug_Printf("___________ Event %s, Type %s, ",event->Name.c_str(),owner->Triggers->Vector[index].c_str());
    game_stl::Vector<game_stl::String> params{nullptr,nullptr,nullptr};
    auto append=[&](const game_stl::String* source,bool inlined=false) {
        if (params.Last==params.End) Insert_String_Copy_Reallocate_TD(&params,params.Last,source);
        else { if(inlined) Story_Inline_Copy_VM(params.Last,source); else Copy_String_Construct(params.Last,source); ++params.Last; }
    };
    // Signature from call sites 1404bee17, 1404befae, 1404bf1bc,
    // 1404bf35c, 1404bf486, 1404bf54d, 1404bf641, 1404bf70f,
    // 1404bf7ed, 1404bf8c8, 1404bf9e8 and 1404bfaa3: slot 2;
    // rcx event, edx parameter index, r8 vector address, return ignored.
    auto set=[&](std::uint32_t slot) {
        using Fn=void (*)(void*,std::uint32_t,void*);
        (*reinterpret_cast<Fn**>(event))[2](event,slot,&params);
    };
    auto debug=[&](std::uintptr_t format) { Debug_Printf(reimpl::at<const char>(format),params.First->c_str()); };
    auto clear_inline=[&]() {
        auto* first=params.First; auto* last=params.Last;
        if(first!=last) { for(auto* p=first;p!=last;++p) game_stl::Tidy(p); params.Last=first; }
    };
    auto number=[&](game_stl::String* str,char* buffer,std::int32_t value) {
        Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value);
        game_stl::Construct_Empty(str); Assign_String_TA(str,buffer,std::strlen(buffer));
    };
    auto location=[&](game_stl::String* str) {
        game_stl::Construct_Empty(str); const auto ground=random(0,1)==0;
        Assign_String_TA(str,reimpl::at<const char>(ground?0x14086cd34:0x14085af00),ground?6:5);
    };
    bool retry=false;
    switch(type) {
    case 1: case 2: case 3: {
        const auto chosen=random(0,owner->Count123-1);
        append(&owner->Objects123[chosen]->Type->Name); set(0); debug(0x140876900); break;
    }
    case 4: {
        const auto chosen=random(0,owner->Strings4->ActiveCount-1);
        append(&owner->Strings4->Vector[chosen]); set(0); debug(0x140876900); break;
    }
    case 5: {
        std::int32_t attempts=0;
        for (;;) {
            if(attempts>=100) { retry=true; break; }
            const auto chosen=random(0,owner->Count5-1); auto* object=owner->Objects5[chosen];
            // Signature from call site 1404beeab: slot 2, rcx object,
            // edx interface id 3, full rax consumed as interface pointer.
            using Query=void* (*)(void*,std::uint32_t);
            void* interface_pointer=(*reinterpret_cast<Query**>(object))[2](object,3);
            game_stl::String place; place.Pointer=nullptr; place.Capacity=15;
            const auto ground=random(0,1)==0; place.Size=ground?6:5;
            std::memcpy(place.Buffer,reimpl::at<const char>(ground?0x14086cd34:0x14085af00),place.Size+1);
            const auto present=static_cast<std::int32_t>(ground?
                reimpl::original<std::uint32_t (*)(void*,void*)>(0x1403f8aa0)(interface_pointer,object):
                reimpl::original<std::uint32_t (*)(void*,void*)>(0x1403f8b30)(interface_pointer,object));
            const auto limit=static_cast<std::int32_t>(ground?Capped_Value_92c_Or_Delegate_Entry(object->Type,object):
                reimpl::original<std::uint32_t (*)(void*,void*)>(0x140372780)(object->Type,object));
            if(present<limit) {
                append(&object->Type->Name); set(0); debug(0x140876910); clear_inline();
                game_stl::String count; char buffer[4]; number(&count,buffer,random(present+1,limit));
                append(&count,true); set(1); debug(0x140876920); clear_inline();
                append(&place,true); set(2); debug(0x140876930);
                game_stl::Tidy(&count); game_stl::Tidy(&place); break;
            }
            ++attempts; game_stl::Tidy(&place);
        }
        break;
    }
    case 6: {
        const auto chosen=random(0,owner->Strings6->ActiveCount-1);
        append(&owner->Strings6->Vector[chosen]); set(0); debug(0x140876910); Resize_Strings_UA(&params,0);
        game_stl::String count; char buffer[8]; number(&count,buffer,random(1,3));
        append(&count); set(1); debug(0x140876940); game_stl::Tidy(&count); break;
    }
    case 7: {
        game_stl::String place; location(&place); append(&place); set(1); debug(0x140876900); game_stl::Tidy(&place); break;
    }
    case 12: case 13: {
        const auto chosen=random(0,owner->Count12-1);
        append(&owner->Objects12[chosen]->Type->Name); set(0); debug(0x140876910); Resize_Strings_UA(&params,0);
        std::int32_t attempts=0; Story_Object_VM* object;
        do { const auto candidate=random(0,owner->Count123-1); ++attempts; object=owner->Objects123[candidate];
            if(type!=12 || object->PlayerId==player_id) break;
        } while(attempts<100);
        if(attempts==100) retry=true;
        else { append(&object->Type->Name); set(1); debug(0x140876940); }
        break;
    }
    case 14: {
        const auto delay=random(10,30);
        auto* now=static_cast<Story_Current_VM*>(Current_Pointer(::players::Primary_Field<void>()));
        const auto value=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(now->Time)))+static_cast<std::uint32_t>(delay)*1000);
        game_stl::String time; char buffer[24]; number(&time,buffer,value);
        append(&time); set(0); debug(0x140876900); game_stl::Tidy(&time); break;
    }
    case 18: {
        const auto chosen=random(0,owner->Count18-1);
        append(&owner->Objects18[chosen]->Type->Name); set(0); debug(0x140876900); break;
    }
    case 19: {
        game_stl::String count; char buffer[8]; number(&count,buffer,random(1,3));
        append(&count); set(0); debug(0x140876910); Resize_Strings_UA(&params,0);
        game_stl::String place; location(&place); append(&place); set(1); debug(0x140876940);
        game_stl::Tidy(&place); game_stl::Tidy(&count); break;
    }
    default: Debug_Printf("\012Warning! Random story trigger %s currently unsupported!\012",owner->Triggers->Vector[index].c_str()); break;
    }
    if(retry) {
        // Signature from call site 1404bf788: slot 0 deleting destructor,
        // rcx event and edx flags=1; rax ignored. Case 5 alone tests null.
        if(type!=5 || event) {
            using Delete=void* (*)(void*,std::uint32_t);
            (*reinterpret_cast<Delete**>(event))[0](event,1);
        }
        event=static_cast<Story_Event_VM*>(Build_Random_Story_Event_VM(self,raw_name,chapter));
    } else {
        char buffer[72];
        auto append_text=[&]() { Append_String_TY(&owner->ChapterText,buffer,std::strlen(buffer)); };
        Format_Narrow_Unbounded_Flagged_IY(buffer,"[CHAPTER %d]\012",chapter); append_text();
        Format_Narrow_Unbounded_Flagged_IY(buffer,"TITLE %s\012",owner->Title); append_text();
        Format_Narrow_Unbounded_Flagged_IY(buffer,"IMAGE %s\012",owner->Image); append_text();
        const auto variant=random(1,3);
        Format_Narrow_Unbounded_Flagged_IY(buffer,"DIALOG %s%d\012",owner->Dialog,variant);
        const auto sequence=static_cast<std::uint32_t>(index)+1;
        const auto dialog_index=chapter?sequence+static_cast<std::uint32_t>(owner->Triggers->ActiveCount):sequence;
        // The original deliberately uses the same buffer as format and output.
        Format_Narrow_Unbounded_Flagged_IY(buffer,buffer,dialog_index,sequence); append_text();
        Format_Narrow_Unbounded_Flagged_IY(buffer,"TEXT %s\012",owner->Title); append_text();
    }
    if(params.First) {
        reimpl::original<void (*)(void*,void*,void*)>(0x140025180)(params.First,params.Last,&params);
        game_stl::Deallocate_Bytes(params.First,static_cast<std::uint64_t>(params.End-params.First)*sizeof(game_stl::String));
    }
    return event;
}
REIMPL_REPLACE(0x1404bec90,leaf::Build_Random_Story_Event_VM);
}
