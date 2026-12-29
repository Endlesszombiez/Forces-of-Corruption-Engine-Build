#include "game/modes/threat_cells.hpp"
#include "game/modes/threat_terms.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/development_session.hpp"
#include "game/application/content_title.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/text/mutable_text.hpp"
#include <cwctype>
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/console/storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "core/hook.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/io/verbose_log.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_abq/leaf_api_abq.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
using B = std::uint8_t;
using I = std::int32_t;
using U = std::uint32_t;
using Q = std::uint64_t;
#define FIELD_ABV(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot_ABV(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}

// Original names unknown. The 0x78-byte saved commands and 0x68-byte live
// commands are traversed independently at 1402fd450..1402fd542.
struct Saved_Command_ABV {
    B Active, Follow, Arrow, Pad03;
    U Value;
    void* Target;
    game_stl::String Name;
    I Kind;
    U Index;
    char Text[0x40];
};
FIELD_ABV(Saved_Command_ABV, Active, 0); FIELD_ABV(Saved_Command_ABV, Follow, 1);
FIELD_ABV(Saved_Command_ABV, Arrow, 2); FIELD_ABV(Saved_Command_ABV, Value, 4);
FIELD_ABV(Saved_Command_ABV, Target, 8); FIELD_ABV(Saved_Command_ABV, Name, 0x10);
FIELD_ABV(Saved_Command_ABV, Kind, 0x30); FIELD_ABV(Saved_Command_ABV, Index, 0x34);
FIELD_ABV(Saved_Command_ABV, Text, 0x38); static_assert(sizeof(Saved_Command_ABV) == 0x78);
struct Live_Command_ABV {
    B Active, Follow, Arrow, Pad03;
    U Value;
    void* Target;
    void* Object;
    B Pad18[8];
    char Text[0x48];
};
FIELD_ABV(Live_Command_ABV, Active, 0); FIELD_ABV(Live_Command_ABV, Follow, 1);
FIELD_ABV(Live_Command_ABV, Arrow, 2); FIELD_ABV(Live_Command_ABV, Value, 4);
FIELD_ABV(Live_Command_ABV, Target, 8); FIELD_ABV(Live_Command_ABV, Object, 0x10);
FIELD_ABV(Live_Command_ABV, Text, 0x20); static_assert(sizeof(Live_Command_ABV) == 0x68);
struct Screen_Text_ABV {
    void* Component;
    U Id;
    B Pad0c[4];
    game_stl::String Name;
    game_stl::WString Text;
    float Width;
    U Value54, Value58;
    B Flag5c, CheckWidth;
    B Pad5e[2];
    float Color[4];
};
FIELD_ABV(Screen_Text_ABV, Component, 0); FIELD_ABV(Screen_Text_ABV, Id, 8);
FIELD_ABV(Screen_Text_ABV, Name, 0x10); FIELD_ABV(Screen_Text_ABV, Text, 0x30);
FIELD_ABV(Screen_Text_ABV, Width, 0x50); FIELD_ABV(Screen_Text_ABV, Value54, 0x54);
FIELD_ABV(Screen_Text_ABV, Value58, 0x58); FIELD_ABV(Screen_Text_ABV, Flag5c, 0x5c);
FIELD_ABV(Screen_Text_ABV, CheckWidth, 0x5d); FIELD_ABV(Screen_Text_ABV, Color, 0x60);
static_assert(sizeof(Screen_Text_ABV) == 0x70);
struct Positioned_Component_ABV {
    B Pad00[0x78]; float Position[3];
};
FIELD_ABV(Positioned_Component_ABV, Position, 0x78);
struct Screen_Record_ABV {
    void* Component;
    Positioned_Component_ABV* Anchor;
    B Pad10[0x18];
};
FIELD_ABV(Screen_Record_ABV, Component, 0); FIELD_ABV(Screen_Record_ABV, Anchor, 8);
static_assert(sizeof(Screen_Record_ABV) == 0x28);
struct Campaign_Screen_ABV {
    B Pad00[0x48]; B Refresh, Enabled; B Pad4a[6];
    game_stl::String Movie; B Loop; B Pad71[7];
    Saved_Command_ABV SavedCommands[10];
    B Pad528[8]; Screen_Text_ABV* SavedText; I SavedTextCount; B Pad53c[4];
    B Pad540[8]; Screen_Record_ABV* SavedRecords; I SavedRecordCount; B Pad554[4];
    I Mode; B Pad55c[0xde8 - 0x55c]; I PlanetRowCount;
    B Paddec[0x1168 - 0xdec]; DynamicVectorClass<Screen_Text_ABV*> Text;
    B Pad1180[0x2118 - 0x1180]; B SavedEnabled; B Pad2119[3]; I PauseState;
    B Pad2120[0x30]; void* PendingPlanet;
    B Pad2158[0x54]; B Space; B Pad21ad[0x17]; B Mask;
    B Pad21c5[0x63]; DynamicVectorClass<Screen_Record_ABV> Records;
    B Pad2240[0x50]; Live_Command_ABV Commands[10];
    B Pad26a0[0x68]; game_stl::String FirstName, SecondName, ThirdName;
    B Pad2768[0x30]; B HeroesReady; B Pad2799[7]; void* CorruptionModel;
};
// The arrow-loaded byte overlaps the last live-command text's reserved tail.
struct Arrow_State_ABV { B Pad00[0x2698]; B Loaded; };
FIELD_ABV(Arrow_State_ABV, Loaded, 0x2698);
FIELD_ABV(Campaign_Screen_ABV, Refresh, 0x48); FIELD_ABV(Campaign_Screen_ABV, Enabled, 0x49);
FIELD_ABV(Campaign_Screen_ABV, Movie, 0x50); FIELD_ABV(Campaign_Screen_ABV, Loop, 0x70);
FIELD_ABV(Campaign_Screen_ABV, SavedCommands, 0x78);
FIELD_ABV(Campaign_Screen_ABV, SavedText, 0x530); FIELD_ABV(Campaign_Screen_ABV, SavedTextCount, 0x538);
FIELD_ABV(Campaign_Screen_ABV, SavedRecords, 0x548); FIELD_ABV(Campaign_Screen_ABV, SavedRecordCount, 0x550);
FIELD_ABV(Campaign_Screen_ABV, Mode, 0x558); FIELD_ABV(Campaign_Screen_ABV, PlanetRowCount, 0xde8);
FIELD_ABV(Campaign_Screen_ABV, Text, 0x1168); FIELD_ABV(Campaign_Screen_ABV, SavedEnabled, 0x2118);
FIELD_ABV(Campaign_Screen_ABV, PauseState, 0x211c); FIELD_ABV(Campaign_Screen_ABV, PendingPlanet, 0x2150);
FIELD_ABV(Campaign_Screen_ABV, Space, 0x21ac); FIELD_ABV(Campaign_Screen_ABV, Mask, 0x21c4);
FIELD_ABV(Campaign_Screen_ABV, Records, 0x2228); FIELD_ABV(Campaign_Screen_ABV, Commands, 0x2290);
FIELD_ABV(Campaign_Screen_ABV, FirstName, 0x2708); FIELD_ABV(Campaign_Screen_ABV, SecondName, 0x2728);
FIELD_ABV(Campaign_Screen_ABV, ThirdName, 0x2748); FIELD_ABV(Campaign_Screen_ABV, HeroesReady, 0x2798);
FIELD_ABV(Campaign_Screen_ABV, CorruptionModel, 0x27a0);
struct Registry_Owner_ABV { B Pad00[0x18]; void* Registry; };
FIELD_ABV(Registry_Owner_ABV, Registry, 0x18);

// GUIGadgetIMEEditboxClass (140850bb8), fields read by 1401f4770.
struct Text_Buffer_ABV { wchar_t* Data; B Pad08[4]; I Length; B Pad10[0x1c]; I Cursor; };
FIELD_ABV(Text_Buffer_ABV, Data, 0); FIELD_ABV(Text_Buffer_ABV, Length, 0xc);
FIELD_ABV(Text_Buffer_ABV, Cursor, 0x2c);
static_assert(sizeof(Text_Buffer_ABV) == 0x30);
using Event_Callback_ABV = void (*)(void*);
struct Event_Table_ABV { B Pad00[0xe8]; Event_Callback_ABV Dispatch; };
FIELD_ABV(Event_Table_ABV, Dispatch, 0xe8);
struct Editbox_ABV {
    void* Vtable; B Pad08[8]; game_stl::String Name;
    B Pad30[0x50]; Event_Table_ABV* Parent; B Pad88[0xa]; B Focus;
    B Pad93[0x89]; U Blink; B Pad120[0x178]; Text_Buffer_ABV Buffer;
    B Insert; B Pad2c9[3]; I Selection;
};
FIELD_ABV(Editbox_ABV, Vtable, 0); FIELD_ABV(Editbox_ABV, Name, 0x10);
FIELD_ABV(Editbox_ABV, Parent, 0x80); FIELD_ABV(Editbox_ABV, Focus, 0x92);
FIELD_ABV(Editbox_ABV, Blink, 0x11c); FIELD_ABV(Editbox_ABV, Buffer, 0x298);
FIELD_ABV(Editbox_ABV, Insert, 0x2c8); FIELD_ABV(Editbox_ABV, Selection, 0x2cc);
static_assert(offsetof(Editbox_ABV, Buffer) + offsetof(Text_Buffer_ABV, Cursor) == 0x2c4);
#pragma pack(push, 4)
struct Focus_Event_ABV {
    I Kind; Q First; B Flag; B Pad0d[3]; Q Second; U Third; B Pad1c[4];
    game_stl::WString Text;
};
struct Text_Event_ABV {
    I Kind; U Pad04; game_stl::String Name; B Flag; B Pad29[3];
    Q First, Second; U Pad3c; game_stl::WString Text; Q Tail[2];
};
#pragma pack(pop)
FIELD_ABV(Focus_Event_ABV, Kind, 0); FIELD_ABV(Focus_Event_ABV, First, 4);
FIELD_ABV(Focus_Event_ABV, Flag, 0xc); FIELD_ABV(Focus_Event_ABV, Second, 0x10);
FIELD_ABV(Focus_Event_ABV, Third, 0x18); FIELD_ABV(Focus_Event_ABV, Text, 0x20);
static_assert(sizeof(Focus_Event_ABV) == 0x40);
FIELD_ABV(Text_Event_ABV, Kind, 0); FIELD_ABV(Text_Event_ABV, Name, 8);
FIELD_ABV(Text_Event_ABV, Flag, 0x28); FIELD_ABV(Text_Event_ABV, First, 0x2c);
FIELD_ABV(Text_Event_ABV, Second, 0x34); FIELD_ABV(Text_Event_ABV, Text, 0x40);
FIELD_ABV(Text_Event_ABV, Tail, 0x60); static_assert(sizeof(Text_Event_ABV) == 0x70);

// Owner whose goals are InstantiatedGoalClass (constructor 140691660).
struct Goal_Owner_ABV {
    B Pad00[0x80]; std::uintptr_t Context; game_stl::Vector<void*> Goals;
};
FIELD_ABV(Goal_Owner_ABV, Context, 0x80); FIELD_ABV(Goal_Owner_ABV, Goals, 0x88);
struct Player_List_ABV { B Pad00[0x20]; void** Players; I Count; };
FIELD_ABV(Player_List_ABV, Players, 0x20); FIELD_ABV(Player_List_ABV, Count, 0x28);

void Copy_String_ABV(game_stl::String* out, const game_stl::String* in) {
    if (out != in) leaf::Assign_String_TA(out, in->c_str(), in->Size);
}
void Copy_WString_ABV(game_stl::WString* out, const game_stl::WString* in) {
    if (out != in) leaf::Assign_Wide_Text_TC(out, in->c_str(), in->Size);
}
I Truncate_ABV(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
float Unsigned_To_Float_ABV(Q value) {
    if (value < (Q{1} << 63)) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
std::int16_t Key_State_ABV(I key) {
    // Verified IAT 1407fd888 = USER32!GetKeyState.
    return (*reimpl::at<std::int16_t (*)(I)>(reimpl::Import::USER32_GetKeyState))(key);
}
} // namespace

namespace leaf {
// Rule 15: all return paths leave residual RAX. Original name unknown.
void Restore_Campaign_Screen_ABV(void* self) {
    auto* screen = static_cast<Campaign_Screen_ABV*>(self);
    screen->SavedEnabled = screen->Enabled;
    screen->Refresh = 0;
    // RIP targets checked from next-instruction + displacement and image bytes.
    Copy_String_ABV(&screen->FirstName, engine::config::Game_Constants_Field<game_stl::String,0x12e0>());
    Copy_String_ABV(&screen->SecondName, engine::config::Game_Constants_Field<game_stl::String,0x1320>());
    Copy_String_ABV(&screen->ThirdName, engine::config::Game_Constants_Field<game_stl::String,0x1360>());
    if (!screen->HeroesReady) Create_Hero_Icons_YX(self);
    if (!engine::application::Base_Title() && !screen->CorruptionModel) Set_Corruption_Model_YZ(self, 0, 0, 0); // Rule 9: volatile pass-throughs.
    if (!static_cast<Arrow_State_ABV*>(self)->Loaded)
        Load_Ten_Render_Models_YZ(self, engine::graphics::model_names::Tutorial_Arrow);
    for (I i = 0; i < 10; ++i) {
        auto& saved = screen->SavedCommands[i];
        if (!saved.Active) continue;
        if (saved.Kind != 0) {
            if (screen->PlanetRowCount == 0) Create_Planet_Rows_YY(self);
            Flash_Command_Component_AAJ(self, saved.Name.c_str(), saved.Kind, saved.Index, saved.Text, 1, saved.Arrow);
        } else {
            auto& live = screen->Commands[i];
            live.Active = 1; live.Target = saved.Target; live.Value = saved.Value;
            live.Follow = saved.Follow; live.Arrow = saved.Arrow;
            if (saved.Name.Size) {
                void* type = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), saved.Name.c_str());
                if (type) {
                    auto* owner = *engine::modes::Manager_Field<Registry_Owner_ABV*,0x38>();
                    auto* objects = static_cast<DynamicVectorClass<void*>*>(Collect_Objects_Of_Type_BQ(owner->Registry, type, nullptr));
                    if (objects->ActiveCount > 0) live.Object = objects->Vector[0];
                }
            }
            const char* source = saved.Text;
            char* destination = live.Text;
            do { *destination++ = *source; } while (*source++);
        }
    }
    if (screen->Movie.Size) Play_Screen_Movie_WL(self, screen->Movie.c_str(), screen->Loop);
    for (I i = 0; i < 4; ++i) {
        void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x3f + i));
        const U state = (screen->Mask & (1u << i)) ? 3u : 1u;
        // BaseComponentClass slot 58 (+1d0): Button/TextButton implementation
        // 1403515f0 stores EDX; the other component implementations are
        // 14001fa90 (no-op). RCX=component, EDX=state at 1402fd593/5c0/5ed/61a.
        Slot_ABV<void (*)(void*, U)>(component, 58)(component, state);
    }
    if (screen->SavedTextCount > 0) {
        const float scale = (255.0f); // .rdata 255.0f.
        for (I i = 0; i < screen->SavedTextCount; ++i) {
            auto* text = static_cast<Screen_Text_ABV*>(game_stl::Game_New(0x70));
            if (text) {
                text->Name.Pointer = nullptr; text->Name.Size = 0; text->Name.Capacity = 15;
                text->Text.Pointer = nullptr; text->Text.Size = 0; text->Text.Capacity = 7;
                Float4_Set_One(text->Color);
            }
            auto* saved = &screen->SavedText[i];
            void* prototype = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20d));
            // Preserve the original's unconditional dereference after allocation.
            text->Component = saved->Component; text->Id = saved->Id;
            Copy_String_ABV(&text->Name, &saved->Name);
            Copy_WString_ABV(&text->Text, &saved->Text);
            text->Width = saved->Width; text->Value54 = saved->Value54; text->Value58 = saved->Value58;
            text->Flag5c = saved->Flag5c; text->CheckWidth = saved->CheckWidth;
            std::memcpy(text->Color, saved->Color, sizeof(text->Color));
            void* component = Clone_Component_YP(prototype, 0, nullptr, nullptr);
            text->Component = component;
            const I alpha = Truncate_ABV(text->Color[3] * scale);
            const I blue = Truncate_ABV(text->Color[2] * scale);
            const I green = Truncate_ABV(text->Color[1] * scale);
            const I red = Truncate_ABV(text->Color[0] * scale);
            // BaseComponentClass slot 37: TextButton 140354a60 / Text
            // 140354a90 forward the integer color arguments to 1401f9470;
            // other subclasses use no-op 14001fa90. Thus XMM1 is a conversion
            // temporary at 1402fd799, not a float parameter (rule 2).
            // RCX, EDX=red, R8D/R9D=green/blue, stack alpha/enabled bytes.
            Slot_ABV<void (*)(void*, I, U, U, B, B)>(component, 37)
                (component, red, static_cast<B>(green), static_cast<B>(blue), static_cast<B>(alpha), 1);
            if (!text->CheckWidth || text->Width == Unsigned_To_Float_ABV(text->Text.Size)) {
                component = text->Component;
                // BaseComponentClass slot 41: TextButton 140351d50 reads
                // RCX/RDX/R8B; Text 140352250 reads RCX/RDX/R9B; all other
                // subclasses use 14001fa90. This fixes integer arguments even
                // on the path with the length-conversion temporary in XMM1.
                // At 1402fd7e9: RCX receiver, RDX text, R8B=1, R9D=0.
                Slot_ABV<void (*)(void*, const void*, B, U)>(component, 41)(component, &text->Text, 1, 0);
            }
            const I capacity = screen->Text.VectorMax;
            if (screen->Text.ActiveCount >= capacity) {
                const I growth = capacity / 10 < 10 ? 10 : capacity / 10;
                Resize_Pointer_Vector_BV(&screen->Text, static_cast<U>(capacity) + static_cast<U>(growth), 0, 1);
            }
            screen->Text.Vector[screen->Text.ActiveCount] = text;
            ++screen->Text.ActiveCount;
        }
    }
    screen->Records.ActiveCount = 0;
    for (I i = 0; i < screen->SavedRecordCount; ++i) {
        auto* saved = &screen->SavedRecords[i];
        if (saved->Anchor) {
            // No public header declares the recovered record-vector helper.
            reimpl::original<bool (*)(void*, const Screen_Record_ABV*)>(0x1402dd5a0)(&screen->Records, saved);
            float position[3];
            std::memcpy(position, saved->Anchor->Position, sizeof(position));
            Position_Credits_Component_RR(self, position, &screen->Records.Vector[i].Component);
        }
    }
    if (screen->PendingPlanet) {
        void* pending = screen->PendingPlanet;
        screen->PendingPlanet = nullptr;
        Select_Campaign_Planet_AAO(self, pending, 0);
    }
    game_stl::String name, value;
    name.Pointer = nullptr; name.Capacity = 15;
    value.Pointer = nullptr; value.Size = 0; value.Capacity = 15;
    const bool space = screen->Space != 0;
    void* tab = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(space ? 0x45 : 0x46));
    // Capacity is 15 on both paths, so the inlined assignments never grow.
    name.Size = space ? 11 : 12;
    std::memmove(name.Buffer, space ? "b_space_tab" : "b_planet_tab", name.Size);
    name.Buffer[name.Size] = 0;
    void* filter = engine::tutorial::Field<void>(0x0);
    const bool allowed = Story_Event_Allowed_CF(filter, 1, &name, &value);
    if (!allowed) Update_Named_Record_TL(filter, 1, &name, &value);
    if (tab) {
        // Signature from call site 1402fdbb7: RCX=tab, EDX=0, remaining
        // registers volatile; BaseComponentClass slot 65 (+208), e.g.
        // Button/TextButton 14034cf90 reads DL; Model 14034d1b0 forwards.
        Slot_ABV<void (*)(void*, U)>(tab, 65)(tab, 0);
    }
    if (!allowed) Add_Named_Action_TO(filter, 1, &name, &value);
    *engine::tutorial::Field<B>(0x42) = 0;
    if (screen->Mode == 3 && screen->PauseState != 0) {
        void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(screen->PauseState == 1 ? 0x26a : 0x26d));
        if (component) {
            // Signature from call site 1402fdc1a: RCX receiver, EDX=3;
            // R8 is vtable scratch, R9 volatile. Slot 58 (+1d0).
            Slot_ABV<void (*)(void*, U)>(component, 58)(component, 3);
            Apply_Pending_Pause_UI_ABQ(self);
        }
    }
    game_stl::Tidy(&value);
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
}
REIMPL_REPLACE(0x1402fd330, leaf::Restore_Campaign_Screen_ABV);

// GUIGadgetIMEEditboxClass key handler; switch decoded from 1401f4c80
// (46 byte indices) and the 13 image-relative targets at 1401f4c4c.
U Handle_Editbox_Key_ABV(void* self, Q key) {
    auto* edit = static_cast<Editbox_ABV*>(self);
    auto* cursor = &edit->Buffer.Cursor;
    bool blink = false;
    auto erase = [self] { leaf::Erase_IME_Selection_AH(self); };
    switch (key) {
    case 1:
        if (*cursor == edit->Selection) {
            edit->Selection = 0;
            Update_Hook_Origin_KW(self, static_cast<U>(edit->Buffer.Length), 0);
        }
        break;
    case 3: case 0x18:
        Copy_Editbox_Selection_PT(self);
        if (static_cast<std::uint16_t>(key) == 0x18) erase();
        break;
    case 8:
        if (*cursor != edit->Selection) erase();
        else if (*cursor > 0) {
            Update_Hook_Origin_KW(self, static_cast<U>(*cursor) - 1, 1);
            Remove_Short_Entry_At(&edit->Buffer, *cursor);
        }
        blink = true;
        break;
    case 0xd: {
        edit->Focus = 0;
        // GUIGadgetIMEEditboxClass slot 26, 1401f42a0: reads only RCX.
        Slot_ABV<void (*)(void*)>(self, 26)(self);
        Focus_Event_ABV focus;
        focus.Kind = 0x12; focus.First = 0; focus.Flag = 0; focus.Second = 0; focus.Third = 0;
        focus.Text.Pointer = nullptr; focus.Text.Size = 0; focus.Text.Capacity = 7;
        struct Focus_Guard {game_stl::WString& Text;~Focus_Guard(){game_stl::Tidy(&Text);}} focus_guard{focus.Text};
        // Slot 14, 1401f44c0: RCX=self, RDX=0x40-byte focus event.
        Slot_ABV<void (*)(void*, void*)>(self, 14)(self, &focus);
        Text_Event_ABV event;
        event.Kind = 6; event.Name.Pointer = nullptr; event.Name.Size = 0; event.Name.Capacity = 15;
        event.Flag = 0; event.First = 0; event.Second = 0;
        event.Text.Pointer = nullptr; event.Text.Size = 0; event.Text.Capacity = 7;
        struct Event_Guard {game_stl::String& Name;game_stl::WString& Text;~Event_Guard(){game_stl::Tidy(&Text);game_stl::Tidy(&Name);}} event_guard{event.Name,event.Text};
        event.Tail[0] = 0; event.Tail[1] = 0;
        Copy_String_ABV(&event.Name, &edit->Name);
        Q length = 0;
        while (edit->Buffer.Data[length]) ++length;
        Assign_Wide_Text_TC(&event.Text, edit->Buffer.Data, length);
        // Signature from call site 1401f490e: RCX=&0x70-byte event;
        // [self+80] is the callback table itself; RDX/R8/R9 volatile.
        edit->Parent->Dispatch(&event);
        event.Kind = -1; event.Name.Size = 0;
        const_cast<char*>(event.Name.c_str())[0] = 0;
        event.Flag = 0; event.First = 0; event.Second = 0;
        event.Tail[0] = 0; event.Tail[1] = 0; event.Text.Size = 0;
        const_cast<wchar_t*>(event.Text.c_str())[0] = 0;

        focus.Kind = -1; focus.First = 0; focus.Flag = 0; focus.Second = 0; focus.Third = 0;
        focus.Text.Size = 0; const_cast<wchar_t*>(focus.Text.c_str())[0] = 0;

        break;
    }
    case 0x16:
        Paste_Clipboard_PN(self);
        break;
    case 0x23: case 0x24:
        Update_Hook_Origin_KW(self, key == 0x23 ? static_cast<U>(edit->Buffer.Length) : 0u, 0);
        if (Key_State_ABV(0x10) >= 0) edit->Selection = *cursor;
        blink = true;
        break;
    case 0x25:
        if (Key_State_ABV(0x11) < 0) {
            engine::text::Previous_Boundary(&edit->Buffer, *cursor, cursor);
            Update_Hook_Origin_KW(self, static_cast<U>(*cursor), 0);
        } else if (*cursor > 0) {
            const auto shift = Key_State_ABV(0x10);
            Update_Hook_Origin_KW(self, static_cast<U>(*cursor) - 1, static_cast<B>(shift >= 0));
        }
        blink = true;
        break;
    case 0x26: case 0x28:
        break;
    case 0x27:
        if (Key_State_ABV(0x11) < 0) {
            Find_Next_Text_Boundary_CU(&edit->Buffer, *cursor, cursor);
            Update_Hook_Origin_KW(self, static_cast<U>(*cursor), 0);
        } else if (*cursor < edit->Buffer.Length) {
            const auto shift = Key_State_ABV(0x10);
            Update_Hook_Origin_KW(self, static_cast<U>(*cursor) + 1, static_cast<B>(shift >= 0));
        }
        blink = true;
        break;
    case 0x2d:
        if (Key_State_ABV(0x11) < 0) Copy_Editbox_Selection_PT(self);
        else if (Key_State_ABV(0x10) < 0) Paste_Clipboard_PN(self);
        else edit->Insert = static_cast<B>(edit->Insert == 0);
        return 0;
    case 0x2e:
        if (*cursor != edit->Selection) erase();
        else Remove_Short_Entry_At(&edit->Buffer, *cursor);
        blink = true;
        break;
    default:
        return 0;
    }
    if (blink) {
        edit->Blink = 15;
        // GUIGadgetIMEEditboxClass slot 25, 1401f42d0: only RCX read.
        Slot_ABV<void (*)(void*)>(self, 25)(self);
    }
    Layout_Edit_Renderers_ABS(self);
    // GUIGadgetIMEEditboxClass slot 27, 1401f69c0: only RCX read.
    Slot_ABV<void (*)(void*)>(self, 27)(self);
    return 1;
}
REIMPL_REPLACE(0x1401f4770, leaf::Handle_Editbox_Key_ABV);

U Load_Goal_References_ABV(void* self, void* input) {
    auto* owner = static_cast<Goal_Owner_ABV*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    B success = 1;
    Clear_Goal_Reference_Maps_ABR(self);
    // RIP-relative callback checked against its original instruction bytes.
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140720110)), self);
    while (reader->Open_Chunk()) {
        const U kind = reader->Cur_Chunk_Id();
        if (kind == 0) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 1) {
                    Q saved = 0;
                    success &= static_cast<B>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<Q>(self));
                } else success = 0;
                reader->Close_Micro_Chunk();
            }
        } else if (kind == 2) {
            void* block = game_stl::Game_New(0x98);
            if (block) {
                void* goal = reimpl::original<void* (*)(void*, std::uintptr_t)>(0x140691660)(block, owner->Context);
                if (goal) {
                    // InstantiatedGoalClass slot 0 = Add_Ref, 1401f92b0;
                    // slot 1 = Release, 1401f92c0. Both read only RCX and return EAX.
                    Slot_ABV<U (*)(void*)>(goal, 0)(goal);
                    success &= Load_Scoped_Plan_US(goal, input);
                    if (success) {
                        if (owner->Goals.Last != owner->Goals.End) {
                            *owner->Goals.Last = goal;
                            Slot_ABV<U (*)(void*)>(goal, 0)(goal);
                            ++owner->Goals.Last;
                            Slot_ABV<U (*)(void*)>(goal, 1)(goal);
                        } else {
                            Insert_Reference_SV(&owner->Goals, owner->Goals.Last, &goal);
                            Slot_ABV<U (*)(void*)>(goal, 1)(goal);
                        }
                    } else Slot_ABV<U (*)(void*)>(goal, 1)(goal);
                }
            }
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140722130, leaf::Load_Goal_References_ABV);

void Update_All_Player_States_ABV(void* self) {
    using Cells = engine::modes::Threat_Cells;
    static const auto layout = [] {
        if (engine::development::Background()) {
            auto value = engine::development::Environment("EAW_FORK_THREAT_CELLS");
            if (value == "verify") return Cells::Mode::Verify;
            if (value == "0") return Cells::Mode::Off;
        }
        return Cells::Mode::Run;
    }();
    Cells cells(layout);
    using Profile=engine::modes::Threat_Profile;
    static const auto terms=[] {
        if (engine::development::Background()) {
            const auto option=engine::development::Environment("EAW_FORK_THREAT_TERMS");
            if (option=="reference") return Profile::Reference;
            if (option=="verify") return Profile::Verify;
            if (option=="profile") return Profile::Measure;
            if (option=="1") return Profile::Run;
        }
        return Profile::Disabled;
    }();
    Profile profile(terms,*engine::simulation::Synchronizer_Field<std::uint32_t,0>());
    engine::io::ScriptProbeScope script_probes;
    engine::lua::ScriptChunkScope script_chunks;
    auto* list = static_cast<Player_List_ABV*>(self);
    for (I i = 0; i < list->Count; ++i) {
        // ASSIGNMENT RULING: 140287e70 takes only RCX.
        Update_Player_State_ABQ(list->Players[i]);
    }
    if (script_chunks.Hits() || script_probes.Hits())
        engine::verbose::Log("AI scripts","reused chunks=%u loose misses=%u",script_chunks.Hits(),script_probes.Hits());
}
REIMPL_REPLACE(0x140297e30, leaf::Update_All_Player_States_ABV);

// Callback installed at 14004b4cb via 14047fcf0. Its tail returns the console
// executor's deliberate EAX (0/1), rather than a residual void result.
U Execute_Global_Console_Command_ABV(const char* text) {
    void* console = engine::console::Get();
    return Execute_Console_Command_ABS(console, text);
}
REIMPL_REPLACE(0x14004f320, leaf::Execute_Global_Console_Command_ABV);
} // namespace leaf
