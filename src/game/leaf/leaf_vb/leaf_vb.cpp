#include "game/ai/player_restore.hpp"
#include "game/ai/perception_lifetime.hpp"
#include <stdexcept>
#include "game/ai/perception_load_state.hpp"
#include "game/modes/planet_connections.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/main_options.hpp"
#include "game/ui/enhancements.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/maps/catalog.hpp"
#include "game/config/game_constants.hpp"
#include "game/io/file_class.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/audio/fixed_bank.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>

namespace {
// Original field names unknown. GameObject receiver fields follow the loads
// in the assigned routines. Evaluator layouts below belong to the perceptual
// evaluator classes named in virtual_methods.tsv (slot 9).
struct Object_VB {
    void** Vtable;
    std::uint8_t Pad08[0x30];
    std::uint8_t Signals[0x20];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x1c];
    float Position[3];
    std::uint8_t Pad84[0x31c];
    std::uint8_t Flags;
};
static_assert(offsetof(Object_VB, Vtable)==0);
static_assert(offsetof(Object_VB, Signals)==0x38);
static_assert(offsetof(Object_VB, Owner)==0x58);
static_assert(offsetof(Object_VB, Position)==0x78);
static_assert(offsetof(Object_VB, Flags)==0x3a0);
struct Player_VB { std::uint8_t Pad[0x478]; std::uint32_t Value; };
static_assert(offsetof(Player_VB, Value)==0x478);
// PlanetPerceptualEvaluatorClass; also the common prefix of the tactical
// and unit/structure perceptual evaluators.
struct Evaluator_VB {
    std::uint8_t Pad[0x88];
    std::uint8_t Listener[0x10];
    Object_VB* Object;
    std::uint8_t PadA0[8];
    void* ChildA8;
    void* ChildB0;
    void* ChildB8;
    DynamicVectorClass<Object_VB*> Objects;
};
static_assert(offsetof(Evaluator_VB, Listener)==0x88);
static_assert(offsetof(Evaluator_VB, Object)==0x98);
static_assert(offsetof(Evaluator_VB, ChildA8)==0xa8);
static_assert(offsetof(Evaluator_VB, ChildB0)==0xb0);
static_assert(offsetof(Evaluator_VB, ChildB8)==0xb8);
static_assert(offsetof(Evaluator_VB, Objects)==0xc0);
// PlanetForcePerceptualEvaluatorClass and its enemy/friendly subclasses.
struct Nearby_Evaluator_VB {
    std::uint8_t Pad[0x88]; std::uint8_t Listener[0x10]; Object_VB* Object;
    std::uint8_t PadA0[8]; DynamicVectorClass<Object_VB*> Objects;
};
static_assert(offsetof(Nearby_Evaluator_VB, Listener)==0x88);
static_assert(offsetof(Nearby_Evaluator_VB, Object)==0x98);
static_assert(offsetof(Nearby_Evaluator_VB, Objects)==0xa8);
struct Child_Manager_VB { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Child_Manager_VB, Objects)==0x18);
struct Owner_Id_VB { std::uint32_t Unknown; std::int32_t Id; };
static_assert(offsetof(Owner_Id_VB, Id)==4);
// SpaceMovementCoordinatorClass: vector bounds read by slot 4.
struct Movement_Owner_VB { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Movement_Owner_VB, First)==0x10);
static_assert(offsetof(Movement_Owner_VB, Last)==0x18);

void Change_Signal_VB(Object_VB* object, void* listener, std::int32_t key, bool attach) {
    void* generator=object ? object->Signals : nullptr;
    void* manager=statics::Signal_Generator();
    if(attach) leaf::Attach_Signal_If_Present_QP(manager,generator,listener,key);
    else leaf::Find_Dword_Key_Or_Return_Self_JZ(manager,generator,listener,static_cast<std::uint32_t>(key));
}
void Set_Player_Value_VB(void* destination, void* player) {
    engine::ai::Set_Root_Lookup_Id(destination,static_cast<Player_VB*>(player)->Value);
}
void Fill_Nearby_VB(Object_VB*& object, DynamicVectorClass<Object_VB*>& output, bool exclude_self) {
    float origin[3]={0.0f,0.0f,0.0f};
    auto* child=static_cast<Child_Manager_VB*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* candidates=static_cast<DynamicVectorClass<Object_VB*>*>(leaf::Filter_Objects_KX(child->Objects,3,-1,-1,origin,0.0f,0x7fffffff,-1));
    // signature from call site: 0x1406de0bb / 0x140661fa5, rcx=object,
    // edx=3; r8 contains only the vtable scratch. RAX is the queried interface.
    using Query=void*(*)(void*,std::uint32_t);
    void* context=reinterpret_cast<Query>(object->Vtable[2])(object,3);
    for(std::int32_t i=0;i<candidates->ActiveCount;++i) {
        Object_VB* other=candidates->Vector[i];
        if(exclude_self && other==object) continue;
        const float x=other->Position[0]-object->Position[0];
        const float y=other->Position[1]-object->Position[1];
        const float z=other->Position[2]-object->Position[2];
        const float distance=foundation::Square_Root((x*x+y*y)+z*z);
        if(!(*engine::config::Game_Constants_Field<float,0x108>()>=distance) &&
           !engine::modes::Planet_Connection_Contains(context,object,other)) continue;
        const auto capacity=output.VectorMax;
        if(output.ActiveCount>=capacity) {
            const std::int32_t grow=capacity/10<10 ? 10 : capacity/10;
            leaf::Resize_Pointer_Vector_BV(&output,static_cast<std::uint32_t>(capacity+grow),0,1);
        }
        output.Vector[output.ActiveCount]=other;
        ++output.ActiveCount;
    }
}
// Explicit heap string construction matches the original capacity 31 temporaries.
game_stl::String Heap_Text_VB(const char* text) {
    game_stl::String result;
    result.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    result.Size=std::strlen(text); result.Capacity=0x1f;
    std::memcpy(result.Pointer,text,result.Size+1);
    return result;
}
void* UI_Manager_VB() { return engine::ui::Primary_GUI_Field<void,0>(); }
void Close_Button_VB(std::int32_t id) {
    auto text=Heap_Text_VB("IDC_DIALOG_CLOSE_BUTTON");
    leaf::Set_Gadget_Visible_NY(UI_Manager_VB(),id,reinterpret_cast<const std::string*>(&text),0);
    game_stl::Tidy(&text);
}
void Disable_Control_VB(std::int32_t id,const char* name) {
    auto text=Heap_Text_VB(name);
    leaf::Invoke_Named_Control_Slot12_RD(UI_Manager_VB(),id,reinterpret_cast<const std::string*>(&text));
    game_stl::Tidy(&text);
}
}
namespace leaf {
bool Resolve_Enum_Thunk_VB(void* self,const void* text,std::uint32_t* value) {
    return Resolve_Enum_Name_UY(self,text,value);
}
REIMPL_REPLACE(0x1401dc260,leaf::Resolve_Enum_Thunk_VB);

void Remove_Inactive_Movement_Target_VB(void* self,void* target) {
    if(!target) return;
    auto* object=static_cast<Object_VB*>(target);
    if(!(object->Flags&2)) {
        // signature from call site 0x1405d515d: rcx=target, edx=1, RAX read.
        void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(target,1);
        if(behavior) {
            // signature from call site 0x1405d516b: rcx=behavior; rdx is vtable scratch, AL tested.
            auto** table=*static_cast<void***>(behavior);
            if(reinterpret_cast<bool(*)(void*)>(table[86])(behavior)) return;
        }
    }
    Remove_Movement_Target_UY(self,target);
    auto* owner=static_cast<Movement_Owner_VB*>(self);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Last-owner->First);++i)
        Reconcile_Own_Path_SO(owner->First[i],target);
}
REIMPL_REPLACE(0x1405d5130,leaf::Remove_Inactive_Movement_Target_VB);

void Set_Linked_Evaluator_Object_VB(void* self,void* next) {
    auto* owner=static_cast<Evaluator_VB*>(self);
    if(next==owner->Object) return;
    if(owner->Object) {
        Change_Signal_VB(owner->Object,owner->Listener,0xe,false);
        Change_Signal_VB(owner->Object,owner->Listener,0x1a,false);
    }
    Set_Evaluator_Object_UW(self,next);
    if(owner->Object) {
        Change_Signal_VB(owner->Object,owner->Listener,0xe,true);
        Change_Signal_VB(owner->Object,owner->Listener,0x1a,true);
    }
    if(owner->ChildA8) engine::ai::Set_Location_Target(owner->ChildA8,next);
    if(next && owner->ChildB0)
        Set_Player_Value_VB(owner->ChildB0,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Object_VB*>(next)->Owner));
}
REIMPL_REPLACE(0x140731f80,leaf::Set_Linked_Evaluator_Object_VB);

void Set_Nearby_Evaluator_Object_VB(void* self,void* next) {
    auto* owner=static_cast<Nearby_Evaluator_VB*>(self);
    if(next==owner->Object) return;
    if(owner->Object) {
        Change_Signal_VB(owner->Object,owner->Listener,0xe,false);
        foundation::free_dynamic_vector_storage(&owner->Objects);
    }
    Set_Evaluator_Object_UW(self,next);
    if(owner->Object) {
        Change_Signal_VB(owner->Object,owner->Listener,0xe,true);
        Fill_Nearby_VB(owner->Object,owner->Objects,false);
    }
}
REIMPL_REPLACE(0x1406ddfb0,leaf::Set_Nearby_Evaluator_Object_VB);

void Set_Nearby_Child_Evaluators_VB(void* self,void* next) {
    auto* owner=static_cast<Evaluator_VB*>(self);
    if(next==owner->Object) return;
    if(owner->Object) {
        for(const auto key:{0xe,0x1a,0x12,0x14}) Change_Signal_VB(owner->Object,owner->Listener,key,false);
        foundation::free_dynamic_vector_storage(&owner->Objects);
    }
    Set_Evaluator_Object_UW(self,next);
    if(owner->Object) {
        for(const auto key:{0xe,0x1a,0x12,0x14}) Change_Signal_VB(owner->Object,owner->Listener,key,true);
        Fill_Nearby_VB(owner->Object,owner->Objects,true);
    }
    // signature from call sites 0x1406620de and 0x1406620f7: rcx=child,
    // rdx=current object; return ignored (slot 9).
    if(owner->ChildA8) reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(owner->ChildA8))[9])(owner->ChildA8,owner->Object);
    if(owner->ChildB0) reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(owner->ChildB0))[9])(owner->ChildB0,owner->Object);
    if(owner->ChildB8) {
        auto* id=static_cast<Owner_Id_VB*>(Get_Cached_Owner_Value_KR(owner->Object));
        Set_Player_Value_VB(owner->ChildB8,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id->Id));
    }
}
REIMPL_REPLACE(0x140661da0,leaf::Set_Nearby_Child_Evaluators_VB);

// Callback initializers; the body reads no incoming argument registers.
void Initialize_Skirmish_Options_VB() {
    auto* ready=reimpl::at<std::uint8_t>(0x140a6222c);
    if(*ready==1) return;
    auto text=Heap_Text_VB("IDD_SKIRMISH_OPTIONS_DIALOG");
    *reimpl::at<std::uint32_t>(0x140a11e20)=Create_Named_Dialog_UZ(UI_Manager_VB(),&text,reimpl::at<void>(0x1400f1070),0,1,1.0f,1);
    game_stl::Tidy(&text);
    Close_Button_VB(*reimpl::at<std::int32_t>(0x140a11e20));
    *ready=1;
}
REIMPL_REPLACE(0x1400f0e90,leaf::Initialize_Skirmish_Options_VB);

void Initialize_Options_Dialog_VB() {
    auto* ready=&engine::ui::Main_Options().Active;
    auto* id=&engine::ui::Main_Options().Id;
    if(*ready==1 && engine::ui::Find_Visible_Dialog_By_Id(UI_Manager_VB(),*id)) return;
    const bool main=*engine::modes::Manager_Field<void*,0x38>()==nullptr || *engine::modes::Manager_Field<std::uint8_t,0x1e4>()!=0;
    auto text=Heap_Text_VB(main ? "IDD_MAIN_OPTIONS_DIALOG" : "IDD_IN_GAME_OPTIONS_DIALOG");
    *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(UI_Manager_VB(),&text,reinterpret_cast<void*>(&leaf::Handle_Main_Options_ABI),main ? 2u:0u,1,1.0f,1));
    game_stl::Tidy(&text);
    Close_Button_VB(*id);
    if(!*audio::Primary_Audio_Field<std::uint8_t,0x0>()) {
        Disable_Control_VB(*id,main ? "IDC_MAIN_OPTIONS_AUDIO" : "IDC_IN_GAME_OPTIONS_AUDIO");
    }
    // Network settings still require original-image state and callbacks.
    Disable_Control_VB(*id,main ? "IDC_MAIN_OPTIONS_NETWORK" : "IDC_IN_GAME_OPTIONS_NETWORK");
    const std::string button(engine::ui::enhancements::ButtonName);
    if (engine::ui::Find_Named_Control(UI_Manager_VB(), *id, &button)) {
        game_stl::WString caption{};
        caption.Capacity = 7;
        Assign_Wide_Text_TC(&caption, L"Enhancements", 12);
        Set_Gadget_Text_NY(UI_Manager_VB(), *id, &button, &caption);
        game_stl::Tidy(&caption);
    }
    text=Heap_Text_VB("IDC_MENU_PETRO_LOGO");
    leaf::Take_Value_90_And_Mark_Q(UI_Manager_VB(),*id,reinterpret_cast<const std::string*>(&text));
    game_stl::Tidy(&text);
    *ready=1;
}
REIMPL_REPLACE(0x1400d3090,leaf::Initialize_Options_Dialog_VB);
}

namespace {
// Earlier fork previews wrote zero for the ship kind. Recognize only a
// space perception record with the ship-specific children and object links.
// A separate reader leaves the real reader's nesting and fixups untouched.
bool Legacy_Ship_Payload(ChunkReaderClass& probe,std::uint32_t bytes) {
    if(!probe.Open_Chunk()||probe.Cur_Chunk_Id()!=0x10004||probe.Cur_Chunk_Length()+8!=bytes)return false;
    bool engines=false,hardpoints=false,links=false;
    while(probe.Open_Chunk()){
        if(probe.Cur_Chunk_Id()==0){
            if(!probe.Open_Chunk()||probe.Cur_Chunk_Id()!=2||!probe.Open_Micro_Chunk()||
               probe.Cur_Micro_Chunk_Id()!=0)return false;
            std::string name;
            if(!probe.Read_String(&name,nullptr)||!probe.Close_Micro_Chunk()||!probe.Close_Chunk())return false;
            engines|=name=="AreEnginesOnline";
            hardpoints|=name=="HardPointHealth";
        }else if(probe.Cur_Chunk_Id()==0x10000){
            if(links||probe.Cur_Chunk_Length()!=20)return false;
            for(unsigned field=0;field<2;++field){
                if(!probe.Open_Micro_Chunk()||probe.Cur_Micro_Chunk_Id()!=field||
                   probe.Cur_Micro_Chunk_Length()!=8||!probe.Close_Micro_Chunk())return false;
            }
            links=true;
        }
        if(!probe.Close_Chunk())return false;
    }
    return engines&&hardpoints&&links&&static_cast<std::uint32_t>(probe.Counters[0])==probe.Cur_Chunk_Length();
}
bool Legacy_Ship(void* owner,ChunkReaderClass& reader){
    if(!engine::ai::Is_Space_Perception(owner)||reader.Depth<=0)return false;
    const auto position=reader.File->Tell();
    if(position==UINT32_MAX)return false;
    ChunkReaderClass probe(reader.File);
    const bool ship=Legacy_Ship_Payload(probe,reader.Cur_Chunk_Length()-reader.Counters[reader.Depth-1]);
    if(static_cast<std::uint32_t>(reader.File->Seek(position,FILE_SEEK_SET))!=position)
        throw std::runtime_error("Cannot return to space evaluator data");
    return ship;
}
struct Saved_Evaluator_VB {
    std::uint64_t Reference;
    game_stl::String Name;
    std::uint8_t Flag;
    std::uint8_t Pad[7];
};
static_assert(sizeof(Saved_Evaluator_VB)==0x30);
static_assert(offsetof(Saved_Evaluator_VB,Reference)==0);
static_assert(offsetof(Saved_Evaluator_VB,Name)==8);
static_assert(offsetof(Saved_Evaluator_VB,Flag)==0x28);
struct System_VB { std::uint8_t Pad[0xb8]; Saved_Evaluator_VB* Records; };
static_assert(offsetof(System_VB,Records)==0xb8);
}
namespace leaf {
std::uint8_t Load_Evaluator_System_Chunk_VB(void* self,void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto* owner=static_cast<System_VB*>(self);
    std::uint8_t ok=1;
    switch(reader->Cur_Chunk_Id()) {
    case 0x10001:
        return static_cast<std::uint8_t>(Load_Saved_Enum_References_UV(self,input)&1);
    case 0x10002: {
        ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Open_Chunk()));
        ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Open_Micro_Chunk()));
        std::uint32_t kind=0;
        const bool typed=reader->Cur_Micro_Chunk_Id()==0&&reader->Cur_Micro_Chunk_Length()==4&&
                         reader->Read(&kind,4,nullptr);
        ok&=static_cast<std::uint8_t>(typed);
        ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Close_Micro_Chunk()));
        ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Close_Chunk()));
        if(!ok)return 0;
        if(kind==0&&Legacy_Ship(self,*reader))kind=5;
        auto** staged=engine::ai::Player_Restore::Reserve_Evaluator(self);
        void* evaluator=Create_Evaluator_By_Kind_PB(kind,self);
        if(staged) *staged=evaluator;
        if(!evaluator) return 0;
        ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Open_Chunk()));
        ok=static_cast<std::uint8_t>(ok & PerceptualEvaluator_Load_Chunks_NS(evaluator,input));
        return static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Close_Chunk()));
    }
    case 0x10007: {
        const auto index=engine::ai::Perception_Record_Index(self);
        while(reader->Open_Micro_Chunk()) {
            const auto id=reader->Cur_Micro_Chunk_Id();
            if(id==3) {
                auto* record=&owner->Records[index];
                reader->Read_String(reinterpret_cast<std::string*>(&record->Name),nullptr);
            } else if(id==4) {
                auto* record=&owner->Records[index];
                ok=static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(reader->Read(&record->Reference,8,nullptr)));
                if(record->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(record),record->Reference,0,0);
            } else if(id==5) {
                auto* record=&owner->Records[index];
                reader->Read(&record->Flag,1,nullptr);
            } else ok=0;
            reader->Close_Micro_Chunk();
        }
        engine::ai::Advance_Perception_Record(self);
        return ok;
    }
    case 0x10008: {
        std::int32_t count=0;
        while(reader->Open_Micro_Chunk()) {
            if(reader->Cur_Micro_Chunk_Id()==6) reader->Read(&count,4,nullptr);
            else ok=0;
            reader->Close_Micro_Chunk();
        }
        if(count<0) return 0;
        Resize_Key_String_SU(&owner->Records,static_cast<std::uint64_t>(count));
        engine::ai::Begin_Perception_Records(self,static_cast<std::uint32_t>(count));
        return ok;
    }
    default: return static_cast<std::uint8_t>(ServicedAISystemClass_Load(self,input)&1);
    }
}
REIMPL_REPLACE(0x1404df230,leaf::Load_Evaluator_System_Chunk_VB);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
namespace {
struct Tech_Faction_VB { std::uint8_t Pad[0x2698]; game_stl::String Dialog; };
static_assert(offsetof(Tech_Faction_VB,Dialog)==0x2698);
struct Tech_Player_VB { std::uint8_t Pad[0x68]; Tech_Faction_VB* Faction; };
static_assert(offsetof(Tech_Player_VB,Faction)==0x68);
struct Mode_VB { void** Vtable; std::uint32_t Unknown; std::int32_t Kind; };
static_assert(offsetof(Mode_VB,Vtable)==0);
static_assert(offsetof(Mode_VB,Kind)==0xc);
game_stl::String Assign_Text_VB(const char* text,std::uint64_t size) {
    game_stl::String result;
    result.Pointer=nullptr; result.Size=0; result.Capacity=15;
    leaf::Assign_String_TA(&result,text,size);
    return result;
}
void Set_Control_Mode_VB(std::int32_t id,const char* name,std::int32_t mode,bool assign) {
    auto text=assign ? Assign_Text_VB(name,std::strlen(name)) : Heap_Text_VB(name);
    engine::ui::Set_Named_Listbox_Visible_Count(UI_Manager_VB(),id,reinterpret_cast<std::string*>(&text),mode);
    game_stl::Tidy(&text);
}
void Check_Control_VB(std::int32_t id,const char* name) {
    auto text=Assign_Text_VB(name,std::strlen(name));
    leaf::Dispatch_Gadget_Flag21_BS(UI_Manager_VB(),id,reinterpret_cast<const std::string*>(&text),1);
    game_stl::Tidy(&text);
}
}
namespace leaf {
void Initialize_Tech_Tree_Dialog_VB() {
    if(engine::ui::Tech_Tree().Active==1) return;
    auto* mode=*engine::modes::Manager_Field<Mode_VB*,0x38>();
    if(!mode) return;
    auto* player=static_cast<Tech_Player_VB*>(Current_Pointer(::players::Primary_Field<void>()));
    game_stl::String dialog;
    leaf::Copy_String_Construct(&dialog,&player->Faction->Dialog);
    if(engine::ui::Tech_Tree().Space) {
        if(dialog.Capacity-dialog.Size<6) {
            leaf::Grow_String_Append_SW(&dialog,6,0,"_SPACE",6);
        } else {
            const auto old=dialog.Size; dialog.Size+=6;
            char* data=dialog.Capacity>=16 ? dialog.Pointer : dialog.Buffer;
            std::memcpy(data+old,"_SPACE",6); data[old+6]=0;
        }
    }
    auto text=Assign_Text_VB(dialog.c_str(),std::strlen(dialog.c_str()));
    auto* id=&engine::ui::Tech_Tree().Dialog;
    *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(UI_Manager_VB(),&text,reinterpret_cast<void*>(&leaf::Dispatch_Tech_Dialog_Event_AAI),0,1,1.0f,1));
    game_stl::Tidy(&text);
    if(*id<0) {
        text=Heap_Text_VB(engine::ui::Tech_Tree().Space ? "IDD_TECH_TREE_REBEL_SPACE" : "IDD_TECH_TREE_REBEL");
        *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(UI_Manager_VB(),&text,reinterpret_cast<void*>(&leaf::Dispatch_Tech_Dialog_Event_AAI),0,1,1.0f,1));
        game_stl::Tidy(&text);
    }
    Close_Button_VB(*id);
    engine::ui::Tech_Tree().Active=1;
    *engine::ui::Panel_Phase_Field<std::int32_t>()=2;
    for(const char* name:{"IDC_DROID_LOG_RADIO","IDC_DATA_CHART_RADIO","IDC_TECH_TREE_RADIO","IDC_SUMMARY_SCREEN_RADIO"}) Set_Control_Mode_VB(*id,name,1,false);
    Check_Control_VB(*id,"IDC_TECH_TREE_RADIO");
    Set_Control_Mode_VB(*id,"IDC_TECH_TREE_LAND",2,true);
    Set_Control_Mode_VB(*id,"IDC_TECH_TREE_SPACE",2,true);
    Check_Control_VB(*id,engine::ui::Tech_Tree().Space ? "IDC_TECH_TREE_SPACE" : "IDC_TECH_TREE_LAND");
    // signature from call site 0x14011e2d3: rcx=the saved mode object,
    // no other argument defined after the prior call; AL is tested (slot 31).
    const bool enabled=reinterpret_cast<bool(*)(void*)>(mode->Vtable[31])(mode);
    for(const char* name:{"IDC_DROID_LOG_RADIO","IDC_DATA_CHART_RADIO","IDC_TECH_TREE_RADIO","IDC_SUMMARY_SCREEN_RADIO"}) {
        text=Assign_Text_VB(name,std::strlen(name));
        if(enabled) Named_Control_Slot11_RA(UI_Manager_VB(),*id,reinterpret_cast<const std::string*>(&text));
        else Invoke_Named_Control_Slot12_RD(UI_Manager_VB(),*id,reinterpret_cast<const std::string*>(&text));
        game_stl::Tidy(&text);
    }
    Setup_Tech_Tree_UF();
    if((*engine::modes::Manager_Field<Mode_VB*,0x38>())->Kind==0 && !*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;
    }
    game_stl::Tidy(&dialog);
}
REIMPL_REPLACE(0x14011da90,leaf::Initialize_Tech_Tree_Dialog_VB);
}

#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include <windows.h>
#include <limits>
namespace {
// Map-header array record: constructor writes at 0x14047ce70..0x14047cf08.
struct Map_Record_VB {
    game_stl::String Filename;
    game_stl::WString Names[4];
    std::uint64_t TypeFlags;
    std::uint32_t PlayerMask;
    std::uint32_t Players;
    std::uint32_t Version;
    std::uint8_t HasData;
    std::uint8_t Early;
    std::uint8_t PadB6[2];
    std::uint64_t ValuesB8;
    std::uint32_t ValueC0;
    std::uint8_t PadC4[4];
    DynamicVectorClass<std::uint64_t> Points;
    void* Data;
    std::uint32_t DataSize;
    std::uint8_t PadEC[4];
};
static_assert(sizeof(Map_Record_VB)==0xf0);
static_assert(offsetof(Map_Record_VB,Filename)==0);
static_assert(offsetof(Map_Record_VB,Names)==0x20);
static_assert(offsetof(Map_Record_VB,TypeFlags)==0xa0);
static_assert(offsetof(Map_Record_VB,PlayerMask)==0xa8);
static_assert(offsetof(Map_Record_VB,Players)==0xac);
static_assert(offsetof(Map_Record_VB,Version)==0xb0);
static_assert(offsetof(Map_Record_VB,HasData)==0xb4);
static_assert(offsetof(Map_Record_VB,Early)==0xb5);
static_assert(offsetof(Map_Record_VB,ValuesB8)==0xb8);
static_assert(offsetof(Map_Record_VB,ValueC0)==0xc0);
static_assert(offsetof(Map_Record_VB,Points)==0xc8);
static_assert(offsetof(Map_Record_VB,Data)==0xe0);
static_assert(offsetof(Map_Record_VB,DataSize)==0xe8);
struct Map_Manager_VB { Map_Record_VB* Maps; std::int32_t Count; };
static_assert(offsetof(Map_Manager_VB,Maps)==0);
static_assert(offsetof(Map_Manager_VB,Count)==8);
game_stl::String Copy_Text_VB(const game_stl::String& source) {
    game_stl::String result;
    result.Pointer=nullptr; result.Size=0; result.Capacity=0;
    const auto size=source.Size;
    const char* data=source.c_str();
    if(size<16) { std::memcpy(result.Buffer,data,16); result.Capacity=15; }
    else {
        const auto capacity=(size|15)>0x7fffffffffffffffULL ? 0x7fffffffffffffffULL : (size|15);
        result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        std::memcpy(result.Pointer,data,size+1); result.Capacity=capacity;
    }
    result.Size=size; return result;
}
void Free_String_Array_VB(DynamicVectorClass<game_stl::String>& array) {
    if(!array.Vector) return;
    if(array.IsAllocated) { HeapFree(GetProcessHeap(),0,array.Vector); return; }
    auto* cookie=reinterpret_cast<std::uint64_t*>(array.Vector)-1;
    const auto count=*cookie;
    for(auto i=count;i;--i) game_stl::Tidy(&array.Vector[i-1]);
    reimpl::original<void(*)(void*,std::uint64_t)>(0x140769ca4)(cookie,count*0x20+8);
}
void Construct_Map_VB(Map_Record_VB& record) {
    record.Filename.Pointer=nullptr; record.Filename.Size=0; record.Filename.Capacity=15; record.Filename.Buffer[0]=0;
    for(auto& name:record.Names) { name.Pointer=nullptr;name.Size=0;name.Capacity=7; }
    record.TypeFlags=~std::uint64_t{0}; record.PlayerMask=0xffffffff;
    record.Players=0; record.Version=0; record.HasData=0; record.Early=0;
    record.ValuesB8=0; record.ValueC0=0;
    // RTTI: DynamicVectorClass<Vector2>, verified with rtti.py.
    reimpl::use_original_vtable(&record.Points,0x1407ff920);
    record.Points.Vector=nullptr; record.Points.ActiveCount=0;
    record.Points.VectorMax=0; record.Points.IsAllocated=0;
    record.Data=nullptr; record.DataSize=0;
}
}
namespace leaf {
void Enumerate_Map_Headers_VB(void* self) {
    engine::maps::Enumerate(*static_cast<engine::maps::Catalog*>(self));
}
REIMPL_REPLACE(0x14047cb40,leaf::Enumerate_Map_Headers_VB);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
namespace {
struct Faction_VB { std::uint8_t Pad[0x138]; game_stl::String TechTexture; };
static_assert(offsetof(Faction_VB,TechTexture)==0x138);
struct Market_Object_VB { std::uint8_t Pad[0x50]; Faction_VB* Faction; };
static_assert(offsetof(Market_Object_VB,Faction)==0x50);
struct Market_Offer_VB { Market_Object_VB* Object; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Pad[3]; };
static_assert(sizeof(Market_Offer_VB)==16);
static_assert(offsetof(Market_Offer_VB,Object)==0);
static_assert(offsetof(Market_Offer_VB,Value)==8);
static_assert(offsetof(Market_Offer_VB,Flag)==12);
struct Market_Owner_VB {
    std::uint8_t Pad[0x28e0]; void* Block28E0;
    game_stl::Vector<Market_Offer_VB> Offers;
    float Scalar; std::uint32_t Index; void* Active;
    std::uint8_t Pad2910[0x20]; void* Block2930;
    std::uint8_t Pad2938[0xfc]; std::uint8_t Flag2A34;
    std::uint8_t Pad2A35[0xd3]; std::uint8_t Flag2B08;
    std::uint8_t Pad2B09[0x4f]; std::uint8_t Flag2B58;
    std::uint8_t Pad2B59[0x17]; std::uint8_t Flag2B70;
};
static_assert(offsetof(Market_Owner_VB,Block28E0)==0x28e0);
static_assert(offsetof(Market_Owner_VB,Offers)==0x28e8);
static_assert(offsetof(Market_Owner_VB,Scalar)==0x2900);
static_assert(offsetof(Market_Owner_VB,Index)==0x2904);
static_assert(offsetof(Market_Owner_VB,Active)==0x2908);
static_assert(offsetof(Market_Owner_VB,Block2930)==0x2930);
static_assert(offsetof(Market_Owner_VB,Flag2A34)==0x2a34);
static_assert(offsetof(Market_Owner_VB,Flag2B08)==0x2b08);
static_assert(offsetof(Market_Owner_VB,Flag2B58)==0x2b58);
static_assert(offsetof(Market_Owner_VB,Flag2B70)==0x2b70);
struct Market_Type_VB { std::uint8_t Pad[0x140]; game_stl::WString Name; };
static_assert(offsetof(Market_Type_VB,Name)==0x140);
struct Market_Active_VB { std::uint8_t Pad[0x298]; Market_Type_VB* Type; };
static_assert(offsetof(Market_Active_VB,Type)==0x298);
struct Story_Mode_VB { std::uint8_t Pad[0xa0]; std::uint8_t Story; };
static_assert(offsetof(Story_Mode_VB,Story)==0xa0);
void* Market_Control_VB(std::int32_t id) {
    return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
}
void Control_Flag_VB(void* control,std::size_t slot) {
    reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(control))[slot])(control,0);
}
void Control_Text_VB(void* control,game_stl::WString& text) {
    // signature from call sites 0x1403c6919, 0x1403c6a09, 0x1403c6c8f,
    // 0x1403c6d1f, 0x1403c6daf: rcx=control, rdx=text, r8b=1, r9d=0.
    reinterpret_cast<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>((*static_cast<void***>(control))[41])(control,&text,1,0);
}
void Localized_Control_VB(std::int32_t id,const char* key) {
    void* control=Market_Control_VB(id);
    if(!control) return;
    game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    leaf::Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&text);
    Control_Text_VB(control,text);
    game_stl::Tidy(&text);
}
void Copy_Offer_VB(Market_Offer_VB& destination,const Market_Offer_VB& source) {
    destination.Object=source.Object; destination.Value=source.Value;destination.Flag=source.Flag;
}
void Clear_Offer_VB(Market_Offer_VB& value) {value.Object=nullptr;value.Value=0;value.Flag=0;}
}
namespace leaf {
void Open_Black_Market_VB(void* self,void* offers,std::uint32_t index,float scalar,void* active) {
    auto* owner=static_cast<Market_Owner_VB*>(self);
    if(owner->Flag2B58 || owner->Active || owner->Flag2B08 || owner->Block28E0 || owner->Block2930 || owner->Flag2A34 || owner->Flag2B70) return;
    void* panel=Market_Control_VB(0x33a);
    if(!panel || !leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(panel))) return;
    // signature from call sites 0x1403c6751 / 0x1403c6760 / 0x1403c6bb1:
    // rcx=control, edx=0; r8 is vtable scratch; result ignored (slots 16,15).
    Control_Flag_VB(panel,16); Control_Flag_VB(panel,15);
    auto& destination=owner->Offers;
    auto* source=static_cast<game_stl::Vector<Market_Offer_VB>*>(offers);
    if(&destination!=source) {
        const auto count=source->Last-source->First;
        auto old=destination.Last-destination.First;
        if(static_cast<std::uint64_t>(old)<static_cast<std::uint64_t>(count)) {
            if(static_cast<std::uint64_t>(destination.End-destination.First)<static_cast<std::uint64_t>(count)) {
                Reallocate_Empty_Record16_Vector_SP(&destination,static_cast<std::uint64_t>(count)); old=0;
            }
            for(std::ptrdiff_t i=0;i<old;++i) Copy_Offer_VB(destination.First[i],source->First[i]);
            auto* tail=destination.Last;
            for(auto i=old;i<count;++i,++tail) {Clear_Offer_VB(*tail);Copy_Offer_VB(*tail,source->First[i]);}
            destination.Last=tail;
        } else {
            for(std::ptrdiff_t i=0;i<count;++i) Copy_Offer_VB(destination.First[i],source->First[i]);
            auto* tail=destination.First+count;
            for(auto* entry=tail;entry!=destination.Last;++entry) Clear_Offer_VB(*entry);
            destination.Last=tail;
        }
    }
    owner->Active=active;owner->Scalar=scalar;owner->Index=index;
    Faction_VB* faction=destination.First->Object->Faction;
    Localized_Control_VB(0x33b,reimpl::at<const char>(0x140868020));
    if(void* control=Market_Control_VB(0x33c)) {
        const auto& source_name=static_cast<Market_Active_VB*>(active)->Type->Name;
        game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=0;
        if(source_name.Size<8) {std::memcpy(text.Buffer,source_name.c_str(),16);text.Capacity=7;}
        else {
            const auto cap=(source_name.Size|7)>0x7ffffffffffffffeULL ? 0x7ffffffffffffffeULL:(source_name.Size|7);
            text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,cap+1));
            std::memcpy(text.Pointer,source_name.c_str(),source_name.Size*2+2);text.Capacity=cap;
        }
        text.Size=source_name.Size;Control_Text_VB(control,text);game_stl::Tidy(&text);
    }
    std::int32_t faction_index=-1;
    for(std::int32_t i=0;i<engine::factions::Primary().Objects.ActiveCount;++i) {
        if((reinterpret_cast<Faction_VB**>(engine::factions::Primary().Objects.Vector))[i]==faction) {faction_index=i;break;}
    }
    void* player=leaf_c::Find_By_Key68(reinterpret_cast<leaf_c::KeyedArrayOwner*>(::players::Primary_Field<void>()),faction);
    std::int32_t level=reimpl::original<std::int32_t(*)(void*)>(0x1402813c0)(player);
    game_stl::String texture;texture.Pointer=nullptr;texture.Size=0;texture.Capacity=15;
    const auto count=Owned_Named_Category_Count(0x341);
    if(reimpl::original<bool(*)(void*)>(0x14028af30)(engine::modes::Manager_Field<void,0x0>())) {
        std::int32_t maximum=-1;
        const auto player_count=[] {return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
        for(std::int32_t i=0;i<player_count();++i) {
            void* other=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
            if(other && other!=player) {
                const auto value=reimpl::original<std::int32_t(*)(void*)>(0x1402813c0)(other);
                if(maximum<value) maximum=value;
            }
        }
        if(maximum!=-1) level=maximum;
    }
    for(std::int32_t i=0;i<count;++i) {
        void* control=Market_Control_VB(i+0x341);
        Format_String_UA(&texture,"%s%d.tga",faction->TechTexture.c_str(),static_cast<std::uint32_t>(i+1));
        // signature from call site 0x1403c6ba3: rcx=control, rdx=C string,
        // r8d=0, result ignored (slot 20).
        reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>((*static_cast<void***>(control))[20])(control,texture.c_str(),0);
        Control_Flag_VB(control,15);
        Set_Pointer_Slot_RX(control,reinterpret_cast<void*>(static_cast<std::intptr_t>(faction_index)),0);
        Set_Pointer_Slot_RX(control,reinterpret_cast<void*>(static_cast<std::uintptr_t>(i)),1);
        float color[4];
        const auto value=i>level-1 ? 128:255;
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,value,value,value,255);
        // signature from call sites 0x1403c6bff / 0x1403c6c26:
        // rcx=control, rdx=16-byte color; no other defined argument, slot 2.
        reinterpret_cast<void(*)(void*,const float*)>((*static_cast<void***>(control))[2])(control,color);

    }
    Localized_Control_VB(0x33f,reimpl::at<const char>(0x140868038));
    Localized_Control_VB(0x33d,reimpl::at<const char>(0x14085d220));
    Localized_Control_VB(0x33e,reimpl::at<const char>(0x140868050));
    auto* mode=*engine::modes::Manager_Field<Story_Mode_VB*,0x38>();
    Post_Generic_Story_Trigger_UR(&mode->Story,reimpl::at<const char>(0x140868068));
    Update_Black_Market_UZ(self);
    game_stl::Tidy(&texture);
}
REIMPL_REPLACE(0x1403c6680,leaf::Open_Black_Market_VB);
}

#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/core/debug.hpp"
