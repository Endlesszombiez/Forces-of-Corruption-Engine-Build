#include "game/modes/perception_grid_lists.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/modal.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/config/damage.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/profile/network_profile.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/config/multiplayer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/input/mouse_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/string_case.hpp"
#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/local_addresses.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "leaf_api_ur.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Model receiver: 0x140273090 loads its culling object at +0x80.
struct Model_Cull_Owner { std::uint8_t Padding[0x80]; void* Cull; };
static_assert(offsetof(Model_Cull_Owner, Cull) == 0x80);
// Lua income query receiver: 0x14065d6e0 reads its object at +0x98.
struct Income_Query { std::uint8_t Padding[0x98]; void* Object; };
static_assert(offsetof(Income_Query, Object) == 0x98);
}
namespace leaf {
void Enable_Model_Cull_Trees_UR(void* self, std::uint8_t enabled) {
    Enable_Cull_Trees_UO(static_cast<Model_Cull_Owner*>(self)->Cull, enabled);
}
REIMPL_REPLACE(0x140273090, leaf::Enable_Model_Cull_Trees_UR);
void Disable_Nat_Utility_UR() {
    if (network_profile::Dialog().Active) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11b38), 1);
        *reimpl::at<std::int32_t>(0x140a11b38) = -1;
        network_profile::Dialog().Active = 0;
        Shutdown_Nat_Utility_UA(&net::Primary_Nat_Utility());
    }
}
REIMPL_REPLACE(0x1400ce930, leaf::Disable_Nat_Utility_UR);
void Collect_Active_Collision_Peers_UR(void* object, void* output) {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1405c666a: rcx manager, rdx incoming output;
    // rax is consumed as a pointer. The slot is 70 (0x230).
    using Get = void* (*)(void*, void*);
    void* active = (*static_cast<Get**>(manager))[70](manager, output);
    if (active) Collect_Collision_Peers_UE(active, 3, object, output);
}
REIMPL_REPLACE(0x1405c6650, leaf::Collect_Active_Collision_Peers_UR);
void Post_Generic_Story_Trigger_UR(void* self, const char* text) {
    if (!text) return;
    char copy[256];
    std::strcpy(copy, text);
    Log_Format_JL("TUTORIAL - Generic string based trigger - %s\015\012", text);
    Dispatch_Or_Queue_Story_Event_TY(self, 0x21, nullptr, copy, nullptr);
}
REIMPL_REPLACE(0x14032edd0, leaf::Post_Generic_Story_Trigger_UR);
bool Read_Production_Income_UR(void* self, std::uintptr_t, double* result) {
    auto* query = static_cast<Income_Query*>(self);
    if (!query->Object) return false;
    // Signature from call site 0x14065d711: rcx receiver, edx=3;
    // r8 retains this routine's incoming result pointer. Slot 2 returns rax.
    using Get = void* (*)(void*, std::uint32_t, double*);
    void* income = (*static_cast<Get**>(query->Object))[2](query->Object, 3, result);
    *result = static_cast<double>(Forward_Production_Income_UE(income, query->Object, 0));
    return true;
}
REIMPL_REPLACE(0x14065d6e0, leaf::Read_Production_Income_UR);
void* Get_Steam_Account_Display_Name_UR(const void* fallback) {
    auto* lobby = engine::steam::Get_Lobby();
    return Get_Account_Display_Name_TZ(lobby, *engine::modes::Manager_Field<std::int32_t,0x18>(), fallback);
}
REIMPL_REPLACE(0x140072170, leaf::Get_Steam_Account_Display_Name_UR);
}

#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
namespace {
// Effect object's enabled/alternate mode byte (0x1406f17f5).
struct Effect_Mode { std::uint8_t Padding[0x196]; std::uint8_t Alternate; };
static_assert(offsetof(Effect_Mode, Alternate) == 0x196);
struct Pending_Metadata { std::uint8_t Padding[0x348]; std::uint8_t Category; };
static_assert(offsetof(Pending_Metadata, Category) == 0x348);
struct Pending_Object { std::uint8_t Padding[0x2b0]; Pending_Metadata* Metadata; };
static_assert(offsetof(Pending_Object, Metadata) == 0x2b0);
struct Event_Table { std::uint8_t Padding[0x1a98]; void** First; void** Last; };
static_assert(offsetof(Event_Table, First) == 0x1a98);
static_assert(offsetof(Event_Table, Last) == 0x1aa0);
struct Event_Manager { std::uint8_t Padding[0x10]; void* Context; Event_Table* Table; };
static_assert(offsetof(Event_Manager, Context) == 0x10);
static_assert(offsetof(Event_Manager, Table) == 0x18);
// Steam context members identified by the two interface loads in 0x140071c00.
struct Steam_Context { std::uint8_t Padding[0x10]; void* Friends; void* Utils; };
static_assert(offsetof(Steam_Context, Friends) == 0x10);
static_assert(offsetof(Steam_Context, Utils) == 0x18);
}
namespace leaf {
std::uint32_t Apply_Mode_Effect_UR(void* self, void* object, void* target) {
    // Native 1406f17d0..17e3 preserves incoming R8 into slot5.
    // The concrete predicate consumes self, source and target; only AL is tested.
    using Ready = bool (*)(void*, void*, void*);
    if (!(*static_cast<Ready**>(self))[5](self, object, target)) return 0;
    if (!static_cast<Effect_Mode*>(self)->Alternate)
        return Clear_Player_Effect_Filters_UG(self, object);
    const auto result = static_cast<std::uint8_t>(Apply_Battlefield_Modifiers_UK(self, object));
    Apply_Effect_To_Two_Objects_CG(self, object, nullptr);
    return result;
}
REIMPL_REPLACE(0x1406f17d0, leaf::Apply_Mode_Effect_UR);
void Add_Unclassified_Pending_Object_UR(void* self, void* object, std::uint8_t force) {
    if (!object) return;
    auto* record = static_cast<Pending_Object*>(object);
    if (record->Metadata && record->Metadata->Category != 0xff) return;
    // Signature from call site 0x1405cf45e: rcx=object, edx=1,
    // r8 holds the incoming force argument; rax is the returned interface.
    using Get = void* (*)(void*, std::uint32_t, std::uint8_t);
    void* interface = (*static_cast<Get**>(object))[2](object, 1, force);
    if (interface) {
        // Signature from call site 0x1405cf46c: rcx=interface, AL tested;
        // rdx is only the vtable-address scratch register (rule 6).
        using Predicate = bool (*)(void*);
        if ((*static_cast<Predicate**>(interface))[86](interface)) return;
    }
    Add_Pending_Object_UM(self, object, force);
}
REIMPL_REPLACE(0x1405cf420, leaf::Add_Unclassified_Pending_Object_UR);
void Remove_Active_Events_UR(void* self) {
    auto* manager = static_cast<Event_Manager*>(self);
    auto* table = manager->Table;
    for (void** position = table->First; position != table->Last; ++position) {
        void* event = *position;
        if (!event || !static_cast<std::uint8_t>(Check_Mode_Filter_PN(self, event, nullptr))) continue;
        if (static_cast<std::uint32_t>(Query_Event_State_UB(self, event)) != 1) continue;
        // Signature from call site 0x14037ccb7: rcx=event, rdx=context,
        // r8d=0, result ignored; slot 15.
        using Remove = void (*)(void*, void*, std::uint32_t);
        (*static_cast<Remove**>(event))[15](event, manager->Context, 0);
        Erase_Named_Record_KY(self, event);
    }
}
REIMPL_REPLACE(0x14037cc50, leaf::Remove_Active_Events_UR);
void Open_Steam_Community_UR() {
    game_stl::String url{};
    url.Capacity = 15;
    // Import slot 0x1407fdc70: SteamInternal_ContextInit.
    using Init = Steam_Context* (*)(void*);
    auto init = &engine::steam::Context_Call<Init>;
    Steam_Context* context = init(nullptr);
    // Signature from call site 0x140071c2d: rcx=Utils, EAX consumed;
    // ISteamUtils slot 9 is GetAppID.
    using App_Id = std::uint32_t (*)(void*);
    auto id = (*static_cast<App_Id**>(context->Utils))[9](context->Utils);
    Format_String_UA(&url, "http://steamcommunity.com/app/%d/", id);
    context = init(nullptr);
    // Signature from call site 0x140071c69: rcx=Friends, rdx=url;
    // ISteamFriends slot 30 opens the overlay web page.
    using Open = void (*)(void*, const char*);
    (*static_cast<Open**>(context->Friends))[30](context->Friends, url.c_str());
    game_stl::Tidy(&url);
}
REIMPL_REPLACE(0x140071c00, leaf::Open_Steam_Community_UR);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/io/file_class.hpp"
#include <immintrin.h>
namespace {
struct Selection_Source { std::uint8_t Pad[0x10]; std::int32_t Count; };
static_assert(offsetof(Selection_Source, Count) == 0x10);
// Player sky selection state, as written by 0x140036060 / 0x140037a00.
struct Sky_Selection { std::uint16_t Buffer; std::uint8_t Active; std::uint8_t Option; std::uint32_t Kind; game_stl::Vector<void*> Objects; std::uint32_t Index; std::uint32_t Value; float Amount; float Duration; };
static_assert(offsetof(Sky_Selection, Active) == 2);
static_assert(offsetof(Sky_Selection, Option) == 3);
static_assert(offsetof(Sky_Selection, Kind) == 4);
static_assert(offsetof(Sky_Selection, Objects) == 8);
static_assert(offsetof(Sky_Selection, Index) == 0x20);
static_assert(offsetof(Sky_Selection, Value) == 0x24);
static_assert(offsetof(Sky_Selection, Amount) == 0x28);
static_assert(offsetof(Sky_Selection, Duration) == 0x2c);
struct Sky_Owner { std::uint8_t Pad[0x928]; Sky_Selection Selection; };
static_assert(offsetof(Sky_Owner, Selection) == 0x928);
struct Waypoint_Pairs { std::uint8_t Pad[0x20]; game_stl::Vector<void*> First; game_stl::Vector<void*> Second; };
static_assert(offsetof(Waypoint_Pairs, First) == 0x20);
static_assert(offsetof(Waypoint_Pairs, Second) == 0x38);
struct Land_Object { std::uint8_t Pad[0x2b0]; Land_Object* Parent; std::uint8_t Pad2[0x90]; std::uint8_t Category; std::uint8_t Pad3[0x12]; std::uint8_t Transport; };
static_assert(offsetof(Land_Object, Parent) == 0x2b0);
static_assert(offsetof(Land_Object, Category) == 0x348);
static_assert(offsetof(Land_Object, Transport) == 0x35b);
struct Row_Record { std::uint32_t Id; std::uint8_t Pad[0x94]; const void* Name; };
static_assert(offsetof(Row_Record, Id) == 0);
static_assert(offsetof(Row_Record, Name) == 0x98);
struct Row_Table { std::uint8_t Pad[0x4c]; float Width; float Height; std::uint8_t Pad2[0x44]; std::int32_t First_Row; std::int32_t Max_Row; float Row_Height; std::uint8_t Pad3[4]; Row_Record** Records; std::uint8_t Pad4[0xe8]; std::int32_t Count; };
static_assert(offsetof(Row_Table, Width) == 0x4c);
static_assert(offsetof(Row_Table, Height) == 0x50);
static_assert(offsetof(Row_Table, First_Row) == 0x98);
static_assert(offsetof(Row_Table, Max_Row) == 0x9c);
static_assert(offsetof(Row_Table, Row_Height) == 0xa0);
static_assert(offsetof(Row_Table, Records) == 0xa8);
static_assert(offsetof(Row_Table, Count) == 0x198);
struct Formation_List { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Formation_List, First) == 0x10);
static_assert(offsetof(Formation_List, Last) == 0x18);
struct Watched_File { Watched_File* Next; Watched_File* Previous; game_stl::String Name; std::uint64_t Timestamp; };
static_assert(offsetof(Watched_File, Next) == 0);
static_assert(offsetof(Watched_File, Previous) == 8);
static_assert(offsetof(Watched_File, Name) == 0x10);
static_assert(offsetof(Watched_File, Timestamp) == 0x30);
struct File_Watcher { std::uint8_t Pad[0x10]; Watched_File* Head; std::uint8_t Pad2[0x58]; game_stl::Vector<game_stl::String> Changed; };
static_assert(offsetof(File_Watcher, Head) == 0x10);
static_assert(offsetof(File_Watcher, Changed) == 0x70);
struct Window_Record { std::uint8_t Pad[0xe0]; std::uint8_t Disabled; };
static_assert(offsetof(Window_Record, Disabled) == 0xe0);
struct Window_Node { Window_Node* Next; Window_Node* Previous; Window_Record* Window; };
static_assert(offsetof(Window_Node, Next) == 0);
static_assert(offsetof(Window_Node, Previous) == 8);
static_assert(offsetof(Window_Node, Window) == 0x10);
struct Window_List { std::uint8_t Pad[0x90]; Window_Node* Head; std::uint64_t Count; };
static_assert(offsetof(Window_List, Head) == 0x90);
static_assert(offsetof(Window_List, Count) == 0x98);
struct Connection_Array { std::uint8_t Pad[8]; void** Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Connection_Array, Data) == 8);
static_assert(offsetof(Connection_Array, Count) == 0x10);
static_assert(offsetof(Connection_Array, Flags) == 0x14);
void Set_Sky_Selection(void* self, void* source, std::uint32_t value, std::uint32_t index, std::uint32_t kind, float amount, std::uint8_t option) {
    if (static_cast<Selection_Source*>(source)->Count < 1 || index - 1 > 75 || kind > 6) return;
    auto& state = static_cast<Sky_Owner*>(self)->Selection;
    leaf::Reset_Owned_Buffer(&state);
    state.Amount = amount;
    state.Option = option;
    state.Active = 1;
    leaf::Assign_Pointer_Vector_BP(&state.Objects, source);
    state.Value = value;
    state.Index = index;
    state.Kind = kind;
    leaf::Release_Object_860_When_State_One(self);
    leaf::Release_Mode_Selection_PT(self);
    if (state.Duration > 0.0f) leaf::Create_Player_Sky_UL(self);
}
}
namespace leaf {
void Set_Player_Sky_Selection_UR(void* self, void* source, std::uint32_t value, std::uint32_t index, std::uint32_t kind, float amount, std::uint8_t option) {
    Set_Sky_Selection(self, source, value, index, kind, amount, option);
}
REIMPL_REPLACE(0x140036060, leaf::Set_Player_Sky_Selection_UR);
void Set_Global_Sky_Selection_UR(void* source, std::uint32_t value, std::uint32_t index, std::uint32_t kind, float amount, std::uint8_t option) {
    Set_Sky_Selection(engine::ui::HUD_Field<void,0x0>(), source, value, index, kind, amount, option);
}
REIMPL_REPLACE(0x140037a00, leaf::Set_Global_Sky_Selection_UR);
void Clear_Waypoint_Pairs_UR(void* self) {engine::modes::tracking::Clear_Pairs(self);}
REIMPL_REPLACE(0x1405380a0, leaf::Clear_Waypoint_Pairs_UR);
void Add_Land_Pending_Object_UR(void* self, void* object, std::uint8_t force) {
    if (!object) return;
    auto* unit = static_cast<Land_Object*>(object);
    // Signature from call site 0x140438b6d: rcx=unit, edx=1, r8b=force.
    using Get = void* (*)(void*, std::uint32_t, std::uint8_t);
    void* behavior = (*static_cast<Get**>(object))[2](object, 1, force);
    if (!behavior) return;
    // Signatures from call sites 0x140438b88 and 0x140438b92:
    // rcx=behavior, rdx=vtable scratch; AL tested (slots 70 and 69).
    using Predicate = bool (*)(void*);
    if (unit->Category != 0xff) {
        if (!(*static_cast<Predicate**>(behavior))[70](behavior)) return;
    } else if ((*static_cast<Predicate**>(behavior))[69](behavior)) {
        unit = unit->Parent;
        if (!unit) return;
    }
    if (unit->Transport != 0xff) {
        // Signature from call site 0x140438bc1: rcx=unit, edx=0x29.
        using Get_Transport = void* (*)(void*, std::uint32_t);
        void* transport = (*reinterpret_cast<Get_Transport**>(unit))[2](unit, 0x29);
        if (gameobject::Tactical_Build_Reference(transport, reinterpret_cast<const std::uint8_t*>(unit))) return;
        if (gameobject::Tactical_Object_Reference(transport, reinterpret_cast<const std::uint8_t*>(unit))) return;
    }
    Add_Pending_Object_UM(self, unit, force);
}
REIMPL_REPLACE(0x140438b40, leaf::Add_Land_Pending_Object_UR);
std::uint32_t Get_Row_At_Point_UR(void* self, void* output, const float* point) {
    auto* name = static_cast<game_stl::WString*>(output);
    name->Size = 0;
    (name->Capacity >= 8 ? name->Pointer : name->Buffer)[0] = 0;
    auto* table = static_cast<Row_Table*>(self);
    if (table->Count < 1 || !(point[0] >= 0.0f) || !(point[1] >= 0.0f) || point[0] > table->Width || point[1] > table->Height) return 0xffffffff;
    std::int32_t row = _mm_cvttss_si32(_mm_set_ss(point[1] / table->Row_Height));
    if (row >= table->Max_Row) row = table->Max_Row;
    row = static_cast<std::int32_t>(static_cast<std::uint32_t>(row) + static_cast<std::uint32_t>(table->First_Row));
    if (row < 0 || row >= table->Count) return 0xffffffff;
    Assign_Wide_String_TX(output, table->Records[row]->Name);
    return table->Records[row]->Id;
}
REIMPL_REPLACE(0x1401ce8f0, leaf::Get_Row_At_Point_UR);
void Erase_Idle_Formations_UR(void* self) {
    auto* list = static_cast<Formation_List*>(self);
    std::uint32_t index = 0;
    if (list->First == list->Last) return;
    do {
        if (Path_State_Is_Idle_CR(list->First[index])) {
            Reset_Formation_TY(list->First[index]);
            void* object = list->First[index];
            if (object) {
                // Signature from call site 0x1404f86d7: slot 0 deleting
                // destructor, rcx=object, edx=1; return ignored.
                using Destroy = void* (*)(void*, std::uint32_t);
                (*static_cast<Destroy**>(object))[0](object, 1);
            }
            void** at = list->First + index;
            std::memmove(at, at + 1, static_cast<std::size_t>(list->Last - (at + 1)) * 8);
            --list->Last;
            --index;
        }
        ++index;
    } while (index < static_cast<std::uint64_t>(list->Last - list->First));
}
REIMPL_REPLACE(0x1404f8670, leaf::Erase_Idle_Formations_UR);
bool Collect_Changed_Files_UR(void* self, void* output) {
    auto* watcher = static_cast<File_Watcher*>(self);
    auto* changed = static_cast<game_stl::Vector<game_stl::String>*>(output);
    for (auto* node = watcher->Head->Next; node != watcher->Head; node = node->Next) {
        FileClass file(*reinterpret_cast<const std::string*>(&node->Name));
        if (file.Open(0, false)) {
            const auto timestamp = file.Get_Date_Time();
            file.Close();
            if (timestamp != node->Timestamp) {
                if (changed->Last == changed->End) Insert_String_Copy_Reallocate_TD(changed, changed->Last, &node->Name);
                else { Copy_String_Construct(changed->Last, &node->Name); ++changed->Last; }
            }
        }
    }
    // r9 at 0x140474bb7 comes from uninitialized home storage but is ignored
    // by 0x14025cbc0 (it overwrites r9 at entry).
    if (&watcher->Changed != changed) Assign_String_Range_TZ(&watcher->Changed, changed->First, changed->Last);
    return changed->Last != changed->First;
}
REIMPL_REPLACE(0x140474ad0, leaf::Collect_Changed_Files_UR);
bool Hit_Test_Window_List_UR(void* self, std::int32_t* id, void* window_name, void* control_name, std::uint8_t first_only) {
    *id = -1;
    for (void* output : {window_name, control_name}) {
        auto* text = static_cast<game_stl::String*>(output);
        text->Size = 0;
        (text->Capacity >= 16 ? text->Pointer : text->Buffer)[0] = 0;
    }
    float point[2];
    leaf::Ratio_Int_Pair_To_Float_Pair(point, engine::input::Mouse_Position().data());
    auto* list = static_cast<Window_List*>(self);
    if (!list->Count) return false;
    auto* current = list->Head;
    if (current == current->Next) return false;
    do {
        auto** next_link = &current->Previous;
        current = *next_link;
        if (!current->Window->Disabled) {
            if (Hit_Test_Window_UM(current->Window, point, id, window_name, control_name)) return true;
            if (first_only) return false;
        }
        if (*next_link == list->Head->Next) break;
    } while (true);
    return false;
}
REIMPL_REPLACE(0x1401c3360, leaf::Hit_Test_Window_List_UR);
void Shutdown_Connection_Service_UR() { net::Shutdown_Primary_Services(); }
REIMPL_REPLACE(0x140208850, leaf::Shutdown_Connection_Service_UR);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <intrin.h>
namespace {
struct Hex_Record { std::uint32_t A, B, C, D; };
static_assert(sizeof(Hex_Record) == 0x10);
struct Hex_Output { std::uint8_t Pad[0x140]; game_stl::Vector<Hex_Record> Records; };
static_assert(offsetof(Hex_Output, Records) == 0x140);
struct Encoded_Record { std::uint8_t Pad[0x58]; std::uint32_t A; std::uint32_t B; std::uint8_t C; std::uint8_t Pad2[3]; std::uint8_t D; std::uint8_t Pad3[7]; std::uint8_t Enabled; std::uint8_t Pad4[3]; };
static_assert(sizeof(Encoded_Record) == 0x70);
static_assert(offsetof(Encoded_Record, A) == 0x58);
static_assert(offsetof(Encoded_Record, B) == 0x5c);
static_assert(offsetof(Encoded_Record, C) == 0x60);
static_assert(offsetof(Encoded_Record, D) == 0x64);
static_assert(offsetof(Encoded_Record, Enabled) == 0x6c);
struct Encoded_Records { std::uint8_t Pad[8]; Encoded_Record* Records; std::int32_t Count; };
static_assert(offsetof(Encoded_Records, Records) == 8);
static_assert(offsetof(Encoded_Records, Count) == 0x10);
struct Tls_Epoch { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Tls_Epoch, Epoch) == 0xd4);
struct Owning_Reference { void* First; void* Owner; void* Second; std::uint64_t Unknown; };
static_assert(offsetof(Owning_Reference, First) == 0);
static_assert(offsetof(Owning_Reference, Owner) == 8);
static_assert(offsetof(Owning_Reference, Second) == 0x10);
static_assert(sizeof(Owning_Reference) == 0x20);
struct Reference_List { std::uint8_t Pad[0x130]; game_stl::Vector<Owning_Reference*> Records; };
static_assert(offsetof(Reference_List, Records) == 0x130);
struct Proposal_Manager { void* Vtable; std::uint8_t Flag; std::uint8_t Pad[3]; float Load_Factor; game_stl::List Entries; game_stl::Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t Max_Index; };
static_assert(sizeof(Proposal_Manager) == 0x48);
static_assert(offsetof(Proposal_Manager, Flag) == 8);
static_assert(offsetof(Proposal_Manager, Load_Factor) == 0xc);
static_assert(offsetof(Proposal_Manager, Entries) == 0x10);
static_assert(offsetof(Proposal_Manager, Buckets) == 0x20);
static_assert(offsetof(Proposal_Manager, Mask) == 0x38);
static_assert(offsetof(Proposal_Manager, Max_Index) == 0x40);
struct Assignment_Record { game_stl::String Name; std::uint32_t Kind; std::uint32_t Pad; game_stl::Vector<game_stl::String> Names; std::uint64_t A; std::uint64_t B; std::uint32_t C; std::uint32_t D; std::uint64_t E; std::uint64_t F; std::uint64_t G; std::uint64_t H; std::uint64_t I; std::uint32_t J; std::uint32_t Pad2; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(Assignment_Record, Name) == 0);
static_assert(offsetof(Assignment_Record, Kind) == 0x20);
static_assert(offsetof(Assignment_Record, Names) == 0x28);
static_assert(offsetof(Assignment_Record, A) == 0x40);
static_assert(offsetof(Assignment_Record, B) == 0x48);
static_assert(offsetof(Assignment_Record, C) == 0x50);
static_assert(offsetof(Assignment_Record, D) == 0x54);
static_assert(offsetof(Assignment_Record, E) == 0x58);
static_assert(offsetof(Assignment_Record, F) == 0x60);
static_assert(offsetof(Assignment_Record, G) == 0x68);
static_assert(offsetof(Assignment_Record, H) == 0x70);
static_assert(offsetof(Assignment_Record, I) == 0x78);
static_assert(offsetof(Assignment_Record, J) == 0x80);
static_assert(offsetof(Assignment_Record, Values) == 0x88);
void Release_Reference(void* object) {
    // Signature from call sites 0x1405990e0, 0x1405990f9,
    // 0x140599111, 0x14059911f: smart-reference release slot 1, rcx only.
    using Release = void (*)(void*);
    (*static_cast<Release**>(object))[1](object);
}
}
namespace leaf {
void Decode_Hex_Records_UR(void*, const void* text, void* output) {
    auto* source = static_cast<const game_stl::WString*>(text);
    const wchar_t* cursor = source->c_str();
    if (source->Size < 20) return;
    auto& records = static_cast<Hex_Output*>(output)->Records;
    Resize_Pairs_Zero_TY(&records, 0);
    auto truncated = static_cast<std::uint32_t>(source->Size);
    if (static_cast<std::int32_t>(truncated - 20) < 0) return;
    std::uint64_t count = truncated / 20;
    do {
        const auto old_size = records.size();
        const auto size = old_size + 1;
        if (size < old_size) records.Last = records.First + size;
        else if (size > old_size) {
            if (size > records.capacity()) Grow_Zero_Vector16_TD(&records, size);
            else { std::memset(records.Last, 0, static_cast<std::size_t>(size - old_size) * 16); records.Last += size - old_size; }
        }
        auto* record = records.Last - 1;
        // The original calls the narrow sprintf wrapper with UTF-16 input
        // and UTF-16 format bytes; preserve this unusual behavior exactly.
        reimpl::original<std::int32_t (*)(char*, const char*, ...)>(0x140058a10)(reinterpret_cast<char*>(const_cast<wchar_t*>(cursor)), reimpl::at<const char>(0x140802840), &record->A, &record->B, &record->C, &record->D);
        cursor += 20;
    } while (--count);
}
REIMPL_REPLACE(0x140054da0, leaf::Decode_Hex_Records_UR);
void* Encode_Enabled_Hex_Records_UR(void* self) {
    auto* blocks = reinterpret_cast<Tls_Epoch* const*>(__readgsqword(0x58));
    auto* guard = reimpl::at<std::int32_t>(0x140a61a88);
    if (*guard > blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(0x1407e7200));
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
    auto* output = reimpl::at<game_stl::WString>(0x140a10b58);
    output->Size = 0;
    (output->Capacity >= 8 ? output->Pointer : output->Buffer)[0] = 0;
    game_stl::WString part{};
    part.Capacity = 7;
    auto* records = static_cast<Encoded_Records*>(self);
    std::uint32_t enabled = 0;
    for (std::int32_t i = 0; i < records->Count; ++i) {
        const auto& record = records->Records[i];
        if (!record.Enabled) continue;
        Format_Wide_String_TZ(&part, reimpl::at<const wchar_t>(0x140802860), record.A, record.B, static_cast<std::uint32_t>(record.C), static_cast<std::uint32_t>(record.D));
        Append_WString_ST(output, part.c_str(), part.Size);
        if (++enabled == 25) break;
    }
    game_stl::Tidy(&part);
    return output;
}
REIMPL_REPLACE(0x140054ed0, leaf::Encode_Enabled_Hex_Records_UR);
void Clear_Owning_References_UR(void* self) {
    auto& records = static_cast<Reference_List*>(self)->Records;
    std::uint32_t index = 0;
    if (records.First != records.Last) do {
        auto* record = records.First[index];
        if (record) {
            if (record->Second && record->Owner) {
                // Signature from call site 0x1405990ce: rcx=Owner,
                // rdx=Second, result unused (slot 6).
                using Detach = void (*)(void*, void*);
                (*static_cast<Detach**>(record->Owner))[6](record->Owner, record->Second);
            }
            void* second = record->Second;
            if (second) { Release_Reference(second); record->Second = nullptr; second = nullptr; }
            record->Owner = nullptr;
            void* first = record->First;
            if (first) { Release_Reference(first); record->First = nullptr; first = nullptr; second = record->Second; }
            if (second) { Release_Reference(second); first = record->First; }
            if (first) Release_Reference(first);
            game_stl::Game_Delete(record, 0x20);
        }
        ++index;
    } while (index < records.size());
    Resize_Qwords_Zero_TY(&records, 0);
}
REIMPL_REPLACE(0x140599070, leaf::Clear_Owning_References_UR);
void* Create_Proposal_Function_Set_UR(void* input, const void* name) {
    if(!input)return nullptr;
    void* raw=game_stl::Game_New(0x48);
    try{engine::ai::Construct_Proposal_Set(raw,static_cast<const game_stl::String*>(name));}
    catch(...){game_stl::Game_Delete(raw,0x48);throw;}
    struct Guard{void* P;~Guard(){if(P)engine::ai::Delete_Proposal_Set(P,1);}}guard{raw};
    if(!Load_Named_Property_Pairs_UF(raw,input,const_cast<void*>(name),0))return nullptr;
    guard.P=nullptr;return raw;
}
REIMPL_REPLACE(0x1406b75a0, leaf::Create_Proposal_Function_Set_UR);
void* Assign_Name_And_Values_Record_UR(void* self, const void* source) {
    auto* dest = static_cast<Assignment_Record*>(self);
    auto* src = static_cast<const Assignment_Record*>(source);
    if (dest != src) Assign_String_TA(&dest->Name, src->Name.c_str(), src->Name.Size);
    dest->Kind = src->Kind;
    // The fourth original argument is ignored by Assign_String_Range_TZ.
    if (&dest->Names != &src->Names) Assign_String_Range_TZ(&dest->Names, src->Names.First, src->Names.Last);
    dest->A = src->A; dest->B = src->B; dest->C = src->C; dest->D = src->D;
    dest->E = src->E; dest->F = src->F; dest->G = src->G; dest->H = src->H; dest->I = src->I; dest->J = src->J;
    if (&dest->Values != &src->Values) {
        const auto bytes = reinterpret_cast<std::uintptr_t>(src->Values.Last) - reinterpret_cast<std::uintptr_t>(src->Values.First);
        if (dest->Values.capacity() < (bytes >> 2)) Discard_And_Grow_Dwords_ST(&dest->Values, bytes >> 2);
        std::memmove(dest->Values.First, src->Values.First, bytes);
        dest->Values.Last = reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(dest->Values.First) + bytes);
    }
    return self;
}
REIMPL_REPLACE(0x14025d540, leaf::Assign_Name_And_Values_Record_UR);
bool Find_Or_Add_Narrow_Localization_UR(void* self, const char* text, void* output) {
    if (!text) return false;
    if (!*static_cast<const std::uint8_t*>(self)) {
        auto* result = static_cast<game_stl::WString*>(output);
        result->Size = 0;
        (result->Capacity >= 8 ? result->Pointer : result->Buffer)[0] = 0;
        return false;
    }
    const auto key = crc32_bytes_Entry(text, static_cast<std::uint32_t>(std::strlen(text)), 0);
    if (Find_Localized_Text_TZ(self, key, output)) return true;
    game_stl::String narrow{}; narrow.Capacity = 15;
    Assign_String_TA(&narrow, text, std::strlen(text));
    game_stl::WString wide;
    Construct_Wide_From_UTF8_BP(&wide, reinterpret_cast<const std::string*>(&narrow));
    Set_Localized_Text_TY(self, key, &wide);
    game_stl::Tidy(&wide);
    game_stl::Tidy(&narrow);
    return Find_Localized_Text_TZ(self, key, output);
}
REIMPL_REPLACE(0x1401f9fe0, leaf::Find_Or_Add_Narrow_Localization_UR);
std::uint32_t Find_Or_Add_Wide_Localization_UR(void* self, const void* text, void* output) {
    if (!*static_cast<const std::uint8_t*>(self)) {
        auto* result = static_cast<game_stl::WString*>(output);
        result->Size = 0;
        (result->Capacity >= 8 ? result->Pointer : result->Buffer)[0] = 0;
        return 0;
    }
    game_stl::String narrow;
    Construct_Utf8_From_Wide_BV(&narrow, static_cast<const game_stl::WString*>(text)->c_str());
    char copy[256];
    std::strcpy(copy, narrow.c_str());
    const auto key = crc32_bytes_Entry(copy, static_cast<std::uint32_t>(std::strlen(copy)), 0);
    bool found = Find_Localized_Text_TZ(self, key, output);
    if (!found) { Set_Localized_Text_TY(self, key, text); found = Find_Localized_Text_TZ(self, key, output); }
    game_stl::Tidy(&narrow);
    return found;
}
REIMPL_REPLACE(0x1401fa2f0, leaf::Find_Or_Add_Wide_Localization_UR);
}

#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
namespace {
struct Lua_Debug_Record { std::uint8_t Pad[8]; const char* Name; const char* What; std::uint8_t Pad2[8]; const char* Source; std::int32_t Line; };
static_assert(offsetof(Lua_Debug_Record, Name) == 8);
static_assert(offsetof(Lua_Debug_Record, What) == 0x10);
static_assert(offsetof(Lua_Debug_Record, Source) == 0x20);
static_assert(offsetof(Lua_Debug_Record, Line) == 0x28);
struct Music_Node { Music_Node* Next; Music_Node* Previous; std::uint32_t Key; std::uint32_t Pad; void* Event; };
static_assert(offsetof(Music_Node, Previous) == 8);
static_assert(offsetof(Music_Node, Key) == 0x10);
static_assert(offsetof(Music_Node, Event) == 0x18);
struct Music_Bucket { Music_Node* First; Music_Node* Last; };
struct Music_Manager { std::uint8_t Pad[0x18]; Music_Node* Head; std::uint64_t Count; Music_Bucket* Buckets; std::uint8_t Pad2[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Music_Manager, Head) == 0x18);
static_assert(offsetof(Music_Manager, Count) == 0x20);
static_assert(offsetof(Music_Manager, Buckets) == 0x28);
static_assert(offsetof(Music_Manager, Mask) == 0x40);
struct Modifier_Descriptor { std::uint8_t Pad[0x120]; game_stl::String Name; };
static_assert(offsetof(Modifier_Descriptor, Name) == 0x120);
struct Modifier_Table { std::uint8_t Pad[0x20]; std::uint8_t Values[1]; };
static_assert(offsetof(Modifier_Table, Values) == 0x20);
struct Modifier_Type { std::uint8_t Pad[0x138]; Modifier_Table* Table; };
static_assert(offsetof(Modifier_Type, Table) == 0x138);
struct Modifier_Object { std::uint8_t Pad[0xf0]; Modifier_Type* Type; std::uint8_t Pad2[0x1a0]; Modifier_Descriptor* Descriptor; };
static_assert(offsetof(Modifier_Object, Type) == 0xf0);
static_assert(offsetof(Modifier_Object, Descriptor) == 0x298);
struct Modifier_Owner { std::uint8_t Pad[0x188]; std::uint32_t Value; };
static_assert(offsetof(Modifier_Owner, Value) == 0x188);
struct Broadcaster_Record { std::uint8_t Pad[0x20]; game_stl::WString Name; std::uint8_t Pad2[0x60]; std::int32_t Slot; std::uint8_t Pad3[0x14]; std::int32_t State; std::uint8_t Pad4[0x11c]; };
static_assert(sizeof(Broadcaster_Record) == 0x1d8);
static_assert(offsetof(Broadcaster_Record, Name) == 0x20);
static_assert(offsetof(Broadcaster_Record, Slot) == 0xa0);
static_assert(offsetof(Broadcaster_Record, State) == 0xb8);
struct Mutex_State { HANDLE Handle; const char* Owner; };
struct Broadcaster { std::uint8_t Pad[0x38]; game_stl::WString Name; std::uint8_t Pad2[0x78]; Broadcaster_Record* Records; std::int32_t Count; std::uint8_t Pad3[0x54]; Mutex_State Mutex; };
static_assert(offsetof(Broadcaster, Name) == 0x38);
static_assert(offsetof(Broadcaster, Records) == 0xd0);
static_assert(offsetof(Broadcaster, Count) == 0xd8);
static_assert(offsetof(Broadcaster, Mutex) == 0x130);
struct Attached_Objects { std::uint8_t Pad[0x20]; void** Objects; std::int32_t Count; std::uint32_t Capacity; std::uint8_t First_Flag; std::uint8_t Second_Flag; };
static_assert(offsetof(Attached_Objects, Objects) == 0x20);
static_assert(offsetof(Attached_Objects, Count) == 0x28);
static_assert(offsetof(Attached_Objects, Capacity) == 0x2c);
static_assert(offsetof(Attached_Objects, First_Flag) == 0x30);
static_assert(offsetof(Attached_Objects, Second_Flag) == 0x31);
struct Attachment_Owner { std::uint8_t Pad[0xf8]; Attached_Objects* Attached; };
static_assert(offsetof(Attachment_Owner, Attached) == 0xf8);
}
namespace leaf {
bool Play_Named_Music_Event_UR(void* self, const void* name, std::int32_t kind, std::uint8_t preserve, std::uint8_t force) {
    auto* manager = static_cast<Music_Manager*>(self);
    auto* text = static_cast<const game_stl::String*>(name);
    if (text->Size && manager->Count) {
        char copy[256]; std::strcpy(copy, text->c_str());
        foundation::Uppercase(copy);
        const auto key = crc32_bytes_Entry(copy, static_cast<std::uint32_t>(std::strlen(copy)), 0);
        const auto seed = (key ^ 0xdeadbeef) & 0x7fffffff;
        const auto mixed = (seed % 0x1f31d) * 0x41a7 - (seed / 0x1f31d) * 0xb14;
        const auto hash = static_cast<std::int32_t>(mixed) < 0 ? mixed + 0x7fffffff : mixed;
        auto& bucket = manager->Buckets[static_cast<std::int64_t>(static_cast<std::int32_t>(hash)) & manager->Mask];
        auto* node = bucket.Last;
        if (node != manager->Head) {
            while (node->Key > key) { if (node == bucket.First) goto missing; node = node->Previous; }
            if (node->Key >= key) {
                if (!node) node = manager->Head;
                if (node != manager->Head && node->Event) return Queue_Playback_TX(self, node->Event, kind, preserve, force);
            }
        }
    }
missing:
    Debug_Printf("WARNING: Unable to find music event data for %s\012", text->c_str());
    return false;
}
REIMPL_REPLACE(0x1402d2070, leaf::Play_Named_Music_Event_UR);
void Set_Named_Object_Modifier_UR(void* self, void* object) {
    if (!object) return;
    auto* source = static_cast<Modifier_Object*>(object);
    auto* table = source->Type->Table;
    if (!table) return;
    game_stl::String name;
    Copy_String_Construct(&name, &source->Descriptor->Name);
    std::int32_t index = 0;
    std::uint8_t key[0x20];
    void* initialized = Init_Object_Key_From_Name(self, key, object, 0);
    Set_Keyed_Modifier_UA(table->Values, &static_cast<Modifier_Owner*>(self)->Value, &index, initialized, name.c_str(), -1.0f); // 0x140891814
    Clear_Object_Key_Record(key);
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140717970, leaf::Set_Named_Object_Modifier_UR);
void Select_Broadcast_Player_Slot_UR(void* self, std::int32_t slot) {
    if (!slot) return;
    auto* local = static_cast<Broadcaster_Record*>(Get_Local_Player_Locked_BQ(self));
    if (!local || local->State != 1) return;
    auto* owner = static_cast<Broadcaster*>(self);
    auto& mutex = owner->Mutex;
    auto* label = reimpl::at<const char>(0x14085ebf0);
    using Wait = DWORD (WINAPI*)(HANDLE, DWORD);
    if ((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex.Handle, 10000) == 0) mutex.Owner = label;
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012", label, mutex.Owner ? mutex.Owner : "Unknown");
    Broadcaster_Record* found = nullptr;
    const auto count = owner->Count;
    for (std::int32_t i = 0; i < count; ++i) {
        auto& record = owner->Records[i];
        if (record.State != 2 || record.Name.Size != owner->Name.Size) continue;
        if (std::memcmp(record.Name.c_str(), owner->Name.c_str(), record.Name.Size * 2) != 0) continue;
        if (record.Slot == slot) { found = &record; break; }
    }
    const char* previous = mutex.Owner;
    mutex.Owner = nullptr;
    using Release = BOOL (WINAPI*)(HANDLE);
    if (!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex.Handle)) {
        using Last_Error = DWORD (WINAPI*)();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012", (*reimpl::at<Last_Error>(reimpl::Import::KERNEL32_GetLastError))(), "RunDebugBuild", previous);
    }
    Send_Record_Selected_TY(self, found);
}
REIMPL_REPLACE(0x140336a50, leaf::Select_Broadcast_Player_Slot_UR);
void Transfer_Attached_Objects_UR(void*, void* source, void* destination) {
    if (!source || !destination) return;
    auto* from = static_cast<Attachment_Owner*>(source)->Attached;
    if (!from) return;
    auto* to = static_cast<Attached_Objects*>(reimpl::original<void* (*)(void*)>(0x140390740)(destination));
    if (!to) return;
    void** snapshot = nullptr;
    auto flags = from->Capacity;
    const auto capacity = static_cast<std::int32_t>(flags << 1) >> 1;
    if (capacity) {
        if (static_cast<std::int32_t>(flags) < 0) {
            using Heap = HANDLE (WINAPI*)(); using Allocate = void* (WINAPI*)(HANDLE, DWORD, SIZE_T);
            snapshot = static_cast<void**>((*reimpl::at<Allocate>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, static_cast<std::int64_t>(capacity) * 8));
        } else {
            auto bytes = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
            bytes = bytes > UINT64_MAX / 8 ? UINT64_MAX : bytes * 8;
            snapshot = static_cast<void**>(reimpl::call<void*>(0x140769c9c, bytes));
        }
        flags = ((flags ^ static_cast<std::uint32_t>(capacity)) & 0x7fffffff) ^ flags;
        std::int32_t i = 0;
        for (; i < from->Count; ++i) snapshot[i] = from->Objects[i];
        const auto count = from->Count;
        for (i = 0; i < count; ++i) if (snapshot[i]) {
            Remove_And_Reset_Object_UO(from, source, snapshot[i], 0);
            Attach_And_Detach_Object_RS(to, destination, snapshot[i], 0);
        }
    }
    to->First_Flag = from->First_Flag;
    to->Second_Flag = from->Second_Flag;
    if (snapshot) {
        if (static_cast<std::int32_t>(flags) < 0) {
            using Heap = HANDLE (WINAPI*)(); using Free = BOOL (WINAPI*)(HANDLE, DWORD, void*);
            (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, snapshot);
        } else game_stl::Game_Delete(snapshot, 0); // sized delete ignores rdx (rule 8).
    }
}
REIMPL_REPLACE(0x14070eec0, leaf::Transfer_Attached_Objects_UR);
}

#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
namespace {
struct Heading_Type { std::uint8_t Pad[0x36]; std::uint8_t Enabled; };
static_assert(offsetof(Heading_Type, Enabled) == 0x36);
struct Heading_Collision { std::uint8_t Pad[0x48]; std::int32_t Mode; };
static_assert(offsetof(Heading_Collision, Mode) == 0x48);
struct Heading_Object { std::uint8_t Pad[0x78]; float Position[3]; float Angles[3]; std::uint8_t Pad2[0x18]; Heading_Collision* Collision; std::uint8_t Pad3[0x1e8]; Heading_Type* Type; };
static_assert(offsetof(Heading_Object, Position) == 0x78);
static_assert(offsetof(Heading_Object, Angles) == 0x84);
static_assert(offsetof(Heading_Object, Collision) == 0xa8);
static_assert(offsetof(Heading_Object, Type) == 0x298);
struct Heading_Owner { std::uint8_t Pad[0x28]; Heading_Object* Object; };
static_assert(offsetof(Heading_Owner, Object) == 0x28);
struct Path_Record { std::uint8_t Pad[0x60]; std::uint32_t Index; };
static_assert(offsetof(Path_Record, Index) == 0x60);
// AnimationRequestClass: constructor 0x140278e50 writes through +0x2c;
// original stack local is 0x30 bytes (rbp-0x19 through rbp+0x16).
struct Animation_Request { std::uint8_t Pad[0x1c]; float Rate; std::uint8_t Tail[0x10]; };
static_assert(sizeof(Animation_Request) == 0x30);
static_assert(offsetof(Animation_Request, Rate) == 0x1c);
struct Render_Mode { std::uint8_t Pad[0x338]; void* Scene; };
static_assert(offsetof(Render_Mode, Scene) == 0x338);
struct Shadow_Blob { std::uint8_t Pad[0x94]; std::uint8_t Flag; std::uint8_t Pad2[0x4b]; std::uint32_t Color; };
static_assert(offsetof(Shadow_Blob, Flag) == 0x94);
static_assert(offsetof(Shadow_Blob, Color) == 0xe0);
struct Light_Pack_View { std::uint8_t Pad[0x38]; Shadow_Blob* Blob; };
static_assert(offsetof(Light_Pack_View, Blob) == 0x38);
struct Light_Object { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad2[0x124]; Light_Pack_View* Pack; };
static_assert(offsetof(Light_Object, Position) == 0x78);
static_assert(offsetof(Light_Object, Pack) == 0x1a8);
std::int32_t Current_Render_Mode() {
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!mode) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from call sites 0x14038cdb7 / 0x14072715d:
    // rcx=mode, EAX consumed; slot 28.
    using Mode = std::int32_t (*)(void*);
    return (*static_cast<Mode**>(mode))[28](mode);
}
}
namespace leaf {
float* Compute_Current_Path_Heading_UR(void* self, float* output, std::uint8_t advance) {
    auto* owner = static_cast<Heading_Owner*>(self);
    auto* collision = owner->Object->Collision;
    auto* path = static_cast<Path_Record*>(collision::Collision_Last_Ticket(collision));
    if (path) {
        void* alternate = reimpl::original<void* (*)(void*)>(0x140556960)(collision);
        float heading[4];
        Compute_Path_Heading_UB(self, heading, path, path->Index, owner->Object->Position, 1, 0, advance, alternate);
        Select_Equivalent_Heading_LB(self, output, owner->Object->Angles, heading);
        return output;
    }
    if (collision->Mode != 0x10 || !owner->Object->Type->Enabled) {
        std::memcpy(output, owner->Object->Angles, 12); return output;
    }
    const auto kind = gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(owner->Object));
    auto* object = owner->Object;
    if (!reimpl::original<bool (*)(void*, std::int32_t)>(0x14061df80)(self, kind)) {
        std::memcpy(output, object->Angles, 12); return output;
    }
    const float position = gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));
    // Recovered static-family tail forward preserves all integer positions.
    const auto end = static_cast<std::int32_t>(reimpl::original<std::uint64_t (*)(std::uint8_t*, std::uint64_t, std::uint64_t, std::uint64_t)>(0x140395570)(reinterpret_cast<std::uint8_t*>(owner->Object), 0, 0, 0));
    Animation_Request request;
    Init_Record30_Default(&request);
    Copy_Animation_Request_SX(owner->Object, &request);
    // comiss 0,rate; jb takes unordered as well as strictly positive rate.
    if (!(0.0f >= request.Rate)) {
        const float delta = static_cast<float>(end) - position;
        float residual = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_set_ss(delta)));
        const float ratio = reimpl::original<float (*)(void*)>(0x14061d520)(self);
        residual = (residual / request.Rate) * ratio;
        float current[3]; std::memcpy(current, owner->Object->Angles, 12);
        float result[4]; float change[3] = {0.0f, 0.0f, residual};
        float* value = (kind == 3 || kind == 0x15 || kind == 0x16) ? Angle_Vec3_Add_Entry(current, result, change) : Subtract_Euler_Once_CE(current, result, change);
        std::memcpy(output, value, 12);
    } else std::memcpy(output, owner->Object->Angles, 12);
    Reset_Animation_Request_OS(&request);
    return output;
}
REIMPL_REPLACE(0x14061d570, leaf::Compute_Current_Path_Heading_UR);
void Create_Object_Shadow_Blob_UR(void* self, std::uint32_t color, float radius) {
    auto* object = static_cast<Light_Object*>(self);
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    std::int32_t mode;
    if (manager) {
        // Signature from call site 0x14038cd3f: rcx=manager, edx=color,
        // xmm2=radius, EAX consumed; slot 28.
        using Get = std::int32_t (*)(void*, std::uint32_t, float);
        mode = (*static_cast<Get**>(manager))[28](manager, color, radius);
    } else mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    manager = *engine::modes::Manager_Field<void*,0x38>();
    if (mode != 1) return;
    if (!object->Pack) {
        void* memory = game_stl::Game_New(0x40);
        object->Pack = memory ? reinterpret_cast<Light_Pack_View*>(::new(memory) LightEffectDataPackClass()) : nullptr;
        manager = *engine::modes::Manager_Field<void*,0x38>();
        if (!object->Pack) return;
    }
    if (object->Pack->Blob) {
        if (Current_Render_Mode() == 1 && object->Pack && object->Pack->Blob) {
            manager = *engine::modes::Manager_Field<void*,0x38>();
            Remove_Reference_NT(static_cast<Render_Mode*>(manager)->Scene, object->Pack->Blob);
            auto* pack = object->Pack;
            if (pack->Blob) { Release_Reference(pack->Blob); pack->Blob = nullptr; }
        }
        manager = *engine::modes::Manager_Field<void*,0x38>();
    }
    void* memory = game_stl::Game_New(0x148);
    auto* blob = memory ? static_cast<Shadow_Blob*>(Construct_Shadow_Blob_TY(memory)) : nullptr;
    auto* pack = object->Pack;
    if (pack->Blob != blob) {
        if (pack->Blob) Release_Reference(pack->Blob);
        pack->Blob = blob;
        if (blob) {
            // Signature from call site 0x14038ce4f: slot 0 Add_Ref,
            // rcx=blob, result ignored (this is not a deleting destructor).
            using Add = void (*)(void*);
            (*reinterpret_cast<Add**>(blob))[0](blob);
        }
    }
    float size[2] = {radius * 2.0f, radius * 2.0f}; // 0x1408007d4
    object->Pack->Blob->Color = color;
    float position[3]; std::memcpy(position, object->Position, 12);
    Update_Terrain_Shadow_Transform_TM(object->Pack->Blob, position, 0.0f, size, 1.0f); // 0x1407ffaf8
    Append_Child_And_Set_Owner_BS(static_cast<Render_Mode*>(manager)->Scene, object->Pack->Blob);
    Set_Byte_2c_Unless_Owner_Thread(object->Pack->Blob, 1);
    object->Pack->Blob->Flag = 1;
}
REIMPL_REPLACE(0x14038cd10, leaf::Create_Object_Shadow_Blob_UR);
}

#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Tooltip_Vector { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
struct Tooltip_Dwords { void* Vtable; std::uint32_t* Data; std::int32_t Count; std::uint32_t Capacity; };
struct Tooltip { std::uint8_t Pad[0x10]; void* Border; void* Background; Tooltip_Vector Lines; Tooltip_Dwords Positions; std::uint8_t Pad2[0x50]; void* Parent; std::uint8_t Pad3[4]; float Width; float Height; std::uint8_t Pad4[0xc]; void* Font; void* Alternate_Font; };
static_assert(offsetof(Tooltip, Border) == 0x10);
static_assert(offsetof(Tooltip, Background) == 0x18);
static_assert(offsetof(Tooltip, Lines) == 0x20);
static_assert(offsetof(Tooltip, Positions) == 0x38);
static_assert(offsetof(Tooltip, Parent) == 0xa0);
static_assert(offsetof(Tooltip, Width) == 0xac);
static_assert(offsetof(Tooltip, Height) == 0xb0);
static_assert(offsetof(Tooltip, Font) == 0xc0);
static_assert(offsetof(Tooltip, Alternate_Font) == 0xc8);
struct Membership_Node { Membership_Node* Next; Membership_Node* Previous; };
struct Grid_Cell { void* Vtable; Membership_Node Head; std::uint64_t A; std::uint64_t B; std::uint64_t C; std::uint32_t Count; std::uint32_t One; std::int32_t Tag; std::uint32_t Pad; std::uint64_t D; };
static_assert(sizeof(Grid_Cell) == 0x48);
static_assert(offsetof(Grid_Cell, Head) == 8);
static_assert(offsetof(Grid_Cell, A) == 0x18);
static_assert(offsetof(Grid_Cell, B) == 0x20);
static_assert(offsetof(Grid_Cell, C) == 0x28);
static_assert(offsetof(Grid_Cell, Count) == 0x30);
static_assert(offsetof(Grid_Cell, One) == 0x34);
static_assert(offsetof(Grid_Cell, Tag) == 0x38);
static_assert(offsetof(Grid_Cell, D) == 0x40);
struct Object_Grid { std::uint8_t Pad[0x38]; Grid_Cell* Cells; std::int32_t Width; std::int32_t Height; std::uint32_t Origin[3]; std::uint32_t Extent[3]; std::uint32_t A; std::uint32_t B; std::uint32_t C; std::uint8_t Flag; };
static_assert(offsetof(Object_Grid, Cells) == 0x38);
static_assert(offsetof(Object_Grid, Width) == 0x40);
static_assert(offsetof(Object_Grid, Height) == 0x44);
static_assert(offsetof(Object_Grid, Origin) == 0x48);
static_assert(offsetof(Object_Grid, Extent) == 0x54);
static_assert(offsetof(Object_Grid, A) == 0x60);
static_assert(offsetof(Object_Grid, B) == 0x64);
static_assert(offsetof(Object_Grid, C) == 0x68);
static_assert(offsetof(Object_Grid, Flag) == 0x6c);
}
namespace leaf {
std::uintptr_t Add_Tooltip_Line_UR(void* self, const void* text, std::uint8_t alternate) {
    auto* tip = static_cast<Tooltip*>(self);
    const float width = leaf_f::Measure_Text_Width_Ratio(static_cast<const std::wstring*>(text), alternate ? tip->Alternate_Font : tip->Font, 0);
    const float height = Field_Over_Probe_Ratio(alternate ? tip->Alternate_Font : tip->Font, 0, 0);
    auto capacity = static_cast<std::int32_t>(tip->Positions.Capacity << 1) >> 1;
    if (tip->Positions.Count >= capacity) Resize_Dword_Vector_CE(&tip->Positions, capacity + (capacity / 10 < 10 ? 10 : capacity / 10), false, true);
    std::memcpy(&tip->Positions.Data[tip->Positions.Count], &tip->Height, 4);
    ++tip->Positions.Count;
    tip->Width = width > tip->Width ? width : tip->Width;
    tip->Height = height + tip->Height;
    const float margin = 0.0035f; // 0x140866e58, verified bytes 42 60 65 3b.
    if (!tip->Background) {
        void* memory = game_stl::Game_New(0x40);
        tip->Background = memory ? Construct_Draw_Primitive_LU(memory, 0.0f, 0.0f, (tip->Width + margin) + margin, (tip->Height + margin) + margin) : nullptr;
        // Signature from call site 0x1403b0fb8: rcx=Background,
        // rdx=color global, slot 5.
        using Color = void (*)(void*, const float*);
        (*static_cast<Color**>(tip->Background))[5](tip->Background, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tooltip_Background));
        if(void* scene=engine::ui::Tooltip_Scene_For(self))engine::ui::Append_UI_Primitive(scene,tip->Background);
    }
    if (!tip->Border) {
        void* memory = game_stl::Game_New(0x78);
        if (memory) {
            float color[4]; Copy_Float4(color, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tooltip_Border));
            tip->Border = Construct_Draw_Rect_KX(memory, 0.0f, 0.0f, (tip->Width + margin) + margin, (tip->Height + margin) + margin, color, 0, 0.0014f); // 0x1408007a4
        } else tip->Border = nullptr;
        if(void* scene=engine::ui::Tooltip_Scene_For(self))engine::ui::Append_UI_Primitive(scene,tip->Border);
    }
    void* line = nullptr;
    void* memory = game_stl::Game_New(0xc8);
    if (memory) {
        void* font = alternate ? tip->Alternate_Font : tip->Font;
        float color[4]; Copy_Float4(color, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tooltip_Text));
        line = Construct_Positioned_Draw_Text_TZ(memory, text, 0.0f, 0.0f, color, font, 0, 0);
    }
    if(void* scene=engine::ui::Tooltip_Scene_For(self))engine::ui::Append_UI_Primitive(scene,line);
    capacity = static_cast<std::int32_t>(tip->Lines.Capacity << 1) >> 1;
    if (tip->Lines.Count >= capacity) Resize_Pointer_Vector_BV(&tip->Lines, static_cast<std::uint32_t>(capacity + (capacity / 10 < 10 ? 10 : capacity / 10)), 0, 1);
    tip->Lines.Data[tip->Lines.Count] = line;
    ++tip->Lines.Count;
    // Signatures from call sites 0x1403b1149 / 0x1403b1173:
    // rcx=primitive, xmm1=width, xmm2=height, slot 4; integer rdx
    // from prior work is volatile and is not an argument.
    using Size = void (*)(void*, float, float);
    (*static_cast<Size**>(tip->Background))[4](tip->Background, (tip->Width + margin) + margin, (tip->Height + margin) + margin);
    (*static_cast<Size**>(tip->Border))[4](tip->Border, (tip->Width + margin) + margin, (tip->Height + margin) + margin);
    return Layout_Tooltip_PU(self);
}
REIMPL_REPLACE(0x1403b0e60, leaf::Add_Tooltip_Line_UR);
std::uint32_t Load_Object_Grid_Chunks_UR(void* self, void* input) {
    auto* grid = static_cast<Object_Grid*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    if (!reader->Open_Chunk()) return success;
    do {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 1) success &= static_cast<std::uint8_t>(Load_Object_Grid_UN(self, input));
        else if (id == 0) {
            std::uint8_t nested = 1;
            std::int32_t cell = 0;
            if (reader->Open_Chunk()) do {
                const auto child = reader->Cur_Chunk_Id();
                if (child == 4) {
                    void* target = grid->Cells + cell;
                    nested &= static_cast<std::uint8_t>(Load_Membership_List_UC(input, &target));
                    ++cell;
                } else if (child == 5) {
                    while (reader->Open_Micro_Chunk()) {
                        // Jump table 0x1404fa510, ten image-relative dwords,
                        // decoded from the original bytes: 4 and 5 are default.
                        switch (reader->Cur_Micro_Chunk_Id()) {
                        case 0: reader->Read(&grid->Width, 4, nullptr); break;
                        case 1: reader->Read(&grid->Height, 4, nullptr); break;
                        case 2: for (auto& value : grid->Origin) nested &= static_cast<std::uint8_t>(reader->Read(&value, 4, nullptr)); break;
                        case 3: for (auto& value : grid->Extent) nested &= static_cast<std::uint8_t>(reader->Read(&value, 4, nullptr)); break;
                        case 6: reader->Read(&grid->A, 4, nullptr); break;
                        case 7: reader->Read(&grid->B, 4, nullptr); break;
                        case 8: reader->Read(&grid->C, 4, nullptr); break;
                        case 9: reader->Read(&grid->Flag, 1, nullptr); break;
                        default: break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    if (grid->Cells) {
                        auto* cookie = reinterpret_cast<std::uint64_t*>(grid->Cells) - 1;
                        auto count = *cookie;
                        for (auto* end = grid->Cells + count; count; --count) {
                            auto* current = --end;
                            engine::modes::Delete_Perception_Object_List(current,0);
                        }
                        reimpl::call<void>(0x140769ca4, cookie, *cookie * 0x48 + 8);
                    }
                    grid->Cells = nullptr;
                    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) * static_cast<std::uint32_t>(grid->Height));
                    auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(product));
                    auto bytes = count > (UINT64_MAX - 8) / 0x48 ? UINT64_MAX : count * 0x48 + 8;
                    auto* cookie = static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c, bytes));
                    if (cookie) {
                        *cookie = count;
                        auto* cells = reinterpret_cast<Grid_Cell*>(cookie + 1);
                        for (std::uint64_t i = 0; i < count; ++i) {
                            engine::modes::Construct_Perception_List(&cells[i],engine::modes::Perception_List_Kind::Objects);
                        }
                        grid->Cells = cells;
                    }
                }
                reader->Close_Chunk();
            } while (reader->Open_Chunk());
            success &= nested;
        }
        reader->Close_Chunk();
    } while (reader->Open_Chunk());
    return success;
}
REIMPL_REPLACE(0x1404fa170, leaf::Load_Object_Grid_Chunks_UR);
}

namespace {
// Target scoring layouts: field accesses in 0x140726f40; original names unknown.
struct Score_Type {
    std::uint8_t Pad_0[0xa8];
    std::uint8_t Enabled;
};
static_assert(offsetof(Score_Type, Enabled) == 0xa8);
struct Score_Metadata {
    std::uint8_t Pad_0[0x13];
    std::uint8_t Restricted_A;
    std::uint8_t Restricted_B;
    std::uint8_t Pad_15[0x9];
    std::uint8_t Restricted_C;
};
static_assert(offsetof(Score_Metadata, Restricted_A) == 0x13);
static_assert(offsetof(Score_Metadata, Restricted_B) == 0x14);
static_assert(offsetof(Score_Metadata, Restricted_C) == 0x1e);
struct Score_Record {
    std::uint8_t Pad_0[0x4];
    std::int32_t Object_Index;
    std::uint8_t Pad_8[0x18];
    std::uint32_t* First;
    std::uint32_t* Last;
    std::uint8_t Pad_30[0x8];
    float Base;
    float Total;
    std::int32_t Count;
    std::uint8_t Pad_44[0x8];
    float Minimum;
    float Maximum;
    std::uint8_t Enabled;
    std::uint8_t Pad_55[0x62];
    std::uint8_t Tail;
};
static_assert(offsetof(Score_Record, Object_Index) == 0x4);
static_assert(offsetof(Score_Record, First) == 0x20);
static_assert(offsetof(Score_Record, Last) == 0x28);
static_assert(offsetof(Score_Record, Base) == 0x38);
static_assert(offsetof(Score_Record, Total) == 0x3c);
static_assert(offsetof(Score_Record, Count) == 0x40);
static_assert(offsetof(Score_Record, Minimum) == 0x4c);
static_assert(offsetof(Score_Record, Maximum) == 0x50);
static_assert(offsetof(Score_Record, Enabled) == 0x54);
static_assert(offsetof(Score_Record, Tail) == 0xb7);
struct Score_Chain_End {
    std::uint8_t Pad_0[0x8];
    void* Sentinel;
};
static_assert(offsetof(Score_Chain_End, Sentinel) == 0x8);
struct Score_Chain_F {
    std::uint8_t Pad_0[0x40];
    Score_Chain_End* Next;
};
static_assert(offsetof(Score_Chain_F, Next) == 0x40);
struct Score_Chain_E {
    std::uint8_t Pad_0[0x38];
    Score_Chain_F* Next;
};
static_assert(offsetof(Score_Chain_E, Next) == 0x38);
struct Score_Chain_D {
    std::uint8_t Pad_0[0x50];
    Score_Chain_E* Next;
};
static_assert(offsetof(Score_Chain_D, Next) == 0x50);
struct Score_Chain_C {
    std::uint8_t Pad_0[0x28];
    Score_Chain_D* Next;
};
static_assert(offsetof(Score_Chain_C, Next) == 0x28);
struct Score_Chain_B {
    std::uint8_t Pad_0[0x90];
    Score_Chain_C* Next;
};
static_assert(offsetof(Score_Chain_B, Next) == 0x90);
struct Score_Context {
    std::uint8_t Pad_0[0x20];
    Score_Chain_B* Root;
    void* Children;
    std::uint8_t Pad_30[0x10];
    float Threshold;
    std::uint8_t Pad_44[0xc];
    Score_Type* Type;
    void** Excluded_First;
    void** Excluded_Last;
    std::uint8_t Pad_68[0x68];
    void** Types;
    std::uint8_t Pad_d8[0xc0];
    std::int32_t Player;
};
static_assert(offsetof(Score_Context, Root) == 0x20);
static_assert(offsetof(Score_Context, Children) == 0x28);
static_assert(offsetof(Score_Context, Threshold) == 0x40);
static_assert(offsetof(Score_Context, Type) == 0x50);
static_assert(offsetof(Score_Context, Excluded_First) == 0x58);
static_assert(offsetof(Score_Context, Excluded_Last) == 0x60);
static_assert(offsetof(Score_Context, Types) == 0xd0);
static_assert(offsetof(Score_Context, Player) == 0x198);
struct Score_Object_Child {
    std::uint8_t Pad_0[0xf8];
    void* Active;
};
static_assert(offsetof(Score_Object_Child, Active) == 0xf8);
struct Score_Object {
    std::uint8_t Pad_0[0x2b0];
    Score_Object_Child* Child;
};
static_assert(offsetof(Score_Object, Child) == 0x2b0);
struct Score_Object_Entry {
    std::uint8_t Pad_0[0x10];
    Score_Object* Object;
};
static_assert(offsetof(Score_Object_Entry, Object) == 0x10);
struct Score_Child {
    std::uint8_t Pad_0[0x48];
    void* Receiver;
};
static_assert(offsetof(Score_Child, Receiver) == 0x48);
struct Score_Payload {
    std::uint8_t Pad_0[0x60];
    Score_Type* Type;
    void** First;
    void** Last;
};
static_assert(offsetof(Score_Payload, Type) == 0x60);
static_assert(offsetof(Score_Payload, First) == 0x68);
static_assert(offsetof(Score_Payload, Last) == 0x70);
static_assert(sizeof(Score_Record) == 0xb8);
struct Score_Node { Score_Node* Next; Score_Node* Previous; void* Link; Score_Payload* Payload; };
static_assert(offsetof(Score_Node, Previous) == 8);
static_assert(offsetof(Score_Node, Payload) == 0x18);
struct Score_List { void* Vtable; Score_Node Head; };
static_assert(offsetof(Score_List, Head) == 8);
}
namespace leaf {
float Compute_Target_Score_UR(void*, std::int32_t index, void* input) {
    auto* context = static_cast<Score_Context*>(input);
    void* type = context->Types[index];
    auto* records = *engine::ai::Selection_Cache_Buffer<Score_Record*>(engine::ai::Selection_Buffer::GoalRecords);
    auto& initial = records[index];
    Score_Object* object = nullptr;
    if (initial.Object_Index != -1) {
        auto* entry = (*engine::ai::Selection_Cache_Buffer<Score_Object_Entry**>(engine::ai::Selection_Buffer::Candidates))[initial.Object_Index];
        if (entry != context->Root->Next->Next->Next->Next->Next->Sentinel) object = entry->Object;
    }
    if (!initial.Enabled) return 0.0f;
    // Constants verified at 0x140800804 and 0x1408b2a88.
    constexpr float rejected = 1.0e18f;
    if (initial.Last == initial.First || !context->Type->Enabled) {
        auto* metadata = static_cast<Score_Metadata*>(Resolve_Target_Or_Self_Entry(type));
        if (!*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526) && (metadata->Restricted_B || metadata->Restricted_A)) return 0.0f;
        if (!*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527) && (metadata->Restricted_C || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(metadata), 0x37, 1))) return 0.0f;
        if (object && object->Child && object->Child->Active) return rejected;
        const auto mode = Current_Render_Mode();
        // The original reloads the global record storage after the virtual call.
        auto& record = (*engine::ai::Selection_Cache_Buffer<Score_Record*>(engine::ai::Selection_Buffer::GoalRecords))[index];
        if (mode == 0) {
            if (record.Minimum != 0.0f && record.Minimum > context->Threshold) return rejected;
            if (record.Maximum != 0.0f && context->Threshold > record.Maximum) return rejected;
        }
        if (record.Count <= 0) return rejected;
        const float score = record.Total / static_cast<float>(record.Count) + record.Base;
        // COMISS/JBE preserves unordered results here.
        return -100.0f > score ? rejected : score;
    }
    if (object) return 0.0f;
    auto* child = static_cast<Score_Child*>(Find_Current_Global_Child_ST(context->Children, context->Player));
    auto* list = reinterpret_cast<Score_List*>(::tiny::Get_Qword_Field<0x38>(child->Receiver));
    for (auto* node = list->Head.Previous; node != &list->Head; node = node->Previous) {
        auto* payload = node->Payload;
        if (!payload || !payload->Type->Enabled) continue;
        if (static_cast<std::uint32_t>(payload->Last - payload->First) == 0) continue;
        std::uint32_t i = 0;
        do {
            void* temporary[2];
            void* item = *Get_Entry_Or_Null_Call_Slot0(payload, temporary, i);
            // Signature from call site 0x140727070: rcx temporary reference,
            // slot 1, no other defined arguments or consumed return.
            if (temporary[0]) Release_Reference(temporary[0]);
            if (item && Count_Unique_Target_Objects_UN(item, type)) return rejected;
            ++i;
        } while (i < static_cast<std::uint32_t>(payload->Last - payload->First));
    }
    for (auto** p = context->Excluded_First; p != context->Excluded_Last; ++p) if (*p == type) return rejected;
    return 0.0f;
}
REIMPL_REPLACE(0x140726f40, leaf::Compute_Target_Score_UR);
}

namespace {
// GameConstants member destruction layout from 0x1402c5b30.
// Opaque members are passed only to their recovered destructors.
struct Game_Constants_Storage {
    std::uint8_t Padding_0[0x10];
    game_stl::String Text_66;
    std::uint8_t Padding_30[0x20];
    game_stl::String Text_65;
    game_stl::String Text_64;
    game_stl::String Text_63;
    game_stl::String Text_62;
    game_stl::String Text_61;
    std::uint8_t Padding_f0[0x38];
    std::uint8_t Linear_Interpolator_1[0x28];
    std::uint8_t Interpolator_2[0x10];
    std::uint8_t Samples_2[0x18];
    std::uint8_t Padding_178[0x58];
    void* Owned_8;
    std::uint8_t Padding_1d8[0x8];
    void* Owned_7;
    std::uint8_t Padding_1e8[0x8];
    void* Owned_6;
    std::uint8_t Padding_1f8[0x8];
    void* Owned_5;
    std::uint8_t Padding_208[0x8];
    game_stl::String Text_60;
    game_stl::String Text_59;
    game_stl::String Text_58;
    std::uint8_t Padding_270[0x90];
    game_stl::String Text_57;
    std::uint8_t Padding_320[0x4];
    std::uint8_t Empty_Member_44[0x1];
    std::uint8_t Padding_325[0xf];
    std::uint8_t Empty_Member_43[0x1];
    std::uint8_t Padding_335[0xf];
    std::uint8_t Empty_Member_42[0x1];
    std::uint8_t Padding_345[0x1b];
    std::uint8_t Empty_Member_41[0x1];
    std::uint8_t Padding_361[0xf];
    std::uint8_t Empty_Member_40[0x1];
    std::uint8_t Padding_371[0xf];
    game_stl::String Text_56;
    std::uint8_t Padding_3a0[0x8];
    game_stl::String Text_55;
    std::uint8_t Padding_3c8[0x8];
    game_stl::String Text_54;
    std::uint8_t Padding_3f0[0x8];
    game_stl::String Text_53;
    std::uint8_t Padding_418[0x8];
    game_stl::String Text_52;
    std::uint8_t Padding_440[0x8];
    game_stl::String Text_51;
    std::uint8_t Padding_468[0x8];
    game_stl::String Text_50;
    std::uint8_t Padding_490[0x8];
    game_stl::String Text_49;
    std::uint8_t Padding_4b8[0x8];
    game_stl::String Text_48;
    std::uint8_t Padding_4e0[0x8];
    game_stl::String Text_47;
    std::uint8_t Padding_508[0x8];
    game_stl::String Text_46;
    std::uint8_t Padding_530[0x4];
    std::uint8_t Empty_Member_39[0x1];
    std::uint8_t Padding_535[0x13];
    game_stl::String Text_45;
    std::uint8_t Padding_568[0x98];
    std::uint8_t String_List_125[0x18];
    std::uint8_t Padding_618[0x8];
    std::uint8_t String_List_124[0x18];
    std::uint8_t String_List_123[0x18];
    std::uint8_t String_List_122[0x18];
    std::uint8_t String_List_121[0x18];
    std::uint8_t String_List_120[0x18];
    std::uint8_t String_List_119[0x18];
    std::uint8_t String_List_118[0x18];
    std::uint8_t String_List_117[0x18];
    std::uint8_t String_List_116[0x18];
    std::uint8_t Padding_6f8[0x8];
    std::uint8_t String_List_115[0x18];
    std::uint8_t String_List_114[0x18];
    std::uint8_t String_List_113[0x18];
    std::uint8_t String_List_112[0x18];
    std::uint8_t String_List_111[0x18];
    std::uint8_t String_List_110[0x18];
    std::uint8_t String_List_109[0x18];
    std::uint8_t String_List_108[0x18];
    std::uint8_t String_List_107[0x18];
    std::uint8_t String_List_106[0x18];
    std::uint8_t String_List_105[0x18];
    std::uint8_t String_List_104[0x18];
    std::uint8_t String_List_103[0x18];
    std::uint8_t String_List_102[0x18];
    std::uint8_t String_List_101[0x18];
    std::uint8_t String_List_100[0x18];
    std::uint8_t String_List_99[0x18];
    std::uint8_t String_List_98[0x18];
    std::uint8_t String_List_97[0x18];
    std::uint8_t String_List_96[0x18];
    std::uint8_t String_List_95[0x18];
    std::uint8_t String_List_94[0x18];
    std::uint8_t String_List_93[0x18];
    std::uint8_t String_List_92[0x18];
    std::uint8_t String_List_91[0x18];
    std::uint8_t String_List_90[0x18];
    std::uint8_t String_List_89[0x18];
    std::uint8_t String_List_88[0x18];
    std::uint8_t String_List_87[0x18];
    std::uint8_t String_List_86[0x18];
    std::uint8_t String_List_85[0x18];
    std::uint8_t String_List_84[0x18];
    std::uint8_t String_List_83[0x18];
    std::uint8_t String_List_82[0x18];
    std::uint8_t String_List_81[0x18];
    std::uint8_t String_List_80[0x18];
    std::uint8_t String_List_79[0x18];
    std::uint8_t String_List_78[0x18];
    std::uint8_t String_List_77[0x18];
    std::uint8_t String_List_76[0x18];
    std::uint8_t String_List_75[0x18];
    std::uint8_t String_List_74[0x18];
    std::uint8_t String_List_73[0x18];
    std::uint8_t String_List_72[0x18];
    std::uint8_t String_List_71[0x18];
    std::uint8_t String_List_70[0x18];
    std::uint8_t String_List_69[0x18];
    std::uint8_t String_List_68[0x18];
    std::uint8_t String_List_67[0x18];
    std::uint8_t String_List_66[0x18];
    std::uint8_t String_List_65[0x18];
    std::uint8_t String_List_64[0x18];
    std::uint8_t String_List_63[0x18];
    std::uint8_t String_List_62[0x18];
    std::uint8_t String_List_61[0x18];
    std::uint8_t String_List_60[0x18];
    std::uint8_t String_List_59[0x18];
    std::uint8_t String_List_58[0x18];
    std::uint8_t String_List_57[0x18];
    std::uint8_t String_List_56[0x18];
    std::uint8_t String_List_55[0x18];
    std::uint8_t String_List_54[0x18];
    std::uint8_t String_List_53[0x18];
    std::uint8_t String_List_52[0x18];
    std::uint8_t String_List_51[0x18];
    std::uint8_t String_List_50[0x18];
    std::uint8_t String_List_49[0x18];
    std::uint8_t String_List_48[0x18];
    std::uint8_t String_List_47[0x18];
    std::uint8_t String_List_46[0x18];
    std::uint8_t String_List_45[0x18];
    std::uint8_t String_List_44[0x18];
    std::uint8_t String_List_43[0x18];
    std::uint8_t String_List_42[0x18];
    std::uint8_t String_List_41[0x18];
    std::uint8_t String_List_40[0x18];
    std::uint8_t String_List_39[0x18];
    std::uint8_t String_List_38[0x18];
    std::uint8_t String_List_37[0x18];
    std::uint8_t String_List_36[0x18];
    std::uint8_t String_List_35[0x18];
    std::uint8_t String_List_34[0x18];
    std::uint8_t String_List_33[0x18];
    std::uint8_t String_List_32[0x18];
    std::uint8_t String_List_31[0x18];
    std::uint8_t String_List_30[0x18];
    std::uint8_t String_List_29[0x18];
    std::uint8_t String_List_28[0x18];
    std::uint8_t String_List_27[0x18];
    std::uint8_t String_List_26[0x18];
    std::uint8_t String_List_25[0x18];
    std::uint8_t String_List_24[0x18];
    std::uint8_t String_List_23[0x18];
    game_stl::String Text_44;
    std::uint8_t String_List_22[0x18];
    std::uint8_t String_List_21[0x18];
    std::uint8_t String_List_20[0x18];
    std::uint8_t String_List_19[0x18];
    std::uint8_t String_List_18[0x18];
    std::uint8_t String_List_17[0x18];
    std::uint8_t String_List_16[0x18];
    std::uint8_t String_List_15[0x18];
    std::uint8_t String_List_14[0x18];
    std::uint8_t String_List_13[0x18];
    std::uint8_t Padding_10c8[0x44];
    std::uint8_t Empty_Member_38[0x1];
    std::uint8_t Padding_110d[0xf];
    std::uint8_t Empty_Member_37[0x1];
    std::uint8_t Padding_111d[0xf];
    std::uint8_t Empty_Member_36[0x1];
    std::uint8_t Padding_112d[0xf];
    std::uint8_t Empty_Member_35[0x1];
    std::uint8_t Padding_113d[0xf];
    std::uint8_t Empty_Member_34[0x1];
    std::uint8_t Padding_114d[0xf];
    std::uint8_t Empty_Member_33[0x1];
    std::uint8_t Padding_115d[0xf];
    std::uint8_t Empty_Member_32[0x1];
    std::uint8_t Padding_116d[0xf];
    std::uint8_t Empty_Member_31[0x1];
    std::uint8_t Padding_117d[0xf];
    std::uint8_t Empty_Member_30[0x1];
    std::uint8_t Padding_118d[0xf];
    std::uint8_t Empty_Member_29[0x1];
    std::uint8_t Padding_119d[0xf];
    std::uint8_t Empty_Member_28[0x1];
    std::uint8_t Padding_11ad[0xa3];
    std::uint8_t Empty_Member_27[0x1];
    std::uint8_t Padding_1251[0xf];
    std::uint8_t Empty_Member_26[0x1];
    std::uint8_t Padding_1261[0xf];
    std::uint8_t Empty_Member_25[0x1];
    std::uint8_t Padding_1271[0xf];
    std::uint8_t Empty_Member_24[0x1];
    std::uint8_t Padding_1281[0x1f];
    std::uint8_t Empty_Member_23[0x1];
    std::uint8_t Padding_12a1[0xf];
    std::uint8_t Empty_Member_22[0x1];
    std::uint8_t Padding_12b1[0xf];
    std::uint8_t Empty_Member_21[0x1];
    std::uint8_t Padding_12c1[0xf];
    std::uint8_t Empty_Member_20[0x1];
    std::uint8_t Padding_12d1[0xf];
    game_stl::String Text_43;
    game_stl::String Text_42;
    game_stl::String Text_41;
    game_stl::String Text_40;
    game_stl::String Text_39;
    std::uint8_t Texts_6[0x18];
    std::uint8_t Padding_1398[0x2c];
    std::uint8_t Empty_Member_19[0x1];
    std::uint8_t Padding_13c5[0xf];
    std::uint8_t Empty_Member_18[0x1];
    std::uint8_t Padding_13d5[0x213];
    std::uint8_t Texts_5[0x18];
    game_stl::Vector<void*> Values_3;
    std::uint8_t Texts_4[0x18];
    std::uint8_t Texts_3[0x18];
    std::uint8_t Integers_3[0x18];
    std::uint8_t Texts_2[0x18];
    std::uint8_t Texts_1[0x18];
    std::uint8_t Records_1[0x18];
    std::uint8_t Padding_16a8[0x8];
    game_stl::Vector<std::uint32_t> Values_2;
    std::uint8_t Padding_16c8[0x8];
    game_stl::Vector<std::uint32_t> Values_1;
    std::uint8_t Padding_16e8[0x10000];
    std::uint8_t Empty_Member_17[0x1];
    std::uint8_t Padding_116e9[0xf];
    std::uint8_t Empty_Member_16[0x1];
    std::uint8_t Padding_116f9[0x57];
    game_stl::String Text_38;
    std::uint8_t Padding_11770[0x40];
    std::uint8_t String_List_12[0x18];
    std::uint8_t Padding_117c8[0x8];
    std::uint8_t Integers_2[0x18];
    std::uint8_t Padding_117e8[0x8];
    std::uint8_t Interpolator_1[0x10];
    std::uint8_t Samples_1[0x18];
    std::uint8_t Padding_11818[0x10];
    std::uint8_t Empty_Member_15[0x1];
    std::uint8_t Padding_11829[0x8f];
    game_stl::String Text_37;
    std::uint8_t Padding_118d8[0x40];
    game_stl::String Text_36;
    std::uint8_t Padding_11938[0x10];
    game_stl::String Text_35;
    std::uint8_t Padding_11968[0x10];
    game_stl::String Text_34;
    std::uint8_t Padding_11998[0x10];
    std::uint8_t Named_Objects_1[0x18];
    std::uint8_t String_List_11[0x18];
    std::uint8_t String_List_10[0x18];
    std::uint8_t String_List_9[0x18];
    std::uint8_t Padding_11a08[0x8];
    game_stl::String Text_33;
    std::uint8_t Padding_11a30[0x4];
    std::uint8_t Empty_Member_14[0x1];
    std::uint8_t Padding_11a35[0x13];
    game_stl::String Text_32;
    std::uint8_t Padding_11a68[0x4];
    std::uint8_t Empty_Member_13[0x1];
    std::uint8_t Padding_11a6d[0xf];
    std::uint8_t Empty_Member_12[0x1];
    std::uint8_t Padding_11a7d[0xf];
    std::uint8_t Empty_Member_11[0x1];
    std::uint8_t Padding_11a8d[0xf];
    std::uint8_t Empty_Member_10[0x1];
    std::uint8_t Padding_11a9d[0xf];
    std::uint8_t Empty_Member_9[0x1];
    std::uint8_t Padding_11aad[0xf];
    std::uint8_t Empty_Member_8[0x1];
    std::uint8_t Padding_11abd[0xf];
    std::uint8_t Empty_Member_7[0x1];
    std::uint8_t Padding_11acd[0xf];
    std::uint8_t Empty_Member_6[0x1];
    std::uint8_t Padding_11add[0xf];
    std::uint8_t Empty_Member_5[0x1];
    std::uint8_t Padding_11aed[0xf];
    std::uint8_t Empty_Member_4[0x1];
    std::uint8_t Padding_11afd[0x13];
    game_stl::String Text_31;
    std::uint8_t Padding_11b30[0x18];
    game_stl::String Text_30;
    game_stl::String Text_29;
    game_stl::String Text_28;
    game_stl::String Text_27;
    game_stl::String Text_26;
    game_stl::String Text_25;
    game_stl::String Text_24;
    game_stl::String Text_23;
    game_stl::String Text_22;
    game_stl::String Text_21;
    game_stl::String Text_20;
    game_stl::String Text_19;
    game_stl::String Text_18;
    game_stl::String Text_17;
    game_stl::String Text_16;
    game_stl::String Text_15;
    game_stl::String Text_14;
    game_stl::String Text_13;
    game_stl::String Text_12;
    game_stl::String Text_11;
    game_stl::String Text_10;
    game_stl::String Text_9;
    game_stl::String Text_8;
    std::uint8_t Padding_11e28[0x1c];
    std::uint8_t Empty_Member_3[0x1];
    std::uint8_t Padding_11e45[0x13];
    std::uint8_t Empty_Member_2[0x1];
    std::uint8_t Padding_11e59[0x47];
    std::uint8_t Integers_1[0x18];
    std::uint8_t Padding_11eb8[0x18];
    std::uint8_t Pointers_4[0x18];
    std::uint8_t Pointers_3[0x18];
    std::uint8_t Pointers_2[0x18];
    std::uint8_t Pointers_1[0x18];
    void* Owned_4;
    std::uint8_t Padding_11f38[0x8];
    void* Owned_3;
    std::uint8_t Padding_11f48[0x14];
    std::uint8_t Empty_Member_1[0x1];
    std::uint8_t Padding_11f5d[0x23];
    std::uint8_t String_List_8[0x18];
    std::uint8_t String_List_7[0x18];
    std::uint8_t String_List_6[0x18];
    std::uint8_t String_List_5[0x18];
    std::uint8_t String_List_4[0x18];
    std::uint8_t String_List_3[0x18];
    std::uint8_t String_List_2[0x18];
    std::uint8_t String_List_1[0x18];
    void* Owned_2;
    std::uint8_t Padding_12048[0x8];
    game_stl::String Text_7;
    game_stl::String Text_6;
    std::uint8_t Padding_12090[0x8];
    void* Owned_1;
    std::uint8_t Padding_120a0[0x18];
    std::uint8_t Lookup_2[0x40];
    std::uint8_t Lookup_1[0x40];
    std::uint8_t Padding_12138[0x10];
    game_stl::String Text_5;
    game_stl::String Text_4;
    game_stl::String Text_3;
    game_stl::String Text_2;
    game_stl::String Text_1;
};
static_assert(offsetof(Game_Constants_Storage, Text_66) == 0x10);
static_assert(offsetof(Game_Constants_Storage, Text_65) == 0x50);
static_assert(offsetof(Game_Constants_Storage, Text_64) == 0x70);
static_assert(offsetof(Game_Constants_Storage, Text_63) == 0x90);
static_assert(offsetof(Game_Constants_Storage, Text_62) == 0xb0);
static_assert(offsetof(Game_Constants_Storage, Text_61) == 0xd0);
static_assert(offsetof(Game_Constants_Storage, Linear_Interpolator_1) == 0x128);
static_assert(offsetof(Game_Constants_Storage, Interpolator_2) == 0x150);
static_assert(offsetof(Game_Constants_Storage, Samples_2) == 0x160);
static_assert(offsetof(Game_Constants_Storage, Owned_8) == 0x1d0);
static_assert(offsetof(Game_Constants_Storage, Owned_7) == 0x1e0);
static_assert(offsetof(Game_Constants_Storage, Owned_6) == 0x1f0);
static_assert(offsetof(Game_Constants_Storage, Owned_5) == 0x200);
static_assert(offsetof(Game_Constants_Storage, Text_60) == 0x210);
static_assert(offsetof(Game_Constants_Storage, Text_59) == 0x230);
static_assert(offsetof(Game_Constants_Storage, Text_58) == 0x250);
static_assert(offsetof(Game_Constants_Storage, Text_57) == 0x300);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_44) == 0x324);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_43) == 0x334);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_42) == 0x344);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_41) == 0x360);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_40) == 0x370);
static_assert(offsetof(Game_Constants_Storage, Text_56) == 0x380);
static_assert(offsetof(Game_Constants_Storage, Text_55) == 0x3a8);
static_assert(offsetof(Game_Constants_Storage, Text_54) == 0x3d0);
static_assert(offsetof(Game_Constants_Storage, Text_53) == 0x3f8);
static_assert(offsetof(Game_Constants_Storage, Text_52) == 0x420);
static_assert(offsetof(Game_Constants_Storage, Text_51) == 0x448);
static_assert(offsetof(Game_Constants_Storage, Text_50) == 0x470);
static_assert(offsetof(Game_Constants_Storage, Text_49) == 0x498);
static_assert(offsetof(Game_Constants_Storage, Text_48) == 0x4c0);
static_assert(offsetof(Game_Constants_Storage, Text_47) == 0x4e8);
static_assert(offsetof(Game_Constants_Storage, Text_46) == 0x510);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_39) == 0x534);
static_assert(offsetof(Game_Constants_Storage, Text_45) == 0x548);
static_assert(offsetof(Game_Constants_Storage, String_List_125) == 0x600);
static_assert(offsetof(Game_Constants_Storage, String_List_124) == 0x620);
static_assert(offsetof(Game_Constants_Storage, String_List_123) == 0x638);
static_assert(offsetof(Game_Constants_Storage, String_List_122) == 0x650);
static_assert(offsetof(Game_Constants_Storage, String_List_121) == 0x668);
static_assert(offsetof(Game_Constants_Storage, String_List_120) == 0x680);
static_assert(offsetof(Game_Constants_Storage, String_List_119) == 0x698);
static_assert(offsetof(Game_Constants_Storage, String_List_118) == 0x6b0);
static_assert(offsetof(Game_Constants_Storage, String_List_117) == 0x6c8);
static_assert(offsetof(Game_Constants_Storage, String_List_116) == 0x6e0);
static_assert(offsetof(Game_Constants_Storage, String_List_115) == 0x700);
static_assert(offsetof(Game_Constants_Storage, String_List_114) == 0x718);
static_assert(offsetof(Game_Constants_Storage, String_List_113) == 0x730);
static_assert(offsetof(Game_Constants_Storage, String_List_112) == 0x748);
static_assert(offsetof(Game_Constants_Storage, String_List_111) == 0x760);
static_assert(offsetof(Game_Constants_Storage, String_List_110) == 0x778);
static_assert(offsetof(Game_Constants_Storage, String_List_109) == 0x790);
static_assert(offsetof(Game_Constants_Storage, String_List_108) == 0x7a8);
static_assert(offsetof(Game_Constants_Storage, String_List_107) == 0x7c0);
static_assert(offsetof(Game_Constants_Storage, String_List_106) == 0x7d8);
static_assert(offsetof(Game_Constants_Storage, String_List_105) == 0x7f0);
static_assert(offsetof(Game_Constants_Storage, String_List_104) == 0x808);
static_assert(offsetof(Game_Constants_Storage, String_List_103) == 0x820);
static_assert(offsetof(Game_Constants_Storage, String_List_102) == 0x838);
static_assert(offsetof(Game_Constants_Storage, String_List_101) == 0x850);
static_assert(offsetof(Game_Constants_Storage, String_List_100) == 0x868);
static_assert(offsetof(Game_Constants_Storage, String_List_99) == 0x880);
static_assert(offsetof(Game_Constants_Storage, String_List_98) == 0x898);
static_assert(offsetof(Game_Constants_Storage, String_List_97) == 0x8b0);
static_assert(offsetof(Game_Constants_Storage, String_List_96) == 0x8c8);
static_assert(offsetof(Game_Constants_Storage, String_List_95) == 0x8e0);
static_assert(offsetof(Game_Constants_Storage, String_List_94) == 0x8f8);
static_assert(offsetof(Game_Constants_Storage, String_List_93) == 0x910);
static_assert(offsetof(Game_Constants_Storage, String_List_92) == 0x928);
static_assert(offsetof(Game_Constants_Storage, String_List_91) == 0x940);
static_assert(offsetof(Game_Constants_Storage, String_List_90) == 0x958);
static_assert(offsetof(Game_Constants_Storage, String_List_89) == 0x970);
static_assert(offsetof(Game_Constants_Storage, String_List_88) == 0x988);
static_assert(offsetof(Game_Constants_Storage, String_List_87) == 0x9a0);
static_assert(offsetof(Game_Constants_Storage, String_List_86) == 0x9b8);
static_assert(offsetof(Game_Constants_Storage, String_List_85) == 0x9d0);
static_assert(offsetof(Game_Constants_Storage, String_List_84) == 0x9e8);
static_assert(offsetof(Game_Constants_Storage, String_List_83) == 0xa00);
static_assert(offsetof(Game_Constants_Storage, String_List_82) == 0xa18);
static_assert(offsetof(Game_Constants_Storage, String_List_81) == 0xa30);
static_assert(offsetof(Game_Constants_Storage, String_List_80) == 0xa48);
static_assert(offsetof(Game_Constants_Storage, String_List_79) == 0xa60);
static_assert(offsetof(Game_Constants_Storage, String_List_78) == 0xa78);
static_assert(offsetof(Game_Constants_Storage, String_List_77) == 0xa90);
static_assert(offsetof(Game_Constants_Storage, String_List_76) == 0xaa8);
static_assert(offsetof(Game_Constants_Storage, String_List_75) == 0xac0);
static_assert(offsetof(Game_Constants_Storage, String_List_74) == 0xad8);
static_assert(offsetof(Game_Constants_Storage, String_List_73) == 0xaf0);
static_assert(offsetof(Game_Constants_Storage, String_List_72) == 0xb08);
static_assert(offsetof(Game_Constants_Storage, String_List_71) == 0xb20);
static_assert(offsetof(Game_Constants_Storage, String_List_70) == 0xb38);
static_assert(offsetof(Game_Constants_Storage, String_List_69) == 0xb50);
static_assert(offsetof(Game_Constants_Storage, String_List_68) == 0xb68);
static_assert(offsetof(Game_Constants_Storage, String_List_67) == 0xb80);
static_assert(offsetof(Game_Constants_Storage, String_List_66) == 0xb98);
static_assert(offsetof(Game_Constants_Storage, String_List_65) == 0xbb0);
static_assert(offsetof(Game_Constants_Storage, String_List_64) == 0xbc8);
static_assert(offsetof(Game_Constants_Storage, String_List_63) == 0xbe0);
static_assert(offsetof(Game_Constants_Storage, String_List_62) == 0xbf8);
static_assert(offsetof(Game_Constants_Storage, String_List_61) == 0xc10);
static_assert(offsetof(Game_Constants_Storage, String_List_60) == 0xc28);
static_assert(offsetof(Game_Constants_Storage, String_List_59) == 0xc40);
static_assert(offsetof(Game_Constants_Storage, String_List_58) == 0xc58);
static_assert(offsetof(Game_Constants_Storage, String_List_57) == 0xc70);
static_assert(offsetof(Game_Constants_Storage, String_List_56) == 0xc88);
static_assert(offsetof(Game_Constants_Storage, String_List_55) == 0xca0);
static_assert(offsetof(Game_Constants_Storage, String_List_54) == 0xcb8);
static_assert(offsetof(Game_Constants_Storage, String_List_53) == 0xcd0);
static_assert(offsetof(Game_Constants_Storage, String_List_52) == 0xce8);
static_assert(offsetof(Game_Constants_Storage, String_List_51) == 0xd00);
static_assert(offsetof(Game_Constants_Storage, String_List_50) == 0xd18);
static_assert(offsetof(Game_Constants_Storage, String_List_49) == 0xd30);
static_assert(offsetof(Game_Constants_Storage, String_List_48) == 0xd48);
static_assert(offsetof(Game_Constants_Storage, String_List_47) == 0xd60);
static_assert(offsetof(Game_Constants_Storage, String_List_46) == 0xd78);
static_assert(offsetof(Game_Constants_Storage, String_List_45) == 0xd90);
static_assert(offsetof(Game_Constants_Storage, String_List_44) == 0xda8);
static_assert(offsetof(Game_Constants_Storage, String_List_43) == 0xdc0);
static_assert(offsetof(Game_Constants_Storage, String_List_42) == 0xdd8);
static_assert(offsetof(Game_Constants_Storage, String_List_41) == 0xdf0);
static_assert(offsetof(Game_Constants_Storage, String_List_40) == 0xe08);
static_assert(offsetof(Game_Constants_Storage, String_List_39) == 0xe20);
static_assert(offsetof(Game_Constants_Storage, String_List_38) == 0xe38);
static_assert(offsetof(Game_Constants_Storage, String_List_37) == 0xe50);
static_assert(offsetof(Game_Constants_Storage, String_List_36) == 0xe68);
static_assert(offsetof(Game_Constants_Storage, String_List_35) == 0xe80);
static_assert(offsetof(Game_Constants_Storage, String_List_34) == 0xe98);
static_assert(offsetof(Game_Constants_Storage, String_List_33) == 0xeb0);
static_assert(offsetof(Game_Constants_Storage, String_List_32) == 0xec8);
static_assert(offsetof(Game_Constants_Storage, String_List_31) == 0xee0);
static_assert(offsetof(Game_Constants_Storage, String_List_30) == 0xef8);
static_assert(offsetof(Game_Constants_Storage, String_List_29) == 0xf10);
static_assert(offsetof(Game_Constants_Storage, String_List_28) == 0xf28);
static_assert(offsetof(Game_Constants_Storage, String_List_27) == 0xf40);
static_assert(offsetof(Game_Constants_Storage, String_List_26) == 0xf58);
static_assert(offsetof(Game_Constants_Storage, String_List_25) == 0xf70);
static_assert(offsetof(Game_Constants_Storage, String_List_24) == 0xf88);
static_assert(offsetof(Game_Constants_Storage, String_List_23) == 0xfa0);
static_assert(offsetof(Game_Constants_Storage, Text_44) == 0xfb8);
static_assert(offsetof(Game_Constants_Storage, String_List_22) == 0xfd8);
static_assert(offsetof(Game_Constants_Storage, String_List_21) == 0xff0);
static_assert(offsetof(Game_Constants_Storage, String_List_20) == 0x1008);
static_assert(offsetof(Game_Constants_Storage, String_List_19) == 0x1020);
static_assert(offsetof(Game_Constants_Storage, String_List_18) == 0x1038);
static_assert(offsetof(Game_Constants_Storage, String_List_17) == 0x1050);
static_assert(offsetof(Game_Constants_Storage, String_List_16) == 0x1068);
static_assert(offsetof(Game_Constants_Storage, String_List_15) == 0x1080);
static_assert(offsetof(Game_Constants_Storage, String_List_14) == 0x1098);
static_assert(offsetof(Game_Constants_Storage, String_List_13) == 0x10b0);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_38) == 0x110c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_37) == 0x111c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_36) == 0x112c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_35) == 0x113c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_34) == 0x114c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_33) == 0x115c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_32) == 0x116c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_31) == 0x117c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_30) == 0x118c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_29) == 0x119c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_28) == 0x11ac);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_27) == 0x1250);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_26) == 0x1260);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_25) == 0x1270);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_24) == 0x1280);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_23) == 0x12a0);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_22) == 0x12b0);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_21) == 0x12c0);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_20) == 0x12d0);
static_assert(offsetof(Game_Constants_Storage, Text_43) == 0x12e0);
static_assert(offsetof(Game_Constants_Storage, Text_42) == 0x1300);
static_assert(offsetof(Game_Constants_Storage, Text_41) == 0x1320);
static_assert(offsetof(Game_Constants_Storage, Text_40) == 0x1340);
static_assert(offsetof(Game_Constants_Storage, Text_39) == 0x1360);
static_assert(offsetof(Game_Constants_Storage, Texts_6) == 0x1380);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_19) == 0x13c4);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_18) == 0x13d4);
static_assert(offsetof(Game_Constants_Storage, Texts_5) == 0x15e8);
static_assert(offsetof(Game_Constants_Storage, Values_3) == 0x1600);
static_assert(offsetof(Game_Constants_Storage, Texts_4) == 0x1618);
static_assert(offsetof(Game_Constants_Storage, Texts_3) == 0x1630);
static_assert(offsetof(Game_Constants_Storage, Integers_3) == 0x1648);
static_assert(offsetof(Game_Constants_Storage, Texts_2) == 0x1660);
static_assert(offsetof(Game_Constants_Storage, Texts_1) == 0x1678);
static_assert(offsetof(Game_Constants_Storage, Records_1) == 0x1690);
static_assert(offsetof(Game_Constants_Storage, Values_2) == 0x16b0);
static_assert(offsetof(Game_Constants_Storage, Values_1) == 0x16d0);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_17) == 0x116e8);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_16) == 0x116f8);
static_assert(offsetof(Game_Constants_Storage, Text_38) == 0x11750);
static_assert(offsetof(Game_Constants_Storage, String_List_12) == 0x117b0);
static_assert(offsetof(Game_Constants_Storage, Integers_2) == 0x117d0);
static_assert(offsetof(Game_Constants_Storage, Interpolator_1) == 0x117f0);
static_assert(offsetof(Game_Constants_Storage, Samples_1) == 0x11800);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_15) == 0x11828);
static_assert(offsetof(Game_Constants_Storage, Text_37) == 0x118b8);
static_assert(offsetof(Game_Constants_Storage, Text_36) == 0x11918);
static_assert(offsetof(Game_Constants_Storage, Text_35) == 0x11948);
static_assert(offsetof(Game_Constants_Storage, Text_34) == 0x11978);
static_assert(offsetof(Game_Constants_Storage, Named_Objects_1) == 0x119a8);
static_assert(offsetof(Game_Constants_Storage, String_List_11) == 0x119c0);
static_assert(offsetof(Game_Constants_Storage, String_List_10) == 0x119d8);
static_assert(offsetof(Game_Constants_Storage, String_List_9) == 0x119f0);
static_assert(offsetof(Game_Constants_Storage, Text_33) == 0x11a10);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_14) == 0x11a34);
static_assert(offsetof(Game_Constants_Storage, Text_32) == 0x11a48);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_13) == 0x11a6c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_12) == 0x11a7c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_11) == 0x11a8c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_10) == 0x11a9c);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_9) == 0x11aac);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_8) == 0x11abc);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_7) == 0x11acc);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_6) == 0x11adc);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_5) == 0x11aec);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_4) == 0x11afc);
static_assert(offsetof(Game_Constants_Storage, Text_31) == 0x11b10);
static_assert(offsetof(Game_Constants_Storage, Text_30) == 0x11b48);
static_assert(offsetof(Game_Constants_Storage, Text_29) == 0x11b68);
static_assert(offsetof(Game_Constants_Storage, Text_28) == 0x11b88);
static_assert(offsetof(Game_Constants_Storage, Text_27) == 0x11ba8);
static_assert(offsetof(Game_Constants_Storage, Text_26) == 0x11bc8);
static_assert(offsetof(Game_Constants_Storage, Text_25) == 0x11be8);
static_assert(offsetof(Game_Constants_Storage, Text_24) == 0x11c08);
static_assert(offsetof(Game_Constants_Storage, Text_23) == 0x11c28);
static_assert(offsetof(Game_Constants_Storage, Text_22) == 0x11c48);
static_assert(offsetof(Game_Constants_Storage, Text_21) == 0x11c68);
static_assert(offsetof(Game_Constants_Storage, Text_20) == 0x11c88);
static_assert(offsetof(Game_Constants_Storage, Text_19) == 0x11ca8);
static_assert(offsetof(Game_Constants_Storage, Text_18) == 0x11cc8);
static_assert(offsetof(Game_Constants_Storage, Text_17) == 0x11ce8);
static_assert(offsetof(Game_Constants_Storage, Text_16) == 0x11d08);
static_assert(offsetof(Game_Constants_Storage, Text_15) == 0x11d28);
static_assert(offsetof(Game_Constants_Storage, Text_14) == 0x11d48);
static_assert(offsetof(Game_Constants_Storage, Text_13) == 0x11d68);
static_assert(offsetof(Game_Constants_Storage, Text_12) == 0x11d88);
static_assert(offsetof(Game_Constants_Storage, Text_11) == 0x11da8);
static_assert(offsetof(Game_Constants_Storage, Text_10) == 0x11dc8);
static_assert(offsetof(Game_Constants_Storage, Text_9) == 0x11de8);
static_assert(offsetof(Game_Constants_Storage, Text_8) == 0x11e08);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_3) == 0x11e44);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_2) == 0x11e58);
static_assert(offsetof(Game_Constants_Storage, Integers_1) == 0x11ea0);
static_assert(offsetof(Game_Constants_Storage, Pointers_4) == 0x11ed0);
static_assert(offsetof(Game_Constants_Storage, Pointers_3) == 0x11ee8);
static_assert(offsetof(Game_Constants_Storage, Pointers_2) == 0x11f00);
static_assert(offsetof(Game_Constants_Storage, Pointers_1) == 0x11f18);
static_assert(offsetof(Game_Constants_Storage, Owned_4) == 0x11f30);
static_assert(offsetof(Game_Constants_Storage, Owned_3) == 0x11f40);
static_assert(offsetof(Game_Constants_Storage, Empty_Member_1) == 0x11f5c);
static_assert(offsetof(Game_Constants_Storage, String_List_8) == 0x11f80);
static_assert(offsetof(Game_Constants_Storage, String_List_7) == 0x11f98);
static_assert(offsetof(Game_Constants_Storage, String_List_6) == 0x11fb0);
static_assert(offsetof(Game_Constants_Storage, String_List_5) == 0x11fc8);
static_assert(offsetof(Game_Constants_Storage, String_List_4) == 0x11fe0);
static_assert(offsetof(Game_Constants_Storage, String_List_3) == 0x11ff8);
static_assert(offsetof(Game_Constants_Storage, String_List_2) == 0x12010);
static_assert(offsetof(Game_Constants_Storage, String_List_1) == 0x12028);
static_assert(offsetof(Game_Constants_Storage, Owned_2) == 0x12040);
static_assert(offsetof(Game_Constants_Storage, Text_7) == 0x12050);
static_assert(offsetof(Game_Constants_Storage, Text_6) == 0x12070);
static_assert(offsetof(Game_Constants_Storage, Owned_1) == 0x12098);
static_assert(offsetof(Game_Constants_Storage, Lookup_2) == 0x120b8);
static_assert(offsetof(Game_Constants_Storage, Lookup_1) == 0x120f8);
static_assert(offsetof(Game_Constants_Storage, Text_5) == 0x12148);
static_assert(offsetof(Game_Constants_Storage, Text_4) == 0x12168);
static_assert(offsetof(Game_Constants_Storage, Text_3) == 0x12188);
static_assert(offsetof(Game_Constants_Storage, Text_2) == 0x121a8);
static_assert(offsetof(Game_Constants_Storage, Text_1) == 0x121c8);
}
namespace leaf {
// Sole direct caller 0x1407ef150 ignores rax; the final string tidy is void.
void Destroy_Game_Constants_Members_UR(void* self) {
    struct Faction_Guard {void* Owner;~Faction_Guard(){engine::factions::Unbind_Configuration(Owner);}} faction_guard{self};
    struct Modal_Guard {void* Owner;~Modal_Guard(){engine::config::Destroy_Modal_Configuration(Owner);}} modal_guard{self};
    struct Production_Guard {void* Owner;~Production_Guard(){engine::config::Destroy_Production_Configuration(Owner);}} production_guard{self};
    struct Multiplayer_Guard {void* Owner;~Multiplayer_Guard(){engine::config::Destroy_Multiplayer_Configuration(Owner);}} multiplayer_guard{self};
    struct Perception_Guard {void* Owner;~Perception_Guard(){engine::config::Destroy_Perception_Configuration(Owner);}} perception_guard{self};
    auto* constants = static_cast<Game_Constants_Storage*>(self);
    engine::text::Destroy_Startup_Font_Configuration(self);
    game_stl::Tidy(&constants->Text_1);
    game_stl::Tidy(&constants->Text_2);
    game_stl::Tidy(&constants->Text_3);
    game_stl::Tidy(&constants->Text_4);
    game_stl::Tidy(&constants->Text_5);
    engine::config::Destroy_Constants_Hash(constants->Lookup_1);
    engine::config::Destroy_Constants_Hash(constants->Lookup_2);
    Release_Owned_Pointer_Base(&constants->Owned_1);
    game_stl::Tidy(&constants->Text_6);
    game_stl::Tidy(&constants->Text_7);
    Release_Owned_Pointer_Base(&constants->Owned_2);
    String_DynamicVector_Destroy_Body(constants->String_List_1);
    String_DynamicVector_Destroy_Body(constants->String_List_2);
    String_DynamicVector_Destroy_Body(constants->String_List_3);
    String_DynamicVector_Destroy_Body(constants->String_List_4);
    String_DynamicVector_Destroy_Body(constants->String_List_5);
    String_DynamicVector_Destroy_Body(constants->String_List_6);
    String_DynamicVector_Destroy_Body(constants->String_List_7);
    String_DynamicVector_Destroy_Body(constants->String_List_8);

    Release_Owned_Pointer_Base(&constants->Owned_3);
    Release_Owned_Pointer_Base(&constants->Owned_4);
    gameobject::Destroy_Type_Vector(constants->Pointers_1,gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(constants->Pointers_2,gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(constants->Pointers_3,gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(constants->Pointers_4,gameobject::Type_Vector_Kind::Floats);
    engine::modes::Destroy_Indices(reinterpret_cast<foundation::AnyDynamicVector*>(constants->Integers_1));


    game_stl::Tidy(&constants->Text_8);
    game_stl::Tidy(&constants->Text_9);
    game_stl::Tidy(&constants->Text_10);
    game_stl::Tidy(&constants->Text_11);
    game_stl::Tidy(&constants->Text_12);
    game_stl::Tidy(&constants->Text_13);
    game_stl::Tidy(&constants->Text_14);
    game_stl::Tidy(&constants->Text_15);
    game_stl::Tidy(&constants->Text_16);
    game_stl::Tidy(&constants->Text_17);
    game_stl::Tidy(&constants->Text_18);
    game_stl::Tidy(&constants->Text_19);
    game_stl::Tidy(&constants->Text_20);
    game_stl::Tidy(&constants->Text_21);
    game_stl::Tidy(&constants->Text_22);
    game_stl::Tidy(&constants->Text_23);
    game_stl::Tidy(&constants->Text_24);
    game_stl::Tidy(&constants->Text_25);
    game_stl::Tidy(&constants->Text_26);
    game_stl::Tidy(&constants->Text_27);
    game_stl::Tidy(&constants->Text_28);
    game_stl::Tidy(&constants->Text_29);
    game_stl::Tidy(&constants->Text_30);
    game_stl::Tidy(&constants->Text_31);










    game_stl::Tidy(&constants->Text_32);

    game_stl::Tidy(&constants->Text_33);
    String_DynamicVector_Destroy_Body(constants->String_List_9);
    String_DynamicVector_Destroy_Body(constants->String_List_10);
    String_DynamicVector_Destroy_Body(constants->String_List_11);
    Tidy_Owned_Name_Vector_II(constants->Named_Objects_1);
    game_stl::Tidy(&constants->Text_34);
    game_stl::Tidy(&constants->Text_35);
    game_stl::Tidy(&constants->Text_36);
    game_stl::Tidy(&constants->Text_37);

    engine::camera::Delete_Cubic_Interpolator(constants->Interpolator_1,0);
    engine::modes::Destroy_Indices(reinterpret_cast<foundation::AnyDynamicVector*>(constants->Integers_2));
    String_DynamicVector_Destroy_Body(constants->String_List_12);
    game_stl::Tidy(&constants->Text_38);


    engine::config::Destroy_Damage_Configuration(self);
    engine::modes::Destroy_Indices(reinterpret_cast<foundation::AnyDynamicVector*>(constants->Integers_3));
    Tidy_Vector_Of_Strings_IY(constants->Texts_3);
    Tidy_Vector_Of_Strings_IY(constants->Texts_4);
    game_stl::Free_Storage(&constants->Values_3);
    Tidy_Vector_Of_Strings_IY(constants->Texts_5);


    Tidy_Vector_Of_Strings_IY(constants->Texts_6);
    game_stl::Tidy(&constants->Text_39);
    game_stl::Tidy(&constants->Text_40);
    game_stl::Tidy(&constants->Text_41);
    game_stl::Tidy(&constants->Text_42);
    game_stl::Tidy(&constants->Text_43);



















    String_DynamicVector_Destroy_Body(constants->String_List_13);
    String_DynamicVector_Destroy_Body(constants->String_List_14);
    String_DynamicVector_Destroy_Body(constants->String_List_15);
    String_DynamicVector_Destroy_Body(constants->String_List_16);
    String_DynamicVector_Destroy_Body(constants->String_List_17);
    String_DynamicVector_Destroy_Body(constants->String_List_18);
    String_DynamicVector_Destroy_Body(constants->String_List_19);
    String_DynamicVector_Destroy_Body(constants->String_List_20);
    String_DynamicVector_Destroy_Body(constants->String_List_21);
    String_DynamicVector_Destroy_Body(constants->String_List_22);
    game_stl::Tidy(&constants->Text_44);
    String_DynamicVector_Destroy_Body(constants->String_List_23);
    String_DynamicVector_Destroy_Body(constants->String_List_24);
    String_DynamicVector_Destroy_Body(constants->String_List_25);
    String_DynamicVector_Destroy_Body(constants->String_List_26);
    String_DynamicVector_Destroy_Body(constants->String_List_27);
    String_DynamicVector_Destroy_Body(constants->String_List_28);
    String_DynamicVector_Destroy_Body(constants->String_List_29);
    String_DynamicVector_Destroy_Body(constants->String_List_30);
    String_DynamicVector_Destroy_Body(constants->String_List_31);
    String_DynamicVector_Destroy_Body(constants->String_List_32);
    String_DynamicVector_Destroy_Body(constants->String_List_33);
    String_DynamicVector_Destroy_Body(constants->String_List_34);
    String_DynamicVector_Destroy_Body(constants->String_List_35);
    String_DynamicVector_Destroy_Body(constants->String_List_36);
    String_DynamicVector_Destroy_Body(constants->String_List_37);
    String_DynamicVector_Destroy_Body(constants->String_List_38);
    String_DynamicVector_Destroy_Body(constants->String_List_39);
    String_DynamicVector_Destroy_Body(constants->String_List_40);
    String_DynamicVector_Destroy_Body(constants->String_List_41);
    String_DynamicVector_Destroy_Body(constants->String_List_42);
    String_DynamicVector_Destroy_Body(constants->String_List_43);
    String_DynamicVector_Destroy_Body(constants->String_List_44);
    String_DynamicVector_Destroy_Body(constants->String_List_45);
    String_DynamicVector_Destroy_Body(constants->String_List_46);
    String_DynamicVector_Destroy_Body(constants->String_List_47);
    String_DynamicVector_Destroy_Body(constants->String_List_48);
    String_DynamicVector_Destroy_Body(constants->String_List_49);
    String_DynamicVector_Destroy_Body(constants->String_List_50);
    String_DynamicVector_Destroy_Body(constants->String_List_51);
    String_DynamicVector_Destroy_Body(constants->String_List_52);
    String_DynamicVector_Destroy_Body(constants->String_List_53);
    String_DynamicVector_Destroy_Body(constants->String_List_54);
    String_DynamicVector_Destroy_Body(constants->String_List_55);
    String_DynamicVector_Destroy_Body(constants->String_List_56);
    String_DynamicVector_Destroy_Body(constants->String_List_57);
    String_DynamicVector_Destroy_Body(constants->String_List_58);
    String_DynamicVector_Destroy_Body(constants->String_List_59);
    String_DynamicVector_Destroy_Body(constants->String_List_60);
    String_DynamicVector_Destroy_Body(constants->String_List_61);
    String_DynamicVector_Destroy_Body(constants->String_List_62);
    String_DynamicVector_Destroy_Body(constants->String_List_63);
    String_DynamicVector_Destroy_Body(constants->String_List_64);
    String_DynamicVector_Destroy_Body(constants->String_List_65);
    String_DynamicVector_Destroy_Body(constants->String_List_66);
    String_DynamicVector_Destroy_Body(constants->String_List_67);
    String_DynamicVector_Destroy_Body(constants->String_List_68);
    String_DynamicVector_Destroy_Body(constants->String_List_69);
    String_DynamicVector_Destroy_Body(constants->String_List_70);
    String_DynamicVector_Destroy_Body(constants->String_List_71);
    String_DynamicVector_Destroy_Body(constants->String_List_72);
    String_DynamicVector_Destroy_Body(constants->String_List_73);
    String_DynamicVector_Destroy_Body(constants->String_List_74);
    String_DynamicVector_Destroy_Body(constants->String_List_75);
    String_DynamicVector_Destroy_Body(constants->String_List_76);
    String_DynamicVector_Destroy_Body(constants->String_List_77);
    String_DynamicVector_Destroy_Body(constants->String_List_78);
    String_DynamicVector_Destroy_Body(constants->String_List_79);
    String_DynamicVector_Destroy_Body(constants->String_List_80);
    String_DynamicVector_Destroy_Body(constants->String_List_81);
    String_DynamicVector_Destroy_Body(constants->String_List_82);
    String_DynamicVector_Destroy_Body(constants->String_List_83);
    String_DynamicVector_Destroy_Body(constants->String_List_84);
    String_DynamicVector_Destroy_Body(constants->String_List_85);
    String_DynamicVector_Destroy_Body(constants->String_List_86);
    String_DynamicVector_Destroy_Body(constants->String_List_87);
    String_DynamicVector_Destroy_Body(constants->String_List_88);
    String_DynamicVector_Destroy_Body(constants->String_List_89);
    String_DynamicVector_Destroy_Body(constants->String_List_90);
    String_DynamicVector_Destroy_Body(constants->String_List_91);
    String_DynamicVector_Destroy_Body(constants->String_List_92);
    String_DynamicVector_Destroy_Body(constants->String_List_93);
    String_DynamicVector_Destroy_Body(constants->String_List_94);
    String_DynamicVector_Destroy_Body(constants->String_List_95);
    String_DynamicVector_Destroy_Body(constants->String_List_96);
    String_DynamicVector_Destroy_Body(constants->String_List_97);
    String_DynamicVector_Destroy_Body(constants->String_List_98);
    String_DynamicVector_Destroy_Body(constants->String_List_99);
    String_DynamicVector_Destroy_Body(constants->String_List_100);
    String_DynamicVector_Destroy_Body(constants->String_List_101);
    String_DynamicVector_Destroy_Body(constants->String_List_102);
    String_DynamicVector_Destroy_Body(constants->String_List_103);
    String_DynamicVector_Destroy_Body(constants->String_List_104);
    String_DynamicVector_Destroy_Body(constants->String_List_105);
    String_DynamicVector_Destroy_Body(constants->String_List_106);
    String_DynamicVector_Destroy_Body(constants->String_List_107);
    String_DynamicVector_Destroy_Body(constants->String_List_108);
    String_DynamicVector_Destroy_Body(constants->String_List_109);
    String_DynamicVector_Destroy_Body(constants->String_List_110);
    String_DynamicVector_Destroy_Body(constants->String_List_111);
    String_DynamicVector_Destroy_Body(constants->String_List_112);
    String_DynamicVector_Destroy_Body(constants->String_List_113);
    String_DynamicVector_Destroy_Body(constants->String_List_114);
    String_DynamicVector_Destroy_Body(constants->String_List_115);
    String_DynamicVector_Destroy_Body(constants->String_List_116);
    String_DynamicVector_Destroy_Body(constants->String_List_117);
    String_DynamicVector_Destroy_Body(constants->String_List_118);
    String_DynamicVector_Destroy_Body(constants->String_List_119);
    String_DynamicVector_Destroy_Body(constants->String_List_120);
    String_DynamicVector_Destroy_Body(constants->String_List_121);
    String_DynamicVector_Destroy_Body(constants->String_List_122);
    String_DynamicVector_Destroy_Body(constants->String_List_123);
    String_DynamicVector_Destroy_Body(constants->String_List_124);
    String_DynamicVector_Destroy_Body(constants->String_List_125);
    game_stl::Tidy(&constants->Text_45);

    game_stl::Tidy(&constants->Text_46);
    game_stl::Tidy(&constants->Text_47);
    game_stl::Tidy(&constants->Text_48);
    game_stl::Tidy(&constants->Text_49);
    game_stl::Tidy(&constants->Text_50);
    game_stl::Tidy(&constants->Text_51);
    game_stl::Tidy(&constants->Text_52);
    game_stl::Tidy(&constants->Text_53);
    Tidy_String_Member_Entry(&constants->Text_54);
    Tidy_String_Member_Entry(&constants->Text_55);
    Tidy_String_Member_Entry(&constants->Text_56);





    Tidy_String_Member_Entry(&constants->Text_57);
    Tidy_String_Member_Entry(&constants->Text_58);
    Tidy_String_Member_Entry(&constants->Text_59);
    Tidy_String_Member_Entry(&constants->Text_60);
    Release_Owned_Pointer_Base(&constants->Owned_5);
    Release_Owned_Pointer_Base(&constants->Owned_6);
    Release_Owned_Pointer_Base(&constants->Owned_7);
    Release_Owned_Pointer_Base(&constants->Owned_8);
    engine::camera::Delete_Cubic_Interpolator(constants->Interpolator_2,0);
    Linear_Interpolator_Destroy_JL(constants->Linear_Interpolator_1);
    Tidy_String_Member_Entry(&constants->Text_61);
    Tidy_String_Member_Entry(&constants->Text_62);
    Tidy_String_Member_Entry(&constants->Text_63);
    Tidy_String_Member_Entry(&constants->Text_64);
    Tidy_String_Member_Entry(&constants->Text_65);
    Tidy_String_Member_Entry(&constants->Text_66);
}
void Destroy_Game_Constants_UR(void* self) {
    // Preserve the recovered reset;direct cleanup also runs if reset throws.
    struct Cleanup {void* Owner;~Cleanup(){Destroy_Game_Constants_Members_UR(Owner);}} cleanup{self};
    Reset_Game_Constants_UK(self);
}
REIMPL_REPLACE(0x1402c5b30, leaf::Destroy_Game_Constants_UR);
}

namespace {
static_assert(offsetof(Mutex_State, Handle) == 0x0);
static_assert(offsetof(Mutex_State, Owner) == 0x8);
static_assert(offsetof(Music_Bucket, First) == 0x0);
static_assert(offsetof(Music_Bucket, Last) == 0x8);
static_assert(offsetof(Tooltip_Vector, Data) == 0x8);
static_assert(offsetof(Tooltip_Vector, Count) == 0x10);
static_assert(offsetof(Tooltip_Vector, Capacity) == 0x14);
static_assert(offsetof(Membership_Node, Next) == 0x0);
static_assert(offsetof(Membership_Node, Previous) == 0x8);
static_assert(offsetof(Grid_Cell, Vtable) == 0x0);
static_assert(offsetof(Hex_Record, A) == 0x0);
static_assert(offsetof(Hex_Record, B) == 0x4);
static_assert(offsetof(Hex_Record, C) == 0x8);
static_assert(offsetof(Hex_Record, D) == 0xc);
static_assert(offsetof(Score_Node, Next) == 0x0);
static_assert(offsetof(Score_Node, Link) == 0x10);
static_assert(offsetof(Score_List, Vtable) == 0x0);
}

namespace {
static_assert(offsetof(Tooltip_Dwords, Data) == 8);
static_assert(offsetof(Tooltip_Dwords, Count) == 0x10);
static_assert(offsetof(Tooltip_Dwords, Capacity) == 0x14);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65d6e0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Read_Production_Income_UR(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}
