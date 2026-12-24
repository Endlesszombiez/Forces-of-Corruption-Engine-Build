#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/produce_force_status.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include <cmath>
#include "game/ui/preview_lists.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/ability/callbacks.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/cycle_log.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include <string>
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/input/mouse_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/effect_loading.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/net/primary_network.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string*);

namespace {
// Original names unknown; layouts follow the fields used by these routines.
struct Timed_Effect_UV { std::uint8_t Padding[0x188]; float Duration; };
static_assert(offsetof(Timed_Effect_UV, Duration)==0x188);
// ProduceForceBlockStatus, RTTI at 1408bf490 / secondary at 1408bf540.
struct Produce_Status_UV {
    void* Vtable; std::uint8_t Padding08[0x20]; void* Reference;
    MultiLinkedListMember Listener; game_stl::Vector<void*> Tasks;
};
static_assert(offsetof(Produce_Status_UV, Reference)==0x28);
static_assert(offsetof(Produce_Status_UV, Listener)==0x30);
static_assert(offsetof(Produce_Status_UV, Tasks)==0x40);
}
namespace leaf {
// Callback in the vtable at 1408cc208. The target's second position is XMM1.
void Begin_Member_Timed_Effect_UV(void* self, void* object) {
    Begin_Timed_Effect_UQ(object, static_cast<Timed_Effect_UV*>(self)->Duration);
}
REIMPL_REPLACE(0x140714e20, leaf::Begin_Member_Timed_Effect_UV);

void Report_Not_Leaf_Evaluator_UV() {
    game_stl::String message;
    message.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    message.Size=0x15; message.Capacity=0x1f;
    // RIP target 1408b4078 verified as "Not a leaf evaluator.".
    std::memcpy(message.Pointer,"Not a leaf evaluator.\000",0x16);
    void* manager=engine::ai::Get_Diagnostics_Manager();
    Append_Console_Line_UT(manager,&message);
    if(message.Capacity>=0x10) game_stl::Deallocate_Bytes(message.Pointer,message.Capacity+1);
}
REIMPL_REPLACE(0x14064d4d0, leaf::Report_Not_Leaf_Evaluator_UV);

std::uint32_t Copy_Effect_Resource_UV(void* self, void* source) {
    const auto maximum=engine::graphics::Shader_Quality();
    const auto water=engine::graphics::Water_Quality();
    return static_cast<std::uint32_t>(engine::graphics::Clone_Effect_Resource(self,source,maximum,water));
}
REIMPL_REPLACE(0x1401aea20, leaf::Copy_Effect_Resource_UV);

void* Destroy_Produce_Force_Status_Contents_UV(void* self) {
    auto* status=static_cast<Produce_Status_UV*>(self);
    engine::lua::Install_Produce_Force_Status_Tables(self);
    for(std::uint32_t i=0; static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(status->Tasks.Last-status->Tasks.First);++i)
        Cancel_Build_Task_UQ(status->Tasks.First[i]);
    reimpl::original<void(*)(void*)>(0x1404d68c0)(&status->Tasks);
    engine::lua::Install_Script_Proxy_Listener_Base(&status->Listener);
    status->Listener.Unlink_All();
    if(status->Reference) {
        // signature from call site 1406c65eb: only RCX is defined following
        // Unlink_All; slot 1 release, result unused.
        using Release=void(*)(void*);
        (*static_cast<Release**>(status->Reference))[1](status->Reference);
    }
    Destroy_Lua_User_Var_LT(self);
    return self;
}
void* Delete_Produce_Force_Status_UV(void* self,std::uint32_t flags){return engine::lua::Delete_Produce_Force_Status(self,flags);}
REIMPL_REPLACE(0x1406c6550, leaf::Delete_Produce_Force_Status_UV);
}

namespace {
struct Console_Command_UV { std::uint64_t Unknown; game_stl::String Name; };
static_assert(offsetof(Console_Command_UV,Name)==8);
struct Console_UV {
    std::uint8_t Padding0[0x30]; Console_Command_UV** First;
    Console_Command_UV** Last; std::uint8_t Padding40[0x54]; std::int32_t Width;
};
static_assert(offsetof(Console_UV,First)==0x30);
static_assert(offsetof(Console_UV,Last)==0x38);
static_assert(offsetof(Console_UV,Width)==0x94);
}
namespace leaf {
// Original name unknown. Callback enumerates the registered console commands.

}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/collision/collision_common.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
struct Enum_Node_UV { std::uint8_t Padding[0x30]; std::uint32_t Value; };
static_assert(offsetof(Enum_Node_UV,Value)==0x30);
struct Enum_Table_UV { std::uint8_t Padding[0x48]; std::uint64_t HashState; void* Head; };
static_assert(offsetof(Enum_Table_UV,HashState)==0x48);
static_assert(offsetof(Enum_Table_UV,Head)==0x50);
struct Hash_Position_UV { void* First; void* Last; };
static_assert(offsetof(Hash_Position_UV,Last)==8);
struct Slice_Event_UV { std::uint8_t Padding[8]; float Cost; };
static_assert(offsetof(Slice_Event_UV,Cost)==8);
struct Slice_Target_UV { std::uint8_t Padding[0x58]; std::int32_t Owner; };
static_assert(offsetof(Slice_Target_UV,Owner)==0x58);
struct Player_Name_UV { std::uint8_t Padding[0x68]; void* Name; };
static_assert(offsetof(Player_Name_UV,Name)==0x68);
}
namespace leaf {
// Original name unknown. Missing tokens restore the caller's fallback mask.
bool Parse_Enum_Mask_UV(void* self,const void* input,std::uint32_t* mask) {
    auto* table=static_cast<Enum_Table_UV*>(self);
    auto* text=static_cast<const game_stl::String*>(input);
    const auto fallback=*mask; *mask=0;
    std::unique_ptr<char,decltype(&foundation::Deallocate)> storage(static_cast<char*>(foundation::Allocate(text->Size+1)),foundation::Deallocate);
    char* copy=storage.get();
    const char* source=text->c_str();
    for(std::uint64_t i=0;;++i) { copy[i]=source[i]; if(source[i]==0) break; }
    char delimiters[6];
    // Verified bytes at 14087325c: pipe, space, comma, tab, newline, NUL.
    std::memcpy(delimiters,"| ,\011\012\000",6);
    std::int32_t offset=0;
    char* token=Tokenize_In_Place_KJ(&offset,copy,delimiters);
    bool valid=true;
    while(token) {
        struct Token {game_stl::String Value;Token(){game_stl::Construct_Empty(&Value);}~Token(){game_stl::Tidy(&Value);}} owned;auto& name=owned.Value;
        Assign_String_TA(&name,token,std::strlen(token));
        void* normalized=Uppercase_Thread_String_UB(Trim_Text_TLS_UT(name.c_str()));
        const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&table->HashState),static_cast<const std::string*>(normalized));
        Hash_Position_UV position;
        auto* found=static_cast<Hash_Position_UV*>(Find_String_Hash_Position_KO(&table->HashState,&position,normalized,static_cast<std::uint64_t>(hash)));
        void* node=found->Last;
        if(!node) node=table->Head;
        void* sentinel=table->Head;
        std::uint32_t value=0;
        if(node!=sentinel) value=static_cast<Enum_Node_UV*>(node)->Value;
        valid=valid && node!=sentinel;
        *mask|=value;
        token=Tokenize_In_Place_KJ(&offset,copy,delimiters);
    }
    if(!valid) *mask=fallback;
    return valid;
}
REIMPL_REPLACE(0x140511300, leaf::Parse_Enum_Mask_UV);

void Handle_Slice_Failure_UV(void* self,void* target,float* effort,std::uintptr_t context) {
    auto* event=static_cast<Slice_Event_UV*>(self);
    auto* object=static_cast<Slice_Target_UV*>(target);
    const auto outcome=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),1,3);
    if(outcome==1) *effort=*effort*2.0f; // 1408007d4 = 2.0f.
    else if(outcome==3) {
        void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
        std::uint32_t bits; std::memcpy(&bits,&event->Cost,4); bits^=0x80000000;
        float negative; std::memcpy(&negative,&bits,4);
        Player_Add_Credits_NF(owner,negative,0);
    } else if(outcome!=2) return;
    using Notify=void(*)(void*,void*,const char*,void*,std::uintptr_t);
    if(!engine::abilities::Callbacks().Notification) return;
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
    if(owner!=Current_Pointer(::players::Primary_Field<void>())) return;
    owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
    void* name=Select_Field_By_Current(owner ? static_cast<Player_Name_UV*>(owner)->Name : nullptr,0);
    const char* key=outcome==1 ? "TEXT_SLICE_FAILURE_CAPTURED" : outcome==2 ? "TEXT_SLICE_FAILURE_LOST_EFFORT" : "TEXT_SLICE_FAILURE_CHEATED";
    void* message=Find_Localized_Text_UP(localization::Master_As<void>(),key);
    // signature from call site 140619019: RCX localized text, RDX name,
    // R8 image, R9 callback, stack +20 context. Return unused.
    (engine::abilities::Callbacks().Notification)(message,name,"i_button_temporary.tga",reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA),reinterpret_cast<void*>(context));
}
REIMPL_REPLACE(0x140618e30, leaf::Handle_Slice_Failure_UV);

void Set_Scenario_Description_UV(std::uint32_t index) {
    auto make_control=[](game_stl::String& control) {
        control.Pointer=static_cast<char*>(game_stl::Game_New(0x30));
        control.Size=0x21; control.Capacity=0x2f;
        std::memcpy(control.Pointer,"IDC_SCENARIO_DESCRIPTION_TEXT_BOX\000",0x22);
    };
    game_stl::String control; make_control(control);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11e28),reinterpret_cast<const std::string*>(&control),1);
    if(control.Capacity>=16) game_stl::Deallocate_Bytes(control.Pointer,control.Capacity+1);
    if(index>6) return;
    game_stl::String key; key.Pointer=nullptr; game_stl::Construct_Empty(&key);
    const char* text=reimpl::at<const char*>(0x140a11e70)[index];
    Assign_String_TA(&key,text,std::strlen(text));
    game_stl::String second; make_control(second);
    void* localized=Find_Localized_Name_UQ(localization::Master_As<void>(),&key,1);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11e28),reinterpret_cast<const std::string*>(&second),localized);
    if(second.Capacity>=16) game_stl::Deallocate_Bytes(second.Pointer,second.Capacity+1);
    if(key.Capacity>=16) game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
}
REIMPL_REPLACE(0x1400f4ad0, leaf::Set_Scenario_Description_UV);
}

#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
namespace {
struct Locomotor_Owner_UV { std::uint8_t Padding[0xa8]; void* Locomotor; };
static_assert(offsetof(Locomotor_Owner_UV,Locomotor)==0xa8);
struct Locomotor_Holder_UV { std::uint8_t Padding[0x28]; Locomotor_Owner_UV* Object; };
static_assert(offsetof(Locomotor_Holder_UV,Object)==0x28);
struct Path_Kind_UV { std::uint8_t Padding[0x30]; std::int32_t Kind; };
static_assert(offsetof(Path_Kind_UV,Kind)==0x30);
struct Path_Cursor_UV { game_stl::Vector<std::uint64_t> Distances; alignas(8) std::uint8_t Path[0x48]; std::uint8_t State[0x10]; };
static_assert(offsetof(Path_Cursor_UV,Path)==0x18);
static_assert(offsetof(Path_Cursor_UV,State)==0x60);
static_assert(sizeof(Path_Cursor_UV)==0x70);
}
namespace leaf {
std::uintptr_t Set_Filtered_Locomotor_Path_UV(void* self,void* input) {
    auto* holder=static_cast<Locomotor_Holder_UV*>(self);
    void* locomotor=holder->Object->Locomotor;
    if(!locomotor) return 0;
    LocomotorSubObject path(*static_cast<LocomotorSubObject*>(input));
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 14042c6c6 (slot 28): RCX mode; EAX mode id.
    using Get_Mode=std::int32_t(*)(void*);
    if((*static_cast<Get_Mode**>(mode))[28](mode)==1 && static_cast<Path_Kind_UV*>(input)->Kind==1) {
        mode=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 14042c6e0, slot 69: RCX mode; full RAX coordinator.
        using Get_System=void*(*)(void*);
        void* system=(*static_cast<Get_System**>(mode))[69](mode);
        if(system) {
            void* formation=gameobject::Locomotor_Formation(system,holder->Object);
            if(formation) Offset_Path_To_Formation_TV(formation,input,holder->Object,&path);
        }
    }
    Path_Cursor_UV cursor;
    leaf::Construct_Path_Cursor_T(&cursor,input);
    Limit_Path_Turn_Speeds_TU(&path,holder->Object,&cursor);
    auto result=reinterpret_cast<std::uintptr_t>(Append_Filtered_Locomotor_UT(locomotor,&cursor,holder->Object));
    reinterpret_cast<LocomotorSubObject*>(cursor.Path)->~LocomotorSubObject();
    if(cursor.Distances.First) game_stl::Free_Storage(&cursor.Distances);
    return result;
}
REIMPL_REPLACE(0x14042c680, leaf::Set_Filtered_Locomotor_Path_UV);
}

#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/core/debug.hpp"
namespace {
// Hardware profile: the six doubles are minimum requirements; vendor -1
// means any vendor, but device ids are invalid without a vendor.
struct Hardware_Profile_UV {
    std::uint8_t Names[0x40]; double Metric40,Metric48;
    std::int32_t Version50,Version54; std::uint8_t Padding58[8];
    double Metric60,Metric68,Metric70,Metric78; std::int32_t Vendor;
    std::uint8_t Padding84[4]; game_stl::Vector<std::int32_t> Devices;
};
static_assert(sizeof(Hardware_Profile_UV)==0xa0);
static_assert(offsetof(Hardware_Profile_UV,Metric40)==0x40);
static_assert(offsetof(Hardware_Profile_UV,Metric48)==0x48);
static_assert(offsetof(Hardware_Profile_UV,Version50)==0x50);
static_assert(offsetof(Hardware_Profile_UV,Version54)==0x54);
static_assert(offsetof(Hardware_Profile_UV,Metric60)==0x60);
static_assert(offsetof(Hardware_Profile_UV,Metric68)==0x68);
static_assert(offsetof(Hardware_Profile_UV,Metric70)==0x70);
static_assert(offsetof(Hardware_Profile_UV,Metric78)==0x78);
static_assert(offsetof(Hardware_Profile_UV,Vendor)==0x80);
static_assert(offsetof(Hardware_Profile_UV,Devices)==0x88);
struct Player_Slot_UV { std::uint8_t Padding[0xa0]; std::uint32_t Slot; std::uint8_t Tail[0x134]; };
static_assert(sizeof(Player_Slot_UV)==0x1d8);
static_assert(offsetof(Player_Slot_UV,Slot)==0xa0);
struct Slot_Array_UV { void* Vtable; Player_Slot_UV* Data; std::int32_t Count; };
static_assert(offsetof(Slot_Array_UV,Data)==8);
static_assert(offsetof(Slot_Array_UV,Count)==0x10);
}
namespace leaf {


std::int32_t Find_Unused_Player_Slot_UV(void* first,void* second) {
    if(!*reimpl::at<std::uint8_t>(0x140a62280)) return -1;
    std::int32_t used[9]={};
    auto* list=static_cast<Slot_Array_UV*>(first);
    for(std::int32_t pass=0;pass<2;++pass) {
        const auto count=list->Count;
        for(std::int32_t i=0;i<count;++i) {
            const auto slot=list->Data[i].Slot;
            if(slot<=8) used[slot]=1;
        }
        list=static_cast<Slot_Array_UV*>(second);
    }
    for(std::int32_t i=0;i<*reimpl::at<std::int32_t>(0x140a62294);++i) {
        if(used[i]) continue;
        game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        float color[4]; Float4_Set_One(color);
        game_stl::String key; key.Pointer=nullptr; game_stl::Construct_Empty(&key);
        const char* name=reimpl::at<const char*>(0x140a11f40)[i];
        Assign_String_TA(&key,name,std::strlen(name));
        const auto result=Get_Dialog_Current_Text_US(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Current_UI_Dialog(),reinterpret_cast<const std::string*>(&key),&text,color,color);
        if(key.Capacity>=16) game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
        // 1401f9440 is the recovered no-op Float4 destructor.

        if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
        if(static_cast<std::uint32_t>(result)==1) return i;
    }
    return -1;
}
REIMPL_REPLACE(0x140101030, leaf::Find_Unused_Player_Slot_UV);
}

#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
struct Tech_Display_UV { std::uint8_t Padding[0x2748]; game_stl::String Name; };
static_assert(offsetof(Tech_Display_UV,Name)==0x2748);
struct UI_Control_UV { std::uint8_t Padding[0x44]; float X,Y; };
static_assert(offsetof(UI_Control_UV,X)==0x44);
static_assert(offsetof(UI_Control_UV,Y)==0x48);
struct UI_Window_UV {
    std::int32_t Id; std::uint8_t Padding04[0xb4]; float X,Y;
    std::uint8_t PaddingC0[0x20]; std::uint8_t Disabled;
};
static_assert(offsetof(UI_Window_UV,Id)==0);
static_assert(offsetof(UI_Window_UV,X)==0xb8);
static_assert(offsetof(UI_Window_UV,Y)==0xbc);
static_assert(offsetof(UI_Window_UV,Disabled)==0xe0);
struct UI_List_Node_UV { UI_List_Node_UV* Next; UI_List_Node_UV* Previous; UI_Window_UV* Window; };
static_assert(offsetof(UI_List_Node_UV,Next)==0);
static_assert(offsetof(UI_List_Node_UV,Previous)==8);
static_assert(offsetof(UI_List_Node_UV,Window)==0x10);
struct UI_Window_List_UV { std::uint8_t Padding[0x90]; UI_List_Node_UV* Head; std::uint64_t Size; };
static_assert(offsetof(UI_Window_List_UV,Head)==0x90);
static_assert(offsetof(UI_Window_List_UV,Size)==0x98);
std::int32_t Player_Count_UV() {
    const auto bytes=*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>();
    return static_cast<std::int32_t>(static_cast<std::int64_t>(bytes)>>3);
}
}
namespace leaf {
void Update_Tech_Display_UV(void* self) {
    std::int32_t maximum=0;
    for(std::int32_t i=0;i<Player_Count_UV();++i) {
        auto* owner=static_cast<Player_Name_UV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        auto* current=static_cast<Player_Name_UV*>(Current_Pointer(::players::Primary_Field<void>()));
        if(owner->Name==current->Name) {
            current=static_cast<Player_Name_UV*>(Current_Pointer(::players::Primary_Field<void>()));
            if(Flag_Table_Is_Clear_For_Entry(current,owner)) {
                const auto level=reimpl::original<std::int32_t(*)(void*)>(0x1402813c0)(owner);
                if(maximum<level) maximum=reimpl::original<std::int32_t(*)(void*)>(0x1402813c0)(owner);
            }
        }
    }
    game_stl::WString label; label.Pointer=nullptr;label.Size=0;label.Capacity=7;
    void* gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xea));
    bool hide=false;
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 14031d452: RCX mode; RDX is vtable scratch;
        // EAX mode id. Slot 28.
        using Mode=std::int32_t(*)(void*);
        hide=(*static_cast<Mode**>(mode))[28](mode)==2;
    }
    if(!hide) {
        auto* current=static_cast<Player_Name_UV*>(Current_Pointer(::players::Primary_Field<void>()));
        auto* name=static_cast<game_stl::String*>(current->Name);
        auto* display=static_cast<Tech_Display_UV*>(self);
        if(name->Size==display->Name.Size && std::memcmp(name->c_str(),display->Name.c_str(),name->Size)==0 &&
           !Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) hide=true;
    }
    if(hide) Assign_Wide_Text_TC(&label,L" ",1);
    else {
        auto* tech=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_TECH"));
        wchar_t formatted[16];
        Format_Wide_Counted_IY(formatted,16,L"%s %d",tech->c_str(),maximum);
        Assign_Wide_Text_TC(&label,formatted,std::wcslen(formatted));
    }
    // signature from call sites 14031d542 / 14031d556: slots 15 and 41.
    // RCX gadget, DL hide (byte) / RDX label, R8B 1, R9D 0; returns unused.
    using Hide=void(*)(void*,std::uint8_t);
    (*static_cast<Hide**>(gadget))[15](gadget,static_cast<std::uint8_t>(hide));
    using Text=void(*)(void*,void*,std::uint8_t,std::uint32_t);
    (*static_cast<Text**>(gadget))[41](gadget,&label,1,0);
    if(label.Capacity>=8) game_stl::Deallocate_Bytes(label.Pointer,label.Capacity*2+2);
}
REIMPL_REPLACE(0x14031d360, leaf::Update_Tech_Display_UV);

std::uint32_t Get_Hovered_Control_Row_UV(void* self,std::int32_t id,const void* name,void* output) {
    auto* out=static_cast<game_stl::WString*>(output); out->Size=0;
    wchar_t* characters=out->Capacity>=8 ? out->Pointer : out->Buffer; *characters=0;
    auto* list=static_cast<UI_Window_List_UV*>(self);
    game_stl::String window; window.Pointer=nullptr;game_stl::Construct_Empty(&window);
    game_stl::String control; control.Pointer=nullptr;game_stl::Construct_Empty(&control);
    std::int32_t hit=-1; float point[2];
    leaf::Ratio_Int_Pair_To_Float_Pair(point,engine::input::Mouse_Position().data());
    std::uint32_t result=0xffffffff;
    if(list->Size && list->Head!=list->Head->Next) {
        auto* node=list->Head;
        do {
            auto* previous=node->Previous;
            if(!previous->Window->Disabled && Hit_Test_Window_UM(previous->Window,point,&hit,&window,&control)) {
                if(hit==id && foundation::Compare_Case_Insensitive(static_cast<const game_stl::String*>(name)->c_str(),control.c_str())==0 && list->Size) {
                    for(auto* forward=list->Head->Next;forward!=list->Head;forward=forward->Next) {
                        auto* candidate=forward->Window;
                        if(candidate->Disabled || candidate->Id!=id) continue;
                        if(candidate) {
                            auto* entry=static_cast<UI_Control_UV*>(Find_Entry_By_Name(candidate,static_cast<const std::string*>(name)));
                            if(entry) {
                                leaf::Ratio_Int_Pair_To_Float_Pair(point,engine::input::Mouse_Position().data());
                                float local[2]={(point[0]-candidate->X)-entry->X,(point[1]-candidate->Y)-entry->Y};
                                result=Get_Row_At_Point_UR(entry,output,local);
                            }
                        }
                        break;
                    }
                }
                break;
            }
            node=previous;
        } while(node!=list->Head->Next);
    }
    game_stl::Tidy(&control);
    if(window.Capacity>=16) game_stl::Deallocate_Bytes(window.Pointer,window.Capacity+1);
    return result;
}
REIMPL_REPLACE(0x1401c42d0, leaf::Get_Hovered_Control_Row_UV);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct Economic_Function_UV { std::uint8_t Padding[0x20]; game_stl::String Name; };
static_assert(offsetof(Economic_Function_UV,Name)==0x20);
struct Economic_State_UV {
    std::uint8_t Padding[0x30]; Economic_Function_UV* Function;
    float LastProportion,Proportion; std::uint32_t Unknown40;
    float AvailableResources,AvailableIncome,TotalResources,TotalIncome;
};
static_assert(offsetof(Economic_State_UV,Function)==0x30);
static_assert(offsetof(Economic_State_UV,LastProportion)==0x38);
static_assert(offsetof(Economic_State_UV,Proportion)==0x3c);
static_assert(offsetof(Economic_State_UV,AvailableResources)==0x44);
static_assert(offsetof(Economic_State_UV,AvailableIncome)==0x48);
static_assert(offsetof(Economic_State_UV,TotalResources)==0x4c);
static_assert(offsetof(Economic_State_UV,TotalIncome)==0x50);
struct Economic_Evaluator_UV { void* Vtable; Economic_State_UV* State; };
static_assert(offsetof(Economic_Evaluator_UV,State)==8);
void Print_Diagnostic_UV(void* text) {
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),text);
}
void Free_String_UV(game_stl::String& text) {
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
}
namespace leaf {
void Print_Economic_Evaluator_UV(void* self) {
    auto* evaluator=static_cast<Economic_Evaluator_UV*>(self);
    game_stl::String description;
    // signature from call site 1406112de: RCX evaluator, RDX string output;
    // full RAX is the output string pointer. Slot 4.
    using Describe=void*(*)(void*,void*);
    void* displayed=(*static_cast<Describe**>(self))[4](self,&description);
    Print_Diagnostic_UV(displayed); Free_String_UV(description);
    game_stl::String blank; blank.Pointer=nullptr;game_stl::Construct_Empty(&blank);
    blank.Buffer[0]=' '; blank.Buffer[1]=0; blank.Size=1;
    Print_Diagnostic_UV(&blank); Free_String_UV(blank);
    game_stl::String zero; zero.Pointer=nullptr;game_stl::Construct_Empty(&zero);
    game_stl::String copied;
    const bool is_zero=evaluator->State->Function==nullptr;
    if(is_zero) { std::memcpy(zero.Buffer,"Zero",5); zero.Size=4; }
    else Copy_String_Construct(&copied,&evaluator->State->Function->Name);
    game_stl::String function;
    Copy_String_Construct(&function,is_zero ? &zero : &copied);
    if(is_zero) Free_String_UV(zero); else Free_String_UV(copied);
    game_stl::String prefix; prefix.Pointer=nullptr;game_stl::Construct_Empty(&prefix);
    std::memcpy(prefix.Buffer,"Function: ",11);prefix.Size=10;
    void* appended=&prefix;
    if(function.Size<6) {
        prefix.Size=function.Size+10;
        std::memmove(prefix.Buffer+10,function.c_str(),function.Size);
        prefix.Buffer[prefix.Size]=0;
    } else appended=Grow_String_Append_SW(&prefix,function.Size,0,function.c_str(),function.Size);
    game_stl::String output=*static_cast<game_stl::String*>(appended);
    game_stl::Construct_Empty(static_cast<game_stl::String*>(appended));
    Print_Diagnostic_UV(&output); game_stl::Tidy(&output); Free_String_UV(prefix);
    char buffer[64]={};
    const float Economic_State_UV::* metrics[]={&Economic_State_UV::Proportion,&Economic_State_UV::LastProportion,&Economic_State_UV::TotalResources,&Economic_State_UV::AvailableResources,&Economic_State_UV::TotalIncome,&Economic_State_UV::AvailableIncome};
    const std::uintptr_t labels[]={0,0,0x1408ac488,0x1408ac4a0,0x1408ac4b8,0x1408ac4c8};
    const std::uint64_t lengths[]={0x13,0x25,0x11,0x15,0xe,0x12};
    for(std::size_t i=0;i<6;++i) {
        Format_Narrow_Unbounded_Flagged_IY(buffer,"%.3f",static_cast<double>(evaluator->State->*metrics[i]));
        game_stl::String number;number.Pointer=nullptr;game_stl::Construct_Empty(&number);
        Assign_String_TA(&number,buffer,std::strlen(buffer));
        game_stl::String title;title.Pointer=nullptr;game_stl::Construct_Empty(&title);
        if(i<2) {
            title.Pointer=static_cast<char*>(game_stl::Game_New(i==0 ? 0x20 : 0x30));
            title.Size=lengths[i];title.Capacity=i==0 ? 0x1f : 0x2f;
            const char* literal=i==0 ? "Income proportion: " : "Last Fiscal Cycle income proportion: ";
            std::memcpy(title.Pointer,literal,lengths[i]+1);
        } else Assign_String_TA(&title,reimpl::at<const char>(labels[i]),lengths[i]);
        game_stl::String joined;
        Concatenate_Moved_Strings_SV(&joined,reinterpret_cast<std::uintptr_t>(self)&0xff,&title,&number);
        Print_Diagnostic_UV(&joined); game_stl::Tidy(&joined);
        Free_String_UV(title); Free_String_UV(number);
    }
    Free_String_UV(function);
}
REIMPL_REPLACE(0x1406112c0, leaf::Print_Economic_Evaluator_UV);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Draw_Text_UV { std::uint8_t Padding[0x40]; void* ReferenceVtable; };
static_assert(offsetof(Draw_Text_UV,ReferenceVtable)==0x40);
struct Setup_Phase_UV {
    std::uint8_t Padding0[0x20]; std::int32_t Timer[2]; std::uint8_t Padding28[8];
    std::uint8_t Active; std::uint8_t Padding31[4]; std::uint8_t Countdown,Finished;
    std::uint8_t Padding37; game_stl::WString Message;
    std::uint8_t Padding58[0x88]; Draw_Text_UV* DrawText;
};
static_assert(offsetof(Setup_Phase_UV,Timer)==0x20);
static_assert(offsetof(Setup_Phase_UV,Active)==0x30);
static_assert(offsetof(Setup_Phase_UV,Countdown)==0x35);
static_assert(offsetof(Setup_Phase_UV,Finished)==0x36);
static_assert(offsetof(Setup_Phase_UV,Message)==0x38);
static_assert(offsetof(Setup_Phase_UV,DrawText)==0xe0);
}
namespace leaf {
void Update_Setup_Phase_Message_UV(void* self,void* renderer,void* source) {
    auto* phase=static_cast<Setup_Phase_UV*>(self);
    game_stl::WString message;message.Pointer=nullptr;message.Size=0;message.Capacity=7;
    if(!phase->Active || phase->Finished) {
        if(!phase->DrawText) return;
        Remove_From_Six_Render_Lists_CE(renderer,phase->DrawText);
        if(phase->DrawText) {
            // signature from call site 1403beac3: RCX reference subobject;
            // slot 1 releases, result unused.
            using Release=void(*)(void*);
            (*reinterpret_cast<Release**>(&phase->DrawText->ReferenceVtable))[1](&phase->DrawText->ReferenceVtable);
            phase->DrawText=nullptr;
        }
    } else {
        const auto key=phase->Countdown ? 0x140867700ull : 0x140867720ull;
        auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(key)));
        const wchar_t* format=localized->c_str();
        if(phase->Countdown) {
            const float remaining=Pair_Span_Over_Global_Divisor(phase->Timer)+0.5f;
            Format_Wide_String_TZ(&message,format,static_cast<std::int32_t>(remaining));
        } else Format_Wide_String_TZ(&message,format);
        bool changed=message.Size!=phase->Message.Size;
        if(!changed) for(std::uint64_t i=0;i<message.Size;++i) if(message.c_str()[i]!=phase->Message.c_str()[i]) {changed=true;break;}
        if(changed) {
            auto* block=game_stl::Game_New(0xc8);
            Draw_Text_UV* draw=nullptr;
            if(block) {
                float color[4];Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(1)));
                const float x=(0x1.47ae14p-8f);
                draw=static_cast<Draw_Text_UV*>(Construct_Positioned_Draw_Text_TZ(block,&message,x,x*2.0f,color,source,0,1));
            }
            if(phase->DrawText!=draw) {
                if(phase->DrawText) {
                    // signature from call site 1403bea49: RCX reference subobject,
                    // slot 1 release; no return consumed.
                    using Release=void(*)(void*);
                    (*reinterpret_cast<Release**>(&phase->DrawText->ReferenceVtable))[1](&phase->DrawText->ReferenceVtable);
                }
                phase->DrawText=draw;
                if(draw) {
                    // signature from call site 1403bea60: RCX reference subobject,
                    // slot 0 addref (not deleting destructor); no return consumed.
                    using AddRef=void(*)(void*);
                    (*reinterpret_cast<AddRef**>(&draw->ReferenceVtable))[0](&draw->ReferenceVtable);
                }
            }
            Assign_Wide_Text_TC(&phase->Message,message.c_str(),message.Size);
            reimpl::original<void(*)(void*,void*)>(0x14025c080)(renderer,phase->DrawText);
        }
    }
    if(message.Capacity>=8) game_stl::Deallocate_Bytes(message.Pointer,message.Capacity*2+2);
}
REIMPL_REPLACE(0x1403be8b0, leaf::Update_Setup_Phase_Message_UV);
}

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Travel_Player_UV { std::uint8_t Padding[0x354]; std::int32_t Planet; };
static_assert(offsetof(Travel_Player_UV,Planet)==0x354);
struct Travel_Object_UV { std::uint8_t Padding0[0xb8]; Travel_Player_UV* Data; std::uint8_t PaddingC0[0x1d8]; void* Type; };
static_assert(offsetof(Travel_Object_UV,Data)==0xb8);
static_assert(offsetof(Travel_Object_UV,Type)==0x298);
struct Travel_Owner_UV { std::uint8_t Padding[0xd0]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Travel_Owner_UV,Objects)==0xd0);
}
namespace leaf {
void Initialize_Travel_Player_Weights_UV(void* self) {
    Apply_Pending_Player_Names_TV(self);
    auto* primary=reinterpret_cast<game_stl::Vector<std::uint64_t>*>(&engine::ai::Galactic_Perception_Shared().Active);
    auto* secondary=reinterpret_cast<game_stl::Vector<std::uint64_t>*>(&engine::ai::Galactic_Perception_Shared().Inactive);
    if(*reinterpret_cast<std::uint32_t*>(&engine::ai::Galactic_Perception_Shared().Users)==0) {
        auto reserve=[](game_stl::Vector<std::uint64_t>* vector) {
            const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(Player_Count_UV()));
            if(vector->capacity()<count) {
                if(count>0x1fffffffffffffff) { leaf::Throw_Container_Length_RX(); __assume(0); }
                Reserve_Copy_Qword_Memcpy_LL_Entry(vector,count);
            }
        };
        reserve(primary);reserve(secondary);
        for(std::int32_t i=0;i<Player_Count_UV();++i) {
            void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
            auto value=reinterpret_cast<std::uint64_t>(Create_Travel_Weights_UB(owner,1));
            if(primary->Last==primary->End) Insert_Qword_Vector_TB(primary,primary->Last,&value);
            else *primary->Last++=value;
            owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
            value=reinterpret_cast<std::uint64_t>(Create_Travel_Weights_UB(owner,0));
            if(secondary->Last==secondary->End) Insert_Qword_Vector_TB(secondary,secondary->Last,&value);
            else *secondary->Last++=value;
        }
    }
    ++*reinterpret_cast<std::uint32_t*>(&engine::ai::Galactic_Perception_Shared().Users);
    auto* owner=static_cast<Travel_Owner_UV*>(self);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Objects.Last-owner->Objects.First);++i) {
        void* wrapper=owner->Objects.First[i];
        // signature from call site 1404e3fff: slot 6, RCX wrapper,
        // RDX zero-extended index. Full RAX object pointer.
        using Get_Object=Travel_Object_UV*(*)(void*,std::uint64_t);
        auto* object=(*static_cast<Get_Object**>(wrapper))[6](wrapper,i);
        // signature from call site 1404e4010: slot 2, RCX object, EDX=3;
        // R8 is vtable scratch. Full RAX nested state pointer.
        using Get_State=void*(*)(void*,std::uint32_t);
        void* state=(*reinterpret_cast<Get_State**>(object))[2](object,3);
        Set_Nested_State_RV(state,i);
        if(object->Data->Planet==-1) {
            game_stl::String name;
            Make_Planet_Name_UT(&name,object->Type);
            std::int32_t planet=-1;
            void* enums=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
            // signature from call site 1404e405f: slot 4, RCX enum registry, RDX name,
            // R8 int32 output, AL success.
            using Lookup=bool(*)(void*,const void*,std::int32_t*);
            if((*static_cast<Lookup**>(enums))[4](enums,&name,&planet)) {
                wrapper=owner->Objects.First[i];
                // signature from call site 1404e4074: slot 6, only RCX defined after
                // the lookup; full RAX object pointer.
                using Reload=Travel_Object_UV*(*)(void*);
                (*static_cast<Reload**>(wrapper))[6](wrapper)->Data->Planet=planet;
            }
            Free_String_UV(name);
        }
    }
}
REIMPL_REPLACE(0x1404e3e30, leaf::Initialize_Travel_Player_Weights_UV);
}

#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
namespace {
struct Statistic_Node_UV { Statistic_Node_UV* Next; Statistic_Node_UV* Previous; std::int32_t Key; std::uint32_t Padding14; double Value; };
static_assert(offsetof(Statistic_Node_UV,Next)==0);
static_assert(offsetof(Statistic_Node_UV,Previous)==8);
static_assert(offsetof(Statistic_Node_UV,Key)==0x10);
static_assert(offsetof(Statistic_Node_UV,Value)==0x18);
struct Statistic_Bucket_UV { Statistic_Node_UV* First; Statistic_Node_UV* Last; };
struct Statistic_Map_UV { std::uint64_t Unknown; Statistic_Node_UV* Head; };
static_assert(offsetof(Statistic_Map_UV,Head)==8);
struct Statistic_Object_UV {
    std::uint8_t Padding0[0x88]; std::uint8_t Name[0x28];
    Statistic_Node_UV* Sentinel; std::uint64_t Size; Statistic_Bucket_UV* Buckets;
    std::uint8_t PaddingC8[0x10]; std::uint64_t Mask;
};
static_assert(offsetof(Statistic_Object_UV,Name)==0x88);
static_assert(offsetof(Statistic_Object_UV,Sentinel)==0xb0);
static_assert(offsetof(Statistic_Object_UV,Buckets)==0xc0);
static_assert(offsetof(Statistic_Object_UV,Mask)==0xd8);
struct Statistic_Owner_UV { std::uint8_t Padding[0x28]; Statistic_Object_UV* Object; };
static_assert(offsetof(Statistic_Owner_UV,Object)==0x28);
std::int32_t Hash_Integer_UV(std::uint32_t key) {
    const auto value=(key^0xdeadbeef)&0x7fffffff;
    std::int32_t hash=static_cast<std::int32_t>((value%127773)*16807-(value/127773)*2836);
    if(hash<0) hash+=0x7fffffff;
    return hash;
}
}
namespace leaf {
void Print_Object_Statistics_UV(void* self) {
    auto* object=static_cast<Statistic_Owner_UV*>(self)->Object;
    auto* map=static_cast<Statistic_Map_UV*>(Find_Global_Name_Entry_JM(object->Name));
    if(!map) return;
    for(auto* node=map->Head->Next;node!=map->Head;node=node->Next) {
        const auto& bucket=object->Buckets[static_cast<std::uint64_t>(Hash_Integer_UV(static_cast<std::uint32_t>(node->Key)))&object->Mask];
        auto* found=bucket.Last;
        bool matching=found!=object->Sentinel;
        while(matching && node->Key<found->Key) {
            if(found==bucket.First) {matching=false;break;}
            found=found->Previous;
        }
        if(matching && node->Key>found->Key) matching=false;
        if(matching && !found) found=object->Sentinel;
        double value=matching && found!=object->Sentinel ? found->Value : node->Value;
        auto* buffer=reimpl::at<char>(0x140b3ac40);
        Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value);
        game_stl::String number;number.Pointer=nullptr;game_stl::Construct_Empty(&number);
        Assign_String_TA(&number,buffer,std::strlen(buffer));
        game_stl::String separator;separator.Pointer=nullptr;game_stl::Construct_Empty(&separator);
        separator.Buffer[0]=':';separator.Buffer[1]=' ';separator.Buffer[2]=0;separator.Size=2;
        void* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        game_stl::String name;
        // signature from call site 1406de908: RCX enum registry, RDX string
        // output, R8D key; full RAX points to the returned string. Slot 5.
        using Lookup=void*(*)(void*,void*,std::int32_t);
        void* returned=(*static_cast<Lookup**>(registry))[5](registry,&name,node->Key);
        game_stl::String prefix,complete;
        Concatenate_Moved_Strings_SV(&prefix,0,returned,&separator);
        Concatenate_Moved_Strings_SV(&complete,0,&prefix,&number);
        Print_Diagnostic_UV(&complete);
        game_stl::Tidy(&complete);Free_String_UV(prefix);game_stl::Tidy(&name);Free_String_UV(separator);Free_String_UV(number);
    }
}
REIMPL_REPLACE(0x1406de770, leaf::Print_Object_Statistics_UV);
}
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Scene_Preview_UV { void* Scene; void* Camera; void* Model; std::int32_t CameraIndex; std::uint8_t Foreground; };
static_assert(offsetof(Scene_Preview_UV,Scene)==0);
static_assert(offsetof(Scene_Preview_UV,Camera)==8);
static_assert(offsetof(Scene_Preview_UV,Model)==0x10);
static_assert(offsetof(Scene_Preview_UV,CameraIndex)==0x18);
static_assert(offsetof(Scene_Preview_UV,Foreground)==0x1c);
struct Preview_Node_UV { Preview_Node_UV* Next; Preview_Node_UV* Previous; void* Preview; };
static_assert(offsetof(Preview_Node_UV,Next)==0);
static_assert(offsetof(Preview_Node_UV,Previous)==8);
static_assert(offsetof(Preview_Node_UV,Preview)==0x10);
struct Preview_List_UV { Preview_Node_UV* Head; std::uint64_t Size; };
static_assert(offsetof(Preview_List_UV,Head)==0);
static_assert(offsetof(Preview_List_UV,Size)==8);
}
namespace leaf {
void Initialize_Scene_Preview_UV(void* self,void* model,std::uint8_t foreground) {
    engine::ui::Preview_List(false);engine::ui::Preview_List(true);engine::ui::Preview_Mutation mutation;
    auto* preview=static_cast<Scene_Preview_UV*>(self);
    void* scene=game_stl::Game_New(0x140);
    if(scene) scene=Construct_Rts_Scene_US(scene);
    // Signatures from call sites 14027140b/141c: reference slots 1/0,
    // only RCX defined after preceding calls, no return read.
    using Ref=void(*)(void*);
    if(preview->Scene!=scene) {
        if(preview->Scene) (*static_cast<Ref**>(preview->Scene))[1](preview->Scene);
        preview->Scene=scene;
        if(scene) (*static_cast<Ref**>(scene))[0](scene);
    }
    void* camera=game_stl::Game_New(0x48);
    if(camera) camera=Construct_Camera_BT(camera);
    void* camera_argument=preview->Camera;
    if(camera_argument!=camera) {
        // Signature from call site 14027144c: RCX and RDX old camera.
        using Ref2=void(*)(void*,void*);
        if(camera_argument) (*static_cast<Ref2**>(camera_argument))[1](camera_argument,camera_argument);
        preview->Camera=camera;
        camera_argument=camera;
        if(camera) {
            // Signature from call site 140271461: RCX/RDX new camera.
            (*static_cast<Ref2**>(camera))[0](camera,camera);
            camera_argument=preview->Camera;
        }
    }
    // Signature from call site 14027146d: RCX scene, RDX camera, slot 8.
    using Set=void(*)(void*,void*);
    (*static_cast<Set**>(preview->Scene))[8](preview->Scene,camera_argument);
    const float offset[3]={60.0f,-40.0f,20.0f};
    Translate_Camera_Local_BT(preview->Camera,offset);
    Set_Interval_Ratio_And_Refresh(preview->Camera,-0.25f,0.25f,0.1875f,-0.1875f,2.0f,10000.0f);
    float matrix[12];
    reimpl::original<void(*)(void*,float*)>(0x1402619f0)(preview->Camera,matrix);
    // Constants at 140859f64/68, verified as single precision values.
    constexpr float cosine=0.44713476300239563f,sine=0.8944665789604187f;
    for(int row=0;row!=3;++row) {
        const auto y=matrix[row*4+1],z=matrix[row*4+2];
        matrix[row*4+1]=y*cosine+z*sine;
        matrix[row*4+2]=z*cosine-y*sine;
    }
    Copy_Block48_LS_Entry(preview->Camera,reinterpret_cast<const std::uint32_t*>(matrix));
    void* model_argument=preview->Model;
    if(model_argument!=model) {
        // Signature from call site 1402715d5: RCX/RDX old model, slot 1.
        using Release=void(*)(void*,void*);
        if(model_argument) (*static_cast<Release**>(model_argument))[1](model_argument,model_argument);
        preview->Model=model;
        if(!model) return;
        // Signature from call site 1402715eb: only RCX new model, slot 0.
        (*static_cast<Ref**>(model))[0](model);
        model_argument=preview->Model;
    }
    if(!model_argument) return;
    // Signature from call site 140271600: RCX scene, RDX model, slot 5.
    (*static_cast<Set**>(preview->Scene))[5](preview->Scene,model_argument);
    preview->CameraIndex=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(preview->Model),"Camera01");
    preview->Foreground=foreground;
    auto* list=engine::ui::Preview_List<Preview_List_UV>(foreground!=0);
    if(list->Size==0xaaaaaaaaaaaaaaa) {
        reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        __assume(0);
    }
    auto* head=list->Head;
    auto* node=static_cast<Preview_Node_UV*>(game_stl::Game_New(0x18));
    node->Preview=self;++list->Size;
    node->Next=head;node->Previous=head->Previous;head->Previous=node;node->Previous->Next=node;
}
REIMPL_REPLACE(0x1402713b0, leaf::Initialize_Scene_Preview_UV);
}
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Weight_Source_UV { std::uint8_t Padding[0x10]; void** First; void** Last; };
static_assert(offsetof(Weight_Source_UV,First)==0x10);
static_assert(offsetof(Weight_Source_UV,Last)==0x18);
struct Weight_Player_UV { std::uint8_t Padding[0x360]; void* Manager; };
static_assert(offsetof(Weight_Player_UV,Manager)==0x360);
struct Weight_Holder_UV { std::uint8_t Padding[0x38]; void* Object; };
static_assert(offsetof(Weight_Holder_UV,Object)==0x38);
struct Weight_Time_UV { std::uint8_t Padding[0x80]; double Time; };
static_assert(offsetof(Weight_Time_UV,Time)==0x80);
struct Weight_Game_Object_UV { std::uint8_t Padding[0x478]; std::int32_t Type; };
static_assert(offsetof(Weight_Game_Object_UV,Type)==0x478);
struct Weight_Owner_UV { std::uint8_t Padding[0x30]; std::uint8_t Listener[0x18]; game_stl::Vector<std::uint64_t> Objects; };
static_assert(offsetof(Weight_Owner_UV,Listener)==0x30);
static_assert(offsetof(Weight_Owner_UV,Objects)==0x48);
void* Match_Weight_Type_UV(void* object,std::uintptr_t type) {
    if(!object) return nullptr;
    // Signature from call sites 14069cc2f/cc5f/cc94: slot 4, RCX object,
    // pointer result. Slot 0 at cce6/ccf3/ccfd takes only RCX except
    // the latter two retain RCX descriptor while preparing the receiver.
    using Get=game::RenderTypeDescriptor*(*)(void*);
    for(auto* descriptor=(*static_cast<Get**>(object))[4](object);descriptor;descriptor=descriptor->Parent) {
        if(engine::lua::Type_Matches(descriptor,type)) {
            using Add=void(*)(void*);
            (*static_cast<Add**>(object))[0](object);
            return object;
        }
    }
    return nullptr;
}
}
namespace leaf {
void Add_Source_Type_Weights_UV(void* self,void* player,void* source,float weight,void* owner) {
    if(!player) return;
    auto* entries=static_cast<Weight_Source_UV*>(source);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(entries->Last-entries->First);++i) {
        void* object=Match_Weight_Type_UV(entries->First[i],0x140a43b18);
        void* task=Match_Weight_Type_UV(entries->First[i],0x140a44280);
        void* location=Match_Weight_Type_UV(entries->First[i],0x140a44260);
        if(object) {
            void* type=::engine::lua::Wrapped_Object_Value<void*>(object);
            Add_Matching_Type_Weight_UQ(self,player,type,weight,owner);
        } else if(task) {
            void* nested=static_cast<Weight_Holder_UV*>(task)->Object;
            // Signature from call site 14069cd0d: slot 5, only RCX nested,
            // full RAX time-bearing object.
            using Get=Weight_Time_UV*(*)(void*);
            auto* timed=(*static_cast<Get**>(nested))[5](nested);
            timed->Time=static_cast<double>(weight)+timed->Time;
            auto* state=static_cast<Weight_Owner_UV*>(owner);
            const auto value=reinterpret_cast<std::uint64_t>(timed);
            if(state->Objects.Last==state->Objects.End) Insert_Qword_Vector_TB(&state->Objects,state->Objects.Last,&value);
            else *state->Objects.Last++=value;
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),timed,state?state->Listener:nullptr,0);
        } else if(location) {
            auto* target=static_cast<Weight_Game_Object_UV*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(location)));
            if(target) {
                void* manager=static_cast<Weight_Player_UV*>(player)->Manager;
                if(manager) {
                    void* mode=*engine::modes::Manager_Field<void*,0x38>();
                    std::int32_t id;
                    if(mode) {
                        // Signature from call site 14069cdc9: slot 28,
                        // only RCX mode; EAX index.
                        using Get=std::int32_t(*)(void*);
                        id=(*static_cast<Get**>(mode))[28](mode);
                    } else id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
                    auto* child=static_cast<Weight_Holder_UV*>(Find_Current_Global_Child_ST(manager,id));
                    if(child && child->Object) {
                        void* value=reinterpret_cast<void*>(engine::ai::Lookup_Perception_Value(child->Object,target->Type));
                        if(value) Add_Weight_And_Attach_TZ(self,value,weight,owner);
                    }
                }
            }
        }
        // Signatures from call sites 14069ce14/ce22/ce30: slot 1,
        // only RCX retained reference, no return consumed.
        using Release=void(*)(void*);
        if(location) (*static_cast<Release**>(location))[1](location);
        if(task) (*static_cast<Release**>(task))[1](task);
        if(object) (*static_cast<Release**>(object))[1](object);
    }
}
REIMPL_REPLACE(0x14069cbb0, leaf::Add_Source_Type_Weights_UV);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/core/debug.hpp"
namespace {
struct Enum_Int_Node_UV { Enum_Int_Node_UV* Next; Enum_Int_Node_UV* Previous; std::int32_t Key; std::uint32_t Padding; game_stl::String Value; };
static_assert(offsetof(Enum_Int_Node_UV,Next)==0);
static_assert(offsetof(Enum_Int_Node_UV,Previous)==8);
static_assert(offsetof(Enum_Int_Node_UV,Key)==0x10);
static_assert(offsetof(Enum_Int_Node_UV,Value)==0x18);
struct Enum_Bucket_UV { Enum_Int_Node_UV* First; Enum_Int_Node_UV* Last; };
struct Enum_Registry_UV {
    void* Vtable; std::uint64_t IntegerHash; Enum_Int_Node_UV* IntegerHead; std::uint64_t IntegerSize;
    Enum_Bucket_UV* Buckets; std::uint8_t Padding28[0x10]; std::uint64_t Mask; std::uint64_t Unknown40;
    std::uint64_t NameHash; void* NameHead; std::uint8_t Padding58[0x30]; std::uint64_t Maximum;
};
static_assert(offsetof(Enum_Registry_UV,IntegerHash)==8);
static_assert(offsetof(Enum_Registry_UV,IntegerHead)==0x10);
static_assert(offsetof(Enum_Registry_UV,Buckets)==0x20);
static_assert(offsetof(Enum_Registry_UV,Mask)==0x38);
static_assert(offsetof(Enum_Registry_UV,NameHash)==0x48);
static_assert(offsetof(Enum_Registry_UV,NameHead)==0x50);
static_assert(offsetof(Enum_Registry_UV,Maximum)==0x88);
struct Enum_Name_Pair_UV { game_stl::String Name; std::uint32_t Id; };
struct Enum_Int_Pair_UV { std::uint32_t Id; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(Enum_Name_Pair_UV,Id)==0x20);
static_assert(offsetof(Enum_Int_Pair_UV,Name)==8);
// The identical name-registration sequence is in 1404df5d1 and 1406b9f1e.
std::uint32_t Register_Enum_Name_UV(Enum_Registry_UV* registry,const game_stl::String* name) {
    const auto id=static_cast<std::uint32_t>(registry->Maximum)+1;
    auto* normalized=leaf::Uppercase_Thread_String_UB(leaf::Trim_Text_TLS_UT(name->c_str()));
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(
        reinterpret_cast<std::uint64_t>(&registry->NameHash),
        reinterpret_cast<const std::string*>(normalized)));
    Hash_Position_UV position;
    auto* result=static_cast<Hash_Position_UV*>(leaf::Find_String_Hash_Position_KO(&registry->NameHash,&position,normalized,hash));
    void* existing=result->Last?result->Last:registry->NameHead;
    if(existing!=registry->NameHead) {
        Debug_Printf("ERROR: enum entry (%s) already exists!\012",name->c_str());
        return id;
    }
    const auto& bucket=registry->Buckets[static_cast<std::uint64_t>(Hash_Integer_UV(id))&registry->Mask];
    auto* node=bucket.Last;
    bool found=node!=registry->IntegerHead;
    while(found && static_cast<std::int32_t>(id)<node->Key) {
        if(node==bucket.First) {found=false;break;}
        node=node->Previous;
    }
    if(found && node->Key<static_cast<std::int32_t>(id)) found=false;
    if(found && node && node!=registry->IntegerHead) return id;
    Enum_Name_Pair_UV names;
    leaf::Copy_String_Construct(&names.Name,normalized);names.Id=id;
    Enum_Int_Pair_UV integers;integers.Id=id;
    leaf::Copy_String_Construct(&integers.Name,name);
    Hash_Position_UV name_output,int_output;
    leaf::Insert_Copied_String_Dword_QK(&registry->NameHash,&name_output,&names);
    leaf::Insert_Integer_String_QK(&registry->IntegerHash,&int_output,&integers);
    const auto extended=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(id)));
    if(registry->Maximum<extended) registry->Maximum=extended;
    Free_String_UV(integers.Name);Free_String_UV(names.Name);
    return id;
}
struct Saved_Enum_Node_UV { Saved_Enum_Node_UV* Next; Saved_Enum_Node_UV* Previous; std::uint32_t Id; std::uint32_t Padding; std::uint64_t Saved; };
static_assert(offsetof(Saved_Enum_Node_UV,Next)==0);
static_assert(offsetof(Saved_Enum_Node_UV,Saved)==0x18);
struct Saved_Enums_UV { std::uint8_t Padding[0x38]; std::uint64_t Hash; Saved_Enum_Node_UV* Head; std::uint8_t Padding48[0x70]; std::uint8_t Names[0x20]; };
static_assert(offsetof(Saved_Enums_UV,Hash)==0x38);
static_assert(offsetof(Saved_Enums_UV,Head)==0x40);
static_assert(offsetof(Saved_Enums_UV,Names)==0xb8);
struct Saved_Enum_Pair_UV { std::uint32_t Id; std::uint32_t Padding; std::uint64_t Saved; };
static_assert(offsetof(Saved_Enum_Pair_UV,Saved)==8);
}
namespace leaf {
std::uint32_t Load_Saved_Enum_References_UV(void* self,void* input) {
    auto* state=static_cast<Saved_Enums_UV*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String name;name.Pointer=nullptr;game_stl::Construct_Empty(&name);
    std::uint64_t saved=0;
    std::uint8_t success=1;
    Resize_Key_String_SU(state->Names,0);
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(&leaf::AIPerception_Post_Load_SF),self);
    while(reader->Open_Chunk()) {
        while(reader->Open_Micro_Chunk()) {
            switch(reader->Cur_Micro_Chunk_Id()) {
            case 1: reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
            case 2: reader->Read(&saved,8,nullptr);break;
            default:success=0;break;
            }
            reader->Close_Micro_Chunk();
        }
        auto* registry=*reinterpret_cast<Enum_Registry_UV**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        Saved_Enum_Pair_UV value;value.Id=0;value.Saved=0;
        // Signature from call site 1404df5c6: slot 4, RCX registry,
        // RDX name, R8 int32 output; AL success.
        using Lookup=bool(*)(void*,const void*,std::uint32_t*);
        if(!(*reinterpret_cast<Lookup**>(registry))[4](registry,&name,&value.Id))
            value.Id=Register_Enum_Name_UV(*reinterpret_cast<Enum_Registry_UV**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)),&name);
        value.Saved=saved;
        Hash_Position_UV output;
        Insert_Integer_Pointer_QJ(&state->Hash,&output,&value);
        reader->Close_Chunk();
    }
    for(auto* node=state->Head->Next;node!=state->Head;node=node->Next)
        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&node->Saved),node->Saved,0,0);
    Free_String_UV(name);
    return success;
}
REIMPL_REPLACE(0x1404df4c0, leaf::Load_Saved_Enum_References_UV);
}
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include <immintrin.h>
namespace {
struct Grid_Bounds_UV { float Center[3]; float HalfExtent[3]; };
static_assert(sizeof(Grid_Bounds_UV)==0x18);
struct Region_Grid_UV { std::uint8_t Padding[0xe0]; game_stl::Vector<void*> Regions; };
static_assert(offsetof(Region_Grid_UV,Regions)==0xe0);
}
namespace leaf {
void Initialize_Region_Grid_UV(void* self) {
    if(!*engine::modes::Tactical_Perception_Grid_Field<void*>()) return;
    Grid_Bounds_UV bounds;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 1406b9e03: slot 65, RCX mode, RDX
    // six-float bounds output; no return read. Stack output occupies 0x18.
    using Bounds=void(*)(void*,Grid_Bounds_UV*);
    (*static_cast<Bounds**>(mode))[65](mode,&bounds);
    const float spacing=*engine::config::Game_Constants_Field<float,0x10d0>();
    const float left=bounds.Center[0]-bounds.HalfExtent[0],right=bounds.HalfExtent[0]+bounds.Center[0];
    const float bottom=bounds.Center[1]-bounds.HalfExtent[1],top=bounds.HalfExtent[1]+bounds.Center[1];
    const auto width=_mm_cvttss_si32(_mm_set_ss(std::ceil((right-left)/spacing)));
    const auto height=_mm_cvttss_si32(_mm_set_ss(std::ceil((top-bottom)/spacing)));
    for(std::int32_t x=0;x<width;++x) for(std::int32_t y=0;y<height;++y) {
        game_stl::String name;
        Make_Cell_Name_UB(&name,x,y);
        std::uint32_t id=0xffffffff;
        void* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // Signature from call site 1406b9f0f: slot 4, RCX registry,
        // RDX name, R8 dword output, AL success.
        using Lookup=bool(*)(void*,const void*,std::uint32_t*);
        if(!(*static_cast<Lookup**>(registry))[4](registry,&name,&id))
            id=Register_Enum_Name_UV(*reinterpret_cast<Enum_Registry_UV**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)),&name);
        float rectangle[4];
        rectangle[0]=static_cast<float>(x)*spacing+left;
        rectangle[1]=static_cast<float>(y)*spacing+bottom;
        // MINSS chooses its second operand on unordered or equality.
        rectangle[2]=0.0f>spacing?0.0f:_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(right-rectangle[0]),_mm_set_ss(spacing)));
        rectangle[3]=0.0f>spacing?0.0f:_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(top-rectangle[1]),_mm_set_ss(spacing)));
        void* evaluator=Create_Space_Location_Evaluator_CX(rectangle);
        Insert_Perception_Value_QQ(self,id,evaluator);
        float center[3]={spacing/2.0f+rectangle[0],spacing/2.0f+rectangle[1],0.0f};
        void* region=Create_Region_Target_KN(self,reinterpret_cast<const std::uint32_t*>(center),static_cast<std::int32_t>(id));
        // Signature from call site 1406ba1e0: slot 0, only RCX region.
        using Ref=void(*)(void*);
        if(region) (*static_cast<Ref**>(region))[0](region);
        auto* grid=static_cast<Region_Grid_UV*>(self);
        if(grid->Regions.Last==grid->Regions.End) Insert_Reference_SV(&grid->Regions,grid->Regions.Last,&region);
        else {
            *grid->Regions.Last=region;
            // Signature from call site 1406ba200: RCX region and RDX
            // destination slot are defined; slot 0, no return consumed.
            using Add=void(*)(void*,void*);
            if(region) (*static_cast<Add**>(region))[0](region,grid->Regions.Last);
            ++grid->Regions.Last;
        }
        // Signature from call site 1406ba228: slot 1, only RCX region.
        if(region) (*static_cast<Ref**>(region))[1](region);
        Free_String_UV(name);
    }
}
REIMPL_REPLACE(0x1406b9da0, leaf::Initialize_Region_Grid_UV);
}
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
void Empty_Wide_UV(game_stl::WString* value) { value->Size=0;value->Capacity=7;value->Buffer[0]=0; }
struct Cycle_Mode_UV { std::uint8_t Padding[0x370]; std::int32_t Cycle; };
static_assert(offsetof(Cycle_Mode_UV,Cycle)==0x370);
using Wide_Color_UV=engine::ui::Cycle_Log_Line;
static_assert(offsetof(Wide_Color_UV,Color)==0x20);
static_assert(sizeof(Wide_Color_UV)==0x30);
void Append_Wide_Color_UV(Wide_Color_UV* value) {engine::ui::Append_Cycle_Log_Line(value);}
}
namespace leaf {
void Append_Cycle_Log_UV(const void* text,const float* color) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return;
    // Signature from call site 14009d2cf: slot 28, RCX mode, RDX
    // untouched input color; EAX mode index.
    using Mode=std::int32_t(*)(void*,const float*);
    if((*static_cast<Mode**>(mode))[28](mode,color)!=0) return;
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LOG_CYCLE_01"));
    game_stl::WString cycle;cycle.Pointer=nullptr;Empty_Wide_UV(&cycle);
    Assign_Wide_Text_TC(&cycle,localized->c_str(),localized->Size);
    game_stl::WString number;number.Pointer=nullptr;Empty_Wide_UV(&number);
    Format_Wide_String_TZ(&number,engine::ui::Cycle_Log_Number_Format,static_cast<Cycle_Mode_UV*>(mode)->Cycle);
    Replace_Format_Marker_UQ(&cycle,&number,0);
    Wide_Color_UV value;value.Text.Pointer=nullptr;Empty_Wide_UV(&value.Text);Float4_Set_One(value.Color);
    Assign_Wide_Text_TC(&value.Text,cycle.c_str(),cycle.Size);
    std::memcpy(value.Color,engine::config::Game_Constants_Field<void,0x12a0>(),16);
    Append_Wide_Color_UV(&value);
    auto* input=static_cast<const game_stl::WString*>(text);
    Assign_Wide_Text_TC(&value.Text,input->c_str(),input->Size);
    std::memcpy(value.Color,color,16);Append_Wide_Color_UV(&value);
    localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_HELP_SEPERATOR"));
    Assign_Wide_Text_TC(&value.Text,localized->c_str(),localized->Size);
    std::memcpy(value.Color,engine::config::Game_Constants_Field<void,0x12c0>(),16);Append_Wide_Color_UV(&value);

    game_stl::Tidy(&value.Text);game_stl::Tidy(&number);game_stl::Tidy(&cycle);
}
REIMPL_REPLACE(0x14009d2a0, leaf::Append_Cycle_Log_UV);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
namespace {
struct Droid_Type_UV { std::uint8_t Padding[0x26b8]; game_stl::String Image; };
static_assert(offsetof(Droid_Type_UV,Image)==0x26b8);
struct Droid_Player_UV { std::uint8_t Padding0[0x68]; Droid_Type_UV* Type; std::uint8_t Padding70[0x388]; std::uint8_t Hint[3]; };
static_assert(offsetof(Droid_Player_UV,Type)==0x68);
static_assert(offsetof(Droid_Player_UV,Hint)==0x3f8);
game_stl::String Make_Droid_Key_UV(std::uintptr_t address,std::uint64_t length) {
    game_stl::String result;result.Pointer=nullptr;game_stl::Construct_Empty(&result);
    leaf::Assign_String_TA(&result,reimpl::at<const char>(address),length);return result;
}
}
namespace leaf {
void Refresh_Droid_Dialog_UV() {
    auto* ui=engine::ui::Primary_GUI_Field<void,0>();
    auto dialog=[] { return *reimpl::at<std::int32_t>(0x140a113b8); };
    auto image=[&](game_stl::String* key,const game_stl::String* name,const float* color) {
        Set_Gadget_Image_By_Name_BS(ui,dialog(),reinterpret_cast<const std::string*>(key),reinterpret_cast<const std::string*>(name),color,2,1);
    };
    auto show=[&](game_stl::String* key) {
        engine::ui::Clear_Named_Custom_Image_Border_Color(ui,dialog(),key);
    };
    auto white=[](float* output) {
        return engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(output,255,255,255,255);
    };
    auto* player=static_cast<Droid_Player_UV*>(Current_Pointer(::players::Primary_Field<void>()));
    if(player) {
        auto key=Make_Droid_Key_UV(0x140805c38,0x12);
        float color[4];white(color);image(&key,&player->Type->Image,color);
        Free_String_UV(key);
        key=Make_Droid_Key_UV(0x140805c38,0x12);show(&key);Free_String_UV(key);
    }
    auto list_key=[] { return Make_Droid_Key_UV(0x140805c50,0xe); };
    auto key=list_key();
    engine::ui::Clear_Named_Listbox_Rows(ui,dialog(),&key,0);Free_String_UV(key);
    auto* lines=&engine::ui::Cycle_Log_Lines();
    std::uint32_t row=0;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(lines->Last-lines->First);++i) {
        if(i%3==1) {
            game_stl::Vector<game_stl::WString> wrapped{nullptr,nullptr,nullptr};
            key=list_key();
            Wrap_Gadget_Text_By_Name_BS(ui,dialog(),reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::wstring*>(&lines->First[i].Text),reinterpret_cast<std::vector<std::wstring>*>(&wrapped));
            Free_String_UV(key);
            for(std::uint32_t j=0;static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(wrapped.Last-wrapped.First);++j) {
                key=list_key();
                auto* color=lines->First[i].Color;
                Dispatch_Named_Dialog_Entry_Thunk(ui,dialog(),reinterpret_cast<const std::string*>(&key),&wrapped.First[j],row++,color,color,0,0,1,0);
                Free_String_UV(key);
            }
            for(auto* line=wrapped.First;line!=wrapped.Last;++line) game_stl::Tidy(line);
            game_stl::Free_Storage(&wrapped);
        } else {
            key=list_key();auto* value=&lines->First[i];
            Dispatch_Named_Dialog_Entry_Thunk(ui,dialog(),reinterpret_cast<const std::string*>(&key),value,row++,value->Color,value->Color,0,0,1,0);
            Free_String_UV(key);
        }
    }
    key=list_key();engine::ui::Refresh_Named_Listbox(ui,dialog(),&key);Free_String_UV(key);
    key=list_key();engine::ui::Set_Named_Control_Active_By_Id(ui,dialog(),&key,0);Free_String_UV(key);
    auto* icons=engine::config::Game_Constants_Field<game_stl::Vector<game_stl::String>,0x1618>();
    auto* labels=engine::config::Game_Constants_Field<game_stl::Vector<game_stl::String>,0x1630>();
    const auto icon_count=static_cast<std::uint64_t>(icons->Last-icons->First),label_count=static_cast<std::uint64_t>(labels->Last-labels->First);
    const auto count=static_cast<std::uint32_t>(icon_count<label_count?icon_count:label_count);
    for(std::uint32_t i=0,component=0;i<count;++i,component+=3) {
        key.Pointer=nullptr;game_stl::Construct_Empty(&key);
        Format_String_UA(&key,"IDC_PA_ICON%d",i);
        auto exists=[&] { return engine::ui::Named_Control_Active_Bool(ui,dialog(),&key); };
        if(exists()) {
            float color[4];auto* rgb=*engine::config::Game_Constants_Field<std::uint32_t*,0x1650>();
            engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,rgb[static_cast<std::int32_t>(component)],rgb[static_cast<std::int32_t>(component)+1],rgb[static_cast<std::int32_t>(component)+2],255);
            image(&key,&icons->First[i],color);show(&key);
        }
        Format_String_UA(&key,"IDC_PA_TEXT%d",i);
        if(exists()) {
            void* text=Find_Localized_Name_UQ(localization::Master_As<void>(),&labels->First[i],1);
            Set_Gadget_Text_NY(ui,dialog(),reinterpret_cast<const std::string*>(&key),text);
        }
        Free_String_UV(key);
    }
    player=static_cast<Droid_Player_UV*>(Current_Pointer(::players::Primary_Field<void>()));
    key=Make_Droid_Key_UV(0x140805bf8,0xf);
    Dispatch_Gadget_Flag22_BS(ui,dialog(),reinterpret_cast<const std::string*>(&key),player->Hint[0]|player->Hint[1]|player->Hint[2]);Free_String_UV(key);
    for(std::uint32_t i=0;i<5;++i) {
        const auto name_address=0x140805c80ull+(i?0x30ull*i:0ull);
        auto name=Make_Droid_Key_UV(name_address,i?0x15:0x14);
        key=Make_Droid_Key_UV(0x140805c98ull+0x30ull*i,0x11);
        float color[4];white(color);image(&key,&name,color);
        Free_String_UV(key);Free_String_UV(name);
        key=Make_Droid_Key_UV(0x140805c98ull+0x30ull*i,0x11);show(&key);Free_String_UV(key);
    }
}
REIMPL_REPLACE(0x14009db60, leaf::Refresh_Droid_Dialog_UV);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
namespace {
struct Connection_Type_UV { std::uint8_t Padding[0x108]; std::uint8_t Excluded; };
static_assert(offsetof(Connection_Type_UV,Excluded)==0x108);
struct Connection_Player_UV { std::uint8_t Padding0[0x28]; game_stl::WString Name; std::uint32_t Unknown48; std::int32_t Id; std::uint64_t Unknown50; std::uint64_t Connection; std::uint8_t Padding60[2]; std::uint8_t Enabled; std::uint8_t Padding63[5]; Connection_Type_UV* Type; };
static_assert(offsetof(Connection_Player_UV,Name)==0x28);
static_assert(offsetof(Connection_Player_UV,Id)==0x4c);
static_assert(offsetof(Connection_Player_UV,Connection)==0x58);
static_assert(offsetof(Connection_Player_UV,Enabled)==0x62);
static_assert(offsetof(Connection_Player_UV,Type)==0x68);
struct Connection_Record_UV { std::int32_t Status; std::uint8_t Padding4[0x14]; std::int32_t Id; std::uint8_t Padding1c[0x24]; std::uint64_t Connection; };
static_assert(offsetof(Connection_Record_UV,Id)==0x18);
static_assert(offsetof(Connection_Record_UV,Connection)==0x40);
}
namespace leaf {
std::int32_t Append_Connected_Players_UV() {
    const auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
    const auto count=static_cast<std::int32_t>(players->Last-players->First);
    std::int32_t added=0;
    for(std::int32_t i=1;i<count;++i) {
        auto* player=reimpl::original<Connection_Player_UV*(*)(void*,std::int32_t)>(0x140294be0)(::players::Primary_Field<void>(),i);
        if(!player->Enabled || (player->Type && player->Type->Excluded)) continue;
        game_stl::String narrow;Construct_Utf8_From_Wide_BV(&narrow,player->Name.c_str());
        auto* connection=static_cast<Connection_Record_UV*>(Find_Connection_By_Name(net::Primary_Connections(),narrow.c_str()));
        if(connection && connection->Status==4) {
            if(player->Id!=connection->Id) connection->Id=player->Id;
            Copy_Word_RW(&player->Connection,&connection->Connection);
            if(player->Id==connection->Id) {
                auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CONNECTED"));
                game_stl::WString text;text.Pointer=nullptr;Empty_Wide_UV(&text);
                Assign_Wide_Text_TC(&text,localized->c_str(),localized->Size);
                Append_WString_ST(&text,L" : ",3);
                void* account=static_cast<void*>(engine::steam::Get_Lobby());
                auto* display=static_cast<game_stl::WString*>(Get_Account_Display_Name_TZ(account,*reimpl::at<std::int32_t>(0x140a118fc),&player->Name));
                Append_WString_ST(&text,display->c_str(),display->Size);
                bool present=false;
                for(std::int32_t row=0;row<*reimpl::at<std::int32_t>(0x140a6201c);++row) {
                    float color[4];Float4_Set_One(color);
                    game_stl::WString current;current.Pointer=nullptr;Empty_Wide_UV(&current);
                    auto key=Make_Droid_Key_UV(0x140815180,15);
                    const auto found=static_cast<std::int32_t>(Get_Dialog_Text_Entry_US(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),reinterpret_cast<const std::string*>(&key),row,&current,color,color));
                    Free_String_UV(key);
                    present=found!=-1 && current.Size==std::wcslen(text.c_str()) && (current.Size==0 || std::memcmp(current.c_str(),text.c_str(),current.Size*2)==0);
                    game_stl::Tidy(&current);
                    if(present) {break;}

                }
                if(!present) {
                    float primary[4],secondary[4];
                    Copy_Float4(primary,static_cast<const float*>(engine::graphics::Palette_Color(14)));
                    Copy_Float4(secondary,static_cast<const float*>(engine::graphics::Palette_Color(15)));
                    auto key=Make_Droid_Key_UV(0x140815180,15);
                    const auto row=(*reimpl::at<std::uint32_t>(0x140a6201c))++;
                    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),reinterpret_cast<const std::string*>(&key),&text,row,primary,secondary,0,0,1,0);
                    Free_String_UV(key);
                }
                ++added;game_stl::Tidy(&text);
            }
        }
        Free_String_UV(narrow);
    }
    return added;
}
REIMPL_REPLACE(0x1400c91e0, leaf::Append_Connected_Players_UV);
}
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {

}
namespace leaf {

}
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include <bit>
namespace {
struct Path_Point_UV { float X,Y,Z; };
static_assert(sizeof(Path_Point_UV)==12);
struct Path_Display_UV { std::uint32_t FirstIndex; std::uint32_t Padding4; game_stl::Vector<Path_Point_UV> Points; game_stl::Vector<void*> Lines; game_stl::Vector<void*> Markers; std::uint32_t Unknown50; std::uint8_t Visible; };
static_assert(offsetof(Path_Display_UV,Points)==8);
static_assert(offsetof(Path_Display_UV,Lines)==0x20);
static_assert(offsetof(Path_Display_UV,Markers)==0x38);
static_assert(offsetof(Path_Display_UV,Visible)==0x54);
struct Path_Marker_Source_UV { std::uint8_t Padding[0x160]; game_stl::Vector<float> Positions; };
static_assert(offsetof(Path_Marker_Source_UV,Positions)==0x160);
}
namespace leaf {
void Set_Path_Display_Visible_UV(void* self,std::uint8_t visible) {
    auto* display=static_cast<Path_Display_UV*>(self);
    if(!*engine::config::Game_Constants_Field<std::uint8_t,0x1480>()) visible=0;
    if(visible==display->Visible) return;
    display->Visible=visible;
    if(!visible) {Clear_Waypoint_Pairs_UR(self);return;}
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140539cc4: slot 32, RCX mode, EDX
    // untouched incoming visible; full RAX scene.
    using Scene=void*(*)(void*,std::uint8_t);
    void* scene=(*static_cast<Scene**>(mode))[32](mode,visible);
    float color[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,128,255,128,128);
    Resize_Zero_Qwords_UC(&display->Lines,static_cast<std::uint64_t>(display->Points.Last-display->Points.First));
    Resize_Zero_Qwords_UC(&display->Markers,static_cast<std::uint64_t>(display->Points.Last-display->Points.First));
    auto create=[&](const Path_Point_UV* start,const Path_Point_UV* end) {
        void* effect=game_stl::Game_New(0x18);
        if(effect) effect=reimpl::original<void*(*)(void*)>(0x140428580)(effect);
        Create_Line_Effect_TY(effect,scene,reinterpret_cast<const float*>(start),reinterpret_cast<const float*>(end),engine::config::Game_Constants_Field<game_stl::String,0xb0>()->c_str(),color,2);
        return effect;
    };
    if(display->Points.First!=display->Points.Last) {
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(display->Lines.Last-display->Lines.First);++i) {display->Lines.First[i]=nullptr;display->Markers.First[i]=nullptr;}
        std::uint32_t start_index=0;
        while(static_cast<std::uint64_t>(start_index)<static_cast<std::uint64_t>(display->Points.Last-display->Points.First)-1) {
            const auto start=display->Points.First[start_index];
            auto end=start;
            auto end_index=start_index;
            for(;;) {
                const auto next=end_index+1;
                if(static_cast<std::uint64_t>(next)>=static_cast<std::uint64_t>(display->Points.Last-display->Points.First)) break;
                end_index=next;end=display->Points.First[next];
                const auto x=start.X-end.X,y=start.Y-end.Y,z=start.Z-end.Z;
                const auto distance=foundation::Square_Root((x*x+y*y)+z*z);
                if(distance>20.0f) break;
            }
            if(start_index==end_index) break;
            display->Lines.First[start_index]=create(&start,&end);
            start_index=end_index;
        }
        auto* source=static_cast<Path_Marker_Source_UV*>(engine::pathfinding::Get_Space_Pathfinder());
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(source->Positions.Last-source->Positions.First);++i) {
            const float position=source->Positions.First[i];
            const auto integer=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(position)));
            const auto next=integer+1;
            const auto count=static_cast<std::uint32_t>(display->Points.Last-display->Points.First);
            auto point=[&](std::uint32_t index) { const auto relative=index-display->FirstIndex;return relative<count?display->Points.First[relative]:count?display->Points.First[count-1]:Path_Point_UV{0,0,0}; };
            const auto a=point(integer),b=point(next);
            const float fraction=position-static_cast<float>(static_cast<std::uint64_t>(integer));
            const float mid_x=a.X+(b.X-a.X)*fraction,mid_y=(b.Y-a.Y)*fraction+a.Y,mid_z=(b.Z-a.Z)*fraction+a.Z;
            float dx=b.X-a.X,dy=b.Y-a.Y;
            const float dz=b.Z-a.Z;
            const float squared=(dx*dx+dy*dy)+dz*dz;
            if(squared>0.0f) {
                const float half=squared*0.5f;
                float inverse=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(squared)>>1));
                inverse=inverse*(1.5f-(half*inverse)*inverse);
                inverse=(1.5f-(half*inverse)*inverse)*inverse;
                dx*=inverse;dy*=inverse;
            }
            const float perpendicular=-dy;
            Path_Point_UV start{mid_x+perpendicular*10.0f,dx*10.0f+mid_y,0.0f+mid_z};
            Path_Point_UV end{b.X-perpendicular*10.0f,b.Y-dx*10.0f,b.Z-0.0f};
            display->Markers.First[next-display->FirstIndex]=create(&start,&end);
        }
    }

}
REIMPL_REPLACE(0x140539c70, leaf::Set_Path_Display_Visible_UV);
}
