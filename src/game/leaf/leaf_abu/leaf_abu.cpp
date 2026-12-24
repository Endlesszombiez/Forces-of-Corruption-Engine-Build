#include "game/ui/command_bar_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/input/mouse_state.hpp"
#include "game/localization/database.hpp"
// Group abu. Descriptive names: the original function names are unknown.
#include "game/players/registry_access.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abu/leaf_api_abu.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/root_class.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U8 = std::uint8_t;
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using S = game_stl::String;
using W = game_stl::WString;
#define FIELD_ABU(type, member, offset) static_assert(offsetof(type, member) == offset)

template<class Fn> Fn Slot_ABU(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}

// Console input/history layout, from 14007e920; the history is a
// DynamicVectorClass<std::wstring>, not a standard vector.
struct Console_ABU {
    U8 Pad00[0x10]; U8 Command_Entered; U8 Pad11[0x37]; W Input;
    DynamicVectorClass<W> History; I32 History_Index; U8 Cursor;
    U8 Pad85[0x43]; U8 Recalled;
};
FIELD_ABU(Console_ABU, Command_Entered, 0x10);
FIELD_ABU(Console_ABU, Input, 0x48);
FIELD_ABU(Console_ABU, History, 0x68);
FIELD_ABU(Console_ABU, History_Index, 0x80);
FIELD_ABU(Console_ABU, Cursor, 0x84);
FIELD_ABU(Console_ABU, Recalled, 0xc8);

// Display records as in 1403c1f90; RTTI of the constructed objects is
// alTerrainShadowBlob (140818e78) / alBlob (140819140).
struct Shadow_ABU {
    U8 Pad00[0x94]; U8 Enabled; U8 Pad95[0x23]; float Color[4];
    U8 Padc8[0x18]; I32 Texture_Index;
};
FIELD_ABU(Shadow_ABU, Enabled, 0x94);
FIELD_ABU(Shadow_ABU, Color, 0xb8);
FIELD_ABU(Shadow_ABU, Texture_Index, 0xe0);
struct Blob_ABU {
    U8 Pad00[0xcc]; U8 Enabled; U8 Padcd[0x4f]; float Color[4]; I32 Texture_Index;
};
FIELD_ABU(Blob_ABU, Enabled, 0xcc);
FIELD_ABU(Blob_ABU, Color, 0x11c);
FIELD_ABU(Blob_ABU, Texture_Index, 0x12c);
struct Ground_Displays_ABU {
    U8 Pad00[8]; U8 Initialized; U8 Pad09[0xf]; Shadow_ABU* Shadow;
    U8 Pad20[8]; Blob_ABU* Blob;
};
FIELD_ABU(Ground_Displays_ABU, Initialized, 8);
FIELD_ABU(Ground_Displays_ABU, Shadow, 0x18);
FIELD_ABU(Ground_Displays_ABU, Blob, 0x28);
struct Display_Type_ABU {
    U8 Pad00[0x318]; float Radius; U8 Pad31c[0x24]; I32 Texture_Index;
};
FIELD_ABU(Display_Type_ABU, Radius, 0x318);
FIELD_ABU(Display_Type_ABU, Texture_Index, 0x340);
struct Render_Holder_ABU { U8 Pad00[0x20]; void* Render_Object; };
FIELD_ABU(Render_Holder_ABU, Render_Object, 0x20);
struct Display_Object_ABU {
    U8 Pad00[0x58]; I32 Owner; U8 Pad5c[0x54]; Ground_Displays_ABU* Displays;
    U8 Padb8[0x1e0]; Display_Type_ABU* Type;
    U8 Pad2a0[0x18]; Render_Holder_ABU* Render;
    U8 Pad2c0[0x88]; U8 Query_Kind; U8 Pad349[0x59]; U8 Flags;
};
FIELD_ABU(Display_Object_ABU, Owner, 0x58);
FIELD_ABU(Display_Object_ABU, Displays, 0xb0);
FIELD_ABU(Display_Object_ABU, Type, 0x298);
FIELD_ABU(Display_Object_ABU, Render, 0x2b8);
FIELD_ABU(Display_Object_ABU, Query_Kind, 0x348);
FIELD_ABU(Display_Object_ABU, Flags, 0x3a2);
struct Owner_Component_ABU { U8 Pad00[0x28b4]; float Color[4]; };
FIELD_ABU(Owner_Component_ABU, Color, 0x28b4);
struct Owner_ABU { U8 Pad00[0x68]; Owner_Component_ABU* Component; };
FIELD_ABU(Owner_ABU, Component, 0x68);

// Dialogs in the manager's 24-byte std::list nodes. The id, closing flag,
// callback, mouse-update flag and fade timer come directly from 1401c8420.
struct Tooltip_Event_ABU;
struct Dialog_ABU {
    I32 Id; U8 Pad04[0xdc]; U8 Closing; U8 Pade1[7];
    void (*Tooltip_Callback)(Tooltip_Event_ABU*);
    U8 Padf0[0x18]; U8 Update_Mouse; U8 Pad109[0x2f]; float Fade;
};
FIELD_ABU(Dialog_ABU, Id, 0);
FIELD_ABU(Dialog_ABU, Closing, 0xe0);
FIELD_ABU(Dialog_ABU, Tooltip_Callback, 0xe8);
FIELD_ABU(Dialog_ABU, Update_Mouse, 0x108);
FIELD_ABU(Dialog_ABU, Fade, 0x138);
struct Dialog_Node_ABU { Dialog_Node_ABU* Next; Dialog_Node_ABU* Prev; Dialog_ABU* Dialog; };
FIELD_ABU(Dialog_Node_ABU, Next, 0);
FIELD_ABU(Dialog_Node_ABU, Prev, 8);
FIELD_ABU(Dialog_Node_ABU, Dialog, 0x10);
static_assert(sizeof(Dialog_Node_ABU) == 0x18);
struct Control_ABU {
    U8 Pad00[0x30]; I32 Kind; U8 Pad34[0x44]; U8 Tooltip_Enabled;
    U8 Pad79[0x237]; S Tooltip_Key;
};
FIELD_ABU(Control_ABU, Kind, 0x30);
FIELD_ABU(Control_ABU, Tooltip_Enabled, 0x78);
FIELD_ABU(Control_ABU, Tooltip_Key, 0x2b0);
struct Dialog_Manager_ABU {
    U8 Pad00[0x78]; U32 Last_Update; U8 Pad7c[0x14];
    Dialog_Node_ABU* Head; U64 Count; U8 Pada0[0x1260];
    I32 Tooltip_Id; I32 Tooltip_Value; S Window_Name; S Control_Name; W Tooltip_Text;
    U8 Retry; U8 Pad1369[7]; bool (*Show_Tooltip)();
};
FIELD_ABU(Dialog_Manager_ABU, Last_Update, 0x78);
FIELD_ABU(Dialog_Manager_ABU, Head, 0x90);
FIELD_ABU(Dialog_Manager_ABU, Count, 0x98);
FIELD_ABU(Dialog_Manager_ABU, Tooltip_Id, 0x1300);
FIELD_ABU(Dialog_Manager_ABU, Tooltip_Value, 0x1304);
FIELD_ABU(Dialog_Manager_ABU, Window_Name, 0x1308);
FIELD_ABU(Dialog_Manager_ABU, Control_Name, 0x1328);
FIELD_ABU(Dialog_Manager_ABU, Tooltip_Text, 0x1348);
FIELD_ABU(Dialog_Manager_ABU, Retry, 0x1368);
FIELD_ABU(Dialog_Manager_ABU, Show_Tooltip, 0x1370);

// Stack event at rbp-20 through rbp+50 (0x70 bytes). The two qwords
// at +0x2c/+0x34 are unaligned stores, hence the packed definition.
#pragma pack(push, 1)
struct Tooltip_Event_ABU {
    I32 Kind; U8 Pad04[4]; S Control_Name; U8 Flag; U8 Pad29[3];
    U64 Payload_A; U64 Payload_B; U8 Pad3c[4]; W Text;
    W* Output_Text; I32* Output_Value;
};
#pragma pack(pop)
FIELD_ABU(Tooltip_Event_ABU, Kind, 0);
FIELD_ABU(Tooltip_Event_ABU, Control_Name, 8);
FIELD_ABU(Tooltip_Event_ABU, Flag, 0x28);
FIELD_ABU(Tooltip_Event_ABU, Payload_A, 0x2c);
FIELD_ABU(Tooltip_Event_ABU, Payload_B, 0x34);
FIELD_ABU(Tooltip_Event_ABU, Text, 0x40);
FIELD_ABU(Tooltip_Event_ABU, Output_Text, 0x60);
FIELD_ABU(Tooltip_Event_ABU, Output_Value, 0x68);
static_assert(sizeof(Tooltip_Event_ABU) == 0x70);

// Inlined string construction in 1401c86xx/1401c89xx. Allocation growth is
// max(size|15,22), saturating at INT64_MAX; keep the game's aligned allocator.
char* Allocate_String_ABU(U64 size, U64& capacity) {
    constexpr U64 maximum = 0x7fffffffffffffff;
    if (size > maximum) {
        leaf::Throw_Vector_Too_Long_RW();
        __assume(0);
    }
    const U64 rounded = size | 15;
    capacity = rounded > maximum ? maximum : std::max<U64>(rounded, 22);
    return static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
}
void Construct_String_ABU(S& out, const char* data, U64 size) {
    out.Pointer = nullptr;
    out.Size = 0;
    out.Capacity = 15;
    char* destination = out.Buffer;
    if (size > 15) destination = Allocate_String_ABU(size, out.Capacity);
    out.Size = size;
    std::memmove(destination, data, size);
    destination[size] = 0;
    if (out.Capacity >= 16) out.Pointer = destination;
}
bool Missing_Tooltip_ABU(const W& text) {
    if (text.Size != 9) return false;
    const auto* missing = L"[MISSING]"; // checked: L"[MISSING]"
    const auto* data = text.c_str();
    for (U64 i = 0; i != 9; ++i) if (data[i] != missing[i]) return false;
    return true;
}
Dialog_ABU* Find_Dialog_ABU(Dialog_Manager_ABU* manager, I32 id) {
    if (manager->Count != 0) {
        auto* const head = manager->Head;
        for (auto* node = head->Next; node != head; node = node->Next) {
            auto* dialog = node->Dialog;
            if (dialog->Closing == 0 && dialog->Id == id) return dialog;
        }
    }
    return nullptr;
}
} // namespace

namespace leaf {

bool Handle_Console_Character_ABU(void* self, std::int16_t character) {
    if (!character) return false;
    auto* console = static_cast<Console_ABU*>(self);
    void* iterator; // Original home-slot output, written by erase/insert.
    bool restore_cursor = false;
    if (console->Cursor) {
        console->Cursor = 0;
        auto* last = reinterpret_cast<wchar_t*>(reinterpret_cast<std::uintptr_t>(console->Input.c_str()) +
                                               (console->Input.Size - 1) * 2);
        Erase_One_WChar_At(&console->Input, &iterator, last);
        restore_cursor = console->Cursor == 0;
    }
    const auto low = static_cast<std::int32_t>(static_cast<std::int8_t>(character));
    if (reimpl::call<int>(0x140780e70, low)) { // The game's CRT isgraph, including signed-char conversion.
        Insert_Wide_Character_UB(&console->Input, &iterator,
            console->Input.c_str() + console->Input.Size, static_cast<std::uint16_t>(character));
        console->Recalled = 0;
    } else if (character == 8) {
        if (console->Input.Size) {
            Erase_One_WChar_At(&console->Input, &iterator,
                const_cast<wchar_t*>(console->Input.c_str()) + console->Input.Size - 1);
            console->Recalled = 0;
        }
    } else if (character == 13) {
        if (console->Input.Size) {
            if (!console->Recalled) {
                const I32 capacity = console->History.VectorMax;
                I32 count = console->History.ActiveCount;
                if (count >= capacity) {
                    const I32 growth = std::max<I32>(capacity / 10, 10);
                    Resize_Dynamic_WStrings_TW(&console->History,
                        std::bit_cast<I32>(static_cast<U32>(capacity) + static_cast<U32>(growth)), false, true);
                    count = console->History.ActiveCount;
                }
                W* destination = console->History.Vector + count;
                console->History.ActiveCount = std::bit_cast<I32>(static_cast<U32>(count) + 1);
                if (destination != &console->Input)
                    Assign_Wide_Text_TC(destination, console->Input.c_str(), console->Input.Size);
                console->History_Index = std::bit_cast<I32>(static_cast<U32>(console->History.ActiveCount) - 1);
            }
            Execute_Console_Command_ABS(self, nullptr);
            console->Command_Entered = 1;
        } else {
            Set_Chat_Display_Visibility_CW(self, 0);
        }
    } else if (character == 32 && console->Input.Size) {
        Insert_Wide_Character_UB(&console->Input, &iterator,
            console->Input.c_str() + console->Input.Size, 32);
        console->Recalled = 0;
    }
    Set_Text_Cursor_UP(self, static_cast<U8>(restore_cursor));
    return true;
}
REIMPL_REPLACE(0x14007e920, leaf::Handle_Console_Character_ABU);

// Callback pointers in 140a260a8/140a260f0/140a26138/140a26180/140a261c8.
// Rule 15: the early return and the void dispatch tail leave residual RAX.
void Dispatch_Special_Choice_Callback_ABU(void* widget) {
    if (!widget || !*engine::ui::Command_Bar_At<void*,0x140b2a868>()) return;
    const auto value = leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget), 1);
    Dispatch_Special_Choice_VX(engine::ui::Command_Bar_At<void,0x140b27f60>(), static_cast<I32>(value));
}
REIMPL_REPLACE(0x140347720, leaf::Dispatch_Special_Choice_Callback_ABU);
extern "C" void* Owned_Named_Method_140347720() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Special_Choice_Callback_ABU);}

// Rule 15: only residual RAX is returned on all paths.
void Create_Object_Ground_Displays_ABU(void* self, void* raw_object, I32 player) {
    auto* object = static_cast<Display_Object_ABU*>(raw_object);
    auto* displays = object->Displays;
    if (!displays || displays->Initialized) return;
    if (player != Current_Pointer_Field_4C(::players::Primary_Field<void>())) return;
    displays->Initialized = 1;
    const bool tactical = leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->Owner);
    const float* source;
    if (tactical) {
        source = static_cast<const float*>(Lookup_Owner_Table_Element_SE(owner));
    } else {
        auto* component = owner ? static_cast<Owner_ABU*>(owner)->Component : nullptr;
        // The original adds 0x28b4 even when component is null.
        source = reinterpret_cast<const float*>(reinterpret_cast<std::uintptr_t>(component) +
                                               offsetof(Owner_Component_ABU, Color));
    }
    float color[4];
    Copy_Float4(color, source);
    bool alternate = (object->Flags & 0x12) != 0;
    if (object->Query_Kind != 0xff) {
        // GameObjectClass / IRootClass slot 2, Get_Interface(0x16).
        void* members = static_cast<IRootClass*>(raw_object)->Get_Interface(0x16);
        if (members && collision::Interface_Member_Count(members) > 0)
            alternate = alternate | ((static_cast<Display_Object_ABU*>(
                collision::Interface_Member_At(members, 0))->Flags & 0x12) != 0);
    }
    if (object->Type->Radius > 0.0f) {
        // GameModeClass slot 28: land 14018ceb0, space 14018cec0.
        if (game::Active_Game_Mode()->Get_Sub_Mode_Type() == game::SubGameModeType::Land) {
            auto* entry = static_cast<Owner_ABU*>(collision::Find_Owner_By_Index(
                ::players::Primary_Field<void>(), object->Owner));
            if (!entry || !entry->Component) goto cleanup;
            I32 index = object->Type->Texture_Index;
            if (index == -1) {
                index = reimpl::original<I32 (*)(void*, U8)>(0x14033e4d0)(entry->Component, static_cast<U8>(alternate));
                if (index == -1) goto cleanup;
            }
            auto* shadow = static_cast<Shadow_ABU*>(game_stl::Game_New(0x148));
            if (shadow) shadow = static_cast<Shadow_ABU*>(Construct_Shadow_Blob_TY(shadow));
            if (displays->Shadow != shadow) {
                // alTerrainShadowBlob RefCountClass slots 1/0, implementations
                // 1401f92c0 / 1401f92b0, verified in vtable 140818e78.
                if (displays->Shadow) reinterpret_cast<RefCountClass*>(displays->Shadow)->Release();
                displays->Shadow = shadow;
                if (shadow) reinterpret_cast<RefCountClass*>(shadow)->AddRef();
            }
            displays->Shadow->Texture_Index = index;
            float copied[4];
            float* result = Copy_Float4(copied, color);
            std::memcpy(displays->Shadow->Color, result, sizeof(copied));

            displays->Shadow->Enabled = 1;
            Set_Byte_2c_Unless_Owner_Thread(displays->Shadow, 0);
            void* receiver = object->Render->Render_Object;
            // signature from call site 1403c2191: RCX=render object;
            // all other argument registers are volatile after 14012fba0.
            void* scene = Slot_ABU<void* (*)(void*)>(receiver, 32)(receiver);
            if (scene && SceneClass_Get_Root_LW(scene)) {
                void* root = SceneClass_Get_Root_LW(scene);
                Append_Child_And_Set_Owner_BS(root, displays->Shadow);
            }
        } else {
            // The original reloads and calls slot 28 for this second test.
            if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Space) goto cleanup;
            auto* entry = static_cast<Owner_ABU*>(collision::Find_Owner_By_Index(
                ::players::Primary_Field<void>(), object->Owner));
            if (!entry || !entry->Component) goto cleanup;
            I32 index = object->Type->Texture_Index;
            if (index == -1) {
                index = reimpl::original<I32 (*)(void*, U8)>(0x14033e6f0)(entry->Component, static_cast<U8>(alternate));
                if (index == -1) goto cleanup;
            }
            auto* blob = static_cast<Blob_ABU*>(game_stl::Game_New(0x170));
            if (blob) blob = static_cast<Blob_ABU*>(Construct_Blob_QB(blob));
            if (displays->Blob != blob) {
                // alBlob RefCountClass slots 1/0, 1401f92c0 / 1401f92b0,
                // verified in vtable 140819140.
                if (displays->Blob) reinterpret_cast<RefCountClass*>(displays->Blob)->Release();
                displays->Blob = blob;
                if (blob) reinterpret_cast<RefCountClass*>(blob)->AddRef();
            }
            displays->Blob->Texture_Index = index;
            float copied[4];
            float* result = Copy_Float4(copied, color);
            std::memcpy(displays->Blob->Color, result, sizeof(copied));

            displays->Blob->Enabled = 0;
            void* receiver = object->Render->Render_Object;
            // signature from call site 1403c22b8: only RCX is defined
            // after the preceding call to 1401f9440.
            void* scene = Slot_ABU<void* (*)(void*)>(receiver, 32)(receiver);
            if (scene) {
                // signature from call site 1403c22c9: RCX=scene;
                // RDX is the vtable-address scratch, not an argument.
                void* root = Slot_ABU<void* (*)(void*)>(scene, 15)(scene);
                // signature from call site 1403c22d6: RCX=root,
                // RDX=blob; R8 is only the vtable-address scratch.
                Slot_ABU<void (*)(void*, void*)>(root, 21)(root, displays->Blob);
            }
        }
        Update_Object_Ground_Displays_ABN(self, raw_object);
    }
cleanup:
    return;
}
REIMPL_REPLACE(0x1403c1f90, leaf::Create_Object_Ground_Displays_ABU);

// Rule 15: no deliberate return value. Preserve the unsigned 33-tick
// threshold and the list's reloaded sentinel following callbacks.
void Update_Dialog_Tooltip_ABU(void* self, U32 ticks) {
    auto* manager = static_cast<Dialog_Manager_ABU*>(self);
    if (manager->Count) {
        auto* node = manager->Head->Next;
        while (node != manager->Head) {
            auto* dialog = node->Dialog;
            // ucomiss zero,fade; jne: unordered (NaN) follows the equal path.
            if (dialog->Closing == 1 && (dialog->Fade == 0.0f || std::isnan(dialog->Fade))) {
                auto* next = node->Next;
                node->Prev->Next = next;
                node->Next->Prev = node->Prev;
                --manager->Count;
                game_stl::Game_Delete(node, 0x18);
                Destroy_Dialog_And_Notify_SN(self, dialog);
                node = next;
            } else node = node->Next;
        }
    }
    if (ticks - manager->Last_Update < 0x21) return;
    float mouse[2];
    leaf::Ratio_Int_Pair_To_Float_Pair(mouse, engine::input::Mouse_Position().data());
    if (!manager->Count) { manager->Last_Update = ticks; return; }
    const U32 last_index = static_cast<U32>(manager->Count) - 1;
    U32 index = 0;
    for (auto* node = manager->Head->Next; node != manager->Head; node = node->Next, ++index) {
        auto* dialog = node->Dialog;
        if (dialog->Closing) Update_Dialog_Fade_OQ(dialog);
        else if (dialog->Update_Mouse || index == last_index) Update_Window_Mouse_ABP(dialog, ticks, mouse);
    }
    S window;
    window.Pointer = nullptr; window.Size = 0; window.Capacity = 15;
    S control;
    control.Pointer = nullptr; control.Size = 0; control.Capacity = 15;
    I32 id = -1;
    float position[2];
    leaf::Ratio_Int_Pair_To_Float_Pair(position, engine::input::Mouse_Position().data());
    Dialog_ABU* top = nullptr;
    if (manager->Count) {
        auto* node = manager->Head;
        auto* const first = node->Next;
        while (node != first) {
            node = node->Prev;
            if (!node->Dialog->Closing) { top = node->Dialog; break; }
        }
    }
    if (!top || Hit_Test_Window_UM(top, position, &id, &window, &control) != 1 || !control.Size || id == -1) {
        Reset_Text_State_TX(self);
    } else {
        constexpr U64 maximum = 0x7fffffffffffffff;
        if (maximum - control.Size < 24) {
            leaf::Throw_Vector_Too_Long_RW();
            __assume(0);
        }
        S key;
        key.Pointer = nullptr; key.Size = 0; key.Capacity = 0;
        const U64 length = control.Size + 24;
        char* text = Allocate_String_ABU(length, key.Capacity);
        key.Pointer = text;
        key.Size = length;
        // RIP operands 1401c86ed/1401c8709 resolve to 14084ea98/14084eaa8:
        // the 24 bytes are "TEXT_GUI_DIALOG_TOOLTIP_".
        std::memcpy(text, "TEXT_GUI_DIALOG_TOOLTIP_", 24);
        std::memmove(text + 24, control.c_str(), control.Size);
        text[length] = 0;
        Dialog_ABU* dialog = Find_Dialog_ABU(manager, id);
        if (dialog) {
            auto* item = static_cast<Control_ABU*>(Find_Entry_By_Name(dialog, reinterpret_cast<const std::string*>(&control)));
            if (item && item->Kind == 15 && item->Tooltip_Key.Size && &key != &item->Tooltip_Key)
                Assign_String_TA(&key, item->Tooltip_Key.c_str(), item->Tooltip_Key.Size);
        }
        // Search again: the original reloads the list after the first lookup.
        auto* enabled_dialog = Find_Dialog_ABU(manager, id);
        U8 enabled = 0;
        if (enabled_dialog) {
            auto* item = static_cast<Control_ABU*>(Find_Entry_By_Name(enabled_dialog, reinterpret_cast<const std::string*>(&control)));
            if (item) enabled = item->Tooltip_Enabled;
        }
        void* localized = Find_Localized_Name_UQ(localization::Master_As<void>(), &key, 0);
        W tooltip;
        Copy_Construct_WString(&tooltip, localized);
        I32 value = 0;
        if ((tooltip.Size == 0 || Missing_Tooltip_ABU(tooltip)) && dialog->Tooltip_Callback) {
            Tooltip_Event_ABU event;
            event.Kind = 18;
            Construct_String_ABU(event.Control_Name, control.c_str(), control.Size);
            event.Flag = 0;
            event.Payload_A = 0; event.Payload_B = 0;
            event.Text.Pointer = nullptr; event.Text.Size = 0; event.Text.Capacity = 7;
            W output;
            output.Pointer = nullptr; output.Size = 0; output.Capacity = 7;
            I32 output_value = 0;
            event.Output_Text = &output;
            event.Output_Value = &output_value;
            // signature from call site 1401c8a05: RCX=&event. Other
            // argument registers are volatile after the string memcpy.
            dialog->Tooltip_Callback(&event);
            if (output.Size) {
                Assign_Wide_Text_TC(&tooltip, output.c_str(), output.Size);
                value = output_value;
            }
            game_stl::Tidy(&output);
            event.Kind = -1;
            event.Control_Name.Size = 0;
            const_cast<char*>(event.Control_Name.c_str())[0] = 0;
            event.Flag = 0; event.Payload_A = 0; event.Payload_B = 0;
            event.Output_Text = nullptr; event.Output_Value = nullptr;
            event.Text.Size = 0;
            const_cast<wchar_t*>(event.Text.c_str())[0] = 0;
            game_stl::Tidy(&event.Text);
            // The original only frees this string at the end, without resetting it.
            if (event.Control_Name.Capacity >= 16)
                game_stl::Deallocate_Bytes(event.Control_Name.Pointer, event.Control_Name.Capacity + 1);
        }
        bool changed = manager->Tooltip_Id != id;
        if (!changed) changed = manager->Window_Name.Size != window.Size ||
            std::memcmp(manager->Window_Name.c_str(), window.c_str(), manager->Window_Name.Size) != 0;
        if (!changed) changed = manager->Control_Name.Size != control.Size ||
            std::memcmp(manager->Control_Name.c_str(), control.c_str(), manager->Control_Name.Size) != 0;
        if (!changed) changed = value != manager->Tooltip_Value || manager->Retry != 0;
        if (changed) {
            if (enabled && tooltip.Size && !Missing_Tooltip_ABU(tooltip)) {
                if (!manager->Retry) Reset_Text_State_TX(self);
                manager->Tooltip_Id = id;
                if (&manager->Window_Name != &window) Assign_String_TA(&manager->Window_Name, window.c_str(), window.Size);
                if (&manager->Control_Name != &control) Assign_String_TA(&manager->Control_Name, control.c_str(), control.Size);
                if (&manager->Tooltip_Text != &tooltip) Assign_Wide_Text_TC(&manager->Tooltip_Text, tooltip.c_str(), tooltip.Size);
                manager->Tooltip_Value = value;
                // Snapshot before clearing Retry, after publishing Tooltip_Value.
                // Only valid extended nonprimary receivers contain the trailing slot.
                const bool primary=self==engine::ui::Peek_Primary_GUI_Manager();
                const auto primary_callback=primary?engine::ui::Encyclopedia_Help_Callback():nullptr;
                const auto extended_callback=primary?nullptr:manager->Show_Tooltip;
                manager->Retry = 0;
                // Original tests AL only, with null callback handled separately.
                if(primary) {
                    if(primary_callback && static_cast<U8>(primary_callback())==0)manager->Retry=1;
                } else if(extended_callback && !extended_callback())manager->Retry=1;
            } else Reset_Text_State_TX(self);
        }
        if (tooltip.Capacity >= 8) game_stl::Deallocate_Bytes(tooltip.Pointer, tooltip.Capacity * 2 + 2);
        if (key.Capacity >= 16) game_stl::Deallocate_Bytes(key.Pointer, key.Capacity + 1);
    }
    game_stl::Tidy(&control);
    if (window.Capacity >= 16) game_stl::Deallocate_Bytes(window.Pointer, window.Capacity + 1);
    manager->Last_Update = ticks;
}
REIMPL_REPLACE(0x1401c8420, leaf::Update_Dialog_Tooltip_ABU);
} // namespace leaf
