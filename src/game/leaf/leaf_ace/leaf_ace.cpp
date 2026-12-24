#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/input/imm_runtime.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/text/mutable_text.hpp"
#include <cwctype>
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_reading.hpp"
// Leaf group ace. Original names unknown; layouts follow the instructions
// at the four assigned entry points, with RTTI names where established.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_abz/leaf_api_abz.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/leaf/leaf_acb/leaf_api_acb.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// The goal selector passes its two embedded 0xa0-byte map pairs to the
// recovered goal-storage routines. The first starts at +38, weights at +190.
struct Goal_Storage_ACE { std::uint8_t Storage[0xa0]; };
static_assert(sizeof(Goal_Storage_ACE) == 0xa0);
struct Goal_Manager_ACE {
    std::uint8_t Pad00[0x38];
    void* EvaluationState;
};
static_assert(offsetof(Goal_Manager_ACE, EvaluationState) == 0x38);
struct Goal_Selector_ACE {
    std::uint8_t Pad00[0x28];
    Goal_Manager_ACE* Manager;
    std::uint8_t Pad30[8];
    Goal_Storage_ACE Current;
    Goal_Storage_ACE Proposals;
    std::uint8_t Pad178[0x18];
    std::uint8_t Weights[0x90];
};
static_assert(offsetof(Goal_Selector_ACE, Manager) == 0x28);
static_assert(offsetof(Goal_Selector_ACE, Current) == 0x38);
static_assert(offsetof(Goal_Selector_ACE, Proposals) == 0xd8);
static_assert(offsetof(Goal_Selector_ACE, Weights) == 0x190);
struct Category_Node_ACE {
    Category_Node_ACE* Next;
    Category_Node_ACE* Previous;
    std::uint32_t Category;
};
static_assert(offsetof(Category_Node_ACE, Next) == 0);
static_assert(offsetof(Category_Node_ACE, Category) == 0x10);
struct Category_Registry_ACE {
    std::uint8_t Pad00[0x10];
    Category_Node_ACE* Head;
};
static_assert(offsetof(Category_Registry_ACE, Head) == 0x10);
// InstantiatedGoalClass: the plan pointer used here is +68 (1406c8859).
struct Goal_ACE {
    std::uint8_t Pad00[0x68];
    void* Plan;
};
static_assert(offsetof(Goal_ACE, Plan) == 0x68);

// GUIGadgetIMEEditboxClass (RTTI vtable 140850bb8). Its embedded word
// buffer occupies +298..+2c0; the adjacent cursor is passed by address.
struct Word_Buffer_ACE {
    wchar_t* Data;
    std::uint32_t Capacity;
    std::int32_t Length;
    std::uint8_t Pad10[0x18];
};
static_assert(offsetof(Word_Buffer_ACE, Data) == 0);
static_assert(offsetof(Word_Buffer_ACE, Length) == 0xc);
static_assert(sizeof(Word_Buffer_ACE) == 0x28);
struct IME_Editbox_ACE {
    void** Vtable;
    std::uint8_t Pad08[0x114];
    std::uint32_t Blink;
    std::uint8_t Pad120[0x178];
    Word_Buffer_ACE Buffer;
    std::uint8_t Pad2c0[4];
    std::int32_t Cursor;
    std::uint8_t Insert;
};
static_assert(offsetof(IME_Editbox_ACE, Vtable) == 0);
static_assert(offsetof(IME_Editbox_ACE, Blink) == 0x11c);
static_assert(offsetof(IME_Editbox_ACE, Buffer) == 0x298);
static_assert(offsetof(IME_Editbox_ACE, Cursor) == 0x2c4);
static_assert(offsetof(IME_Editbox_ACE, Insert) == 0x2c8);

// Tooltip cache and GameObjectClass fields read/written by 1403b1580.
struct Tooltip_Cache_ACE {
    std::uint32_t ObjectId;
    std::uint8_t Pad04[4];
    void* Context;
};
static_assert(offsetof(Tooltip_Cache_ACE, ObjectId) == 0);
static_assert(offsetof(Tooltip_Cache_ACE, Context) == 8);
struct Tooltip_Object_ACE {
    std::uint8_t Pad00[0x50];
    std::uint32_t Id;
    std::uint8_t Pad54[0x34c];
    std::uint8_t TooltipFlags;
};
static_assert(offsetof(Tooltip_Object_ACE, Id) == 0x50);
static_assert(offsetof(Tooltip_Object_ACE, TooltipFlags) == 0x3a0);

} // namespace

namespace leaf {

bool Select_All_Goal_Categories_ACE(void* self, void* proposals) {
    auto* selector = static_cast<Goal_Selector_ACE*>(self);
    void* state = selector->Manager->EvaluationState;
    if (!state) return false;
    Evaluate_Plan_Priorities_QT(&selector->Current, state);
    Sort_Goal_Collections_WJ(&selector->Current);

    auto* registry = *reinterpret_cast<Category_Registry_ACE**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
    game_stl::Vector<std::uint32_t> categories{};
    for (auto* node = registry->Head->Next; node != registry->Head; node = node->Next) {
        if (categories.Last == categories.End) {
            Insert_Dword_SW(&categories, categories.Last, &node->Category);
        } else {
            *categories.Last++ = node->Category;
        }
    }
    const auto count = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(categories.Last) -
                                                reinterpret_cast<std::uintptr_t>(categories.First)) >> 2;
    Sort_Reverse_Goal_Weights_VO(categories.Last, categories.First, count, selector->Weights);
    if (count != 0) {
        std::uint32_t category = 0;
        do {
            auto* goals = static_cast<game_stl::Vector<Goal_ACE*>*>(
                Find_Plan_Group_CY(&selector->Current, categories.First[category]));
            if (goals) {
                auto* first = goals->First;
                auto* last = goals->Last;
                if (last - first != 0) {
                    std::uint32_t index = 0;
                    do {
                        if (static_cast<std::uint64_t>(last - first) <= index) {
                            Throw_Invalid_Vector_Subscript_RY();
                        }
                        void* plan = first[index]->Plan;
                        if (plan) {
                            Release_AI_Plan_Reservations_CW(plan);
                            last = goals->Last;
                            first = goals->First;
                        }
                        ++index;
                    } while (index < static_cast<std::uint64_t>(last - first));
                }
            }
            ++category;
        } while (category < static_cast<std::uint64_t>(count));
    }
    Prune_Goal_Vectors_WO(proposals, &selector->Current);
    Sort_Goal_Collections_WJ(proposals);
    if (count != 0) {
        std::uint32_t category = 0;
        do {
            Select_Category_Goals_ABZ(self, proposals, static_cast<std::int32_t>(categories.First[category]));
            ++category;
        } while (category < static_cast<std::uint64_t>(count));
    }
    Clear_Goal_Reference_Maps_ABR(proposals);
    if (categories.First) {
        const auto bytes = (reinterpret_cast<std::uintptr_t>(categories.End) -
                            reinterpret_cast<std::uintptr_t>(categories.First)) & ~std::uint64_t{3};
        game_stl::Deallocate_Bytes(categories.First, bytes);
    }
    return true;
}
REIMPL_REPLACE(0x1406c8710, leaf::Select_All_Goal_Categories_ACE);

// Rule 15: all returns contain only residual RAX, including the disabled path.
void Remove_IME_Composition_ACE(void* self, void* /*unused*/, std::uint8_t discard, std::uint32_t retained) {
    if (!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Korean)) return;
    auto* edit = static_cast<IME_Editbox_ACE*>(self);
    const auto* text = *engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition);
    std::uint64_t length = 0;
    while (text[length] != 0) ++length;
    const auto size = static_cast<std::uint32_t>(length);
    std::uint32_t step = 0;
    while (static_cast<std::int32_t>(step) <
           static_cast<std::int32_t>(size - *engine::ime::State_Alias<std::uint32_t>(engine::ime::Shared_State().Input))) {
        // PE imports checked: GetKeyState at 1407fd888.
        using Get_Key_State = std::int16_t (*)(std::int32_t);
        if ((*reimpl::at<Get_Key_State>(reimpl::Import::USER32_GetKeyState))(0x11) < 0) {
            Find_Next_Text_Boundary_CU(&edit->Buffer, edit->Cursor, &edit->Cursor);
            Update_Hook_Origin_KW(self, static_cast<std::uint32_t>(edit->Cursor), 0);
        } else if (edit->Cursor < edit->Buffer.Length) {
            const auto shift = (*reimpl::at<Get_Key_State>(reimpl::Import::USER32_GetKeyState))(0x10);
            Update_Hook_Origin_KW(self, static_cast<std::uint32_t>(edit->Cursor) + 1, shift >= 0);
        }
        edit->Blink = 15;
        // GUIGadgetIMEEditboxClass slot 25 (+c8), 1401f42d0: RCX only.
        reinterpret_cast<void (*)(void*)>(edit->Vtable[25])(self);
        Layout_Edit_Renderers_ABS(self);
        // GUIGadgetIMEEditboxClass slot 27 (+d8), 1401f69c0: RCX only.
        reinterpret_cast<void (*)(void*)>(edit->Vtable[27])(self);
        ++step;
    }
    if (discard || edit->Insert) retained = 0;
    if (static_cast<std::int32_t>(retained) < static_cast<std::int32_t>(size)) {
        const auto erase = size - retained;
        if (static_cast<std::int32_t>(erase) > 0) {
            for (std::uint64_t remaining = erase; remaining != 0; --remaining) {
                Handle_Editbox_Character_ACA(self, 8); // R8=0 is not read by the callee.
            }
        }
    } else {
        retained = size;
    }
    if (static_cast<std::int32_t>(retained) > 0) {
        for (std::uint64_t remaining = retained; remaining != 0; --remaining) {
            Handle_Editbox_Character_ACA(self, 0x25);
        }
    }
}
REIMPL_REPLACE(0x1401f71d0, leaf::Remove_IME_Composition_ACE);

// Rule 15: no deliberate return value on any path. The callback slots are
// installed by 1401d3c20 as ImmGetContext/ImmReleaseContext/ImmNotifyIME;
// each falls back to the EAX-zero stub 14017d070.
void Complete_IME_Composition_ACE(void* self, void* window, std::uint8_t insert) {
    using Get_Context = void* (*)(void*);
    using Release_Context = std::int32_t (*)(void*, void*);
    using Notify_IME = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    void* context = engine::ime::Get_Context(window);
    if (!context) return;
    engine::ime::Owned_Context_Lease lease(window,context);
    if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Completing)) {
        lease.Release();
        return;
    }
    const bool composition_enabled = *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Korean) != 0;
    *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Completing) = 1;
    struct Completing_Guard {~Completing_Guard(){engine::ime::Shared_State().Completing=0;}} completing_guard;
    if (!composition_enabled && insert) {
        using String_Length = std::int32_t (*)(const wchar_t*);
        auto* buffer = engine::ime::State_Alias<Word_Buffer_ACE>(engine::ime::Shared_State().Composition);
        const auto length = (*reimpl::at<String_Length>(reimpl::Import::KERNEL32_lstrlenW))(buffer->Data); // lstrlenW
        if (static_cast<std::uint16_t>(Get_Global_Word_SA()) == 0x404) {
            leaf::IME_Buffer_Element_AH(
                buffer, static_cast<std::int32_t>(static_cast<std::uint32_t>(length) - 1));
        }
        std::int32_t index = 0;
        while (index < (*reimpl::at<String_Length>(reimpl::Import::KERNEL32_lstrlenW))(buffer->Data)) {
            auto* character = leaf::IME_Buffer_Element_AH(buffer, index);
            Handle_Editbox_Character_ACA(self, *character);
            ++index;
        }
    }
    Reset_UI_Text_Input();
    engine::ime::Notify_IME(context, 0x15, 4, 0);
    engine::ime::Notify_IME(context, 0x11, 0, 0);
    lease.Release();
    *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Completing) = 0;
    *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Visible) = 0;
    *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidates.Visible) = 0;
}
REIMPL_REPLACE(0x1401f4370, leaf::Complete_IME_Composition_ACE);

// Rule 15: EAX at the final return is merely the object-id store's temporary.
void Refresh_Object_Tooltip_ACE(void* self, void* object, void* context) {
    auto* cache = static_cast<Tooltip_Cache_ACE*>(self);
    auto* target = static_cast<Tooltip_Object_ACE*>(object);
    if (!object || !context) {
        Clear_Tooltip_Drawings_OH(self);
        return;
    }
    if (target->Id == cache->ObjectId && context == cache->Context && !(target->TooltipFlags & 1)) return;
    auto* players = ::players::Primary_Field<leaf_c::PointerList>();
    const auto player = leaf_c::Current_Pointer_Field_4C(players);
    if (Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(), player, object, 0)) return;
    if (leaf::Timeout_Check_Field_2BC_Entry(object)) {
        const auto owner = leaf_c::Current_Pointer_Field_4C(players);
        if (Relate_Related_Owner_Pair_Entry(object, static_cast<std::uint32_t>(owner), 0)) return;
    }
    Clear_Tooltip_Drawings_OH(self);
    Add_Object_Name_Tooltip_ACB(object, self, context);
    cache->ObjectId = target->Id;
    cache->Context = context;
    target->TooltipFlags &= 0xfe;
}
REIMPL_REPLACE(0x1403b1580, leaf::Refresh_Object_Tooltip_ACE);

} // namespace leaf
