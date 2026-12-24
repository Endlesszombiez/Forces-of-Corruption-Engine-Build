#include "game/application/content_title.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/statics/static_templates.hpp"
#include "game/video/playback.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/component_texture.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/text/mutable_text.hpp"
#include <cwctype>
#include "game/render/galactic_camera.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_abl/leaf_api_abl.hpp"
#include "game/leaf/leaf_abt/leaf_api_abt.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xf/leaf_api_xf.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
using B = std::uint8_t;
using I = std::int32_t;
using U = std::uint32_t;
using Q = std::uint64_t;
#define FIELD_ACA(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot_ACA(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Original names unknown. The mode receiver is the global 140b15418.
I Current_Mode_ACA() {
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!mode) return *engine::modes::Manager_Field<I,0x1c>();
    // Signature from call site 1400a3d87: RCX receiver; RAX vtable scratch;
    // EAX is tested. Other argument registers are volatile after prior calls.
    return Slot_ACA<I (*)(void*)>(mode, 28)(mode);
}
bool Multiplayer_ACA() {
    return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
}
void Queue_Quit_Event_ACA() {
    void* event = reimpl::call<void*>(0x140769c58, Q{0x48});
    if (event) event = reimpl::original<void* (*)(void*)>(0x1404993f0)(event);
    reimpl::original<void (*)(void*)>(0x14001fa90)(event);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
}

// AIPlanningSystemClass (RTTI 1408be518): Load reads Initialized and Plans,
// then inserts {ObjectTypeClass*, dword} into its hash table at +48.
struct Planning_System_ACA {
    B Pad00[0x38]; void* Plans; B Initialized; B Pad41[7]; B Types[0x38];
};
FIELD_ACA(Planning_System_ACA, Plans, 0x38);
FIELD_ACA(Planning_System_ACA, Initialized, 0x40);
FIELD_ACA(Planning_System_ACA, Types, 0x48);
struct Type_Value_ACA { Q Object; U Value; B Padding[4]; };
FIELD_ACA(Type_Value_ACA, Object, 0); FIELD_ACA(Type_Value_ACA, Value, 8);
static_assert(sizeof(Type_Value_ACA) == 0x10);
struct Insert_Result_ACA { void* Node; B Inserted; B Padding[7]; };
static_assert(sizeof(Insert_Result_ACA) == 0x10);

// GUIGadgetIMEEditboxClass (RTTI 140850bb8), verified in 1401f4fa0.
struct Edit_Buffer_ACA {
    wchar_t* Data; B Pad08[4]; I Length; B Pad10[0x1c]; I Cursor;
};
FIELD_ACA(Edit_Buffer_ACA, Data, 0); FIELD_ACA(Edit_Buffer_ACA, Length, 0xc);
FIELD_ACA(Edit_Buffer_ACA, Cursor, 0x2c); static_assert(sizeof(Edit_Buffer_ACA) == 0x30);
struct Event_Table_ACA { B Pad00[0xe8]; void (*Dispatch)(void*); };
FIELD_ACA(Event_Table_ACA, Dispatch, 0xe8);
struct Editbox_ACA {
    void* Vtable; B Pad08[8]; game_stl::String Name;
    B Pad30[0x50]; Event_Table_ACA* Parent; B Pad88[0xa]; B Focus;
    B Pad93[0x89]; U Blink; I MaximumLength; B Pad124[0x174];
    Edit_Buffer_ACA Buffer; B Insert; B Pad2c9[3]; I Selection;
};
FIELD_ACA(Editbox_ACA, Vtable, 0); FIELD_ACA(Editbox_ACA, Name, 0x10);
FIELD_ACA(Editbox_ACA, Parent, 0x80); FIELD_ACA(Editbox_ACA, Focus, 0x92);
FIELD_ACA(Editbox_ACA, Blink, 0x11c); FIELD_ACA(Editbox_ACA, MaximumLength, 0x120);
FIELD_ACA(Editbox_ACA, Buffer, 0x298); FIELD_ACA(Editbox_ACA, Insert, 0x2c8);
FIELD_ACA(Editbox_ACA, Selection, 0x2cc);
#pragma pack(push, 4)
// Stack ranges rbp-59..-19 (0x40) and rbp-19..+57 (0x70).
struct Focus_Event_ACA {
    I Kind; Q First; B Flag; B Pad0d[3]; Q Second; U Third; B Pad1c[4];
    game_stl::WString Text;
};
struct Text_Event_ACA {
    I Kind; U Pad04; game_stl::String Name; B Flag; B Pad29[3];
    Q First, Second; U Pad3c; game_stl::WString Text; Q Tail[2];
};
#pragma pack(pop)
FIELD_ACA(Focus_Event_ACA, Kind, 0); FIELD_ACA(Focus_Event_ACA, First, 4);
FIELD_ACA(Focus_Event_ACA, Flag, 0xc); FIELD_ACA(Focus_Event_ACA, Second, 0x10);
FIELD_ACA(Focus_Event_ACA, Third, 0x18); FIELD_ACA(Focus_Event_ACA, Text, 0x20);
static_assert(sizeof(Focus_Event_ACA) == 0x40);
FIELD_ACA(Text_Event_ACA, Kind, 0); FIELD_ACA(Text_Event_ACA, Name, 8);
FIELD_ACA(Text_Event_ACA, Flag, 0x28); FIELD_ACA(Text_Event_ACA, First, 0x2c);
FIELD_ACA(Text_Event_ACA, Second, 0x34); FIELD_ACA(Text_Event_ACA, Text, 0x40);
FIELD_ACA(Text_Event_ACA, Tail, 0x60); static_assert(sizeof(Text_Event_ACA) == 0x70);
} // namespace

namespace leaf {
// Callback installed by 1400dcc40. Rule 15: every return is residual RAX,
// including the bool event-queue tail; Process_Leaving_Players_ABX is void.
void Handle_Retry_Result_ACA(I result) {
    if (result == 0 || result == 3) { Initialize_Retry_Dialog_VG(); return; }
    if (result != 1) return;
    if (Multiplayer_ACA()) Queue_Quit_Event_ACA();
    else Process_Leaving_Players_ABX(1);
}
REIMPL_REPLACE(0x1400dcf50, leaf::Handle_Retry_Result_ACA);

// Callback installed by 1400a3680. Rule 15: no deliberate return value.
void Handle_Options_Result_ACA(I result) {
    if (result == 0 || result == 3) { Show_Game_Options_VF(); return; }
    if (result != 1) return;
    if (*engine::video::Field<void*,0x140b30690>()) Stop_Movie_Rendering_RN();
    if (Multiplayer_ACA()) {
        // IAT 1407fd900 is timeGetTime (verified from the PE import table).
        U elapsed = engine::timing::Clock_Ticks();
        elapsed -= *engine::simulation::Synchronizer_Field<U,0x50>();
        elapsed -= engine::timing::Clock_Origin();
        if (elapsed > 30000) {
            Mark_Player_Quit_And_Queue_CC(Current_Pointer_Field_4C(::players::Primary_Field<void>()));
            Process_Leaving_Players_ABX(0);
        } else Queue_Quit_Event_ACA();
        return;
    }
    if (Current_Mode_ACA() == 0) Auto_Save_Game_ABH(&engine::saves::Metadata());
    Resume_Global_Sound_State();
    Process_Leaving_Players_ABX(1);
}
REIMPL_REPLACE(0x1400a3cb0, leaf::Handle_Options_Result_ACA);

U Load_AI_Planning_Chunk_ACA(void* self, void* input) {
    auto* system = static_cast<Planning_System_ACA*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    if (!system->Initialized) {
        // AIPlanningSystemClass slot 6 (+30), implementation 1406bb1a0:
        // reads RCX only and sets +40 after populating the plan/type tables.
        Slot_ACA<void (*)(void*)>(self, 6)(self);
    }
    game_stl::String name;
    name.Pointer = nullptr; name.Size = 0; name.Capacity = 15;
    U value = 1;
    U success = 1;
    const U chunk = reader->Cur_Chunk_Id();
    if (chunk == 0x30001) success = Load_Plan_List_ABT(system->Plans, input) & 1;
    else if (chunk != 0x30003) success = ServicedAISystemClass_Load(self, input) & 1;
    else {
        while (reader->Open_Micro_Chunk()) {
            switch (reader->Cur_Micro_Chunk_Id()) {
            case 0: reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr); break;
            case 1: reader->Read(&value, 4, nullptr); break;
            default: success = 0; break;
            }
            reader->Close_Micro_Chunk();
        }
        Type_Value_ACA entry;
        entry.Object = Tree_Find_Value_Or_Zero(static_cast<void*>(engine::ai::Plan_Registry_Slot()), &name);
        if (entry.Object) {
            entry.Value = value;
            Insert_Result_ACA output;
            Insert_Object_Id_Dword_NN(system->Types, &output, &entry);
        }
    }
    game_stl::Tidy(&name);
    return success;
}
REIMPL_REPLACE(0x1406bb2d0, leaf::Load_AI_Planning_Chunk_ACA);

bool Handle_Editbox_Character_ACA(void* self, Q character) {
    auto* edit = static_cast<Editbox_ACA*>(self);
    if ((Handle_Editbox_Key_ABV(self, character) & 0xff) != 0) return true;
    const auto ch = static_cast<std::uint16_t>(character);
    if (ch == 13) {
        edit->Focus = 0;
        // GUIGadgetIMEEditboxClass slot 26, 1401f42a0, reads only RCX.
        Slot_ACA<void (*)(void*)>(self, 26)(self);
        Focus_Event_ACA focus;
        focus.Kind = 0x12; focus.First = 0; focus.Flag = 0; focus.Second = 0; focus.Third = 0;
        focus.Text.Pointer = nullptr; focus.Text.Size = 0; focus.Text.Capacity = 7;
        struct Focus_Guard {game_stl::WString& Text;~Focus_Guard(){game_stl::Tidy(&Text);}} focus_guard{focus.Text};
        // Slot 14, 1401f44c0: RCX=self, RDX=focus event at rbp-59.
        Slot_ACA<void (*)(void*, void*)>(self, 14)(self, &focus);
        Text_Event_ACA event;
        event.Kind = 6; event.Name.Pointer = nullptr; event.Name.Size = 0; event.Name.Capacity = 15;
        event.Flag = 0; event.First = 0; event.Second = 0;
        event.Text.Pointer = nullptr; event.Text.Size = 0; event.Text.Capacity = 7;
        struct Event_Guard {game_stl::String& Name;game_stl::WString& Text;~Event_Guard(){game_stl::Tidy(&Text);game_stl::Tidy(&Name);}} event_guard{event.Name,event.Text};
        event.Tail[0] = 0; event.Tail[1] = 0;
        if (&event.Name != &edit->Name) Assign_String_TA(&event.Name, edit->Name.c_str(), edit->Name.Size);
        Q length = 0;
        while (edit->Buffer.Data[length]) ++length;
        Assign_Wide_Text_TC(&event.Text, edit->Buffer.Data, length);
        // Signature from call site 1401f51d1: RCX=&event only. Parent is
        // the callback table itself, not an object with an extra vptr hop.
        edit->Parent->Dispatch(&event);
        event.Kind = -1; event.Name.Size = 0;
        const_cast<char*>(event.Name.c_str())[0] = 0;
        event.Flag = 0; event.First = 0; event.Second = 0;
        event.Tail[0] = 0; event.Tail[1] = 0; event.Text.Size = 0;
        const_cast<wchar_t*>(event.Text.c_str())[0] = 0;

        focus.Kind = -1; focus.First = 0; focus.Flag = 0; focus.Second = 0; focus.Third = 0;
        focus.Text.Size = 0;
        const_cast<wchar_t*>(focus.Text.c_str())[0] = 0;

        return true;
    }
    auto printable = [ch] { return (std::iswctype(static_cast<wint_t>(ch),0x117)!=0); };
    if (ch == 27 || (character != 32 && !printable())) return false;
    const I maximum = edit->MaximumLength;
    if (maximum != -1 && (maximum < 1 || edit->Buffer.Length >= maximum)) return false;
    if (character != 32 && !printable()) return false;
    bool changed = edit->Buffer.Cursor != edit->Selection;
    if (changed) leaf::Erase_IME_Selection_AH(self);
    bool inserted;
    if (!edit->Insert && edit->Buffer.Cursor < edit->Buffer.Length) {
        auto* element = leaf::IME_Buffer_Element_AH(&edit->Buffer, edit->Buffer.Cursor);
        *element = ch;
        inserted = true;
    } else inserted = Insert_Wide_Character_KP(&edit->Buffer, edit->Buffer.Cursor, ch);
    if (inserted) {
        Update_Hook_Origin_KW(self, static_cast<U>(edit->Buffer.Cursor) + 1, 1);
        changed = true;
    }
    edit->Blink = 15;
    // Slot 25 (+c8), 1401f42d0: RCX only. At 1401f50cc RDX is vtable
    // scratch, excluded from the signature under rule 6.
    Slot_ACA<void (*)(void*)>(self, 25)(self);
    if (changed) {
        Layout_Edit_Renderers_ABS(self);
        // Slot 27 (+d8), 1401f69c0: RCX only; RDX vtable scratch.
        Slot_ACA<void (*)(void*)>(self, 27)(self);
    }
    return changed;
}
REIMPL_REPLACE(0x1401f4fa0, leaf::Handle_Editbox_Character_ACA);
} // namespace leaf

namespace {
// Campaign UI owner: fields established by 14030c3b0 and the callees it
// invokes. Original class name unknown; no replacement vtable is created.
struct UI_Node_ACA {
    UI_Node_ACA* Left; UI_Node_ACA* Parent; UI_Node_ACA* Right;
    B Color, Nil; B Pad1a[0xe]; void* Component;
};
FIELD_ACA(UI_Node_ACA, Left, 0); FIELD_ACA(UI_Node_ACA, Parent, 8);
FIELD_ACA(UI_Node_ACA, Right, 0x10); FIELD_ACA(UI_Node_ACA, Nil, 0x19);
FIELD_ACA(UI_Node_ACA, Component, 0x28);
struct Player_Type_ACA {
    B Pad00[0x358]; game_stl::String Name;
    B Pad378[0x2380]; float FirstRadius; B Pad26fc[0x24]; float SecondRadius;
};
FIELD_ACA(Player_Type_ACA, Name, 0x358);
FIELD_ACA(Player_Type_ACA, FirstRadius, 0x26f8);
FIELD_ACA(Player_Type_ACA, SecondRadius, 0x2720);
struct Current_Player_ACA {
    B Pad00[0x68]; Player_Type_ACA* Type; B Pad70[0x350]; B Restricted;
};
FIELD_ACA(Current_Player_ACA, Type, 0x68); FIELD_ACA(Current_Player_ACA, Restricted, 0x3c0);
struct Mode_ACA {
    B Pad00[0x10]; U Time; B Pad14[0x24]; void* SpaceObjects; void* GroundObjects;
    B Pad48[0x320]; U Start;
};
FIELD_ACA(Mode_ACA, Time, 0x10); FIELD_ACA(Mode_ACA, SpaceObjects, 0x38);
FIELD_ACA(Mode_ACA, GroundObjects, 0x40); FIELD_ACA(Mode_ACA, Start, 0x368);
struct Appearance_ACA { B Pad00[0xc]; float Radius, Opacity, Time; };
FIELD_ACA(Appearance_ACA, Radius, 0xc); FIELD_ACA(Appearance_ACA, Opacity, 0x10);
FIELD_ACA(Appearance_ACA, Time, 0x14);
struct Planet_Type_ACA { B Pad00[0xf8]; game_stl::String Name; };
FIELD_ACA(Planet_Type_ACA, Name, 0xf8);
struct Planet_ACA {
    B Pad00[0x78]; float Position[3]; B Pad84[0x12c]; Appearance_ACA* Appearance;
    B Pad1b8[0xe0]; Planet_Type_ACA* Type; B Pad2a0[0x95]; B Owner;
};
FIELD_ACA(Planet_ACA, Position, 0x78); FIELD_ACA(Planet_ACA, Appearance, 0x1b0);
FIELD_ACA(Planet_ACA, Type, 0x298); FIELD_ACA(Planet_ACA, Owner, 0x335);
struct Selection_State_ACA { B Pad00[0x44]; I Busy; };
FIELD_ACA(Selection_State_ACA, Busy, 0x44);
struct Component_ACA {
    B Pad00[0xac]; U Blink; B Padb0[4]; U Time; B Padb8[8]; B Flags;
};
FIELD_ACA(Component_ACA, Blink, 0xac); FIELD_ACA(Component_ACA, Time, 0xb4);
FIELD_ACA(Component_ACA, Flags, 0xc0);
struct Shadow_ACA { B Pad00[0xb8]; float Color[4]; };
FIELD_ACA(Shadow_ACA, Color, 0xb8);
struct Tooltip_Queue_ACA { Q Count; B Pad08[0x20]; };
FIELD_ACA(Tooltip_Queue_ACA, Count, 0); static_assert(sizeof(Tooltip_Queue_ACA) == 0x28);
struct Tooltip_Queues_ACA { B Pad00[0x2990]; Tooltip_Queue_ACA Queues[4]; };
FIELD_ACA(Tooltip_Queues_ACA, Queues, 0x2990);
struct Campaign_Screen_ACA {
    B Pad0000[0x48];
    B Refresh;
    B Pad0049[0x547];
    void* FadeEntry;
    U TooltipTime;
    B Pad059c[0x24];
    float Opacity;
    B FadeIn;
    B FadeOut;
    B Pad05c6[0x2];
    float FadeRate;
    float FadeDelay;
    B Pad05d0[0x70];
    UI_Node_ACA* Components;
    B Pad0648[0x788];
    void* RenderItem;
    B Pad0dd8[0x1b0];
    Planet_ACA* PendingPlanet;
    B Pad0f90[0x8];
    Planet_ACA* SelectedPlanet;
    B Pad0fa0[0x50];
    void* RenderLists;
    float Width;
    float Height;
    float ScaleX;
    float ScaleY;
    B Pad1008[0x1028];
    Planet_ACA* FocusPlanet;
    B Pad2038[0x2d];
    B FreezeTimer;
    B Pad2066[0x2];
    U Timer;
    B Pad206c[0x54];
    Shadow_ACA* SpaceShadow;
    B Pad20c8[0x54];
    I Mode;
    B HalfUpdate;
    B Pad2121[0x7];
    U LastTime;
    B Pad212c[0x18];
    U Countdown;
    B Pad2148[0x18];
    void* CorruptionEvent;
    B Pad2168[0x20];
    std::uint16_t SelectionFlags;
    B Pad218a[0x1e];
    B CallbackPending;
    B ControlDown;
    B Pad21aa[0x1e];
    Component_ACA* Progress[10];
    std::uint16_t ProgressFlags;
    B Pad221a[0x47f];
    B Suspended;
    B Pad269a[0x17];
    B RenderEnabled;
    B Pad26b2[0x1];
    B TooltipActive;
    B Pad26b4[0x24];
    B RenderLinked;
    B Pad26d9[0x3];
    float ShadowPosition[3];
    B Pad26e8[0x20];
    game_stl::String FirstPlayerName;
    game_stl::String SecondPlayerName;
    B Pad2748[0x58];
    void* FlagComponent;
    B Pad27a8[0x28];
    void (* Callback)();
    B Pad27d8[0x190];
    I PauseState;
    B Pad296c[0xa4];
    float ButtonFadeTime;
    B Pad2a14[0x14];
    I TooltipCount;
    B Pad2a2c[0x8];
    B SuppressRendering;
    B Pad2a35[0xb3];
    Shadow_ACA* GroundShadow;
    B Pad2af0[0x30];
    Player_Type_ACA* CurrentType;
};
FIELD_ACA(Campaign_Screen_ACA, Refresh, 0x48);
FIELD_ACA(Campaign_Screen_ACA, FadeEntry, 0x590);
FIELD_ACA(Campaign_Screen_ACA, TooltipTime, 0x598);
FIELD_ACA(Campaign_Screen_ACA, Opacity, 0x5c0);
FIELD_ACA(Campaign_Screen_ACA, FadeIn, 0x5c4);
FIELD_ACA(Campaign_Screen_ACA, FadeOut, 0x5c5);
FIELD_ACA(Campaign_Screen_ACA, FadeRate, 0x5c8);
FIELD_ACA(Campaign_Screen_ACA, FadeDelay, 0x5cc);
FIELD_ACA(Campaign_Screen_ACA, Components, 0x640);
FIELD_ACA(Campaign_Screen_ACA, RenderItem, 0xdd0);
FIELD_ACA(Campaign_Screen_ACA, PendingPlanet, 0xf88);
FIELD_ACA(Campaign_Screen_ACA, SelectedPlanet, 0xf98);
FIELD_ACA(Campaign_Screen_ACA, RenderLists, 0xff0);
FIELD_ACA(Campaign_Screen_ACA, Width, 0xff8);
FIELD_ACA(Campaign_Screen_ACA, Height, 0xffc);
FIELD_ACA(Campaign_Screen_ACA, ScaleX, 0x1000);
FIELD_ACA(Campaign_Screen_ACA, ScaleY, 0x1004);
FIELD_ACA(Campaign_Screen_ACA, FocusPlanet, 0x2030);
FIELD_ACA(Campaign_Screen_ACA, FreezeTimer, 0x2065);
FIELD_ACA(Campaign_Screen_ACA, Timer, 0x2068);
FIELD_ACA(Campaign_Screen_ACA, SpaceShadow, 0x20c0);
FIELD_ACA(Campaign_Screen_ACA, Mode, 0x211c);
FIELD_ACA(Campaign_Screen_ACA, HalfUpdate, 0x2120);
FIELD_ACA(Campaign_Screen_ACA, LastTime, 0x2128);
FIELD_ACA(Campaign_Screen_ACA, Countdown, 0x2144);
FIELD_ACA(Campaign_Screen_ACA, CorruptionEvent, 0x2160);
FIELD_ACA(Campaign_Screen_ACA, SelectionFlags, 0x2188);
FIELD_ACA(Campaign_Screen_ACA, CallbackPending, 0x21a8);
FIELD_ACA(Campaign_Screen_ACA, ControlDown, 0x21a9);
FIELD_ACA(Campaign_Screen_ACA, Progress, 0x21c8);
FIELD_ACA(Campaign_Screen_ACA, ProgressFlags, 0x2218);
FIELD_ACA(Campaign_Screen_ACA, Suspended, 0x2699);
FIELD_ACA(Campaign_Screen_ACA, RenderEnabled, 0x26b1);
FIELD_ACA(Campaign_Screen_ACA, TooltipActive, 0x26b3);
FIELD_ACA(Campaign_Screen_ACA, RenderLinked, 0x26d8);
FIELD_ACA(Campaign_Screen_ACA, ShadowPosition, 0x26dc);
FIELD_ACA(Campaign_Screen_ACA, FirstPlayerName, 0x2708);
FIELD_ACA(Campaign_Screen_ACA, SecondPlayerName, 0x2728);
FIELD_ACA(Campaign_Screen_ACA, FlagComponent, 0x27a0);
FIELD_ACA(Campaign_Screen_ACA, Callback, 0x27d0);
FIELD_ACA(Campaign_Screen_ACA, PauseState, 0x2968);
FIELD_ACA(Campaign_Screen_ACA, ButtonFadeTime, 0x2a10);
FIELD_ACA(Campaign_Screen_ACA, TooltipCount, 0x2a28);
FIELD_ACA(Campaign_Screen_ACA, SuppressRendering, 0x2a34);
FIELD_ACA(Campaign_Screen_ACA, GroundShadow, 0x2ae8);
FIELD_ACA(Campaign_Screen_ACA, CurrentType, 0x2b20);

UI_Node_ACA* Next_Component_ACA(UI_Node_ACA* node) {
    if (!node->Right->Nil) {
        node = node->Right;
        while (!node->Left->Nil) node = node->Left;
        return node;
    }
    auto* parent = node->Parent;
    while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
    return parent;
}
Current_Player_ACA* Current_Player_Pointer_ACA() {
    return static_cast<Current_Player_ACA*>(leaf::Current_Pointer(::players::Primary_Field<void>()));
}
void* UI_Component_ACA(I id) {
    return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
}
void Enable_Component_ACA(void* component, B value) {
    // Signature from call sites 14030c838/14030cb75/14030cb93:
    // RCX=component, DL=value, R8=vtable scratch. Slot 16 (+80).
    Slot_ACA<void (*)(void*, B)>(component, 16)(component, value);
}

// The two original shadow blocks use separate locals of 0x10 bytes at
// rbp-50 and rbp-40. The size pair is the 8-byte local at rbp+40.
void Update_Shadow_ACA(Campaign_Screen_ACA* screen, bool ground) {
    Shadow_ACA* shadow = ground ? screen->GroundShadow : screen->SpaceShadow;
    if (!shadow) return;
    auto* mode = *engine::modes::Manager_Field<Mode_ACA*,0x38>();
    I kind;
    if (!mode) kind = *engine::modes::Manager_Field<I,0x1c>();
    else {
        // Signature from call sites 14030c8ad/14030c9f3: RCX=mode,
        // EAX compared with 1; other argument registers volatile.
        kind = Slot_ACA<I (*)(void*)>(mode, 28)(mode);
        mode = *engine::modes::Manager_Field<Mode_ACA*,0x38>();
    }
    if (kind != 1 || !mode) return;
    void* objects = ground ? mode->GroundObjects : mode->SpaceObjects;
    if (!objects) return;
    float color[4], scratch[4];
    // Verified constants: 1407ffaf8=1, 1408007d4=2.
    ::Float4_Set(color, 0.0f, 1.0f, 0.0f, 1.0f);
    const I player = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    bool outside = ground ? leaf::Point_Outside_Object_Radii_OQ(objects, player, screen->ShadowPosition)
                          : leaf::Position_Is_Outside_Protection_OR(objects, player, screen->ShadowPosition);
    if (!outside) {
        auto* fallback = ::Float4_Set(scratch, 1.0f, 0.0f, 0.0f, 1.0f);
        std::memcpy(color, fallback, sizeof color);

    }
    auto* copy = leaf::Copy_Float4(scratch, color);
    shadow = ground ? screen->GroundShadow : screen->SpaceShadow;
    std::memcpy(shadow->Color, copy, sizeof shadow->Color);

    auto* playerObject = Current_Player_Pointer_ACA();
    float size[2];
    scratch[1] = screen->ShadowPosition[1];
    if (ground) {
        const float radius = playerObject->Type->SecondRadius;
        size[0] = radius * 2.0f; size[1] = radius * 2.0f;
    } else {
        const float radius = playerObject->Type->FirstRadius;
        size[0] = radius; size[1] = radius;
    }
    scratch[0] = screen->ShadowPosition[0]; scratch[2] = screen->ShadowPosition[2];
    shadow = ground ? screen->GroundShadow : screen->SpaceShadow;
    leaf::Update_Terrain_Shadow_Transform_TM(shadow, scratch, 0.0f, size, 1.0f);
    shadow = ground ? screen->GroundShadow : screen->SpaceShadow;
    leaf::Set_Byte_2c_Unless_Owner_Thread(shadow, 1);

}
// SUB followed by CMOVS: arithmetic wraps in 32 bits, then only the sign
// bit selects the clamp (not the signed overflow flag).
U Subtract_Timer_ACA(U timer, U delta) {
    const U difference = timer - delta;
    return (difference & 0x80000000u) ? 0 : difference;
}
} // namespace

namespace leaf {
// Original class/name unknown. Rule 15: all RAX values at returns are
// residual calculation/call temporaries; this update method returns void.
void Update_Campaign_Screen_ACA(void* self, U time) {
    auto* screen = static_cast<Campaign_Screen_ACA*>(self);
    const U delta = time - screen->LastTime;
    if (screen->Suspended) {
        const U countdown = Subtract_Timer_ACA(screen->Countdown, delta);
        screen->LastTime = time;
        screen->TooltipTime -= delta;
        screen->Countdown = countdown;
        return;
    }
    if (screen->Refresh) Restore_Campaign_Screen_ABV(self);
    if (!screen->FreezeTimer) screen->Timer = Subtract_Timer_ACA(screen->Timer, delta);
    screen->ControlDown = static_cast<B>(statics::Is_Key_Down<VK_CONTROL>());
    if (!*engine::simulation::Synchronizer_Field<B,0xb0b5>() && screen->PauseState == 2) Reset_Mode_Button_Color_PG(self);
    // 1408007f8 is 1000.0f; CVTSI2SS uses a zero-extended delta.
    screen->ButtonFadeTime = screen->ButtonFadeTime - static_cast<float>(static_cast<Q>(delta)) / 1000.0f;
    // COMISS 0,x / JB: unordered follows the same path as x>0.
    if (screen->ButtonFadeTime <= 0.0f) {
        screen->ButtonFadeTime = 0;
        if (screen->TooltipCount > 0) Fade_Text_Buttons_WB(self, -8);
        else if (static_cast<Tooltip_Queues_ACA*>(self)->Queues[screen->Mode].Count > 0) Show_Queued_Tooltip_ZA(self);
    } else Fade_Text_Buttons_WB(self, 8);
    Update_Light_Loop_WS(self);
    const float seconds = static_cast<float>(static_cast<Q>(delta)) / 1000.0f;
    screen->FadeDelay = screen->FadeDelay - seconds;
    if (!screen->FadeEntry) {
        screen->FadeIn = 0; screen->FadeOut = 0; screen->Opacity = 0;
        screen->TooltipActive = 0;
    } else if (screen->FadeIn) {
        if (1.0f > screen->Opacity) screen->Opacity = seconds * screen->FadeRate + screen->Opacity;
        if (screen->Opacity >= 1.0f) { screen->Opacity = 1.0f; screen->FadeIn = 0; }
    } else if (screen->FadeOut && 0.0f >= screen->FadeDelay) {
        if (screen->Opacity > 0.0f) screen->Opacity = screen->Opacity - seconds * screen->FadeRate;
        if (0.0f >= screen->Opacity) {
            screen->FadeOut = 0; screen->Opacity = 0;
            Clear_UI_Entries_BW(self);
            screen->TooltipActive = 0;
        }
    }
    bool render = false;
    if (screen->RenderEnabled) {
        const auto cinematic = static_cast<B>((*engine::camera::Motion_Field<std::uint8_t,0x34a>()));
        render = !cinematic && !screen->SuppressRendering;
    }
    if (render) {
        if (!screen->RenderLinked) {
            reimpl::original<void (*)(void*, void*)>(0x14025c080)(screen->RenderLists, screen->RenderItem);
            screen->RenderLinked = 1;
        }
    } else if (screen->RenderLinked) {
        Remove_From_Six_Render_Lists_CE(screen->RenderLists, screen->RenderItem);
        screen->RenderLinked = 0;
    }
    auto* current = Current_Player_Pointer_ACA();
    if (current && current->Type != screen->CurrentType) {
        auto* incomingType = current->Type;
        auto* text = &incomingType->Name;
        auto* globalName = &engine::ui::Component_Texture_Prefix();
        if (globalName != text) Assign_String_TA(globalName, text->c_str(), text->Size);
        auto* node = screen->Components->Left;
        while (node != screen->Components) {
            void* component = node->Component;
            if (component) {
                // Signature from call site 14030c6df: RCX=component,
                // return RAX is a text pointer; other registers volatile.
                const char* name = Slot_ACA<const char* (*)(void*)>(component, 31)(component);
                if (name && std::strlen(name)) {
                    // Signature from call site 14030c708: RCX=component;
                    // return AL tested; other argument registers volatile.
                    if (Slot_ACA<bool (*)(void*)>(component, 33)(component)) name += 2;
                    // Signature from call site 14030c722: RCX=component,
                    // RDX=text, R8D=0, other positions volatile.
                    Slot_ACA<void (*)(void*, const char*, U)>(component, 20)(component, name, 0);
                }
            }
            node = Next_Component_ACA(node);
        }
        screen->CurrentType = incomingType;
    }
    if (screen->HalfUpdate) {
        if (screen->Mode == 1) {
            Refresh_Campaign_Planet_ABL(self);
            Update_Fleet_Panel_ZU(self);
            Refresh_Production_Buttons_WP(self);
            Refresh_Production_Panel_ABB(self);
            Update_Black_Market_UZ(self);
            Update_Sell_Button_WE(self);
            Refresh_Fleet_Controls_AAG(self);
            Refresh_Production_Choices_TS(self);
            Update_Requirement_Gadgets_TU(self);
            Update_GUI_Threshold_Colors_PF(self);
            if (Current_Player_Pointer_ACA()->Restricted || Multiplayer_ACA()) {
                if (void* component = UI_Component_ACA(0x26a)) Enable_Component_ACA(component, 1);
                if (void* component = UI_Component_ACA(0x26b)) Enable_Component_ACA(component, 1);
            }
        } else if (screen->Mode != 0) {
            Update_Build_Icons_ZB(self);
            if (screen->Mode == 2) { Update_Galactic_Command_Bar_SQ(self); Update_Recruitment_Panel_UW(self); }
            else if (screen->Mode == 3) {
                Update_Tactical_Command_Bar_TB(self);
                Update_Shadow_ACA(screen, false);
                Update_Shadow_ACA(screen, true);
                Update_Recruitment_Panel_UW(self);
            }
            Update_Tech_Display_UV(self);
            void* component = UI_Component_ACA(0x239);
            // Signature from call site 14030cb4a: RCX=component, DL=1,
            // R8=vtable scratch; slot 15 (+78), result ignored.
            Slot_ACA<void (*)(void*, B)>(component, 15)(component, 1);
            if (Multiplayer_ACA()) {
                if (void* first = UI_Component_ACA(0x26d)) Enable_Component_ACA(first, 1);
                if (void* second = UI_Component_ACA(0x26c)) Enable_Component_ACA(second, 1);
            }
        }
        const I width = Read_First_Of_Zeroed_Pair();
        screen->ScaleX = screen->Width / static_cast<float>(width);
        const I height = Read_Second_Of_Zeroed_Pair();
        screen->ScaleY = screen->Height / static_cast<float>(height);
    }
    if (screen->Mode == 1) {
        Planet_ACA* planet = screen->FocusPlanet;
        if (planet && planet->Owner != 0xff && (engine::graphics::Galactic_Camera<Selection_State_ACA>())->Busy == 0) {
            reimpl::original<void (*)(void*, I)>(0x1403a8820)(planet, 1);
            planet = screen->FocusPlanet;
            if (planet->Appearance) { planet->Appearance->Radius = 2.0f; planet = screen->FocusPlanet; }
            if (planet->Appearance) { planet->Appearance->Opacity = 0.5f; planet = screen->FocusPlanet; }
            const float elapsed = static_cast<float>(static_cast<Q>(*engine::simulation::Synchronizer_Field<U,0x0>())) / static_cast<float>(*engine::simulation::Synchronizer_Field<I,0x20>());
            if (planet->Appearance) { planet->Appearance->Time = elapsed; planet = screen->FocusPlanet; }
            screen->SelectedPlanet = planet;
        }
        void* component = UI_Component_ACA(0);
        void* first = Find_Named_Element_Entry((&engine::factions::Primary()), &screen->FirstPlayerName);
        void* second = Find_Named_Element_Entry((&engine::factions::Primary()), &screen->SecondPlayerName);
        Player_Type_ACA* type = Current_Player_Pointer_ACA()->Type;
        const U index = first == type ? 1u : second == type ? 0u : 2u;
        // Signature from call sites 14030ccee/14030cd0f: RCX=component,
        // EDX=index; R8 holds vtable/target scratch. Slot 96 (+300).
        Slot_ACA<void (*)(void*, U)>(component, 96)(component, index);
        if (!engine::application::Base_Title()) Set_Flag_Pair(screen->FlagComponent, 1);
        if (screen->CorruptionEvent) {
            Update_Bribe_Display_UZ(self, screen->CorruptionEvent);
            Display_Corruption_Removal_Cost_WP(self, screen->CorruptionEvent);
        }
    } else if (screen->Mode != 0) {
        Update_Tactical_Selection_XF(self);
        Update_Special_Control_OB(self);
        Update_GUI_Progress_OA(self);
        Update_Special_Ability_UI_WO(self);
    }
    if (screen->Mode != 0) {
        void* modeObject = *engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 14030cd7f: RCX=mode, EAX tested,
        // other argument registers volatile after preceding calls.
        const I mode = Slot_ACA<I (*)(void*)>(modeObject, 28)(modeObject);
        if (mode == 0) {
            Position_Ten_Components_QJ(self);
            auto* state = *engine::modes::Manager_Field<Mode_ACA*,0x38>();
            const U now = state ? state->Time : 0;
            const I difference = static_cast<I>(now - state->Start); // Original still dereferences a null state.
            const float interval = static_cast<float>(difference);
            const I period = Refresh_Global_Scaled_Count_SP();
            const float ratio = (interval / static_cast<float>(period)) * 10.0f; // 140805898
            const I truncated = _mm_cvtt_ss2si(_mm_set_ss(ratio));
            const I nonnegative = truncated < 0 ? 0 : truncated;
            const I active = nonnegative >= 10 ? 9 : nonnegative;
            for (I i = 0; i != 10; ++i) {
                auto* item = screen->Progress[i];
                // The original saves this vtable before String_Element_Or_Null,
                // then reloads the receiver from Progress[i] for the call.
                auto setText = Slot_ACA<void (*)(void*, const char*, U)>(item, 20);
                const char* image = statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(item), i <= active ? 1u : 0u);
                // Signature from call sites 14030ce12/14030ce51:
                // RCX=reloaded item, RDX=image, R8D=0, return ignored.
                setText(screen->Progress[i], image, 0);
                if (i == active && screen->PauseState != 0) {
                    item = screen->Progress[i];
                    // Signature from call site 14030ce39: RCX=item, EDX=0,
                    // R8B=1, XMM3=0, stack dword=0; return ignored.
                    Slot_ACA<void (*)(void*, U, B, float, U)>(item, 36)(item, 0, 1, 0.0f, 0);
                } else {
                    item = screen->Progress[i];
                    item->Flags &= 0xef;
                    item->Blink = 0; item->Time = 0;
                }
            }
        }
    }
    screen->HalfUpdate = static_cast<B>(screen->HalfUpdate == 0);
    if (screen->PendingPlanet) {
        const bool visible = Planet_Is_In_Viewport_CQ(self, screen->PendingPlanet);
        Planet_ACA* planet = screen->PendingPlanet;
        if (visible) {
            Debug_Printf_RZ("\012## Delayed selection of planet %s\012", planet->Type->Name.c_str());
            Select_Campaign_Planet_AAO(self, screen->PendingPlanet, 0);
            screen->PendingPlanet = nullptr;
        } else {
            // rbp-50..-40 is a full 0x10-byte local; the last dword is
            // unwritten and is intentionally left alone.
            float position[4];
            std::memcpy(position, planet->Position, sizeof planet->Position);
            Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0), position);
        }
    }
    const U countdown = Subtract_Timer_ACA(screen->Countdown, delta);
    screen->LastTime = time;
    screen->TooltipTime -= delta;
    screen->Countdown = countdown;
    if (*engine::tutorial::Field<B>(0x42)) {
        screen->ProgressFlags = 0;
        screen->SelectionFlags = 0;
        Select_Component_UC(self, nullptr, 0, 0); // rule 9: volatile pass-throughs are don't-care.
        if (screen->Callback && screen->CallbackPending) {
            // Signature from call site 14030cf98: RCX/RDX/R8/R9 are all
            // volatile after 1403def00; no stack or XMM arguments defined.
            screen->Callback();
            screen->CallbackPending = 0;
        }
    }
    if (static_cast<U>(screen->Mode) - 2u <= 1u) {
        void* component = UI_Component_ACA(0xe3);
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 14030cfc6: RCX=mode, R8=vtable scratch;
        // return RAX becomes the camera receiver of 1402ce420.
        void* camera = Slot_ACA<void* (*)(void*)>(mode, 61)(mode);
        if (Camera_Orientation_Differs(camera, 0)) {
            // Signature from call site 14030cfe6: RCX=component, EDX=2,
            // R8=vtable scratch; slot 58 (+1d0), return ignored.
            Slot_ACA<void (*)(void*, U)>(component, 58)(component, 2);
        }
    }
}
REIMPL_REPLACE(0x14030c3b0, leaf::Update_Campaign_Screen_ACA);
} // namespace leaf
