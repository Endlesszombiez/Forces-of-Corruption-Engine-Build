#include "game/leaf/leaf_xa/empty_routine.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/ui/menu_state.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/application/startup_settings.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "leaf_api_acb.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/root_class.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/leaf/leaf_abw/leaf_api_abw.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/statics/msvc_stl.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using String = game_stl::String;
using Wide = game_stl::WString;
#define FIELD_ACB(T, M, O) static_assert(offsetof(T, M) == O)

// GameObjectTypeClass name fields, read by 0x14039d8f0.
struct Object_Type_ACB {
    std::uint8_t Unknown00[0x120];
    String Text_Key;
    Wide Display_Name;
};
FIELD_ACB(Object_Type_ACB, Text_Key, 0x120);
FIELD_ACB(Object_Type_ACB, Display_Name, 0x140);
struct Object_Instance_ACB {
    std::uint8_t Unknown00[0x20];
    Object_Type_ACB* Type;
};
FIELD_ACB(Object_Instance_ACB, Type, 0x20);
struct Transport_Data_ACB {
    std::uint8_t Unknown00[8];
    std::uint8_t Objects[0x18];
};
FIELD_ACB(Transport_Data_ACB, Objects, 8);
struct Flagship_Data_ACB {
    std::uint8_t Unknown00[0x18];
    std::uint8_t Objects[0x18];
    std::uint8_t Is_Flagship;
};
FIELD_ACB(Flagship_Data_ACB, Objects, 0x18);
FIELD_ACB(Flagship_Data_ACB, Is_Flagship, 0x30);
// RTTI GameObjectClass, primary vtable 0x1408661b8. Only fields read here.
// Byte slots are the interface indices consumed by Get_Interface (0x140395ac0).
struct Tooltip_Object_ACB {
    void* Vtable;
    std::uint8_t Unknown08[0xc0];
    Transport_Data_ACB* Transport;
    std::uint8_t UnknownD0[0x28];
    Flagship_Data_ACB* Flagship;
    std::uint8_t Unknown100[0x198];
    Object_Type_ACB* Type;
    std::uint8_t Unknown2A0[0x95];
    std::uint8_t Planet_Slot;
    std::uint8_t Fleet_Slot;
    std::uint8_t Transport_Slot;
    std::uint8_t Unknown338[0x10];
    std::uint8_t Team_Slot;
};
FIELD_ACB(Tooltip_Object_ACB, Vtable, 0);
FIELD_ACB(Tooltip_Object_ACB, Transport, 0xc8);
FIELD_ACB(Tooltip_Object_ACB, Flagship, 0xf8);
FIELD_ACB(Tooltip_Object_ACB, Type, 0x298);
FIELD_ACB(Tooltip_Object_ACB, Planet_Slot, 0x335);
FIELD_ACB(Tooltip_Object_ACB, Fleet_Slot, 0x336);
FIELD_ACB(Tooltip_Object_ACB, Transport_Slot, 0x337);
FIELD_ACB(Tooltip_Object_ACB, Team_Slot, 0x348);

// Inlined wstring copy constructor at 0x14039dba4 and 0x14039df0c.
void Copy_Tooltip_Name_ACB(Wide* destination, const Wide* source) {
    destination->Pointer = nullptr;
    destination->Size = 0;
    destination->Capacity = 0;
    const auto length = source->Size;
    const wchar_t* text = source->c_str();
    if (length < 8) {
        destination->Capacity = 7;
        std::memcpy(destination->Buffer, text, 16);
    } else {
        const auto capacity = (std::min)(length | 7ULL, 0x7ffffffffffffffeULL);
        destination->Pointer = static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(destination, capacity + 1));
        std::memmove(destination->Pointer, text, length * 2 + 2);
        destination->Capacity = capacity;
    }
    destination->Size = length;
}

void Append_Percentage_ACB(Wide* name, float ratio) {
    // 0x1408007f0 contains 100.0f. Each mulss precedes the rounding call.
    const auto percentage = leaf::Round_Float_To_Int(ratio * 100.0f);
    char buffer[32]; // [rbp-9,rbp+0x17) in the original.
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, " - %d%%", percentage);
    String narrow;
    narrow.Pointer = nullptr;
    narrow.Size = 0;
    narrow.Capacity = 15;
    leaf::Assign_String_TA(&narrow, buffer, std::strlen(buffer));
    Wide converted;
    auto* result = static_cast<Wide*>(leaf::Construct_Wide_From_UTF8_BP(&converted, reinterpret_cast<const std::string*>(&narrow)));
    leaf::Append_WString_ST(name, result->c_str(), result->Size);
    game_stl::Tidy(&converted);
    game_stl::Tidy(&narrow);
}

// AIGoalSystemClass (RTTI 0x1408bf568). Member spans are delimited by the
// successive member addresses in 0x1406ca4a0; the callees own their layouts.
struct Goal_System_ACB {
    std::uint8_t Unknown00[0x38];
    std::uint8_t Goals[0xa0];
    std::uint8_t Additional_Goals[0xa0];
    std::uint32_t Value178;
    std::uint32_t Value17C;
    std::uint32_t Value180;
    std::uint8_t Flag184;
    std::uint8_t Unknown185[3];
    std::uint32_t Value188;
    std::uint32_t Value18C;
    std::uint8_t Budget_Categories[0x90];
    std::uint8_t Goal_Weights[0x40];
};
FIELD_ACB(Goal_System_ACB, Goals, 0x38);
FIELD_ACB(Goal_System_ACB, Additional_Goals, 0xd8);
FIELD_ACB(Goal_System_ACB, Value178, 0x178);
FIELD_ACB(Goal_System_ACB, Value17C, 0x17c);
FIELD_ACB(Goal_System_ACB, Value180, 0x180);
FIELD_ACB(Goal_System_ACB, Flag184, 0x184);
FIELD_ACB(Goal_System_ACB, Value188, 0x188);
FIELD_ACB(Goal_System_ACB, Value18C, 0x18c);
FIELD_ACB(Goal_System_ACB, Budget_Categories, 0x190);
FIELD_ACB(Goal_System_ACB, Goal_Weights, 0x220);
struct Goal_Name_Node_ACB {
    Goal_Name_Node_ACB* Next;
    Goal_Name_Node_ACB* Previous;
    String Name;
    void* Goal;
};
FIELD_ACB(Goal_Name_Node_ACB, Previous, 8);
FIELD_ACB(Goal_Name_Node_ACB, Name, 0x10);
FIELD_ACB(Goal_Name_Node_ACB, Goal, 0x30);
struct Goal_Name_Bucket_ACB { Goal_Name_Node_ACB* First; Goal_Name_Node_ACB* Last; };
FIELD_ACB(Goal_Name_Bucket_ACB, First, 0);
FIELD_ACB(Goal_Name_Bucket_ACB, Last, 8);
static_assert(sizeof(Goal_Name_Bucket_ACB) == 0x10);
// Global goal directory 0x140b31120, hash map starts at +8.
struct Goal_Directory_ACB {
    std::uint8_t Unknown00[8];
    std::uint64_t Hash_Traits;
    Goal_Name_Node_ACB* Head;
    std::uint64_t Count;
    game_stl::Vector<Goal_Name_Bucket_ACB> Buckets;
    std::uint64_t Mask;
};
FIELD_ACB(Goal_Directory_ACB, Hash_Traits, 8);
FIELD_ACB(Goal_Directory_ACB, Head, 0x10);
FIELD_ACB(Goal_Directory_ACB, Buckets, 0x20);
FIELD_ACB(Goal_Directory_ACB, Mask, 0x38);
struct Goal_Weight_ACB { void* Goal; std::uint32_t Weight; };
FIELD_ACB(Goal_Weight_ACB, Goal, 0);
FIELD_ACB(Goal_Weight_ACB, Weight, 8);
static_assert(sizeof(Goal_Weight_ACB) == 0x10);
struct Insert_Result_ACB { void* Node; std::uint8_t Inserted; };
static_assert(sizeof(Insert_Result_ACB) == 0x10);

// Original class name unknown; demo playback state at global 0x1409cf080.
struct Demo_State_ACB {
    std::int32_t Map_Index;
    std::uint32_t Remaining_Time;
    std::uint32_t Last_Input_Time;
    std::uint8_t Accept_Keys;
    std::uint8_t Active;
    std::uint8_t Unknown0E[2];
    std::int32_t Restore_State;
};
FIELD_ACB(Demo_State_ACB, Map_Index, 0);
FIELD_ACB(Demo_State_ACB, Remaining_Time, 4);
FIELD_ACB(Demo_State_ACB, Last_Input_Time, 8);
FIELD_ACB(Demo_State_ACB, Accept_Keys, 0xc);
FIELD_ACB(Demo_State_ACB, Active, 0xd);
FIELD_ACB(Demo_State_ACB, Restore_State, 0x10);
struct Dialog_Event_ACB {
    std::int32_t Kind;
    std::uint8_t Unknown04[4];
    String Control;
};
FIELD_ACB(Dialog_Event_ACB, Kind, 0);
FIELD_ACB(Dialog_Event_ACB, Control, 8);
struct Tutorial_Mode_ACB {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t Story[1];
};
FIELD_ACB(Tutorial_Mode_ACB, Story, 0xa0);

Wide Empty_Wide_ACB() {
    Wide result;
    result.Pointer = nullptr;
    result.Size = 0;
    result.Capacity = 7;
    return result;
}
#undef FIELD_ACB
} // namespace

namespace leaf {

// Rule 15: all returns are residual rax values; the fleet forward is void.
void Add_Object_Name_Tooltip_ACB(void* self, void* tooltip, void* object) {
    auto* unit = static_cast<Tooltip_Object_ACB*>(self);
    if (unit->Fleet_Slot != 0xff) {
        Add_Fleet_Tooltips_UW(self, tooltip);
        return;
    }
    if (unit->Team_Slot != 0xff) {
        // GameObjectClass / IRootClass slot 2, Get_Interface(int32_t),
        // implementation 0x140395ac0; only rcx and edx are read there.
        void* team = static_cast<IRootClass*>(self)->Get_Interface(0x16);
        auto* type = static_cast<Object_Type_ACB*>(GameObject_Get_Effective_Type_OV(self));
        Wide name;
        Copy_Construct_WString(&name, &type->Display_Name);
        Append_Percentage_ACB(&name, Mean_Aggregate_Value_CA(team));
        Add_Tooltip_Line_UR(tooltip, &name, 0);
        if (*engine::config::Game_Constants_Field<std::uint8_t,0x1488>()) {
            Wide detail;
            void* text = Describe_AI_Object_Owner_UO(self);
            void* wide = Construct_Wide_From_UTF8_BP(&detail, static_cast<const std::string*>(text));
            Add_Tooltip_Line_UR(tooltip, wide, 0);
            game_stl::Tidy(&detail);
            text = Describe_Movement_Destination_UD(self);
            wide = Construct_Wide_From_UTF8_BP(&detail, static_cast<const std::string*>(text));
            Add_Tooltip_Line_UR(tooltip, wide, 0);
            game_stl::Tidy(&detail);
        }
        game_stl::Tidy(&name);
        return;
    }

    Wide name;
    Copy_Tooltip_Name_ACB(&name, &unit->Type->Display_Name);
    Append_Percentage_ACB(&name, Get_Speed_Fraction_RN(self));
    if (object) {
        auto* instance = static_cast<Object_Instance_ACB*>(object);
        void* translated = Find_Localized_Text_UP(localization::Master_As<void>(), instance->Type->Text_Key.c_str());
        Wide object_name;
        Copy_Construct_WString(&object_name, translated);
        Append_Percentage_ACB(&object_name, Clamp_Field_28_By_Value(object));
        Add_Tooltip_Line_UR(tooltip, &object_name, 0);
        game_stl::Tidy(&object_name);
    } else if (unit->Flagship && unit->Flagship->Is_Flagship == 1) {
        Wide flagship_name;
        Copy_Tooltip_Name_ACB(&flagship_name, &name);
        Append_WString_ST(&flagship_name, L" - ", 3);
        auto* label = static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_FLAGSHIP"));
        Append_WString_ST(&flagship_name, label->c_str(), label->Size);
        Add_Tooltip_Line_UR(tooltip, &flagship_name, 0);
        game_stl::Tidy(&flagship_name);
    } else {
        Add_Tooltip_Line_UR(tooltip, &name, 0);
    }
    if (unit->Transport_Slot != 0xff && tooltip && unit->Transport) {
        Add_Contained_Type_Tooltips_UW(self, tooltip, &unit->Transport->Objects);
    }
    if (!object && unit->Flagship && tooltip) {
        Add_Contained_Type_Tooltips_UW(self, tooltip, &unit->Flagship->Objects);
    }
    Add_Health_Tooltip_Row_UQ(self, tooltip, object);
    if (unit->Planet_Slot != 0xff) Add_Planet_Status_Icons_ABW(self, tooltip);
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14039d8f0, leaf::Add_Object_Name_Tooltip_ACB);

std::uint32_t Load_AI_Goal_System_ACB(void* self, void* input) {
    auto* system = static_cast<Goal_System_ACB*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    String name;
    name.Pointer = nullptr;
    name.Size = 0;
    name.Capacity = 15;
    std::uint32_t weight = 1; // Caller home slot persists across 0x20005 chunks.
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0x20001:
            success &= static_cast<std::uint8_t>(Load_Goal_References_ABV(&system->Goals, reader));
            break;
        case 0x20002:
            success &= static_cast<std::uint8_t>(Load_Budget_Categories_XO(&system->Budget_Categories, reader));
            break;
        case 0x20003:
            while (reader->Open_Micro_Chunk()) {
                // Jump table at 0x1406ca894: 5/6 and values above 8 fail.
                // Reads other than identity intentionally do not affect success.
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&system->Value178, 4, nullptr); break;
                case 1: reader->Read(&system->Value17C, 4, nullptr); break;
                case 2: reader->Read(&system->Value180, 4, nullptr); break;
                case 3: reader->Read(&system->Flag184, 1, nullptr); break;
                case 4: reader->Read(&system->Value188, 4, nullptr); break;
                case 7: {
                    std::uint64_t saved = 0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self));
                    break;
                }
                case 8: reader->Read(&system->Value18C, 4, nullptr); break;
                default: success = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 0x20004:
            success &= static_cast<std::uint8_t>(Load_Goal_References_ABV(&system->Additional_Goals, reader));
            break;
        case 0x20005: {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 5: reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr); break;
                case 6: reader->Read(&weight, 4, nullptr); break;
                default: success = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            auto* directory = static_cast<Goal_Directory_ACB*>(engine::ai::Goal_Registry_Slot());
            auto* normalized = static_cast<const String*>(Uppercase_Thread_String_UB(&name));
            // Recovered 0x14011f9c0 has no public header; its first arg is unused.
            const auto hash = reimpl::original<std::int64_t (*)(std::uint64_t, const std::string*)>(0x14011f9c0)(
                reinterpret_cast<std::uint64_t>(&directory->Hash_Traits), reinterpret_cast<const std::string*>(normalized));
            const auto& bucket = directory->Buckets.First[static_cast<std::uint64_t>(hash) & directory->Mask];
            auto* node = bucket.Last;
            auto* head = directory->Head;
            if (node != head) {
                auto* first = bucket.First;
                const auto length = normalized->Size;
                const char* key = normalized->c_str();
                for (;;) {
                    const auto node_length = node->Name.Size;
                    int comparison = std::memcmp(key, node->Name.c_str(), (std::min)(length, node_length));
                    if (comparison < 0 || (comparison == 0 && length < node_length)) {
                        if (node == first) { node = head; break; }
                        node = node->Previous;
                        continue;
                    }
                    comparison = std::memcmp(node->Name.c_str(), key, (std::min)(node_length, length));
                    if (comparison < 0 || (comparison == 0 && node_length < length) || !node) node = head;
                    break;
                }
            }
            if (node != directory->Head && node->Goal) {
                Goal_Weight_ACB pair;
                pair.Goal = node->Goal;
                pair.Weight = weight;
                Insert_Result_ACB result;
                Insert_Qword_Dword_Map_KY(&system->Goal_Weights, &result, &pair);
            }
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    game_stl::Tidy(&name);
    return success; // movzx eax,bpl, not an AL-only return.
}
REIMPL_REPLACE(0x1406ca4a0, leaf::Load_AI_Goal_System_ACB);

// Callback installed by Show_Tutorial_VC (0x140123e17). Rule 15: void.
void Handle_Tutorial_Dialog_ACB(void* input) {
    auto* event = static_cast<Dialog_Event_ACB*>(input);
    if (!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a122c8))) return;
    if (event->Kind == 1) {
        const auto length = event->Control.Size;
        const char* control = event->Control.c_str();
        if ((length == 0x17 && std::memcmp(control, "IDC_DIALOG_CLOSE_BUTTON", 0x17) == 0) ||
            (length == 0x10 && std::memcmp(control, "IDC_QUIT_TO_MAIN", 0x10) == 0)) {
            if (engine::ui::Deferred_Dialog().Active == 0) {
                reimpl::original<void (*)()>(0x1401243b0)();
                Process_Leaving_Players_ABX(1);
            }
        } else if (length == 0xc && std::memcmp(control, "IDC_CONTINUE", 0xc) == 0) {
            reimpl::original<void (*)()>(0x1401243b0)();
            auto* mode = *engine::modes::Manager_Field<Tutorial_Mode_ACB*,0x38>();
            // No header declares the recovered private Load_Next_Tutorial.
            reimpl::original<std::uint64_t (*)(void*)>(0x14032ed60)(&mode->Story);
        }
    } else if (event->Kind == 0 && engine::ui::Deferred_Dialog().Active == 0) {
        reimpl::original<void (*)()>(0x1401243b0)();
        Wide no = Empty_Wide_ACB();
        Assign_Wide_Text_TC(&no, reimpl::at<const wchar_t>(0x140803080), 0xe);
        Wide center = Empty_Wide_ACB();
        Assign_Wide_Text_TC(&center, L"", 0);
        Wide yes = Empty_Wide_ACB();
        Assign_Wide_Text_TC(&yes, reimpl::at<const wchar_t>(0x1408030a0), 0xf);
        Wide caption = Empty_Wide_ACB();
        Assign_Wide_Text_TC(&caption, reimpl::at<const wchar_t>(0x140805ff0), 0xe);
        Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x140124730)), &caption, &yes, &center, &no,
                           nullptr, nullptr, nullptr, nullptr, 0);
        game_stl::Tidy(&caption);
        game_stl::Tidy(&yes);
        game_stl::Tidy(&center);
        // The last local is merely deallocated in the original, without reset.
        if (no.Capacity >= 8) game_stl::Deallocate_Bytes(no.Pointer, no.Capacity * 2 + 2);
    }
}
REIMPL_REPLACE(0x1401243f0, leaf::Handle_Tutorial_Dialog_ACB);

bool Handle_Demo_Key_ACB(void* self, std::int32_t key) {
    auto* demo = static_cast<Demo_State_ACB*>(self);
    // Both indirect calls are the verified WINMM timeGetTime IAT slot.
    using Time_Get_Time_ACB = std::uint32_t (*)();
    demo->Last_Input_Time = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    if (!demo->Active) return false;
    if (!demo->Accept_Keys) {
        if (engine::ui::Main_Menu_Active()) {
            demo->Last_Input_Time = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
        }
        return false;
    }
    if (*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>() != 0) return false;
    switch (key) {
    case 8:
        demo->Map_Index = static_cast<std::int32_t>(static_cast<std::uint32_t>(demo->Map_Index) - 1);
        [[fallthrough]];
    case 0xd:
        Advance_Demo_Map_AAP(self);
        return true;
    case 0x1b: {
        const auto restore = demo->Restore_State;
        demo->Accept_Keys = 0;
        demo->Active = 0;
        if (restore != 0) {
            auto* current = engine::application::Startup_Field<std::int32_t >(&engine::application::Startup().Sync_Filter);
            *current = *current ? *current : restore;
        }
        *audio::Music_Field<std::uint8_t,0x80>() = 0;
        *audio::Primary_Sound_Manager_Field<std::uint8_t,0x94>() = 0;
        Process_Leaving_Players_ABX(1);
        *engine::modes::Manager_Field<std::uint8_t,0x1e4>() = 0;
        return true;
    }
    case 0x2d: {
        std::uint32_t seconds = 120;
        if (demo->Map_Index < *engine::config::Game_Constants_Field<std::int32_t,0x117e0>()) {
            seconds = (*engine::config::Game_Constants_Field<std::uint32_t*,0x117d8>())[demo->Map_Index];
        }
        const auto interval = seconds * 1000u;
        demo->Remaining_Time = demo->Remaining_Time > interval ? demo->Remaining_Time - interval : 1;
        return true;
    }
    default: return false;
    }
}
REIMPL_REPLACE(0x140022d80, leaf::Handle_Demo_Key_ACB);

// Dialog-box callback stored at 0x1401245d1. Rule 15: no deliberate return;
// both the void tutorial forward and the ignored event-enqueue result remain void.
void Handle_Quit_Confirmation_ACB(std::int32_t choice) {
    if (choice == 0 || choice == 3) {
        Show_Tutorial_VC(reimpl::at<String>(0x140a122d0)->c_str(), *reimpl::at<std::uint8_t>(0x140a62619));
        return;
    }
    if (choice != 1) return;
    const bool active_mode = leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    if (*reimpl::at<std::uint8_t>(0x140a62618)) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a122c8), 1);
        *reimpl::at<std::int32_t>(0x140a122c8) = -1;
        *reimpl::at<std::uint8_t>(0x140a62618) = 0;
    }
    if (active_mode) {
        void* event = game_stl::Game_New(0x48);
        if (event) event = reimpl::original<void* (*)(void*)>(0x1404993f0)(event);
        // Folded CFG check, 0x14001fa90, reads no registers and has no header.
        leaf::Empty_Routine_XA();
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    } else {
        Process_Leaving_Players_ABX(1);
    }
}
REIMPL_REPLACE(0x140124730, leaf::Handle_Quit_Confirmation_ACB);
} // namespace leaf
