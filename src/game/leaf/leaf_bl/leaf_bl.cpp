#include "game/ui/campaign_score.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_identity.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/lifecycle.hpp"
// Original names unknown. These partial views name only fields used here.
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include <cstddef>
#include <cstring>
#include <string>
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace leaf {
namespace {
struct Steam_Callback_Owner {
    std::uint8_t Padding_0[0x10];
    void* Session;
};
static_assert(offsetof(Steam_Callback_Owner, Session) == 0x10);
struct Selection_Owner {
    std::uint8_t Padding_0[0x40];
    DynamicVectorClass<void*> Selected_Objects;
};
static_assert(offsetof(Selection_Owner, Selected_Objects) == 0x40);
static_assert(offsetof(DynamicVectorClass<void*>, ActiveCount) == 0x10);
struct Pending_Game_Object_Owner {
    std::uint8_t Padding_0[0x890];
    void* Pending_Object;
};
static_assert(offsetof(Pending_Game_Object_Owner, Pending_Object) == 0x890);

struct Enabled_Entry {
    std::int32_t Id;
    std::uint8_t Padding_4[0x6c - 4];
    std::uint8_t Enabled;
    std::uint8_t Padding_6d[3];
};
static_assert(offsetof(Enabled_Entry, Id) == 0);
static_assert(offsetof(Enabled_Entry, Enabled) == 0x6c);
static_assert(sizeof(Enabled_Entry) == 0x70);
struct Enabled_Entry_Owner {
    std::uint8_t Padding_0[8];
    Enabled_Entry* Entries;
    std::int32_t Count;
};
static_assert(offsetof(Enabled_Entry_Owner, Entries) == 8);
static_assert(offsetof(Enabled_Entry_Owner, Count) == 0x10);
struct Connection_Settings {
    std::uint32_t Words_0[4];
    std::uint32_t Words_10[4];
    std::uint32_t Word_20;
};
static_assert(offsetof(Connection_Settings, Words_10) == 0x10);
static_assert(offsetof(Connection_Settings, Word_20) == 0x20);
static_assert(sizeof(Connection_Settings) == 0x24);
struct Connection_Settings_Owner {
    std::uint8_t Padding_0[0x230];
    Connection_Settings Settings;
    std::uint8_t Padding_254[0x344 - 0x254];
    std::uint8_t Enabled;
};
static_assert(offsetof(Connection_Settings_Owner, Settings) == 0x230);
static_assert(offsetof(Connection_Settings_Owner, Enabled) == 0x344);
struct Game_Mode_View {
    std::uint8_t Padding_0[0xc];
    std::int32_t Kind;
};
static_assert(offsetof(Game_Mode_View, Kind) == 0xc);
struct Pause_State {
    std::uint8_t Paused;
    std::uint8_t Padding_1[4];
    std::uint8_t Pause_Pending;
};
static_assert(offsetof(Pause_State, Paused) == 0);
static_assert(offsetof(Pause_State, Pause_Pending) == 5);
void Clear_Pause_State() {
    auto* state = engine::simulation::Synchronizer_Field<Pause_State,0xb0b0>();
    if (state->Paused == 1) {
        state->Paused = 0;
        state->Pause_Pending = 0;
    }
}
void Release_Dialog_Registration(std::uintptr_t active_address, std::uintptr_t id_address) {
    auto* active=active_address==0x140a61e90?&engine::ui::Droid_Log().Active:reimpl::at<std::uint8_t>(active_address);
    auto* id=id_address==0x140a113b8?&engine::ui::Droid_Log().Dialog:reimpl::at<std::int32_t>(id_address);
    if (*active == 0) return;
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *id, true);
    *id = -1;
    *active = 0;
    if ((*engine::modes::Manager_Field<Game_Mode_View*,0x38>())->Kind == 0) Clear_Pause_State();
}
} // namespace

bool Destroy_Pending_Game_Object(void* object) {
    auto* self = static_cast<Pending_Game_Object_Owner*>(object);
    if (self->Pending_Object == nullptr) return false;
    leaf::Destroy_Object_ZI(self->Pending_Object, true);
    self->Pending_Object = nullptr;
    return true;
}
REIMPL_REPLACE(0x1400403f0, Destroy_Pending_Game_Object);

std::uint32_t Find_Enabled_Entry_Ordinal(void* object, std::int32_t id) {
    auto* self = static_cast<Enabled_Entry_Owner*>(object);
    std::uint32_t ordinal = 0;
    for (std::int32_t i = 0; i < self->Count; ++i) {
        if (self->Entries[i].Enabled != 0) {
            if (self->Entries[i].Id == id) return ordinal;
            ++ordinal;
        }
    }
    return 0xffffffffu;
}
REIMPL_REPLACE(0x140055650, Find_Enabled_Entry_Ordinal);

std::uint64_t Validate_Steam_Id(void*, const std::uint64_t* id) {
    return engine::steam::Valid_Steam_Id(*id)?*id:0;
}
REIMPL_REPLACE(0x14006be20, Validate_Steam_Id);

void Close_Data_Chart_Stats_Dialog() {
    Release_Dialog_Registration(0x140a61e48, 0x140a112a8);
}
REIMPL_REPLACE(0x140096d20, Close_Data_Chart_Stats_Dialog);

void Close_Summary_Dialog() {
    Release_Dialog_Registration(0x140a61e90, 0x140a113b8);
}
REIMPL_REPLACE(0x14009cf60, Close_Summary_Dialog);

void Reset_Pause_State_After_Load() {
    auto* mode = *engine::modes::Manager_Field<Game_Mode_View*,0x38>();
    if (mode == nullptr) return;
    leaf::Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(), false);
    if (mode->Kind != 0 && !leaf_f::Has_Kind3_Pointer_Not_Kind1(
            engine::modes::Manager_Field<leaf_f::KindOwner,0x0>())) return;
    if (*engine::ui::Command_Bar_At<std::int32_t,0x140b2a8c8>() != 0) Clear_Pause_State();
}
REIMPL_REPLACE(0x1400a3c40, Reset_Pause_State_After_Load);

void Close_Connection_Dialog_By_Kind(std::int32_t kind) {
    if (kind != 0 && kind != *reimpl::at<std::int32_t>(0x140a61edc)) return;
    if (*reimpl::at<std::uint8_t>(0x140a61ed8) == 0) return;
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *reimpl::at<std::int32_t>(0x140a11510), true);
    *reimpl::at<std::int32_t>(0x140a11510) = -1;
    *reimpl::at<std::uint8_t>(0x140a61ed8) = 0;
}
REIMPL_REPLACE(0x1400a7890, Close_Connection_Dialog_By_Kind);
void Set_Connection_Settings(void* object, const void* settings) {
    auto* self = static_cast<Connection_Settings_Owner*>(object);
    if (self->Enabled == 0) return;
    const auto* source = static_cast<const Connection_Settings*>(settings);
    // Preserve the original order of the two unaligned 16-byte copies.
    std::memmove(self->Settings.Words_0, source->Words_0, 16);
    std::memmove(self->Settings.Words_10, source->Words_10, 16);
    self->Settings.Word_20 = source->Word_20;
    Update_Sum_Of_Spans_Div_472(object);
}
REIMPL_REPLACE(0x14006e030, Set_Connection_Settings);

void Resume_Global_Sound_State() {
    if (engine::ui::Ingame_Options().Audio_Paused != 1) return;
    Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>());
    Resume_Ready_Samples(audio::Primary_Audio_Field<void,0x68>());
    leaf::Resume_Streams_After_Pause_BW(audio::Primary_Audio_Field<void,0xf40>());
    Decrement_Count_Clamped(audio::Speech_Field<void,0x0>());
    Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio()));
    engine::ui::Ingame_Options().Audio_Paused = 0;
}
REIMPL_REPLACE(0x1400a3be0, Resume_Global_Sound_State);
bool Queue_Clear_Selection_Event(void* object) {
    auto* self = static_cast<Selection_Owner*>(object);
    self->Selected_Objects.ActiveCount = 0;
    void* event = reimpl::call<void*>(0x140769c58, std::size_t{0x248});
    if (event != nullptr) event = static_cast<void*>(leaf::Construct_Select_Event_TA(event));
    leaf::Collect_Unique_Object_Ids(event, &self->Selected_Objects);
    return static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event));
}
REIMPL_REPLACE(0x14003af30, Queue_Clear_Selection_Event);

void Broadcast_Lan_Save_Game_List() {
    leaf::Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
    const auto* list = static_cast<const std::wstring*>(leaf::Encode_Enabled_Hex_Records_UR(&engine::saves::Metadata()));
    if (list->empty()) return;
    Debug_Printf("Broadcasting LAN SaveGame List [%ls]\n", list->c_str());
    leaf::Send_Network_Byte_String_UB(engine::net::Broadcaster_Field<void>(0x0), std::uint8_t{0xd}, reinterpret_cast<const char *>(list));
}
REIMPL_REPLACE(0x1400ba2b0, Broadcast_Lan_Save_Game_List);
void Poll_Steam_Callbacks(void* object) {
    auto* self = static_cast<Steam_Callback_Owner*>(object);
    if (self->Session != nullptr) {
        leaf::Steam_Poll_Peers_RO(self->Session);
        return;
    }
    if (engine::steam::Shared_Identity().Enabled != 0 &&
        engine::steam::Shared_Identity().Id != 0) {
        using Run_Callbacks = void (*)();
        engine::steam::Callbacks().Run();
    }
}
REIMPL_REPLACE(0x14006a1e0, Poll_Steam_Callbacks);
void Close_Dialog_And_Return_To_Menu() {
    if (engine::ui::Menu_Dialogs().Campaign_Score == 0) return;
    auto& presentation = engine::ui::Campaign_Score();
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       presentation.Dialog, true);
    presentation.Dialog = -1;
    presentation.Movie_A.clear();
    presentation.Movie_B.clear();
    presentation.Movie_C.clear();
    engine::ui::Menu_Dialogs().Campaign_Score = 0;
    if (presentation.Force != 0) {
        if (presentation.Mode == 1) {
            leaf::Initialize_Lan_Lobby_WE();
            return;
        }
        if (*engine::tutorial::Field<void*>(0x80) != nullptr) return;
    }
    leaf::Show_Main_Menu_AAY();
}
REIMPL_REPLACE(0x140093ef0, Close_Dialog_And_Return_To_Menu);
} // namespace leaf
