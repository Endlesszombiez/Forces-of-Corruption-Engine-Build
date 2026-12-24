#include <vector>
#include "game/ai/perception_scratch.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/production/construction_record.hpp"
#include <cstring>
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/gameobject/batch_operation.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/lua/cleanup.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/console/commands.hpp"
#include "game/console/storage.hpp"
#include "game/ui/frame_control.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/terrain_renderer.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_decal_tasks.hpp"
#include "game/render/terrain_visibility.hpp"
#include "game/render/task_context.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/terrain_submission.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/render_features.hpp"
#include "game/render/terrain_tasks.hpp"
#include "game/render/terrain_visibility.hpp"
#include "game/render/render_state.hpp"
#include "game/render/render_references.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "leaf_api_uo.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include <cstddef>
namespace {
// Original class name unknown; microchunks 0 and 1 are dwords at +78/+7c.
struct Reference_Values_UO { std::uint8_t Padding[0x78]; std::uint32_t First; std::uint32_t Second; };
static_assert(offsetof(Reference_Values_UO,First)==0x78);
static_assert(offsetof(Reference_Values_UO,Second)==0x7c);
struct Type_Evaluator_UO { std::uint8_t Padding[0x88]; void* Object; };
static_assert(offsetof(Type_Evaluator_UO,Object)==0x88);
struct Story_Values_UO { std::uint8_t Padding[0x360]; std::uint32_t Value; std::uint32_t Other; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Story_Values_UO,Value)==0x360);
static_assert(offsetof(Story_Values_UO,Other)==0x364);
static_assert(offsetof(Story_Values_UO,Names)==0x368);
struct Story_List_UO { std::uint8_t Padding[0x378]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Story_List_UO,Names)==0x378);
struct Type_Link_UO { void* Type; Type_Link_UO* Base; };
static_assert(offsetof(Type_Link_UO,Base)==8);
struct Ability_Event_UO { void** Vtable; std::uint8_t Padding[0x10]; std::uintptr_t Arg9; std::uintptr_t Stack_Arg; std::uintptr_t Arg8; };
static_assert(offsetof(Ability_Event_UO,Arg9)==0x18);
static_assert(offsetof(Ability_Event_UO,Stack_Arg)==0x20);
static_assert(offsetof(Ability_Event_UO,Arg8)==0x28);
struct Event_List_Owner_UO { std::uint8_t Padding[0x1a98]; void** First; void** Last; };
static_assert(offsetof(Event_List_Owner_UO,First)==0x1a98);
static_assert(offsetof(Event_List_Owner_UO,Last)==0x1aa0);
struct Event_Dispatcher_UO { std::uint8_t Padding[0x10]; void* Object; Event_List_Owner_UO* Owner; std::uint8_t Disabled; };
static_assert(offsetof(Event_Dispatcher_UO,Object)==0x10);
static_assert(offsetof(Event_Dispatcher_UO,Owner)==0x18);
static_assert(offsetof(Event_Dispatcher_UO,Disabled)==0x20);
void Append_String_UO(game_stl::Vector<game_stl::String>* names,game_stl::String* value) {
    if(names->Last==names->End) leaf::Insert_String_Copy_Reallocate_TD(names,names->Last,value);
    else {
        leaf::Copy_String_Construct(names->Last,value);
        ++names->Last;
    }
}
std::uint32_t Load_Strings_UO(void* self,ChunkReaderClass* reader,game_stl::Vector<game_stl::String>* names,Story_Values_UO* fields) {
    std::uint8_t good=1;
    leaf::Resize_Strings_UA(names,0);
    game_stl::String text{};
    game_stl::Construct_Empty(&text);
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0x19) good &= static_cast<std::uint8_t>(leaf::Load_Story_Fields_TN(self,reader));
        else if(id==0x1a) {
            while(reader->Open_Micro_Chunk()) {
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if(micro==0x25) {
                    good &= static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr));
                    Append_String_UO(names,&text);
                } else if(fields && micro==0x27) reader->Read(&fields->Other,4,nullptr);
                else if(fields && micro==0x29) reader->Read(&fields->Value,4,nullptr);
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
    return good;
}
}
namespace leaf {
// RIP targets verified against the image: Unit_Ability_Finished / Target_In_Range.
void Register_Ability_Finished_UO() { Set_Deferred_Callback_UB(0x13,const_cast<char*>("Unit_Ability_Finished")); }
REIMPL_REPLACE(0x14001b280,leaf::Register_Ability_Finished_UO);
void Register_Target_In_Range_UO() { Set_Deferred_Callback_UB(0xc,const_cast<char*>("Target_In_Range")); }
REIMPL_REPLACE(0x14001cd30,leaf::Register_Target_In_Range_UO);
bool Evaluate_Allied_Nearest_Object_UO(void* self,void* context,double* output) { return Evaluate_Nearest_Object_UH(self,context,output,1); }
REIMPL_REPLACE(0x140731380,leaf::Evaluate_Allied_Nearest_Object_UO);
bool Load_Reference_Values_UO(void* self,void* input,std::uint8_t* overall) {
    if(Read_Reference_State_TX(self,input,overall)) return true;
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto* values=static_cast<Reference_Values_UO*>(self);
    if(reader->Cur_Chunk_Id()!=0x10000) return false;
    std::uint8_t good=1;
    while(reader->Open_Micro_Chunk()) {
        const auto id=reader->Cur_Micro_Chunk_Id();
        if(id==0) reader->Read(&values->First,4,nullptr);
        else if(id==1) reader->Read(&values->Second,4,nullptr);
        else good=0;
        reader->Close_Micro_Chunk();
    }
    *overall &= good;
    return true;
}
REIMPL_REPLACE(0x140687400,leaf::Load_Reference_Values_UO);
bool Evaluate_Object_Type_Index_UO(void* self,void*,double* output) {
    auto* evaluator=static_cast<Type_Evaluator_UO*>(self);
    if(!evaluator->Object) return false;
    game_stl::String key;
    std::int32_t index=-1;
    void* manager=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    using Query=void (*)(void*,void*,std::int32_t*);
    const auto query=(*reinterpret_cast<Query* const*>(manager))[4];
    void* name=Construct_Game_Object_Type_Key_TZ(evaluator->Object,&key);
    // signature from call site 0x14064ff9d: rcx global receiver, rdx key, r8 out index.
    query(*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)),name,&index);
    if(key.Capacity>=16) game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    *output=static_cast<double>(index);
    return true;
}
REIMPL_REPLACE(0x14064ff50,leaf::Evaluate_Object_Type_Index_UO);
std::uint32_t Load_Story_String_Values_UO(void* self,void* reader) {
    auto* fields=static_cast<Story_Values_UO*>(self);
    return Load_Strings_UO(self,static_cast<ChunkReaderClass*>(reader),&fields->Names,fields);
}
REIMPL_REPLACE(0x14045b3b0,leaf::Load_Story_String_Values_UO);
std::uint32_t Load_Story_String_List_UO(void* self,void* reader) {
    return Load_Strings_UO(self,static_cast<ChunkReaderClass*>(reader),&static_cast<Story_List_UO*>(self)->Names,nullptr);
}
REIMPL_REPLACE(0x14045bc20,leaf::Load_Story_String_List_UO);
void Dispatch_Ability_Finished_UO(void* self,std::uintptr_t unused,std::int32_t kind,void* input) {
    auto* dispatcher=static_cast<Event_Dispatcher_UO*>(self);
    if(dispatcher->Disabled==1) return;
    auto* event=static_cast<Ability_Event_UO*>(input);
    bool matches=false;
    if(event) {
        // signature from call site 0x14037d6fd: rcx event, rdx untouched entry argument,
        // r8d kind and r9 event remain defined. rax is a linked type descriptor.
        using Get_Type=const void* (*)(void*);
        (void)unused;const void* type=reinterpret_cast<Get_Type>(event->Vtable[0])(event);
        while(type) { if(type==engine::production::Ownership_Change_Type()) { matches=true;break; } std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type); }
    }
    if(kind!=14 || !matches) return;
    auto* owner=dispatcher->Owner;
    for(auto** it=owner->First;it!=owner->Last;++it) {
        void* rule=*it;
        if(rule && static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,rule,nullptr)) && static_cast<std::uint32_t>(Query_Event_State_UB(self,rule))==1) {
            // signature from call site 0x14037d7a5: rcx rule, rdx object, r8/r9
            // event payloads, and a qword fifth argument at [rsp+20]. Slot 21.
            using Notify=void (*)(void*,void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
            (*reinterpret_cast<Notify* const*>(rule))[21](rule,dispatcher->Object,event->Arg8,event->Arg9,event->Stack_Arg);
        }
    }
}
REIMPL_REPLACE(0x14037d6d0,leaf::Dispatch_Ability_Finished_UO);
}

#include <intrin.h>
#include <cstring>
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
// SFX2D sample records have stride 0x40, starting at manager +0x28.
struct Sound_Slot_UO {
    void* Sample; std::uint8_t Active; std::uint8_t Pad09[7];
    std::int32_t Priority; std::uint32_t Age; std::uint8_t Pad18[0x28];
};
static_assert(sizeof(Sound_Slot_UO)==0x40);
static_assert(offsetof(Sound_Slot_UO,Sample)==0);
static_assert(offsetof(Sound_Slot_UO,Active)==8);
static_assert(offsetof(Sound_Slot_UO,Priority)==0x10);
static_assert(offsetof(Sound_Slot_UO,Age)==0x14);
struct Sound_Manager_UO { std::uint8_t Pad[0x28]; Sound_Slot_UO Slots[16]; };
static_assert(offsetof(Sound_Manager_UO,Slots)==0x28);
struct Grid_Cell_UO { std::uint8_t Pad[0x18]; std::uint16_t X; std::uint16_t Y; };
static_assert(sizeof(Grid_Cell_UO)==0x1c);
static_assert(offsetof(Grid_Cell_UO,X)==0x18);
static_assert(offsetof(Grid_Cell_UO,Y)==0x1a);
struct Grid_UO { std::int32_t Width; std::int32_t Height; float Cell_Width; float Cell_Height; float Offset_X; float Offset_Y; Grid_Cell_UO* Cells; };
static_assert(offsetof(Grid_UO,Width)==0);
static_assert(offsetof(Grid_UO,Cell_Width)==8);
static_assert(offsetof(Grid_UO,Cell_Height)==0xc);
static_assert(offsetof(Grid_UO,Offset_X)==0x10);
static_assert(offsetof(Grid_UO,Offset_Y)==0x14);
static_assert(offsetof(Grid_UO,Cells)==0x18);
struct Thread_Block_UO { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Thread_Block_UO,Epoch)==0xd4);
void Guard_UO(std::uintptr_t guard,std::uintptr_t destructor) {
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** blocks=reinterpret_cast<Thread_Block_UO**>(__readgsqword(0x58));
    if(*reimpl::at<std::int32_t>(guard)<=blocks[index]->Epoch) return;
    reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
    if(*reimpl::at<std::int32_t>(guard)==-1) {
        reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));
        reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
    }
}
struct Faction_Object_UO { std::uint8_t Pad[0x68]; game_stl::String* Faction; };
static_assert(offsetof(Faction_Object_UO,Faction)==0x68);
struct Faction_Evaluator_UO { std::uint8_t Pad[0x98]; Faction_Object_UO* Object; };
static_assert(offsetof(Faction_Evaluator_UO,Object)==0x98);
// RTTI ConsoleCommand / PlayersCommand / SwitchSidesCommand. Constructors at 01da90.
struct Console_Command_UO { void* Vtable; game_stl::String Name; };
static_assert(offsetof(Console_Command_UO,Name)==8);
struct Players_Command_UO { Console_Command_UO Base; std::uint32_t State; std::uint8_t Pad[4]; std::uint64_t Fields[4]; };
static_assert(offsetof(Players_Command_UO,State)==0x28);
static_assert(offsetof(Players_Command_UO,Fields)==0x30);
static_assert(sizeof(Players_Command_UO)==0x50);
}
namespace leaf {
void* Select_Sound_Slot_UO(void* self,std::int32_t priority,std::int32_t* index) {
    auto* manager=static_cast<Sound_Manager_UO*>(self);
    *index=-1;
    std::int32_t best=-1;
    for(std::int32_t i=0;i<16;++i) {
        auto& slot=manager->Slots[i];
        if(!slot.Active) { *index=i; return slot.Sample; }
        if(best==-1 || manager->Slots[best].Priority<slot.Priority ||
           (manager->Slots[best].Priority==slot.Priority && slot.Age<manager->Slots[best].Age)) best=i;
    }
    if(best!=-1 && priority<=manager->Slots[best].Priority) {
        Log_To_File_TZ(*reimpl::at<const char*>(0x140a15580),reimpl::at<const char>(0x140854c20),best,manager->Slots[best].Priority,priority);
        audio::Clear_Sample_Slot(self,best);
        *index=best;
        return manager->Slots[best].Sample;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402291f0,leaf::Select_Sound_Slot_UO);
void* Find_Nearby_Faction_Cell_UO(void* self,const float* position,void* object) {
    auto* grid=static_cast<Grid_UO*>(self);
    std::uint32_t result=0;
    const auto y=static_cast<std::int32_t>((position[1]+grid->Offset_Y)/grid->Cell_Height);
    const auto x=static_cast<std::int32_t>((grid->Offset_X+position[0])/grid->Cell_Width);
    auto* center=grid->Cells+(y*grid->Width+x);
    if(Match_Faction_Mask_UB(center,&result,object)) return center;
    for(std::int32_t radius=0;radius<10;++radius) {
        for(std::int32_t column=center->X-radius;column<center->X+radius;++column) {
            auto* cell=grid->Cells+((center->Y-radius)*grid->Width+column);
            if(Match_Faction_Mask_UB(cell,&result,object)) return cell;
            cell=grid->Cells+((center->Y+radius)*grid->Width+column);
            if(Match_Faction_Mask_UB(cell,&result,object)) return cell;
        }
        for(std::int32_t row=center->Y-radius+1;row<center->Y-1+radius;++row) {
            auto* cell=grid->Cells+(row*grid->Width+center->X-radius);
            if(Match_Faction_Mask_UB(cell,&result,object)) return cell;
            cell=grid->Cells+(row*grid->Width+radius+center->X);
            if(Match_Faction_Mask_UB(cell,&result,object)) return cell;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140511520,leaf::Find_Nearby_Faction_Cell_UO);
bool Evaluate_Faction_Name_UO(void* self,void* context,double* output) {
    
    auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3ac70));
    if(names->Last!=names->First) {
        auto* first=names->First;
        auto* last=names->Last;
        for(auto* text=first;text!=last;++text) game_stl::Tidy(text);
        names->Last=first;
    }
    if(!Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43dec>(),names)) return false;
    auto* name=static_cast<Faction_Evaluator_UO*>(self)->Object->Faction;
    *output=0.0;
    auto* first=names->First;
    const auto count=names->Last-first;
    if(count) {
        const auto capacity=name->Capacity;
        const auto size=name->Size;
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
            const char* other=first[i].c_str();
            const char* data=capacity>=16?name->Pointer:name->Buffer;
            if(size==first[i].Size && std::memcmp(data,other,size)==0) { *output=1.0; break; }
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406e0700,leaf::Evaluate_Faction_Name_UO);
void Register_Player_Commands_UO() {
 engine::console::Register_Startup_Commands(engine::console::Get(),{Refresh_Players_Command_XG,Switch_Sides_Command_XN});
}
REIMPL_REPLACE(0x14001da90,leaf::Register_Player_Commands_UO);
}

#include <windows.h>
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Dual_Name_UO { std::uint8_t Prefix[0x10]; game_stl::String Name; game_stl::WString Wide_Name; std::uint8_t Unknown50[0x10]; float Color[4]; };
static_assert(sizeof(Dual_Name_UO)==0x70);
static_assert(offsetof(Dual_Name_UO,Name)==0x10);
static_assert(offsetof(Dual_Name_UO,Wide_Name)==0x30);
static_assert(offsetof(Dual_Name_UO,Color)==0x60);
struct Dual_Array_UO { void* Vtable; Dual_Name_UO* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Dual_Array_UO,Data)==8);
static_assert(offsetof(Dual_Array_UO,Count)==0x10);
static_assert(offsetof(Dual_Array_UO,Flags)==0x14);
Dual_Name_UO* Allocate_Dual_Names_UO(std::int32_t count) {
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    const auto bytes=n>(UINT64_MAX-8)/0x70?UINT64_MAX:n*0x70+8;
    auto* block=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,bytes));
    if(!block) return nullptr;
    *block=n;
    auto* array=reinterpret_cast<Dual_Name_UO*>(block+1);
    for(std::uint64_t i=0;i<n;++i) {
        // The original zeros only the first qword of each SSO buffer.
        array[i].Name.Pointer=nullptr; array[i].Name.Size=0; array[i].Name.Capacity=15;
        array[i].Wide_Name.Pointer=nullptr; array[i].Wide_Name.Size=0; array[i].Wide_Name.Capacity=7;
        Float4_Set_One(array[i].Color);
    }
    return array;
}
struct Attachment_Config_UO { std::uint8_t Pad[0x50]; std::uint8_t Enabled; std::uint8_t Pad51[0x1eb]; float Minimum_Distance; };
static_assert(offsetof(Attachment_Config_UO,Enabled)==0x50);
static_assert(offsetof(Attachment_Config_UO,Minimum_Distance)==0x23c);
struct Attachment_Object_UO { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x1c]; float Position[3]; };
static_assert(offsetof(Attachment_Object_UO,Player)==0x58);
static_assert(offsetof(Attachment_Object_UO,Position)==0x78);
struct Attachment_UO { std::uint8_t Pad[0x10]; Attachment_Object_UO* Owner; std::uint8_t Pad18[8]; Attachment_Config_UO* Config; std::uint8_t Pad28[0x10]; std::int32_t First_Bone; std::int32_t Second_Bone; std::uint8_t Pad40[0x80]; void* Target; std::uint32_t Target_Value; std::uint32_t Frame; };
static_assert(offsetof(Attachment_UO,Owner)==0x10);
static_assert(offsetof(Attachment_UO,Config)==0x20);
static_assert(offsetof(Attachment_UO,First_Bone)==0x38);
static_assert(offsetof(Attachment_UO,Second_Bone)==0x3c);
static_assert(offsetof(Attachment_UO,Target)==0xc0);
static_assert(offsetof(Attachment_UO,Target_Value)==0xc8);
static_assert(offsetof(Attachment_UO,Frame)==0xcc);
struct Frame_State_UO { std::uint8_t Pad[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Frame_State_UO,Frame)==0x10);
struct Matrix_UO { float Values[3][4]; };
static_assert(sizeof(Matrix_UO)==0x30);
struct Cull_Link_UO { std::uint8_t Pad[8]; Cull_Link_UO* Next; std::uint8_t Pad10[8]; void* Object_Interface; };
static_assert(offsetof(Cull_Link_UO,Next)==8);
static_assert(offsetof(Cull_Link_UO,Object_Interface)==0x18);
struct Cull_Item_UO { std::uint8_t Pad[0x10]; std::uint8_t Interface[0x10]; std::uint8_t Cull_Data[0x12]; std::uint8_t Flags; };
static_assert(offsetof(Cull_Item_UO,Interface)==0x10);
static_assert(offsetof(Cull_Item_UO,Cull_Data)==0x20);
static_assert(offsetof(Cull_Item_UO,Flags)==0x32);
struct Cull_Owner_UO { std::uint8_t Pad[0x228]; Cull_Link_UO Sentinel; std::uint8_t Pad248[0x28]; void* First; void* Second; };
static_assert(offsetof(Cull_Owner_UO,Sentinel)==0x228);
static_assert(offsetof(Cull_Owner_UO,First)==0x270);
static_assert(offsetof(Cull_Owner_UO,Second)==0x278);
Cull_Item_UO* Cull_Item_From_Link_UO(Cull_Link_UO* link) {
    return link->Object_Interface?reinterpret_cast<Cull_Item_UO*>(static_cast<std::uint8_t*>(link->Object_Interface)-offsetof(Cull_Item_UO,Interface)):nullptr;
}
}
namespace leaf {
void Resize_Dual_Names_UO(void* self,std::int32_t count,std::uint8_t fill,std::uint8_t preserve) {
    auto* array=static_cast<Dual_Array_UO*>(self);
    if(count==0) reimpl::original<void (*)(void*)>(0x1402e7500)(self);
    else {
        const bool had_storage=array->Data!=nullptr;
        Dual_Name_UO* next;
        if(static_cast<std::int32_t>(array->Flags)<0) {
            using Heap=HANDLE (WINAPI*)();
            auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*0x70;
            if(had_storage) {
                using Realloc=LPVOID (WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);
                next=static_cast<Dual_Name_UO*>((*reimpl::at<Realloc>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,array->Data,bytes));
            } else {
                using Alloc=LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T);
                next=static_cast<Dual_Name_UO*>((*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
            }
        } else {
            next=Allocate_Dual_Names_UO(count);
            if(had_storage) {
                if(preserve) {
                    auto old_capacity=static_cast<std::int32_t>(array->Flags<<1)>>1;
                    const auto copy=count<old_capacity?count:old_capacity;
                    for(std::int32_t i=0;i<copy;++i) Assign_Dual_String_Record_UC(next+i,array->Data+i);
                }
                if(array->Data) Delete_Named_Elements_QJ(array->Data,3);
            }
        }
        array->Data=next;
        array->Flags=(array->Flags&0x80000000)|(static_cast<std::uint32_t>(count)&0x7fffffff);
        array->Count=had_storage?(array->Count<count?array->Count:count):0;
    }
    if(fill) array->Count=static_cast<std::int32_t>(array->Flags<<1)>>1;
}
REIMPL_REPLACE(0x140304300,leaf::Resize_Dual_Names_UO);
bool Attach_Target_In_Range_UO(void* self,void* target,std::uint32_t value) {
    auto* attachment=static_cast<Attachment_UO*>(self);
    auto* object=static_cast<Attachment_Object_UO*>(target);
    if(!attachment->Config || attachment->Target || !attachment->Config->Enabled || !object) return false;
    if(!Relate_Related_Owner_Pair_Entry(object,static_cast<std::uint32_t>(attachment->Owner->Player),0)) return false;
    if(leaf::Object_Category_Mask_Check_X(attachment->Config,object)==1) return false;
    if(!Within_Attachment_Angles_UC(self,object->Position)) return false;
    if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),attachment->Owner->Player,object,1)==1) return false;
    void* model=Resolve_Model_Hierarchy_TC(self);
    if(!model) return false;
    Matrix_UO first,second;
    if(!alHModel_Copy_Matrix_NF(model,attachment->First_Bone,&first)) return false;
    float x=first.Values[0][3],y=first.Values[1][3];
    if(attachment->Second_Bone>=0) {
        if(!alHModel_Copy_Matrix_NF(model,attachment->Second_Bone,&second)) return false;
        x=(second.Values[0][3]+x)*0.5f; y=(second.Values[1][3]+y)*0.5f;
    }
    x=x-object->Position[0]; y=y-object->Position[1];
    const float distance=foundation::Square_Root(x*x+y*y);
    const float modified=Modified_Object_Value_RH(self);
    const float radius=GameObject_Get_Bounds_Radius_OV(object);
    // Both COMISS/JA branches allow unordered comparisons through.
    if(distance>modified+radius || attachment->Config->Minimum_Distance>distance) return false;
    if(attachment->Target && attachment->Target!=object) reimpl::original<void (*)(void*,void**)>(0x1403846c0)(self,&attachment->Target);
    if(attachment->Target!=object) Set_Slot_Notify_On_Change_Entry(self,object,&attachment->Target);
    attachment->Target_Value=value;
    auto* mode=*engine::modes::Manager_Field<Frame_State_UO*,0x38>();
    attachment->Frame=mode?mode->Frame:0;
    return true;
}
REIMPL_REPLACE(0x1403822e0,leaf::Attach_Target_In_Range_UO);
void Enable_Cull_Trees_UO(void* self,std::uint8_t enabled) {return engine::graphics::Enable_Simple_Scene_Culling(self,enabled);}
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
namespace {
struct Pair_UO { float X,Y; };
struct Oriented_Rect_UO { Pair_UO Origin,First_Axis,Second_Axis,Third_Axis; };
static_assert(sizeof(Oriented_Rect_UO)==0x20);
struct Obstacle_UO { std::uint32_t Mask; Pair_UO Origin; std::uint8_t Pad0c[0xc]; Pair_UO Axis; Pair_UO Perpendicular; std::uint8_t Pad28[0x30]; std::uint32_t Id; };
static_assert(offsetof(Obstacle_UO,Mask)==0);
static_assert(offsetof(Obstacle_UO,Origin)==4);
static_assert(offsetof(Obstacle_UO,Axis)==0x18);
static_assert(offsetof(Obstacle_UO,Perpendicular)==0x20);
static_assert(offsetof(Obstacle_UO,Id)==0x58);
struct Spatial_Node_UO { float X,Y,Width,Height; Spatial_Node_UO* First; Spatial_Node_UO* Second; Obstacle_UO* Obstacle; };
static_assert(offsetof(Spatial_Node_UO,First)==0x10);
static_assert(offsetof(Spatial_Node_UO,Second)==0x18);
static_assert(offsetof(Spatial_Node_UO,Obstacle)==0x20);
static_assert(offsetof(Spatial_Node_UO,X)==0);
static_assert(offsetof(Spatial_Node_UO,Y)==4);
static_assert(offsetof(Spatial_Node_UO,Width)==8);
static_assert(offsetof(Spatial_Node_UO,Height)==0xc);
struct Spatial_Tree_UO { std::uint8_t Pad[0x18]; Spatial_Node_UO* Root; };
static_assert(offsetof(Spatial_Tree_UO,Root)==0x18);
void Build_Obstacle_Rect_UO(void* result,Obstacle_UO* obstacle) {
    const Pair_UO normal{-obstacle->Perpendicular.Y,obstacle->Perpendicular.X};
    leaf::Construct_Four_Pairs_BS(result,&obstacle->Origin,&obstacle->Axis,&obstacle->Perpendicular,&normal);
}
}
namespace leaf {
std::uint32_t Query_Spatial_Mask_UO(void* self,const void* rectangle,std::uint32_t excluded,std::uint32_t other_excluded) {
    auto* tree=static_cast<Spatial_Tree_UO*>(self);
    if(!tree->Root) return 0;
    float bounds[4]; Compute_Oriented_Rect_Bounds_TV(rectangle,bounds);
    alignas(16) std::uint8_t scratch[0x28];
    std::vector<Spatial_Node_UO*> pending{tree->Root};
    std::uint32_t mask=0;
    while(!pending.empty()) {
        auto* node=pending.back();pending.pop_back();
        if(node->Obstacle) {
            auto* obstacle=node->Obstacle;
            if(obstacle->Id!=excluded && obstacle->Id!=other_excluded) {
                const auto bits=obstacle->Mask;
                Build_Obstacle_Rect_UO(&scratch,obstacle);
                if(reimpl::original<bool (*)(const void*,const void*)>(0x14020d690)(&scratch,rectangle)) mask|=bits;
            }
        } else {
            auto overlaps=[&](Spatial_Node_UO* child) {
                return child->Width+child->X>bounds[0] && child->Height+child->Y>bounds[1] &&
                       bounds[2]+bounds[0]>child->X && bounds[3]+bounds[1]>child->Y;
            };
            if(overlaps(node->Second)) pending.push_back(node->Second);
            if(overlaps(node->First)) pending.push_back(node->First);
        }
    }
    return mask;
}
REIMPL_REPLACE(0x1406b2fb0,leaf::Query_Spatial_Mask_UO);
bool Query_Spatial_Point_UO(void* self,const float* point,std::uint32_t excluded) {
    auto* tree=static_cast<Spatial_Tree_UO*>(self);
    if(!tree->Root) return false;
    alignas(16) std::uint8_t scratch[0x28];
    std::vector<Spatial_Node_UO*> pending{tree->Root};
    Pair_UO query{point[0],point[1]};
    while(!pending.empty()) {
        auto* node=pending.back();pending.pop_back();
        if(node->Obstacle) {
            if(node->Obstacle->Id!=excluded) {
                Build_Obstacle_Rect_UO(&scratch,node->Obstacle);
                if(Oriented_Rect_Contains_Point_BV(&scratch,&query)) return true;
            }
        } else {
            auto contains=[&](Spatial_Node_UO* child) {
                return point[0]>=child->X && child->Width+child->X>point[0] &&
                       point[1]>=child->Y && child->Height+child->Y>point[1];
            };
            if(contains(node->Second)) pending.push_back(node->Second);
            if(contains(node->First)) pending.push_back(node->First);
        }
    }
    return false;
}
REIMPL_REPLACE(0x1406b3580,leaf::Query_Spatial_Point_UO);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
// This evaluator owns the gathered strings and retains only their backing
// between calls. Register native cleanup after the null-object gate on first use.
game_stl::Vector<game_stl::String> Related_Type_Names_Storage_UO{};
void Destroy_Related_Type_Names_UO() {
    if(Related_Type_Names_Storage_UO.First) {
        auto* end=Related_Type_Names_Storage_UO.Last;
        for(auto* p=Related_Type_Names_Storage_UO.First;p!=end;++p) game_stl::Tidy(p);
        game_stl::Free_Storage(&Related_Type_Names_Storage_UO);
    }
}
struct Related_Type_Names_Lifetime_UO {
    ~Related_Type_Names_Lifetime_UO() { Destroy_Related_Type_Names_UO(); }
};
game_stl::Vector<game_stl::String>* Related_Type_Names_UO() {
    static Related_Type_Names_Lifetime_UO lifetime;
    return &Related_Type_Names_Storage_UO;
}
struct Named_Type_UO { std::uint8_t Pad[0x13]; std::uint8_t Default; std::uint8_t Pad14[0xe4]; game_stl::String Name; std::uint8_t Pad118[0x1fb0]; game_stl::Vector<struct Type_Record_UO> Records; };
static_assert(offsetof(Named_Type_UO,Default)==0x13);
static_assert(offsetof(Named_Type_UO,Name)==0xf8);
static_assert(offsetof(Named_Type_UO,Records)==0x20c8);
struct Type_Record_UO { std::uint64_t Unknown; void* Type; std::uint64_t Other; };
static_assert(sizeof(Type_Record_UO)==0x18);
static_assert(offsetof(Type_Record_UO,Type)==8);
struct Related_Objects_UO { std::uint8_t Pad[0x20]; void** Objects; std::int32_t Count; };
static_assert(offsetof(Related_Objects_UO,Objects)==0x20);
static_assert(offsetof(Related_Objects_UO,Count)==0x28);
struct Typed_Object_UO { std::uint8_t Pad[0xf8]; Related_Objects_UO* Related; std::uint8_t Pad100[0x198]; Named_Type_UO* Type; std::uint8_t Pad2a0[0x97]; std::int8_t Has_Team; };
static_assert(offsetof(Typed_Object_UO,Related)==0xf8);
static_assert(offsetof(Typed_Object_UO,Type)==0x298);
static_assert(offsetof(Typed_Object_UO,Has_Team)==0x337);
struct Type_Query_UO { std::uint8_t Pad[0x98]; Typed_Object_UO* Object; };
static_assert(offsetof(Type_Query_UO,Object)==0x98);
struct Object_Array_UO { void* Vtable; void** Objects; std::int32_t Count; };
static_assert(offsetof(Object_Array_UO,Objects)==8);
static_assert(offsetof(Object_Array_UO,Count)==0x10);
void Clear_Strings_UO(game_stl::Vector<game_stl::String>* names) {
    auto* first=names->First;
    auto* last=names->Last;
    if(first!=last) { for(auto* text=first;text!=last;++text) game_stl::Tidy(text); names->Last=first; }
}
bool Matches_Type_UO(Named_Type_UO* type,game_stl::Vector<game_stl::String>* names) {
    const auto count=names->Last-names->First;
    if(!count) return type->Default!=0;
    auto* first=names->First;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
        const char* other=first[i].c_str();
        const char* data=type->Name.c_str();
        if(type->Name.Size==first[i].Size && std::memcmp(data,other,type->Name.Size)==0) return true;
    }
    return false;
}
}
namespace leaf {
bool Evaluate_Related_Type_Names_UO(void* self,void* context,double* output) {
    auto* evaluator=static_cast<Type_Query_UO*>(self);
    if(!evaluator->Object) return false;
    auto* related=evaluator->Object->Related;
    auto* names=Related_Type_Names_UO();
    Clear_Strings_UO(names);
    Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
    if(Matches_Type_UO(evaluator->Object->Type,names)) { *output=1.0; return true; }
    if(related && related->Count>0) {
        for(std::int32_t i=0;i<related->Count;++i) {
            auto* type=static_cast<Named_Type_UO*>(GameObject_Get_Effective_Type_OV(related->Objects[i]));
            if(Matches_Type_UO(type,names)) { *output=1.0; return true; }
        }
    }
    if(evaluator->Object->Has_Team!=-1) {
        auto* team=static_cast<Object_Array_UO*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(evaluator->Object))));
        if(!team) return false;
        for(std::int32_t i=0;i<team->Count;++i) {
            auto* type=static_cast<Named_Type_UO*>(GameObject_Get_Effective_Type_OV(team->Objects[i]));
            if(Matches_Type_UO(type,names)) { *output=1.0; return true; }
        }
    }
    *output=0.0; return true;
}
REIMPL_REPLACE(0x140732900,leaf::Evaluate_Related_Type_Names_UO);
REIMPL_REPLACE(0x1407fb4d0,Destroy_Related_Type_Names_UO);
bool Evaluate_Type_Record_Match_UO(void* self,void* context,double* output) {
    auto* evaluator=static_cast<Type_Query_UO*>(self);
    if(!evaluator->Object) return false;
    
    auto* names=(&engine::ai::Perception_Name_Scratch(0x140b39c10));
    Clear_Strings_UO(names);
    Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
    if(names->First==names->Last) {
        auto& records=evaluator->Object->Type->Records;
        *output=static_cast<std::int32_t>(records.Last-records.First)>0?1.0:0.0;
        return true;
    }
    auto* types=&engine::ai::Perception_Type_Scratch(0x140b39c30);
    Resize_Qwords_Zero_TY(types,names->size());
    for(std::uint32_t i=0;i<names->size();++i) {
        auto** data=types->First;
        data[i]=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<std::string*>(names->First+i));
    }
    const auto count=types->Last-types->First;
    if(count) {
        auto& records=evaluator->Object->Type->Records;
        auto* first=records.First;
        const auto n=static_cast<std::int32_t>(records.Last-first);
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
            if(n>0) {
                void* type=types->First[i];
                for(std::int32_t j=0;j<n;++j) if(first[j].Type==type) { *output=1.0; return true; }
            }
        }
    }
    *output=0.0; return true;
}
REIMPL_REPLACE(0x14065c4e0,leaf::Evaluate_Type_Record_Match_UO);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
namespace {
struct Gui_Token_UO { Gui_Token_UO* Next; void* Previous; std::uint32_t Kind; std::uint32_t Pad14; game_stl::String Text; std::uint32_t Value; std::uint8_t Flag; };
static_assert(offsetof(Gui_Token_UO,Next)==0);
static_assert(offsetof(Gui_Token_UO,Kind)==0x10);
static_assert(offsetof(Gui_Token_UO,Text)==0x18);
static_assert(offsetof(Gui_Token_UO,Value)==0x38);
static_assert(offsetof(Gui_Token_UO,Flag)==0x3c);
struct Gui_Value_UO { std::uint32_t Kind; std::uint32_t Pad; game_stl::String Text; std::uint32_t Value; std::uint8_t Flag; };
struct Gui_Gadget_UO { void* Vtable; std::uint32_t Id; std::uint32_t Pad0c; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Normalized[4]; std::uint32_t Pad54; game_stl::WString Label; std::uint8_t Pad78[0x20]; std::uint32_t Alignment; std::uint32_t Pad9c; std::uint64_t Tail[2]; };
static_assert(offsetof(Gui_Gadget_UO,Id)==8);
static_assert(offsetof(Gui_Gadget_UO,Name)==0x10);
static_assert(offsetof(Gui_Gadget_UO,Kind)==0x30);
static_assert(offsetof(Gui_Gadget_UO,Pixels)==0x34);
static_assert(offsetof(Gui_Gadget_UO,Normalized)==0x44);
static_assert(offsetof(Gui_Gadget_UO,Label)==0x58);
static_assert(offsetof(Gui_Gadget_UO,Alignment)==0x98);
static_assert(offsetof(Gui_Gadget_UO,Tail)==0xa0);
struct Gadget_Node_UO { Gadget_Node_UO* Next; Gadget_Node_UO* Prev; void* Gadget; };
static_assert(sizeof(Gadget_Node_UO)==0x18);
static_assert(offsetof(Gadget_Node_UO,Next)==0);
static_assert(offsetof(Gadget_Node_UO,Prev)==8);
static_assert(offsetof(Gadget_Node_UO,Gadget)==0x10);
struct Gui_Dialog_UO { std::uint8_t Pad[0xc8]; Gadget_Node_UO* Head; std::uint64_t Count; };
static_assert(offsetof(Gui_Dialog_UO,Head)==0xc8);
static_assert(offsetof(Gui_Dialog_UO,Count)==0xd0);
void Copy_Token_UO(Gui_Value_UO* value,Gui_Token_UO* token) {
    value->Kind=token->Kind;
    if(&value->Text!=&token->Text) leaf::Assign_String_TA(&value->Text,token->Text.c_str(),token->Text.Size);
    value->Value=token->Value; value->Flag=token->Flag;
}
void Append_Gadget_UO(Gui_Dialog_UO* dialog,void* gadget) {
    auto* head=dialog->Head;
    if(dialog->Count==0xaaaaaaaaaaaaaaa) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
    auto* node=static_cast<Gadget_Node_UO*>(game_stl::Game_New(24));
    node->Gadget=gadget; ++dialog->Count;
    auto* previous=head->Prev;
    node->Next=head; node->Prev=previous; head->Prev=node; previous->Next=node;
}
struct Story_Name_Lists_UO { std::uint8_t Pad[0x18]; game_stl::String Event_Name; std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> Heroes,Planets; };
static_assert(offsetof(Story_Name_Lists_UO,Event_Name)==0x18);
static_assert(offsetof(Story_Name_Lists_UO,Heroes)==0x360);
static_assert(offsetof(Story_Name_Lists_UO,Planets)==0x378);
}
namespace leaf {
void Parse_Gui_Frame_UO(void* self,void* parent,void* input) {
    engine::ui::Parse_Frame_Control(*static_cast<engine::ui::Dialog*>(parent),*static_cast<engine::gui::script::Token_Node**>(input));
}
REIMPL_REPLACE(0x1401de1a0,leaf::Parse_Gui_Frame_UO);
void Parse_Gui_Pushbutton_UO(void*,void* parent,void* input) {
    leaf::Bind_Gadget_Production_Sound_PB();
    engine::ui::Parse_RC_Pushbutton(*static_cast<engine::ui::Dialog*>(parent),*static_cast<engine::gui::script::Token_Node**>(input));
}
REIMPL_REPLACE(0x1401de670,leaf::Parse_Gui_Pushbutton_UO);
void Set_Story_Hero_Planet_Names_UO(void* self,std::int32_t kind,void* input) {
    if(kind!=0 && kind!=1) return;
    auto* story=static_cast<Story_Name_Lists_UO*>(self);
    auto* source=static_cast<game_stl::Vector<game_stl::String>*>(input);
    auto* destination=kind==0?&story->Heroes:&story->Planets;
    Resize_Strings_UA(destination,0);
    for(std::uint32_t i=0;i<source->size();++i) {
        auto* item=source->First+i;
        if(!item->Size) continue;
        char name[256];
        const char* data=item->c_str();
        std::size_t n=0;
        do { name[n]=data[n]; } while(data[n++]!=0);
        foundation::Uppercase(name);
        game_stl::String text{}; game_stl::Construct_Empty(&text);
        engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
            Assign_String_TA(&text,name,std::strlen(name));
            Append_String_UO(destination,&text);
            if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name))
                Story_Log_Printf_NL(kind==0?"Error!  Story Mode - Event %s, invalid hero name %s\r\n":"Error!  Story Mode - Event %s, invalid planet name %s\r\n",story->Event_Name.c_str(),name);
        });
    }
}
REIMPL_REPLACE(0x140466030,leaf::Set_Story_Hero_Planet_Names_UO);
}

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include <bit>
namespace {
struct Player_State_UO { std::uint8_t Pad[0xb8]; std::int32_t Kind; };
static_assert(offsetof(Player_State_UO,Kind)==0xb8);
struct Packet_UO { void** Vtable; std::uint8_t Pad[0x70]; std::uint32_t Kind; std::uint32_t Pad7c; std::uint32_t Sequence; };
static_assert(offsetof(Packet_UO,Kind)==0x78);
static_assert(offsetof(Packet_UO,Sequence)==0x80);
struct Network_Setup_UO {
    std::uint8_t Pad[0x78]; game_stl::WString First_Name,Second_Name;
    std::uint8_t Padb8[0xbc]; std::uint32_t Settings[7]; float Value; std::uint8_t Flags;
    std::uint8_t Pad195[0x83]; std::uint32_t Sequence,Id,Type; std::uint8_t Pad224[4]; std::uint8_t Enabled;
    std::uint8_t Pad229[0xf]; Pair_UO* Pairs; std::int32_t Count; std::uint32_t Pad244; Pair_UO Last;
};
static_assert(offsetof(Network_Setup_UO,First_Name)==0x78);
static_assert(offsetof(Network_Setup_UO,Second_Name)==0x98);
static_assert(offsetof(Network_Setup_UO,Settings)==0x174);
static_assert(offsetof(Network_Setup_UO,Value)==0x190);
static_assert(offsetof(Network_Setup_UO,Flags)==0x194);
static_assert(offsetof(Network_Setup_UO,Sequence)==0x218);
static_assert(offsetof(Network_Setup_UO,Id)==0x21c);
static_assert(offsetof(Network_Setup_UO,Type)==0x220);
static_assert(offsetof(Network_Setup_UO,Enabled)==0x228);
static_assert(offsetof(Network_Setup_UO,Pairs)==0x238);
static_assert(offsetof(Network_Setup_UO,Count)==0x240);
static_assert(offsetof(Network_Setup_UO,Last)==0x248);
struct Group_Object_UO { std::uint8_t Pad[0x38]; std::uint8_t Signals[0x40]; std::uint32_t Transform[6]; };
static_assert(offsetof(Group_Object_UO,Signals)==0x38);
static_assert(offsetof(Group_Object_UO,Transform)==0x78);
struct Group_Index_UO { std::uint8_t Pad[0x18]; std::int32_t Index; };
static_assert(offsetof(Group_Index_UO,Index)==0x18);
struct Pending_Groups_UO {
    std::uint8_t Pad[0x30]; std::uint8_t Active; std::uint8_t Pad31[3]; std::uint8_t Pending;
    std::uint8_t Pad35[0x23]; game_stl::Vector<game_stl::Vector<Group_Object_UO*>> Groups;
    std::uint8_t Index_Map[0x80]; std::uint32_t Position[3],Transform[6]; std::uint8_t Pad114[0xc];
    std::uint32_t Saved_Position[3],Saved_Values[2]; std::uint8_t Pad134[8]; std::uint32_t Values[2];
};
static_assert(offsetof(Pending_Groups_UO,Active)==0x30);
static_assert(offsetof(Pending_Groups_UO,Pending)==0x34);
static_assert(offsetof(Pending_Groups_UO,Groups)==0x58);
static_assert(offsetof(Pending_Groups_UO,Index_Map)==0x70);
static_assert(offsetof(Pending_Groups_UO,Position)==0xf0);
static_assert(offsetof(Pending_Groups_UO,Transform)==0xfc);
static_assert(offsetof(Pending_Groups_UO,Saved_Position)==0x120);
static_assert(offsetof(Pending_Groups_UO,Saved_Values)==0x12c);
static_assert(offsetof(Pending_Groups_UO,Values)==0x13c);
struct Hardpoint_Config_UO { std::uint8_t Pad[0x4c0]; float Step; };
static_assert(offsetof(Hardpoint_Config_UO,Step)==0x4c0);
struct Hardpoint_UO { std::uint8_t Pad[0x20]; Hardpoint_Config_UO* Config; std::uint8_t Pad28[0x6c]; std::int32_t Yaw_Bone,Pitch_Bone; float Angles[3]; };
static_assert(offsetof(Hardpoint_UO,Config)==0x20);
static_assert(offsetof(Hardpoint_UO,Yaw_Bone)==0x94);
static_assert(offsetof(Hardpoint_UO,Pitch_Bone)==0x98);
static_assert(offsetof(Hardpoint_UO,Angles)==0x9c);
float Step_Angle_UO(float current,float target,float step) {
    if(target>current) { const float limit=current+step; return target<limit?target:limit; }
    if(current>target) { const float limit=current-step; return target>limit?target:limit; }
    return current;
}
}
namespace leaf {
void Broadcast_Network_Setup_UO(void* self) {
    auto* player=static_cast<Player_State_UO*>(Get_Local_Player_Locked_BQ(self));
    if(!player || player->Kind!=1) return;
    void* sender=net::Primary_Handler_As<void>();
    if(!sender) return;
    auto* packet=static_cast<Packet_UO*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
    if(!packet) return;
    // signature from call site 0x140333b23: rcx packet, rdx is vtable scratch.
    reinterpret_cast<void (*)(void*)>(packet->Vtable[0])(packet);
    packet->Kind=1;
    auto* setup=static_cast<Network_Setup_UO*>(self);
    const auto sequence=setup->Sequence; setup->Sequence=sequence+1; packet->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    auto* stream=reinterpret_cast<BitStreamClass*>(packet);
    stream->BitStreamClass::Write_Bits(setup->Id,32);
    stream->BitStreamClass::Write_Bits(2,8);
    Write_Wide_Text_TX(packet,&setup->First_Name);
    stream->BitStreamClass::Write_Bits(setup->Enabled,1);
    Write_Wide_Text_TX(packet,&setup->Second_Name);
    stream->BitStreamClass::Write_Bits(setup->Type,32);
    stream->BitStreamClass::Write_Bits(static_cast<std::uint32_t>(setup->Count),32);
    for(std::int32_t i=0;i<setup->Count;++i) {
        Write_Quantized_Field(packet,setup->Pairs[i].X,1);
        Write_Quantized_Field(packet,setup->Pairs[i].Y,2);
    }
    Write_Quantized_Field(packet,setup->Last.X,1); Write_Quantized_Field(packet,setup->Last.Y,2);
    for(int i=0;i<7;++i) stream->BitStreamClass::Write_Bits(setup->Settings[i],32);
    Write_Quantized_Field(packet,setup->Value,0);
    for(unsigned i=0;i<5;++i) stream->BitStreamClass::Write_Bits((setup->Flags>>i)&1,1);
    stream->BitStreamClass::Write_Bits(setup->Flags,8);
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x140333ac0,leaf::Broadcast_Network_Setup_UO);
void Append_Or_Finish_Pending_Group_UO(void* self,void* input) {
    auto* owner=static_cast<Pending_Groups_UO*>(self);
    auto* object=static_cast<Group_Object_UO*>(input);
    if(owner->Groups.First==owner->Groups.Last) Resize_Record24_Vector_TX(&owner->Groups,1);
    if(object) {
        void* generator=engine::signals::Get_Dispatcher();
        Attach_Signal_If_Present_QP(generator,object->Signals,self,0x10);
        auto* last=owner->Groups.Last-1;
        if(last->Last==last->End) Insert_Qword_Vector_TB(last,last->Last,reinterpret_cast<const std::uint64_t*>(&object));
        else { *last->Last=object; ++last->Last; }
        const auto index=owner->Groups.Last-owner->Groups.First-1;
        void* output[2];
        auto** node=static_cast<Group_Index_UO**>(Insert_Id_Dword_LH(owner->Index_Map,output,reinterpret_cast<const std::uint64_t*>(&object)));
        (*node)->Index=static_cast<std::int32_t>(index);
    } else {
        auto* last=owner->Groups.Last-1;
        if(last->First!=last->Last) {
            auto* first=*last->First;
            for(int i=0;i<6;++i) owner->Transform[i]=first->Transform[i];
            for(int i=0;i<3;++i) owner->Saved_Position[i]=owner->Transform[i];
            for(int i=0;i<3;++i) owner->Position[i]=owner->Transform[i];
            owner->Saved_Values[0]=owner->Values[0]; owner->Saved_Values[1]=owner->Values[1]; owner->Pending=1;
            if(owner->Active || gameobject::Batch_Operation_Flag()) {
                Finish_Pending_Group_CA(self);
                reimpl::original<std::uint64_t (*)(void*,void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t)>(0x1403bd7b0)(self,owner->Groups.Last-1,1,1,0,0,gameobject::Batch_Operation_Flag()==0);
                Clear_Setup_Attachments_PN(self);
            }
            Resize_Record24_Vector_TX(&owner->Groups,owner->Groups.size()+1);
        }
    }
}
REIMPL_REPLACE(0x1403bd400,leaf::Append_Or_Finish_Pending_Group_UO);
bool Advance_Hardpoint_Angles_UO(void* self) {
    void* model=Resolve_Named_Model_KR(self);
    if(!model) return false;
    float target[3]; Get_Hardpoint_Target_Angles_UH(self,target);
    auto* point=static_cast<Hardpoint_UO*>(self);
    if(Angles_Equal_Within_Tolerance_BZ(target,point->Angles)!=1) {
        const float step=point->Config->Step;
        point->Angles[1]=Step_Angle_UO(point->Angles[1],target[1],step);
        point->Angles[2]=Step_Angle_UO(point->Angles[2],target[2],step);
        const auto wrap=&::Wrap_Degrees_180;
        const float delta=wrap(target[2]-point->Angles[2]);
        if(delta!=0.0f) {
            float change;
            if(delta>0.0f) change=step<delta?step:delta;
            else { const float negative=-step; change=negative>delta?negative:delta; }
            point->Angles[2]=change+point->Angles[2];
        }
        point->Angles[2]=wrap(point->Angles[2]);
        // rdata identity matrix at 140800820 and pi * 2 / 360, verified in image.
        Matrix_UO matrix;std::memcpy(&matrix,engine::math::Identity_Affine_Data(),sizeof matrix);
        const float factor=(3.1415927410125732f*2.0f)/360.0f;
        Rotate_Matrix_Z_BP(&matrix,factor*point->Angles[2]);
        Store_Record_And_Set_Flag20(model,point->Yaw_Bone,&matrix);
        if(point->Pitch_Bone>=0) {
            std::memcpy(&matrix,engine::math::Identity_Affine_Data(),sizeof matrix);
            const float angle=factor*point->Angles[1];
            const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000;
            const float sine=exponent>0x1d000000?foundation::Sine(angle):angle;
            const float cosine=exponent>0x1d000000?foundation::Cosine(angle):1.0f;
            for(auto& row:matrix.Values) {
                const float x=row[0],z=row[2];
                row[0]=x*cosine-z*sine; row[2]=z*cosine+x*sine;
            }
            Store_Record_And_Set_Flag20(model,point->Pitch_Bone,&matrix);
        }
    }
    return true;
}
REIMPL_REPLACE(0x140381ff0,leaf::Advance_Hardpoint_Angles_UO);
}

#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
namespace {
// Render-component fields consumed by 140719180; original class name unknown.
struct Blob_Holder_UO { std::uint8_t Pad[0x380]; void* Blob; void* Shadow; };
static_assert(offsetof(Blob_Holder_UO,Blob)==0x380);
static_assert(offsetof(Blob_Holder_UO,Shadow)==0x388);
struct Blob_Object_UO { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x7c]; Blob_Holder_UO* Holder; };
static_assert(offsetof(Blob_Object_UO,Owner)==0x58);
static_assert(offsetof(Blob_Object_UO,Position)==0x78);
static_assert(offsetof(Blob_Object_UO,Holder)==0x100);
struct Blob_Config_UO { std::uint8_t Pad[0x180]; game_stl::String Name; float Color[4]; std::uint8_t Show_Hidden; };
static_assert(offsetof(Blob_Config_UO,Name)==0x180);
static_assert(offsetof(Blob_Config_UO,Color)==0x1a0);
static_assert(offsetof(Blob_Config_UO,Show_Hidden)==0x1b0);
struct Blob_Mode_UO { void** Vtable; std::uint8_t Pad[0x330]; void* Manager; };
static_assert(offsetof(Blob_Mode_UO,Manager)==0x338);
struct Shadow_Data_UO { std::uint8_t Pad[0x94]; std::uint8_t Enabled; std::uint8_t Pad95[0x1b]; float Opacity; std::uint8_t Padb4[4]; float Color[4]; std::uint8_t Padc8[0x18]; std::uint32_t Id; };
static_assert(offsetof(Shadow_Data_UO,Enabled)==0x94);
static_assert(offsetof(Shadow_Data_UO,Opacity)==0xb0);
static_assert(offsetof(Shadow_Data_UO,Color)==0xb8);
static_assert(offsetof(Shadow_Data_UO,Id)==0xe0);
struct Blob_Data_UO { std::uint8_t Pad[0xcc]; std::uint8_t Enabled; std::uint8_t Padcd[0x4b]; float Opacity; float Color[4]; std::uint32_t Id; };
static_assert(offsetof(Blob_Data_UO,Enabled)==0xcc);
static_assert(offsetof(Blob_Data_UO,Opacity)==0x118);
static_assert(offsetof(Blob_Data_UO,Color)==0x11c);
static_assert(offsetof(Blob_Data_UO,Id)==0x12c);
void* Assign_Blob_UO(void*& field,void* value) {
    void* result=field;
    if(result!=value) {
        // signature from call sites 1407192dd/1407193f5: rcx only, slot 1 release.
        if(result) (*reinterpret_cast<void (** const*)(void*)>(result))[1](result);
        field=value; result=value;
        // signature from call sites 1407192f2/14071940a: rcx only, slot 0 addref.
        if(value) { (*reinterpret_cast<void (** const*)(void*)>(value))[0](value); result=field; }
    }
    return result;
}
}
namespace leaf {
void Create_Object_Blob_UO(void* self,void* input) {
    auto* object=static_cast<Blob_Object_UO*>(input);
    auto* holder=object->Holder;
    if(!holder) return;
    auto* config=static_cast<Blob_Config_UO*>(self);
    // The qword at +190 is the string length.
    if(!config->Name.Size) return;
    void* table=::players::Primary_Field<void>();
    void* player=Current_Pointer(table);
    if(!player) return;
    void* owner=::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(table,object->Owner);
    if(!Flag_Table_Is_Clear_For_Entry(player,owner)) {
        if(!config->Show_Hidden) return;
        const auto id=Current_Pointer_Field_4C(table);
        if(static_cast<std::uint8_t>(GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),id,object->Position,0)) & engine::visibility::Fog_Of_War_Enabled()) return;
    }
    auto* mode=*engine::modes::Manager_Field<Blob_Mode_UO*,0x38>();
    auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // signature from call sites 140719243/140719378: rcx, eax result, slot 28.
    if(mode) { kind=reinterpret_cast<std::int32_t (*)(void*)>(mode->Vtable[28])(mode); mode=*engine::modes::Manager_Field<Blob_Mode_UO*,0x38>(); }
    if(kind==1) {
        if(!mode || !mode->Manager || holder->Shadow) return;
        void* manager=mode->Manager;
        const auto id=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&config->Name);
        if(!id) return;
        void* storage=game_stl::Game_New(0x148);
        void* value=storage?Construct_Shadow_Blob_TY(storage):nullptr;
        static_cast<Shadow_Data_UO*>(Assign_Blob_UO(holder->Shadow,value))->Id=id;
        float scratch[4]; float* color=Copy_Float4(scratch,config->Color);
        std::memcpy(static_cast<Shadow_Data_UO*>(holder->Shadow)->Color,color,16);

        static_cast<Shadow_Data_UO*>(holder->Shadow)->Opacity=1.0f;
        static_cast<Shadow_Data_UO*>(holder->Shadow)->Enabled=1;
        Set_Byte_2c_Unless_Owner_Thread(holder->Shadow,0);
        Append_Child_And_Set_Owner_BS(manager,holder->Shadow);
    } else {
        kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(mode) { kind=reinterpret_cast<std::int32_t (*)(void*)>(mode->Vtable[28])(mode); mode=*engine::modes::Manager_Field<Blob_Mode_UO*,0x38>(); }
        if(kind!=2 || !mode || holder->Blob) return;
        const auto id=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&config->Name);
        if(!id) return;
        void* storage=game_stl::Game_New(0x170);
        void* value=storage?Construct_Blob_QB(storage):nullptr;
        static_cast<Blob_Data_UO*>(Assign_Blob_UO(holder->Blob,value))->Id=id;
        float scratch[4]; float* color=Copy_Float4(scratch,config->Color);
        std::memcpy(static_cast<Blob_Data_UO*>(holder->Blob)->Color,color,16);

        static_cast<Blob_Data_UO*>(holder->Blob)->Opacity=1.0f;
        static_cast<Blob_Data_UO*>(holder->Blob)->Enabled=0;
        // signature from call sites 140719469/475: rcx only; slots 32 and 15 return pointers.
        void* service=reinterpret_cast<void* (*)(void*)>(mode->Vtable[32])(mode);
        service=(*reinterpret_cast<void* (** const*)(void*)>(service))[15](service);
        // signature from call site 140719485: rcx service, rdx blob; r8 is vtable scratch.
        (*reinterpret_cast<void (** const*)(void*,void*)>(service))[21](service,holder->Blob);
    }
}
REIMPL_REPLACE(0x140719180,leaf::Create_Object_Blob_UO);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
namespace {
struct Income_Faction_UO { std::uint8_t Pad[0x10b]; std::uint8_t Piracy; };
static_assert(offsetof(Income_Faction_UO,Piracy)==0x10b);
struct Income_Player_UO { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; Income_Faction_UO* Faction; };
static_assert(offsetof(Income_Player_UO,Id)==0x4c);
static_assert(offsetof(Income_Player_UO,Faction)==0x68);
struct Income_Node_UO { Income_Node_UO* Next; Income_Node_UO* Prev; float Value; std::uint32_t Other,Key,Pad; std::uint8_t Record[0x20]; };
static_assert(sizeof(Income_Node_UO)==0x40);
static_assert(offsetof(Income_Node_UO,Value)==0x10);
static_assert(offsetof(Income_Node_UO,Other)==0x14);
static_assert(offsetof(Income_Node_UO,Key)==0x18);
static_assert(offsetof(Income_Node_UO,Record)==0x20);
struct Income_Planet_UO { std::uint8_t Pad[0x200]; std::int32_t Smuggler; std::uint8_t Pad204[8]; float Smuggling; std::uint8_t Pad210[0x58]; Income_Node_UO* Head; std::uint8_t Pad270[0x34]; float Piracy; std::uint8_t Pad2a8[0x4c]; std::int32_t Modifier; };
static_assert(offsetof(Income_Planet_UO,Smuggler)==0x200);
static_assert(offsetof(Income_Planet_UO,Smuggling)==0x20c);
static_assert(offsetof(Income_Planet_UO,Head)==0x268);
static_assert(offsetof(Income_Planet_UO,Piracy)==0x2a4);
static_assert(offsetof(Income_Planet_UO,Modifier)==0x2f4);
struct Income_Object_UO { void** Vtable; std::uint8_t Pad8[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; Income_Planet_UO* Planet; };
static_assert(offsetof(Income_Object_UO,Owner)==0x58);
static_assert(offsetof(Income_Object_UO,Planet)==0xb8);
struct Income_Manager_UO { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Income_Manager_UO,Objects)==0x18);
struct Income_Map_Node_UO { std::uint8_t Pad[0x14]; float Value; };
static_assert(offsetof(Income_Map_Node_UO,Value)==0x14);
float& Income_Value_UO(void* map,const std::uint32_t* key) {
    void* result[2];
    return (*static_cast<Income_Map_Node_UO**>(leaf::Insert_Unsigned_Dword_QO(map,result,key)))->Value;
}
}
namespace leaf {
float Accumulate_Smuggling_Income_UO(void* self,void* input,void* map) {
    float point[3]{};
    auto* objects=static_cast<Object_Array_UO*>(Filter_Objects_KX(static_cast<Income_Manager_UO*>(self)->Objects,3,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!objects || objects->Count<1) return 0.0f;
    // All three RIP-relative string targets checked against the image.
    const auto economy=crc32_bytes_Entry("TEXT_ECONOMY_SMUGGLING",0x16,0);
    const auto smuggler=crc32_bytes_Entry("TEXT_INCOME_SMUGGLER",0x14,0);
    const auto piracy=crc32_bytes_Entry("TEXT_INCOME_PIRACY",0x12,0);
    auto* player=static_cast<Income_Player_UO*>(input);
    float total=0.0f;
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=static_cast<Income_Object_UO*>(objects->Objects[i]);
        if(!object) continue;
        // signature from call site 1404b1a8c: rcx object, edx=3; slot 2 returns behavior.
        void* behavior=reinterpret_cast<void* (*)(void*,std::uint32_t)>(object->Vtable[2])(object,3);
        if(!behavior || !object->Planet) continue;
        auto* planet=object->Planet;
        Forward_Production_Income_UE(behavior,object,0);
        if(planet->Modifier!=-1) {
            auto* owner=static_cast<Income_Player_UO*>(::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->Owner));
            auto* faction=owner?owner->Faction:nullptr;
            if(faction && faction->Piracy==0) {
                const float factor=reimpl::original<float (*)(void*,std::int32_t)>(0x1402c8140)(engine::config::Game_Constants_Field<void,0x0>(),planet->Modifier);
                if(factor>0.0f) total+=Forward_Production_Income_UE(behavior,object,1)*factor;
            }
        }
        auto player_id=player->Id;
        if(object->Owner==player_id) {
            auto* head=static_cast<Income_Node_UO*>(game_stl::Game_New(0x40));
            head->Next=head; head->Prev=head;
            std::uint64_t count=0;
            for(auto* source=planet->Head->Next;source!=planet->Head;source=source->Next) {
                if(count==0x3ffffffffffffff) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0));
                auto* node=static_cast<Income_Node_UO*>(game_stl::Game_New(0x40));
                node->Value=source->Value; node->Other=source->Other; node->Key=source->Key;
                Copy_Object_Key_Record_Entry(node->Record,source->Record);
                auto* tail=head->Prev; ++count;
                node->Next=head; node->Prev=tail; head->Prev=node; tail->Next=node;
            }
            for(auto* node=head->Next;node!=head;node=node->Next) {
                auto& value=Income_Value_UO(map,&node->Key); value=node->Value+value;
            }
            if(planet->Smuggler!=-1) Income_Value_UO(map,&smuggler)-=planet->Smuggling;
            head->Prev->Next=nullptr;
            for(auto* node=head->Next;node;) {
                auto* next=node->Next; Clear_Object_Key_Record(node->Record); game_stl::Game_Delete(node,0x40); node=next;
            }
            game_stl::Game_Delete(head,0x40);
            player_id=player->Id;
        }
        if(planet->Smuggler==player_id) { auto& value=Income_Value_UO(map,&economy); value=planet->Smuggling+value; }
        if(player->Faction->Piracy==1) { auto& value=Income_Value_UO(map,&piracy); value=planet->Piracy+value; }
    }
    return total;
}
REIMPL_REPLACE(0x1404b1950,leaf::Accumulate_Smuggling_Income_UO);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
namespace {
struct Reset_Object_UO { void** Vtable; std::uint8_t Pad8[0x30]; std::uint8_t Signals[0x268]; void* Model; std::uint8_t Pad2a8[0x8b]; std::uint8_t Move; std::uint8_t Pad334[7]; std::uint8_t Behaviors[3]; std::uint8_t Pad33e[0xa]; std::uint8_t Team; std::uint8_t Pad349[0x5e]; std::uint8_t Active; };
static_assert(offsetof(Reset_Object_UO,Signals)==0x38);
static_assert(offsetof(Reset_Object_UO,Model)==0x2a0);
static_assert(offsetof(Reset_Object_UO,Move)==0x333);
static_assert(offsetof(Reset_Object_UO,Behaviors)==0x33b);
static_assert(offsetof(Reset_Object_UO,Team)==0x348);
static_assert(offsetof(Reset_Object_UO,Active)==0x3a7);
struct Reset_Owner_UO { std::uint8_t Pad[8]; std::uint8_t Listener[0x10]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Reset_Owner_UO,Listener)==8);
static_assert(offsetof(Reset_Owner_UO,Objects)==0x18);
struct Reset_Coordinator_UO { void** Vtable; std::uint8_t Pad8[0x20]; void** First; void** Last; };
static_assert(offsetof(Reset_Coordinator_UO,First)==0x28);
static_assert(offsetof(Reset_Coordinator_UO,Last)==0x30);
void* Reset_Interface_UO(Reset_Object_UO* object,std::uint32_t id) {
    // signature from call sites 14037a99d/aa14/aa3c/aa6c/aa94 and ab27/ab50/ab81/abaa: rcx, edx; slot 2.
    return reinterpret_cast<void* (*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
void Reset_One_Object_UO(Reset_Object_UO* object,std::uint8_t preserve) {
    if(object->Model) {
        leaf::Set_Flag_Pair(object->Model,0);
        leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(object->Model)),1);
    }
    auto reset=[&](std::uint8_t available,std::uint32_t id,std::size_t slot) {
        if(available==0xff) return;
        void* behavior=Reset_Interface_UO(object,id);
        // signature from call sites 14037aa22/aa4a/aa7a/aaa2 and ab35/ab5e/ab8f/abb8: rcx only; vtable scratch excluded.
        if(behavior) (*reinterpret_cast<void (** const*)(void*)>(behavior))[slot](behavior);
    };
    if(!preserve) {
        reset(object->Behaviors[0],9,23); reset(object->Behaviors[1],10,23);
        reimpl::original<void (*)(void*)>(0x140393b20)(object);
    }
    reset(object->Behaviors[2],11,23); reset(object->Move,1,65);
    object->Active=0;
}
}
namespace leaf {
bool Remove_And_Reset_Object_UO(void* self,void* source,void* input,std::uint8_t preserve) {
    auto* mode=*engine::modes::Manager_Field<Blob_Mode_UO*,0x38>();
    if(!source || !input || !mode) return false;
    // signature from call sites 14037a919/ac0e: rcx only, slot 69 returns coordinator system.
    auto system=[&]() { return reinterpret_cast<void* (*)(void*)>(mode->Vtable[69])(mode); };
    auto* coordinator=static_cast<Reset_Coordinator_UO*>(Create_Movement_Coordinator_UA(system()));
    if(!coordinator) return false;
    auto* owner=static_cast<Reset_Owner_UO*>(self);
    void* local=input;
    if(!Remove_First_Vector_Pointer_BV(&owner->Objects,&local)) return false;
    auto* object=static_cast<Reset_Object_UO*>(input);
    void* generator=engine::signals::Get_Dispatcher();
    Find_Dword_Key_Or_Return_Self_JZ(generator,object->Signals,owner?owner->Listener:nullptr,0x28);
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(object,nullptr);
    // signature from call sites 14037aab5/abdf: rcx only, slot 30 returns AL.
    auto mode_flag=[&]() { return reinterpret_cast<std::uint8_t (*)(void*)>(mode->Vtable[30])(mode); };
    // signature from call sites 14037aacb/abf5: rcx coordinator, rdx object, r8d=0; slot 3.
    auto remove=[&](void* item) { reinterpret_cast<void (*)(void*,void*,std::uint32_t)>(coordinator->Vtable[3])(coordinator,item,0); };
    if(object->Team!=0xff) {
        void* team=Reset_Interface_UO(object,0x16);
        if(team) {
            const auto count=collision::Interface_Member_Count(team);
            for(std::int32_t i=0;i<count;++i) {
                auto* member=static_cast<Reset_Object_UO*>(collision::Interface_Member_At(team,i));
                if(member) { Reset_One_Object_UO(member,preserve); if(mode_flag()==1) remove(member); }
            }
        }
    }
    Reset_One_Object_UO(object,preserve);
    bool should_remove;
    if(object->Team==0xff) should_remove=mode_flag()==1;
    // signature from call site 14037abd4: rcx only, slot 28 returns EAX.
    else should_remove=reinterpret_cast<std::int32_t (*)(void*)>(mode->Vtable[28])(mode)==2;
    if(should_remove) remove(object);
    if(static_cast<std::int32_t>(coordinator->Last-coordinator->First)==0) Remove_Pointer_And_Delete_Entry(system(),coordinator);
    return true;
}
REIMPL_REPLACE(0x14037a8d0,leaf::Remove_And_Reset_Object_UO);
}

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
namespace leaf {
void Queue_Visible_Terrain_Tasks_UO(void* self,void* input) {
 engine::graphics::Submit_Terrain_With_Shared_Quality(self,input);
}
REIMPL_REPLACE(0x14018ee70,leaf::Queue_Visible_Terrain_Tasks_UO);
}

#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
namespace {
// AI owner traversal and hash nodes, from 1405259d0. Original class names unknown.
struct AI_Hash_Node_UO { AI_Hash_Node_UO* Next; AI_Hash_Node_UO* Prev; void* Key; std::uint8_t Pad18[0x18]; void* Owner; };
static_assert(offsetof(AI_Hash_Node_UO,Key)==0x10);
static_assert(offsetof(AI_Hash_Node_UO,Owner)==0x30);
struct AI_Bucket_UO { AI_Hash_Node_UO* First; AI_Hash_Node_UO* Last; };
struct AI_Hash_UO { std::uint8_t Pad[8]; AI_Hash_Node_UO* Head; std::uint8_t Pad10[8]; AI_Bucket_UO* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(AI_Hash_UO,Head)==8);
static_assert(offsetof(AI_Hash_UO,Buckets)==0x18);
static_assert(offsetof(AI_Hash_UO,Mask)==0x30);
struct AI_Store_UO { std::uint8_t Pad[0x40]; AI_Hash_UO* Objects; };
static_assert(offsetof(AI_Store_UO,Objects)==0x40);
struct AI_Subsystem_UO { std::uint8_t Pad[0x38]; AI_Store_UO* Store; };
static_assert(offsetof(AI_Subsystem_UO,Store)==0x38);
struct AI_Mode_UO { std::uint8_t Pad[0x50]; AI_Subsystem_UO* Subsystem; };
static_assert(offsetof(AI_Mode_UO,Subsystem)==0x50);
struct AI_Player_System_UO { std::uint8_t Pad[0x38]; game_stl::Vector<AI_Mode_UO*> Modes; };
static_assert(offsetof(AI_Player_System_UO,Modes)==0x38);
struct AI_Player_UO { std::uint8_t Pad[0x360]; AI_Player_System_UO* System; };
static_assert(offsetof(AI_Player_UO,System)==0x360);
struct AI_Owner_UO { std::uint8_t Pad[0x20]; std::uint8_t* Reference; };
static_assert(offsetof(AI_Owner_UO,Reference)==0x20);
struct AI_Plan_UO { std::uint8_t Pad[0x68]; game_stl::Vector<void*> Goals; };
static_assert(offsetof(AI_Plan_UO,Goals)==0x68);
struct AI_Goal_Name_UO { std::uint8_t Pad[0x28]; game_stl::String Text; };
static_assert(offsetof(AI_Goal_Name_UO,Text)==0x28);
struct AI_Goal_UO { std::uint8_t Pad[0x78]; game_stl::Vector<void*> Objects; std::uint8_t Pad90[0x58]; AI_Goal_Name_UO* Name; };
static_assert(offsetof(AI_Goal_UO,Objects)==0x78);
static_assert(offsetof(AI_Goal_UO,Name)==0xe8);
void Release_AI_Temporary_UO(void* value) {
    // signature from call sites 140525d36/140525d86: rcx only, slot 1 release.
    if(value) (*reinterpret_cast<void (** const*)(void*)>(value))[1](value);
}
void Assign_AI_Text_UO(game_stl::String* destination,const char* text,std::uint64_t size) {
    leaf::Assign_String_TA(destination,text,size);
}
}
namespace leaf {
void* Describe_AI_Object_Owner_UO(void* object) {
    Guard_UO(0x140b39064,0x1407f4e70);
    auto* output=reimpl::at<game_stl::String>(0x140a43660);
    Assign_AI_Text_UO(output,reimpl::at<const char>(0x1408905cc),5);
    auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
    for(std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i) {
        auto* player=static_cast<AI_Player_UO*>(::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(players,i));
        if(!player || !player->System) continue;
        auto* system=player->System;
        for(std::int32_t j=0;j<static_cast<std::int32_t>(system->Modes.Last-system->Modes.First);++j) {
            auto* mode=system->Modes.First[j];
            if(!mode || !mode->Subsystem || !mode->Subsystem->Store) continue;
            auto* store=mode->Subsystem->Store; auto* map=store->Objects;
            const auto hash=Get_Obfuscated_Id_SC(map,object)&map->Mask;
            auto* node=map->Buckets[hash].Last;
            if(node!=map->Head) {
                auto* first=map->Buckets[hash].First;
                while(Compare_Record_Order_RY(map,object,node->Key)) {
                    if(node==first) { node=map->Head; break; }
                    node=node->Prev;
                }
                if(node!=map->Head && Compare_Record_Order_RY(map,node->Key,object)) node=map->Head;
            }
            if(node==store->Objects->Head) continue;
            auto* owner=static_cast<AI_Owner_UO*>(node->Owner);
            if(!owner) { Assign_AI_Text_UO(output,reimpl::at<const char>(0x1408905e0),9); return output; }
            auto* plan=static_cast<AI_Plan_UO*>(::engine::lua::Wrapped_Object_Value<void*>(owner->Reference));
            AI_Goal_UO* match=nullptr;
            if(plan && static_cast<std::int32_t>(plan->Goals.Last-plan->Goals.First)!=0) {
                std::uint32_t goal_index=0;
                do {
                    void* temporary;
                    auto* goal=static_cast<AI_Goal_UO*>(*Get_Entry_Or_Null_Call_Slot0(plan,&temporary,goal_index));
                    Release_AI_Temporary_UO(temporary);
                    if(goal && static_cast<std::int32_t>(goal->Objects.Last-goal->Objects.First)!=0) {
                        std::uint32_t object_index=0;
                        do {
                            void* entry_temp;
                            void* entry=*static_cast<void**>(Get_Entry_To_Out_Then_Slot0_Entry(goal,&entry_temp,object_index));
                            Release_AI_Temporary_UO(entry_temp);
                            if(entry && ::engine::lua::Wrapped_Object_Value<void*>(entry)==object) match=goal;
                            ++object_index;
                        } while(object_index<static_cast<std::uint32_t>(goal->Objects.Last-goal->Objects.First));
                    }
                    ++goal_index;
                } while(goal_index<static_cast<std::uint32_t>(plan->Goals.Last-plan->Goals.First));
            }
            game_stl::String scratch;
            auto* text=static_cast<game_stl::String*>(AIDiagnosticsClass_Get_Text_OS(owner->Reference+0x20,&scratch));
            if(match) Format_String_UA(output,"%s(%s)",text->c_str(),match->Name->Text.c_str());
            else Assign_AI_Text_UO(output,text->c_str(),std::strlen(text->c_str()));
            if(scratch.Capacity>=16) game_stl::Deallocate_Bytes(scratch.Pointer,scratch.Capacity+1);
            return output;
        }
    }
    return output;
}
REIMPL_REPLACE(0x1405259d0,leaf::Describe_AI_Object_Owner_UO);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
namespace {
struct Candidate_Type_UO { std::uint8_t Pad[0x1c4]; std::int32_t Index; };
static_assert(offsetof(Candidate_Type_UO,Index)==0x1c4);
struct Candidate_State_UO { std::uint8_t Pad[8]; std::int32_t First; std::uint8_t Padc[0x28]; std::int32_t Second; };
static_assert(offsetof(Candidate_State_UO,First)==8);
static_assert(offsetof(Candidate_State_UO,Second)==0x34);
struct Candidate_Object_UO { void** Vtable; std::uint8_t Pad8[0x70]; float Position[3]; std::uint8_t Pad84[0x24]; Candidate_Type_UO* Type; std::uint8_t Padb0[0xa8]; void* Progress; std::uint8_t Pad160[0xb0]; Candidate_State_UO* State; std::uint8_t Pad218[0x98]; Candidate_Object_UO* Parent; std::uint8_t Pad2b8[0x7d]; std::uint8_t Planet,Container; std::uint8_t Pad337[0x11]; std::uint8_t Team; std::uint8_t Pad349[0x12]; std::uint8_t Special; std::uint8_t Pad35c[5]; std::uint8_t Build; std::uint8_t Pad362[7]; std::uint8_t Alternate; std::uint8_t Pad36a[0x3d]; std::uint8_t Active; std::uint8_t Pad3a8[0xc]; std::uint8_t Busy; };
static_assert(offsetof(Candidate_Object_UO,Position)==0x78);
static_assert(offsetof(Candidate_Object_UO,Type)==0xa8);
static_assert(offsetof(Candidate_Object_UO,Progress)==0x158);
static_assert(offsetof(Candidate_Object_UO,State)==0x210);
static_assert(offsetof(Candidate_Object_UO,Parent)==0x2b0);
static_assert(offsetof(Candidate_Object_UO,Planet)==0x335);
static_assert(offsetof(Candidate_Object_UO,Container)==0x336);
static_assert(offsetof(Candidate_Object_UO,Team)==0x348);
static_assert(offsetof(Candidate_Object_UO,Special)==0x35b);
static_assert(offsetof(Candidate_Object_UO,Build)==0x361);
static_assert(offsetof(Candidate_Object_UO,Alternate)==0x369);
static_assert(offsetof(Candidate_Object_UO,Active)==0x3a7);
static_assert(offsetof(Candidate_Object_UO,Busy)==0x3b4);
struct Candidate_Node_UO { Candidate_Node_UO* Next; Candidate_Node_UO* Prev; Candidate_Object_UO* Object; std::uint8_t Pad18[0x18]; void* Assignment; };
static_assert(offsetof(Candidate_Node_UO,Object)==0x10);
static_assert(offsetof(Candidate_Node_UO,Assignment)==0x30);
struct Candidate_List_UO { std::uint8_t Pad[8]; Candidate_Node_UO* Head; };
static_assert(offsetof(Candidate_List_UO,Head)==8);
struct Candidate_Store_UO { std::uint8_t Pad[0x40]; Candidate_List_UO* List; };
static_assert(offsetof(Candidate_Store_UO,List)==0x40);
struct Candidate_Collection_UO { std::uint8_t Pad[0x38]; Candidate_Store_UO* Store; };
static_assert(offsetof(Candidate_Collection_UO,Store)==0x38);
struct Candidate_System_UO { std::uint8_t Pad[0x38]; void* Grid; std::uint8_t Pad40[0x10]; Candidate_Collection_UO* Collection; };
static_assert(offsetof(Candidate_System_UO,Grid)==0x38);
static_assert(offsetof(Candidate_System_UO,Collection)==0x50);
struct Candidate_Controller_UO { std::uint8_t Pad[0x28]; Candidate_System_UO* System; };
static_assert(offsetof(Candidate_Controller_UO,System)==0x28);
struct Candidate_Player_UO { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Candidate_Player_UO,Id)==0x4c);
struct Candidate_Owner_Info_UO { void* Type; };
struct Candidate_Owner_Type_UO { std::uint8_t Pad[0x2c]; std::int32_t Kind; };
static_assert(offsetof(Candidate_Owner_Type_UO,Kind)==0x2c);
struct Candidate_Context_UO { std::uint8_t Pad[0x48]; Candidate_Owner_Info_UO* Owner_Info; std::uint8_t Pad50[8]; void* Source; std::uint8_t Pad60[0x30]; Candidate_Controller_UO* Controller; };
static_assert(offsetof(Candidate_Context_UO,Owner_Info)==0x48);
static_assert(offsetof(Candidate_Context_UO,Source)==0x58);
static_assert(offsetof(Candidate_Context_UO,Controller)==0x90);
struct Candidate_Rule_UO { std::uint8_t Pad[0x94]; std::uint32_t Kind; std::uint8_t First,Second; };
static_assert(offsetof(Candidate_Rule_UO,Kind)==0x94);
static_assert(offsetof(Candidate_Rule_UO,First)==0x98);
static_assert(offsetof(Candidate_Rule_UO,Second)==0x99);
struct Candidate_Config_UO { std::uint8_t Pad[0x28]; game_stl::Vector<Candidate_Rule_UO*> Rules; std::uint8_t Pad40[0x68]; std::uint8_t Disabled; std::uint8_t Pada9[0x27]; std::uint8_t Enabled,Allow_Assigned; };
static_assert(offsetof(Candidate_Config_UO,Rules)==0x28);
static_assert(offsetof(Candidate_Config_UO,Disabled)==0xa8);
static_assert(offsetof(Candidate_Config_UO,Enabled)==0xd0);
static_assert(offsetof(Candidate_Config_UO,Allow_Assigned)==0xd1);
struct Candidate_Player_Context_UO { std::uint8_t Pad[0x28]; Candidate_Player_UO* Player; };
static_assert(offsetof(Candidate_Player_Context_UO,Player)==0x28);
struct Candidate_Request_UO { std::uint8_t Pad[0x20]; Candidate_Context_UO* Context; Candidate_Player_Context_UO* Player_Context; std::uint8_t Pad30[0x20]; Candidate_Config_UO* Config; std::uint8_t Pad58[0xac]; std::int32_t Unassigned_Only; game_stl::Vector<void*> Objects; std::uint8_t Pad120[0x78]; std::int32_t Mode; std::uint8_t Pad19c[0x10]; std::int32_t Frame; };
static_assert(offsetof(Candidate_Request_UO,Context)==0x20);
static_assert(offsetof(Candidate_Request_UO,Player_Context)==0x28);
static_assert(offsetof(Candidate_Request_UO,Config)==0x50);
static_assert(offsetof(Candidate_Request_UO,Unassigned_Only)==0x104);
static_assert(offsetof(Candidate_Request_UO,Objects)==0x108);
static_assert(offsetof(Candidate_Request_UO,Mode)==0x198);
static_assert(offsetof(Candidate_Request_UO,Frame)==0x1ac);
struct Candidate_Evaluator_UO { std::uint8_t Pad[8]; std::int32_t Frame; };
static_assert(offsetof(Candidate_Evaluator_UO,Frame)==8);
struct Candidate_Behavior_UO { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Candidate_Behavior_UO,Object)==0x28);
void* Candidate_Interface_UO(Candidate_Object_UO* object,std::uint32_t id) {
    // signature from call sites 140728bfb/c21/ede: rcx object, edx interface; slot 2.
    return reinterpret_cast<void* (*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
void* Candidate_Grid_UO(Candidate_Request_UO* request) { return request->Context->Controller->System->Grid; }
void* Candidate_Cell_UO(void* grid,const void* position) {
    // signature from call sites 140728998/c85: rcx grid, rdx position, slot 9.
    return (*reinterpret_cast<void* (** const*)(void*,const void*)>(grid))[9](grid,position);
}
}
namespace leaf {
void Collect_AI_Candidates_UO(void* self,void* input) {
    auto* request=static_cast<Candidate_Request_UO*>(input);
    static_cast<Candidate_Evaluator_UO*>(self)->Frame=request->Frame;
    request->Objects.Last=request->Objects.First;
    auto* candidates=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Candidate_Node_UO*>>(engine::ai::Selection_Buffer::Candidates); candidates->Last=candidates->First;
    auto* indices=engine::ai::Selection_Cache_Buffer<game_stl::Vector<std::uint32_t>>(engine::ai::Selection_Buffer::IgnoredIndices); indices->Last=indices->First;
    auto* scores=engine::ai::Selection_Cache_Buffer<game_stl::Vector<float>>(engine::ai::Selection_Buffer::Scores); Resize_Zero_Dwords_UA(scores,0);
    *engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::CandidateScoreMaximum)=0.0f;
    auto* sources=engine::ai::Selection_Cache_Buffer<game_stl::Vector<void*>>(engine::ai::Selection_Buffer::Contexts); sources->Last=sources->First;
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(request->Config->Rules.Last-request->Config->Rules.First)));
    if(count>sources->size()) {
        if(count>static_cast<std::uint64_t>(sources->End-sources->First)) { const std::uint64_t zero=0; Grow_Qwords_Fill_TA(sources,count,&zero); }
        else { std::memset(sources->Last,0,(count-sources->size())*8); sources->Last=sources->First+count; }
    } else sources->Last=sources->First+count;
    if(!request->Config->Enabled || request->Config->Disabled) return;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(sources->size());++i) {
        void* source=request->Context->Source; void* value=nullptr;
        if(source) {
            // signature from call site 140728967: rcx source, rdx=0; slot 7 returns pointer.
            void* query=(*reinterpret_cast<void* (** const*)(void*,std::uintptr_t)>(source))[7](source,0);
            if(!query) {
                auto* system=request->Context->Controller->System;
                // signature from call site 14072898f: rcx source, rdx system (explicit load at 140728981), slot 13.
                const void* point=(*reinterpret_cast<const void* (** const*)(void*,void*)>(request->Context->Source))[13](request->Context->Source,system);
                void* cell=Candidate_Cell_UO(system->Grid,point);
                // signature from call site 1407289a6: rcx cell only, slot 7.
                if(cell) query=(*reinterpret_cast<void* (** const*)(void*)>(cell))[7](cell);
            }
            if(query) {
                auto* rule=request->Config->Rules.First[i];
                void* first=rule->First?sources:nullptr;
                void* second=!rule->First && rule->Second?sources:nullptr;
                const auto kind=static_cast<Candidate_Owner_Type_UO*>(request->Context->Owner_Info->Type)->Kind;
                // signature from call site 1407289ff: rcx query, edx kind, r8d rule, r9 first, stack second; slot 6.
                value=(*reinterpret_cast<void* (** const*)(void*,std::int32_t,std::uint32_t,void*,void*)>(query))[6](query,kind,rule->Kind,first,second);
            }
            if(!value) value=request->Context->Source;
        }
        sources->First[i]=value;
    }
    auto* list=request->Context->Controller->System->Collection->Store->List;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        if(request->Unassigned_Only && node->Assignment) continue;
        // Original COMISS rejects only ordered values below the threshold (NaN passes).
        if(*engine::config::Game_Constants_Field<float,0x11b38>()>Get_Clamped_Progress_BW(node->Object)) continue;
        const auto source_count=static_cast<std::int32_t>(sources->size());
        const auto score_index=static_cast<std::int32_t>(candidates->size());
        Resize_Zero_Dwords_UA(scores,static_cast<std::uint64_t>(static_cast<std::int64_t>(score_index+1)));
        scores->First[score_index]=0.0f;
        if(request->Context->Source && !static_cast<std::uint8_t>(Get_Object_Gate(node->Object))) {
            auto* object=node->Object;
            void* target=nullptr;
            if(request->Mode==0) {
                auto* planet=object;
                while(planet && planet->Planet==0xff) planet=planet->Parent;
                if(!planet) {
                    auto* parent=object->Parent;
                    if(!parent) continue;
                    if(parent->Container!=0xff) {
                        auto* behavior=static_cast<Candidate_Behavior_UO*>(Candidate_Interface_UO(parent,4));
                        planet=static_cast<Candidate_Object_UO*>(gameobject::Fleet_Target(behavior,behavior->Object));
                    }
                    if(!planet) continue;
                }
                void* behavior=Candidate_Interface_UO(planet,3);
                void* grid=Candidate_Grid_UO(request);
                // signature from call site 140728c3e: rcx grid, slot 8 returns pointer-to-array.
                auto*** array=static_cast<void***>((*reinterpret_cast<void* (** const*)(void*)>(grid))[8](grid));
                if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior),planet)) continue;
                const auto id=gameobject::Planetary_Index(behavior);
                target=(*array)[id];
            } else target=Candidate_Cell_UO(Candidate_Grid_UO(request),object->Position);
            const auto mode=request->Mode;
            const std::uint32_t kind=mode==0?3+(static_cast<Candidate_Owner_Type_UO*>(request->Context->Owner_Info->Type)->Kind==4):7;
            bool valid=false; float score=0.0f;
            for(std::int32_t i=0;i<source_count;++i) {
                void* source=sources->First[i];
                // signature from call site 140728cde: rcx source, first iteration may retain rdx owner-info and r8d mode; slot 7.
                const std::uintptr_t pass_rdx=i==0 && mode==0?reinterpret_cast<std::uintptr_t>(request->Context->Owner_Info):0;
                void* query=(*reinterpret_cast<void* (** const*)(void*,std::uintptr_t,std::uint32_t)>(source))[7](source,pass_rdx,i==0?static_cast<std::uint32_t>(mode):0);
                if(query && target) {
                    // signature from call site 140728d03: rcx query, rdx target, r8d kind, r9 rule; slot 7 returns float.
                    const float distance=(*reinterpret_cast<float (** const*)(void*,void*,std::uint32_t,void*)>(query))[7](query,target,kind,request->Config->Rules.First[i]);
                    if(distance!=1e18f) { valid=true; score+=distance*distance; }
                    // signature from call site 140728d27: rcx source only, slot 13 returns float position.
                    const float* point=(*reinterpret_cast<const float* (** const*)(void*)>(sources->First[i]))[13](sources->First[i]);
                    const float x=node->Object->Position[0]-point[0],y=node->Object->Position[1]-point[1];
                    score+=x*x+y*y;
                }
            }
            if(request->Mode==0 && !valid) continue;
            if(valid) score/=static_cast<float>(source_count);
            else {
                void* source=request->Context->Source;
                // signature from call site 140728f3b: rcx source only, slot 13 returns position.
                const float* point=(*reinterpret_cast<const float* (** const*)(void*)>(source))[13](source);
                const float x=node->Object->Position[0]-point[0],y=node->Object->Position[1]-point[1]; score=x*x+y*y;
            }
            scores->First[score_index]=score;
            if(score>*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::CandidateScoreMaximum)) *engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::CandidateScoreMaximum)=score;
        }
        auto* object=node->Object;
        if(node->Assignment!=request && !request->Config->Allow_Assigned && object->Team!=0xff && object->Type && object->Type->Index!=-1) continue;
        if(object->Build!=0xff || object->Alternate!=0xff) {
            if(!object->Progress || 1.0f>Range_Fraction_Of_Global_Clamped(object->Progress)) continue;
            void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),request->Mode);
            if(mode) {
                // signature from call site 140728e3d: rcx mode, edx player id; slot 68 returns pointer.
                void* gate=(*reinterpret_cast<void* (** const*)(void*,std::int32_t)>(mode))[68](mode,request->Player_Context->Player->Id);
                if(gate && !Singleton_Gate_Check_Entry(gate)) continue;
            }
        }
        if((object->State && (object->State->First || object->State->Second)) || object->Active || object->Busy || GameObject_Has_Active_Locomotion_PF(object)) continue;
        if(leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(GameObject_Get_Effective_Type_OV(object)),0x20,request->Mode)) continue;
        if(object->Special!=0xff) {
            void* behavior=Candidate_Interface_UO(object,0x29);
            if(gameobject::Tactical_Build_Reference(behavior,node->Object) || gameobject::Tactical_Object_Reference(behavior,node->Object)) continue;
        }
        if(candidates->Last==candidates->End) Insert_Qword_And_Reset_TE(candidates,candidates->Last,&node);
        else *candidates->Last++=node;
    }
}
REIMPL_REPLACE(0x1407287a0,leaf::Collect_AI_Candidates_UO);
}

#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
namespace {
struct Combat_Object_UO;
struct Combat_Children_UO { std::uint8_t Pad[0x10]; Combat_Object_UO** Data; std::int32_t Count; std::uint8_t Pad1c[0x54]; void* Squadron; };
static_assert(offsetof(Combat_Children_UO,Data)==0x10);
static_assert(offsetof(Combat_Children_UO,Count)==0x18);
static_assert(offsetof(Combat_Children_UO,Squadron)==0x70);
struct Combat_Type_UO { std::uint8_t Pad[0x2e]; std::uint8_t Enabled; std::uint8_t Pad2f[0x1f59]; void* Render; };
static_assert(offsetof(Combat_Type_UO,Enabled)==0x2e);
static_assert(offsetof(Combat_Type_UO,Render)==0x1f88);
// 140608080: surface objects at +e0, count +e8; fleets +c8/+d0, buildings +158/+160.
struct Combat_Planet_UO { std::uint8_t Pad[0xc0]; Object_Array_UO Owners; Object_Array_UO Children; std::uint8_t Padf0[0x60]; Object_Array_UO Combatants; };
static_assert(offsetof(Combat_Planet_UO,Owners)==0xc0);
static_assert(offsetof(Combat_Planet_UO,Children)==0xd8);
static_assert(offsetof(Combat_Planet_UO,Combatants)==0x150);
static_assert(offsetof(Combat_Planet_UO,Children)+offsetof(Object_Array_UO,Objects)==0xe0);
static_assert(offsetof(Combat_Planet_UO,Children)+offsetof(Object_Array_UO,Count)==0xe8);
struct Combat_Object_UO { void** Vtable; std::uint8_t Pad8[0x30]; std::uint8_t Signals[0x20]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; Combat_Planet_UO* Planet_Data; Combat_Children_UO* Children; std::uint8_t Padc8[0x1d0]; Combat_Type_UO* Type; std::uint8_t Pad2a0[0x95]; std::uint8_t Planet,Container,Company; std::uint8_t Pad338[0x5b]; std::uint8_t Special; };
static_assert(offsetof(Combat_Object_UO,Signals)==0x38);
static_assert(offsetof(Combat_Object_UO,Owner)==0x58);
static_assert(offsetof(Combat_Object_UO,Planet_Data)==0xb8);
static_assert(offsetof(Combat_Object_UO,Children)==0xc0);
static_assert(offsetof(Combat_Object_UO,Type)==0x298);
static_assert(offsetof(Combat_Object_UO,Planet)==0x335);
static_assert(offsetof(Combat_Object_UO,Container)==0x336);
static_assert(offsetof(Combat_Object_UO,Company)==0x337);
static_assert(offsetof(Combat_Object_UO,Special)==0x393);
struct Combat_Bucket_UO { std::int32_t Id; std::uint32_t Count; std::uint8_t Pad8[0x50]; game_stl::Vector<void*> Combatants; std::uint8_t Pad70[0x48]; };
static_assert(sizeof(Combat_Bucket_UO)==0xb8);
static_assert(offsetof(Combat_Bucket_UO,Count)==4);
static_assert(offsetof(Combat_Bucket_UO,Combatants)==0x58);
struct Combat_Type_Record_UO { void* Type; std::uint8_t Pad8[0x18]; };
static_assert(sizeof(Combat_Type_Record_UO)==0x20);
struct Combat_Manager_UO { void** Vtable; std::uint8_t Enabled,Busy; std::uint8_t Pada[0x16]; std::int32_t First,First_Copy,Second,Second_Aux,Second_Copy,Owner; std::uint8_t Pad38[5]; std::uint8_t Alternate,Force; std::uint8_t Pad3f; std::int32_t Render_Owner; std::uint8_t Pad44[4]; void* Render; std::uint8_t Pad50[0x10]; Combat_Object_UO* Object; game_stl::Vector<void*> Containers; Combat_Bucket_UO Buckets[2]; std::int32_t Type_Index; std::uint8_t Pad1f4[4]; Combat_Type_Record_UO Types[1]; };
static_assert(offsetof(Combat_Manager_UO,Enabled)==8);
static_assert(offsetof(Combat_Manager_UO,Busy)==9);
static_assert(offsetof(Combat_Manager_UO,First)==0x20);
static_assert(offsetof(Combat_Manager_UO,First_Copy)==0x24);
static_assert(offsetof(Combat_Manager_UO,Second)==0x28);
static_assert(offsetof(Combat_Manager_UO,Second_Aux)==0x2c);
static_assert(offsetof(Combat_Manager_UO,Second_Copy)==0x30);
static_assert(offsetof(Combat_Manager_UO,Owner)==0x34);
static_assert(offsetof(Combat_Manager_UO,Alternate)==0x3d);
static_assert(offsetof(Combat_Manager_UO,Force)==0x3e);
static_assert(offsetof(Combat_Manager_UO,Render_Owner)==0x40);
static_assert(offsetof(Combat_Manager_UO,Render)==0x48);
static_assert(offsetof(Combat_Manager_UO,Object)==0x60);
static_assert(offsetof(Combat_Manager_UO,Containers)==0x68);
static_assert(offsetof(Combat_Manager_UO,Buckets)==0x80);
static_assert(offsetof(Combat_Manager_UO,Type_Index)==0x1f0);
static_assert(offsetof(Combat_Manager_UO,Types)==0x1f8);
struct Combat_Mode_UO { std::uint8_t Pad[0x18]; void* Players; };
static_assert(offsetof(Combat_Mode_UO,Players)==0x18);
struct Combat_Head_UO { std::uint8_t Pad[4]; std::int32_t Id; };
static_assert(offsetof(Combat_Head_UO,Id)==4);
struct Combat_Player_UO { std::uint8_t Pad[0x84]; std::int32_t Last_Kind; };
static_assert(offsetof(Combat_Player_UO,Last_Kind)==0x84);
struct Combat_Render_Entry_UO { std::uint64_t Key; Combat_Type_UO* Type; };
static_assert(offsetof(Combat_Render_Entry_UO,Type)==8);
struct Combat_Render_Group_UO { std::uint8_t Pad[0x978]; Combat_Render_Entry_UO* Entries; std::int32_t Count; };
static_assert(offsetof(Combat_Render_Group_UO,Entries)==0x978);
static_assert(offsetof(Combat_Render_Group_UO,Count)==0x980);
void Combat_Ref_UO(void* value,std::size_t slot) {
    // BaseCombatantClass/SquadronCombatantClass/CompanyCombatantClass slots 0/1:
    // 14033fb50 and 140340890 read only rcx (reference count object at +8).
    (*reinterpret_cast<void (** const*)(void*)>(value))[slot](value);
}
std::int32_t Combat_Id_UO(void* value) {
    // Combatant slot 27: 1406cb900, 1406cbbc0, 1406cc0c0; rcx only, EAX id.
    return (*reinterpret_cast<std::int32_t (** const*)(void*)>(value))[27](value);
}
bool Combat_Flag_UO(void* value,std::size_t slot) {
    // Slots 26/39/40: 1406cb910/1406cbbd0/1406cc0d0,
    // 1402457e0/14013b7d0/1406cc030, 1406cb8a0/14017dc70; rcx only, AL result.
    return (*reinterpret_cast<std::uint8_t (** const*)(void*)>(value))[slot](value)!=0;
}
std::uint32_t Add_Combat_Bucket_UO(Combat_Manager_UO* owner,void* value,unsigned references,bool filter,bool ignore_errors) {
    auto release=[&](unsigned count) { for(unsigned i=0;i<count;++i) Combat_Ref_UO(value,1); };
    if(filter && !owner->Force && !Combat_Flag_UO(value,owner->Alternate?40:39)) { release(references); return 0; }
    const auto id=Combat_Id_UO(value);
    int bucket=0;
    for(;bucket<2;++bucket) {
        if(owner->Buckets[bucket].Id==id) break;
        if(owner->Buckets[bucket].Id==-1) { owner->Buckets[bucket].Id=id; break; }
    }
    if(bucket==2) { release(references); return ignore_errors?0:0x80670001; }
    for(bucket=0;bucket<2;++bucket) if(owner->Buckets[bucket].Id==Combat_Id_UO(value)) break;
    if(bucket==2) { release(references); return 0; }
    Combat_Ref_UO(value,0);
    auto* list=&owner->Buckets[bucket].Combatants;
    for(auto* it=list->First;it!=list->Last;++it) if(*it==value) { release(references+1); return ignore_errors?0:0x80670008; }
    if(list->Last==list->End) leaf::Insert_Combatant_Vector_TB(list,list->Last,&value);
    else { *list->Last=value; Combat_Ref_UO(value,0); ++list->Last; }
    ++owner->Buckets[bucket].Count;
    release(references+1);
    return 0;
}
void* Combat_Interface_UO(Combat_Object_UO* object) {
    // signature from call sites 14060890c/b0f/eae: rcx object, edx=0x13, slot 2 returns combatant.
    return reinterpret_cast<void* (*)(void*,std::uint32_t)>(object->Vtable[2])(object,0x13);
}
std::uintptr_t Add_Combat_Child_UO(Combat_Manager_UO* owner,void* object) {
    // signature from call sites 140608380/63f: rcx manager, rdx child; r8 is vtable scratch, slot 3, EAX status.
    return reinterpret_cast<std::uintptr_t (*)(void*,void*)>(owner->Vtable[3])(owner,object);
}
}
namespace leaf {
std::uintptr_t Register_Combat_Object_UO(void* self,void* input) {
    auto* owner=static_cast<Combat_Manager_UO*>(self); auto* object=static_cast<Combat_Object_UO*>(input);
    if(!owner->Enabled) return 0x80670003;
    if(owner->Busy) return 0x80670006;
    if(!object) return 0x80004003;
    if(owner->Alternate && !object->Type->Enabled) return 0;
    if(object->Container!=0xff) {
        auto* children=object->Children;
        if(!children) return 0x80670009;
        if(owner->Alternate && children->Squadron) {
            void* storage=game_stl::Game_New(0x60);
            void* value=storage?reimpl::original<void* (*)(void*,void*)>(0x1406cba40)(storage,object):nullptr;
            if(!value) return 0x8007000e;
            Combat_Ref_UO(value,0); Combat_Ref_UO(value,0);
            const auto status=Add_Combat_Bucket_UO(owner,value,2,true,false);
            if(status) return status;
        }
        if(!children->Squadron) {
            Combat_Ref_UO(object,0);
            auto* list=&owner->Containers;
            if(list->Last==list->End) Insert_Qword_Vector_TB(list,list->Last,reinterpret_cast<const std::uint64_t*>(&object));
            else *list->Last++=object;
            for(std::int32_t i=0;i<children->Count;++i) {
                const auto status=Add_Combat_Child_UO(owner,children->Data[i]);
                if(static_cast<std::int32_t>(status)<0) return status;
            }
        }
        return 0;
    }
    if(object->Planet==0xff) {
        if(object->Company!=0xff && !owner->Alternate) {
            void* storage=game_stl::Game_New(0x68);
            void* value=storage?reimpl::original<void* (*)(void*,void*)>(0x1406cbee0)(storage,object):nullptr;
            if(!value) return 0x8007000e;
            Combat_Ref_UO(value,0); Combat_Ref_UO(value,0);
            return Add_Combat_Bucket_UO(owner,value,2,true,false);
        }
        if(object->Company==0xff && object->Special==0xff) return 0x80070057;
        if(!owner->Alternate) return 0;
        void* value=Combat_Interface_UO(object);
        if(!value) return 0x80004003;
        Combat_Ref_UO(value,0);
        return Add_Combat_Bucket_UO(owner,value,1,true,false);
    }
    void* storage=game_stl::Game_New(0x68);
    void* value=storage?Construct_Base_Combatant_CX(storage,object,owner->Alternate==0):nullptr;
    if(!value) return 0x8007000e;
    Combat_Ref_UO(value,0);
    auto finish=[&](std::uint32_t status)->std::uintptr_t { Combat_Ref_UO(value,1); return status; };
    if(Combat_Flag_UO(value,26)) {
        Combat_Ref_UO(value,0);
        const auto status=Add_Combat_Bucket_UO(owner,value,1,true,false);
        if(status) return finish(status);
    }
    auto* planet=object->Planet_Data;
    if(!planet) return finish(0x80670007);
    if(owner->Object!=object) { if(owner->Object) Combat_Ref_UO(owner->Object,1); owner->Object=object; Combat_Ref_UO(object,0); }
    owner->Types[owner->Type_Index].Type=owner->Object->Type;
    if(owner->Alternate) {
        owner->Owner=object->Owner;
        auto first=reimpl::original<std::int32_t (*)(void*)>(0x1404b8120)(planet);
        if(!owner->First || (first>0 && first<owner->First)) { owner->First=first; owner->First_Copy=first; }
        std::int32_t auxiliary;
        auto second=reimpl::original<std::int32_t (*)(void*,std::int32_t*)>(0x1404b80c0)(planet,&auxiliary);
        if(!owner->Second || (second>0 && second<owner->Second)) { owner->Second=second; owner->Second_Copy=second; owner->Second_Aux=auxiliary; }
        return finish(0);
    }
    void* generator=engine::signals::Get_Dispatcher(); Dispatch_Optional_Signal_UB(generator,object->Signals,0x13,0);
    if(reinterpret_cast<std::uintptr_t>(planet)==static_cast<std::uintptr_t>(-0xd8)) return finish(0x80004005);
    for(std::int32_t i=0;i<planet->Children.Count;++i) {
        const auto status=static_cast<std::uint32_t>(Add_Combat_Child_UO(owner,planet->Children.Objects[i]));
        if(static_cast<std::int32_t>(status)<0) return finish(status);
    }
    auto* mode=static_cast<Combat_Mode_UO*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* head=static_cast<Combat_Head_UO*>(Get_Head_If_Count_Entry(mode->Players));
    if(!head) return finish(0x80004005);
    if(reinterpret_cast<std::uintptr_t>(planet)!=static_cast<std::uintptr_t>(-0xc0)) {
        for(std::int32_t i=0;i<planet->Owners.Count;++i) {
            auto* parent=static_cast<Combat_Object_UO*>(planet->Owners.Objects[i]);
            if(!parent || parent->Owner!=head->Id) continue;
            auto* children=parent->Children;
            if(children) for(std::int32_t j=0;j<children->Count;++j) {
                auto* child=children->Data[j]; if(!child) continue;
                auto* player=static_cast<Combat_Player_UO*>(::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),parent->Owner));
                const auto last=player->Last_Kind;
                if(last>=0) {
                    for(std::int32_t kind=0;kind<=last;++kind) {
                        const auto groups=static_cast<std::int32_t>(reimpl::original<std::int64_t (*)(void*,std::uint32_t)>(0x140373fd0)(child->Type,static_cast<std::uint32_t>(kind)));
                        for(std::int32_t k=0;k<groups;++k) {
                            auto* group=static_cast<Combat_Render_Group_UO*>(reimpl::original<void* (*)(void*,std::uint32_t,std::int32_t)>(0x140373ee0)(child->Type,static_cast<std::uint32_t>(kind),k));
                            if(group) {
                                const auto entries=group->Count;
                                for(std::int32_t n=0;n<entries;++n) if(group->Entries[n].Type->Render) { owner->Render=group->Entries[n].Type->Render; break; }
                                if(owner->Render) break;
                            }
                        }
                        if(owner->Render) break;
                    }
                }
                auto* nested=child->Children;
                if(nested) {
                    const auto nested_count=nested->Count;
                    for(std::int32_t k=0;k<nested_count;++k) {
                        auto* item=nested->Data[k];
                        if(item && item->Type->Render) { owner->Render=item->Type->Render; break; }
                    }
                }
                if(owner->Render) break;
            }
            if(owner->Render) break;
        }
    }
    if(owner->Render) owner->Render_Owner=head->Id;
    for(std::int32_t i=0;i<planet->Combatants.Count;++i) {
        auto* child=static_cast<Combat_Object_UO*>(planet->Combatants.Objects[i]);
        if(!child) continue;
        void* combatant=Combat_Interface_UO(child); if(!combatant) continue;
        Combat_Ref_UO(combatant,0); Add_Combat_Bucket_UO(owner,combatant,1,false,true);
    }
    return finish(0);
}
REIMPL_REPLACE(0x140608080,leaf::Register_Combat_Object_UO);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c4e0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Type_Record_Match_UO(self,context,const_cast<double*>(output)))!=0;}
}
