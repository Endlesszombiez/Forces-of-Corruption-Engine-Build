#include "game/ai/travel_weight_cache.hpp"
#include "game/ai/travel_usage.hpp"
#include "game/io/verbose_log.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/modes/collision_scratch.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/ai/travel_matrices.hpp"
#include "game/leaf/leaf_ga/leaf_api_ga.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/net/broadcaster.hpp"
#include "game/render/trade_routes.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/ui/component_texture.hpp"
#include <stdexcept>
#include "game/ui/slider.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/config/damage.hpp"
#include "game/foundation/path.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/custom_image.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/atlas_index.hpp"
#include "game/net/connection.hpp"
#include "game/net/connection_events.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_tt.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include <cstddef>
#include <cstring>
#include <limits>

namespace {
// GUIGadgetTrackbarSliderClass (RTTI 0x14084f2b0); destructor stores/member calls.
struct Texture_TT { std::uint8_t Storage[0x90]; };
struct Trackbar_TT {
    void* Vtable;
    std::uint8_t Pad08[0x94];
    std::uint32_t State;
    float Percent;
    std::uint8_t PadA4[8];
    std::uint16_t Flags;
    std::uint8_t PadAE[0x32];
    std::uint8_t Rectangles[0x18];
    Texture_TT Textures[5];
};
static_assert(offsetof(Trackbar_TT, State)==0x9c);
static_assert(offsetof(Trackbar_TT, Percent)==0xa0);
static_assert(offsetof(Trackbar_TT, Flags)==0xac);
static_assert(offsetof(Trackbar_TT, Rectangles)==0xe0);
static_assert(offsetof(Trackbar_TT, Textures)==0xf8);
static_assert(sizeof(Texture_TT)==0x90);
// Script wrapper's list pointer at +0x40; list storage begins at +8.
struct List_Storage_TT { std::uint64_t Unused; void* Inline; void* First; };
static_assert(offsetof(List_Storage_TT, Inline)==8);
static_assert(offsetof(List_Storage_TT, First)==0x10);
struct List_Wrapper_TT { std::uint8_t Pad[0x40]; List_Storage_TT* List; };
static_assert(offsetof(List_Wrapper_TT, List)==0x40);
// Original names unknown: story event name and replacement text vector.
struct Story_Text_TT {
    std::uint8_t Pad00[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x330]; game_stl::Vector<game_stl::String> Text;
};
static_assert(offsetof(Story_Text_TT, Name)==0x18);
static_assert(offsetof(Story_Text_TT, Text)==0x368);
struct Plan_TT { std::uint8_t Pad00[0x40]; game_stl::String Name; };
static_assert(offsetof(Plan_TT, Name)==0x40);
struct Plan_Holder_TT { std::uint8_t Pad00[0x60]; Plan_TT* Plan; };
static_assert(offsetof(Plan_Holder_TT, Plan)==0x60);
struct Plan_Wrapper_TT { void* Vtable; Plan_Holder_TT* Holder; };
static_assert(offsetof(Plan_Wrapper_TT, Holder)==8);
// Effect records have a 0x20-byte key at +0x10 and stride 0x30.
struct Effect_Record_TT { std::uint8_t Prefix[0x10]; leaf_h::RecordKey Key; };
static_assert(offsetof(Effect_Record_TT, Key)==0x10);
static_assert(sizeof(Effect_Record_TT)==0x30);
struct Effect_Type_TT { std::uint8_t Pad[0x78]; std::uint8_t Effects[0x10]; };
static_assert(offsetof(Effect_Type_TT, Effects)==0x78);
struct Effect_Target_TT {
    std::uint8_t Pad00[0xb8]; Effect_Type_TT* Type;
    std::uint8_t PadC0[0x275]; std::uint8_t Owner;
};
static_assert(offsetof(Effect_Target_TT, Type)==0xb8);
static_assert(offsetof(Effect_Target_TT, Owner)==0x335);
struct Effect_Owner_TT { std::uint8_t Pad[0x17c]; std::int32_t Id; };
static_assert(offsetof(Effect_Owner_TT, Id)==0x17c);
struct Ref_Value_TT { void* Object; std::uint64_t Value; };
static_assert(sizeof(Ref_Value_TT)==0x10);
struct Matrix_Owner_TT {
    std::uint8_t Pad00[8]; game_stl::Vector<Ref_Value_TT> Objects;
    void* Owner; void* Matrix28; void* Matrix30;
    std::uint8_t Pad38[0x30]; std::uint8_t Index[0x40]; float Time;
};
static_assert(offsetof(Matrix_Owner_TT, Objects)==8);
static_assert(offsetof(Matrix_Owner_TT, Owner)==0x20);
static_assert(offsetof(Matrix_Owner_TT, Matrix28)==0x28);
static_assert(offsetof(Matrix_Owner_TT, Matrix30)==0x30);
static_assert(offsetof(Matrix_Owner_TT, Index)==0x68);
static_assert(offsetof(Matrix_Owner_TT, Time)==0xa8);
struct Filter_Owner_TT { std::uint8_t Pad[0x18]; void* Filter; };
static_assert(offsetof(Filter_Owner_TT, Filter)==0x18);
struct Pointer_Array_TT { void* Vtable; void** Data; std::int32_t Count; };
static_assert(offsetof(Pointer_Array_TT, Data)==8);
static_assert(offsetof(Pointer_Array_TT, Count)==0x10);
struct Identity_Index_TT { void* Object; std::int32_t Index; };
static_assert(offsetof(Identity_Index_TT, Object)==0);
static_assert(offsetof(Identity_Index_TT, Index)==8);
// Story entry assignment: 18 records of stride 0x108, followed by count.
struct Story_Entry_TT {
    game_stl::String Text[6];
    std::uint32_t ValuesC0[4]; game_stl::String Extra;
    std::uint32_t ValuesF0[4]; std::uint8_t Flag;
    std::uint8_t Pad101[7];
};
static_assert(offsetof(Story_Entry_TT, Text)==0);
static_assert(offsetof(Story_Entry_TT, ValuesC0)==0xc0);
static_assert(offsetof(Story_Entry_TT, Extra)==0xd0);
static_assert(offsetof(Story_Entry_TT, ValuesF0)==0xf0);
static_assert(offsetof(Story_Entry_TT, Flag)==0x100);
static_assert(sizeof(Story_Entry_TT)==0x108);
struct Story_Entries_TT { Story_Entry_TT Entries[18]; std::uint32_t Count; };
static_assert(offsetof(Story_Entries_TT, Count)==0x1290);
void Assign_Text_TT(game_stl::String* dst, const game_stl::String* src) {
    if(dst!=src) leaf::Assign_String_TA(dst,src->c_str(),src->Size);
}
}

namespace leaf {
void* Delete_Trackbar_Slider_TT(void* self,std::uint32_t flags){return engine::ui::Delete_Slider(self,flags);}
REIMPL_REPLACE(0x1401d4bd0,leaf::Delete_Trackbar_Slider_TT);
bool Add_Weighted_Lua_Value_TT(void* self,std::uint32_t key,double payload) {
    return Add_Weighted_Lua_Value_TO(self,key,payload);
}
REIMPL_REPLACE(0x140474ac0,leaf::Add_Weighted_Lua_Value_TT);
void* Return_False_TT() {return luascript::Return_Variable(nullptr,luascript::New_Bool(false));}
REIMPL_REPLACE(0x1402586d0,leaf::Return_False_TT);
void* Return_Empty_List_TT(void* self) {
    auto* value=luascript::New_Bool(false);
    if(!value) return nullptr;
    auto* list=static_cast<List_Wrapper_TT*>(self)->List;
    value->Value=list && list->First==&list->Inline;
    auto* table=luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1, as Return_False_TT.
    luascript::Push(table,value);
    return table;
}
REIMPL_REPLACE(0x14073b3f0,leaf::Return_Empty_List_TT);
void Replace_Story_Strings_TT(void* self,const void* oldText,const void* newText) {
    auto* story=static_cast<Story_Text_TT*>(self);
    auto* oldValue=static_cast<const game_stl::String*>(oldText);
    auto* newValue=static_cast<const game_stl::String*>(newText);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(story->Text.Last-story->Text.First);++i) {
        auto* text=story->Text.First+i;
        if(text->Size==oldValue->Size && std::memcmp(text->c_str(),oldValue->c_str(),text->Size)==0) {
            Assign_Text_TT(text,newValue);
            Story_Log_Printf_NL("EVENT %s, replacing %s with %s\015\012",story->Name.c_str(),oldValue->c_str(),newValue->c_str());
        }
    }
}
REIMPL_REPLACE(0x14045e360,leaf::Replace_Story_Strings_TT);
void* Get_Plan_Name_TT(void* self,void* result) {
    const auto& name=static_cast<Plan_Wrapper_TT*>(self)->Holder->Plan->Name;
    game_stl::String temporary;
    game_stl::Construct_Empty(&temporary);
    // .rdata 0x1408a8ba0 contains "Plan ". Original sets the inline prefix.
    std::memcpy(temporary.Buffer,"Plan \000",6);
    temporary.Size=5;
    game_stl::String* value=&temporary;
    if(name.Size<=10) {
        temporary.Size=5+name.Size;
        std::memmove(temporary.Buffer+5,name.c_str(),name.Size);
        temporary.Buffer[5+name.Size]=0;
    } else {
        value=static_cast<game_stl::String*>(Grow_String_Append_SW(&temporary,name.Size,0,name.c_str(),name.Size));
    }
    auto* output=static_cast<game_stl::String*>(result);
    output->Pointer=nullptr; output->Size=0; output->Capacity=0;
    *output=*value;
    game_stl::Construct_Empty(value);
    game_stl::Tidy(&temporary);
    return result;
}
REIMPL_REPLACE(0x1405f6e60,leaf::Get_Plan_Name_TT);
bool Remove_Matching_Effects_TT(void* self,void* source,void* target) {
    if(!source || !target) return false;
    auto* object=static_cast<Effect_Target_TT*>(target);
    if(object->Owner==0xff || !object->Type) return false;
    leaf_h::RecordKey key;
    auto* match=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&key,source,0));
    auto* records=static_cast<game_stl::Vector<Effect_Record_TT>*>(Tree_Vector_Value_TA(object->Type->Effects,&static_cast<Effect_Owner_TT*>(self)->Id));
    std::int32_t removed=0;
    auto* record=records->First;
    while(record!=records->Last) {
        if(leaf_h::Record_Key_Equal(&record->Key,match)) {
            for(auto* next=record+1;next!=records->Last;++next) next[-1]=*next;
            Clear_Object_Key_Record(&records->Last[-1].Key);
            --records->Last; ++removed;
        } else ++record;
    }
    Clear_Object_Key_Record(&key);
    Remove_Named_Object_Effect(self,source,target,0);
    return removed>0;
}
REIMPL_REPLACE(0x1407099e0,leaf::Remove_Matching_Effects_TT);
void* Initialize_Object_Matrices_TT(void* self,void* owner) {
    auto* matrices=static_cast<Matrix_Owner_TT*>(self);
    matrices->Owner=owner;
    matrices->Time=*engine::config::Game_Constants_Field<float,0x108>();
    auto* mode=static_cast<Filter_Owner_TT*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    float origin[3]={0,0,0};
    auto* objects=static_cast<Pointer_Array_TT*>(Filter_Objects_KX(mode->Filter,3,-1,-1,origin,0.0f,0x7fffffff,-1));
    Resize_RefValue_SY(&matrices->Objects,0);
    Resize_RefValue_SY(&matrices->Objects,static_cast<std::uint64_t>(static_cast<std::int64_t>(objects->Count)));
    for(std::int32_t i=0;i<objects->Count;++i) {
        if(void* object=objects->Data[i]) {
            matrices->Objects.First[i].Object=object;
            Identity_Index_TT item{object,i};
            std::uint8_t result[0x10];
            Insert_Identity_Dword_NN(matrices->Index,result,&item);
        }
    }
    const auto count=static_cast<std::uint32_t>(matrices->Objects.Last-matrices->Objects.First);
    const auto squared=static_cast<std::int32_t>(count*count);
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(squared));
    const auto bytes=n>std::numeric_limits<std::uint64_t>::max()/4 ? ~std::uint64_t{0} : n*4;
    matrices->Matrix30=reimpl::call<void*>(0x140769c9c,bytes);
    matrices->Matrix28=reimpl::call<void*>(0x140769c9c,bytes);
    return matrices->Matrix28;
}
REIMPL_REPLACE(0x140693e20,leaf::Initialize_Object_Matrices_TT);
void* Assign_Story_Entries_TT(void* self,const void* source) {
    auto* dst=static_cast<Story_Entries_TT*>(self);
    auto* src=static_cast<const Story_Entries_TT*>(source);
    for(int i=0;i<18;++i) {
        auto& d=dst->Entries[i]; const auto& s=src->Entries[i];
        for(int j=0;j<6;++j) Assign_Text_TT(&d.Text[j],&s.Text[j]);
        for(int j=0;j<4;++j) d.ValuesC0[j]=s.ValuesC0[j];
        Assign_Text_TT(&d.Extra,&s.Extra);
        for(int j=0;j<4;++j) d.ValuesF0[j]=s.ValuesF0[j];
        d.Flag=s.Flag;
    }
    dst->Count=src->Count;
    return self;
}
REIMPL_REPLACE(0x1404704c0,leaf::Assign_Story_Entries_TT);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/core/debug.hpp"
namespace {
struct Timed_Name_Node_TT {
    Timed_Name_Node_TT* Next; Timed_Name_Node_TT* Prev;
    game_stl::String Name; std::int32_t Time;
};
static_assert(offsetof(Timed_Name_Node_TT,Name)==0x10);
static_assert(offsetof(Timed_Name_Node_TT,Time)==0x30);
struct Timed_Names_TT { std::uint8_t Pad[0x48]; Timed_Name_Node_TT* Head; std::uint64_t Size; };
static_assert(offsetof(Timed_Names_TT,Head)==0x48);
static_assert(offsetof(Timed_Names_TT,Size)==0x50);
struct Category_Flags_TT { std::uint8_t Pad[0x178]; std::uint8_t Enabled[5]; };
static_assert(offsetof(Category_Flags_TT,Enabled)==0x178);
struct Recharge_Type_TT { std::uint8_t Pad[0x130]; std::int32_t First; std::uint8_t Pad134[0x14]; std::int32_t Second; };
static_assert(offsetof(Recharge_Type_TT,First)==0x130);
static_assert(offsetof(Recharge_Type_TT,Second)==0x148);
struct Category_Target_TT { void** Vtable; std::uint8_t Pad[0xb0]; Recharge_Type_TT* Type; };
static_assert(offsetof(Category_Target_TT,Type)==0xb8);
// Combatant cache: two 0xb8-byte groups, id/count at +0x80/+0x84,
// smart-pointer vector at +0xd8. Original class name unknown.
struct Combatant_Group_TT {
    std::int32_t Id; std::uint32_t Count;
    std::uint8_t Pad08[0x50]; game_stl::Vector<void*> Objects;
    std::uint8_t Pad70[0x48];
};
static_assert(offsetof(Combatant_Group_TT,Id)==0);
static_assert(offsetof(Combatant_Group_TT,Count)==4);
static_assert(offsetof(Combatant_Group_TT,Objects)==0x58);
static_assert(sizeof(Combatant_Group_TT)==0xb8);
struct Combatant_Cache_TT {
    std::uint8_t Pad00[0x3d]; std::uint8_t Alternate; std::uint8_t All;
    std::uint8_t Pad3F[0x41]; Combatant_Group_TT Groups[2];
};
static_assert(offsetof(Combatant_Cache_TT,Alternate)==0x3d);
static_assert(offsetof(Combatant_Cache_TT,All)==0x3e);
static_assert(offsetof(Combatant_Cache_TT,Groups)==0x80);
void Ref_Operation_TT(void* object,std::size_t slot) {
    if(object) {
        // Signature from call sites 0x14060919a/1e5/1fc/20a/23a/248:
        // rcx is the receiver, other registers are volatile leftovers.
        auto fn=(*static_cast<void(***)(void*)>(object))[slot]; fn(object);
    }
}
struct Xml_Reader_TT {
    std::uint8_t Pad00[0x10]; game_stl::String Filename;
    std::uint8_t Pad30[8]; std::uint8_t* Cursor; std::uint8_t* End;
    std::uint32_t Line; std::uint32_t Column; std::uint8_t Trim;
};
static_assert(offsetof(Xml_Reader_TT,Filename)==0x10);
static_assert(offsetof(Xml_Reader_TT,Cursor)==0x38);
static_assert(offsetof(Xml_Reader_TT,End)==0x40);
static_assert(offsetof(Xml_Reader_TT,Line)==0x48);
static_assert(offsetof(Xml_Reader_TT,Column)==0x4c);
static_assert(offsetof(Xml_Reader_TT,Trim)==0x50);
struct Xml_Node_TT { std::uint8_t Pad[0x18]; std::uint8_t* Text; };
static_assert(offsetof(Xml_Node_TT,Text)==0x18);
void Xml_Advance_TT(Xml_Reader_TT* r) {
    if(*r->Cursor==10) {++r->Line;r->Column=0;} else ++r->Column;
    ++r->Cursor;
}
void Xml_Eof_TT(Xml_Reader_TT* r) {
    Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012",r->Filename.c_str(),r->Line,r->Column);
}
bool Xml_Space_TT(std::uint8_t c) {return c<=32 && ((0x100002600ULL>>(c&63))&1)!=0;}
// Six effect settings with a packed pair of 16-byte colors; original stores
// explicitly show the unaligned fields at +4 and +0x14.
struct Effect_Setting_TT {
    std::uint32_t Kind; std::uint8_t Colors[0x20]; std::uint32_t Value24;
    game_stl::String Name; std::uint32_t Value48; std::uint8_t Pad4C[4];
    game_stl::String Text50; game_stl::String Text70;
};
static_assert(offsetof(Effect_Setting_TT,Kind)==0);
static_assert(offsetof(Effect_Setting_TT,Colors)==4);
static_assert(offsetof(Effect_Setting_TT,Value24)==0x24);
static_assert(offsetof(Effect_Setting_TT,Name)==0x28);
static_assert(offsetof(Effect_Setting_TT,Value48)==0x48);
static_assert(offsetof(Effect_Setting_TT,Text50)==0x50);
static_assert(offsetof(Effect_Setting_TT,Text70)==0x70);
static_assert(sizeof(Effect_Setting_TT)==0x90);
struct Effect_Settings_TT {
    Effect_Setting_TT Entries[6]; game_stl::String Name;
    std::uint8_t Flag380; std::uint8_t Pad381[7]; game_stl::String Extra;
    std::uint32_t Value3A8; std::uint8_t Pad3AC[4]; void* Holder;
    std::uint64_t Zero3B8; std::uint32_t Value3C0; std::uint8_t Flag3C4;
};
static_assert(offsetof(Effect_Settings_TT,Name)==0x360);
static_assert(offsetof(Effect_Settings_TT,Flag380)==0x380);
static_assert(offsetof(Effect_Settings_TT,Extra)==0x388);
static_assert(offsetof(Effect_Settings_TT,Value3A8)==0x3a8);
static_assert(offsetof(Effect_Settings_TT,Holder)==0x3b0);
static_assert(offsetof(Effect_Settings_TT,Zero3B8)==0x3b8);
static_assert(offsetof(Effect_Settings_TT,Value3C0)==0x3c0);
static_assert(offsetof(Effect_Settings_TT,Flag3C4)==0x3c4);
struct UI_Ability_TT {
    std::uint8_t Pad[0x2b08]; std::uint8_t Enabled; std::uint8_t Pad09[3];
    float Value; std::int32_t Mode; std::uint8_t Pad14[4]; void* Owner;
};
static_assert(offsetof(UI_Ability_TT,Enabled)==0x2b08);
static_assert(offsetof(UI_Ability_TT,Value)==0x2b0c);
static_assert(offsetof(UI_Ability_TT,Mode)==0x2b10);
static_assert(offsetof(UI_Ability_TT,Owner)==0x2b18);
struct Object_Id_TT { std::uint8_t Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(Object_Id_TT,Id)==0x50);
}
namespace leaf {
bool Find_Timed_Name_TT(void* self,std::int32_t upper,std::int32_t lower,void* output) {
    auto* list=static_cast<Timed_Names_TT*>(self);
    if(list->Size) for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        game_stl::String text;
        // Copy construction deliberately occurs before the time test.
        Copy_String_Construct(&text,&node->Name);
        const auto time=node->Time;
        if(time>=0 && time>lower && time<=upper) {
            Assign_Text_TT(static_cast<game_stl::String*>(output),&text);
            game_stl::Tidy(&text); return true;
        }
        game_stl::Tidy(&text);
    }
    return false;
}
REIMPL_REPLACE(0x1405dba50,leaf::Find_Timed_Name_TT);
void* Collect_Effect_Categories_TT(void* self,void* result,void* source,void* target) {
    game_stl::Vector<std::uint32_t> categories{};
    Reallocate_Exactly_Dwords_JK(&categories,5);
    auto push=[&](std::uint32_t id) {
        if(categories.Last==categories.End) Insert_Dword_Reallocate_TA(&categories,categories.Last,&id);
        else *categories.Last++=id;
    };
    auto* flags=static_cast<Category_Flags_TT*>(self);
    auto* object=static_cast<Category_Target_TT*>(target);
    if(source && object && object->Type) {
        if(flags->Enabled[0]==1 && object->Type->First>0) push(0);
        if(flags->Enabled[1]==1 && object->Type->Second>0) push(1);
        using Get_Behavior=void*(*)(void*,std::uint32_t);
        // Signature from call sites 0x1405b1f61/0x1405b1fed: rcx target,
        // edx behavior id; r8/r9 are volatile after earlier calls.
        if(flags->Enabled[2]==1) if(void* behavior=reinterpret_cast<Get_Behavior>(object->Vtable[2])(object,6)) {
            for(std::int32_t i=0;i<2;++i) if(Get_First_Recharge_Entry_BU(behavior,object,i,nullptr,nullptr,nullptr)) {push(2);break;}
        }
        if(flags->Enabled[3]==1 && Target_Field_2f4_Not_Minus_One(object)) {
            if(void* behavior=reinterpret_cast<Get_Behavior>(object->Vtable[2])(object,3)) {
                if(reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8ac0)(behavior,object)>0) push(3);
            }
        }
        if(flags->Enabled[4]==1 && Different_Main_Faction_PV(self,source,object)==1) push(4);
    }
    *static_cast<game_stl::Vector<std::uint32_t>*>(result)=categories;
    return result;
}
REIMPL_REPLACE(0x1405b1e60,leaf::Collect_Effect_Categories_TT);
std::uint32_t Accept_Combatant_TT(void* self,void** object,std::uint8_t force,std::uintptr_t pass_r9) {
    auto* cache=static_cast<Combatant_Cache_TT*>(self);
    if(!*object) {*object=nullptr;return 0x80004003;}
    bool called=false;
    if(!cache->All && !force) {
        // Signature from 0x1406090ab/0x1406090b3: rcx object, rdx is
        // unchanged object**, r8b force, r9 entry pass-through.
        using Predicate=bool(*)(void*,void**,std::uint8_t,std::uintptr_t);
        const auto fn=(*static_cast<Predicate**>(*object))[cache->Alternate ? 40:39];
        called=true;
        if(!fn(*object,object,force,pass_r9)) {
            Ref_Operation_TT(*object,1); *object=nullptr; return 1;
        }
    }
    // Signature from 0x1406090ea: eax type id; entry arguments remain
    // defined only on the path that did not invoke the predicate.
    using Get_Id=std::int32_t(*)(void*,void**,std::uint8_t,std::uintptr_t);
    auto getId=[&](bool entry) {
        return (*static_cast<Get_Id**>(*object))[27](*object,entry?object:nullptr,entry?force:0,entry?pass_r9:0);
    };
    const auto id=getId(!called);
    bool found=false;
    for(auto& group:cache->Groups) {
        if(group.Id==id) {found=true;break;}
        if(group.Id==-1) {group.Id=id;found=true;break;}
    }
    if(!found) {Ref_Operation_TT(*object,1);*object=nullptr;return 0x80670001;}
    for(auto& group:cache->Groups) { const auto idNow=getId(false);
        if(group.Id==idNow) {
        void* temporary=*object;
        Ref_Operation_TT(temporary,0);
        for(auto** i=group.Objects.First;i!=group.Objects.Last;++i) if(*i==temporary) {
            Ref_Operation_TT(temporary,1);Ref_Operation_TT(*object,1);*object=nullptr;return 0x80670008;
        }
        if(group.Objects.Last==group.Objects.End) Insert_Combatant_Vector_TB(&group.Objects,group.Objects.Last,&temporary);
        else {*group.Objects.Last=temporary;Ref_Operation_TT(temporary,0);++group.Objects.Last;}
        ++group.Count; Ref_Operation_TT(temporary,1); break;
    }
    }
    Ref_Operation_TT(*object,1); *object=nullptr; return 0;
}
REIMPL_REPLACE(0x140609070,leaf::Accept_Combatant_TT);
std::uint32_t Parse_Xml_Text_TT(void* self,void* node,std::uint8_t* saved) {
    auto* reader=static_cast<Xml_Reader_TT*>(self);
    auto* output=static_cast<Xml_Node_TT*>(node);
    output->Text=reader->Cursor;
    auto* end=reader->End;
    while(*reader->Cursor!=0x3c) {
        if(reader->Cursor>=end) {Xml_Eof_TT(reader);return 0x80640008;}
        Xml_Advance_TT(reader);
    }
    if(reader->Cursor>=end) {Xml_Eof_TT(reader);return 0x80640008;}
    auto* write=reader->Cursor;
    auto* current=write;
    while(current<end) {
        if(std::strncmp(reinterpret_cast<const char*>(current),"<!--",4)!=0) {
            *saved=*write; *write=0;
            if(reader->Cursor>=reader->End) {Xml_Eof_TT(reader);return 0x80640008;}
            goto trim;
        }
        if(auto status=Skip_Xml_Comment_SV(reader)) return status;
        current=reader->Cursor;
        while(*current!=0x3c) {
            if(current>=reader->End) break;
            *write++=*current;
            current=reader->Cursor;
            if(current<reader->End) Xml_Advance_TT(reader);
            current=reader->Cursor;
        }
        end=reader->End;
        if(current>=end) {Xml_Eof_TT(reader);return 0x80640008;}
    }
    Xml_Eof_TT(reader);
trim:
    if(reader->Trim) {
        while(Xml_Space_TT(*output->Text) && output->Text<write) ++output->Text;
        auto* last=write-1;
        auto* tail=last;
        if(output->Text<last) {
            while(Xml_Space_TT(*tail)) {--tail;if(tail<=output->Text) break;}
            if(tail!=last) tail[1]=0;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x14023a4b0,leaf::Parse_Xml_Text_TT);
void* Copy_Effect_Settings_TT(void* self,const void* source) {
    auto* dst=static_cast<Effect_Settings_TT*>(self);
    auto* src=static_cast<const Effect_Settings_TT*>(source);
    engine::graphics::Construct_Trade_Line(self,nullptr);
    try {
    Assign_Text_TT(&dst->Name,&src->Name);
    dst->Value3C0=src->Value3C0;dst->Flag380=src->Flag380;
    Assign_Text_TT(&dst->Extra,&src->Extra);dst->Value3A8=src->Value3A8;
    for(int i=0;i<6;++i) {
        auto& d=dst->Entries[i]; const auto& s=src->Entries[i];
        d.Kind=s.Kind;
        std::memmove(d.Colors,s.Colors,16);std::memmove(d.Colors+16,s.Colors+16,16);
        d.Value24=s.Value24;Assign_Text_TT(&d.Name,&s.Name);d.Value48=s.Value48;
        Assign_Text_TT(&d.Text70,&s.Text70);Assign_Text_TT(&d.Text50,&s.Text50);
    }
    dst->Zero3B8=0;dst->Flag3C4=0;
    }catch(...){Destroy_Trade_Route_Line_NU(self);throw;}
    return self;
}
REIMPL_REPLACE(0x1405c1de0,leaf::Copy_Effect_Settings_TT);
void Post_UI_Ability_Event_TT(void* self,void* slots) {
    auto* ui=static_cast<UI_Ability_TT*>(self);
    if(!ui->Enabled || !*engine::tutorial::Field<std::uint8_t>(0x29a)) return;
    auto* object=reinterpret_cast<Object_Id_TT*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(slots),0));
    if(object) {
        const float time=static_cast<float>(static_cast<std::int64_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(slots),2)));
        auto* storage=game_stl::Game_New(0x158);
        void* event=storage?SpecialAbilityEvent_Construct_QE(storage):nullptr;
        // Recovered private callee has no header; exact signature from its
        // definition leaf_eg_objects.cpp and call 0x1403cf380.
        reimpl::original<void(*)(void*,std::int32_t,std::int32_t,float,float,const void*)>(0x1404b53b0)(event,object->Id,ui->Mode,ui->Value,time,ui->Owner);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    }
    Reset_UI_Resource_State_TC(self);
}
REIMPL_REPLACE(0x1403cf2e0,leaf::Post_UI_Ability_Event_TT);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/foundation/random_hash.hpp"
#include <xmmintrin.h>
namespace {
struct Weight_Rule_TT { game_stl::String Row; game_stl::String Column; float Weight; std::uint8_t Pad44[4]; };
static_assert(offsetof(Weight_Rule_TT,Row)==0);
static_assert(offsetof(Weight_Rule_TT,Column)==0x20);
static_assert(offsetof(Weight_Rule_TT,Weight)==0x40);
static_assert(sizeof(Weight_Rule_TT)==0x48);
struct Weight_Matrix_TT {
    std::uint8_t Pad[0x1660]; game_stl::Vector<game_stl::String> Rows;
    game_stl::Vector<game_stl::String> Columns; game_stl::Vector<Weight_Rule_TT> Rules;
    std::int32_t RowCount; std::uint8_t Pad16AC[4]; game_stl::Vector<std::uint32_t> RowHashes;
    std::int32_t ColumnCount; std::uint8_t Pad16CC[4]; game_stl::Vector<std::uint32_t> ColumnHashes;
    float Weights[128][128];
};
static_assert(offsetof(Weight_Matrix_TT,Rows)==0x1660);
static_assert(offsetof(Weight_Matrix_TT,Columns)==0x1678);
static_assert(offsetof(Weight_Matrix_TT,Rules)==0x1690);
static_assert(offsetof(Weight_Matrix_TT,RowCount)==0x16a8);
static_assert(offsetof(Weight_Matrix_TT,RowHashes)==0x16b0);
static_assert(offsetof(Weight_Matrix_TT,ColumnCount)==0x16c8);
static_assert(offsetof(Weight_Matrix_TT,ColumnHashes)==0x16d0);
static_assert(offsetof(Weight_Matrix_TT,Weights)==0x16e8);
// TextureRectClass, vtables 0x14084ec88 and 0x14084ed40.
struct Texture_Rect_TT {
    std::uint8_t Base[0x40]; void* RefVtable; std::uint32_t RefCount;
    std::uint8_t Pad4C[4]; game_stl::String Name; std::uint8_t Enabled;
    std::uint8_t Pad71[7]; void* Texture; std::uint32_t Zero80;
    float One84; std::uint32_t Zero88; float One8C;
};
static_assert(offsetof(Texture_Rect_TT,RefVtable)==0x40);
static_assert(offsetof(Texture_Rect_TT,RefCount)==0x48);
static_assert(offsetof(Texture_Rect_TT,Name)==0x50);
static_assert(offsetof(Texture_Rect_TT,Enabled)==0x70);
static_assert(offsetof(Texture_Rect_TT,Texture)==0x78);
static_assert(offsetof(Texture_Rect_TT,Zero80)==0x80);
static_assert(offsetof(Texture_Rect_TT,One84)==0x84);
static_assert(offsetof(Texture_Rect_TT,Zero88)==0x88);
static_assert(offsetof(Texture_Rect_TT,One8C)==0x8c);
float Pixel_Floor_TT(float value) {
    const auto integer=_mm_cvttss_si32(_mm_set_ss(value));
    if(integer!=std::numeric_limits<std::int32_t>::min() && static_cast<float>(integer)!=value) {
        return static_cast<float>(integer-((_mm_movemask_ps(_mm_set1_ps(value)))&1));
    }
    return value;
}
// AI goal's two owner chains and the manager at +0x38 of the innermost owner.
struct Goal_Manager_TT { void** Vtable; std::uint8_t Pad08[0x38]; void* Map; };
static_assert(offsetof(Goal_Manager_TT,Map)==0x40);
struct Goal_Link38_TT { std::uint8_t Pad[0x38]; Goal_Manager_TT* Manager; };
static_assert(offsetof(Goal_Link38_TT,Manager)==0x38);
struct Goal_Link50_TT { std::uint8_t Pad[0x50]; Goal_Link38_TT* Link; };
static_assert(offsetof(Goal_Link50_TT,Link)==0x50);
struct Goal_Link28_TT { std::uint8_t Pad[0x28]; Goal_Link50_TT* Link; };
static_assert(offsetof(Goal_Link28_TT,Link)==0x28);
struct Goal_Link90_TT { std::uint8_t Pad[0x90]; Goal_Link28_TT* Link; };
static_assert(offsetof(Goal_Link90_TT,Link)==0x90);
struct Goal_Context_TT { std::uint8_t Pad[0x68]; void* Owner; std::uint8_t Pad70[0x14]; std::uint32_t Category; };
static_assert(offsetof(Goal_Context_TT,Owner)==0x68);
static_assert(offsetof(Goal_Context_TT,Category)==0x84);
struct Goal_Context_Link_TT { std::uint8_t Pad[0x28]; Goal_Context_TT* Context; };
static_assert(offsetof(Goal_Context_Link_TT,Context)==0x28);
struct Goal_Members_TT { std::uint8_t Pad[0x20]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Goal_Members_TT,Objects)==0x20);
struct Goal_Record_TT { std::uint64_t Unknown; Goal_Members_TT* Members; std::uint8_t Pad10[0x40]; };
static_assert(offsetof(Goal_Record_TT,Members)==8);
static_assert(sizeof(Goal_Record_TT)==0x50);
struct Goal_TT {
    std::uint8_t Pad00[0x20]; Goal_Link90_TT* Chain; Goal_Context_Link_TT* Context;
    std::uint8_t Pad30[0xa0]; game_stl::Vector<void*> Types;
    game_stl::Vector<Goal_Record_TT> Records; std::uint8_t Pad100[8];
    game_stl::Vector<void*> Keys; game_stl::Vector<std::int32_t> Ids;
    std::uint8_t Pad138[0x18]; game_stl::Vector<void*> Targets;
    std::uint8_t Pad168[0x30]; std::uint32_t Mode;
};
static_assert(offsetof(Goal_TT,Chain)==0x20);
static_assert(offsetof(Goal_TT,Context)==0x28);
static_assert(offsetof(Goal_TT,Types)==0xd0);
static_assert(offsetof(Goal_TT,Records)==0xe8);
static_assert(offsetof(Goal_TT,Keys)==0x108);
static_assert(offsetof(Goal_TT,Ids)==0x120);
static_assert(offsetof(Goal_TT,Targets)==0x150);
static_assert(offsetof(Goal_TT,Mode)==0x198);
struct Reservation_Node_TT { std::uint8_t Pad[0x30]; void* Target; };
static_assert(offsetof(Reservation_Node_TT,Target)==0x30);
struct Reservation_Map_TT { std::uint64_t Unknown; void* Head; };
static_assert(offsetof(Reservation_Map_TT,Head)==8);
struct Goal_Group_TT {
    std::uint8_t Pad00[0xc]; std::int32_t Selected;
    std::uint8_t Pad10[0x10]; game_stl::Vector<std::uint32_t> Categories;
    std::uint8_t Pad38[0x28]; game_stl::Vector<void*> Types;
    game_stl::Vector<std::uint32_t> Counts; std::uint8_t Pad90[0x28];
};
static_assert(offsetof(Goal_Group_TT,Selected)==0xc);
static_assert(offsetof(Goal_Group_TT,Categories)==0x20);
static_assert(offsetof(Goal_Group_TT,Types)==0x60);
static_assert(offsetof(Goal_Group_TT,Counts)==0x78);
static_assert(sizeof(Goal_Group_TT)==0xb8);
struct Associated_Type_TT { std::uint64_t Unknown; void* Type; };
static_assert(offsetof(Associated_Type_TT,Type)==8);
static_assert(sizeof(Associated_Type_TT)==0x10);
struct Goal_Type_TT { std::uint8_t Pad00[0x21]; std::uint8_t Disabled; std::uint8_t Pad22[0x2006]; Associated_Type_TT* Associated; std::int32_t Count; };
static_assert(offsetof(Goal_Type_TT,Disabled)==0x21);
static_assert(offsetof(Goal_Type_TT,Associated)==0x2028);
static_assert(offsetof(Goal_Type_TT,Count)==0x2030);
Goal_Manager_TT* Goal_Manager_For_TT(Goal_TT* goal) {return goal->Chain->Link->Link->Link->Manager;}
Goal_Group_TT* Goal_Groups_TT() {return *engine::ai::Selection_Cache_Buffer<Goal_Group_TT*>(engine::ai::Selection_Buffer::GoalRecords);}
void Add_Goal_Category_TT(Goal_TT* goal,void* type,std::uint32_t index) {
    auto id=leaf::Register_Goal_Type_TJ(goal,type);
    auto& list=Goal_Groups_TT()[static_cast<std::int32_t>(id)].Categories;
    if(list.Last==list.End) leaf::Insert_Dword_Reallocate_TA(&list,list.Last,&index);
    else *list.Last++=index;
}
}
namespace leaf {
void Build_Name_Weight_Storage_TT(void* self) {
    auto* matrix=static_cast<Weight_Matrix_TT*>(self);
    matrix->RowCount=static_cast<std::int32_t>(matrix->Rows.Last-matrix->Rows.First);
    if(matrix->RowCount>=128) matrix->RowCount=128;
    for(std::int32_t i=0;i<matrix->RowCount;++i) {
        auto& name=matrix->Rows.First[i];
        auto hash=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);
        auto& out=matrix->RowHashes;
        if(out.Last==out.End) Insert_Dword_SW(&out,out.Last,&hash);else *out.Last++=hash;
    }
    matrix->ColumnCount=static_cast<std::int32_t>(matrix->Columns.Last-matrix->Columns.First);
    if(matrix->ColumnCount>=128) matrix->ColumnCount=128;
    for(std::int32_t i=0;i<matrix->ColumnCount;++i) {
        auto& name=matrix->Columns.First[i];auto hash=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);
        auto& out=matrix->ColumnHashes;
        if(out.Last==out.End) Insert_Dword_SW(&out,out.Last,&hash);else *out.Last++=hash;
    }
    for(std::int32_t row=0;row<matrix->RowCount;++row) for(std::int32_t col=0;col<matrix->ColumnCount;++col) matrix->Weights[row][col]=1.0f;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(matrix->Rules.Last-matrix->Rules.First);++i) {
        auto& first=matrix->Rules.First[i].Row;
        auto hash=crc32_bytes_Entry(first.c_str(),static_cast<std::uint32_t>(std::strlen(first.c_str())),0);
        std::int32_t row=0;for(;row<matrix->RowCount;++row) if(matrix->RowHashes.First[row]==hash) break;
        if(row>=matrix->RowCount) row=-1;
        auto& second=matrix->Rules.First[i].Column;
        hash=crc32_bytes_Entry(second.c_str(),static_cast<std::uint32_t>(std::strlen(second.c_str())),0);
        std::int32_t col=0;for(;col<matrix->ColumnCount;++col) if(matrix->ColumnHashes.First[col]==hash) break;
        if(col>=matrix->ColumnCount) col=-1;
        if(row>=0 && row<matrix->RowCount && col>=0 && col<matrix->ColumnCount) {
            const float value=matrix->Rules.First[i].Weight;
            if(value>=0.0f) matrix->Weights[row][col]=value>0.0f?value:0.0f;
        }
    }
}
void Build_Name_Weight_Matrix_TT(void* self) { engine::config::Build_Damage_Configuration(self); }
REIMPL_REPLACE(0x1402c7520,leaf::Build_Name_Weight_Matrix_TT);
void* Construct_Pixel_Texture_Rect_TT(void* self,float x,float y,float width,float height,const char* name) {
    return engine::graphics::Construct_Texture_Rect_Name(self,x,y,width,height,name);
}
REIMPL_REPLACE(0x1402601d0,leaf::Construct_Pixel_Texture_Rect_TT);
bool Check_Goal_Reservations_TT(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t pass_r9) {
    auto* goal=static_cast<Goal_TT*>(self);
    bool first=true;
    if(goal->Mode) {
        auto* manager=Goal_Manager_For_TT(goal);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(goal->Ids.Last-goal->Ids.First);++i) {
            const auto id=goal->Ids.First[i];
            if(id>=0) {
                // Signature from 0x1406c4652: rcx manager, edx id;
                // r8d mode and r9 entry value are defined before the first call.
                using Has=bool(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t);
                const bool present=reinterpret_cast<Has>(manager->Vtable[29])(manager,id,first?goal->Mode:0,first?pass_r9:0);
                first=false;
                if(present) {
                    // Signature from 0x1406c4667: rcx manager, edx id, r8 goal.
                    using Equals=bool(*)(void*,std::int32_t,void*);
                    if(!reinterpret_cast<Equals>(manager->Vtable[31])(manager,id,self)) return false;
                }
            }
        }
        if(goal->Mode) {
            manager=Goal_Manager_For_TT(goal);
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(goal->Targets.Last-goal->Targets.First);++i) {
                auto* object=goal->Targets.First[i];
                if(object && !reimpl::original<bool(*)(void*,void*,void*)>(0x1404d6440)(manager,object,self)) return false;
            }
        }
    }
    auto* manager=Goal_Manager_For_TT(goal);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(goal->Keys.Last-goal->Keys.First);++i) if(goal->Keys.First[i]) {
        void* node;
        Find_Obfuscated_Key_SU(manager->Map,&node,&goal->Keys.First[i]);
        if(node!=static_cast<Reservation_Map_TT*>(manager->Map)->Head) {
            void* target=static_cast<Reservation_Node_TT*>(node)->Target;
            if(target && target!=self) return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406c45e0,leaf::Check_Goal_Reservations_TT);
void Collect_Goal_Categories_TT(void*,void* object) {
    auto* goal=static_cast<Goal_TT*>(object);
    auto* manager=Goal_Manager_For_TT(goal);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(goal->Records.Last-goal->Records.First);++i) {
        auto* record=goal->Records.First+i;
        for(std::int32_t j=0;j<static_cast<std::int32_t>(record->Members->Objects.Last-record->Members->Objects.First);++j) {
            void* type=record->Members->Objects.First[j];
            if(List_Contains_Pointer(type,goal->Context->Context->Owner) ||
               leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5c,-1) ||
               leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5b,-1) ||
               Find_Node_Count_Positive_GA(manager,type)) {
                Add_Goal_Category_TT(goal,type,static_cast<std::uint32_t>(i));
                if(!goal->Mode) {
                    auto* children=static_cast<Pointer_Array_TT*>(reimpl::original<void*(*)(void*,std::int32_t)>(0x1403712a0)(type,static_cast<std::int32_t>(goal->Context->Context->Category)));
                    for(std::int32_t k=0;k<children->Count;++k) {
                        void* child=children->Data[k];
                        if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(child),0x5c,-1) &&
                           !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(child),0x5b,-1) &&
                           !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(child),0x60,-1) &&
                           !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(child),0x5f,-1) &&
                           !static_cast<Goal_Type_TT*>(child)->Disabled) Add_Goal_Category_TT(goal,child,static_cast<std::uint32_t>(i));
                    }
                }
            }
        }
    }
}
REIMPL_REPLACE(0x140729550,leaf::Collect_Goal_Categories_TT);
void Populate_Goal_Type_Lists_TT(void*,void* object) {
    auto* goal=static_cast<Goal_TT*>(object);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(goal->Types.Last-goal->Types.First);++i) {
        auto& group=Goal_Groups_TT()[i];
        const auto n=group.Categories.Last-group.Categories.First;
        group.Selected=n?foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(n)-1):-1;
        if(!goal->Mode) {
            auto* type=static_cast<Goal_Type_TT*>(goal->Types.First[i]);
            const auto category=goal->Context->Context->Category;
            const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x140373f40)(type,static_cast<std::int32_t>(category)));
            auto push=[&](void* value) {
                auto& list=Goal_Groups_TT()[i].Types;
                if(list.Last==list.End) Insert_Qword_Vector_TB(&list,list.Last,reinterpret_cast<const std::uint64_t*>(&value));
                else *list.Last++=value;
            };
            for(std::int32_t j=0;j<count;++j) {
                void* value=Category_Value_With_Fallback_BZ(type,category,j);
                if(value) {
                    const auto repeats=static_cast<std::int32_t>(Find_Tier_Value_BW(type,category,value));
                    for(std::int32_t k=0;k<repeats;++k) push(value);
                }
            }
            const auto associated=type->Count;
            for(std::int32_t j=0;j<associated;++j) if(void* value=type->Associated[j].Type) push(value);
            auto& counts=Goal_Groups_TT()[i].Counts;
            const auto desired=static_cast<std::uint64_t>(Goal_Groups_TT()[i].Types.Last-Goal_Groups_TT()[i].Types.First);
            const auto old=static_cast<std::uint64_t>(counts.Last-counts.First);
            if(desired<old) counts.Last=counts.First+desired;
            else if(old<desired) {
                if(desired<=static_cast<std::uint64_t>(counts.End-counts.First)) {
                    const auto added=desired-old;
                    std::memset(counts.Last,0,added*4);counts.Last+=added;
                } else Grow_Zero_Dword_Vector_TB(&counts,desired);
            }
        }
    }
}
REIMPL_REPLACE(0x140729cc0,leaf::Populate_Goal_Type_Lists_TT);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/io/file_class.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
namespace leaf {
void Set_Loading_Image_TT(const char* image) {
    float color[4];
    Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(1)));
    color[3]=::engine::constants::Scalar_One;
    game_stl::String path;
    path.Pointer=nullptr;path.Size=0;path.Capacity=15;
    Assign_String_TA(&path,image,std::strlen(image));
    game_stl::String name;
    std::memcpy(name.Buffer,"IDC_IMAGE\000",10);
    name.Size=9;name.Capacity=15;
    Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<const std::string*>(&name),reinterpret_cast<const std::string*>(&path),color,2,1);
    game_stl::Tidy(&name);game_stl::Tidy(&path);
    std::memcpy(name.Buffer,"IDC_IMAGE\000",10);name.Size=9;name.Capacity=15;
    // Resolve the native custom-image background action through the owned lookup.
    engine::ui::Custom_Image_Action<engine::ui::Show_Custom_Image_Background>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);tiny::Do_Nothing(); // Color's 0x1401f9440 destructor.
}
REIMPL_REPLACE(0x140105fd0,leaf::Set_Loading_Image_TT);
void Collect_Newer_Source_Files_TT(const char* source,const char* sourceExtension,const char* destination,const char* destinationExtension,void* output) {
    char sourceDirectory[0x110],destinationDirectory[0x110],sourcePath[0x110],destinationPath[0x110];
    std::strcpy(sourceDirectory,source);
    auto length=std::strlen(sourceDirectory);
    if(sourceDirectory[length-1]!='\\' && sourceDirectory[length-1]!='/') {sourceDirectory[length]='\\';sourceDirectory[length+1]=0;}
    std::strcpy(destinationDirectory,destination);length=std::strlen(destinationDirectory);
    if(destinationDirectory[length-1]!='\\' && destinationDirectory[length-1]!='/') {destinationDirectory[length]='\\';destinationDirectory[length+1]=0;}
    Create_Path_Prefixes_PB(destinationDirectory);
    std::strcpy(sourcePath,sourceDirectory);std::strcat(sourcePath,"*");std::strcat(sourcePath,sourceExtension?sourceExtension:".*");
    WIN32_FIND_DATAA data;
    const auto handle=(*reimpl::at<decltype(&FindFirstFileA)>(reimpl::Import::KERNEL32_FindFirstFileA))(sourcePath,&data);
    if(handle==INVALID_HANDLE_VALUE) return;
    auto* files=static_cast<game_stl::Vector<game_stl::String>*>(output);
    do {
        std::strcpy(sourcePath,sourceDirectory);std::strcat(sourcePath,data.cFileName);
        if(!(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)) {
            char extension[0x100],filename[0x110];
            foundation::Split_Path(data.cFileName,static_cast<char*>(nullptr),static_cast<char*>(nullptr),filename,extension);
            std::strcpy(destinationPath,destinationDirectory);std::strcat(destinationPath,filename);
            std::strcat(destinationPath,destinationExtension?destinationExtension:extension);
            bool newer;
            {
                FileClass input(sourcePath);FileClass existing(destinationPath);
                if(!existing.FileClass::Open(FILE_ACCESS_READ,false)) newer=true;
                else {
                    newer=false;
                    if(input.FileClass::Open(FILE_ACCESS_READ,false)) {
                        const auto existingTime=existing.FileClass::Get_Date_Time();
                        const auto sourceTime=input.FileClass::Get_Date_Time();newer=existingTime<sourceTime;
                        input.FileClass::Close();
                    }
                    existing.FileClass::Close();
                }
            }
            if(newer) {
                game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
                Assign_String_TA(&name,sourcePath,std::strlen(sourcePath));
                if(files->Last==files->End) {Insert_String_Move_Reallocate_TD(files,files->Last,&name);game_stl::Tidy(&name);}
                else {*files->Last=name;++files->Last;}
            }
        }
    } while((*reimpl::at<decltype(&FindNextFileA)>(reimpl::Import::KERNEL32_FindNextFileA))(handle,&data));
    (*reimpl::at<decltype(&FindClose)>(reimpl::Import::KERNEL32_FindClose))(handle);
}
REIMPL_REPLACE(0x1401bc070,leaf::Collect_Newer_Source_Files_TT);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/statics/static_templates.hpp"
namespace {
// Modifier map and temporary reduction tree, established by 14055a010/140536330.
struct Modifier_Node_TT { Modifier_Node_TT* Next; Modifier_Node_TT* Prev; std::uint64_t Key; std::uint8_t Value[0x10]; };
static_assert(offsetof(Modifier_Node_TT,Key)==0x10);
static_assert(offsetof(Modifier_Node_TT,Value)==0x18);
struct Modifier_Bucket_TT { Modifier_Node_TT* First; Modifier_Node_TT* Last; };
struct Modifier_Map_TT { std::uint8_t Prefix[8]; Modifier_Node_TT* Head; std::uint64_t Size; Modifier_Bucket_TT* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Modifier_Map_TT,Head)==8);
static_assert(offsetof(Modifier_Map_TT,Buckets)==0x18);
static_assert(offsetof(Modifier_Map_TT,Mask)==0x30);
struct Modifier_Owner_TT { std::uint8_t Pad[0x48]; Modifier_Map_TT Modifiers; };
static_assert(offsetof(Modifier_Owner_TT,Modifiers)==0x48);
struct Owner_Id_TT { std::uint32_t Unknown; std::int32_t Id; };
static_assert(offsetof(Owner_Id_TT,Id)==4);
struct Reduction_Record_TT { float Value; std::uint8_t Pad[0x2c]; };
struct Reduction_Node_TT { Reduction_Node_TT* Left; Reduction_Node_TT* Parent; Reduction_Node_TT* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1A[0xe]; game_stl::Vector<Reduction_Record_TT> Values; };
static_assert(offsetof(Reduction_Node_TT,Nil)==0x19);
static_assert(offsetof(Reduction_Node_TT,Values)==0x28);
static_assert(sizeof(Reduction_Node_TT)==0x40);
struct Reduction_TT { Reduction_Node_TT* Head; std::uint64_t Size; float Minimum; float Maximum; std::uint8_t HasMinimum; std::uint8_t HasMaximum; };
static_assert(offsetof(Reduction_TT,Minimum)==0x10);
static_assert(offsetof(Reduction_TT,Maximum)==0x14);
static_assert(offsetof(Reduction_TT,HasMinimum)==0x18);
static_assert(offsetof(Reduction_TT,HasMaximum)==0x19);
}
namespace leaf {
float Reduce_Key_Modifiers_TT(void* self,void* object,std::uint64_t key) {
    void* ownerValues=nullptr;
    if(object) {
        auto* id=static_cast<Owner_Id_TT*>(Get_Cached_Owner_Value_KR(object));
        if(void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id->Id)) {
            ownerValues=Find_First_U64_Value_Slot_CV(owner,key);
            if(ownerValues) Remove_Expired_Key_Records_KS(ownerValues);
        }
    }
    auto& map=static_cast<Modifier_Owner_TT*>(self)->Modifiers;
    void* ownValues=nullptr;
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    const auto raw=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
    const auto hash=raw<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(raw)+0x7fffffffU):raw;
    auto& bucket=map.Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map.Mask];
    auto* found=bucket.Last;
    if(found!=map.Head) {
        while(key<found->Key) { if(found==bucket.First) {found=map.Head;break;} found=found->Prev; }
        if(found!=map.Head && key<=found->Key) {
            ownValues=found->Value;
            Remove_Expired_Key_Records_KS(ownValues);
            if(Tree_All_Pairs_Equal_Entry(ownValues)==true) {
                ownValues=nullptr;Erase_Tree_Value_KT(&map,&key);
            }
        }
    }
    // Expiration and erasure above are observable. With neither map left
    // the empty reduction contributes exactly zero, without a tree allocation.
    if (!ownerValues && !ownValues) return 1.0f;
    engine::modifiers::Float_Reduction_Owner reduction;
    if(ownerValues) Merge_Key_Record_Maps_TO(&reduction.Value,ownerValues);
    if(ownValues) Merge_Key_Record_Maps_TO(&reduction.Value,ownValues);
    return 1.0f-engine::modifiers::Sum_Maxima(&reduction.Value);
}
REIMPL_REPLACE(0x14055a010,leaf::Reduce_Key_Modifiers_TT);
}

#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include <xmmintrin.h>


#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
namespace {
// Object positions and complete-linkage cluster bounds (14029cfc0).
struct Cluster_Object_TT { std::uint8_t Pad[0x78]; float X; float Y; };
static_assert(offsetof(Cluster_Object_TT,X)==0x78);
static_assert(offsetof(Cluster_Object_TT,Y)==0x7c);
struct Cluster_TT { game_stl::Vector<Cluster_Object_TT*> Members; float MinX; float MinY; float MaxX; float MaxY; };
static_assert(offsetof(Cluster_TT,MinX)==0x18);
static_assert(offsetof(Cluster_TT,MinY)==0x1c);
static_assert(offsetof(Cluster_TT,MaxX)==0x20);
static_assert(offsetof(Cluster_TT,MaxY)==0x24);
static_assert(sizeof(Cluster_TT)==0x28);
void Add_Cluster_Member_TT(Cluster_TT* cluster,Cluster_Object_TT* object) {
    const float x=object->X,y=object->Y;
    if(cluster->Members.Last==cluster->Members.First) {cluster->MaxX=x;cluster->MinX=x;cluster->MinY=y;cluster->MaxY=y;}
    else {if(x<cluster->MinX) cluster->MinX=x;if(x>cluster->MaxX) cluster->MaxX=x;if(y<cluster->MinY) cluster->MinY=y;if(y>cluster->MaxY) cluster->MaxY=y;}
    if(cluster->Members.Last==cluster->Members.End) leaf::Insert_Qword_Vector_TB(&cluster->Members,cluster->Members.Last,reinterpret_cast<const std::uint64_t*>(&object));
    else *cluster->Members.Last++=object;
}
float Sse_Min_TT(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float Sse_Max_TT(float a,float b) {return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
void Cluster_Nearby_Objects_TT(void*,void* input,float limit,void* output) {
    auto* source=static_cast<DynamicVectorClass<Cluster_Object_TT*>*>(input);
    auto* clusters=static_cast<DynamicVectorClass<Cluster_TT*>*>(output);
    for(std::int32_t i=0;i<source->ActiveCount;++i) {
        auto* cluster=static_cast<Cluster_TT*>(game_stl::Game_New(0x28));
        if(cluster) cluster->Members={nullptr,nullptr,nullptr};
        Add_Cluster_Member_TT(cluster,source->Vector[i]);
        const auto capacity=clusters->VectorMax;
        if(clusters->ActiveCount>=capacity) Resize_Pointer_Vector_BV(clusters,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
        clusters->Vector[clusters->ActiveCount]=cluster;++clusters->ActiveCount;
    }
    for(;;) {
        Cluster_TT* bestA=nullptr;Cluster_TT* bestB=nullptr;std::int32_t bestIndex=-1;
        float closest=(1000000.0f);
        for(std::int32_t i=0;i<clusters->ActiveCount;++i) {
            auto* a=clusters->Vector[i];
            for(std::int32_t j=i+1;j<clusters->ActiveCount;++j) {
                auto* b=clusters->Vector[j];
                float distance=Sse_Max_TT(a->MaxX,b->MaxX)-Sse_Min_TT(a->MinX,b->MinX);
                if(!(distance>limit)) {
                    distance=Sse_Max_TT(a->MaxY,b->MaxY)-Sse_Min_TT(a->MinY,b->MinY);
                    if(!(distance>limit)) {
                        float sum=0;bool tooFar=false;
                        for(std::int32_t ai=0;ai<static_cast<std::int32_t>(a->Members.Last-a->Members.First);++ai) {
                            const float ax=a->Members.First[ai]->X,ay=a->Members.First[ai]->Y;
                            for(std::int32_t bi=0;bi<static_cast<std::int32_t>(b->Members.Last-b->Members.First);++bi) {
                                const float dx=b->Members.First[bi]->X-ax,dy=b->Members.First[bi]->Y-ay;
                                distance=foundation::Square_Root(dy*dy+dx*dx);
                                if(distance>limit) {tooFar=true;break;}
                                sum+=distance;
                            }
                            if(tooFar) break;
                        }
                        if(!tooFar) {
                            const auto n=static_cast<std::uint32_t>(b->Members.Last-b->Members.First)*static_cast<std::uint32_t>(a->Members.Last-a->Members.First);
                            distance=sum/static_cast<float>(static_cast<std::int32_t>(n));
                        }
                    }
                }
                if(distance<closest && distance<limit) {bestA=a;bestB=b;bestIndex=j;closest=distance;}
            }
        }
        if(!bestA) return;
        for(std::int32_t i=0;i<static_cast<std::int32_t>(bestB->Members.Last-bestB->Members.First);++i) Add_Cluster_Member_TT(bestA,bestB->Members.First[i]);
        if(bestB->Members.First) {
            game_stl::Deallocate_Bytes(bestB->Members.First,static_cast<std::uint64_t>(bestB->Members.End-bestB->Members.First)*8);
            bestB->Members={nullptr,nullptr,nullptr};
        }
        game_stl::Game_Delete(bestB,0x28);
        if(bestIndex>=0 && bestIndex<clusters->ActiveCount) {
            const auto tail=clusters->ActiveCount-bestIndex-1;
            if(tail) {
                if(clusters->IsAllocated) reimpl::call<void>(0x14076bd80,clusters->Vector+bestIndex,clusters->Vector+bestIndex+1,static_cast<std::uint64_t>(tail)*8);
                else for(std::int32_t k=0;k<tail;++k) clusters->Vector[bestIndex+k]=clusters->Vector[bestIndex+k+1];
            }
            --clusters->ActiveCount;
        }
    }
}
REIMPL_REPLACE(0x14029cfc0,leaf::Cluster_Nearby_Objects_TT);
}

#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
namespace {
// GUI texture component fields used by 140352d80.
struct Quad_Definition_TT { std::uint8_t Pad[0x398]; float Scale; std::uint8_t Pad39C[0x46]; std::uint8_t Flags; };
static_assert(offsetof(Quad_Definition_TT,Scale)==0x398);
static_assert(offsetof(Quad_Definition_TT,Flags)==0x3e2);
struct Quad_Component_TT { void** Vtable; std::uint8_t Pad08[0x68]; float Color[4]; Quad_Definition_TT* Definition; std::uint8_t Pad88[0x40]; char TextureName[0x80]; std::uint8_t Texture[0x50]; std::uint8_t PreviousStyle[0xa0]; float Blend; std::uint8_t Pad23C[0x34]; std::uint8_t Flags; std::uint8_t TextureFlags; };
static_assert(offsetof(Quad_Component_TT,Color)==0x70);
static_assert(offsetof(Quad_Component_TT,Definition)==0x80);
static_assert(offsetof(Quad_Component_TT,TextureName)==0xc8);
static_assert(offsetof(Quad_Component_TT,Texture)==0x148);
static_assert(offsetof(Quad_Component_TT,PreviousStyle)==0x198);
static_assert(offsetof(Quad_Component_TT,Blend)==0x238);
static_assert(offsetof(Quad_Component_TT,Flags)==0x270);
static_assert(offsetof(Quad_Component_TT,TextureFlags)==0x271);
}
namespace leaf {
bool Set_Component_Texture_TT(void* self,const char* name,const float* color) {
    auto* component=static_cast<Quad_Component_TT*>(self);
    struct Text {game_stl::String Value{};Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} pending;
    auto& text=pending.Value;bool prefixed=false;
    if(!name){if(!component->TextureName[0])return false;}
    else {
        Assign_String_TA(&text,name,std::strlen(name));
        auto& prefix=engine::ui::Component_Texture_Prefix();
        if(prefix.Size){
            if(0x7fffffffffffffffULL-prefix.Size<text.Size)Throw_Vector_Too_Long_RW();
            Text joined;auto& full=joined.Value;
            const auto length=prefix.Size+text.Size;
            if(length>15){auto capacity=length|15ULL;if(capacity<22)capacity=22;auto* incoming=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));full.Pointer=incoming;full.Capacity=capacity;}
            auto* data=const_cast<char*>(full.c_str());std::memcpy(data,prefix.c_str(),prefix.Size);std::memcpy(data+prefix.Size,text.c_str(),text.Size);data[length]=0;full.Size=length;
            std::uint32_t a,b,c,d;
            if(Find_Name_Values_KQ(atlas::Command_Bar_As<void>(),full.c_str(),&a,&b,&c,&d)){prefixed=true;Assign_String_TA(&text,full.c_str(),full.Size);}
        }
        if(text.Size>=sizeof(component->TextureName))throw std::length_error("Component texture name exceeds native storage");
        if(std::strcmp(component->TextureName,text.c_str())==0)return true;
    }
    using Reset=void(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t);
    reinterpret_cast<Reset*>(component->Vtable)[34](self,0,0,0);
    const auto flags=component->Flags;
    const auto textureFlags=static_cast<std::uint8_t>((component->TextureFlags&0xfeU)|static_cast<unsigned>(prefixed));
    auto nextFlags=static_cast<std::uint8_t>((((flags*2)^flags)&2)^flags);
    bool found=prefixed;
    if(!found){std::uint32_t a,b,c,d;found=Find_Name_Values_KQ(atlas::Command_Bar_As<void>(),text.c_str(),&a,&b,&c,&d);}
    nextFlags=static_cast<std::uint8_t>(found?nextFlags|1:nextFlags&0xfe);
    if(component->Definition && (component->Definition->Flags&0x10) && (nextFlags&2)){Copy_Component_Style_OQ(component->PreviousStyle,component->Texture);component->Blend=0.1f;}
    const float scale=component->Definition?component->Definition->Scale:1.0f;
    Set_Quad_Texture_KY(component->Texture,text.c_str(),color?color:component->Color,scale);
    // Only completed setup may take the unchanged-name shortcut on a retry.
    component->TextureFlags=textureFlags;component->Flags=nextFlags;
    std::memcpy(component->TextureName,text.c_str(),text.Size+1);return found;
}
REIMPL_REPLACE(0x140352d80,leaf::Set_Component_Texture_TT);
}

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
namespace {
struct Packet_Ref_TT { void** Vtable; };
struct Connection_Packet_TT { std::uint8_t Stream[0x60]; Packet_Ref_TT Ref; std::uint8_t Pad68[0x10]; std::int32_t Kind; std::uint8_t Pad7C[0x1c]; std::uint64_t Address; };
static_assert(offsetof(Connection_Packet_TT,Ref)==0x60);
static_assert(offsetof(Connection_Packet_TT,Kind)==0x78);
static_assert(offsetof(Connection_Packet_TT,Address)==0x98);
struct Connection_List_Node_TT { Connection_List_Node_TT* Next; Connection_List_Node_TT* Prev; Connection_Packet_TT* Value; };
static_assert(offsetof(Connection_List_Node_TT,Value)==0x10);
using Connection_Accept_TT=bool(*)(const void*,const char*,void*);
// ConnectionClass::Formatted_Packet_Callback, member offsets from 14020a290.
struct Connection_TT { std::int32_t State; std::uint8_t Pad04[4]; const char* Payload; char* Name; std::uint8_t Pad18[8]; void* Sequencer; void* Peer; std::uint8_t Pad30[0x10]; std::uint64_t Address; Connection_List_Node_TT* Head; std::uint64_t Size; Connection_Accept_TT Accept; void* Context; CRITICAL_SECTION Lock; };
static_assert(offsetof(Connection_TT,Payload)==8);
static_assert(offsetof(Connection_TT,Name)==0x10);
static_assert(offsetof(Connection_TT,Sequencer)==0x20);
static_assert(offsetof(Connection_TT,Peer)==0x28);
static_assert(offsetof(Connection_TT,Address)==0x40);
static_assert(offsetof(Connection_TT,Head)==0x48);
static_assert(offsetof(Connection_TT,Size)==0x50);
static_assert(offsetof(Connection_TT,Accept)==0x58);
static_assert(offsetof(Connection_TT,Context)==0x60);
static_assert(offsetof(Connection_TT,Lock)==0x68);



}
namespace leaf {

// Entry implemented by game/net/connection.cpp.
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct Selection_Message_TT { std::uint8_t Pad[0xa8]; std::int32_t Id; };
static_assert(offsetof(Selection_Message_TT,Id)==0xa8);
struct Selection_Owner_TT { std::uint8_t Pad[0x68]; void* Faction; std::uint8_t Pad70[0x330]; void* Groups; };
static_assert(offsetof(Selection_Owner_TT,Faction)==0x68);
static_assert(offsetof(Selection_Owner_TT,Groups)==0x3a0);
struct Mode_Manager_TT { void** Vtable; std::uint8_t Pad[0x10]; void* Mode; };
static_assert(offsetof(Mode_Manager_TT,Mode)==0x18);
struct Selection_Position_TT { std::uint8_t Pad[0x78]; float X; float Y; };
static_assert(offsetof(Selection_Position_TT,X)==0x78);
static_assert(offsetof(Selection_Position_TT,Y)==0x7c);
struct Pair_Float_TT { float X;float Y; };
}
namespace leaf {
void Select_Production_Group_TT(void*,void* message) {
    if(!message) return;
    const auto id=static_cast<Selection_Message_TT*>(message)->Id;
    if(static_cast<std::uint32_t>(id-0x1d5)>9) return;
    auto* owner=static_cast<Selection_Owner_TT*>(Current_Pointer(::players::Primary_Field<void>()));
    if(!owner || !owner->Faction || !owner->Groups) return;
    const auto group=id>0x1d9?0x1da:0x1d5;
    const auto type=reimpl::original<std::uint64_t(*)(void*,std::int32_t,std::int32_t)>(0x140497580)(owner->Groups,id<=0x1d9?3:2,id-group);
    if(!type) return;
    const auto count=static_cast<std::int32_t>(tiny::Get_Dword_Field<0x38>(foundation::Type_Directory_Field<void,0x0>()));
    for(std::int32_t i=0;i<count;++i) {
        void* objectType=statics::Pointer_Element_Or_Null<0x30>(foundation::Type_Directory_Field<std::uint8_t,0x0>(),i);
        if(!objectType) continue;
        const auto options=static_cast<std::int32_t>(Production_Option_Count_BW(objectType,owner->Faction));
        bool match=false;
        for(std::int32_t j=0;j<options;++j) if(reinterpret_cast<std::uint64_t>(Production_Option_At_BW(objectType,owner->Faction,j))==type) {match=true;break;}
        if(!match) continue;
        auto* mode=*engine::modes::Manager_Field<Mode_Manager_TT*,0x38>();
        auto* source=static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(mode->Mode,objectType,nullptr));
        if(!source || source->ActiveCount<1 || !source->VectorMax) return;
        const auto capacity=source->VectorMax;const bool heap=source->IsAllocated!=0;
        void** objects;
        if(heap) objects=static_cast<void**>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,static_cast<std::int64_t>(capacity)*8));
        else objects=reimpl::call<void**>(0x140769c9c,static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8);
        auto active=source->ActiveCount;
        for(std::int32_t j=0;j<active;++j) {objects[j]=source->Vector[j];active=source->ActiveCount;}
        while(active && !Child_Id_Lookup_Then_Flag_Clear(objects[0],owner,0)) {
            if(active>0) {
                const auto tail=active-1;
                if(tail) {if(heap) reimpl::call<void>(0x14076bd80,objects,objects+1,static_cast<std::int64_t>(tail)*8);else for(std::int32_t j=0;j<tail;++j) objects[j]=objects[j+1];}
                --active;
            }
        }
        if(active>0 && (mode=*engine::modes::Manager_Field<Mode_Manager_TT*,0x38>())!=nullptr) {
            auto* object=static_cast<Selection_Position_TT*>(objects[0]);
            // Signature from call site 140320117, mode slot 61: rcx only, rax read.
            using View=void*(*)(void*);void* view=reinterpret_cast<View*>(mode->Vtable)[61](mode);
            if(view) {Pair_Float_TT point{object->X,object->Y};reimpl::original<void(*)(void*,const Pair_Float_TT*)>(0x1402d03d0)(view,&point);}
            DynamicVectorClass<void*> selected;
            selected.VTable=reimpl::at<void>(0x140800488);selected.Vector=nullptr;
            selected.VectorMax=0;selected.IsAllocated=0;
            selected.Vector=reimpl::call<void**>(0x140769c9c,std::uint64_t{0x50});selected.VectorMax=10;selected.ActiveCount=0;
            selected.Vector[0]=object;++selected.ActiveCount;
            void* event=game_stl::Game_New(0x248);if(event) event=Construct_Select_Event_TA(event);
            Collect_Unique_Object_Ids(event,&selected);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
            // Signature from call site 1403201d0: rcx=&selected, edx=0.
            using Notify=void(*)(void*,std::uint32_t);if(auto notify=*engine::simulation::Auto_Resolve_Field<Notify,0x20>()) notify(&selected,0);
            selected.VTable=reimpl::at<void>(0x140800488);
            if(selected.Vector) {if(selected.IsAllocated) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,selected.Vector);else game_stl::Game_Delete(selected.Vector,0);}
        } else if(active<1 && !objects) return;
        if(heap) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,objects);
        else game_stl::Game_Delete(objects,0);
        return;
    }
}
REIMPL_REPLACE(0x14031fea0,leaf::Select_Production_Group_TT);
}

#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
namespace {
// Formation movement state, established by 14040f1a0 and its record helpers.
struct Vec3_TT {float X;float Y;float Z;};
struct Signal_Source_TT {std::uint8_t Pad[0x38];std::uint8_t Signals[1];};
static_assert(offsetof(Signal_Source_TT,Signals)==0x38);
struct Movement_Record_TT {Vec3_TT Position;std::uint8_t Pad0C[0x18];std::int32_t Kind;Signal_Source_TT* Source;std::uint8_t Pad30[0x38];};
static_assert(offsetof(Movement_Record_TT,Kind)==0x24);
static_assert(offsetof(Movement_Record_TT,Source)==0x28);
static_assert(sizeof(Movement_Record_TT)==0x68);
struct Path_Point_TT {Vec3_TT Position;std::uint8_t Pad[0x28];};
static_assert(sizeof(Path_Point_TT)==0x34);
struct Formation_Definition_TT {std::uint8_t Pad[0x114];float Forward;float Side;};
static_assert(offsetof(Formation_Definition_TT,Forward)==0x114);
static_assert(offsetof(Formation_Definition_TT,Side)==0x118);
struct Formation_Object_TT {std::uint8_t Pad[0x78];Vec3_TT Position;std::uint8_t Pad84[0x24];Formation_Definition_TT* Definition;};
static_assert(offsetof(Formation_Object_TT,Position)==0x78);
static_assert(offsetof(Formation_Object_TT,Definition)==0xa8);
struct Formation_State_TT {std::uint8_t Pad[0x10];game_stl::Vector<Formation_Object_TT*> Objects;std::uint8_t Pad28[0x40];game_stl::Vector<Path_Point_TT> Path;std::uint8_t Pad80[0x78];game_stl::Vector<Movement_Record_TT> Records;std::uint8_t Pad110[0xc0];std::int32_t Mode;std::uint8_t Pad1D4[0x48];float Timer;std::uint8_t Pad220[0x20];std::uint8_t Flag;};
static_assert(offsetof(Formation_State_TT,Objects)==0x10);
static_assert(offsetof(Formation_State_TT,Path)==0x68);
static_assert(offsetof(Formation_State_TT,Records)==0xf8);
static_assert(offsetof(Formation_State_TT,Mode)==0x1d0);
static_assert(offsetof(Formation_State_TT,Timer)==0x21c);
static_assert(offsetof(Formation_State_TT,Flag)==0x240);
void* Ensure_Signal_Dispatcher_TT() {
    void* instance=engine::signals::Get_Dispatcher();
    return instance;
}
}
namespace leaf {
void Copy_Formation_Movement_TT(void* self,const void* source) {
    if(!source) return;
    auto* state=static_cast<Formation_State_TT*>(self);auto* other=static_cast<const Formation_State_TT*>(source);
    Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(Ensure_Signal_Dispatcher_TT()),self);
    auto& records=state->Records;
    if(&records!=&other->Records) Assign_Record104_Vector_SP(&records,other->Records.First,other->Records.Last);
    const auto count=static_cast<std::int32_t>(records.Last-records.First);
    auto recordAt=[&](std::uint64_t index) {return index<static_cast<std::uint64_t>(records.Last-records.First)?records.First+index:static_cast<Movement_Record_TT*>(foundation::Movement_Order_Fallback());};
    if(count) for(std::uint64_t i=0;i<static_cast<std::uint32_t>(count);++i) {
        auto* record=recordAt(i);
        if(record->Source) {
            auto* signals=record->Source->Signals;
            Attach_Signal_If_Present_QP(Ensure_Signal_Dispatcher_TT(),signals,self,0x10);
            signals=record->Source?record->Source->Signals:nullptr;
            Attach_Signal_If_Present_QP(Ensure_Signal_Dispatcher_TT(),signals,self,0x1a);
            signals=record->Source?record->Source->Signals:nullptr;
            Attach_Signal_If_Present_QP(Ensure_Signal_Dispatcher_TT(),signals,self,0x2e);
        }
    }
    state->Mode=0;state->Timer=-1.0f;state->Flag=other->Flag;
    const auto objects=state->Objects.Last-state->Objects.First;
    if(static_cast<std::int32_t>(objects)!=1) return;
    auto* object=objects?state->Objects.First[0]:nullptr;
    if(other->Mode==3 && static_cast<std::int32_t>(records.Last-records.First)) {
        auto* record=recordAt(0);if(record->Kind!=1) return;record->Position=object->Position;return;
    }
    const float side=object->Definition->Side,forward=object->Definition->Forward;
    float dx=0,dy=0;
    const auto pathCount=static_cast<std::uint32_t>(other->Path.Last-other->Path.First);
    if(pathCount>1) {
        auto* previous=static_cast<Path_Point_TT*>(Get_Entry_Clamped(const_cast<game_stl::Vector<Path_Point_TT>*>(&other->Path),pathCount-2));
        auto* last=static_cast<Path_Point_TT*>(Get_Entry_Clamped(const_cast<game_stl::Vector<Path_Point_TT>*>(&other->Path),pathCount-1));
        dy=last->Position.Y-previous->Position.Y;dx=last->Position.X-previous->Position.X;
        const float length=foundation::Square_Root(dy*dy+dx*dx);
        if(static_cast<double>(length)>0.0) {const float inverse=(1.0f)/length;dy=inverse*dy;dx=inverse*dx;}
    }
    const float offsetY=forward*dy+side*dx,offsetX=side*(-dy)+forward*dx;
    if(count) for(std::uint64_t i=0;i<static_cast<std::uint32_t>(count);++i) {
        auto* record=recordAt(i);if(record->Kind==1) {
            Vec3_TT point;Clamp_Position_To_Mode_PT(record,reinterpret_cast<float*>(&point),object);
            record->Position.Z=point.Z+0.0f;record->Position.Y=point.Y+offsetY;record->Position.X=point.X+offsetX;
        }
    }
}
REIMPL_REPLACE(0x14040f1a0,leaf::Copy_Formation_Movement_TT);
}

#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/foundation/identity_map.hpp"
#include <intrin.h>
namespace {
struct Thread_Epoch_TT {std::uint8_t Pad[0xd4];std::int32_t Epoch;};
static_assert(offsetof(Thread_Epoch_TT,Epoch)==0xd4);
Thread_Epoch_TT* Game_Thread_Epoch_TT() {
    auto** storage=reinterpret_cast<Thread_Epoch_TT**>(__readgsqword(0x58));
    return storage[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
}
void Ensure_Static_TT(Thread_Epoch_TT* thread,std::uintptr_t guardAddress,std::uintptr_t exitAddress) {
    auto* guard=reimpl::at<std::int32_t>(guardAddress);
    if(*guard>thread->Epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(exitAddress));reimpl::call<void>(0x140769ff4,guard);}
    }
}
template<class T> struct Travel_Matrix_TT {std::uint32_t Width;std::uint32_t Height;T* Data;};
static_assert(offsetof(Travel_Matrix_TT<double>,Data)==8);
template<class T> void Clear_Travel_Matrix_TT(Travel_Matrix_TT<T>& matrix) noexcept {
    if(matrix.Data)game_stl::Game_Delete(matrix.Data,0);
    matrix={};
}
struct Travel_Matrices_TT {
    Travel_Matrix_TT<double> Costs{},Distances{};Travel_Matrix_TT<std::uint32_t> Hops{};
    ~Travel_Matrices_TT(){Clear_Travel_Matrix_TT(Costs);Clear_Travel_Matrix_TT(Distances);Clear_Travel_Matrix_TT(Hops);}
};
Travel_Matrices_TT native_travel_matrices;
struct Travel_Connection_TT { std::uint8_t Pad[0x10]; std::uint32_t Target; std::uint8_t Tail[0xc]; };
static_assert(sizeof(Travel_Connection_TT)==0x20);
struct Travel_Id_TT {
    std::uint8_t Pad[0x58]; Travel_Connection_TT* Links; std::int32_t Link_Count;
    std::uint8_t Pad64[0x354-0x64]; std::uint32_t Id;
};
static_assert(offsetof(Travel_Id_TT,Id)==0x354 && offsetof(Travel_Id_TT,Link_Count)==0x60);
struct Travel_Planet_TT {
    std::uint8_t Pad[0x50]; std::uint32_t Object_Id; std::uint8_t Pad54[0x24];
    float Position[3]; std::uint8_t Pad84[0x34]; Travel_Id_TT* Type;
};
static_assert(offsetof(Travel_Planet_TT,Type)==0xb8 && offsetof(Travel_Planet_TT,Position)==0x78);

bool Snapshot_Travel_TT(engine::ai::Travel_Inputs& key, DynamicVectorClass<void*>* list, void* owner) {
    key.Begin(list->ActiveCount,*engine::config::Game_Constants_Field<float,0x108>(),
              *engine::config::Game_Constants_Field<float,0x10c>());
    for(int i=0;i<list->ActiveCount;++i) {
        auto* p=static_cast<Travel_Planet_TT*>(list->Vector[i]);
        auto* data=p->Type;
        if(!data || data->Link_Count<0 || data->Link_Count>list->ActiveCount ||
           key.words.size()>32768) return false;
        // Same planetary behavior and owner getter as Planet_Travel_Distance_PG.
        using Query=void*(*)(void*,int);
        using Record=void*(*)(void*);
        auto* behavior=(*reinterpret_cast<Query**>(p))[2](p,3);
        auto* record=(*static_cast<Record**>(behavior))[19](behavior);
        if(record!=reinterpret_cast<std::uint8_t*>(data)+0x68) return false;
        key.Planet(p->Object_Id,data->Id,p->Position,
                   leaf::Flag_Clear_And_Value_Positive_Entry(record,owner),data->Link_Count);
        for(int j=0;j<data->Link_Count;++j) key.Connection(data->Links[j].Target);
    }
    return true;
}
struct Travel_Node_TT {Travel_Node_TT* Next;Travel_Node_TT* Prev;std::uint32_t Id;std::uint32_t Index;};
static_assert(offsetof(Travel_Node_TT,Id)==0x10);
static_assert(offsetof(Travel_Node_TT,Index)==0x14);
struct Travel_Weights_TT {std::uint8_t Pad[8];Travel_Node_TT* Head;std::uint8_t Pad10[0x30];foundation::IdentityMap Weights;std::int32_t Owner;std::uint8_t Symmetric;};
static_assert(offsetof(Travel_Weights_TT,Head)==8);
static_assert(offsetof(Travel_Weights_TT,Weights)==0x40);
static_assert(offsetof(Travel_Weights_TT,Owner)==0x80);
static_assert(offsetof(Travel_Weights_TT,Symmetric)==0x84);
struct Travel_Index_TT {std::uint32_t Id;std::uint32_t Index;};
struct Travel_Weight_TT {std::uint32_t Id;std::uint32_t Padding;double Weight;};
static_assert(offsetof(Travel_Weight_TT,Weight)==8);
template<class T> void Resize_Travel_Matrix_TT(Travel_Matrix_TT<T>* matrix,std::uint32_t side,std::uint32_t cells) {
    if(cells==matrix->Width*matrix->Height) return;
    auto* replacement=static_cast<T*>(game_stl::Game_New(static_cast<std::uint64_t>(cells)*sizeof(T)));
    auto* previous=matrix->Data;matrix->Width=side;matrix->Height=side;matrix->Data=replacement;
    if(previous)game_stl::Game_Delete(previous,0);
}
}
namespace leaf {
void Rebuild_Planet_Travel_Weights_TT(void* self) {
    auto* weights=static_cast<Travel_Weights_TT*>(self);
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),weights->Owner);if(!owner) return;
    auto* child=static_cast<Mode_Manager_TT*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));if(!child) return;
    std::uint8_t pointStorage[16];std::memset(pointStorage,0,12);
    void* input=Filter_Objects_KX(child->Mode,3,-1,-1,reinterpret_cast<const float*>(pointStorage),0.0f,INT32_MAX,-1);if(!input) return;
    // Recreate both native maps on a hit: a fresh reader can have the same
    // numeric galaxy and entirely different map storage and node lifetimes.
    auto& cache=engine::ai::Travel_Weights();
    auto* list=static_cast<DynamicVectorClass<void*>*>(input);
    auto* entry=cache.Select(weights->Owner,weights->Symmetric!=0,list->ActiveCount);
    if(entry) {
        try {
            if(!Snapshot_Travel_TT(cache.scratch,list,owner)) entry=nullptr;
        } catch(const std::bad_alloc&) {entry=nullptr;}
    }
    const bool match=entry && entry->Matches(cache.scratch);
    engine::verbose::Log("AI travel","player=%d symmetric=%u planets=%d hit=%u",weights->Owner,unsigned(weights->Symmetric),list->ActiveCount,unsigned(match));
    if(match && !cache.audit) {
        ++cache.reused;
        Clear_Identity_Map_Node18(self);
        for(std::uint32_t i=0;i<entry->ids.size();++i) {
            Travel_Index_TT value{entry->ids[i],i};
            std::uint8_t out[16];Insert_Integer_Dword_QK(self,out,&value);
        }
        foundation::clear_identity_map(&weights->Weights);
        for(auto* node=weights->Head->Next;node!=weights->Head;node=node->Next) {
            Travel_Weight_TT value{node->Id,0,entry->weights[node->Index]};
            std::uint8_t out[16];Insert_Integer_Pointer_QJ(&weights->Weights,out,&value);
        }
        return;
    }
    ++cache.calculated;
    game_stl::Vector<Travel_Planet_TT*> planets{};
    engine::ai::Travel_Pairs pairs;
    // On an audit hit compare with the original two passes and serial hop walk.
    const bool captured=!match && pairs.Capture(list->Vector,list->ActiveCount,[&](void* a,void* b) {
        return Planet_Travel_Distance_PG(self,a,b,owner);
    });
    if (captured) {
        if (pairs.size) {
            planets.First=static_cast<Travel_Planet_TT**>(game_stl::Allocate_Bytes(pairs.size*sizeof(void*)));
            planets.Last=planets.End=planets.First+pairs.size;
            for(unsigned i=0;i<pairs.size;++i)
                planets.First[i]=static_cast<Travel_Planet_TT*>(list->Vector[pairs.Index(i)]);
        }
    } else Collect_Planets_With_Travel_Pairs_TO(self,input,&planets);
    auto* first=planets.First;const auto count=static_cast<std::uint32_t>(planets.Last-first);
    auto* costs=&native_travel_matrices.Costs;auto* distances=&native_travel_matrices.Distances;auto* hops=&native_travel_matrices.Hops;
    const std::uint32_t cells=count*count;
    if(cells) {Resize_Travel_Matrix_TT(costs,count,cells);Resize_Travel_Matrix_TT(distances,count,cells);Resize_Travel_Matrix_TT(hops,count,cells);}
    Clear_Identity_Map_Node18(self);
    for(std::uint32_t i=0;i<count;++i) {
        auto* from=first[i];
        for(std::uint32_t j=0;j<count;++j) {
            const double cost=j<i && weights->Symmetric?costs->Data[costs->Width*i+j]:
                captured ? pairs.Cost(i,j) : Planet_Travel_Distance_PG(self,from,first[j],owner);
            const auto index=costs->Width*j+i;
            if(cost==0.0) {costs->Data[index]=0.0;hops->Data[hops->Width*j+i]=UINT32_MAX;}
            else if(cost<0.0) {costs->Data[index]=-1.0;hops->Data[hops->Width*j+i]=UINT32_MAX;}
            else {costs->Data[index]=cost;hops->Data[hops->Width*j+i]=i;}
        }
        Travel_Index_TT value{from->Type->Id,i};std::uint8_t out[16];Insert_Integer_Dword_QK(self,out,&value);
        first=planets.First;
    }
    if(Compute_All_Pairs_Paths_OL(costs,distances,hops)) {
        foundation::clear_identity_map(&weights->Weights);
        std::vector<std::uint32_t> usage(count);
        engine::ai::Count_Travel_Usage(hops->Data,count,weights->Symmetric!=0,usage.data(),match ? 0 : 2);
        std::uint32_t maximum=0;for(std::uint32_t i=0;i<count;++i) if(usage[i]>maximum) maximum=usage[i];
        for(auto* node=weights->Head->Next;node!=weights->Head;node=node->Next) {
            Travel_Weight_TT value;value.Id=node->Id;value.Weight=maximum?static_cast<double>(usage[node->Index])/static_cast<double>(maximum):0.0;
            std::uint8_t out[16];Insert_Integer_Pointer_QJ(&weights->Weights,out,&value);
        }
        if(match) {
            if(entry->ids.size()!=count) throw std::runtime_error("Travel cache count mismatch");
            for(std::uint32_t i=0;i<count;++i) {
                const auto score=maximum?static_cast<double>(usage[i])/maximum:0.0;
                if(entry->ids[i]!=first[i]->Type->Id || entry->weights[i]!=score)
                    throw std::runtime_error("Travel cache result mismatch");
            }
            ++cache.verified;
        }
        if(entry && !match) {
            // Publish the key only after both outputs are complete.
            entry->inputs.words.clear();
            try {
                entry->ids.resize(count);
                entry->weights.resize(count);
                for(std::uint32_t i=0;i<count;++i) {
                    entry->ids[i]=first[i]->Type->Id;
                    entry->weights[i]=maximum?static_cast<double>(usage[i])/maximum:0.0;
                }
                entry->inputs.words.swap(cache.scratch.words);
            } catch(const std::bad_alloc&) {}
        }
    }
    if(planets.First) game_stl::Deallocate_Bytes(planets.First,static_cast<std::uint64_t>(planets.End-planets.First)*8);
}
REIMPL_REPLACE(0x140662c90,leaf::Rebuild_Planet_Travel_Weights_TT);
}

#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/foundation/hash_map_layout.hpp"
namespace {
struct Force_Key_TT {std::uint32_t First;std::uint32_t Second;};
struct Force_Count_TT {std::int32_t Index;std::int32_t Count;};
using Force_Map_TT=foundation::HashMapLayout<Force_Key_TT,Force_Count_TT>;
static_assert(sizeof(Force_Map_TT::Node)==0x20);
struct Player_Force_Record_TT {Force_Key_TT Key;std::uint32_t Unknown;std::int32_t Count;};
static_assert(offsetof(Player_Force_Record_TT,Count)==0xc);
static_assert(sizeof(Player_Force_Record_TT)==0x10);
struct Player_Forces_TT {std::uint8_t Pad[0x140];game_stl::Vector<Player_Force_Record_TT> Forces;};
static_assert(offsetof(Player_Forces_TT,Forces)==0x140);
std::int32_t Force_Player_Count_TT() {return leaf::Count_Players_In_Game_SV(engine::net::Broadcaster_Field<void>(0x0),engine::net::Broadcaster_Field<void>(0x38));}
}
namespace leaf {
void* Collect_Common_Force_Indices_TT() {
    Ensure_Static_TT(Game_Thread_Epoch_TT(),0x140a61f58,0x1407e9160);
    auto* indices=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140a61f40);
    if(indices->Last!=indices->First) indices->Last=indices->First;
    if(!*reimpl::at<std::uint8_t>(0x140a61f29)) return indices;
    auto* first=static_cast<Player_Forces_TT*>(Find_Player_In_Game_SK(engine::net::Broadcaster_Field<void>(0x0),engine::net::Broadcaster_Field<void>(0x38),0));
    if(!first) return indices;
    Force_Map_TT map;
    *reinterpret_cast<std::uint16_t*>(&map)=0;map.Size=0;
    map.Head=static_cast<Force_Map_TT::Node*>(game_stl::Game_New(0x20));map.Head->Next=map.Head;map.Head->Prev=map.Head;
    map.BucketsBegin=nullptr;map.BucketsEnd=nullptr;map.BucketsCapacity=nullptr;map.MaxLoadFactor=::engine::constants::Scalar_One;map.Mask=7;map.MaxIndex=8;
    Assign_Qword_Storage_KO(&map.BucketsBegin,16,reinterpret_cast<std::uint64_t>(map.Head));
    for(std::int32_t i=0;i<static_cast<std::int32_t>(first->Forces.Last-first->Forces.First);++i) {
        const auto players=Force_Player_Count_TT();
        if(first->Forces.First[i].Count==players) {
            const auto key=first->Forces.First[i].Key;
            const auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x140055600)(&engine::saves::Metadata(),static_cast<std::int32_t>(key.First),static_cast<std::int32_t>(key.Second));
            if(index!=-1) {
                const auto current=first->Forces.First[i].Key;std::uint8_t output[16];
                auto* result=static_cast<Force_Map_TT::Node**>(Insert_Pair_Pointer_LQ(&map,output,&current));(*result)->Value.Index=index;(*result)->Value.Count=1;
            }
        }
    }
    for(std::int32_t player=1;player<Force_Player_Count_TT();++player) {
        auto* forces=static_cast<Player_Forces_TT*>(Find_Player_In_Game_SK(engine::net::Broadcaster_Field<void>(0x0),engine::net::Broadcaster_Field<void>(0x38),player));
        for(std::int32_t i=0;i<static_cast<std::int32_t>(forces->Forces.Last-forces->Forces.First);++i) {
            const auto key=forces->Forces.First[i].Key;
            const auto bucket=(((static_cast<std::uint64_t>(key.First)^0xdeadbeefULL)+(static_cast<std::uint64_t>(key.Second)^0xdeadbeefULL))&map.Mask)*2;
            auto* node=map.BucketsBegin[bucket+1];
            if(node!=map.Head) for(;;) {
                if(key.First>=node->Key.First) {
                    if(key.First!=node->Key.First) break;
                    if(key.Second>=node->Key.Second) {if(key.Second==node->Key.Second && node!=map.Head) ++node->Value.Count;break;}
                }
                if(node==map.BucketsBegin[bucket]) break;node=node->Prev;
            }
        }
    }
    for(auto* node=map.Head->Next;node!=map.Head;node=node->Next) {
        if(node->Value.Count==Force_Player_Count_TT()) {
            const auto index=static_cast<std::uint32_t>(node->Value.Index);
            if(indices->Last==indices->End) Insert_Dword_Reallocate_TA(indices,indices->Last,&index);else *indices->Last++=index;
        }
    }
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&map));return indices;
}
REIMPL_REPLACE(0x1400ba4d0,leaf::Collect_Common_Force_Indices_TT);
}

#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
namespace {
struct Auto_Resolve_Ids_TT {std::uint32_t Unknown;std::int32_t Invader;std::int32_t Defender;};
static_assert(offsetof(Auto_Resolve_Ids_TT,Invader)==4);
static_assert(offsetof(Auto_Resolve_Ids_TT,Defender)==8);
struct Auto_Resolve_Player_TT {std::uint8_t Pad[0x68];void* Color;};
static_assert(offsetof(Auto_Resolve_Player_TT,Color)==0x68);
struct Auto_Resolve_Entry_TT {std::uint8_t Pad[0x140];std::uint8_t Display[1];};
static_assert(offsetof(Auto_Resolve_Entry_TT,Display)==0x140);
void Fixed_UI_Name_TT(game_stl::String* text,std::uintptr_t address,std::uint64_t size,std::uint64_t capacity) {
    text->Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));text->Size=size;text->Capacity=capacity;
    std::memcpy(text->Pointer,reimpl::at<const char>(address),size+1);
}
void* Auto_Resolve_Manager_TT() {return *engine::simulation::Auto_Resolve_Field<void*,0x0>();}
std::int32_t Auto_Resolve_Int_TT(void* object,std::size_t slot) {
    // Signatures from 1400843f6/440e/4421/487c/48d6/496f:
    // rcx=manager, no other argument defined; eax consumed, slots 28/25/24.
    using Fn=std::int32_t(*)(void*);return (*static_cast<Fn**>(object))[slot](object);
}
void* Auto_Resolve_Item_TT(void* object,std::size_t slot,std::int32_t owner) {
    // Signature from 14008447f/456a: rcx=manager, edx=owner, rax consumed.
    using Fn=void*(*)(void*,std::int32_t);return (*static_cast<Fn**>(object))[slot](object,owner);
}
void* Auto_Resolve_Display_TT(void* object) {
    // Signature from 140084491/457c/4664, slot 29: rcx=item;
    // rdx is the vtable-address scratch, rax is consumed.
    using Fn=void*(*)(void*);return (*static_cast<Fn**>(object))[29](object);
}
}
namespace leaf {
// Callback stored at 140b15610; indirect caller 1402b9fbd ignores rax after the void registry update.
void Refresh_Auto_Resolve_Forces_TT() {
    auto dialog=[] {return engine::ui::Land_Auto_Resolve().Dialog;};
    constexpr std::uintptr_t names[2]={0x1408047e0,0x140804800};
    if(!*reimpl::at<std::uint8_t>(0x140a10fec)) for(std::uint32_t side=0;side<2;++side) {
        game_stl::String key;Fixed_UI_Name_TT(&key,names[side],side?24:25,31);
        auto count=static_cast<std::int32_t>(engine::ui::Named_Listbox_Row_Count(engine::ui::Primary_GUI_Field<void,0>(),dialog(),reinterpret_cast<const std::string*>(&key)));
        game_stl::Tidy(&key);
        while(--count>=0) {
            Fixed_UI_Name_TT(&key,names[side],side?24:25,31);
            engine::ui::Remove_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),dialog(),reinterpret_cast<const std::string*>(&key),static_cast<std::uint32_t>(count),0);
            game_stl::Tidy(&key);
        }
    }
    auto* mode=*engine::modes::Manager_Field<Mode_Manager_TT*,0x38>();
    auto* ids=static_cast<Auto_Resolve_Ids_TT*>(Get_Item_470_If_Count_Positive_Entry(mode->Mode));
    auto* defender=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),ids->Defender);
    auto* invader=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),ids->Invader);
    if(defender && invader && (Current_Pointer(::players::Primary_Field<void>())==defender || Current_Pointer(::players::Primary_Field<void>())==invader) && Auto_Resolve_Int_TT(Auto_Resolve_Manager_TT(),28)) {
        std::int32_t player=Auto_Resolve_Int_TT(Auto_Resolve_Manager_TT(),25);
        const auto invadingPlayer=Auto_Resolve_Int_TT(Auto_Resolve_Manager_TT(),24);
        for(std::uint32_t side=0;side<2;++side) {
            auto* owner=static_cast<Auto_Resolve_Player_TT*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
            if(owner->Color) {
                float color[4];Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(owner->Color,0)));
                std::uint32_t row=0;
                auto add=[&](void* item) {
                    if(!item) return;
                    auto* display=static_cast<Auto_Resolve_Entry_TT*>(Auto_Resolve_Display_TT(item));if(!display) return;
                    game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
                    const char* name=reimpl::at<const char>(names[side]);Assign_String_TA(&key,name,std::strlen(name));
                    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),dialog(),reinterpret_cast<const std::string*>(&key),display->Display,row,color,color,0,0,0,0);
                    ++row;game_stl::Tidy(&key);
                };
                add(Auto_Resolve_Item_TT(Auto_Resolve_Manager_TT(),13,player));
                add(Auto_Resolve_Item_TT(Auto_Resolve_Manager_TT(),11,player));
                for(std::int32_t i=0;;++i) {
                    void* manager=Auto_Resolve_Manager_TT();
                    // Signature from call site 140084650, slot 15:
                    // rcx=manager, edx=player, r8d=index, rax consumed.
                    using Item=void*(*)(void*,std::int32_t,std::int32_t);
                    void* item=(*static_cast<Item**>(manager))[15](manager,player,i);if(!item) break;add(item);
                }
                tiny::Do_Nothing();
            }
            player=invadingPlayer;
        }
        for(std::uint32_t side=0;side<2;++side) {
            game_stl::String key;Fixed_UI_Name_TT(&key,names[side],side?24:25,31);
            statics::Dialog_Control_Action<0x1401ce3e0>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),dialog(),reinterpret_cast<const std::string*>(&key));game_stl::Tidy(&key);
        }
    }
    if(Auto_Resolve_Int_TT(Auto_Resolve_Manager_TT(),28)) for(std::uint32_t side=0;side<2;++side) {
        game_stl::String key;
        if(!side) Fixed_UI_Name_TT(&key,0x140804820,34,47);
        else {key.Pointer=nullptr;key.Size=0;key.Capacity=15;Assign_String_TA(&key,"IDC_AUTO_RESOLVE_PROGRESS_INVADER",33);}
        void* manager=Auto_Resolve_Manager_TT();void** table=*static_cast<void***>(manager);
        using Id=std::int32_t(*)(void*);const auto player=reinterpret_cast<Id>(table[side?24:25])(manager);
        manager=Auto_Resolve_Manager_TT();
        // Signature from call site 1400848e5/497e, slot 20:
        // rcx=manager, edx=player, xmm0 consumed as float; reuse saved vtable.
        using Progress=float(*)(void*,std::int32_t);const float progress=reinterpret_cast<Progress>(table[20])(manager,player);
        engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),dialog(),reinterpret_cast<const std::string*>(&key),progress);
        game_stl::Tidy(&key);
    }
    Set_Registry_Value_And_Scaled(reimpl::at<void>(0x140a61c20),::engine::constants::Scalar_One);
}
REIMPL_REPLACE(0x1400840b0,leaf::Refresh_Auto_Resolve_Forces_TT);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
namespace {
// GameObjectClass movement fields, as loaded by 140505fe0.
struct Preview_Motion_TT {std::uint8_t Pad[0xec];float Speed;std::uint8_t PadF0[0x19c];bool Exhausted;};
static_assert(offsetof(Preview_Motion_TT,Speed)==0xec);
static_assert(offsetof(Preview_Motion_TT,Exhausted)==0x28c);
struct Preview_Object_TT {void* Vtable;std::uint8_t Pad08[0x70];Vec3_TT Position;Vec3_TT Euler;std::uint8_t Pad90[0x18];Preview_Motion_TT* Motion;std::uint8_t PadB0[0x1e8];void* SpeedService;};
static_assert(offsetof(Preview_Object_TT,Position)==0x78);
static_assert(offsetof(Preview_Object_TT,Euler)==0x84);
static_assert(offsetof(Preview_Object_TT,Motion)==0xa8);
static_assert(offsetof(Preview_Object_TT,SpeedService)==0x298);
struct Preview_Path_TT {std::uint8_t Pad[0x18];game_stl::Vector<Path_Point_TT> Points;std::uint8_t Pad30[0x30];std::uint32_t Index;std::uint8_t Pad64[9];std::uint8_t Enabled;};
static_assert(offsetof(Preview_Path_TT,Points)==0x18);
static_assert(offsetof(Preview_Path_TT,Index)==0x60);
static_assert(offsetof(Preview_Path_TT,Enabled)==0x6d);
struct Preview_Limit_TT {float Unknown;float Scale;};
static_assert(offsetof(Preview_Limit_TT,Scale)==4);
std::uint32_t Float_Bits_TT(float value) {std::uint32_t bits;std::memcpy(&bits,&value,4);return bits;}
float Abs_Float_TT(float value) {auto bits=Float_Bits_TT(value)&0x7fffffffU;std::memcpy(&value,&bits,4);return value;}
float Preview_Sin_TT(float value) {return (Float_Bits_TT(value)&0x7f800000U)>0x1d000000U?foundation::Sine(value):value;}
float Preview_Cos_TT(float value) {return (Float_Bits_TT(value)&0x7f800000U)>0x1d000000U?foundation::Cosine(value):1.0f;}
void Preview_Record_TT(void* output,const Vec3_TT* position) {
    Vec3_TT zero{};leaf_h::Record52 storage;
    auto* record=leaf_h::Construct_Record52(&storage,reinterpret_cast<const std::uint32_t*>(position),reinterpret_cast<const std::uint32_t*>(&zero));
    auto* vector=static_cast<game_stl::Vector<Path_Point_TT>*>(output);
    if(vector->Last==vector->End) leaf::Insert_Record52_SZ(output,vector->Last,record);
    else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(vector->Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(record));++vector->Last;}
}
}
namespace leaf {
void Build_Movement_Preview_TT(void* self,void* output,float time) {
    reimpl::original<void(*)(void*)>(0x14054e720)(output);
    if(!self) return;
    auto* object=static_cast<Preview_Object_TT*>(self);
    Preview_Record_TT(output,&object->Position);
    // Signature from call site 140506080, GameObject slot 2:
    // rcx=self, edx=1; rax is the movement interface.
    using GetInterface=void*(*)(void*,std::uint32_t);
    void* interface=(*static_cast<GetInterface**>(self))[2](self,1);
    if(!interface) return;
    auto* motion=object->Motion;if(!motion) return;
    // Signature from call site 1405060b2, interface slot 53:
    // only rcx is defined, al is tested.
    using Enabled=bool(*)(void*);
    if(!(*static_cast<Enabled**>(interface))[53](interface)) return;
    auto append=[&](const Vec3_TT* value) {reimpl::original<void(*)(void*,const std::uint32_t*)>(0x14040ed70)(output,reinterpret_cast<const std::uint32_t*>(value));};
    float speed=motion->Speed;
    if(speed==0.0f) {append(&object->Position);return;}
    const float rate=Scaled_Field_38C_By_Mode(object->SpeedService);
    const float maxSpeed=collision::Collision_Type_Speed(object->SpeedService,self);
    // Signature from call sites 140506135/140506d6c, slots 91/92:
    // rcx=interface only; xmm0 is consumed as float.
    using Scalar=float(*)(void*);
    const float acceleration=(*static_cast<Scalar**>(interface))[91](interface);
    if(time==0.0f) time=reimpl::original<float(*)(GameObjectClass*)>(0x1403972a0)(static_cast<GameObjectClass*>(self));
    const float distanceLimit=Sse_Max_TT(*engine::config::Game_Constants_Field<float,0x1498>(),static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*time*maxSpeed);
    auto* path=static_cast<Preview_Path_TT*>(collision::Collision_Last_Ticket(motion));
    if(!path || !path->Enabled) {
        const float deceleration=(*static_cast<Scalar**>(interface))[92](interface);
        if(deceleration==0.0f) {append(&object->Position);return;}
        const float stopping=speed*speed/(deceleration*2.0f);
        auto* future=static_cast<Vec3_TT*>(Predict_Position_RM(self,1.0f));
        Vec3_TT delta{future->X-object->Position.X,future->Y-object->Position.Y,0.0f};Normalize_Vector3_Fast_BP(&delta);
        delta={delta.X*stopping+object->Position.X,delta.Y*stopping+object->Position.Y,delta.Z*stopping+object->Position.Z};
        Preview_Record_TT(output,&delta);return;
    }
    auto pathCount=[](Preview_Path_TT* p) {return static_cast<std::uint32_t>(p->Points.Last-p->Points.First);};
    if(pathCount(path)<=1) {append(&object->Position);return;}
    const float radiansPerDegree=((0x1.921fb6p+1f)*2.0f)/360.0f;
    const float degreesPerRadian=360.0f/((0x1.921fb6p+1f)*2.0f);
    float angularStep=rate;
    const float candidate=reimpl::call<float>(0x1407823c8,*engine::config::Game_Constants_Field<float,0x14d4>())*degreesPerRadian*0.5f;
    if(candidate>rate) angularStep=reimpl::call<float>(0x1407823c8,*engine::config::Game_Constants_Field<float,0x14d4>())*degreesPerRadian*0.5f;
    Vec3_TT position=object->Position,euler=object->Euler;
    std::uint32_t index=path->Index,maxIndex=pathCount(path)-2;
    float plane[4];Path_Bisector_OF(path,plane,index);
    float travelled=0.0f;bool unrestricted=false;
    const float radians=euler.Z*radiansPerDegree;
    const bool initialTrig=static_cast<std::uint8_t>(Float_Bits_TT(radians)>>23)>0x3a;
    const float initialSin=initialTrig?foundation::Sine(radians):radians;
    Vec3_TT direction{initialTrig?foundation::Cosine(radians):1.0f,initialSin,0.0f};
    engine::modes::Collision_Scratch<Vec3_TT> scratch;
    auto* points=&scratch.Values;
    auto push=[&] {if(points->Last==points->End) Insert_Triple_Vector_TB(points,points->Last,&position);else *points->Last++=position;};
    push();
    while(distanceLimit>travelled) {
        // Signature from call site 14050646d, interface slot 62:
        // rcx=interface, rdx=12-byte result, r8=path, r9d=index;
        // stack: position, euler, byte 0, byte 1; rax points to Vec3.
        using Target=Vec3_TT*(*)(void*,Vec3_TT*,Preview_Path_TT*,std::uint32_t,const Vec3_TT*,const Vec3_TT*,std::uint8_t,std::uint8_t);
        Vec3_TT targetStorage;Vec3_TT target=*(*static_cast<Target**>(interface))[62](interface,&targetStorage,path,index,&position,&euler,0,1);
        if(target.X==1e18f && target.Y==1e18f && target.Z==1e18f) target=euler;
        Vec3_TT difference;
        auto* diff=Subtract_Euler_Once_CE(reinterpret_cast<const float*>(&target),reinterpret_cast<float*>(&difference),reinterpret_cast<const float*>(&euler));
        const float angle=Abs_Float_TT(::Wrap_Degrees_180(diff[2]));
        const float targetRadians=target.Z*radiansPerDegree;
        const float targetSin=Preview_Sin_TT(targetRadians),targetCos=Preview_Cos_TT(targetRadians);
        float currentMax;
        if(rate>angle) {unrestricted=true;currentMax=collision::Collision_Type_Speed(object->SpeedService,self);}
        else if(unrestricted) currentMax=collision::Collision_Type_Speed(object->SpeedService,self);
        else {
            currentMax=collision::Collision_Type_Speed(object->SpeedService,self);
            auto* limit=static_cast<Preview_Limit_TT*>(Gated_Pointer_Element_QF(path,index));currentMax*=limit->Scale;
            if(!(currentMax>speed)) speed=currentMax;
        }
        float segment[4];Get_Path_Segment_Delta(path,index,segment);
        // Signature from call site 140506590, interface slot 81:
        // rcx=interface, rdx=12-byte result, r8=euler, r9=16-byte segment.
        using Delta=void(*)(void*,Vec3_TT*,const Vec3_TT*,const float*);
        Vec3_TT delta;(*static_cast<Delta**>(interface))[81](interface,&delta,&euler,segment);
        if(!(angle>angularStep)) {
            euler=target;
            float step=-(plane[3]*(position.Y-plane[1])+plane[2]*(position.X-plane[0]));
            step=0.1f>step?0.1f:Sse_Min_TT(*engine::config::Game_Constants_Field<float,0x14d8>(),step);
            travelled+=step;
            position={position.X+delta.X*step,position.Y+delta.Y*step,position.Z+delta.Z*step};
            if(currentMax>speed) {
                if(step>(currentMax*currentMax-speed*speed)/(acceleration*2.0f)) speed=currentMax;
                else speed=foundation::Square_Root(acceleration*2.0f*step+speed*speed);
            }
        } else {
            const float radius=speed/(radiansPerDegree*rate);
            float duration=Sse_Min_TT((angularStep/rate)*speed,distanceLimit)/speed;
            duration=Sse_Min_TT(duration,static_cast<float>(foundation::Absolute(static_cast<double>(angle)))/rate);
            float turn=duration*rate;
            if(direction.X*targetSin-direction.Y*targetCos<0.0f) turn=-turn;
            float half=turn*0.5f*radiansPerDegree;
            const float cosine=Preview_Cos_TT(half),sine=Preview_Sin_TT(half);
            direction={direction.X*cosine-direction.Y*sine,direction.X*sine+direction.Y*cosine,0.0f};
            const float chord=radius*2.0f*Abs_Float_TT(Preview_Sin_TT(turn*0.5f*radiansPerDegree));
            position={position.X+delta.X*chord,position.Y+delta.Y*chord,position.Z+delta.Z*chord};
            half=turn*0.5f*radiansPerDegree;
            const float cosine2=Preview_Cos_TT(half),sine2=Preview_Sin_TT(half);
            direction={direction.X*cosine2-direction.Y*sine2,direction.X*sine2+direction.Y*cosine2,0.0f};
            Vec3_TT zero{},converted;euler=*static_cast<Vec3_TT*>(Direction_To_Euler_BV(&converted,&zero,&direction));
            const float next=duration*acceleration+speed;speed=0.0f>next?0.0f:Sse_Min_TT(currentMax,next);
        }
        push();
        while(!(-0.001>static_cast<double>(plane[2]*(position.X-plane[0])+plane[3]*(position.Y-plane[1])))) {
            if(index<maxIndex) ++index;
            else {
                auto* next=static_cast<Preview_Path_TT*>(reimpl::original<void*(*)(void*)>(0x140556960)(motion));
                if(path==next) path=nullptr;
                else path=static_cast<Preview_Path_TT*>(reimpl::original<void*(*)(void*)>(0x140556960)(motion));
                maxIndex=path && pathCount(path)>1?pathCount(path)-2:0;index=0;
            }
            if(!path) goto simulationEnd;
            float nextPlane[4];auto* result=Path_Bisector_OF(path,nextPlane,index);std::memcpy(plane,result,sizeof(plane));unrestricted=false;
        }
    }
simulationEnd:
    motion->Exhausted=path==nullptr;
    auto* begin=points->First;auto* end=points->Last;auto count=static_cast<std::uint64_t>(end-begin);
    if(count-1>1) {
        std::uint32_t start=1;std::uint64_t candidateIndex;
        do {
            const auto base=static_cast<std::uint64_t>(start-1);
            Vec3_TT normal{begin[start].X-begin[base].X,begin[start].Y-begin[base].Y,begin[start].Z-begin[base].Z};Normalize_Vector3_Fast_BP(&normal);
            const float threshold=*engine::config::Game_Constants_Field<float,0x14d4>();candidateIndex=static_cast<std::uint32_t>(start+1);
            if(candidateIndex<count) {
                const Vec3_TT origin=begin[base];
                do {
                    Vec3_TT vector{begin[candidateIndex].X-origin.X,begin[candidateIndex].Y-origin.Y,begin[candidateIndex].Z-origin.Z};Normalize_Vector3_Fast_BP(&vector);
                    if(threshold>vector.Y*normal.Y+vector.X*normal.X+vector.Z*normal.Z) {
                        Preview_Record_TT(output,&begin[static_cast<std::uint32_t>(candidateIndex)-1]);start=static_cast<std::uint32_t>(candidateIndex);begin=points->First;end=points->Last;break;
                    }
                    candidateIndex=static_cast<std::uint32_t>(candidateIndex)+1U;
                } while(candidateIndex<count);
            }
            count=static_cast<std::uint64_t>(end-begin);
        } while(candidateIndex<count && start<count-1);
    }
    if(end!=begin) append(end-1);
}
REIMPL_REPLACE(0x140505fe0,leaf::Build_Movement_Preview_TT);
}

namespace engine::ai {
void Clear_Travel_Costs() noexcept{::Clear_Travel_Matrix_TT(::native_travel_matrices.Costs);}
void Clear_Travel_Distances() noexcept{::Clear_Travel_Matrix_TT(::native_travel_matrices.Distances);}
void Clear_Travel_Hops() noexcept{::Clear_Travel_Matrix_TT(::native_travel_matrices.Hops);}
}
