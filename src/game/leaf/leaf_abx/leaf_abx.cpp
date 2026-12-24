#include "game/simulation/sync_warning.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/modes/victory_state.hpp"
#include "game/players/deferred_players.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/ui/notifications.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/foundation/type_database_startup.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/storage.hpp"
#include "game/application/startup_settings.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/localization/database.hpp"
// Leaf group abx. Original names are unknown; names describe the recovered work.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
#define FIELD_ABX(T, F, O) static_assert(offsetof(T, F) == O)

// The XML cursor is allocated as 0x58 bytes at 140408863.
struct Xml_Cursor_ABX {
    void* Current;
    void* Root;
    game_stl::String Filename;
    void* Buffer;
    std::uint8_t Pad38[0x20];
};
FIELD_ABX(Xml_Cursor_ABX, Current, 0);
FIELD_ABX(Xml_Cursor_ABX, Root, 8);
FIELD_ABX(Xml_Cursor_ABX, Filename, 0x10);
FIELD_ABX(Xml_Cursor_ABX, Buffer, 0x30);
static_assert(sizeof(Xml_Cursor_ABX) == 0x58);

// GameObjectTypeClass fields read by 140408830's retry and script passes.
struct Object_Type_ABX {
    std::uint8_t Pad00[0x68];
    std::uint8_t Parsed;
    std::uint8_t Pad69[0xf7];
    game_stl::String Filename;
    std::uint8_t Pad180[0x1958];
    game_stl::String Script;
};
FIELD_ABX(Object_Type_ABX, Parsed, 0x68);
FIELD_ABX(Object_Type_ABX, Filename, 0x160);
FIELD_ABX(Object_Type_ABX, Script, 0x1ad8);

struct Filename_Node_ABX {
    Filename_Node_ABX* Next;
    Filename_Node_ABX* Prev;
    game_stl::String Filename;
};
FIELD_ABX(Filename_Node_ABX, Next, 0);
FIELD_ABX(Filename_Node_ABX, Prev, 8);
FIELD_ABX(Filename_Node_ABX, Filename, 0x10);
static_assert(sizeof(Filename_Node_ABX) == 0x30);
struct Filename_List_ABX { Filename_Node_ABX* Head; U64 Size; };
FIELD_ABX(Filename_List_ABX, Head, 0);
FIELD_ABX(Filename_List_ABX, Size, 8);
struct Script_File_ABX {
    game_stl::String Filename;
    U64 Timestamp;
    Object_Type_ABX* Type;
};
FIELD_ABX(Script_File_ABX, Filename, 0);
FIELD_ABX(Script_File_ABX, Timestamp, 0x20);
FIELD_ABX(Script_File_ABX, Type, 0x28);
static_assert(sizeof(Script_File_ABX) == 0x30);
struct Object_Database_ABX {
    CRITICAL_SECTION Lock;
    DynamicVectorClass<Object_Type_ABX*> Types;
    std::uint8_t Pad40[0x10];
    Filename_List_ABX Filenames;
    DynamicVectorClass<U64> Timestamps;
    game_stl::Vector<Script_File_ABX> Scripts;
    std::uint8_t Pad90[0x20];
    U32 Pending;
};
FIELD_ABX(Object_Database_ABX, Lock, 0);
FIELD_ABX(Object_Database_ABX, Types, 0x28);
FIELD_ABX(Object_Database_ABX, Filenames, 0x50);
FIELD_ABX(Object_Database_ABX, Timestamps, 0x60);
FIELD_ABX(Object_Database_ABX, Scripts, 0x78);
FIELD_ABX(Object_Database_ABX, Pending, 0xb0);

// PlayerClass name used by the departure notification.
struct Leaving_Player_ABX { std::uint8_t Pad00[0x28]; game_stl::WString Name; };
FIELD_ABX(Leaving_Player_ABX, Name, 0x28);

// Console state, from the inlined constructor in 14007e570 and 14007dca0.
// History uses DynamicVectorClass<wstring>, RTTI vtable 1407ff8e0.
struct Console_ABX {
    std::uint16_t OpenFlags;
    std::uint8_t Pad02[6];
    void* Font;
    std::uint8_t FontReady;
    std::uint8_t Pad11[7];
    game_stl::Vector<void*> Variables;
    game_stl::Vector<void*> Commands;
    game_stl::WString Input;
    DynamicVectorClass<game_stl::WString> History;
    I32 HistoryPosition;
    std::uint8_t Editing;
    std::uint8_t Pad85[7];
    I32 LastTick;
    I32 Cursor;
    I32 Columns;
    I32 Rows;
    std::uint8_t Pad9c[4];
    game_stl::Vector<void*> Lines;
    std::uint8_t Padb8[8];
    void* Background;
    std::uint8_t CursorVisible;
    std::uint8_t Padc9[7];
};
FIELD_ABX(Console_ABX, OpenFlags, 0);
FIELD_ABX(Console_ABX, Font, 8);
FIELD_ABX(Console_ABX, FontReady, 0x10);
FIELD_ABX(Console_ABX, Variables, 0x18);
FIELD_ABX(Console_ABX, Commands, 0x30);
FIELD_ABX(Console_ABX, Input, 0x48);
FIELD_ABX(Console_ABX, History, 0x68);
FIELD_ABX(Console_ABX, HistoryPosition, 0x80);
FIELD_ABX(Console_ABX, Editing, 0x84);
FIELD_ABX(Console_ABX, LastTick, 0x8c);
FIELD_ABX(Console_ABX, Cursor, 0x90);
FIELD_ABX(Console_ABX, Columns, 0x94);
FIELD_ABX(Console_ABX, Rows, 0x98);
FIELD_ABX(Console_ABX, Lines, 0xa0);
FIELD_ABX(Console_ABX, Background, 0xc0);
FIELD_ABX(Console_ABX, CursorVisible, 0xc8);
static_assert(sizeof(Console_ABX) == 0xd0);

struct Goal_Storage_ABX {
    foundation::HashMapLayout<U64, void*> First;
    foundation::HashMapLayout<U64, void*> Second;
    std::uint8_t Pad80[8];
    game_stl::Vector<void*> References;
};
FIELD_ABX(Goal_Storage_ABX, First, 0);
FIELD_ABX(Goal_Storage_ABX, Second, 0x40);
FIELD_ABX(Goal_Storage_ABX, References, 0x88);

game_stl::String Empty_String_ABX() {
    game_stl::String value;
    value.Pointer = nullptr;
    value.Size = 0;
    value.Capacity = 15;
    return value;
}
game_stl::WString Empty_WString_ABX() {
    game_stl::WString value;
    value.Pointer = nullptr;
    value.Size = 0;
    value.Capacity = 7;
    return value;
}
void Destroy_Cursor_ABX(Xml_Cursor_ABX* cursor) {
    if (!cursor) return;
    if (cursor->Root) leaf::Delete_XML_Node_VN(cursor->Root, 1);
    if (cursor->Buffer) game_stl::Game_Delete(cursor->Buffer, 0); // Rule 8: size ignored.
    game_stl::Tidy(&cursor->Filename);
    game_stl::Game_Delete(cursor, 0x58);
}
void Append_Path_ABX(char* target, const char* source) {
    while (*target) ++target;
    char value;
    do { value = *source++; *target++ = value; } while (value);
}
} // namespace

namespace leaf {
std::uint32_t Read_Parse_Game_Object_Databases_ABX(void* self,const char* filename){return foundation::Load_Type_Databases(*static_cast<foundation::Type_Directory_Storage*>(self),filename)?1:0;}
REIMPL_REPLACE(0x140408830, leaf::Read_Parse_Game_Object_Databases_ABX);

// Rule 15: all exits leave only a comparison/cleanup temporary in RAX.
void Process_Leaving_Players_ABX(std::uint8_t show_menu) {
    auto* pending = &::players::Deferred_Players();
    auto* players = ::players::Primary_Field<void>();
    auto* modes = engine::modes::Manager_Field<void,0x0>();
    if (!leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(modes))) {
        const auto player_id = Current_Pointer_Field_4C(players);
        ::players::Append_Deferred_Player(player_id);
    }
    const auto suppress_summary = *engine::modes::Manager_Field<std::uint8_t,0x1e4>();
    for (I32 index = 0; index < pending->ActiveCount; ++index) {
        const auto player_id = pending->Vector[index];
        bool terminate = player_id == Current_Pointer_Field_4C(players);
        auto* player = static_cast<Leaving_Player_ABX*>(collision::Find_Owner_By_Index(players, player_id));
        auto message = Empty_WString_ABX();
        if (player) {
            if (static_cast<std::uint8_t>(Deactivate_Player_AAL(players, player, 1))) {
                // Rule 9: the extra integer positions are don't-care pass-throughs
                // following Deactivate_Player; no volatile result is an argument.
                Destroy_Player_Assets_ABA(player, 0, 0, 0);
            }
            if (player != Current_Pointer(players)) {
                if (&message != &player->Name)
                    Assign_Wide_Text_TC(&message, player->Name.c_str(), player->Name.Size);
                Append_WString_ST(&message, L" ", 1);
                auto* localized = static_cast<game_stl::WString*>(
                    Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_PLAYER_LEFT_GAME"));
                Append_WString_ST(&message, localized->c_str(), localized->Size);
                float color[4];
                Copy_Float4(color, static_cast<const float*>(Lookup_Owner_Table_Element_SE(player)));
                Append_Notification_XS(engine::ui::Notifications(engine::ui::Notification_Kind::Chat), &message, color, nullptr, 0, 0);
                tiny::Do_Nothing(); // 1401f9440, the folded Float4 destructor.
            }
        }
        const auto active = Count_Active_Players_BT(players);
        terminate = terminate || active <= 1;
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        if (mode) {
            // Signature from call site 14005f8c7: RCX is the mode, EAX is
            // tested; RDX/R8/R9 are volatile after Count_Active_Players.
            using Get_Mode_Kind = I32 (*)(void*);
            auto get_kind = (*static_cast<Get_Mode_Kind**>(mode))[0xe0 / 8];
            if (get_kind(mode) == 0) {
                if (leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(modes)) && !suppress_summary)
                    if (auto* result = engine::modes::Pending_Campaign_Result())
                        Show_Campaign_Score_ABA(result, 1);
                terminate = true;
            }
        }
        bool tactical = leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(modes));
        if (!tactical && Is_Unblocked_Tactical_Owner_NA(modes))
            tactical = leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(modes));
        I32 previous_kind;
        if (tactical && (terminate || Count_Active_Players_BT(players) <= 1)) {
            if (!suppress_summary) Open_Battle_Summary_ABH(*engine::modes::Manager_Field<void*,0x38>(), 1);
            previous_kind = *engine::modes::Manager_Field<I32,0x18>();
        } else {
            previous_kind = *engine::modes::Manager_Field<I32,0x18>();
            if (!terminate) {
                game_stl::Tidy(&message);
                continue;
            }
        }
        if (*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)) {
            Write_Demo_Recording_TO(events::Scheduled_Field<void,0x0>(), *engine::simulation::Synchronizer_Field<U32,0x0>(), engine::application::Startup_Field<void >(&engine::application::Startup().Recording_Path));
            *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled) = 0;
        }
        Reset_Pause_State_After_Load();
        Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
        engine::ui::Clear_Targeting_HUD_Lines(engine::ui::HUD_Field<void,0x0>());
        Clear_All_Game_Modes_WP(modes);
        Reset_Players_And_Colors_AAP(players, 0);
        ::players::Required_Players() = 0;
        Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
        Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Chat));
        Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Status));
        Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
        engine::simulation::Sync_Warning_Shown() = 0;
        Clear_Global_Identity_Map_KI();
        Execute_Console_Command_ABS(engine::console::Get(), "players 0");
        // These two functions ignore their original RCX values; no arguments read.
        audio::Reset_Speech_Conversation();
        audio::Cancel_SFX_Conversation();
        Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(), 1);
        Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
        Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());
        Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
        if (!engine::ui::Dialog_Activity().Battle_End &&
            !engine::ui::Menu_Dialogs().Campaign_Score &&
            !engine::ui::Menu_Dialogs().Main_Campaign) {
            if (engine::ui::Menu_Dialogs().Lan_Lobby) reimpl::original<void (*)()>(0x1400b1c00)();
            engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
            if (previous_kind == 1 && !suppress_summary) {
                Initialize_Lan_Lobby_WE();
                if (message.Size) {
                    auto right = Empty_WString_ABX();
                    Assign_Wide_Text_TC(&right, L"", 0);
                    auto center = Empty_WString_ABX();
                    Assign_Wide_Text_TC(&center, L"", 0);
                    auto left = Empty_WString_ABX();
                    Assign_Wide_Text_TC(&left, L"TEXT_BUTTON_OK", 14);
                    auto caption = Empty_WString_ABX();
                    Assign_Wide_Text_TC(&caption, L"", 0);
                    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x140065c90)),
                        &caption, &left, &center, &right, &message, nullptr, nullptr, nullptr, 1);
                    game_stl::Tidy(&caption);
                    game_stl::Tidy(&left);
                    game_stl::Tidy(&center);
                    game_stl::Tidy(&right);
                }
            } else if (!*engine::tutorial::Field<void*>(0x80) && show_menu == 1) {
                Show_Main_Menu_AAY();
            }
        }
        game_stl::Tidy(&message);
        ::players::Reset_Deferred_Players();
        return;
    }
    ::players::Reset_Deferred_Players();
}
REIMPL_REPLACE(0x14005f6b0, leaf::Process_Leaving_Players_ABX);

// Callback installed at 14007d36e in the console-command callback global.
std::uint32_t Execute_Lazy_Console_Command_ABX(const char* text) {
    return Execute_Console_Command_ABS(engine::console::Get(), text);
}
REIMPL_REPLACE(0x14007e570, leaf::Execute_Lazy_Console_Command_ABX);

// Rule 15: destructor returns only the final void hash destructor's residual RAX.
void Destroy_Goal_Reference_Storage_ABX(void* self) {
    auto* storage = static_cast<Goal_Storage_ABX*>(self);
    Clear_Goal_Reference_Maps_ABR(self);
    Tidy_Reference_Vector_MC(&storage->References);
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&storage->Second));
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&storage->First));
}
REIMPL_REPLACE(0x140721450, leaf::Destroy_Goal_Reference_Storage_ABX);
} // namespace leaf
