#include "game/lua/script/wrapped_object_value.hpp"
#include "game/production/construction_record.hpp"
#include "game/signals/runtime.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_reading.hpp"
// Leaf group acr. Original method names unknown except the RTTI class name.
#include "core/hook.hpp"
#include "game/leaf/leaf_acr/leaf_api_acr.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
#define FIELD_ACR(T, F, O) static_assert(offsetof(T, F) == O)

template<class Fn> Fn Slot_ACR(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
I32 Truncate_ACR(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }

// The original's CDQ/XOR/SUB absolute value wraps at INT_MIN.
I32 Absolute_Difference_ACR(I32 a, I32 b) {
    const U32 difference = static_cast<U32>(a) - static_cast<U32>(b);
    const U32 sign = 0u - (difference >> 31);
    return static_cast<I32>((difference ^ sign) - sign);
}
void Send_Repeated_Key_ACR(std::uint8_t key, I32 count) {
    while (count > 0) { --count; leaf::Send_Key_Press_OI(key); }
}

// PlanBehaviorClass (RTTI vtable 1408a8b10), script and watched wrapper
// loaded by 1405f7b00 at +48/+50.
struct Plan_ACR {
    std::uint8_t Pad00[0x48];
    void* Script;
    RefCountClass* Watched;
};
FIELD_ACR(Plan_ACR, Script, 0x48); FIELD_ACR(Plan_ACR, Watched, 0x50);
// A sender is its object's embedded signal interface at +38.
struct Signal_Owner_ACR { std::uint8_t Pad00[0x38]; void* SignalVtable; };
FIELD_ACR(Signal_Owner_ACR, SignalVtable, 0x38);
struct Signal_Type_ACR { std::uint64_t Unused; Signal_Type_ACR* Parent; };
FIELD_ACR(Signal_Type_ACR, Parent, 8);
struct Player_Change_ACR { void** Vtable; void* Previous; void* Current; };
FIELD_ACR(Player_Change_ACR, Vtable, 0); FIELD_ACR(Player_Change_ACR, Previous, 8);
FIELD_ACR(Player_Change_ACR, Current, 0x10);

// Text hook prefixes passed to 1401d22e0/1401d2a90: Maximum at +c;
// gate +18 and callback context +20 also lie within this 0x28-byte object.
struct Text_Hook_ACR { std::uint8_t Pad00[0xc]; I32 Maximum; std::uint8_t Pad10[0x18]; };
FIELD_ACR(Text_Hook_ACR, Maximum, 0xc); static_assert(sizeof(Text_Hook_ACR) == 0x28);
struct Composition_ACR { Text_Hook_ACR Text; float X, Y; };
FIELD_ACR(Composition_ACR, Text, 0); FIELD_ACR(Composition_ACR, X, 0x28);
FIELD_ACR(Composition_ACR, Y, 0x2c);
// Global candidate UI starts at 140a7ba30; count +30, selected +34,
// visible +40, Win32 rectangle +44, as read by 1401f6380.
struct Candidates_ACR {
    Text_Hook_ACR Text;
    std::uint8_t Pad28[8]; U32 Count; I32 Selected;
    std::uint8_t Pad38[8]; std::uint8_t Visible; std::uint8_t Pad41[3]; RECT Bounds;
};
FIELD_ACR(Candidates_ACR, Text, 0); FIELD_ACR(Candidates_ACR, Count, 0x30);
FIELD_ACR(Candidates_ACR, Selected, 0x34); FIELD_ACR(Candidates_ACR, Visible, 0x40);
FIELD_ACR(Candidates_ACR, Bounds, 0x44);
struct Candidate_Text_ACR { wchar_t Text[0x100]; };
FIELD_ACR(Candidate_Text_ACR, Text, 0); static_assert(sizeof(Candidate_Text_ACR) == 0x200);
struct Edit_Parent_ACR { std::uint8_t Pad00[0xb8]; float X, Y; };
FIELD_ACR(Edit_Parent_ACR, X, 0xb8); FIELD_ACR(Edit_Parent_ACR, Y, 0xbc);
struct Edit_Font_ACR { std::uint8_t Pad00[0xc]; I32 Height; };
FIELD_ACR(Edit_Font_ACR, Height, 0xc);
// Edit gadget layout from 1401f4cb0 and 1401f6380. Text.Maximum is
// the same dword at absolute offset 2a4 used to round mouse hit indices.
struct Edit_ACR {
    void** Vtable; std::uint8_t Pad08[0x3c]; float X, Y, Width, Height;
    std::uint8_t Pad54[0x2c]; Edit_Parent_ACR* Parent;
    std::uint8_t Pad88[0x30]; Edit_Font_ACR* Font;
    std::uint8_t Padc0[0x5c]; U32 Dirty;
    std::uint8_t Pad120[0x160]; float Border;
    std::uint8_t Pad284[0xe]; std::uint8_t Dragging; std::uint8_t Pad293[5];
    Text_Hook_ACR Text; std::uint8_t Pad2c0[4]; U32 Cursor;
    std::uint8_t Pad2c8[4]; U32 Anchor; U32 Start;
};
FIELD_ACR(Edit_ACR, Vtable, 0); FIELD_ACR(Edit_ACR, X, 0x44); FIELD_ACR(Edit_ACR, Y, 0x48);
FIELD_ACR(Edit_ACR, Width, 0x4c); FIELD_ACR(Edit_ACR, Height, 0x50);
FIELD_ACR(Edit_ACR, Parent, 0x80); FIELD_ACR(Edit_ACR, Font, 0xb8);
FIELD_ACR(Edit_ACR, Dirty, 0x11c); FIELD_ACR(Edit_ACR, Border, 0x280);
FIELD_ACR(Edit_ACR, Dragging, 0x292); FIELD_ACR(Edit_ACR, Text, 0x298);
static_assert(offsetof(Edit_ACR, Text) + offsetof(Text_Hook_ACR, Maximum) == 0x2a4);
FIELD_ACR(Edit_ACR, Cursor, 0x2c4); FIELD_ACR(Edit_ACR, Anchor, 0x2cc);
FIELD_ACR(Edit_ACR, Start, 0x2d0);
} // namespace

namespace leaf {
// Rule 15: only residual RAX from sound playback/deallocation.
void Play_Named_GUI_Sound_ACR(const char* name) {
    game_stl::String text;
    text.Pointer = nullptr; text.Size = 0; text.Capacity = 15;
    Assign_String_TA(&text, name, std::strlen(name));
    // Assignment RULING: XMM2=0 is the volume; residual R8 is not an argument.
    Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &text, 0.0f, 0, 0);
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
}
REIMPL_REPLACE(0x140105be0, leaf::Play_Named_GUI_Sound_ACR);

// PlanBehaviorClass slot 1. Rule 15: all paths leave only residual RAX.
void PlanBehaviorClass_Receive_Signal_ACR(void* self, void* sender, I32 signal, void* data) {
    auto* plan = static_cast<Plan_ACR*>(self);
    void* owner = sender ? static_cast<std::uint8_t*>(sender) - offsetof(Signal_Owner_ACR, SignalVtable) : nullptr;
    if (signal != 0x10 && signal != 0x1a) return;
    if (!plan->Watched) return;
    // Recovered getter has no public header declaration; RCX only.
    if (::engine::lua::Wrapped_Object_Value<void*>(plan->Watched) != owner) return;
    if (signal == 0x10) {
        void* bus = engine::signals::Get_Dispatcher();
        Find_Dword_Key_Or_Return_Self_JZ(bus, sender, self, 0x1a);
        bus = engine::signals::Get_Dispatcher();
        Find_Dword_Key_Or_Return_Self_JZ(bus, sender, self, 0x10);
        Call_Each_Entry(self, 10, 0);
        // RefCountClass slot 1 Release, 1401f92c0; RCX only at 1405f7d1b.
        if (plan->Watched) { plan->Watched->Release(); plan->Watched = nullptr; }
        return;
    }
    if (!data) return;
    // Signature from call site 1405f7b66: RCX=data; other argument
    // registers are volatile after 1405791e0. RAX is a type-record pointer.
    const void* type = Slot_ACR<const void* (*)(void*)>(data, 0)(data);
    while(type && type!=engine::production::Object_Owner_Change_Type())std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type);
    if (!type) return;
    auto* change = static_cast<Player_Change_ACR*>(data);
    RefCountClass* previous = nullptr;
    if (change->Previous) {
        previous = static_cast<RefCountClass*>(Get_Player_Result_QQ(change->Previous, plan->Script));
        // RefCountClass slot 0 AddRef; RCX only, RDX vtable scratch (1405f7bb8).
        if (previous) previous->AddRef();
    }
    RefCountClass* current = nullptr;
    if (change->Current) {
        current = static_cast<RefCountClass*>(Get_Player_Result_QQ(change->Current, plan->Script));
        // RefCountClass slot 0 AddRef; RCX only, RDX vtable scratch (1405f7bea).
        if (current) current->AddRef();
    }
    auto* table = luascript::Alloc_Lua_Table();
    // LuaTable/RefCountClass slot 0 AddRef (1405f7c04).
    if (table) table->AddRef();
    if (table->Value.Last == table->Value.End) {
        Insert_Reference_SV(&table->Value, table->Value.Last, &previous);
    } else {
        *table->Value.Last = reinterpret_cast<luascript::LuaVar*>(previous);
        // RefCountClass slot 0 AddRef, RCX only at 1405f7c27.
        if (previous) previous->AddRef();
        ++table->Value.Last;
    }
    if (table->Value.Last == table->Value.End) {
        Insert_Reference_SV(&table->Value, table->Value.Last, &current);
    } else {
        *table->Value.Last = reinterpret_cast<luascript::LuaVar*>(current);
        // RefCountClass slot 0 AddRef, RCX only at 1405f7c5a.
        if (current) current->AddRef();
        ++table->Value.Last;
    }
    Call_Each_Entry(self, 5, reinterpret_cast<std::uint64_t>(table));
    // Rule 9: the queue helper's RDX/R8/R9 are volatile after the call.
    Queue_Sole_Reference_UQ(&table, 0, 0, 0);
    // RefCountClass slot 1 Release, RCX only at 1405f7c9a/ca8/cb6.
    if (table) table->Release();
    if (current) current->Release();
    if (previous) previous->Release();
}
REIMPL_REPLACE(0x1405f7b00, leaf::PlanBehaviorClass_Receive_Signal_ACR);

bool Handle_Edit_IME_Mouse_ACR(void* self, U32 message, std::uintptr_t /*wparam*/, std::uintptr_t lparam) {
    auto* edit = static_cast<Edit_ACR*>(self);
    const I32 mouse_x = static_cast<std::int16_t>(lparam);
    const I32 mouse_y = static_cast<std::int16_t>(lparam >> 16);
    if (message != 0x201 && message != 0x203) return false;
    auto* composition = engine::ime::State_Alias<Composition_ACR>(engine::ime::Shared_State().Composition);
    I32 width;
    Forward_To_Global_Hook_KW_Entry(&composition->Text, static_cast<U32>(composition->Text.Maximum), 0,
                                  reinterpret_cast<U32*>(&width));
    const float x = static_cast<float>(mouse_x), y = static_cast<float>(mouse_y);
    // JA on the lower bounds falls through for unordered; JBE on the
    // upper bounds rejects unordered. Preserve each COMISS direction.
    if (!(composition->X > x) && !(composition->Y > y) &&
        static_cast<float>(width) + composition->X > x &&
        static_cast<float>(edit->Font->Height) + composition->Y > y) {
        I32 index, trailing;
        Query_Hook_Progress_CK(&composition->Text, static_cast<U32>(Truncate_ACR(x - composition->X)), &index, &trailing);
        I32 cursor = index;
        if (trailing && cursor < composition->Text.Maximum) ++cursor;
        // 1401d3c20 installs ImmGetContext/ImmNotifyIME/ImmReleaseContext;
        // fallback 14017d070 returns zero. Signatures from call sites:
        // 1401f6467 RCX=window; 1401f6486 RCX=context, EDX=11, R8D=R9D=0;
        // 1401f6496 RCX=window, RDX=context; all returns except context ignored.
        using Get_Context = void* (*)(void*);
        using Notify_IME = I32 (*)(void*, U32, U32, U32);
        using Release_Context = I32 (*)(void*, void*);
        void* context = engine::ime::Get_Context(*engine::ime::State_Alias<void*>(engine::ime::Shared_State().Window));
        if (!context) return true;
        engine::ime::Notify_IME(context, 0x11, 0, 0);
        engine::ime::Release_Context(*engine::ime::State_Alias<void*>(engine::ime::Shared_State().Window), context);
        const auto language = static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ());
        if (language != 4) {
            if (language != 0x11) return true;
            const I32 clause = *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause);
            if (clause != -1) {
                const auto* offsets = engine::ime::State_Alias<I32>(engine::ime::Shared_State().Clauses[1]);
                I32 clicked_clause = 0, current_clause = 0;
                while (offsets[clicked_clause] <= index) ++clicked_clause;
                while (offsets[current_clause] <= clause) ++current_clause;
                const auto key = static_cast<std::uint8_t>(clicked_clause > current_clause ? 0x27 : 0x25);
                Send_Repeated_Key_ACR(key, Absolute_Difference_ACR(clicked_clause, current_clause));
                return true;
            }
        }
        const I32 old_cursor = *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input);
        const auto key = static_cast<std::uint8_t>(cursor > old_cursor ? 0x27 : 0x25);
        Send_Repeated_Key_ACR(key, Absolute_Difference_ACR(cursor, old_cursor));
        return true;
    }
    auto* candidates = engine::ime::State_Alias<Candidates_ACR>(engine::ime::Shared_State().Candidates);
    if (!candidates->Visible) return false;
    using In_Rect = BOOL (WINAPI*)(const RECT*, POINT);
    if (!(*reimpl::at<In_Rect>(reimpl::Import::USER32_PtInRect))(&candidates->Bounds, POINT{mouse_x, mouse_y})) return false;
    if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidate_Vertical)) {
        const I32 row = (mouse_y - candidates->Bounds.top) / edit->Font->Height;
        if (row < static_cast<I32>(candidates->Count)) {
            const auto language = static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ());
            if (language == 4 || language == 0x12) {
                Send_Key_Press_OI(static_cast<std::uint8_t>(static_cast<U32>(row) + 0x31));
            } else if (language == 0x11) {
                const I32 selected = candidates->Selected;
                const auto key = static_cast<std::uint8_t>(row > selected ? 0x28 : 0x26);
                Send_Repeated_Key_ACR(key, Absolute_Difference_ACR(row, selected));
                Send_Key_Press_OI(0x27);
                Send_Key_Press_OI(0x25);
            }
        }
    } else {
        I32 index, trailing;
        Query_Hook_Progress_CK(&candidates->Text, static_cast<U32>(mouse_x - candidates->Bounds.left), &index, &trailing);
        I32 selected = static_cast<I32>(candidates->Count - 1);
        U32 item = 0, accumulated = 0;
        if (candidates->Count != 0) {
            const auto* strings = engine::ime::State_Alias<Candidate_Text_ACR>(engine::ime::Shared_State().Rows);
            do {
                if (index < static_cast<I32>(accumulated)) { selected = static_cast<I32>(item - 1); break; }
                using Length = int (WINAPI*)(LPCWSTR);
                const I32 length = (*reimpl::at<Length>(reimpl::Import::KERNEL32_lstrlenW))(strings[item].Text);
                ++accumulated;
                ++item;
                accumulated += static_cast<U32>(length);
            } while (item < candidates->Count);
        }
        const auto language = static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ());
        if (language == 4 || language == 0x12) Send_Key_Press_OI(static_cast<std::uint8_t>(static_cast<U32>(selected) + 0x31));
    }
    Layout_Edit_Renderers_ABS(self);
    // Signature from call site 1401f66dc: RCX=self; other arguments are
    // volatile after Layout_Edit_Renderers. Slot 27's return is ignored.
    Slot_ACR<void (*)(void*)>(self, 27)(self);
    return true;
}
REIMPL_REPLACE(0x1401f6380, leaf::Handle_Edit_IME_Mouse_ACR);

bool Handle_Edit_Mouse_ACR(void* self, U32 message, std::uintptr_t wparam, std::uintptr_t lparam) {
    if (Handle_Edit_IME_Mouse_ACR(self, message, wparam, lparam)) return true;
    auto* edit = static_cast<Edit_ACR*>(self);
    const I32 mouse_x = static_cast<std::int16_t>(lparam);
    const I32 mouse_y = static_cast<std::int16_t>(lparam >> 16);
    const I32 first_width = Read_First_Of_Zeroed_Pair();
    const float text_left = ((edit->X + edit->Border) + edit->Parent->X) * static_cast<float>(first_width);
    if (message == 0x200) {
        if (edit->Dragging) {
            I32 offset, index, trailing;
            Forward_To_Global_Hook_KW_Entry(&edit->Text, edit->Start, 0, reinterpret_cast<U32*>(&offset));
            const float position = (static_cast<float>(mouse_x) - text_left) + static_cast<float>(offset);
            if (Query_Hook_Progress_CK(&edit->Text, static_cast<U32>(Truncate_ACR(position)), &index, &trailing) >= 0) {
                if (trailing && index < edit->Text.Maximum) ++index;
                Update_Hook_Origin_KW(self, static_cast<U32>(index), 0);
            }
        }
        Layout_Edit_Renderers_ABS(self);
        // Signature from call site 1401f4f62: RCX=self only, slot 27;
        // return ignored, other argument registers volatile after layout.
        Slot_ACR<void (*)(void*)>(self, 27)(self);
        return false;
    }
    if (message == 0x202) {
        using Release_Capture = BOOL (WINAPI*)();
        (*reimpl::at<Release_Capture>(reimpl::Import::USER32_ReleaseCapture))();
        edit->Dragging = 0;
        return false;
    }
    if (message != 0x201 && message != 0x203) return false;
    const float x = static_cast<float>(mouse_x), y = static_cast<float>(mouse_y);
    const float width_scale = static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float height_scale = static_cast<float>(Read_Second_Of_Zeroed_Pair());
    const float border = edit->Border;
    const float left = ((border + edit->X) + edit->Parent->X) * width_scale;
    const float top = ((border + edit->Y) + edit->Parent->Y) * height_scale;
    const float right = (edit->Width - (border + border)) * width_scale + left;
    const float bottom = (edit->Height - (border + border)) * height_scale + top;
    // COMISS/JB rejects unordered lower bounds; COMISS/JAE falls
    // through on unordered upper bounds (do not replace with x<right).
    if (!(x >= left) || x >= right || !(y >= top) || y >= bottom) return false;
    edit->Dragging = 1;
    using Capture = HWND (WINAPI*)(HWND);
    (*reimpl::at<Capture>(reimpl::Import::USER32_SetCapture))(*engine::ime::State_Alias<HWND>(engine::ime::Shared_State().Window));
    I32 offset, index, trailing;
    Forward_To_Global_Hook_KW_Entry(&edit->Text, edit->Start, 0, reinterpret_cast<U32*>(&offset));
    const float position = (x - text_left) + static_cast<float>(offset);
    if (Query_Hook_Progress_CK(&edit->Text, static_cast<U32>(Truncate_ACR(position)), &index, &trailing) >= 0) {
        if (trailing && index < edit->Text.Maximum) ++index;
        Update_Hook_Origin_KW(self, static_cast<U32>(index), 0);
        edit->Anchor = edit->Cursor;
        edit->Dirty = 15;
        // Signature from call site 1401f4ea2: RCX=self only, slot 25;
        // RDX/R8/R9 volatile after Update_Hook_Origin, return ignored.
        Slot_ACR<void (*)(void*)>(self, 25)(self);
    }
    Layout_Edit_Renderers_ABS(self);
    // Signature from call site 1401f4eb6: RCX=self only, slot 27;
    // other argument registers volatile after layout, return ignored.
    Slot_ACR<void (*)(void*)>(self, 27)(self);
    return true;
}
REIMPL_REPLACE(0x1401f4cb0, leaf::Handle_Edit_Mouse_ACR);
} // namespace leaf
