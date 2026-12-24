#include "game/modes/perception_grid_lists.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/maps/catalog.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ai/goal_manager.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/custom_image.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/texture_rect.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/model_access.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
// Original names unknown; names describe the recovered behavior.
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
// Context supplies its owner at +58; owner supplies a virtual list provider at +40.
struct Context_UH { std::uint8_t Pad[0x58]; void* Owner; };
static_assert(offsetof(Context_UH, Owner)==0x58);
struct List_Owner_UH { std::uint8_t Pad[0x40]; void* Provider; };
static_assert(offsetof(List_Owner_UH, Provider)==0x40);
struct Evaluator_UH { std::uint8_t Pad[0x98]; void* Object; };
static_assert(offsetof(Evaluator_UH, Object)==0x98);
// Formation's destruction sequence treats the trailing +10 object as a member.
struct Formation_UH { void* Vtable; void* Chain; std::uint8_t Member[0x280]; };
static_assert(offsetof(Formation_UH, Member)==0x10);
struct Object_List_UH { std::uint8_t Pad[0x40]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Object_List_UH, Objects)==0x40);
struct Object_Id_UH { std::uint8_t Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(Object_Id_UH, Id)==0x50);
struct Block_Status_UH {
    std::uint8_t Pad[0x30]; std::uint8_t Identity[0x10]; void* Membership;
    std::uint64_t Reference; std::uint8_t Flag50; std::uint8_t Flag51;
    std::uint8_t Pad52[2]; std::uint32_t Value;
};
static_assert(offsetof(Block_Status_UH, Identity)==0x30);
static_assert(offsetof(Block_Status_UH, Membership)==0x40);
static_assert(offsetof(Block_Status_UH, Reference)==0x48);
static_assert(offsetof(Block_Status_UH, Flag50)==0x50);
static_assert(offsetof(Block_Status_UH, Flag51)==0x51);
static_assert(offsetof(Block_Status_UH, Value)==0x54);
struct Steam_Context_UH { std::uint8_t Pad[0x20]; void* Metadata; };
static_assert(offsetof(Steam_Context_UH, Metadata)==0x20);
struct Mapping_UH { void* Buffer; HANDLE Handle; std::uint64_t Size; };
static_assert(offsetof(Mapping_UH, Handle)==8);
static_assert(offsetof(Mapping_UH, Size)==0x10);
}
namespace leaf {
void Register_Hardpoint_Opportunity_Callback_UH() {
    Set_Deferred_Callback_UB(0x11,const_cast<char*>("Hardpoint_Opportunity_Target_Acquired"));
}
REIMPL_REPLACE(0x14001b1a0,leaf::Register_Hardpoint_Opportunity_Callback_UH);
void Register_Unit_No_Threat_Callback_UH() {
    Set_Deferred_Callback_UB(0x17,const_cast<char*>("Unit_No_Threat"));
}
REIMPL_REPLACE(0x14001b320,leaf::Register_Unit_No_Threat_Callback_UH);
void* Delete_Formation_UH(void* self,std::uint32_t flags) {
    auto* s=static_cast<Formation_UH*>(self);
    engine::modes::Install_Formation_Table(s);
    Reset_Formation_TY(s);
    Clear_Formation_Primary_PN(s->Member);
    Clear_Formation_Secondary_PN(s->Member);
    Destroy_Formation_QK(s->Member);
    engine::lua::Install_Script_Proxy_Listener_Base(s);
    reinterpret_cast<MultiLinkedListMember*>(s)->MultiLinkedListMember::Unlink_All();
    if(flags&1) game_stl::Game_Delete(s,0x290);
    return s;
}
REIMPL_REPLACE(0x14040e070,leaf::Delete_Formation_UH);
bool Sum_Object_Income_UH(void* self,void* context,double* output) {
    void* provider=static_cast<List_Owner_UH*>(static_cast<Context_UH*>(context)->Owner)->Provider;
    // Signature from call site 14066990f: rcx receiver; other registers are not defined arguments.
    using GetList=game_stl::Vector<void*>*(*)(void*);
    auto* list=(*static_cast<GetList**>(provider))[8](provider);
    *output=0.0;
    std::uint32_t i=0;
    if(list->Last-list->First != 0) do {
        void* object=list->First[i];
        // Signature from call sites 14066994a/140669969: rcx receiver only; rdx at the latter is vtable scratch.
        using GetObject=void*(*)(void*);
        void* first=(*static_cast<GetObject**>(object))[6](object);
        // Signature from call site 140669958: rcx receiver, edx=3; r8 is vtable scratch.
        using GetBehavior=void*(*)(void*,std::uint32_t);
        void* behavior=(*static_cast<GetBehavior**>(first))[2](first,3);
        object=list->First[i];
        void* second=(*static_cast<GetObject**>(object))[6](object);
        const float value=Compute_Total_Income_TY(behavior,second,static_cast<Evaluator_UH*>(self)->Object);
        ++i;
        *output=static_cast<double>(value)+*output;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(list->Last-list->First));
    return true;
}
REIMPL_REPLACE(0x1406698f0,leaf::Sum_Object_Income_UH);
void Set_Steam_Metadata_Number_UH(void*,std::uint64_t id,const void* key,double value) {
    game_stl::String text{}; game_stl::Construct_Empty(&text);
    Format_String_UA(&text,"%f",value);
    using Init=Steam_Context_UH*(*)(void*);
    auto* context=engine::steam::Context_Call<Init>();
    void* receiver=context->Metadata;
    // Signature from call site 14006d973: rcx receiver, rdx=id, r8=key bytes, r9=formatted bytes; result ignored.
    using Set=void(*)(void*,std::uint64_t,const char*,const char*);
    (*static_cast<Set**>(receiver))[20](receiver,id,static_cast<const game_stl::String*>(key)->c_str(),text.c_str());
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14006d900,leaf::Set_Steam_Metadata_Number_UH);
std::uint32_t Launch_Mod_UH(const void* mod) {
    auto* name=static_cast<const game_stl::String*>(mod);
    leaf::Debug_Printf_RZ("%s -- Launching Mod: %s\012","LoadModDialogClass::Launch_Mod",name->c_str());
    game_stl::String text{}; game_stl::Construct_Empty(&text);
    using GetPid=DWORD(WINAPI*)();
    Format_String_UA(&text,"PGCC_%d",(*reimpl::at<GetPid>(reimpl::Import::KERNEL32_GetCurrentProcessId))());
    Mapping_UH mapping{nullptr,INVALID_HANDLE_VALUE,0};
    bool success=false;
    if(Create_IPC_Mapping_PO(text.c_str(),&mapping,0x1000)) {
        Format_String_UA(&text,"RELAUNCH MODPATH=Mods/%s",name->c_str());
        const auto written=static_cast<std::uint32_t>(Write_Shared_Ring_CN(&mapping,text.c_str(),static_cast<std::uint32_t>(text.Size)+1,0xffffffff));
        Close_Shared_Memory_CN(&mapping);
        success=static_cast<std::uint64_t>(written)==text.Size+1;
    }
    if(mapping.Handle!=INVALID_HANDLE_VALUE) {
        using Close=BOOL(WINAPI*)(HANDLE);
        (*reimpl::at<Close>(reimpl::Import::KERNEL32_CloseHandle))(mapping.Handle);
    }
    mapping.Handle=INVALID_HANDLE_VALUE;
    game_stl::Tidy(&text);
    return success;
}
REIMPL_REPLACE(0x1400245e0,leaf::Launch_Mod_UH);
std::uint32_t Load_Block_Status_UH(void* self,void* context,void* input) {
    auto* s=static_cast<Block_Status_UH*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,input)); break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 2: {
                    std::uint64_t identity=0;
                    result &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr));
                    foundation::register_saved_identity(identity,self?reinterpret_cast<std::uint64_t>(s->Identity):0);
                    break;
                }
                case 3:
                    result &= static_cast<std::uint8_t>(reader->Read(&s->Reference,8,nullptr));
                    if(s->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&s->Reference),s->Reference,0,0);
                    break;
                case 4: reader->Read(&s->Flag50,1,nullptr); break;
                case 5: reader->Read(&s->Flag51,1,nullptr); break;
                case 6: reader->Read(&s->Value,4,nullptr); break;
                default: result=0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 7: result &= static_cast<std::uint8_t>(Load_Membership_List_UC(input,&s->Membership)); break;
        default: result=0; break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1406b0550,leaf::Load_Block_Status_UH);
void Set_Planet_Row_UH(std::int32_t row,std::uint8_t visible) {
    game_stl::String name{}; game_stl::Construct_Empty(&name);
    auto* manager=engine::ui::Primary_GUI_Field<void,0>();
    auto id=[] {return *reimpl::at<std::int32_t>(0x140a1222c);};
    auto show=[&](std::uint8_t v) {Set_Gadget_Visible_NY(manager,id(),reinterpret_cast<const std::string*>(&name),v);};
    auto action=[&](engine::ui::Named_Custom_Image_Action operation) {operation(manager,id(),&name);};
    Format_String_UA(&name,"IDC_PLANET_NAME%d",row); show(visible);
    Format_String_UA(&name,"IDC_PLANET_ICON%d",row);
    action(&engine::ui::Clear_Named_Custom_Image_Tint); show(0); action(&engine::ui::Clear_Named_Custom_Image_Border_Color);
    for(std::int32_t i=0;i<15;++i) {
        Format_String_UA(&name,"IDC_ROW%d_FLEET%d",row,i);
        action(&engine::ui::Clear_Named_Custom_Image_Tint); show(0); action(&engine::ui::Clear_Named_Custom_Image_Border_Color);
        game_stl::WString empty{}; empty.Capacity=7;
        reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&empty,reimpl::at<const wchar_t>(0x1407ff7e8),0);
        engine::ui::Set_Named_Custom_Image_Caption(manager,id(),&name,&empty);
        game_stl::Tidy(&empty);
    }
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1401171d0,leaf::Set_Planet_Row_UH);
void* Describe_Object_List_UH(void* self,void* output) {
    auto* text=static_cast<game_stl::String*>(output);
    text->Capacity=15; text->Size=8; std::memcpy(text->Buffer,"Objects:",9);
    // Signature from call sites 1405c6fa8/1405c6fe9/1405c70b2: rcx receiver only, pointer result.
    using Get=Object_List_UH*(*)(void*);
    auto get=[&] {return (*static_cast<Get**>(self))[6](self);};
    auto* list=get();
    std::uint32_t i=0;
    if(list->Objects.Last-list->Objects.First!=0) do {
        game_stl::String part{}; game_stl::Construct_Empty(&part);
        list=get();
        Format_String_UA(&part," %d",static_cast<Object_Id_UH*>(list->Objects.First[i])->Id);
        if(text->Capacity-text->Size<part.Size) Grow_String_Append_SW(text,part.Size,0,part.c_str(),part.Size);
        else {
            const auto old=text->Size; text->Size+=part.Size;
            char* data=text->Capacity>=16?text->Pointer:text->Buffer;
            std::memmove(data+old,part.c_str(),part.Size); data[old+part.Size]=0;
        }
        game_stl::Tidy(&part); ++i; list=get();
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(list->Objects.Last-list->Objects.First));
    return output;
}
REIMPL_REPLACE(0x1405c6f60,leaf::Describe_Object_List_UH);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>
namespace {
// Story event string and its two parameter arrays, as used by 140465cf0/14045dcf0.
struct Story_Parameters_UH {
    std::uint8_t Pad00[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> First;
    game_stl::Vector<game_stl::String> Second;
};
static_assert(offsetof(Story_Parameters_UH,Name)==0x18);
static_assert(offsetof(Story_Parameters_UH,First)==0x360);
static_assert(offsetof(Story_Parameters_UH,Second)==0x378);
struct Player_UH {std::uint8_t Pad00[0x68]; game_stl::String* Faction; std::uint8_t Pad70[0x14]; std::int32_t Level;};
static_assert(offsetof(Player_UH,Faction)==0x68);
static_assert(offsetof(Player_UH,Level)==0x84);
struct Cost_Record_UH { std::uint8_t Pad00[0x28]; float Multiplier; std::uint8_t Pad2c[0x24]; void* Faction; };
static_assert(offsetof(Cost_Record_UH,Multiplier)==0x28);
static_assert(offsetof(Cost_Record_UH,Faction)==0x50);
struct Cost_Type_UH {std::uint8_t Pad[0x800]; float Extra;};
static_assert(offsetof(Cost_Type_UH,Extra)==0x800);
struct Eval_Object_UH {
    std::uint8_t Pad00[0x18]; std::uint8_t Membership[0x20]; std::uint8_t Signals[0x20];
    std::int32_t Owner; std::uint8_t Pad5c[0x4c]; void* Behavior;
    std::uint8_t Padb0[0x40]; void* Data;
    std::uint8_t Padf8[0x1a0]; void* Type;
    std::uint8_t Pad2a0[0x100]; std::uint8_t Flags;
};
static_assert(offsetof(Eval_Object_UH,Membership)==0x18);
static_assert(offsetof(Eval_Object_UH,Signals)==0x38);
static_assert(offsetof(Eval_Object_UH,Owner)==0x58);
static_assert(offsetof(Eval_Object_UH,Behavior)==0xa8);
static_assert(offsetof(Eval_Object_UH,Data)==0xf0);
static_assert(offsetof(Eval_Object_UH,Type)==0x298);
static_assert(offsetof(Eval_Object_UH,Flags)==0x3a0);
struct Dynamic_Objects_UH { void* Vtable; Eval_Object_UH** Data; std::int32_t Count; };
static_assert(offsetof(Dynamic_Objects_UH,Data)==8);
static_assert(offsetof(Dynamic_Objects_UH,Count)==0x10);
struct Context_Owner_UH {std::uint8_t Pad[0x50]; void* Player;};
static_assert(offsetof(Context_Owner_UH,Player)==0x50);
struct Modifier_Source_UH {std::uint8_t Pad[0x178]; float Amount; std::int32_t Index;};
static_assert(offsetof(Modifier_Source_UH,Amount)==0x178);
static_assert(offsetof(Modifier_Source_UH,Index)==0x17c);
struct Modifier_Data_UH {std::uint8_t Pad[0x138]; void* Modifiers;};
static_assert(offsetof(Modifier_Data_UH,Modifiers)==0x138);
struct Modifier_Target_UH {std::uint8_t Pad[0xa0]; std::uint8_t Map[1];};
static_assert(offsetof(Modifier_Target_UH,Map)==0xa0);
struct Named_Type_UH {std::uint8_t Pad[0x120]; game_stl::String Name; std::uint8_t Pad140[0x1508]; std::uint64_t Categories;};
static_assert(offsetof(Named_Type_UH,Name)==0x120);
static_assert(offsetof(Named_Type_UH,Categories)==0x1648);
struct Behavior_State_UH {std::uint8_t Pad[0x1f0]; void* State;};
static_assert(offsetof(Behavior_State_UH,State)==0x1f0);
struct Move_Type_UH {std::uint8_t Pad[0x1e]; std::uint8_t Disabled;};
static_assert(offsetof(Move_Type_UH,Disabled)==0x1e);
struct Movement_Status_UH {std::uint8_t Pad00[0x30]; std::uint8_t Listener[0x30]; void* First; void* Second;};
static_assert(offsetof(Movement_Status_UH,Listener)==0x30);
static_assert(offsetof(Movement_Status_UH,First)==0x60);
static_assert(offsetof(Movement_Status_UH,Second)==0x68);
struct Movement_Context_UH {std::uint8_t Pad[0x78]; game_stl::Vector<void*> Objects;};
static_assert(offsetof(Movement_Context_UH,Objects)==0x78);
// Thread epoch field in the CRT TLS block, as loaded at 1406d9fd8.
struct Thread_Epoch_UH {std::uint8_t Pad[0xd4]; std::int32_t Epoch;};
static_assert(offsetof(Thread_Epoch_UH,Epoch)==0xd4);
// Separate native lifetimes for the nearest-object evaluator's shared scratch.
// Names own strings; type entries borrow directory objects. Explicit cleanup
// before first use must not register a new lifetime.
game_stl::Vector<game_stl::String> Nearest_Object_Names_Storage_UH{};
game_stl::Vector<void*> Nearest_Object_Types_Storage_UH{};
void Destroy_Nearest_Object_Names_UH() {
    if(Nearest_Object_Names_Storage_UH.First) {
        auto* end=Nearest_Object_Names_Storage_UH.Last;
        for(auto* p=Nearest_Object_Names_Storage_UH.First;p!=end;++p) game_stl::Tidy(p);
        game_stl::Free_Storage(&Nearest_Object_Names_Storage_UH);
    }
}
void Destroy_Nearest_Object_Types_UH() {
    if(Nearest_Object_Types_Storage_UH.First)
        game_stl::Free_Storage(&Nearest_Object_Types_Storage_UH);
}
template<void (*Cleanup)()>
struct Nearest_Object_Lifetime_UH {
    ~Nearest_Object_Lifetime_UH() { Cleanup(); }
};
game_stl::Vector<game_stl::String>* Nearest_Object_Names_UH() {
    static Nearest_Object_Lifetime_UH<Destroy_Nearest_Object_Names_UH> lifetime;
    return &Nearest_Object_Names_Storage_UH;
}
game_stl::Vector<void*>* Nearest_Object_Types_UH() {
    static Nearest_Object_Lifetime_UH<Destroy_Nearest_Object_Types_UH> lifetime;
    return &Nearest_Object_Types_Storage_UH;
}
void Static_Guard_UH(std::uintptr_t guard,std::uintptr_t destructor) {
    auto** blocks=reinterpret_cast<Thread_Epoch_UH**>(__readgsqword(0x58));
    auto* state=reimpl::at<std::int32_t>(guard);
    if(*state>blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::call<void>(0x14076a054,state);
        if(*state==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));
            reimpl::call<void>(0x140769ff4,state);
        }
    }
}
}
namespace leaf {
void Set_Story_Object_Parameters_UH(void* self,std::int32_t which,void* input) {
    if(which!=0 && which!=1) return;
    auto* s=static_cast<Story_Parameters_UH*>(self);
    auto* source=static_cast<game_stl::Vector<game_stl::String>*>(input);
    auto* dest=which==0?&s->First:&s->Second;
    Resize_Strings_UA(dest,0);
    std::uint32_t i=0;
    if(source->Last-source->First!=0) do {
        auto* item=source->First+i;
        if(item->Size) {
            char upper[256]; std::strcpy(upper,item->c_str());
            foundation::Uppercase(upper);
            game_stl::String name{}; game_stl::Construct_Empty(&name);
            engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]{
                Assign_String_TA(&name,upper,std::strlen(upper));
                if(dest->Last==dest->End) Insert_String_Copy_Reallocate_TD(dest,dest->Last,&name);
                else {Copy_String_Construct(dest->Last,&name); ++dest->Last;}
                if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),upper))
                    Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid object name %s\015\012",s->Name.c_str(),upper);
            });
        }
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(source->Last-source->First));
}
REIMPL_REPLACE(0x140465cf0,leaf::Set_Story_Object_Parameters_UH);
void Replace_Story_Object_Parameters_UH(void* self,const void* match,const void* replacement) {
    auto* s=static_cast<Story_Parameters_UH*>(self);
    auto* from=static_cast<const game_stl::String*>(match);
    auto* to=static_cast<const game_stl::String*>(replacement);
    for(auto* v:{&s->Second,&s->First}) {
        std::uint32_t i=0;
        if(v->Last-v->First!=0) do {
            auto* item=v->First+i;
            if(item->Size==from->Size && std::memcmp(item->c_str(),from->c_str(),item->Size)==0) {
                if(item!=to) Assign_String_TA(item,to->c_str(),to->Size);
                Story_Log_Printf_NL("EVENT %s, replacing %s with %s\015\012",s->Name.c_str(),from->c_str(),to->c_str());
            }
            ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(v->Last-v->First));
    }
    Replace_Story_Parameters_UC(self,match,replacement);
}
REIMPL_REPLACE(0x14045dcf0,leaf::Replace_Story_Object_Parameters_UH);
std::uintptr_t Evaluate_Minimum_Cost_UH(void* self,std::uintptr_t context,double* output) {
    auto* s=static_cast<Evaluator_UH*>(self);
    if(!s->Object) return context & ~std::uintptr_t{0xff};
    game_stl::String name{}; game_stl::Construct_Empty(&name);
    bool result=false;
    if(Find_Typed_Name_UC(reinterpret_cast<void*>(context),*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dec>(),&name)) {
        void* named=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
        auto* player=named?leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),named):nullptr;
        if(player) {
            *output=9.999999843067494e17;
            for(std::int32_t i=0;i<engine::resources::Black_Market_Items().ActiveCount;++i) {
                auto* entry=reinterpret_cast<Cost_Record_UH*>(engine::resources::Black_Market_Item_At(&engine::resources::Black_Market_Items(),i));
                if(!entry) continue;
                auto owner=[&] {return static_cast<Player_UH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Eval_Object_UH*>(s->Object)->Owner));};
                auto* p=owner();
                if(entry->Faction!=(p?p->Faction:nullptr) || reimpl::original<bool(*)(void*,void*)>(0x140282070)(player,entry)) continue;
                double cost=static_cast<double>(leaf::Get_Field_11c_Or_90_Entry(entry,0));
                p=owner();
                const auto level=leaf::Select_Int_58_Or_118_Entry(entry,0);
                if(p->Level<level) cost*=static_cast<double>(entry->Multiplier);
                // MINSD chooses its second operand for unordered comparisons.
                *output=*output<cost?*output:cost;
            }
            *output=static_cast<double>(static_cast<Cost_Type_UH*>(static_cast<Eval_Object_UH*>(s->Object)->Type)->Extra)+*output;
            result=true;
        }
    }
    game_stl::Tidy(&name); return result;
}
REIMPL_REPLACE(0x14065e5e0,leaf::Evaluate_Minimum_Cost_UH);
bool Evaluate_Group_Membership_UH(void* self,void* context,double* output) {
    auto* s=static_cast<Evaluator_UH*>(self);
    if(!s->Object) return false;
    auto* groups=static_cast<Dynamic_Objects_UH*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(s->Object));
    if(!groups) return false;
    if(groups->Count!=0) {
        
        auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3ab20));
        if(names->Last-names->First!=0) {
            auto* first=names->First; auto* last=names->Last;
            for(auto* n=first;n!=last;++n) game_stl::Tidy(n);
            names->Last=first;
        }
        Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43dec>(),names);
        void* player=static_cast<Context_Owner_UH*>(static_cast<Context_UH*>(context)->Owner)->Player;
        for(std::int32_t i=0;i<groups->Count;++i) {
            if((groups->Data[i]->Flags&2)!=0 || Get_Object_Gate(groups->Data[i])) continue;
            // Signature from call site 1406da0f4: rcx evaluator, rdx group, r8 player; AL tested.
            using Accept=bool(*)(void*,void*,void*);
            if(!(*static_cast<Accept**>(self))[11](self,groups->Data[i],player)) continue;
            if(names->Last-names->First==0) {*output=1.0; return true;}
            std::uint32_t j=0;
            do {
                auto* owner=static_cast<Player_UH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),groups->Data[i]->Owner));
                auto* first=names->First;
                auto* key=first+j; auto* faction=owner->Faction;
                if(key->Size==faction->Size && std::memcmp(key->c_str(),faction->c_str(),key->Size)==0) {*output=1.0;return true;}
                ++j;
                if(static_cast<std::uint64_t>(j)>=static_cast<std::uint64_t>(names->Last-first)) break;
            } while(true);
        }
    }
    *output=0.0; return true;
}
REIMPL_REPLACE(0x1406d9f80,leaf::Evaluate_Group_Membership_UH);
void Apply_Object_Modifier_UH(void* self,void* source,void* target) {
    auto* s=static_cast<Modifier_Source_UH*>(self);
    auto* obj=static_cast<Eval_Object_UH*>(target);
    void* modifiers=static_cast<Modifier_Data_UH*>(obj->Data)->Modifiers;
    if(!modifiers) return;
    game_stl::String key{}; key.Capacity=15;key.Size=8;std::memcpy(key.Buffer,"Corvette",9);
    const auto categories=static_cast<Named_Type_UH*>(obj->Type)->Categories;
    std::uint64_t mask;
    void* category=*reimpl::at<void*>(0x140b31020);
    // Signature from call site 1407102f9: rcx receiver, rdx string, r8 output mask; return ignored.
    using Lookup=void(*)(void*,void*,std::uint64_t*);
    (*static_cast<Lookup**>(category))[1](category,&key,&mask);
    game_stl::Tidy(&key);
    float value;
    if((mask&categories)!=0 && !::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(target))) value=s->Amount * -2.0f;
    else value=-s->Amount;
    Copy_String_Construct(&key,&static_cast<Named_Type_UH*>(static_cast<Eval_Object_UH*>(source)->Type)->Name);
    const char* name=key.c_str();
    std::uint8_t object_key[32];
    void* initialized=Init_Object_Key_From_Name(self,object_key,source,0);
    Set_Keyed_Modifier_UA(static_cast<Modifier_Target_UH*>(modifiers)->Map,reinterpret_cast<const std::uint32_t*>(&value),&s->Index,initialized,name,-1.0f);
    Clear_Object_Key_Record(object_key);
    game_stl::Tidy(&key);
    if(obj->Behavior && static_cast<Behavior_State_UH*>(obj->Behavior)->State)
        Reset_State_If_Last_Item_Unready(static_cast<Behavior_State_UH*>(obj->Behavior)->State);
}
REIMPL_REPLACE(0x140710280,leaf::Apply_Object_Modifier_UH);
void Initialize_Movement_Membership_UH(void* self) {
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 14073a665: rcx manager only; full RAX tested and used.
    using GetMode=void*(*)(void*);
    void* mode=(*static_cast<GetMode**>(manager))[69](manager);
    if(!mode) return;
    // Two independent lists own their links, never the borrowed game objects.
    // The ambush status deletes both through slot 1 on teardown.
    auto* s=static_cast<Movement_Status_UH*>(self);
    s->First=engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects);
    s->Second=engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects);
    auto* context=reinterpret_cast<Movement_Context_UH*>(tiny::Get_Qword_Field<0x28>(self));
    for(std::int32_t i=0;i<static_cast<std::int32_t>(context->Objects.Last-context->Objects.First);++i) {
        void* wrapper;
        auto** result=static_cast<void**>(Get_Entry_To_Out_Then_Slot0_Entry(context,&wrapper,static_cast<std::uint32_t>(i)));
        void* entry=*result;
        if(wrapper) {
            // Signature from call site 14073a790: rcx smart-pointer receiver only, return ignored.
            using Release=void(*)(void*);(*static_cast<Release**>(wrapper))[1](wrapper);
        }
        if(!entry) continue;
        auto* object=::engine::lua::Wrapped_Object_Value<Eval_Object_UH*>(entry);
        if(!object || static_cast<Move_Type_UH*>(GameObject_Get_Effective_Type_OV(object))->Disabled || GameObject_Has_Active_Locomotion_PF(object) || !Can_Move_Object_PU(mode,object)) continue;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signals,11,0);
        for(std::int32_t signal:{9,10,11,16,26}) Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signals,s->Listener,signal);
        Attach_Intrusive_Membership_BP(s->Second,object->Membership,1);
    }
}
REIMPL_REPLACE(0x14073a650,leaf::Initialize_Movement_Membership_UH);
}

#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <bit>
namespace {
struct Heading_Object_UH {std::uint8_t Pad00[0x78]; float Position[3]; float Heading[3]; std::uint8_t Pad90[0x18]; void* Path; std::uint8_t Padb0[0x1e8]; void* Type;};
static_assert(offsetof(Heading_Object_UH,Position)==0x78);
static_assert(offsetof(Heading_Object_UH,Heading)==0x84);
static_assert(offsetof(Heading_Object_UH,Path)==0xa8);
static_assert(offsetof(Heading_Object_UH,Type)==0x298);
struct Heading_Holder_UH {std::uint8_t Pad[0x28]; Heading_Object_UH* Object;};
static_assert(offsetof(Heading_Holder_UH,Object)==0x28);
struct Path_Heading_UH {std::uint8_t Pad[0x60]; std::uint32_t Index; std::uint8_t Pad64[9]; std::uint8_t Ready;};
static_assert(offsetof(Path_Heading_UH,Index)==0x60);
static_assert(offsetof(Path_Heading_UH,Ready)==0x6d);
struct Shadow_Owner_UH {std::uint8_t Pad[0x860]; void* Shadow; std::uint8_t Pad868[0xe8]; float Radius;};
static_assert(offsetof(Shadow_Owner_UH,Shadow)==0x860);
static_assert(offsetof(Shadow_Owner_UH,Radius)==0x950);
struct Shadow_Manager_UH {std::uint8_t Pad[0x338]; void* Parent;};
static_assert(offsetof(Shadow_Manager_UH,Parent)==0x338);
struct Shadow_Faction_UH {std::uint8_t Pad[0x2d38]; game_stl::String Name; float Color[4];};
static_assert(offsetof(Shadow_Faction_UH,Name)==0x2d38);
static_assert(offsetof(Shadow_Faction_UH,Color)==0x2d58);
struct Shadow_UH {std::uint8_t Pad00[0x94]; std::uint8_t Enabled; std::uint8_t Pad95[0x1b]; float Scale; std::uint8_t Padb4[4]; float Color[4]; std::uint8_t Padc8[0x18]; std::uint32_t Index;};
static_assert(offsetof(Shadow_UH,Enabled)==0x94);
static_assert(offsetof(Shadow_UH,Scale)==0xb0);
static_assert(offsetof(Shadow_UH,Color)==0xb8);
static_assert(offsetof(Shadow_UH,Index)==0xe0);
// Shared gadget prefix copied by the IME editbox factory.
struct Gadget_Prefix_UH {
    void* Vtable; std::uint32_t Id; std::uint8_t Pad0c[4]; game_stl::String Name;
    std::uint32_t Kind; float Rectangle[4]; std::uint32_t Values[4]; std::uint8_t Pad54[4]; game_stl::WString Text;
};
static_assert(sizeof(Gadget_Prefix_UH)==0x78);
static_assert(offsetof(Gadget_Prefix_UH,Id)==8);
static_assert(offsetof(Gadget_Prefix_UH,Name)==0x10);
static_assert(offsetof(Gadget_Prefix_UH,Kind)==0x30);
static_assert(offsetof(Gadget_Prefix_UH,Rectangle)==0x34);
static_assert(offsetof(Gadget_Prefix_UH,Values)==0x44);
static_assert(offsetof(Gadget_Prefix_UH,Text)==0x58);
struct IME_Editbox_UH {
    Gadget_Prefix_UH Prefix; std::uint8_t Pad78[0x218]; std::uint16_t State290; std::uint8_t State292;
    std::uint8_t Pad293[5]; std::uint8_t WordBuffer[0x28]; std::uint16_t State2c0;
    std::uint8_t Pad2c2[2]; std::uint32_t State2c4; std::uint8_t State2c8; std::uint8_t Pad2c9[3];
    std::uint32_t State2cc[2]; std::uint8_t Pad2d4[4]; std::uint8_t Primitives[4][0x40];
    struct Vector {void* Vtable;std::uint64_t CapacityCount;void* Data;} Draws,Texts,ExtraTexts;
};
static_assert(offsetof(IME_Editbox_UH,State290)==0x290);
static_assert(offsetof(IME_Editbox_UH,State292)==0x292);
static_assert(offsetof(IME_Editbox_UH,WordBuffer)==0x298);
static_assert(offsetof(IME_Editbox_UH,State2c0)==0x2c0);
static_assert(offsetof(IME_Editbox_UH,State2c4)==0x2c4);
static_assert(offsetof(IME_Editbox_UH,State2c8)==0x2c8);
// The packed qword at +2cc is represented by two named dwords below when assigned.
// Use a packed type because the original qword is not naturally aligned.
}
namespace {
static_assert(offsetof(IME_Editbox_UH,State2cc)==0x2cc);
static_assert(offsetof(IME_Editbox_UH,Primitives)==0x2d8);
static_assert(offsetof(IME_Editbox_UH,Draws)==0x3d8);
static_assert(offsetof(IME_Editbox_UH,Texts)==0x3f0);
static_assert(offsetof(IME_Editbox_UH,ExtraTexts)==0x408);
static_assert(sizeof(IME_Editbox_UH)==0x420);
struct Ability_Record_UH {std::uint8_t Pad[0x2b]; std::uint8_t HasTooltip; std::uint8_t Pad2c[4];};
static_assert(sizeof(Ability_Record_UH)==0x30);
static_assert(offsetof(Ability_Record_UH,HasTooltip)==0x2b);
struct Ability_Override_UH {std::uint8_t Pad[0x1e0]; game_stl::String Text;};
static_assert(offsetof(Ability_Override_UH,Text)==0x1e0);
}
namespace leaf {
bool Check_Path_Heading_UH(void* self,std::uint32_t* output) {
    auto* holder=static_cast<Heading_Holder_UH*>(self);
    void* path=holder->Object->Path;
    if(path) {
        auto* ticket=static_cast<Path_Heading_UH*>(collision::Collision_Last_Ticket(path));
        auto state=[&](std::uint32_t value) {tiny::Set_Dword_Field<0x48>(path,value);};
        if(!ticket) {state(0x23);return true;}
        if(!ticket->Ready) {state(0x25);return true;}
        void* type=holder->Object->Type;
        if(type) {
            const float threshold=Scaled_Field_38C_By_Mode(type);
            float current[3];std::memcpy(current,holder->Object->Heading,12);
            float desired[3]={0,0,0};
            auto* last=static_cast<Path_Heading_UH*>(collision::Collision_Last_Ticket(holder->Object->Path));
            if(!last) std::memcpy(desired,holder->Object->Heading,12);
            else {
                // Original stack local +60..+70: four floats, before saved XMM11.
                float steering[4];
                Compute_Path_Heading_UA(self,last,last->Index,holder->Object->Position,1,0,desired,steering);
            }
            const bool close=reimpl::original<bool(*)(const float*,const float*,float)>(0x14020afe0)(current,desired,threshold);
            // Original constants: pi at 1408007dc, two at 1408007d4, 360 at 1408007f4.
            const float factor=(3.1415927410125732421875f*2.0f)/360.0f;
            auto tiny=[](float a) {return (std::bit_cast<std::uint32_t>(a)&0x7f800000)<=0x1d000000;};
            auto sine=[&](float a) {return tiny(a)?a:foundation::Sine(a);};
            auto cosine=[&](float a) {return tiny(a)?1.0f:foundation::Cosine(a);};
            const float a=factor*current[2]; const float sa=sine(a);const float ca=cosine(a);
            const float b=factor*desired[2];const float sb=sine(b);const float cb=cosine(b);
            const float dot=cb*ca+sb*sa;
            const float limit=reimpl::original<float(*)(void*)>(0x140371310)(type);
            const float coslimit=cosine(limit*factor);
            bool aligned=false;
            if(dot>coslimit) {
                auto* record=static_cast<const float*>(Gated_Vector_Element_JN(ticket,ticket->Index));
                aligned=record[1]==1.0f;
            }
            state(close||aligned?0x21:0x20);return false;
        }
    }
    *output=0x80650001;return true;
}
REIMPL_REPLACE(0x14063a560,leaf::Check_Path_Heading_UH);
void Ensure_Shadow_Blob_UH(void* self) {
    auto* s=static_cast<Shadow_Owner_UH*>(self);
    if(s->Shadow || 0.0f>=s->Radius) return;
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(manager) {
        // Signature from call site 1400352be: rcx manager only, EAX compared with 1.
        using GetMode=std::int32_t(*)(void*);mode=(*static_cast<GetMode**>(manager))[28](manager);
        manager=*engine::modes::Manager_Field<void*,0x38>();
    }
    if(mode!=1 || !manager) return;
    void* parent=static_cast<Shadow_Manager_UH*>(manager)->Parent;
    if(!parent || s->Shadow) return;
    auto* player=static_cast<Player_UH*>(Current_Pointer(::players::Primary_Field<void>()));
    auto* faction=reinterpret_cast<Shadow_Faction_UH*>(player->Faction);
    if(!faction) return;
    game_stl::String name;Copy_String_Construct(&name,&faction->Name);
    if(name.Size) {
        const auto index=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&name);
        // Signature from call sites 1400353d0/14003546c: rcx smart-pointer receiver only.
        using Ref=void(*)(void*);
        auto release=[](void* p) {(*static_cast<Ref**>(p))[1](p);};
        if(index) {
            void* memory=game_stl::Game_New(0x148);
            void* blob=memory?Construct_Shadow_Blob_TY(memory):nullptr;
            void* current=s->Shadow;
            if(current!=blob) {
                if(current) release(current);
                s->Shadow=blob;current=blob;
                if(blob) {
                    // Signature from call site 1400353e5: rcx new smart-pointer receiver only.
                    (*static_cast<Ref**>(blob))[0](blob);current=s->Shadow;
                }
            }
            static_cast<Shadow_UH*>(current)->Index=index;
            float color[4];Copy_Float4(color,faction->Color);
            auto* shadow=static_cast<Shadow_UH*>(s->Shadow);
            std::memcpy(shadow->Color,color,16);

            static_cast<Shadow_UH*>(s->Shadow)->Scale=1.0f;
            static_cast<Shadow_UH*>(s->Shadow)->Enabled=1;
            Set_Byte_2c_Unless_Owner_Thread(s->Shadow,0);
            Append_Child_And_Set_Owner_BS(parent,s->Shadow);
        } else if(s->Shadow) {release(s->Shadow);s->Shadow=nullptr;}
    }
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140035280,leaf::Ensure_Shadow_Blob_UH);
void* Clone_IME_Editbox_UH(void* self) {return engine::ui::Clone_IME_Editbox(self);}

REIMPL_REPLACE(0x1401f3fd0,leaf::Clone_IME_Editbox_UH);
void* Get_Ability_Tooltip_Key_UH(void* self,void* output,std::int32_t index,void* object) {
    auto* result=static_cast<game_stl::String*>(output);
    if(!object) {result->Pointer=nullptr;result->Capacity=15;result->Size=0;return output;}
    const auto ability=collision::Type_Behavior_Index(object,index);
    auto* records=static_cast<Ability_Record_UH*>(self);
    if(ability>0x4c || !records[ability].HasTooltip) {result->Pointer=nullptr;result->Capacity=15;result->Size=0;return output;}
    auto* override_text=reimpl::original<Ability_Override_UH*(*)(void*,std::int32_t)>(0x140374b90)(object,index);
    if(override_text && override_text->Text.Size) {Copy_String_Construct(output,&override_text->Text);return output;}
    auto* prefix=static_cast<char*>(game_stl::Game_New(32));std::memcpy(prefix,"TEXT_TOOLTIP_ABILITY_\000",22);
    game_stl::String suffix{};suffix.Size=12;suffix.Capacity=15;std::memcpy(suffix.Buffer,"_DESCRIPTION\000",13);
    game_stl::String name;
    void* enumerator=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
    // Signature from call site 14043ed72: rcx enum receiver, rdx string output, r8d ability; result ignored.
    using GetName=void(*)(void*,void*,std::uint32_t);
    (*static_cast<GetName**>(enumerator))[5](enumerator,&name,ability);
    if(!name.Size) {
        std::memcpy(output,&name,32);name.Size=0;name.Capacity=15;name.Buffer[0]=0;
    } else {
        if(name.Size>0x7fffffffffffffeaULL) leaf::Throw_Vector_Too_Long_RW();
        game_stl::String combined{};
        const auto length=name.Size+21;
        auto capacity=length|std::uint64_t{15};
        if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        else if(capacity<22) capacity=22;
        combined.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));combined.Size=length;combined.Capacity=capacity;
        std::memcpy(combined.Pointer,prefix,21);std::memmove(combined.Pointer+21,name.c_str(),name.Size);combined.Pointer[length]=0;
        Concatenate_And_Move_String_TY(output,&combined,&suffix);
        game_stl::Tidy(&combined);game_stl::Tidy(&name);game_stl::Tidy(&suffix);
    }
    game_stl::Game_Delete(prefix,32);return output;
}
REIMPL_REPLACE(0x14043ec50,leaf::Get_Ability_Tooltip_Key_UH);
}

#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
struct Name_Map_Node_UH {Name_Map_Node_UH* Next;Name_Map_Node_UH* Previous;game_stl::String Key;void* Value;};
static_assert(offsetof(Name_Map_Node_UH,Key)==0x10);
static_assert(offsetof(Name_Map_Node_UH,Value)==0x30);
struct Name_Map_Bucket_UH {Name_Map_Node_UH* First;Name_Map_Node_UH* Last;};
struct Name_Map_UH {std::uint8_t Pad[8];std::uint64_t Hasher;Name_Map_Node_UH* Head;std::uint64_t Size;Name_Map_Bucket_UH* Buckets;void* Last;void* End;std::uint64_t Mask;};
static_assert(offsetof(Name_Map_UH,Hasher)==8);
static_assert(offsetof(Name_Map_UH,Head)==0x10);
static_assert(offsetof(Name_Map_UH,Buckets)==0x20);
static_assert(offsetof(Name_Map_UH,Mask)==0x38);
void* Find_Template_Name_UH(Name_Map_UH* map,const game_stl::String* input) {
    auto* key=static_cast<game_stl::String*>(leaf::Uppercase_Thread_String_UB(input));
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&map->Hasher),reinterpret_cast<const std::string*>(key));
    const auto bucket=map->Buckets[static_cast<std::uint64_t>(hash)&map->Mask];
    auto* node=bucket.Last;
    auto compare=[](const game_stl::String& a,const game_stl::String& b) {
        const auto count=a.Size<b.Size?a.Size:b.Size;const auto value=std::memcmp(a.c_str(),b.c_str(),count);
        if(value) return value;return a.Size<b.Size?-1:a.Size>b.Size?1:0;
    };
    if(node!=map->Head) for(;;) {
        if(compare(*key,node->Key)>=0) {
            if(compare(node->Key,*key)<0) break;
            if(node) return node->Value;
            break;
        }
        if(node==bucket.First) break;
        node=node->Previous;
    }
    return nullptr;
}
}
namespace leaf {
std::uint32_t Parse_AI_Template_References_UH(void*,void* cursor,void* plans,void* goals,void* categories) {
    if(static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor))<0) return 1;
    std::int32_t next;
    do {
        std::string field;
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&field))<0) {return 0;}
        const bool is_name=field.size()==4 && std::memcmp(field.c_str(),"Name",4)==0;
        const bool is_goal=field.size()==9 && std::memcmp(field.c_str(),"Goal_Type",9)==0;
        const bool is_category=field.size()==13 && std::memcmp(field.c_str(),"Goal_Category",13)==0;
        if(!is_name && !is_goal && !is_category) {
            leaf::Debug_Printf_RZ("Unrecognised field type \"%s\" in AI template xml file.\012",field.c_str());
            return 0;
        }
        std::string value;
        bool success=static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&value))>=0;
        if(success && is_category) {
            void* enumerator=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
            std::uint32_t output[2];
            // Signature from call site 140672b27: rcx enum receiver, rdx string, r8 output dword; AL tested.
            using Lookup=bool(*)(void*,void*,std::uint32_t*);
            success=(*static_cast<Lookup**>(enumerator))[4](enumerator,&value,output);
            if(success && categories) {
                auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(categories);
                if(v->Last==v->End) Insert_Dword_SW(v,v->Last,output);else *v->Last++=output[0];
            }
            if(!success) leaf::Debug_Printf_RZ("%s is not a recognised goal category name when parsing AI template xml file.\012",value.c_str());
        } else if(success) {
            auto* map=(is_name?static_cast<Name_Map_UH*>(engine::ai::Plan_Registry_Slot()):static_cast<Name_Map_UH*>(engine::ai::Goal_Registry_Slot()));
            void* found=Find_Template_Name_UH(map,reinterpret_cast<const game_stl::String*>(&value));
            success=found!=nullptr;
            if(success) {
                auto* v=static_cast<game_stl::Vector<void*>*>(is_name?plans:goals);
                if(v) {if(v->Last==v->End) Insert_Qword_SV(v,v->Last,&found);else *v->Last++=found;}
            } else leaf::Debug_Printf_RZ((is_name?"Unable to find plan %s specified in AI template xml file.\012":"%s is not a recognised goal type name when parsing AI template xml file.\012"),value.c_str());
        }
        
        if(!success) {return 0;}
        next=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
        
    } while(next>=0);
    return static_cast<std::int32_t>(Xml_Cursor_Exit_To_Parent_KS_Entry(cursor))>=0;
}
REIMPL_REPLACE(0x140672660,leaf::Parse_AI_Template_References_UH);
void Populate_Mouse_Pointer_List_UH() {
    auto make_name=[] {game_stl::String name{};name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=25;name.Capacity=31;std::memcpy(name.Pointer,"IDC_MOUSE_POINTER_LISTBOX\000",26);return name;};
    auto* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto dialog=[] {return *reimpl::at<std::uint32_t>(0x140a118ec);};
    auto name=make_name();
    engine::ui::Clear_Named_Listbox_Rows(gui,dialog(),&name,0);
    game_stl::Tidy(&name);
    // Record is 0x50 bytes, including both color blocks and owned pointer.
    leaf_f::Record50 record;
    engine::ui::Construct_Listbox_Column(&record);
    record.Object_48=nullptr;
    std::memcpy(record.Vec_20,engine::graphics::Palette_Color(15),16);
    std::memcpy(record.Vec_30,engine::graphics::Palette_Color(15),16);
    for(std::int32_t i=0;i<=0x34;++i) {
        const char* text=engine::input::Cursor_Mode_Name(static_cast<std::uint32_t>(i));
        if(!text) continue;
        game_stl::String narrow{};game_stl::Construct_Empty(&narrow);Assign_String_TA(&narrow,text,std::strlen(text));
        game_stl::WString wide;
        Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));game_stl::Tidy(&narrow);
        Assign_Wide_Text_TC(&record.Name_0,wide.c_str(),wide.Size);
        game_stl::Vector<leaf_f::Record50> entries{};
        Insert_Record80_SU(&entries,0,&record);
        name=make_name();
        engine::ui::Add_Named_Listbox_Row(gui,dialog(),&name,&entries,i,0,0,1,nullptr);
        game_stl::Tidy(&name);
        if(entries.First) {
            for(auto* r=entries.First;r!=entries.Last;++r) engine::ui::Destroy_Listbox_Column(r);
            game_stl::Free_Storage(&entries);
        }
        game_stl::Tidy(&wide);
    }
    name=make_name();
    engine::ui::Select_Named_Listbox_Row(gui,dialog(),&name,0);
    game_stl::Tidy(&name);engine::ui::Destroy_Listbox_Column(&record);
}
REIMPL_REPLACE(0x1400c7130,leaf::Populate_Mouse_Pointer_List_UH);
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
namespace {
struct Hardpoint_Type_UH {std::uint8_t Pad00[0x50];std::uint8_t Mode;std::uint8_t Pad51[0x463];float Angles[3];std::uint8_t Pad4c0[4];float YawLimit;float PitchLimit;};
static_assert(offsetof(Hardpoint_Type_UH,Mode)==0x50);
static_assert(offsetof(Hardpoint_Type_UH,Angles)==0x4b4);
static_assert(offsetof(Hardpoint_Type_UH,YawLimit)==0x4c4);
static_assert(offsetof(Hardpoint_Type_UH,PitchLimit)==0x4c8);
struct Hardpoint_UH {
    std::uint8_t Pad00[0x10];void* Owner;std::uint8_t Pad18[8];Hardpoint_Type_UH* Type;std::uint8_t Pad28[4];std::int32_t Bone;
    std::uint8_t Pad30[0x10];Heading_Object_UH* Target;std::uint8_t Pad48[8];Heading_Object_UH* Secondary;
    std::uint8_t Pad58[0x3c];std::int32_t Index;std::uint8_t Pad98[4];float Default[3];Heading_Object_UH* Override;
    float Cached[3];std::uint8_t Padbc[4];Heading_Object_UH* ModeTarget;
};
static_assert(offsetof(Hardpoint_UH,Owner)==0x10);
static_assert(offsetof(Hardpoint_UH,Type)==0x20);
static_assert(offsetof(Hardpoint_UH,Bone)==0x2c);
static_assert(offsetof(Hardpoint_UH,Target)==0x40);
static_assert(offsetof(Hardpoint_UH,Secondary)==0x50);
static_assert(offsetof(Hardpoint_UH,Index)==0x94);
static_assert(offsetof(Hardpoint_UH,Default)==0x9c);
static_assert(offsetof(Hardpoint_UH,Override)==0xa8);
static_assert(offsetof(Hardpoint_UH,Cached)==0xb0);
static_assert(offsetof(Hardpoint_UH,ModeTarget)==0xc0);
struct Model_Holder_UH {std::uint8_t Pad[0x2a0];void* Model;};
static_assert(offsetof(Model_Holder_UH,Model)==0x2a0);
struct Type_Chain_UH {void* Name;Type_Chain_UH* Parent;};
static_assert(offsetof(Type_Chain_UH,Parent)==8);
struct Inactive_Faction_UH {std::uint8_t Pad[0x108];std::uint8_t Inactive;};
static_assert(offsetof(Inactive_Faction_UH,Inactive)==0x108);
struct Player_Index_UH {std::uint8_t Pad[0x4c];std::int32_t Index;};
static_assert(offsetof(Player_Index_UH,Index)==0x4c);
struct World_List_Node_UH {void* Previous;World_List_Node_UH* Next;void* Reserved;void* Member;};
static_assert(offsetof(World_List_Node_UH,Next)==8);
static_assert(offsetof(World_List_Node_UH,Member)==0x18);
struct World_List_UH {void* Vtable;World_List_Node_UH Sentinel;};
static_assert(offsetof(World_List_UH,Sentinel)==8);
struct World_Manager_UH {std::uint8_t Pad[0x88];World_List_UH** Lists;};
static_assert(offsetof(World_Manager_UH,Lists)==0x88);
struct Graph_Edge_UH {std::uint32_t Index;std::uint32_t Upper;void* Connection;};
static_assert(sizeof(Graph_Edge_UH)==0x10);
struct Graph_Node_UH {Heading_Object_UH* Object;game_stl::Vector<Graph_Edge_UH> Edges;};
static_assert(sizeof(Graph_Node_UH)==0x20);
static_assert(offsetof(Graph_Node_UH,Edges)==8);
struct Graph_Record_UH {std::uint64_t First;std::uint64_t Second;std::uint32_t Index;std::uint32_t Pad;};
static_assert(sizeof(Graph_Record_UH)==0x18);
struct Graph_UH {
    foundation::IdentityMap Map;game_stl::Vector<Graph_Node_UH*> Nodes;
    game_stl::Vector<Graph_Record_UH> Work;std::uint32_t WorkCount;std::uint8_t Pad74[4];
    game_stl::Vector<void*> Pointers;std::uint32_t PointerCount;std::uint8_t Pad94[4];
    game_stl::Vector<Graph_Record_UH> Records;std::uint8_t Padaf[0x7c];std::uint8_t Ready;std::uint8_t Pad12d[3];float Maximum;
};
static_assert(offsetof(Graph_UH,Nodes)==0x40);
static_assert(offsetof(Graph_UH,Work)==0x58);
static_assert(offsetof(Graph_UH,WorkCount)==0x70);
static_assert(offsetof(Graph_UH,Pointers)==0x78);
static_assert(offsetof(Graph_UH,PointerCount)==0x90);
static_assert(offsetof(Graph_UH,Records)==0x98);
static_assert(offsetof(Graph_UH,Ready)==0x12c);
static_assert(offsetof(Graph_UH,Maximum)==0x130);
struct Child_Owner_UH {std::uint8_t Pad[0x18];void* Objects;};
static_assert(offsetof(Child_Owner_UH,Objects)==0x18);
struct Connection_UH {std::uint8_t Pad[0x50];float Value;};
static_assert(offsetof(Connection_UH,Value)==0x50);
}
namespace leaf {
void* Get_Hardpoint_Target_Angles_UH(void* self,void* output) {
    auto* s=static_cast<Hardpoint_UH*>(self);auto* out=static_cast<float*>(output);
    if(!s->Type || !s->Owner) {out[0]=0;out[1]=0;out[2]=0;return output;}
    float original[3];std::memcpy(original,s->Type->Angles,12);
    auto fallback=[&]()->void* {std::memcpy(out,original,12);return output;};
    if(s->Index<0) return fallback();
    auto* target=s->Target;
    bool choose=false;
    if(s->Type->Mode==1) {target=s->ModeTarget;choose=true;}
    else if(target) {
        float position[3];
        auto* value= ::gameobject::Position_With_Type_Offset<float*, float*>(target,position);
        if(Within_Attachment_Angles_UC(self,value)) choose=true;
    }
    if(!choose) {
        if(s->Secondary) target=s->Secondary;
        if(s->Override) {target=s->Override;choose=true;}
    }
    if(!target) {
        if(s->Type->Mode!=1) return fallback();
        const float* angles=(s->Cached[0]==0.0f && s->Cached[1]==0.0f && s->Cached[2]==0.0f)?s->Default:s->Cached;
        std::memcpy(out,angles,12);return output;
    }
    void* model=Resolve_Named_Model_KR(self);float queried[12];
    if(!model || s->Index<0 || !alHModel_Copy_Matrix_NF(model,s->Index,queried)) return fallback();
    void* root=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(static_cast<Model_Holder_UH*>(s->Owner)->Model));
    if(root) {
        // Signature from call site 140383844: rcx model receiver only; full RAX linked through +8.
        using GetType=Type_Chain_UH*(*)(void*);
        auto* chain=(*static_cast<GetType**>(root))[4](root);
        while(chain && chain!=engine::graphics::Hierarchy_Type<Type_Chain_UH>()) chain=chain->Parent;
        if(!chain) root=nullptr;
    }
    float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
    alHModel_Copy_Matrix_NF(root,s->Bone,matrix);
    float inverse[12];Invert_Uniform_Scale_Transform_BW(matrix,inverse);
    float point[3];
    for(int row=0;row<3;++row) point[row]=inverse[row*4]*target->Position[0]+inverse[row*4+1]*target->Position[1]+inverse[row*4+2]*target->Position[2]+inverse[row*4+3];
    float zero[3]={0,0,0};float direction[3];Direction_To_Euler_BV(direction,zero,point);
    float extra[3]={0,0,90};float temporary[4];
    auto* sum=Angle_Vec3_Add_Entry(direction,temporary,extra);std::memcpy(direction,sum,12);
    auto wrap=[](float a) {return ::Wrap_Degrees_180(a);};
    float yaw=wrap(direction[2]);float pitch=wrap(direction[1]);
    if(180.0f>s->Type->YawLimit && s->Type->YawLimit>0.0f) {
        const float limit=s->Type->YawLimit;float clamped=-limit;
        if(!(clamped>yaw)) clamped=limit<yaw?limit:yaw;
        yaw=wrap(clamped+s->Type->Angles[2]);
    }
    if(180.0f>s->Type->PitchLimit && s->Type->PitchLimit>0.0f) {
        const float limit=s->Type->PitchLimit;float clamped=-limit;
        if(!(clamped>pitch)) clamped=limit<pitch?limit:pitch;
        pitch=wrap(clamped+s->Type->Angles[1]);
    }
    s->Cached[1]=pitch;s->Cached[2]=yaw;out[1]=pitch;out[2]=yaw;s->Cached[0]=0;out[0]=0;return output;
}
REIMPL_REPLACE(0x140383650,leaf::Get_Hardpoint_Target_Angles_UH);
bool Evaluate_Nearest_Object_UH(void* self,void* context,double* output,std::uint8_t allied) {
    auto* s=static_cast<Evaluator_UH*>(self);
    if(!s->Object || !*engine::modes::Tactical_Perception_Grid_Field<void*>()) return false;
    auto* names=Nearest_Object_Names_UH();
    auto* types=Nearest_Object_Types_UH();
    if(names->Last-names->First!=0) {auto* first=names->First;auto* last=names->Last;for(auto* p=first;p!=last;++p)game_stl::Tidy(p);names->Last=first;}
    Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
    const auto count=static_cast<std::uint64_t>(names->Last-names->First);const auto old=types->size();
    if(count<old) types->Last=types->First+count;
    else if(old<count) {
        if(types->capacity()<count) {const std::uint64_t zero=0;Grow_Filled_Qwords_SU(types,count,&zero);}
        else {std::memset(types->Last,0,(count-old)*8);types->Last+=count-old;}
    }
    std::uint64_t mask=~std::uint64_t{0};Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(names->Last-names->First);++i) {
        auto* first=types->First;
        void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(names->First+i));first[i]=type;
    }
    void* player=static_cast<Context_Owner_UH*>(static_cast<Context_UH*>(context)->Owner)->Player;
    *output=9.999999843067494e17;void* nearest=nullptr;
    auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
    const bool had_players=static_cast<std::int32_t>(players->Last-players->First)>0;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i) {
        auto* p=static_cast<Player_UH*>(collision::Find_Owner_By_Index(players,i));
        if(!p || (p->Faction && reinterpret_cast<Inactive_Faction_UH*>(p->Faction)->Inactive) || Flag_Table_Is_Clear_For_Entry(p,player)!=static_cast<bool>(allied)) continue;
        auto* manager=*engine::modes::Tactical_Perception_Grid_Field<World_Manager_UH*>();auto* list=manager->Lists[i];
        for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
            auto* object=node->Member?reinterpret_cast<Eval_Object_UH*>(static_cast<std::uint8_t*>(node->Member)-0x18):nullptr;
            if(object==s->Object || (object->Flags&0x40)) continue;
            auto* type=static_cast<Named_Type_UH*>(GameObject_Get_Effective_Type_OV(object));
            if(!(mask&type->Categories) || Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),static_cast<Player_Index_UH*>(player)->Index,object,1)) continue;
            bool match=types->Last-types->First==0;
            if(!match) for(std::uint32_t j=0;j<static_cast<std::uint64_t>(types->Last-types->First);++j) {
                auto* first=types->First;void* actual=GameObject_Get_Effective_Type_OV(object);
                if(first[j]==actual) {match=true;break;}
            }
            if(match) {
                auto* a=static_cast<Heading_Object_UH*>(s->Object);auto* b=reinterpret_cast<Heading_Object_UH*>(object);
                const float x=b->Position[0]-a->Position[0],y=b->Position[1]-a->Position[1],z=b->Position[2]-a->Position[2];
                const double squared=static_cast<double>(x*x+y*y+z*z);
                if(*output>squared) {*output=squared;nearest=object;}
            }
        }
    }
    if(had_players && *output!=9.999999843067494e17) {
        *output=foundation::Square_Root_Double(*output);
        *output=*output-static_cast<double>(GameObject_Get_Bounds_Radius_OV(s->Object));
        const float radius=GameObject_Get_Bounds_Radius_OV(nearest);*output=*output-static_cast<double>(radius);
    }
    return true;
}
REIMPL_REPLACE(0x140730df0,leaf::Evaluate_Nearest_Object_UH);
REIMPL_REPLACE(0x1407fb0d0,Destroy_Nearest_Object_Names_UH);
REIMPL_REPLACE(0x1407fb1c0,Destroy_Nearest_Object_Types_UH);
bool Build_Object_Connection_Graph_UH(void* self) {
    auto* s=static_cast<Graph_UH*>(self);
    foundation::clear_identity_map(&s->Map);Clear_Holder_Pointer_Vector(&s->Nodes);s->Ready=0;
    auto* owner=static_cast<Child_Owner_UH*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    if(!owner) return false;
    float point[3]={0,0,0};auto* objects=static_cast<Dynamic_Objects_UH*>(Filter_Objects_KX(owner->Objects,3,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!objects) return false;
    const auto object_count=objects->Count;
    Graph_Edge_UH scratch;Graph_Edge_UH pair;
    for(std::int64_t i=0;i<object_count;++i) {
        auto* object=reinterpret_cast<Heading_Object_UH*>(objects->Data[i]);if(!object)continue;
        const auto index=static_cast<std::uint32_t>(s->Nodes.Last-s->Nodes.First);
        auto* node=static_cast<Graph_Node_UH*>(game_stl::Game_New(0x20));
        if(node) {node->Object=object;node->Edges.First=nullptr;node->Edges.Last=nullptr;node->Edges.End=nullptr;}
        if(s->Nodes.Last==s->Nodes.End) Insert_Qword_SV(&s->Nodes,s->Nodes.Last,&node);else *s->Nodes.Last++=node;
        // The map's output pointer supplies the high dword retained later at stack +64.
        struct Identity_Input {void* Key;std::uint32_t Index;std::uint32_t Padding;};
        Identity_Input input;input.Key=object;input.Index=index;
        std::memcpy(&pair,&input,12);
        Insert_Identity_Dword_QJ(self,&scratch,&input);
    }
    const auto total=static_cast<std::uint32_t>(s->Nodes.Last-s->Nodes.First);
    for(std::uint32_t i=0;i<total;++i) {
        if(static_cast<std::uint64_t>(i)>=static_cast<std::uint64_t>(s->Nodes.Last-s->Nodes.First))continue;
        auto* node=s->Nodes.First[i];if(!node)continue;
        auto* object=node->Object;
        // Signature from call site 1403f1e07: rcx object, edx=3, full pointer result.
        using Behavior=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Behavior**>(object))[2](object,3);
        if(!behavior)continue;
        for(std::uint32_t j=i+1;j<total;++j) {
            if(static_cast<std::uint64_t>(j)>=static_cast<std::uint64_t>(s->Nodes.Last-s->Nodes.First))continue;
            auto* other=s->Nodes.First[j];if(!other)continue;
            auto* target=other->Object;
            const float x=object->Position[0]-target->Position[0],y=object->Position[1]-target->Position[1],z=object->Position[2]-target->Position[2];
            const float distance=foundation::Square_Root(x*x+y*y+z*z);
            auto* connection=reinterpret_cast<Connection_UH*>(engine::modes::Galactic_Connection_Value(behavior,object,reinterpret_cast<std::uint64_t>(target)));
            if(connection && connection->Value>s->Maximum)s->Maximum=connection->Value;
            if(*engine::config::Game_Constants_Field<float,0x108>()>=distance || connection) {
                scratch.Index=i;scratch.Connection=connection;
                if(other->Edges.Last==other->Edges.End)Insert_Words16_SW(&other->Edges,other->Edges.Last,&scratch);else *other->Edges.Last++=scratch;
                pair.Index=j;pair.Connection=connection;
                if(node->Edges.Last==node->Edges.End)Insert_Words16_SW(&node->Edges,node->Edges.Last,&pair);else *node->Edges.Last++=pair;
            }
        }
    }
    Reset_Parallel_Tracking_UA(self);const std::uint32_t count=total*3;s->WorkCount=0;s->PointerCount=0;
    auto resize=[](game_stl::Vector<Graph_Record_UH>& v,std::uint64_t n,std::uint32_t index,bool work) {
        const auto old=v.size();if(n<old)v.Last=v.First+n;
        else if(old<n) {
            if(v.capacity()<n) {if(work)Grow_Zero_Record24_Vector_TD(&v,n);else Grow_Records24_SJ(&v,n);}
            else {for(auto left=n-old;left;--left) {v.Last->First=0;v.Last->Second=0;v.Last->Index=index;++v.Last;}}
        }
    };
    resize(s->Work,count,0,true);
    const auto pointers=static_cast<std::uint64_t>(static_cast<std::uint32_t>(count+1));
    if(pointers<s->Pointers.size())s->Pointers.Last=s->Pointers.First+pointers;
    else if(s->Pointers.size()<pointers) {
        if(s->Pointers.capacity()<pointers)Grow_Zero_Qwords_SW(&s->Pointers,pointers);
        else {const auto extra=pointers-s->Pointers.size();std::memset(s->Pointers.Last,0,extra*8);s->Pointers.Last+=extra;}
    }
    resize(s->Records,count,0xffffffff,false);s->Ready=1;return true;
}
REIMPL_REPLACE(0x1403f1c10,leaf::Build_Object_Connection_Graph_UH);
}

#include "game/foundation/random_hash.hpp"
namespace {
// Original name unknown: selectable records, stride established by 14047c4a9.
struct Selection_Record_UH {
    game_stl::String Name;std::uint8_t Pad20[0x60];game_stl::WString Filter;
    std::int32_t Type;std::uint32_t Category;std::int32_t FieldA;std::int32_t MinimumC;std::int32_t MinimumB;
    std::uint8_t Flag;std::uint8_t Required;std::uint8_t Padb6[0x3a];
};
static_assert(sizeof(Selection_Record_UH)==0xf0);
static_assert(offsetof(Selection_Record_UH,Name)==0);
static_assert(offsetof(Selection_Record_UH,Filter)==0x80);
static_assert(offsetof(Selection_Record_UH,Type)==0xa0);
static_assert(offsetof(Selection_Record_UH,Category)==0xa4);
static_assert(offsetof(Selection_Record_UH,FieldA)==0xa8);
static_assert(offsetof(Selection_Record_UH,MinimumC)==0xac);
static_assert(offsetof(Selection_Record_UH,MinimumB)==0xb0);
static_assert(offsetof(Selection_Record_UH,Flag)==0xb4);
static_assert(offsetof(Selection_Record_UH,Required)==0xb5);
struct Selection_List_UH {Selection_Record_UH* First;std::int32_t Count;};
static_assert(offsetof(Selection_List_UH,First)==0);
static_assert(offsetof(Selection_List_UH,Count)==8);
}
namespace leaf {
void* Select_Filtered_Record_UH(void* self,std::uint32_t type_id,std::uint32_t category,std::int32_t field_a,std::int32_t min_b,std::int32_t min_c,const void* preferred,void* output_names,std::uint8_t flag,std::uint8_t exclude,std::uint8_t require) {
    auto* s=static_cast<Selection_List_UH*>(self);auto* wanted=static_cast<const game_stl::String*>(preferred);
    // Native default lifetime; selector mode/filter owners remain guarded below.
    const auto type=reimpl::original<std::int32_t(*)(std::uint32_t)>(0x14028ab20)(type_id);
    const char* filter=reimpl::original<const char*(*)(std::uint32_t)>(0x14028a9c0)(type_id);
    const bool filtered=filter && std::strlen(filter)!=0;
    wchar_t wide_filter[264];
    if(filtered) {
        game_stl::String narrow;game_stl::Construct_Empty(&narrow);Assign_String_TA(&narrow,filter,std::strlen(filter));
        game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
        std::wcscpy(wide_filter,wide.c_str());game_stl::Tidy(&wide);game_stl::Tidy(&narrow);
    }
    std::int32_t* indices=nullptr;std::int32_t count=0;std::uint32_t capacity_word=0x80000000;
    using GetHeap=void*(*)();using Alloc=void*(*)(void*,std::uint32_t,std::size_t);
    using Realloc=void*(*)(void*,std::uint32_t,void*,std::size_t);using Free=std::int32_t(*)(void*,std::uint32_t,void*);
    for(std::int32_t i=0;i<s->Count;++i) {
        auto* record=s->First+i;
        if(!record || record->Type!=type)continue;
        const bool equal=record->Category==(category&0x7fffffff);
        if(equal==(static_cast<std::int32_t>(category)<0))continue;
        if((field_a!=-1 && record->FieldA!=field_a) || min_b>record->MinimumB || min_c>record->MinimumC || record->Flag!=flag || (require && !record->Required))continue;
        if(exclude) {
            char name[272];std::strcpy(name,record->Name.c_str());foundation::Uppercase(name);
            bool rejected=false;
            for(std::int32_t j=0;j<*engine::config::Game_Constants_Field<std::int32_t,0x119d0>();++j) {
                char pattern[272];std::strcpy(pattern,(*engine::config::Game_Constants_Field<game_stl::String*,0x119c8>())[j].c_str());
                foundation::Uppercase(pattern);
                if(foundation::Find_Substring(name,pattern)) {rejected=true;break;}
            }
            if(rejected)continue;
        }
        if(filtered && !reimpl::original<const wchar_t*(*)(const wchar_t*,const wchar_t*)>(0x14076caf0)(record->Filter.c_str(),wide_filter))continue;
        const auto capacity=static_cast<std::int32_t>(capacity_word<<1)>>1;
        if(count>=capacity) {
            std::int32_t step=capacity/10;if(step<10)step=10;
            const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(step));
            // The heap bit starts set and is retained by every capacity update.
            if(next==0) {
                if(indices) {auto* heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,indices);indices=nullptr;capacity_word&=0x80000000;count=0;}
            } else {
                auto* heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
                const auto bytes=static_cast<std::size_t>(static_cast<std::int64_t>(next))*4;
                if(!indices) {indices=static_cast<std::int32_t*>((*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));count=0;}
                else {indices=static_cast<std::int32_t*>((*reimpl::at<Realloc>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,indices,bytes));if(next<count)count=next;}
                capacity_word=(capacity_word&0x80000000)|(static_cast<std::uint32_t>(next)&0x7fffffff);
            }
        }
        indices[count++]=i;
        if(output_names)Append_Dynamic_String_UB(output_names,record);
        if(wanted->Size && record->Name.Size==wanted->Size && std::memcmp(record->Name.c_str(),wanted->c_str(),record->Name.Size)==0)break;
    }
    void* result=engine::maps::Empty(0x140a2a170);
    if(count) {const auto index=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,count-1);result=s->First+indices[index];}
    if(indices) {auto* heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,indices);}
    return result;
}
REIMPL_REPLACE(0x14047bf40,leaf::Select_Filtered_Record_UH);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace {
// TextureRectClass is 0x90 bytes (vector stride and constructor's highest write).
struct Border_Rect_UH {void* Vtable;std::uint8_t Pad08[0x70];void* Texture;std::uint8_t Pad80[0x10];};
static_assert(sizeof(Border_Rect_UH)==0x90);
static_assert(offsetof(Border_Rect_UH,Vtable)==0);
static_assert(offsetof(Border_Rect_UH,Texture)==0x78);
struct Border_Parent_UH {std::uint8_t Pad[0xb8];float X;float Y;};
static_assert(offsetof(Border_Parent_UH,X)==0xb8);
static_assert(offsetof(Border_Parent_UH,Y)==0xbc);
// Original gadget name unknown; offsets from 1401e9c40.
struct Border_Gadget_UH {
    std::uint8_t Pad00[0x10];game_stl::String Name;std::uint8_t Pad30[0x14];float X;float Y;float Width;float Height;
    std::uint8_t Pad54[0x2c];Border_Parent_UH* Parent;std::uint8_t Pad88[0x10];Border_Rect_UH Center;
    float Color[4];game_stl::Vector<Border_Rect_UH> Borders;Border_Rect_UH Background;
};
static_assert(offsetof(Border_Gadget_UH,Name)==0x10);
static_assert(offsetof(Border_Gadget_UH,X)==0x44);
static_assert(offsetof(Border_Gadget_UH,Y)==0x48);
static_assert(offsetof(Border_Gadget_UH,Width)==0x4c);
static_assert(offsetof(Border_Gadget_UH,Height)==0x50);
static_assert(offsetof(Border_Gadget_UH,Parent)==0x80);
static_assert(offsetof(Border_Gadget_UH,Center)==0x98);
static_assert(offsetof(Border_Gadget_UH,Color)==0x128);
static_assert(offsetof(Border_Gadget_UH,Borders)==0x138);
static_assert(offsetof(Border_Gadget_UH,Background)==0x150);
}
namespace leaf {
void Layout_Texture_Border_UH(void* self) {
    engine::ui::Rebuild_Custom_Image(self);
}
REIMPL_REPLACE(0x1401e9c40,leaf::Layout_Texture_Border_UH);
}

namespace {
static_assert(offsetof(Formation_UH,Vtable)==0);
static_assert(offsetof(Mapping_UH,Buffer)==0);
static_assert(offsetof(Graph_UH,Map)==0);
static_assert(offsetof(Graph_Edge_UH,Index)==0);
static_assert(offsetof(Graph_Edge_UH,Upper)==4);
static_assert(offsetof(Graph_Edge_UH,Connection)==8);
static_assert(offsetof(Graph_Node_UH,Object)==0);
static_assert(offsetof(Graph_Record_UH,First)==0);
static_assert(offsetof(Graph_Record_UH,Second)==8);
static_assert(offsetof(Graph_Record_UH,Index)==0x10);
static_assert(offsetof(Name_Map_Node_UH,Previous)==8);
static_assert(offsetof(Name_Map_Bucket_UH,First)==0);
static_assert(offsetof(Name_Map_Bucket_UH,Last)==8);
static_assert(offsetof(IME_Editbox_UH::Vector,Vtable)==0);
static_assert(offsetof(IME_Editbox_UH::Vector,CapacityCount)==8);
static_assert(offsetof(IME_Editbox_UH::Vector,Data)==0x10);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e5e0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Minimum_Cost_UH(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6d9f80(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Group_Membership_UH(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_6698f0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Object_Income_UH(p,in,const_cast<double*>(out)))!=0;}
}
