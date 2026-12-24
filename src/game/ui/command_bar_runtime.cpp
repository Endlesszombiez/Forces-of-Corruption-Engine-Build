#include "game/maps/markers.hpp"
#include "game/text/font_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/atlas_index.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "command_bar_runtime.hpp"
#include "named_metadata.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <windows.h>
namespace engine::ui {
namespace {
alignas(8) unsigned char storage[kCommandBarBytes]{};
bool live=false;bool shutting_down=false;

using Delete=void*(*)(void*,std::uint32_t);
struct Vector {const Delete* Table;void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Vector)==0x18);
template<CommandVector Kind>void* Delete_Vector(void* p,std::uint32_t flags){Destroy_Command_Vector(p,Kind);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
constinit const Delete tables[][1]={
 {Delete_Vector<CommandVector::Buttons>},{Delete_Vector<CommandVector::Named>},{Delete_Vector<CommandVector::Blips>},
 {Delete_Vector<CommandVector::Quads>},{Delete_Vector<CommandVector::Text>},{Delete_Vector<CommandVector::Planets>},
 {Delete_Vector<CommandVector::Types>},{Delete_Vector<CommandVector::Components>},{Delete_Vector<CommandVector::Tutorials>},
 {Delete_Vector<CommandVector::Objects>},{Delete_Vector<CommandVector::Corruption>}};
// XA has no original exception handler. This guard improves unpublished-prefix
// ownership; XB requires fully constructed sentinels and cannot clean a prefix.
void Destroy_Unpublished_Prefix() noexcept {
 struct Allocation {std::size_t Offset;std::size_t Bytes;};
 constexpr Allocation allocations[]={{0x2af8,0x50},{0x2a40,0x38},{0x29e8,0x10},{0x29c0,0x10},{0x2998,0x10},{0x2970,0x10},
  {0x2018,0x30},{0x2008,0x30},{0x1ff8,0x30},{0x670,0x50},{0x660,0x30},{0x650,0x18},{0x640,0x30},{0x630,0x30}};
 if(auto* texture=*reinterpret_cast<void**>(storage+0xdd0)) {
  auto* ref=static_cast<unsigned char*>(texture)+0x40;(*reinterpret_cast<void(***)(void*)>(ref))[1](ref);
 }
 for(auto a:allocations)foundation::Deallocate_Sized(*reinterpret_cast<void**>(storage+a.Offset),a.Bytes);
 std::memset(storage,0,sizeof(storage));
}
}
void Install_Command_Vector(void* p,CommandVector kind) noexcept{if(kind==CommandVector::Objects)engine::modes::Install_Vector_Table(p,engine::modes::Vector_Kind::Object_Pointers);else static_cast<Vector*>(p)->Table=tables[static_cast<unsigned>(kind)];}
std::uintptr_t Destroy_Command_Vector(void* p,CommandVector kind){
 if(kind==CommandVector::Objects){engine::modes::Delete_Object_Pointers(p,0);return 0;}
 Install_Command_Vector(p,kind);auto& v=*static_cast<Vector*>(p);if(!v.Data)return 0;
 if(kind==CommandVector::Corruption)return leaf::Clear_Type_Selection_Vector_PY(p);
 if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);
 else if(kind==CommandVector::Named)leaf::Delete_Named_Elements_QJ(v.Data,3);
 else foundation::Deallocate(v.Data);
 v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;return 0;
}
int Initialize_Command_Bar(){
 if(live)return 0;
 // WR touches both owners during shutdown. Construct them first so their
 // static destructors run after the command bar exit callback. Neither allocates.
 (void)engine::tutorial::State();(void)atlas::Command_Bar_Texture();(void)engine::text::Font_Manager();
 static const bool registered=[] {if(std::atexit(Shutdown_Command_Bar))throw std::runtime_error("Command bar exit registration failed");return true;}();(void)registered;
 std::memset(storage,0,sizeof(storage));
 try{leaf::Construct_Command_Bar_XA(storage);}catch(...){Destroy_Unpublished_Prefix();throw;}
 live=true;return 0;
}
REIMPL_REPLACE(0x1400178a0,Initialize_Command_Bar);
REIMPL_REPLACE(0x1407ef570,Shutdown_Command_Bar);
void* Command_Bar(){Initialize_Command_Bar();return storage;}
void* Peek_Command_Bar() noexcept{return live?storage:nullptr;}
void Shutdown_Command_Bar() noexcept{if(live && !shutting_down && !engine::maps::Marker_Operation_Active()){shutting_down=true;leaf::Destroy_Command_Bar_Owner_XB(storage);engine::text::Clear_Component_Fallback_Font();live=false;std::memset(storage,0,sizeof(storage));shutting_down=false;}}
void Clear_Command_Settings_Payloads(void* self) noexcept {
 struct Node {Node* Left;Node* Parent;Node* Right;std::uint8_t Color,Nil;std::uint8_t Padding[6];std::uint32_t Key,Padding24;void* Value;};
 static_assert(sizeof(Node)==0x30 && offsetof(Node,Value)==0x28);
 auto* head=*reinterpret_cast<Node**>(static_cast<unsigned char*>(self)+0x630);
 if(!head)return;
 auto retire=[](auto&& recurse,Node* node)->void {
  if(!node || node->Nil)return;
  recurse(recurse,node->Left);recurse(recurse,node->Right);
  if(node->Value){leaf::Destroy_String_Settings_LS(node->Value);game_stl::Game_Delete(node->Value,0x3e8);node->Value=nullptr;}
 };
 retire(retire,head->Parent);
}
void Clear_Named_Bindings() noexcept{for(auto& record:Named_Metadata())record.Binding=nullptr;}
void*& Named_Binding(std::int32_t index) noexcept{return Named_Metadata()[index].Binding;}
}

#include "core/hook.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ability/registry.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/application/development_session.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/music_database.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/speech_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/config/game_constants.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/events/queue.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/io/archive_manager.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_fc/minimap_bounds.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/localization/database.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/script/budget_wrapper.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/players/color_lookup.hpp"
#include "game/players/control_source_query.hpp"
#include "game/players/registry_access.hpp"
#include "game/production/construction_record.hpp"
#include "game/render/color_components.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
#include "game/render/effect_serialization_legacy.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/render_state.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/xml/document.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <d3d9.h>
#include <initializer_list>
#include <intrin.h>
#include <windows.h>
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/statics/static_templates.hpp"
namespace {
using namespace leaf;
struct Icon_Type_ZO { std::uint8_t Pad[0x13]; std::uint8_t First; std::uint8_t Pad14[3]; std::uint8_t Second; std::uint8_t Pad18[0x7e]; std::uint8_t ShowChildren; };
static_assert(offsetof(Icon_Type_ZO, First) == 0x13);
static_assert(offsetof(Icon_Type_ZO, Second) == 0x17);
static_assert(offsetof(Icon_Type_ZO, ShowChildren) == 0x96);
struct Icon_Object_ZO;
struct Icon_Group_ZO { std::uint8_t Pad[0x20]; Icon_Object_ZO** Objects; std::int32_t Count; };
static_assert(offsetof(Icon_Group_ZO, Objects) == 0x20);
static_assert(offsetof(Icon_Group_ZO, Count) == 0x28);
struct Icon_Object_ZO { std::uint8_t Pad[0xf8]; Icon_Group_ZO* Group; std::uint8_t Pad100[0x198]; Icon_Type_ZO* Type; std::uint8_t Pad2a0[0x10]; Icon_Object_ZO* Parent; std::uint8_t Pad2b8[0x7f]; std::int8_t Container; std::uint8_t Pad338[0x10]; std::int8_t Visible; };
static_assert(offsetof(Icon_Object_ZO, Group) == 0xf8);
static_assert(offsetof(Icon_Object_ZO, Type) == 0x298);
static_assert(offsetof(Icon_Object_ZO, Parent) == 0x2b0);
static_assert(offsetof(Icon_Object_ZO, Container) == 0x337);
static_assert(offsetof(Icon_Object_ZO, Visible) == 0x348);
struct Icon_Pair_ZO { void* Text; void* Detail; std::uint8_t Stale; std::uint8_t Tail[7]; };
static_assert(sizeof(Icon_Pair_ZO) == 0x18);
static_assert(offsetof(Icon_Pair_ZO, Detail) == 8);
static_assert(offsetof(Icon_Pair_ZO, Stale) == 0x10);
struct Icon_Node_ZO { Icon_Node_ZO *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; Icon_Object_ZO* Key; Icon_Pair_ZO* Value; };
static_assert(sizeof(Icon_Node_ZO) == 0x30);
static_assert(offsetof(Icon_Node_ZO, Parent) == 8);
static_assert(offsetof(Icon_Node_ZO, Right) == 0x10);
static_assert(offsetof(Icon_Node_ZO, Color) == 0x18);
static_assert(offsetof(Icon_Node_ZO, Nil) == 0x19);
static_assert(offsetof(Icon_Node_ZO, Key) == 0x20);
static_assert(offsetof(Icon_Node_ZO, Value) == 0x28);
struct Icon_Map_ZO { Icon_Node_ZO* Head; std::uint64_t Size; };
static_assert(offsetof(Icon_Map_ZO, Size) == 8);
struct Icon_Pointers_ZO { void* VTable; Icon_Object_ZO** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Icon_Pointers_ZO) == 0x18);
static_assert(offsetof(Icon_Pointers_ZO, Data) == 8);
static_assert(offsetof(Icon_Pointers_ZO, Count) == 0x10);
static_assert(offsetof(Icon_Pointers_ZO, Capacity) == 0x14);
struct Icon_Owner_ZO { std::uint8_t Pad[0xfc0]; void* Camera; std::uint8_t Padfc8[0x30]; float Width,Height; std::uint8_t Pad1000[8]; float ScaleX,ScaleY; std::uint8_t Pad1010[0xfe8]; Icon_Map_ZO Map; std::uint8_t Pad2008[0x20]; void** Widget; std::uint8_t Pad2030[0x170]; void* Selected; std::uint8_t Pad21a8[0x4f1]; std::uint8_t Disabled; std::uint8_t Pad269a; std::uint8_t Category; };
static_assert(offsetof(Icon_Owner_ZO, Camera) == 0xfc0);
static_assert(offsetof(Icon_Owner_ZO, Width) == 0xff8);
static_assert(offsetof(Icon_Owner_ZO, Height) == 0xffc);
static_assert(offsetof(Icon_Owner_ZO, ScaleX) == 0x1008);
static_assert(offsetof(Icon_Owner_ZO, ScaleY) == 0x100c);
static_assert(offsetof(Icon_Owner_ZO, Map) == 0x1ff8);
static_assert(offsetof(Icon_Owner_ZO, Widget) == 0x2028);
static_assert(offsetof(Icon_Owner_ZO, Selected) == 0x21a0);
static_assert(offsetof(Icon_Owner_ZO, Disabled) == 0x2699);
static_assert(offsetof(Icon_Owner_ZO, Category) == 0x269b);
struct Icon_Mode_ZO { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Icon_Mode_ZO, Registry) == 0x18);
struct Icon_Registry_ZO { std::uint8_t Pad[0x68]; std::int32_t Count; };
static_assert(offsetof(Icon_Registry_ZO, Count) == 0x68);
struct Icon_Detail_ZO { std::uint8_t Pad[0xc8]; std::uint8_t VectorC8[0x18],VectorE0[0x18]; std::uint8_t Padf8[0x40]; void* Release138; std::uint8_t Pad140[0x48]; void* Release188; std::uint8_t Pad190[0x48]; void* Release1d8; std::uint8_t Pad1e0[0x48]; void* Release228; std::uint8_t Pad230[0x48]; void* Release278; std::uint8_t Pad280[0x48]; void* Release2c8; };
static_assert(offsetof(Icon_Detail_ZO, VectorC8) == 0xc8);
static_assert(offsetof(Icon_Detail_ZO, VectorE0) == 0xe0);
static_assert(offsetof(Icon_Detail_ZO, Release138) == 0x138);
static_assert(offsetof(Icon_Detail_ZO, Release188) == 0x188);
static_assert(offsetof(Icon_Detail_ZO, Release1d8) == 0x1d8);
static_assert(offsetof(Icon_Detail_ZO, Release228) == 0x228);
static_assert(offsetof(Icon_Detail_ZO, Release278) == 0x278);
static_assert(offsetof(Icon_Detail_ZO, Release2c8) == 0x2c8);
struct Widget_Metrics_ZO { std::uint8_t Pad[0x14]; float Scale; std::uint8_t Pad18[0x18]; float Height; };
static_assert(offsetof(Widget_Metrics_ZO, Scale) == 0x14);
static_assert(offsetof(Widget_Metrics_ZO, Height) == 0x30);
Icon_Node_ZO* Next_Icon_Node_ZO(Icon_Node_ZO* node) {
    if (!node->Right->Nil) { node = node->Right; while (!node->Left->Nil) node = node->Left; return node; }
    auto* parent = node->Parent;
    while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
    return parent;
}
void Append_Icon_Pointer_ZO(Icon_Pointers_ZO& vector, Icon_Object_ZO* value) {
    const auto capacity = static_cast<std::int32_t>(vector.Capacity << 1) >> 1;
    if (vector.Count >= capacity) {
        const auto next = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(capacity/10<10?10:capacity/10);
        if (!next) {
            if (vector.Data) { game_stl::Game_Delete(vector.Data,std::uint64_t{0}); vector.Data = nullptr; vector.Capacity &= 0x80000000; vector.Count = 0; }
        } else {
            const auto size = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)));
            auto* data = static_cast<Icon_Object_ZO**>(game_stl::Game_New(size>SIZE_MAX/8?SIZE_MAX:size*8));
            if (vector.Data) {
                const auto copy = static_cast<std::int32_t>(next)<capacity?static_cast<std::int32_t>(next):capacity;
                for (std::int32_t i = 0; i < copy; ++i) data[i] = vector.Data[i];
                game_stl::Game_Delete(vector.Data,std::uint64_t{0});
            } else vector.Count = 0;
            vector.Data = data;
            vector.Capacity = (vector.Capacity & 0x80000000) | (next & 0x7fffffff);
            if (static_cast<std::int32_t>(next) < vector.Count) vector.Count = static_cast<std::int32_t>(next);
        }
    }
    vector.Data[vector.Count++] = value;
}
template<class R,class... A> R Virtual_WK(void* object,std::size_t slot,A... args){return (*static_cast<R(***)(void*,A...)>(object))[slot](object,args...);}
struct Owner_Ids_WK {std::uint32_t Unknown;std::int32_t Owner;std::uint32_t Unknown8;std::int32_t OriginalOwner;};
struct Button_Panel_WK {std::uint8_t Pad[0x211c];std::int32_t Mode;std::uint8_t Gap2120[0x579];std::uint8_t ForceEnabled;std::uint8_t Gap269a;std::uint8_t ColorMode;};
struct Button_Object_WK {std::uint8_t Pad[0x331];std::int8_t Number;std::uint8_t Gap332[0x16];std::uint8_t Aggregate;std::uint8_t Gap349[0x59];std::uint8_t Flags;};
struct Button_Pair_WK {void* Primary;void* Secondary;};
struct Button_Owner_WK {std::uint8_t Pad[0x50];std::int32_t ColorIndex;std::uint8_t Gap54[0x14];void* Faction;};
struct Button_Image_WK {std::uint8_t Pad[0x30];float Opacity;};
struct Button_Ability_WK {std::int32_t State;float Recharge;std::uint8_t Available;std::uint8_t Pad[7];};
static_assert(offsetof(Button_Panel_WK,Mode)==0x211c);
static_assert(offsetof(Button_Panel_WK,ForceEnabled)==0x2699);
static_assert(offsetof(Button_Panel_WK,ColorMode)==0x269b);
static_assert(offsetof(Button_Object_WK,Number)==0x331);
static_assert(offsetof(Button_Object_WK,Aggregate)==0x348);
static_assert(offsetof(Button_Object_WK,Flags)==0x3a2);
static_assert(offsetof(Button_Pair_WK,Secondary)==8);
static_assert(offsetof(Button_Owner_WK,ColorIndex)==0x50);
static_assert(offsetof(Button_Owner_WK,Faction)==0x68);
static_assert(offsetof(Button_Image_WK,Opacity)==0x30);
static_assert(offsetof(Button_Ability_WK,State)==0);
static_assert(offsetof(Button_Ability_WK,Recharge)==4);
static_assert(offsetof(Button_Ability_WK,Available)==8);
void Progress_Button_WK(void* button,float progress){auto maximum=statics::Field_Of_Member_Or_Zero<0x80,0x3bc>(static_cast<const std::uint8_t*>(button));float ceiling=std::ceil(progress*static_cast<float>(maximum));leaf::Change_Selection_Index_CQ(button,_mm_cvttss_si32(_mm_set_ss(ceiling)));}
void Clear_Icon_Map_Native(Icon_Map_ZO& map){auto* head=map.Head;statics::Erase_Tree_Trivial<0x30>(&map,&map,reinterpret_cast<statics::TreeNodeLayout*>(head->Parent));head->Left=head->Parent=head->Right=head;map.Size=0;}
}
std::uintptr_t engine::ui::Refresh_Object_Button(void* self,void* rawObject,void* rawPair){
 using namespace leaf;
 auto* s=static_cast<Button_Panel_WK*>(self);auto* object=static_cast<Button_Object_WK*>(rawObject);auto* pair=static_cast<Button_Pair_WK*>(rawPair);
 const auto playerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* style=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf3));
 // All widget calls below have signatures from their call sites. Slot 58 takes
 // rcx widget, edx state (0x140311b0c/1b2a); slot 59 reads EAX, rcx only (1b15).
 if(gameobject::Has_Selection_Flag(reinterpret_cast<GameObjectClass*>(object)))Virtual_WK<void>(pair->Primary,58,std::uint32_t{3});
 else if(Virtual_WK<std::int32_t>(pair->Primary,59)!=2)Virtual_WK<void>(pair->Primary,58,std::uint32_t{1});
 if(!s->ColorMode){auto owner=static_cast<Owner_Ids_WK*>(Get_Cached_Owner_Value_KR(object))->Owner;auto* player=static_cast<Button_Owner_WK*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));
  auto* defaultColor=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80,0x358>(style));float color[4];Copy_Float4(color,defaultColor);
  if(player){std::memcpy(color,Select_Field_By_Current(player->Faction,0),16);if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1)std::memcpy(color,players::Lookup_Color(player->ColorIndex),16);
   engine::graphics::Set_Color_Alpha(reinterpret_cast<std::uint8_t*>(color),static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(defaultColor[3]*255.0f))));}
  // Signature from 0x140311bd4: rcx widget, rdx narrow text; original saves vtable across helper.
  using SetText=void(*)(void*,const char*);auto setText=(*static_cast<SetText**>(pair->Primary))[22];const char* text=engine::ui::Component_String_At(pair->Primary,0);setText(pair->Primary,text);
  // Signature from 0x140311be4: rcx widget, rdx float4, slot 3.
  Virtual_WK<void>(pair->Primary,3,color);
 }else if(s->ColorMode==1)Virtual_WK<void>(pair->Primary,22,std::uint32_t{0});
 void* aggregate=nullptr;std::int32_t members=0;
 if(object->Aggregate==0xff)Progress_Button_WK(pair->Secondary,Get_Clamped_Progress_BW(object));
 else {
  // Signature from 0x140311c31: rcx object, edx behavior 22, rax pointer; slot 2.
  aggregate=Virtual_WK<void*>(object,2,std::uint32_t{22});members=collision::Interface_Member_Count(aggregate);if(pair->Secondary)Progress_Button_WK(pair->Secondary,Mean_Aggregate_Value_CA(aggregate));
  // Signature from 0x140311c9e/1dd7: rcx widget, rdx wide string or null,
  // r8b enabled, r9d zero; slot 41, no return consumed.
  if(object->Number<0)Virtual_WK<void>(pair->Primary,41,static_cast<void*>(nullptr),std::uint8_t{1},std::uint32_t{0});
  else{wchar_t buffer[16];Format_Wide_Counted_IY(buffer,16,L"%d",static_cast<std::int32_t>(object->Number));game_stl::WString number;number.Pointer=nullptr;number.Size=0;number.Capacity=7;Assign_Wide_Text_TC(&number,buffer,std::wcslen(buffer));Virtual_WK<void>(pair->Primary,41,&number,std::uint8_t{1},std::uint32_t{0});game_stl::Tidy(&number);}
 }
 bool showSpecial=false;
 if(s->Mode==2 && Child_Id_Lookup_Then_Flag_Clear(object,Current_Pointer(::players::Primary_Field<void>()),0)){
  void* type;auto ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(s,object,&type,0));Button_Ability_WK state;Get_Ability_State_VZ(s,&state,object,ability);bool ready=state.State==2;std::int32_t secondary=0;
  if(!ready){ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(s,object,&type,1));Button_Ability_WK other;auto* result=static_cast<Button_Ability_WK*>(Get_Ability_State_VZ(s,&other,object,ability));std::memcpy(&state,result,8);ready=state.State==2;secondary=1;}
  // Signatures from 0x140311d31/1ebd/1f1b: rcx widget, rdx icon text; slot 26.
  if(ready){game_stl::String text;auto* result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&text),secondary,type);Virtual_WK<void>(pair->Primary,26,reinterpret_cast<game_stl::String*>(result)->c_str());game_stl::Tidy(&text);
   // Signature from 0x140311f04: rcx widget only, rax image pointer; slot 81.
   Virtual_WK<Button_Image_WK*>(pair->Primary,81)->Opacity=1.0f;
  }else Virtual_WK<void>(pair->Primary,26,std::uint32_t{0});
  if(object->Flags&2){void* special=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x103));
   // Signature from 0x140311f49: rcx widget, rdx icon; slot 27; vtable saved across helper.
   using SetIcon=void(*)(void*,const char*);auto setIcon=(*static_cast<SetIcon**>(pair->Primary))[27];const char* text=statics::String_Field_Or_Null<0x70>(static_cast<const std::uint8_t*>(special));setIcon(pair->Primary,text);
   // Signature from 0x140311f55: rcx widget only, rax image pointer; slot 82.
   Virtual_WK<Button_Image_WK*>(pair->Primary,82)->Opacity=1.0f;showSpecial=true;
  }
 }else Virtual_WK<void>(pair->Primary,26,std::uint32_t{0});
 if(!showSpecial)Virtual_WK<void>(pair->Primary,27,std::uint32_t{0});
 void* mode=*engine::modes::Manager_Field<void*,0x38>();std::uint8_t enabled=1;
 if(Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(playerId)),0))enabled=0;
 else{if(object->Aggregate==0xff){if(!Check_Mode_Grid_Points_PC(mode,playerId,object,0))enabled=0;}
  else for(std::int32_t i=0;i<members;++i){void* member=collision::Interface_Member_At(aggregate,i);if(!Check_Mode_Grid_Points_PC(mode,playerId,member,0) && !leaf::Timeout_Check_Field_2BC_Entry(member)){enabled=0;break;}}
  if(leaf::Timeout_Check_Field_2BC_Entry(object))enabled=1;
 }
 if(s->ColorMode==2 || s->ForceEnabled)enabled=1;if(!leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(pair->Primary),2))enabled=1;
 // Signature from 0x140312029: rcx widget, edx enabled, slot 15, result ignored.
 Virtual_WK<void>(pair->Primary,15,static_cast<std::uint32_t>(enabled));
 // Tail at 0x14031204f: slot 15, integer RAX passes through (rules 5/9).
 // r8/r9 were volatile across previous calls; pass zero for their don't-care values.
 return Virtual_WK<std::uintptr_t>(pair->Secondary,15,static_cast<std::uint32_t>(enabled),std::uintptr_t{0},std::uintptr_t{0});
}
void engine::ui::Refresh_Object_Icons(void* self) {
    using namespace leaf;
    auto* owner = static_cast<Icon_Owner_ZO*>(self);
    auto& map = owner->Map;
    for (auto* node = map.Head->Left; node != map.Head; node = Next_Icon_Node_ZO(node)) node->Value->Stale = 1;
    Icon_Pointers_ZO objects{};
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    Icon_Pointers_ZO associations{};
    engine::modes::Install_Vector_Table(&associations,engine::modes::Vector_Kind::Object_Pointers);
    auto remember = [&](Icon_Object_ZO* object, Icon_Object_ZO* association) {
        if (objects.Data) for (std::int32_t i = 0; i < objects.Count; ++i) if (objects.Data[i] == object) return;
        Append_Icon_Pointer_ZO(objects,object);
        Append_Icon_Pointer_ZO(associations,association);
    };
    auto eligible = [](const Icon_Type_ZO* type) { return type && (type->First || type->Second); };
    if (owner->Category != 2 && !owner->Disabled) {
        const auto count = static_cast<Icon_Registry_ZO*>((*engine::modes::Manager_Field<Icon_Mode_ZO*,0x38>())->Registry)->Count;
        for (std::int32_t index = 0; index < count; ++index) {
            void* registry = (*engine::modes::Manager_Field<Icon_Mode_ZO*,0x38>())->Registry;
            auto* object = static_cast<Icon_Object_ZO*>(leaf::Cached_List_Element_At_Entry(registry,index));
            if (object->Visible != -1) {
                auto* node = map.Head;
                for (auto* cursor = map.Head->Parent; !cursor->Nil;) {
                    if (reinterpret_cast<std::uintptr_t>(cursor->Key) < reinterpret_cast<std::uintptr_t>(object)) cursor = cursor->Right;
                    else { node = cursor; cursor = cursor->Left; }
                }
                if (!node->Nil && reinterpret_cast<std::uintptr_t>(object) < reinterpret_cast<std::uintptr_t>(node->Key)) node = map.Head;
                Icon_Pair_ZO* pair;
                if (node == map.Head) {
                    void* foreground = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf3));
                    void* background = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf4));
                    pair = static_cast<Icon_Pair_ZO*>(Create_Object_Icon_YW(self,object,foreground,background,0));
                    struct Location { Icon_Node_ZO* Parent; std::uint32_t Left; std::uint32_t Padding; } location;
                    static_assert(offsetof(Location, Parent) == 0);
                    static_assert(offsetof(Location, Left) == 8);
                    static_assert(sizeof(Location) == 0x10);
                    location.Left = 0;
                    location.Parent = map.Head->Parent;
                    auto* lower = map.Head;
                    for (auto* cursor = location.Parent; !cursor->Nil;) {
                        location.Parent = cursor;
                        location.Left = reinterpret_cast<std::uintptr_t>(object) <= reinterpret_cast<std::uintptr_t>(cursor->Key);
                        if (location.Left) { lower = cursor; cursor = cursor->Left; }
                        else cursor = cursor->Right;
                    }
                    node = lower;
                    if (node->Nil || reinterpret_cast<std::uintptr_t>(object) < reinterpret_cast<std::uintptr_t>(node->Key)) {
                        if (map.Size == 0x555555555555555) Throw_Vector_Too_Long_RZ();
                        auto* fresh = static_cast<Icon_Node_ZO*>(game_stl::Game_New(0x30));
                        fresh->Key = object; fresh->Value = nullptr;
                        fresh->Left = fresh->Parent = fresh->Right = map.Head;
                        fresh->Color = fresh->Nil = 0;
                        node = static_cast<Icon_Node_ZO*>(Insert_Tree_Node_QI(&map,&location,fresh));
                    }
                    node->Value = pair;
                } else pair = node->Value;
                pair->Stale = 0;
                engine::ui::Refresh_Object_Button(self,object,pair);
                continue;
            }
            auto* group = object->Group;
            auto* type = static_cast<Icon_Type_ZO*>(GameObject_Get_Effective_Type_OV(object));
            if (object->Container == -1) {
                if (!group) {
                    if (!eligible(type)) continue;
                    auto* parent = object->Parent ? object->Parent : object;
                    bool position;
                    if (parent->Container == -1) {
                        remember(object,parent);
                        position = parent->Visible == -1;
                    } else {
                        auto* children = reinterpret_cast<Icon_Pointers_ZO*>(gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(parent)));
                        if (children->Count == 0) remember(object,parent);
                        position = !parent->Parent;
                    }
                    if (position) Position_Object_Ability_Icon_ZD(self,parent,reinterpret_cast<std::uint64_t>(object),0,1);
                } else {
                    std::int32_t offset = 0;
                    if (eligible(type)) {
                        offset = 1;
                        Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(object),0,group->Count+1);
                        remember(object,object);
                    }
                    for (std::int32_t i = 0; i < group->Count; ++i) {
                        auto* child = group->Objects[i];
                        if (child->Type->First || child->Type->Second) {
                            Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(child),i+offset,group->Count+offset);
                            remember(child,object);
                        }
                    }
                }
            } else {
                auto* children = reinterpret_cast<Icon_Pointers_ZO*>(gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object)));
                if (!eligible(type)) {
                    for (std::int32_t i = 0; i < children->Count; ++i) {
                        auto* child = children->Data[i];
                        if ((child->Type->First || child->Type->Second) && object->Type->ShowChildren) {
                            Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(child),i,children->Count);
                            remember(child,object);
                        }
                    }
                } else {
                    Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(object),0,1);
                    remember(object,object);
                }
            }
        }
    }
    for (auto* node = map.Head->Left; node != map.Head;) {
        auto* current = node;
        auto* pair = node->Value;
        node = Next_Icon_Node_ZO(node);
        if (!pair->Stale) continue;
        if (pair->Text) {
            Destroy_Text_Button_VM(pair->Text);
            game_stl::Game_Delete(pair->Text,std::uint64_t{0x7e8});
        }
        if (pair->Detail) {
            auto* detail = static_cast<Icon_Detail_ZO*>(pair->Detail);
            auto release = [](void* receiver) {
                if (!receiver) return;
                // Signature from call sites 0x14031a0f4 / 0x14031a106 / 0x14031a133: rcx=member, slot 1 release, result unused.
                (*static_cast<void(***)(void*)>(receiver))[1](receiver);
            };
            release(detail->Release2c8); release(detail->Release278);
            release(detail->Release228); release(detail->Release1d8);
            release(detail->Release188); release(detail->Release138);
            leaf::Tidy_Reference_Records_RH(detail->VectorE0);
            leaf::Tidy_Reference_Records_RH(detail->VectorC8);
            BaseComponent_Destroy_SF(detail);
            game_stl::Game_Delete(detail,std::uint64_t{0x300});
        }
        if (owner->Selected == pair->Text) owner->Selected = nullptr;
        game_stl::Game_Delete(pair,std::uint64_t{0x18});
        if (current == map.Head->Left && node == map.Head) Clear_Icon_Map_Native(map);
        else {
            void* detached = Extract_Tree_Node_LH(&map,current);
            game_stl::Game_Delete(detached,std::uint64_t{0x30});
        }
    }
    float screen[2] = {0,0};
    float point[3] = {30.0f-owner->Width/2.0f,owner->Height/2.0f-60.0f,0};
    if (owner->Widget) {
        Project_World_Point_BW(owner->Camera,point,&screen[0],&screen[1],nullptr);
        screen[0] *= owner->ScaleX; screen[1] *= owner->ScaleY;
        Set_Component_Position_OQ(*owner->Widget,screen,nullptr,1);
        void* receiver = *owner->Widget;
        // Signature from call site 0x14031a3aa: rcx=widget only, full RAX is a metrics pointer.
        auto* metrics = (*static_cast<Widget_Metrics_ZO*(***)(void*)>(receiver))[0x268/8](receiver);
        point[0] = point[0] + (metrics->Height*metrics->Scale+5.0f);
    }
    const auto association_storage = associations;
    const auto object_storage = objects;
    Update_Object_Buttons_SI(self,&associations,&objects);
    auto free = [](const Icon_Pointers_ZO& vector) {
        if (!vector.Data) return;
        if (vector.Capacity & 0x80000000) {
            HANDLE heap = GetProcessHeap();
            HeapFree(heap,0,vector.Data);
        } else game_stl::Game_Delete(vector.Data,std::uint64_t{0});
    };
    free(association_storage); free(object_storage);
}

float& engine::ui::GUI_Elapsed_Seconds() noexcept {
 static float elapsed=0.0f;
 return elapsed;
}
