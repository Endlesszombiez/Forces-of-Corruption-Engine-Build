#include "game/saves/space_visibility.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/visibility/restore.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/io/dynamic_vector.hpp"
#include <vector>
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/task_force.hpp"
#include "game/ai/free_store.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_bc/leaf_api_bc.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/ui/notifications.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/effect_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstring>
#include <intrin.h>

namespace {
// Intrusive registry nodes at 0x140a12a28; +0x18 points to the +0x10
// subobject of the owner accepted by Process_Sorted_Object_Keys_XR.
struct Registry_Node_XV { void* Previous; Registry_Node_XV* Next; void* Reserved; void* Owner_Subobject; };
static_assert(offsetof(Registry_Node_XV,Next)==8);
static_assert(offsetof(Registry_Node_XV,Owner_Subobject)==0x18);
struct Registry_Owner_XV { std::uint8_t Prefix[0x10]; std::uint8_t Subobject; };
static_assert(offsetof(Registry_Owner_XV,Subobject)==0x10);
// LuaMemberFunctionWrapper<T>, as initialized by the three constructors.
struct Lua_Member_XV {
    void* Vtable; std::uint8_t Base[0x20]; void* Method;
    std::uint32_t Adjustment; std::uint8_t Padding[4]; void* Owner; std::uint8_t Flag;
};
static_assert(offsetof(Lua_Member_XV,Method)==0x28);
static_assert(offsetof(Lua_Member_XV,Adjustment)==0x30);
static_assert(offsetof(Lua_Member_XV,Owner)==0x38);
static_assert(offsetof(Lua_Member_XV,Flag)==0x40);
static_assert(sizeof(Lua_Member_XV)==0x48);
struct Task_Force_XV {
    void* Vtable; std::uint8_t Base08[0x20]; void* Vtable28;
    std::uint8_t Base30[8]; void* Vtable38; std::uint8_t Base40[0xe0];
    void* State120; void* State128; void* State130;
};
static_assert(offsetof(Task_Force_XV,Vtable28)==0x28);
static_assert(offsetof(Task_Force_XV,Vtable38)==0x38);
static_assert(offsetof(Task_Force_XV,State120)==0x120);
static_assert(offsetof(Task_Force_XV,State128)==0x128);
static_assert(offsetof(Task_Force_XV,State130)==0x130);
struct Free_Store_XV {
    void* Vtable; std::uint8_t Base08[0x20]; void* Vtable28;
    std::uint8_t Base30[0x108]; game_stl::Vector<void*> Units;
};
static_assert(offsetof(Free_Store_XV,Vtable28)==0x28);
static_assert(offsetof(Free_Store_XV,Units)==0x138);
void Bind_Member_XV(void* owner,std::uintptr_t vtable,std::uintptr_t name,std::uintptr_t method) {
    auto* member=static_cast<Lua_Member_XV*>(game_stl::Game_New(0x48));
    if(member) {
        leaf::Construct_Lua_User_WI(member,0,0);
        reimpl::use_original_vtable(member,vtable);
        member->Owner=owner; member->Method=reimpl::at<void>(method);
        member->Adjustment=0; member->Flag=0;
        // The last dword of the copied 16-byte member pointer is padding.
    }
    leaf::Set_Named_Reference_TZ(owner,reimpl::at<const char>(name),member);
}
struct Evaluator_Node_XV { Evaluator_Node_XV* Left; Evaluator_Node_XV* Parent; Evaluator_Node_XV* Right; std::uint16_t Flags; std::uint8_t Unused[0x66]; };
static_assert(offsetof(Evaluator_Node_XV,Left)==0);
static_assert(offsetof(Evaluator_Node_XV,Parent)==8);
static_assert(offsetof(Evaluator_Node_XV,Right)==0x10);
static_assert(offsetof(Evaluator_Node_XV,Flags)==0x18);
static_assert(sizeof(Evaluator_Node_XV)==0x80);
// VisiblePerceptualEvaluatorClass<PlayerPerceptualEvaluatorClass>.
struct Visible_Evaluator_XV {
    void* Vtable; std::uint8_t Base08[0x10]; void* Vtable18;
    std::uint8_t Base20[0x68]; void* Method; std::uint32_t Adjustment;
    std::uint8_t Padding[4]; std::uint64_t Parameter;
    Evaluator_Node_XV* Head; std::uint64_t Size;
};
static_assert(offsetof(Visible_Evaluator_XV,Vtable18)==0x18);
static_assert(offsetof(Visible_Evaluator_XV,Method)==0x88);
static_assert(offsetof(Visible_Evaluator_XV,Adjustment)==0x90);
static_assert(offsetof(Visible_Evaluator_XV,Parameter)==0x98);
static_assert(offsetof(Visible_Evaluator_XV,Head)==0xa0);
static_assert(offsetof(Visible_Evaluator_XV,Size)==0xa8);
static_assert(sizeof(Visible_Evaluator_XV)==0xb0);
void Add_Player_Evaluator_XV(void* self,std::uintptr_t key,std::uintptr_t method,std::uint64_t parameter) {
    auto* e=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Player,method,static_cast<std::int32_t>(static_cast<std::uint32_t>(parameter)));
    engine::ai::Publish_New_Child_Evaluator(self,static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(key)),e);
}
}
namespace leaf {
void Issue_Global_Escort_Order_XV(void* target,std::uint8_t audio) {
    Issue_Escort_Order_XJ(engine::ui::HUD_Field<void,0x0>(),target,nullptr,audio);
}
REIMPL_REPLACE(0x140037230,leaf::Issue_Global_Escort_Order_XV);
// 0x140734770 is itself a jmp to 0x140731490; the implementation returns AL.
bool Initialize_Tactical_Evaluators_XV(void* self) { return Initialize_Tactical_Evaluators_XS(self); }
REIMPL_REPLACE(0x1406d33e0,leaf::Initialize_Tactical_Evaluators_XV);
void* Construct_Galactic_Free_Store_XV(void* self,void* owner) {
    return engine::ai::Construct_Galactic_Free_Store(self,owner);
}
REIMPL_REPLACE(0x14068eaf0,leaf::Construct_Galactic_Free_Store_XV);
void* Construct_Galactic_Task_Force_XV(void* self) {
    Construct_Task_Force_XQ(self); auto* s=static_cast<Task_Force_XV*>(self);
    engine::ai::Install_Task_Force_Tables(s,true);s->State120=nullptr;
    engine::ai::Bind_Task_Force_Member(self,"Invade",0x1406ce600);
    engine::ai::Bind_Task_Force_Member(self,"Land_Units",0x1406cec80);
    engine::ai::Bind_Task_Force_Member(self,"Launch_Units",0x1406cf070);
    engine::ai::Bind_Task_Force_Member(self,"Refit_To_Definition",0x1406cfbe0);
    engine::ai::Bind_Task_Force_Member(self,"Force_Test_Space_Conflict",0x1406cd440);
    engine::ai::Bind_Task_Force_Member(self,"Is_Raid_Capable",0x1406ceaa0);
    engine::ai::Bind_Task_Force_Member(self,"Raid",0x1406cf590);
    return self;
}
REIMPL_REPLACE(0x1406cce20,leaf::Construct_Galactic_Task_Force_XV);
void* Construct_Space_Task_Force_XV(void* self) {
    Construct_Task_Force_XQ(self); auto* s=static_cast<Task_Force_XV*>(self);
    engine::ai::Install_Space_Task_Force_Tables(s);
    s->State120=nullptr;s->State128=nullptr;s->State130=nullptr;
    engine::ai::Bind_Task_Force_Member(self,"Attack_Target",0x1406e54d0);
    engine::ai::Bind_Task_Force_Member(self,"Guard_Target",0x1406e72c0);
    engine::ai::Bind_Task_Force_Member(self,"Enable_Attack_Positioning",0x14017d070);
    engine::ai::Bind_Task_Force_Member(self,"Find_Closest_Enemy",0x1406e68a0);
    engine::ai::Bind_Task_Force_Member(self,"Prepare_Ambush",0x1406e7e00);
    engine::ai::Bind_Task_Force_Member(self,"Get_Distance",0x1406e6f80);
    engine::ai::Bind_Task_Force_Member(self,"Fire_Special_Weapon",0x1406e6ad0);
    engine::ai::Bind_Task_Force_Member(self,"Attack_Move",0x1406e4fc0);
    engine::ai::Bind_Task_Force_Member(self,"Reinforce",0x1406e8620);
    engine::ai::Bind_Task_Force_Member(self,"Release_Reinforcements",0x1406e8a70);
    engine::ai::Bind_Task_Force_Member(self,"Build_All",0x1406e6240);
    engine::ai::Bind_Task_Force_Member(self,"Build",0x1406e5c50);
    engine::ai::Bind_Task_Force_Member(self,"Get_Reserved_Build_Pads",0x1406e7120);
    engine::ai::Bind_Task_Force_Member(self,"Explore_Area",0x1406e66a0);
    return self;
}
REIMPL_REPLACE(0x1406e4810,leaf::Construct_Space_Task_Force_XV);
void Initialize_Player_Evaluators_XV(void* self) {
    Register_Visible_Evaluator_XO(self);
    Add_Player_Evaluator_XV(self,0x140a43d54,0x1406e09a0,0);
    Add_Player_Evaluator_XV(self,0x140a43d7c,0x1406e0560,2);
    Add_Player_Evaluator_XV(self,0x140a43dd8,0x1406e0700,0xffffffff);
    Add_Player_Evaluator_XV(self,0x140a43ec0,0x1406e08e0,0);
    Add_Player_Evaluator_XV(self,0x140a43ed4,0x1406dfbb8,8);
    Add_Player_Evaluator_XV(self,0x140a43f04,0x1406e0620,0);
    Add_Player_Evaluator_XV(self,0x140a43d5c,0x140254a14,0);
    Add_Player_Evaluator_XV(self,0x140a43f64,0x1406e0490,0);
}
REIMPL_REPLACE(0x1406e09c0,leaf::Initialize_Player_Evaluators_XV);
}

namespace {
struct Dialog_XV { std::int32_t Id; std::uint8_t Data04[0xdc]; std::uint8_t Hidden; };
static_assert(offsetof(Dialog_XV,Id)==0); static_assert(offsetof(Dialog_XV,Hidden)==0xe0);
struct Dialog_Node_XV { Dialog_Node_XV* Next; void* Previous; Dialog_XV* Dialog; };
static_assert(offsetof(Dialog_Node_XV,Next)==0); static_assert(offsetof(Dialog_Node_XV,Dialog)==0x10);
struct Dialog_Manager_XV { std::uint8_t Data00[0x90]; Dialog_Node_XV* Head; std::uint64_t Count; };
static_assert(offsetof(Dialog_Manager_XV,Head)==0x90); static_assert(offsetof(Dialog_Manager_XV,Count)==0x98);
void* Find_Dialog_Control_XV(Dialog_Manager_XV* s,std::int32_t id,const std::string* key) {
    if(s->Count==0)return nullptr;
    for(auto* n=s->Head->Next;n!=s->Head;n=n->Next) {
        auto* d=n->Dialog;
        if(!d->Hidden && d->Id==id)return d ? leaf::Find_Entry_By_Name(d,key) : nullptr;
    }
    return nullptr;
}
struct Spline_Mesh_XV {
    std::uint8_t Data00[0x20]; std::uint8_t Spline[0xd0]; void* Mesh;
    std::uint8_t DataF8[0xac]; std::int32_t Spacing;
    std::uint8_t Data1A8[8]; float* Values; std::uint8_t Data1B8[0x10];
    game_stl::Vector<std::uint32_t> Samples;
};
static_assert(offsetof(Spline_Mesh_XV,Spline)==0x20); static_assert(offsetof(Spline_Mesh_XV,Mesh)==0xf0);
static_assert(offsetof(Spline_Mesh_XV,Spacing)==0x1a4); static_assert(offsetof(Spline_Mesh_XV,Values)==0x1b0);
static_assert(offsetof(Spline_Mesh_XV,Samples)==0x1c8);
bool On_Disabled_Render_Thread_XV() {
    using Thread_Id=std::uint32_t(*)();
    return (*reimpl::at<Thread_Id>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0;
}
struct Evaluator_Owner_XV { std::uint8_t Data00[0x98]; void* Object; };
static_assert(offsetof(Evaluator_Owner_XV,Object)==0x98);
struct Link28_XV { std::uint8_t Data[0x28]; Link28_XV* Next; };
static_assert(offsetof(Link28_XV,Next)==0x28);
struct Link40_XV { std::uint8_t Data[0x40]; Link28_XV* Next; };
static_assert(offsetof(Link40_XV,Next)==0x40);
struct Context58_XV { std::uint8_t Data[0x58]; Link40_XV* Next; };
static_assert(offsetof(Context58_XV,Next)==0x58);
struct Player_Id_XV { std::uint8_t Data[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_Id_XV,Id)==0x4c);
struct Object_Key_XV { std::uint32_t A,B; float Value; std::int32_t Owner; std::uint8_t Rest[0x20]; };
static_assert(offsetof(Object_Key_XV,Value)==8); static_assert(offsetof(Object_Key_XV,Owner)==0xc); static_assert(sizeof(Object_Key_XV)==0x30);
}
namespace leaf {
void Sort_Dialog_Control_Preserve_Selection_XV(void* self,std::int32_t id,const std::string* key,void* comparator,std::uint8_t update) {
    auto* manager=static_cast<Dialog_Manager_XV*>(self);
    void* first=Find_Dialog_Control_XV(manager,id,key); if(!first)return;
    void* second=Find_Dialog_Control_XV(manager,id,key);
    if(!second) { Update_List_Scrollbar_XQ(first,comparator,update); return; }
    auto selected=Selected_Entry_Id_Or_Minus1(second);
    Update_List_Scrollbar_XQ(first,comparator,update);
    if(selected==-1)return;
    if(void* current=Find_Dialog_Control_XV(manager,id,key))Select_List_Item_By_ID_CU(current,selected);
}
REIMPL_REPLACE(0x1401c4a10,leaf::Sort_Dialog_Control_Preserve_Selection_XV);
void Resample_Spline_Mesh_XV(void* self) {engine::graphics::Resample_Terrain_Track(*static_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x140156720,leaf::Resample_Spline_Mesh_XV);
bool Evaluate_Signed_Object_Value_XV(void* self,void* context,double* output) {
    auto* object=static_cast<Evaluator_Owner_XV*>(self)->Object;
    if(!object)return false;
    // Signature from call site 0x14065f031: rcx receiver, edx=3; r8 is
    // this function's untouched output parameter. Slot 2 returns a pointer.
    using Select=void*(*)(void*,std::uint32_t,void*);
    void* selected=(*static_cast<Select**>(object))[2](object,3,output);
    // Signature from call site 0x14065f03a: rcx is selected; rdx is vtable scratch.
    using Get=void*(*)(void*);
    void* key=(*static_cast<Get**>(selected))[0x98/8](selected);
    Object_Key_XV copy;
    Copy_Object_Key_Owner_XR(&copy,key);
    double rounded=foundation::Absolute(static_cast<double>(copy.Value));
    auto value=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(rounded)));
    auto* owner=static_cast<Context58_XV*>(context)->Next->Next->Next->Next->Next;
    if(copy.Owner!=reinterpret_cast<Player_Id_XV*>(owner)->Id)value=static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(value));
    *output=static_cast<double>(value)/static_cast<double>(*engine::config::Game_Constants_Field<std::uint32_t,0xf0>());
    leaf::Reset_Map_Pair_JL(&copy);
    return true;
}
REIMPL_REPLACE(0x14065f000,leaf::Evaluate_Signed_Object_Value_XV);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/datapack/dp_b/spline_handle.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
namespace {
struct Vec3_XV { float X,Y,Z; };
static_assert(sizeof(Vec3_XV)==12);
// Movement data pack: fields loaded by 0x14055b640 and path builders.
struct Movement_XV {
    void* Vtable; void* Reference08; std::uint8_t Data10[8]; void* Reference18;
    std::uint8_t Data20[4]; std::uint32_t Word24,Word28,Word2C; SplineClass* Spline;
    std::uint32_t Word38; Vec3_XV Destination; std::uint8_t Data48[8];
    std::uint8_t Flag50; std::uint8_t Data51[3]; float Length;
    std::uint32_t Word58,Word5C,Word60,Word64,Word68,Word6C,Word70;
    std::uint8_t Data74[0x18]; std::uint32_t Word8C,Word90,Word94;
    Vec3_XV Triple98; std::uint32_t WordA4,WordA8;
};
#define XV_OFFSET(T,F,O) static_assert(offsetof(T,F)==O)
XV_OFFSET(Movement_XV,Reference08,8); XV_OFFSET(Movement_XV,Reference18,0x18);
XV_OFFSET(Movement_XV,Word24,0x24); XV_OFFSET(Movement_XV,Word28,0x28); XV_OFFSET(Movement_XV,Word2C,0x2c);
XV_OFFSET(Movement_XV,Spline,0x30); XV_OFFSET(Movement_XV,Word38,0x38); XV_OFFSET(Movement_XV,Destination,0x3c);
XV_OFFSET(Movement_XV,Flag50,0x50); XV_OFFSET(Movement_XV,Length,0x54); XV_OFFSET(Movement_XV,Word58,0x58);
XV_OFFSET(Movement_XV,Word5C,0x5c); XV_OFFSET(Movement_XV,Word60,0x60); XV_OFFSET(Movement_XV,Word64,0x64);
XV_OFFSET(Movement_XV,Word68,0x68); XV_OFFSET(Movement_XV,Word6C,0x6c); XV_OFFSET(Movement_XV,Word70,0x70);
XV_OFFSET(Movement_XV,Word8C,0x8c); XV_OFFSET(Movement_XV,Word90,0x90); XV_OFFSET(Movement_XV,Word94,0x94);
XV_OFFSET(Movement_XV,Triple98,0x98); XV_OFFSET(Movement_XV,WordA4,0xa4); XV_OFFSET(Movement_XV,WordA8,0xa8);
void Fix_Reference_XV(void** slot) { foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(slot),reinterpret_cast<std::uintptr_t>(*slot),0,0); }
SplineClass* Replace_Spline_XV(Movement_XV* s) {
    void* memory=game_stl::Game_New(0xc8);
    auto* spline=memory ? Spline_Construct(memory) : nullptr;
    if(s->Spline!=spline) {
        if(s->Spline)s->Spline->Release();
        s->Spline=spline;
        if(spline) { spline->Add_Ref(); return s->Spline; }
        return nullptr;
    }
    return s->Spline;
}
struct Owner_Groups_XV {
    std::uint8_t Data00[0x20]; std::int32_t Pair[2]; std::uint8_t Data28[8];
    std::uint8_t Flag30,Flag31; std::uint8_t Data32[3]; std::uint8_t Flag35,Flag36;
    std::uint8_t Data37[0x21]; game_stl::Vector<game_stl::Vector<void*>> Groups;
    std::uint8_t Identities[0x40];
};
XV_OFFSET(Owner_Groups_XV,Pair,0x20); XV_OFFSET(Owner_Groups_XV,Flag30,0x30); XV_OFFSET(Owner_Groups_XV,Flag31,0x31);
XV_OFFSET(Owner_Groups_XV,Flag35,0x35); XV_OFFSET(Owner_Groups_XV,Flag36,0x36); XV_OFFSET(Owner_Groups_XV,Groups,0x58); XV_OFFSET(Owner_Groups_XV,Identities,0x70);
}
namespace leaf {
std::uint32_t Load_Movement_Data_XV(void* self,void* stream) {
    auto* s=static_cast<Movement_XV*>(self); auto* reader=static_cast<ChunkReaderClass*>(stream);
    std::uint8_t success=1;
    // SplineClass slots 0/1 are Add_Ref/Release (0x1401f92b0/0x1401f92c0).
    if(s->Spline) { s->Spline->Release(); s->Spline=nullptr; }
    while(reader->Open_Micro_Chunk()) {
        void* field=nullptr;
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0:field=&s->Word58;break;
        case 1:success &= static_cast<std::uint8_t>(reader->Read(&s->Reference18,8,nullptr)); if(s->Reference18)Fix_Reference_XV(&s->Reference18);break;
        case 2:field=&s->Word5C;break; case 3:field=&s->Word60;break;
        case 5:field=&s->WordA8;break;
        case 6:success &= static_cast<std::uint8_t>(reader->Read(&s->Reference08,8,nullptr)); if(s->Reference08)Fix_Reference_XV(&s->Reference08);break;
        case 7:field=&s->WordA4;break; case 8:field=&s->Word90;break; case 9:field=&s->Word94;break;
        case 10:field=&s->Word38;break;
        case 11: {
            Vec3_XV point; reader->Read(&point,12,nullptr);
            SplineClass* spline=s->Spline; if(!spline)spline=Replace_Spline_XV(s);
            Vec3_XV copy=point; Spline_Add_Point(spline,&copy); break;
        }
        case 12:field=&s->Word6C;break;
        case 13:reader->Read(&s->Destination,12,nullptr);break;
        case 14:reader->Read(&s->Triple98,12,nullptr);break;
        case 15:field=&s->Word8C;break;
        case 16:reader->Read(&s->Flag50,1,nullptr);break;
        case 17:field=&s->Length;break; case 18:field=&s->Word64;break; case 19:field=&s->Word68;break;
        case 20:success &= static_cast<std::uint8_t>(reader->Read(&s->Word24,4,nullptr)); success &= static_cast<std::uint8_t>(reader->Read(&s->Word28,4,nullptr)); success &= static_cast<std::uint8_t>(reader->Read(&s->Word2C,4,nullptr)); break;
        case 21:field=&s->Word70;break;
        default:break;
        }
        if(field)reader->Read(field,4,nullptr);
        reader->Close_Micro_Chunk();
    }
    if(s->Spline)Sample_Cubic_Spline_XR(s->Spline,10,0);
    return success;
}
REIMPL_REPLACE(0x14055b640,leaf::Load_Movement_Data_XV);

}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Movement_Type_XV {
    std::uint8_t Data00[0x58]; std::uint8_t Requires_Tactical;
    std::uint8_t Data59[0x25]; std::uint8_t Recompute_Length,Ground_Last;
    std::uint8_t Data80[0x43c]; float Path_Length;
    std::uint8_t Data4C0[0x1eec]; std::int32_t Capacity;
};
XV_OFFSET(Movement_Type_XV,Requires_Tactical,0x58); XV_OFFSET(Movement_Type_XV,Recompute_Length,0x7e); XV_OFFSET(Movement_Type_XV,Ground_Last,0x7f);
XV_OFFSET(Movement_Type_XV,Path_Length,0x4bc); XV_OFFSET(Movement_Type_XV,Capacity,0x23ac);
struct Attachment_XV { std::uint8_t Data00[0x1f0]; void* State; };
XV_OFFSET(Attachment_XV,State,0x1f0);
struct Path_Object_XV {
    void* Vtable; std::uint8_t Data08[0x50]; std::int32_t Owner_Index;
    std::uint8_t Data5C[0x1c]; Vec3_XV Position;
    std::uint8_t Data84[4]; float Pitch,Yaw; std::uint8_t Data90[0x18]; Attachment_XV* Attachment;
    std::uint8_t DataB0[0x38]; Movement_XV* Movement;
    std::uint8_t DataF0[0x1a8]; Movement_Type_XV* Type;
    std::uint8_t Data2A0[0x107]; std::uint8_t Disabled;
};
XV_OFFSET(Path_Object_XV,Owner_Index,0x58); XV_OFFSET(Path_Object_XV,Position,0x78); XV_OFFSET(Path_Object_XV,Pitch,0x88); XV_OFFSET(Path_Object_XV,Yaw,0x8c);
XV_OFFSET(Path_Object_XV,Attachment,0xa8); XV_OFFSET(Path_Object_XV,Movement,0xe8); XV_OFFSET(Path_Object_XV,Type,0x298); XV_OFFSET(Path_Object_XV,Disabled,0x3a7);
struct Game_State_XV { std::uint8_t Data00[0x18]; void* Objects; std::uint8_t Data20[0x80]; std::uint8_t Events; };
XV_OFFSET(Game_State_XV,Objects,0x18); XV_OFFSET(Game_State_XV,Events,0xa0);
Game_State_XV* Game_XV() { return *engine::modes::Manager_Field<Game_State_XV*,0x38>(); }
struct Spline_Length_XV { std::uint8_t Data00[0x88]; float Length; };
XV_OFFSET(Spline_Length_XV,Length,0x88);
float Spline_Length_Value_XV(SplineClass* spline) { return reinterpret_cast<Spline_Length_XV*>(spline)->Length; }
struct Owner_Event_XV { std::uint8_t Data00[0x740]; void* Event; };
XV_OFFSET(Owner_Event_XV,Event,0x740);
struct Player_XV { std::uint8_t Data00[0x4c]; std::int32_t Id; std::uint8_t Data50[0x18]; Owner_Event_XV* Events; };
XV_OFFSET(Player_XV,Id,0x4c); XV_OFFSET(Player_XV,Events,0x68);
struct Container_Behavior_XV { void* Vtable; std::uint8_t Data08[0x20]; Path_Object_XV* Object; };
XV_OFFSET(Container_Behavior_XV,Object,0x28);
using Visibility_XV = engine::saves::Space_Visibility::Behavior;
XV_OFFSET(Visibility_XV,X,0x40); XV_OFFSET(Visibility_XV,Y,0x44); XV_OFFSET(Visibility_XV,Threshold,0x48); XV_OFFSET(Visibility_XV,Cells,0x50); XV_OFFSET(Visibility_XV,Force,0x68); XV_OFFSET(Visibility_XV,Updated,0x69);
std::int32_t Player_Count_XV() {
    return static_cast<std::int32_t>((reinterpret_cast<std::uintptr_t>(*::players::Primary_Field<void*, 0x8>())-reinterpret_cast<std::uintptr_t>(*::players::Primary_Field<void*>()))>>3);
}
}
namespace leaf {
void Build_Direct_Movement_Path_XV(void* self,void* object) {
    auto* o=static_cast<Path_Object_XV*>(object); if(!o->Type || !o->Movement)return;
    auto* s=o->Movement; Vec3_XV from=o->Position; s->Length=o->Type->Path_Length; Vec3_XV saved=s->Destination;
    Spline_Add_Point(Replace_Spline_XV(s),&from);
    Vec3_XV to=s->Destination;
    Subdivide_Spline_Path_UL(self,&from.X,&to.X,1.0f,1.1f,object,1,o->Type->Ground_Last,1);
    void* target=::collision::Find_Object_By_Id(Game_XV()->Objects,s->Word58);
    if(target) {
        Vec3_XV buffer;
        auto* position=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),&buffer.X);
        Vec3_XV copy{position[0],position[1],position[2]};
        Subdivide_Spline_Path_UL(self,&saved.X,&copy.X,0.3f,1.1f,object,1,1,1);
    }
    Sample_Cubic_Spline_XR(s->Spline,10,0); s->Reference18=nullptr; s->Word38=0;
}
REIMPL_REPLACE(0x1404c8910,leaf::Build_Direct_Movement_Path_XV);
void Build_Curved_Movement_Path_XV(void* self,void* object) {
    auto* o=static_cast<Path_Object_XV*>(object); if(!o->Type || !o->Movement)return;
    auto* s=o->Movement; Vec3_XV from=o->Position; float length=o->Type->Path_Length; s->Length=length;
    Vec3_XV saved=s->Destination;
    float dx=from.X-saved.X,dy=from.Y-saved.Y;
    float half_distance=foundation::Square_Root((dy*dy+dx*dx)+0.0f)*0.5f;
    Spline_Add_Point(Replace_Spline_XV(s),&from);
    if(half_distance!=0.0f) {
        float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
        float pitch=o->Pitch;
        Rotate_Matrix_Z_BP(matrix,((1.0f*3.14159274f)/180.0f)*o->Yaw);
        Rotate_Matrix_Y_BT(matrix,((1.0f*3.14159274f)/180.0f)*pitch);
        Vec3_XV previous=from;
        from.X=from.X+((matrix[1]*0.0f+matrix[0])+matrix[2]*0.0f)*half_distance;
        from.Y=((matrix[5]*0.0f+matrix[4])+matrix[6]*0.0f)*half_distance+from.Y;
        from.Z=((matrix[9]*0.0f+matrix[8])+matrix[10]*0.0f)*half_distance+from.Z;
        Subdivide_Spline_Path_UL(self,&previous.X,&from.X,0.1f,1.1f,object,1,0,0);
    }
    Vec3_XV to=s->Destination;
    Subdivide_Spline_Path_UL(self,&from.X,&to.X,1.0f,1.1f,object,1,o->Type->Ground_Last,1);
    if(o->Type->Recompute_Length) { Sample_Cubic_Spline_XR(s->Spline,10,0); s->Length=Spline_Length_Value_XV(s->Spline); }
    if(!o->Type->Ground_Last) {
        Sample_Cubic_Spline_XR(s->Spline,20,0);
        auto* old_spline=s->Spline;
        Vec3_XV direction{s->Destination.X-from.X,s->Destination.Y-from.Y,0};
        Normalize_Vector3_Fast_BP(&direction);
        float extra=length-Spline_Length_Value_XV(old_spline);
        Vec3_XV extended{direction.X*extra+s->Destination.X,direction.Y*extra+s->Destination.Y,direction.Z*extra+s->Destination.Z};
        Subdivide_Spline_Path_UL(self,&saved.X,&extended.X,0.3f,1.1f,object,1,1,1);
        Sample_Cubic_Spline_XR(s->Spline,10,0);
        if(Spline_Length_Value_XV(s->Spline)>length) {
            Vec3_XV point; std::int32_t segment,index;
            if(Evaluate_Spline_KQ(s->Spline,length,&point.X,&segment,&index)) {
                auto count=static_cast<std::int32_t>(Spline_Point_Count(s->Spline));
                if(index<count) {
                    for(auto i=static_cast<std::int32_t>(Spline_Point_Count(s->Spline))-1;i>=index;--i)reimpl::original<void(*)(void*,std::int32_t)>(0x14022fcc0)(s->Spline,i);
                    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
                    point.Z=Terrain_Bilinear_Height_CE(SceneClass_Get_Root_LW(scene),point.X,point.Y);
                    Vec3_XV copy=point; Spline_Add_Point(s->Spline,&copy);
                }
            }
        }
    }
    Sample_Cubic_Spline_XR(s->Spline,10,0); s->Reference18=nullptr; s->Word38=0;
}
REIMPL_REPLACE(0x1404c8b90,leaf::Build_Curved_Movement_Path_XV);
void Transfer_Contained_Object_XV(void* self,void* object) {
    auto* s=static_cast<Container_Behavior_XV*>(self); auto* o=static_cast<Path_Object_XV*>(object);
    if(static_cast<std::int32_t>(Remaining_Capacity_BW(s->Object))<o->Type->Capacity)return;
    void* container=reimpl::original<void*(*)(void*)>(0x140390740)(s->Object); if(!container)return;
    // Signature from call site 0x140444702: rcx object, edx=1; r8 is vtable scratch.
    using Select=void*(*)(void*,std::uint32_t);
    void* selected=(*static_cast<Select**>(object))[2](object,1);
    if(selected) {
        // Signature from call site 0x140444713: rcx selected, edx=0.
        using Set=void(*)(void*,std::uint32_t);
        (*static_cast<Set**>(selected))[0x140/8](selected,0);
    }
    if(o->Attachment && o->Attachment->State)Reset_Sub_Vectors_Set_Mode_3_BC(o->Attachment->State);
    Move_Object_And_Children_XN(object,&s->Object->Position.X);
    Refresh_Object_Then_Forward(object);
    if(reimpl::original<bool(*)(void*)>(0x14039b050)(object))Add_Owner_Counter_TE(self,object,0u-Sum_Object_Value_VN(object));
    // Signature from call site 0x140444779: rcx self, AL is the preserve flag.
    using Flag=std::uint8_t(*)(void*);
    auto flag=(*static_cast<Flag**>(self))[0xd8/8](self);
    Attach_And_Detach_Object_RS(container,s->Object,object,flag);
    // Signature from call site 0x140444798: rcx self, result ignored.
    using Update=void(*)(void*); (*static_cast<Update**>(self))[0xf0/8](self);
    reimpl::original<void(*)(void*,void*)>(0x140327cd0)(&Game_XV()->Events,object);
    void* players=::players::Primary_Field<void>();
    auto* player=static_cast<Player_XV*>(collision::Find_Owner_By_Index(players,o->Owner_Index));
    if(player && player==Current_Pointer(players)) {
        player=static_cast<Player_XV*>(collision::Find_Owner_By_Index(players,o->Owner_Index));
        if(player && player->Events && player->Events->Event)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),player->Events->Event,s->Object,0.0f,0);
    }
}
REIMPL_REPLACE(0x1404446b0,leaf::Transfer_Contained_Object_XV);
static std::uint32_t Refresh_Visibility_XV(void* self,void* object,std::uint32_t frame,bool scheduled) {
    auto* s=static_cast<Visibility_XV*>(self); auto* o=static_cast<Path_Object_XV*>(object);
    if(o->Type->Requires_Tactical && Game_XV() && static_cast<std::uint8_t>(Byte_30_Of_Ptr_1F0_Or_Zero(Game_XV()))==0)return 0;
    namespace trace=engine::application::space_trace;
    const bool observe=scheduled && trace::active && trace::reveals++<trace::Reveal_Limit;
    auto* behavior=static_cast<BehaviorClass*>(self);
    if(observe) {
        std::fprintf(stderr,"Fork ion reveal: frame=%u tick=%u actor=%u owner=%d pos=%.9g,%.9g center=%.9g,%.9g squared=%.9g force=%u disabled=%u next=%d delay=%d counter=%d cells=%zu\n",
                     trace::frame,frame,trace::Id(object),o->Owner_Index,o->Position.X,o->Position.Y,
                     s->X,s->Y,s->Threshold,unsigned(s->Force),unsigned(o->Disabled),
                     behavior->NextUpdateFrame,behavior->UpdateDelay,behavior->Counter,std::size_t(s->Cells.size()));
    }
    if(scheduled)behavior->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    auto finish=[&](const char* action) -> std::uint32_t {
        if(observe) {
            unsigned hash=2166136261u;
            for(auto* it=s->Cells.First;it!=s->Cells.Last;++it)hash=(hash^*it)*16777619u;
            std::fprintf(stderr,"Fork ion reveal result: frame=%u actor=%u action=%s cells=%zu hash=%u next=%d\n",
                         trace::frame,trace::Id(object),action,std::size_t(s->Cells.size()),hash,behavior->NextUpdateFrame);
        }
        return 0;
    };
    if(o->Disabled==1) {
        if(s->Cells.First==s->Cells.Last)return finish("empty");
        for(std::int32_t i=0;i<Player_Count_XV();++i) {
            auto* p=static_cast<Player_XV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(p && Child_Id_Lookup_Then_Flag_Clear(object,p,0))GameMode_Decay_Player_Table_NA(Game_XV(),p->Id,&s->Cells);
        }
        Resize_Zero_Dwords_UA(&s->Cells,0); return finish("clear");
    }
    float x=o->Position.X,y=o->Position.Y,dx=x-s->X,dy=y-s->Y;
    bool moved=dx*dx+dy*dy>=s->Threshold;
    if(s->Force==1)s->Force=0;
    else if(!moved) { s->Updated=1; return finish("keep"); }
    game_stl::Vector<std::uint32_t> cells{nullptr,nullptr,nullptr};
    for(std::int32_t i=0;i<Player_Count_XV();++i) {
        auto* p=static_cast<Player_XV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(p && Child_Id_Lookup_Then_Flag_Clear(object,p,0)) {
            if(s->Cells.First!=s->Cells.Last)GameMode_Decay_Player_Table_NA(Game_XV(),p->Id,&s->Cells);
            if(cells.size())cells.Last=cells.First;
            Update_Object_Visibility_Radius_XQ(Game_XV(),p->Id,object,reinterpret_cast<std::uintptr_t>(&cells),0);
        }
    }
    Resize_Zero_Dwords_UA(&s->Cells,0); Copy_Dword_Range_TY(&s->Cells,cells.First,cells.Last);
    s->X=x; s->Y=y;
    if(cells.First)game_stl::Deallocate_Bytes(cells.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(cells.End)-reinterpret_cast<std::uintptr_t>(cells.First))&~std::uint64_t{3});
    s->Updated=1;return finish(moved?"move":"force");
}
std::uint32_t Update_Visibility_Cells_XV(void* self,void* object,std::uint32_t frame) {
    return Refresh_Visibility_XV(self,object,frame,true);
}
REIMPL_REPLACE(0x1405373c0,leaf::Update_Visibility_Cells_XV);

void Rebuild_Space_Visibility_XV(void* mode) {
    auto* game=Game_XV();
    if(!game || game!=mode || !game->Objects)return;
    // Match fresh map setup after slot 73. Initialize_World_Grids_UY
    // invalidates each revealer's old list. Populate those footprints
    // before the first target query, independently of registry order.
    Rebuild_Mode_Shared_Mask_MZ(mode);
    const float origin[3]{};
    auto* found=static_cast<DynamicVectorClass<void*>*>(
        Filter_Objects_KX(game->Objects,24,-1,-1,origin,0.0f,INT32_MAX,-1));
    if(!found || found->ActiveCount<=0 || !found->Vector)return;
    // Filter_Objects_KX returns reusable scratch storage.
    const std::vector<void*> objects(found->Vector,found->Vector+found->ActiveCount);
    for(void* object:objects) {
        if(!object)continue;
        using Interface=void*(*)(void*,std::uint32_t);
        auto* behavior=(*static_cast<Interface**>(object))[2](object,24);
        if(!behavior || static_cast<BehaviorClass*>(behavior)->Owner!=object)continue;
        auto* state=static_cast<Visibility_XV*>(behavior);
        if(state->Force==1 && state->Cells.First==state->Cells.Last)
            Refresh_Visibility_XV(behavior,object,0,false);
    }
}
}

bool engine::saves::View_Space_Visibility(void* mode,Space_Visibility::View& view) {
    if(!mode || mode!=Game_XV() || !Game_XV()->Objects)return false;
    // Same registry ring as Save_Manager_Objects_ZR. Avoid the reusable
    // Filter_Objects scratch list and the cached registry iterator.
    const auto* base=static_cast<const char*>(mode);
    std::memcpy(&view.Frame,base+0x10,4);
    std::memcpy(&view.Players,base+0x190,4);
    std::memcpy(&view.Grids,base+0x198,sizeof view.Grids);
    const auto* registry=static_cast<const char*>(Game_XV()->Objects);
    const auto* head=registry+0x40;
    const char* node=nullptr;
    std::memcpy(&node,head+8,sizeof node);
    unsigned count=0;
    std::memcpy(&count,registry+0x68,4);
    if(count>65536)return false;
    view.Sources.clear();
    for(unsigned i=0;i<count;++i) {
        if(!node || node==head)return false;
        MultiLinkedListMember* member=nullptr;
        std::memcpy(&member,node+0x18,sizeof member);
        std::memcpy(&node,node+8,sizeof node);
        if(!member)return false;
        auto* object=static_cast<GameObjectClass*>(member);
        using Interface=void*(*)(void*,std::uint32_t);
        auto* behavior=static_cast<BehaviorClass*>((*reinterpret_cast<Interface**>(object))[2](object,24));
        if(!behavior || behavior->Owner!=object)continue;
        unsigned owner;
        std::memcpy(&owner,reinterpret_cast<const char*>(object)+0x58,4);
        view.Sources.push_back({static_cast<unsigned>(object->Unknown50),owner,reinterpret_cast<Visibility_XV*>(behavior)});
    }
    std::sort(view.Sources.begin(),view.Sources.end(),[](const auto& a,const auto& b){return a.Actor<b.Actor;});
    return node==head;
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Lua_Type_XV { void* Name; Lua_Type_XV* Base; };
XV_OFFSET(Lua_Type_XV,Base,8);
struct Lua_Value_XV { void* Vtable; std::uint8_t Data08[8]; union { game_stl::String Text; game_stl::Vector<Lua_Value_XV*> Values; }; };
XV_OFFSET(Lua_Value_XV,Text,0x10); XV_OFFSET(Lua_Value_XV,Values,0x10);
Lua_Value_XV* Cast_Lua_XV(Lua_Value_XV* value,std::uintptr_t type) {
    if(!value)return nullptr;
    // Signature from call sites 0x14066f6c4, 0x14066f74f, 0x14066f785,
    // 0x14066f7f5: slot 4, rcx=value, pointer result (Lua runtime type chain).
    using Get_Type=Lua_Type_XV*(*)(void*);
    for(auto* t=(*static_cast<Get_Type**>(static_cast<void*>(value)))[4](value);t;t=t->Base)if(engine::lua::Type_Matches(t,type))return value;
    return nullptr;
}
struct Task_Entry_XV { std::uint8_t Data00[0x20]; game_stl::Vector<void*> Types; };
XV_OFFSET(Task_Entry_XV,Types,0x20);
struct Task_Node_XV { Task_Node_XV* Next; Task_Node_XV* Previous; std::uint8_t Data10[0x20]; Lua_Value_XV* Script; };
XV_OFFSET(Task_Node_XV,Next,0); XV_OFFSET(Task_Node_XV,Previous,8); XV_OFFSET(Task_Node_XV,Script,0x30); static_assert(sizeof(Task_Node_XV)==0x38);
struct Task_Map_XV { std::uint8_t Flag; std::uint8_t Data01[3]; float Load; Task_Node_XV* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask,Count; };
XV_OFFSET(Task_Map_XV,Flag,0); XV_OFFSET(Task_Map_XV,Load,4); XV_OFFSET(Task_Map_XV,Head,8); XV_OFFSET(Task_Map_XV,Size,0x10); XV_OFFSET(Task_Map_XV,Buckets,0x18); XV_OFFSET(Task_Map_XV,Mask,0x30); XV_OFFSET(Task_Map_XV,Count,0x38); static_assert(sizeof(Task_Map_XV)==0x40);
// TaskForceDefinitionClass, constructor 0x14066f5d0.
struct Task_Definition_XV {
    void* Vtable; std::uint32_t State; std::uint8_t Data0C[4]; game_stl::Vector<Task_Entry_XV*> Entries;
    game_stl::String Name; std::uint32_t Limit; std::uint8_t Data4C[4]; Task_Map_XV Map;
    std::uint8_t Percentage; std::uint8_t Data91[3]; std::int32_t Index; std::uint16_t Flags;
    std::uint8_t Data9A[2]; std::uint32_t Value9C,ValueA0; std::uint8_t DataA4[4]; game_stl::Vector<void*> Excluded;
};
XV_OFFSET(Task_Definition_XV,State,8); XV_OFFSET(Task_Definition_XV,Entries,0x10); XV_OFFSET(Task_Definition_XV,Name,0x28); XV_OFFSET(Task_Definition_XV,Limit,0x48);
XV_OFFSET(Task_Definition_XV,Map,0x50); XV_OFFSET(Task_Definition_XV,Percentage,0x90); XV_OFFSET(Task_Definition_XV,Index,0x94); XV_OFFSET(Task_Definition_XV,Flags,0x98); XV_OFFSET(Task_Definition_XV,Value9C,0x9c); XV_OFFSET(Task_Definition_XV,ValueA0,0xa0); XV_OFFSET(Task_Definition_XV,Excluded,0xa8);
struct Lua_Arguments_XV { std::uint8_t Data00[0x10]; Lua_Value_XV** First; Lua_Value_XV** Last; };
XV_OFFSET(Lua_Arguments_XV,First,0x10); XV_OFFSET(Lua_Arguments_XV,Last,0x18);
struct Record24_XV { std::uint64_t Key; void* Value; std::int32_t Count; std::uint8_t Padding[4]; };
XV_OFFSET(Record24_XV,Value,8); XV_OFFSET(Record24_XV,Count,0x10); static_assert(sizeof(Record24_XV)==24);
struct Production_Type_XV { std::uint8_t Data00[0x4c]; std::int32_t Id; std::uint8_t Data50[0x278]; void** Buildable; std::int32_t Count; };
XV_OFFSET(Production_Type_XV,Id,0x4c); XV_OFFSET(Production_Type_XV,Buildable,0x2c8); XV_OFFSET(Production_Type_XV,Count,0x2d0);
struct Production_Type_Link_XV { std::uint8_t Data00[0x28]; Production_Type_XV* Type; };
XV_OFFSET(Production_Type_Link_XV,Type,0x28);
struct Production_Skip_XV { std::uint8_t Data00[0xa8]; std::uint8_t Skip; };
XV_OFFSET(Production_Skip_XV,Skip,0xa8);
struct Production_Aux38_XV { std::uint8_t Data00[0x38]; void* Object; }; XV_OFFSET(Production_Aux38_XV,Object,0x38);
struct Production_Aux50_XV { std::uint8_t Data00[0x50]; Production_Aux38_XV* Next; }; XV_OFFSET(Production_Aux50_XV,Next,0x50);
struct Production_Aux28_XV { std::uint8_t Data00[0x28]; Production_Aux50_XV* Next; }; XV_OFFSET(Production_Aux28_XV,Next,0x28);
struct Production_Aux90_XV { std::uint8_t Data00[0x90]; Production_Aux28_XV* Next; }; XV_OFFSET(Production_Aux90_XV,Next,0x90);
struct Production_Context_XV {
    std::uint8_t Data00[0x20]; Production_Aux90_XV* Auxiliary; Production_Type_Link_XV* Owner;
    std::uint8_t Data30[0x20]; Production_Skip_XV* Status; std::uint8_t Data58[0xac]; std::int32_t Filter;
    std::uint8_t Data108[0x90]; std::int32_t Key; std::uint8_t Data19C[0x10]; std::uint32_t Result;
};
XV_OFFSET(Production_Context_XV,Auxiliary,0x20); XV_OFFSET(Production_Context_XV,Owner,0x28); XV_OFFSET(Production_Context_XV,Status,0x50); XV_OFFSET(Production_Context_XV,Filter,0x104); XV_OFFSET(Production_Context_XV,Key,0x198); XV_OFFSET(Production_Context_XV,Result,0x1ac);
struct Production_Result_XV { std::uint8_t Data00[8]; std::uint32_t Result; }; XV_OFFSET(Production_Result_XV,Result,8);
struct Production_Flag_XV { std::uint8_t Data00[0x67]; std::uint8_t Divide; }; XV_OFFSET(Production_Flag_XV,Divide,0x67);
struct Production_Link_XV { std::uint8_t Data00[8]; Production_Flag_XV* Flags; }; XV_OFFSET(Production_Link_XV,Flags,8);
struct Production_Item_XV { std::uint8_t Data00[0x958]; Production_Link_XV* Link; std::int32_t Count; std::uint8_t Data964[0x14e0]; std::int32_t Divisor; };
XV_OFFSET(Production_Item_XV,Link,0x958); XV_OFFSET(Production_Item_XV,Count,0x960); XV_OFFSET(Production_Item_XV,Divisor,0x1e44);
}
namespace leaf {
void* Construct_Task_Force_Definition_XV(void* self,void* input) {
    auto* s=static_cast<Task_Definition_XV*>(self); auto* args=static_cast<Lua_Arguments_XV*>(input);
    s->Limit=0x100; s->State=0; s->Entries={nullptr,nullptr,nullptr};
    engine::ai::Install_Task_Record_Table(s); s->Name.Pointer=nullptr; s->Name.Size=0; s->Name.Capacity=15;
    s->Map={};
    s->Percentage=0; s->Index=-1; s->Flags=0; s->Value9C=0; s->ValueA0=0; s->Excluded={nullptr,nullptr,nullptr};
    try{
    s->Map.Flag=0;s->Map.Load=0;
    auto* head=static_cast<Task_Node_XV*>(game_stl::Game_New(0x38));head->Next=head;head->Previous=head;s->Map.Head=head;
    s->Map.Mask=7;s->Map.Count=8;s->Map.Load=1;
    Assign_Qword_Storage_KO(&s->Map.Buckets,16,reinterpret_cast<std::uintptr_t>(head));
    auto* first=Cast_Lua_XV(*args->First,0x140a157d0); if(!first)return self;
    if(&s->Name!=&first->Text)Assign_String_TA(&s->Name,first->Text.c_str(),first->Text.Size);
    for(std::int32_t i=1;i<static_cast<std::int32_t>(args->Last-args->First);++i) {
        auto* text=Cast_Lua_XV(args->First[i],0x140a157d0);
        auto* table=Cast_Lua_XV(args->First[i],0x140a15790);
        if(text)Parse_Task_Force_Entry_XR(self,&text->Text);
        else if(table && table->Values.size()>=2) {
            auto* key=Cast_Lua_XV(*table->Values.First,0x140a157d0);
            if(key) {
                struct Insert_Result { Task_Node_XV* Node; std::uint8_t Inserted; std::uint8_t Padding[7]; } result;
                auto* out=static_cast<Insert_Result*>(Insert_String_Zero_LQ(&s->Map,&result,&key->Text));
                auto* node=out->Node;
                if(node->Script!=table) {
                    // Signature from call site 0x14066f836: slot 1 Release, rcx script.
                    using Ref=void(*)(void*);
                    if(node->Script)(*static_cast<Ref**>(static_cast<void*>(node->Script)))[1](node->Script);
                    node->Script=table;
                    // Signature from call site 0x14066f843: slot 0 Add_Ref, rcx table.
                    (*static_cast<Ref**>(static_cast<void*>(table)))[0](table);
                }
            }
        }
    }
    for(std::uint32_t e=0;e<s->Excluded.size();++e) {
        void* excluded=s->Excluded.First[e];
        for(std::uint32_t i=0;i<s->Entries.size();++i) {
            for(std::uint32_t j=0;j<s->Entries.First[i]->Types.size();++j) {
                auto* entry=s->Entries.First[i]; auto** slot=entry->Types.First+j;
                if(*slot==excluded) {
                    foundation::Move_Bytes(slot,slot+1,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(entry->Types.Last)-reinterpret_cast<std::uintptr_t>(slot+1)));
                    --entry->Types.Last; --j;
                }
            }
        }
    }
    return self;
    }catch(...){TaskForceDefinitionClass_Delete_QZ(s,0);throw;}
}
REIMPL_REPLACE(0x14066f5d0,leaf::Construct_Task_Force_Definition_XV);
void Collect_Default_Production_Records_XV(void* self,void* context) {
    auto* s=static_cast<Production_Result_XV*>(self); auto* c=static_cast<Production_Context_XV*>(context);
    s->Result=c->Result;
    if(c->Key==0 || c->Status->Skip || !Has_Population_Headroom_PE(Game_XV()->Objects,c->Owner->Type->Id,nullptr))return;
    void* key=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),c->Key);
    if(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),key)) { Collect_Production_Records_XS(self,context,key); return; }
    auto* type=c->Owner->Type; void* filter=c->Auxiliary->Next->Next->Next->Object;
    auto* records=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Record24_XV>>(engine::ai::Selection_Buffer::ProductionRecords);
    for(std::int32_t i=0;i<type->Count;++i) {
        Record24_XV record; record.Key=0; record.Value=nullptr; record.Count=0;
        if(records->Last==records->End)Insert_Record24_TC(records,records->Last,&record);
        else { records->Last->Key=0; records->Last->Value=nullptr; records->Last->Count=0; ++records->Last; }
        bool skip=false;
        if(c->Filter) {
            // Signature from call site 0x140727a7c: slot 29, rcx filter,
            // edx signed index; AL controls the exclusion branch.
            using Filter=bool(*)(void*,std::int32_t);
            skip=(*static_cast<Filter**>(filter))[0xe8/8](filter,i);
        }
        if(!skip && type->Buildable[i]) {
            records->Last[-1].Value=type->Buildable[i];
            auto* item=static_cast<Production_Item_XV*>(type->Buildable[i]);
            std::int32_t count=1;
            if(item && item->Count) {
                count=item->Count;
                if(item->Link->Flags->Divide) {
                    if(!item->Divisor)count=1;
                    else { count=item->Count/item->Divisor; if(item->Count%item->Divisor)++count; }
                }
            }
            records->Last[-1].Count=count;
        }
    }
}
REIMPL_REPLACE(0x140727940,leaf::Collect_Default_Production_Records_XV);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
namespace {
struct Chat_Message_XV { std::uint8_t Data00[0x24]; std::int32_t Player; game_stl::WString Text; std::uint8_t Team; };
XV_OFFSET(Chat_Message_XV,Player,0x24); XV_OFFSET(Chat_Message_XV,Text,0x28); XV_OFFSET(Chat_Message_XV,Team,0x48);
struct Player_Name_XV { std::uint8_t Data00[0x28]; game_stl::String Name; };
XV_OFFSET(Player_Name_XV,Name,0x28);
struct Wide_Lines_XV { void* Vtable; game_stl::WString* Lines; std::int32_t Count; std::uint32_t Capacity; };
XV_OFFSET(Wide_Lines_XV,Lines,8); XV_OFFSET(Wide_Lines_XV,Count,0x10); XV_OFFSET(Wide_Lines_XV,Capacity,0x14); static_assert(sizeof(Wide_Lines_XV)==24);
}
namespace leaf {
void Display_Chat_Message_XV(void* self) {
    auto* message=static_cast<Chat_Message_XV*>(self);
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),message->Player); if(!player)return;
    void* manager=static_cast<void*>(engine::steam::Get_Lobby());
    auto* display=static_cast<game_stl::WString*>(Get_Account_Display_Name_TZ(manager,*engine::modes::Manager_Field<std::int32_t,0x18>(),&static_cast<Player_Name_XV*>(player)->Name));
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=0;
    const wchar_t* source=display->c_str(); auto size=display->Size;
    if(size<8) { std::memcpy(text.Buffer,source,16); text.Capacity=7; }
    else {
        auto capacity=size|7; if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
        text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));
        foundation::Move_Bytes(text.Pointer,source,size*2+2); text.Capacity=capacity;
    }
    text.Size=size;
    void* localized=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(message->Team ? 0x1408008c0 : 0x1408008d8));
    game_stl::WString suffix;
    auto* combined=static_cast<game_stl::WString*>(Concatenate_Wide_Text_TC(&suffix,localized,reimpl::at<const wchar_t>(0x1408008b4)));
    Append_WString_ST(&text,combined->c_str(),combined->Size);
    if(suffix.Capacity>=8)game_stl::Deallocate_Bytes(suffix.Pointer,suffix.Capacity*2+2);
    Append_WString_ST(&text,message->Text.c_str(),message->Text.Size);
    float color[4]; Copy_Float4(color,static_cast<const float*>(Lookup_Owner_Table_Element_SE(player)));
    Append_Disconnect_Chat_CW(reinterpret_cast<const std::wstring*>(&text),color);
    Wide_Lines_XV lines; reimpl::use_original_vtable(&lines,0x1407ff8e0); lines.Lines=nullptr; lines.Count=0; lines.Capacity=0;
    Fit_Text_To_Current_Width(&text,0.8f,engine::ui::Notifications(engine::ui::Notification_Kind::Chat)->Font,1,&lines);
    for(std::int32_t i=0;i<lines.Count;++i)Append_Notification_XS(engine::ui::Notifications(engine::ui::Notification_Kind::Chat),lines.Lines+i,color,nullptr,0,0);
    reimpl::use_original_vtable(&lines,0x1407ff8e0);
    if(lines.Lines) {
        if((lines.Capacity&0x80000000)==0)Delete_WStrings_KO(lines.Lines,3);
        else {
            using Get_Heap=void*(*)(); using Free_Heap=std::int32_t(*)(void*,std::uint32_t,void*);
            void* heap=(*reimpl::at<Get_Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Free_Heap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,lines.Lines);
        }
        lines.Lines=nullptr; lines.Count=0; lines.Capacity &= 0x80000000;
    }

    if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x140049cd0,leaf::Display_Chat_Message_XV);
}

#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
#include "game/leaf/leaf_xh/leaf_api_xh.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
namespace {
void Construct_Enum_Text_XV(game_stl::String* text,std::uintptr_t address,std::uint64_t size,bool allocate) {
    if(allocate) { text->Pointer=static_cast<char*>(game_stl::Game_New(32)); text->Size=size; text->Capacity=31; std::memcpy(text->Pointer,reimpl::at<const char>(address),size+1); }
    else { text->Pointer=nullptr; text->Size=0; text->Capacity=15; leaf::Assign_String_TA(text,reimpl::at<const char>(address),size); }
}
template<class Create>
bool Load_Enum_XV(std::uintptr_t destination,std::uintptr_t name_address,std::uint64_t length,bool heap_name,bool heap_path,Create create) {
    game_stl::String name,path;
    Construct_Enum_Text_XV(&name,name_address,length,heap_name);
    Construct_Enum_Text_XV(&path,0x140873100,16,heap_path);
    *reimpl::at<void*>(destination)=create(&path,&name);
    if(path.Capacity>=16)game_stl::Deallocate_Bytes(path.Pointer,path.Capacity+1);
    if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    return *reimpl::at<void*>(destination)!=nullptr;
}
template<class Create>
bool Create_Named_Manager_XV(std::uintptr_t destination,std::uint64_t bytes,std::uintptr_t name_address,std::uint64_t length,Create create) {
    void* memory=game_stl::Game_New(bytes); void* result=nullptr;
    if(memory) {
        game_stl::String name; Construct_Enum_Text_XV(&name,name_address,length,false);
        *reimpl::at<void*>(destination)=create(memory,&name);
        if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        result=*reimpl::at<void*>(destination);
    }
    *reimpl::at<void*>(destination)=result; return result!=nullptr;
}
}
namespace leaf {
std::uint32_t Initialize_Enum_Managers_XV() {
    bool success=foundation::Initialize_Startup_Enum(foundation::Startup_Enum::Goal_Category);
    success=foundation::Initialize_Startup_Enum(foundation::Startup_Enum::Perception_Token) && success;
    success=foundation::Initialize_Object_Bitfield(foundation::Object_Bitfield::Category) && success;
    success=foundation::Initialize_Movement_Class_Enum() && success;
    success=foundation::Initialize_Startup_Enum(foundation::Startup_Enum::Weather_Category) && success;
    success=foundation::Initialize_Surface_Enum() && success;
    success=foundation::Initialize_Object_Bitfield(foundation::Object_Bitfield::Property) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Subgame_Mode) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Goal_Application) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Force_Alignment) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Goal_State) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Visibility) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Cell_Passability) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Occupation) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Ability_Activation) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Reachability) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Model_Animation) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Locomotor_State) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Formation_Formup_Wait) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Hardpoint) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Unit_Ability) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Space_Layer) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Light_Effect) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Damage) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Unit_Collision) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Map_Environment) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Formation_Grouping) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Move_Action) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Action_Relevance) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Clash_Type) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Difficulty) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Edge_Annotation) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Production_Queue) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Arrangement) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Space_Collision) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Emitter_Type) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Victory) && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Corruption_Type) && success;
    success=engine::ai::Initialize_Proposal_Registry() && success;
    // IAT: ThePerceptionFunctionManagerClass::Create and imported singleton pointer.
    engine::ai::Create_Perception_Manager();
    void* manager=engine::ai::Perception_Manager_Slot(); success=(manager!=nullptr)&&success;
    success=engine::ai::Initialize_Goal_Registry() && success;
    success=engine::ai::Initialize_Template_Registry() && success;
    success=engine::ai::Initialize_Plan_Registry() && success;
    success=engine::ai::Initialize_Evaluator_Registry() && success;
    success=engine::ai::Initialize_Targeting_Priority_Registry() && success;
    success=engine::ai::Initialize_Difficulty_Registry() && success;
    success=foundation::Initialize_Fixed_Enum(foundation::Fixed_Enum::Sellable) && success;
    return success ? 1u : 0u;
}
REIMPL_REPLACE(0x14046ea70,leaf::Initialize_Enum_Managers_XV);
}
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include <algorithm>
#include <cmath>
namespace {
// Region search storage, from 0x1405a3020 and the pool/heap accessors.
struct Grid_Point_XV { std::uint32_t X,Y; };
struct Region_Path_Node_XV { Grid_Point_XV Point; std::uint32_t Region; std::uint8_t Padding[4]; Region_Path_Node_XV* Parent; };
XV_OFFSET(Region_Path_Node_XV,Point,0); XV_OFFSET(Region_Path_Node_XV,Region,8); XV_OFFSET(Region_Path_Node_XV,Parent,0x10); static_assert(sizeof(Region_Path_Node_XV)==24);
struct Region_Queue_XV { Region_Path_Node_XV* Path; float Distance,Estimate; std::uint32_t Depth; std::uint8_t Padding[4]; };
XV_OFFSET(Region_Queue_XV,Path,0); XV_OFFSET(Region_Queue_XV,Distance,8); XV_OFFSET(Region_Queue_XV,Estimate,0xc); XV_OFFSET(Region_Queue_XV,Depth,0x10); static_assert(sizeof(Region_Queue_XV)==24);
struct Region_Hash_XV { Grid_Point_XV Key,Point; float Distance; std::uint8_t Closed,Padding[3]; Region_Hash_XV* Next; };
XV_OFFSET(Region_Hash_XV,Key,0); XV_OFFSET(Region_Hash_XV,Point,8); XV_OFFSET(Region_Hash_XV,Distance,0x10); XV_OFFSET(Region_Hash_XV,Closed,0x14); XV_OFFSET(Region_Hash_XV,Next,0x18); static_assert(sizeof(Region_Hash_XV)==32);
struct Region_Bucket_XV { std::uint32_t Epoch,Padding; Region_Hash_XV* Head; };
XV_OFFSET(Region_Bucket_XV,Epoch,0); XV_OFFSET(Region_Bucket_XV,Head,8);
struct Region_Search_XV {
    std::uint8_t Data00[8]; game_stl::Vector<Region_Queue_XV> Queue; std::uint32_t Queue_Used,Pad24;
    game_stl::Vector<Region_Queue_XV*> Heap; std::uint32_t Heap_Count,Pad44;
    game_stl::Vector<Region_Path_Node_XV> Paths; std::uint32_t Paths_Used; std::uint8_t Data64[0x3c];
    Region_Bucket_XV* Buckets; std::uint8_t DataA8[0x10]; game_stl::Vector<Region_Hash_XV> Hash;
    void* Hash_Function; std::uint32_t Epoch,Hash_Used,Bucket_Count,PadE4,Entry_Count;
    std::uint8_t DataEC[0x3c]; std::uint32_t Mask_Key; std::int32_t Layer; std::uint8_t Data130[0x20]; Grid_Point_XV Start,Goal;
};
XV_OFFSET(Region_Search_XV,Queue,8); XV_OFFSET(Region_Search_XV,Queue_Used,0x20); XV_OFFSET(Region_Search_XV,Heap,0x28); XV_OFFSET(Region_Search_XV,Heap_Count,0x40);
XV_OFFSET(Region_Search_XV,Paths,0x48); XV_OFFSET(Region_Search_XV,Paths_Used,0x60); XV_OFFSET(Region_Search_XV,Buckets,0xa0); XV_OFFSET(Region_Search_XV,Hash,0xb8);
XV_OFFSET(Region_Search_XV,Hash_Function,0xd0); XV_OFFSET(Region_Search_XV,Epoch,0xd8); XV_OFFSET(Region_Search_XV,Hash_Used,0xdc); XV_OFFSET(Region_Search_XV,Bucket_Count,0xe0); XV_OFFSET(Region_Search_XV,Entry_Count,0xe8);
XV_OFFSET(Region_Search_XV,Mask_Key,0x128); XV_OFFSET(Region_Search_XV,Layer,0x12c); XV_OFFSET(Region_Search_XV,Start,0x150); XV_OFFSET(Region_Search_XV,Goal,0x158);
struct Region_Rect_XV { std::uint32_t X,Y,Width,Height; };
struct Region_Record_XV { Region_Rect_XV Rect; std::uint32_t Flags; std::uint8_t Data14[8]; };
XV_OFFSET(Region_Record_XV,Rect,0); XV_OFFSET(Region_Record_XV,Flags,0x10); static_assert(sizeof(Region_Record_XV)==0x1c);
struct Region_Set_XV { std::uint8_t Data00[0x10]; Region_Record_XV* Records; std::uint8_t Data18[8]; std::uint32_t** Adjacency; };
XV_OFFSET(Region_Set_XV,Records,0x10); XV_OFFSET(Region_Set_XV,Adjacency,0x20);
Region_Hash_XV* Find_Region_Hash_XV(Region_Search_XV* s,const Grid_Point_XV& key,std::uint32_t hash) {
    auto& bucket=s->Buckets[hash%s->Bucket_Count];
    if(bucket.Epoch==s->Epoch) for(auto* n=bucket.Head;n;n=n->Next)if(n->Key.X==key.X && n->Key.Y==key.Y)return n;
    return nullptr;
}
}
namespace leaf {
std::uint64_t Search_Region_Path_XV(void* self,void* output) {
    auto* s=static_cast<Region_Search_XV*>(self);
    auto* regions=reimpl::original<Region_Set_XV*(*)(void*,std::int32_t)>(0x14050e7d0)(&engine::modes::Collision_Grid(),s->Layer);
    if(!regions)return 0;
    const auto offset_x=static_cast<std::uint32_t>(engine::modes::Collision_Grid().Active_Tiles[0]),offset_y=static_cast<std::uint32_t>(engine::modes::Collision_Grid().Active_Tiles[1]);
    auto region_index=reimpl::original<std::uint32_t(*)(void*,std::int32_t,const Grid_Point_XV*)>(0x14050e810);
    const auto start=region_index(&engine::modes::Collision_Grid(),s->Layer,&s->Start);
    const auto goal=region_index(&engine::modes::Collision_Grid(),s->Layer,&s->Goal);
    if(start==goal) { Build_Path_Points_VW(self,output); return 1; }
    if(start==UINT32_MAX || goal==UINT32_MAX)return 0;
    auto* singleton=foundation::Get_Movement_Class_Manager();
    const auto mask=Find_I32_Value_By_Key_JL(singleton,s->Mask_Key);
    if((regions->Records[start].Flags&mask)!=regions->Records[start].Flags)return 0;
    auto* path=reimpl::original<Region_Path_Node_XV*(*)(void*)>(0x14059fd40)(self);
    auto* queue=s->Queue.First+s->Queue_Used++;
    path->Point=s->Start; path->Parent=nullptr; path->Region=start;
    queue->Path=path; queue->Distance=0; queue->Estimate=0; queue->Depth=1;
    engine::pathfinding::Push_Search_Queue_Node(&s->Queue,queue);
    const Grid_Point_XV initial{start,start};
    Insert_Position_Pair_XR(self,reinterpret_cast<const std::uint64_t*>(&initial),reinterpret_cast<const std::uint64_t*>(&s->Start),0);
    while(s->Heap_Count) {
        auto* current=reimpl::original<Region_Queue_XV*(*)(void*)>(0x1405a2120)(&s->Queue);
        if(!current || !current->Path)break;
        auto* current_path=current->Path; const auto current_index=current_path->Region;
        if(current_index==goal)return Build_Region_Path_WQ(self,current,output);
        const auto parent_index=current_path->Parent?current_path->Parent->Region:start;
        const Grid_Point_XV closed_key{parent_index,current_index};
        // signature from call site 0x1405a3253: rcx is the key; eax is consumed.
        auto hash=reinterpret_cast<std::uint32_t(*)(const void*)>(s->Hash_Function)(&closed_key);
        if(auto* found=Find_Region_Hash_XV(s,closed_key,hash))found->Closed=1;
        const auto* current_record=&regions->Records[current_index]; auto* adjacent=regions->Adjacency[current_index];
        const auto adjacent_count=adjacent[0];
        for(std::uint32_t i=0;i<adjacent_count;++i) {
            const auto next_index=adjacent[i+1]; if(next_index==start)continue;
            const Grid_Point_XV key{current_index,next_index};
            // signature from call site 0x1405a3309: rcx key, rdx adjacency pointer, eax hash.
            hash=reinterpret_cast<std::uint32_t(*)(const void*,const void*)>(s->Hash_Function)(&key,adjacent);
            auto* existing=Find_Region_Hash_XV(s,key,hash); if(existing && existing->Closed)continue;
            Grid_Point_XV point=current_path->Point; const auto& next_record=regions->Records[next_index];
            if((next_record.Flags&mask)!=next_record.Flags)continue;
            Region_Rect_XV a=current_record->Rect,b=next_record.Rect;
            a.X+=offset_x; a.Y+=offset_y; b.X+=offset_x; b.Y+=offset_y;
            Grid_Point_XV portal;
            auto clamp=[](std::uint32_t p,std::uint32_t lo,std::uint32_t hi) { if(static_cast<std::int32_t>(p)<static_cast<std::int32_t>(lo))return lo; if(static_cast<std::int32_t>(p)>static_cast<std::int32_t>(hi))return hi; return p; };
            if(a.X==b.X+b.Width || a.X+a.Width==b.X) {
                portal.X=a.X<b.X?b.X:b.X+b.Width-1;
                portal.Y=clamp(point.Y,(std::max)(a.Y,b.Y),(std::min)(a.Y+a.Height-1,b.Y+b.Height-1));
            } else {
                portal.Y=a.Y<b.Y?b.Y:b.Y+b.Height-1;
                portal.X=clamp(point.X,(std::max)(a.X,b.X),(std::min)(a.X+a.Width-1,b.X+b.Width-1));
            }
            const float cost=Measure_Clamped_Path_MV(self,&point,&a,&b),distance=cost+current->Distance;
            if(existing) { if(distance>=existing->Distance)continue; existing->Distance=distance; }
            auto* new_path=s->Paths_Used<static_cast<std::uint64_t>(s->Paths.Last-s->Paths.First)?s->Paths.First+s->Paths_Used++:nullptr;
            auto* next=s->Queue.First+s->Queue_Used++;
            if(!next || !new_path)return 0;
            new_path->Region=next_index; new_path->Parent=current_path; new_path->Point=portal; next->Path=new_path;
            next->Distance=cost+current->Distance;
            const auto dx=portal.X-s->Goal.X,dy=portal.Y-s->Goal.Y;
            next->Estimate=foundation::Square_Root(static_cast<float>(static_cast<std::int32_t>(dx*dx+dy*dy)))+next->Distance;
            next->Depth=current->Depth+1;
            if(s->Heap_Count<static_cast<std::uint64_t>(s->Heap.Last-s->Heap.First)-1) {
                auto index=++s->Heap_Count;
                while(index>1) { auto* parent=s->Heap.First[index>>1]; if(!(parent->Estimate>next->Estimate))break; s->Heap.First[index]=parent; index>>=1; }
                s->Heap.First[index]=next;
            }
            if(!existing) {
                Region_Hash_XV record; record.Key=key; record.Point=portal; record.Distance=distance; record.Closed=0;
                // signature from call site 0x1405a3622: rcx local record, eax hash.
                hash=reinterpret_cast<std::uint32_t(*)(const void*)>(s->Hash_Function)(&record);
                auto& bucket=s->Buckets[hash%s->Bucket_Count];
                if(bucket.Epoch!=s->Epoch) { bucket.Epoch=s->Epoch; bucket.Head=nullptr; }
                const auto old=s->Hash_Used,used=old+1;
                if(used>=static_cast<std::uint64_t>(s->Hash.Last-s->Hash.First))return 0;
                s->Hash_Used=used; auto* node=s->Hash.First+old; if(!node)return 0;
                node->Key=record.Key; node->Point=record.Point; node->Distance=record.Distance; node->Closed=record.Closed;
                node->Next=bucket.Head; bucket.Head=node; ++s->Entry_Count;
            }
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1405a3020,leaf::Search_Region_Path_XV);
}
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
// Placement order record copied at 0x1405d23c7..0x1405d24c9.
struct Placement_Order_XV {
    Vec3_XV Translation; std::uint32_t Options[5]; float Scale; std::uint32_t Flags;
    void* Target; void* Context; std::uint32_t Mode; float Angle,Radius,Spacing;
    std::uint32_t Values[5]; std::uint8_t Switches[8];
};
XV_OFFSET(Placement_Order_XV,Translation,0); XV_OFFSET(Placement_Order_XV,Options,0xc); XV_OFFSET(Placement_Order_XV,Scale,0x20); XV_OFFSET(Placement_Order_XV,Flags,0x24);
XV_OFFSET(Placement_Order_XV,Target,0x28); XV_OFFSET(Placement_Order_XV,Context,0x30); XV_OFFSET(Placement_Order_XV,Mode,0x38); XV_OFFSET(Placement_Order_XV,Angle,0x3c);
XV_OFFSET(Placement_Order_XV,Radius,0x40); XV_OFFSET(Placement_Order_XV,Spacing,0x44); XV_OFFSET(Placement_Order_XV,Values,0x48); XV_OFFSET(Placement_Order_XV,Switches,0x5c);
struct Placement_Object_XV { std::uint8_t Data00[0x50]; std::uint32_t Identity; std::uint8_t Data54[0x24]; Vec3_XV Position; std::uint8_t Data84[0x214]; void* Type; };
XV_OFFSET(Placement_Object_XV,Identity,0x50); XV_OFFSET(Placement_Object_XV,Position,0x78); XV_OFFSET(Placement_Object_XV,Type,0x298);
struct Placement_Node_XV { Placement_Node_XV* Next; Placement_Node_XV* Previous; std::uint32_t Identity; Vec3_XV Position; };
XV_OFFSET(Placement_Node_XV,Next,0); XV_OFFSET(Placement_Node_XV,Previous,8); XV_OFFSET(Placement_Node_XV,Identity,0x10); XV_OFFSET(Placement_Node_XV,Position,0x14); static_assert(sizeof(Placement_Node_XV)==32);
struct Placement_Map_XV { std::uint8_t Flag,Padding[3]; float Load; Placement_Node_XV* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask,Count; };
XV_OFFSET(Placement_Map_XV,Flag,0); XV_OFFSET(Placement_Map_XV,Load,4); XV_OFFSET(Placement_Map_XV,Head,8); XV_OFFSET(Placement_Map_XV,Size,0x10); XV_OFFSET(Placement_Map_XV,Buckets,0x18); XV_OFFSET(Placement_Map_XV,Mask,0x30); XV_OFFSET(Placement_Map_XV,Count,0x38);
void Initialize_Placement_Map_XV(Placement_Map_XV& map,const Placement_Map_XV* source) {
    map.Flag=source?source->Flag:0; map.Load=source?source->Load:1;
    map.Size=0; map.Head=static_cast<Placement_Node_XV*>(game_stl::Game_New(32));
    map.Head->Next=map.Head; map.Head->Previous=map.Head;
    map.Buckets={nullptr,nullptr,nullptr}; map.Mask=source?source->Mask:7; map.Count=source?source->Count:8;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,source?static_cast<std::uint64_t>(source->Buckets.Last-source->Buckets.First):16,reinterpret_cast<std::uint64_t>(map.Head));
}
}
namespace leaf {
float* Group_Formation_Placement_XV(void* self,float* output,void* objects_raw,void* order_raw,void* accepted_raw) {
    auto* objects=static_cast<game_stl::Vector<void*>*>(objects_raw);
    auto* accepted=static_cast<game_stl::Vector<void*>*>(accepted_raw);
    auto* order=static_cast<Placement_Order_XV*>(order_raw);
    auto resolve=[](void* p) { return static_cast<Placement_Object_XV*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(p),0)); };
    auto count=[](const game_stl::Vector<void*>& v) { return static_cast<std::uint64_t>(v.Last-v.First); };
    Vec3_XV center{0,0,0};
    for(std::uint32_t i=0;i<count(*objects);++i) { auto* p=resolve(objects->First[i]); center.X+=p->Position.X; center.Y+=p->Position.Y; center.Z+=p->Position.Z; }
    const float reciprocal=1.0f/static_cast<float>(count(*objects)); center.X*=reciprocal; center.Y*=reciprocal; center.Z*=reciprocal;
    Vec3_XV target; Clamp_Target_Position_WP(order,&target.X,nullptr);
    auto& sortState=engine::modes::Formation_Sort_State();sortState.Origin[0]=center.X;sortState.Origin[1]=center.Y;sortState.Origin[2]=center.Z;
    auto* direction=reinterpret_cast<Vec3_XV*>(sortState.Direction);*direction={center.X-target.X,center.Y-target.Y,center.Z-target.Z};
    const float magnitude=foundation::Square_Root(direction->Y*direction->Y+direction->X*direction->X+direction->Z*direction->Z);
    if(magnitude>0) { const float inv=1.0f/magnitude; direction->X*=inv; direction->Y*=inv; direction->Z*=inv; }
    sortState.Direction[0]=direction->X;sortState.Direction[1]=direction->Y;sortState.Direction[2]=direction->Z;
    Sort_Pointers_By_Callback_VP(objects->First,objects->Last,static_cast<std::int64_t>(count(*objects)),engine::modes::Compare_Formation_Projection);
    Placement_Map_XV map; Initialize_Placement_Map_XV(map,nullptr);
    game_stl::Vector<void*> pending{nullptr,nullptr,nullptr};
    for(std::uint32_t i=0;i<count(*objects);++i) {
        void* original=objects->First[i]; if(!original)continue; auto* p=resolve(original); if(!p)continue;
        bool accept;
        if(!Has_Mask_Bits_SD(order,2)) {
            accept=(Object_Targeting_Query_OT(p,order->Target,reinterpret_cast<std::uintptr_t>(order->Context))&0xff)!=0;
            if(accept)accept=(Query_Targeting_At_Object_OS(p,order->Target,order->Context)&0xff)==0;
        } else {
            float radius=Get_Object_Scale_WI(p->Type,p); const float limit=*engine::config::Game_Constants_Field<float,0x11ec0>(); radius=radius<limit?radius:limit;
            const float radius_squared=radius*radius; float position[4]; auto* point=Clamp_Position_To_Mode_PT(order,position,p);
            const float dx=point[0]-p->Position.X,dy=point[1]-p->Position.Y; accept=radius_squared>=dx*dx+dy*dy;
        }
        if(accept) {
            Placement_Order_XV translated;
            std::memcpy(translated.Options,order->Options,0x58);
            translated.Translation={p->Position.X-target.X,p->Position.Y-target.Y,p->Position.Z-target.Z};
            Set_Unit_Order_UU(original,&translated,1);
            struct Key { std::uint32_t Identity; Vec3_XV Position; } key{p->Identity,p->Position};
            std::uint8_t result[80]; Insert_Integer_Quad_NN(&map,result,&key);
            if(accepted->Last==accepted->End)Insert_Qword_SV(accepted,accepted->Last,&original); else *accepted->Last++=original;
        } else {
            if(pending.Last==pending.End)Insert_Qword_SV(&pending,pending.Last,&original); else *pending.Last++=original;
        }
    }
    game_stl::Vector<std::uint32_t> radii{nullptr,nullptr,nullptr};
    for(std::uint32_t i=0;i<count(*objects);++i) {
        if(!objects->First[i])continue; auto* p=resolve(objects->First[i]); if(!p)continue;
        const auto bits=p->Identity; if(radii.Last==radii.End)Insert_Dword_Reallocate_TA(&radii,radii.Last,&bits);else *radii.Last++=bits;
    }
    const auto pending_count=count(pending);
    if(static_cast<std::uint64_t>(objects->End-objects->First)<pending_count)Reset_Qword_Capacity_SW(objects,pending_count);
    foundation::Move_Bytes(objects->First,pending.First,pending_count*8);
    objects->Last=objects->First+pending_count;
    float threshold=100000.0f,best=0;
    while(count(pending)) {
        auto maximum=reimpl::original<std::uint32_t(*)(void*,void*,float,void*)>(0x1405d1a50)(self,&pending,std::fabs(threshold),order);
        const auto pending_size=static_cast<std::uint32_t>(count(pending)); maximum=(std::min)(maximum,pending_size);
        std::uint32_t lower=0,upper=maximum+1; bool first=true; float threshold_out=threshold;
        auto* begin=pending.First; auto* end=pending.Last;
        for(;;) {
            const auto candidate=first?upper-1:(upper+lower)>>1; first=false;
            if(candidate<=lower || candidate>=upper)break;
            Placement_Map_XV clone; Initialize_Placement_Map_XV(clone,&map);
            Insert_Integer_Quad_Range_NN(&clone,map.Head->Next,map.Head);
            const auto result=Place_Formation_On_Arc_XS(self,begin,begin+candidate,order,&center.X,threshold,&threshold_out,reinterpret_cast<std::uintptr_t>(&radii),&clone);
            foundation::Destroy_Trivial_Hash_Map32(&clone);
            if(result&0xff)lower=candidate;else upper=candidate;
        }
        if(!lower)threshold=threshold_out-200.0f;
        else {
            Place_Formation_On_Arc_XS(self,begin,begin+lower,order,&center.X,threshold,&threshold_out,reinterpret_cast<std::uintptr_t>(&radii),&map);
            foundation::Move_Bytes(begin,begin+lower,static_cast<std::uint64_t>(end-(begin+lower))*8);
            pending.Last=begin+(end-(begin+lower)); threshold=threshold_out;
        }
        // maxss chooses its second operand for unordered inputs and equal zeros.
        best=threshold>best?threshold:best;
        if(threshold < -best && count(pending)) { output[0]=0; output[1]=0; output[2]=0; goto cleanup; }
    }
    output[2]=target.Z-center.Z; output[1]=target.Y-center.Y; output[0]=target.X-center.X;
cleanup:
    if(radii.First)game_stl::Deallocate_Bytes(radii.First,static_cast<std::uint64_t>(radii.End-radii.First)*4);
    if(pending.First)game_stl::Deallocate_Bytes(pending.First,static_cast<std::uint64_t>(pending.End-pending.First)*8);
    foundation::Destroy_Trivial_Hash_Map32(&map);
    return output;
}
REIMPL_REPLACE(0x1405d2060,leaf::Group_Formation_Placement_XV);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65f000(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Signed_Object_Value_XV(self,context,const_cast<double*>(output)))!=0;}
}
