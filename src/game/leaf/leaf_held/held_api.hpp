#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/ui/editbox.hpp"
#include "game/ui/control_images.hpp"
#include "game/render/shader_quality.hpp"
#pragma once
#include "game/audio/sfx_order.hpp"
#include "game/modes/tactical_display.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/gameobject/radar_overlay.hpp"
#include <cstdint>
#include "game/camera/random.hpp"
#include "game/players/ship_names.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/archive_manager.hpp"
#include "game/lua/script/lua_script.hpp"

// Typed forwarders to the functions that stay ORIGINAL by the user's
// uninitialized-stack ruling (2026-10-29/31): their bodies branch on, compute
// with or dereference stack values the original can leave unwritten. They are
// never registered; recovered callers call them only through these forwarders.
// Entries explicitly marked native below now delegate to source-owned services.
// Signatures were typed from each function's entry and every direct call site
// (round 141, leaf_held_a/b). Names describe observed behavior.

namespace held {

// 0x1400be650 Rebuilds the recorded-games list from the Recordings directory.
// Args: none. Returns: void (rule 15; only residual RAX reaches the epilogue).
// Call sites checked: 1400bc9a6 and tail jump 1400bd190; neither supplies arguments.
inline void Refresh_Recorded_Game_List_HELD() {
    reimpl::original<void (*)()>(0x1400be650)();
}

// 0x1400d7200 Fills one planet-summary row and its icons, counts and status.
// Args: rcx=planet object, edx=signed row index. Returns: void (rule 15).
// 1400da176 supplies both; primary GameObjectClass slot 2 (140395ac0) reads no R8/R9.
inline void Populate_Planet_Summary_Row_HELD(GameObjectClass* planet, std::int32_t row) {
    reimpl::original<void (*)(GameObjectClass*, std::int32_t)>(0x1400d7200)(planet, row);
}

// 0x1400dd6d0 Rebuilds the save-game list and its selection controls.
// Args: No arguments. Returns: void (rule 15; callers 1400dd379/1400de410 ignore the residual rax).
// Direct sites: 1400dd379 and tail jump 1400de410.
inline void Refresh_Save_Game_List_HELD() {
    reimpl::original<void (*)()>(0x1400dd6d0)();
}

// 0x1400e2f60 Rebuilds the save-replay list from the Recordings directory.
// Args: none. Returns: void (rule 15; cleanup leaves only residual RAX).
// Call site 1400e0ba2 supplies no arguments and ignores the return registers.
inline void Refresh_Save_Replay_List_HELD() {
    reimpl::original<void (*)()>(0x1400e2f60)();
}

// 0x1400facb0 Loads the map-preview image and updates its dialog control.
// Args: rcx=narrow map name, edx=display mode, r8d=dialog ID (-1 selects default).
// Returns: void (rule 15; no deliberate return on any normal path).
// All 15 sites checked: 14002a202, 14002a3c5, 14002c103, 140095360, 1400b59b1,
// 1400b7a2e, 1400b7c47, 1400b8bf9, 1400b8ddb, 1400e4e3d, 1400f2b10,
// 1400f3b94, 1400fbf0f, 1400fc7c2, 1400fd0ce. Each supplies RCX/EDX/R8D.
inline void Update_Map_Preview_HELD(const char* map_name, std::int32_t mode, std::int32_t dialog_id) {
    reimpl::original<void (*)(const char*, std::int32_t, std::int32_t)>(0x1400facb0)(map_name, mode, dialog_id);
}

// 0x140102c50 Rebuilds the images associated with a named dialog control.
// Args: rcx=owner rdx=dialog ID (-1 selects the current dialog) r8=NUL-terminated control name. Returns: void (rule 15).
// Direct site 1400faf21 supplies rcx/edx/r8 and ignores the return.
inline void Rebuild_Control_Images_HELD(void* self, std::int32_t dialog_id, const char* control_name) {
    engine::ui::Rebuild_Control_Images(self, dialog_id, control_name);
}

// 0x140147760 Appends an unnamed skeleton bone and initializes its transforms.
// Args: rcx=skeleton data. Returns: previous bone count (signed EAX at 140147a4d).
// Indirect/callback only. The byte at entry RSP+8 is uninitialized home storage,
// not an extra stack argument; the original reads it at 1401477bd.
inline std::int32_t Append_Skeleton_Bone_HELD(void* self) {
    return reimpl::original<std::int32_t (*)(void*)>(0x140147760)(self);
}

// 0x140178a00 Clamps and stores the requested capability limit.
// Args: rcx=requested signed limit. Returns: void (rule 15; eax is a loop temporary).
// Tail site 14013f1f3 supplies ecx.
inline void Set_Capability_Limit_HELD(std::int32_t requested) {
    engine::graphics::Request_Water_Quality(requested);
}

// 0x140178ac0 Computes the pixel-shader capability tier from the device word.
// Args: none. Returns: signed tier counter in EAX (0..3).
// Tail jump 14013f210 supplies no arguments. Its uninitialized threshold stays original.
inline std::int32_t Get_Pixel_Shader_Tier_HELD() {
    return engine::graphics::Held_Water_Capability_Level();
}

// Owned bounded counterparts replace the three edit helpers below.
// 0x1401e5310 Draws an edit control's text and caret (round 141, leaf_acw caller).
// Held: a password of 512+ characters skips the wide buffer at rbp-0x80, which
// 1401e5483 then compares. Args: rcx=edit control, rdx=display context. Returns: void.
inline void Draw_Edit_Text_HELD(void* self, void* display) {
    engine::ui::Fit_Edit_Text(self,display);
}

// 0x1401e6be0 Copies edit text, replacing its characters with '*' in password mode.
// Args: rcx=edit control, rdx=wide-string object. Returns: control's wide-string object.
// 1401e533d, 1401e6d63 and 1401e7660 all supply RCX/RDX and use the returned pointer.
inline void* Prepare_Edit_Display_Text_HELD(void* self, void* text) {
    return engine::ui::Prepare_Edit_Display(self,text);
}

// 0x1401e70e0 Repositions an edit control's caret (round 141, leaf_acw caller).
// Held: same password-length path, buffer at rsp+0x40 compared at 1401e7213.
// Args: rcx=edit control. Returns: void.
inline void Refresh_Edit_Caret_HELD(void* self) {
    engine::ui::Refresh_Edit_Caret(self);
}

// 0x140219a20 Releases a mounted archive member under the manager mutex.
// Args: rcx=archive manager rdx=archive ID r8=member buffer. Returns: zero-extended success in eax.
// No direct sites. 140219a35 forwards incoming edx to 14021b210 (mov esi,edx at 14021b21f); 140219b07 writes movzx eax,dil.
inline std::uint32_t Release_Archive_Member_HELD(ArchiveManagerClass* self, std::int32_t archive_id, void* data) {
    return reimpl::original<std::uint32_t (*)(ArchiveManagerClass*, std::int32_t, void*)>(0x140219a20)(self, archive_id, data);
}

// 0x140219c30 Looks up a locked archive by ID and obtains a member's byte size.
// Args: rcx=archive list, edx=archive ID, r8d=member index. Returns: size in EAX.
// Indirect/callback only. EDX passes unchanged at 140219c45 to 14021b210,
// which reads it at 14021b21f; it is an argument despite Ghidra's unused param_2.
// R8D is saved at 140219c3f; 140219d11 deliberately returns the member-size EAX.
inline std::uint32_t Get_Locked_Archive_Member_Size_HELD(void* self, std::int32_t archive_id,
                                                       std::int32_t member_index) {
    return reimpl::original<std::uint32_t (*)(void*, std::int32_t, std::int32_t)>(
        0x140219c30)(self, archive_id, member_index);
}

// 0x140219e30 Reads the mounted archive record count under the manager mutex.
// Args: rcx=archive manager rdx=archive ID. Returns: uint32 record count, or zero if not found.
// No direct sites. 140219e3d forwards incoming edx to 14021b210; mounted+0xf0 is MegaFileClass::RecordCount (+0xc8 within Archive at +0x28).
inline std::uint32_t Get_Archive_Member_Count_HELD(ArchiveManagerClass* self, std::int32_t archive_id) {
    return reimpl::original<std::uint32_t (*)(ArchiveManagerClass*, std::int32_t)>(0x140219e30)(self, archive_id);
}

// 0x1402254e0: reviewed native discovery now lives in game/net/upnp_discovery.cpp.
// Production callers no longer forward this operation into the executable.

// 0x1402832f0 Loads player state from nested chunks.
// Args: rcx=player rdx=chunk reader r8b=load flags. Returns: zero-extended success in eax.
// Direct site 140294eaa supplies rcx/rdx/r8d and tests al. Entry 1402832f0 spills r8b and 140283314 reads it; 140283706 writes movzx eax,r14b. Player RTTI: vtable 14085ae10.
inline std::uint32_t Load_Player_HELD(PlayerClass* self, ChunkReaderClass* reader, std::uint8_t flags) {
    return reimpl::original<std::uint32_t (*)(PlayerClass*, ChunkReaderClass*, std::uint8_t)>(0x1402832f0)(self, reader, flags);
}

// 0x1402d3d90 Compares target entries by distance from the global reference position.
// Args: rcx=address of left target pointer rdx=address of right target pointer. Returns: signed comparator result -1, 0, or 1 in eax.
// Native normal-kind0..3 callback; unsupported distance branches that consumed
// unwritten entry home bytes are explicitly guarded, never assigned invented coordinates.
inline std::int32_t Compare_Target_Distance_HELD(const void* left, const void* right) {
    return audio::Compare_SFX_Distance(left, right);
}

// 0x1402ed780 Builds the corruption-choice tooltip for an object.
// Args: rcx=tooltip owner rdx=game object. Returns: void (rule 15).
// Direct site 1402e25c1 supplies rcx/rdx and ignores the return.
inline void Build_Corruption_Tooltip_HELD(void* self, GameObjectClass* object) {
    reimpl::original<void (*)(void*, GameObjectClass*)>(0x1402ed780)(self, object);
}

// 0x140334ce0 Processes a formatted broadcast packet or queues it for delivery.
// Args: rcx=BroadcasterClass object rdx=formatted packet. Returns: acceptance byte (0/1) in al.
// Tail site 14033a49e swaps the callback context and packet into rcx/rdx. Explicit xor al,al / mov al,1 paths; no caller that tests al is listed, so keep the byte type.
inline std::uint8_t Formatted_Packet_Callback_HELD(void* self, void* packet) {
    return reimpl::original<std::uint8_t (*)(void*, void*)>(0x140334ce0)(self, packet);
}

// 0x14035b4d0 Queues the game object overlay for the current tactical view.
// Args: rcx=game object. Returns: void (rule 15).
// Direct site 140365b24 supplies rcx and ignores the return; the initial helper 14035ac50 reads only its output pointer.
inline void Queue_Game_Object_Overlay_HELD(GameObjectClass* self) {
    events::Queue_Original_Overlay(self);
}

// 0x14035c000 Queues a type-based overlay and releases the referenced render object.
// Args: rcx=object type rdx=player ID r8=address of render-object smart pointer. Returns: void (rule 15).
// Direct site 140365b7e supplies rcx/edx/r8 and ignores the return.
inline void Queue_Object_Type_Overlay_HELD(GameObjectTypeClass* type, std::int32_t player_id, void* render_object_ref) {
    engine::gameobject::Queue_Type_Radar_Overlay(type, player_id, render_object_ref);
}

// 0x140362580 Rebuilds shared tactical display records from game objects.
// Args: rcx=GameModeClass this (virtual slot 87). Returns: void (rule 15).
// First virtual call is slot 61: 1403b8190 reads RCX only; 14017d070 reads none.
inline void Update_Mode_Display_Objects_HELD(game::GameModeClass* self) {
    engine::modes::Update_Tactical_Display(self);
}

// 0x1403c3210 Pans the view by a two-float delta and clamps its coordinates.
// Args: rcx=view owner, rdx=two-float delta address. Returns: void (rule 15).
// 14002f5dc and 1403c3555 supply both pointers; stored XMM temporaries are not args.
inline void Pan_View_HELD(void* self, void* delta) {
    reimpl::original<void (*)(void*, void*)>(0x1403c3210)(self, delta);
}

// 0x1404a30b0 Initializes a cinematic camera from a vector of selected objects.
// Args: rcx=camera controller rdx=game mode r8=mutable object-pointer vector. Returns: success in al (0/1).
// Direct site 1402cc8bd supplies rcx/rdx/r8 and consumes al (movzx ebx,al); false at 1404a30ef, true at 1404a3aa8.
inline bool Start_Group_Cinematic_HELD(void* self, game::GameModeClass* mode, void* objects) {
    return engine::camera::Start_Group_Cinematic_Legacy(self, mode, objects);
}

// 0x1404b8c70 Loads planetary data. PlanetaryDataPackClass slot 1.
// Args: rcx=PlanetaryDataPackClass object rdx=chunk reader. Returns: zero-extended success in eax.
// Virtual only: vtable 140876760, slot 1. 1404b9219 writes movzx eax,r14b.
inline std::uint32_t Load_Planetary_Data_HELD(PlanetaryDataPackClass* self, ChunkReaderClass* reader) {
    return leaf::Load_Planetary_Data_OA(self, reader);
}

// Native 0x1404e5b30 owner selects and formats the next ship name.
// Args: rcx=TheShipNamesManagerClass this, rdx=object-type pointer (64-bit hash key).
// Returns: shared wide-string object, or null. 1403c2523 supplies RCX/RDX and tests RAX.
// The 14076a180 prologue call is __chkstk and preserves the incoming argument registers.
inline void* Get_Next_Ship_Name_HELD(void* self, GameObjectTypeClass* object_type) {
    return ::players::ship_names::Next_Name(self, object_type);
}

// 1405114f0 is now native assembly in foundation/visibility_boundary.asm.
// Its exact incoming caller-home DWORD is preserved without initialization.

// 0x1405d9070 Rebuilds the rendered texture from its source data and localized text.
// Args: rcx=texture owner. Returns: void (rule 15).
// Direct site 1405db27f supplies rcx and ignores the return.
inline void Refresh_Rendered_Texture_HELD(void* self) {
    reimpl::original<void (*)(void*)>(0x1405d9070)(self);
}

// 0x1405d9780 Rebuilds a text texture from the owner's font and text descriptor.
// Args: rcx=text owner. Returns: void (rule 15; early return and cleanup are residual).
// 1405db287 supplies only RCX; no additional incoming register or stack argument is read.
inline void Rebuild_Text_Texture_HELD(void* self) {
    reimpl::original<void (*)(void*)>(0x1405d9780)(self);
}

// 0x14060e3f0 Implements the AITargetLocationWrapper Get_Distance Lua callback.
// Args: rcx=wrapper this, rdx=script, r8=parameter table. Returns: result table or null.
// Indirect callback; the successful epilogue deliberately writes RAX at 14060e546.
inline luascript::LuaTable* Get_AI_Target_Distance_HELD(luascript::AITargetLocationWrapper* self,
                                                       luascript::LuaScriptClass* script,
                                                       luascript::LuaTable* params) {
    return reimpl::original<luascript::LuaTable* (*)(luascript::AITargetLocationWrapper*,
        luascript::LuaScriptClass*, luascript::LuaTable*)>(0x14060e3f0)(self, script, params);
}

// 0x140697a20 Finds a task-force target. FindTargetClass virtual slot 10.
// Args: rcx=unused FindTargetClass this, rdx=script, r8=parameter table.
// Returns: result table or null. Position 0 is retained as unused_0 per the held-typing rule.
// RDX is spilled at 140697a23, R8 is read at 140697a3c; incoming RCX is never read.
inline luascript::LuaTable* Find_Target_HELD(std::uintptr_t unused_0,
                                            luascript::LuaScriptClass* script,
                                            luascript::LuaTable* params) {
    return reimpl::original<luascript::LuaTable* (*)(std::uintptr_t,
        luascript::LuaScriptClass*, luascript::LuaTable*)>(0x140697a20)(unused_0, script, params);
}

// 0x14069f3a0 Evaluates Get_Most_Defended_Position. GetMostDefendedPositionClass slot 10.
// Args: rcx=command object (unread but required by virtual slot) rdx=script r8=parameter table. Returns: result table or nullptr in rax.
// Virtual only: vtable 140892820, slot 10. 14069f3b4/14069f3b7 preserve r8/rdx; 14069f4f6 returns the result pointer.
inline luascript::LuaTable* Get_Most_Defended_Position_HELD(void* self, luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    return static_cast<luascript::LuaTable*>(engine::lua::Query_Most_Defended(self,script,params));
}

}  // namespace held
