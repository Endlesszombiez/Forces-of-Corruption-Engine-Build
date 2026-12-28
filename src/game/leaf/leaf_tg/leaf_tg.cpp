#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include <stdexcept>
#include "game/ui/ime_locale_indicator.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include <Windows.h>
#include <d3d9.h>
#include <cstring>
#include <cstddef>
#include <limits>
#include <intrin.h>

namespace {
// Original names unknown. Layouts follow the field accesses in the assigned routines.
struct Steam_Context_TG { std::uint8_t Padding[0x20]; void* Strings; };
static_assert(offsetof(Steam_Context_TG, Strings)==0x20);
struct Zero_State_TG { std::uint8_t Padding[0x48]; std::int32_t State; };
static_assert(offsetof(Zero_State_TG, State)==0x48);
// GUIGadgetIMELocaleIndicatorClass, RTTI at vtable 0x140850cc8.
struct IME_Indicator_TG {
    void* VTable;
    std::uint32_t Id;
    std::uint8_t Padding0c[4];
    game_stl::String Name;
    std::uint32_t Kind;
    std::uint32_t Rectangle[4];
    std::uint32_t Flags44, Flags48, Flags4c, Flags50;
    std::uint8_t Padding54[4];
    game_stl::WString Text;
};
static_assert(offsetof(IME_Indicator_TG,Id)==8);
static_assert(offsetof(IME_Indicator_TG,Name)==0x10);
static_assert(offsetof(IME_Indicator_TG,Kind)==0x30);
static_assert(offsetof(IME_Indicator_TG,Rectangle)==0x34);
static_assert(offsetof(IME_Indicator_TG,Flags44)==0x44);
static_assert(offsetof(IME_Indicator_TG,Flags48)==0x48);
static_assert(offsetof(IME_Indicator_TG,Flags4c)==0x4c);
static_assert(offsetof(IME_Indicator_TG,Flags50)==0x50);
static_assert(offsetof(IME_Indicator_TG,Text)==0x58);
struct Identity_Record_TG { void* Object; std::uint64_t Value; };
static_assert(sizeof(Identity_Record_TG)==0x10);
struct Identity_Owner_TG {
    void* VTable;
    game_stl::Vector<Identity_Record_TG> Records;
    void* Context;
    void* Matrix28;
    void* Matrix30;
    std::uint8_t Padding38[0x30];
    std::uint8_t Index[0x10];
};
static_assert(offsetof(Identity_Owner_TG,Records)==8);
static_assert(offsetof(Identity_Owner_TG,Context)==0x20);
static_assert(offsetof(Identity_Owner_TG,Matrix28)==0x28);
static_assert(offsetof(Identity_Owner_TG,Matrix30)==0x30);
static_assert(offsetof(Identity_Owner_TG,Index)==0x68);
struct Identity_Key_TG { void* Object; std::int32_t Index; std::uint32_t Padding; };
static_assert(offsetof(Identity_Key_TG,Object)==0);
static_assert(offsetof(Identity_Key_TG,Index)==8);
struct Window_Chain_TG { void* Window; void* Device_Window; RECT Window_Rect; RECT Client_Rect; IDirect3DSwapChain9* Chain; };
static_assert(offsetof(Window_Chain_TG,Window)==0);
static_assert(offsetof(Window_Chain_TG,Device_Window)==8);
static_assert(offsetof(Window_Chain_TG,Window_Rect)==0x10);
static_assert(offsetof(Window_Chain_TG,Client_Rect)==0x20);
static_assert(offsetof(Window_Chain_TG,Chain)==0x30);
}
namespace leaf {
bool Read_Steam_String_TG(void*, std::uintptr_t key, const void* name, void* output) {
    using Init = Steam_Context_TG* (*)(void*);
    auto* context=engine::steam::Context_Call<Init>();
    auto* text=static_cast<const game_stl::String*>(name);
    void* receiver=context->Strings;
    // Signature from call site 0x14006daac: rcx receiver, rdx saved key, r8 string data; full rax read.
    using Get = const char* (*)(void*, std::uintptr_t, const char*);
    const char* value=(*reinterpret_cast<Get* const*>(receiver))[19](receiver,key,text->c_str());
    if (!value) return false;
    Assign_String_TA(output,value,std::strlen(value));
    return static_cast<game_stl::String*>(output)->Size!=0;
}
REIMPL_REPLACE(0x14006da70,leaf::Read_Steam_String_TG);

void* Return_Zero_State_TG(void* self) {
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(sizeof(luascript::LuaBool)));
    if (!value) return nullptr;
    const bool zero=static_cast<Zero_State_TG*>(self)->State==0;
    value->RefCount=0; value->Value=zero; engine::lua::Initialize_Bool_Header(value);
    auto* result=luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1: AddRef/Release (0x1401f92b0/0x1401f92c0).
    luascript::Push(result,value);
    return result;
}
REIMPL_REPLACE(0x14073d6b0,leaf::Return_Zero_State_TG);

void* Clone_IME_Locale_Indicator_TG(void* self) {return engine::ui::Clone_IME_Locale_Indicator(self);}

REIMPL_REPLACE(0x1401f8360,leaf::Clone_IME_Locale_Indicator_TG);



void Initialize_Identity_Matrices_TG(void* self,void* context) {
    auto* owner=static_cast<Identity_Owner_TG*>(self);
    owner->Context=context;
    void* receiver=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
    Resize_RefValue_SY(&owner->Records,0);
    // Signature from call sites 0x140694181/19b/1f3: only rcx; signed eax count.
    using Count=std::int32_t (*)(void*);
    auto count=[receiver] { return (*reinterpret_cast<Count* const*>(receiver))[49](receiver); };
    Resize_RefValue_SY(&owner->Records,static_cast<std::uint64_t>(static_cast<std::int64_t>(count())));
    for(std::int32_t i=0;i<count();++i) {
        // Signature from call site 0x1406941b8: rcx receiver, edx index; pointer rax.
        using Get=void* (*)(void*,std::int32_t);
        void* object=(*reinterpret_cast<Get* const*>(receiver))[50](receiver,i);
        if(object) {
            owner->Records.First[i].Object=object;
            Identity_Key_TG key{object,i,0};
            std::uint8_t output[0x10];
            Insert_Identity_Dword_NN(owner->Index,output,&key);
        }
    }
    const auto n=static_cast<std::uint32_t>(owner->Records.Last-owner->Records.First);
    const auto square=static_cast<std::int32_t>(n*n);
    const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(square));
    const auto bytes=elements>std::numeric_limits<std::uint64_t>::max()/4?std::numeric_limits<std::uint64_t>::max():elements*4;
    owner->Matrix30=reimpl::call<void*>(0x140769c9c,bytes);
    owner->Matrix28=reimpl::call<void*>(0x140769c9c,bytes);
}
REIMPL_REPLACE(0x140694140,leaf::Initialize_Identity_Matrices_TG);


}

#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/statics/singletons.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_reader.hpp"

namespace {
struct Owned40_TG { std::uint32_t Tag; std::uint32_t Padding; std::uint8_t Name_Reference[0x20]; };
static_assert(sizeof(Owned40_TG)==0x28);
static_assert(offsetof(Owned40_TG,Tag)==0);
static_assert(offsetof(Owned40_TG,Name_Reference)==8);
struct Signal_Listener_TG { std::uint8_t Padding[0x28]; std::uint8_t Signals[8]; };
static_assert(offsetof(Signal_Listener_TG,Signals)==0x28);
struct Signal_Object_TG { void* VTable; std::uint8_t Padding08[0x30]; std::uint8_t Signals[8]; std::uint8_t Padding40[0x308]; std::uint8_t Formation; };
static_assert(offsetof(Signal_Object_TG,Signals)==0x38);
static_assert(offsetof(Signal_Object_TG,Formation)==0x348);
struct Goal_Type_TG {
    game_stl::String Name;
    std::uint32_t Kind;
    std::int32_t Limits[3];
    float Weight, Scale;
    game_stl::Vector<game_stl::String> Requirements;
    foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;
    game_stl::Vector<game_stl::String> Effects;
    std::uint64_t ValueA8,ValueB0;
};
static_assert(sizeof(Goal_Type_TG)==0xb8);
static_assert(offsetof(Goal_Type_TG,Name)==0);
static_assert(offsetof(Goal_Type_TG,Kind)==0x20);
static_assert(offsetof(Goal_Type_TG,Limits)==0x24);
static_assert(offsetof(Goal_Type_TG,Weight)==0x30);
static_assert(offsetof(Goal_Type_TG,Scale)==0x34);
static_assert(offsetof(Goal_Type_TG,Requirements)==0x38);
static_assert(offsetof(Goal_Type_TG,Map)==0x50);
static_assert(offsetof(Goal_Type_TG,Effects)==0x90);
static_assert(offsetof(Goal_Type_TG,ValueA8)==0xa8);
static_assert(offsetof(Goal_Type_TG,ValueB0)==0xb0);
void Tidy_Strings_TG(game_stl::Vector<game_stl::String>* vector) {
    if (!vector->First) return;
    for(auto* p=vector->First;p!=vector->Last;++p) game_stl::Tidy(p);
    game_stl::Free_Storage(vector);
}
struct Target_Owner_TG {
    std::uint8_t Padding[0xd0]; std::uint8_t Identity[0x10];
    game_stl::Vector<void*> Targets;
    foundation::IdentityMap Map;
};
static_assert(offsetof(Target_Owner_TG,Identity)==0xd0);
static_assert(offsetof(Target_Owner_TG,Targets)==0xe0);
static_assert(offsetof(Target_Owner_TG,Map)==0xf8);
struct Key_Owner_TG { void* VTable; std::uint8_t Padding08[0x174]; std::int32_t Key; };
static_assert(offsetof(Key_Owner_TG,Key)==0x17c);
struct Player_Id_TG { std::uint8_t Padding[0x58]; std::int32_t Id; };
static_assert(offsetof(Player_Id_TG,Id)==0x58);
struct Record48_TG { std::uint8_t Header[0x10]; leaf_h::RecordKey Key; };
static_assert(sizeof(Record48_TG)==0x30);
static_assert(offsetof(Record48_TG,Key)==0x10);
struct Record_Manager_TG { std::uint8_t Padding[0x160]; std::uint8_t Tree[0x10]; };
static_assert(offsetof(Record_Manager_TG,Tree)==0x160);
}
namespace leaf {
void Assign_Owned40_Range_TG(void* self,void* first,void* last) {
    auto* vector=static_cast<game_stl::Vector<Owned40_TG>*>(self);
    auto* source=static_cast<Owned40_TG*>(first); auto* end=static_cast<Owned40_TG*>(last);
    const auto count=static_cast<std::uint64_t>(end-source);
    auto existing=vector->size(); auto* destination=vector->First;
    if(existing<count) {
        if(vector->capacity()<count) { Discard_And_Grow_Owned40_ST(vector,count); destination=vector->First; existing=0; }
        auto* split=source+existing;
        for(;source!=split;++source,++destination) {
            destination->Tag=source->Tag; Assign_And_Set_Flag_LS_Entry(destination->Name_Reference,source->Name_Reference);
        }
        destination=vector->Last;
        for(;source!=end;++source,++destination) {
            destination->Tag=source->Tag; Construct_NameRef_Vector_Compare_Then_Register(destination->Name_Reference,source->Name_Reference);
            vector->Last=destination+1; // Publish each successfully registered suffix.
        }
        vector->Last=destination;
    } else {
        auto* new_end=destination+count;
        auto* old_end=vector->Last;
        if(source!=end) {
            for(;source!=end;++source,++destination) { destination->Tag=source->Tag; Assign_And_Set_Flag_LS_Entry(destination->Name_Reference,source->Name_Reference); }
            old_end=vector->Last;
        }
        for(auto* p=new_end;p!=old_end;++p) Remove_From_Global_Vector_Then_Destroy(p->Name_Reference);
        vector->Last=new_end;
    }
}
REIMPL_REPLACE(0x140366530,leaf::Assign_Owned40_Range_TG);

bool Disconnect_Group_Signals_TG(void* self,void* object) {
    auto* listener=static_cast<Signal_Listener_TG*>(self); auto* source=static_cast<Signal_Object_TG*>(object);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source?source->Signals:nullptr,listener?listener->Signals:nullptr,0x18);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source?source->Signals:nullptr,listener?listener->Signals:nullptr,0x2a);
    if(source->Formation!=0xff) {
        // Signature from call site 0x1406ee673: rcx source, edx interface id, pointer rax.
        using Get=void* (*)(void*,std::uint32_t);
        void* formation=(*reinterpret_cast<Get* const*>(source))[2](source,0x16);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(formation);++i) {
            auto* member=static_cast<Signal_Object_TG*>(collision::Interface_Member_At(formation,i));
            void* manager=engine::signals::Get_Dispatcher();
            Find_Dword_Key_Or_Return_Self_JZ(manager,member?member->Signals:nullptr,listener?listener->Signals:nullptr,0x2a);
        }
    }
    return Remove_Group_Object_TA(self,object);
}
REIMPL_REPLACE(0x1406ee5e0,leaf::Disconnect_Group_Signals_TG);

void* Parse_New_Goal_Type_TG(void* name,void* cursor) {
 return engine::ai::Create_Goal_Record(static_cast<const game_stl::String*>(name),cursor);
}
REIMPL_REPLACE(0x1406b7c70,leaf::Parse_New_Goal_Type_TG);

std::uint32_t Load_Target_Locations_TG(void* self,void* input) {
    auto* owner=static_cast<Target_Owner_TG*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1; foundation::clear_identity_map(&owner->Map);
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==1) {
                    std::uint64_t identity=0;
                    success &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr));
                    foundation::register_saved_identity(identity,reinterpret_cast<std::uint64_t>(owner?owner->Identity:nullptr));
                } else success=0;
                reader->Close_Micro_Chunk();
            }
        } else if(id==3) {
            while(reader->Open_Chunk()) {
                const auto type=reader->Cur_Chunk_Id(); void* target=nullptr;
                if(type==4||type==5) {
                    void* storage=game_stl::Game_New(0x38);
                    if(storage) target=type==4?Construct_TacticalUnitAITargetLocation(storage,reinterpret_cast<std::uintptr_t>(owner)):Construct_TacticalRegionAITargetLocation(storage,reinterpret_cast<std::uintptr_t>(owner));
                    if(target) {
                        // Signature from call site 0x1406b9477: rcx target, rdx reader, al status (slot 12).
                        using Load=std::uint8_t (*)(void*,void*);
                        success &= (*reinterpret_cast<Load* const*>(target))[12](target,reader);
                        // Signature from call sites 0x1406b9488/94a3/94c6: only rcx, RefCount slots 0/1.
                        using Ref=void (*)(void*);
                        (*reinterpret_cast<Ref* const*>(target))[0](target);
                        if(owner->Targets.Last==owner->Targets.End) Insert_Reference_SV(&owner->Targets,owner->Targets.Last,&target);
                        else { *owner->Targets.Last=target; (*reinterpret_cast<Ref* const*>(target))[0](target); ++owner->Targets.Last; }
                        (*reinterpret_cast<Ref* const*>(target))[1](target);
                    }
                } else success=0;
                reader->Close_Chunk();
            }
        } else success=0;
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1406b93a0,leaf::Load_Target_Locations_TG);

bool Remove_Player_Key_Records_TG(void* self,void* player) {
    // Signature from call site 0x14070d9c1: rcx self and entry rdx player are defined; al tested.
    using Enabled=bool (*)(void*,void*);
    if(!(*reinterpret_cast<Enabled* const*>(self))[5](self,player)) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return false;
    // Signature from call site 0x14070d9e2: rcx only, al tested, slot 30.
    using Active=bool (*)(void*);
    if(!(*reinterpret_cast<Active* const*>(mode))[30](mode)) return false;
    // Signature from call site 0x14070d9f9: rcx mode, edx player id, pointer rax, slot 68.
    using Get=Record_Manager_TG* (*)(void*,std::int32_t);
    auto* manager=(*reinterpret_cast<Get* const*>(mode))[68](mode,static_cast<Player_Id_TG*>(player)->Id);
    if(!manager) return false;
    leaf_h::RecordKey key;
    void* match=Init_Object_Key_From_Name(self,&key,player,0);
    auto* records=static_cast<game_stl::Vector<Record48_TG>*>(Tree_Vector_Value_TA(manager->Tree,&static_cast<Key_Owner_TG*>(self)->Key));
    std::int32_t removed=0;
    for(auto* p=records->First;p!=records->Last;) {
        if(leaf_h::Record_Key_Equal(&p->Key,static_cast<leaf_h::RecordKey*>(match))) {
            for(auto* next=p+1;next!=records->Last;++next) std::memcpy(next-1,next,sizeof(Record48_TG));
            Clear_Object_Key_Record(&(records->Last-1)->Key); --records->Last; ++removed;
        } else ++p;
    }
    Clear_Object_Key_Record(&key); return removed>0;
}
REIMPL_REPLACE(0x14070d9b0,leaf::Remove_Player_Key_Records_TG);
}

#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <cmath>
namespace {
struct Wide_Entry_TG {
    game_stl::WString Text0,Text20,Text40;
    std::uint64_t Value60,Value68; std::uint32_t Value70; std::uint8_t Padding74[4];
    game_stl::WString Text78,Text98;
    std::uint32_t ValuesB8[7]; std::uint8_t PaddingD4[4];
    game_stl::WString TextD8;
    std::uint32_t ValueF8,ValueFC; std::uint8_t Flag100,Flag101; std::uint8_t Padding102[6];
};
static_assert(sizeof(Wide_Entry_TG)==0x108);
static_assert(offsetof(Wide_Entry_TG,Text0)==0);
static_assert(offsetof(Wide_Entry_TG,Text20)==0x20);
static_assert(offsetof(Wide_Entry_TG,Text40)==0x40);
static_assert(offsetof(Wide_Entry_TG,Value60)==0x60);
static_assert(offsetof(Wide_Entry_TG,Value68)==0x68);
static_assert(offsetof(Wide_Entry_TG,Value70)==0x70);
static_assert(offsetof(Wide_Entry_TG,Text78)==0x78);
static_assert(offsetof(Wide_Entry_TG,Text98)==0x98);
static_assert(offsetof(Wide_Entry_TG,ValuesB8)==0xb8);
static_assert(offsetof(Wide_Entry_TG,TextD8)==0xd8);
static_assert(offsetof(Wide_Entry_TG,ValueF8)==0xf8);
static_assert(offsetof(Wide_Entry_TG,ValueFC)==0xfc);
static_assert(offsetof(Wide_Entry_TG,Flag100)==0x100);
static_assert(offsetof(Wide_Entry_TG,Flag101)==0x101);
struct Triple_TG { float X,Y,Z; };
static_assert(sizeof(Triple_TG)==12);
struct Bounds_TG { Triple_TG Minimum,Extent; };
static_assert(offsetof(Bounds_TG,Minimum)==0);
static_assert(offsetof(Bounds_TG,Extent)==0xc);
struct Spacing_TG { float Row,Column; };
static_assert(offsetof(Spacing_TG,Row)==0);
static_assert(offsetof(Spacing_TG,Column)==4);
struct Texture_Record_TG { game_stl::String Name,Filename; std::uint32_t Width,Height; std::uint8_t Flag; std::uint8_t Padding49[7]; std::uint32_t X,Y; };
static_assert(sizeof(Texture_Record_TG)==0x58);
static_assert(offsetof(Texture_Record_TG,Name)==0);
static_assert(offsetof(Texture_Record_TG,Filename)==0x20);
static_assert(offsetof(Texture_Record_TG,Width)==0x40);
static_assert(offsetof(Texture_Record_TG,Height)==0x44);
static_assert(offsetof(Texture_Record_TG,Flag)==0x48);
static_assert(offsetof(Texture_Record_TG,X)==0x50);
static_assert(offsetof(Texture_Record_TG,Y)==0x54);
struct Texture_Node_TG { Texture_Node_TG* Left; Texture_Node_TG* Parent; Texture_Node_TG* Right; std::uint8_t Color,Nil; std::uint8_t Padding1a[0xe]; Texture_Record_TG Value; };
static_assert(offsetof(Texture_Node_TG,Left)==0);
static_assert(offsetof(Texture_Node_TG,Parent)==8);
static_assert(offsetof(Texture_Node_TG,Right)==0x10);
static_assert(offsetof(Texture_Node_TG,Nil)==0x19);
static_assert(offsetof(Texture_Node_TG,Value)==0x28);
struct Texture_Map_TG { Texture_Node_TG* Head; std::uint32_t Count; };
static_assert(offsetof(Texture_Map_TG,Head)==0);
static_assert(offsetof(Texture_Map_TG,Count)==8);
struct String_Scope_TG { std::uint8_t Padding00[0x48]; game_stl::String** Name; std::uint8_t Padding50[8]; void* Scope; };
static_assert(offsetof(String_Scope_TG,Name)==0x48);
static_assert(offsetof(String_Scope_TG,Scope)==0x58);
struct String_Scope_Holder_TG { std::uint8_t Padding00[0x48]; String_Scope_TG* Scope; };
static_assert(offsetof(String_Scope_Holder_TG,Scope)==0x48);
struct String_Scope_Owner_TG { void* VTable; String_Scope_Holder_TG* Holder; };
static_assert(offsetof(String_Scope_Owner_TG,Holder)==8);
void Move_String_TG(game_stl::String* destination,game_stl::String* source) {
    std::memcpy(destination,source,sizeof *source); game_stl::Construct_Empty(source);
}
}
namespace leaf {
void* Assign_Wide_Entries_TG(void* self,void* other) {
    auto* destination=static_cast<DynamicVectorClass<Wide_Entry_TG>*>(self); auto* source=static_cast<DynamicVectorClass<Wide_Entry_TG>*>(other);
    if(destination==source) return self;
    statics::Clear_Vector_Class<0x14007bdf0>(reinterpret_cast<statics::VectorClassLayout*>(destination));
    destination->VectorMax=source->VectorMax;
    destination->IsAllocated=source->IsAllocated;
    const auto capacity=destination->VectorMax;
    if(capacity) {
        Resize_Game_Entries_NO(destination,static_cast<std::uint32_t>(capacity),0,1);
        auto copy=[](game_stl::WString& out,const game_stl::WString& in) { if(&out!=&in) Assign_Wide_Text_TC(&out,in.c_str(),in.Size); };
        for(std::int32_t i=0;i<source->ActiveCount;++i) {
            auto& out=destination->Vector[i]; const auto& in=source->Vector[i];
            copy(out.Text0,in.Text0); copy(out.Text20,in.Text20); copy(out.Text40,in.Text40);
            out.Value60=in.Value60; out.Value68=in.Value68; out.Value70=in.Value70;
            copy(out.Text78,in.Text78); copy(out.Text98,in.Text98);
            for(std::size_t j=0;j<7;++j) out.ValuesB8[j]=in.ValuesB8[j];
            copy(out.TextD8,in.TextD8);
            out.ValueF8=in.ValueF8; out.ValueFC=in.ValueFC; out.Flag100=in.Flag100; out.Flag101=in.Flag101;
        }
        destination->ActiveCount=source->ActiveCount;
    }
    return self;
}
REIMPL_REPLACE(0x1400c38d0,leaf::Assign_Wide_Entries_TG);

bool Format_Localized_Integer_TG(std::int32_t number,void* output) {
    char raw[64]{},formatted[64]{};
    (void)_itoa_s(number,raw,sizeof raw,10);
    using Format=int (WINAPI*)(LCID,DWORD,LPCSTR,const NUMBERFMTA*,LPSTR,int);
    auto* result=static_cast<game_stl::WString*>(output);
    if(!(*reimpl::at<Format>(reimpl::Import::KERNEL32_GetNumberFormatA))(0x400,0x80000000,raw,nullptr,formatted,64)) {
        result->Size=0;
        if(result->Capacity>=8) result->Pointer[0]=0; else result->Buffer[0]=0;
        return false;
    }
    auto length=static_cast<std::int32_t>(std::strlen(formatted));
    if(length>3 && (std::memcmp(formatted+length-3,".00",4)==0 || std::memcmp(formatted+length-3,",00",4)==0)) formatted[length-3]=0;
    length=static_cast<std::int32_t>(std::strlen(formatted));
    const auto locale=localization::Current_As<std::int32_t>();
    if(locale==2||locale==3||locale==4) for(std::int32_t i=length-4;i>0;i-=3) if(formatted[i]==',') formatted[i]='.';
    game_stl::String text{}; game_stl::Construct_Empty(&text); Assign_String_TA(&text,formatted,std::strlen(formatted));
    game_stl::WString wide;
    auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&text)));
    if(result!=converted) { Tidy_WString_Member_Entry(result); std::memcpy(result,converted,sizeof *result); converted->Size=0; converted->Capacity=7; converted->Buffer[0]=0; }
    game_stl::Tidy(&wide); game_stl::Tidy(&text); return true;
}
REIMPL_REPLACE(0x14022f780,leaf::Format_Localized_Integer_TG);

bool Generate_Spaced_Rows_TG(const void* input,std::uint32_t count,void* output,void* bounds) {
    const auto* spacing=static_cast<const Spacing_TG*>(input);
    const float height=spacing->Column; const float width=spacing->Row;
    const float product=((static_cast<float>(static_cast<std::int32_t>(count))*height)*width)*1.8f; // 0x140869960
    const float extent=foundation::Square_Root(1.0f>product?1.0f:product);
    if(height==0.0f) return false;
    auto columns=_mm_cvttss_si32(_mm_set_ss(extent/height)); if(columns<1) columns=1;
    const auto rows=static_cast<std::int32_t>(count-1+static_cast<std::uint32_t>(columns))/columns;
    const float total=static_cast<float>(rows)*width;
    float row=(total-width)/2.0f;
    auto* vector=static_cast<game_stl::Vector<Triple_TG>*>(output);
    Resize_Uninitialized_Triples_SV(vector,0);
    for(std::int32_t r=0;r<rows;++r) {
        const auto n=static_cast<std::int32_t>(count)<columns?static_cast<std::int32_t>(count):columns;
        const float gap=(extent-static_cast<float>(n)*height)/static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(n)+1));
        float column=gap-extent/2.0f;
        for(std::int32_t i=0;i<n;++i) {
            column+=height/2.0f;
            Triple_TG value{row*20.0f,column*20.0f,0.0f};
            if(vector->Last==vector->End) Insert_Triple_Vector_TB(vector,vector->Last,&value);
            else *vector->Last++=value;
            column+=height/2.0f+gap;
        }
        count-=static_cast<std::uint32_t>(n); row-=width;
    }
    auto* box=static_cast<Bounds_TG*>(bounds); box->Minimum={0,0,0}; box->Extent={total/2.0f,extent/2.0f,0}; return true;
}
REIMPL_REPLACE(0x14040f970,leaf::Generate_Spaced_Rows_TG);



void* Describe_Name_And_Scope_TG(void* self,void* output) {
    auto* owner=static_cast<String_Scope_Owner_TG*>(self);
    game_stl::String name; Copy_String_Construct(&name,*owner->Holder->Scope->Name);
    game_stl::String scope{}; game_stl::Construct_Empty(&scope);
    void* receiver=owner->Holder->Scope->Scope;
    if(receiver) {
        game_stl::String temporary;
        // Signature from call site 0x140613180: rcx receiver, rdx 0x20-byte result, pointer rax; slot 10.
        using Get=game_stl::String* (*)(void*,game_stl::String*);
        auto* result=(*reinterpret_cast<Get* const*>(receiver))[10](receiver,&temporary);
        if(&scope!=result) Move_String_TG(&scope,result);
        game_stl::Tidy(&temporary);
    } else { std::memcpy(scope.Buffer,"(GLOBAL)",9); scope.Size=8; }
    game_stl::String prefix{}; game_stl::Construct_Empty(&prefix); prefix.Size=1; prefix.Buffer[0]=' '; prefix.Buffer[1]=0;
    game_stl::String* inserted=&prefix;
    if(name.Size>14) inserted=static_cast<game_stl::String*>(Grow_Insert_String_ST(&prefix,name.Size,0,0,name.c_str(),name.Size));
    else { prefix.Size=name.Size+1; prefix.Buffer[name.Size]=' '; prefix.Buffer[name.Size+1]=0; std::memmove(prefix.Buffer,name.c_str(),name.Size); }
    game_stl::String combined; Move_String_TG(&combined,inserted);
    game_stl::String* appended=&combined;
    if(scope.Size>combined.Capacity-combined.Size) appended=static_cast<game_stl::String*>(Grow_String_Append_SW(&combined,scope.Size,0,scope.c_str(),scope.Size));
    else {
        char* data=combined.Capacity>=16?combined.Pointer:combined.Buffer;
        const auto old=combined.Size; combined.Size+=scope.Size; std::memmove(data+old,scope.c_str(),scope.Size); data[combined.Size]=0;
    }
    auto* destination=static_cast<game_stl::String*>(output);
    destination->Pointer=nullptr; destination->Size=0; destination->Capacity=0; Move_String_TG(destination,appended);
    game_stl::Tidy(&combined); game_stl::Tidy(&prefix); game_stl::Tidy(&scope); game_stl::Tidy(&name); return output;
}
REIMPL_REPLACE(0x140613110,leaf::Describe_Name_And_Scope_TG);
}

#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
namespace {
struct Id50_TG { std::uint8_t Padding[0x50]; std::uint32_t Id; };
static_assert(offsetof(Id50_TG,Id)==0x50);
struct Id4c_TG { std::uint8_t Padding[0x4c]; std::int32_t Id; };
static_assert(offsetof(Id4c_TG,Id)==0x4c);
struct Int_Vector_Node_TG { Int_Vector_Node_TG* Next; Int_Vector_Node_TG* Prev; std::int32_t Key; std::uint8_t Padding14[4]; game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(Int_Vector_Node_TG,Prev)==8);
static_assert(offsetof(Int_Vector_Node_TG,Key)==0x10);
static_assert(offsetof(Int_Vector_Node_TG,Ids)==0x18);
struct Int_Vector_Bucket_TG { Int_Vector_Node_TG* First; Int_Vector_Node_TG* Last; };
struct Int_Vector_Map_Owner_TG { std::uint8_t Padding[0x80]; Int_Vector_Node_TG* Head; std::uint64_t Size; Int_Vector_Bucket_TG* Buckets; std::uint8_t Padding98[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Int_Vector_Map_Owner_TG,Head)==0x80);
static_assert(offsetof(Int_Vector_Map_Owner_TG,Buckets)==0x90);
static_assert(offsetof(Int_Vector_Map_Owner_TG,Mask)==0xa8);
struct Action_Owner_TG { void* VTable; std::uint8_t Padding08[0x170]; std::uint8_t All_Players; };
static_assert(offsetof(Action_Owner_TG,All_Players)==0x178);
struct Action_Object_TG { std::uint8_t Padding00[0x58]; std::int32_t Player; std::uint8_t Padding5c[0x23c]; void* Type; };
static_assert(offsetof(Action_Object_TG,Player)==0x58);
static_assert(offsetof(Action_Object_TG,Type)==0x298);
struct Timed_Actions_TG { std::uint8_t Padding[0x218]; std::uint8_t Actions[0x18]; };
static_assert(offsetof(Timed_Actions_TG,Actions)==0x218);
struct Linked_Type_TG { std::uint8_t Padding[0x1107]; std::uint8_t Excluded; Linked_Type_TG* First; Linked_Type_TG* Second; };
static_assert(offsetof(Linked_Type_TG,Excluded)==0x1107);
static_assert(offsetof(Linked_Type_TG,First)==0x1108);
static_assert(offsetof(Linked_Type_TG,Second)==0x1110);
struct Linked_Value_TG { void* VTable; std::uint8_t Padding08[0x110]; Linked_Type_TG* Type; };
static_assert(offsetof(Linked_Value_TG,Type)==0x118);
struct Linked_Owner_TG { std::uint8_t Padding[0xd0]; Linked_Value_TG** First; Linked_Value_TG** Last; };
static_assert(offsetof(Linked_Owner_TG,First)==0xd0);
static_assert(offsetof(Linked_Owner_TG,Last)==0xd8);
struct Marked_Object_TG;
struct Marked_Members_TG { void* VTable; DynamicVectorClass<Marked_Object_TG*> Members; };
static_assert(offsetof(Marked_Members_TG,Members)==8);
struct Marked_Object_TG {
    std::uint8_t Padding00[0xc0]; Marked_Members_TG* Land; Marked_Members_TG* Space;
    std::uint8_t PaddingD0[0x1c8]; void* Type;
    std::uint8_t Padding2a0[0x10]; Marked_Object_TG* Child;
    std::uint8_t Padding2b8[0x78]; std::int8_t Owner;
    std::uint8_t Padding331[5]; std::int8_t Land_Interface,Space_Interface;
    std::uint8_t Padding338[0x68]; std::uint8_t Flags;
};
static_assert(offsetof(Marked_Object_TG,Land)==0xc0);
static_assert(offsetof(Marked_Object_TG,Space)==0xc8);
static_assert(offsetof(Marked_Object_TG,Type)==0x298);
static_assert(offsetof(Marked_Object_TG,Child)==0x2b0);
static_assert(offsetof(Marked_Object_TG,Owner)==0x330);
static_assert(offsetof(Marked_Object_TG,Land_Interface)==0x336);
static_assert(offsetof(Marked_Object_TG,Space_Interface)==0x337);
static_assert(offsetof(Marked_Object_TG,Flags)==0x3a0);
struct Successor_Owner_TG { std::uint8_t Padding00[0x20]; void* Key; std::uint8_t Padding28[0x615]; std::uint8_t Disabled; };
static_assert(offsetof(Successor_Owner_TG,Key)==0x20);
static_assert(offsetof(Successor_Owner_TG,Disabled)==0x63d);
struct Owner_Count_TG { std::int32_t Owner,Count; };
static_assert(sizeof(Owner_Count_TG)==8);
struct Replacement_Request_TG { std::uint8_t Padding[0x50]; game_stl::String Relation,Name; };
static_assert(offsetof(Replacement_Request_TG,Relation)==0x50);
static_assert(offsetof(Replacement_Request_TG,Name)==0x70);
struct Relation_Node_TG { Relation_Node_TG* Left; Relation_Node_TG* Parent; Relation_Node_TG* Right; std::uint8_t Color,Nil; std::uint8_t Padding1a[2]; std::uint32_t Key,Value; };
static_assert(offsetof(Relation_Node_TG,Left)==0);
static_assert(offsetof(Relation_Node_TG,Parent)==8);
static_assert(offsetof(Relation_Node_TG,Right)==0x10);
static_assert(offsetof(Relation_Node_TG,Nil)==0x19);
static_assert(offsetof(Relation_Node_TG,Key)==0x1c);
static_assert(offsetof(Relation_Node_TG,Value)==0x20);
struct Story_Mode_TG { std::uint8_t Padding00[0x18]; void* Objects; std::uint8_t Padding20[0x80]; std::uint8_t Story[8]; };
static_assert(offsetof(Story_Mode_TG,Objects)==0x18);
static_assert(offsetof(Story_Mode_TG,Story)==0xa0);
struct Planet_Type_TG { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(Planet_Type_TG,Name)==0xf8);
struct Planet_TG { std::uint8_t Padding[0x298]; Planet_Type_TG* Type; };
static_assert(offsetof(Planet_TG,Type)==0x298);
}
namespace leaf {
void Collect_Collision_Peer_Ids_TG(void* self,void* object,void* output) {
    auto* result=static_cast<game_stl::Vector<std::uint32_t>*>(output);
    if(result->Last-result->First!=0) result->Last=result->First;
    if(!object) return;
    auto* owner=static_cast<Int_Vector_Map_Owner_TG*>(self);
    const auto key=static_cast<Id50_TG*>(object)->Id;
    const auto seed=(key^0xdeadbeefU)&0x7fffffffU;
    const auto hash=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto adjusted=hash<0?static_cast<std::uint32_t>(hash)+0x7fffffffU:static_cast<std::uint32_t>(hash);
    auto& bucket=owner->Buckets[static_cast<std::uint64_t>(adjusted)&owner->Mask];
    auto* node=bucket.Last;
    if(node==owner->Head) return;
    while(static_cast<std::int32_t>(key)<node->Key) { if(node==bucket.First) return; node=node->Prev; }
    if(node->Key<static_cast<std::int32_t>(key)) return;
    if(!node) node=owner->Head;
    if(node==owner->Head) return;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<node->Ids.size();++i) {
        void* collision=Find_Int_Keyed_Value_JM(self,node->Ids.First[i]); if(!collision) continue;
        // Signature from call site 0x140505f49: rcx only (rdx addresses slot 9), eax type id.
        using Type=std::int32_t (*)(void*);
        if((*reinterpret_cast<Type* const*>(collision))[9](collision)!=4) continue;
        auto* peer=static_cast<Id50_TG*>(collision::Collision_Select_Peer(collision,object));
        if(peer && reimpl::original<bool (*)(void*,std::uint32_t,std::uint32_t)>(0x140680ea0)(collision,static_cast<Id50_TG*>(object)->Id,peer->Id)) {
            const auto id=peer->Id;
            if(result->Last==result->End) Insert_Dword_Reallocate_TA(result,result->Last,&id); else *result->Last++=id;
        }
    }
}
REIMPL_REPLACE(0x140505e10,leaf::Collect_Collision_Peer_Ids_TG);

bool Append_Player_Timed_Actions_TG(void* self,void* object,void* second) {
    // Signature from call site 0x1406f9565: rcx, entry rdx and r8 defined; al tested, slot 5.
    using Enabled=bool (*)(void*,void*,void*);
    if(!(*reinterpret_cast<Enabled* const*>(self))[5](self,object,second)) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return false;
    auto* source=static_cast<Action_Object_TG*>(object);
    using Get=Timed_Actions_TG* (*)(void*,std::int32_t);
    // Signature from call sites 0x1406f95fd/9700: rcx mode, edx player; full rax, slot 68.
    auto get=[mode](std::int32_t id) { return (*reinterpret_cast<Get* const*>(mode))[68](mode,id); };
    auto append=[&](Timed_Actions_TG* target) {
        const std::uint8_t kind=1; game_stl::String name;
        auto* text=Copy_Stored_Name_CA(source->Type,reinterpret_cast<std::string*>(&name));
        const char* data=reinterpret_cast<game_stl::String*>(text)->c_str();
        leaf_h::RecordKey key;
        void* identity=Init_Object_Key_From_Name(self,&key,object,0);
        const bool result=Append_Timed_Action_SY(target->Actions,&kind,identity,data,-1.0f);
        Clear_Object_Key_Record(&key); game_stl::Tidy(&name); return result;
    };
    bool success=true;
    if(!static_cast<Action_Owner_TG*>(self)->All_Players) {
        auto* target=get(source->Player); if(!target) return false; success=append(target);
    } else {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),source->Player); if(!player) return false;
        auto count=[] { return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
        for(std::int32_t i=0;i<count();++i) {
            void* other=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
            if(Flag_Table_Is_Clear_For_Entry(player,other)) if(auto* target=get(static_cast<Id4c_TG*>(other)->Id)) success=static_cast<bool>(success & append(target));
        }
    }
    if(success) Apply_Effect_To_Two_Objects_CG(self,object,second);
    return true;
}
REIMPL_REPLACE(0x1406f9540,leaf::Append_Player_Timed_Actions_TG);

std::uint32_t Release_Linked_Values_TG(void* self) {
    auto* owner=static_cast<Linked_Owner_TG*>(self);
    const auto count=static_cast<std::uint64_t>(owner->Last-owner->First);
    if(static_cast<std::uint32_t>(count)==0) return 1;
    if(count>0x1fffffffffffffffULL) Throw_Bad_Array_New_Length_Entry();
    auto** values=static_cast<Linked_Value_TG**>(game_stl::Allocate_Bytes(count*8));
    // Signature from call sites 0x1401740ef/214/14e: rcx only, RefCount AddRef/Release slots 0/1.
    using Ref=void (*)(void*);
    auto ref=[](Linked_Value_TG* value,std::size_t slot) { (*reinterpret_cast<Ref* const*>(value))[slot](value); };
    auto** constructed=values;
    for(auto** p=owner->First;p!=owner->Last;++p) { *constructed=*p; if(*p) ref(*p,0); ++constructed; }
    bool success=false;
    for(;;) {
        std::uint32_t start=0;
        while(start<static_cast<std::uint32_t>(count) && (!values[start] || values[start]->Type->Excluded)) ++start;
        if(start==static_cast<std::uint32_t>(count)||start==0xffffffffU) break;
        game_stl::Vector<std::uint32_t> stack{}; Insert_Dword_Reallocate_TA(&stack,nullptr,&start);
        bool failed=false;
        while(stack.Last!=stack.First) {
            const auto index=static_cast<std::int32_t>(*--stack.Last);
            auto* value=values[index]; if(!value) { failed=true; break; }
            auto* type=value->Type; ref(value,1); values[index]=nullptr;
            auto push=[&](Linked_Type_TG* target) {
                if(!target) return true;
                std::uint32_t i=0;
                for(;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(constructed-values);++i) if(values[i] && values[i]->Type==target) break;
                if(static_cast<std::uint64_t>(i)==static_cast<std::uint64_t>(constructed-values)) return false;
                if(stack.Last==stack.End) Insert_Dword_Reallocate_TA(&stack,stack.Last,&i); else *stack.Last++=i;
                return true;
            };
            if(!push(type->First)||!push(type->Second)) { failed=true; break; }
        }
        if(stack.First) game_stl::Free_Storage(&stack);
        if(failed) break;
        std::uint32_t remaining=0;
        for(std::uint32_t i=0;i<static_cast<std::uint32_t>(count);++i) if(values[i]) ++remaining;
        if(!remaining) { success=true; break; }
    }
    if(values) { for(auto** p=values;p!=constructed;++p) if(*p) ref(*p,1); game_stl::Deallocate_Bytes(values,count*8); }
    return success?1U:0U;
}
REIMPL_REPLACE(0x140174010,leaf::Release_Linked_Values_TG);

void Mark_Successor_Owner_TG(void* self,std::uint32_t index,void* type,void* source_object) {
    auto* source=static_cast<Marked_Object_TG*>(source_object); auto* request=static_cast<Successor_Owner_TG*>(self);
    if(request->Disabled) return;
    auto* object=reimpl::original<Marked_Object_TG* (*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),request->Key,index);
    if(!object) return;
    if(object->Type==type) { object->Flags|=4; if(object->Owner==-1) object->Owner=source->Owner; return; }
    DynamicVectorClass<Marked_Object_TG*>* members=nullptr;
    if(object->Land_Interface!=-1) { if(object->Land) members=&object->Land->Members; }
    else if(object->Space_Interface!=-1 && object->Space) members=&object->Space->Members;
    game_stl::Vector<Owner_Count_TG> counts{}; std::int32_t best=-1,maximum=0;
    if(source->Owner!=-1) { Owner_Count_TG initial{source->Owner,1}; Insert_Qword_SU(&counts,nullptr,&initial); best=0; maximum=1; }
    bool marked=false;
    for(std::int32_t i=0;i<members->ActiveCount;++i) {
        auto* member=members->Vector[i];
        if(!(member->Flags&4)) {
            if(!marked && member->Type==type) { member->Flags|=4; member->Owner=source->Owner; marked=true; }
        } else if(member->Owner!=-1) {
            bool found=false;
            for(std::int32_t j=0;j<static_cast<std::int32_t>(counts.size());++j) {
                auto& entry=counts.First[j]; if(entry.Owner==member->Owner) { ++entry.Count; found=true; }
                if(entry.Count>maximum) { maximum=entry.Count; best=j; }
            }
            if(!found) { Owner_Count_TG entry{member->Owner,1}; if(counts.Last==counts.End) Insert_Qword_SU(&counts,counts.Last,&entry); else *counts.Last++=entry; }
        }
    }
    if(best!=-1) { object->Owner=static_cast<std::int8_t>(counts.First[best].Owner); if(source->Child) source->Child->Owner=static_cast<std::int8_t>(counts.First[best].Owner); }
    if(counts.First) game_stl::Free_Storage(&counts);
}
REIMPL_REPLACE(0x1402b2cc0,leaf::Mark_Successor_Owner_TG);

void Replace_Story_Planet_Instances_TG(void* self) {
    auto* request=static_cast<Replacement_Request_TG*>(self); if(!request->Relation.Size||!request->Name.Size) return;
    std::uint32_t relation=0;
    if(const char* name=request->Relation.c_str()) {
        const auto crc=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);
        auto* head=*engine::story::Name_Registry_As<Relation_Node_TG*>(); auto* candidate=head; auto* node=head->Parent;
        while(!node->Nil) { if(node->Key<crc) node=node->Right; else { candidate=node; node=node->Left; } }
        if(!candidate->Nil && candidate->Key<=crc && candidate!=head) relation=candidate->Value;
    }
    Triple_TG point{};
    auto* mode=*engine::modes::Manager_Field<Story_Mode_TG*,0x38>();
    auto* objects=static_cast<DynamicVectorClass<Planet_TG*>*>(Filter_Objects_KX(mode->Objects,3,-1,-1,&point.X,0.0f,0x7fffffff,-1));
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    for(std::int32_t i=0;i<objects->ActiveCount;++i) {
        auto* object=objects->Vector[i];
        const bool allied=Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)!=0;
        const bool related=Relate_Related_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)!=0;
        bool match=false;
        // Image-relative switch table 0x140460e54: 0=ce2,1=cc2,2=cc7,3=cde,4=ccc,5=cd2,6=cd9.
        switch(relation) {
            case 0: match=true; break; case 1: match=allied; break;
            case 2: match=!allied&&!related; break; case 3: match=related; break;
            case 4: match=!related; break; case 5: match=!allied; break;
            case 6: match=allied||related; break; default: break;
        }
        if(!match) continue;
        game_stl::String replacement{};
        game_stl::Construct_Empty(&replacement);
        Assign_String_TA(&replacement,request->Name.c_str(),request->Name.Size);
        foundation::Uppercase(const_cast<char*>(replacement.c_str()));
        Story_Log_Printf_NL("STORY REWARD - PICK_PLANET: replacing %s with %s\015\012",replacement.c_str(),object->Type->Name.c_str());
        reimpl::original<void (*)(void*,void*,void*)>(0x14032ae50)((*engine::modes::Manager_Field<Story_Mode_TG*,0x38>())->Story,&replacement,&object->Type->Name);
        game_stl::Tidy(&replacement); return;
    }
}
REIMPL_REPLACE(0x140460b30,leaf::Replace_Story_Planet_Instances_TG);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include <intrin.h>
namespace leaf {
void Generate_Curved_Path_TG(void* self,void* output,float radius,float scale,float angle,const float* start,const float* end) {
    auto* path=static_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(output);
    const float calculated=(Object_Extent_In_Tiles_OU(self)*0.5f)*20.0f;
    const float spacing=2.0f>calculated?2.0f:calculated;
    const double magnitude=foundation::Absolute(static_cast<double>(angle));
    const auto steps64=_mm_cvttsd_si64(_mm_set_sd(static_cast<double>(((static_cast<float>(magnitude)*radius)/scale)/spacing)+3.0));
    const auto steps=static_cast<std::uint32_t>(steps64);
    auto append=[&](float x,float y) {
        float point[3]={x,y,0.0f}; std::uint32_t zero[3]={}; leaf_h::Record52 record;
        auto* value=leaf_h::Construct_Record52(&record,reinterpret_cast<const std::uint32_t*>(point),zero);
        if(path->Last==path->End) Insert_Record52_SZ(path,path->Last,value);
        else { leaf_h::ToolTipInfo_Assign(path->Last,reinterpret_cast<leaf_h::ToolTipInfo*>(value)); ++path->Last; }
    };
    append(start[0],start[1]);
    float dy=end[1]-start[1],dx=end[0]-start[0];
    const float length=dx*dx+dy*dy;
    if(length>0.0f) {
        std::int32_t bits; std::memcpy(&bits,&length,4); bits=0x5f375a86-(bits>>1);
        float inv; std::memcpy(&inv,&bits,4); const float half=length*0.5f;
        inv=inv*(1.5f-(half*inv)*inv); inv=inv*(1.5f-(half*inv)*inv);
        dx*=inv; dy*=inv;
    }
    float normal_x=-dy,normal_y=dx,sign=1.0f;
    if(angle<0.0f) { angle=-angle; normal_x=-normal_x; normal_y=-normal_y; sign=-1.0f; }
    auto exponent=[](float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return bits&0x7f800000U; };
    const float negative_ratio=-radius/scale,ratio=radius/scale;
    for(std::uint32_t i=0;i<steps;) {
        ++i; const float t=static_cast<float>(static_cast<std::uint64_t>(i))/static_cast<float>(static_cast<std::uint64_t>(steps));
        float a=(1.0f-t*2.0f)*angle;
        if(exponent(a)>0x1d000000) a=foundation::Sine(a);
        float b=angle;
        if((exponent(angle)>>23)>0x3a) b=foundation::Sine(angle);
        const float along=(a-b)*negative_ratio;
        a=(t*2.0f-1.0f)*angle;
        a=exponent(a)>0x1d000000?foundation::Cosine(a):1.0f;
        b=(exponent(-angle)>>23)>0x3a?foundation::Cosine(-angle):1.0f;
        const float lateral=(a-b)*ratio;
        const float x=(dx*along+start[0])+normal_x*lateral,y=(dy*along+start[1])+normal_y*lateral;
        const auto* last=static_cast<const float*>(Get_Entry_Clamped(path,static_cast<std::uint32_t>(path->size())-1));
        if(((end[0]-last[0])*(y-last[1])-(x-last[0])*(end[1]-last[1]))*sign<0.0f) break;
        append(x,y);
    }
    append(end[0],end[1]);
}
REIMPL_REPLACE(0x140505870,leaf::Generate_Curved_Path_TG);
}
namespace {
// Collision grid fields from 14050ef60; original class name unknown.
struct Grid_Query_TG { void* Shared; void* Cells; std::uint64_t Cursor; std::uint32_t Count; std::uint8_t Padding1c[4]; void* Current; };
static_assert(offsetof(Grid_Query_TG,Shared)==0); static_assert(offsetof(Grid_Query_TG,Cells)==8);
static_assert(offsetof(Grid_Query_TG,Cursor)==0x10); static_assert(offsetof(Grid_Query_TG,Count)==0x18); static_assert(offsetof(Grid_Query_TG,Current)==0x20);
using Grid_TG=engine::modes::Collision_Grid_Storage;
static_assert(offsetof(Grid_TG,Occupancy)==0); static_assert(offsetof(Grid_TG,Owners)==0x18); static_assert(offsetof(Grid_TG,First_Query)==0x30); static_assert(offsetof(Grid_TG,Second_Query)==0x48);
static_assert(offsetof(Grid_TG,Player_Cells)==0x60); static_assert(offsetof(Grid_TG,Columns)==0x68); static_assert(offsetof(Grid_TG,Rows)==0x6c);
static_assert(offsetof(Grid_TG,World)==0x70); static_assert(offsetof(Grid_TG,Active_World)==0x80); static_assert(offsetof(Grid_TG,Tiles)==0x90); static_assert(offsetof(Grid_TG,Active_Tiles)==0xa0);
struct Grid_List_Node_TG { Grid_List_Node_TG* Next; Grid_List_Node_TG* Previous; std::uint32_t Id; };
static_assert(offsetof(Grid_List_Node_TG,Next)==0); static_assert(offsetof(Grid_List_Node_TG,Id)==0x10);
struct Grid_Players_TG { std::uint8_t Padding[0x10]; Grid_List_Node_TG* Head; };
static_assert(offsetof(Grid_Players_TG,Head)==0x10);
struct Grid_Ref_TG { std::uint64_t References; game_stl::Vector<game_stl::Vector<void*>> Cells; };
static_assert(offsetof(Grid_Ref_TG,References)==0); static_assert(offsetof(Grid_Ref_TG,Cells)==8);
}
namespace leaf {
void Initialize_Collision_Grid_TG(void* self) {
    auto* grid=static_cast<Grid_TG*>(self); Clear_Collision_Arrays_LA(self);
    engine::modes::Grid_Pools().Reset();
    grid->World[0]=0; grid->World[1]=0; grid->World[2]=static_cast<float>(engine::modes::Terrain_Grid().Width)*20.0f; grid->World[3]=static_cast<float>(engine::modes::Terrain_Grid().Height)*20.0f;
    grid->Tiles[0]=0; grid->Tiles[1]=0; grid->Tiles[2]=engine::modes::Terrain_Grid().Width; grid->Tiles[3]=engine::modes::Terrain_Grid().Height;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 14050f04f: rcx=mode; eax is tested.
    const auto kind=mode?(*reinterpret_cast<std::int32_t (**const*)(void*)>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind==1) {
        float bounds[8]; std::memcpy(bounds,grid->Tiles,16);
        mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 14050f071: rcx=mode, rdx=bounds output (32-byte stack extent).
        (*reinterpret_cast<void (**const*)(void*,float*)>(mode))[65](mode,bounds);
        grid->Active_World[0]=bounds[0]-bounds[3]; grid->Active_World[1]=bounds[1]-bounds[4]; grid->Active_World[2]=bounds[3]*2.0f; grid->Active_World[3]=bounds[4]*2.0f;
        for(int i=0;i<4;++i) grid->Active_Tiles[i]=_mm_cvttss_si32(_mm_set_ss((grid->Active_World[i]+5.0f)/20.0f));
    } else { std::memcpy(grid->Active_World,grid->World,16); std::memcpy(grid->Active_Tiles,grid->Tiles,16); }
    grid->Columns=grid->Active_Tiles[2]+1; grid->Rows=grid->Active_Tiles[3]+1;
    game_stl::Vector<std::uint32_t> ids{}; auto* players=static_cast<Grid_Players_TG*>(foundation::Movement_Class_Enum_Slot());
    for(auto* node=players->Head->Next;node!=players->Head;node=node->Next) {
        if(ids.Last==ids.End) Insert_Dword_SW(&ids,ids.Last,&node->Id); else *ids.Last++=node->Id;
    }
    const auto count=static_cast<std::uint32_t>(ids.size());
    auto* ref=static_cast<Grid_Ref_TG*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(0x20));
    if(ref) { ref->References=1; ref->Cells={}; } grid->Player_Cells=ref?&ref->Cells:nullptr;
    auto cells=[&] { return static_cast<std::uint32_t>(grid->Rows)*static_cast<std::uint32_t>(grid->Columns); };
    auto* occupancy=static_cast<std::uint32_t*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(cells())*4));
    void* owner_array=reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(cells())*4);
    if(cells()) for(std::uint32_t i=0;;) { occupancy[i]=1; static_cast<std::uint32_t*>(owner_array)[i]=0xffffffff; if(++i>=cells()) break; }
    void* occupancy_array=occupancy;
    if(grid->Occupancy.Last==grid->Occupancy.End) Insert_Qword_SV(&grid->Occupancy,grid->Occupancy.Last,&occupancy_array); else *grid->Occupancy.Last++=occupancy;
    if(grid->Owners.Last==grid->Owners.End) Insert_Qword_Memmove_SY(&grid->Owners,grid->Owners.Last,&owner_array); else *grid->Owners.Last++=owner_array;
    void* query_value=nullptr;
    for(int i=0;i<2;++i) {
        auto* query=static_cast<Grid_Query_TG*>(game_stl::Game_New(0x28));
        if(query) { auto& pools=engine::modes::Grid_Pools(); query->Shared=&pools.Shared; query->Cells=i?&pools.Second:&pools.First; query->Cursor=0; query->Count=0; query->Current=nullptr; }
        query_value=query; auto* v=i?&grid->Second_Query:&grid->First_Query;
        if(v->Last==v->End) Insert_Qword_SV(v,v->Last,&query_value); else *v->Last++=query_value;
    }
    auto* v=grid->Player_Cells;
    if(count<v->size()) { auto* last=v->First+count; Destroy_Span18_Range_Entry(last,v->Last); v->Last=last; }
    else if(count>v->size()) {
        if(count>v->capacity()) Resize_Triples_Alternate_SI(v,count);
        else { auto* last=v->Last; for(auto n=count-v->size();n;--n) *last++={}; Destroy_Span18_Range_Entry(last,last); v->Last=last; }
    }
    if(ids.First) game_stl::Free_Storage(&ids);
}
REIMPL_REPLACE(0x14050ef60,leaf::Initialize_Collision_Grid_TG);
}

#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct Player_Vector_TG { void* VTable; void* Data; std::uint32_t Count,Capacity_Flags; };
static_assert(sizeof(Player_Vector_TG)==0x18);
static_assert(offsetof(Player_Vector_TG,Data)==8); static_assert(offsetof(Player_Vector_TG,Count)==0x10); static_assert(offsetof(Player_Vector_TG,Capacity_Flags)==0x14);
// PlayerClass, both vtables confirmed by RTTI. Constructor 14027df90.
#pragma pack(push,4)
struct Player_TG {
    std::uint8_t Signal_Base[24];
    void* Secondary_VTable;
    std::uint32_t State;
    std::uint8_t Padding24[0x4];
    game_stl::WString Name;
    std::int64_t Id_Pair;
    std::int32_t Id;
    std::uint32_t Flags;
    std::uint8_t Color_Record[8];
    std::uint32_t Enabled_Flags;
    std::uint8_t Flag64;
    std::uint8_t Padding65[0x3];
    std::uint64_t Value68;
    std::uint32_t Value70;
    float Value74;
    std::uint64_t Value78;
    std::uint64_t Value80;
    std::uint32_t Kind;
    std::uint8_t Padding8c[0x4];
    Player_Vector_TG Integer_Vectors[10];
    std::uint32_t Active;
    std::uint8_t Flag184;
    std::uint8_t Padding185[0x3];
    std::uint64_t Value188;
    Player_Vector_TG History;
    Player_Vector_TG Type_Vectors[3];
    std::uint8_t First_Map[64];
    std::uint8_t Second_Map[64];
    game_stl::List First_List;
    std::uint64_t Value280;
    std::uint16_t Flags288;
    std::uint8_t Padding28a[0x6];
    Player_Vector_TG Build_Vectors[4];
    std::uint64_t Value2f0;
    std::uint8_t Flag2f8;
    std::uint8_t Padding2f9[0x7];
    Player_Vector_TG Owned_Vectors[2];
    Player_Vector_TG Integer_Vector;
    Player_Vector_TG Type_Vector;
    std::uint64_t Value360;
    std::uint32_t Value368;
    std::uint8_t Padding36c[0x4];
    std::uint32_t* Player_Values;
    game_stl::Vector<void*> Values;
    std::uint8_t Flag390;
    std::uint8_t Padding391[0x3];
    std::int64_t Ids394;
    std::uint8_t Flag39c;
    std::uint8_t Padding39d[0x3];
    std::uint64_t Value3a0;
    std::int64_t Value3a8;
    std::uint8_t Padding3b0[0x4];
    std::uint64_t Value3b4;
    std::uint32_t Value3bc;
    std::uint8_t Flag3c0;
    std::uint8_t Padding3c1[0x7];
    std::uint64_t Value3c8;
    std::uint64_t Value3d0;
    std::uint64_t Value3d8;
    std::uint32_t Timing[3];
    std::uint64_t Value3ec;
    std::uint32_t Value3f4;
    std::uint16_t Flags3f8;
    std::uint8_t Flag3fa;
    std::uint8_t Padding3fb[0x1];
    std::uint32_t Value3fc;
    std::uint8_t Flag400;
    std::uint8_t Padding401[0x3];
    std::uint32_t Value404;
    std::uint8_t Flag408;
    std::uint8_t Padding409[0x7];
    game_stl::List Second_List;
    std::uint32_t Value420;
    std::uint8_t Padding424[0x4];
    std::uint64_t Value428;
    Player_Vector_TG Black_Market;
    std::uint16_t Flags448;
    std::uint8_t Padding44a[0x2];
    std::uint64_t Value44c;
    std::uint32_t Value454;
    std::uint64_t Values458[4];
    std::int32_t Id478;
    std::uint64_t Value47c;
    std::int32_t Id484;
    std::uint8_t Flag488;
};
#pragma pack(pop)
static_assert(offsetof(Player_TG,Signal_Base)==0x0);
static_assert(offsetof(Player_TG,Secondary_VTable)==0x18);
static_assert(offsetof(Player_TG,State)==0x20);
static_assert(offsetof(Player_TG,Name)==0x28);
static_assert(offsetof(Player_TG,Id_Pair)==0x48);
static_assert(offsetof(Player_TG,Id)==0x50);
static_assert(offsetof(Player_TG,Flags)==0x54);
static_assert(offsetof(Player_TG,Color_Record)==0x58);
static_assert(offsetof(Player_TG,Enabled_Flags)==0x60);
static_assert(offsetof(Player_TG,Flag64)==0x64);
static_assert(offsetof(Player_TG,Value68)==0x68);
static_assert(offsetof(Player_TG,Value70)==0x70);
static_assert(offsetof(Player_TG,Value74)==0x74);
static_assert(offsetof(Player_TG,Value78)==0x78);
static_assert(offsetof(Player_TG,Value80)==0x80);
static_assert(offsetof(Player_TG,Kind)==0x88);
static_assert(offsetof(Player_TG,Integer_Vectors)==0x90);
static_assert(offsetof(Player_TG,Active)==0x180);
static_assert(offsetof(Player_TG,Flag184)==0x184);
static_assert(offsetof(Player_TG,Value188)==0x188);
static_assert(offsetof(Player_TG,History)==0x190);
static_assert(offsetof(Player_TG,Type_Vectors)==0x1a8);
static_assert(offsetof(Player_TG,First_Map)==0x1f0);
static_assert(offsetof(Player_TG,Second_Map)==0x230);
static_assert(offsetof(Player_TG,First_List)==0x270);
static_assert(offsetof(Player_TG,Value280)==0x280);
static_assert(offsetof(Player_TG,Flags288)==0x288);
static_assert(offsetof(Player_TG,Build_Vectors)==0x290);
static_assert(offsetof(Player_TG,Value2f0)==0x2f0);
static_assert(offsetof(Player_TG,Flag2f8)==0x2f8);
static_assert(offsetof(Player_TG,Owned_Vectors)==0x300);
static_assert(offsetof(Player_TG,Integer_Vector)==0x330);
static_assert(offsetof(Player_TG,Type_Vector)==0x348);
static_assert(offsetof(Player_TG,Value360)==0x360);
static_assert(offsetof(Player_TG,Value368)==0x368);
static_assert(offsetof(Player_TG,Player_Values)==0x370);
static_assert(offsetof(Player_TG,Values)==0x378);
static_assert(offsetof(Player_TG,Flag390)==0x390);
static_assert(offsetof(Player_TG,Ids394)==0x394);
static_assert(offsetof(Player_TG,Flag39c)==0x39c);
static_assert(offsetof(Player_TG,Value3a0)==0x3a0);
static_assert(offsetof(Player_TG,Value3a8)==0x3a8);
static_assert(offsetof(Player_TG,Value3b4)==0x3b4);
static_assert(offsetof(Player_TG,Value3bc)==0x3bc);
static_assert(offsetof(Player_TG,Flag3c0)==0x3c0);
static_assert(offsetof(Player_TG,Value3c8)==0x3c8);
static_assert(offsetof(Player_TG,Value3d0)==0x3d0);
static_assert(offsetof(Player_TG,Value3d8)==0x3d8);
static_assert(offsetof(Player_TG,Timing)==0x3e0);
static_assert(offsetof(Player_TG,Value3ec)==0x3ec);
static_assert(offsetof(Player_TG,Value3f4)==0x3f4);
static_assert(offsetof(Player_TG,Flags3f8)==0x3f8);
static_assert(offsetof(Player_TG,Flag3fa)==0x3fa);
static_assert(offsetof(Player_TG,Value3fc)==0x3fc);
static_assert(offsetof(Player_TG,Flag400)==0x400);
static_assert(offsetof(Player_TG,Value404)==0x404);
static_assert(offsetof(Player_TG,Flag408)==0x408);
static_assert(offsetof(Player_TG,Second_List)==0x410);
static_assert(offsetof(Player_TG,Value420)==0x420);
static_assert(offsetof(Player_TG,Value428)==0x428);
static_assert(offsetof(Player_TG,Black_Market)==0x430);
static_assert(offsetof(Player_TG,Flags448)==0x448);
static_assert(offsetof(Player_TG,Value44c)==0x44c);
static_assert(offsetof(Player_TG,Value454)==0x454);
static_assert(offsetof(Player_TG,Values458)==0x458);
static_assert(offsetof(Player_TG,Id478)==0x478);
static_assert(offsetof(Player_TG,Value47c)==0x47c);
static_assert(offsetof(Player_TG,Id484)==0x484);
static_assert(offsetof(Player_TG,Flag488)==0x488);
}
namespace leaf {
void* Construct_Player_TG(void* self,const void* player_name) {
    if(!player_name)throw std::invalid_argument("Named player requires a name");
    Construct_Player_TQ(self);
    auto* bytes=static_cast<unsigned char*>(self);
    // Recovered named constructor differs from the default constructor here.
    const std::uint32_t zero=0,enabled=0x10101,active=1;
    std::memcpy(bytes+0x54,&zero,4);std::memcpy(bytes+0x60,&enabled,4);
    bytes[0x64]=0;std::memcpy(bytes+0x180,&active,4);bytes[0x2f8]=0;
    // Keep native TQ's defined zero at3b0; original named construction left it unwritten.
    const auto* name=static_cast<const game_stl::WString*>(player_name);
    try{if(bytes+0x28!=player_name)Assign_Wide_Text_TC(bytes+0x28,name->c_str(),name->Size);}
    catch(...){Destroy_Player_UQ(self);throw;}
    return self;
}
REIMPL_REPLACE(0x14027df90,leaf::Construct_Player_TG);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace {
struct Info_Type_TG { std::uint8_t Padding0[0x120]; game_stl::String Name; std::uint8_t Padding140[0x16e0]; game_stl::String Display; std::uint8_t Padding1840[0x8e0]; std::uint32_t Value; };
static_assert(offsetof(Info_Type_TG,Name)==0x120); static_assert(offsetof(Info_Type_TG,Display)==0x1820); static_assert(offsetof(Info_Type_TG,Value)==0x2120);
struct Info_Object_TG { void* VTable; std::uint8_t Padding08[0xb0]; void* Data; std::uint8_t Paddingc0[0x1d8]; Info_Type_TG* Type; std::uint8_t Padding2a0[0x96]; std::int8_t Land,Space; };
static_assert(offsetof(Info_Object_TG,VTable)==0); static_assert(offsetof(Info_Object_TG,Data)==0xb8); static_assert(offsetof(Info_Object_TG,Type)==0x298); static_assert(offsetof(Info_Object_TG,Land)==0x336); static_assert(offsetof(Info_Object_TG,Space)==0x337);
struct Info_Data_TG { std::uint8_t Padding0[0x30]; std::int32_t Type_Count; std::uint8_t Padding34[0x8c]; DynamicVectorClass<Info_Object_TG*> First,Second; std::uint8_t Paddingf0[0x60]; DynamicVectorClass<Info_Object_TG*> Third,Fourth; };
static_assert(offsetof(Info_Data_TG,Type_Count)==0x30); static_assert(offsetof(Info_Data_TG,First)==0xc0); static_assert(offsetof(Info_Data_TG,Second)==0xd8); static_assert(offsetof(Info_Data_TG,Third)==0x150); static_assert(offsetof(Info_Data_TG,Fourth)==0x168);
struct Info_Output_TG { std::uint8_t Padding[0x68]; std::uint32_t Total; std::uint8_t Padding6c[4]; game_stl::String First_Name; float First_Ratio; std::uint8_t Padding94[4]; game_stl::String Second_Name; float Second_Ratio; std::uint8_t Paddingbc[4]; game_stl::Vector<void*> Types; game_stl::Vector<game_stl::String> Display_Names,Names; };
static_assert(offsetof(Info_Output_TG,Total)==0x68); static_assert(offsetof(Info_Output_TG,First_Name)==0x70); static_assert(offsetof(Info_Output_TG,First_Ratio)==0x90); static_assert(offsetof(Info_Output_TG,Second_Name)==0x98); static_assert(offsetof(Info_Output_TG,Second_Ratio)==0xb8); static_assert(offsetof(Info_Output_TG,Types)==0xc0); static_assert(offsetof(Info_Output_TG,Display_Names)==0xd8); static_assert(offsetof(Info_Output_TG,Names)==0xf0);
struct Info_Behavior_TG { std::uint8_t Padding[0x28]; void* Owner; };
static_assert(offsetof(Info_Behavior_TG,Owner)==0x28);
}
namespace leaf {
void Gather_Object_Type_Information_TG(void* self,void* output) {
    auto* object=static_cast<Info_Object_TG*>(self); auto* data=static_cast<Info_Data_TG*>(object->Data); auto* result=static_cast<Info_Output_TG*>(output);
    // Signature from call sites 14010b120/3c8: rcx=self, edx=behavior id, rax pointer.
    using Get=void* (*)(void*,std::uint32_t);
    auto get=[&](std::uint32_t id) { return (*reinterpret_cast<Get* const*>(self))[2](self,id); };
    auto* behavior=static_cast<Info_Behavior_TG*>(get(3));
    auto append=[&](Info_Object_TG* item) {
        void* type=item->Type;
        if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(item))) { auto& v=result->Types; if(v.Last==v.End) Insert_Qword_SV(&v,v.Last,&type); else *v.Last++=type; }
    };
    auto children=[&](Info_Object_TG* parent) {
        auto* v=static_cast<DynamicVectorClass<Info_Object_TG*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(parent))));
        if(v) for(std::int32_t j=0;j<v->ActiveCount;++j) append(v->Vector[j]);
    };
    for(std::int32_t i=0;i<data->Second.ActiveCount;++i) { auto* item=data->Second.Vector[i]; if(item->Space!=-1) children(item); }
    for(std::int32_t i=0;i<data->First.ActiveCount;++i) {
        auto* item=data->First.Vector[i]; if(item->Space!=-1) children(item);
        if(item->Land!=-1) {
            DynamicVectorClass<Info_Object_TG*> contained; reimpl::use_original_vtable(&contained,0x140800488); contained.Vector=nullptr; contained.ActiveCount=0; contained.VectorMax=0; contained.IsAllocated=0;
            Append_Contained_Objects_CF(item,&contained,1);
            for(std::int32_t j=0;j<contained.ActiveCount;++j) append(contained.Vector[j]);
            reimpl::use_original_vtable(&contained,0x140800488);
            if(contained.Vector) {
                if(contained.IsAllocated) { using Heap=HANDLE (*)(); using Free=BOOL (*)(HANDLE,DWORD,LPVOID); (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,contained.Vector); }
                else game_stl::Game_Delete(contained.Vector,0);
            }
        }
        append(item);
    }
    void* recharge=get(6); float first_ratio,second_ratio;
    auto* first=static_cast<Info_Type_TG*>(Get_First_Recharge_Entry_BU(recharge,self,0,&first_ratio,nullptr,nullptr));
    auto* second=static_cast<Info_Type_TG*>(Get_First_Recharge_Entry_BU(recharge,self,1,&second_ratio,nullptr,nullptr));
    auto assign=[](game_stl::String& target,const game_stl::String& source) { game_stl::String temporary; Copy_String_Construct(&temporary,&source); Assign_String_TA(&target,temporary.c_str(),temporary.Size); game_stl::Tidy(&temporary); };
    if(first) { assign(result->First_Name,first->Display); result->First_Ratio=first_ratio; }
    if(second) { assign(result->Second_Name,second->Display); result->Second_Ratio=second_ratio; }
    const auto type_count=data->Type_Count;
    auto add_string=[](game_stl::Vector<game_stl::String>& v,const game_stl::String& value) { game_stl::String temporary; Copy_String_Construct(&temporary,&value); if(v.Last==v.End) Insert_String_Copy_Reallocate_TD(&v,v.Last,&temporary); else { Copy_String_Construct(v.Last,&temporary); ++v.Last; } game_stl::Tidy(&temporary); };
    for(std::int32_t i=0;i<type_count;++i) { auto* type=reimpl::original<Info_Type_TG* (*)(void*,std::int32_t)>(0x1404b80b0)(data,i); add_string(result->Display_Names,type->Display); add_string(result->Names,type->Name); }
    std::uint32_t total=object->Type->Value;
    const auto third_count=data->Third.ActiveCount; for(std::int32_t i=0;i<third_count;++i) total+=data->Third.Vector[i]->Type->Value;
    const auto fourth_count=data->Fourth.ActiveCount; for(std::int32_t i=0;i<fourth_count;++i) total+=data->Fourth.Vector[i]->Type->Value;
    auto* extra=static_cast<Info_Type_TG*>(tiny::Planetary_Type_Through_Object(behavior,behavior->Owner)); if(extra) total+=extra->Value;
    result->Total=total;
}
REIMPL_REPLACE(0x14010b0f0,leaf::Gather_Object_Type_Information_TG);
}

#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
namespace {
struct Forces_Mode_TG { std::uint8_t Padding[0x18]; void* Objects; };
static_assert(offsetof(Forces_Mode_TG,Objects)==0x18);
struct Forces_Pair_TG { std::uint32_t Padding,Invader,Defender; };
static_assert(offsetof(Forces_Pair_TG,Invader)==4); static_assert(offsetof(Forces_Pair_TG,Defender)==8);
struct Forces_Player_TG { std::uint8_t Padding[0x68]; void* Color; };
static_assert(offsetof(Forces_Player_TG,Color)==0x68);
struct Forces_Icon_TG { std::uint8_t Padding[0x140]; game_stl::String Name; };
static_assert(offsetof(Forces_Icon_TG,Name)==0x140);
}
namespace leaf {
void Refresh_Auto_Resolve_Forces_TG() {
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto dialog=[] { return engine::ui::Space_Auto_Resolve().Dialog; };
    const auto* defender=reimpl::at<const char>(0x1408047e0); const auto* invader=reimpl::at<const char>(0x140804800);
    auto fixed_string=[](const char* text,std::uint64_t size,std::uint64_t capacity) { game_stl::String s; s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); s.Size=size; s.Capacity=capacity; std::memcpy(s.Pointer,text,size); s.Pointer[size]=0; return s; };
    if(!*reimpl::at<std::uint8_t>(0x140a10fec)) {
        for(int side=0;side<2;++side) {
            const char* name=side?invader:defender; const std::uint64_t length=side?0x18:0x19;
            auto text=fixed_string(name,length,0x1f);
            auto count=engine::ui::Named_Listbox_Row_Count_Signed(gui,dialog(),&text); game_stl::Tidy(&text);
            while(--count>=0) { text=fixed_string(name,length,0x1f); engine::ui::Remove_Named_Listbox_Row(gui,dialog(),&text,count,0); game_stl::Tidy(&text); }
        }
    }
    auto* pair=static_cast<Forces_Pair_TG*>(Get_Head_If_Count_Entry((*engine::modes::Manager_Field<Forces_Mode_TG*,0x38>())->Objects));
    auto player=[](std::uint32_t id) { return ::players::Native_Index_Lookup<Forces_Player_TG* (*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),id); };
    auto* defending=player(pair->Defender); auto* invading=player(pair->Invader);
    auto battle=[] { return *engine::simulation::Auto_Resolve_Field<void*,0x0>(); };
    // Signatures from call sites 1400a9186/19e/1b1/960c/9666/96ff:
    // rcx=auto-resolve battle, no other argument defined; eax is tested or used as player id.
    using Int=std::uint32_t (*)(void*);
    auto integer=[&](std::size_t slot) { void* b=battle(); return (*reinterpret_cast<Int* const*>(b))[slot](b); };
    if(defending && invading && (Current_Pointer(::players::Primary_Field<void>())==defending || Current_Pointer(::players::Primary_Field<void>())==invading) && integer(28)) {
        const auto defender_id=integer(25),invader_id=integer(24);
        for(int side=0;side<2;++side) {
            const auto id=side?invader_id:defender_id; const auto* name=side?invader:defender;
            auto* p=player(id); if(!p->Color) continue;
            float color[4]; Copy_Float4(color,static_cast<float*>(Select_Field_By_Current(p->Color,0)));
            std::uint32_t row=0;
            auto insert=[&](void* unit) {
                if(!unit) return;
                // Signature from call sites 1400a9221/930c/93f4: rcx=unit; rdx is vtable scratch; rax pointer.
                auto* icon=(*reinterpret_cast<Forces_Icon_TG* (**const*)(void*)>(unit))[29](unit); if(!icon) return;
                game_stl::String text; game_stl::Construct_Empty(&text); Assign_String_TA(&text,name,std::strlen(name));
                Dispatch_Named_Dialog_Entry_Thunk(gui,dialog(),reinterpret_cast<const std::string*>(&text),&icon->Name,row,color,color,0,0,0,0); ++row; game_stl::Tidy(&text);
            };
            // Signature from call sites 1400a920f/92fa: rcx=battle, edx=player id; rax=unit.
            using Unit=void* (*)(void*,std::uint32_t);
            void* b=battle(); insert((*reinterpret_cast<Unit* const*>(b))[13](b,id));
            b=battle(); insert((*reinterpret_cast<Unit* const*>(b))[11](b,id));
            // Signature from call site 1400a93e0: rcx=battle, edx=player id, r8d=index; rax=unit.
            using Indexed=void* (*)(void*,std::uint32_t,std::uint32_t);
            for(std::uint32_t i=0;;++i) { b=battle(); void* unit=(*reinterpret_cast<Indexed* const*>(b))[15](b,id,i); if(!unit) break; insert(unit); }

        }
        for(int side=0;side<2;++side) { auto text=fixed_string(side?invader:defender,side?0x18:0x19,0x1f); engine::ui::Refresh_Named_Listbox(gui,dialog(),&text); game_stl::Tidy(&text); }
    }
    if(integer(28)) {
        auto text=fixed_string(reimpl::at<const char>(0x140804820),0x22,0x2f);
        auto progress=[&](std::size_t slot) {
            void* b=battle(); auto* table=*reinterpret_cast<void***>(b); const auto id=reinterpret_cast<Int>(table[slot])(b);
            // Signature from call sites 1400a9675/970e: rcx=reloaded battle, edx=id; xmm0=float.
            return reinterpret_cast<float (*)(void*,std::uint32_t)>(table[20])(battle(),id);
        };
        float value=progress(25); engine::ui::Set_Named_Progressbar_Progress(gui,dialog(),&text,value); game_stl::Tidy(&text);
        game_stl::Construct_Empty(&text); Assign_String_TA(&text,"IDC_AUTO_RESOLVE_PROGRESS_INVADER",0x21);
        value=progress(24); engine::ui::Set_Named_Progressbar_Progress(gui,dialog(),&text,value); game_stl::Tidy(&text);
    }
    // Tail target returns no useful value; callers 1400a7fb0 and 1400a8b80 ignore rax.
    Set_Registry_Value_And_Scaled(reimpl::at<void>(0x140a61f10),1.0f);
}
REIMPL_REPLACE(0x1400a8e40,leaf::Refresh_Auto_Resolve_Forces_TG);
}

#include <cmath>
namespace {
struct GUI_Window_TG;
struct GUI_Child_Window_TG { void** VTable; std::uint8_t Padding08[0xe0]; std::uint8_t Active; };
static_assert(offsetof(GUI_Child_Window_TG,VTable)==0); static_assert(offsetof(GUI_Child_Window_TG,Active)==0xe8);
struct GUI_Gadget_TG {
    void** VTable; std::uint8_t Padding08[0x3c]; float X,Y,Width,Height;
    std::uint8_t Padding54[0x24]; std::uint8_t Enabled;
    std::uint8_t Padding79[0x17]; std::uint8_t Pressed,Keep_Pressed,Focused;
    std::uint8_t Padding93[0x3d]; GUI_Child_Window_TG* Child_Window;
};
static_assert(offsetof(GUI_Gadget_TG,VTable)==0); static_assert(offsetof(GUI_Gadget_TG,X)==0x44); static_assert(offsetof(GUI_Gadget_TG,Y)==0x48); static_assert(offsetof(GUI_Gadget_TG,Width)==0x4c); static_assert(offsetof(GUI_Gadget_TG,Height)==0x50);
static_assert(offsetof(GUI_Gadget_TG,Enabled)==0x78); static_assert(offsetof(GUI_Gadget_TG,Pressed)==0x90); static_assert(offsetof(GUI_Gadget_TG,Keep_Pressed)==0x91); static_assert(offsetof(GUI_Gadget_TG,Focused)==0x92); static_assert(offsetof(GUI_Gadget_TG,Child_Window)==0xd0);
struct GUI_Node_TG { GUI_Node_TG* Next; GUI_Node_TG* Previous; GUI_Gadget_TG* Gadget; };
static_assert(offsetof(GUI_Node_TG,Next)==0); static_assert(offsetof(GUI_Node_TG,Gadget)==0x10);
struct GUI_Window_TG {
    std::uint64_t Id; game_stl::String Name; std::uint8_t Padding28[0x90]; float X,Y,Width,Height;
    GUI_Node_TG* Head; std::uint8_t Paddingd0[0x10]; std::uint8_t Disabled;
    std::uint8_t Paddinge1[7]; void* Callback; std::uint8_t Paddingf0[8]; GUI_Node_TG* Overflow;
    std::uint8_t Padding100[0x38]; float Opacity; std::uint8_t Active;
};
static_assert(offsetof(GUI_Window_TG,Name)==8); static_assert(offsetof(GUI_Window_TG,X)==0xb8); static_assert(offsetof(GUI_Window_TG,Y)==0xbc); static_assert(offsetof(GUI_Window_TG,Width)==0xc0); static_assert(offsetof(GUI_Window_TG,Height)==0xc4); static_assert(offsetof(GUI_Window_TG,Head)==0xc8);
static_assert(offsetof(GUI_Window_TG,Disabled)==0xe0); static_assert(offsetof(GUI_Window_TG,Callback)==0xe8); static_assert(offsetof(GUI_Window_TG,Overflow)==0xf8); static_assert(offsetof(GUI_Window_TG,Opacity)==0x138); static_assert(offsetof(GUI_Window_TG,Active)==0x13c);
#pragma pack(push,4)
// Stack event extents: gadget event [rbp-51,rbp-11), callback event [rsp+20,rsp+90).
struct GUI_Event_TG { std::uint32_t Kind; float X,Y; std::uint8_t Flag; std::uint8_t Padding0d[3]; std::int32_t Key; std::uint32_t Value,Reserved; std::uint8_t Padding1c[4]; game_stl::WString Text; };
struct GUI_Callback_Event_TG { std::uint32_t Kind; std::uint8_t Padding04[4]; game_stl::String Name; std::uint8_t Flag; std::uint8_t Padding29[3]; std::int32_t Key; std::uint32_t Value; std::uint64_t Reserved; std::uint8_t Padding3c[4]; game_stl::WString Text; std::uint64_t Tail[2]; };
#pragma pack(pop)
static_assert(sizeof(GUI_Event_TG)==0x40); static_assert(offsetof(GUI_Event_TG,Kind)==0); static_assert(offsetof(GUI_Event_TG,X)==4); static_assert(offsetof(GUI_Event_TG,Y)==8); static_assert(offsetof(GUI_Event_TG,Flag)==0xc); static_assert(offsetof(GUI_Event_TG,Key)==0x10); static_assert(offsetof(GUI_Event_TG,Value)==0x14); static_assert(offsetof(GUI_Event_TG,Reserved)==0x18); static_assert(offsetof(GUI_Event_TG,Text)==0x20);
static_assert(sizeof(GUI_Callback_Event_TG)==0x70); static_assert(offsetof(GUI_Callback_Event_TG,Kind)==0); static_assert(offsetof(GUI_Callback_Event_TG,Name)==8); static_assert(offsetof(GUI_Callback_Event_TG,Flag)==0x28); static_assert(offsetof(GUI_Callback_Event_TG,Key)==0x2c); static_assert(offsetof(GUI_Callback_Event_TG,Value)==0x30); static_assert(offsetof(GUI_Callback_Event_TG,Reserved)==0x34); static_assert(offsetof(GUI_Callback_Event_TG,Text)==0x40); static_assert(offsetof(GUI_Callback_Event_TG,Tail)==0x60);
GUI_Event_TG Make_GUI_Event_TG(std::uint32_t kind,float x,float y,std::int32_t key,std::uint32_t value=0) {
    GUI_Event_TG e; e.Kind=kind; e.X=x; e.Y=y; e.Flag=0; e.Key=key; e.Value=value; e.Reserved=0; e.Text.Pointer=nullptr; e.Text.Size=0; e.Text.Capacity=7; return e;
}
void Clear_GUI_Event_TG(GUI_Event_TG& e) {
    e.Kind=0xffffffff; e.X=0; e.Y=0; e.Flag=0; e.Key=0; e.Value=0; e.Reserved=0; e.Text.Size=0;
    const_cast<wchar_t*>(e.Text.c_str())[0]=0;
    if(e.Text.Capacity>=8) game_stl::Deallocate_Bytes(e.Text.Pointer,e.Text.Capacity*2+2);
}
// Signature from call sites 1401e24f3/2617/272b/294b/2ae8/2bb9/2caf/2e50/30b9:
// rcx=gadget, rdx=event. r8/r9 are passed only where restored entry arguments remain defined.
void Send_GUI_Event_TG(GUI_Gadget_TG* gadget,GUI_Event_TG& e,const float* pass_r8=nullptr,std::int32_t pass_r9=0) {
    reinterpret_cast<void (*)(void*,void*,const float*,std::int32_t)>(gadget->VTable[14])(gadget,&e,pass_r8,pass_r9);
}
}
namespace leaf {
bool Dispatch_Window_Input_TG(void* self,std::uint32_t kind,const float* point,std::int32_t key,std::uint32_t value) {
    auto* window=static_cast<GUI_Window_TG*>(self);
    // ucomiss/jne treats unordered opacity as equal; the lower coordinate jb rejects NaN.
    if(((!std::isnan(window->Opacity)&&window->Opacity!=1.0f)||window->Disabled) && kind!=14) return false;
    if(!window->Active || !(point[0]>=0.0f) || point[0]>1.0f || !(point[1]>=0.0f) || point[1]>1.0f) return false;
    GUI_Gadget_TG* modal=nullptr; bool first_kind=true;
    for(auto* node=window->Head->Next;node!=window->Head;node=node->Next) {
        auto* g=node->Gadget; if(!g) continue;
        // Signature from call site 1401e224f: rcx=g; initial edx/r8/r9 are untouched entry arguments.
        const auto type=reinterpret_cast<std::int32_t (*)(void*,std::uint32_t,const float*,std::int32_t)>(g->VTable[7])(g,first_kind?kind:0,first_kind?point:nullptr,first_kind?key:0); first_kind=false;
        if(type==9 && g->Child_Window && g->Child_Window->Active) { modal=g; break; }
    }
    auto close_modal=[&] {
        if(modal) { auto* child=modal->Child_Window;
            // Signature from call site 1401e2db7: rcx=child, no other argument defined.
            (*reinterpret_cast<void (**const*)(void*)>(child))[23](child);
        }
    };
    auto callback=[&](bool escape) {
        GUI_Callback_Event_TG e; e.Kind=escape?0U:14U; game_stl::Construct_Empty(&e.Name); e.Flag=0; e.Key=escape?0:key; e.Value=escape?0:value; e.Reserved=0; e.Text.Pointer=nullptr; e.Text.Size=0; e.Text.Capacity=7; e.Tail[0]=0; e.Tail[1]=0;
        if(escape) Assign_String_TA(&e.Name,window->Name.c_str(),window->Name.Size);
        e.Flag=escape?1:0;
        // Signature from call sites 1401e231a/2f82: rcx=event. At 2f82 rdx=head, r8=point, r9d=key remain defined; after string assignment they are volatile.
        reinterpret_cast<void (*)(void*,void*,const float*,std::int32_t)>(window->Callback)(&e,escape?nullptr:window->Head,escape?nullptr:point,escape?0:key);
        e.Kind=0xffffffff; e.Name.Size=0; const_cast<char*>(e.Name.c_str())[0]=0; e.Flag=0; e.Key=0; e.Value=0; e.Reserved=0; e.Tail[0]=0; e.Tail[1]=0; e.Text.Size=0; const_cast<wchar_t*>(e.Text.c_str())[0]=0;
        game_stl::Tidy(&e.Text); game_stl::Tidy(&e.Name);
    };
    auto keyboard=[&] {
        for(auto* node=window->Head->Next;node!=window->Head;node=node->Next) {
            auto* g=node->Gadget;
            if(g->Enabled==1 && g->Focused && (!modal||modal==g)) { auto e=Make_GUI_Event_TG(kind,0,0,key,value); Send_GUI_Event_TG(g,e,point,key); Clear_GUI_Event_TG(e); return; }
        }
        callback(false);
    };
    auto local_point=[&](GUI_Gadget_TG* g,float* xy) { xy[0]=(point[0]-window->X)-g->X; xy[1]=(point[1]-window->Y)-g->Y; };
    auto hit=[&](GUI_Gadget_TG* g,bool gadget_first) {
        const float x=gadget_first?g->X+window->X:window->X+g->X,y=gadget_first?g->Y+window->Y:window->Y+g->Y;
        return point[0]>=x && point[1]>=y && !(point[0]>x+g->Width) && !(point[1]>y+g->Height);
    };
    auto send=[&](GUI_Gadget_TG* g,std::uint32_t event_kind,float x=0,float y=0,std::int32_t event_key=0,const float* pass=nullptr,std::int32_t pass_key=0) { auto e=Make_GUI_Event_TG(event_kind,x,y,event_key); Send_GUI_Event_TG(g,e,pass,pass_key); Clear_GUI_Event_TG(e); };
    if(kind==13) { if(key==27) { if(modal) close_modal(); else callback(true); } else keyboard(); return true; }
    if(kind==1) {
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) { auto* g=n->Gadget; if(g->Enabled==1 && (!modal||modal==g) && hit(g,false)) { float xy[2]; local_point(g,xy); send(g,1,xy[0],xy[1],key,point,key); } }
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) { auto* g=n->Gadget; if(g->Enabled==1) { if(g->Pressed==1) { float xy[2]; local_point(g,xy); send(g,16,xy[0],xy[1]); } if(!g->Keep_Pressed) g->Pressed=0; } }
        return true;
    }
    if(kind<=20 && ((0x104600U>>kind)&1)) {
        auto e=Make_GUI_Event_TG(kind,0,0,key,value); bool first=true;
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) { auto* g=n->Gadget; if(kind==14||g->Enabled==1) { Send_GUI_Event_TG(g,e,first?point:nullptr,first?key:0); first=false; } }
        Clear_GUI_Event_TG(e); return true;
    }
    if(kind==12) { keyboard(); return true; }
    bool inside=point[0]>=window->X && point[1]>=window->Y && !(point[0]>window->X+window->Width) && !(point[1]>window->Y+window->Height);
    if(!inside && window->Overflow!=window->Head) {
        auto* g=window->Overflow->Gadget;
        const float x=window->X+g->X,y=g->Y+window->Y;
        inside=point[0]>=x && !(point[0]>x+g->Width) && point[1]>=y && !(point[1]>y+g->Height);
    }
    // Dismiss an open dropdown on presses and double clicks outside its
    // rows. Entering the dialog or moving over the arrow is not a click.
    const bool pointer_press=kind<=8 && ((0x1d5U>>kind)&1);
    if(!inside) {
        if(!pointer_press) return false;
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) { auto* g=n->Gadget; if(g->Enabled==1 && g->Focused==1) { g->Focused=0; send(g,18); } }
        close_modal(); return true;
    }
    bool delivered=false;
    for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) {
        auto* g=n->Gadget; if((modal&&modal!=g)||!hit(g,true)) continue;
        float xy[2]; local_point(g,xy); auto e=Make_GUI_Event_TG(kind,xy[0],xy[1],key); Send_GUI_Event_TG(g,e,point,key); delivered=true;
        if(g->Enabled==1) {
            // Signature from call site 1401e2962: rcx=gadget; al predicate.
            if(reinterpret_cast<bool (*)(void*)>(g->VTable[3])(g)) {
                // Signature from call site 1401e2973: rcx=gadget; eax type id.
                const auto type=reinterpret_cast<std::int32_t (*)(void*)>(g->VTable[7])(g);
                const bool child_active=type!=9||!g->Child_Window||g->Child_Window->Active!=0;
                if(child_active && kind==0) {
                    const auto was_pressed=g->Pressed; local_point(g,xy);
                    // Signature from call site 1401e2a85: rcx=gadget, rdx=two-float point; al pressed flag.
                    g->Pressed=reinterpret_cast<std::uint8_t (*)(void*,float*)>(g->VTable[16])(g,xy);
                    if(!was_pressed && g->Pressed==1) send(g,15,xy[0],xy[1]);
                    if(!g->Focused) { g->Focused=1; send(g,17); }
                    for(auto* other=window->Head->Next;other!=window->Head;other=other->Next) if(other!=n && other->Gadget->Focused==1) { other->Gadget->Focused=0; send(other->Gadget,18); }
                }
            }
        }
        Clear_GUI_Event_TG(e);
    }
    if(!delivered && pointer_press) close_modal();
    return true;
}
REIMPL_REPLACE(0x1401e2190,leaf::Dispatch_Window_Input_TG);
}
