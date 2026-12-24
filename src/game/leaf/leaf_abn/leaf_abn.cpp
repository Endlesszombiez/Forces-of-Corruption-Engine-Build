#include "game/saves/dialog_state.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/saves/dialog_target.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/scene_render_settings.hpp"
// Group abn. Names are descriptive where the original name is unknown.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U8 = std::uint8_t;
using I32 = std::int32_t;
using U32 = std::uint32_t;
using UP = std::uintptr_t;
using S = game_stl::String;
using W = game_stl::WString;

template<class Fn> Fn Slot_ABN(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}

// Object/type fields read by 1403c2710; positions are three contiguous floats.
struct Position_ABN { float X, Y, Z; };
static_assert(sizeof(Position_ABN) == 12);
static_assert(offsetof(Position_ABN, X) == 0);
static_assert(offsetof(Position_ABN, Y) == 4);
static_assert(offsetof(Position_ABN, Z) == 8);
struct Display_Type_ABN {
    U8 Pad00[0x27]; U8 Show_Allied; U8 Pad28[0x318-0x28];
    float Radius; float Height; U8 Pad320[0x658-0x320]; float Scale;
};
static_assert(offsetof(Display_Type_ABN, Show_Allied) == 0x27);
static_assert(offsetof(Display_Type_ABN, Radius) == 0x318);
static_assert(offsetof(Display_Type_ABN, Height) == 0x31c);
static_assert(offsetof(Display_Type_ABN, Scale) == 0x658);
struct Blob_ABN { U8 Pad00[0xcc]; U8 Enabled; };
static_assert(offsetof(Blob_ABN, Enabled) == 0xcc);
struct Ground_Displays_ABN {
    U8 Pad00[8]; U8 Enabled; U8 Pad09[7]; void* Renderable;
    void* Allied_Shadow; void* Owned_Shadow; Blob_ABN* Allied_Blob; Blob_ABN* Owned_Blob;
};
static_assert(offsetof(Ground_Displays_ABN, Enabled) == 8);
static_assert(offsetof(Ground_Displays_ABN, Renderable) == 0x10);
static_assert(offsetof(Ground_Displays_ABN, Allied_Shadow) == 0x18);
static_assert(offsetof(Ground_Displays_ABN, Owned_Shadow) == 0x20);
static_assert(offsetof(Ground_Displays_ABN, Allied_Blob) == 0x28);
static_assert(offsetof(Ground_Displays_ABN, Owned_Blob) == 0x30);
struct Display_Object_ABN {
    U8 Pad00[0x58]; I32 Owner; U8 Pad5c[0x78-0x5c]; Position_ABN Position;
    U8 Pad84[0xb0-0x84]; Ground_Displays_ABN* Displays; U8 Padb8[0xf8-0xb8];
    void* Members; U8 Pad100[0x298-0x100]; Display_Type_ABN* Type;
    U8 Pad2a0[0x2b0-0x2a0]; Display_Object_ABN* Parent;
};
static_assert(offsetof(Display_Object_ABN, Owner) == 0x58);
static_assert(offsetof(Display_Object_ABN, Position) == 0x78);
static_assert(offsetof(Display_Object_ABN, Displays) == 0xb0);
static_assert(offsetof(Display_Object_ABN, Members) == 0xf8);
static_assert(offsetof(Display_Object_ABN, Type) == 0x298);
static_assert(offsetof(Display_Object_ABN, Parent) == 0x2b0);
struct Display_Receiver_ABN { U8 Pad00[0x348]; U8 Query_Kind; };
static_assert(offsetof(Display_Receiver_ABN, Query_Kind) == 0x348);
struct Display_Behavior_ABN { U8 Pad00[0x28]; Display_Receiver_ABN* Object; };
static_assert(offsetof(Display_Behavior_ABN, Object) == 0x28);

bool Owned_ABN(void* object) {
    return gameobject::Is_Owned_By_Local_Player(static_cast<GameObjectClass*>(object));
}
bool Allied_Display_ABN(Display_Object_ABN* object) {
    if (Owned_ABN(object)) return true;
    void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->Owner);
    void* local = leaf::Current_Pointer(::players::Primary_Field<void>());
    return leaf::Flag_Table_Is_Clear_For_Entry(owner, local) && object->Type->Show_Allied != 0;
}
bool Displays_Allowed_ABN() {
    return !tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) &&
           *engine::ui::Modal_Field<U8,0x81>() == 0;
}

// SelectAllEventClass (RTTI vtable 14086b020), player id at +24.
struct Select_Event_ABN { U8 Pad00[0x24]; I32 Player; };
static_assert(offsetof(Select_Event_ABN, Player) == 0x24);
struct Select_Object_ABN {
    U8 Pad00[0x50]; U32 Id; U8 Pad54[0x2b0-0x54]; void* Parent;
    U8 Pad2b8[0x387-0x2b8]; U8 Flag387; U8 Pad388[6]; U8 Flag38e;
    U8 Pad38f[2]; U8 Flag391; U8 Flag392;
};
static_assert(offsetof(Select_Object_ABN, Id) == 0x50);
static_assert(offsetof(Select_Object_ABN, Parent) == 0x2b0);
static_assert(offsetof(Select_Object_ABN, Flag387) == 0x387);
static_assert(offsetof(Select_Object_ABN, Flag38e) == 0x38e);
static_assert(offsetof(Select_Object_ABN, Flag391) == 0x391);
static_assert(offsetof(Select_Object_ABN, Flag392) == 0x392);
struct Object_List_ABN { U8 Pad00[8]; Select_Object_ABN** Objects; I32 Count; };
static_assert(offsetof(Object_List_ABN, Objects) == 8);
static_assert(offsetof(Object_List_ABN, Count) == 0x10);
struct Mode_ABN { U8 Pad00[0x18]; void* Registry; U8 Pad20[0x10]; void* Session; };
static_assert(offsetof(Mode_ABN, Registry) == 0x18);
static_assert(offsetof(Mode_ABN, Session) == 0x30);

// PlanetForcePerceptualEvaluatorClass secondary SignalListener at +88;
// the owning object is followed through three +28 links.
struct Link28_ABN { U8 Pad00[0x28]; Link28_ABN* Next; };
static_assert(offsetof(Link28_ABN, Next) == 0x28);
struct Evaluator_Listener_ABN { U8 Pad00[0x18]; Link28_ABN* Owner; };
static_assert(offsetof(Evaluator_Listener_ABN, Owner) == 0x18);
struct Type_Link_ABN { void* Name; Type_Link_ABN* Parent; };
static_assert(offsetof(Type_Link_ABN, Parent) == 8);
struct Signal_Data_ABN { void* Vtable; U8 Pad08[8]; void* Object; };
static_assert(offsetof(Signal_Data_ABN, Object) == 0x10);

// Save-dialog notification: event kind followed by an MSVC std::string.
struct Save_Event_ABN { I32 Kind; U8 Pad04[4]; S Control; };
static_assert(offsetof(Save_Event_ABN, Kind) == 0);
static_assert(offsetof(Save_Event_ABN, Control) == 8);

void Init_Wide_ABN(W* text, UP address, std::uint64_t length) {
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 7;
    leaf::Assign_Wide_Text_TC(text, (engine::saves::Dialog_Wide_Text(address)?engine::saves::Dialog_Wide_Text(address):reimpl::at<const wchar_t>(address)), length);
}
void Init_Narrow_ABN(S* text, UP address, std::uint64_t length) {
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 15;
    leaf::Assign_String_TA(text, (engine::saves::Dialog_Text(address)?engine::saves::Dialog_Text(address):reimpl::at<const char>(address)), length);
}
// The save handler has three inlined 32-byte string allocations. Copy only
// the initialized characters and terminator, retaining the unused heap bytes.
void Init_Allocated_Name_ABN(S* text, UP address, std::uint64_t length) {
    text->Pointer = static_cast<char*>(game_stl::Game_New(32));
    text->Size = length;
    text->Capacity = 31;
    std::memcpy(text->Pointer, (engine::saves::Dialog_Text(address)?engine::saves::Dialog_Text(address):reimpl::at<const char>(address)), static_cast<std::size_t>(length));
    text->Pointer[length] = 0;
}
I32 Save_Window_ABN() { return engine::saves::Save_Dialog().Dialog; }
void* Dialog_Manager_ABN() { return engine::ui::Primary_GUI_Field<void,0>(); }
void Close_Save_Dialog_ABN() {
    // Recovered static-family instance; no header declares an entry point.
    reimpl::original<void (*)()>(0x1400dd690)();
}
void Play_Save_Hint_ABN(bool inlined) {
    S sound;
    if (inlined) Init_Allocated_Name_ABN(&sound, 0x1408054b8, 0x11);
    else Init_Narrow_ABN(&sound, 0x1408054b8, 0x11);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &sound, 0.0f, 0, 0);
    game_stl::Tidy(&sound);
    // IAT entry 1407fd900 is winmm!timeGetTime (original indirect calls
    // 1400deb88/1400df042/1400df45b, no arguments, DWORD result).
    const U32 now = engine::timing::Clock_Ticks();
    leaf::Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), now - engine::timing::Clock_Origin(),
                               *engine::simulation::Synchronizer_Field<U32,0x0>(), 3);
}
void Save_From_Edit_ABN(bool enter_key) {
    W name;
    name.Pointer = nullptr;
    name.Size = 0;
    name.Capacity = 7;
    S key;
    Init_Allocated_Name_ABN(&key, 0x140816908, 0x17);
    leaf::Get_Gadget_Wide_Name_TY(Dialog_Manager_ABN(), Save_Window_ABN(), reinterpret_cast<const std::string*>(&key), &name);
    game_stl::Tidy(&key);
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        leaf::Save_From_Name_Dialog_ABM(0);
    } else if (name.Size != 0 && !engine::ui::Deferred_Dialog().Active && engine::saves::Prepare_Manual_Save(name)) {
        S custom;
        Init_Allocated_Name_ABN(&custom, 0x140815488, 0x14);
        W right, center, left, caption;
        Init_Wide_ABN(&right, 0x1407ff7e8, 0);
        // Enter (kind 6) initializes center then left; button (kind 1)
        // initializes left then center. Preserve that call order.
        if (enter_key) {
            Init_Wide_ABN(&center, 0x1407ff7e8, 0);
            Init_Wide_ABN(&left, 0x1407ff7e8, 0);
        } else {
            Init_Wide_ABN(&left, 0x1407ff7e8, 0);
            Init_Wide_ABN(&center, 0x1407ff7e8, 0);
        }
        Init_Wide_ABN(&caption, 0x140816980, 0x18);
        leaf::Show_Dialog_Box_VC(reinterpret_cast<UP>(reinterpret_cast<void*>(reimpl::original<void(*)(std::int32_t)>(0x1400e0aa0))), &caption, &left, &center, &right,
                                 nullptr, nullptr, nullptr, &custom, 0);
        game_stl::Tidy(&caption);
        game_stl::Tidy(&left);
        game_stl::Tidy(&center);
        game_stl::Tidy(&right);
        Play_Save_Hint_ABN(enter_key);
        engine::saves::Save_Dialog().Confirmation = 1;
        game_stl::Tidy(&custom);
    }
    game_stl::Tidy(&name);
}
bool Control_Equals_ABN(const S& control, UP address, std::uint64_t length) {
    return control.Size == length &&
           foundation::Compare_Byte_Spans(
               control.c_str(), (engine::saves::Dialog_Text(address)?engine::saves::Dialog_Text(address):reimpl::at<const char>(address)), static_cast<std::size_t>(length)) == 0;
}
}

namespace leaf {
void Save_Dialog_Event_ABN(void* event_pointer) {
    // Rule 15: event callback registered at 1400dd04c; all returns are void.
    auto* event = static_cast<Save_Event_ABN*>(event_pointer);
    if (engine::saves::Save_Dialog().Confirmation != 0 && engine::ui::Deferred_Dialog_Ready()) {
        Save_From_Name_Dialog_ABM(1);
        engine::saves::Save_Dialog().Confirmation = 0;
    }
    if (!Back_Entry_Has_Id(Dialog_Manager_ABN(), Save_Window_ABN())) return;
    switch (event->Kind) {
    case 0:
        Close_Save_Dialog_ABN();
        return;
    case 12: {
        W selected;
        selected.Pointer = nullptr;
        selected.Size = 0;
        selected.Capacity = 7;
        S key;
        Init_Narrow_ABN(&key, 0x1408153e8, 0x12);
        const I32 index = static_cast<I32>(Read_Entry_Wide_Text_BP(Dialog_Manager_ABN(), Save_Window_ABN(),
            reinterpret_cast<const std::string*>(&key), &selected, nullptr, nullptr, nullptr));
        game_stl::Tidy(&key);
        if (index != -1 && index != engine::saves::Save_Dialog().Selected) {
            engine::saves::Save_Dialog().Selected = index;
            W indexed_name;
            // The callee constructs a 0x20-byte wstring and writes 16 bytes
            // to the distinct bounds local ([rbp-50 .. rbp-40)).
            float bounds[4];
            Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(), &indexed_name, index, bounds);
            if (index != engine::saves::Save_Dialog().New_Slot) {
                if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
                    const auto basename = engine::saves::Listed_Save_Basename(index);
                    Assign_Wide_Text_TC(&indexed_name, basename.c_str(), basename.size());
                }
                Init_Narrow_ABN(&key, 0x140816908, 0x17);
                Set_Named_Control_Text_UC(Dialog_Manager_ABN(), Save_Window_ABN(), &key, &indexed_name);
                game_stl::Tidy(&key);
            } else {
                W empty;
                Init_Wide_ABN(&empty, 0x1407ff7e8, 0);
                Init_Narrow_ABN(&key, 0x140816908, 0x17);
                Set_Named_Control_Text_UC(Dialog_Manager_ABN(), Save_Window_ABN(), &key, &empty);
                game_stl::Tidy(&key);
                game_stl::Tidy(&empty);
            }
            Init_Narrow_ABN(&key, 0x140816908, 0x17);
            Select_Named_Gadget_PC(Dialog_Manager_ABN(), Save_Window_ABN(), &key, 1);
            game_stl::Tidy(&key);
            Tidy_WString_Member_Entry(&indexed_name);
        }
        game_stl::Tidy(&selected);
        return;
    }
    case 6:
        if (!Return_False_SA()) Save_From_Edit_ABN(true);
        return;
    case 1: {
        // Original uses two qword compares and one dword compare here,
        // with no memcmp call (1400dec62..1400dec90).
        bool save = false;
        if (event->Control.Size == 20) {
            const char* text = event->Control.c_str();
            std::uint64_t first, second;
            U32 last;
            std::memcpy(&first, text, 8);
            std::memcpy(&second, text + 8, 8);
            std::memcpy(&last, text + 16, 4);
            save = first == 0x455641535f434449ULL && second == 0x55425f454d41475fULL && last == 0x4e4f5454;
        }
        if (save) Save_From_Edit_ABN(false);
        if (Control_Equals_ABN(event->Control, 0x1408154d8, 0x16)) {
            S key;
            Init_Narrow_ABN(&key, 0x1408153e8, 0x12);
            // The selected-index helper is recovered but has no header.
            const I32 index = engine::ui::Selected_Named_Listbox_Row_Id(Dialog_Manager_ABN(), Save_Window_ABN(), reinterpret_cast<std::string*>(&key));
            game_stl::Tidy(&key);
            if (index != -1 && index != engine::saves::Save_Dialog().New_Slot && engine::ui::Deferred_Dialog().Active == 0) {
                engine::saves::Save_Dialog().Selected = index;
                W right, center, left, caption;
                Init_Wide_ABN(&right, 0x140803080, 0xe);
                Init_Wide_ABN(&center, 0x1407ff7e8, 0);
                Init_Wide_ABN(&left, 0x1408030a0, 0xf);
                Init_Wide_ABN(&caption, 0x1408154f0, 0x13);
                const auto confirm_delete = +[](std::uint32_t button) -> std::uintptr_t {
                    Delete_Save_Confirmation_ACY(static_cast<std::int32_t>(button));
                    return 0;
                };
                Show_Dialog_Box_VC(reinterpret_cast<UP>(confirm_delete), &caption, &left, &center, &right,
                                     nullptr, nullptr, nullptr, nullptr, 0);
                game_stl::Tidy(&caption);
                game_stl::Tidy(&left);
                game_stl::Tidy(&center);
                game_stl::Tidy(&right);
                Play_Save_Hint_ABN(false);
            }
        }
        if (Control_Equals_ABN(event->Control, 0x1408169b8, 0x16) ||
            Control_Equals_ABN(event->Control, 0x1407ffb28, 0x17)) Close_Save_Dialog_ABN();
        return;
    }
    default:
        return;
    }
}
REIMPL_REPLACE(0x1400de420, leaf::Save_Dialog_Event_ABN);

void Update_Object_Ground_Displays_ABN(void* self, void* object) {
    auto* unit = static_cast<Display_Object_ABN*>(object);
    auto* displays = unit->Displays;
    Position_ABN position = unit->Position;
    auto* parent = unit->Parent;
    auto* type = unit->Type;
    const float size = type->Radius * type->Scale;
    // RDX still holds this function's second parameter at 1403c279c.
    if (parent && parent->Members && reimpl::original<bool (*)(void*, void*)>(0x14037a6c0)(parent->Members, object))
        position = parent->Position;
    if (displays->Enabled) {
        if (displays->Renderable) {
            Position_ABN elevated{position.X + 0.0f, position.Y + 0.0f, unit->Type->Height + position.Z};
            void* receiver = displays->Renderable;
            // ASSIGNMENT ruling: slot +30 at 1403c281e takes RCX and RDX
            // (&position). XMM0/1/2 are the components stored into that record.
            Slot_ABN<void (*)(void*, const float*)>(receiver, 6)(receiver, &elevated.X);
            auto* source = static_cast<Display_Behavior_ABN*>(self)->Object;
            float scale = type->Radius * type->Scale;
            if (source->Query_Kind != 0xff) {
                // Signature from call site 1403c2848: RCX receiver, EDX=16;
                // RAX is null-tested. GameObjectClass interface query slot 2.
                void* component = Slot_ABN<void* (*)(void*, U32)>(source, 2)(source, 0x16);
                if (component) scale = reimpl::original<float (*)(void*)>(0x1404051e0)(component);
            }
            Set_Renderable_Scale_PB(displays->Renderable, scale);
        }
        if (displays->Allied_Shadow) {
            const bool allied = Allied_Display_ABN(unit);
            const bool visible = Displays_Allowed_ABN() && allied;
            if (visible) {
                float extent[2]{size, size};
                Position_ABN point = position;
                Update_Terrain_Shadow_Transform_TM(displays->Allied_Shadow, &point.X, 0.0f, extent, 1.0f);
            }
            Set_Byte_2c_Unless_Owner_Thread(displays->Allied_Shadow, static_cast<U8>(visible));
        }
        if (displays->Allied_Blob) {
            const bool allied = Allied_Display_ABN(unit);
            const bool visible = Displays_Allowed_ABN() && allied;
            if (visible) {
                float extent[2]{size, size};
                Position_ABN point = position;
                alBlob_Set_Transform_PK(displays->Allied_Blob, &point.X, 0.0f, extent, 1.0f);
                displays->Allied_Blob->Enabled = 1;
            } else displays->Allied_Blob->Enabled = 0;
        }
    }
    if (displays->Owned_Shadow) {
        const bool visible = Displays_Allowed_ABN() && Owned_ABN(unit);
        if (visible) {
            float extent[2]{size, size};
            Position_ABN point = position;
            Update_Terrain_Shadow_Transform_TM(displays->Owned_Shadow, &point.X, 0.0f, extent, 1.0f);
        }
        Set_Byte_2c_Unless_Owner_Thread(displays->Owned_Shadow, static_cast<U8>(visible));
    }
    if (displays->Owned_Blob) {
        const bool visible = Displays_Allowed_ABN() && Owned_ABN(unit);
        if (visible) {
            float extent[2]{size, size};
            Position_ABN point = position;
            alBlob_Set_Transform_PK(displays->Owned_Blob, &point.X, 0.0f, extent, 1.0f);
            displays->Owned_Blob->Enabled = 1;
        } else displays->Owned_Blob->Enabled = 0;
    }
}
REIMPL_REPLACE(0x1403c2710, leaf::Update_Object_Ground_Displays_ABN);

void SelectAllEvent_Execute_ABN(void* self) {
    // ASSIGNMENT ruling / rule 15: residual RAX only, including the tail call.
    auto* event = static_cast<Select_Event_ABN*>(self);
    auto mode = [] { return *engine::modes::Manager_Field<Mode_ABN*,0x38>(); };
    Drain_Player_Object_List_MP(mode()->Registry, event->Player);
    float point[3]{0.0f, 0.0f, 0.0f};
    auto* list = static_cast<Object_List_ABN*>(Filter_Objects_KX(mode()->Registry, 2, event->Player, -1, point, 0.0f, 0x7fffffff, -1));
    const I32 count = list->Count;
    void* session = mode()->Session;
    for (std::int64_t i = 0; i < count; ++i) {
        auto* unit = list->Objects[i];
        if (!unit) continue;
        const U32 id = unit->Id;
        if (session && collision::Session_Contains_Object_Id(session, static_cast<I32>(id))) continue;
        if (unit->Flag391 != 0xff || unit->Flag38e != 0xff || unit->Flag392 != 0xff ||
            unit->Parent || unit->Flag387 != 0xff) continue;
        if (session && collision::Session_Contains_Object_Id(session, static_cast<I32>(id))) continue;
        Lookup_And_Attach_Entry(mode()->Registry, id, event->Player);
    }
    if (event->Player == Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        void* receiver = mode();
        // Signature from call site 14043811d: only RCX is defined after the
        // preceding call; slot 71 (+238) returns a pointer tested in RAX.
        void* paths = Slot_ABN<void* (*)(void*)>(receiver, 71)(receiver);
        if (paths) Update_Path_Displays_VT(paths);
    }
    Clear_Owning_References_UR(engine::pathfinding::Get_Space_Pathfinder());
}
REIMPL_REPLACE(0x140437fa0, leaf::SelectAllEvent_Execute_ABN);

void PlanetForceEvaluator_Receive_Signal_ABN(void* self, UP pass_rdx, U32 signal, void* data) {
    // ASSIGNMENT ruling / rule 15: incoming or residual RAX on every path.
    if (signal != 0xe) {
        Clear_Game_Object_Evaluator_RW(self, pass_rdx, signal, reinterpret_cast<UP>(data));
        return;
    }
    if (!data) return;
    // Signature from call site 1406ddf31: RCX=data; RDX/R8/R9 retain
    // the entry parameters; RAX is a linked type descriptor.
    auto* type = Slot_ABN<Type_Link_ABN* (*)(void*, UP, U32, void*)>(data, 0)(data, pass_rdx, signal, data);
    if (!type) return;
    while (type != engine::signals::Visibility_Data_Type()) {
        type = type->Parent;
        if (!type) return;
    }
    auto* listener = static_cast<Evaluator_Listener_ABN*>(self);
    if (static_cast<Signal_Data_ABN*>(data)->Object == listener->Owner->Next->Next->Next) {
        void* generator = statics::Signal_Generator();
        Dispatch_Optional_Signal_UB(generator, static_cast<U8*>(self) - 0x88, 0xe, reinterpret_cast<UP>(data));
    }
}
REIMPL_REPLACE(0x1406ddf10, leaf::PlanetForceEvaluator_Receive_Signal_ABN);

void Execute_Command_If_Selection_ABN(void* control) {
    // ASSIGNMENT ruling / rule 15: -1 is the tested callee result, not a return.
    if (leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control), 0) != ~std::uint64_t{0})
        Execute_Command_Selection_AAG(engine::ui::Command_Bar_At<void,0x140b27f60>(), control);
}
REIMPL_REPLACE(0x140346d20, leaf::Execute_Command_If_Selection_ABN);
extern "C" void* Owned_Named_Method_140346d20() noexcept {return reinterpret_cast<void*>(&leaf::Execute_Command_If_Selection_ABN);}

void Store_Scene_Color_ABN(const float* color) {
 engine::graphics::Store_Scene_Background(color);
}
}
