#include "game/modes/collision_grid.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/leaf/leaf_ga/leaf_api_ga.hpp"
#include "game/production/modifier_entries.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_gt/leaf_api_gt.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/maps/catalog.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/ui/combobox.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include <exception>
#include "game/ui/gui_manager_runtime.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/render/particle_sampling.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/io/logging.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/gui/component_registry.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/net/nat_utility.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_wh.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
namespace {
// MainLogWindow, constructor 1405309a0; initializer 14001aad0 writes its title at +80.
struct Main_Log_WH { std::uint8_t Prefix[0x80]; game_stl::String Title; };
static_assert(offsetof(Main_Log_WH,Title)==0x80);
// Diagnostic owner and the six child fields read by 1405f4d60.
struct Diagnostic_Children_WH { std::uint8_t Prefix[0x38]; void* Children[6]; };
static_assert(offsetof(Diagnostic_Children_WH,Children)==0x38);
struct Diagnostic_Owner_WH { void* VTable; Diagnostic_Children_WH* Data; };
static_assert(offsetof(Diagnostic_Owner_WH,Data)==8);
struct Resource_Node_WH { Resource_Node_WH* Next; std::uint8_t Prefix[0x10]; void* Object; };
static_assert(offsetof(Resource_Node_WH,Next)==0);
static_assert(offsetof(Resource_Node_WH,Object)==0x18);
struct Resource_Owner_WH { std::uint8_t Prefix[8]; std::uint64_t HashPrefix; Resource_Node_WH* Head; };
static_assert(offsetof(Resource_Owner_WH,HashPrefix)==8);
static_assert(offsetof(Resource_Owner_WH,Head)==0x10);
struct Modifier_WH { std::uint8_t Prefix[0x199]; std::uint8_t Remove; };
static_assert(offsetof(Modifier_WH,Remove)==0x199);
struct Tree_Header_WH { Tree_Header_WH* Left; Tree_Header_WH* Parent; Tree_Header_WH* Right; std::uint8_t Color; std::uint8_t Nil; };
static_assert(offsetof(Tree_Header_WH,Left)==0);
static_assert(offsetof(Tree_Header_WH,Parent)==8);
static_assert(offsetof(Tree_Header_WH,Right)==0x10);
static_assert(offsetof(Tree_Header_WH,Nil)==0x19);
struct Inner_Map_WH { Tree_Header_WH* Head; std::uint64_t Size; std::uint64_t State; std::uint16_t Flags; };
static_assert(offsetof(Inner_Map_WH,Head)==0);
static_assert(offsetof(Inner_Map_WH,Size)==8);
static_assert(offsetof(Inner_Map_WH,State)==0x10);
static_assert(offsetof(Inner_Map_WH,Flags)==0x18);
struct Outer_Node_WH { Tree_Header_WH Header; std::uint8_t Prefix[0x8]; Inner_Map_WH Map; };
static_assert(offsetof(Outer_Node_WH,Map)==0x28);
}
namespace leaf {
bool Average_Default_Evaluations_WH(void* self,void* input,double* output) {
    return Average_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c90>());
}
REIMPL_REPLACE(0x140667100,leaf::Average_Default_Evaluations_WH);
bool Evaluate_Default_Maximum_WH(void* self,void* request,double* output) {
    return Evaluate_Maximum_WC(self,request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);
}
REIMPL_REPLACE(0x1406e39e0,leaf::Evaluate_Default_Maximum_WH);
std::int32_t Initialize_Main_Log_WH() {
    auto* window=reimpl::at<Main_Log_WH>(0x140b390a0);
    Construct_Log_Window_US(window);
    reimpl::use_original_vtable(window,0x140890bf8); // RTTI MainLogWindow.
    *reimpl::at<void*>(0x140b39080)=window;
    Assign_String_TA(&window->Title,"Main Log",8); // "Main Log".
    reinterpret_cast<RefCountClass*>(window)->RefCountClass::AddRef();
    engine::logging::Set_Output_Callback(+[](const char* text,std::uint32_t length){statics::Log_Ring_Append<0x140b39080>(text,static_cast<std::int32_t>(length));});
    return reimpl::original<std::int32_t(*)(void*)>(0x140769ee4)(reimpl::at<void>(0x1407f5030));
}
REIMPL_REPLACE(0x14001aad0,leaf::Initialize_Main_Log_WH);
void Print_Diagnostic_Children_WH(void* self) {
    auto* owner=static_cast<Diagnostic_Owner_WH*>(self);
    for(unsigned i=0;i<6;++i) {
        auto* data=owner->Data; // Original reloads before each singleton call.
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(manager,data->Children[i]);
    }
}
REIMPL_REPLACE(0x1405f4d60,leaf::Print_Diagnostic_Children_WH);
std::uintptr_t Clear_Planner_Resources_WH(void* self) {
    auto* owner=static_cast<Resource_Owner_WH*>(self);
    for(auto* n=owner->Head->Next;n!=owner->Head;n=n->Next) {
        // Signature from call site 140474c07: RCX receiver; EAX is compared to 2.
        auto fn=(*reinterpret_cast<std::uint32_t(**const*)(void*)>(n->Object))[5];
        if(fn(n->Object)==2) Queue_Sole_Reference_UQ(&n->Object,0,0,0);
    }
    return Clear_Resource_Hash_NT(&owner->HashPrefix);
}
REIMPL_REPLACE(0x140474be0,leaf::Clear_Planner_Resources_WH);
std::uint32_t Apply_Or_Remove_Modifiers_WH(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    // Signature from call site 140703f63: untouched entry RDX/R8/R9, AL predicate.
    auto ready=(*reinterpret_cast<bool(**const*)(void*,void*,std::uintptr_t,std::uintptr_t)>(self))[5];
    if(!ready(self,object,pass_r8,pass_r9)) return 0;
    std::uint8_t result;
    if(!static_cast<Modifier_WH*>(self)->Remove) {
        result=Apply_Object_Modifiers_TW(self,object,0,0);
        Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
    } else result=static_cast<std::uint8_t>(Remove_Owner_Modifiers_UP(self,object));
    Apply_Named_Object_Effect(self,object,object,0,1);
    return result;
}
REIMPL_REPLACE(0x140703f50,leaf::Apply_Or_Remove_Modifiers_WH);
}

#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/core/debug.hpp"
#include <cstring>
namespace {
struct Spline_Point_WH { float Position; float Value; float Derivative; };
static_assert(sizeof(Spline_Point_WH)==12);
static_assert(offsetof(Spline_Point_WH,Position)==0);
static_assert(offsetof(Spline_Point_WH,Value)==4);
static_assert(offsetof(Spline_Point_WH,Derivative)==8);
struct Spline_WH { void* VTable; std::uint8_t Ready; std::uint8_t Padding[7]; game_stl::Vector<Spline_Point_WH> Points; };
static_assert(offsetof(Spline_WH,Ready)==8);
static_assert(offsetof(Spline_WH,Points)==0x10);
struct Diagnostic_Item_WH { std::uint8_t Prefix[0x34]; std::int32_t Owner; };
static_assert(offsetof(Diagnostic_Item_WH,Owner)==0x34);
struct Diagnostic_List_WH { std::uint8_t Prefix[0x38]; Diagnostic_Item_WH** First; Diagnostic_Item_WH** Last; };
static_assert(offsetof(Diagnostic_List_WH,First)==0x38);
static_assert(offsetof(Diagnostic_List_WH,Last)==0x40);
struct Diagnostic_List_Owner_WH { void* VTable; Diagnostic_List_WH* Items; };
static_assert(offsetof(Diagnostic_List_Owner_WH,Items)==8);
}
namespace leaf {
float Evaluate_Spline_WH(void* self,float input) {
    auto* spline=static_cast<Spline_WH*>(self);
    if(spline->Points.First==spline->Points.Last)return 0.0f;
    if(!spline->Ready) Calculate_Spline_Derivatives_VZ(self);
    auto* first=spline->Points.First;
    auto* end=spline->Points.Last;
    auto* upper=first;
    std::int64_t count=end-first;
    while(count>0) {
        auto half=count>>1;
        auto* middle=upper+half;
        if(middle->Position>input) count=half;
        else {upper=middle+1;count-=half+1;} // Unordered COMISS follows this branch too.
    }
    if(upper==end) return upper[-1].Value;
    if(upper==first) return upper->Value;
    const auto left=upper[-1];
    const auto right=*upper;
    float span=right.Position-left.Position;
    if(span==0.0f) reimpl::original<void(*)(const char*)>(0x1401be8c0)(reimpl::at<char>(0x14085c140));
    const float a=(right.Position-input)/span;
    const float b=(input-left.Position)/span;
    float acube=a*a; acube*=a; acube-=a;
    float bcube=b*b; bcube*=b; bcube-=b;
    float correction=bcube*right.Derivative+acube*left.Derivative;
    correction*=span*span;
    correction/=6.0f; // Original constant at 1408007e4.
    const float linear=right.Value*b+left.Value*a;
    return correction+linear;
}
REIMPL_REPLACE(0x1402c84b0,leaf::Evaluate_Spline_WH);
void Print_Owned_Diagnostic_Items_WH(void* self) {
    auto* owner=static_cast<Diagnostic_List_Owner_WH*>(self);
    std::uint64_t remaining=static_cast<std::uint32_t>(owner->Items->Last-owner->Items->First);
    if(!remaining) return;
    for(std::uint64_t i=0;remaining;--remaining,++i) {
        auto* items=owner->Items;
        if(i>=static_cast<std::uint64_t>(items->Last-items->First)) continue;
        auto* item=items->First[i];
        if(!item) continue;
        auto* mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 1404afb14: RCX receiver; EAX owner id.
        auto get_owner=(*reinterpret_cast<std::int32_t(**const*)(void*)>(mode))[28];
        if(item->Owner!=get_owner(mode)) continue;
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(manager,item);
    }
}
REIMPL_REPLACE(0x1404afa90,leaf::Print_Owned_Diagnostic_Items_WH);
void Broadcast_Save_Game_Selection_WH(std::int32_t index) {
    if(!*reimpl::at<std::uint8_t>(0x140a61f29)) return;
    std::uint32_t ordinal=static_cast<std::uint32_t>(index);
    if(index!=-1) ordinal=Find_Enabled_Entry_Ordinal(&engine::saves::Metadata(),index);
    game_stl::WString text{};
    text.Capacity=7;
    Format_Wide_String_TZ(&text,reimpl::at<wchar_t>(0x1408152f0),ordinal&0xff);
    Debug_Printf("Broadcasting LAN SaveGame Select [%ls]\012",text.c_str());
    // The original passes the address of the wstring object, not its character buffer.
    Send_Network_Byte_String_UB(engine::net::Broadcaster_Field<void>(0x0),0xe,reinterpret_cast<const char*>(&text));
    *reimpl::at<std::int32_t>(0x140a11758)=index;
    Update_Load_Game_Title_VA(index);
    if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
}
REIMPL_REPLACE(0x1400ba3e0,leaf::Broadcast_Save_Game_Selection_WH);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
namespace {
// Layout read by 1405fd470: two smart-pointer vectors, two dword containers and fixups.
struct Goal_Load_WH {
    std::uint8_t Prefix[0x28]; std::uint8_t Identity[0x38];
    game_stl::Vector<void*> FirstValues;
    game_stl::Vector<void*> SecondValues;
    std::uint8_t Dwords[0x58];
    void* Goal;
    std::uint64_t Fixup;
    std::uint32_t Value;
    std::uint8_t Pad[4];
    std::uint64_t OtherFixup;
    std::uint8_t OtherDwords[0x18];
};
static_assert(offsetof(Goal_Load_WH,Identity)==0x28);
static_assert(offsetof(Goal_Load_WH,FirstValues)==0x60);
static_assert(offsetof(Goal_Load_WH,SecondValues)==0x78);
static_assert(offsetof(Goal_Load_WH,Dwords)==0x90);
static_assert(offsetof(Goal_Load_WH,Goal)==0xe8);
static_assert(offsetof(Goal_Load_WH,Fixup)==0xf0);
static_assert(offsetof(Goal_Load_WH,Value)==0xf8);
static_assert(offsetof(Goal_Load_WH,OtherFixup)==0x100);
static_assert(offsetof(Goal_Load_WH,OtherDwords)==0x108);
void Resize_Loaded_References_WH(game_stl::Vector<void*>* vector,std::int32_t size) {
    const auto wanted=static_cast<std::uint64_t>(static_cast<std::int64_t>(size));
    const auto old=vector->size();
    if(wanted<old) {
        auto* finish=vector->First+wanted;
        for(auto* item=finish;item!=vector->Last;++item) {
            if(*item) {
                // Signature from call sites 1405fd5fd/1405fd6b2: RCX only, return unused.
                auto release=(*reinterpret_cast<void(**const*)(void*)>(*item))[1];
                release(*item);
            }
        }
        vector->Last=finish;
    } else if(wanted>old) {
        if(wanted>vector->capacity()) leaf::Grow_Reference_Vector_TC(vector,wanted);
        else {
            auto* last=vector->Last;
            if(wanted!=old) std::memset(last,0,(wanted-old)*8);
            vector->Last=last+(wanted-old);
        }
    }
}
}
namespace leaf {
// Micro cases decoded from image table 1405fd940 (12 image-relative dwords).
std::uint8_t Load_Goal_References_WH(void* self,void* script,void* source) {
    auto* object=static_cast<Goal_Load_WH*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(source);
    std::int32_t count1=0,count2=0,index1=0,index2=0;
    std::uint8_t result=1;
    game_stl::String name{},goal_name{};
    name.Capacity=goal_name.Capacity=15;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 1: result &= static_cast<std::uint8_t>(reader->Read(&count1,4,nullptr)); Resize_Loaded_References_WH(&object->FirstValues,count1); break;
                case 3: result &= static_cast<std::uint8_t>(reader->Read(&count2,4,nullptr)); Resize_Loaded_References_WH(&object->SecondValues,count2); break;
                case 5: reader->Read_String(reinterpret_cast<std::string*>(&goal_name),nullptr); break;
                case 6:
                    result &= static_cast<std::uint8_t>(reader->Read(&object->Fixup,8,nullptr));
                    if(object->Fixup) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->Fixup),object->Fixup,0,0);
                    break;
                case 7: reader->Read(&object->Value,4,nullptr); break;
                case 9: {
                    std::uint64_t saved=0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(object->Identity):0);
                    break;
                }
                case 11: reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr); break;
                case 12:
                    result &= static_cast<std::uint8_t>(reader->Read(&object->OtherFixup,8,nullptr));
                    if(object->OtherFixup) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->OtherFixup),object->OtherFixup,0,0);
                    break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 2: result &= Load_Lua_Value_VO(reader,&object->FirstValues.First[index1++],script); break;
        case 4: result &= Load_Lua_Value_VO(reader,&object->SecondValues.First[index2++],script); break;
        case 10: result &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader,object->Dwords)); break;
        case 13: result &= static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader,object->OtherDwords)); break;
        default: break;
        }
        reader->Close_Chunk();
    }
    void* manager=reinterpret_cast<void*>(Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()),&name));
    if(manager) {
        void* goal=Find_Goal_By_Name_CP(manager,&goal_name);
        if(object->Goal!=goal) {
            if(object->Goal) {
                // Signature from call site 1405fd875: RCX old goal, slot 1, unused result.
                auto release=(*reinterpret_cast<void(**const*)(void*)>(object->Goal))[1];
                release(object->Goal);
            }
            object->Goal=goal;
            if(goal) {
                // Signature from call site 1405fd88a: RCX new goal, slot 0, unused result.
                auto retain=(*reinterpret_cast<void(**const*)(void*)>(goal))[0];
                retain(goal);
            }
        }
    }
    const auto answer=object->Goal?result:std::uint8_t{0};
    game_stl::Tidy(&name);
    if(goal_name.Capacity>=16) game_stl::Deallocate_Bytes(goal_name.Pointer,goal_name.Capacity+1);
    return answer;
}
REIMPL_REPLACE(0x1405fd470,leaf::Load_Goal_References_WH);
}

#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
template<class Fn> Fn Slot_WH(void* object,unsigned slot) {return (*static_cast<Fn**>(object))[slot];}
struct Pair_Object_WH { std::uint8_t Prefix[0x78]; float Position[3]; };
static_assert(offsetof(Pair_Object_WH,Position)==0x78);
struct Pair_Check_WH { std::uint8_t Prefix[0x38]; std::uint32_t Action; std::uint8_t Pad[4]; game_stl::Vector<Pair_Object_WH*> Objects; std::uint8_t Pad2[0x20]; std::uint32_t Status; };
static_assert(offsetof(Pair_Check_WH,Action)==0x38);
static_assert(offsetof(Pair_Check_WH,Objects)==0x40);
static_assert(offsetof(Pair_Check_WH,Status)==0x78);
struct Type_Record_WH { void* Unused; Type_Record_WH* Parent; };
static_assert(offsetof(Type_Record_WH,Parent)==8);
struct Event_Object_WH { std::uint8_t Prefix[0x4c]; std::uint32_t Owner; std::uint8_t Pad[0x9c]; std::uint32_t Id; };
static_assert(offsetof(Event_Object_WH,Owner)==0x4c);
static_assert(offsetof(Event_Object_WH,Id)==0xec);
struct Event_WH { void* VTable; Event_Object_WH* Object; std::uint8_t Prefix[0x10]; std::uint32_t Owner; std::uint32_t Index; std::uint8_t Pad[8]; void* Target; };
static_assert(offsetof(Event_WH,Object)==8);
static_assert(offsetof(Event_WH,Owner)==0x20);
static_assert(offsetof(Event_WH,Index)==0x24);
static_assert(offsetof(Event_WH,Target)==0x30);
struct Event_Listener_WH { std::uint8_t Prefix[0x10]; void* First; void* Second; std::uint8_t Pad[8]; RefCountClass* Wrapper; void* Budget; std::uint8_t Completed; std::uint8_t Pad2; std::uint8_t Notified; std::uint8_t Pad3; std::uint32_t Index; };
static_assert(offsetof(Event_Listener_WH,First)==0x10);
static_assert(offsetof(Event_Listener_WH,Second)==0x18);
static_assert(offsetof(Event_Listener_WH,Wrapper)==0x28);
static_assert(offsetof(Event_Listener_WH,Budget)==0x30);
static_assert(offsetof(Event_Listener_WH,Completed)==0x38);
static_assert(offsetof(Event_Listener_WH,Notified)==0x3a);
static_assert(offsetof(Event_Listener_WH,Index)==0x3c);
}
namespace leaf {
bool Check_Object_Pair_WH(void* self,std::uintptr_t,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* state=static_cast<Pair_Check_WH*>(self);
    if(state->Objects.size()<2||!state->Objects.First[0]||!state->Objects.First[1]) {state->Status=8;return true;}
    auto* a=state->Objects.First[0];auto* b=state->Objects.First[1];
    // Signature from call site 1406806aa: RCX receiver, EDX=1, untouched entry R8/R9.
    void* ai=Slot_WH<void*(*)(void*,std::uint32_t,std::uintptr_t,std::uintptr_t)>(a,2)(a,1,pass_r8,pass_r9);
    // 1406806bb: R8 is the vtable scratch; only RCX and EDX are arguments.
    void* bi=Slot_WH<void*(*)(void*,std::uint32_t)>(b,2)(b,1);
    if(ai&&bi) {
        // Signatures from call sites 1406806d2/730: only RCX; AL is tested.
        bool valid_a=Slot_WH<bool(*)(void*)>(ai,58)(ai);
        if(!valid_a) valid_a=Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),a,a->Position,0);
        void* rejected=nullptr;
        if(!valid_a) rejected=ai;
        else {
            bool valid_b=Slot_WH<bool(*)(void*)>(bi,58)(bi);
            if(!valid_b) valid_b=Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),b,b->Position,0);
            if(!valid_b) rejected=bi;
            else {
                // Signature from call sites 140680765/775/78d/79d: RCX only, AL predicate.
                bool a_flag=Slot_WH<bool(*)(void*)>(ai,53)(ai);
                if(!a_flag) a_flag=Slot_WH<bool(*)(void*)>(ai,54)(ai);
                bool b_flag=Slot_WH<bool(*)(void*)>(bi,53)(bi);
                if(!b_flag) b_flag=Slot_WH<bool(*)(void*)>(bi,54)(bi);
                if(a_flag&&b_flag) return false;
            }
        }
        if(rejected) {
            // Signature from call site 140680700: RCX and EDX action, unused return.
            Slot_WH<void(*)(void*,std::uint32_t)>(rejected,40)(rejected,state->Action);
        }
    }
    state->Status=9;return true;
}
REIMPL_REPLACE(0x140680650,leaf::Check_Object_Pair_WH);
std::uintptr_t Receive_Task_Event_WH(void* self,std::uintptr_t pass_rdx,std::uint32_t code,void* source) {
    if(!source) return 0;
    // Signature from call site 140696c47: RCX=source, untouched RDX/R8/R9 (R9=source), RAX type record.
    auto* type=Slot_WH<Type_Record_WH*(*)(void*,std::uintptr_t,std::uint32_t,void*)>(source,0)(source,pass_rdx,code,source);
    while(type&&static_cast<const void*>(type)!=engine::production::Construction_Type()) type=type->Parent;
    if(!type|| (code!=2&&code!=3&&code!=4)) return 0;
    auto* listener=static_cast<Event_Listener_WH*>(self);
    auto* event=static_cast<Event_WH*>(source);
    auto get=[](void* value){return *reinterpret_cast<Event_Object_WH**>(static_cast<unsigned char*>(value)+0x28);};
    if(event->Object->Id!=get(listener->Second)->Id||event->Owner!=get(listener->First)->Owner||event->Index!=listener->Index) return 0;
    if(code==2) {
        if(listener->Budget) Set_Plan_Budget_SD(listener->Budget,static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(get(listener->Second),nullptr))));
        listener->Completed=1; return 0;
    }
    listener->Notified=1;
    void* target=event->Target;
    if(!target) return 0;
    // Signature from call site 140696cf1: RCX target, EDX=4, RAX behavior pointer.
    void* behavior=Slot_WH<void*(*)(void*,std::uint32_t)>(target,2)(target,4);
    if(behavior) target=leaf_h::Holder_Pointer_At_Or_Null(behavior,static_cast<leaf_h::PointerHolderOwner*>(target),0);
    auto* wrapper=static_cast<RefCountClass*>(Wrap_Game_Object_RP(target,nullptr,1));
    if(listener->Wrapper!=wrapper) {
        if(listener->Wrapper) {
            // Signature from call site 140696d2f: RCX only, slot 1 release, unused return.
            Slot_WH<void(*)(void*)>(listener->Wrapper,1)(listener->Wrapper);
        }
        listener->Wrapper=wrapper;
        if(wrapper) {
            // RefCountClass slot 0 AddRef (1401f92b0), integer EAX return.
            return Slot_WH<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(wrapper,0)(wrapper,0,0,0);
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140696c20,leaf::Receive_Task_Event_WH);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
namespace {
// FactionClass fields written by the recursive XML parser at 14033e9a0.
struct Faction_WH { game_stl::String Name; std::uint32_t Hash; std::uint8_t Pad[4]; game_stl::String NameKey; game_stl::String PluralKey; game_stl::WString Display; game_stl::WString Plural; };
static_assert(offsetof(Faction_WH,Name)==0);
static_assert(offsetof(Faction_WH,Hash)==0x20);
static_assert(offsetof(Faction_WH,NameKey)==0x28);
static_assert(offsetof(Faction_WH,PluralKey)==0x48);
static_assert(offsetof(Faction_WH,Display)==0x68);
static_assert(offsetof(Faction_WH,Plural)==0x88);
}
namespace leaf {
void Parse_Faction_Database_WH(void* self,void* cursor) {
    auto* faction=static_cast<Faction_WH*>(self);auto& depth=engine::factions::Parse_Depth();
    struct Cursor_Scope {engine_xml::Document* Cursor;engine_xml::Node* Selected;std::int32_t& Depth;std::int32_t Saved;int Exceptions=std::uncaught_exceptions();~Cursor_Scope(){Depth=Saved;if(Cursor&&std::uncaught_exceptions()>Exceptions)Cursor->Selected=Selected;}} scope{static_cast<engine_xml::Document*>(cursor),cursor?static_cast<engine_xml::Document*>(cursor)->Selected:nullptr,depth,depth};
    struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
    auto read=[](void* document,game_stl::String& out,bool key){std::string text;if(key)Xml_Cursor_Get_Name(document,&text);else Xml_Cursor_Get_Text(document,&text);Assign_String_TA(&out,text.data(),text.size());};
    if(cursor) {
        if(depth==0) {
            Text name;std::string text;Lookup_Text_Attribute_BP(cursor,"Name",&text);Assign_String_TA(&name.Value,text.data(),text.size());
            if(&faction->Name!=&name.Value)Assign_String_TA(&faction->Name,name.Value.c_str(),name.Value.Size);
            faction->Hash=crc32_bytes_Entry(name.Value.c_str(),static_cast<std::uint32_t>(name.Value.Size),0);
        }
        for(;;) {
            Text key,value;read(cursor,key.Value,true);read(cursor,value.Value,false);
            if(value.Value.Size) {
                if(value.Value.Size==3&&std::memcmp(value.Value.c_str(),"TBD",3)==0) {
                    Debug_Printf("Warning: FactionClass::Parse_Database_Entry() - %s key %s value is TBD.\n",faction->Name.c_str(),key.Value.c_str());
                    value.Value.Size=0;const_cast<char*>(value.Value.c_str())[0]=0;
                } else {
                    auto* indexes=static_cast<void**>(foundation::Property_Indexes());
                    const auto parsed=Parse_Named_Property(indexes,&key.Value,&value.Value,self,foundation::Property_Descriptors(0x140a3b0d0),indexes[18],302,cursor,false);
                    if(!parsed)Debug_Printf("Warning: FactionClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",key.Value.c_str(),faction->Name.c_str());
                }
            }
            if(engine_xml::Has_Children(cursor)) {
                const auto child=static_cast<std::int32_t>(engine_xml::Enter(cursor));
                if(child>=0&&child!=1) {
                    ++depth;Parse_Faction_Database_WH(self,cursor);engine_xml::Leave(cursor);--depth;
                }
            }
            const auto next=depth>0?Xml_Cursor_Next_Sibling(cursor):1;
            if(next!=0)break;
        }
    }
    auto* display=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&faction->NameKey,1));
    if(display!=&faction->Display)Assign_Wide_Text_TC(&faction->Display,display->c_str(),display->Size);
    auto* plural=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),faction->PluralKey.Size?&faction->PluralKey:&faction->NameKey,1));
    if(plural!=&faction->Plural)Assign_Wide_Text_TC(&faction->Plural,plural->c_str(),plural->Size);
}
REIMPL_REPLACE(0x14033e9a0,leaf::Parse_Faction_Database_WH);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/lua_script.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <cwchar>
namespace {
struct Map_Name_WH { std::uint8_t Prefix[0x40]; game_stl::WString Name; };
static_assert(offsetof(Map_Name_WH,Name)==0x40);
struct Task_Force_WH { std::uint8_t Prefix[0xf0]; void* Owner; };
static_assert(offsetof(Task_Force_WH,Owner)==0xf0);
struct Game_Mode_WH { std::uint8_t Prefix[0x30]; void* Retreat; };
static_assert(offsetof(Game_Mode_WH,Retreat)==0x30);
}
namespace leaf {
void* Get_Map_Display_Name_WH(void* output,const void* source,std::int32_t category) {
    auto* text=static_cast<const game_stl::WString*>(source);
    game_stl::String narrow;
    if(category==1) {
        Construct_Utf8_From_Wide_BV(&narrow,text->c_str());
        void* object=Lookup_Uppercase_Name_CA(engine::resources::Campaigns(),reinterpret_cast<std::string*>(&narrow));
        game_stl::Tidy(&narrow);
        if(object) Get_Localized_Name_VV(object,output);
        else Copy_Construct_WString(output,Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<char>(0x140815698)));
        return output;
    }
    const auto units=text->Size+8;
    auto* buffer=static_cast<wchar_t*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(units>UINT64_MAX/2?UINT64_MAX:units*2));
    const wchar_t* input=text->c_str();
    wchar_t* cursor=buffer;
    do { *cursor++=*input; } while(*input++);
    for(wchar_t* star=std::wcschr(buffer,L'*');star;star=std::wcschr(buffer,L'*')) *star=L'\\';
    Construct_Utf8_From_Wide_BV(&narrow,buffer);
    auto* record=static_cast<Map_Name_WH*>(Find_Named_Record_KL(engine::maps::Get(),&narrow));
    game_stl::Tidy(&narrow);
    game_stl::Game_Delete(buffer,0); // 140769c94 ignores the volatile size register.
    const void* name=record&&record->Name.Size?&record->Name:Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<char>(0x140815698));
    Copy_Construct_WString(output,name);
    return output;
}
REIMPL_REPLACE(0x1400c36a0,leaf::Get_Map_Display_Name_WH);
void Open_Network_Options_WH(std::uint8_t first,std::uint8_t second) {
    auto* id=reimpl::at<std::int32_t>(0x140a11b38);
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    if(network_profile::Dialog().Active==1&&engine::ui::Find_Visible_Dialog_By_Id(gui,*id)) return;
    game_stl::String name; name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x1a;name.Capacity=31;
    std::memcpy(name.Pointer,"IDD_NETWORK_OPTIONS_DIALOG\000",0x1b);
    *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x1400cfb70),0,1,1.0f,1));
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x17;name.Capacity=31;
    std::memcpy(name.Pointer,"IDC_DIALOG_CLOSE_BUTTON\000",0x18);
    Set_Gadget_Visible_NY(gui,*id,reinterpret_cast<std::string*>(&name),0);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    network_profile::Dialog().In_Game=first;network_profile::Dialog().Multiplayer=second;
    Populate_Network_Options_UZ();
    auto* network=&net::Primary_Nat_Utility();
    Init_COM_Ref_Object(network);Ensure_Object_50_And_Test(network);Queue_NAT_Reset(network);
    auto tick=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    network_profile::Dialog().Start_Tick=tick;network_profile::Dialog().Last_Update=tick;
    Update_Network_Diagnostics_VA();
    network_profile::Capture_Options();
    network_profile::Dialog().Active=1;
}
REIMPL_REPLACE(0x1400ce6b0,leaf::Open_Network_Options_WH);
void* Withdraw_Land_Units_WH(void* self,void* script) {
    void* coordinator=(*engine::modes::Manager_Field<Game_Mode_WH*,0x38>())->Retreat;
    if(!coordinator) {
        Script_Error_VR(script,reimpl::at<char>(0x1408c3d90)); return nullptr;
    }
    auto* force=static_cast<Task_Force_WH*>(self);
    auto get_owner=[&](){return reimpl::original<Event_Object_WH*(*)(void*)>(0x1405f7020)(force->Owner);};
    // Signature from call site 1406ec306: RCX coordinator, EDX owner id, EAX predicate.
    auto query=Slot_WH<std::uint32_t(*)(void*,std::uint32_t)>(coordinator,9);
    bool value=false;
    if(!query(coordinator,get_owner()->Owner)) {
        Request_Retreat_TE(coordinator,static_cast<std::int32_t>(get_owner()->Owner),0);value=true;
    }
    auto* result=luascript::New_Bool(value);
    if(!result) return nullptr;
    auto* table=luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1: 1401f92b0/c0; Push preserves both retains and release.
    luascript::Push(table,result);
    return table;
}
REIMPL_REPLACE(0x1406ec2b0,leaf::Withdraw_Land_Units_WH);
}

#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
namespace {
struct Effect_Type_WH { std::uint8_t Prefix[0xf8]; game_stl::String Name; };
static_assert(offsetof(Effect_Type_WH,Name)==0xf8);
struct Effect_Source_State_WH { std::uint8_t Prefix[0x2c8]; std::uint8_t Disabled; };
static_assert(offsetof(Effect_Source_State_WH,Disabled)==0x2c8);
struct Effect_Source_WH { std::uint8_t Prefix[0xb8]; Effect_Source_State_WH* State; std::uint8_t Pad[0x1d8]; Effect_Type_WH* Type; std::uint8_t Pad2[0x95]; std::uint8_t CachedOwner; };
static_assert(offsetof(Effect_Source_WH,State)==0xb8);
static_assert(offsetof(Effect_Source_WH,Type)==0x298);
static_assert(offsetof(Effect_Source_WH,CachedOwner)==0x335);
struct Effect_Player_WH { std::uint8_t Prefix[0x28]; game_stl::WString Name; std::uint8_t Pad[0x88]; void* Properties; };
static_assert(offsetof(Effect_Player_WH,Name)==0x28);
static_assert(offsetof(Effect_Player_WH,Properties)==0xd0);
struct Effect_WH { std::uint8_t Prefix[0x18]; game_stl::String Name; std::uint8_t Pad[0x140]; float Value; std::int32_t Key; std::uint8_t PerType; };
static_assert(offsetof(Effect_WH,Name)==0x18);
static_assert(offsetof(Effect_WH,Value)==0x178);
static_assert(offsetof(Effect_WH,Key)==0x17c);
static_assert(offsetof(Effect_WH,PerType)==0x180);
struct Effect_List_Node_WH { Effect_List_Node_WH* Next; Effect_List_Node_WH* Prev; Effect_Type_WH* Type; };
static_assert(offsetof(Effect_List_Node_WH,Next)==0);
static_assert(offsetof(Effect_List_Node_WH,Prev)==8);
static_assert(offsetof(Effect_List_Node_WH,Type)==0x10);
struct Effect_List_WH { Effect_List_Node_WH* Head; std::uint64_t Size; };
void Destroy_Effect_List_WH(Effect_List_WH* list) {
    list->Head->Prev->Next=nullptr;
    for(auto* node=list->Head->Next;node;) {auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}
    game_stl::Game_Delete(list->Head,0x18);
}
Effect_List_WH New_Effect_List_WH() {
    auto* head=static_cast<Effect_List_Node_WH*>(game_stl::Game_New(0x18));
    head->Next=head;head->Prev=head;return {head,0};
}
}
namespace leaf {
std::uint32_t Apply_Player_Effects_WH(void* self,void* source,void* destination) {
    auto* effect=static_cast<Effect_WH*>(self);auto* object=static_cast<Effect_Source_WH*>(source);auto* player=static_cast<Effect_Player_WH*>(destination);
    if(!object||!player||(object->State&&object->State->Disabled==1)||Int32_2F4_Of_Sub_B8_Or_Minus1(source)==0) return 0;
    auto list=New_Effect_List_WH();std::uint8_t applied=0;
    if(Gather_Allowed_Types_VR(self,&list,source)) {
        for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) {
            auto* type=node->Type;if(!type) continue;
            void* entry=engine::production::Player_Time_Modifier_Entry(player,type);
            if(!entry) continue;
            game_stl::String stored;
            auto* name=Copy_Stored_Name_CA(object->Type,reinterpret_cast<std::string*>(&stored));
            const char* chars=name->c_str();
            alignas(8) std::uint8_t key[0x20];
            void* result=Init_Object_Key_From_Name(self,key,source,0);
            applied|=static_cast<std::uint8_t>(Insert_Timed_Modifier_TY(entry,&effect->Value,&effect->Key,result,chars,-1.0f));
            Clear_Object_Key_Record(key);
            if(stored.Capacity>=16) game_stl::Deallocate_Bytes(stored.Pointer,stored.Capacity+1);
            Debug_Printf("%s has APPLIED its %s effect for object type %s to player %S.\012",object->Type->Name.c_str(),effect->Name.c_str(),type->Name.c_str(),player->Name.c_str());
        }
        if(applied==1) Apply_Effect_To_Two_Objects_CG(self,source,nullptr);
    }
    Destroy_Effect_List_WH(&list);return applied;
}
REIMPL_REPLACE(0x14070b3f0,leaf::Apply_Player_Effects_WH);
std::uint32_t Remove_Player_Effects_WH(void* self,void* source,void* destination) {
    if(!source||!destination) return 0;
    auto* effect=static_cast<Effect_WH*>(self);auto* object=static_cast<Effect_Source_WH*>(source);auto* player=static_cast<Effect_Player_WH*>(destination);
    if(effect->PerType==1&&object->CachedOwner!=0xff) {
        struct Owner_WH { std::uint32_t Prefix; std::uint32_t Index; };
        static_assert(offsetof(Owner_WH,Index)==4);
        auto* owner=static_cast<Owner_WH*>(Get_Cached_Owner_Value_KR(source));
        void* type=::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),owner->Index);
        return Remove_Type_Effects_WA(self,source,type);
    }
    void* properties=player->Properties;
    if(!properties) return 0;
    auto list=New_Effect_List_WH();
    if(!Gather_Allowed_Types_VR(self,&list,source)) {Destroy_Effect_List_WH(&list);return 0;}
    std::int32_t removed=0;
    for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) {
        if(!node->Type) continue;
        void* entry=Find_Payload_By_Key_GA(properties,node->Type);
        if(!entry) continue;
        alignas(8) std::uint8_t key[0x20];
        void* result=Init_Object_Key_From_Name(self,key,source,0);
        const auto success=Remove_Matching_Keys_TZ(entry,result,&effect->Key);
        Clear_Object_Key_Record(key);
        if(success==1) ++removed;
    }
    Remove_Named_Object_Effect(self,source,destination,0);
    Destroy_Effect_List_WH(&list);return removed>0?1u:0u;
}
REIMPL_REPLACE(0x14070ab50,leaf::Remove_Player_Effects_WH);
}

namespace {
struct Load_Task_WH {
    std::uint8_t Prefix[0x30]; std::uint8_t Identity[0x10]; void* Value;void* Script;
    game_stl::Vector<std::uint32_t> Items;
    std::uint32_t Triple[3];std::uint32_t Field74,Field78,Field7c,Field80;std::uint8_t Flag;
};
static_assert(offsetof(Load_Task_WH,Identity)==0x30);
static_assert(offsetof(Load_Task_WH,Value)==0x40);
static_assert(offsetof(Load_Task_WH,Script)==0x48);
static_assert(offsetof(Load_Task_WH,Items)==0x50);
static_assert(offsetof(Load_Task_WH,Triple)==0x68);
static_assert(offsetof(Load_Task_WH,Field74)==0x74);
static_assert(offsetof(Load_Task_WH,Field78)==0x78);
static_assert(offsetof(Load_Task_WH,Field7c)==0x7c);
static_assert(offsetof(Load_Task_WH,Field80)==0x80);
static_assert(offsetof(Load_Task_WH,Flag)==0x84);
}
namespace leaf {
// Micro cases decoded from image table 140723a88 (11 image-relative dwords).
std::uint8_t Load_Task_Fields_WH(void* self,void* script,void* source) {
    auto* object=static_cast<Load_Task_WH*>(self);auto* reader=static_cast<ChunkReaderClass*>(source);std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: result&=reimpl::original<std::uint8_t(*)(void*,void*,void*)>(0x1407d8fa0)(self,script,source);break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 2: {
                    std::uint64_t saved=0;result&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(object->Identity):0);break;
                }
                case 4: for(auto& value:object->Triple) result&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));break;
                case 5: reader->Read(&object->Field78,4,nullptr);break;
                case 6: reader->Read(&object->Field74,4,nullptr);break;
                case 7: case 8: break;
                case 10: reader->Read(&object->Field80,4,nullptr);break;
                case 11: reader->Read(&object->Flag,1,nullptr);break;
                case 12: reader->Read(&object->Field7c,4,nullptr);break;
                default: result=0;break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 3: {
            object->Items.Last=object->Items.First;std::uint8_t good=1;
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==3) {
                    std::uint32_t value;
                    good&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));
                    if(good) {
                        if(object->Items.Last==object->Items.End) Insert_Dword_Reallocate_TA(&object->Items,object->Items.Last,&value);
                        else *object->Items.Last++=value;
                    }
                }
                reader->Close_Micro_Chunk();
            }
            result&=good;break;
        }
        case 9: result&=Load_Lua_Value_VO(reader,&object->Value,script);break;
        default:result=0;break;
        }
        reader->Close_Chunk();
    }
    object->Script=script;return result;
}
REIMPL_REPLACE(0x140723820,leaf::Load_Task_Fields_WH);
}

#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include <cmath>
#include <intrin.h>
namespace {
struct Ability_Object_WH { std::uint8_t Prefix[0x2b0]; Ability_Object_WH* Parent; std::uint8_t Gap[0x90]; std::uint8_t GroupSlot; std::uint8_t Gap2[0x2f]; std::uint8_t RechargeSlot; };
static_assert(offsetof(Ability_Object_WH,Parent)==0x2b0);
static_assert(offsetof(Ability_Object_WH,GroupSlot)==0x348);
static_assert(offsetof(Ability_Object_WH,RechargeSlot)==0x378);
// Signature from call sites 1403a40ec/4107/415a/41b5/4206: RCX and EDX, RAX pointer.
void* Ability_Interface_WH(void* object,std::uint32_t id) { return (*reinterpret_cast<void*(**const*)(void*,std::uint32_t)>(object))[2](object,id); }
struct Epoch_Block_WH { std::uint8_t Prefix[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Epoch_Block_WH,Epoch)==0xd4);
void Enter_Static_WH(std::uintptr_t guard,std::uintptr_t dtor) {
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto blocks=reinterpret_cast<Epoch_Block_WH* const*>(__readgsqword(0x58));
    if(*reimpl::at<std::int32_t>(guard)>blocks[index]->Epoch) {
        reimpl::original<void(*)(void*)>(0x14076a054)(reimpl::at<void>(guard));
        if(*reimpl::at<std::int32_t>(guard)==-1) {
            reimpl::original<std::int32_t(*)(void*)>(0x140769ee4)(reimpl::at<void>(dtor));
            reimpl::original<void(*)(void*)>(0x140769ff4)(reimpl::at<void>(guard));
        }
    }
}
// These two vectors retain their backing across evaluations. Each has its own
// native CRT lifetime gate after the null-target gate at the recovered first-use points.
// The vectors themselves are zero-initialized so explicit cleanup before first
// use remains a no-op and does not register a lifetime.
game_stl::Vector<std::uint32_t> Owner_Ratio_Denominator_Storage_WH{};
game_stl::Vector<std::uint32_t> Owner_Ratio_Numerator_Storage_WH{};
void Destroy_Owner_Ratio_Denominator_WH() {
    if(Owner_Ratio_Denominator_Storage_WH.First)
        game_stl::Free_Storage(&Owner_Ratio_Denominator_Storage_WH);
}
void Destroy_Owner_Ratio_Numerator_WH() {
    if(Owner_Ratio_Numerator_Storage_WH.First)
        game_stl::Free_Storage(&Owner_Ratio_Numerator_Storage_WH);
}
template<void (*Cleanup)()>
struct Owner_Ratio_Lifetime_WH {
    ~Owner_Ratio_Lifetime_WH() { Cleanup(); }
};
game_stl::Vector<std::uint32_t>* Owner_Ratio_Denominator_WH() {
    static Owner_Ratio_Lifetime_WH<Destroy_Owner_Ratio_Denominator_WH> lifetime;
    return &Owner_Ratio_Denominator_Storage_WH;
}
game_stl::Vector<std::uint32_t>* Owner_Ratio_Numerator_WH() {
    static Owner_Ratio_Lifetime_WH<Destroy_Owner_Ratio_Numerator_WH> lifetime;
    return &Owner_Ratio_Numerator_Storage_WH;
}
struct Ratio_Target_WH { std::uint8_t Prefix[0x58]; std::int32_t Owner; };
static_assert(offsetof(Ratio_Target_WH,Owner)==0x58);
struct Ratio_Self_WH { std::uint8_t Prefix[0x98]; Ratio_Target_WH* Target; };
static_assert(offsetof(Ratio_Self_WH,Target)==0x98);
struct Ratio_Evaluator_WH { std::uint8_t Prefix[0x40]; void* Evaluator; };
static_assert(offsetof(Ratio_Evaluator_WH,Evaluator)==0x40);
struct Ratio_Input_WH { std::uint8_t Prefix[0x58]; Ratio_Evaluator_WH* Context; };
static_assert(offsetof(Ratio_Input_WH,Context)==0x58);
struct Ratio_Owner_WH { std::uint8_t Prefix[0x478]; std::uint32_t Value; };
static_assert(offsetof(Ratio_Owner_WH,Value)==0x478);
void Append_Ratio_WH(game_stl::Vector<std::uint32_t>* v,const std::uint32_t* value) {
    if(v->Last==v->End) leaf::Insert_Dword_Reallocate_TA(v,v->Last,value); else *v->Last++=*value;
}
struct Particle_WH { float Position[3]; float Velocity[3]; std::uint8_t Gap[0x55]; std::uint8_t Collided; std::uint8_t Tail[2]; };
static_assert(offsetof(Particle_WH,Position)==0);static_assert(offsetof(Particle_WH,Velocity)==0xc);static_assert(offsetof(Particle_WH,Collided)==0x6d);static_assert(sizeof(Particle_WH)==0x70);
struct Particle_Mode_WH { std::uint8_t Prefix[0x898]; std::int32_t Mode; float Restitution; };
static_assert(offsetof(Particle_Mode_WH,Mode)==0x898);static_assert(offsetof(Particle_Mode_WH,Restitution)==0x89c);
struct Particle_Plane_WH { std::uint8_t Prefix[0x31c]; std::uint8_t Flags; std::uint8_t Gap[3]; std::int32_t Mode; float Restitution; float Plane[4]; };
static_assert(offsetof(Particle_Plane_WH,Flags)==0x31c);static_assert(offsetof(Particle_Plane_WH,Mode)==0x320);static_assert(offsetof(Particle_Plane_WH,Restitution)==0x324);static_assert(offsetof(Particle_Plane_WH,Plane)==0x328);
struct Particle_System_WH { std::uint8_t Prefix[0xc8]; Particle_WH* Particles; std::uint8_t Gap[0x30]; Particle_Plane_WH* Plane; std::uint8_t Gap2[0x10]; Particle_Mode_WH* Collision; std::uint8_t Gap3[0x140]; void* Interface; };
static_assert(offsetof(Particle_System_WH,Particles)==0xc8);static_assert(offsetof(Particle_System_WH,Plane)==0x100);static_assert(offsetof(Particle_System_WH,Collision)==0x118);static_assert(offsetof(Particle_System_WH,Interface)==0x260);
struct Particle_Hit_WH { std::uint8_t Enabled,Hit,Padding[2]; float Fraction,Zero,Normal[3],Plane,Position[2]; };
static_assert(offsetof(Particle_Hit_WH,Enabled)==0);static_assert(offsetof(Particle_Hit_WH,Hit)==1);static_assert(offsetof(Particle_Hit_WH,Fraction)==4);static_assert(offsetof(Particle_Hit_WH,Zero)==8);static_assert(offsetof(Particle_Hit_WH,Normal)==0xc);static_assert(offsetof(Particle_Hit_WH,Plane)==0x18);static_assert(offsetof(Particle_Hit_WH,Position)==0x1c);static_assert(sizeof(Particle_Hit_WH)==0x24);
struct Particle_Ray_WH { float Start[3],End[3],Difference[3],Normalized[3],SquaredLength,Length; };
static_assert(offsetof(Particle_Ray_WH,Start)==0);static_assert(offsetof(Particle_Ray_WH,End)==0xc);static_assert(offsetof(Particle_Ray_WH,Difference)==0x18);static_assert(offsetof(Particle_Ray_WH,Normalized)==0x24);static_assert(offsetof(Particle_Ray_WH,SquaredLength)==0x30);static_assert(offsetof(Particle_Ray_WH,Length)==0x34);static_assert(sizeof(Particle_Ray_WH)==0x38);
}
namespace leaf {
bool Toggle_Unit_Ability_WH(void* self,std::int32_t ability,std::uint8_t enable) {
    if(!Can_Perform_Object_Action_VN(self,ability,1,1)&&enable) return false;
    if(!Has_Unit_Ability_VO(self,ability))return false;
    if(enable&&GameObject_Has_Active_Locomotion_PF(self))return false;
    auto slot=engine::ability::Command(engine::ability::Table_As<void>(),static_cast<std::uint32_t>(ability));
    if(slot==-1)return false;
    auto* action=Ability_Interface_WH(self,static_cast<std::uint32_t>(slot));if(!action)return false;
    if(void* state=Ability_Interface_WH(self,9)) {
        // Signature from call site 1403a4118: RCX, DL=1; return ignored.
        (*reinterpret_cast<void(**const*)(void*,std::uint8_t)>(state))[27](state,1);
    }
    if(ability!=39&&(ability!=6||!enable))Refresh_Object_Then_Forward(self);
    auto* object=static_cast<Ability_Object_WH*>(self);auto* root=object->Parent?object->Parent:object;
    if(root->GroupSlot!=0xff)if(void* group=Ability_Interface_WH(root,22))Group_Set_Target_RP(group,nullptr,-1);
    const auto inactive=[&](){return tiny::Dword_Field_Equals<0x3c,0>(action);};
    if(enable) {
        if(Has_Positive_Count_SB(action)) {
            // Signature from call site 1403a418b: RCX only, return ignored.
            (*reinterpret_cast<void(**const*)(void*)>(action))[23](action);
            if(inactive()&&object->RechargeSlot!=0xff)if(void* recharge=Ability_Interface_WH(self,70))reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(recharge,ability);
        }
    } else if(inactive()) {
        if(ability!=6&&ability!=39)Refresh_Object_Then_Forward(self);
        // Signature from call site 1403a41ec: RCX only, return ignored.
        (*reinterpret_cast<void(**const*)(void*)>(action))[24](action);
        if(object->RechargeSlot!=0xff)if(void* recharge=Ability_Interface_WH(self,70))if(!Slot_Flag_Clear_Or_Value_Ordered(recharge,ability))Refresh_Recharge_Preserving_Fraction_VX(recharge,ability);
    }
    return true;
}
REIMPL_REPLACE(0x1403a4070,leaf::Toggle_Unit_Ability_WH);
std::uint32_t Evaluate_Owner_Ratio_WH(void* self,void* input,double* output) {
    auto* object=static_cast<Ratio_Self_WH*>(self);if(!object->Target)return 0;
    auto* a=Owner_Ratio_Denominator_WH();if(a->Last!=a->First)a->Last=a->First;
    auto* owner=::players::Native_Index_Lookup<Ratio_Owner_WH*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->Target->Owner);
    std::uint32_t value=owner->Value;Append_Ratio_WH(a,&value);Append_Ratio_WH(a,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e14>());
    auto* b=Owner_Ratio_Numerator_WH();if(b->Last!=b->First)b->Last=b->First;
    Append_Ratio_WH(b,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Ratio_WH(b,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
    void* evaluator=static_cast<Ratio_Input_WH*>(input)->Context->Evaluator;
    if(!evaluator)return 0;
    return Evaluate_Ratio_WB(evaluator,input,output,reinterpret_cast<const std::uint64_t*>(b),reinterpret_cast<const std::uint64_t*>(a));
}
REIMPL_REPLACE(0x140732f40,leaf::Evaluate_Owner_Ratio_WH);
REIMPL_REPLACE(0x1407fb230,Destroy_Owner_Ratio_Denominator_WH);
REIMPL_REPLACE(0x1407fb380,Destroy_Owner_Ratio_Numerator_WH);
void Collide_And_Integrate_Particle_WH(void* self,std::int32_t index,float delta) {
    auto* system=static_cast<Particle_System_WH*>(self);auto* p=&system->Particles[index];
    Particle_Hit_WH hit;hit.Enabled=1;hit.Hit=0;hit.Fraction=1;hit.Zero=0;hit.Normal[0]=0;hit.Normal[1]=0;hit.Normal[2]=1;hit.Plane=0;hit.Position[0]=0;hit.Position[1]=0;
    float start[4],end[4];for(unsigned i=0;i<3;++i){start[i]=p->Position[i];end[i]=((delta*p->Velocity[i])*1.1f)+p->Position[i];}
    auto mode=system->Collision->Mode;auto restitution=system->Collision->Restitution;bool collided=false;
    if((system->Plane->Flags&4)&&system->Interface) {
        // Signature from call site 14016745d: RCX interface, RDX start, R8 end, R9 hit; AL bool.
        collided=(*reinterpret_cast<bool(**const*)(void*,void*,void*,void*)>(system->Interface))[25](system->Interface,start,end,&hit);
    }
    if(!collided) {
        if(!system->Plane->Mode){Integrate_Particle_VR(self,index,delta);return;}
        Particle_Ray_WH ray;for(unsigned i=0;i<3;++i){ray.Start[i]=start[i];ray.End[i]=end[i];ray.Difference[i]=end[i]-start[i];}
        ray.SquaredLength=(ray.Difference[1]*ray.Difference[1]+ray.Difference[0]*ray.Difference[0])+ray.Difference[2]*ray.Difference[2];ray.Length=std::sqrt(ray.SquaredLength);
        const float inverse=1.0f/ray.Length;for(unsigned i=0;i<3;++i)ray.Normalized[i]=ray.Difference[i]*inverse;
        if(!Update_Nearest_Ray_Plane_Hit_CU(&ray,&system->Plane->Plane,&hit)){Integrate_Particle_VR(self,index,delta);return;}
        mode=system->Plane->Mode;restitution=system->Plane->Restitution;
    }
    switch(mode) {
    case 1:Retire_Particle_VR(self,index);return;
    case 2:{const float dot=(p->Velocity[1]*hit.Normal[1]+p->Velocity[0]*hit.Normal[0])+p->Velocity[2]*hit.Normal[2];restitution+=1.0f;for(unsigned i=0;i<3;++i)p->Velocity[i]-=(hit.Normal[i]*dot)*restitution;break;}
    case 3:{const float radius=engine::graphics::Sample_Particle_Size(self,index);const float z=hit.Position[1]+radius;p->Collided=1;p->Position[2]=z>p->Position[2]?z:p->Position[2];return;}
    default:break;
    }
    Integrate_Particle_VR(self,index,delta);
}
REIMPL_REPLACE(0x140167350,leaf::Collide_And_Integrate_Particle_WH);
}

#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
namespace {
struct Sort_Pair_WH {float Key,Value;};static_assert(sizeof(Sort_Pair_WH)==8);static_assert(offsetof(Sort_Pair_WH,Key)==0);static_assert(offsetof(Sort_Pair_WH,Value)==4);
struct Sort_Bounds_WH {Sort_Pair_WH* First;Sort_Pair_WH* Last;};static_assert(sizeof(Sort_Bounds_WH)==16);
void Adjust_Heap_WH(Sort_Pair_WH* first,std::int64_t top,std::int64_t count,Sort_Pair_WH value) {
    auto hole=top;const auto half=(count-1)>>1;
    while(hole<half){auto child=hole*2+1;if(!(first[child].Key>=first[child+1].Key))++child;first[hole]=first[child];hole=child;}
    if(hole==half&&!(count&1)){first[hole]=first[count-1];hole=count-1;}
    while(top<hole){auto parent=(hole-1)>>1;if(!(value.Key>=first[parent].Key))break;first[hole]=first[parent];hole=parent;}
    first[hole]=value;
}
#pragma pack(push,4)
struct Font_Record_WH {game_stl::WString Text;void* Raster;std::uint32_t Flags;float Color[4],Shadow[4];std::uint8_t Bold,Italic,Padding[2];float Scale;std::uint32_t Extra;};
#pragma pack(pop)
static_assert(sizeof(Font_Record_WH)==0x58);static_assert(offsetof(Font_Record_WH,Text)==0);static_assert(offsetof(Font_Record_WH,Raster)==0x20);static_assert(offsetof(Font_Record_WH,Flags)==0x28);static_assert(offsetof(Font_Record_WH,Color)==0x2c);static_assert(offsetof(Font_Record_WH,Shadow)==0x3c);static_assert(offsetof(Font_Record_WH,Bold)==0x4c);static_assert(offsetof(Font_Record_WH,Italic)==0x4d);static_assert(offsetof(Font_Record_WH,Scale)==0x50);static_assert(offsetof(Font_Record_WH,Extra)==0x54);
}
namespace leaf {
void Sort_Float_Pairs_WH(void* begin,void* end,std::int64_t budget,std::uint8_t flag) {
    auto* first=static_cast<Sort_Pair_WH*>(begin);auto* last=static_cast<Sort_Pair_WH*>(end);
    while(last-first>32){if(budget<=0){const auto n=last-first;for(auto top=n/2;top>0;){--top;Adjust_Heap_WH(first,top,n,first[top]);}for(auto count=n-1;count>0;--count){const auto value=first[count];first[count]=first[0];Adjust_Heap_WH(first,0,count,value);}return;}
        Sort_Bounds_WH bounds;Partition_Float_Pairs_LR(&bounds,first,last);budget=(budget>>1)+(budget>>2);
        if(bounds.First-first<last-bounds.Last){Sort_Float_Pairs_WH(first,bounds.First,budget,flag);first=bounds.Last;}else{Sort_Float_Pairs_WH(bounds.Last,last,budget,flag);last=bounds.First;}
    }
    if(first==last)return;
    for(auto* current=first+1;current!=last;++current){const auto value=*current;if(first->Key>=value.Key){std::memmove(first+1,first,static_cast<std::size_t>(current-first)*8);*first=value;}else{auto* hole=current;while((hole-1)->Key>=value.Key){*hole=*(hole-1);--hole;}*hole=value;}}
}
REIMPL_REPLACE(0x1402c3c10,leaf::Sort_Float_Pairs_WH);
std::uint32_t Parse_Font_Styles_WH(void* self,void* cursor,void* records) {
    auto* styles=static_cast<Font_Record_WH*>(records);std::uint8_t good=1;std::int32_t next;
    do {
        game_stl::String name;game_stl::Construct_Empty(&name);
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&name)))<0)good=0;
        std::int32_t index=-1;const bool global=name.Size==14&&std::memcmp(name.c_str(),"Global_Default",14)==0;
        if(!global&&!gui::Find_Gadget(name.c_str(),&index)){
            game_stl::Tidy(&name);return 0;
        }
        if(static_cast<std::int32_t>(engine_xml::Enter(cursor))<0)good=0;
        if(global){Font_Record_WH local;local.Text.Pointer=nullptr;local.Text.Size=0;local.Text.Capacity=7;local.Raster=nullptr;local.Flags=0;Float4_Set_One(local.Color);Float4_Set_One(local.Shadow);local.Bold=0;local.Italic=0;local.Scale=1;local.Extra=0;
            if(static_cast<std::uint8_t>(Parse_Font_Attributes_WA(self,cursor,&local))){for(unsigned i=0;i<18;++i)if(!styles[i].Raster){auto& dst=styles[i];Assign_Wide_Text_TC(&dst.Text,local.Text.c_str(),local.Text.Size);dst.Flags=local.Flags;std::memcpy(dst.Color,local.Color,16);dst.Bold=local.Bold;dst.Italic=local.Italic;dst.Extra=local.Extra;dst.Scale=local.Scale;dst.Raster=local.Raster;std::memcpy(dst.Shadow,local.Shadow,16);engine::text::Retain_Font(engine::text::Font_Manager(),local.Raster);}Release_Cached_Raster_QJ(engine::text::Font_Manager(),local.Raster);}else good=0;
            game_stl::Tidy(&local.Text);
        }else{void* old=styles[index].Raster;if(!static_cast<std::uint8_t>(Parse_Font_Attributes_WA(self,cursor,&styles[index]))){good=0;styles[index].Raster=old;}else if(old)Release_Cached_Raster_QJ(engine::text::Font_Manager(),old);}
        if(static_cast<std::int32_t>(engine_xml::Leave(cursor))<0)good=0;
        next=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));game_stl::Tidy(&name);
    }while(next>=0);
    return good;
}
REIMPL_REPLACE(0x1401c4bc0,leaf::Parse_Font_Styles_WH);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
namespace {
struct Small_Int_Array_WH {std::int32_t* First;std::int32_t Inline[2];std::int8_t Count;std::uint8_t Tail[7];};static_assert(sizeof(Small_Int_Array_WH)==24);static_assert(offsetof(Small_Int_Array_WH,First)==0);static_assert(offsetof(Small_Int_Array_WH,Count)==16);
struct Muzzle_Data_WH {std::uint8_t Prefix[0x90];Small_Int_Array_WH Bones,Flashes;std::uint8_t FlashStates[16];std::int32_t StateCount;std::uint8_t Gap[4];Small_Int_Array_WH Lights;std::int32_t Active;};
static_assert(offsetof(Muzzle_Data_WH,Bones)==0x90);static_assert(offsetof(Muzzle_Data_WH,Flashes)==0xa8);static_assert(offsetof(Muzzle_Data_WH,FlashStates)==0xc0);static_assert(offsetof(Muzzle_Data_WH,StateCount)==0xd0);static_assert(offsetof(Muzzle_Data_WH,Lights)==0xd8);static_assert(offsetof(Muzzle_Data_WH,Active)==0xf0);
struct Muzzle_Type_WH {std::uint8_t Prefix[0x580];game_stl::String PrefixName;std::uint8_t Gap[0x70];game_stl::String LightName;};static_assert(offsetof(Muzzle_Type_WH,PrefixName)==0x580);static_assert(offsetof(Muzzle_Type_WH,LightName)==0x610);
struct Muzzle_Object_WH {std::uint8_t Prefix[0xf0];Muzzle_Data_WH* Data;std::uint8_t Gap[0x1a0];Muzzle_Type_WH* Type;void* Render;};static_assert(offsetof(Muzzle_Object_WH,Data)==0xf0);static_assert(offsetof(Muzzle_Object_WH,Type)==0x298);static_assert(offsetof(Muzzle_Object_WH,Render)==0x2a0);
struct Muzzle_Owner_WH {std::uint8_t Prefix[0x28];Muzzle_Object_WH* Object;};static_assert(offsetof(Muzzle_Owner_WH,Object)==0x28);
struct Light_Node_WH {void* VTable;std::uint8_t Gap[0x28];std::uint8_t Flags;};static_assert(offsetof(Light_Node_WH,Flags)==0x30);
bool Is_Light_WH(void* node) {
    if(!node)return false;
    // Signature from call sites 14054cd7a/ce64: RCX only; RDX is vtable scratch; RAX type descriptor.
    auto* type=(*reinterpret_cast<game::RenderTypeDescriptor*(**const*)(void*)>(node))[4](node);
    for(;type;type=type->Parent)if(type==reinterpret_cast<const game::RenderTypeDescriptor*>(engine::graphics::Light_Renderable_Type()))return true;
    return false;
}
void Append_Muzzle_WH(Small_Int_Array_WH* array,std::int32_t* value){leaf::Append_Int_To_Small_Vector(array,value);}
}
namespace leaf {
void Initialize_Muzzle_Resources_WH(void* self) {
    auto* owner=static_cast<Muzzle_Owner_WH*>(self);auto* data=owner->Object->Data;
    if(data){data->Bones.Count=0;data->Flashes.Count=0;data->StateCount=0;data->Lights.Count=0;data->Active=-1;
        if(!owner->Object->Render||!game::Get_Hierarchy_Model(owner->Object->Render))return;
        void* model=game::Get_Hierarchy_Model(owner->Object->Render);char name[128];
        Format_Narrow_Unbounded_Flagged_IY(name,engine::graphics::model_names::Muzzle_First,owner->Object->Type->PrefixName.c_str());
        if(Find_Owner_String_Index_RW(model,name)>=0){std::int32_t index=0;for(;;){Format_Narrow_Unbounded_Flagged_IY(name,engine::graphics::model_names::Muzzle_Numbered,owner->Object->Type->PrefixName.c_str(),index++);auto id=Find_Owner_String_Index_RW(model,name);if(id<0)break;Append_Muzzle_WH(&data->Bones,&id);data->Active=0;
                char flash[128];std::strcpy(flash,name);std::memcpy(flash+std::strlen(flash),"_FLASH",7);id=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,flash));if(id>=0){Append_Muzzle_WH(&data->Flashes,&id);std::int32_t zero=0;Add_Vector_Dword_BV(&data->FlashStates,&zero);}
                char light[128];std::strcpy(light,name);std::memcpy(light+std::strlen(light),"_LIGHT",7);id=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,light));if(id>=0){void* node=Pair16_Value_At(model,id);if(Is_Light_WH(node)){Append_Muzzle_WH(&data->Lights,&id);static_cast<Light_Node_WH*>(node)->Flags|=1;}}
            }}
    }
    auto* object=owner->Object;data=object->Data;const auto* name=&object->Type->LightName;
    if(!name->Size||!object->Render||!game::Get_Hierarchy_Model(object->Render))return;
    void* preset=Find_Named_Registry_Object_CR(name->c_str());void* model=game::Get_Hierarchy_Model(owner->Object->Render);
    if(preset&&model&&data->Lights.Count>0){for(std::int32_t i=0;i<data->Lights.Count;++i){void* node=Pair16_Value_At(model,data->Lights.First[static_cast<std::int8_t>(i)]);if(Is_Light_WH(node))Copy_Render_Settings_VV(node,preset);}}
}
REIMPL_REPLACE(0x14054cb00,leaf::Initialize_Muzzle_Resources_WH);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
namespace {
struct Label_Style_WH {std::uint32_t Id;std::uint8_t Gap[0xb4];float X,Y;std::uint8_t Gap2[0x78];float Scale;};static_assert(offsetof(Label_Style_WH,Id)==0);static_assert(offsetof(Label_Style_WH,X)==0xb8);static_assert(offsetof(Label_Style_WH,Y)==0xbc);static_assert(offsetof(Label_Style_WH,Scale)==0x138);
struct Label_Object_WH {std::uint8_t Prefix[0x10];game_stl::String StyleName;std::int32_t StyleIndex;std::uint8_t Gap[0x10];float X,Y,Width,Height;std::uint8_t Gap2[0x2c];Label_Style_WH* Style;std::uint8_t Gap3[0x10];game_stl::WString Text;float Color[4],Shadow[4];std::uint8_t Gap4[0xa8];std::uint8_t After[0x90];std::uint8_t Clip[0xc0];std::uint8_t Draw[0xc9];std::uint8_t AlignLeft;std::uint8_t Gap5[0x12];float Margin;};
static_assert(offsetof(Label_Object_WH,StyleName)==0x10);static_assert(offsetof(Label_Object_WH,StyleIndex)==0x30);static_assert(offsetof(Label_Object_WH,X)==0x44);static_assert(offsetof(Label_Object_WH,Y)==0x48);static_assert(offsetof(Label_Object_WH,Width)==0x4c);static_assert(offsetof(Label_Object_WH,Height)==0x50);static_assert(offsetof(Label_Object_WH,Style)==0x80);static_assert(offsetof(Label_Object_WH,Text)==0x98);static_assert(offsetof(Label_Object_WH,Color)==0xb8);static_assert(offsetof(Label_Object_WH,Shadow)==0xc8);static_assert(offsetof(Label_Object_WH,After)==0x180);static_assert(offsetof(Label_Object_WH,Clip)==0x210);static_assert(offsetof(Label_Object_WH,Draw)==0x2d0);static_assert(offsetof(Label_Object_WH,AlignLeft)==0x399);static_assert(offsetof(Label_Object_WH,Margin)==0x3ac);
}
namespace leaf {
void Refresh_Label_Text_WH(void* self) {engine::ui::Layout_Combobox_Text(self);}
REIMPL_REPLACE(0x1401e8520,leaf::Refresh_Label_Text_WH);
}

#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
namespace {
struct Graph_Object_WH {std::uint8_t Prefix[0x150];std::int32_t Index;};static_assert(offsetof(Graph_Object_WH,Index)==0x150);
struct Graph_Edge_WH {std::int32_t Index;std::uint32_t Padding;void* Object;};static_assert(sizeof(Graph_Edge_WH)==16);static_assert(offsetof(Graph_Edge_WH,Index)==0);static_assert(offsetof(Graph_Edge_WH,Padding)==4);static_assert(offsetof(Graph_Edge_WH,Object)==8);
struct Graph_Node_WH {void* Object;game_stl::Vector<Graph_Edge_WH> Edges;};static_assert(sizeof(Graph_Node_WH)==32);static_assert(offsetof(Graph_Node_WH,Object)==0);static_assert(offsetof(Graph_Node_WH,Edges)==8);
struct Graph_Record_WH {std::uint64_t First,Second;std::int32_t State;std::uint32_t Padding;};static_assert(sizeof(Graph_Record_WH)==24);static_assert(offsetof(Graph_Record_WH,First)==0);static_assert(offsetof(Graph_Record_WH,Second)==8);static_assert(offsetof(Graph_Record_WH,State)==16);
struct Graph_WH {foundation::IdentityMap Map;game_stl::Vector<Graph_Node_WH*> Nodes;game_stl::Vector<Graph_Record_WH> First;std::uint32_t FirstCount;std::uint8_t Gap[4];game_stl::Vector<std::uint64_t> Links;std::uint32_t LinkCount;std::uint8_t Gap2[4];game_stl::Vector<Graph_Record_WH> Second;std::uint8_t Gap3[0xb4];std::uint8_t Ready;};
static_assert(offsetof(Graph_WH,Map)==0);static_assert(offsetof(Graph_WH,Nodes)==0x40);static_assert(offsetof(Graph_WH,First)==0x58);static_assert(offsetof(Graph_WH,FirstCount)==0x70);static_assert(offsetof(Graph_WH,Links)==0x78);static_assert(offsetof(Graph_WH,LinkCount)==0x90);static_assert(offsetof(Graph_WH,Second)==0x98);static_assert(offsetof(Graph_WH,Ready)==0x164);
void Append_Edge_WH(game_stl::Vector<Graph_Edge_WH>* v,const Graph_Edge_WH* edge){if(v->Last==v->End)leaf::Insert_Words16_SW(v,v->Last,edge);else *v->Last++=*edge;}
void Resize_Graph_Records_WH(game_stl::Vector<Graph_Record_WH>* v,std::uint64_t count,bool second){if(count<v->size())v->Last=v->First+count;else if(count>v->size()){if(count>v->capacity()){if(second)leaf::Grow_Records24_SJ(v,count);else leaf::Grow_Zero_Record24_Vector_TD(v,count);}else{while(v->size()<count){v->Last->First=0;v->Last->Second=0;v->Last->State=second?-1:0;++v->Last;}}}}
}
namespace leaf {
bool Initialize_Graph_Adjacency_WH(void* self) {
    auto* graph=static_cast<Graph_WH*>(self);foundation::clear_identity_map(&graph->Map);Clear_Holder_Pointer_Vector(&graph->Nodes);graph->Ready=0;
    void* objects=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);if(!objects)return false;
    // Signatures from call sites 1405a7e0e/eae and 1405a7e28: RCX only count; RCX/EDX item.
    auto count=[&](){return (*reinterpret_cast<std::int32_t(**const*)(void*)>(objects))[49](objects);};
    foundation::IdentityInsertResult inserted{};std::uint64_t sourceIdentity=0;
    for(std::int32_t i=0;i<count();++i){void* object=(*reinterpret_cast<void*(**const*)(void*,std::uint32_t)>(objects))[50](objects,static_cast<std::uint32_t>(i));const auto index=graph->Nodes.size();auto* node=static_cast<Graph_Node_WH*>(game_stl::Game_New(32));if(node){node->Object=object;node->Edges.First=nullptr;node->Edges.Last=nullptr;node->Edges.End=nullptr;}
        if(graph->Nodes.Last==graph->Nodes.End)Insert_Qword_SV(&graph->Nodes,graph->Nodes.Last,&node);else *graph->Nodes.Last++=node;
        struct KeyIndex {void* Object;std::uint32_t Index;std::uint32_t Padding;};static_assert(offsetof(KeyIndex,Object)==0);static_assert(offsetof(KeyIndex,Index)==8);
        KeyIndex key;key.Object=object;key.Index=static_cast<std::uint32_t>(index);Insert_Identity_Dword_QJ(self,&inserted,&key);sourceIdentity=reinterpret_cast<std::uint64_t>(object);
    }
    const auto total=graph->Nodes.size();for(std::uint32_t i=0;i<static_cast<std::uint32_t>(total);++i){auto* node=i<graph->Nodes.size()?graph->Nodes.First[i]:nullptr;if(!node)continue;auto* neighbors=static_cast<game_stl::Vector<Graph_Object_WH*>*>(Collect_Masked_Sorted_Values_WA(node->Object,0xffffffff));
        for(std::uint32_t j=0;j<static_cast<std::uint32_t>(neighbors->size());++j){auto* other=neighbors->First[j];if(other->Index>static_cast<std::int32_t>(i)){auto index=static_cast<std::uint32_t>(other->Index);auto* target=index<graph->Nodes.size()?graph->Nodes.First[index]:nullptr;
            // The original reuses the map output and key stack records: retain their high pointer halves as padding.
            Graph_Edge_WH reverse{static_cast<std::int32_t>(i),static_cast<std::uint32_t>(reinterpret_cast<std::uint64_t>(inserted.node)>>32),node->Object};Append_Edge_WH(&target->Edges,&reverse);
            Graph_Edge_WH forward{other->Index,static_cast<std::uint32_t>(sourceIdentity>>32),other};Append_Edge_WH(&node->Edges,&forward);
        }}
    }
    Reset_Parallel_Tracking_UA(self);graph->FirstCount=0;graph->LinkCount=0;const auto requested=static_cast<std::uint32_t>(total)*3U;Resize_Graph_Records_WH(&graph->First,requested,false);
    const auto linkCount=static_cast<std::uint32_t>(requested+1);if(linkCount<graph->Links.size())graph->Links.Last=graph->Links.First+linkCount;else if(linkCount>graph->Links.size()){if(linkCount>graph->Links.capacity())Grow_Zero_Qwords_SW(&graph->Links,linkCount);else{std::memset(graph->Links.Last,0,static_cast<std::size_t>(linkCount-graph->Links.size())*8);graph->Links.Last=graph->Links.First+linkCount;}}
    Resize_Graph_Records_WH(&graph->Second,requested,true);graph->Ready=1;return true;
}
REIMPL_REPLACE(0x1405a7da0,leaf::Initialize_Graph_Adjacency_WH);
}

#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
namespace {
struct Evaluation_Source_WH {std::uint8_t Prefix[0x40];void* Planner;std::uint8_t Gap[8];void* Owner;};static_assert(offsetof(Evaluation_Source_WH,Planner)==0x40);static_assert(offsetof(Evaluation_Source_WH,Owner)==0x50);
struct Evaluation_Input_WH {void* VTable;foundation::IdentityMap Map;double Value;std::uint32_t State;std::uint8_t Gap[4];Evaluation_Source_WH* Source;};static_assert(offsetof(Evaluation_Input_WH,Map)==8);static_assert(offsetof(Evaluation_Input_WH,Value)==0x48);static_assert(offsetof(Evaluation_Input_WH,State)==0x50);static_assert(offsetof(Evaluation_Input_WH,Source)==0x58);
struct Evaluation_Context_WH {foundation::IdentityMap Map;void* Planner;void* Item;void* Owner;};static_assert(sizeof(Evaluation_Context_WH)==0x58);static_assert(offsetof(Evaluation_Context_WH,Map)==0);static_assert(offsetof(Evaluation_Context_WH,Planner)==0x40);static_assert(offsetof(Evaluation_Context_WH,Item)==0x48);static_assert(offsetof(Evaluation_Context_WH,Owner)==0x50);
struct Evaluation_Bindings_WH {void* VTable;foundation::IdentityMap Map;double Value;std::uint32_t State;std::uint8_t Padding[4];Evaluation_Context_WH* Context;std::uint32_t* First;std::uint32_t* Last;std::uint64_t Zero;};
static_assert(sizeof(Evaluation_Bindings_WH)==0x78);static_assert(offsetof(Evaluation_Bindings_WH,Map)==8);static_assert(offsetof(Evaluation_Bindings_WH,Value)==0x48);static_assert(offsetof(Evaluation_Bindings_WH,State)==0x50);static_assert(offsetof(Evaluation_Bindings_WH,Context)==0x58);static_assert(offsetof(Evaluation_Bindings_WH,First)==0x60);static_assert(offsetof(Evaluation_Bindings_WH,Last)==0x68);static_assert(offsetof(Evaluation_Bindings_WH,Zero)==0x70);
struct Evaluation_Kind_WH {std::uint8_t Prefix[0x4c];std::int32_t Kind;};static_assert(offsetof(Evaluation_Kind_WH,Kind)==0x4c);
struct Evaluation_Owner_WH {std::uint8_t Prefix[0x98];Evaluation_Kind_WH* Target;};static_assert(offsetof(Evaluation_Owner_WH,Target)==0x98);
}
namespace leaf {
bool Count_Eligible_Evaluations_WH(void* self,void* request,double* output,std::uint32_t key) {
    auto* input=static_cast<Evaluation_Input_WH*>(request);double limit=1.0;Lookup_Lua_Number_Bits_NL(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df4>(),reinterpret_cast<std::uint64_t*>(&limit));const auto threshold=_mm_cvttsd_si32(_mm_set_sd(limit+0.5));void* planner=input->Source->Planner;
    // Signature from call site 14066850e: RCX planner only; RAX vector.
    auto* items=(*reinterpret_cast<game_stl::Vector<void*>*(**const*)(void*)>(planner))[8](planner);
    auto* keys=(&engine::ai::Perception_Selector(0x140b3a010));if(keys->size())keys->Last=keys->First;Append_Ratio_WH(keys,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Ratio_WH(keys,&key);
    auto* kinds=(&engine::ai::Perception_Selector(0x140b3a030));if(kinds->size())kinds->Last=kinds->First;Append_Ratio_WH(kinds,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Ratio_WH(kinds,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>());
    *output=0;std::uint32_t count=0;
    for(std::uint32_t i=0;i<items->size();++i){Evaluation_Context_WH context;
        reinterpret_cast<std::uint8_t&>(context.Map.opaque_00)=0;context.Map.maximum_load=0;context.Map.sentinel=nullptr;context.Map.count=0;
        auto* head=static_cast<foundation::IdentityNode*>(game_stl::Game_New(32));head->next=head;head->previous=head;context.Map.sentinel=head;context.Map.buckets=nullptr;context.Map.buckets_end=nullptr;context.Map.buckets_capacity=nullptr;context.Map.mask=7;context.Map.bucket_count=8;context.Map.maximum_load=1;
        context.Map.buckets=static_cast<foundation::IdentityBucket*>(game_stl::Game_New(128));context.Map.buckets_end=context.Map.buckets+8;context.Map.buckets_capacity=context.Map.buckets_end;for(unsigned n=0;n<8;++n){context.Map.buckets[n].first=head;context.Map.buckets[n].last=head;}
        context.Planner=planner;context.Item=items->First[i];context.Owner=nullptr;
        // Signature from call site 140668750: RCX item only; full RAX value.
        void* value=(*reinterpret_cast<void*(**const*)(void*)>(context.Item))[5](context.Item);Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),value);context.Owner=input->Source->Owner;
        Evaluation_Bindings_WH first;Construct_Perception_Bindings_QF(&first);first.Context=&context;first.First=kinds->First;first.Last=kinds->Last;first.Zero=0;double kind;
        if(!static_cast<std::uint8_t>(Evaluate_Next_Token_OK(planner,&first,&kind))){Destroy_Perception_Bindings_VT(&first);foundation::Destroy_Trivial_Hash_Map32(&context);return false;}
        if(static_cast<Evaluation_Owner_WH*>(self)->Target->Kind==_mm_cvttsd_si32(_mm_set_sd(kind))){Evaluation_Bindings_WH second;Construct_Perception_Bindings_QF(&second);second.Context=&context;second.First=keys->First;second.Last=keys->Last;second.Zero=0;
            std::memcpy(&second.Map.opaque_00,&input->Map.opaque_00,8);Assign_Binding_List_PH(&second.Map.sentinel,input->Map.sentinel->next,input->Map.sentinel);const auto buckets=Bucket_Count_For_Size_JL(&second.Map,second.Map.count);Rehash_Integer_Table_KU(&second.Map,buckets);second.Value=input->Value;second.State=input->State;
            double result=0;const auto good=static_cast<std::uint8_t>(Evaluate_Next_Token_OK(planner,&second,&result));if(good&&result>0)++count;Destroy_Perception_Bindings_VT(&second);if(!good){Destroy_Perception_Bindings_VT(&first);foundation::Destroy_Trivial_Hash_Map32(&context);return false;}
        }
        Destroy_Perception_Bindings_VT(&first);foundation::Destroy_Trivial_Hash_Map32(&context);
    }
    const double result=static_cast<double>(static_cast<std::int32_t>(count-static_cast<std::uint32_t>(threshold)+1));*output=result>=0?result:0;return true;
}
REIMPL_REPLACE(0x140668490,leaf::Count_Eligible_Evaluations_WH);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Cost_Type_WH {std::uint8_t Prefix[0x24];std::uint8_t Special;std::uint8_t Gap[6];std::uint8_t Override;std::uint8_t Gap2[0x61c];float Speed;std::uint8_t Gap3[0x2ec];Cost_Type_WH** Types;std::int32_t Count;std::uint8_t Gap4[0x5c8];std::uint32_t CountA,CountB;};
static_assert(offsetof(Cost_Type_WH,Special)==0x24);static_assert(offsetof(Cost_Type_WH,Override)==0x2b);static_assert(offsetof(Cost_Type_WH,Speed)==0x648);static_assert(offsetof(Cost_Type_WH,Types)==0x938);static_assert(offsetof(Cost_Type_WH,Count)==0x940);static_assert(offsetof(Cost_Type_WH,CountA)==0xf0c);static_assert(offsetof(Cost_Type_WH,CountB)==0xf10);
struct Cost_Object_WH {std::uint8_t Prefix[0x78];float Position[3];std::uint8_t Gap[0x4c];void* Production;};static_assert(offsetof(Cost_Object_WH,Position)==0x78);static_assert(offsetof(Cost_Object_WH,Production)==0xd0);
struct Cost_Root_WH {std::uint8_t Prefix[0x58];void* Interface;};static_assert(offsetof(Cost_Root_WH,Interface)==0x58);
struct Cost_Middle_WH {std::uint8_t Prefix[0x88];Cost_Root_WH* Root;};static_assert(offsetof(Cost_Middle_WH,Root)==0x88);
struct Cost_Top_WH {std::uint8_t Prefix[0xf0];Cost_Middle_WH* Middle;};static_assert(offsetof(Cost_Top_WH,Middle)==0xf0);
struct Cost_Plan_WH {std::uint8_t Prefix[0xa0];Cost_Top_WH* Top;std::uint8_t Gap[0x32];std::uint8_t Flag;};static_assert(offsetof(Cost_Plan_WH,Top)==0xa0);static_assert(offsetof(Cost_Plan_WH,Flag)==0xda);
struct Cost_Config_WH {std::uint8_t Prefix[0x3b0];float Scale;};static_assert(offsetof(Cost_Config_WH,Scale)==0x3b0);
struct Cost_Player_WH {std::uint8_t Prefix[0x68];Cost_Config_WH* Config;std::uint8_t Gap[0x2f0];void* Manager;};static_assert(offsetof(Cost_Player_WH,Config)==0x68);static_assert(offsetof(Cost_Player_WH,Manager)==0x360);
struct Cost_Manager_WH {std::uint8_t Prefix[0x38];void* Evaluator;};static_assert(offsetof(Cost_Manager_WH,Evaluator)==0x38);
struct Cost_Selection_WH {std::uint8_t Prefix[0x20];Cost_Type_WH* Type;void* Selected;Cost_Object_WH* Source;Cost_Plan_WH* Plan;float Cost;std::uint8_t Gap[0x10];std::int32_t ProductionIndex;};static_assert(offsetof(Cost_Selection_WH,Type)==0x20);static_assert(offsetof(Cost_Selection_WH,Selected)==0x28);static_assert(offsetof(Cost_Selection_WH,Source)==0x30);static_assert(offsetof(Cost_Selection_WH,Plan)==0x38);static_assert(offsetof(Cost_Selection_WH,Cost)==0x40);static_assert(offsetof(Cost_Selection_WH,ProductionIndex)==0x54);
// Signature from 140695d4d/da2/e7c and 140696006: RCX object, EDX=3; RAX interface.
void* Cost_Interface_WH(void* object){return (*reinterpret_cast<void*(**const*)(void*,std::uint32_t)>(object))[2](object,3);}
// Signature from 140695d62/dc6: RCX evaluator only; RAX vector.
void* Cost_Item_WH(void* evaluator,std::int32_t index){auto* v=(*reinterpret_cast<game_stl::Vector<void*>*(**const*)(void*)>(evaluator))[8](evaluator);return v->First[index];}
bool Cost_Type_Bit_WH(void* type){return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5d,-1);}
}
namespace leaf {
void Consider_Production_Candidate_WH(void* self,void* candidate,std::uintptr_t,std::uintptr_t pass_r9) {
    auto* selection=static_cast<Cost_Selection_WH*>(self);if(static_cast<double>(selection->Cost)<0.0)return;
    auto* root=selection->Plan->Top->Middle->Root;void* relation=root->Interface;void* active=nullptr;
    if(relation){
        // Signature from call site 140695cee: RCX relation; untouched entry RDX candidate, computed R8 root, untouched R9; RAX pointer.
        active=(*reinterpret_cast<void*(**const*)(void*,void*,void*,std::uintptr_t)>(relation))[6](relation,candidate,root,pass_r9);
    }
    const auto reject=[&](){if(selection->Selected==candidate){selection->Selected=nullptr;const std::uint32_t bits=0x5d5e0b6b;std::memcpy(&selection->Cost,&bits,4);}};
    if(selection->Source||active){auto* player=static_cast<Cost_Player_WH*>(Get_Force_Plan_Player_SB(selection->Plan));auto* manager=static_cast<Cost_Manager_WH*>(Find_Current_Global_Child_ST(player->Manager,0));void* evaluator=manager->Evaluator;std::uint32_t mode=0;
        if(selection->Source){void* source=Cost_Interface_WH(selection->Source);auto index=gameobject::Planetary_Index(source);relation=Cost_Item_WH(evaluator,index);}else mode=2;
        if(selection->Plan&&selection->Plan->Flag)mode=3;if(selection->Type->Override)mode=5;
        void* target=Cost_Interface_WH(candidate);
        // Signature from call site 140695dae: RCX relation only, RDX vtable scratch; RAX interface.
        void* compare=(*reinterpret_cast<void*(**const*)(void*)>(relation))[7](relation);
        auto index=gameobject::Planetary_Index(target);void* item=Cost_Item_WH(evaluator,index);
        // Signature from call site 140695ddc: RCX compare, RDX item, R8D mode, R9D zero, AL predicate.
        if(!(*reinterpret_cast<bool(**const*)(void*,void*,std::uint32_t,std::uint32_t)>(compare))[5](compare,item,mode,0)){reject();return;}
    }
    void* player=Get_Force_Plan_Player_SB(selection->Plan);if(!Can_Produce_Type_WC(player,selection->Type,candidate,0,1,nullptr,nullptr)){reject();return;}
    relation=selection->Plan->Top->Middle->Root->Interface;active=nullptr;if(relation){
        // Signature from call site 140695e4c: RCX only, RAX pointer.
        active=(*reinterpret_cast<void*(**const*)(void*)>(relation))[6](relation);
    }
    if(!selection->Source){if(!active&&Cost_Type_Bit_WH(selection->Type)){void* behavior=Cost_Interface_WH(candidate);if(behavior&&Count_Entries_Without_Flag2_Entry(behavior,candidate)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()){reject();return;}}}
    if(selection->Source&&!selection->Type->Special&&!Cost_Type_Bit_WH(selection->Type)){reject();return;}
    void* production=Pointer_Pair_At_38(static_cast<Cost_Object_WH*>(candidate)->Production,selection->ProductionIndex);float cost=Sum_Production_Timing_TC(production,0,nullptr);const float budget=reimpl::original<float(*)(void*)>(0x1406490d0)(selection->Plan);if(cost>budget){reject();return;}
    cost+=Slot2_Child_Or_Scaled_890(selection->Type,candidate);
    if(selection->Source){float speed;if(Cost_Type_Bit_WH(selection->Type)){Cost_Type_WH* type=nullptr;if(selection->Type->Count>0)type=selection->Type->Types[1];speed=type->Speed;}else speed=selection->Type->Speed;
        if(speed>0){auto* owner=static_cast<Cost_Player_WH*>(Get_Force_Plan_Player_SB(selection->Plan));speed*=owner->Config->Scale;speed*=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());auto* object=static_cast<Cost_Object_WH*>(candidate);const float dy=selection->Source->Position[1]-object->Position[1],dz=selection->Source->Position[2]-object->Position[2],dx=selection->Source->Position[0]-object->Position[0];const float distance=std::sqrt((dx*dx+dy*dy)+dz*dz);cost+=distance/speed;}
    }
    void* behavior=Cost_Interface_WH(candidate);auto* type=selection->Type;std::uint32_t difference;
    if(type->CountA)difference=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8aa0)(behavior,candidate)-type->CountA;else difference=reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8b30)(behavior,candidate)-type->CountB;
    cost*=static_cast<float>(static_cast<std::uint64_t>(difference))**engine::config::Game_Constants_Field<float,0x148c>()+1.0f;
    const float base=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr)));const float value=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(selection->Type,candidate)));if(base>0&&value>0)cost*=value/base;
    if(selection->Cost>cost||selection->Selected==candidate){selection->Cost=cost;selection->Selected=candidate;}
}
REIMPL_REPLACE(0x140695c90,leaf::Consider_Production_Candidate_WH);
}

namespace engine::ai {
bool Galactic_Player_Callback_667100(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Default_Evaluations_WH(p,in,const_cast<double*>(out)))!=0;}
}
