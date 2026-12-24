#include "game/ui/dialog_activity.hpp"
#include "game/render/game_scene.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/gameobject/go_d/go_d.hpp"
#include "game/collision/collision_common.hpp"
#include <cmath>
#include "game/players/index_lookup.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xe/leaf_api_xe.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown. Field evidence: 0x1403b21d0 and its text-cache
// helper 0x1403b1f50; the cache uses a DynamicVectorClass of draw objects.
struct Font_XE { std::uint8_t Padding[0xc]; std::int32_t Height; };
struct Diagnostics_XE {
    std::uint8_t Enabled;
    std::uint8_t Padding01[7];
    Font_XE* Font;
    std::uint8_t Padding10[8];
    void** Lines;
    std::int32_t Count;
    std::uint32_t Capacity;
    std::int32_t Used;
};
static_assert(offsetof(Font_XE, Height) == 0xc);
static_assert(offsetof(Diagnostics_XE, Enabled) == 0);
static_assert(offsetof(Diagnostics_XE, Font) == 8);
static_assert(offsetof(Diagnostics_XE, Lines) == 0x18);
static_assert(offsetof(Diagnostics_XE, Count) == 0x20);
static_assert(offsetof(Diagnostics_XE, Capacity) == 0x24);
static_assert(offsetof(Diagnostics_XE, Used) == 0x28);
struct Position_XE { float X, Y, Z; };
static_assert(offsetof(Position_XE, X) == 0);
static_assert(offsetof(Position_XE, Y) == 4);
static_assert(offsetof(Position_XE, Z) == 8);
struct Type_Name_XE { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_Name_XE, Name) == 0xf8);
struct Locomotor_Data_XE {
    std::uint8_t Padding00[0x48]; std::int32_t State;
    std::uint8_t Padding4c[0xa0]; float Speed;
};
static_assert(offsetof(Locomotor_Data_XE, State) == 0x48);
static_assert(offsetof(Locomotor_Data_XE, Speed) == 0xec);
struct Planet_Data_XE {
    std::uint8_t Padding00[0x68]; float Allegiance;
    std::uint8_t Padding6c[4]; float Target_Allegiance;
};
static_assert(offsetof(Planet_Data_XE, Allegiance) == 0x68);
static_assert(offsetof(Planet_Data_XE, Target_Allegiance) == 0x70);
// GameObjectClass fields read by the diagnostic display (no virtual class
// declaration: virtual calls below retain the original vtable).
struct Diagnostic_Object_XE {
    void** Vtable;
    std::uint8_t Padding08[0x48]; std::int32_t Id, Parent_Mode_Id, Owner;
    float Health;
    std::uint8_t Padding60[0x18]; Position_XE Position, Facing, Display_Facing;
    std::uint8_t Padding9c[0xc]; Locomotor_Data_XE* Locomotor;
    std::uint8_t Paddingb0[8]; Planet_Data_XE* Planet;
    std::uint8_t Paddingc0[0x30]; void* Tactical;
    std::uint8_t Paddingf8[0x1a0]; Type_Name_XE* Type;
    std::uint8_t Padding2a0[0x10]; Diagnostic_Object_XE* Parent;
    std::uint8_t Padding2b8[0x7d]; std::uint8_t Planet_Behavior;
    std::uint8_t Padding336[0xb]; std::uint8_t Energy_Behavior, Shield_Behavior;
};
#define XE_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
XE_FIELD(Diagnostic_Object_XE, Vtable, 0);
XE_FIELD(Diagnostic_Object_XE, Id, 0x50);
XE_FIELD(Diagnostic_Object_XE, Parent_Mode_Id, 0x54);
XE_FIELD(Diagnostic_Object_XE, Owner, 0x58);
XE_FIELD(Diagnostic_Object_XE, Health, 0x5c);
XE_FIELD(Diagnostic_Object_XE, Position, 0x78);
XE_FIELD(Diagnostic_Object_XE, Facing, 0x84);
XE_FIELD(Diagnostic_Object_XE, Display_Facing, 0x90);
XE_FIELD(Diagnostic_Object_XE, Locomotor, 0xa8);
XE_FIELD(Diagnostic_Object_XE, Planet, 0xb8);
XE_FIELD(Diagnostic_Object_XE, Tactical, 0xf0);
XE_FIELD(Diagnostic_Object_XE, Type, 0x298);
XE_FIELD(Diagnostic_Object_XE, Parent, 0x2b0);
XE_FIELD(Diagnostic_Object_XE, Planet_Behavior, 0x335);
XE_FIELD(Diagnostic_Object_XE, Energy_Behavior, 0x341);
XE_FIELD(Diagnostic_Object_XE, Shield_Behavior, 0x342);
// AnimationRequestClass: constructor 0x140278e50 writes all 0x30 bytes.
struct Animation_Request_XE {
    void* Animation;
    std::int32_t Value08, Animation_Id;
    std::int32_t Value10, Value14;
    float Frame, Speed;
    std::uint8_t Value20[0xc]; float Blend;
};
static_assert(sizeof(Animation_Request_XE) == 0x30);
XE_FIELD(Animation_Request_XE, Animation_Id, 0xc);
XE_FIELD(Animation_Request_XE, Frame, 0x18);
XE_FIELD(Animation_Request_XE, Speed, 0x1c);
XE_FIELD(Animation_Request_XE, Blend, 0x2c);
struct Object_Count_XE { std::uint8_t Padding[0x68]; std::int32_t Count; };
struct Object_Manager_XE {
    std::uint8_t Padding[0x18]; Object_Count_XE* Synchronized; Object_Count_XE* Unsynchronized;
};
XE_FIELD(Object_Count_XE, Count, 0x68);
XE_FIELD(Object_Manager_XE, Synchronized, 0x18);
XE_FIELD(Object_Manager_XE, Unsynchronized, 0x20);
struct Cursor_XE { std::uint8_t Padding[0x10a8]; std::uint32_t State; };
XE_FIELD(Cursor_XE, State, 0x10a8);
struct Path_Record_XE { std::uint8_t Bytes[0x34]; };
struct Path_XE {
    std::uint8_t Padding00[0x18]; Path_Record_XE* First; Path_Record_XE* Last;
    std::uint8_t Padding28[0x38]; std::uint32_t Current;
};
XE_FIELD(Path_XE, First, 0x18);
XE_FIELD(Path_XE, Last, 0x20);
XE_FIELD(Path_XE, Current, 0x60);

game_stl::String* Lookup_Diagnostic_Name_XE(std::uintptr_t table, game_stl::String* out, std::int32_t id) {
    void* receiver = table==0x140b31140?foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Model_Animation):table==0x140b31100?foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Locomotor_State):*reimpl::at<void*>(table);
    // signature from call site: 0x1403b2e1c / 0x1403b31fe /
    // 0x1403b3626, rcx = table object, rdx = string output, r8d = id.
    using Lookup = game_stl::String* (*)(void*, game_stl::String*, std::int32_t);
    return (*static_cast<Lookup**>(receiver))[5](receiver, out, id);
}

// The original repeatedly uses the same narrow/wide stack slots. Reuse them
// here too, and release each narrow copy before drawing the wide copy.
struct Diagnostic_Text_XE {
    Diagnostics_XE* Display;
    std::int32_t Y;
    float* Color;
    game_stl::String Narrow;
    game_stl::WString Wide;
    char Buffer[256];
    void Draw_Wide() {
        float copy[4];
        leaf::Copy_Float4(copy, Color);
        leaf::Cache_Draw_Text_UD(Display, &Wide, 8, Y, copy);
        Y += Display->Font->Height;
        game_stl::Tidy(&Wide);
    }
    void Draw_Buffer() {
        game_stl::Construct_Empty(&Narrow);
        leaf::Assign_String_TA(&Narrow, Buffer, std::strlen(Buffer));
        leaf::Construct_Wide_From_UTF8_BP(&Wide, reinterpret_cast<const std::string*>(&Narrow));
        game_stl::Tidy(&Narrow);
        Draw_Wide();
    }
    template<class... Args> void Format(std::uintptr_t text, Args... args) {
        leaf::Format_Narrow_Unbounded_Flagged_IY(Buffer, reimpl::at<const char>(text), args...);
        Draw_Buffer();
    }
    void Named(std::uintptr_t table, std::int32_t id, std::uintptr_t format) {
        game_stl::String name;
        auto* result = Lookup_Diagnostic_Name_XE(table, &name, id);
        leaf::Format_Narrow_Unbounded_Flagged_IY(Buffer, reimpl::at<const char>(format), result->c_str());
        game_stl::Tidy(&name);
        Draw_Buffer();
    }
};

void Draw_Animation_Diagnostics_XE(Diagnostic_Text_XE& text, Diagnostic_Object_XE* object,
                                 Animation_Request_XE& request) {
    text.Named(0x140b31140, ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object)), 0x140867028);
    const float frame = ::gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));
    const auto count = reimpl::original<std::uint64_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(0x140395570)(object, 0, 0, 0);
    text.Format(0x140867048, static_cast<double>(frame), static_cast<std::uint32_t>(count));
    leaf::Init_Record30_Default(&request);
    leaf::Copy_Animation_Request_SX(object, &request);
    text.Format(0x140867070, static_cast<double>(request.Speed));
    if (gameobject::Model_Flag_108(object)) {
        Animation_Request_XE blend;
        leaf::Init_Record30_Default(&blend);
        leaf::Copy_Animation_Request_SY(object, &blend);
        text.Named(0x140b31140, blend.Animation_Id, 0x140867090);
        text.Format(0x1408670b0, static_cast<std::int32_t>(blend.Blend * 100.0f));
        text.Format(0x1408670d0, static_cast<double>(blend.Frame));
        leaf::Reset_Animation_Request_OS(&blend);
    } else {
        text.Y += text.Display->Font->Height * 3;
    }
    text.Y += text.Display->Font->Height;
}

void Draw_Locomotor_Diagnostics_XE(Diagnostic_Text_XE& text, Diagnostic_Object_XE* object) {
    auto* data = object->Locomotor;
    // signature from call site 0x1403b3531: rcx = GameObjectClass,
    // edx = behavior kind 1; returned full rax is a behavior pointer.
    using Behavior = void* (*)(void*, std::uint32_t);
    void* behavior = reinterpret_cast<Behavior>(object->Vtable[2])(object, 1);
    if (!data || !behavior) return;
    text.Format(0x1408670f0);
    text.Named(0x140b31100, data->State, 0x140867100);
    text.Format(0x140867118, static_cast<double>(data->Speed));
    // signatures from call sites 0x1403b37f4 and 0x1403b38d6:
    // only rcx is defined, xmm0 is consumed as float; slots 91 and 92.
    using Rate = float (*)(void*);
    const float acceleration = (*static_cast<Rate**>(behavior))[91](behavior);
    text.Format(0x140867130, static_cast<double>(acceleration));
    const float deceleration = (*static_cast<Rate**>(behavior))[92](behavior);
    text.Format(0x140867148, static_cast<double>(deceleration));
    auto* path = static_cast<Path_XE*>(collision::Collision_Last_Ticket(data));
    if (path && path->Current < static_cast<std::uint32_t>(path->Last - path->First)) {
        const auto id = leaf::Get_Vector34_Int_KT_Entry(&path->First, path->Current);
        text.Format(0x140867160, id);
    }
}

void Draw_Health_And_Audio_XE(Diagnostic_Text_XE& text, Diagnostic_Object_XE* object) {
    if (object->Planet_Behavior != 0xff && object->Planet) {
        auto* planet = object->Planet;
        text.Format(0x140867178);
        text.Format(0x140867188, static_cast<double>(planet->Allegiance));
        text.Format(0x1408671a8, static_cast<double>(planet->Target_Allegiance));
    }
    if (object->Tactical) {
        text.Format(0x1408671c8);
        const float health = leaf::Get_Speed_Fraction_RN(object);
        text.Format(0x1408671d8, static_cast<double>(object->Health), static_cast<double>(health * 100.0f));
        if (object->Shield_Behavior != 0xff) {
            const float ratio = leaf::Clamped_Ratio_Of_Child_Value_Entry(object);
            const float value = leaf::Read_Float_FC_Or_Zero(object);
            text.Format(0x140867200, static_cast<double>(value), static_cast<double>(ratio * 100.0f));
        }
        if (object->Energy_Behavior != 0xff) {
            const float ratio = leaf::Clamped_Ratio_Of_Ref298_Entry(object);
            const float value = reimpl::original<float (*)(void*)>(0x1403963c0)(object);
            text.Format(0x140867228, static_cast<double>(value), static_cast<double>(ratio * 100.0f));
        }
    }
    text.Y += text.Display->Font->Height;
    text.Format(0x140867250);
    const Position_XE listener = *audio::Primary_Audio_Field<Position_XE,0x1000>();
    text.Format(0x140867260, static_cast<double>(listener.X), static_cast<double>(listener.Y), static_cast<double>(listener.Z));
    const float x = object->Position.X - listener.X;
    const float y = object->Position.Y - listener.Y;
    const float z = object->Position.Z - listener.Z;
    const float distance = foundation::Square_Root((x*x + y*y) + z*z);
    text.Format(0x140867290, static_cast<double>(distance));
    text.Y += text.Display->Font->Height;
    text.Format(0x1408672c0);
    auto* cursor = static_cast<Cursor_XE*>(engine::input::Get_Cursor_Manager());
    void* receiver = engine::input::Get_Cursor_Manager();
    const char* state = reimpl::original<const char* (*)(void*, std::uint32_t)>(0x140262580)(receiver, cursor->State);
    text.Format(0x1408672d8, state);
}

void Trim_Diagnostic_Lines_XE(Diagnostics_XE* display) {
    while (display->Used < display->Count) {
        void* line = display->Lines[display->Used];
        if (line) {
            // signature from call site 0x1403b4628: deleting destructor
            // slot 0, rcx = cached draw object, edx = 1, unused return.
            using Destroy = void* (*)(void*, std::uint32_t);
            (*static_cast<Destroy**>(line))[0](line, 1);
        }
        const auto index = display->Used;
        const auto count = display->Count;
        if (index >= 0 && index < count) {
            const auto remaining = static_cast<std::uint32_t>(count - index - 1);
            if (remaining) {
                if (display->Capacity & 0x80000000u) {
                    std::memmove(display->Lines + index, display->Lines + index + 1,
                                 static_cast<std::int64_t>(static_cast<std::int32_t>(remaining)) * 8);
                } else if (static_cast<std::int32_t>(remaining) > 0) {
                    for (std::uint32_t i = 0; i < remaining; ++i)
                        display->Lines[index + i] = display->Lines[index + i + 1];
                }
            }
            --display->Count;
        }
    }
}
} // namespace

namespace leaf {
// Original name unknown. Draws object diagnostics into the GUI text cache.
void Draw_Object_Diagnostics_XE(void* self, void* target, const float* position) {
    auto* display = static_cast<Diagnostics_XE*>(self);
    auto* object = static_cast<Diagnostic_Object_XE*>(target);
    display->Used = 0;
    std::int32_t y = 8;
    if (display->Enabled) {
        float color[4];
        engine::graphics::Color_Set<float* (*)(float*, float, float, float, float)>(color, 0.0f, 1.0f, 0.0f, 1.0f);
        Diagnostic_Text_XE text;
        text.Display = display; text.Y = y; text.Color = color;
        auto* manager = *engine::modes::Manager_Field<Object_Manager_XE*,0x38>();
        if (manager) {
            auto* unsynchronized = manager->Unsynchronized;
            text.Format(0x140866e60, manager->Synchronized->Count);
            text.Format(0x140866e80, unsynchronized->Count);
            text.Y += display->Font->Height;
        }
        if (object) {
            text.Wide.Size = 0; text.Wide.Capacity = 7; text.Wide.Buffer[0] = 0;
            Assign_Wide_Text_TC(&text.Wide, reimpl::at<const wchar_t>(0x140866ea0), 0x16);
            text.Draw_Wide();
            text.Y += display->Font->Height;
            text.Format(0x140866ed0, object->Id);
            text.Format(0x140866ef0, object->Owner);
            if (object->Parent) text.Format(0x140866f10, object->Parent->Id);
            else text.Format(0x140866f30);
            if (object->Parent_Mode_Id == 0x3fffff) text.Format(0x140866f70);
            else text.Format(0x140866f50, object->Parent_Mode_Id);
            text.Format(0x140866f90, static_cast<double>(object->Position.X), static_cast<double>(object->Position.Y), static_cast<double>(object->Position.Z));
            text.Format(0x140866fb8, static_cast<double>(object->Facing.X), static_cast<double>(object->Facing.Y), static_cast<double>(object->Facing.Z));
            text.Format(0x140866fe0, static_cast<double>(object->Display_Facing.X), static_cast<double>(object->Display_Facing.Y), static_cast<double>(object->Display_Facing.Z));
            if (object->Type) text.Format(0x140867008, object->Type->Name.c_str());
            text.Y += display->Font->Height;
            Animation_Request_XE request;
            Draw_Animation_Diagnostics_XE(text, object, request);
            Draw_Locomotor_Diagnostics_XE(text, object);
            Draw_Health_And_Audio_XE(text, object);
            Reset_Animation_Request_OS(&request);
        }
        y = text.Y;

    }
    Draw_Cell_Diagnostics_UM(display, position, y);
    Trim_Diagnostic_Lines_XE(display);
}
REIMPL_REPLACE(0x1403b21d0, leaf::Draw_Object_Diagnostics_XE);
} // namespace leaf

namespace {
struct Marker_Object_XE;
struct Marker_Type_XE {
    std::uint8_t Padding00[0x8d0]; Marker_Type_XE* Base_Type;
    std::uint8_t Padding8d8[0xf48]; game_stl::String Icon;
    std::uint8_t Padding1840[0x538]; game_stl::String Base_Location;
    std::uint8_t Padding1d98[0x45c]; float Shield_Range;
    std::uint8_t Padding21f8[0xf8]; void* Reference;
};
XE_FIELD(Marker_Type_XE, Base_Type, 0x8d0);
XE_FIELD(Marker_Type_XE, Icon, 0x1820);
XE_FIELD(Marker_Type_XE, Base_Location, 0x1d78);
XE_FIELD(Marker_Type_XE, Shield_Range, 0x21f4);
XE_FIELD(Marker_Type_XE, Reference, 0x22f0);
struct Marker_Object_XE {
    std::uint8_t Padding00[0x50]; std::uint32_t Id;
    std::uint8_t Padding54[0x244]; Marker_Type_XE* Type;
    std::uint8_t Padding2a0[0x110]; std::int32_t Marker_Id;
};
XE_FIELD(Marker_Object_XE, Id, 0x50);
XE_FIELD(Marker_Object_XE, Type, 0x298);
XE_FIELD(Marker_Object_XE, Marker_Id, 0x3b0);
struct Pointer_Array_XE { void** Data; std::int32_t Count; std::uint32_t Capacity; };
struct Marker_Array_XE { void* Vtable; Pointer_Array_XE Values; };
XE_FIELD(Pointer_Array_XE, Data, 0);
XE_FIELD(Pointer_Array_XE, Count, 8);
XE_FIELD(Pointer_Array_XE, Capacity, 0xc);
XE_FIELD(Marker_Array_XE, Values, 8);
static_assert(sizeof(Marker_Array_XE) == 0x18);
struct Marker_Display_XE {
    std::uint8_t Padding00[0x2150]; void* Mode;
    std::uint8_t Padding2158[0x8f8]; Marker_Array_XE In_Base, Out_Base, Unused;
    std::uint8_t Padding2a98[0x38]; float Scale;
    std::uint8_t Padding2ad4[8]; std::int32_t Object_Count;
    std::uint8_t Padding2ae0[4]; std::uint8_t Visible;
};
XE_FIELD(Marker_Display_XE, Mode, 0x2150);
XE_FIELD(Marker_Display_XE, In_Base, 0x2a50);
XE_FIELD(Marker_Display_XE, Out_Base, 0x2a68);
XE_FIELD(Marker_Display_XE, Unused, 0x2a80);
XE_FIELD(Marker_Display_XE, Scale, 0x2ad0);
XE_FIELD(Marker_Display_XE, Object_Count, 0x2adc);
XE_FIELD(Marker_Display_XE, Visible, 0x2ae4);
struct Marker_Key_XE { std::int32_t Object_Id; std::uint32_t Type_Id; };
XE_FIELD(Marker_Key_XE, Object_Id, 0);
XE_FIELD(Marker_Key_XE, Type_Id, 4);
struct Marker_Type_List_XE { std::uint8_t Padding[0x20f8]; std::uint8_t List[0x10]; };
XE_FIELD(Marker_Type_List_XE, List, 0x20f8);

void Remove_Pointer_XE(Pointer_Array_XE& array, std::int32_t index) {
    if (index < 0 || index >= array.Count) return;
    const auto count = static_cast<std::uint32_t>(array.Count - index - 1);
    if (count) {
        if (array.Capacity & 0x80000000u) {
            std::memmove(array.Data + index, array.Data + index + 1,
                         static_cast<std::int64_t>(static_cast<std::int32_t>(count)) * 8);
        } else if (static_cast<std::int32_t>(count) > 0) {
            for (std::uint32_t i = 0; i < count; ++i) array.Data[index + i] = array.Data[index + i + 1];
        }
    }
    --array.Count;
}

// The three temporary arrays start with capacity flags zero. Their growth
// paths in 0x1403d7874..0x1403d7f45 use the game's array allocator, and
// preserve the high capacity bit rather than adopting the DLL allocator.
void Append_Pointer_XE(Pointer_Array_XE& array, void* value) {
    const auto capacity = static_cast<std::int32_t>(array.Capacity << 1) >> 1;
    if (capacity <= array.Count) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        const auto next = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth);
        if (next == 0) {
            if (array.Data) {
                game_stl::Game_Delete(array.Data, 0);
                array.Data = nullptr; array.Count = 0; array.Capacity &= 0x80000000u;
            }
            array.Data[array.Count++] = value;
            return;
        }
        const auto elements = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)));
        const auto bytes = elements > UINT64_MAX / 8 ? UINT64_MAX : elements * 8;
        auto* replacement = reimpl::original<void** (*)(std::uint64_t)>(0x140769c9c)(bytes);
        if (array.Data) {
            const auto copy = capacity < static_cast<std::int32_t>(next) ? capacity : static_cast<std::int32_t>(next);
            for (std::int32_t i = 0; i < copy; ++i) replacement[i] = array.Data[i];
            game_stl::Game_Delete(array.Data, 0);
        } else {
            array.Count = 0;
        }
        array.Data = replacement;
        array.Capacity = (array.Capacity & 0x80000000u) | (next & 0x7fffffffu);
        if (array.Count > static_cast<std::int32_t>(next)) array.Count = static_cast<std::int32_t>(next);
    }
    array.Data[array.Count++] = value;
}

bool Contains_Pointer_XE(const Pointer_Array_XE& array, void* value) {
    for (std::int32_t i = 0; i < array.Count; ++i) if (array.Data[i] == value) return true;
    return false;
}

// All marker virtual signatures are from call sites in 0x1403d7790.
// 0x1403d8002/82a0/85e7/8d96/91d5: slot 20, rcx = marker,
// rdx = narrow icon, r8d = 0; no return is used.
void Set_Marker_Icon_XE(void* marker, Marker_Type_XE* type) {
    game_stl::String copy;
    leaf::Copy_String_Construct(&copy, &type->Icon);
    using Set = void (*)(void*, const char*, std::uint32_t);
    (*static_cast<Set**>(marker))[20](marker, copy.c_str(), 0);
    game_stl::Tidy(&copy);
}
// 0x1403d804d/82b6/85fa/8ddf/9216: slot 22, edx = 0.
void Reset_Marker_XE(void* marker) {
    using Set = void (*)(void*, std::uint32_t);
    (*static_cast<Set**>(marker))[22](marker, 0);
}
// 0x1403d805b/82de/8625/8dfd/9239: slot 16, dl = visibility.
void Show_Marker_XE(void* marker, std::uint8_t visible) {
    using Set = void (*)(void*, std::uint8_t);
    (*static_cast<Set**>(marker))[16](marker, visible);
}
Marker_Key_XE* Marker_Key_Of_XE(void* marker) {
    return reinterpret_cast<Marker_Key_XE*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(marker), 1));
}
bool Marker_Matches_Type_XE(void* marker, void* type) {
    auto* key = Marker_Key_Of_XE(marker);
    if (!key) return false;
    auto* found = static_cast<Marker_Type_List_XE*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), key->Type_Id));
    return leaf::Pair_List_Contains_Key(&found->List, type);
}

void Post_Marker_Id_XE(Marker_Object_XE* object, std::uint32_t marker) {
    void* allocation = game_stl::Game_New(0x50);
    void* event = allocation ? leaf::Construct_SetMarkerID_Event(allocation) : nullptr;
    leaf::Set_Dword_Pair_RV(event, object->Id, marker);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
}

void Reuse_Type_Markers_XE(Marker_Display_XE* display, Pointer_Array_XE& linked) {
    for (std::int32_t i = 0; i < linked.Count; ++i) {
        auto* type = static_cast<Marker_Type_XE*>(linked.Data[i]);
        void* reference = type->Reference;
        for (std::int32_t j = display->Unused.Values.Count - 1; j >= 0; --j) {
            void* marker = display->Unused.Values.Data[j];
            if (Marker_Matches_Type_XE(marker, reference)) {
                Set_Marker_Icon_XE(marker, type);
                Reset_Marker_XE(marker);
                Show_Marker_XE(marker, 1);
                leaf::Set_Pointer_Slot_RX(marker, type, 2);
                Remove_Pointer_XE(display->Unused.Values, j);
            }
        }
    }
}

void Reuse_Object_Markers_XE(Marker_Display_XE* display, Pointer_Array_XE& objects) {
    for (std::int32_t i = objects.Count - 1; i >= 0; --i) {
        auto* object = static_cast<Marker_Object_XE*>(objects.Data[i]);
        auto* type = object->Type;
        for (std::int32_t j = 0; j < display->Unused.Values.Count; ++j) {
            void* marker = display->Unused.Values.Data[j];
            if (!Marker_Matches_Type_XE(marker, type)) continue;
            Set_Marker_Icon_XE(marker, type);
            Reset_Marker_XE(marker);
            float color[4];
            engine::graphics::Color_Constructor<float* (*)(float*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(color, 255, 255, 255, 192);
            // signature from call site 0x1403d82ce: slot 2,
            // rcx = marker, rdx = color (16 bytes).
            using Color = void (*)(void*, const float*);
            (*static_cast<Color**>(marker))[2](marker, color);
            Show_Marker_XE(marker, 1);
            leaf::Set_Pointer_Slot_RX(marker, type, 2);
            const float range = type->Shield_Range;
            if (range > 0.0f) {
                // signature from call site 0x1403d8310: slot 26,
                // rcx = marker, rdx = shield_range.tga.
                using Texture = void (*)(void*, const char*);
                (*static_cast<Texture**>(marker))[26](marker, "shield_range.tga");
                if (display->Scale > 0.0f) {
                    // Stack local at rbp-0x70 is eight bytes, up to rbp-0x68.
                    // signature from call site 0x1403d832d: slot 89, rdx output.
                    float dimensions[2];
                    using Dimensions = void (*)(void*, float*);
                    (*static_cast<Dimensions**>(marker))[89](marker, dimensions);
                    const float scale = ((range * display->Scale) * 2.0f) / dimensions[0];
                    // signature from call site 0x1403d834e: slot 6,
                    // rcx = marker, xmm1 = scale; rdx is volatile after slot 89.
                    using Scale = void (*)(void*, float);
                    (*static_cast<Scale**>(marker))[6](marker, scale);
                }
            }
            Remove_Pointer_XE(objects, i);
            Remove_Pointer_XE(display->Unused.Values, j);

            break;
        }
    }
}

void Reuse_Base_Types_XE(Marker_Display_XE* display, Pointer_Array_XE& types) {
    for (std::int32_t i = types.Count - 1; i >= 0; --i) {
        auto* type = static_cast<Marker_Type_XE*>(types.Data[i]);
        for (std::int32_t j = 0; j < display->Unused.Values.Count; ++j) {
            void* marker = display->Unused.Values.Data[j];
            if (!Marker_Matches_Type_XE(marker, type)) continue;
            Set_Marker_Icon_XE(marker, type);
            Reset_Marker_XE(marker);
            Show_Marker_XE(marker, 1);
            leaf::Set_Pointer_Slot_RX(marker, type, 2);
            Remove_Pointer_XE(types, i);
            Remove_Pointer_XE(display->Unused.Values, j);
            break;
        }
    }
}

void* Take_Marker_By_Id_XE(Pointer_Array_XE& array, Pointer_Array_XE& objects,
                           std::int32_t object_index, std::int32_t id) {
    for (std::int32_t j = 0; j < array.Count; ++j) {
        void* marker = array.Data[j];
        auto* key = Marker_Key_Of_XE(marker);
        if (!key || key->Object_Id != id) continue;
        Remove_Pointer_XE(objects, object_index);
        Remove_Pointer_XE(array, j);
        return marker;
    }
    return nullptr;
}

void Reassign_Remaining_Markers_XE(Marker_Display_XE* display, Pointer_Array_XE& objects) {
    for (std::int32_t i = objects.Count - 1; i >= 0; --i) {
        auto* object = static_cast<Marker_Object_XE*>(objects.Data[i]);
        if (!object || object->Marker_Id == -1) continue;
        auto* type = object->Type;
        game_stl::String location;
        leaf::Copy_String_Construct(&location, &type->Base_Location);
        void* marker = nullptr;
        Pointer_Array_XE* first = nullptr;
        Pointer_Array_XE* second = nullptr;
        if (foundation::Compare_Case_Insensitive(location.c_str(), "IN_BASE") == 0) {
            first = &display->In_Base.Values; second = &display->Out_Base.Values;
        } else if (foundation::Compare_Case_Insensitive(location.c_str(), "OUT_BASE") == 0) {
            first = &display->Out_Base.Values; second = &display->In_Base.Values;
        }
        if (first) {
            marker = Take_Marker_By_Id_XE(*first, objects, i, object->Marker_Id);
            if (!marker) marker = Take_Marker_By_Id_XE(*second, objects, i, object->Marker_Id);
        }
        if (marker) {
            leaf::Set_Pointer_Slot_RX(marker, object, 0);
            Set_Marker_Icon_XE(marker, type);
            Reset_Marker_XE(marker);
            Show_Marker_XE(marker, display->Visible != 0);
        } else {
            Post_Marker_Id_XE(object, 0xffffffffu);
        }
        game_stl::Tidy(&location);
    }
}

void* Take_First_Marker_XE(Pointer_Array_XE& array) {
    if (array.Count <= 0) return nullptr;
    void* marker = array.Data[0];
    Remove_Pointer_XE(array, 0);
    return marker;
}
void Assign_Available_Markers_XE(Marker_Display_XE* display, Pointer_Array_XE& objects) {
    for (std::int32_t i = 0; i < objects.Count; ++i) {
        auto* object = static_cast<Marker_Object_XE*>(objects.Data[i]);
        if (!object) continue;
        auto* type = object->Type;
        game_stl::String location;
        leaf::Copy_String_Construct(&location, &type->Base_Location);
        void* marker = nullptr;
        if (foundation::Compare_Case_Insensitive(location.c_str(), "IN_BASE") == 0) {
            if (display->In_Base.Values.Count > 0) marker = Take_First_Marker_XE(display->In_Base.Values);
            else if (display->Out_Base.Values.Count > 0) marker = Take_First_Marker_XE(display->Out_Base.Values);
        } else if (foundation::Compare_Case_Insensitive(location.c_str(), "OUT_BASE") == 0) {
            if (display->Out_Base.Values.Count > 0) marker = Take_First_Marker_XE(display->Out_Base.Values);
            else if (display->In_Base.Values.Count > 0) marker = Take_First_Marker_XE(display->In_Base.Values);
        }
        if (marker) {
            leaf::Set_Pointer_Slot_RX(marker, object, 0);
            Set_Marker_Icon_XE(marker, type);
            Reset_Marker_XE(marker);
            Show_Marker_XE(marker, display->Visible != 0);
            auto* key = Marker_Key_Of_XE(marker);
            const auto marker_id = static_cast<std::uint32_t>(key->Object_Id);
            Post_Marker_Id_XE(object, marker_id);
        }
        game_stl::Tidy(&location);
    }
}
} // namespace

namespace leaf {
void Refresh_Planet_Markers_XE(void* self) {
    auto* display = static_cast<Marker_Display_XE*>(self);
    // signature from call site 0x1403d77bf: slot 2, rcx = mode,
    // edx = 3; full rax supplies the unused first argument to Get_Embedded_Record_RX.
    using Get = void* (*)(void*, std::uint32_t);
    void* mode = display->Mode;
    void* result = (*static_cast<Get**>(mode))[2](mode, 3);
    auto* source = static_cast<Marker_Array_XE*>(Get_Embedded_Record_RX(result, display->Mode));
    Pointer_Array_XE base_types{}, linked_types{}, objects{};
    display->Object_Count = source->Values.Count;
    for (std::int32_t i = 0; i < source->Values.Count; ++i) {
        auto* object = static_cast<Marker_Object_XE*>(source->Values.Data[i]);
        auto* type = object->Type;
        if (type->Base_Type && !Contains_Pointer_XE(base_types, type->Base_Type)) {
            if (!type->Reference) Append_Pointer_XE(base_types, type->Base_Type);
            else Append_Pointer_XE(linked_types, type);
        }
        if (!type->Reference) Append_Pointer_XE(objects, object);
        else Append_Pointer_XE(linked_types, type);
    }
    Reuse_Type_Markers_XE(display, linked_types);
    Reuse_Object_Markers_XE(display, objects);
    Reuse_Base_Types_XE(display, base_types);
    Reassign_Remaining_Markers_XE(display, objects);
    Assign_Available_Markers_XE(display, objects);
    if (objects.Data) game_stl::Game_Delete(objects.Data, 0);
    if (linked_types.Data) game_stl::Game_Delete(linked_types.Data, 0);
    if (base_types.Data) game_stl::Game_Delete(base_types.Data, 0);
}
REIMPL_REPLACE(0x1403d7790, leaf::Refresh_Planet_Markers_XE);
} // namespace leaf

namespace {
// GameObjectTypeClass fields read by 0x1400d3eb0. All strings use the
// executable's allocator and the MSVC string layout.
struct Planet_Type_XE {
    std::uint8_t Padding00[0x140]; game_stl::WString Name;
    std::uint8_t Padding160[0x530]; game_stl::String Map;
    std::uint8_t Padding6b0[0x1220]; game_stl::String Weather_Icon;
    std::uint8_t Padding18f0[0xa0]; game_stl::String Native_Icon;
    std::uint8_t Padding19b0[0x1f8]; game_stl::String Description[7];
};
XE_FIELD(Planet_Type_XE, Name, 0x140);
XE_FIELD(Planet_Type_XE, Map, 0x690);
XE_FIELD(Planet_Type_XE, Weather_Icon, 0x18d0);
XE_FIELD(Planet_Type_XE, Native_Icon, 0x1990);
XE_FIELD(Planet_Type_XE, Description, 0x1ba8);
struct Planet_Object_XE {
    void** Vtable;
    std::uint8_t Padding08[0x50]; std::int32_t Owner;
    std::uint8_t Padding5c[0x23c]; Planet_Type_XE* Type;
    void* Model_Provider;
};
XE_FIELD(Planet_Object_XE, Vtable, 0);
XE_FIELD(Planet_Object_XE, Owner, 0x58);
XE_FIELD(Planet_Object_XE, Type, 0x298);
XE_FIELD(Planet_Object_XE, Model_Provider, 0x2a0);
struct Faction_XE {
    std::uint8_t Padding00[0x68]; game_stl::WString Name;
    std::uint8_t Padding88[0x30]; float Color[4];
};
XE_FIELD(Faction_XE, Name, 0x68);
XE_FIELD(Faction_XE, Color, 0xb8);
struct Player_Faction_XE { std::uint8_t Padding[0x68]; Faction_XE* Faction; };
XE_FIELD(Player_Faction_XE, Faction, 0x68);
struct Preview_Scene_XE {
    void* Scene;
    std::uint8_t Padding08[0x16]; std::uint8_t Flag1e, Flag1f;
};
XE_FIELD(Preview_Scene_XE, Scene, 0);
XE_FIELD(Preview_Scene_XE, Flag1e, 0x1e);
XE_FIELD(Preview_Scene_XE, Flag1f, 0x1f);
static_assert(sizeof(Preview_Scene_XE) == 0x20);
struct Preview_Model_XE {
    std::uint8_t Padding00[0xc4]; std::int32_t Enabled;
    std::uint8_t Paddingc8[0x74]; float Color[4];
};
XE_FIELD(Preview_Model_XE, Enabled, 0xc4);
XE_FIELD(Preview_Model_XE, Color, 0x13c);
struct Preview_Bounds_XE { Position_XE Center; Position_XE Extent; };
static_assert(sizeof(Preview_Bounds_XE) == 0x18);
XE_FIELD(Preview_Bounds_XE, Center, 0);
XE_FIELD(Preview_Bounds_XE, Extent, 0xc);
struct Income_Behavior_XE { std::uint8_t Padding[0x28]; void* Target; };
XE_FIELD(Income_Behavior_XE, Target, 0x28);

void Copy_Game_String_XE(game_stl::String* out, const game_stl::String* source) {
    leaf::Copy_String_Construct(out, source);
}
void Init_Text_XE(game_stl::String* out, std::uintptr_t address, std::uint64_t length) {
    game_stl::Construct_Empty(out);
    leaf::Assign_String_TA(out, reimpl::at<const char>(address), length);
}
void Init_Wide_XE(game_stl::WString* out) {
    out->Size = 0; out->Capacity = 7; out->Buffer[0] = 0;
}
void Assign_Wide_XE(game_stl::WString* out, const game_stl::WString* source) {
    if (out != source) leaf::Assign_Wide_Text_TC(out, source->c_str(), source->Size);
}
// Inlined string construction, as in 0x1400d44c9..0x1400d4619
// and 0x1400d4824..0x1400d4962; no DLL-owned string is introduced.
void Prefix_Game_String_XE(game_stl::String* out, const char* prefix, std::uint64_t length,
                           const game_stl::String* source) {
    if (0x7fffffffffffffffull - source->Size < length) {
        leaf::Throw_Vector_Too_Long_RW();
        __assume(0);
    }
    const auto size = source->Size + length;
    std::uint64_t capacity = 15;
    char* data = out->Buffer;
    if (size > 15) {
        capacity = size | 15;
        if (capacity > 0x7fffffffffffffffull) capacity = 0x7fffffffffffffffull;
        else if (capacity < 22) capacity = 22;
        data = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
        out->Pointer = data;
    }
    out->Size = size; out->Capacity = capacity;
    std::memcpy(data, prefix, length);
    std::memmove(data + length, source->c_str(), source->Size);
    data[size] = 0;
}

void* Dialog_XE() { return engine::ui::Primary_GUI_Field<void,0>(); }
std::int32_t Planet_Dialog_Id_XE() { return engine::ui::Planet_Information().Dialog; }
void Clear_Image_XE(std::uintptr_t address, std::uint64_t length) {
    game_stl::String name;
    Init_Text_XE(&name, address, length);
    engine::ui::Clear_Named_Custom_Image_Border_Color(Dialog_XE(), Planet_Dialog_Id_XE(), reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
}
void Set_Image_XE(std::uintptr_t address, std::uint64_t length, const game_stl::String* image, std::int32_t kind) {
    game_stl::String name;
    Init_Text_XE(&name, address, length);
    float color[4];
    engine::graphics::Color_Constructor<float* (*)(float*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(color, 255, 255, 255, 255);
    leaf::Set_Gadget_Image_By_Name_BS(Dialog_XE(), Planet_Dialog_Id_XE(), reinterpret_cast<const std::string*>(&name), reinterpret_cast<const std::string*>(image), color, kind, 1);

    game_stl::Tidy(&name);
}
void Show_Image_XE(std::uint8_t visible) {
    // The original constructs IDC_MAP_ICON inline, with size 12.
    game_stl::String name;
    Init_Text_XE(&name, 0x140805320, 12);
    leaf::Set_Gadget_Visible_NY(Dialog_XE(), Planet_Dialog_Id_XE(), reinterpret_cast<const std::string*>(&name), visible);
    game_stl::Tidy(&name);
}
void Set_Planet_Label_XE(std::uintptr_t address, std::uint64_t length,
                         const game_stl::WString* text, const float* color) {
    game_stl::WString copy;
    Init_Wide_XE(&copy);
    leaf::Assign_Wide_Text_TC(&copy, text->c_str(), std::wcslen(text->c_str()));
    game_stl::String key;
    Init_Text_XE(&key, address, length);
    if (!color) color = static_cast<const float*>(engine::graphics::Palette_Color(1));
    leaf::Set_Gadget_Text_Color_By_Name_BS(Dialog_XE(), Planet_Dialog_Id_XE(), reinterpret_cast<const std::string*>(&key), reinterpret_cast<const std::wstring*>(&copy), color);
    game_stl::Tidy(&key);
    game_stl::Tidy(&copy);
}

void* Render_Planet_Preview_XE(Planet_Object_XE* object) {
    void* memory = game_stl::Game_New(0x20);
    auto* preview = memory ? reimpl::original<Preview_Scene_XE* (*)(void*)>(0x140271330)(memory) : nullptr;
    // signatures from call sites 0x1400d3f78 and 0x1400d3f89:
    // provider slot 4 takes rcx, edx = 0, returns model in rax;
    // model slot 0 only receives rcx (rdx is the vtable scratch).
    using Model = void* (*)(void*, std::uint32_t);
    void* provider = object->Model_Provider;
    void* model = (*static_cast<Model**>(provider))[4](provider, 0);
    if (model) {
        using AddRef = void (*)(void*);
        (*static_cast<AddRef**>(model))[0](model);
    }
    leaf::Set_Model_Animation_State_RO(model, 0, 0, 1, 0.0f, 0.0f, 0.0f, 0);
    auto* hierarchy = static_cast<Preview_Model_XE*>(game::Get_Hierarchy_Model(model));
    hierarchy->Enabled = 1;
    for (float& value : hierarchy->Color) value = 1.0f;
    leaf::Initialize_Scene_Preview_UV(preview, model, 0);
    preview->Flag1f = 1;
    void* camera = nullptr;
    if (preview->Scene) {
        // signature from call site 0x1400d4011: slot 9, rcx only,
        // full rax is the camera receiver used below.
        using Camera = void* (*)(void*);
        camera = (*static_cast<Camera**>(preview->Scene))[9](preview->Scene);
    }
    // signature from call site 0x1400d4022: model slot 7,
    // rcx only, full rax points to twelve floats.
    using Matrix = const float* (*)(void*);
    float transform[12];
    std::memcpy(transform, (*static_cast<Matrix**>(model))[7](model), sizeof transform);
    const float pi = *reimpl::at<const float>(0x1408007dc); // 3.14159274f
    const float angle = ((pi * 2.0f) / 360.0f) * 150.0f;
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof bits);
    const bool use_trig = (bits & 0x7f800000u) > 0x1d000000u;
    const float sine = use_trig ? foundation::Sine(angle) : angle;
    const float cosine = use_trig ? foundation::Cosine(angle) : 1.0f;
    for (std::int32_t row = 0; row < 3; ++row) {
        const float x = transform[row * 4], y = transform[row * 4 + 1];
        transform[row * 4] = x * cosine + y * sine;
        transform[row * 4 + 1] = y * cosine - x * sine;
    }
    const Position_XE center{transform[3], transform[7], transform[11]};
    // signature from call site 0x1400d4211: model slot 5,
    // rcx = model, rdx = matrix; the call consumes no return.
    using SetMatrix = void (*)(void*, const float*);
    (*static_cast<SetMatrix**>(model))[5](model, transform);
    Preview_Bounds_XE bounds;
    reimpl::original<void (*)(void*, void*)>(0x140264c70)(model, &bounds);
    float fov;
    leaf::Read_Sub_Words_48_4c_Entry(camera, reinterpret_cast<std::uint32_t*>(&fov), nullptr);
    const float radius = foundation::Square_Root((bounds.Extent.Y * bounds.Extent.Y + bounds.Extent.X * bounds.Extent.X) + bounds.Extent.Z * bounds.Extent.Z);
    const Position_XE direction = *engine::config::Game_Constants_Field<Position_XE,0x11884>();
    const float tangent = std::tan(fov * 0.5f);
    const float distance = (radius * 0.5f) / tangent;
    const Position_XE start{center.X + direction.X * distance, center.Y + direction.Y * distance, center.Z + direction.Z * distance};
    leaf::Translate_Camera_Local_BT(camera, &start.X);
    // Original stack slot at rbp+0x108 is 0x38 bytes up to the FileClass.
    float look_at[14];
    leaf::Look_At_Matrix_CH(look_at, &start.X, &center.X, 0.0f);
    leaf::Copy_Block48_LS_Entry(camera, reinterpret_cast<const std::uint32_t*>(look_at));
    void* scene = preview->Scene;
    using SetLight = void (*)(void*, std::int32_t, float, std::int32_t);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 0, 0.5f, -1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 1, 0.0f, -1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 2, 0.0f, -1);
    const Position_XE ambient = *engine::config::Game_Constants_Field<Position_XE,0x11890>();
    engine::graphics::Set_Game_Scene_Ambient(scene, &ambient.X, -1);
    leaf::Set_Light_Direction_Angles_BW(scene, 0, ((pi * 2.0f) / 360.0f) * -30.0f, ((pi * 2.0f) / 360.0f) * 45.0f, -1);
    reimpl::original<void (*)(void*, float, float, float, float)>(0x140271a00)(preview, *engine::config::Game_Constants_Field<float,0x11850>(), *engine::config::Game_Constants_Field<float,0x11854>(), *engine::config::Game_Constants_Field<float,0x11858>(), *engine::config::Game_Constants_Field<float,0x1185c>());
    reimpl::original<void (*)(void*, float, float, float, float, float, float)>(0x1402719f0)(preview, -0.25f, 0.25f, 0.25f, -0.25f, 1.0f, 10000.0f);
    preview->Flag1e = 0;
    leaf::Clear_Target_Flag_LK_Entry(preview, 0.0f, 1, 0.0f, 1.0f);
    leaf::Render_Planet_Icon_PW();
    leaf::Destroy_Preview_Scene_PE(preview);
    game_stl::Game_Delete(preview, 0x20);
    return model;
}

void Fill_Planet_Images_XE(Planet_Object_XE* object, game_stl::String* weather,
                          game_stl::String* map, game_stl::String* path,
                          void* file, game_stl::String* native) {
    Copy_Game_String_XE(weather, &object->Type->Weather_Icon);
    const auto removed = weather->Size < 4 ? weather->Size : 4;
    char* data = weather->Capacity > 15 ? weather->Pointer : weather->Buffer;
    weather->Size -= removed;
    std::memmove(data, data + removed, weather->Size + 1);
    game_stl::String prefixed;
    Prefix_Game_String_XE(&prefixed, "load", 4, weather);
    game_stl::Tidy(weather);
    *weather = prefixed;
    Set_Image_XE(0x1408052e0, 16, weather, 2);
    Clear_Image_XE(0x1408052e0, 16);
    Copy_Game_String_XE(map, &object->Type->Map);
    const char* begin = map->c_str();
    std::uint64_t position = UINT64_MAX;
    if (map->Size > 3) {
        const char* dot = static_cast<const char*>(std::memchr(begin, '.', map->Size - 3));
        while (dot) {
            if (std::memcmp(dot, ".ted", 4) == 0) { position = static_cast<std::uint64_t>(dot - begin); break; }
            dot = static_cast<const char*>(std::memchr(dot + 1, '.', map->Size - 3 - static_cast<std::uint64_t>(dot + 1 - begin)));
        }
    }
    if (position < map->Size) leaf::Replace_String_Range_SW(map, position, 4, reimpl::at<const char>(0x1408052f4), 4);
    Prefix_Game_String_XE(path, reimpl::at<const char>(0x1408164c8), 0x12, map);
    reimpl::original<void* (*)(void*, const std::string*)>(0x1402131e0)(file, reinterpret_cast<const std::string*>(path));
    const bool exists = reimpl::original<bool (*)(void*, std::int32_t, bool)>(0x140213840)(file, 0, false);
    if (exists) {
        Set_Image_XE(0x140805320, 12, map, 0);
        game_stl::String map_key;
        Init_Text_XE(&map_key, 0x140805320, 12);
        engine::ui::Restore_Named_Custom_Image_Border_Color(Dialog_XE(), Planet_Dialog_Id_XE(), reinterpret_cast<const std::string*>(&map_key));
        game_stl::Tidy(&map_key);
        Show_Image_XE(1);
    } else Show_Image_XE(0);
    Copy_Game_String_XE(native, &object->Type->Native_Icon);
    game_stl::String duplicate;
    Copy_Game_String_XE(&duplicate, &object->Type->Native_Icon);
    leaf::Assign_String_TA(native, duplicate.c_str(), duplicate.Size);
    game_stl::Tidy(&duplicate);
    Set_Image_XE(0x140805330, 15, native, 2);
    Clear_Image_XE(0x140805330, 15);
    game_stl::String overlay;
    Init_Text_XE(&overlay, 0x140805340, 16);
    Set_Image_XE(0x140805358, 18, &overlay, 2);
    game_stl::Tidy(&overlay);
    Clear_Image_XE(0x140805358, 18);
}

void Fill_Planet_Text_XE(Planet_Object_XE* object, Planet_Type_XE* type, Faction_XE* faction) {
    game_stl::WString text, title;
    Init_Wide_XE(&text); Init_Wide_XE(&title);
    auto* button = static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_BUTTON_PLANET_INFO"));
    Assign_Wide_XE(&title, button);
    float color[4];
    engine::graphics::Color_Set<float* (*)(float*, float, float, float, float)>(color, 1.0f, 1.0f, 1.0f, 1.0f);
    if (faction) std::memcpy(color, faction->Color, sizeof color);
    leaf::Format_Wide_String_TZ(&text, reimpl::at<const wchar_t>(0x1408053b0), title.c_str(), type->Name.c_str());
    Set_Planet_Label_XE(0x140804728, 22, &text, color);
    if (faction) {
        Assign_Wide_XE(&text, &faction->Name);
        Set_Planet_Label_XE(0x140805240, 18, &text, color);
    }
    // signature from call site 0x1400d5230: GameObjectClass slot 2,
    // rcx = object, edx = behavior 3; full rax is the income behavior.
    using GetBehavior = Income_Behavior_XE* (*)(void*, std::uint32_t);
    auto* income = reinterpret_cast<GetBehavior>(object->Vtable[2])(object, 3);
    const float amount = reimpl::original<float (*)(void*, void*)>(0x1403f8a60)(income, income->Target);
    leaf::Format_Wide_String_TZ(&text, reimpl::at<const wchar_t>(0x1408053c0), static_cast<double>(amount));
    Set_Planet_Label_XE(0x140805258, 17, &text, nullptr);
    game_stl::String name;
    game_stl::Construct_Empty(&name);
    const std::uintptr_t labels[] = {0x1408053d0, 0x1408053e8, 0x140805400, 0x140805418};
    const std::uint64_t lengths[] = {17, 19, 18, 18};
    for (std::size_t i = 0; i < 7; ++i) {
        leaf::Assign_String_TA(&name, type->Description[i].c_str(), type->Description[i].Size);
        auto* localized = static_cast<game_stl::WString*>(leaf::Find_Localized_Name_UQ(localization::Master_As<void>(), &name, 1));
        Assign_Wide_XE(&text, localized);
        if (i < 4) {
            Set_Planet_Label_XE(labels[i], lengths[i], &text, nullptr);
        } else if (i == 4) {
            float tactical_color[4];
            engine::graphics::Color_Constructor<float* (*)(float*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(tactical_color, 50, 200, 255, 255);
            leaf::Populate_Wrapped_Dialog_Text_TV(reimpl::at<const char>(0x140805430), reinterpret_cast<const std::wstring*>(&text), tactical_color);

        } else {
            void* list_style = engine::graphics::Palette_Color(1);
            leaf::Populate_Wrapped_Dialog_Text_TV(reimpl::at<const char>(i == 5 ? 0x140805448 : 0x140805460), reinterpret_cast<const std::wstring*>(&text), list_style);
        }
    }
    game_stl::Tidy(&name);

    game_stl::Tidy(&title);
    game_stl::Tidy(&text);
}
} // namespace

namespace leaf {
void Populate_Planet_Information_XE(void* target) {
    if (!target) return;
    auto* object = static_cast<Planet_Object_XE*>(target);
    auto* type = object->Type;
    auto* player = ::players::Native_Index_Lookup<Player_Faction_XE* (*)(void*, std::int32_t)>()(::players::Primary_Field<void>(), object->Owner);
    auto* faction = player ? player->Faction : nullptr;
    void* model = Render_Planet_Preview_XE(object);
    game_stl::String weather, map, path, native;
    // File local spans 0x108 bytes in the original frame (rbp+0x140
    // through rbp+0x248); preserve that space for its constructor.
    alignas(8) std::uint8_t file[0x108];
    Fill_Planet_Images_XE(object, &weather, &map, &path, file, &native);
    Fill_Planet_Text_XE(object, type, faction);
    game_stl::Tidy(&native);
    reimpl::original<void (*)(void*)>(0x1402132f0)(file);
    game_stl::Tidy(&path);
    game_stl::Tidy(&map);
    game_stl::Tidy(&weather);
    // signature from call site 0x1400d5c30: model release slot 1,
    // rcx only; no return is consumed.
    using Release = void (*)(void*);
    (*static_cast<Release**>(model))[1](model);
}
REIMPL_REPLACE(0x1400d3eb0, leaf::Populate_Planet_Information_XE);
} // namespace leaf
