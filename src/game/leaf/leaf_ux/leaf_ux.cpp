#include "game/modes/terrain_grid.hpp"
#include "game/render/game_scene.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/players/color_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/collision/collision_common.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_persona.hpp"
#include "game/platform/steam_socket.hpp"
#include <memory>
#include "game/platform/steam_connection.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/io/content_root.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
// leaf_ux: original names unknown; names describe the recovered operations.
#include "game/players/registry_access.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <cwchar>
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
// 0x140704650 tests the owner flag at +0x199.
struct Modifier_Owner_UX { std::uint8_t Unknown[0x199]; std::uint8_t Apply; };
static_assert(offsetof(Modifier_Owner_UX,Apply)==0x199);
// Free-store next-hop wrapper: cached value +0x40, dirty flag +0x41.
struct Next_Hop_UX { std::uint8_t Unknown[0x40]; std::uint8_t Value; std::uint8_t Dirty; };
static_assert(offsetof(Next_Hop_UX,Value)==0x40);
static_assert(offsetof(Next_Hop_UX,Dirty)==0x41);
struct Box_UX { std::uint32_t Components[6]; };
static_assert(sizeof(Box_UX)==0x18);
struct Box_Node_UX { Box_UX Bounds; std::uint8_t Unknown18[0x28]; Box_Node_UX* Parent; };
static_assert(offsetof(Box_Node_UX,Bounds)==0);
static_assert(offsetof(Box_Node_UX,Parent)==0x40);
struct Box_Entry_UX { std::uint8_t Unknown[0x20]; Box_Node_UX* Owner; std::uint32_t Index; Box_UX Bounds; };
static_assert(offsetof(Box_Entry_UX,Owner)==0x20);
static_assert(offsetof(Box_Entry_UX,Bounds)==0x2c);
struct Box_Index_UX { std::uint8_t Unknown[0x18]; std::int32_t Count; std::uint8_t Unknown1c[4]; std::uint8_t Dirty; std::uint8_t Unknown21[3]; std::uint32_t Relocations; };
static_assert(offsetof(Box_Index_UX,Count)==0x18);
static_assert(offsetof(Box_Index_UX,Dirty)==0x20);
static_assert(offsetof(Box_Index_UX,Relocations)==0x24);
}
namespace leaf {
// Native implementation in game/net/nat_utility.cpp.
std::uint8_t Remove_Matching_Object_Modifiers_UX(void* self,void* object,void* match,std::uintptr_t pass_r9) {
    if (!object || object!=match) return 0;
    std::uint8_t result;
    if (!static_cast<Modifier_Owner_UX*>(self)->Apply) result=static_cast<std::uint8_t>(Remove_Owner_Modifiers_UP(self,object));
    else {
        result=Apply_Object_Modifiers_TW(self,object,reinterpret_cast<std::uintptr_t>(match),pass_r9);
        Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
    }
    Remove_Named_Object_Effect(self,object,match,0);
    return result;
}
REIMPL_REPLACE(0x140704650,leaf::Remove_Matching_Object_Modifiers_UX);
void* Return_Next_Hop_Bool_UX(void* self) {
    auto* boolean=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if (!boolean) return nullptr;
    auto* state=static_cast<Next_Hop_UX*>(self);
    if(state->Dirty) Get_Free_Store_Next_Hop_UQ(self);
    // RIP target 0x14071fc51 + 0x135e0f = 0x140855a60, RTTI LuaValue<bool,5>.
    engine::lua::Initialize_Bool_Header(boolean);
    std::memcpy(&boolean->Value,&state->Value,1);
    boolean->RefCount=0;
    auto* result=luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1: AddRef/Release, as declared by lua_script.hpp.
    luascript::Push(result,boolean);
    return result;
}
REIMPL_REPLACE(0x14071fc10,leaf::Return_Next_Hop_Bool_UX);
void Relocate_Box_Entry_UX(void* self,void* entry,const void* bounds) {engine::graphics::Relocate_Cull_Entry(self,entry,bounds);}
void Append_Localized_Story_Recap_UX(const char* key,std::uintptr_t argument) {
    auto* source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key));
    game_stl::WString text;
    text.Pointer=nullptr; text.Size=0; text.Capacity=0;
    const wchar_t* data=source->c_str();
    const auto length=source->Size;
    const auto capacity=length<8 ? 7 : (std::min)(length|7ull,0x7ffffffffffffffeull);
    if(length<8) std::memcpy(text.Buffer,data,16);
    else {
        text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));
        std::memcpy(text.Pointer,data,length*2+2);
    }
    text.Size=length; text.Capacity=capacity;
    if(argument) {
        wchar_t buffer[0x800];
        Format_Wide_Counted_IY(buffer,0x800,text.c_str(),argument);
        Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    }
    Append_Story_Recap_KU(&text);
    if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x140108590,leaf::Append_Localized_Story_Recap_UX);
}

namespace {
template<class Fn> Fn Slot_UX(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// Socket service owns a retained interface and the concrete implementation.
struct Socket_Service_UX { void* Unknown; void* Socket; void* Implementation; };
static_assert(offsetof(Socket_Service_UX,Socket)==8);
static_assert(offsetof(Socket_Service_UX,Implementation)==0x10);
// AI goal diagnostic list nodes, evidenced by 0x1405868c0.
struct Goal_Node_UX { Goal_Node_UX* Next; Goal_Node_UX* Previous; game_stl::String* Name; std::int32_t Current; std::int32_t Required; };
static_assert(offsetof(Goal_Node_UX,Next)==0);
static_assert(offsetof(Goal_Node_UX,Name)==0x10);
static_assert(offsetof(Goal_Node_UX,Current)==0x18);
static_assert(offsetof(Goal_Node_UX,Required)==0x1c);
struct Goal_List_UX { std::uint8_t Unknown[0x110]; Goal_Node_UX* Head; std::uint64_t Count; };
static_assert(offsetof(Goal_List_UX,Head)==0x110);
static_assert(offsetof(Goal_List_UX,Count)==0x118);
struct Goal_List_Owner_UX { void* Unknown; Goal_List_UX* List; };
static_assert(offsetof(Goal_List_Owner_UX,List)==8);
// Signature from call sites 0x14006a2cf/2e1/2f5/30e/3a3: rcx only,
// slots 0/1 retain/release; volatile registers from previous calls are not arguments.
void Retain_UX(void* object) { Slot_UX<void(*)(void*)>(object,0)(object); }
void Release_UX(void* object) { Slot_UX<void(*)(void*)>(object,1)(object); }
void Register_Singleton_UX(std::uintptr_t token) {
    void* value=reimpl::at<void>(token);
    auto* registrations=&foundation::Singleton_Registry();
    if(registrations->Last==registrations->End) foundation::Append_Singleton_Holder(value);
    else *registrations->Last++=value;
}
}
namespace leaf {
void Print_Goal_List_UX(void* self) {
    auto* owner=static_cast<Goal_List_Owner_UX*>(self);
    if(!owner->List->Count) {
        game_stl::String text;
        text.Pointer=nullptr;
        std::memcpy(text.Buffer,"EMPTY",5);
        text.Buffer[5]=0; text.Size=5; text.Capacity=15;
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Append_Console_Line_UT(manager,&text);
        if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
        return;
    }
    auto* node=owner->List->Head->Next;
    if(node==owner->List->Head) return;
    do {
        char buffer[128];
        Format_Narrow_Unbounded_Flagged_IY(buffer,"Goal: %50s %d / %d",node->Name->c_str(),node->Current,node->Required);
        game_stl::String text; text.Pointer=nullptr; game_stl::Construct_Empty(&text);
        struct Text_Guard{game_stl::String& Text;~Text_Guard(){game_stl::Tidy(&Text);}} guard{text};
        Assign_String_TA(&text,buffer,std::strlen(buffer));
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Append_Console_Line_UT(manager,&text);
        node=node->Next;
    } while(node!=owner->List->Head);
}
REIMPL_REPLACE(0x1405868c0,leaf::Print_Goal_List_UX);
}

namespace {
// Object fields read by 0x140719620. Original class name unknown.
struct Nearby_Object_UX {
    std::uint8_t Unknown00[0x58]; std::uint32_t Owner;
    std::uint8_t Unknown5c[0x1c]; float X,Y,Z;
    std::uint8_t Unknown84[0x6c]; void* Locomotion;
    std::uint8_t Unknownf8[8]; void* State;
    std::uint8_t Unknown108[0x190]; void* Type;
    std::uint8_t Unknown2a0[0x93]; std::int8_t State333;
    std::uint8_t Unknown334[6]; std::int8_t State33a;
    std::uint8_t Unknown33b[0x65]; std::uint8_t Flags;
};
static_assert(offsetof(Nearby_Object_UX,Owner)==0x58);
static_assert(offsetof(Nearby_Object_UX,X)==0x78);
static_assert(offsetof(Nearby_Object_UX,Y)==0x7c);
static_assert(offsetof(Nearby_Object_UX,Z)==0x80);
static_assert(offsetof(Nearby_Object_UX,Locomotion)==0xf0);
static_assert(offsetof(Nearby_Object_UX,State)==0x100);
static_assert(offsetof(Nearby_Object_UX,Type)==0x298);
static_assert(offsetof(Nearby_Object_UX,State333)==0x333);
static_assert(offsetof(Nearby_Object_UX,State33a)==0x33a);
static_assert(offsetof(Nearby_Object_UX,Flags)==0x3a0);
struct Proximity_Action_UX { void* Vtable; std::uint8_t Unknown08[0x34]; std::int32_t Mode; std::uint8_t Unknown40[0xc0]; void* Blob; };
static_assert(offsetof(Proximity_Action_UX,Mode)==0x3c);
static_assert(offsetof(Proximity_Action_UX,Blob)==0x100);
struct Proximity_State_UX { std::uint8_t Unknown[0x378]; std::int32_t Countdown; };
static_assert(offsetof(Proximity_State_UX,Countdown)==0x378);
struct Proximity_Type_UX { std::uint8_t Unknown[0x23e8]; float Radius; };
static_assert(offsetof(Proximity_Type_UX,Radius)==0x23e8);
struct Proximity_Override_UX { std::uint8_t Unknown[0x20]; float Radius; };
static_assert(offsetof(Proximity_Override_UX,Radius)==0x20);
struct Proximity_Locomotion_UX { std::uint8_t Unknown[0x194]; std::uint32_t Value; };
static_assert(offsetof(Proximity_Locomotion_UX,Value)==0x194);
struct Object_Link_UX { void* Unknown; Object_Link_UX* Next; void* Unknown10; void* ObjectMember; };
static_assert(offsetof(Object_Link_UX,Next)==8);
static_assert(offsetof(Object_Link_UX,ObjectMember)==0x18);
struct Object_Manager_UX { std::uint8_t Unknown[0x40]; Object_Link_UX Head; };
static_assert(offsetof(Object_Manager_UX,Head)==0x40);
struct Mode_Objects_UX { std::uint8_t Unknown[0x18]; Object_Manager_UX* Manager; };
static_assert(offsetof(Mode_Objects_UX,Manager)==0x18);
}
namespace leaf {
void Update_Nearby_Object_Values_UX(void* self,void* object,std::uint32_t value) {
    auto* action=static_cast<Proximity_Action_UX*>(self);
    auto* source=static_cast<Nearby_Object_UX*>(object);
    auto* state=static_cast<Proximity_State_UX*>(source->State);
    if(!state) return;
    if(action->Mode==2) state->Countdown=10;
    else if(state->Countdown<=0) return;
    // signature from call sites 0x140719693/0x140719821: rcx=self,
    // rdx=object, r8d=3, slot 15; no return value read.
    const auto finish=[&] { Slot_UX<void(*)(void*,void*,std::uint32_t)>(self,15)(self,object,3); };
    if(source->Locomotion && ::leaf::Ratio_104_Below_Limit_Entry(source->Locomotion)) {
        finish(); state->Countdown=0; return;
    }
    float radius=static_cast<Proximity_Type_UX*>(source->Type)->Radius;
    auto* overrideRadius=static_cast<Proximity_Override_UX*>(Scan_Records_From_Index_Entry(object,0x3f));
    if(overrideRadius) radius=overrideRadius->Radius;
    auto* mode=*engine::modes::Manager_Field<Mode_Objects_UX*,0x38>();
    auto* head=&mode->Manager->Head;
    for(auto* link=head->Next;link!=head;link=link->Next) {
        auto* target=link->ObjectMember ? reinterpret_cast<Nearby_Object_UX*>(static_cast<std::uint8_t*>(link->ObjectMember)-0x18) : nullptr;
        if(!target || target->State33a!=-1 || target->State333==-1) continue;
        if(Relate_Related_Owner_Pair_Entry(target,source->Owner,0)==1) continue;
        const auto flags=target->Flags;
        if((flags&0xc2)!=0 || !target->Locomotion) continue;
        float x=target->X-source->X,y=target->Y-source->Y,z=target->Z-source->Z;
        const float distance=foundation::Square_Root((x*x+y*y)+z*z);
        // COMISS; JA skips only ordered greater: NaN also writes the value.
        if(!(distance>radius)) static_cast<Proximity_Locomotion_UX*>(target->Locomotion)->Value=value;
    }
    if(!action->Blob) Update_Object_Blob_UU(self,object);
    state->Countdown=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Countdown)-1u);
    if(!state->Countdown) finish();
}
REIMPL_REPLACE(0x140719620,leaf::Update_Nearby_Object_Values_UX);
}

namespace {
struct Budget_Values_UX { std::uint8_t Unknown[0x28]; float Unallocated; float Unmet; float Time; float Income; float AvailableA; float AvailableB; float Committed; };
static_assert(offsetof(Budget_Values_UX,Unallocated)==0x28);
static_assert(offsetof(Budget_Values_UX,Unmet)==0x2c);
static_assert(offsetof(Budget_Values_UX,Time)==0x30);
static_assert(offsetof(Budget_Values_UX,Income)==0x34);
static_assert(offsetof(Budget_Values_UX,AvailableA)==0x38);
static_assert(offsetof(Budget_Values_UX,AvailableB)==0x3c);
static_assert(offsetof(Budget_Values_UX,Committed)==0x40);
struct Budget_View_UX { void* Vtable; Budget_Values_UX* Values; };
static_assert(offsetof(Budget_View_UX,Values)==8);
void Print_Diagnostic_UX(const void* text) {
    void* manager=engine::ai::Get_Diagnostics_Manager();
    leaf::Append_Console_Line_UT(manager,text);
}
void Free_Text_UX(game_stl::String& text) {
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
void Make_Inline_Text_UX(game_stl::String& text,const char* bytes,std::uint64_t length) {
    text.Pointer=nullptr;
    std::memcpy(text.Buffer,bytes,length);
    text.Buffer[length]=0; text.Size=length; text.Capacity=15;
}
// Prefixes of 16..31 bytes are explicitly allocated as 32 bytes by 0x140611f20.
void Print_Budget_Value_UX(float value,std::uintptr_t prefixAddress,std::uint64_t prefixLength,bool allocate) {
    char buffer[32];
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%.3f",static_cast<double>(value));
    game_stl::String number; number.Pointer=nullptr; game_stl::Construct_Empty(&number);
    leaf::Assign_String_TA(&number,buffer,std::strlen(buffer));
    game_stl::String prefix;
    if(allocate) {
        prefix.Pointer=static_cast<char*>(game_stl::Game_New(32));
        std::memcpy(prefix.Pointer,reimpl::at<const char>(prefixAddress),prefixLength);
        prefix.Pointer[prefixLength]=0; prefix.Size=prefixLength; prefix.Capacity=31;
    } else {
        prefix.Pointer=nullptr; game_stl::Construct_Empty(&prefix);
        leaf::Assign_String_TA(&prefix,reimpl::at<const char>(prefixAddress),prefixLength);
    }
    game_stl::String output;
    // RDX is an unused allocator tag in the recovered concatenate routine.
    leaf::Concatenate_Moved_Strings_SV(&output,0,&prefix,&number);
    Print_Diagnostic_UX(&output);
    Free_Text_UX(output); Free_Text_UX(prefix); Free_Text_UX(number);
}
}
namespace leaf {
void Print_Budget_Resources_UX(void* self) {
    game_stl::String name;
    // signature from call site 0x140611f41: slot 4, rcx self,
    // rdx 0x20-byte string result; RAX is the returned string pointer.
    void* result=Slot_UX<void*(*)(void*,void*)>(self,4)(self,&name);
    Print_Diagnostic_UX(result); Free_Text_UX(name);
    game_stl::String blank; Make_Inline_Text_UX(blank," ",1);
    Print_Diagnostic_UX(&blank); Free_Text_UX(blank);
    auto* view=static_cast<Budget_View_UX*>(self);
    Print_Budget_Value_UX(view->Values->Unmet,0x1408ac520,0x16,true);
    Print_Budget_Value_UX(view->Values->Committed,0x1408ac538,0x1b,true);
    Print_Budget_Value_UX(view->Values->Unallocated,0x1408ac558,0x17,true);
    Print_Budget_Value_UX(view->Values->Time,0x1408ac570,0x10,true);
    // Inline "Income: " is stored directly by the original.
    char buffer[32];
    Format_Narrow_Unbounded_Flagged_IY(buffer,"%.3f",static_cast<double>(view->Values->Income));
    game_stl::String number; number.Pointer=nullptr; game_stl::Construct_Empty(&number);
    Assign_String_TA(&number,buffer,std::strlen(buffer));
    game_stl::String prefix; Make_Inline_Text_UX(prefix,"Income: ",8);
    game_stl::String output; Concatenate_Moved_Strings_SV(&output,0,&prefix,&number);
    Print_Diagnostic_UX(&output); Free_Text_UX(output); Free_Text_UX(prefix); Free_Text_UX(number);
    const auto* values=view->Values;
    float available=values->AvailableB+values->AvailableA;
    if(values->Unmet<=available) available=values->Unmet;
    Print_Budget_Value_UX(available,0x1408ac588,0x14,false);
}
REIMPL_REPLACE(0x140611f20,leaf::Print_Budget_Resources_UX);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/core/debug.hpp"
namespace {
struct Enum_Link_UX { Enum_Link_UX* Next; Enum_Link_UX* Previous; std::int32_t Key; };
static_assert(offsetof(Enum_Link_UX,Previous)==8);
static_assert(offsetof(Enum_Link_UX,Key)==0x10);
struct Enum_Bucket_UX { Enum_Link_UX* First; Enum_Link_UX* Last; };
static_assert(sizeof(Enum_Bucket_UX)==16);
struct Enum_Map_UX {
    std::uint32_t HashState; float MaxLoad; Enum_Link_UX* Head; std::uint64_t Count;
    Enum_Bucket_UX* Buckets; std::uint8_t Unknown20[0x10]; std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(sizeof(Enum_Map_UX)==0x40);
static_assert(offsetof(Enum_Map_UX,Head)==8);
static_assert(offsetof(Enum_Map_UX,Buckets)==0x18);
static_assert(offsetof(Enum_Map_UX,Mask)==0x30);
struct Enum_Table_UX { void* Unknown; Enum_Map_UX Ids; Enum_Map_UX Names; std::uint64_t Highest; };
static_assert(offsetof(Enum_Table_UX,Ids)==8);
static_assert(offsetof(Enum_Table_UX,Names)==0x48);
static_assert(offsetof(Enum_Table_UX,Highest)==0x88);
struct Enum_Search_UX { void* Before; void* Found; };
static_assert(sizeof(Enum_Search_UX)==16);
static_assert(offsetof(Enum_Search_UX,Found)==8);
struct Enum_Name_Id_UX { game_stl::String Name; std::uint32_t Id; };
static_assert(offsetof(Enum_Name_Id_UX,Id)==0x20);
struct Enum_Id_Name_UX { std::uint32_t Id; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(Enum_Id_Name_UX,Name)==8);
}
namespace leaf {
bool Insert_Enum_Entry_UX(void* self,std::uint32_t id,const void* name) {
    auto* table=static_cast<Enum_Table_UX*>(self);
    auto* input=static_cast<const game_stl::String*>(name);
    void* key=Uppercase_Thread_String_UB(Trim_Text_TLS_UT(input->c_str()));
    const auto hash=reimpl::original<std::int64_t(*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(&table->Names),static_cast<const std::string*>(key));
    Enum_Search_UX result;
    auto* found=static_cast<Enum_Search_UX*>(Find_String_Hash_Position_KO(&table->Names,&result,key,static_cast<std::uint64_t>(hash)));
    void* node=found->Found ? found->Found : table->Names.Head;
    if(node!=table->Names.Head) {
        Debug_Printf("ERROR: enum entry (%s) already exists!\012",input->c_str()); return false;
    }
    const auto seed=(id^0xdeadbeefu)&0x7fffffffu;
    auto idHash=static_cast<std::int32_t>((seed%0x1f31du)*0x41a7u-(seed/0x1f31du)*0xb14u);
    if(idHash<0) idHash=static_cast<std::int32_t>(static_cast<std::uint32_t>(idHash)+0x7fffffffu);
    const auto& bucket=table->Ids.Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(idHash))&table->Ids.Mask];
    auto* candidate=bucket.Last;
    if(candidate!=table->Ids.Head) {
        bool end=false;
        while(candidate->Key>static_cast<std::int32_t>(id)) {
            if(candidate==bucket.First) { end=true; break; }
            candidate=candidate->Previous;
        }
        if(!end && candidate->Key>=static_cast<std::int32_t>(id) && candidate && candidate!=table->Ids.Head) return false;
    }
    Enum_Name_Id_UX byName;
    Copy_String_Construct(&byName.Name,key); byName.Id=id;
    Enum_Id_Name_UX byId; byId.Id=id;
    Copy_String_Construct(&byId.Name,input);
    Insert_Name_Id_LJ(&table->Names,&result,&byName);
    Insert_Id_String_LJ(&table->Ids,&result,&byId);
    const auto extended=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(id)));
    if(table->Highest<extended) table->Highest=extended;
    Free_Text_UX(byId.Name); Free_Text_UX(byName.Name);
    return true;
}
REIMPL_REPLACE(0x1401d9690,leaf::Insert_Enum_Entry_UX);
}

#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
// InternetPlayerInfoClass is copied/moved by 0x14007ae70/0x14007aa00;
// only the 0x1d8-byte stride is needed by the vector reallocator.
struct Internet_Player_Storage_UX { std::uint8_t Storage[0x1d8]; };
static_assert(sizeof(Internet_Player_Storage_UX)==0x1d8);
void Destroy_Players_UX(Internet_Player_Storage_UX* first,Internet_Player_Storage_UX* last) {
    for(;first!=last;++first) leaf::Destroy_Internet_Player_KO(first);
}
}
namespace leaf {
void* Insert_Internet_Player_UX(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<Internet_Player_Storage_UX>*>(self);
    auto* where=static_cast<Internet_Player_Storage_UX*>(position);
    constexpr std::uint64_t limit=0x8ad8f2fba93868;
    const auto offset=where-vector->First;
    const auto size=vector->size();
    if(size==limit) Throw_Container_Length_RX();
    const auto newSize=size+1;
    const auto oldCapacity=vector->capacity();
    const auto capacity=oldCapacity>limit-(oldCapacity>>1) ? limit : (std::max)(newSize,oldCapacity+(oldCapacity>>1));
    auto* data=static_cast<Internet_Player_Storage_UX*>(game_stl::Allocate_Bytes(capacity*0x1d8));
    auto* inserted=data+offset;
    auto* constructedFirst=inserted+1;
    auto* constructedLast=inserted+1;
    try {
        Copy_Internet_Player_UP(inserted,value);
        constructedFirst=inserted;
        const auto copyRange=[&](Internet_Player_Storage_UX* first,Internet_Player_Storage_UX* last,Internet_Player_Storage_UX* destination,bool copy) {
            auto* current=destination;
            try {
                for(;first!=last;++first,++current) {
                    if(copy) Copy_Internet_Player_UP(current,first);
                    else Move_Lobby_Record_UJ(current,first);
                }
            } catch(...) { Destroy_Players_UX(destination,current); throw; }
            return current;
        };
        if(where==vector->Last) {
            copyRange(vector->First,vector->Last,data,true);
        } else {
            copyRange(vector->First,where,data,false);
            constructedFirst=data;
            copyRange(where,vector->Last,inserted+1,false);
        }
    } catch(...) {
        // Cleanup funclet 0x1407e27c0 destroys the owned constructed range,
        // deallocates the new storage through 0x14007cde0, then rethrows.
        Destroy_Players_UX(constructedFirst,constructedLast);
        game_stl::Deallocate_Bytes(data,capacity*0x1d8);
        throw;
    }
    if(vector->First) {
        auto* first=vector->First;
        Destroy_Players_UX(first,vector->Last);
        game_stl::Deallocate_Bytes(vector->First,vector->capacity()*0x1d8);
    }
    vector->First=data; vector->Last=data+newSize; vector->End=data+capacity;
    return inserted;
}
REIMPL_REPLACE(0x140079610,leaf::Insert_Internet_Player_UX);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct Template_Set_UX { std::uint8_t Storage[0x18]; };
static_assert(sizeof(Template_Set_UX)==0x18);
struct AI_Template_UX {
    std::uint8_t Unknown00[0x20]; std::int32_t Priority;
    std::uint8_t Unknown24[0x44]; void* Trigger; void* Untrigger;
    std::uint8_t Unknown78[0x80]; Template_Set_UX TurnOff[5]; Template_Set_UX TurnOn[5];
};
static_assert(offsetof(AI_Template_UX,Priority)==0x20);
static_assert(offsetof(AI_Template_UX,Trigger)==0x68);
static_assert(offsetof(AI_Template_UX,Untrigger)==0x70);
static_assert(offsetof(AI_Template_UX,TurnOff)==0xf8);
static_assert(offsetof(AI_Template_UX,TurnOn)==0x170);
}
namespace leaf {
bool Parse_AI_Template_Fields_UX(void* self,void* cursor) {
    auto* object=static_cast<AI_Template_UX*>(self);
    if(static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor))<0) return false;
    std::int32_t status;
    do {
        std::string field;
        bool ok=static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&field))>=0;
        if(ok) {
            const auto matches=[&](const char* name,std::uint64_t length) { return field.size()==length && !std::memcmp(field.c_str(),name,length); };
            if(matches("Priority",8) || matches("Trigger",7) || matches("Un_Trigger",10)) {
                const bool priority=matches("Priority",8),untrigger=matches("Un_Trigger",10);
                std::string value;
                ok=static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&value))>=0;
                if(ok) {
                    if(priority) object->Priority=foundation::Parse_Integer(value.c_str());
                    else {
                        // Imported PerceptionFunction manager and Get_Managed_Object;
                        // IAT names and RIP targets checked at 0x140671869/0x140671877.
                        void* manager=engine::ai::Perception_Manager_Slot();
                        using Find=void*(*)(void*,const void*);
                        void* function=engine::ai::Get_Perception_Function(manager,&value);
                        if(untrigger) object->Untrigger=function; else object->Trigger=function;
                        ok=function!=nullptr;
                        if(!ok) Debug_Printf((untrigger ? "Unrecognised perception function %s specified as un-trigger for AI template.\012" : "Unrecognised perception function %s specified as trigger for AI template.\012"),value.c_str());
                    }
                }

            } else if(matches("Budget",6)) ok=Parse_Budget_Functions_SI(self,cursor);
            else if(matches("Turn_On",7) || matches("Turn_Off",8)) {
                auto* sets=matches("Turn_On",7) ? object->TurnOn : object->TurnOff;
                ok=Parse_AI_Template_UU(self,cursor,&sets[0],&sets[1],&sets[2],&sets[3],&sets[4]);
            } else if(matches("Tactical_Budget_Allowance",25)) ok=Read_Budget_Allowances_SL(self,cursor);
            else { Debug_Printf("Unrecognised field type \"%s\" in AI template xml file.\012",field.c_str()); ok=false; }
        }
        if(!ok) { return false; }
        status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));

    } while(status>=0);
    return static_cast<std::int32_t>(Xml_Cursor_Exit_To_Parent_KS_Entry(cursor))>=0 && object->Trigger;
}
REIMPL_REPLACE(0x1406716f0,leaf::Parse_AI_Template_Fields_UX);
}

#include <windows.h>
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
namespace {
struct Perception_Owner_UX { std::uint8_t Unknown[0x28]; void* Parent; };
static_assert(offsetof(Perception_Owner_UX,Parent)==0x28);
struct Perception_Child_UX { std::uint8_t Unknown[0x18]; void* Filter; };
static_assert(offsetof(Perception_Child_UX,Filter)==0x18);
struct Dynamic_Pointers_UX { void* Vtable; void** Items; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Dynamic_Pointers_UX,Items)==8);
static_assert(offsetof(Dynamic_Pointers_UX,Count)==0x10);
static_assert(offsetof(Dynamic_Pointers_UX,CapacityFlags)==0x14);
struct Perception_Object_UX { std::uint8_t Unknown[0xb8]; void* Behavior; std::uint8_t Unknownc0[0x1d8]; void* Type; };
static_assert(offsetof(Perception_Object_UX,Behavior)==0xb8);
static_assert(offsetof(Perception_Object_UX,Type)==0x298);
struct Perception_Behavior_UX { std::uint8_t Unknown[0x354]; std::uint32_t Id; };
static_assert(offsetof(Perception_Behavior_UX,Id)==0x354);
}
namespace leaf {
void Register_Planet_Perceptions_UX(void* self) {
    auto* parent=static_cast<Perception_Child_UX*>(Find_Global_Child_SF(static_cast<Perception_Owner_UX*>(self)->Parent));
    if(!parent) return;
    float origin[3]={0,0,0};
    auto* source=static_cast<Dynamic_Pointers_UX*>(Filter_Objects_KX(parent->Filter,3,-1,-1,origin,0.0f,0x7fffffff,-1));
    const auto flags=source->CapacityFlags;
    const auto capacity=static_cast<std::int32_t>(flags<<1)>>1;
    void** items=nullptr;
    std::int32_t count=0;
    using ProcessHeap=HANDLE(*)(); using Allocate=LPVOID(*)(HANDLE,DWORD,SIZE_T); using Free=BOOL(*)(HANDLE,DWORD,LPVOID);
    if(capacity) {
        const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8;
        if(static_cast<std::int32_t>(flags)<0) items=static_cast<void**>(HeapAlloc(GetProcessHeap(),0,bytes));
        else items=static_cast<void**>(game_stl::Game_New(bytes));
        count=source->Count;
        for(std::int32_t i=0;i<count;++i) { items[i]=source->Items[i]; count=source->Count; }
    }
    for(std::int64_t i=0;i<count;++i) {
        auto* object=static_cast<Perception_Object_UX*>(items[i]);
        if(!object) continue;
        std::uint32_t key=0xffffffff;
        game_stl::String name; Make_Planet_Name_UT(&name,object->Type);
        void* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // signature from call site 0x1404e1a7d: rcx registry, rdx string,
        // r8 output dword; AL tests success, slot 4.
        if(Slot_UX<bool(*)(void*,const void*,std::uint32_t*)>(registry,4)(registry,&name,&key)) {
            void* evaluator=Create_Planet_Evaluator_For_Object_OV(self,object);
            if(evaluator) {
                Insert_Perception_Value_QQ(self,key,evaluator);
                static_cast<Perception_Behavior_UX*>(object->Behavior)->Id=key;
            }
        }
        Free_Text_UX(name);
    }
    if(items) {
        if(static_cast<std::int32_t>(flags)<0) HeapFree(GetProcessHeap(),0,items);
        else game_stl::Game_Delete(items,0); // sized delete ignores its residual RDX.
    }
}
REIMPL_REPLACE(0x1404e1910,leaf::Register_Planet_Perceptions_UX);
}

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
void Append_Text_UX(game_stl::String& text,const char* bytes,std::uint64_t length) {
    if(text.Capacity-text.Size<length) leaf::Grow_String_Append_SW(&text,length,0,bytes,length);
    else {
        char* end=(text.Capacity>=16 ? text.Pointer : text.Buffer)+text.Size;
        text.Size+=length;
        std::memmove(end,bytes,length); end[length]=0;
    }
}
struct Plan_Result_UX { std::uint8_t Success; std::uint8_t Padding[3]; std::int32_t Expires; };
static_assert(sizeof(Plan_Result_UX)==8);
static_assert(offsetof(Plan_Result_UX,Expires)==4);
struct Plan_Name_UX { std::uint8_t Unknown[0x40]; game_stl::String Name; };
static_assert(offsetof(Plan_Name_UX,Name)==0x40);
struct Recent_Plan_UX { Recent_Plan_UX* Next; Recent_Plan_UX* Previous; Plan_Name_UX* Plan; void* Target; game_stl::Vector<Plan_Result_UX> Results; };
static_assert(offsetof(Recent_Plan_UX,Plan)==0x10);
static_assert(offsetof(Recent_Plan_UX,Target)==0x18);
static_assert(offsetof(Recent_Plan_UX,Results)==0x20);
struct Recent_Plan_List_UX { std::uint8_t Unknown[0x150]; Recent_Plan_UX* Head; std::uint64_t Count; };
static_assert(offsetof(Recent_Plan_List_UX,Head)==0x150);
static_assert(offsetof(Recent_Plan_List_UX,Count)==0x158);
struct Recent_Plan_View_UX { void* Unknown; Recent_Plan_List_UX* List; };
static_assert(offsetof(Recent_Plan_View_UX,List)==8);
}
namespace leaf {
void Print_Recent_Plans_UX(void* self) {
    auto* view=static_cast<Recent_Plan_View_UX*>(self);
    if(!view->List->Count) {
        game_stl::String empty; Make_Inline_Text_UX(empty,reimpl::at<const char>(0x1408a24d8),5);
        Print_Diagnostic_UX(&empty); Free_Text_UX(empty); return;
    }
    for(auto* node=view->List->Head->Next;node!=view->List->Head;node=node->Next) {
        for(std::uint32_t index=0;static_cast<std::uint64_t>(index)<node->Results.size();++index) {
            game_stl::String text; Make_Inline_Text_UX(text,reimpl::at<const char>(0x1408a2638),6);
            Append_Text_UX(text,node->Plan->Name.c_str(),node->Plan->Name.Size);
            Print_Diagnostic_UX(&text);
            Assign_String_TA(&text,"Target: ",8);
            game_stl::String target;
            game_stl::String* targetName;
            if(node->Target) {
                // signature from call site 0x140587b4f: rcx target, rdx
                // 0x20-byte string output, slot 10; RAX string pointer.
                targetName=static_cast<game_stl::String*>(Slot_UX<void*(*)(void*,void*)>(node->Target,10)(node->Target,&target));
            } else { Make_Inline_Text_UX(target,reimpl::at<const char>(0x1408796d8),6); targetName=&target; }
            Append_Text_UX(text,targetName->c_str(),targetName->Size);
            Free_Text_UX(target);
            Print_Diagnostic_UX(&text);
            Assign_String_TA(&text,"Result: ",8);
            const auto resultAddress=node->Results.First[index].Success ? 0x1408a25a8 : 0x1408a25b8;
            const char* result=reimpl::at<const char>(resultAddress);
            Append_Text_UX(text,result,std::strlen(result));
            Print_Diagnostic_UX(&text);
            Assign_String_TA(&text,"Expires: ",9);
            char buffer[32];
            const auto delta=static_cast<std::int32_t>(static_cast<std::uint32_t>(node->Results.First[index].Expires)-*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());
            const float seconds=static_cast<float>(delta)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",static_cast<double>(seconds));
            Append_Text_UX(text,buffer,std::strlen(buffer));
            Print_Diagnostic_UX(&text);
            game_stl::String separator; separator.Pointer=nullptr; game_stl::Construct_Empty(&separator);
            Assign_String_TA(&separator,"------------------------------",30);
            Print_Diagnostic_UX(&separator); Free_Text_UX(separator); Free_Text_UX(text);
        }
    }
}
REIMPL_REPLACE(0x140587810,leaf::Print_Recent_Plans_UX);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
namespace {
struct Local_List_Item_UX { std::uint8_t Unknown[0xa0]; game_stl::Vector<game_stl::String> Keys; };
static_assert(offsetof(Local_List_Item_UX,Keys)==0xa0);
struct English_List_Item_UX { std::uint8_t Unknown[0x28]; game_stl::String* Name; };
static_assert(offsetof(English_List_Item_UX,Name)==0x28);
void Make_List_Key_UX(game_stl::String& key,bool english) {
    if(english) { key.Pointer=static_cast<char*>(game_stl::Game_New(32)); key.Size=16; key.Capacity=31; std::memcpy(key.Pointer,"IDC_ENGLISH_LIST\000",17); }
    else Make_Inline_Text_UX(key,reimpl::at<const char>(0x140816e48),14);
}
void List_Action_UX(engine::ui::Named_Control_Action action,std::uintptr_t dialog,bool english) {
    game_stl::String key; Make_List_Key_UX(key,english);
    action(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),reinterpret_cast<const std::string*>(&key));
    Free_Text_UX(key);
}
void Add_List_Line_UX(std::uintptr_t dialog,bool english,game_stl::WString* text,std::uint32_t index) {
    game_stl::String key; Make_List_Key_UX(key,english);
    void* seventh=engine::graphics::Palette_Color(1);
    void* sixth=engine::graphics::Palette_Color(1);
    leaf::Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),reinterpret_cast<const std::string*>(&key),text,index,sixth,seventh,0,0,0,0);
    Free_Text_UX(key);
}
void Clear_List_UX(std::uintptr_t dialog,bool english) {
    game_stl::String key; Make_List_Key_UX(key,english);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),reinterpret_cast<const std::string*>(&key),0);
    Free_Text_UX(key);
}
}
namespace leaf {
void Refresh_Local_List_UX() {
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    Clear_List_UX(0x140a11c88,false);
    if(*reimpl::at<std::int32_t>(0x140a11c8c)<0 || static_cast<std::int32_t>(foundation::Pointer_Vector_50_Size(audio::Primary_Sound_Manager_Field<void,0x0>()))<*reimpl::at<std::int32_t>(0x140a11c8c))
        Assign_Wide_Text_TC(&text,L"Nothing Selected",16);
    else {
        auto* item=static_cast<Local_List_Item_UX*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),*reimpl::at<std::int32_t>(0x140a11c8c)));
        if(item) for(std::int32_t i=0;i<static_cast<std::int32_t>(item->Keys.size());++i) {
            const char* name=item->Keys.First[static_cast<std::uint32_t>(i)].c_str();
            if(name) {
                auto* source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(*reimpl::at<void*>(0x140a621a8),name));
                if(&text!=source) Assign_Wide_Text_TC(&text,source->c_str(),source->Size);
                Add_List_Line_UX(0x140a11c88,false,&text,static_cast<std::uint32_t>(i));
            }
        }
    }
    List_Action_UX(&engine::ui::Reset_Named_Listbox_Scroll,0x140a11c88,false); List_Action_UX(&engine::ui::Refresh_Named_Listbox,0x140a11c88,false);
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400e7b20,leaf::Refresh_Local_List_UX);
void Refresh_English_List_UX() {
    game_stl::Vector<game_stl::WString> lines{};
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    Clear_List_UX(0x140a11f28,true);
    if(*reimpl::at<std::int32_t>(0x140a11f2c)<0 || static_cast<std::int32_t>(statics::Vector_Size<0x48,3>(audio::Speech_Field<std::uint8_t,0x0>()))<*reimpl::at<std::int32_t>(0x140a11f2c))
        Assign_Wide_Text_TC(&text,L"Nothing Selected",16);
    else {
        auto* item=static_cast<English_List_Item_UX*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),*reimpl::at<std::int32_t>(0x140a11f2c)));
        if(item && item->Name->c_str()) {
            auto* source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(*reimpl::at<void*>(0x140a62260),item->Name->c_str()));
            if(&text!=source) Assign_Wide_Text_TC(&text,source->c_str(),source->Size);
            game_stl::String key; Make_List_Key_UX(key,true);
            Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::wstring*>(&text),reinterpret_cast<std::vector<std::wstring>*>(&lines));
            Free_Text_UX(key);
            for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<lines.size();++i) Add_List_Line_UX(0x140a11f28,true,&lines.First[i],i);
        }
    }
    List_Action_UX(&engine::ui::Reset_Named_Listbox_Scroll,0x140a11f28,true); List_Action_UX(&engine::ui::Refresh_Named_Listbox,0x140a11f28,true);
    game_stl::Tidy(&text);
    if(lines.First) { for(auto* line=lines.First;line!=lines.Last;++line) game_stl::Tidy(line); game_stl::Free_Storage(&lines); }
}
REIMPL_REPLACE(0x1400f85d0,leaf::Refresh_English_List_UX);
}

#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
// Fixed-bank language switching: game/audio/fixed_bank.cpp.

#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
namespace {
struct Prerequisite_Object_UX { std::uint8_t Unknown[0x4d]; std::uint8_t Unconditional; };
static_assert(offsetof(Prerequisite_Object_UX,Unconditional)==0x4d);
void Free_Dynamic_Heap_UX(void* memory) {
    using GetHeap=void*(*)(); using FreeHeap=std::int32_t(*)(void*,std::uint32_t,void*);
    (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,memory);
}
}
namespace leaf {
void Add_Random_Trigger_Prerequisite_UX(void*,void* object,std::int32_t trigger) {
    if(!trigger) { static_cast<Prerequisite_Object_UX*>(object)->Unconditional=1; return; }
    DynamicVectorClass<DynamicVectorClass<std::string>> outer{};
    DynamicVectorClass<std::string> inner{};
    // RTTI: DynamicVectorClass<DynamicVectorClass<string>> and DynamicVectorClass<string>.
    reimpl::use_original_vtable(&outer,0x14085ddb8);
    engine::modes::Install_Vector_Table(&inner,engine::modes::Vector_Kind::Strings);
    char name[32]; Format_Narrow_Unbounded_Flagged_IY(name,"RANDOM_TRIGGER_%d",static_cast<std::int32_t>(static_cast<std::uint32_t>(trigger)-1));
    game_stl::String text; text.Pointer=nullptr; game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    foundation::set_string_vector_capacity(&inner,10,0,1);
    auto* storage=inner.Vector;
    auto* entry=reinterpret_cast<game_stl::String*>(&storage[inner.ActiveCount++]);
    if(entry!=&text) Assign_String_TA(entry,text.c_str(),text.Size);
    const std::int32_t capacity=outer.VectorMax;
    if(capacity<=outer.ActiveCount) Resize_Nested_Strings_UM(&outer,static_cast<std::uint32_t>(capacity+((capacity/10<10)?10:capacity/10)),0,1);
    Assign_Dynamic_Strings_UC(&outer.Vector[outer.ActiveCount++],&inner);
    Append_Nested_Strings_UP(object,&outer);
    Debug_Printf("\011\011\011\011\011Prereq %s\012",name);
    Free_Text_UX(text);
    if(storage) { if(inner.IsAllocated) Free_Dynamic_Heap_UX(storage); else Delete_Strings_KO(storage,3); }
    reimpl::use_original_vtable(&outer,0x14085ddb8);
    if(outer.Vector) {
        if(outer.IsAllocated) Free_Dynamic_Heap_UX(outer.Vector);
        else if(reinterpret_cast<const std::uint64_t*>(outer.Vector)[-1]) {
            // DynamicVectorClass<DynamicVectorClass<string>> element slot 0,
            // deleting destructor; signature from call site 0x1404be1c9.
            Slot_UX<void*(*)(void*,std::uint32_t)>(outer.Vector,0)(outer.Vector,3);
        } else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769ca4)(reinterpret_cast<std::uint64_t*>(outer.Vector)-1,8);
    }
}
REIMPL_REPLACE(0x1404bdfa0,leaf::Add_Random_Trigger_Prerequisite_UX);
}

namespace {
void Maybe_Retain_UX(void* object) { if(object) Retain_UX(object); }
void Maybe_Release_UX(void* object) { if(object) Release_UX(object); }
}
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_api.hpp"
namespace {
struct Localization_Row_UX {
    std::uint32_t Checksum; std::uint32_t Padding; game_stl::String Key; game_stl::String Comment;
    std::int32_t UnusedIndex; std::int32_t Index; game_stl::WString Translations[11];
};
static_assert(offsetof(Localization_Row_UX,Key)==8);
static_assert(offsetof(Localization_Row_UX,Comment)==0x28);
static_assert(offsetof(Localization_Row_UX,UnusedIndex)==0x48);
static_assert(offsetof(Localization_Row_UX,Index)==0x4c);
static_assert(offsetof(Localization_Row_UX,Translations)==0x50);
}
namespace leaf {
void Parse_Localization_Row_UX(void* self,const wchar_t* input,std::int32_t length,std::int32_t* cursor,void* output) {
    auto* row=static_cast<Localization_Row_UX*>(output);
    std::uint8_t newline=0,quoted=0;
    game_stl::WString field; field.Pointer=nullptr; field.Size=0; field.Capacity=7;
    // The original stores an eighth, unused language argument; the recovered
    // parser reads only these seven parameters.
    auto next=[&](std::int32_t) { Parse_Wide_Table_Field_SN(self,input,length,cursor,&field,&newline,&quoted); };
    next(-1);
    if(newline!=1) {
        game_stl::String narrow; auto* converted=Construct_Utf8_From_Wide_BV(&narrow,field.c_str());
        Move_Assign_String_KX_Entry(&row->Key,converted); Free_Text_UX(narrow);
        auto* trimmed=static_cast<game_stl::String*>(Trim_Text_TLS_UT(row->Key.c_str()));
        if(&row->Key!=trimmed) Assign_String_TA(&row->Key,trimmed->c_str(),trimmed->Size);
        if(field.Size) {
            if(!row->Key.Size) row->Checksum=0;
            else {
                char key[256]; const char* source=row->Key.c_str(); char* target=key;
                do { *target++=*source; } while(*source++);
                row->Checksum=crc32_bytes_Entry(key,static_cast<std::uint32_t>(std::strlen(key)),0);
            }
            for(int i=0;i<6;++i) next(-1);
            row->UnusedIndex=-1;
            next(-1); next(-1);
            if(!field.Size) row->Index=-1;
            else {
                game_stl::String number; Construct_Utf8_From_Wide_BV(&number,field.c_str());
                row->Index=foundation::Parse_Integer(number.c_str()); Free_Text_UX(number);
            }
            for(int i=0;i<4;++i) next(-1);
            game_stl::String comment; auto* value=Construct_Utf8_From_Wide_BV(&comment,field.c_str());
            Move_Assign_String_KX_Entry(&row->Comment,value); Free_Text_UX(comment);
            for(auto& text:row->Translations) {
                text.Size=0; const_cast<wchar_t*>(text.c_str())[0]=0;
                Assign_Wide_Text_TC(&text,L"[TBL]",5);
            }
            for(std::int32_t i=0;i<11;++i) {
                field.Size=0; const_cast<wchar_t*>(field.c_str())[0]=0; next(i);
                if(!field.Size) { field.Size=0; const_cast<wchar_t*>(field.c_str())[0]=0; Assign_Wide_Text_TC(&field,L"[TBL]",5); }
                if(&row->Translations[i]!=&field) Assign_Wide_Text_TC(&row->Translations[i],field.c_str(),field.Size);
                if(newline==1) break;
            }
        }
    }
    game_stl::Tidy(&field);
}
REIMPL_REPLACE(0x1401fcb00,leaf::Parse_Localization_Row_UX);
}
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
namespace {
struct Target_Callback_UX { std::uint8_t Unknown[0x10]; luascript::LuaTable* Table; void* Script; std::uint8_t Unknown20[0x28]; std::int32_t Pending; };
static_assert(offsetof(Target_Callback_UX,Table)==0x10);
static_assert(offsetof(Target_Callback_UX,Script)==0x18);
static_assert(offsetof(Target_Callback_UX,Pending)==0x48);
struct Callback_Object_UX { std::uint8_t Unknown[0x58]; std::int32_t Owner; };
static_assert(offsetof(Callback_Object_UX,Owner)==0x58);
struct Callback_Script_UX { std::uint8_t Unknown[0xf0]; void* Context; };
static_assert(offsetof(Callback_Script_UX,Context)==0xf0);
struct Callback_Type_UX { void* Unknown; Callback_Type_UX* Parent; };
static_assert(offsetof(Callback_Type_UX,Parent)==8);
struct Callback_Child_UX { std::uint8_t Unknown[0x38]; void* Callback; };
static_assert(offsetof(Callback_Child_UX,Callback)==0x38);
struct Callback_Container_UX { std::uint8_t Unknown[0x50]; Callback_Child_UX* Child; };
static_assert(offsetof(Callback_Container_UX,Child)==0x50);
struct Callback_Context_UX { std::uint8_t Unknown[0x28]; Callback_Container_UX* Container; };
static_assert(offsetof(Callback_Context_UX,Container)==0x28);
struct Callback_Player_UX { std::uint8_t Unknown[0x360]; void* State; };
static_assert(offsetof(Callback_Player_UX,State)==0x360);
void Notify_Target_UX(void* receiver,void* object) {
    // signature from call sites 0x140723c66/0x140723ce4: RCX receiver,
    // RDX object, slot 20; result ignored.
    Slot_UX<void(*)(void*,void*)>(receiver,20)(receiver,object);
}
void Append_Callback_Argument_UX(luascript::LuaTable* table,luascript::LuaVar* value) {
    if(table->Value.Last==table->Value.End) leaf::Insert_Ref_Vector_TB(&table->Value,table->Value.Last,&value);
    else { *table->Value.Last=value; Maybe_Retain_UX(value); ++table->Value.Last; }
}
}
namespace leaf {
void Notify_Target_Arrival_UX(void* self,void* embeddedObject) {
    auto* state=static_cast<Target_Callback_UX*>(self);
    state->Pending=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Pending)-1);
    void* object=embeddedObject ? static_cast<std::uint8_t*>(embeddedObject)-0x38 : nullptr;
    void* script=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(self)-8);
    if(script) {
        // signature from call site 0x140723afc: RCX script, slot 4;
        // RDX holds only the vtable scratch, RAX is the type-info chain.
        auto* type=Slot_UX<Callback_Type_UX*(*)(void*)>(script,4)(script);
        for(;type;type=type->Parent) if(engine::lua::Type_Matches(type,0x140a441e0)) {
            auto* holder=static_cast<Callback_Script_UX*>(script);
            auto* wrapped=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(holder->Context)),1));
            luascript::LuaTable* arguments=nullptr;
            if(wrapped) {
                arguments=luascript::Alloc_Lua_Table(); Maybe_Retain_UX(wrapped);
                Append_Callback_Argument_UX(arguments,wrapped); Maybe_Release_UX(wrapped); Maybe_Retain_UX(arguments);
            }
            void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(holder->Context));
            // signature from call site 0x140723c42: RCX script, RDX
            // context, R8 arguments; slot 20, result ignored.
            Slot_UX<void(*)(void*,void*,void*)>(script,20)(script,context,arguments);
            auto* childContext=static_cast<Callback_Context_UX*>(Get_Target_Child_Value_UB(holder->Context));
            Notify_Target_UX(childContext->Container->Child->Callback,object);
            Queue_Sole_Reference_UQ(&arguments,0,0,0); Maybe_Release_UX(arguments); return;
        }
    }
    if(!state->Table) {
        auto* table=luascript::Alloc_Lua_Table();
        if(state->Table!=table) { Maybe_Release_UX(state->Table); state->Table=table; Maybe_Retain_UX(table); }
    }
    auto* wrapped=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,state->Script,1));
    Maybe_Retain_UX(wrapped); engine::lua::With_Reference(wrapped,[&]{Append_Callback_Argument_UX(state->Table,wrapped);});
    auto* owner=static_cast<Callback_Player_UX*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Callback_Object_UX*>(object)->Owner));
    if(owner->State) {
        void* result;
        auto** iterator=static_cast<Callback_Container_UX***>(Find_Element_Iterator_By_Key_Entry(owner->State,&result,*engine::modes::Manager_Field<std::uint64_t,0x38>()));
        Notify_Target_UX((*iterator)[0]->Child->Callback,object);
    }
}
REIMPL_REPLACE(0x140723ac0,leaf::Notify_Target_Arrival_UX);
}

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Registered_Name_UX { char* Text; std::uint64_t Token; };
static_assert(sizeof(Registered_Name_UX)==0x10);
struct Name_Reference_UX { game_stl::String Name; Registered_Name_UX Reference; };
static_assert(sizeof(Name_Reference_UX)==0x30);
static_assert(offsetof(Name_Reference_UX,Reference)==0x20);
struct Map_Description_UX {
    game_stl::String Name; std::uint32_t Type; std::uint32_t Mode;
    game_stl::String Texts[5]; std::uint8_t Flags[4]; std::uint32_t Values[3];
    DynamicVectorClass<std::uint8_t> Keyed[3]; std::uint8_t RegisteredText[0x20];
    game_stl::Vector<game_stl::String> StringLists[2]; DynamicVectorClass<void*> Pointers;
    DynamicVectorClass<std::uint8_t> Triples[2]; DynamicVectorClass<Name_Reference_UX> References;
    DynamicVectorClass<std::uint8_t> MoreKeyed; game_stl::String ExtraName;
    std::uint32_t Value208; std::uint8_t Pad20c[4]; game_stl::Vector<game_stl::String> List210;
    std::uint8_t Flag228; std::uint8_t Pad229[3]; std::uint32_t Values22c[4];
    game_stl::String Name240; std::uint8_t Flag260; std::uint8_t Pad261[7];
    game_stl::Vector<std::uint32_t> Dwords268; std::uint32_t Values280[3]; std::uint8_t Pad28c[4];
    game_stl::Vector<game_stl::String> Lists290[3]; game_stl::Vector<std::uint32_t> Dwords2d8;
    std::uint32_t Values2f0[3]; std::uint8_t Pad2fc[4]; game_stl::Vector<game_stl::String> Lists300[3];
    DynamicVectorClass<game_stl::String> Strings348; game_stl::Vector<game_stl::String> List360;
    std::uint8_t FinalFlags[3];
};
static_assert(offsetof(Map_Description_UX,Name)==0x0);
static_assert(offsetof(Map_Description_UX,Type)==0x20);
static_assert(offsetof(Map_Description_UX,Mode)==0x24);
static_assert(offsetof(Map_Description_UX,Texts)==0x28);
static_assert(offsetof(Map_Description_UX,Flags)==0xc8);
static_assert(offsetof(Map_Description_UX,Values)==0xcc);
static_assert(offsetof(Map_Description_UX,Keyed)==0xd8);
static_assert(offsetof(Map_Description_UX,RegisteredText)==0x120);
static_assert(offsetof(Map_Description_UX,StringLists)==0x140);
static_assert(offsetof(Map_Description_UX,Pointers)==0x170);
static_assert(offsetof(Map_Description_UX,Triples)==0x188);
static_assert(offsetof(Map_Description_UX,References)==0x1b8);
static_assert(offsetof(Map_Description_UX,MoreKeyed)==0x1d0);
static_assert(offsetof(Map_Description_UX,ExtraName)==0x1e8);
static_assert(offsetof(Map_Description_UX,Value208)==0x208);
static_assert(offsetof(Map_Description_UX,List210)==0x210);
static_assert(offsetof(Map_Description_UX,Flag228)==0x228);
static_assert(offsetof(Map_Description_UX,Values22c)==0x22c);
static_assert(offsetof(Map_Description_UX,Name240)==0x240);
static_assert(offsetof(Map_Description_UX,Flag260)==0x260);
static_assert(offsetof(Map_Description_UX,Dwords268)==0x268);
static_assert(offsetof(Map_Description_UX,Values280)==0x280);
static_assert(offsetof(Map_Description_UX,Lists290)==0x290);
static_assert(offsetof(Map_Description_UX,Dwords2d8)==0x2d8);
static_assert(offsetof(Map_Description_UX,Values2f0)==0x2f0);
static_assert(offsetof(Map_Description_UX,Lists300)==0x300);
static_assert(offsetof(Map_Description_UX,Strings348)==0x348);
static_assert(offsetof(Map_Description_UX,List360)==0x360);
static_assert(offsetof(Map_Description_UX,FinalFlags)==0x378);

void Assign_Text_UX(game_stl::String& dest,const game_stl::String& source) {
    if(&dest!=&source) leaf::Assign_String_TA(&dest,source.c_str(),source.Size);
}
void Assign_String_List_UX(game_stl::Vector<game_stl::String>& dest,const game_stl::Vector<game_stl::String>& source) {
    if(&dest!=&source) leaf::Assign_String_Range_TZ(&dest,source.First,source.Last);
}
}
namespace leaf {
void* Assign_Map_Description_UX(void* self,const void* source) {
    auto& d=*static_cast<Map_Description_UX*>(self); auto& s=*static_cast<const Map_Description_UX*>(source);
    Assign_Text_UX(d.Name,s.Name); d.Type=s.Type; d.Mode=s.Mode;
    for(std::size_t i=0;i<5;++i) Assign_Text_UX(d.Texts[i],s.Texts[i]);
    for(std::size_t i=0;i<4;++i) d.Flags[i]=s.Flags[i];
    for(std::size_t i=0;i<3;++i) d.Values[i]=s.Values[i];
    for(std::size_t i=0;i<3;++i) Assign_Dynamic_Keyed_Text_UB(&d.Keyed[i],&s.Keyed[i]);
    Assign_And_Set_Flag_LS_Entry(d.RegisteredText,s.RegisteredText);
    for(std::size_t i=0;i<2;++i) Assign_String_List_UX(d.StringLists[i],s.StringLists[i]);
    if(&d.Pointers!=&s.Pointers) {
        foundation::free_dynamic_vector_storage(&d.Pointers);
        d.Pointers.VectorMax=s.Pointers.VectorMax; d.Pointers.IsAllocated=s.Pointers.IsAllocated;
        if(d.Pointers.VectorMax) {
            Resize_Pointer_Vector_BV(&d.Pointers,static_cast<std::uint32_t>(d.Pointers.VectorMax),0,1);
            std::int32_t count=s.Pointers.ActiveCount;
            for(std::int32_t i=0;i<count;++i) { d.Pointers.Vector[i]=s.Pointers.Vector[i]; count=s.Pointers.ActiveCount; }
            d.Pointers.ActiveCount=count;
        }
    }
    for(std::size_t i=0;i<2;++i) Assign_Triple_Text_Vector_US(&d.Triples[i],&s.Triples[i]);
    if(&d.References!=&s.References) {
        ::engine::resources::Clear_Campaign_Override_Names(&d.References);
        d.References.VectorMax=s.References.VectorMax; d.References.IsAllocated=s.References.IsAllocated;
        if(d.References.VectorMax) {
            Resize_Name_Reference_Array_TJ(&d.References,d.References.VectorMax,0,1);
            std::int32_t count=s.References.ActiveCount;
            for(std::int32_t i=0;i<count;++i) {
                Assign_Text_UX(d.References.Vector[i].Name,s.References.Vector[i].Name);
                Assign_Registered_Text_KL(&d.References.Vector[i].Reference,&s.References.Vector[i].Reference);
                count=s.References.ActiveCount;
            }
            d.References.ActiveCount=count;
        }
    }
    Assign_Dynamic_Keyed_Text_UB(&d.MoreKeyed,&s.MoreKeyed); Assign_Text_UX(d.ExtraName,s.ExtraName);
    d.Value208=s.Value208; Assign_String_List_UX(d.List210,s.List210);
    d.Flag228=s.Flag228; for(std::size_t i=0;i<4;++i) d.Values22c[i]=s.Values22c[i];
    Assign_Text_UX(d.Name240,s.Name240); d.Flag260=s.Flag260;
    Assign_Dword_Vector_UC(&d.Dwords268,&s.Dwords268);
    for(std::size_t i=0;i<3;++i) d.Values280[i]=s.Values280[i];
    for(std::size_t i=0;i<3;++i) Assign_String_List_UX(d.Lists290[i],s.Lists290[i]);
    Assign_Dword_Vector_UC(&d.Dwords2d8,&s.Dwords2d8);
    for(std::size_t i=0;i<3;++i) d.Values2f0[i]=s.Values2f0[i];
    for(std::size_t i=0;i<3;++i) Assign_String_List_UX(d.Lists300[i],s.Lists300[i]);
    if(&d.Strings348!=&s.Strings348) {
        foundation::clear_string_vector(reinterpret_cast<DynamicVectorClass<std::string>*>(&d.Strings348));
        d.Strings348.VectorMax=s.Strings348.VectorMax; d.Strings348.IsAllocated=s.Strings348.IsAllocated;
        if(d.Strings348.VectorMax) {
            foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(&d.Strings348),static_cast<std::uint32_t>(d.Strings348.VectorMax),0,1);
            std::int32_t count=s.Strings348.ActiveCount;
            for(std::int32_t i=0;i<count;++i) { Assign_Text_UX(d.Strings348.Vector[i],s.Strings348.Vector[i]); count=s.Strings348.ActiveCount; }
            d.Strings348.ActiveCount=count;
        }
    }
    Assign_String_List_UX(d.List360,s.List360);
    for(std::size_t i=0;i<3;++i) d.FinalFlags[i]=s.FinalFlags[i];
    return self;
}
REIMPL_REPLACE(0x140478430,leaf::Assign_Map_Description_UX);
}

#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include <xmmintrin.h>
namespace {
struct Grid_Point_UX { std::int32_t X; std::int32_t Y; };
static_assert(sizeof(Grid_Point_UX)==8);
static_assert(offsetof(Grid_Point_UX,Y)==4);
struct Grid_Cell_UX { std::uint8_t Unknown[0x14]; std::uint32_t Region; std::uint32_t Tail; };
static_assert(sizeof(Grid_Cell_UX)==0x1c);
static_assert(offsetof(Grid_Cell_UX,Region)==0x14);
struct Grid_Cell_Store_UX { std::uint8_t Unknown[0x10]; Grid_Cell_UX* Cells; };
static_assert(offsetof(Grid_Cell_Store_UX,Cells)==0x10);
struct Collision_Grid_UX {
    std::uint8_t Unknown[0x18]; std::uint32_t** CellIndices; std::uint8_t Unknown20[0x10]; Grid_Cell_Store_UX** CellStores;
    std::uint8_t Unknown38[0x28]; game_stl::Vector<game_stl::Vector<std::int32_t>>* Layers;
    std::int32_t Stride; std::uint8_t Unknown6c[0x34]; std::int32_t X; std::int32_t Y; std::int32_t Width; std::int32_t Height;
};
static_assert(offsetof(Collision_Grid_UX,CellIndices)==0x18);
static_assert(offsetof(Collision_Grid_UX,CellStores)==0x30);
static_assert(offsetof(Collision_Grid_UX,Layers)==0x60);
static_assert(offsetof(Collision_Grid_UX,Stride)==0x68);
static_assert(offsetof(Collision_Grid_UX,X)==0xa0);
static_assert(offsetof(Collision_Grid_UX,Y)==0xa4);
static_assert(offsetof(Collision_Grid_UX,Width)==0xa8);
static_assert(offsetof(Collision_Grid_UX,Height)==0xac);
bool Grid_Contains_UX(const Collision_Grid_UX* grid,Grid_Point_UX point) {
    return grid->X<=point.X && point.X<grid->X+grid->Width && grid->Y<=point.Y && point.Y<grid->Y+grid->Height;
}
std::uint32_t Grid_Region_UX(Collision_Grid_UX* grid,Grid_Point_UX point,std::int32_t layer,bool checkLayer) {
    if(!Grid_Contains_UX(grid,point)) return 0xffffffff;
    std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call sites 0x14050f6ad/0x14050f7e7/0x14050f946/
    // 0x14050fa80: RCX game, slot 28, EAX mode; no other defined arguments.
    if(game) mode=Slot_UX<std::int32_t(*)(void*)>(game,28)(game);
    if(mode!=1) return 0xffffffff;
    leaf::Rebuild_Collision_Grid_UB(grid);
    if(checkLayer && layer!=0) return 0xffffffff;
    if(!Grid_Contains_UX(grid,point)) return 0xffffffff;
    const auto index=static_cast<std::uint32_t>((point.Y-grid->Y)*grid->Stride-grid->X+point.X);
    return (*grid->CellStores)->Cells[(*grid->CellIndices)[index]].Region;
}
void Append_Grid_Point_UX(game_stl::Vector<Grid_Point_UX>& points,Grid_Point_UX point) {
    if(points.Last==points.End) leaf::Insert_Pair32_Reallocate_SS(&points,points.Last,&point);
    else *points.Last++=point;
}
}
namespace leaf {
std::uint32_t Find_Nearby_Region_Point_UX(void* self,const float* start,const float* destination,std::int32_t layer,std::int32_t object,std::int32_t radius,float* output) {
    if(object==-1 || layer==-1) return 0;
    auto* grid=static_cast<Collision_Grid_UX*>(self); Rebuild_Collision_Grid_UB(self);
    Grid_Point_UX target{_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+destination[0])/ engine::modes::Terrain_Grid().Cell_Width)),_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+destination[1])/ engine::modes::Terrain_Grid().Cell_Height))};
    const auto targetIndex=Collision_Cell_Value_UP(self,&target.X,object,layer);
    Grid_Point_UX origin{_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+start[0])/ engine::modes::Terrain_Grid().Cell_Width)),_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+start[1])/ engine::modes::Terrain_Grid().Cell_Height))};
    const auto startIndex=Collision_Cell_Value_UP(self,&origin.X,object,layer);
    auto* regions=grid->Layers[layer].First;
    const auto targetRegion=targetIndex==0xffffffff ? -1 : regions[object].First[targetIndex];
    const auto startRegion=startIndex==0xffffffff ? -1 : regions[object].First[startIndex];
    if((targetRegion==-1 && !Grid_Contains_UX(grid,target)) || targetRegion==startRegion) {
        output[0]=start[0]; output[1]=start[1]; output[2]=start[2]; return 1;
    }
    game_stl::Vector<Grid_Point_UX> points{};
    auto pair=[&](Grid_Point_UX first,Grid_Point_UX second) {
        auto value=Grid_Region_UX(grid,first,layer,true);
        if(value==0xffffffff) return;
        if(regions[object].First[value]==targetRegion) Append_Grid_Point_UX(points,first);
        value=Grid_Region_UX(grid,second,layer,false);
        if(value!=0xffffffff && regions[object].First[value]==targetRegion) Append_Grid_Point_UX(points,second);
    };
    for(std::int32_t ring=1;ring<radius;++ring) {
        for(std::int32_t delta=-ring;delta<=ring;++delta) pair({origin.X+delta,origin.Y+ring},{origin.X-delta,origin.Y-ring});
        for(std::int32_t delta=1-ring;delta<ring;++delta) pair({origin.X+ring,origin.Y+delta},{origin.X-ring,origin.Y-delta});
        if(!points.size()) continue;
        std::uint32_t best=0; float bestDistance=0;
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<points.size();++i) {
            const float dy=static_cast<float>(points.First[i].Y)* engine::modes::Terrain_Grid().Cell_Height-destination[1];
            const float dx=static_cast<float>(points.First[i].X)* engine::modes::Terrain_Grid().Cell_Width-destination[0];
            const float dz=0.0f-destination[2];
            const float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
            if(i==0 || distance<bestDistance) { best=i; bestDistance=distance; }
        }
        const float x=static_cast<float>(points.First[best].X)* engine::modes::Terrain_Grid().Cell_Width;
        const float y=static_cast<float>(points.First[best].Y)* engine::modes::Terrain_Grid().Cell_Height;
        output[2]=0; output[0]=x; output[1]=y;
        game_stl::Free_Storage(&points); return 1;
    }
    if(points.First) game_stl::Free_Storage(&points);
    return 0;
}
REIMPL_REPLACE(0x14050f480,leaf::Find_Nearby_Region_Point_UX);
}

#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
namespace {
struct LAN_Player_Left_UX { game_stl::WString Name; std::uint8_t Unknown20[0x50]; std::uint8_t Key[6]; std::uint8_t Unknown76[0x1a]; std::int32_t Color; };
static_assert(offsetof(LAN_Player_Left_UX,Name)==0);
static_assert(offsetof(LAN_Player_Left_UX,Key)==0x70);
static_assert(offsetof(LAN_Player_Left_UX,Color)==0x90);
}
namespace leaf {
void Display_LAN_Player_Left_UX(void* player) {
    if(!player) return;
    auto* record=static_cast<LAN_Player_Left_UX*>(player);
    wchar_t buffer[1024]; const wchar_t* source=record->Name.c_str(); wchar_t* target=buffer;
    do { *target++=*source; } while(*source++);
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LAN_LOBBY_PLAYER_LEFT"));
    game_stl::WString suffix; suffix.Size=localized->Size;
    if(suffix.Size<8) { suffix.Capacity=7; std::memcpy(suffix.Buffer,localized->c_str(),16); }
    else {
        suffix.Capacity=std::min<std::uint64_t>(suffix.Size|7,0x7ffffffffffffffe);
        suffix.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&suffix,suffix.Capacity+1));
        std::memmove(suffix.Pointer,localized->c_str(),suffix.Size*2+2);
    }
    target=buffer; while(*target) ++target; source=suffix.c_str();
    do { *target++=*source; } while(*source++);
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    game_stl::String key; Make_Inline_Text_UX(key,reimpl::at<const char>(0x140815180),15);
    const auto hash=Hash_Six_Byte_Key_RY(record->Key);
    engine::ui::Remove_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),reinterpret_cast<const std::string*>(&key),hash,1);
    Free_Text_UX(key);
    float color[4];
    Copy_Float4(color,static_cast<const float*>(players::Lookup_Color(record->Color)));
    key.Pointer=static_cast<char*>(game_stl::Game_New(32)); key.Size=17; key.Capacity=31;
    std::memcpy(key.Pointer,"IDC_LAN_CHAT_LIST\000",18);
    const auto index=*reimpl::at<std::uint32_t>(0x140a61f24);
    *reimpl::at<std::uint32_t>(0x140a61f24)=index+1;
    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),reinterpret_cast<const std::string*>(&key),&text,index,color,color,0,0,1,0);
    Free_Text_UX(key);

    game_stl::Tidy(&text); game_stl::Tidy(&suffix);
}
REIMPL_REPLACE(0x1400b2fa0,leaf::Display_LAN_Player_Left_UX);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include <new>
namespace {
struct Parsed_Map_UX {
    game_stl::String Filename; game_stl::WString Name; game_stl::WString DisplayName;
    game_stl::WString Description; game_stl::WString UpperName;
    std::uint32_t Type; std::uint32_t Flags; std::uint32_t PlayerMask; std::uint32_t Players; std::uint32_t Version;
    std::uint8_t HasData; std::uint8_t Early; std::uint8_t Unknownb6[6]; float ValueBC; float ValueC0; std::uint8_t Unknownc4[4];
    DynamicVectorClass<Grid_Point_UX> Points; void* Data; std::int32_t DataSize;
};
static_assert(offsetof(Parsed_Map_UX,Filename)==0x0);
static_assert(offsetof(Parsed_Map_UX,Name)==0x20);
static_assert(offsetof(Parsed_Map_UX,DisplayName)==0x40);
static_assert(offsetof(Parsed_Map_UX,Description)==0x60);
static_assert(offsetof(Parsed_Map_UX,UpperName)==0x80);
static_assert(offsetof(Parsed_Map_UX,Type)==0xa0);
static_assert(offsetof(Parsed_Map_UX,Flags)==0xa4);
static_assert(offsetof(Parsed_Map_UX,PlayerMask)==0xa8);
static_assert(offsetof(Parsed_Map_UX,Players)==0xac);
static_assert(offsetof(Parsed_Map_UX,Version)==0xb0);
static_assert(offsetof(Parsed_Map_UX,HasData)==0xb4);
static_assert(offsetof(Parsed_Map_UX,Early)==0xb5);
static_assert(offsetof(Parsed_Map_UX,ValueBC)==0xbc);
static_assert(offsetof(Parsed_Map_UX,ValueC0)==0xc0);
static_assert(offsetof(Parsed_Map_UX,Points)==0xc8);
static_assert(offsetof(Parsed_Map_UX,Data)==0xe0);
static_assert(offsetof(Parsed_Map_UX,DataSize)==0xe8);

void Empty_Wide_UX(game_stl::WString& text) { text.Pointer=nullptr; text.Size=0; text.Capacity=7; }
void Copy_Wide_Construct_UX(game_stl::WString& result,const game_stl::WString& source) {
    result.Size=source.Size;
    if(result.Size<8) { result.Capacity=7; std::memcpy(result.Buffer,source.c_str(),16); }
    else {
        result.Capacity=std::min<std::uint64_t>(result.Size|7,0x7ffffffffffffffe);
        result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,result.Capacity+1));
        std::memmove(result.Pointer,source.c_str(),result.Size*2+2);
    }
}
}
namespace leaf {
void Parse_Map_Header_UX(void*,void* ownedFilename,void* output) {
    engine::maps::Parse(*static_cast<game_stl::String*>(ownedFilename),*static_cast<engine::maps::Record*>(output));
}
REIMPL_REPLACE(0x14047b030,leaf::Parse_Map_Header_UX);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Economy_Type_UX { std::uint8_t Unknown[0x140]; game_stl::WString Name; };
static_assert(offsetof(Economy_Type_UX,Name)==0x140);
struct Economy_Key_UX { std::uint32_t Id; std::uint32_t Padding; void* Type; void* Object; std::uint32_t Flags; std::uint32_t Tail; };
static_assert(sizeof(Economy_Key_UX)==0x20);
static_assert(offsetof(Economy_Key_UX,Type)==8);
struct Economy_Node_UX { Economy_Node_UX* Next; Economy_Node_UX* Previous; float Income; std::uint32_t Value14; std::uint32_t Value18; std::uint32_t Padding; Economy_Key_UX Key; };
static_assert(sizeof(Economy_Node_UX)==0x40);
static_assert(offsetof(Economy_Node_UX,Income)==0x10);
static_assert(offsetof(Economy_Node_UX,Value14)==0x14);
static_assert(offsetof(Economy_Node_UX,Value18)==0x18);
static_assert(offsetof(Economy_Node_UX,Key)==0x20);
struct Economy_List_Owner_UX { std::uint8_t Unknown[0x268]; Economy_Node_UX* Head; };
static_assert(offsetof(Economy_List_Owner_UX,Head)==0x268);
struct Economy_Object_UX { std::uint8_t Unknown[0xb8]; Economy_List_Owner_UX* IncomeSource; std::uint8_t Unknownc0[0x1d8]; Economy_Type_UX* Type; void* Model; };
static_assert(offsetof(Economy_Object_UX,IncomeSource)==0xb8);
static_assert(offsetof(Economy_Object_UX,Type)==0x298);
static_assert(offsetof(Economy_Object_UX,Model)==0x2a0);
struct Economy_Component_UX { std::uint8_t Unknown[0x28]; void* Owner; };
static_assert(offsetof(Economy_Component_UX,Owner)==0x28);
struct Economy_Facility_UX { std::uint8_t Unknown[0x1820]; game_stl::String Image; };
static_assert(offsetof(Economy_Facility_UX,Image)==0x1820);
struct Economy_Model_UX { std::uint8_t Unknown[0xc4]; std::uint32_t State; };
static_assert(offsetof(Economy_Model_UX,State)==0xc4);
void Economy_Visible_UX(game_stl::String& key,std::uint8_t value) {
    leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key),value);
}
void Economy_Text_UX(game_stl::String& key,game_stl::WString& text,bool copyKey) {
    game_stl::WString textCopy; Empty_Wide_UX(textCopy);
    leaf::Assign_Wide_Text_TC(&textCopy,text.c_str(),std::wcslen(text.c_str()));
    if(copyKey) {
        game_stl::String keyCopy; keyCopy.Pointer=nullptr; game_stl::Construct_Empty(&keyCopy);
        leaf::Assign_String_TA(&keyCopy,key.c_str(),std::strlen(key.c_str()));
        leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&keyCopy),&textCopy);
        Free_Text_UX(keyCopy);
    } else leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key),&textCopy);
    game_stl::Tidy(&textCopy);
}
float* White_Color_UX(float* color) {
    return engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);
}
void Economy_Gadget_Action_UX(engine::ui::Named_Custom_Image_Action action,game_stl::String& key) {
    action(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key));
}
}
namespace leaf {
void Display_Planet_Economy_UX(void* self,std::int32_t index) {
    auto* object=static_cast<Economy_Object_UX*>(self);
    auto* type=object->Type; auto* incomeSource=object->IncomeSource;
    // signature from call site 0x140110e76: RCX object, EDX behavior=3,
    // slot 2; RAX is the component pointer.
    auto* component=Slot_UX<Economy_Component_UX*(*)(void*,std::uint32_t)>(self,2)(self,3);
    game_stl::WString text; Empty_Wide_UX(text);
    game_stl::String key; key.Pointer=nullptr; game_stl::Construct_Empty(&key);
    if(&text!=&type->Name) Assign_Wide_Text_TC(&text,type->Name.c_str(),type->Name.Size);
    Format_String_UA(&key,"IDC_PLANET_NAME%d",index); Economy_Text_UX(key,text,false);
    const float credits=reimpl::original<float(*)(void*,void*)>(0x1403f9610)(component,component->Owner);
    Format_String_UA(&key,"IDC_CREDIT_STATIC%d",index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816868),static_cast<double>(credits));
    // Both COMISS branches perform the same copies and setter calls.
    Economy_Text_UX(key,text,true);
    const auto base=Round_Float_To_Int(reimpl::original<float(*)(void*,void*)>(0x1403f8a60)(component,component->Owner));
    Format_String_UA(&key,"IDC_BASE_CREDIT_VALUE_%d",index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),base); Economy_Text_UX(key,text,true); Economy_Visible_UX(key,1);
    const auto trade=Round_Float_To_Int(Aggregate_Trade_Route_Modifiers_SZ(component,component->Owner,nullptr,0));
    Format_String_UA(&key,"IDC_TRADE_ROUTE_INCOME_%d",index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),trade); Economy_Text_UX(key,text,true); Economy_Visible_UX(key,1);
    auto* head=static_cast<Economy_Node_UX*>(game_stl::Game_New(0x40)); head->Next=head; head->Previous=head;
    std::uint64_t count=0;
    for(auto* source=incomeSource->Head->Next;source!=incomeSource->Head;source=source->Next) {
        if(count==0x3ffffffffffffff) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        auto* node=static_cast<Economy_Node_UX*>(game_stl::Game_New(0x40));
        node->Income=source->Income; node->Value14=source->Value14; node->Value18=source->Value18;
        Copy_Object_Key_Record_Entry(&node->Key,&source->Key);
        auto* previous=head->Previous; ++count; node->Next=head; node->Previous=previous; head->Previous=node; previous->Next=node;
    }
    Format_String_UA(&key,"IDC_MINING_FACILITY_ICON_%d",index); Economy_Visible_UX(key,0); Economy_Gadget_Action_UX(&engine::ui::Clear_Named_Custom_Image_Border_Color,key);
    Format_String_UA(&key,"IDC_NUM_MINING_FACILITIES_STATIC_%d",index); Economy_Visible_UX(key,0);
    std::uint32_t facilityCount=0,facilityIncome=0;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        if(node->Income!=0.0f && node->Key.Type && leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(node->Key.Type),95,-1)) {
            facilityIncome+=static_cast<std::uint32_t>(Round_Float_To_Int(node->Income)); ++facilityCount;
            if(facilityCount==1) {
                Format_String_UA(&key,"IDC_MINING_FACILITY_ICON_%d",index);
                game_stl::String image; Copy_String_Construct(&image,&static_cast<Economy_Facility_UX*>(node->Key.Type)->Image);
                float color[4]; const float* white=White_Color_UX(color);
                Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::string*>(&image),white,2,1);
                Free_Text_UX(image);  Economy_Visible_UX(key,1);
            }
        }
    }
    Format_String_UA(&key,"IDC_MINING_FACILITY_INCOME_%d",index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),facilityIncome); Economy_Text_UX(key,text,true); Economy_Visible_UX(key,1);
    if(static_cast<std::int32_t>(facilityCount)>0) {
        Format_String_UA(&key,"IDC_NUM_MINING_FACILITIES_STATIC_%d",index);
        Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140804eb0),facilityCount); Economy_Text_UX(key,text,true); Economy_Visible_UX(key,1);
    }
    Format_String_UA(&key,"IDC_TOTAL_INCOME_%d",index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),static_cast<std::uint32_t>(trade)+facilityIncome+static_cast<std::uint32_t>(base)); Economy_Text_UX(key,text,true); Economy_Visible_UX(key,1);
    void* scene=nullptr;
    if(void* memory=game_stl::Game_New(0x140)) { scene=Construct_Rts_Scene_US(memory); Maybe_Retain_UX(scene); }
    // signature from call site 0x140111c33: RCX model factory, EDX=0,
    // slot 4, RAX model pointer.
    void* model=Slot_UX<void*(*)(void*,std::uint32_t)>(object->Model,4)(object->Model,0); Maybe_Retain_UX(model);
    Set_Model_Animation_State_RO(model,0,0,1,0,0,0,0);
    static_cast<Economy_Model_UX*>(game::Get_Hierarchy_Model(model))->State=1;
    void* camera=nullptr;
    if(void* memory=game_stl::Game_New(0x48)) { camera=Construct_Camera_BT(memory); Maybe_Retain_UX(camera); }
    // signature from call site 0x140111caf: RCX model only, slot 7;
    // RAX points to twelve floats.
    float matrix[12]; std::memcpy(matrix,Slot_UX<const float*(*)(void*)>(model,7)(model),sizeof(matrix));
    const float pi=(0x1.921fb6p+1f);
    const float angle=((pi* (2.0f))/ (360.0f))* (150.0f);
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    const float sine=(bits&0x7f800000)>0x1d000000 ? foundation::Sine(angle) : angle;
    const float cosine=(bits&0x7f800000)>0x1d000000 ? foundation::Cosine(angle) : ::engine::constants::Scalar_One;
    for(std::size_t row=0;row<3;++row) {
        const float a=matrix[row*4],b=matrix[row*4+1]; matrix[row*4]=cosine*a+sine*b; matrix[row*4+1]=cosine*b-a*sine;
    }
    float center[3]={matrix[3],matrix[7],matrix[11]};
    // signature from call site 0x140111e9d: RCX model, RDX matrix,
    // slot 5; result ignored.
    Slot_UX<void(*)(void*,const float*)>(model,5)(model,matrix);
    float eye[3]={center[0]+0.0f,center[1]+ (0x1.1cp+5f),center[2]+ (0x1.ep+3f)};
    Translate_Camera_Local_BT(camera,eye);
    float view[40]; Look_At_Matrix_CH(view,eye,center,0); Copy_Block48_LS_Entry(camera,reinterpret_cast<const std::uint32_t*>(view));
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,0,(0x1p-1f),-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,1,0,-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,2,0,-1);
    float ambient[3]={0.05f,0.05f,(0x1.1eb852p-4f)};
    engine::graphics::Set_Game_Scene_Ambient(scene,ambient,-1);
    const float yaw=((pi* (2.0f))/ (360.0f))* (-30.0f);
    const float pitch=((pi* (2.0f))/ (360.0f))* (45.0f);
    Set_Light_Direction_Angles_BW(scene,0,yaw,pitch,-1);
    // signatures from call sites 0x140111fcb/0x140111fd7: RCX scene,
    // RDX camera/model, slots 8/5; results ignored.
    Slot_UX<void(*)(void*,void*)>(scene,8)(scene,camera); Slot_UX<void(*)(void*,void*)>(scene,5)(scene,model);
    if(reimpl::original<bool(*)(void*,void*,std::uint32_t,std::uint8_t,std::uint8_t)>(0x14013ce10)(*reimpl::at<void*>(0x140a62550),*reimpl::at<void*>(0x140a62388),1,1,1)) {
        // signature from call site 0x140112035: RCX scene, EDX=0,
        // slot 10; result ignored.
        Slot_UX<void(*)(void*,std::uint32_t)>(scene,10)(scene,0); End_Scene_RW();
        void* texture=reimpl::original<void*(*)(void*)>(0x14013d250)(*reimpl::at<void*>(0x140a62550));
        texture=Copy_Texture_For_Format_PS(texture,0);
        void* wrapped=nullptr;
        if(void* memory=game_stl::Game_New(0x20)) { wrapped=TextureClass_Construct_OZ(memory,texture); Maybe_Retain_UX(wrapped); }
        Format_String_UA(&key,"IDC_PLANET_ICON%d",index);
        float color[4]; float* white=White_Color_UX(color);
        engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key),wrapped,white,1,1);
         Economy_Gadget_Action_UX(&engine::ui::Clear_Named_Custom_Image_Border_Color,key);
        engine::ui::Set_Named_Custom_Image_Scrolling(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&key),1);
        Maybe_Release_UX(wrapped);
    }
    Release_UX(scene); Maybe_Release_UX(camera); Release_UX(model);
    head->Previous->Next=nullptr;
    auto* node=head->Next;
    while(node) { auto* next=node->Next; Clear_Object_Key_Record(&node->Key); game_stl::Game_Delete(node,0x40); node=next; }
    game_stl::Game_Delete(head,0x40); Free_Text_UX(key); game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140110e40,leaf::Display_Planet_Economy_UX);
}
