#include "game/events/special_ability_event.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/resources.hpp"
// Ready-retry leaf_qe. Local layouts follow the assigned routines' disassembly.
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/events/event.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Original names unknown: list of enabled story plots at owner+0x68.
struct Plot { std::uint8_t Pad[0x660]; std::uint8_t Enabled; };
FIELD(Plot,Enabled,0x660);
struct PlotNode { PlotNode* Next; std::uint8_t Pad[0x10]; Plot* Value; };
FIELD(PlotNode,Next,0); FIELD(PlotNode,Value,0x18);
struct PlotOwner { std::uint8_t Pad[0x68]; PlotNode* Head; };
FIELD(PlotOwner,Head,0x68);
// RetreatCoordinatorClass, RTTI 14085ee30 / 14085eeb8; vectors at 30 and 48.
struct Retreat { void* Vtable; void* RefVtable; std::uint8_t Pad[0x20]; std::uint8_t Objects[0x18]; std::uint8_t Targets[0x18]; };
FIELD(Retreat,Vtable,0); FIELD(Retreat,RefVtable,8); FIELD(Retreat,Objects,0x30); FIELD(Retreat,Targets,0x48);
// GalacticCameraClass, RTTI 1408678a8. Unaligned pair at 4c is two floats.
struct Camera { void* Vtable; std::uint64_t State[7]; float Scale; std::uint32_t State44; std::uint8_t Flag; std::uint8_t Pad49[3]; float Pair[2]; std::uint8_t Pad54[4]; std::uint64_t State58; std::uint32_t State60; };
FIELD(Camera,Vtable,0); FIELD(Camera,State,8); FIELD(Camera,Scale,0x40); FIELD(Camera,State44,0x44); FIELD(Camera,Flag,0x48); FIELD(Camera,Pair,0x4c); FIELD(Camera,State58,0x58); FIELD(Camera,State60,0x60);
// Original name unknown; teardown fields from 140448dc0.
struct ResetOwner { std::uint8_t Pad0[0x40]; std::uint8_t Ready; std::uint8_t Pad41; std::uint8_t Flag42; std::uint8_t Pad43[0x2d]; std::uint8_t Flag70; std::uint8_t Pad71[3]; float Time; std::uint8_t Pad78[0x48]; std::uint8_t Storage[0x18]; std::uint64_t StateD8; std::uint8_t PadE0[0xf0]; std::uint8_t Flag1D0; std::uint8_t Pad1D1[0x4f]; std::uint64_t State220[4]; std::uint8_t Pad240[0x59]; std::uint8_t Flag299,Flag29A; };
FIELD(ResetOwner,Ready,0x40); FIELD(ResetOwner,Flag42,0x42); FIELD(ResetOwner,Flag70,0x70); FIELD(ResetOwner,Time,0x74); FIELD(ResetOwner,Storage,0xc0); FIELD(ResetOwner,StateD8,0xd8); FIELD(ResetOwner,Flag1D0,0x1d0); FIELD(ResetOwner,State220,0x220); FIELD(ResetOwner,Flag299,0x299); FIELD(ResetOwner,Flag29A,0x29a);
// Hash-map header, shared by manager constructors; sentinel allocation varies.
struct Hash { std::uint16_t Flags; std::uint8_t Pad2[2]; float Load; game_stl::ListNode* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask,MaxIndex; };
FIELD(Hash,Flags,0); FIELD(Hash,Load,4); FIELD(Hash,Head,8); FIELD(Hash,Size,0x10); FIELD(Hash,Buckets,0x18); FIELD(Hash,Mask,0x30); FIELD(Hash,MaxIndex,0x38);
static_assert(sizeof(Hash)==0x40);
// TheMovementClassManagerClass / TheAIPlayerTypeManagerClass RTTI as below.
struct Manager { void* Vtable; Hash Map; };
FIELD(Manager,Vtable,0); FIELD(Manager,Map,8);
void InitHash(Hash* h,std::uint64_t nodeBytes,bool wordFlags) {
    if(wordFlags) h->Flags=0; else *reinterpret_cast<std::uint8_t*>(&h->Flags)=0;
    h->Load=0; h->Head=nullptr; h->Size=0;
    auto* n=static_cast<game_stl::ListNode*>(game_stl::Game_New(nodeBytes));
    n->Next=n; n->Prev=n; h->Head=n;
    h->Buckets.First=nullptr; h->Buckets.Last=nullptr; h->Buckets.End=nullptr;
    h->Mask=7; h->MaxIndex=8; h->Load=1.0f;
    try{leaf::Assign_Qword_Storage_KO(&h->Buckets,16,reinterpret_cast<std::uint64_t>(h->Head));}
    catch(...){game_stl::Free_Storage(&h->Buckets);game_stl::Game_Delete(n,nodeBytes);h->Head=nullptr;throw;}
}
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Key; };
FIELD(TreeNode,Left,0); FIELD(TreeNode,Parent,8); FIELD(TreeNode,Right,0x10); FIELD(TreeNode,Nil,0x19); FIELD(TreeNode,Key,0x20);
struct OwnedString { char* Text; std::uint64_t Tag; };
FIELD(OwnedString,Text,0); FIELD(OwnedString,Tag,8);
// Destructor's base is DynamicVectorClass; string at 20, owned block at 18.
struct StringOwner { std::uint8_t Base[0x18]; void* Block; game_stl::String Text; };
FIELD(StringOwner,Block,0x18); FIELD(StringOwner,Text,0x20);
// AIPerceptionSystemClass, RTTI 140879610; base context passed in RDX.
struct Perception { std::uint8_t Base[0x38]; Hash FirstMap; Hash SecondMap; game_stl::Vector<void*> Objects; };
FIELD(Perception,FirstMap,0x38); FIELD(Perception,SecondMap,0x78); FIELD(Perception,Objects,0xb8);
struct Indexed { std::uint8_t Pad[0x48]; std::int32_t Index; };
FIELD(Indexed,Index,0x48);
struct Record32 { std::uint8_t Value[0x20]; };
struct IndexTable { Record32* First; Record32* Last; };
FIELD(IndexTable,First,0); FIELD(IndexTable,Last,8);
struct StringMember { void* Owned; std::uint64_t Tag; game_stl::String Text; };
FIELD(StringMember,Owned,0); FIELD(StringMember,Text,0x10);
struct StringInt { game_stl::String Text; std::uint32_t Value; };
FIELD(StringInt,Text,0); FIELD(StringInt,Value,0x20);
struct StringNode { game_stl::ListNode Links; StringInt Value; };
FIELD(StringNode,Links,0); FIELD(StringNode,Value,0x10); static_assert(sizeof(StringNode)==0x38);
#undef FIELD
}
namespace leaf {
bool Check_Enabled_Plots_QE(void* self,void* a,void* b) {
    auto* s=static_cast<PlotOwner*>(self);
    for(auto* n=s->Head->Next;n!=s->Head;n=n->Next) if(n->Value->Enabled && StoryPlot_Check_Enter_Events_OV(n->Value,a,b)==true) return true;
    return false;
}
REIMPL_REPLACE(0x140326ab0,leaf::Check_Enabled_Plots_QE);
void* RetreatCoordinator_Destroy_QE(void* self) {
    return engine::modes::Destroy_Retreat(self);
}
REIMPL_REPLACE(0x14033fa20,leaf::RetreatCoordinator_Destroy_QE);
void* RetreatCoordinator_Delete_QE(void* self,std::uint32_t flags) {
    RetreatCoordinator_Destroy_QE(self); if(flags&1) game_stl::Game_Delete(self,0x88); return self;
}
REIMPL_REPLACE(0x14033fab0,leaf::RetreatCoordinator_Delete_QE);
// Callback in data table 140a1b5a8. The recovered timer operation returns void.
void Toggle_Mode_Interface_Timer_QE() {
    const auto mode=*engine::ui::Command_Bar_At<std::int32_t,0x140b2a07c>();
    if(mode==2 || (mode==3 && Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))) Toggle_Interface_Timer(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140346b50,leaf::Toggle_Mode_Interface_Timer_QE);
extern "C" void* Owned_Named_Method_140346b50() noexcept {return reinterpret_cast<void*>(&leaf::Toggle_Mode_Interface_Timer_QE);}
void* GalacticCamera_Construct_QE(void* self) {
    auto* s=static_cast<Camera*>(self); s->Vtable=engine::graphics::Galactic_Camera_Table();
    s->State[1]=0; s->State[0]=0; for(int i=2;i<7;++i) s->State[i]=0;
    s->Scale=1.0f; s->State44=0; s->Flag=0; s->Pair[0]=0; s->Pair[1]=0; s->State58=0; s->State60=0;
    try{GalacticCameraClass_Reset_NP(s);}catch(...){engine::graphics::Replace_Galactic_Camera_Reference(reinterpret_cast<engine::graphics::Galactic_Camera_State*>(self)->Camera,nullptr);throw;}return self;
}
REIMPL_REPLACE(0x1403c2b20,leaf::GalacticCamera_Construct_QE);
// Native tutorial lifetime/dispatch: game/story/tutorial_state.cpp.
void* Movement_Manager_Construct_QE(void* self) {
    return foundation::Construct_Movement_Class_Manager(self);
}
REIMPL_REPLACE(0x140477900,leaf::Movement_Manager_Construct_QE);
void Erase_Registered_Name_QE(const char* text) {
    engine::story::Erase_Dialog(text);
}

REIMPL_REPLACE(0x14047ee20,leaf::Erase_Registered_Name_QE);
void Destroy_Owned_Block_And_String_QE(void* self) { engine::modes::Destroy_Vote_Resources(self); }
void* SpecialAbilityEvent_Construct_QE(void* self) {
    return ::new (self) SpecialAbilityEventClass;
}
REIMPL_REPLACE(0x1404b4210,leaf::SpecialAbilityEvent_Construct_QE);
void* Copy_Registered_String_QE(void* self,const void* source) {
    return foundation::Copy_Name_Reference(self,source);
}
REIMPL_REPLACE(0x1404c3d60,leaf::Copy_Registered_String_QE);
void Assign_Registered_String_QE(void* self,const char* text) {
    foundation::Assign_Name_Reference_Text(self,text);
}
REIMPL_REPLACE(0x1404c5400,leaf::Assign_Registered_String_QE);
void* AIPerceptionSystem_Construct_QE(void* self,void* context) {return engine::ai::Construct_Perception(self,context);}
REIMPL_REPLACE(0x1404dad80,leaf::AIPerceptionSystem_Construct_QE);
void* Guarded_Indexed_Record_QE(void* self) {
    // Former shared empty std::string; native C++ owns its initialization
    // and cleanup instead of reading the original CRT TLS epoch/atexit list.
    struct Empty_Hint_Name {game_stl::String Value;Empty_Hint_Name(){game_stl::Construct_Empty(&Value);}~Empty_Hint_Name(){game_stl::Tidy(&Value);}};
    static Empty_Hint_Name fallback;
    if(self) {
        const auto i=static_cast<Indexed*>(self)->Index; auto* t=static_cast<IndexTable*>(engine::ai::Player_Hint_Names_Vector());
        const auto count=static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(t->Last)-reinterpret_cast<std::intptr_t>(t->First))>>5);
        if(i<count) return t->First+static_cast<std::int64_t>(i);
    }
    return &fallback.Value;
}
REIMPL_REPLACE(0x1404e1fc0,leaf::Guarded_Indexed_Record_QE);
void* AIPlayerType_Manager_Construct_QE(void* self) {return engine::ai::Construct_Personality_Manager(self);}
REIMPL_REPLACE(0x1404e9940,leaf::AIPlayerType_Manager_Construct_QE);
void* Copy_Dword_Vector_QE(void* self,const void* source) {
    auto* s=static_cast<game_stl::Vector<std::uint32_t>*>(self); auto* from=static_cast<const game_stl::Vector<std::uint32_t>*>(source);
    s->First=nullptr; s->Last=nullptr; s->End=nullptr;
    auto* first=from->First; auto* last=from->Last;
    if(first!=last) {
        const auto bytes=reinterpret_cast<std::intptr_t>(last)-reinterpret_cast<std::intptr_t>(first); const auto count=bytes>>2;
        auto* out=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(self,count));
        s->First=out; s->Last=out; s->End=out+count; foundation::Move_Bytes(out,first,bytes); s->Last=out+count;
    }
    return self;
}
REIMPL_REPLACE(0x140504550,leaf::Copy_Dword_Vector_QE);
void Destroy_String_Member_QE(void* self) {
    auto* s=static_cast<StringMember*>(self); game_stl::Tidy(&s->Text); Release_Owned_Pointer_Base(&s->Owned);
}
REIMPL_REPLACE(0x140516c60,leaf::Destroy_String_Member_QE);
void* Clear_List32_QE(void* self) {
    auto* s=static_cast<game_stl::List*>(self); s->Head->Prev->Next=nullptr;
    auto* node=s->Head->Next;
    while(node) { auto* next=node->Next; game_stl::Game_Delete(node,0x20); node=next; }
    s->Head->Next=s->Head; s->Head->Prev=s->Head; s->Size=0; return s->Head;
}
REIMPL_REPLACE(0x14051f530,leaf::Clear_List32_QE);
void* Append_String_Int_List_QE(void* self,const void* value) {
    auto* s=static_cast<game_stl::List*>(self); auto* head=s->Head;
    if(s->Size==0x492492492492492ull) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
    auto* n=static_cast<StringNode*>(game_stl::Game_New(0x38)); auto* from=static_cast<const StringInt*>(value);
    void* result;try{result=Copy_String_Construct(&n->Value.Text,&from->Text);}catch(...){game_stl::Game_Delete(n,0x38);throw;} n->Value.Value=from->Value; ++s->Size;
    auto* previous=head->Prev; n->Links.Next=head; n->Links.Prev=previous; head->Prev=&n->Links; previous->Next=&n->Links; return result;
}
REIMPL_REPLACE(0x14051f610,leaf::Append_String_Int_List_QE);
void Ensure_Global_Hash_QE() {
    (void)engine::lua::Game_Object_Wrapper_Cache();
}
REIMPL_REPLACE(0x14057ad00,leaf::Ensure_Global_Hash_QE);
void* Construct_Hash38_QE(void* self) { InitHash(static_cast<Hash*>(self),0x38,true); return self; }
REIMPL_REPLACE(0x140585bf0,leaf::Construct_Hash38_QE);
void* Copy_Qword_Vector_QE(void* self,const void* source) {
    auto* s=static_cast<game_stl::Vector<std::uint64_t>*>(self); auto* from=static_cast<const game_stl::Vector<std::uint64_t>*>(source);
    s->First=nullptr; s->Last=nullptr; s->End=nullptr;
    auto* first=from->First; auto* last=from->Last;
    if(first!=last) {
        const auto count=(reinterpret_cast<std::intptr_t>(last)-reinterpret_cast<std::intptr_t>(first))>>3;
        auto* out=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,count)); s->First=out; s->Last=out; s->End=out+count;
        do { const auto v=*first++; *out++=v; } while(first!=last); s->Last=out;
    }
    return self;
}
REIMPL_REPLACE(0x140585c70,leaf::Copy_Qword_Vector_QE);
}
