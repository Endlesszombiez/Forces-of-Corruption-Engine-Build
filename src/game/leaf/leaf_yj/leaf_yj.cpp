#include "game/ui/dialog_activity.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/map_value.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/ability/registry.hpp"
#include "game/events/queue.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
// Group yj: original names unknown; three mutually recursive recovery cycles.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace {
using U8 = std::uint8_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using luascript::LuaVar;
#define YJ_FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)

// Lobby owner +160 and Steam context +20, from 14006dc90.
struct Lobby_YJ { U8 Pad[0x160]; U64 Lobby; };
YJ_FIELD(Lobby_YJ, Lobby, 0x160);
struct Steam_Context_YJ { U8 Pad[0x20]; void* Matchmaking; };
YJ_FIELD(Steam_Context_YJ, Matchmaking, 0x20);
struct Internet_State_YJ { U8 Pad[0xc]; U8 Active; };
YJ_FIELD(Internet_State_YJ, Active, 0xc);

// LuaMap's MSVC tree nodes; search location is a qword + dword (tail padding unused).
struct Lua_Node_YJ {
    Lua_Node_YJ* Left; Lua_Node_YJ* Parent; Lua_Node_YJ* Right;
    U8 Color; U8 Nil; U8 Pad[6]; LuaVar* Key; LuaVar* Value;
};
YJ_FIELD(Lua_Node_YJ, Left, 0); YJ_FIELD(Lua_Node_YJ, Parent, 8);
YJ_FIELD(Lua_Node_YJ, Right, 0x10); YJ_FIELD(Lua_Node_YJ, Color, 0x18);
YJ_FIELD(Lua_Node_YJ, Nil, 0x19); YJ_FIELD(Lua_Node_YJ, Key, 0x20);
YJ_FIELD(Lua_Node_YJ, Value, 0x28); static_assert(sizeof(Lua_Node_YJ) == 0x30);
struct Lua_Tree_YJ { Lua_Node_YJ* Head; U64 Size; };
YJ_FIELD(Lua_Tree_YJ, Head, 0); YJ_FIELD(Lua_Tree_YJ, Size, 8);
struct Lua_Map_YJ { void* VTable; U32 References; U8 Pad[4]; Lua_Tree_YJ Tree; };
YJ_FIELD(Lua_Map_YJ, References, 8); YJ_FIELD(Lua_Map_YJ, Tree, 0x10);
static_assert(sizeof(Lua_Map_YJ) == 0x20);
struct Lua_Location_YJ { Lua_Node_YJ* Parent; U32 Left; U8 Pad[4]; };
YJ_FIELD(Lua_Location_YJ, Parent, 0); YJ_FIELD(Lua_Location_YJ, Left, 8);

// LuaVar slots 0/1 are RefCountClass::AddRef/Release (1401f92b0/1401f92c0).
// Use the declarations in lua_script.hpp; calls remain virtual.
void Retain_YJ(LuaVar* value) { if (value) value->AddRef(); }
void Release_YJ(LuaVar* value) { if (value) value->Release(); }

// GameObjectClass fields used by 140307190 and 1402e0730. Slot 2 is queried
// below from its call-site signature, without introducing a virtual class.
struct Unit_List_YJ { U8 Pad[0x10]; void** Items; I32 Count; };
YJ_FIELD(Unit_List_YJ, Items, 0x10); YJ_FIELD(Unit_List_YJ, Count, 0x18);
struct Unit_YJ {
    void* VTable; U8 Pad08[0x108]; Unit_List_YJ* Members;
    U8 Pad118[0x180]; void* Type; U8 Pad2a0[0x10]; Unit_YJ* Parent;
    U8 Pad2b8[0x90]; U8 Team; U8 Pad349[0x2f]; U8 Ability_Interface;
};
YJ_FIELD(Unit_YJ, Members, 0x110); YJ_FIELD(Unit_YJ, Type, 0x298);
YJ_FIELD(Unit_YJ, Parent, 0x2b0); YJ_FIELD(Unit_YJ, Team, 0x348);
YJ_FIELD(Unit_YJ, Ability_Interface, 0x378);
struct Ability_Record_YJ { U8 Pad[0x20]; float Parameter; U8 Gap[0x64]; U32 Argument; };
YJ_FIELD(Ability_Record_YJ, Parameter, 0x20); YJ_FIELD(Ability_Record_YJ, Argument, 0x88);
struct Ability_Type_YJ { U8 Pad[0x180]; void* Disable_Sound; U8 Gap[8]; void* Enable_Sound; };
YJ_FIELD(Ability_Type_YJ, Disable_Sound, 0x180); YJ_FIELD(Ability_Type_YJ, Enable_Sound, 0x190);
using Objects_YJ = DynamicVectorClass<void*>;
using Ability_Callback_YJ = void (*)(Objects_YJ*, U32, I32, U32, float);
struct Selection_YJ {
    U8 Pad[0x18c0]; Objects_YJ Groups[77];
    U8 Gap[0x2860 - 0x18c0 - sizeof(Objects_YJ) * 77]; Ability_Callback_YJ Callback;
};
YJ_FIELD(Selection_YJ, Groups, 0x18c0); YJ_FIELD(Selection_YJ, Callback, 0x2860);
static_assert(sizeof(Objects_YJ) == 24);
YJ_FIELD(Objects_YJ, Vector, 8); YJ_FIELD(Objects_YJ, ActiveCount, 0x10);

void* Query_Ability_Interface_YJ(void* object, U32 id) {
    // signature from call sites 1402e0800/1402e083e/14030729c/
    // 1403073da/140307407: RCX object, EDX id; pointer read from RAX.
    // R8 at 140307407 holds the vtable, hence is addressing scratch.
    using Fn = void* (*)(void*, U32);
    return (*static_cast<Fn**>(object))[2](object, id);
}
// Member abilities use the first ship's record even when a later ship
// advertises the ability. A squadron can lose that ship during selection.
bool Has_Ability_Source_YJ(Unit_YJ* unit, I32 ability) {
    if (!unit) return false;
    if (unit->Team == 0xff || engine::ability::Flag2a(engine::ability::Records(), ability)) return true;
    return unit->Members && unit->Members->Count > 0 && unit->Members->Items && unit->Members->Items[0];
}
void Play_Ability_Error_YJ() {
    leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, 0, 0);
}
} // namespace

namespace leaf {
// Forward declarations for the three closed mutual-recursion cycles.
void Clear_Preview_And_Reset_Lobby_YJ();
void Reset_Lobby_Connection_YJ(void* self);
void Read_Lua_Map_YJ(void* state, void* destination);
void Read_Lua_Table_YJ(void* state, void* destination);
void* Read_Lua_Value_YJ(void* state, U8 map, U8 pop, U8 recursive);
void Invoke_Selected_Ability_YJ(void* self, I32 ability, U32 argument, U8 check_enabled, I32 source);
void Toggle_Selected_Ability_YJ(void* self, I32 ability, I32 source);
void Clear_Preview_And_Reset_Lobby_YJ() {
    if (!*reimpl::at<U8>(0x140a60db0)) return;
    Clear_Render_Rectangles_MP();
    Clear_Global_Draw_Text_OU();
    Clear_Global_Texture_Rectangles_PA();
    Release_Preview_Texture_LZ();
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<I32>(0x1409cf0b8), 1);
    *reimpl::at<I32>(0x1409cf0b8) = -1;
    *reimpl::at<U8>(0x140a60db0) = 0;
    Reset_Lobby_Connection_YJ(static_cast<void*>(engine::steam::Get_Lobby()));
}
REIMPL_REPLACE(0x140028810, leaf::Clear_Preview_And_Reset_Lobby_YJ);

// Callers 1400288c0/14002b800/14006d1d0/140070cc0/140073160/1400a7980
// ignore RAX; the conditional tail call to Open_Internet_Lobby_WN is void here.
void Reset_Lobby_Connection_YJ(void* self) {
    auto* lobby = static_cast<Lobby_YJ*>(self);
    if (lobby->Lobby) {
        using Init = Steam_Context_YJ* (*)(void*);
        auto* context = engine::steam::Context_Call<Init>();
        void* receiver = context->Matchmaking;
        // signature from call site 14006dcbe: RCX interface, RDX lobby id;
        // no return consumed. ISteamMatchmaking slot 15, LeaveLobby.
        using Leave = void (*)(void*, U64);
        (*static_cast<Leave**>(receiver))[15](receiver, lobby->Lobby);
    }
    Reset_Lobby_State_LH(self);
    if (*reimpl::at<U8>(0x140a621d0)) Close_Skirmish_Settings_Dialog();
    bool reopen = true;
    if (*reimpl::at<U8>(0x140a62010) || engine::ui::Dialog_Activity().Battle_End || engine::ui::Dialog_Activity().Battle_Load) reopen = false;
    else if (reimpl::original<Internet_State_YJ* (*)()>(0x14007bfb0)()->Active) reopen = false;
    if (*reimpl::at<U8>(0x140a60db0)) Clear_Preview_And_Reset_Lobby_YJ();
    if (reopen) {
        if (*reimpl::at<U8>(0x140a62010)) Close_Connection_Dialog();
        Open_Internet_Lobby_WN(reimpl::original<void* (*)()>(0x14007bfb0)());
    }
}
REIMPL_REPLACE(0x14006dc90, leaf::Reset_Lobby_Connection_YJ);

void Read_Lua_Map_YJ(void* state, void* destination) {
    auto* L = static_cast<lua50::lua_State*>(state);
    const int top = lua_gettop(L);
    lua_pushnil(L);
    auto* map = static_cast<Lua_Map_YJ*>(destination);
    try {while (lua_next(L, top)) {
        auto* value = static_cast<LuaVar*>(Read_Lua_Value_YJ(L, 1, 1, 1));
        Retain_YJ(value);
        engine::lua::With_Reference(value,[&]{
        auto* key = static_cast<LuaVar*>(Read_Lua_Value_YJ(L, 1, 0, 1));
        Retain_YJ(key);
        engine::lua::With_Reference(key,[&]{
        auto* tree = &map->Tree;
        auto* candidate = tree->Head;
        auto* node = candidate->Parent;
        Lua_Location_YJ location;
        location.Parent = node;
        location.Left = 0;
        while (!node->Nil) {
            location.Parent = node;
            if (Compare_Lua_Values_WA(tree, &node->Key, &key)) {
                node = node->Right;
                location.Left = 0;
            } else {
                candidate = node;
                node = node->Left;
                location.Left = 1;
            }
        }
        if (candidate->Nil || Compare_Lua_Values_WA(tree, &key, &candidate->Key)) {
            if (tree->Size == 0x555555555555555ULL) Throw_Vector_Too_Long_RZ();
            auto* head = tree->Head;
            auto* fresh = static_cast<Lua_Node_YJ*>(game_stl::Game_New(0x30));
            fresh->Key = key;
            Retain_YJ(key);
            fresh->Value = nullptr;
            fresh->Left = head; fresh->Parent = head; fresh->Right = head;
            fresh->Color = 0; fresh->Nil = 0;
            candidate = static_cast<Lua_Node_YJ*>(Insert_Tree_Node_QI(tree, &location, fresh));
        }
        if (candidate->Value != value) {
            Release_YJ(candidate->Value);
            candidate->Value = value;
            Retain_YJ(value);
        }
        });});
    }
    }catch(...){lua_settop(L,top);throw;}
}
REIMPL_REPLACE(0x140247050, leaf::Read_Lua_Map_YJ);

void Read_Lua_Table_YJ(void* state, void* destination) {
    auto* L = static_cast<lua50::lua_State*>(state);
    auto* table = static_cast<luascript::LuaTable*>(destination);
    const int top = lua_gettop(L);
    lua_pushnil(L);
    try {while (lua_next(L, top)) {
        auto* value = static_cast<LuaVar*>(Read_Lua_Value_YJ(L, 0, 1, 1));
        Retain_YJ(value);
        auto* position = table->Value.Last;
        engine::lua::With_Reference(value,[&]{
            if (position != table->Value.End) {
                *position = value;Retain_YJ(value);++table->Value.Last;
            } else Insert_Ref_Vector_TB(&table->Value, position, &value);
        });
    }}catch(...){lua_settop(L,top);throw;}
}
REIMPL_REPLACE(0x140247240, leaf::Read_Lua_Table_YJ);

void* Read_Lua_Value_YJ(void* state, U8 map, U8 pop, U8 recursive) {
    auto* L = static_cast<lua50::lua_State*>(state);
    LuaVar* result = nullptr;
    // Jump table 1402476d4 decoded as cases 0..8: default,bool,void*,
    // number,string,table,function(void),userdata,function(int).
    const int type = lua_type(L, -1);
    switch (type) {
    case 3: {
        auto* value = static_cast<luascript::LuaNumber*>(game_stl::Game_New(0x18));
        if (value) {
            value->Value = lua_tonumber(L, -1);
            value->RefCount = 0;
            engine::lua::Initialize_Number_Header(value);
        }
        result = value; break;
    }
    case 1: {
        auto* value = static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
        if (value) {
            const bool boolean = lua_toboolean(L, -1) != 0;
            value->RefCount = 0;
            engine::lua::Initialize_Bool_Header(value);
            value->Value = boolean;
        }
        result = value; break;
    }
    case 4: {
        auto* value = static_cast<luascript::LuaString*>(game_stl::Game_New(0x30));
        if (value) {
            value->RefCount = 0;
            engine::lua::Initialize_String_Header(value);
            value->Value.Pointer = nullptr;
            value->Value.Size = 0; value->Value.Capacity = 15;
        }
        const auto size = lua_strlen(L, -1);
        const char* text = lua_tostring(L, -1);
        // Original still addresses the string member if allocation returned null.
        try { Assign_String_TA(&value->Value, text, size); }
        catch(...) { if(value)engine::lua::Delete_String_Value(value,1);throw; }
        result = value; break;
    }
    case 5:
        if (map) {
            auto* value=static_cast<Lua_Map_YJ*>(engine::lua::New_Map_Value());auto* pending=value;
            // recursive remains ignored, as in both recovered readers.
            (void)recursive;
            engine::lua::With_Cleanup(&pending,+[](void* p) noexcept{auto*& map=*static_cast<Lua_Map_YJ**>(p);if(map){engine::lua::Delete_Map_Value(map,1);map=nullptr;}},[&]{Read_Lua_Map_YJ(L,value);pending=nullptr;});
            result = reinterpret_cast<LuaVar*>(value);
        } else {
            auto* value = luascript::Alloc_Lua_Table();
            auto* pending=value;
            engine::lua::With_Cleanup(&pending,+[](void* context) noexcept{auto*& table=*static_cast<luascript::LuaTable**>(context);if(table){engine::lua::Delete_Table_Value(table,1);table=nullptr;}},[&]{Read_Lua_Table_YJ(L,value);pending=nullptr;});
            result = value;
        }
        break;
    case 7:
        result = *static_cast<LuaVar* const*>(lua_topointer(L, -1));
        break;
    default: {
        auto* value = static_cast<luascript::LuaPointer*>(game_stl::Game_New(0x18));
        if (value) {
            value->RefCount = 0;
            value->Value = nullptr;
            engine::lua::Initialize_Pointer_Header(value,engine::lua::Pointer_Kind::Pointer);
        }
        result = value; break;
    }
    case 2: case 6: case 8: {
        auto* value = static_cast<luascript::LuaPointer*>(game_stl::Game_New(0x18));
        if (value) {
            const void* pointer = lua_topointer(L, -1);
            value->RefCount = 0;
            engine::lua::Initialize_Pointer_Header(value,type==2?engine::lua::Pointer_Kind::Void_Pointer:type==6?engine::lua::Pointer_Kind::Function:engine::lua::Pointer_Kind::Function_Int);
            value->Value = const_cast<void*>(pointer);
        }
        result = value; break;
    }
    }
    if (pop) lua_settop(L, -2);
    return result;
}
REIMPL_REPLACE(0x1402473e0, leaf::Read_Lua_Value_YJ);
} // namespace leaf

namespace leaf {
// Callers 140307190 and 140346ea0 ignore RAX on every path.
void Invoke_Selected_Ability_YJ(void* self, I32 ability, U32 argument, U8 check_enabled, I32 source) {
    auto* selection = static_cast<Selection_YJ*>(self);
    if (!selection || static_cast<U32>(ability) - 1 > 0x4b) return;
    auto& objects = selection->Groups[ability];
    if (objects.ActiveCount <= 0 || !objects.Vector) return;
    // The callback consumes the entire group, including entries after the chosen unit.
    for (I32 i = 0; i < objects.ActiveCount; ++i) {
        if (!Has_Ability_Source_YJ(static_cast<Unit_YJ*>(objects.Vector[i]), ability)) return;
    }
    for (I32 i = 0; check_enabled && i < objects.ActiveCount; ++i) {
        if (Is_Unit_Ability_Enabled_VU(objects.Vector[i], ability, 1)) {
            Toggle_Selected_Ability_YJ(self, ability, source);
            return;
        }
    }
    if (objects.ActiveCount <= 0) return;
    Unit_YJ* chosen = nullptr;
    for (I32 i = 0; i < objects.ActiveCount; ++i) {
        chosen = static_cast<Unit_YJ*>(objects.Vector[i]);
        if (chosen->Ability_Interface != 0xff) {
            void* behavior = Query_Ability_Interface_YJ(chosen, 0x46);
            if (!behavior) return;
            if (Slot_Value_Nonpositive(behavior, ability) == 1) break;
        }
    }
    // When no candidate passes, the original deliberately keeps the last one.
    if (chosen->Ability_Interface != 0xff) {
        void* behavior = Query_Ability_Interface_YJ(chosen, 0x46);
        if (!behavior) return;
        if (!Slot_Value_Nonpositive(behavior, ability)) {
            Play_Ability_Error_YJ();
            return;
        }
    }
    U32 parameter = 0;
    float value = 0.0f;
    if (Has_Unit_Ability_VO(chosen, ability)) {
        auto* record = static_cast<Ability_Record_YJ*>(Scan_Records_From_Index_Entry(chosen, ability));
        if (!record) return;
        parameter = record->Argument;
        value = record->Parameter;
    }
    if (selection->Callback) {
        // signature from call site 1402e08e7: RCX group, EDX parameter,
        // R8D ability, R9D argument, float at [rsp+20]; return ignored.
        selection->Callback(&objects, parameter, ability, argument, value);
    }
}
REIMPL_REPLACE(0x1402e0730, leaf::Invoke_Selected_Ability_YJ);

// Callers 1402e0730/1402e7ed0/140346ea0 ignore RAX. This is a command action.
void Toggle_Selected_Ability_YJ(void* self, I32 ability, I32 source) {
    auto* selection = static_cast<Selection_YJ*>(self);
    if (!selection || static_cast<U32>(ability) - 1 > 0x4b ||
        static_cast<U32>(source) >= engine::ability::Record_Count) return;
    auto& group = selection->Groups[source];
    bool blocked = false;
    bool found = false;
    U8 all_enabled = 1;
    if (group.ActiveCount < 1 || !group.Vector) {
        Play_Ability_Error_YJ();
        return;
    }
    for (I32 i = 0; i < group.ActiveCount; ++i) {
        auto* object = static_cast<Unit_YJ*>(group.Vector[i]);
        if (!Has_Ability_Source_YJ(object, ability) || (object->Parent && object->Parent->Team != 0xff)) continue;
        void* effective_type;
        if (static_cast<U32>(Get_Usable_Unit_Ability_VX(self, object, &effective_type, 0)) != static_cast<U32>(source)) continue;
        all_enabled &= static_cast<U8>(Is_Unit_Ability_Enabled_VU(object, ability, 1));
        found = true;
        if (!blocked) {
            if (Is_Unit_Ability_Enabled_VU(object, ability, 1)) blocked = false;
            else {
                void* behavior = nullptr;
                bool query_directly = false;
                if (object->Ability_Interface != 0xff) {
                    const bool flag = engine::ability::Flag2a(engine::ability::Table_As<void>(), static_cast<U32>(ability)) != 0;
                    query_directly = flag || object->Team == 0xff;
                }
                if (query_directly) behavior = Query_Ability_Interface_YJ(object, 0x46);
                else if (Query_Ability_Interface_YJ(object, 0x16) && object->Members) {
                    auto* member = static_cast<Unit_YJ*>(Get_First_Node_Link(object->Members));
                    if (!member) return;
                    if (member->Ability_Interface != 0xff) behavior = Query_Ability_Interface_YJ(member, 0x46);
                }
                if (behavior && !Slot_Value_Nonpositive(behavior, ability)) {
                    Ability_Recharge_Fraction_Remaining(behavior, ability);
                    blocked = false;
                } else blocked = true;
            }
        }
        if (!all_enabled && blocked) break;
    }
    if (!found || (!all_enabled && !blocked)) {
        Play_Ability_Error_YJ();
        return;
    }
    // The command copies IDs synchronously. Keep the selection alive through
    // target callbacks and release its storage on every return path.
    foundation::OwnedTrivialVector<void*> objects;
    for (I32 i = 0; i < group.ActiveCount; ++i) {
        auto* object = static_cast<Unit_YJ*>(group.Vector[i]);
        if (!Has_Ability_Source_YJ(object, ability)) continue;
        void* effective_type;
        if (static_cast<U32>(Get_Usable_Unit_Ability_VX(self, object, &effective_type, 0)) == static_cast<U32>(source)) objects.Append(object);
    }
    if (!objects.ActiveCount) return;
    {
        auto* first = static_cast<Unit_YJ*>(objects.Vector[0]);
        if (!first) return;
        if (first->Team != 0xff && first->Members && first->Members->Count > 0) {
            first = static_cast<Unit_YJ*>(first->Members->Items[0]);
            if (!first) return;
        }
        const U32 primary = collision::Type_Behavior_Index(first->Type, 0);
        auto* type = static_cast<Ability_Type_YJ*>(Pointer_Vector_1ab0_At(first->Type, static_cast<I32>(static_cast<U32>(ability) != primary)));
        if (type) {
            void* sound = all_enabled ? type->Enable_Sound : type->Disable_Sound;
            if (sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, 0.0f, 0, 0);
        }
    }
    // Decode of the byte switch at 1403077fc and targets at 1403077f0.
    switch (ability) {
    case 5:
        if (!all_enabled && blocked) {
            const I32 mode = *engine::ui::Command_Bar_At<I32,0x140b2a07c>();
            if (mode == 3) Invoke_Ability_Target_YB(engine::ui::Command_Bar_At<void,0x140b27f60>(), ability, 4);
            else if (mode == 2) Invoke_Ability_Target_YB(engine::ui::Command_Bar_At<void,0x140b27f60>(), ability, 3);
            return;
        }
        if (!all_enabled) all_enabled = 1;
        break;
    case 30: case 31: case 34: case 37: case 41: case 55:
        if (!all_enabled && blocked) {
            Invoke_Selected_Ability_YJ(engine::ui::Command_Bar_At<void,0x140b27f60>(), ability, 0, 0, source);
            return;
        }
        if (!all_enabled) all_enabled = 1;
        break;
    default:
        if (!all_enabled && !blocked) all_enabled = 1;
        break;
    }
    auto* event = new SetUnitAbilityModeEventClass();
    event->Flag_24c = static_cast<U8>(all_enabled == 0);
    // The stack triple at rbp-11 has 12 initialized bytes before the vector
    // at rbp-1. The first pass's out pointer at rbp-19 and second pass's at
    // rbp-11 are single pointer locals, not addresses of the vector itself.
    float position[3] = {0.0f, 0.0f, 0.0f};
    const I32 owner = Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Initialize_Object_Command_BU(event, objects.Storage(), static_cast<U32>(ability), static_cast<U32>(owner), position, 1, 0x3fffff);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
}
REIMPL_REPLACE(0x140307190, leaf::Toggle_Selected_Ability_YJ);
} // namespace leaf
