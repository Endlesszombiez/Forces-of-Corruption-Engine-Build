#include "game/simulation/random_state.hpp"
#include "game/application/development_session.hpp"
#include "game/leaf/leaf_ar/flagged_registry_release.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/goal_system.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/modes/resources.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/packet_sender.hpp"
// Leaf ACC. Original function names unknown; layouts follow the assigned disassembly.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/leaf/leaf_acc/leaf_api_acc.hpp"
#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/root_class.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abt/leaf_api_abt.hpp"
#include "game/leaf/leaf_abu/leaf_api_abu.hpp"
#include "game/leaf/leaf_abw/leaf_api_abw.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Console state: the accesses in 14007d500 identify these fields.
struct Console_ACC {
    std::uint8_t Unknown00;
    std::uint8_t Visible;
    std::uint8_t Pad02[0x46];
    game_stl::WString Text;
    std::uint8_t Pad68[8];
    game_stl::WString* History;
    std::int32_t HistoryCount;
    std::uint32_t Unknown7c;
    std::int32_t HistoryIndex;
    std::uint8_t Cursor;
    std::uint8_t Pad85[0x43];
    std::uint8_t BrowsingHistory;
};
static_assert(offsetof(Console_ACC, Visible) == 1);
static_assert(offsetof(Console_ACC, Text) == 0x48);
static_assert(offsetof(Console_ACC, History) == 0x70);
static_assert(offsetof(Console_ACC, HistoryCount) == 0x78);
static_assert(offsetof(Console_ACC, HistoryIndex) == 0x80);
static_assert(offsetof(Console_ACC, Cursor) == 0x84);
static_assert(offsetof(Console_ACC, BrowsingHistory) == 0xc8);

bool Remove_Console_Cursor_ACC(Console_ACC* console) {
    if (!console->Cursor) return false;
    console->Cursor = 0;
    void* erased;
    auto* text = &console->Text;
    auto* data = text->Capacity >= 8 ? text->Pointer : text->Buffer;
    leaf::Erase_One_WChar_At(text, &erased, data + (text->Size - 1));
    return console->Cursor == 0;
}

// AIGoalSystemClass (RTTI at 1408bf568). Member boundaries follow the
// subobject destructor calls at 1406c7b8d..1406c7c79.
struct Goal_System_ACC {
    void* Vtable;
    std::uint8_t Pad08[0x30];
    std::uint8_t FirstReferences[0xa0];
    std::uint8_t SecondReferences[0xb8];
    std::uint8_t Budget[0x90];
    std::uint8_t FirstMap[0x40];
    std::uint8_t SecondMap[0x40];
    game_stl::Vector<void*> Goals;
};
static_assert(offsetof(Goal_System_ACC, Vtable) == 0);
static_assert(offsetof(Goal_System_ACC, FirstReferences) == 0x38);
static_assert(offsetof(Goal_System_ACC, SecondReferences) == 0xd8);
static_assert(offsetof(Goal_System_ACC, Budget) == 0x190);
static_assert(offsetof(Goal_System_ACC, FirstMap) == 0x220);
static_assert(offsetof(Goal_System_ACC, SecondMap) == 0x260);
static_assert(offsetof(Goal_System_ACC, Goals) == 0x2a0);
static_assert(sizeof(Goal_System_ACC) == 0x2b8);

// GUI event: code at +0, control name at +8 and chat text at +0x40.
struct Dialog_Event_ACC {
    std::int32_t Code;
    std::uint8_t Pad04[4];
    game_stl::String Name;
    std::uint8_t Pad28[0x18];
    game_stl::WString Text;
};
static_assert(offsetof(Dialog_Event_ACC, Code) == 0);
static_assert(offsetof(Dialog_Event_ACC, Name) == 8);
static_assert(offsetof(Dialog_Event_ACC, Text) == 0x40);

// PlayerClass: name and active human flags tested by 14009bd0e/14009bdd1.
struct Player_ACC {
    std::uint8_t Pad00[0x28];
    game_stl::WString Name;
    std::uint8_t Pad48[4];
    std::int32_t Id;
    std::uint8_t Pad50[0x12];
    std::uint8_t Human;
    std::uint8_t Pad63[0x11d];
    std::uint8_t Connected;
};
static_assert(offsetof(Player_ACC, Name) == 0x28);
static_assert(offsetof(Player_ACC, Id) == 0x4c);
static_assert(offsetof(Player_ACC, Human) == 0x62);
static_assert(offsetof(Player_ACC, Connected) == 0x180);
struct Connection_ACC { std::int32_t Kind; };
static_assert(offsetof(Connection_ACC, Kind) == 0);

std::int32_t Player_Count_ACC() {
    auto* list = ::players::Primary_Field<game_stl::Vector<void*>>();
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(list->Last) -
                                    reinterpret_cast<std::intptr_t>(list->First)) >> 3);
}
std::uint32_t Elapsed_Time_ACC() {
    return engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
}
void Construct_Dialog_Name_ACC(game_stl::String* name, const char* bytes, std::uint64_t length) {
    name->Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    name->Size = length;
    name->Capacity = 0x1f;
    std::memcpy(name->Pointer, bytes, length);
    name->Pointer[length] = 0;
}

// Intrusive object-list node (next +8; object's MultiLinkedListMember +0x18
// in the node's value). Keep the subobject adjustment explicit in its type.
struct Object_Link_ACC { std::uint8_t Prefix[0x18]; std::uint8_t Member; };
static_assert(offsetof(Object_Link_ACC, Member) == 0x18);
struct Object_Node_ACC {
    void* Unknown00;
    Object_Node_ACC* Next;
    std::uint8_t Pad10[8];
    std::uint8_t* ObjectMember;
};
static_assert(offsetof(Object_Node_ACC, Next) == 8);
static_assert(offsetof(Object_Node_ACC, ObjectMember) == 0x18);
struct Object_ACC {
    std::uint8_t Pad00[0x2a0];
    void* Model;
    std::uint8_t Pad2a8[0x8d];
    std::uint8_t SpawnBehavior;
};
static_assert(offsetof(Object_ACC, Model) == 0x2a0);
static_assert(offsetof(Object_ACC, SpawnBehavior) == 0x335);
void* Node_Object_ACC(Object_Node_ACC* node) {
    return node->ObjectMember ? reinterpret_cast<Object_Link_ACC*>(
        node->ObjectMember - offsetof(Object_Link_ACC, Member)) : nullptr;
}
struct Matrix_ACC { float Values[3][4]; };
static_assert(sizeof(Matrix_ACC) == 0x30);
struct Spawn_Result_ACC {
    std::uint8_t Pad00[0x40];
    std::uint64_t Pending;
    std::uint32_t Count;
};
static_assert(offsetof(Spawn_Result_ACC, Pending) == 0x40);
static_assert(offsetof(Spawn_Result_ACC, Count) == 0x48);
struct Pending_Spawn_ACC {
    std::int32_t Frame;
    std::uint8_t Pad04[4];
    void* Type;
    std::int32_t Owner;
    float Position[3];
    float Orientation[3];
    std::uint8_t Initialize;
    std::uint8_t Dead;
    std::uint8_t ClearPending;
    std::uint8_t Pad2f;
};
static_assert(sizeof(Pending_Spawn_ACC) == 0x30);
static_assert(offsetof(Pending_Spawn_ACC, Frame) == 0);
static_assert(offsetof(Pending_Spawn_ACC, Type) == 8);
static_assert(offsetof(Pending_Spawn_ACC, Owner) == 0x10);
static_assert(offsetof(Pending_Spawn_ACC, Position) == 0x14);
static_assert(offsetof(Pending_Spawn_ACC, Orientation) == 0x20);
static_assert(offsetof(Pending_Spawn_ACC, Initialize) == 0x2c);
static_assert(offsetof(Pending_Spawn_ACC, Dead) == 0x2d);
static_assert(offsetof(Pending_Spawn_ACC, ClearPending) == 0x2e);
struct Battle_ACC {
    std::uint32_t ObjectId;
    std::int32_t FirstOwner;
    std::int32_t SecondOwner;
    std::uint8_t Unknown0c[0x4c];
};
static_assert(sizeof(Battle_ACC) == 0x58);
static_assert(offsetof(Battle_ACC, ObjectId) == 0);
static_assert(offsetof(Battle_ACC, FirstOwner) == 4);
static_assert(offsetof(Battle_ACC, SecondOwner) == 8);
struct Registry_Mode_ACC {
    game::GameModeVTable* Vtable;
    std::uint8_t Pad08[0x90];
    std::uint8_t Active;
};
static_assert(offsetof(Registry_Mode_ACC, Vtable) == 0);
static_assert(offsetof(Registry_Mode_ACC, Active) == 0x98);
struct Registry_ACC {
    std::uint8_t Pad00[0x20];
    Registry_Mode_ACC* Mode;
    std::uint8_t Pad28[0xa8];
    std::uint8_t (*PlayerTrees)[0x38];
    void* Tree;
    std::uint8_t Pade0[0x10];
    Object_Node_ACC Objects;
    std::uint8_t Pad110[0x28];
    Object_Node_ACC Transforms;
    std::uint8_t Pad158[0x310];
    DynamicVectorClass<Battle_ACC> SpaceBattles;
    DynamicVectorClass<Battle_ACC> LandBattles;
    std::uint8_t Pad498[0x158];
    DynamicVectorClass<Pending_Spawn_ACC> PendingSpawns;
    std::uint8_t Pad608[0x10];
    std::int32_t BattleState;
};
static_assert(offsetof(Registry_ACC, Mode) == 0x20);
static_assert(offsetof(Registry_ACC, PlayerTrees) == 0xd0);
static_assert(offsetof(Registry_ACC, Tree) == 0xd8);
static_assert(offsetof(Registry_ACC, Objects) == 0xf0);
static_assert(offsetof(Registry_ACC, Transforms) == 0x138);
static_assert(offsetof(Registry_ACC, SpaceBattles) == 0x468);
static_assert(offsetof(Registry_ACC, LandBattles) == 0x480);
static_assert(offsetof(Registry_ACC, PendingSpawns) == 0x5f0);
static_assert(offsetof(Registry_ACC, BattleState) == 0x618);
struct Camera_State_ACC { std::uint8_t Pad00[0x44]; std::int32_t Kind; };
static_assert(offsetof(Camera_State_ACC, Kind) == 0x44);

bool Is_Special_Mode_ACC() {
    return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
}
std::int32_t Pending_Mode_Count_ACC() {
    auto* pending = audio::Speech_Field<game_stl::Vector<void*>,0x60>();
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(pending->Last) -
                                    reinterpret_cast<std::intptr_t>(pending->First)) >> 3);
}
void Finish_Battle_Selection_ACC(Registry_ACC* registry) {
    registry->BattleState = 3;
    leaf::Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(), 0);
    leaf::Clear_Battle_Selection_AAZ(engine::modes::Manager_Field<void,0x0>());
    if (*engine::modes::Manager_Field<std::uint8_t,0xf0>()) {
        registry->BattleState = -1;
        leaf::Begin_Ready_Battle_AAX(engine::modes::Manager_Field<void,0x0>());
    }
}

// signature from call site: 1402beb28, 1402beb3a, 1402beb4c,
// 1402bec14, 1402bec26, 1402bec38. No argument register is defined after
// the preceding call (RAX only holds the target); AL is tested afterwards.
bool Callback_Blocks_ACC(std::uintptr_t address) {
    return engine::ui::Game_Callback_Blocks(address);
}
void Release_Object_Vector_ACC(DynamicVectorClass<void*>* vector, bool reset) {
    engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);
    if (!vector->Vector) return;
    if (vector->IsAllocated) {
        // IAT: GetProcessHeap and HeapFree, confirmed against the PE imports.
        HANDLE heap = (*reimpl::at<HANDLE (WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL (WINAPI*)(HANDLE, DWORD, LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, vector->Vector);
    } else {
        game_stl::Game_Delete(vector->Vector, 0); // rule 8: delete ignores residual RDX.
    }
    if (reset) {
        vector->Vector = nullptr;
        vector->ActiveCount = 0;
        vector->VectorMax = 0;
    }
}
} // namespace

namespace leaf {

bool Handle_Console_Key_ACC(void* self, std::uint32_t key, std::int32_t state) {
    auto* console = static_cast<Console_ACC*>(self);
    if (!console->Visible) {
        if (key != 0xc0) return false;
        Set_Chat_Display_Visibility_CW(self, 1);
        return true;
    }
    if (key == 0x1b) {
        if (console->BrowsingHistory) {
            console->BrowsingHistory = 0;
            const bool cursor = Remove_Console_Cursor_ACC(console);
            console->Text.Size = 0;
            (console->Text.Capacity >= 8 ? console->Text.Pointer : console->Text.Buffer)[0] = 0;
            Set_Text_Cursor_UP(self, static_cast<std::uint8_t>(cursor));
            return true;
        }
    } else if (key != 0xc0) {
        if (key == 0x26) {
            if (!console->HistoryCount) return false;
            const bool cursor = Remove_Console_Cursor_ACC(console);
            Assign_Wide_String_TX(&console->Text, &console->History[console->HistoryIndex]);
            if (--console->HistoryIndex < 0) console->HistoryIndex = console->HistoryCount - 1;
            Set_Text_Cursor_UP(self, static_cast<std::uint8_t>(cursor));
            console->BrowsingHistory = 1;
            return true;
        }
        if (key == 0x28) {
            if (!console->HistoryCount) return false;
            if (++console->HistoryIndex >= console->HistoryCount) console->HistoryIndex = 0;
            const bool cursor = Remove_Console_Cursor_ACC(console);
            Assign_Wide_String_TX(&console->Text, &console->History[console->HistoryIndex]);
            console->BrowsingHistory = 1;
            Set_Text_Cursor_UP(self, static_cast<std::uint8_t>(cursor));
            return true;
        }
        const auto character = static_cast<std::int8_t>(Translate_Key_PN(key, state));
        return Handle_Console_Character_ABU(self, static_cast<std::int16_t>(character));
    }
    Set_Chat_Display_Visibility_CW(self, 0);
    return true;
}
REIMPL_REPLACE(0x14007d500, leaf::Handle_Console_Key_ACC);

void* Delete_AI_Goal_System_ACC(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Goal_System(self,flags);
}
REIMPL_REPLACE(0x1406c7b60, leaf::Delete_AI_Goal_System_ACC);

// Rule 15: both paths have only residual RAX; the tail target is void.
// Installed as the confirmation callback by 140066c7f (140066980).
void Reload_Object_Types_On_Accept_ACC(std::int32_t result) {
    if (result == 1) Reload_Changed_Object_Types_ABW(foundation::Type_Directory_Field<void,0x0>());
}
REIMPL_REPLACE(0x140065ca0, leaf::Reload_Object_Types_On_Accept_ACC);

// Rule 15: this dialog callback (installed at 14009ae73) has no deliberate
// return value on any path. All three indirect calls are timeGetTime imports.
void Handle_Disconnect_Dialog_ACC(void* argument) {
    if (!engine::ui::Dialog_Activity().Disconnect) return;
    auto* event = static_cast<Dialog_Event_ACC*>(argument);
    void* players = ::players::Primary_Field<void>();
    if (event->Code == 1) {
        if (event->Name.Size == 0x14 &&
            std::memcmp(event->Name.c_str(), "IDC_QUIT_GAME_BUTTON", 0x14) == 0) {
            Mark_Player_Quit_And_Queue_CC(Current_Pointer_Field_4C(players));
            Process_Leaving_Players_ABX(0);
            reimpl::original<void (*)()>(0x14009b9f0)();
        }
        // Each comparison reloads the event's string after the preceding call.
        // The original compares all 0x17 bytes of each kick control name.
        for (std::int32_t slot = 0; slot < 8; ++slot) {
            if (event->Name.Size == 0x17 && std::memcmp(event->Name.c_str(),
                reimpl::at<const char>(0x140805a30 + 0x18 * static_cast<std::uintptr_t>(slot)), 0x17) == 0) {
                reimpl::original<void (*)(std::int32_t)>(0x14009c760)(slot);
            }
        }
        return;
    }
    if (event->Code == 6) {
        if (event->Name.Size != 0x18 ||
            std::memcmp(event->Name.c_str(), "IDC_DISCONNECT_CHAT_EDIT", 0x18) != 0 ||
            event->Text.Size == 0) return;
        void* chat = game_stl::Game_New(0x50);
        if (chat) chat = reimpl::original<void* (*)(void*)>(0x14044d1d0)(chat);
        Assign_Name_And_Set_Flag(chat, &event->Text, 0);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), chat);
        game_stl::WString empty;
        empty.Pointer = nullptr;
        empty.Size = 0;
        empty.Capacity = 7;
        Assign_Wide_Text_TC(&empty, L"", 0);
        game_stl::String name;
        Construct_Dialog_Name_ACC(&name, "IDC_DISCONNECT_CHAT_EDIT", 0x18);
        Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a112c0), &name, &empty);
        game_stl::Tidy(&name);
        game_stl::Tidy(&empty);
        Construct_Dialog_Name_ACC(&name, "IDC_DISCONNECT_CHAT_EDIT", 0x18);
        Select_Named_Gadget_PC(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a112c0), &name, 1);
        game_stl::Tidy(&name);
        Construct_Dialog_Name_ACC(&name, "GUI_Common_Chat_Send", 0x14);
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &name, 0.0f, 0, 0);
        game_stl::Tidy(&name);
        return;
    }
    if (event->Code != 12) return;
    if (Elapsed_Time_ACC() - *reimpl::at<std::uint32_t>(0x140a61e78) > 500) {
        Update_Connection_Quality_TX();
        *reimpl::at<std::uint32_t>(0x140a61e78) = Elapsed_Time_ACC();
    }
    if (*reimpl::at<std::uint32_t>(0x140a61e88) &&
        Elapsed_Time_ACC() - *reimpl::at<std::uint32_t>(0x140a61e88) > 3000) {
        Set_Disconnect_Kick_Buttons_CW(1);
        game_stl::String name;
        Construct_Dialog_Name_ACC(&name, "IDC_QUIT_GAME_BUTTON", 0x14);
        Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a112c0),
                                reinterpret_cast<const std::string*>(&name));
        game_stl::Tidy(&name);
        *reimpl::at<std::uint32_t>(0x140a61e88) = 0;
    }
    for (std::int32_t i = 0; i < Player_Count_ACC(); ++i) {
        auto* player = static_cast<Player_ACC*>(collision::Find_Owner_By_Index(players, i));
        if (player->Human && player->Connected) {
            const auto votes = reimpl::original<std::int32_t (*)(void*, std::int32_t, std::int32_t)>(0x140490750)(
                engine::modes::Global_Dialog_Votes(), 3, player->Id);
            if (votes >= Count_Flagged62_And_180(players) - 1) {
                Debug_Printf("Kicking player %ls from the game due to voting\012", player->Name.c_str());
                Mark_Player_Quit_And_Queue_CC(i);
                Process_Leaving_Players_ABX(0);
                reimpl::original<void (*)()>(0x14009b9f0)();
                break;
            }
        }
    }
    for (std::int32_t i = 0; i < Player_Count_ACC(); ++i) {
        auto* player = static_cast<Player_ACC*>(collision::Find_Owner_By_Index(players, i));
        if (!player->Human || !player->Connected || player == Current_Pointer(players)) continue;
        auto* connection = net::Manager_By_Id<Connection_ACC>(
            net::Primary_Connections(), i);
        if (connection && (net::Connection_Timed_Out(connection) || connection->Kind == 7)) {
            Mark_Player_Quit_And_Queue_CC(i);
            Process_Leaving_Players_ABX(0);
            if (engine::ui::Dialog_Activity().Disconnect) {
                auto*& slots = *reimpl::at<void*>(0x140a61e80);
                if (slots) {
                    game_stl::Game_Delete(slots, 0); // rule 8: residual RDX ignored.
                    slots = nullptr;
                }
                Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a112c0), 1);
                *reimpl::at<std::int32_t>(0x140a112c0) = -1;
                engine::ui::Dialog_Activity().Disconnect = 0;
                net::Packet_Trace_Flag() = 0;
            }
        }
    }
}
REIMPL_REPLACE(0x14009bba0, leaf::Handle_Disconnect_Dialog_ACC);

// Rule 15: early exits and the final void callee leave only residual RAX.
void Update_Object_Registry_ACC(void* self, std::uint32_t frame) {
    engine::simulation::Work_Profile::Span service_time(engine::simulation::Work_Profile::Registry);
    auto* registry = static_cast<Registry_ACC*>(self);
    if (registry->Tree) Log_Tree_Cull_UK(registry->Tree);
    for (std::int32_t i = 0; i < ::players::kPlayerCapacity; ++i)
        Log_Tree_Cull_UK(registry->PlayerTrees[i]);
    auto* mode = registry->Mode;
    if (!mode || !mode->Active) return;
    auto* node = registry->Objects.Next;
    // GameModeClass slot 28, Get_Sub_Mode_Type. Implementations 14017d070,
    // 14018ceb0 and 14018cec0 return EAX and read no additional arguments.
    bool animation_only = mode->Vtable->Get_Sub_Mode_Type(reinterpret_cast<game::GameModeClass*>(mode)) == game::SubGameModeType::Galactic &&
                          *engine::modes::Manager_Field<std::int32_t,0x2c>() > 0;
    if ((*engine::modes::Manager_Field<std::uint8_t,0xf0>() || Pending_Mode_Count_ACC() != 0) &&
        !Is_Special_Mode_ACC() && Has_Current_Owner_Record_BZ(self)) animation_only = true;
    if (!animation_only || *engine::config::Game_Constants_Field<std::uint8_t,0x11e6c>()) {
        for (; node != &registry->Objects; node = node->Next) {
            auto* object = Node_Object_ACC(node);
            if (!engine::simulation::random_observer) {
                Update_Game_Object_ABT(object, frame, static_cast<std::uint8_t>(animation_only));
                continue;
            }
            // Record the current updater by ID only. Nested calls may update
            // another registry and object lifetimes can end during the call.
            struct Scope {
                std::uint32_t previous = engine::simulation::updating_object;
                ~Scope() { engine::simulation::updating_object = previous; }
            } scope;
            engine::simulation::updating_object = object ?
                *reinterpret_cast<const std::uint32_t*>(static_cast<const char*>(object)+0x50) : 0xffffffffu;
            Update_Game_Object_ABT(object, frame, static_cast<std::uint8_t>(animation_only));
        }
    }
    mode = registry->Mode;
    if (mode->Vtable->Get_Sub_Mode_Type(reinterpret_cast<game::GameModeClass*>(mode)) == game::SubGameModeType::Galactic &&
        *engine::modes::Manager_Field<std::int32_t,0x2c>() <= 0) {
        for (node = registry->Objects.Next; node != &registry->Objects; node = node->Next) {
            auto* object = static_cast<Object_ACC*>(Node_Object_ACC(node));
            if (!object || object->SpawnBehavior == 0xff) continue;
            // GameObjectClass / IRootClass slot 2, Get_Interface (140395ac0).
            if (void* behavior = reinterpret_cast<IRootClass*>(object)->Get_Interface(3))
                Process_Pending_Spawns_AAS(behavior);
        }
    }
    {
        engine::simulation::Work_Profile::Span transform_time(engine::simulation::Work_Profile::Transforms);
        for (node = registry->Transforms.Next; node != &registry->Transforms; node = node->Next)
            Update_Object_Transform_XK(Node_Object_ACC(node), 0);
    }
    const auto current_frame = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    for (std::int32_t i = registry->PendingSpawns.ActiveCount - 1; i >= 0; --i) {
        auto* spawn = &registry->PendingSpawns.Vector[i];
        if (spawn->Frame > current_frame) continue;
        auto* object = Create_Object_ZI(self, spawn->Type, spawn->Owner, spawn->Position,
                                       spawn->Orientation, spawn->Initialize, spawn->Dead);
        if (spawn->ClearPending == 1) {
            // GameObjectClass / IRootClass slot 2, Get_Interface (140395ac0).
            auto* behavior = static_cast<Spawn_Result_ACC*>(reinterpret_cast<IRootClass*>(object)->Get_Interface(0x19));
            if (behavior) { behavior->Pending = 0; behavior->Count = 0; }
        }
        if (i < registry->PendingSpawns.ActiveCount) {
            Move_Records48_LR(&registry->PendingSpawns, i, i + 1, registry->PendingSpawns.ActiveCount - i - 1);
            --registry->PendingSpawns.ActiveCount;
        }
    }
    void* selected = nullptr;
    if (registry->SpaceBattles.ActiveCount > 0)
        selected = collision::Find_Object_By_Id(self, registry->SpaceBattles.Vector[0].ObjectId);
    else if (registry->LandBattles.ActiveCount > 0)
        selected = collision::Find_Object_By_Id(self, registry->LandBattles.Vector[0].ObjectId);
    auto state = registry->BattleState;
    bool check_target = false;
    if (state == 1) {
        if (*engine::modes::Manager_Field<std::uint8_t,0xf0>()) {
            void* object = collision::Find_Object_By_Id(self, *engine::modes::Manager_Field<std::uint32_t,0xfc>());
            if (object) selected = object;
        }
        if (selected) {
            void* model = static_cast<Object_ACC*>(selected)->Model;
            // signature from call site 1402be955: RCX model; RAX is only
            // the vtable scratch; no other arguments defined after lookup.
            using Get_Matrix_ACC = const Matrix_ACC* (*)(void*);
            const auto* matrix = (*static_cast<Get_Matrix_ACC**>(model))[7](model);
            float position[3] = {matrix->Values[0][3], matrix->Values[1][3], matrix->Values[2][3]};
            Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0), position);
            Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(), selected, 0);
            registry->BattleState = 2;
            check_target = true;
        } else {
            Finish_Battle_Selection_ACC(registry);
            state = registry->BattleState;
        }
    }
    if ((check_target || state == 2) && !*engine::tutorial::Field<std::uint8_t>(0x70))
        Finish_Battle_Selection_ACC(registry);
    bool local_battle = false;
    if (!Is_Special_Mode_ACC() && (*engine::modes::Manager_Field<std::uint8_t,0xf0>() || Pending_Mode_Count_ACC() != 0)) {
        const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        const auto space_count = registry->SpaceBattles.ActiveCount;
        for (std::int32_t i = 0; i < space_count; ++i) {
            const auto& battle = registry->SpaceBattles.Vector[i];
            if (battle.SecondOwner == player || battle.FirstOwner == player) { local_battle = true; break; }
        }
        if (!local_battle) {
            const auto land_count = registry->LandBattles.ActiveCount;
            for (std::int32_t i = 0; i < land_count; ++i) {
                const auto& battle = registry->LandBattles.Vector[i];
                if (battle.SecondOwner == player || battle.FirstOwner == player) { local_battle = true; break; }
            }
        }
    }
    DynamicVectorClass<void*> first, second;
    engine::modes::Install_Vector_Table(&first,engine::modes::Vector_Kind::Object_Pointers);
    first.Vector = nullptr; first.ActiveCount = 0; first.VectorMax = 0; first.IsAllocated = 0;
    engine::modes::Install_Vector_Table(&second,engine::modes::Vector_Kind::Object_Pointers);
    second.Vector = nullptr; second.ActiveCount = 0; second.VectorMax = 0; second.IsAllocated = 0;
    // The background yard probe can encounter a local defense while
    // waiting for income. Observe the gate without polling UI callbacks twice.
    if (registry->SpaceBattles.ActiveCount > 0) {
        static const bool trace = engine::development::Background() &&
            engine::development::Environment("EAW_FORK_DEFEND_YARD") == "1" &&
            engine::development::Environment("EAW_FORK_DEFEND_PAIR") == "1";
        if (trace) {
            const auto count = registry->SpaceBattles.ActiveCount;
            const auto& head = registry->SpaceBattles.Vector[0];
            const auto& tail = registry->SpaceBattles.Vector[count-1];
            std::fprintf(stderr, "Fork orbital queue: frame=%u count=%d state=%d pause=%d deferred=%u speech=%d local_wait=%u "
                         "head=%u,%d,%d tail=%u,%d,%d\n", frame, count, registry->BattleState,
                         *engine::modes::Manager_Field<std::int32_t,0x2c>(),
                         unsigned(*engine::modes::Manager_Field<std::uint8_t,0xf0>()), Pending_Mode_Count_ACC(),
                         unsigned(local_battle), head.ObjectId, head.FirstOwner, head.SecondOwner,
                         tail.ObjectId, tail.FirstOwner, tail.SecondOwner);
        }
    }
    if (Split_Pending_Owner_Objects_KX(self, &first, &second) &&
        !Callback_Blocks_ACC(0x140b15618) && !Callback_Blocks_ACC(0x140b15640) && !Callback_Blocks_ACC(0x140b15650) &&
        ((engine::graphics::Galactic_Camera<Camera_State_ACC>())->Kind != 1 || Is_Special_Mode_ACC()) && !local_battle)
        Process_Space_Battle_ABE(self, &first, &second);
    Release_Object_Vector_ACC(&first, true);
    Release_Object_Vector_ACC(&second, false);
    if (registry->LandBattles.ActiveCount != 0 && !Callback_Blocks_ACC(0x140b155f8) &&
        !Callback_Blocks_ACC(0x140b15640) && !Callback_Blocks_ACC(0x140b15650) && !local_battle)
        Service_Pending_Invasion_ABD(self);
    leaf::Release_Flagged_Registry_Items_AR(self);
}
REIMPL_REPLACE(0x1402be640, leaf::Update_Object_Registry_ACC);
} // namespace leaf
