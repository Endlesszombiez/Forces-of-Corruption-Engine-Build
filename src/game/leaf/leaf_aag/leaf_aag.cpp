#include "game/application/development_session.hpp"
#include <new>
#include "game/application/space_restore_trace.hpp"
#include "game/ui/battle_load_controls.hpp"
#include "game/ui/battle_load.hpp"
#include "game/gameobject/object_search.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/gameobject/batch_operation.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/render/render_features.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/xml/document.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/modes/mode_storage.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xe/leaf_api_xe.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include <windows.h>
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <intrin.h>

namespace {
// Original names unknown. Fields below follow the loads in 0x140567110,
// 0x140433dd0, and 0x140719000.
struct Object_AAG {
    void** VTable;
    std::uint8_t Pad08[0x48];
    std::uint32_t Id;
    std::uint8_t Pad54[4];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x1c];
    float X, Y;
    std::uint8_t Pad80[0x70];
    void* TargetState;
    std::uint8_t Padf8[8];
    void* Component;
    std::uint8_t Pad108[8];
    void* Members;
    std::uint8_t Pad118[0x224];
    std::int8_t ProjectileBehavior;
    std::uint8_t Pad33d[0xb];
    std::int8_t TeamBehavior;
    std::uint8_t Pad349[0x2f];
    std::int32_t Duration;
    std::uint8_t Pad37c[0x20];
    std::uint32_t EffectId;
};
static_assert(offsetof(Object_AAG,Id)==0x50);
static_assert(offsetof(Object_AAG,Owner)==0x58);
static_assert(offsetof(Object_AAG,X)==0x78);
static_assert(offsetof(Object_AAG,Y)==0x7c);
static_assert(offsetof(Object_AAG,TargetState)==0xf0);
static_assert(offsetof(Object_AAG,Component)==0x100);
static_assert(offsetof(Object_AAG,Members)==0x110);
static_assert(offsetof(Object_AAG,ProjectileBehavior)==0x33c);
static_assert(offsetof(Object_AAG,TeamBehavior)==0x348);
static_assert(offsetof(Object_AAG,Duration)==0x378);
static_assert(offsetof(Object_AAG,EffectId)==0x39c);
struct Target_State_AAG { void* Unknown; void* Target; };
static_assert(offsetof(Target_State_AAG,Target)==8);
struct Behavior_AAG {
    void** VTable;
    std::uint8_t Pad08[0x20];
    Object_AAG* Object;
};
static_assert(offsetof(Behavior_AAG,Object)==0x28);
struct Effect_Type_AAG {
    std::uint8_t Pad00[0x100];
    void* Effect;
    game_stl::String Names;
    std::uint8_t Pad128[0x20];
    void* Attachment;
    std::uint8_t Pad150[0x28];
    float Duration;
};
static_assert(offsetof(Effect_Type_AAG,Effect)==0x100);
static_assert(offsetof(Effect_Type_AAG,Names)==0x108);
static_assert(offsetof(Effect_Type_AAG,Attachment)==0x148);
static_assert(offsetof(Effect_Type_AAG,Duration)==0x178);
struct Duration_AAG { std::uint8_t Pad00[0x28]; float Value; };
static_assert(offsetof(Duration_AAG,Value)==0x28);
struct Fleet_List_AAG { std::uint8_t Pad00[0x10]; void** Items; std::int32_t Count; };
static_assert(offsetof(Fleet_List_AAG,Items)==0x10);
static_assert(offsetof(Fleet_List_AAG,Count)==0x18);
struct Fleet_Object_AAG { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x64]; Fleet_List_AAG* Fleet; };
static_assert(offsetof(Fleet_Object_AAG,Owner)==0x58);
static_assert(offsetof(Fleet_Object_AAG,Fleet)==0xc0);
struct Fleet_Behavior_AAG { std::uint8_t Pad00[0x28]; void* Object; };
static_assert(offsetof(Fleet_Behavior_AAG,Object)==0x28);
struct Render_Owner_AAG { std::uint8_t Pad00[0x320]; void* Scene; };
static_assert(offsetof(Render_Owner_AAG,Scene)==0x320);
struct Lua_Bool_AAG { void** VTable; std::uint32_t References; std::uint8_t Pad0c[4]; std::uint8_t Value; std::uint8_t Pad11[7]; };
static_assert(sizeof(Lua_Bool_AAG)==0x18);
static_assert(offsetof(Lua_Bool_AAG,References)==8);
static_assert(offsetof(Lua_Bool_AAG,Value)==0x10);
struct Lua_Result_AAG { std::uint8_t Pad00[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Result_AAG,Values)==0x10);
struct Move_State_AAG { std::uint8_t Pad00[0x48]; std::uint32_t Category; std::uint8_t Pad4c; std::uint8_t Ready; };
static_assert(offsetof(Move_State_AAG,Category)==0x48);
static_assert(offsetof(Move_State_AAG,Ready)==0x4d);
struct Move_Record_AAG { std::uint8_t Pad00[0x20]; Move_State_AAG* State; float Time; };
static_assert(offsetof(Move_Record_AAG,State)==0x20);
static_assert(offsetof(Move_Record_AAG,Time)==0x28);
struct Move_Owner_AAG { std::uint8_t Pad00[0x40]; std::uint8_t Done; std::uint8_t Pad41; std::uint8_t Update; std::uint8_t Pad43[0xd]; void* Target; Move_Record_AAG* Record; };
static_assert(offsetof(Move_Owner_AAG,Done)==0x40);
static_assert(offsetof(Move_Owner_AAG,Update)==0x42);
static_assert(offsetof(Move_Owner_AAG,Target)==0x50);
static_assert(offsetof(Move_Owner_AAG,Record)==0x58);
struct Ability_AAG { void** VTable; std::uint8_t Pad08[0x10]; game_stl::String Name; std::uint8_t Pad38[0x138]; Target_State_AAG* State; };
static_assert(offsetof(Ability_AAG,Name)==0x18);
static_assert(offsetof(Ability_AAG,State)==0x170);
struct Entry_List_AAG { void** Data; std::uint64_t Size; };
static_assert(offsetof(Entry_List_AAG,Data)==0);
static_assert(offsetof(Entry_List_AAG,Size)==8);
struct Id_Record_AAG { std::uint8_t Pad00[0x10]; std::uint32_t Id; };
static_assert(offsetof(Id_Record_AAG,Id)==0x10);
struct Mode_AAG { std::uint8_t Pad00[0x18]; void* Registry; };
static_assert(offsetof(Mode_AAG,Registry)==0x18);
}

// Partial layout evidenced by the assigned routine loads and stores.
struct Space_Mode_AAG {
    std::uint8_t Pad0[0x320];
    void* Scene;
    void* Camera;
    void* Extra;
    std::uint8_t Pad338[0x8];
    std::uint8_t Map[0x40];
    void* Formation;
    void* Waypoints;
};
static_assert(offsetof(Space_Mode_AAG,Scene)==0x320);
static_assert(offsetof(Space_Mode_AAG,Camera)==0x328);
static_assert(offsetof(Space_Mode_AAG,Extra)==0x330);
static_assert(offsetof(Space_Mode_AAG,Map)==0x340);
static_assert(offsetof(Space_Mode_AAG,Formation)==0x380);
static_assert(offsetof(Space_Mode_AAG,Waypoints)==0x388);
// Partial layout evidenced by the assigned routine loads and stores.
struct Movement_Order_AAG {
    float Position[3];
    std::uint8_t Padc[0x1c];
    void* Target;
    std::uint8_t Pad30[0x18];
    std::uint32_t Flags;
    std::uint8_t Pad4c[0x1c];
};
static_assert(offsetof(Movement_Order_AAG,Position)==0x0);
static_assert(offsetof(Movement_Order_AAG,Target)==0x28);
static_assert(offsetof(Movement_Order_AAG,Flags)==0x48);
static_assert(sizeof(Movement_Order_AAG)==0x68);
// Partial layout evidenced by the assigned routine loads and stores.
struct Movement_Controller_AAG {
    std::uint8_t Pad0[0x10];
    game_stl::Vector<void*> Objects;
    std::uint8_t Pad28[0xd0];
    game_stl::Vector<Movement_Order_AAG> Orders;
    std::uint8_t Pad110[0xc0];
    std::uint32_t DistanceState;
    std::uint8_t Pad1d4[0x6c];
    std::uint8_t SingleOrder;
};
static_assert(offsetof(Movement_Controller_AAG,Objects)==0x10);
static_assert(offsetof(Movement_Controller_AAG,Orders)==0xf8);
static_assert(offsetof(Movement_Controller_AAG,DistanceState)==0x1d0);
static_assert(offsetof(Movement_Controller_AAG,SingleOrder)==0x240);
// Partial layout evidenced by the assigned routine loads and stores.
struct Type_Timeout_AAG {
    std::uint8_t Pad0[0xa4];
    std::uint8_t AllowTimeout;
};
static_assert(offsetof(Type_Timeout_AAG,AllowTimeout)==0xa4);
// Partial layout evidenced by the assigned routine loads and stores.
struct Typed_Object_AAG {
    std::uint8_t Pad0[0x58];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x23c];
    Type_Timeout_AAG* Type;
};
static_assert(offsetof(Typed_Object_AAG,Owner)==0x58);
static_assert(offsetof(Typed_Object_AAG,Type)==0x298);
// Partial layout evidenced by the assigned routine loads and stores.
// Stack destination spans rsp+0x40..0xb0 in 0x1404234d0. The
// copy callee 0x14040d880 writes through offset 0x63.
struct Full_Order_AAG {
    float Position[3];
    std::uint8_t Padc[0x18];
    std::uint32_t Mode;
    void* Target;
    std::uint8_t Pad30[0x40];
};
static_assert(offsetof(Full_Order_AAG,Position)==0x0);
static_assert(offsetof(Full_Order_AAG,Mode)==0x24);
static_assert(offsetof(Full_Order_AAG,Target)==0x28);
static_assert(sizeof(Full_Order_AAG)==0x70);
// Partial layout evidenced by the assigned routine loads and stores.
struct Command_Owner_AAG {
    std::uint8_t Pad0[0x20b4];
    std::int32_t Mode;
    void* Pending;
    std::uint8_t Pad20c0[0x18];
    void* Control;
    std::uint8_t Pad20e0[0xc0];
    void* Selection;
};
static_assert(offsetof(Command_Owner_AAG,Mode)==0x20b4);
static_assert(offsetof(Command_Owner_AAG,Pending)==0x20b8);
static_assert(offsetof(Command_Owner_AAG,Control)==0x20d8);
static_assert(offsetof(Command_Owner_AAG,Selection)==0x21a0);
// Partial layout evidenced by the assigned routine loads and stores.
struct Wrapper_AAG {
    std::uint8_t Pad0[0x38];
    void* Region;
    std::uint8_t Pad40[0x20];
    void* Object;
};
static_assert(offsetof(Wrapper_AAG,Region)==0x38);
static_assert(offsetof(Wrapper_AAG,Object)==0x60);
// Partial layout evidenced by the assigned routine loads and stores.
struct Lua_Type_AAG {
    std::uint8_t Pad0[0x8];
    Lua_Type_AAG* Base;
};
static_assert(offsetof(Lua_Type_AAG,Base)==0x8);
// Partial layout evidenced by the assigned routine loads and stores.
struct Planet_Object_AAG {
    std::uint8_t Pad0[0x335];
    std::int8_t Planet;
    std::int8_t Fleet;
};
static_assert(offsetof(Planet_Object_AAG,Planet)==0x335);
static_assert(offsetof(Planet_Object_AAG,Fleet)==0x336);
// Partial layout evidenced by the assigned routine loads and stores.
struct Move_Status_AAG {
    std::uint8_t Pad0[0x20];
    std::uint32_t Kind;
};
static_assert(offsetof(Move_Status_AAG,Kind)==0x20);
// Partial layout evidenced by the assigned routine loads and stores.
struct Ribbon_Types_AAG {
    std::uint8_t Pad0[0x80];
    game_stl::String First;
    game_stl::String Second;
};
static_assert(offsetof(Ribbon_Types_AAG,First)==0x80);
static_assert(offsetof(Ribbon_Types_AAG,Second)==0xa0);
// Partial layout evidenced by the assigned routine loads and stores.
struct Ribbon_Owner_AAG {
    std::uint8_t Pad0[0x10];
    Ribbon_Types_AAG* Type;
    void* First;
    void* Second;
};
static_assert(offsetof(Ribbon_Owner_AAG,Type)==0x10);
static_assert(offsetof(Ribbon_Owner_AAG,First)==0x18);
static_assert(offsetof(Ribbon_Owner_AAG,Second)==0x20);
// Partial layout evidenced by the assigned routine loads and stores.
struct Ribbon_Object_AAG {
    std::uint8_t Pad0[0x28];
    void* Bounds;
    std::uint8_t Pad30[0x218];
    float Matrix[12];
    std::uint8_t Pad278[0x28];
    void* Model;
};
static_assert(offsetof(Ribbon_Object_AAG,Bounds)==0x28);
static_assert(offsetof(Ribbon_Object_AAG,Matrix)==0x248);
static_assert(offsetof(Ribbon_Object_AAG,Model)==0x2a0);
// Partial layout evidenced by the assigned routine loads and stores.
struct Bounds_AAG {
    std::uint8_t Pad0[0x14];
    float Height;
};
static_assert(offsetof(Bounds_AAG,Height)==0x14);

namespace leaf {
void Remove_Object_By_Id_AAG(void* self, std::uint32_t id) {
    void* object=collision::Find_Object_By_Id(self,id);
    if (!object) return;
    Mark_Object_For_Removal_ZJ(object);
    // signature from call site 0x1402a62a8: rcx receiver; rdx is vtable scratch.
    (*static_cast<void (***)(void*)>(object))[0](object);
    Remove_Registry_Object_AAA(self,object);
    // signature from call site 0x1402a62be: rcx receiver only, slot 1 release.
    (*static_cast<void (***)(void*)>(object))[1](object);
}
REIMPL_REPLACE(0x1402a6280,leaf::Remove_Object_By_Id_AAG);

void Render_Scene_Cube_AAG(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    void* scene=static_cast<Render_Owner_AAG*>(self)->Scene;
    float position[3]={0,0,0};
    // signature from call site 0x1404d9c3f: rcx loaded receiver, entry rdx/r8/r9 preserved; slot 15.
    using Scene_Fn=void* (*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    void* result=(*static_cast<Scene_Fn**>(scene))[15](scene,pass_rdx,pass_r8,pass_r9);
    Render_Cube_If_Ready_ZZ(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube),*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube_Depth),result,position);
    engine::graphics::Startup_Cube_Generation()=engine::graphics::Render_Target_Generation(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube));
}
REIMPL_REPLACE(0x1404d9c20,leaf::Render_Scene_Cube_AAG);

void Transfer_Fleet_Contents_AAG(void*,void* source,void* destination) {
    if (source==destination) return;
    auto* from=static_cast<Fleet_Object_AAG*>(source);
    auto* to=static_cast<Fleet_Object_AAG*>(destination);
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),from->Owner);
    if (owner!=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),to->Owner)) return;
    auto* list=to->Fleet;
    // signature from call sites 0x140433e35/0x140433e46: rcx receiver, edx=4; slot 2.
    using Get_Fn=void* (*)(void*,std::uint32_t);
    void* old_behavior=(*static_cast<Get_Fn**>(destination))[2](destination,4);
    void* new_behavior=(*static_cast<Get_Fn**>(source))[2](source,4);
    if (!old_behavior || !new_behavior) return;
    while (list->Count!=0) {
        void* object=list->Items[list->Count-1];
        Remove_Fleet_Contained_Object_AAF(old_behavior,static_cast<Fleet_Behavior_AAG*>(old_behavior)->Object,object);
        Attach_Revealed_Unit_WS(new_behavior,object);
    }
}
REIMPL_REPLACE(0x140433dd0,leaf::Transfer_Fleet_Contents_AAG);

std::uint32_t Load_Perception_Chunks_AAG(void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 8: result &= static_cast<std::uint8_t>(Load_Script_Directory_State_AAD(*&engine::ai::Evaluator_Registry_Slot(),reader)); break;
        case 7: {
            void*& grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();
            if(grid) {
                // Destructor slot 0, rcx receiver and edx=1 at 0x1404df8ed.
                using Delete_Fn=void* (*)(void*,std::uint32_t);
                (*static_cast<Delete_Fn**>(grid))[0](grid,1);
            }
            grid=nullptr;
            void* storage=game_stl::Game_New(0xd0);
            grid=storage ? leaf::Construct_Tactical_Perception_Grid(storage) : nullptr;
            result &= static_cast<std::uint8_t>(Load_Tactical_Perception_Grid_UJ(grid,reader));
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1404df890,leaf::Load_Perception_Chunks_AAG);

bool Initialize_Object_Effect_AAG(void* self,void* target) {
    auto* object=static_cast<Object_AAG*>(target);
    if(!object || !object->Component) return false;
    auto* component=static_cast<Object_AAG*>(object->Component);
    auto* type=static_cast<Effect_Type_AAG*>(self);
    float duration;
    if(Has_Unit_Ability_VO(object,0x3f))
        duration=static_cast<Duration_AAG*>(Scan_Records_From_Index_Entry(object,0x3f))->Value;
    else duration=type->Duration;
    component->Duration=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration));
    if(!type->Effect) {
        component->EffectId=0x3fffff;
        Create_Object_Blob_UO(self,target);
    } else {
        game_stl::String name;
        Select_Hierarchy_Name_ST(self,&name,target,&type->Names);
        auto* effect=static_cast<Object_AAG*>(Create_Attached_Effect_AAA(target,type->Effect,name.Size ? name.c_str() : nullptr));
        component->EffectId=effect ? effect->Id : 0x3fffff;
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    }
    reimpl::original<bool (*)(void*,void*,void*)>(0x14048e810)(self,target,type->Attachment);
    Append_Radius_Object_JC(target);
    return true;
}
REIMPL_REPLACE(0x140719000,leaf::Initialize_Object_Effect_AAG);

void* Get_Move_Completion_AAG(void* self) {
    auto* owner=static_cast<Move_Owner_AAG*>(self);
    void* task=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));
    auto* value=static_cast<Lua_Bool_AAG*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c58)(0x18));
    if(!value) return nullptr;
    if(owner->Record && owner->Record->State && owner->Record->State->Ready==1 && 0.0f>=owner->Record->Time) {
        if(owner->Update) Move_Selected_Behaviors_AAE(self,owner->Target,0,owner->Record->State->Category);
        else owner->Done=1;
    }
    std::uint8_t done=1;
    if(!owner->Done && static_cast<std::int32_t>(TaskForce_Get_Unit_Count_SF(task))!=0) done=0;
    // Checked RTTI: LuaValue<bool,5>, vtable 0x140855a60.
    engine::lua::Initialize_Bool_Header(value);
    value->References=0;
    value->Value=done;
    auto* result=static_cast<Lua_Result_AAG*>(reinterpret_cast<void*>(luascript::Alloc_Lua_Table()));
    // signature from call sites 0x1407395a4/5b9/5c6/5f0: rcx only, slots 0 AddRef/1 Release.
    using Ref_Fn=void (*)(void*);
    (*reinterpret_cast<Ref_Fn**>(value))[0](value);
    if(result->Values.Last!=result->Values.End) {
        *result->Values.Last=value;
        (*reinterpret_cast<Ref_Fn**>(value))[0](value);
        ++result->Values.Last;
    } else {
        void* entry=value;
        Insert_Ref_Vector_TB(&result->Values,result->Values.Last,&entry);
    }
    (*reinterpret_cast<Ref_Fn**>(value))[1](value);
    return result;
}
REIMPL_REPLACE(0x1407394f0,leaf::Get_Move_Completion_AAG);

bool Prefer_Target_AAG(void* self,void* candidate,float rating,void* previous,float previous_rating) {
    if(!candidate || rating==-1.0f) return false;
    if(previous_rating==-1.0f || !previous) return true;
    auto* behavior=static_cast<Behavior_AAG*>(self);
    auto* state=static_cast<Target_State_AAG*>(behavior->Object->TargetState);
    if(!state) return false;
    // signature from call site 0x140567187: rcx=self, entry rdx=candidate and r9=previous;
    // xmm2=rating remains defined. Rule 6 therefore preserves those parameter positions.
    using Check_Fn=bool (*)(void*,void*,float,void*);
    if((*static_cast<Check_Fn**>(self))[0x108/8](self,candidate,rating,previous) && state->Target==previous) return false;
    const float old_progress=Get_Clamped_Progress_BW(previous);
    const bool old_low=*engine::config::Game_Constants_Field<float,0x11b38>()>=old_progress;
    const float new_progress=Get_Clamped_Progress_BW(candidate);
    const bool new_low=*engine::config::Game_Constants_Field<float,0x11b38>()>=new_progress;
    if(old_low!=new_low) return !old_low;
    if(previous_rating>rating) return true;
    auto* source=behavior->Object;
    if(source->TeamBehavior!=-1) source=static_cast<Object_AAG*>(Get_First_Node_Link(source->Members));
    if(source && source->ProjectileBehavior!=-1) {
        const auto a=Probe_Projectile_AAA(source,previous,nullptr);
        const auto b=Probe_Projectile_AAA(source,candidate,nullptr);
        if(static_cast<std::uint8_t>(a)!=static_cast<std::uint8_t>(b)) return static_cast<std::uint8_t>(a)==0;
    }
    source=behavior->Object;
    auto* a=static_cast<Object_AAG*>(candidate);
    auto* b=static_cast<Object_AAG*>(previous);
    const float ay=a->Y-source->Y, ax=a->X-source->X;
    const float by=b->Y-source->Y, bx=b->X-source->X;
    return by*by+bx*bx > ax*ax+ay*ay;
}
REIMPL_REPLACE(0x140567110,leaf::Prefer_Target_AAG);

bool Begin_Ability_AAG(void* self,void* target,void* source) {
    auto* ability=static_cast<Ability_AAG*>(self);
    // signature from call site 0x14070499b: entry rcx,rdx,r8 remain defined, slot 5 returns AL.
    using Ready_Fn=bool (*)(void*,void*,void*);
    if(!(*static_cast<Ready_Fn**>(self))[5](self,target,source)) return false;
    auto* object=static_cast<Object_AAG*>(target);
    if(!object->Component) return false;
    // signature from call site 0x1407049bf: rcx target, edx=9, slot 2 returns pointer.
    using Get_Fn=void* (*)(void*,std::uint32_t);
    if(!(*static_cast<Get_Fn**>(target))[2](target,9)) return false;
    if(object->Component) {
        auto* list=static_cast<Entry_List_AAG*>(Find_Crc_Keyed_Entry(object->Component,*reinterpret_cast<std::string*>(&ability->Name)));
        if(list->Size) {
            auto* record=static_cast<Id_Record_AAG*>(*static_cast<void**>(list->Data));
            void* found=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_AAG*,0x38>())->Registry,record->Id);
            if(found) {
                if(found==source) return true;
                Remove_Ability_29_AAB(self,target,found);
            }
        }
    }
    return Begin_Special_Ability_ZT(self,target,source,ability->State->Target)!=0;
}
REIMPL_REPLACE(0x140704980,leaf::Begin_Ability_AAG);
}


namespace leaf {
void* Destroy_Space_Mode_AAG(void* self,std::uint32_t flags) {
    auto* mode=static_cast<Space_Mode_AAG*>(self);
    // SpaceModeClass RTTI, vtable from RIP at 0x1404d6eaf.
    *static_cast<const void**>(self)=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data();
    engine::modes::Clear_Space_Player_Settings(self);
    using Delete_Fn=void* (*)(void*,std::uint32_t);
    // signature from call sites 0x1404d6ee8/0x1404d6f16: rcx receiver, edx=1, destructor slot 0.
    if(mode->Formation) {
        Clear_Formation_Vector_AAB(mode->Formation);
        if(mode->Formation) (*static_cast<Delete_Fn**>(mode->Formation))[0](mode->Formation,1);
        mode->Formation=nullptr;
    }
    if(mode->Waypoints) {
        Clear_Waypoint_Collections_VV(mode->Waypoints);
        if(mode->Waypoints) (*static_cast<Delete_Fn**>(mode->Waypoints))[0](mode->Waypoints,1);
        mode->Waypoints=nullptr;
    }
    // signature from call sites 0x1404d6f2e/47/6c/7e/90: rcx only, smart-pointer slot 1.
    using Release_Fn=void (*)(void*);
    if(mode->Camera) { (*static_cast<Release_Fn**>(mode->Camera))[1](mode->Camera); mode->Camera=nullptr; }
    if(mode->Scene) { (*static_cast<Release_Fn**>(mode->Scene))[1](mode->Scene); mode->Scene=nullptr; }
    engine::modes::Destroy_Space_Mode_Collections(self);
    if(mode->Extra) (*static_cast<Release_Fn**>(mode->Extra))[1](mode->Extra);
    if(mode->Camera) (*static_cast<Release_Fn**>(mode->Camera))[1](mode->Camera);
    if(mode->Scene) (*static_cast<Release_Fn**>(mode->Scene))[1](mode->Scene);
    GameModeClass_Destroy_RO(self);
    if(flags&1) game_stl::Game_Delete(self,0x3c8);
    return self;
}
REIMPL_REPLACE(0x1404d6ea0,leaf::Destroy_Space_Mode_AAG);

bool Check_Final_Movement_Order_AAG(void* self) {
    auto* controller=static_cast<Movement_Controller_AAG*>(self);
    auto count=controller->Orders.Last-controller->Orders.First;
    if(static_cast<std::int32_t>(count)==1) controller->SingleOrder=1;
    auto* flags=count ? &controller->Orders.Last[-1].Flags : reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(foundation::Last_Formation_Order_Fallback()) + 0x48);
    if(*flags&0x20) *flags &= ~std::uint32_t{0x20};
    count=controller->Orders.Last-controller->Orders.First;
    if(static_cast<std::int32_t>(count)==1 && static_cast<std::int32_t>(controller->Objects.Last-controller->Objects.First)!=0) {
        auto* order=count ? controller->Orders.Last-1 : static_cast<Movement_Order_AAG*>(foundation::Last_Formation_Order_Fallback());
        if(order->Target) {
            float position[4];
            auto* object=static_cast<Typed_Object_AAG*>(Nearest_Eligible_To_Centroid_PZ(&controller->Objects,position));
            const bool timeout=leaf::Timeout_Check_Field_2BC_Entry(order->Target);
            const bool exempt=timeout && (!object || !object->Type->AllowTimeout);
            float destination[6];
            Clamp_Offset_Position_To_Mode_PY(order,destination,object);
            if(object && (exempt || Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),object->Owner,order->Target,1))) {
                const float dy=destination[1]-position[1],dx=destination[0]-position[0];
                const float distance=foundation::Square_Root(dy*dy+dx*dx);
                if(40.0f>distance) {
                    Full_Order_AAG copy;
                    Copy_Record_64_JR(&copy,order);
                    copy.Position[0]=position[0];copy.Position[1]=position[1];copy.Position[2]=position[2];
                    copy.Mode=1;copy.Target=nullptr;
                    Set_Unit_Order_UU(self,&copy,1);
                } else controller->DistanceState=0;
                return false;
            }
        }
    }
    return !Check_Movement_Completion_AAE(self);
}
REIMPL_REPLACE(0x1404234d0,leaf::Check_Final_Movement_Order_AAG);

void Execute_Command_Selection_AAG(void* self,void* control) {
    auto* command=static_cast<Command_Owner_AAG*>(self);
    if(!command->Mode) return;
    auto slot=[](void* object,std::int32_t index) { return reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(object),index)); };
    using Query_Fn=void* (*)(void*,std::uint32_t);
    using Hide_Fn=void (*)(void*,std::uint8_t);
    // signature from call sites 0x1402e542e/0x1402e5516: rcx receiver, edx behavior id, slot 2.
    // signature from call sites 0x1402e546c/0x1402e54be: rcx receiver, dl=1, slot 15.
    if(command->Mode==2) {
        void* object=slot(control,0);
        if(object) {
            void* behavior=(*static_cast<Query_Fn**>(object))[2](object,0x2b);
            if(!behavior) return;
            Sell_Object_Event_YE(behavior,object);
        }
        command->Mode=0;command->Pending=nullptr;
        void* widget=engine::ui::Named_Binding(0x210);
        if(widget) (*static_cast<Hide_Fn**>(widget))[15](widget,1);
        if(control==command->Control) {
            if(command->Control) { BaseComponent_Destroy_SF(command->Control);game_stl::Game_Delete(command->Control,0xc8); }
            command->Control=nullptr;command->Selection=nullptr;
        } else {
            Set_Pointer_Slot_RX(control,nullptr,0);
            (*static_cast<Hide_Fn**>(control))[15](control,1);
        }
    } else {
        const auto key=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(slot(control,0)));
        void* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),key);
        void* object=slot(control,1);
        if(type && object) {
            if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x2a,-1)) return;
            void* behavior=(*static_cast<Query_Fn**>(object))[2](object,0x29);
            if(!behavior) return;
            const auto player=reimpl::original<std::int32_t (*)(void*)>(0x140294a70)(::players::Primary_Field<void>());
            Issue_Tactical_Build_AAA(behavior,object,type,player);
            Detach_Player_Membership_RH((*engine::modes::Manager_Field<Mode_AAG*,0x38>())->Registry,object,static_cast<Object_AAG*>(object)->Owner,0);
        }
        CommandBar_Set_Selection_OT(self,0,0);
    }
}
REIMPL_REPLACE(0x1402e53e0,leaf::Execute_Command_Selection_AAG);

void* Move_Galactic_Wrapper_AAG(void* self,void* script,void* parameters) {
    auto* wrapper=static_cast<Wrapper_AAG*>(self);
    if(!wrapper->Object) return nullptr;
    auto* args=static_cast<Lua_Result_AAG*>(parameters);
    auto count=args->Values.Last-args->Values.First;
    if(count!=1) {
        Script_Error_VR(script,"GameObjectWrapper::Move_Galactic -- invalid number of parameters.  Expected 1, got %d.",count);
        return nullptr;
    }
    using Type_Fn=Lua_Type_AAG* (*)(void*);
    using Ref_Fn=void (*)(void*);
    auto cast=[](void* object,std::uintptr_t type) -> void* {
        if(!object) return nullptr;
        // signature from call sites 0x14057d935/967: rcx object only, slot 4 type chain.
        auto* node=(*static_cast<Type_Fn**>(object))[4](object);
        for(;node;node=node->Base) if(node==reimpl::at<Lua_Type_AAG>(type)) return object;
        return nullptr;
    };
    void* region=cast(*args->Values.First,0x140a44280);
    if(region) (*static_cast<Ref_Fn**>(region))[0](region); // 0x14057d9ab: rcx only, AddRef slot 0.
    void* planet_wrapper=cast(*args->Values.First,0x140a43b18);
    if(planet_wrapper) (*static_cast<Ref_Fn**>(planet_wrapper))[0](planet_wrapper); // 0x14057d9b5: rcx only, AddRef slot 0.
    void* planet=nullptr;
    if(region && static_cast<Wrapper_AAG*>(region)->Region) {
        void* inner=static_cast<Wrapper_AAG*>(region)->Region;
        // signature from call site 0x14057d99d: rcx inner only, slot 6 returns pointer.
        using Get_Fn=void* (*)(void*);
        planet=(*static_cast<Get_Fn**>(inner))[6](inner);
    } else if(planet_wrapper) planet=static_cast<Wrapper_AAG*>(planet_wrapper)->Object;
    void* result=nullptr;
    if(!planet || static_cast<Planet_Object_AAG*>(planet)->Planet==-1)
        Script_Error_VR(script,"GameObjectWrapper::Move_Galactic -- invalid type for parameter 1.  Expected planet.");
    else if(static_cast<Planet_Object_AAG*>(wrapper->Object)->Fleet==-1)
        Script_Error_VR(script,"GameObjectWrapper::Move_Galactic -- this function is only valid on fleets.");
    else {
        void* memory=game_stl::Game_New(0x60);
        auto* status=memory ? static_cast<Move_Status_AAG*>(reimpl::original<void* (*)(void*)>(0x1406aeb20)(memory)) : nullptr;
        status->Kind=0x808;
        void* destination=Wrap_Game_Object_RP(planet,script,1);
        Attach_Movement_Hop_AAC(status,script,self,destination,5);
        result=reimpl::original<void* (*)(void*,void*)>(0x140256d40)(self,status);
    }
    // signature from call sites 0x14057da61/6f: rcx only, Release slot 1.
    if(planet_wrapper) (*static_cast<Ref_Fn**>(planet_wrapper))[1](planet_wrapper);
    if(region) (*static_cast<Ref_Fn**>(region))[1](region);
    return result;
}
REIMPL_REPLACE(0x14057d8c0,leaf::Move_Galactic_Wrapper_AAG);

void Update_Object_Ribbons_AAG(void* self,void* target,std::int32_t state) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return;
    // signature from call site 0x1405f001e: rcx mode, entry rdx=target and r8d=state, slot 32.
    using Tactical_Fn=void* (*)(void*,void*,std::int32_t);
    void* tactical=(*static_cast<Tactical_Fn**>(mode))[32](mode,target,state);
    if(!tactical) return;
    using Get_Fn=void* (*)(void*);
    // signature from call site 0x1405f003b: rcx tactical only; rdx is vtable scratch, slot 15.
    void* scene=(*static_cast<Get_Fn**>(tactical))[15](tactical);
    void* terrain=engine::graphics::Scene_Root<void*>(scene);
    if(!terrain) return;
    auto* object=static_cast<Ribbon_Object_AAG*>(target);
    auto* owner=static_cast<Ribbon_Owner_AAG*>(self);
    float matrix[12];std::memcpy(matrix,object->Matrix,sizeof matrix);
    float x=matrix[3],y=matrix[7];
    float z=Terrain_Bilinear_Height_CE(terrain,x,y);
    // signature from call site 0x1405f0142: rcx=&target.Bounds, slot 1; xmm1/2 clobbered by terrain call.
    auto* bounds=static_cast<Bounds_AAG*>((*reinterpret_cast<Get_Fn**>(&object->Bounds))[1](&object->Bounds));
    if((matrix[11]-bounds->Height)-z>2.0f) state=0;
    bool fallback=true;
    if(owner->Type->First.Size && owner->Type->Second.Size && object->Model) {
        void* model=object->Model;
        using Ref_Fn=void (*)(void*);
        // signature from call sites 0x1405f01a7/2a0/2ab: rcx model only, slots 0/1.
        (*static_cast<Ref_Fn**>(model))[0](model);
        void* hierarchy=game::Get_Hierarchy_Model(model);
        if(hierarchy) {
            const auto second=Find_Owner_String_Index_RW(hierarchy,owner->Type->Second.c_str());
            const auto first=Find_Owner_String_Index_RW(hierarchy,owner->Type->First.c_str());
            if(first>=0 && second>=0) {
                fallback=false;
                if(alHModel_Copy_Matrix_NF(hierarchy,second,matrix)) {
                    x=matrix[3];y=matrix[7];z=matrix[11];
                    const float point[3]={x,y,z};
                    Update_State_Ribbon_AAF(self,&owner->Second,point,state,terrain);
                }
                if(alHModel_Copy_Matrix_NF(hierarchy,first,matrix)) {
                    const float point[3]={matrix[3],matrix[7],matrix[11]};
                    Update_State_Ribbon_AAF(self,&owner->First,point,state,terrain);
                    (*static_cast<Ref_Fn**>(model))[1](model);
                    return;
                }
            }
        }
        (*static_cast<Ref_Fn**>(model))[1](model);
    }
    if(fallback) { const float point[3]={x,y,z};Update_State_Ribbon_AAF(self,&owner->First,point,state,terrain); }
}
REIMPL_REPLACE(0x1405efff0,leaf::Update_Object_Ribbons_AAG);
}

// Original names unknown. These records use the 0x70 stride in 0x1403fae10.
namespace {
struct Type_Record_AAG { std::uint8_t Pad00[0x40]; game_stl::String Name; void* SourceType; void* DestinationType; };
static_assert(sizeof(Type_Record_AAG)==0x70);
static_assert(offsetof(Type_Record_AAG,Name)==0x40);
static_assert(offsetof(Type_Record_AAG,SourceType)==0x60);
static_assert(offsetof(Type_Record_AAG,DestinationType)==0x68);
struct Type_Arrays_AAG {
    std::uint8_t Pad00[0x190]; Type_Record_AAG* Destination; std::int32_t DestinationCount;
    std::uint8_t Pad19c[0xc]; Type_Record_AAG* Source; std::int32_t SourceCount;
};
static_assert(offsetof(Type_Arrays_AAG,Destination)==0x190);
static_assert(offsetof(Type_Arrays_AAG,DestinationCount)==0x198);
static_assert(offsetof(Type_Arrays_AAG,Source)==0x1a8);
static_assert(offsetof(Type_Arrays_AAG,SourceCount)==0x1b0);
struct Planet_Data_AAG {
    std::uint8_t Pad00[0x70]; float OwnerFactor; std::int32_t Owner;
    std::uint8_t Pad78[0x90]; DynamicVectorClass<void*> Types;
};
static_assert(offsetof(Planet_Data_AAG,OwnerFactor)==0x70);
static_assert(offsetof(Planet_Data_AAG,Owner)==0x74);
static_assert(offsetof(Planet_Data_AAG,Types)==0x108);
struct Type_Flag_AAG { std::uint8_t Pad00[0xc3]; std::uint8_t Enabled; };
static_assert(offsetof(Type_Flag_AAG,Enabled)==0xc3);
struct Owner_Record_AAG { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x130]; std::uint8_t Enabled; };
static_assert(offsetof(Owner_Record_AAG,Id)==0x4c);
static_assert(offsetof(Owner_Record_AAG,Enabled)==0x180);
struct Planet_AAG { std::uint8_t Pad00[0xb8]; Planet_Data_AAG* Data; std::uint8_t Padc0[0x1d8]; void* Type; };
static_assert(offsetof(Planet_AAG,Data)==0xb8);
static_assert(offsetof(Planet_AAG,Type)==0x298);
struct Ref_Node_AAG { Ref_Node_AAG* Next; Ref_Node_AAG* Prev; void* Owner; void* Object; };
static_assert(offsetof(Ref_Node_AAG,Prev)==8);
static_assert(offsetof(Ref_Node_AAG,Object)==0x18);
struct Ref_List_AAG {
    void* VTable; Ref_Node_AAG Sentinel; std::uint64_t Count; std::uint32_t Unknown30;
    std::uint32_t Unique; std::int32_t Index; std::uint32_t Pad3c; void* Extra;
};
static_assert(offsetof(Ref_List_AAG,Sentinel)==8);
static_assert(offsetof(Ref_List_AAG,Count)==0x28);
static_assert(offsetof(Ref_List_AAG,Unknown30)==0x30);
static_assert(offsetof(Ref_List_AAG,Unique)==0x34);
static_assert(offsetof(Ref_List_AAG,Index)==0x38);
static_assert(offsetof(Ref_List_AAG,Extra)==0x40);
static_assert(sizeof(Ref_List_AAG)==0x48);
struct Destination_AAG {
    float Position[3]; float Facing[3]; float Offset[3]; std::int32_t Kind;
    void* Target; std::uint64_t Auxiliary; std::uint32_t Value; float Direction[3];
    std::uint32_t Flags,Unknown4c,Unknown50; float Weight; std::uint32_t Unknown58;
    std::uint8_t Options[8]; std::uint32_t Padding;
};
static_assert(offsetof(Destination_AAG,Position)==0);
static_assert(offsetof(Destination_AAG,Facing)==0xc);
static_assert(offsetof(Destination_AAG,Offset)==0x18);
static_assert(offsetof(Destination_AAG,Kind)==0x24);
static_assert(offsetof(Destination_AAG,Target)==0x28);
static_assert(offsetof(Destination_AAG,Auxiliary)==0x30);
static_assert(offsetof(Destination_AAG,Value)==0x38);
static_assert(offsetof(Destination_AAG,Direction)==0x3c);
static_assert(offsetof(Destination_AAG,Flags)==0x48);
static_assert(offsetof(Destination_AAG,Unknown4c)==0x4c);
static_assert(offsetof(Destination_AAG,Unknown50)==0x50);
static_assert(offsetof(Destination_AAG,Weight)==0x54);
static_assert(offsetof(Destination_AAG,Unknown58)==0x58);
static_assert(offsetof(Destination_AAG,Options)==0x5c);
static_assert(sizeof(Destination_AAG)==0x68);
struct Lock_Object_AAG {
    void** VTable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[0x10];
    std::uint8_t Pad28[0x280]; void* Unknown2a8; Lock_Object_AAG* Parent;
    void* Mode; std::uint8_t Pad2c0[0x88]; std::int8_t Team; std::uint8_t Pad349[0x59]; std::uint8_t Flags;
};
static_assert(offsetof(Lock_Object_AAG,Membership)==0x18);
static_assert(offsetof(Lock_Object_AAG,Parent)==0x2b0);
static_assert(offsetof(Lock_Object_AAG,Mode)==0x2b8);
static_assert(offsetof(Lock_Object_AAG,Team)==0x348);
static_assert(offsetof(Lock_Object_AAG,Flags)==0x3a2);
struct Lock_Behavior_AAG { void** VTable; std::uint8_t Pad08[0x20]; Lock_Object_AAG* Object; std::uint32_t Frame; };
static_assert(offsetof(Lock_Behavior_AAG,Object)==0x28);
static_assert(offsetof(Lock_Behavior_AAG,Frame)==0x30);
struct Mode_Frame_AAG { std::uint8_t Pad00[0x20]; Id_Record_AAG* Frame; };
static_assert(offsetof(Mode_Frame_AAG,Frame)==0x20);
struct Team_Members_AAG { std::uint8_t Pad00[0x110]; Fleet_List_AAG* Members; };
static_assert(offsetof(Team_Members_AAG,Members)==0x110);
}

namespace leaf {
void Apply_Planet_Type_Lists_AAG(void*,void* target,void* source) {
    if(!target || !source) return;
    auto* planet=static_cast<Planet_AAG*>(target);
    auto* lists=static_cast<Type_Arrays_AAG*>(source);
    void* type=planet->Type;
    // signature from call site 0x1403fae4c: rcx planet, edx=6, entry r8=source.
    using Query_Fn=void* (*)(void*,std::uint32_t,void*);
    void* behavior=(*static_cast<Query_Fn**>(target))[2](target,6,source);
    if(!behavior) return;
    const auto count=lists->SourceCount;
    for(std::int32_t i=0;i<count;++i) {
        auto& record=lists->Source[i];
        if(record.SourceType!=type) continue;
        void* add=record.DestinationType;
        auto* data=planet->Data;
        if(!static_cast<Type_Flag_AAG*>(add)->Enabled || Planet_Type_List_Contains(data,add)) continue;
        auto& vector=data->Types;
        const auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(vector.VectorMax)<<1)>>1;
        if(vector.ActiveCount>=capacity) {
            const auto grow=capacity/10<10?10:capacity/10;
            Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+grow),0,1);
        }
        vector.Vector[vector.ActiveCount]=add;++vector.ActiveCount;
    }
    const auto destination_count=lists->DestinationCount;
    for(std::int32_t i=0;i<destination_count;++i) {
        auto& record=lists->Destination[i];
        if(record.SourceType!=type || !record.DestinationType) continue;
        void* destination_type=record.DestinationType;
        void* named=Find_Named_Element_Entry((&engine::factions::Primary()),&record.Name);
        if(!named) continue;
        auto* owner=static_cast<Owner_Record_AAG*>(static_cast<void*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),named)));
        if(!owner || !owner->Enabled) continue;
        planet->Data->Owner=owner->Id;planet->Data->OwnerFactor=1.0f;
        Create_Constructed_Object_AAC(behavior,destination_type,target,owner->Id);
        leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(destination_type),0x5e,-1);
    }
}
REIMPL_REPLACE(0x1403fae10,leaf::Apply_Planet_Type_Lists_AAG);

void Move_And_Lock_Orders_AAG(void* self,std::int32_t frames,void* effect) {
    auto* behavior=static_cast<Lock_Behavior_AAG*>(self);
    if(behavior->Object->Flags&0x80) return;
    // signature from call site 0x140636526: rcx self, edx frames, r8 effect, slot 23.
    using Reset_Fn=void (*)(void*,std::int32_t,void*);
    (*static_cast<Reset_Fn**>(self))[23](self,frames,effect);
    behavior->Frame=static_cast<std::uint32_t>(static_cast<Mode_Frame_AAG*>(behavior->Object->Mode)->Frame->Id)+static_cast<std::uint32_t>(frames);
    if(effect) Create_Attached_Object_AAD(behavior->Object,effect);
    float bounds[6];
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x14063655f: rcx mode, rdx=&bounds; slot 63 writes six floats.
    using Bounds_Fn=void (*)(void*,float*);
    (*static_cast<Bounds_Fn**>(mode))[63](mode,bounds);
    float position[3];
    position[0]=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),bounds[0]-bounds[3],bounds[3]+bounds[0]);
    position[1]=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),bounds[1]-bounds[4],bounds[4]+bounds[1]);
    position[2]=0;
    auto* object=behavior->Object;
    auto* parent=object->Parent;
    const bool team=parent && parent->Team!=-1;
    if(team && Get_First_Node_Link(static_cast<Team_Members_AAG*>(static_cast<void*>(parent))->Members)!=object) return;
    Ref_List_AAG list;
    list.VTable=reimpl::at<void>(0x14085b948);
    list.Sentinel.Next=&list.Sentinel;list.Sentinel.Prev=&list.Sentinel;
    list.Sentinel.Owner=nullptr;list.Sentinel.Object=nullptr;
    list.Count=0;list.Unknown30=0;list.Unique=1;list.Index=-999;list.Extra=nullptr;
    Destination_AAG order;
    std::memcpy(order.Position,position,12);
    order.Facing[0]=0;order.Facing[1]=0;order.Facing[2]=0;
    const std::uint32_t invalid=0x5d5e0b6b;
    for(float& component:order.Offset) std::memcpy(&component,&invalid,4);
    order.Kind=1;order.Target=nullptr;order.Auxiliary=0;order.Value=0;
    order.Direction[0]=0;order.Direction[1]=0;order.Direction[2]=0;
    order.Flags=4;order.Unknown4c=0x3f;order.Unknown50=0;
    std::memcpy(&order.Weight,&invalid,4);order.Unknown58=0;
    order.Options[0]=0;order.Options[1]=0;order.Options[2]=0;order.Options[3]=0;
    order.Options[4]=1;order.Options[5]=0;order.Options[6]=0;order.Options[7]=1;
    using Ref_Fn=void (*)(void*);
    auto append=[&list](Lock_Object_AAG* member) {
        if(Attach_Intrusive_Membership_BP(&list,member?member->Membership:nullptr,1)==1)
            (*reinterpret_cast<Ref_Fn**>(member))[0](member); // 0x14063673a/7f6: rcx only, AddRef slot 0.
    };
    if(team) {
        auto* members=static_cast<Team_Members_AAG*>(static_cast<void*>(parent))->Members;
        const auto count=members->Count;
        for(std::int32_t i=0;i<count;++i) append(static_cast<Lock_Object_AAG*>(members->Items[i]));
    } else append(object);
    Move_Object_List_ZL((*engine::modes::Manager_Field<Mode_AAG*,0x38>())->Registry,&list,position,&order,0,0);
    list.VTable=reimpl::at<void>(0x14085b948);
    while(list.Sentinel.Prev!=&list.Sentinel) {
        auto* membership=static_cast<std::uint8_t*>(list.Sentinel.Prev->Object);
        if(!membership || reinterpret_cast<std::uintptr_t>(membership)==0x18) break;
        void* out;
        void* entry=Take_First_Membership(&list,&out);
        if(entry && reinterpret_cast<std::uintptr_t>(entry)!=0x18) {
            // Membership subobject at GameObjectClass+0x18, slot 1 Release; 0x1406367cf/875.
            void* released=static_cast<std::uint8_t*>(entry)-0x18;
            (*static_cast<Ref_Fn**>(released))[1](released);
        }
    }
    Set_Generic_Multi_Linked_List_Vtable_RW(&list);
    if(parent && parent->Team!=-1 && !(parent->Flags&0x80)) { Lock_Current_Orders_ZH(parent,1);parent->Flags|=0x80; }
    Lock_Current_Orders_ZH(behavior->Object,1);behavior->Object->Flags|=0x80;
}
REIMPL_REPLACE(0x1406364e0,leaf::Move_And_Lock_Orders_AAG);
}

namespace {
struct Spawn_Type_AAG { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
static_assert(offsetof(Spawn_Type_AAG,Name)==0xf8);
struct Spawn_Player_AAG { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x310]; void* Objects; };
static_assert(offsetof(Spawn_Player_AAG,Id)==0x4c);
static_assert(offsetof(Spawn_Player_AAG,Objects)==0x360);
struct Spawn_Object_AAG { std::uint8_t Pad00[0xc0]; Fleet_List_AAG* Contents; std::uint8_t Padc8[0x1d0]; Spawn_Type_AAG* Type; };
static_assert(offsetof(Spawn_Object_AAG,Contents)==0xc0);
static_assert(offsetof(Spawn_Object_AAG,Type)==0x298);
struct Spawn_Interface_AAG { std::uint8_t Pad00[0x38]; void* Listener; };
static_assert(offsetof(Spawn_Interface_AAG,Listener)==0x38);
struct Spawn_Metadata_AAG { std::uint8_t Pad00[0x50]; Spawn_Interface_AAG* Interface; };
static_assert(offsetof(Spawn_Metadata_AAG,Interface)==0x50);
struct Spawn_Entry_AAG { Spawn_Metadata_AAG* Metadata; };
static_assert(offsetof(Spawn_Entry_AAG,Metadata)==0);
}
namespace leaf {
void* Spawn_Galactic_Unit_AAG(void* self,void* script,void* parameters) {
    auto* args=static_cast<luascript::LuaTable*>(parameters);
    if(!args||luascript::Param_Count(args)<3) {
        Script_Error_VR(script,"Galactic_Spawn_Unit -- Invalid number of parameters.");return nullptr;
    }
    auto cast=[args](unsigned index,std::uintptr_t type) {
        auto* var=luascript::Param(args,index);
        return var&&luascript::Is_Kind_Of(var,type)?var:nullptr;
    };
    auto* type=static_cast<luascript::GameObjectTypeWrapper*>(cast(0,luascript::type_info::kGameObjectTypeWrapper));
    auto* player=static_cast<luascript::PlayerWrapper*>(cast(2,luascript::type_info::kPlayerWrapper));
    if(!player||!player->Player) { Script_Error_VR(script,"Galactic_Spawn_Unit -- Invalid parameter for player.");return nullptr; }
    if(!type||!type->Type) { Script_Error_VR(script,"Galactic_Spawn_Unit -- Invalid parameter for type.");return nullptr; }
    auto* planet_wrapper=cast(1,luascript::type_info::kGameObjectWrapper);
    auto invalid=[script]() -> void* { Script_Error_VR(script,"Galactic_Spawn_Unit -- Invalid planet parameter.");return nullptr; };
    if(!planet_wrapper) return invalid();
    auto planet=[planet_wrapper]() { return ::engine::lua::Wrapped_Object_Value<void*>(planet_wrapper); };
    if(!planet()) return invalid();
    // signature from call sites 0x1406a2686/26ac: rcx planet, edx=6; r8 holds vtable scratch.
    using Query_Fn=void* (*)(void*,std::uint32_t);
    void* planet_object=planet();
    if(!(*static_cast<Query_Fn**>(planet_object))[2](planet_object,6)) return invalid();
    planet_object=planet();
    if(!planet_object)return invalid();
    void* behavior=(*static_cast<Query_Fn**>(planet_object))[2](planet_object,6);
    if(!behavior||!planet())return invalid();
    const auto* source=static_cast<Spawn_Object_AAG*>(planet());
    auto* planet_type=source->Type;
    auto* unit_type=reinterpret_cast<Spawn_Type_AAG*>(type->Type);
    const auto player_id=reinterpret_cast<Spawn_Player_AAG*>(player->Player)->Id;
    const auto result=Construct_Galactic_Type_AAC(behavior,unit_type,planet(),player_id);
    // Preserve Lua's no-object return for a planet upgrade. Only an object
    // can be unwrapped from a fleet or registered with the AI free store.
    if(result.Starbase_Applied) return nullptr;
    auto* created=static_cast<Spawn_Object_AAG*>(result.Object);
    void* fleet_type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name);
    if(created&&fleet_type&&created->Type==fleet_type) {
        auto* contents=created->Contents;
        created=contents&&contents->Count>0&&contents->Items?static_cast<Spawn_Object_AAG*>(contents->Items[0]):nullptr;
    }
    if(!created) {
        Lua_Warning_WA(script,"Galactic_Spawn_Unit -- Create returned NULL for %s at planet: %s.",
            unit_type->Name.c_str(),planet_type?planet_type->Name.c_str():"");
        return nullptr;
    }
    auto* created_type=created->Type;
    auto* player_object=reinterpret_cast<Spawn_Player_AAG*>(player->Player);
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(player_object&&player_object->Objects&&mode) {
        // The search writes the end iterator on a miss. An AI can have
        // no presence in the current mode, or no initialized free store.
        void* iterator=nullptr;
        Find_Element_Iterator_By_Key_Entry(player_object->Objects,&iterator,reinterpret_cast<std::uint64_t>(mode));
        auto* end=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x40>(player_object->Objects));
        if(iterator&&iterator!=end) {
            auto* presence=static_cast<Spawn_Entry_AAG*>(iterator)->Metadata;
            auto* state=presence?presence->Interface:nullptr;
            if(void* listener=state?state->Listener:nullptr) {
                using Notify_Fn=std::uint32_t (*)(void*,void*);
                (*static_cast<Notify_Fn**>(listener))[20](listener,created);
            }
        }
    }
    // Spawn_Unit returns one Lua array, including for a single object.
    auto* table=luascript::Alloc_Lua_Table();
    if(!table)throw std::bad_alloc();
    table->AddRef();
    return engine::lua::With_Reference(table,[&] {
        auto* wrapped=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(created,script,1));
        if(wrapped)wrapped->AddRef();
        engine::lua::With_Reference(wrapped,[&] {
            if(table->Value.Last==table->Value.End)luascript::Emplace_Reallocate(&table->Value,table->Value.Last,&wrapped);
            else {
                *table->Value.Last++=wrapped;
                if(wrapped)wrapped->AddRef();
            }
        });
        auto* result=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),table);
        static const bool trace=engine::development::Background()&&
            engine::development::Environment("EAW_FORK_STORY_UPDATES")=="1";
        if(trace) {
            const bool bound=table->Value.size()==1&&table->Value.First[0]&&
                engine::lua::Wrapped_Object_Value<void*>(table->Value.First[0])==created;
            std::fprintf(stderr,"Fork galactic spawn: player=%d type=%s entries=%llu bound=%u returned=%u\n",
                player_id,created_type?created_type->Name.c_str():"",static_cast<unsigned long long>(table->Value.size()),
                unsigned(bound),unsigned(result&&result->Value.size()==1&&result->Value.First[0]==table));
            std::fflush(stderr);
        }
        return result;
    });
}
REIMPL_REPLACE(0x1406a2520,leaf::Spawn_Galactic_Unit_AAG);
}

namespace {
struct Effect_Settings_AAG {
    std::uint8_t Pad00[0x11c]; std::int32_t Index;
    std::uint8_t Pad120[0x360]; float Radius;
    std::uint8_t Pad484[0x1fac]; std::uint32_t Kind; float Duration,Value;
    std::uint8_t Pad243c[0xc]; void* Attached; std::uint64_t Mask;
};
static_assert(offsetof(Effect_Settings_AAG,Index)==0x11c);
static_assert(offsetof(Effect_Settings_AAG,Radius)==0x480);
static_assert(offsetof(Effect_Settings_AAG,Kind)==0x2430);
static_assert(offsetof(Effect_Settings_AAG,Duration)==0x2434);
static_assert(offsetof(Effect_Settings_AAG,Value)==0x2438);
static_assert(offsetof(Effect_Settings_AAG,Attached)==0x2448);
static_assert(offsetof(Effect_Settings_AAG,Mask)==0x2450);
struct Effect_Object_AAG {
    std::uint8_t Pad00[0x58]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x64];
    void* Enabled; void* Target; std::uint8_t Padf8[0x1a0]; void* Type;
};
static_assert(offsetof(Effect_Object_AAG,Owner)==0x58);
static_assert(offsetof(Effect_Object_AAG,Position)==0x78);
static_assert(offsetof(Effect_Object_AAG,Enabled)==0xe8);
static_assert(offsetof(Effect_Object_AAG,Target)==0xf0);
static_assert(offsetof(Effect_Object_AAG,Type)==0x298);
struct Mask_Type_AAG { std::uint8_t Pad00[0x1648]; std::uint64_t Mask; };
static_assert(offsetof(Mask_Type_AAG,Mask)==0x1648);
struct Effect_Target_AAG { std::uint8_t Pad00[0x138]; void* Modifiers; };
static_assert(offsetof(Effect_Target_AAG,Modifiers)==0x138);
struct Object_Key_AAG { std::uint32_t Id; std::uint32_t Padding; void* Type; std::uint64_t Value; std::int32_t Index; std::uint8_t Pad1c[0x44]; };
static_assert(offsetof(Object_Key_AAG,Id)==0);
static_assert(offsetof(Object_Key_AAG,Type)==8);
static_assert(offsetof(Object_Key_AAG,Value)==0x10);
static_assert(offsetof(Object_Key_AAG,Index)==0x18);
static_assert(sizeof(Object_Key_AAG)==0x60);
struct Player_Id_AAG { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x34]; std::uint32_t Category; };
static_assert(offsetof(Player_Id_AAG,Id)==0x4c);
static_assert(offsetof(Player_Id_AAG,Category)==0x84);
// Win32 import slots resolved from the calls in 0x1404c6950.
void* Process_Heap_AAG() { return (*reimpl::at<HANDLE (WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Free_Dynamic_AAG(DynamicVectorClass<void*>* vector) {
    if(!vector->Vector) return;
    if(vector->IsAllocated) (*reimpl::at<BOOL (WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_AAG(),0,vector->Vector);
    else game_stl::Game_Delete(vector->Vector,0);
}
struct Combat_Settings_AAG { std::uint8_t Pad00[0x3d]; std::uint8_t Space; std::uint8_t Exclude; };
static_assert(offsetof(Combat_Settings_AAG,Space)==0x3d);
static_assert(offsetof(Combat_Settings_AAG,Exclude)==0x3e);
struct Combat_Object_AAG { std::uint8_t Pad00[0x54]; std::uint32_t Id; std::uint8_t Pad58[0x60]; Fleet_List_AAG* Members; std::uint8_t Padc0[0x1d8]; void* Type; std::uint8_t Pad2a0[0x95]; std::int8_t Planet; };
static_assert(offsetof(Combat_Object_AAG,Id)==0x54);
static_assert(offsetof(Combat_Object_AAG,Members)==0xb8);
static_assert(offsetof(Combat_Object_AAG,Type)==0x298);
static_assert(offsetof(Combat_Object_AAG,Planet)==0x335);
struct Combat_Type_AAG { std::uint8_t Pad00[0x1648]; std::uint64_t Mask; std::uint8_t Pad1650[0x500]; Combat_Type_AAG* Space; std::uint8_t Pad1b58[8]; Combat_Type_AAG* Ground; };
static_assert(offsetof(Combat_Type_AAG,Mask)==0x1648);
static_assert(offsetof(Combat_Type_AAG,Space)==0x1b50);
static_assert(offsetof(Combat_Type_AAG,Ground)==0x1b60);
struct Contrast_Node_AAG { Contrast_Node_AAG* Next; Contrast_Node_AAG* Prev; std::uint64_t Mask; };
static_assert(offsetof(Contrast_Node_AAG,Next)==0);
static_assert(offsetof(Contrast_Node_AAG,Mask)==0x10);
struct Contrast_Record_AAG { std::uint64_t Mask; double Value; std::uint8_t Enabled; std::uint8_t Pad11[7]; };
static_assert(sizeof(Contrast_Record_AAG)==0x18);
static_assert(offsetof(Contrast_Record_AAG,Mask)==0);
static_assert(offsetof(Contrast_Record_AAG,Value)==8);
static_assert(offsetof(Contrast_Record_AAG,Enabled)==0x10);
}
namespace leaf {
void Apply_Radius_Modifier_AAG(void* self,void* input) {
    auto* settings=static_cast<Effect_Settings_AAG*>(input);
    if(!settings || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(input),8,-1)) return;
    auto* behavior=static_cast<Behavior_AAG*>(self);
    auto* source=static_cast<Effect_Object_AAG*>(static_cast<void*>(behavior->Object));
    if(!source || source->Type!=settings || !source->Enabled || !(settings->Radius>0.0f)) return;
    const auto player=source->Owner;
    const float radius=settings->Radius;
    Object_Key_AAG key;
    Key_Init_From_Source(&key,source,~std::uint64_t{0},0);
    const auto kind=settings->Kind;
    const auto value=settings->Value,duration=settings->Duration;
    DynamicVectorClass<void*> players;
    players.VTable=engine::players::Player_Vector_Table(0x1408159c8);
    players.Vector=static_cast<void**>((*reimpl::at<LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_AAG(),0,0x40));
    players.ActiveCount=0;players.VectorMax=8;players.IsAllocated=-1;
    Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),player,&players);
    for(std::int32_t i=0;i<players.ActiveCount;++i) {
        source=static_cast<Effect_Object_AAG*>(static_cast<void*>(behavior->Object));
        float position[3];std::memcpy(position,source->Position,12);
        void* queried=Query_Radius_Objects_VY((*engine::modes::Manager_Field<Mode_AAG*,0x38>())->Registry,-1,static_cast<Player_Id_AAG*>(players.Vector[i])->Id,position,radius,0x7fffffff,0);
        if(!queried) continue;
        DynamicVectorClass<void*> objects;
        Copy_Pointer_Vector_BS(&objects,queried);
        const auto count=objects.ActiveCount;
        for(std::int32_t j=0;j<count;++j) {
            auto* object=static_cast<Effect_Object_AAG*>(objects.Vector[j]);
            if(!object || !(settings->Mask&static_cast<Mask_Type_AAG*>(object->Type)->Mask) || object->Owner==player || !object->Target) continue;
            void* modifiers=static_cast<Effect_Target_AAG*>(object->Target)->Modifiers;
            if(!modifiers) continue;
            std::int32_t index=settings->Index;
            if(Set_Modifier_If_Absent_UD(modifiers,kind,value,&index,&key,"",duration) && settings->Attached)
                Create_Attached_Object_AAD(object,settings->Attached);
        }
        Free_Dynamic_AAG(&objects);
    }
    players.VTable=engine::players::Player_Vector_Table(0x1408159c8);
    Free_Dynamic_AAG(&players);
    Clear_Object_Key_Record(&key);
}
REIMPL_REPLACE(0x1404c6950,leaf::Apply_Radius_Modifier_AAG);

void Calculate_Combat_Contrast_AAG(void* self,void* input,void* output,std::int32_t player,void** cheapest) {
    auto* settings=static_cast<Combat_Settings_AAG*>(self);
    auto* objects=static_cast<game_stl::Vector<void*>*>(input);
    auto* values=static_cast<game_stl::Vector<Contrast_Record_AAG>*>(output);
    auto* owner=static_cast<Player_Id_AAG*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
    Ensure_Contrast_Definitions_AAF();
    Resize_Zero_Records24_UC(output,0);
    Resize_Zero_Records24_UC(output,*engine::ai::Contrast_Field<std::uint64_t,0x140b396c0>()+2);
    float minimum=1e18f;
    values->First[0].Enabled=1;values->First[1].Enabled=0;
    auto add=[values,settings](std::size_t index,float value) {
        values->First[index].Value=static_cast<double>(value)+values->First[index].Value;
        const auto summary=settings->Space ? 1 : 0;
        values->First[summary].Value=static_cast<double>(value)+values->First[summary].Value;
    };
    for(std::int32_t i=0;i<static_cast<std::int32_t>(objects->Last-objects->First);++i) {
        void* object=objects->First[i];
        // signature from call site 0x14060b197: rcx object only, slot 46 returns GameObjectClass*.
        using Get_Fn=void* (*)(void*);
        auto* original=static_cast<Combat_Object_AAG*>((*static_cast<Get_Fn**>(object))[46](object));
        void* copy=objects->First[i];
        using Ref_Fn=void (*)(void*);
        if(copy) (*static_cast<Ref_Fn**>(copy))[0](copy); // 0x14060b1b4: rcx only, slot 0.
        auto* type=static_cast<Combat_Type_AAG*>(Choose_Combat_Type_PC(self,&copy));
        if(settings->Space==1) { if(type->Space) type=type->Space; }
        else {
            if(type->Ground) type=type->Ground;
            if(settings->Space==0 && original->Planet!=-1) {
                auto* members=original->Members;
                if(members) for(std::int32_t j=0,count=members->Count;j<count;++j) {
                    auto* child=static_cast<Mask_Type_AAG*>(reimpl::original<void* (*)(void*,std::int32_t)>(0x1404b8090)(members,j));
                    if(!child) continue;
                    std::size_t index=2;
                    for(auto* head=*engine::ai::Contrast_Field<Contrast_Node_AAG*,0x140b396b8>(), *node=head->Next;node!=head;node=node->Next,++index)
                        if(node->Mask&child->Mask) {
                            auto* destination=values->First;
                            const auto value=Get_Type_Scaled_Value_MC(child);
                            destination[index].Value=static_cast<double>(value)+destination[index].Value;
                            destination=values->First;
                            const auto summary_value=Get_Type_Scaled_Value_MC(child);
                            destination[0].Value=static_cast<double>(summary_value)+destination[0].Value;break;
                        }
                }
                continue;
            }
        }
        const bool aggregate=original->Id==0x3fffff;
        const auto category=owner->Category;
        if(!aggregate || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(original->Type),0x5c,-1) || !settings->Exclude) {
            const auto count=reimpl::original<std::int32_t (*)(void*,std::uint32_t)>(0x140373f40)(type,category);
            if(aggregate) for(std::int32_t j=0;j<count;++j) {
                auto* child=static_cast<Mask_Type_AAG*>(Category_Value_With_Fallback_BZ(type,category,j));
                if(!child) continue;
                std::size_t index=2;
                for(auto* head=*engine::ai::Contrast_Field<Contrast_Node_AAG*,0x140b396b8>(), *node=head->Next;node!=head;node=node->Next,++index)
                    if(node->Mask&child->Mask) {
                        const auto quantity=Find_Tier_Value_BW(type,category,child);
                        const float value=Get_Type_Scaled_Value_MC(child)*static_cast<float>(static_cast<std::int32_t>(quantity));
                        add(index,value);break;
                    }
            }
        } else reimpl::original<std::int32_t (*)(void*,std::uint32_t)>(0x140373f40)(type,category);
        if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),5,-1) && settings->Space) continue;
        if(minimum>Get_Type_Scaled_Value_MC(type)) {
            void** entry=objects->First+i;
            if(entry!=cheapest) {
                if(*cheapest) (*static_cast<Ref_Fn**>(*cheapest))[1](*cheapest); // 0x14060b497: rcx only, slot 1.
                *cheapest=*entry;
                if(*cheapest) (*static_cast<Ref_Fn**>(*cheapest))[0](*cheapest); // 0x14060b4a8: rcx only, slot 0.
            }
            minimum=Get_Type_Scaled_Value_MC(type);
        }
        std::size_t index=2;
        for(auto* head=*engine::ai::Contrast_Field<Contrast_Node_AAG*,0x140b396b8>(), *node=head->Next;node!=*engine::ai::Contrast_Field<Contrast_Node_AAG*,0x140b396b8>();node=node->Next,++index) {
            values->First[index].Mask=node->Mask;values->First[index].Enabled=settings->Space==0;
            if(type->Mask&node->Mask) {
                auto* destination=values->First;
                const auto value=Get_Type_Scaled_Value_MC(type);
                destination[index].Value=static_cast<double>(value)+destination[index].Value;
                const auto summary=settings->Space?1:0;
                auto* summary_destination=&values->First[summary].Value;
                const auto summary_value=Get_Type_Scaled_Value_MC(type);
                *summary_destination=static_cast<double>(summary_value)+*summary_destination;break;
            }
        }
    }
}
REIMPL_REPLACE(0x14060b0d0,leaf::Calculate_Combat_Contrast_AAG);
}

namespace leaf {
void Pump_Loading_Progress_AAG() {
    const auto clock=engine::timing::Clock_Ticks();
    const auto now=clock-engine::timing::Clock_Origin();
    const float delta=static_cast<float>(now-*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Last_Tick))/1000.0f;
    const float elapsed=static_cast<float>(now-engine::ui::Dialog_Activity().Battle_Load_Started)/1000.0f;
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Last_Tick)=now;
    auto send=[](game_stl::String* name,float value) {
        engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),name,value);
        if(name->Capacity>=16) game_stl::Deallocate_Bytes(name->Pointer,name->Capacity+1);
    };
    auto solo=[&send](float value) {
        game_stl::String name;
        name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x11;name.Capacity=0x1f;
        // Bytes checked against 0x140805270 (IDC_PROGRESS_SOLO).
        std::memcpy(name.Pointer,"IDC_PROGRESS_SOLO\000",18);
        send(&name,value);
    };
    const auto phase=*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Mode);
    if(!*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) && (((phase-1)&0xfffffffc)!=0 || phase==3)) {
        const float smoothed=(1.0f-0.005f)* *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress)+*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress)*0.005f;
        if(smoothed>*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress)) *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress)=smoothed;
        const char* custom=*engine::ui::Battle_Load_Field<const char*>(engine::ui::Battle_Load().Progress_Control);
        if(!custom) solo(*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress));
        else {
            game_stl::String name;game_stl::Construct_Empty(&name);
            leaf::Assign_String_TA(&name,custom,std::strlen(custom));
            send(&name,*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress));
        }
    } else if(!*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Player_Count)) {
        float& value=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Smoothed);
        value=(1.0f-0.005f)*value+*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets)*0.005f;
        solo(value);
    } else {
        auto* names=engine::ui::Battle_Load_Progress_Controls;
        auto* active=engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Players);
        auto* targets=engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets);
        auto* values=engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Smoothed);
        for(std::size_t i=0;i<9;++i) if(active[i]!=-1) {
            values[i]=targets[i]*0.005f+(1.0f-0.005f)*values[i];
            game_stl::String name;game_stl::Construct_Empty(&name);
            leaf::Assign_String_TA(&name,names[i],std::strlen(names[i]));
            send(&name,values[i]);
        }
    }
    const auto current=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    const auto previous=*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().State);
    if(current-previous<50) {
        auto delay=previous-current+48;
        if(delay>1000) delay=0;
        if(delay>10) delay=10;
        (*reimpl::at<void (WINAPI*)(DWORD)>(reimpl::Import::KERNEL32_Sleep))(delay);
        return;
    }
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().State)=current;
    Update_Tracked_Models_RU(elapsed);
    Update_Scene_Primitives_PO(engine::ui::Primary_UI_Scene<void*>(),delta);
    Broadcast_Effect_Value_CV(delta);
    void* color=engine::graphics::Palette_Color(0);
    engine::graphics::Set_Frame_Clear_Color(static_cast<const float*>(color));
    if(static_cast<std::uint8_t>(leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0))) {
        Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
        End_Scene_Forward_RW();
        Advance_Frame_Time_AAK();
    }
    MSG message;
    message.wParam=0;
    using Peek_Fn=BOOL (WINAPI*)(LPMSG,HWND,UINT,UINT,UINT);
    while((*reimpl::at<Peek_Fn>(reimpl::Import::USER32_PeekMessageA))(&message,nullptr,0,0,3)) {
        if(!(*reimpl::at<int (WINAPI*)(HWND,HACCEL,LPMSG)>(reimpl::Import::USER32_TranslateAcceleratorA))(message.hwnd,nullptr,&message)) {
            (*reimpl::at<BOOL (WINAPI*)(const MSG*)>(reimpl::Import::USER32_TranslateMessage))(&message);
            (*reimpl::at<LRESULT (WINAPI*)(const MSG*)>(reimpl::Import::USER32_DispatchMessageA))(&message);
        }
    }
}
REIMPL_REPLACE(0x14008e9a0,leaf::Pump_Loading_Progress_AAG);
}

namespace {
struct Rebuild_Type_AAG { std::uint8_t Pad00[0x960]; std::int32_t FirstCount; std::uint8_t Pad964[0x1c]; std::int32_t SecondCount; };
static_assert(offsetof(Rebuild_Type_AAG,FirstCount)==0x960);
static_assert(offsetof(Rebuild_Type_AAG,SecondCount)==0x980);
struct Rebuild_Hint_AAG { std::uint8_t Pad00[8]; game_stl::String Name; };
static_assert(offsetof(Rebuild_Hint_AAG,Name)==8);
struct Rebuild_Object_AAG {
    void** VTable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[0x10];
    std::uint8_t Pad28[0x30]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3];float Facing[3];
    std::uint8_t Pad90[0x130]; Rebuild_Hint_AAG* Hint;
    std::uint8_t Pad1c8[0xd0]; Rebuild_Type_AAG* Type;
    std::uint8_t Pad2a0[0xdc]; std::int8_t HintBehavior;
    std::uint8_t Pad37d[0x4b]; std::uint8_t Flag;
};
static_assert(offsetof(Rebuild_Object_AAG,Membership)==0x18);
static_assert(offsetof(Rebuild_Object_AAG,Owner)==0x58);
static_assert(offsetof(Rebuild_Object_AAG,Position)==0x78);
static_assert(offsetof(Rebuild_Object_AAG,Facing)==0x84);
static_assert(offsetof(Rebuild_Object_AAG,Hint)==0x1c0);
static_assert(offsetof(Rebuild_Object_AAG,Type)==0x298);
static_assert(offsetof(Rebuild_Object_AAG,HintBehavior)==0x37c);
static_assert(offsetof(Rebuild_Object_AAG,Flag)==0x3c8);
struct Rebuild_Registry_AAG {
    std::uint8_t Pad00[0x48]; Ref_Node_AAG* Head; std::uint8_t Pad50[0x18];
    std::int32_t Count; std::uint8_t Pad6c[4]; std::int32_t CacheIndex; std::uint8_t Pad74[4];
    Ref_Node_AAG* Cache; std::uint8_t Pad80[0x388]; Ref_List_AAG Hints;
};
static_assert(offsetof(Rebuild_Registry_AAG,Head)==0x48);
static_assert(offsetof(Rebuild_Registry_AAG,Count)==0x68);
static_assert(offsetof(Rebuild_Registry_AAG,CacheIndex)==0x70);
static_assert(offsetof(Rebuild_Registry_AAG,Cache)==0x78);
static_assert(offsetof(Rebuild_Registry_AAG,Hints)==0x408);
}
namespace leaf {
void Rebuild_Composite_Objects_AAG(void* self) {
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) return;
    gameobject::Batch_Operation_Flag()=1;
    auto* registry=static_cast<Rebuild_Registry_AAG*>(self);
    Rebuild_Object_AAG** objects=nullptr;
    // Register cleanup for C++ exceptions and native Lua error unwinding.
    engine::lua::With_Cleanup(&objects,+[](void* raw) noexcept {
        gameobject::Batch_Operation_Flag()=0;
        auto* array=*static_cast<Rebuild_Object_AAG***>(raw);
        if(array) game_stl::Game_Delete(array,0);
    },[&] {
    std::int32_t size=0;
    std::uint32_t capacity_bits=0;
    const auto count=registry->Count;
    for(std::int32_t i=0;i<count;++i) {
        Rebuild_Object_AAG* object=nullptr;
        if(i<registry->Count) {
            if(i==registry->CacheIndex+1) { ++registry->CacheIndex;registry->Cache=registry->Cache->Prev; }
            else if(i!=registry->CacheIndex) {
                registry->Cache=registry->Head;registry->CacheIndex=0;
                for(std::int32_t j=0;j<i;++j) { registry->Cache=registry->Cache->Prev;registry->CacheIndex=j+1; }
            }
            void* membership=registry->Cache->Object;
            if(membership) object=reinterpret_cast<Rebuild_Object_AAG*>(static_cast<std::uint8_t*>(membership)-0x18);
        }
        if(!object->Type->FirstCount && !object->Type->SecondCount) continue;
        const auto capacity=static_cast<std::int32_t>(capacity_bits<<1)>>1;
        if(size>=capacity) {
            const auto growth=capacity/10<10 ? 10 : capacity/10;
            const auto requested=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
            if(requested==0) {
                if(objects) { game_stl::Game_Delete(objects,0);objects=nullptr;capacity_bits=0;size=0; }
            } else {
                const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
                const auto bytes=elements>~std::uint64_t{0}/8 ? ~std::uint64_t{0} : elements*8;
                auto** memory=static_cast<Rebuild_Object_AAG**>(foundation::Allocate(bytes));
                if(objects) {
                    const auto copied=requested<capacity ? requested : capacity;
                    for(std::int32_t j=0;j<copied;++j) memory[j]=objects[j];
                    game_stl::Game_Delete(objects,0);
                    if(size>requested) size=requested;
                } else size=0;
                objects=memory;capacity_bits=static_cast<std::uint32_t>(requested)&0x7fffffff;
            }
        }
        objects[size++]=object;
    }
    for(std::int32_t i=0;i<size;++i) {
        auto* object=objects[i];
        float position[3],facing[3];std::memcpy(position,object->Position,12);std::memcpy(facing,object->Facing,12);
        DynamicVectorClass<void*> members;
        engine::modes::Install_Vector_Table(&members,engine::modes::Vector_Kind::Object_Pointers);members.Vector=nullptr;members.ActiveCount=0;members.VectorMax=0;members.IsAllocated=0;
        struct Member_Storage {
            foundation::AnyDynamicVector* Current;
            void** Captured;
            bool Has_Captured;
        } member_storage{&members,nullptr,false};
        engine::lua::With_Cleanup(&member_storage,+[](void* raw) noexcept {
            auto* member=static_cast<Member_Storage*>(raw);
            // Capture the pointer before removal, but consult the ownership
            // bit at cleanup after callbacks, as the original does.
            if(member->Has_Captured) {
                auto storage=*member->Current;storage.Vector=member->Captured;
                foundation::Free_Dynamic_Vector_Storage(&storage,nullptr);
            } else foundation::Free_Dynamic_Vector_Storage(member->Current,nullptr);
        },[&] {
        Create_Type_Members_ZI(self,object->Type,position,facing,object->Owner,nullptr,&members,1,0,0);
        void** current=members.Vector;
        for(std::int32_t j=0;j<members.ActiveCount;++j,++current) {
            auto* child=static_cast<Rebuild_Object_AAG*>(*current);
            if(!child) continue;
            child->Flag=object->Flag;
            if(object->HintBehavior==-1 || !object->Hint) continue;
            if(child->HintBehavior==-1) {
                game_stl::String name;game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"HINT",5);name.Size=4;
                void* hint=Create_Named_Behavior_NL(&name);
                game_stl::Tidy(&name);
                Attach_Behavior_PU(child,hint,0);
            }
            auto* hint=object->Hint;
            auto* child_hint=child->Hint;
            game_stl::String name;game_stl::Construct_Empty(&name);
            const char* text=hint->Name.c_str();
            leaf::Assign_String_TA(&name,text,std::strlen(text));
            reimpl::original<void (*)(void*,game_stl::String*)>(0x1404ee3f0)(child_hint,&name);
            if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
            Attach_Intrusive_Membership_BP(&registry->Hints,child->Membership,1);
        }
        // Keep the data pointer captured before removing the old object.
        member_storage.Captured=members.Vector;member_storage.Has_Captured=true;
        Mark_Object_For_Removal_ZJ(object);
        using Ref_Fn=void (*)(void*);
        (*reinterpret_cast<Ref_Fn**>(object))[0](object); // signature from 0x1402ab55e: rcx only, slot 0.
        Remove_Registry_Object_AAA(self,object);
        (*reinterpret_cast<Ref_Fn**>(object))[1](object); // signature from 0x1402ab574: rcx only, slot 1.
        });
    }
    });
}
REIMPL_REPLACE(0x1402ab060,leaf::Rebuild_Composite_Objects_AAG);
}

namespace {
// GameObjectClass fields read by 0x1405662b0; no assumptions about unobserved fields.
struct Search_Type_AAG {
    std::uint8_t Pad00[0x41]; std::uint8_t Targetable; std::uint8_t Pad42[0x29];
    std::uint8_t SpecialTarget; std::uint8_t Pad6c[0x38]; std::uint8_t AllowOtherOwner;
    std::uint8_t Pada5[0x15a3]; std::uint64_t ExcludedMask;
    std::uint8_t Pad1650[0xd6c]; float MinimumContrast;
};
static_assert(offsetof(Search_Type_AAG,Targetable)==0x41);
static_assert(offsetof(Search_Type_AAG,SpecialTarget)==0x6b);
static_assert(offsetof(Search_Type_AAG,AllowOtherOwner)==0xa4);
static_assert(offsetof(Search_Type_AAG,ExcludedMask)==0x1648);
static_assert(offsetof(Search_Type_AAG,MinimumContrast)==0x23bc);
struct Search_Component_AAG { std::uint8_t Pad00[0x21c]; std::uint8_t CanTarget; };
static_assert(offsetof(Search_Component_AAG,CanTarget)==0x21c);
struct Search_Orders_AAG { std::uint8_t Pad00[0x1f0]; void* Queue; std::uint8_t Pad1f8[0xb0]; std::int32_t State; };
static_assert(offsetof(Search_Orders_AAG,Queue)==0x1f0);
static_assert(offsetof(Search_Orders_AAG,State)==0x2a8);
struct Search_Hardpoints_AAG { std::uint8_t Pad00[0x10]; std::int32_t Count; };
static_assert(offsetof(Search_Hardpoints_AAG,Count)==0x10);
struct Search_Object_AAG {
    void** VTable; std::uint8_t Pad08[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0x1c];
    float Position[3]; std::uint8_t Pad84[0x24]; Search_Orders_AAG* Orders;
    std::uint8_t Padb0[0x40]; Target_State_AAG* TargetState; std::uint8_t Padf8[8];
    Search_Component_AAG* Component; std::uint8_t Pad108[8]; void* Members;
    std::uint8_t Pad118[0x180]; Search_Type_AAG* Type; std::uint8_t Pad2a0[0x10];
    Search_Object_AAG* Parent; void* Mode; std::uint8_t Pad2c0[0x10]; Search_Hardpoints_AAG* Hardpoints;
    std::uint8_t Pad2d8[0x64]; std::int8_t Projectile; std::uint8_t Pad33d[6]; std::int8_t Special;
    std::uint8_t Pad344[4]; std::int8_t Team; std::uint8_t Pad349[0x18]; std::int8_t Marker361;
    std::uint8_t Pad362[0x2c]; std::int8_t Marker38e; std::uint8_t Pad38f[0x11];
    std::uint8_t Flags3a0,Flags3a1; std::uint8_t Pad3a2[5]; std::uint8_t State3a7;
    std::uint8_t Pad3a8[0xc]; std::uint8_t State3b4;
};
#define SEARCH_OFFSET_AAG(field,offset) static_assert(offsetof(Search_Object_AAG,field)==offset)
SEARCH_OFFSET_AAG(VTable,0); SEARCH_OFFSET_AAG(Owner,0x58); SEARCH_OFFSET_AAG(Position,0x78);
SEARCH_OFFSET_AAG(Orders,0xa8); SEARCH_OFFSET_AAG(TargetState,0xf0); SEARCH_OFFSET_AAG(Component,0x100);
SEARCH_OFFSET_AAG(Members,0x110); SEARCH_OFFSET_AAG(Type,0x298); SEARCH_OFFSET_AAG(Parent,0x2b0);
SEARCH_OFFSET_AAG(Mode,0x2b8); SEARCH_OFFSET_AAG(Hardpoints,0x2d0); SEARCH_OFFSET_AAG(Projectile,0x33c);
SEARCH_OFFSET_AAG(Special,0x343); SEARCH_OFFSET_AAG(Team,0x348); SEARCH_OFFSET_AAG(Marker361,0x361);
SEARCH_OFFSET_AAG(Marker38e,0x38e); SEARCH_OFFSET_AAG(Flags3a0,0x3a0); SEARCH_OFFSET_AAG(Flags3a1,0x3a1);
SEARCH_OFFSET_AAG(State3a7,0x3a7); SEARCH_OFFSET_AAG(State3b4,0x3b4);
#undef SEARCH_OFFSET_AAG
struct Search_Node_AAG { void* Unknown; void* Membership; void* Unknown10; Search_Node_AAG* Next; void* Node; std::uint32_t Index; };
static_assert(offsetof(Search_Node_AAG,Index)==0x28);
static_assert(offsetof(Search_Node_AAG,Membership)==8);
static_assert(offsetof(Search_Node_AAG,Next)==0x18);
struct Search_Query_AAG { void* Unknown; Search_Node_AAG* First; };
static_assert(offsetof(Search_Query_AAG,First)==8);
struct Search_Mode_AAG { std::uint8_t Pad00[0x38]; void* Grid; };
static_assert(offsetof(Search_Mode_AAG,Grid)==0x38);
struct Search_Player_AAG { std::uint8_t Pad00[0x4c]; std::int32_t Id; };
static_assert(offsetof(Search_Player_AAG,Id)==0x4c);
struct Search_Behavior_AAG { void** VTable; std::uint8_t Pad08[0x20]; Search_Object_AAG* Object; };
static_assert(offsetof(Search_Behavior_AAG,VTable)==0);
static_assert(offsetof(Search_Behavior_AAG,Object)==0x28);
template<class Fn> Fn Search_Slot_AAG(void* object,std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
bool Search_Has_Parent_AAG(Search_Object_AAG* object) {
    return gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object));
}
std::int32_t Search_Layer_AAG(void* object) {
    return static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));
}
}
namespace leaf {
void* Find_Order_Target_AAG(void* self,void* player,float* rating) {
    if(!player) return nullptr;
    auto* behavior=static_cast<Search_Behavior_AAG*>(self);
    auto* query=static_cast<Search_Query_AAG*>(Get_Record56_SD(behavior->Object->Mode,static_cast<Search_Player_AAG*>(player)->Id));
    const float radius=Compute_Order_Range_TY(self);
    // 0x140566408 passes the complete 0x18-byte box at rsp+0x28.
    struct Bounds { float Center[3],Extent[3]; } bounds;
    for(std::size_t i=0;i<3;++i) {
        const float low=behavior->Object->Position[i]-radius, high=behavior->Object->Position[i]+radius;
        bounds.Center[i]=(low+high)*0.5f; // 0x1408007c0 is 0.5.
        bounds.Extent[i]=std::fabs(high-low)*0.5f;
    }
    Query_Spatial_Bounds_VW(query,&bounds);
    auto* initial_state=behavior->Object->TargetState;
    if(!initial_state) return nullptr;
    Search_Object_AAG* best=nullptr;
    namespace trace=engine::application::space_trace;
    const bool observe=trace::hardpoints;
    const unsigned actor=observe?trace::Id(behavior->Object):0;
    if(observe)std::fprintf(stderr,"Fork ion order begin: frame=%u actor=%u player=%d current=%u radius=%.9g\n",
        trace::frame,actor,static_cast<Search_Player_AAG*>(player)->Id,trace::Id(initial_state->Target),radius);
    unsigned visited=0;
    auto* node=query->First;
    while(node) {
        auto* candidate=node->Membership ? reinterpret_cast<Search_Object_AAG*>(static_cast<std::uint8_t*>(node->Membership)-0x28) : nullptr;
        // The null-entry path in the original does not advance the node.
        if(!candidate) continue;
        const char* reason="kept";
        bool stop=false;
        if(observe) {
            ++visited;
            std::fprintf(stderr,"Fork ion order visit: target=%u best=%u index=%u\n",
                trace::Id(candidate),trace::Id(best),node->Index);
        }
        do {
            if(candidate->Flags3a1&0x10) { reason="flag";break; }
            auto* state=behavior->Object->TargetState;
            if(!state) { reason="state";break; }
            auto* type=candidate->Type;
            if(candidate->Team==-1 && candidate->Special==-1 && (!type->Targetable || !type->SpecialTarget)) { reason="type";break; }
            if(candidate->Special!=-1) {
                auto* mode=*engine::modes::Manager_Field<Search_Mode_AAG*,0x38>();
                if(!mode->Grid || !reimpl::original<bool (*)(void*,void*)>(0x1404944e0)(mode->Grid,behavior->Object)) { reason="special";break; }
            }
            if(candidate->State3a7==1 || (candidate->Flags3a0&0x40) || candidate->State3b4==1 || Is_In_2b0_C8_List(candidate)) { reason="inactive";break; }
            if(candidate->Marker361!=-1 && candidate->Marker38e==-1) { reason="marker";break; }
            if(candidate->Special==-1 && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),behavior->Object->Owner,candidate,1)) { reason="grid";break; }
            if(Is_Below_Global_Threshold_RX(behavior->Object->Type)) {
                auto* own=behavior->Object;
                auto* other=candidate;
                if(Search_Has_Parent_AAG(candidate) && !Search_Layer_AAG(candidate)) other=candidate->Parent;
                if(Search_Has_Parent_AAG(behavior->Object) && !Search_Layer_AAG(behavior->Object)) own=behavior->Object->Parent;
                const auto own_layer=Search_Layer_AAG(own), other_layer=Search_Layer_AAG(other);
                if(own_layer && other_layer && !(own_layer&other_layer)) { reason="layer";break; }
                if(candidate->Type->MinimumContrast>0.0f && candidate->Orders && candidate->Orders->State==1) { reason="contrast";break; }
            }
            auto* source=behavior->Object;
            if(source->Team!=-1) source=static_cast<Search_Object_AAG*>(Get_First_Node_Link(source->Members));
            if(!source) { reason="source";break; }
            if(Has_Mask_SE(GameObject_Get_Effective_Type_OV(behavior->Object),type->ExcludedMask)) { reason="excluded";break; }
            bool capable=source->Projectile!=-1;
            if(!capable && source->Hardpoints) {
                const auto count=source->Hardpoints->Count;
                for(std::int32_t i=0;i<count;++i) {
                    void* hardpoint=Vector_Element_Or_Null(source,i);
                    if(hardpoint && Hardpoint_State_Allows_Firing_WF(hardpoint,candidate)) { capable=true;break; }
                }
            }
            if((!source->Component || !source->Component->CanTarget) && !capable) { reason="capability";break; }
            auto* table=behavior->VTable;
            void* effective=GameObject_Get_Effective_Type_OV(candidate);
            // signature from call site 0x14056670e: rcx self, rdx effective type; xmm0 result.
            const float value=reinterpret_cast<float (*)(void*,void*)>(table[0x118/8])(self,effective);
            if(value==-1.0f) { reason="score";break; } // 0x140899788 checked.
            source=behavior->Object;
            void* queue=nullptr;
            if(Search_Has_Parent_AAG(behavior->Object)) {
                auto* parent=behavior->Object->Parent;
                // signature from call site 0x140566749: rcx parent, edx=1, rax interface.
                void* interface=Search_Slot_AAG<void* (*)(void*,std::uint32_t)>(parent,2)(parent,1);
                if(interface) {
                    void* mode=*engine::modes::Manager_Field<void*,0x38>();
                    // signature from 0x14056676b: rcx mode, eax result, slot 28.
                    const auto kind=mode ? Search_Slot_AAG<std::uint32_t (*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<std::uint32_t,0x1c>();
                    // signature from 0x14056677c: rcx interface, AL predicate, slot 70.
                    if(kind==2 || Search_Slot_AAG<bool (*)(void*)>(interface,70)(interface)) source=behavior->Object->Parent;
                }
            }
            bool already=false;
            if(source->Orders) {
                queue=source->Orders->Queue;
                already=queue ? Find_Queued_Target_CF(queue,nullptr,-1)==candidate : state->Target==candidate;
            }
            float range=0.0f;
            if(!already) {
                // signature from 0x1405667e8/7fe: rcx self, rdx candidate, r8d=0, AL result; slots 44/45.
                if(!Search_Slot_AAG<bool (*)(void*,void*,std::uint32_t)>(self,44)(self,candidate,0) ||
                    Search_Slot_AAG<bool (*)(void*,void*,std::uint32_t)>(self,45)(self,candidate,0)) {
                    if(!queue || !Query_Order_Range_TF(queue,source,candidate,&range)) { reason="range";break; }
                }
            }
            if(leaf::Timeout_Check_Field_2BC_Entry(candidate) && !behavior->Object->Type->AllowOtherOwner && candidate->Owner!=behavior->Object->Owner) { reason="timeout";break; }
            const float previous_rating=*rating;
            if(value==-1.0f) { reason="rating";break; }
            bool replace=previous_rating==-1.0f || !best;
            if(!replace) {
                auto* current_state=behavior->Object->TargetState;
                if(!current_state) { reason="changed";break; }
                // signature from call site 0x1405668a9: rcx self only; slot 33, AL result.
                if(Search_Slot_AAG<bool (*)(void*)>(self,33)(self) && current_state->Target==best) { reason="locked";break; }
                const float old_progress=Get_Clamped_Progress_BW(best);
                const bool old_low=*engine::config::Game_Constants_Field<float,0x11b38>()>=old_progress;
                const float new_progress=Get_Clamped_Progress_BW(candidate);
    const bool new_low=*engine::config::Game_Constants_Field<float,0x11b38>()>=new_progress;
                if(old_low!=new_low) replace=!old_low;
                else if(previous_rating>value) replace=true;
                else {
                    source=behavior->Object;
                    if(source->Team!=-1) source=static_cast<Search_Object_AAG*>(Get_First_Node_Link(source->Members));
                    bool decided=false;
                    if(source && source->Projectile!=-1) {
                        const auto probe=[&](Search_Object_AAG* target) {
                            if(!observe)return static_cast<std::uint8_t>(Probe_Projectile_AAA(source,target,nullptr));
                            trace::Order_Probe sample;
                            const auto result=static_cast<std::uint8_t>(Probe_Projectile_AAA(source,target,nullptr));
                            std::fprintf(stderr,"Fork ion order probe: source=%u target=%u effective=%u outcome=%s result=%u point=%d count=%d choice=%d\n",
                                trace::Id(source),trace::Id(target),sample.effective,sample.outcome,unsigned(result),
                                sample.point,sample.count,sample.choice);
                            return result;
                        };
                        const auto a=probe(best);
                        const auto b=probe(candidate);
                        if(a!=b) { replace=a==0;decided=true; }
                    }
                    if(!decided) {
                        source=behavior->Object;
                        const float cy=candidate->Position[1]-source->Position[1],cx=candidate->Position[0]-source->Position[0];
                        const float by=best->Position[1]-source->Position[1],bx=best->Position[0]-source->Position[0];
                        replace=bx*bx+by*by>cx*cx+cy*cy;
                    }
                }
            }
            if(replace) {
                best=candidate;*rating=value;
                reason="selected";
                stop=candidate==initial_state->Target && value==1.0f; // 0x140899780 checked.
            }
        } while(false);
        if(observe)std::fprintf(stderr,"Fork ion order decision: reason=%s best=%u stop=%u\n",
            reason,trace::Id(best),unsigned(stop));
        if(stop)break;
        node=node->Next;
    }
    if(observe)std::fprintf(stderr,"Fork ion order end: frame=%u actor=%u visited=%u best=%u\n",
        trace::frame,actor,visited,trace::Id(best));
    return best;
}
REIMPL_REPLACE(0x1405662b0,leaf::Find_Order_Target_AAG);
}

namespace {
struct Story_Record_AAG { std::int32_t Player; std::uint8_t Padding[4]; game_stl::String Name; };
static_assert(offsetof(Story_Record_AAG,Player)==0);
static_assert(offsetof(Story_Record_AAG,Name)==8);
static_assert(sizeof(Story_Record_AAG)==0x28);
struct Story_Owner_AAG {
    game_stl::String Name; std::uint8_t Pad20[0x28]; game_stl::Vector<Story_Record_AAG> Files; std::uint8_t Plots[1];
};
static_assert(offsetof(Story_Owner_AAG,Name)==0);
static_assert(offsetof(Story_Owner_AAG,Files)==0x48);
static_assert(offsetof(Story_Owner_AAG,Plots)==0x60);
struct Story_Plot_AAG { std::uint8_t Pad00[0x630]; void* Owner; void* Player; std::uint8_t Pad640[0x20]; std::uint8_t Active; };
static_assert(offsetof(Story_Plot_AAG,Owner)==0x630);
static_assert(offsetof(Story_Plot_AAG,Player)==0x638);
static_assert(offsetof(Story_Plot_AAG,Active)==0x660);
struct Story_Text_AAG {
    game_stl::String Value;
    Story_Text_AAG(){game_stl::Construct_Empty(&Value);}
    ~Story_Text_AAG(){game_stl::Tidy(&Value);}
};
void Assign_Story_Text_AAG(game_stl::String* target,const game_stl::String* source) {
    if(target!=source) leaf::Assign_String_TA(target,source->c_str(),source->Size);
}
}
namespace leaf {
bool Load_Story_XML_AAG(void* self,const void* filename,void* player) {
    if(!player)return false;
    auto* owner=static_cast<Story_Owner_AAG*>(self);
    auto* name=static_cast<const game_stl::String*>(filename);
    if(!foundation::Compare_Case_Insensitive(name->c_str(),""))return true;
    Assign_Story_Text_AAG(&owner->Name,name);
    Story_Text_AAG path;Concat_Prefix_String_SJ(&path.Value,".\\Data\\XML\\",name);
    struct Cursor {
        engine_xml::Document* Value;
        Cursor():Value(new(game_stl::Game_New(0x58))engine_xml::Document){}
        ~Cursor(){engine_xml::Clear(*Value);Value->~Document();game_stl::Game_Delete(Value,0x58);}
    } xml;
    std::string documentPath(path.Value.c_str(),path.Value.Size);
    if(static_cast<std::int32_t>(Parse_Xml_File_WI(xml.Value,&documentPath,1))<0){
        Story_Log_Printf_NL("Error!  Can't find story XML file called %s\r\n",path.Value.c_str());return false;
    }
    struct Record {
        Story_Record_AAG Value;
        explicit Record(const game_stl::String* name,std::int32_t player){Value.Player=player;leaf::Copy_String_Construct(&Value.Name,name);}
        ~Record(){game_stl::Tidy(&Value.Name);}
    } record(name,static_cast<Search_Player_AAG*>(player)->Id);
    if(owner->Files.Last==owner->Files.End)Insert_Name40_SM(&owner->Files,owner->Files.Last,&record.Value);
    else{owner->Files.Last->Player=record.Value.Player;std::memcpy(&owner->Files.Last->Name,&record.Value.Name,sizeof(record.Value.Name));++owner->Files.Last;game_stl::Construct_Empty(&record.Value.Name);}
    Story_Text_AAG script;
    std::uint32_t status;
    do{
        // XML getters own host CRT strings,including long tag and filename values.
        std::string tag;Xml_Cursor_Get_Name(xml.Value,&tag);
        if(!foundation::Compare_Case_Insensitive(tag.c_str(),"Lua_Script")){
            std::string value;Xml_Cursor_Get_Text(xml.Value,&value);
            Assign_Story_Text_AAG(&script.Value,static_cast<game_stl::String*>(Trim_Text_TLS_UT(value.c_str())));
            status=Xml_Cursor_Next_Sibling(xml.Value);
        }else{
            const bool active=tag=="Active_Plot";
            std::string value;Xml_Cursor_Get_Text(xml.Value,&value);
            if(!value.empty()){
                const char* prefix=".\\Data\\XML\\";
                std::string plotPath(prefix);plotPath+=value;
                FileClass file(plotPath);
                if(!file.FileClass::Open(0,false))Story_Log_Printf_NL("Error: Story mode unable to open listed XML file '%s'\r\n",plotPath.c_str());
                else{
                    struct Plot {
                        void* Memory=game_stl::Game_New(0x668);bool Constructed=false;
                        ~Plot(){if(Memory){if(Constructed)engine::story::Delete_Subplot(Memory,1);else game_stl::Game_Delete(Memory,0x668);}}
                    } plot;
                    auto* valuePlot=static_cast<Story_Plot_AAG*>(Construct_Story_Subplot_WJ(plot.Memory,value.c_str(),1));plot.Constructed=true;
                    valuePlot->Active=active;valuePlot->Player=player;valuePlot->Owner=self;
                    if(script.Value.Size)Load_Behavior_Script_AAC(valuePlot,&script.Value,0,0);
                    const auto crc=crc32_bytes_Entry(value.c_str(),static_cast<std::uint32_t>(value.size()),0);
                    foundation::UInt32PointerResult inserted{};Insert_Unsigned_Default_Qword_NG(owner->Plots,&inserted,&crc);
                    auto* previous=reinterpret_cast<void*>(inserted.Node->Value);inserted.Node->Value=reinterpret_cast<std::uint64_t>(valuePlot);plot.Memory=nullptr;
                    // Native publication is last-wins;release the displaced owner.
                    if(previous)engine::story::Delete_Subplot(previous,1);
                    file.FileClass::Close();
                }
            }
            script.Value.Size=0;const_cast<char*>(script.Value.c_str())[0]=0;
            status=Xml_Cursor_Next_Sibling(xml.Value);
        }
    }while(status==0);
    return true;
}
REIMPL_REPLACE(0x140329aa0,leaf::Load_Story_XML_AAG);
}

namespace {
// Partial GUIDataPackClass and GameObjectClass layouts from 0x1403e4cb0.
struct Fleet_GUI_AAG { std::uint8_t Pad00[8]; std::int32_t Index; std::uint8_t Pad0c[0x25]; std::uint8_t Hidden,Notify; };
static_assert(offsetof(Fleet_GUI_AAG,Index)==8);
static_assert(offsetof(Fleet_GUI_AAG,Hidden)==0x31);
static_assert(offsetof(Fleet_GUI_AAG,Notify)==0x32);
struct Fleet_Planet_AAG { std::uint8_t Pad00[0x2f4]; std::int32_t Visibility; };
static_assert(offsetof(Fleet_Planet_AAG,Visibility)==0x2f4);
struct Fleet_UI_Object_AAG {
    void** VTable; std::uint8_t Pad08[0x48]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner;
    std::uint8_t Pad5c[0x5c]; Fleet_Planet_AAG* Planet; std::uint8_t Padc0[0xf0]; Fleet_GUI_AAG* GUI;
    std::uint8_t Pad1b8[0xe0]; void* Type; std::uint8_t Pad2a0[0x10]; void* Parent;
    std::uint8_t Pad2b8[0x7f]; std::int8_t Transport; std::uint8_t Pad338[0x68]; std::uint8_t Flags;
};
#define FLEET_OFFSET_AAG(field,offset) static_assert(offsetof(Fleet_UI_Object_AAG,field)==offset)
FLEET_OFFSET_AAG(VTable,0); FLEET_OFFSET_AAG(Id,0x50); FLEET_OFFSET_AAG(Owner,0x58);
FLEET_OFFSET_AAG(Planet,0xb8); FLEET_OFFSET_AAG(GUI,0x1b0); FLEET_OFFSET_AAG(Type,0x298);
FLEET_OFFSET_AAG(Parent,0x2b0); FLEET_OFFSET_AAG(Transport,0x337); FLEET_OFFSET_AAG(Flags,0x3a0);
#undef FLEET_OFFSET_AAG
struct Fleet_Widget_AAG { void** VTable; std::uint8_t Pad08[0xa0]; std::uint32_t Id; };
static_assert(offsetof(Fleet_Widget_AAG,VTable)==0);
static_assert(offsetof(Fleet_Widget_AAG,Id)==0xa8);
struct Fleet_UI_AAG {
    std::uint8_t Pad00[0x2150]; Fleet_UI_Object_AAG* Object; std::uint8_t Pad2158[8]; Fleet_Widget_AAG* Selected;
    std::uint8_t Pad2168[0x8cc]; std::uint8_t Enabled; std::uint8_t Pad2a35[0xa3];
    std::int32_t PreviousShips,PreviousGround; std::uint8_t Flags; std::uint8_t Pad2ae1[3]; std::uint8_t Foreign;
};
static_assert(offsetof(Fleet_UI_AAG,Object)==0x2150);
static_assert(offsetof(Fleet_UI_AAG,Selected)==0x2160);
static_assert(offsetof(Fleet_UI_AAG,Enabled)==0x2a34);
static_assert(offsetof(Fleet_UI_AAG,PreviousShips)==0x2ad8);
static_assert(offsetof(Fleet_UI_AAG,PreviousGround)==0x2adc);
static_assert(offsetof(Fleet_UI_AAG,Flags)==0x2ae0);
static_assert(offsetof(Fleet_UI_AAG,Foreign)==0x2ae4);
struct Fleet_Owner_Type_AAG { std::uint8_t Pad00[0x10b]; std::uint8_t Observer; };
static_assert(offsetof(Fleet_Owner_Type_AAG,Observer)==0x10b);
struct Fleet_Owner_AAG { std::uint8_t Pad00[0x68]; Fleet_Owner_Type_AAG* Type; };
static_assert(offsetof(Fleet_Owner_AAG,Type)==0x68);
struct Fleet_Id_AAG { std::uint32_t Unknown; std::int32_t Id; };
static_assert(offsetof(Fleet_Id_AAG,Id)==4);
struct Fleet_Count_AAG { std::uint8_t Pad00[0x10]; std::int32_t Count; };
static_assert(offsetof(Fleet_Count_AAG,Count)==0x10);
struct Fleet_Node_AAG {
    Fleet_Node_AAG *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6];
    void* Key; Fleet_UI_Object_AAG* Value; std::int32_t Count; std::uint32_t Padding;
};
static_assert(sizeof(Fleet_Node_AAG)==0x38);
static_assert(offsetof(Fleet_Node_AAG,Left)==0);
static_assert(offsetof(Fleet_Node_AAG,Parent)==8);
static_assert(offsetof(Fleet_Node_AAG,Right)==0x10);
static_assert(offsetof(Fleet_Node_AAG,Color)==0x18);
static_assert(offsetof(Fleet_Node_AAG,Nil)==0x19);
static_assert(offsetof(Fleet_Node_AAG,Key)==0x20);
static_assert(offsetof(Fleet_Node_AAG,Value)==0x28);
static_assert(offsetof(Fleet_Node_AAG,Count)==0x30);
static_assert(offsetof(Fleet_Node_AAG,Padding)==0x34);
struct Fleet_Tree_AAG { Fleet_Node_AAG* Head; std::uint64_t Size; };
static_assert(offsetof(Fleet_Tree_AAG,Head)==0);
static_assert(offsetof(Fleet_Tree_AAG,Size)==8);
struct Fleet_Location_AAG { Fleet_Node_AAG* Parent; std::uint32_t Left; std::uint8_t Padding[4]; };
static_assert(offsetof(Fleet_Location_AAG,Parent)==0);
static_assert(offsetof(Fleet_Location_AAG,Left)==8);
Fleet_Node_AAG* Fleet_Lower_AAG(Fleet_Tree_AAG* tree,void* key,Fleet_Location_AAG* location=nullptr) {
    auto* current=tree->Head->Parent;auto* lower=tree->Head;
    if(location) { location->Parent=current;location->Left=0; }
    while(!current->Nil) {
        if(location) location->Parent=current;
        if(reinterpret_cast<std::uintptr_t>(current->Key)<reinterpret_cast<std::uintptr_t>(key)) {
            current=current->Right;if(location) location->Left=0;
        } else { lower=current;current=current->Left;if(location) location->Left=1; }
    }
    return lower;
}
Fleet_Node_AAG* Fleet_Subscript_AAG(Fleet_Tree_AAG* tree,void* key) {
    Fleet_Location_AAG location;auto* lower=Fleet_Lower_AAG(tree,key,&location);
    if(lower->Nil || reinterpret_cast<std::uintptr_t>(key)<reinterpret_cast<std::uintptr_t>(lower->Key)) {
        if(tree->Size==0x492492492492492ULL) leaf::Throw_Vector_Too_Long_RZ();
        auto* node=static_cast<Fleet_Node_AAG*>(game_stl::Game_New(0x38));
        node->Key=key;node->Value=nullptr;node->Count=0;node->Padding=0;
        node->Left=tree->Head;node->Parent=tree->Head;node->Right=tree->Head;node->Color=0;node->Nil=0;
        lower=static_cast<Fleet_Node_AAG*>(leaf::Insert_Tree_Node_QI(tree,&location,node));
    }
    return lower;
}
Fleet_Node_AAG* Fleet_Next_AAG(Fleet_Node_AAG* node) {
    if(!node->Right->Nil) { node=node->Right;while(!node->Left->Nil) node=node->Left;return node; }
    auto* parent=node->Parent;
    while(!parent->Nil && node==parent->Right) { node=parent;parent=parent->Parent; }
    return parent;
}
void* Fleet_Widget_By_Id_AAG(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
std::uint64_t Fleet_Root_AAG(void* widget,std::int32_t index) { return leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),index); }
// Signatures from call sites: slots 15/16 use RCX widget, DL predicate;
// 0x1403e5265,5273,530e,5658,5666,568f,5720,572e,5753,57c6,57ea,5812,58bf,58d3,58fb.
void Fleet_Bool_AAG(void* widget,std::size_t slot,std::uint8_t value) { Search_Slot_AAG<void (*)(void*,std::uint8_t)>(widget,slot)(widget,value); }
// signature from 0x1403e55ec,56c9: RCX widget, RAX child, slot 92.
void* Fleet_Child_AAG(void* widget) { return Search_Slot_AAG<void* (*)(void*)>(widget,92)(widget); }
// signature from 0x1403e562d,56fd,5785,5859: RCX widget only, AL predicate, slot 95.
bool Fleet_Active_AAG(void* widget) { return Search_Slot_AAG<bool (*)(void*)>(widget,95)(widget); }
// signature from 0x1403e5795,5872: RCX widget only, ignored result, slot 94.
void Fleet_Clear_AAG(void* widget) { Search_Slot_AAG<void (*)(void*)>(widget,94)(widget); }
// signature from 0x1403e564a,5712: RCX widget, DL=1, R8D=0, ignored result, slot 93.
void Fleet_Select_AAG(void* widget) { Search_Slot_AAG<void (*)(void*,std::uint8_t,std::uint32_t)>(widget,93)(widget,1,0); }
// signature from 0x1403e560d,56ea,57ae,588c,58a7: RCX widget, RDX image, ignored result, slot 22.
void Fleet_Image_AAG(void* widget,void* source) {
    auto fn=Search_Slot_AAG<void (*)(void*,const char*)>(widget,22);
    const char* image=source ? reimpl::original<const char* (*)(void*,std::int32_t)>(0x14034be00)(source,0) : nullptr;
    fn(widget,image);
}
void Fleet_Copy_Text_AAG(std::int32_t id,const game_stl::WString* source) {
    game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=0;
    if(source->Size<8) { std::memcpy(copy.Buffer,source->c_str(),16);copy.Capacity=7; }
    else {
        auto capacity=source->Size|7;
        if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL;
        copy.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&copy,capacity+1));
        std::memcpy(copy.Pointer,source->c_str(),source->Size*2+2);copy.Capacity=capacity;
    }
    copy.Size=source->Size;
    leaf::Set_Component_Text_And_Tidy_MG(id,&copy);
}
}
namespace leaf {
void Refresh_Fleet_Controls_AAG(void* self) {
    auto* ui=static_cast<Fleet_UI_AAG*>(self);
    if(!ui->Object || !ui->Enabled) return;
    void* owners=::players::Primary_Field<void>();
    void* owner=collision::Find_Owner_By_Index(owners,ui->Object->Owner);
    if(owner!=Current_Pointer(owners)) {
        auto* planet=ui->Object->Planet;
        if(!Has_Ground_Visibility_QL(ui->Object,-1) &&
            (planet->Visibility==-1 || !static_cast<Fleet_Owner_AAG*>(Current_Pointer(owners))->Type->Observer)) {
            ui->Foreign=0;Close_Campaign_Modal_AAC(self);return;
        }
        ui->Foreign=1;
    }
    DynamicVectorClass<void*> parents,children;
    engine::modes::Install_Vector_Table(&parents,engine::modes::Vector_Kind::Object_Pointers);parents.Vector=nullptr;parents.ActiveCount=0;parents.VectorMax=0;parents.IsAllocated=0;
    // signature from call site 0x1403e4db2: RCX object, EDX=3, RAX interface, slot 2.
    void* behavior=Search_Slot_AAG<void* (*)(void*,std::uint32_t)>(ui->Object,2)(ui->Object,3);
    const auto current_owner=Current_Pointer_Field_4C(owners);
    const auto slots=Owned_Named_Category_Count(0x2cb);
    engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);children.Vector=nullptr;children.ActiveCount=0;children.VectorMax=0;children.IsAllocated=0;
    Fleet_Tree_AAG tree;tree.Size=0;
    tree.Head=static_cast<Fleet_Node_AAG*>(game_stl::Game_New(0x38));
    tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
    const bool below_limit=Count_Entries_Without_Flag2_Entry(behavior,ui->Object)<*engine::config::Game_Constants_Field<std::int32_t,0x10c8>();
    for(std::int32_t category=0;category<=2;++category) {
        parents.ActiveCount=0;Collect_Objects_By_Tag_BU(behavior,ui->Object,category,&parents);
        for(std::int32_t i=0;i<parents.ActiveCount;++i) {
            children.ActiveCount=0;
            if(static_cast<Fleet_Id_AAG*>(Get_Cached_Owner_Value_KR(parents.Vector[i]))->Id!=current_owner) continue;
            Append_Contained_Objects_CF(parents.Vector[i],&children,0);
            void* parent=parents.Vector[i];
            std::int32_t distinct=0;
            for(std::int32_t j=0;j<children.ActiveCount;++j) {
                auto* child=static_cast<Fleet_UI_Object_AAG*>(children.Vector[j]);
                if((child->Flags&2) || child->Parent!=parent || (child->GUI && child->GUI->Hidden)) continue;
                void* key=Tail_To_1403973b0_If_Nonnull(self,child);
                const auto affiliation=child->GUI ? child->GUI->Index : -1;
                auto* entry=Fleet_Lower_AAG(&tree,key);
                if(entry->Nil || reinterpret_cast<std::uintptr_t>(key)<reinterpret_cast<std::uintptr_t>(entry->Key)) entry=tree.Head;
                if(entry==tree.Head) {
                    Fleet_Subscript_AAG(&tree,key)->Count=1;
                    Fleet_Subscript_AAG(&tree,key)->Value=child;
                    if(++distinct>=slots) break;
                } else {
                    ++entry->Count;
                    if(affiliation!=*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) {
                        const auto previous=entry->Value->GUI ? entry->Value->GUI->Index : -1;
                        entry->Value=child;
                        if(previous==*engine::config::Game_Constants_Field<std::int32_t,0x120b0>() || (child->GUI && child->GUI->Notify)) {
                            void* memory=game_stl::Game_New(0x50);
                            void* event=memory ? Construct_SetGuiIndex_Event(memory) : nullptr;
                            Set_Dword_Pair_RV(event,child->Id,static_cast<std::uint32_t>(previous));
                            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
                        }
                        reimpl::original<void (*)(void*,std::int32_t)>(0x1403a87c0)(child,previous);
                    }
                }
            }
        }
    }
    std::int32_t used=0,widget_id=0x2cb;
    for(auto* entry=tree.Head->Left;entry!=tree.Head && used<slots;entry=Fleet_Next_AAG(entry)) {
        if(entry->Value->Transport==-1) continue;
        reimpl::original<void (*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,widget_id,reinterpret_cast<std::uintptr_t>(entry->Value),reinterpret_cast<std::uintptr_t>(entry->Key),entry->Count,1,1,0);
        void* widget=Fleet_Widget_By_Id_AAG(widget_id);
        Fleet_Bool_AAG(widget,16,(!below_limit || ui->Foreign) ? 1 : 0);
        ++used;++widget_id;
    }
    // A planet without transports has no orbital icon to receive a
    // single-company drop. The galaxy-view marker boards the whole garrison.
    // Show a drop marker in the first empty slot without assigning
    // a fleet or changing the planet until the normal drop event runs.
    if(!used&&slots>0&&!ui->Foreign&&owner==Current_Pointer(owners)&&ui->Selected&&
       ui->Selected->Id-0x32fu<10u) {
        const auto root=Fleet_Root_AAG(ui->Selected,0);
        auto* source=root==~std::uintptr_t{0}?nullptr:reinterpret_cast<Fleet_UI_Object_AAG*>(root);
        auto* widget=Fleet_Widget_By_Id_AAG(0x2cb);
        if(widget&&source&&source->Parent==ui->Object&&source->Owner==current_owner&&
           source->Transport!=-1&&!(source->Flags&2)) {
            Set_Pointer_Slot_RX(widget,nullptr,0);
            Fleet_Image_AAG(widget,ui->Selected);
            Fleet_Bool_AAG(widget,16,0);
            Fleet_Bool_AAG(widget,15,0);
            ++used;
        }
    }
    for(;used<slots;++used) {
        void* widget=Fleet_Widget_By_Id_AAG(used+0x2cb);
        if(widget) { Fleet_Bool_AAG(widget,15,1);Set_Pointer_Slot_RX(widget,nullptr,0); }
    }
    const auto ship_limit=Owned_Named_Category_Count(0x60);
    auto* counts=static_cast<Fleet_Count_AAG*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(ui->Object));
    wchar_t buffer[16];
    leaf::Format_Wide_Counted_IY(buffer,16,L"%d/%d",counts->Count,ship_limit);
    game_stl::WString ships;ships.Pointer=nullptr;ships.Size=0;ships.Capacity=7;
    reimpl::original<void* (*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&ships,buffer,std::wcslen(buffer));
    Fleet_Copy_Text_AAG(0x2b7,&ships);
    const auto ground_count=reimpl::original<std::int32_t (*)(void*,void*)>(0x1403f8af0)(behavior,ui->Object);
    const auto ground_limit=reimpl::original<std::int32_t (*)(void*,void*)>(0x140372740)(ui->Object->Type,ui->Object);
    leaf::Format_Wide_Counted_IY(buffer,16,L"%d/%d",ground_count,ground_limit);
    game_stl::WString ground;ground.Pointer=nullptr;ground.Size=0;ground.Capacity=7;
    reimpl::original<void* (*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&ground,buffer,std::wcslen(buffer));
    Fleet_Copy_Text_AAG(0x2b9,&ground);
    if(ui->Enabled && (ui->PreviousShips!=counts->Count || ui->PreviousGround!=ground_count)) {
        Populate_Map_Markers_XC(self);Refresh_Planet_Markers_XE(self);Refresh_Object_Markers_SN(self);
    }
    if(ui->Selected) {
        const auto selected=ui->Selected->Id;
        const bool ship_selection=selected-0x2cbu<20 || selected-0x32fu<10;
        if(ship_selection || selected-0x2dfu<33) {
            const auto first=ship_selection ? 0x32f : 0x2df;
            const auto last=ship_selection ? 0x339 : 0x300;
            for(std::int32_t id=first;id<last;++id) {
                void* widget=Fleet_Widget_By_Id_AAG(id);
                if(widget==ui->Selected) {
                    void* child=Fleet_Child_AAG(widget);
                    if(child) Fleet_Image_AAG(child,widget);
                } else {
                    std::uint64_t kind=0;
                    if(!ship_selection) kind=Fleet_Root_AAG(widget,3);
                    if(widget && !Fleet_Active_AAG(widget) && (ship_selection || static_cast<std::uint32_t>(kind)-1u<2)) {
                        Fleet_Select_AAG(widget);Fleet_Bool_AAG(widget,16,0);Fleet_Bool_AAG(widget,15,0);
                    }
                }
            }
            for(std::int32_t id=ship_selection ? 0x2df : 0x32f;id<(ship_selection ? 0x300 : 0x339);++id) Fleet_Bool_AAG(Fleet_Widget_By_Id_AAG(id),16,1);
        }
    } else {
        for(std::int32_t id=0x32f;id<0x339;++id) {
            void* widget=Fleet_Widget_By_Id_AAG(id);
            if(widget && Fleet_Active_AAG(widget)) Fleet_Clear_AAG(widget);
            Fleet_Image_AAG(widget,widget);
            if(!(ui->Flags&1)) Fleet_Bool_AAG(widget,15,1);
            else {
                const auto kind=Fleet_Root_AAG(widget,1);Fleet_Bool_AAG(widget,15,kind==0);
                const auto root=Fleet_Root_AAG(widget,0);Fleet_Bool_AAG(widget,16,root==0 || ui->Foreign);
            }
        }
        for(std::int32_t id=0x2df;id<0x300;++id) {
            void* widget=Fleet_Widget_By_Id_AAG(id);
            const auto kind=Fleet_Root_AAG(widget,3);
            if(!widget) continue;
            if(Fleet_Active_AAG(widget) && static_cast<std::uint32_t>(kind)-1u<2) Fleet_Clear_AAG(widget);
            if(static_cast<std::uint32_t>(kind)==1 || static_cast<std::uint32_t>(kind)==2) Fleet_Image_AAG(widget,widget);
            else Fleet_Image_AAG(widget,nullptr);
            if(!(ui->Flags&2)) Fleet_Bool_AAG(widget,15,1);
            else {
                Fleet_Bool_AAG(widget,15,static_cast<std::uint32_t>(kind)==0);
                const auto root=Fleet_Root_AAG(widget,0);Fleet_Bool_AAG(widget,16,root==0 || ui->Foreign);
            }
        }
    }
    game_stl::Tidy(&ground);game_stl::Tidy(&ships);
    auto* node=tree.Head->Parent;
    while(!node->Nil) {
        reimpl::original<void (*)(void*,void*,void*)>(0x14010cb00)(&tree,&tree,node->Right);
        auto* left=node->Left;game_stl::Game_Delete(node,0x38);node=left;
    }
    game_stl::Game_Delete(tree.Head,0x38);
    engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);Free_Dynamic_AAG(&children);
    engine::modes::Install_Vector_Table(&parents,engine::modes::Vector_Kind::Object_Pointers);Free_Dynamic_AAG(&parents);
}
REIMPL_REPLACE(0x1403e4cb0,leaf::Refresh_Fleet_Controls_AAG);
}

static_assert(offsetof(Object_AAG,VTable)==0);

static_assert(offsetof(Behavior_AAG,VTable)==0);

static_assert(offsetof(Lua_Bool_AAG,VTable)==0);

static_assert(offsetof(Ability_AAG,VTable)==0);

static_assert(offsetof(Lock_Object_AAG,VTable)==0);

static_assert(offsetof(Lock_Behavior_AAG,VTable)==0);

static_assert(offsetof(Rebuild_Object_AAG,VTable)==0);
