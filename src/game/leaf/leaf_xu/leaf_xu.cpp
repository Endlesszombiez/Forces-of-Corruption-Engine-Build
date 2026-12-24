#include "game/ai/task_force.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/modes/score_list.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/modes/victory_state.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/startup_settings.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_water_effects.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_xu.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/core/debug.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <algorithm>
#include <cstring>
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include <intrin.h>
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include <xmmintrin.h>
#include <cmath>
#include <cwchar>
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"

namespace {
// Lobby records: offsets/stride from 0x1400c2282..0x1400c2397.
struct Server_Entry_XU {
 game_stl::WString Name,Address,Description;std::uint64_t Id,Owner;std::uint32_t Flags;std::uint32_t Pad74;
 game_stl::WString Map,Mode;std::uint32_t Status;std::int32_t Ping,Type,Version,Players,MaxPlayers;std::uint32_t Options,PadD4;
 game_stl::WString Clan;std::uint32_t ValueF8,ValueFC;std::uint8_t Special,Locked;std::uint8_t Pad102[6];
};
static_assert(offsetof(Server_Entry_XU,Name)==0);
static_assert(offsetof(Server_Entry_XU,Address)==0x20);
static_assert(offsetof(Server_Entry_XU,Description)==0x40);
static_assert(offsetof(Server_Entry_XU,Id)==0x60);
static_assert(offsetof(Server_Entry_XU,Owner)==0x68);
static_assert(offsetof(Server_Entry_XU,Flags)==0x70);
static_assert(offsetof(Server_Entry_XU,Map)==0x78);
static_assert(offsetof(Server_Entry_XU,Mode)==0x98);
static_assert(offsetof(Server_Entry_XU,Status)==0xb8);
static_assert(offsetof(Server_Entry_XU,Ping)==0xbc);
static_assert(offsetof(Server_Entry_XU,Type)==0xc0);
static_assert(offsetof(Server_Entry_XU,Version)==0xc4);
static_assert(offsetof(Server_Entry_XU,Players)==0xc8);
static_assert(offsetof(Server_Entry_XU,MaxPlayers)==0xcc);
static_assert(offsetof(Server_Entry_XU,Options)==0xd0);
static_assert(offsetof(Server_Entry_XU,Clan)==0xd8);
static_assert(offsetof(Server_Entry_XU,ValueF8)==0xf8);
static_assert(offsetof(Server_Entry_XU,ValueFC)==0xfc);
static_assert(offsetof(Server_Entry_XU,Special)==0x100);
static_assert(offsetof(Server_Entry_XU,Locked)==0x101);
static_assert(sizeof(Server_Entry_XU)==0x108);
template<class T>struct Lobby_Vector_XU {void** Vtable;T* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Lobby_Vector_XU<std::int32_t>,Data)==8);
static_assert(offsetof(Lobby_Vector_XU<std::int32_t>,Count)==0x10);
static_assert(offsetof(Lobby_Vector_XU<std::int32_t>,Capacity)==0x14);
struct Lobby_Row_XU {game_stl::WString Text;float Color[4],SelectedColor[4];float Position;std::uint32_t Pad44;void* Object;};
static_assert(offsetof(Lobby_Row_XU,Text)==0);
static_assert(offsetof(Lobby_Row_XU,Color)==0x20);
static_assert(offsetof(Lobby_Row_XU,SelectedColor)==0x30);
static_assert(offsetof(Lobby_Row_XU,Position)==0x40);
static_assert(offsetof(Lobby_Row_XU,Object)==0x48);
static_assert(sizeof(Lobby_Row_XU)==0x50);

// GameMode environment/camera fields used by 0x1404d80b0.
struct Bounds_XU {float Center[3];float Extent[3];};
static_assert(sizeof(Bounds_XU)==0x18);
struct Environment_XU {std::uint8_t Pad[0xa0];std::uint32_t Id;};
static_assert(offsetof(Environment_XU,Id)==0xa0);
struct Camera_Load_XU {std::uint8_t Pad00[0x10];float Value10;float Value14;float Position[3];std::uint8_t Pad24[0xc];float Range30[3];std::uint8_t Pad3C[8];float Range44[3];std::uint8_t Pad50[8];float Range58[3];};
static_assert(offsetof(Camera_Load_XU,Value10)==0x10);
static_assert(offsetof(Camera_Load_XU,Value14)==0x14);
static_assert(offsetof(Camera_Load_XU,Position)==0x18);
static_assert(offsetof(Camera_Load_XU,Range30)==0x30);
static_assert(offsetof(Camera_Load_XU,Range44)==0x44);
static_assert(offsetof(Camera_Load_XU,Range58)==0x58);
struct Map_Load_XU {void** Vtable;std::uint8_t Pad08[0x48];game_stl::String Filename;std::uint8_t Pad70[0x2b8];Environment_XU* Environment;Camera_Load_XU* Camera;std::uint8_t Pad338[0x58];Bounds_XU Primary;Bounds_XU Secondary;};
static_assert(offsetof(Map_Load_XU,Filename)==0x50);
static_assert(offsetof(Map_Load_XU,Environment)==0x328);
static_assert(offsetof(Map_Load_XU,Camera)==0x330);
static_assert(offsetof(Map_Load_XU,Primary)==0x390);
static_assert(offsetof(Map_Load_XU,Secondary)==0x3a8);
struct Movement_Settings_XU {std::uint8_t Pad00[0x7e];std::uint8_t FinalOnly;std::uint8_t Pad7F[0x43d];float Duration;std::uint8_t Pad4C0[0x1b2c];float MaxOffset;};
static_assert(offsetof(Movement_Settings_XU,FinalOnly)==0x7e);
static_assert(offsetof(Movement_Settings_XU,Duration)==0x4bc);
static_assert(offsetof(Movement_Settings_XU,MaxOffset)==0x1fec);
struct Movement_State_XU {std::uint8_t Pad00[0x18];std::uint64_t Clock;std::uint8_t Pad20[0x10];void* Spline;std::uint32_t Index;float Target[3];std::uint8_t Pad48[0xc];float Duration;};
static_assert(offsetof(Movement_State_XU,Clock)==0x18);
static_assert(offsetof(Movement_State_XU,Spline)==0x30);
static_assert(offsetof(Movement_State_XU,Index)==0x38);
static_assert(offsetof(Movement_State_XU,Target)==0x3c);
static_assert(offsetof(Movement_State_XU,Duration)==0x54);
struct Movement_Object_XU {std::uint8_t Pad00[0x78];float Position[3];std::uint32_t Pad84;float Yaw;float Pitch;std::uint8_t Pad90[0x58];Movement_State_XU* Movement;std::uint8_t PadF0[0x1a8];Movement_Settings_XU* Settings;};
static_assert(offsetof(Movement_Object_XU,Position)==0x78);
static_assert(offsetof(Movement_Object_XU,Yaw)==0x88);
static_assert(offsetof(Movement_Object_XU,Pitch)==0x8c);
static_assert(offsetof(Movement_Object_XU,Movement)==0xe8);
static_assert(offsetof(Movement_Object_XU,Settings)==0x298);
struct Movement_Spline_XU {std::uint8_t Pad[0x88];float Length;std::uint32_t Pad8C;std::uint8_t* Samples;std::uint8_t* SamplesEnd;};
static_assert(offsetof(Movement_Spline_XU,Length)==0x88);
static_assert(offsetof(Movement_Spline_XU,Samples)==0x90);
static_assert(offsetof(Movement_Spline_XU,SamplesEnd)==0x98);

struct Terrain_Settings_XU {
 std::uint8_t Pad00[0x204];std::uint32_t Mode;void* Base;void* Crust;void* Normal;
 std::uint8_t Pad220[0x60];float TextureParams[4];float CrustParams[4];float Specular[3];std::uint8_t Pad2AC[0x34];float Time;
};
static_assert(offsetof(Terrain_Settings_XU,Mode)==0x204);
static_assert(offsetof(Terrain_Settings_XU,Base)==0x208);
static_assert(offsetof(Terrain_Settings_XU,Crust)==0x210);
static_assert(offsetof(Terrain_Settings_XU,Normal)==0x218);
static_assert(offsetof(Terrain_Settings_XU,TextureParams)==0x280);
static_assert(offsetof(Terrain_Settings_XU,CrustParams)==0x290);
static_assert(offsetof(Terrain_Settings_XU,Specular)==0x2a0);
static_assert(offsetof(Terrain_Settings_XU,Time)==0x2e0);
struct Terrain_Particle_XU {std::uint8_t Pad[0xb0];float Height;std::uint8_t PadB4[8];float Radius;};
static_assert(offsetof(Terrain_Particle_XU,Height)==0xb0);
static_assert(offsetof(Terrain_Particle_XU,Radius)==0xbc);
struct Terrain_Renderer_XU {
 std::uint8_t Pad00[8];Terrain_Settings_XU* Settings;std::uint8_t Pad10[0x38];std::uint32_t Format;std::uint32_t Stride;void* Indices;void* Vertices;
 void* Water;std::uint32_t Pad68;std::int32_t WaterBase;std::int32_t WaterNormal;std::uint8_t Pad74[0x1c];void* Crust;std::uint32_t Pad98;std::int32_t BaseIndex;std::int32_t CrustIndex;std::int32_t NormalIndex;
 void* Ice;std::uint8_t PadB0[8];std::int32_t IceIndex;std::uint8_t PadBC[0x64];Terrain_Particle_XU** First;Terrain_Particle_XU** Last;
};
static_assert(offsetof(Terrain_Renderer_XU,Settings)==8);
static_assert(offsetof(Terrain_Renderer_XU,Format)==0x48);
static_assert(offsetof(Terrain_Renderer_XU,Stride)==0x4c);
static_assert(offsetof(Terrain_Renderer_XU,Indices)==0x50);
static_assert(offsetof(Terrain_Renderer_XU,Vertices)==0x58);
static_assert(offsetof(Terrain_Renderer_XU,Water)==0x60);
static_assert(offsetof(Terrain_Renderer_XU,WaterBase)==0x6c);
static_assert(offsetof(Terrain_Renderer_XU,WaterNormal)==0x70);
static_assert(offsetof(Terrain_Renderer_XU,Crust)==0x90);
static_assert(offsetof(Terrain_Renderer_XU,BaseIndex)==0x9c);
static_assert(offsetof(Terrain_Renderer_XU,CrustIndex)==0xa0);
static_assert(offsetof(Terrain_Renderer_XU,NormalIndex)==0xa4);
static_assert(offsetof(Terrain_Renderer_XU,Ice)==0xa8);
static_assert(offsetof(Terrain_Renderer_XU,IceIndex)==0xb8);
static_assert(offsetof(Terrain_Renderer_XU,First)==0x120);
static_assert(offsetof(Terrain_Renderer_XU,Last)==0x128);
struct Widget_Callbacks_XU {std::uint8_t Pad[0x30];void(*Update)(void*);};
static_assert(offsetof(Widget_Callbacks_XU,Update)==0x30);
struct Widget_Settings_XU {
 std::uint8_t Pad00[0x90];game_stl::String* Frames;game_stl::String* FramesEnd;
 std::uint8_t PadA0[0x2f8];float Opacity;std::uint8_t Pad39C[0xc];float FadeDuration;
 std::uint8_t Pad3AC[0x34];std::uint8_t Flags[7];
};
static_assert(offsetof(Widget_Settings_XU,Frames)==0x90);
static_assert(offsetof(Widget_Settings_XU,FramesEnd)==0x98);
static_assert(offsetof(Widget_Settings_XU,Opacity)==0x398);
static_assert(offsetof(Widget_Settings_XU,FadeDuration)==0x3a8);
static_assert(offsetof(Widget_Settings_XU,Flags)==0x3e0);
struct Widget_XU {
 void** Vtable;std::uint8_t Pad08[0x20];void* Parent;std::uint8_t Pad30[0x50];Widget_Settings_XU* Settings;void* Chain;
 std::uint8_t Pad90[8];Widget_Callbacks_XU* Callbacks;std::uint8_t PadA0[0xc];float BlinkTime;float BlinkColor;std::int32_t Blinks;
 std::uint8_t PadB8[8];std::uint8_t Flags;std::uint8_t PadC1[0xb7];float Opacity;
 std::uint8_t Pad17C[0xa5];std::uint8_t BlinkRGB[3];std::uint8_t Pad224[0x18];float Timer;float Fade;float FadeTime;std::int32_t Frame;float FrameTime;float FrameRate;std::uint32_t Pad254;void(*Finished)(void*);
 std::uint8_t Pad260[0x10];std::uint8_t AnimationFlags;std::uint8_t Pad271[0x138];std::uint8_t HoverRGB[3];std::uint8_t Pad3AC[0x244];std::uint32_t State;float HoverTime;
};
static_assert(offsetof(Widget_XU,Parent)==0x28);
static_assert(offsetof(Widget_XU,Settings)==0x80);
static_assert(offsetof(Widget_XU,Chain)==0x88);
static_assert(offsetof(Widget_XU,Callbacks)==0x98);
static_assert(offsetof(Widget_XU,BlinkTime)==0xac);
static_assert(offsetof(Widget_XU,BlinkColor)==0xb0);
static_assert(offsetof(Widget_XU,Blinks)==0xb4);
static_assert(offsetof(Widget_XU,Flags)==0xc0);
static_assert(offsetof(Widget_XU,Opacity)==0x178);
static_assert(offsetof(Widget_XU,BlinkRGB)==0x221);
static_assert(offsetof(Widget_XU,Timer)==0x23c);
static_assert(offsetof(Widget_XU,Fade)==0x240);
static_assert(offsetof(Widget_XU,FadeTime)==0x244);
static_assert(offsetof(Widget_XU,Frame)==0x248);
static_assert(offsetof(Widget_XU,FrameTime)==0x24c);
static_assert(offsetof(Widget_XU,FrameRate)==0x250);
static_assert(offsetof(Widget_XU,Finished)==0x258);
static_assert(offsetof(Widget_XU,AnimationFlags)==0x270);
static_assert(offsetof(Widget_XU,HoverRGB)==0x3a9);
static_assert(offsetof(Widget_XU,State)==0x5f0);
static_assert(offsetof(Widget_XU,HoverTime)==0x5f4);
std::int32_t Truncate_XU(float value){return _mm_cvtt_ss2si(_mm_set_ss(value));}
struct Rectangle_XU {float X,Y,Width,Height;};
static_assert(sizeof(Rectangle_XU)==0x10);
struct Rectangle_Item_XU {std::uint8_t Pad[0x28];Rectangle_XU Bounds;};
static_assert(offsetof(Rectangle_Item_XU,Bounds)==0x28);
struct Rectangle_Tree_XU {Rectangle_XU Bounds;Rectangle_Tree_XU* Left;Rectangle_Tree_XU* Right;Rectangle_Item_XU* Item;};
static_assert(offsetof(Rectangle_Tree_XU,Bounds)==0);
static_assert(offsetof(Rectangle_Tree_XU,Left)==0x10);
static_assert(offsetof(Rectangle_Tree_XU,Right)==0x18);
static_assert(offsetof(Rectangle_Tree_XU,Item)==0x20);
struct Direction_State_XU {std::uint8_t Pad00[0x20];void* Spline;std::uint32_t Elapsed;std::uint8_t Pad2C[0xc];float Direction[3];};
static_assert(offsetof(Direction_State_XU,Spline)==0x20);
static_assert(offsetof(Direction_State_XU,Elapsed)==0x28);
static_assert(offsetof(Direction_State_XU,Direction)==0x38);
struct Direction_Settings_XU {std::uint8_t Pad[0x220c];float Distance;};
static_assert(offsetof(Direction_Settings_XU,Distance)==0x220c);
struct Direction_Object_XU {std::uint8_t Pad00[0x78];float Position[3];std::uint8_t Pad84[0x14c];Direction_State_XU* Direction;std::uint8_t Pad1D8[0xc0];Direction_Settings_XU* Settings;};
static_assert(offsetof(Direction_Object_XU,Position)==0x78);
static_assert(offsetof(Direction_Object_XU,Direction)==0x1d0);
static_assert(offsetof(Direction_Object_XU,Settings)==0x298);
struct Tree_Node_XU;
struct Setup_Manager_XU {std::uint8_t Pad[0x10];void* Reference;};
static_assert(offsetof(Setup_Manager_XU,Reference)==0x10);
struct Mode_Managers_XU {
 void* Vtable;std::uint32_t Unknown08;std::int32_t Mode;std::uint32_t Id;std::uint32_t Unknown14;
 void* Objects;void* AuxiliaryObjects;void* Victory;void* Retreat;void* Bombing;void* Reinforcements;void* Scene;
 std::uint8_t Pad50[0x48];std::uint8_t Flag98;std::uint8_t Pad99;std::uint8_t Flag9A;
 std::uint8_t Pad9B[0x45];void* Owner;std::uint8_t PadE8[0x108];Setup_Manager_XU* Setup;
 std::uint8_t Pad1F8[0x28];std::uint64_t State;std::uint8_t Pad228[0x50];std::uint8_t Flag278;
 std::uint8_t Pad279[0x1f];void* Special;std::uint8_t Pad2A0[0x30];std::uint8_t Flag2D0;std::uint8_t Pad2D1[3];std::uint32_t Count;
};
static_assert(offsetof(Mode_Managers_XU,Mode)==0xc);
static_assert(offsetof(Mode_Managers_XU,Id)==0x10);
static_assert(offsetof(Mode_Managers_XU,Objects)==0x18);
static_assert(offsetof(Mode_Managers_XU,AuxiliaryObjects)==0x20);
static_assert(offsetof(Mode_Managers_XU,Victory)==0x28);
static_assert(offsetof(Mode_Managers_XU,Retreat)==0x30);
static_assert(offsetof(Mode_Managers_XU,Bombing)==0x38);
static_assert(offsetof(Mode_Managers_XU,Reinforcements)==0x40);
static_assert(offsetof(Mode_Managers_XU,Scene)==0x48);
static_assert(offsetof(Mode_Managers_XU,Flag98)==0x98);
static_assert(offsetof(Mode_Managers_XU,Flag9A)==0x9a);
static_assert(offsetof(Mode_Managers_XU,Owner)==0xe0);
static_assert(offsetof(Mode_Managers_XU,Setup)==0x1f0);
static_assert(offsetof(Mode_Managers_XU,State)==0x220);
static_assert(offsetof(Mode_Managers_XU,Flag278)==0x278);
static_assert(offsetof(Mode_Managers_XU,Special)==0x298);
static_assert(offsetof(Mode_Managers_XU,Flag2D0)==0x2d0);
static_assert(offsetof(Mode_Managers_XU,Count)==0x2d4);
struct Tree_Header_XU {Tree_Node_XU* Head;std::uint64_t Size;};
struct Pair16_XU {std::uint64_t Words[2];};
struct Effect_Description_XU {
 std::uint64_t Kind;game_stl::WString Name;void* Reference;std::uint32_t Values[5];std::uint32_t Pad44;
 game_stl::String Text48;std::uint32_t Value68;std::uint32_t Pad6C;game_stl::String Text70;
 std::uint32_t Value90;std::uint32_t Pad94;game_stl::String Text98;std::uint32_t ValueB8;std::uint32_t PadBC;
 game_stl::Vector<std::uint64_t> Qwords;game_stl::Vector<game_stl::String> StringsD8;game_stl::Vector<game_stl::String> StringsF0;
 Tree_Header_XU Tree108;Tree_Header_XU Trees[3];game_stl::Vector<Pair16_XU> Pairs148;game_stl::Vector<Pair16_XU> Pairs[3];
};
static_assert(offsetof(Effect_Description_XU,Name)==8);
static_assert(offsetof(Effect_Description_XU,Reference)==0x28);
static_assert(offsetof(Effect_Description_XU,Values)==0x30);
static_assert(offsetof(Effect_Description_XU,Text48)==0x48);
static_assert(offsetof(Effect_Description_XU,Value68)==0x68);
static_assert(offsetof(Effect_Description_XU,Text70)==0x70);
static_assert(offsetof(Effect_Description_XU,Value90)==0x90);
static_assert(offsetof(Effect_Description_XU,Text98)==0x98);
static_assert(offsetof(Effect_Description_XU,ValueB8)==0xb8);
static_assert(offsetof(Effect_Description_XU,Qwords)==0xc0);
static_assert(offsetof(Effect_Description_XU,StringsD8)==0xd8);
static_assert(offsetof(Effect_Description_XU,StringsF0)==0xf0);
static_assert(offsetof(Effect_Description_XU,Tree108)==0x108);
static_assert(offsetof(Effect_Description_XU,Trees)==0x118);
static_assert(offsetof(Effect_Description_XU,Pairs148)==0x148);
static_assert(offsetof(Effect_Description_XU,Pairs)==0x160);
struct Signal_Source_XU {std::uint8_t Pad[0x38];std::uint8_t Generator;};
static_assert(offsetof(Signal_Source_XU,Generator)==0x38);
struct Location_Wrapper_XU {std::uint8_t Pad00[0x28];std::uint8_t Listener[0x10];void* Target;void* Script;std::uint8_t Flag;};
static_assert(offsetof(Location_Wrapper_XU,Listener)==0x28);
static_assert(offsetof(Location_Wrapper_XU,Target)==0x38);
static_assert(offsetof(Location_Wrapper_XU,Script)==0x40);
static_assert(offsetof(Location_Wrapper_XU,Flag)==0x48);
struct Location_Cache_Node_XU {std::uint8_t Pad[0x20];void* Wrapper;};
static_assert(offsetof(Location_Cache_Node_XU,Wrapper)==0x20);
struct Cache_Insert_XU {Location_Cache_Node_XU* Node;std::uint8_t Inserted;};
static_assert(offsetof(Cache_Insert_XU,Inserted)==8);
struct Location_Key_XU {void* Target;void* Script;std::uint64_t Reserved;};
static_assert(sizeof(Location_Key_XU)==0x18);
struct Speed_Event_XU {std::uint8_t Pad[0x24];std::int32_t Player;};
static_assert(offsetof(Speed_Event_XU,Player)==0x24);
struct Display_Player_XU {std::uint8_t Pad[0x28];game_stl::WString Name;};
static_assert(offsetof(Display_Player_XU,Name)==0x28);
struct Event_Ids_XU {void* Vtable;void* Data;std::uint32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Event_Ids_XU,Data)==8);
static_assert(offsetof(Event_Ids_XU,Count)==0x10);
static_assert(offsetof(Event_Ids_XU,Capacity)==0x14);
struct Member_Pointer_XU { void* Function; std::uint32_t Adjustment; std::uint32_t Padding; };
static_assert(sizeof(Member_Pointer_XU)==0x10);
struct Tree_Node_XU {Tree_Node_XU* Left;Tree_Node_XU* Parent;Tree_Node_XU* Right;std::uint8_t Color;std::uint8_t Nil;};
static_assert(offsetof(Tree_Node_XU,Left)==0);
static_assert(offsetof(Tree_Node_XU,Parent)==8);
static_assert(offsetof(Tree_Node_XU,Right)==0x10);
static_assert(offsetof(Tree_Node_XU,Color)==0x18);
static_assert(offsetof(Tree_Node_XU,Nil)==0x19);
// VisiblePerceptualEvaluatorClass<GameForcePerceptualEvaluatorClass>, RTTI 0x1408c1a88.
struct Force_Evaluator_XU {
 void* Vtable;std::uint8_t Pad08[0x10];void* Secondary;std::uint8_t Pad20[0x68];Member_Pointer_XU Method;
 std::uint64_t Kind;Tree_Node_XU* Head;std::uint64_t Count;
};
static_assert(offsetof(Force_Evaluator_XU,Secondary)==0x18);
static_assert(offsetof(Force_Evaluator_XU,Method)==0x88);
static_assert(offsetof(Force_Evaluator_XU,Kind)==0x98);
static_assert(offsetof(Force_Evaluator_XU,Head)==0xa0);
static_assert(offsetof(Force_Evaluator_XU,Count)==0xa8);
// Original names unknown. Layouts follow the member accesses in the assigned bodies.
struct Lobby_XU { std::uint8_t Pad[0x344]; std::uint8_t Remote; };
static_assert(offsetof(Lobby_XU,Remote)==0x344);
struct Selection_XU {
 std::uint8_t Pad[0x40]; void* VectorVtable; void** Objects; std::int32_t Count; std::uint32_t Capacity;
};
static_assert(offsetof(Selection_XU,VectorVtable)==0x40);
static_assert(offsetof(Selection_XU,Objects)==0x48);
static_assert(offsetof(Selection_XU,Count)==0x50);
static_assert(offsetof(Selection_XU,Capacity)==0x54);
struct Filter_Manager_XU { std::uint8_t Pad[0x18]; std::uint64_t Filter; };
static_assert(offsetof(Filter_Manager_XU,Filter)==0x18);
struct Saved_State_XU { std::uint8_t Pad[0x50]; std::uint32_t Value; std::uint32_t Pad54; std::uint64_t Reference; std::uint32_t Mode; std::uint32_t Id; };
static_assert(offsetof(Saved_State_XU,Value)==0x50);
static_assert(offsetof(Saved_State_XU,Reference)==0x58);
static_assert(offsetof(Saved_State_XU,Mode)==0x60);
static_assert(offsetof(Saved_State_XU,Id)==0x64);
struct Team_Owner_XU { void** Vtable; std::uint8_t Pad[0x20]; void* Object; };
static_assert(offsetof(Team_Owner_XU,Object)==0x28);
template<class Fn> Fn Slot_XU(void* object,std::size_t slot) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]); }
}
namespace leaf {
std::uintptr_t Render_Terrain_Effects_XU(void* object,void* context) {return engine::graphics::Render_Terrain_Surface(object,context);}
void Update_Widget_Animation_XU(void* self,float delta) {
 auto* s=static_cast<Widget_XU*>(self);const auto flags=s->Flags;if(flags&2)return;
 if(s->Chain&&leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(s->Chain)))return;
 if(flags&8)s->State=5;
 // Signature from call site 0x14034ffda: rcx self; rdx is the call target scratch.
 if(s->Callbacks&&s->Callbacks->Update)s->Callbacks->Update(self);
 auto animation=s->AnimationFlags;
 if(animation&4){s->Timer=s->Settings&&(s->Settings->Flags[3]&0x10)?engine::ui::GUI_Elapsed_Seconds():s->Timer-delta;if(s->Timer<=0.0f){animation&=0xfb;s->AnimationFlags=animation;if(animation&8){Slot_XU<void(*)(void*,std::uint8_t)>(self,15)(self,1);animation=s->AnimationFlags;}}}
 if(animation&0x40){
  auto* settings=s->Settings;s->FrameTime=delta+s->FrameTime;const float frame=s->FrameTime*s->FrameRate;
  const auto count=static_cast<std::int32_t>(settings->FramesEnd-settings->Frames);
  if(animation&0x80)s->Frame=Truncate_XU(frame)%count;
  else if(!(frame>=static_cast<float>(count)))s->Frame=Truncate_XU(frame);
  else {s->AnimationFlags=animation&0xbf;s->Frame=count-1;if(s->Finished){s->Finished(self);settings=s->Settings;}}
  void** vtable=s->Vtable;const auto index=s->Frame;
  const auto textSlot=settings&&(settings->Flags[4]&0x10)?22:settings&&(settings->Flags[6]&2)?27:20;
  const char* text=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(self), static_cast<std::uint32_t>(index));
  // Signatures from 0x1403500ff/11e/137: rcx self, rdx returned string;
  // only slot 20 additionally defines r8d=0.
  if(textSlot==22)reinterpret_cast<void(*)(void*,const char*)>(vtable[22])(self,text);
  else if(textSlot==27)reinterpret_cast<void(*)(void*,const char*)>(vtable[27])(self,text);
  else reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(vtable[20])(self,text,0);
 }
 if(s->Parent)return;
 if(s->AnimationFlags&0x10){
  auto* settings=s->Settings;s->FadeTime-=delta;
  if(s->FadeTime<=0.0f){s->AnimationFlags&=0xef;s->Opacity=settings?settings->Opacity:1.0f;}
  else {const float duration=settings?settings->FadeDuration:0.0f;s->Fade=1.0f-s->FadeTime/duration;s->Opacity=s->Fade*(settings?settings->Opacity:1.0f);}
 }
 s->BlinkTime-=delta;
 if(s->BlinkTime<=0.0f){--s->Blinks;if(s->Blinks<1&&!(s->Flags&0x10)){s->Blinks=0;s->BlinkTime=0.0f;}else s->BlinkTime+=0.5f;}
 if(s->BlinkTime>0.0f){s->BlinkColor=(s->BlinkTime*255.0f)/0.5f;const auto shade=static_cast<std::uint8_t>(Truncate_XU(s->BlinkColor));for(auto& c:s->BlinkRGB)c=shade;}
 if(s->State==3){
  auto* settings=s->Settings;if(settings&&((settings->Flags[0]&0x12)||(settings->Flags[3]&0x10)))return;
  s->HoverTime-=delta;
  if(s->HoverTime<=0.0f){float input[2]={*engine::ui::Command_Bar_At<float,0x140b2a08c>(),*engine::ui::Command_Bar_At<float,0x140b2a090>()};void* result[2];Select_Mouse_Widget_XP(engine::ui::Command_Bar_At<void,0x140b27f60>(),input,result);s->State=result[0]==self?2:1;}
  else if(!settings||!(settings->Flags[1]&1)){const auto shade=static_cast<std::uint8_t>(Truncate_XU((s->HoverTime/0.2f)*255.0f));for(auto& c:s->HoverRGB)c=shade;}
 }
}
REIMPL_REPLACE(0x14034ff70,leaf::Update_Widget_Animation_XU);
void Build_Rectangle_Tree_XU(void* self,void* pointers,std::int32_t axis,std::uint32_t first,std::uint32_t last) {
 auto* node=static_cast<Rectangle_Tree_XU*>(self);auto** array=static_cast<Rectangle_Item_XU***>(pointers);
 // MINSS/MAXSS choose their second operand for equal or unordered inputs.
 auto merge=[](Rectangle_XU& a,const Rectangle_XU& b,bool right){
  if(!(a.Width>0.0f)||!(a.Height>0.0f)){a=b;return;}
  if(!(b.Width>0.0f)||!(b.Height>0.0f))return;
  const float x=a.X<b.X?a.X:b.X,y=a.Y<b.Y?a.Y:b.Y;
  const float edge=a.Width+a.X,other=right?b.Width+b.X:b.X+b.Width;
  const float top=a.Y+a.Height,otherTop=b.Y+b.Height;
  a.X=x;a.Y=y;a.Width=(edge>other?edge:other)-x;a.Height=(top>otherTop?top:otherTop)-y;
 };
 while(first!=last) {
  const std::uint32_t middle=(last+1+first)>>1;
  Bucket_Sort_Positions_XS(node,pointers,axis,first,middle);Bucket_Sort_Positions_XS(node,pointers,axis,middle,last+1);
  auto** items=*array;Rectangle_XU left=items[first]->Bounds,right=items[last]->Bounds;
  for(std::uint32_t i=first+1;i<middle;++i)merge(left,items[i]->Bounds,false);
  for(std::uint32_t i=middle;i<last;++i)merge(right,items[i]->Bounds,true);
  auto* child=static_cast<Rectangle_Tree_XU*>(game_stl::Game_New(0x28));
  if(child){child->Bounds=left;child->Left=nullptr;child->Right=nullptr;child->Item=nullptr;}node->Left=child;
  child=static_cast<Rectangle_Tree_XU*>(game_stl::Game_New(0x28));
  if(child){child->Bounds=right;child->Left=nullptr;child->Right=nullptr;child->Item=nullptr;}node->Right=child;
  axis=axis==0?1:axis==1?0:-1;
  Build_Rectangle_Tree_XU(node->Left,pointers,axis,first,middle-1);node=node->Right;first=middle;
 }
 node->Item=(*array)[first];
}
REIMPL_REPLACE(0x1406b1000,leaf::Build_Rectangle_Tree_XU);
void Build_Direction_Spline_XU(void*,void* object) {
 auto* o=static_cast<Direction_Object_XU*>(object);auto* s=o->Direction;if(!s)return;
 const float dx=s->Direction[0],dy=s->Direction[1],dz=s->Direction[2];
 const float magnitude=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
 // Signatures from call sites 0x14058c80a/880/8ba/cd01 (rcx only, release)
 // and 0x14058c8cc (rcx only, AddRef).
 auto release=[&]{if(s->Spline){Slot_XU<void(*)(void*)>(s->Spline,1)(s->Spline);s->Spline=nullptr;}};
 if(magnitude==0.0f){release();return;}
 const float distance=o->Settings->Distance;release();
 void* spline=game_stl::Game_New(0xc8);if(spline)spline=Construct_Spline_LT(spline);
 if(s->Spline!=spline){if(s->Spline)Slot_XU<void(*)(void*)>(s->Spline,1)(s->Spline);s->Spline=spline;if(spline)Slot_XU<void(*)(void*)>(spline,0)(spline);}
 float point[3]={o->Position[0],o->Position[1],o->Position[2]};Append_Triple_UA(s->Spline,point);
 const float x=o->Position[0],y=o->Position[1],z=o->Position[2];
 const float ex=x+distance*s->Direction[0],ey=y+distance*s->Direction[1],ez=z+distance*s->Direction[2];
 const float vx=ex-x,vy=ey-y,vz=ez-z;
 const float mx=(x+ex)*0.5f+1.0f,my=(y+ey)*0.5f+1.0f,mz=(z+ez)*0.5f+1.0f;
 float ax=my*vz-mz*vy,ay=-(mx*vz-vx*mz),az=mx*vy-vx*my;
 float bx=ay*vz-az*vy,by=-(ax*vz-vx*az),bz=ax*vy-vx*ay;
 float norm=foundation::Square_Root((ax*ax+ay*ay)+az*az);
 if(norm>0.0f){const float reciprocal=1.0f/norm;ax*=reciprocal;ay*=reciprocal;az*=reciprocal;}
 norm=foundation::Square_Root((bx*bx+by*by)+bz*bz);
 if(norm>0.0f){const float reciprocal=1.0f/norm;bx*=reciprocal;by*=reciprocal;bz*=reciprocal;}
 const float length=foundation::Square_Root(((ey-y)*(ey-y)+(ex-x)*(ex-x))+(ez-z)*(ez-z));const float spread=length*0.3f;
 // COMISS followed by JB also takes the unordered path.
 if(!(length>=0.0f)){release();return;}
 point[0]=(x+ex)*0.5f;point[1]=(y+ey)*0.5f;point[2]=(z+ez)*0.5f;Append_Triple_UA(s->Spline,point);
 const float angle=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.0f,0x1.921fb6p+2f);
 std::uint32_t bits;std::memcpy(&bits,&angle,4);float sine=angle,cosine=1.0f;
 if((bits&0x7f800000U)>0x1d000000U)sine=foundation::Sine(angle);
 if((bits&0x7f800000U)>0x1d000000U)cosine=foundation::Cosine(angle);
 float height=cosine*az+sine*bz;if(height<0.0f)height=-height;
 point[0]=ex+(sine*bx+cosine*ax)*spread;point[1]=(cosine*ay+sine*by)*spread+ey;point[2]=height*spread+ez;
 Append_Triple_UA(s->Spline,point);point[0]=ex;point[1]=ey;point[2]=ez;Append_Triple_UA(s->Spline,point);
 Sample_Cubic_Spline_XR(s->Spline,20,0);s->Elapsed=0;
}
REIMPL_REPLACE(0x14058c7a0,leaf::Build_Direction_Spline_XU);
bool Initialize_Mode_Managers_XU(void* self,std::int32_t mode,std::int32_t tactical) {
 auto* s=static_cast<Mode_Managers_XU*>(self);s->Mode=mode;s->Flag98=0;
 void* camera=game_stl::Game_New(0x48);if(camera)camera=Construct_Camera_BT(camera);
 // Signature from call site 0x14035e5a5: rcx self, rdx allocated camera.
 Slot_XU<void(*)(void*,void*)>(self,24)(self,camera);
 s->Scene=game_stl::Game_New(0xa8);if(s->Scene)s->Scene=Scene2dClass_Construct_RO(s->Scene);
 s->Objects=game_stl::Game_New(0x640);if(s->Objects)s->Objects=Construct_Game_Object_Manager_LR(s->Objects);
 s->AuxiliaryObjects=game_stl::Game_New(0x640);if(s->AuxiliaryObjects)s->AuxiliaryObjects=Construct_Game_Object_Manager_LR(s->AuxiliaryObjects);
 Initialize_Spatial_Arrays_XS(s->Objects,::players::kPlayerCapacity,self,1);
 Initialize_Spatial_Arrays_XS(s->AuxiliaryObjects,::players::kPlayerCapacity,self,0);
 Set_Contained_Render_Color_XA(s->Objects,mode==3);Set_Contained_Render_Color_XA(s->AuxiliaryObjects,mode==3);
 if(tactical) {
  s->Setup=static_cast<Setup_Manager_XU*>(engine::modes::Replace_Setup_Phase(s->Setup,self));
 }
 s->Victory=engine::modes::Replace_Victory_State(s->Victory,self,*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());
 if(tactical==2||tactical==1) {
  // Publish only after construction and real slot3 initialization succeed.
  s->Retreat=engine::modes::Replace_Initialized_Retreat(s->Retreat,tactical==2?engine::modes::Retreat_Kind::Space:engine::modes::Retreat_Kind::Land,s->Id);
  if(tactical==1) {
   s->Bombing=game_stl::Game_New(0x30);if(s->Bombing)s->Bombing=reimpl::original<void*(*)(void*)>(0x1404922d0)(s->Bombing);
   s->Reinforcements=game_stl::Game_New(0x58);if(s->Reinforcements)s->Reinforcements=reimpl::original<void*(*)(void*)>(0x140527f30)(s->Reinforcements);
  }
 }
 if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1){s->Special=engine::modes::Replace_Empty_Score_List(s->Special);}
 s->Owner=self;s->Flag9A=1;s->State=0;s->Flag278=0;s->Flag2D0=0;s->Count=0;*engine::camera::Motion_Field<std::uint64_t,0x160>()=0;return true;
}
REIMPL_REPLACE(0x14035e560,leaf::Initialize_Mode_Managers_XU);
#pragma warning(push)
// Original forwards an unwritten caller-home byte without examining it.
#pragma warning(disable:4700)
void* Copy_Effect_Description_XU(void* self,const void* source) {
 auto* d=static_cast<Effect_Description_XU*>(self);const auto* s=static_cast<const Effect_Description_XU*>(source);
 d->Kind=s->Kind;d->Name.Pointer=nullptr;d->Name.Size=0;d->Name.Capacity=0;
 if(s->Name.Size<8){std::memcpy(d->Name.Buffer,s->Name.c_str(),16);d->Name.Capacity=7;}
 else {const auto capacity=std::min<std::uint64_t>(s->Name.Size|7,0x7ffffffffffffffeULL);d->Name.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&d->Name,capacity+1));std::memmove(d->Name.Pointer,s->Name.c_str(),s->Name.Size*2+2);d->Name.Capacity=capacity;}
 d->Name.Size=s->Name.Size;d->Reference=s->Reference;
 // Signature from call site 0x14010e6a5: rcx reference only, slot 0 AddRef.
 if(d->Reference)Slot_XU<void(*)(void*)>(d->Reference,0)(d->Reference);
 for(std::size_t i=0;i<5;++i)d->Values[i]=s->Values[i];
 Copy_String_Construct(&d->Text48,&s->Text48);d->Value68=s->Value68;
 Copy_String_Construct(&d->Text70,&s->Text70);d->Value90=s->Value90;
 Copy_String_Construct(&d->Text98,&s->Text98);d->ValueB8=s->ValueB8;
 d->Qwords={nullptr,nullptr,nullptr};
 if(s->Qwords.First!=s->Qwords.Last){const auto count=s->Qwords.Last-s->Qwords.First;d->Qwords.First=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(&d->Qwords,count));d->Qwords.Last=d->Qwords.First;d->Qwords.End=d->Qwords.First+count;std::memmove(d->Qwords.First,s->Qwords.First,count*8);d->Qwords.Last=d->Qwords.End;}
 auto copy_strings=[](game_stl::Vector<game_stl::String>* out,const game_stl::Vector<game_stl::String>* in){
  *out={nullptr,nullptr,nullptr};if(in->First==in->Last)return;
  const auto count=in->Last-in->First;out->First=static_cast<game_stl::String*>(Allocate_Count_Records_32_IY(out,count));out->Last=out->First;out->End=out->First+count;
  auto* dest=out->First;for(auto* src=in->First;src!=in->Last;++src,++dest)Copy_String_Construct(dest,src);out->Last=dest;
 };
 copy_strings(&d->StringsD8,&s->StringsD8);copy_strings(&d->StringsF0,&s->StringsF0);
 Copy_Record24_Tree_XS(&d->Tree108,const_cast<Tree_Header_XU*>(&s->Tree108));
 std::uint8_t tag; // Unwritten caller home byte at original rsp+0x50, only forwarded.
 for(std::size_t i=0;i<3;++i){
  auto& out=d->Trees[i];const auto& in=s->Trees[i];out.Head=nullptr;out.Size=0;
  auto* head=static_cast<Tree_Node_XU*>(game_stl::Game_New(0x38));head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;out.Head=head;
  head->Parent=static_cast<Tree_Node_XU*>(Copy_Record24_Tree_VO(&out,in.Head->Parent,head,tag));out.Size=in.Size;
  if(!head->Parent->Nil){auto* node=head->Parent;while(!node->Left->Nil)node=node->Left;head->Left=node;node=head->Parent;while(!node->Right->Nil)node=node->Right;head->Right=node;}
  else {head->Left=head;head->Right=head;}
 }
 reimpl::original<void*(*)(void*,const void*)>(0x14010e130)(&d->Pairs148,&s->Pairs148);
 for(std::size_t i=0;i<3;++i){auto& out=d->Pairs[i];const auto& in=s->Pairs[i];out={nullptr,nullptr,nullptr};if(in.First!=in.Last){const auto count=in.Last-in.First;out.First=static_cast<Pair16_XU*>(Allocate_Count_Records_16_IY(&out,count));out.Last=out.First;out.End=out.First+count;std::memmove(out.First,in.First,count*16);out.Last=out.End;}}
 return self;
}
REIMPL_REPLACE(0x14010e5f0,leaf::Copy_Effect_Description_XU);
#pragma warning(pop)
#pragma warning(push)
// Insert_Pair_Auto_Growth_QJ initializes this out-record through a void pointer.
#pragma warning(disable:4701)
void* Get_Target_Location_Wrapper_XU(void* target,void* script,std::uint8_t flag) {return engine::lua::Wrap_Target(target,script,flag);}
REIMPL_REPLACE(0x14060e0a0,leaf::Get_Target_Location_Wrapper_XU);
#pragma warning(pop)
void Notify_Game_Speed_Changed_XU(void* self) {
 auto* player=static_cast<Display_Player_XU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Speed_Event_XU*>(self)->Player));
 if(!player)return;
 void* singleton=static_cast<void*>(engine::steam::Get_Lobby());
 const auto* name=static_cast<game_stl::WString*>(Get_Account_Display_Name_TZ(singleton,*engine::modes::Manager_Field<std::int32_t,0x18>(),&player->Name));
 game_stl::WString text;
 text.Pointer=nullptr;text.Size=0;text.Capacity=0;
 if(name->Size<8) {std::memcpy(text.Buffer,name->c_str(),16);text.Capacity=7;}
 else {
  const auto capacity=std::min<std::uint64_t>(name->Size|7,0x7ffffffffffffffeULL);
  text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));
  std::memmove(text.Pointer,name->c_str(),name->Size*2+2);text.Capacity=capacity;
 }
 text.Size=name->Size;
 Append_WString_ST(&text,L": ",2);
 const auto* label=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_GAME_SPEED_CHANGED"));
 Append_WString_ST(&text,label->c_str(),label->Size);
 float color[4];Copy_Float4(color,static_cast<const float*>(Lookup_Owner_Table_Element_SE(player)));
 Append_Disconnect_Chat_CW(reinterpret_cast<const std::wstring*>(&text),color);
 Append_Notification_XS(engine::ui::Notifications(engine::ui::Notification_Kind::Chat),&text,color,nullptr,0,0);
 tiny::Do_Nothing();
 game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14004a040,leaf::Notify_Game_Speed_Changed_XU);
void Display_Current_Event_XU() {
 std::uint32_t kind=0,value=0;game_stl::String name;game_stl::Construct_Empty(&name);
 Event_Ids_XU ids;ids.Vtable=reimpl::at<void>(0x1407ff900);ids.Data=nullptr;ids.Count=0;ids.Capacity=0;
 if(Get_Active_Event_TZ(events::Scheduled_Field<void,0x0>(),&kind,&value,&ids,&name)) {
  wchar_t buffer[1024];
  Format_Wide_Counted_IY(buffer,1024,L"Frame %d: Event: %S",value,name.c_str());
  // Frame at rbp-0x78 has 0x18 bytes before the wide buffer, though Color4 writes 0x10.
  float color[6];engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1.0f,1.0f,1.0f,1.0f);
  game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
  std::uint64_t count=0;while(buffer[count])++count;
  Assign_Wide_Text_TC(&text,buffer,count);
  Append_Notification_XS(engine::ui::Notifications(engine::ui::Notification_Kind::Chat),&text,color,nullptr,0,0);
  game_stl::Tidy(&text);tiny::Do_Nothing();
 }
 ids.Vtable=reimpl::at<void>(0x1407ff900);
 if(ids.Data) {
  if(ids.Capacity&0x80000000U) {
   void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
   (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,ids.Data);
  } else game_stl::Game_Delete(ids.Data,0);
  ids.Data=nullptr;ids.Count=0;ids.Capacity &= 0x80000000U;
 }
 game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140065560,leaf::Display_Current_Event_XU);
void* Construct_Land_Task_Force_XU(void* self) {
 Construct_Task_Force_XQ(self);
 engine::ai::Install_Land_Task_Force_Tables(self);
 engine::ai::Bind_Task_Force_Member(self,"Attack_Target",0x1406e99c0);
 engine::ai::Bind_Task_Force_Member(self,"Enable_Attack_Positioning",0x1406eaa80);
 engine::ai::Bind_Task_Force_Member(self,"Find_Closest_Enemy",0x1406ead30);
 engine::ai::Bind_Task_Force_Member(self,"Prepare_Ambush",0x1406ec8b0);
 engine::ai::Bind_Task_Force_Member(self,"Get_Distance",0x1406e6f80);
 engine::ai::Bind_Task_Force_Member(self,"Reinforce",0x1406ed5f0);
 engine::ai::Bind_Task_Force_Member(self,"Guard_Target",0x1406ebdc0);
 engine::ai::Bind_Task_Force_Member(self,"Attack_Move",0x1406e9440);
 engine::ai::Bind_Task_Force_Member(self,"Bombing_Run",0x1406e9d90);
 engine::ai::Bind_Task_Force_Member(self,"Fire_Special_Weapon",0x1406eb7f0);
 engine::ai::Bind_Task_Force_Member(self,"Build_All",0x1406ea620);
 engine::ai::Bind_Task_Force_Member(self,"Build",0x1406ea030);
 engine::ai::Bind_Task_Force_Member(self,"Get_Reserved_Build_Pads",0x1406e7120);
 engine::ai::Bind_Task_Force_Member(self,"Release_Reinforcements",0x1406e8a70);
 engine::ai::Bind_Task_Force_Member(self,"Explore_Area",0x1406eaba0);
 engine::ai::Bind_Task_Force_Member(self,"Fire_Orbital_Bombardment",0x1406eb730);
 return self;
}
REIMPL_REPLACE(0x1406e8b80,leaf::Construct_Land_Task_Force_XU);
bool Register_Game_Force_Evaluators_XU(void* self) {
 Register_Visible_Evaluator_XO(self);
 constexpr std::uintptr_t methods[]={0x1406e3680,0x1406e39e0,0x1406e3a00,0x1406e39f0};
 constexpr std::uintptr_t keys[]={0x140a43d08,0x140a43d1c,0x140a43d0c,0x140a43d20};
 bool result=false;
 for(std::size_t i=0;i<4;++i) {
  void* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::GameForce,methods[i],30);
  result=Insert_Evaluator_Record_QR(self,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(keys[i])),evaluator);
 }
 return result;
}
REIMPL_REPLACE(0x1406e3d40,leaf::Register_Game_Force_Evaluators_XU);
void Broadcast_Save_Game_List_XU(void* self) {
 if(static_cast<Lobby_XU*>(self)->Remote) return;
 Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
 const auto* wide=static_cast<game_stl::WString*>(Encode_Enabled_Hex_Records_UR(&engine::saves::Metadata()));
 game_stl::String text;
 Construct_Utf8_From_Wide_BV(&text,wide->c_str());
 if(text.Size) {
  Debug_Printf("%s -- Broadcasting LAN SaveGame List [%s]\012","SteamPeerLobbyClass::Send_Save_Game_Info",text.c_str());
  Send_Steam_Chat_UU(self,9,0,&text);
 }
 game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140078640,leaf::Broadcast_Save_Game_List_XU);
bool Initialize_Tactical_Evaluators_Thunk_XU(void* self) { return Initialize_Tactical_Evaluators_XS(self); }
REIMPL_REPLACE(0x140734770,leaf::Initialize_Tactical_Evaluators_Thunk_XU);
bool Add_Selected_Object_XU(void* self,void* object,std::uint8_t append,std::uint8_t audio) {
 auto* s=static_cast<Selection_XU*>(self);
 if(!append) s->Count=0;
 else if(object&&s->Objects) for(std::int32_t i=0;i<s->Count;++i) if(s->Objects[i]==object) return false;
 const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 const auto filter=(*engine::modes::Manager_Field<Filter_Manager_XU*,0x38>())->Filter;
 if(!reimpl::original<bool(*)(std::uint64_t,void*,std::int32_t)>(0x14029c040)(filter,object,player)) return false;
 const auto capacity=static_cast<std::int32_t>(s->Capacity<<1)>>1;
 if(s->Count>=capacity) Resize_Pointer_Vector_BV(&s->VectorVtable,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
 s->Objects[s->Count]=object;
 ++s->Count;
 void* event=game_stl::Game_New(0x248);
 if(event) event=Construct_Select_Event_TA(event);
 Collect_Unique_Object_Ids(event,&s->VectorVtable);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
 if(audio==1) Play_Selected_Object_SFX_XJ(self,object);
 return true;
}
REIMPL_REPLACE(0x14003a1b0,leaf::Add_Selected_Object_XU);
std::uint32_t Load_Saved_State_XU(void* self,void* reader) {
 auto* s=static_cast<Saved_State_XU*>(self); auto* r=static_cast<ChunkReaderClass*>(reader); std::uint8_t ok=1;
 while(r->Open_Chunk()) {
  const auto id=r->Cur_Chunk_Id();
  if(id==0) while(r->Open_Micro_Chunk()) {
   switch(r->Cur_Micro_Chunk_Id()) {
   case 1:r->Read(&s->Id,4,nullptr);break;
   case 8:r->Read(&s->Value,4,nullptr);break;
   case 9:ok &= static_cast<std::uint8_t>(r->Read(&s->Reference,8,nullptr));if(s->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&s->Reference),s->Reference,0,0);break;
   case 10:r->Read(&s->Mode,4,nullptr);break;
   default:ok=0;break;
   }
   r->Close_Micro_Chunk();
  }
  else if(id==2) ok &= static_cast<std::uint8_t>(Load_Saved_Records_XR(self,reader));
  else ok=0;
  r->Close_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x14055c660,leaf::Load_Saved_State_XU);
void Stop_Team_Members_XU(void* self,std::uint32_t owner) {
 Stop_Locomotor_With_Audio_XJ(self,owner);
 // Signatures from call sites 0x14062fefc, 0x14062ff1b, 0x14062ff4e,
 // 0x14062ff60 and 0x14062ff72: rcx receiver, edx only where explicitly set.
 if(!Slot_XU<bool(*)(void*,std::uint32_t)>(self,46)(self,owner)) return;
 void* object=static_cast<Team_Owner_XU*>(self)->Object;
 void* team=Slot_XU<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);
 if(!team)return;
 for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
  void* member=collision::Interface_Member_At(team,i);
  if(member) member=Slot_XU<void*(*)(void*,std::uint32_t)>(member,2)(member,1);
  if(member&&Slot_XU<bool(*)(void*)>(member,68)(member)) Slot_XU<void(*)(void*,std::uint32_t)>(member,41)(member,0);
 }
}
REIMPL_REPLACE(0x14062fee0,leaf::Stop_Team_Members_XU);
void Advance_Spline_Times_XU(void* self,float delta) {engine::graphics::Advance_Terrain_Track_Widths(*static_cast<engine::graphics::Terrain_Spline*>(self),delta);}

REIMPL_REPLACE(0x1401562c0,leaf::Advance_Spline_Times_XU);

bool Load_Map_Environment_XU(void* self,void* input,std::uint8_t flag,std::int32_t kind,std::uint32_t extra) {
 auto* s=static_cast<Map_Load_XU*>(self);auto* r=static_cast<ChunkReaderClass*>(input);
 float lower[3]={-5000,-5000,-5000},upper[3]={5000,5000,5000},secondaryLower[3]={0,0,0},secondaryUpper[3]={0,0,0};
 float value2=-1,value6=-1;std::uint8_t ok=1;bool found=false;
 if(kind<=-1)kind=5;
 while(r->Open_Chunk()) {
  switch(r->Cur_Chunk_Id()) {
  case 0x100:ok &= static_cast<std::uint8_t>(Load_Environment_Lighting_XQ(s->Environment,input));found=true;break;
  // Signature from call site 0x1404d8294: rcx/rdx/r8b/r9d and stack dword.
  case 0x102:ok &= Slot_XU<std::uint8_t(*)(void*,void*,std::uint8_t,std::int32_t,std::uint32_t)>(self,13)(self,input,1,kind,extra);found=true;break;
  case 0x103:
   while(r->Open_Micro_Chunk()) {
    switch(r->Cur_Micro_Chunk_Id()) {
    case 0:r->Read(&s->Camera->Value10,4,nullptr);break;
    case 1:r->Read(&s->Camera->Value14,4,nullptr);break;
    case 2:r->Read(&value2,4,nullptr);break;
    case 3:r->Read(s->Camera->Position,12,nullptr);break;
    case 4:r->Read(lower,12,nullptr);break;
    case 5:r->Read(upper,12,nullptr);break;
    case 6:r->Read(&value6,4,nullptr);break;
    case 7:r->Read(secondaryLower,12,nullptr);break;
    case 8:r->Read(secondaryUpper,12,nullptr);break;
    }
    r->Close_Micro_Chunk();
   }break;
  case 0x105:Load_Environment_Micros_MZ(s->Camera,input);break;
  }
  r->Close_Chunk();
 }
 if(ok&&found&&r->Get_Filename()&&std::strlen(r->Get_Filename())) {const auto* name=r->Get_Filename();Assign_String_TA(&s->Filename,name,std::strlen(name));}
 for(int i=0;i<3;++i){s->Primary.Center[i]=(upper[i]+lower[i])*0.5f;s->Primary.Extent[i]=std::fabs(upper[i]-lower[i])*0.5f;}
 if(secondaryLower[0]==0&&secondaryLower[1]==0&&secondaryLower[2]==0&&secondaryUpper[0]==0&&secondaryUpper[1]==0&&secondaryUpper[2]==0) {
  for(int i=0;i<3;++i){secondaryLower[i]=s->Primary.Center[i]-s->Primary.Extent[i];secondaryUpper[i]=s->Primary.Extent[i]+s->Primary.Center[i];}
  secondaryLower[0]+=400;secondaryLower[1]+=400;secondaryUpper[0]-=400;secondaryUpper[1]-=400;
 }
 for(int i=0;i<3;++i){s->Secondary.Center[i]=(secondaryUpper[i]+secondaryLower[i])*0.5f;s->Secondary.Extent[i]=std::fabs(secondaryUpper[i]-secondaryLower[i])*0.5f;}
 // Signatures from call sites 0x1404d85be and 0x1404d85f6: rcx, plus edx for slot 25.
 if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()==0&&flag!=1) {
  Slot_XU<void(*)(void*)>(self,26)(self);
  auto* manager=engine::modes::fighter_cells::Get();
  (void)manager; tiny::Do_Nothing(); // 0x14001fa90: folded empty method.
  manager=engine::modes::fighter_cells::Get();Initialize_Object_Grids_TC(manager,self);
 } else Slot_XU<void(*)(void*,std::uint32_t)>(self,25)(self,s->Environment->Id);
 if(s->Camera) {
  auto* c=s->Camera;
  if(value2!=-1){c->Range30[0]=value2;c->Range30[1]=value2;c->Range30[2]=0;c=s->Camera;}
  if(value6!=-1){c->Range44[0]=value6;c->Range44[1]=value6;c->Range44[2]=0;c=s->Camera;}
  c->Range58[0]=c->Position[2];c->Range58[1]=c->Position[2];c->Range58[2]=0;
  Select_Camera_Limits_CB(s->Camera,*engine::config::Game_Constants_Field<std::uint8_t,0x48>(),1);
  Set_Camera_Bounds(s->Camera,&s->Primary,&s->Secondary);
  Set_Clamped_Fraction_Lerp_AA(s->Camera,1,1);
  Move_Camera_Plane_ND(s->Camera,0,0);Save_Camera_State(s->Camera);
 }
 engine::graphics::Startup_Cube_Generation()=-1;return ok&&found;
}
REIMPL_REPLACE(0x1404d80b0,leaf::Load_Map_Environment_XU);
void Build_Movement_Spline_XU(void* self,void* object) {
 auto* o=static_cast<Movement_Object_XU*>(object);if(!o->Settings||!o->Movement)return;auto* m=o->Movement;
 const float limit=o->Settings->MaxOffset,duration=o->Settings->Duration;m->Duration=duration;
 float original[3]={o->Position[0],o->Position[1],o->Position[2]},saved[3]={m->Target[0],m->Target[1],m->Target[2]};
 const float dx=original[0]-saved[0],dy=original[1]-saved[1],dz=0.0f-0.0f;
 float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz)*0.5f;
 distance=distance<limit?distance:limit; // MINSS takes the second operand when unordered.
 void* spline=game_stl::Game_New(200);if(spline)spline=Construct_Spline_LT(spline);
 if(m->Spline!=spline) {
  // Signatures from call sites 0x1404c92fd / 0x1404c930f: only rcx is defined.
  if(m->Spline)Slot_XU<void(*)(void*)>(m->Spline,1)(m->Spline);
  m->Spline=spline;if(spline)Slot_XU<void(*)(void*)>(spline,0)(spline);
 }
 reimpl::original<void(*)(void*,const float*)>(0x14022fc80)(m->Spline,original);
 if(distance!=0) {
  float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0}; // .rdata 0x140800820..840
  const float radians=(3.1415927410125732f*2.0f)/360.0f;
  Rotate_Matrix_Z_BP(matrix,radians*o->Pitch);Rotate_Matrix_Y_BT(matrix,radians*o->Yaw);
  float next[3];for(int i=0;i<3;++i)next[i]=original[i]+((matrix[i*4]+matrix[i*4+1]*0.0f)+matrix[i*4+2]*0.0f)*distance;
  Subdivide_Spline_Path_UL(self,original,next,0.1f,1.1f,object,0,0,1);
  std::memcpy(original,next,sizeof(original));
 }
 float target[3]={m->Target[0],m->Target[1],m->Target[2]};
 Subdivide_Spline_Path_UL(self,original,target,1.0f,1.1f,object,0,0,1);
 if(!o->Settings->FinalOnly) {
  Sample_Cubic_Spline_XR(m->Spline,10,0);
  auto* sp=static_cast<Movement_Spline_XU*>(m->Spline);const float length=sp->Length;
  const auto count=static_cast<std::int32_t>((sp->SamplesEnd-sp->Samples)/0x1c);
  // Copy_Entry28 writes 0x1c bytes; original locals have 0x20 and 0x30 available.
  float previousStorage[8],lastStorage[12];
  const float* previous=reimpl::original<float*(*)(void*,float*,std::int32_t)>(0x1402308d0)(m->Spline,previousStorage,count-2);
  const float* last=reimpl::original<float*(*)(void*,float*,std::int32_t)>(0x1402308d0)(m->Spline,lastStorage,count-1);
  for(int i=0;i<3;++i)target[i]=(last[i]-previous[i])*(duration-length)+m->Target[i];
  Subdivide_Spline_Path_UL(self,saved,target,0.3f,1.1f,object,0,0,1);
  Sample_Cubic_Spline_XR(m->Spline,10,0);
  if(static_cast<Movement_Spline_XU*>(m->Spline)->Length>duration) {
   std::int32_t segment,index;
   if(Evaluate_Spline_KQ(m->Spline,duration,target,&segment,&index)&&index<reimpl::original<std::int32_t(*)(void*)>(0x14022fe40)(m->Spline)) {
    for(auto i=reimpl::original<std::int32_t(*)(void*)>(0x14022fe40)(m->Spline)-1;i>=index;--i)reimpl::original<void(*)(void*,std::int32_t)>(0x14022fcc0)(m->Spline,i);
    reimpl::original<void(*)(void*,const float*)>(0x14022fc80)(m->Spline,target);
   }
  }
 }
 Sample_Cubic_Spline_XR(m->Spline,10,0);m->Clock=0;m->Index=0;
}
REIMPL_REPLACE(0x1404c91a0,leaf::Build_Movement_Spline_XU);

void Refresh_Server_List_XU(std::int32_t dialog) {
 void* ui=engine::ui::Primary_GUI_Field<void,0>();
 game_stl::WString typeText,selectionText;
 typeText.Pointer=nullptr;typeText.Size=0;typeText.Capacity=7;
 selectionText.Pointer=nullptr;selectionText.Size=0;selectionText.Capacity=7;
 auto name=[] {game_stl::String n;std::memcpy(n.Buffer,"IDC_GAME_LIST",13);n.Buffer[13]=0;n.Size=13;n.Capacity=15;return n;};
 auto control=name();
 const auto selected=Read_Entry_Wide_Text_BP(ui,dialog,reinterpret_cast<const std::string*>(&control),&selectionText,nullptr,nullptr,nullptr);game_stl::Tidy(&control);
 control=name();const auto selectedIndex=static_cast<std::int32_t>(engine::ui::Named_Control_Value98(ui,dialog,&control));game_stl::Tidy(&control);
 auto* ids=reimpl::at<Lobby_Vector_XU<std::int32_t>>(0x140a11830);
 for(std::int32_t i=ids->Count-1;i>=0;--i) {
  control=name();engine::ui::Remove_Named_Listbox_Row(ui,dialog,&control,ids->Data[i],0);game_stl::Tidy(&control);
  if(i<ids->Count) {
   const auto count=ids->Count-i-1;
   if(count!=0) {
    if(ids->Capacity&0x80000000)std::memmove(ids->Data+i,ids->Data+i+1,static_cast<std::size_t>(count)*4);
    else for(std::int32_t j=0;j<count;++j)ids->Data[i+j]=ids->Data[i+j+1];
   }
   --ids->Count;
  }
 }
 Lobby_Row_XU rowName,rowMap,rowPing,rowPlayers,rowType;
 for(auto* row:{&rowName,&rowMap,&rowPing,&rowPlayers,&rowType})engine::ui::Construct_Listbox_Column(row);
 game_stl::Vector<Lobby_Row_XU> rows{nullptr,nullptr,nullptr};
 float base[4],baseSelected[4],special[4],specialSelected[4],mismatch[4],mismatchSelected[4];
 auto color=[](float* out,std::int32_t id){Copy_Float4(out,static_cast<const float*>(engine::graphics::Palette_Color(id)));};
 color(base,14);color(baseSelected,15);
 auto colors=[](Lobby_Row_XU* row,const float* a,const float* b){std::memcpy(row->Color,a,16);std::memcpy(row->SelectedColor,b,16);};
 for(auto* row:{&rowName,&rowType,&rowPlayers,&rowMap,&rowPing}){colors(row,base,baseSelected);row->Object=nullptr;}
 rowName.Position=0;rowType.Position=0.25f;rowPlayers.Position=0.45f;rowMap.Position=0.56f;rowPing.Position=0.91f;
 color(special,4);color(specialSelected,3);color(mismatch,19);color(mismatchSelected,18);
 auto* entries=reimpl::at<Lobby_Vector_XU<Server_Entry_XU>>(0x140a11848);
 const auto mode=*reimpl::at<std::int32_t>(0x140a61f98);
 if(mode==4) {
  void* steam=static_cast<void*>(engine::steam::Get_Lobby());
  Assign_Wide_Entries_TG(entries,Build_Changed_Game_Entries_XO(steam));
 }else if(mode==1)Assign_Wide_Entries_TG(entries,reimpl::at<void>(0x140a116b8));
 Filter_Server_List_KU();Sort_Lobby_Records_TW();bool found=false;
 for(std::int32_t index=0;index<entries->Count;++index) {
  const auto* src=&entries->Data[index];Server_Entry_XU e;
  Copy_Construct_WString(&e.Name,&src->Name);Copy_Construct_WString(&e.Address,&src->Address);Copy_Construct_WString(&e.Description,&src->Description);
  e.Id=src->Id;e.Owner=src->Owner;e.Flags=src->Flags;
  Copy_Construct_WString(&e.Map,&src->Map);Copy_Construct_WString(&e.Mode,&src->Mode);
  e.Status=src->Status;e.Ping=src->Ping;e.Type=src->Type;e.Version=src->Version;e.Players=src->Players;e.MaxPlayers=src->MaxPlayers;e.Options=src->Options;
  Copy_Construct_WString(&e.Clan,&src->Clan);e.ValueF8=src->ValueF8;e.ValueFC=src->ValueFC;e.Special=src->Special;e.Locked=src->Locked;
  wchar_t ping[32],players[32];
  if(!e.Ping){ping[0]=L'?';ping[1]=0;}else Format_Wide_Counted_IY(ping,32,L"%dms",e.Ping);
  Format_Wide_Counted_IY(players,32,L"%d/%d",std::min(e.Players,9),std::min(e.MaxPlayers,9));
  const auto* key=reimpl::original<const char*(*)(std::int32_t)>(0x1400a6de0)(e.Type);
  if(key) {
   const auto* localized=static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key));
   if(&typeText!=localized)Assign_Wide_Text_TC(&typeText,localized->c_str(),localized->Size);
   if(e.Clan.Size) {localized=static_cast<const game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CLAN_MATCH_SUFFIX"));Append_WString_ST(&typeText,localized->c_str(),localized->Size);}
  } else Assign_Wide_Text_TC(&typeText,L"????",4);
  Assign_Wide_Text_TC(&rowName.Text,e.Name.c_str(),e.Name.Size);Assign_Wide_Text_TC(&rowType.Text,typeText.c_str(),typeText.Size);
  game_stl::WString temporary;auto* map=static_cast<game_stl::WString*>(Get_Map_Display_Name_WH(&temporary,&e.Map,e.Type));
  if(&rowMap.Text!=map){game_stl::Tidy(&rowMap.Text);std::memcpy(&rowMap.Text,map,32);map->Size=0;map->Capacity=7;map->Buffer[0]=0;}
  game_stl::Tidy(&temporary);
  Assign_Wide_Text_TC(&rowPing.Text,ping,std::wcslen(ping));Assign_Wide_Text_TC(&rowPlayers.Text,players,std::wcslen(players));
  const float* a=base;const float* b=baseSelected;
  if(e.Special){a=special;b=specialSelected;}else if(e.Version!=*engine::application::Startup_Field<std::int32_t>(&engine::application::Startup().XML_Checksum)){a=mismatch;b=mismatchSelected;}
  colors(&rowMap,a,b);colors(&rowType,a,b);colors(&rowPlayers,a,b);colors(&rowPing,a,b);colors(&rowName,a,b);
  for(const auto* row:{&rowName,&rowType,&rowPlayers,&rowMap,&rowPing}) {
   if(rows.Last==rows.End)Insert_Record80_SU(&rows,rows.Last,row);
   else {engine::ui::Copy_Listbox_Column(rows.Last,row);++rows.Last;}
  }
  control=name();engine::ui::Add_Named_Listbox_Row(ui,dialog,&control,&rows,static_cast<std::uint32_t>(entries->Data[index].Id),index,0,0,nullptr);game_stl::Tidy(&control);
  const auto id=static_cast<std::int32_t>(entries->Data[index].Id);const auto capacity=static_cast<std::int32_t>(ids->Capacity<<1)>>1;
  if(ids->Count>=capacity)foundation::set_dword_vector_capacity(ids,capacity+std::max(capacity/10,10),0,1);
  ids->Data[ids->Count++]=id;if(static_cast<std::uint32_t>(entries->Data[index].Id)==selected)found=true;
  if(rows.First!=rows.Last){auto* end=rows.Last;for(auto* row=rows.First;row!=end;++row)engine::ui::Destroy_Listbox_Column(row);rows.Last=rows.First;}
  game_stl::Tidy(&e.Clan);game_stl::Tidy(&e.Mode);game_stl::Tidy(&e.Map);game_stl::Tidy(&e.Description);game_stl::Tidy(&e.Address);game_stl::Tidy(&e.Name);
 }
 if(found){control=name();statics::Dialog_Control_Action_With<0x1401d1370>(static_cast<std::uint8_t*>(ui),dialog,reinterpret_cast<const std::string*>(&control),selected);game_stl::Tidy(&control);}
 if(selectedIndex>=0&&selectedIndex<entries->Count){control=name();statics::Dialog_Control_Action_With<0x1401d1760>(static_cast<std::uint8_t*>(ui),dialog,reinterpret_cast<const std::string*>(&control),selectedIndex);}
 else {control.Pointer=nullptr;control.Size=0;control.Capacity=15;Assign_String_TA(&control,"IDC_GAME_LIST",13);statics::Dialog_Control_Action<0x1401ce3e0>(static_cast<std::uint8_t*>(ui),dialog,reinterpret_cast<const std::string*>(&control));}
 game_stl::Tidy(&control);
 // Import slot 0x1407fd900 is timeGetTime; return is a 32-bit tick count.
 *reimpl::at<std::uint32_t>(0x140a61f84)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
 for(int i=0;i<6;++i)tiny::Do_Nothing();
 if(rows.First){for(auto* row=rows.First;row!=rows.Last;++row)engine::ui::Destroy_Listbox_Column(row);game_stl::Deallocate_Bytes(rows.First,static_cast<std::uint64_t>(rows.End-rows.First)*0x50);}
 for(auto* row:{&rowType,&rowPlayers,&rowPing,&rowMap,&rowName})engine::ui::Destroy_Listbox_Column(row);
 game_stl::Tidy(&selectionText);game_stl::Tidy(&typeText);
}
REIMPL_REPLACE(0x1400c1ce0,leaf::Refresh_Server_List_XU);
}
