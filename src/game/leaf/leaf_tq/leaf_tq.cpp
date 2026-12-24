#include "game/modes/terrain_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/players/ship_names.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/control_notification.hpp"
#include "game/ui/radio.hpp"
#include "game/ui/control_images.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/foundation/memory.hpp"
#include "game/production/data.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include <cctype>
#include "game/players/registry_access.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/events/queue.hpp"
#include "game/console/resources.hpp"
#include "game/ui/dialog_frame.hpp"
#include "game/gui/resource_script.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/camera_fitting.hpp"
// Original names unknown; recovered from the assigned instruction streams.
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstring>

namespace {
struct Dword_Owner_TQ {
    std::uint8_t Padding[0x40];
    std::uintptr_t First;
    std::uintptr_t Last;
};
static_assert(offsetof(Dword_Owner_TQ, First) == 0x40);
static_assert(offsetof(Dword_Owner_TQ, Last) == 0x48);
struct Token_Node_TQ {
    Token_Node_TQ* Next;
    void* Previous;
    std::uint32_t Kind;
    std::uint32_t Padding;
    game_stl::String Text;
    std::uint32_t Value;
    std::uint8_t Flag;
};
static_assert(offsetof(Token_Node_TQ, Next) == 0);
static_assert(offsetof(Token_Node_TQ, Kind) == 0x10);
static_assert(offsetof(Token_Node_TQ, Text) == 0x18);
static_assert(offsetof(Token_Node_TQ, Value) == 0x38);
static_assert(offsetof(Token_Node_TQ, Flag) == 0x3c);
struct Hash_Node_TQ {
    Hash_Node_TQ* Next;
    Hash_Node_TQ* Previous;
    std::int32_t Key;
    std::uint32_t Padding;
    luascript::LuaVar* Value;
};
static_assert(offsetof(Hash_Node_TQ, Previous) == 8);
static_assert(offsetof(Hash_Node_TQ, Key) == 0x10);
static_assert(offsetof(Hash_Node_TQ, Value) == 0x18);
struct Bucket_TQ { Hash_Node_TQ* First; Hash_Node_TQ* Last; };
static_assert(sizeof(Bucket_TQ) == 0x10);
struct Hash_TQ {
    std::uint8_t Padding[0x10];
    Hash_Node_TQ* Head;
    std::uint64_t Size;
    Bucket_TQ* Buckets;
    std::uint8_t Padding28[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(Hash_TQ, Head) == 0x10);
static_assert(offsetof(Hash_TQ, Buckets) == 0x20);
static_assert(offsetof(Hash_TQ, Mask) == 0x38);
void Append_Pointer_TQ(game_stl::Vector<void*>* output, void* value) {
    if (output->Last == output->End) {
        leaf::Insert_Qword_SV(output, output->Last, &value);
    } else {
        *output->Last = value;
        ++output->Last;
    }
}
}
namespace leaf {


void Advance_Token_Cursor_TQ(void*, void*, void* cursor) {
    auto** current = static_cast<Token_Node_TQ**>(cursor);
    auto* initial = *current;
    game_stl::String temporary{};
    game_stl::Construct_Empty(&temporary);
    Assign_String_TA(&temporary, initial->Text.c_str(), initial->Text.Size);
    // Value/Flag copies in the original are dead stores to the local record.
    auto* node = (*current)->Next;
    for (;;) {
        *current = node;
        const auto kind = node->Kind;
        Assign_String_TA(&temporary, node->Text.c_str(), node->Text.Size);
        if (kind - 0x21u > 1 && kind != 7) break;
        node = (*current)->Next;
    }
    game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x1401df2c0, leaf::Advance_Token_Cursor_TQ);

void* Query_Dword_Vector_Empty_TQ(void* self) {
    auto* owner = static_cast<Dword_Owner_TQ*>(self);
    auto* value = static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if (!value) return nullptr;
    value->RefCount = 0;
    engine::lua::Initialize_Bool_Header(value);
    value->Value = ((owner->Last - owner->First) & ~std::uintptr_t{3}) == 0;
    auto* result = luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1: AddRef/Release (0x1401f92b0/0x1401f92c0).
    luascript::Push(result, value);
    return result;
}
REIMPL_REPLACE(0x140512180, leaf::Query_Dword_Vector_Empty_TQ);

bool Read_Quoted_Token_TQ(void* output, const char* text, std::uint32_t length, std::uint32_t* position) {
    return engine::gui::script::Read_Word(*static_cast<game_stl::String*>(output),text,length,*position);
}
REIMPL_REPLACE(0x1401e0010, leaf::Read_Quoted_Token_TQ);

bool Collect_Void_Pointers_TQ(void* self, std::uint32_t key, void* output) {
    auto* hash = static_cast<Hash_TQ*>(self);
    auto* pointers = static_cast<game_stl::Vector<void*>*>(output);
    const auto seed = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto product = (seed % 0x1f31du) * 0x41a7u - (seed / 0x1f31du) * 0xb14u;
    const auto mixed = static_cast<std::int32_t>(product) < 0 ? product + 0x7fffffffu : product;
    auto& bucket = hash->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(mixed))) & hash->Mask];
    auto* node = bucket.Last;
    if (node == hash->Head) return false;
    const auto signed_key = static_cast<std::int32_t>(key);
    while (signed_key < node->Key) {
        if (node == bucket.First) return false;
        node = node->Previous;
    }
    if (node->Key < signed_key) return false;
    if (!node) node = hash->Head;
    if (node == hash->Head) return false;
    auto* candidate = node->Value;
    // LuaVar slot 4 is Get_Type_Info; shared header fixes its signature.
    if (!candidate || !luascript::Is_Kind_Of(candidate, 0x140a157f0)) candidate = nullptr;
    auto* value = node->Value;
    if (value && luascript::Is_Kind_Of(value, 0x140a15790)) {
        auto* table = static_cast<luascript::LuaTable*>(value);
        bool found = false;
        for (std::uint32_t i = 0; i < table->Value.size(); ++i) {
            auto* item = table->Value.First[i];
            if (item && luascript::Is_Kind_Of(item, 0x140a157f0)) {
                Append_Pointer_TQ(pointers, static_cast<luascript::LuaPointer*>(item)->Value);
                found = true;
            }
        }
        return found;
    }
    if (!candidate) return false;
    Append_Pointer_TQ(pointers, static_cast<luascript::LuaPointer*>(candidate)->Value);
    return true;
}
REIMPL_REPLACE(0x1405f4530, leaf::Collect_Void_Pointers_TQ);
}

#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include <intrin.h>
namespace {
struct Record52_TQ { std::uint32_t Words[13]; };
static_assert(sizeof(Record52_TQ) == 0x34);
struct Bit_Vector_TQ { game_stl::Vector<std::uint32_t> Words; std::uint64_t Bits; };
static_assert(offsetof(Bit_Vector_TQ, Words) == 0);
static_assert(offsetof(Bit_Vector_TQ, Bits) == 0x18);
struct Bit_Cursor_TQ { std::uint32_t* Word; std::uint64_t Bit; };
static_assert(offsetof(Bit_Cursor_TQ, Word) == 0);
static_assert(offsetof(Bit_Cursor_TQ, Bit) == 8);
struct Thread_Text_TQ { std::uint8_t Padding[0x60]; game_stl::String Text; std::uint32_t Flags; };
static_assert(offsetof(Thread_Text_TQ, Text) == 0x60);
static_assert(offsetof(Thread_Text_TQ, Flags) == 0x80);
struct Reservation_TQ { std::uint8_t Padding[0x40]; std::int32_t State; std::uint8_t Enabled; };
static_assert(offsetof(Reservation_TQ, State) == 0x40);
static_assert(offsetof(Reservation_TQ, Enabled) == 0x44);
struct Task_Force_TQ { std::uint8_t Padding[0xf0]; void* Plan; };
static_assert(offsetof(Task_Force_TQ, Plan) == 0xf0);
struct Camera_Link_TQ { std::uint8_t Padding[0x40]; void* Camera; };
static_assert(offsetof(Camera_Link_TQ, Camera) == 0x40);
struct Render_Options_TQ {
    void** VTable;
    std::uint8_t Padding08[8];
    Camera_Link_TQ* Link;
    std::uint8_t Padding18[0x48];
    std::uint32_t Mode;
    float Scale;
    std::uint32_t Values[3];
    std::uint8_t Enabled;
};
static_assert(offsetof(Render_Options_TQ, VTable) == 0);
static_assert(offsetof(Render_Options_TQ, Link) == 0x10);
static_assert(offsetof(Render_Options_TQ, Mode) == 0x60);
static_assert(offsetof(Render_Options_TQ, Scale) == 0x64);
static_assert(offsetof(Render_Options_TQ, Values) == 0x68);
static_assert(offsetof(Render_Options_TQ, Enabled) == 0x74);
struct Render_Target_TQ {
    void** VTable;
    std::uint8_t Padding08[0x1e8];
    std::uint32_t Mode;
    float Scale;
    std::uint32_t Values[3];
    std::uint8_t Enabled;
};
static_assert(offsetof(Render_Target_TQ, VTable) == 0);
static_assert(offsetof(Render_Target_TQ, Mode) == 0x1f0);
static_assert(offsetof(Render_Target_TQ, Scale) == 0x1f4);
static_assert(offsetof(Render_Target_TQ, Values) == 0x1f8);
static_assert(offsetof(Render_Target_TQ, Enabled) == 0x204);
struct Render_Root_TQ { std::uint8_t Padding[0xb8]; std::uint8_t Disabled; };
static_assert(offsetof(Render_Root_TQ, Disabled) == 0xb8);
}
namespace leaf {
void* Insert_Path_Record_TQ(void* self, void** result, void* position, const void* value) {
    auto* vector = static_cast<game_stl::Vector<Record52_TQ>*>(self);
    auto* where = static_cast<Record52_TQ*>(position);
    auto* source = static_cast<const Record52_TQ*>(value);
    if (vector->Last == vector->End) {
        *result = Insert_Record52_SZ(vector, where, source);
    } else {
        auto* end = vector->Last;
        if (where == end) {
            for (unsigned i = 0; i < 13; ++i) end->Words[i] = source->Words[i];
            ++vector->Last;
        } else {
            const auto temporary = *source;
            *end = end[-1];
            ++vector->Last;
            for (auto* destination = end - 1; destination != where; --destination) *destination = destination[-1];
            *where = temporary;
        }
        *result = where;
    }
    return result;
}
REIMPL_REPLACE(0x14054e1e0, leaf::Insert_Path_Record_TQ);

std::int32_t Find_Text_TQ(const char* text, const char* pattern, std::uint8_t fold_case, std::uint8_t search) {
    game_stl::String needle{}, haystack{};
    struct Text_Storage {
        game_stl::String& Needle;game_stl::String& Haystack;
        ~Text_Storage(){game_stl::Tidy(&Haystack);game_stl::Tidy(&Needle);}
    } storage{needle,haystack};
    game_stl::Construct_Empty(&needle);
    Assign_String_TA(&needle, pattern, std::strlen(pattern));
    game_stl::Construct_Empty(&haystack);
    Assign_String_TA(&haystack, text, std::strlen(text));
    std::int32_t matched = 0, index = 0;
    std::int64_t text_offset = 0, pattern_offset = 0;
    bool failed = false;
    if (static_cast<std::int32_t>(haystack.Size) > 0) {
        do {
            if (pattern_offset >= static_cast<std::int32_t>(needle.Size)) break;
            auto a = haystack.c_str()[text_offset];
            auto b = needle.c_str()[pattern_offset];
            if (fold_case) {
                a = static_cast<char>(::toupper(static_cast<signed char>(a)));
                b = static_cast<char>(::toupper(static_cast<signed char>(b)));
            }
            ++matched;
            ++pattern_offset;
            if (a != b) {
                index += 1 - matched;
                matched = 0;
                text_offset += 1 - pattern_offset;
                pattern_offset = 0;
            }
            if (!search && pattern_offset == 0) { failed = true; break; }
            ++index;
            ++text_offset;
        } while (index < static_cast<std::int32_t>(haystack.Size));
    }
    const auto result = !failed && matched == static_cast<std::int32_t>(needle.Size) ? index - matched : -1;
    return result;
}
REIMPL_REPLACE(0x140200ea0, leaf::Find_Text_TQ);

std::uint64_t Make_Bit_Gap_TQ(void* self, const void* position, std::uint64_t count) {
    auto* vector = static_cast<Bit_Vector_TQ*>(self);
    const auto* cursor = static_cast<const Bit_Cursor_TQ*>(position);
    const auto index = static_cast<std::uint64_t>(cursor->Word - vector->Words.First) * 32 + cursor->Bit;
    if (count == 0) return index;
    if (0x7fffffffffffffffull - vector->Bits < count) { Throw_Length_Error_SC(); __debugbreak(); }
    const auto words = (vector->Bits + 31 + count) >> 5;
    const std::uint32_t zero = 0;
    if (words < vector->Words.size()) vector->Words.Last = vector->Words.First + words;
    else if (words > vector->Words.size()) {
        if (words > vector->Words.capacity()) Grow_Filled_Dwords_ST(&vector->Words, words, &zero);
        else {
            std::memset(vector->Words.Last, 0, (words - vector->Words.size()) * 4);
            vector->Words.Last = vector->Words.First + words;
        }
    }
    const auto old_bits = vector->Bits;
    if (old_bits == 0) { vector->Bits = count; return index; }
    Bit_Cursor_TQ from, to;
    Bit_Cursor_Advance(vector, &from);
    vector->Bits = old_bits + count;
    const auto* end = static_cast<Bit_Cursor_TQ*>(Bit_Cursor_Advance(vector, &to));
    to = *end;
    const auto word_index = static_cast<std::int64_t>(index) >> 5;
    auto* stop = vector->Words.First + word_index;
    while (from.Word != stop || from.Bit != (index & 31)) {
        if (from.Bit) --from.Bit; else { from.Bit = 31; --from.Word; }
        if (to.Bit) --to.Bit; else { to.Bit = 31; --to.Word; }
        const auto mask = std::uint32_t{1} << (to.Bit & 31);
        if ((*from.Word & (std::uint32_t{1} << (from.Bit & 31))) != 0) *to.Word |= mask;
        else *to.Word &= ~mask;
    }
    return index;
}
REIMPL_REPLACE(0x1403f2b40, leaf::Make_Bit_Gap_TQ);

void Trim_Thread_Text_TQ(void* self) {
    auto* input = static_cast<game_stl::String*>(self);
    auto** blocks = reinterpret_cast<Thread_Text_TQ**>(__readgsqword(0x58));
    auto* thread = blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    if ((thread->Flags & 1) == 0) {
        thread->Text.Pointer = nullptr;
        thread->Flags |= 1;
        thread->Text.Size = 0;
        thread->Text.Capacity = 15;
        reimpl::original<void (*)(void*)>(0x14076a4e0)(reimpl::at<void>(0x1407ecf80));
    }
    auto* temporary = &thread->Text;
    const auto length = static_cast<std::int64_t>(static_cast<std::int32_t>(input->Size));
    temporary->Size = 0;
    const_cast<char*>(temporary->c_str())[0] = 0;
    const auto* first = reinterpret_cast<const unsigned char*>(input->c_str());
    while (*first && ((*first <= 32 && ((0x100002200ull >> (*first & 63)) & 1)) || *first == 10)) ++first;
    if (*first == 0) {
        const auto saved = *temporary;
        *temporary = *input;
        *input = saved;
    }
    auto last = reinterpret_cast<std::uintptr_t>(input->c_str()) + length - 1;
    while (last > reinterpret_cast<std::uintptr_t>(first)) {
        const auto c = *reinterpret_cast<const unsigned char*>(last);
        if (c > 32 || ((0x100002600ull >> (c & 63)) & 1) == 0) break;
        --last;
    }
    Assign_String_TA(temporary, reinterpret_cast<const char*>(first), last + 1 - reinterpret_cast<std::uintptr_t>(first));
    const auto saved = *temporary;
    *temporary = *input;
    *input = saved;
}
REIMPL_REPLACE(0x140200480, leaf::Trim_Thread_Text_TQ);

void* Release_Reservation_TQ(void* self) {
    auto* reservation = static_cast<Reservation_TQ*>(self);
    const bool success = reservation->State == 0;
    if (success) {
        Remove_Reserved_Position_CP(self);
        auto* object = reinterpret_cast<luascript::LuaVar*>(tiny::Get_Qword_Field<0x28>(self));
        if (object && luascript::Is_Kind_Of(object, 0x140a441e0)) {
            auto* task = reinterpret_cast<Task_Force_TQ*>(object);
            ::tiny::Set_Byte_Field<0x98>(task->Plan, reservation->Enabled);
        }
    }
    auto* value = luascript::New_Bool(success);
    if (!value) return nullptr;
    auto* result = luascript::Alloc_Lua_Table();
    // LuaVar slots 4 and 0/1 (type chain and AddRef/Release), shared header.
    luascript::Push(result, value);
    return result;
}
REIMPL_REPLACE(0x1406a11d0, leaf::Release_Reservation_TQ);

void Apply_Render_Options_TQ(void* self, std::uint32_t mode) {
    auto* options = static_cast<Render_Options_TQ*>(self);
    if (!options->Link) return;
    // SceneClass/SimpleSceneClass slot 15: 0x1401cec50 reads only rcx
    // and returns the target pointer; the SceneClass base slot is _purecall.
    using Get = Render_Target_TQ* (*)(void*, std::uint32_t);
    auto* target = reinterpret_cast<Get>(options->VTable[15])(self, mode);
    auto enabled = options->Enabled;
    auto* root = engine::graphics::Scene_Root<Render_Root_TQ*>(target);
    if (root && engine::graphics::Scene_Root<Render_Root_TQ*>(target)->Disabled) enabled = 0;
    target->Enabled = enabled;
    target->Values[0] = options->Values[0];
    target->Values[1] = options->Values[1];
    target->Values[2] = options->Values[2];
    target->Scale = options->Scale;
    target->Mode = options->Mode;
    Apply_Camera_Range_TD(options->Link->Camera);
    // signature from call site 0x140267d4b: rcx=target, edx=computed mode.
    using Apply = void (*)(void*, std::uint32_t);
    reinterpret_cast<Apply>(target->VTable[20])(target, mode == 2 ? 4u : mode == 1 ? 2u : 1u);
    Set_Render_State_28_SQ(0);
}
REIMPL_REPLACE(0x140267c90, leaf::Apply_Render_Options_TQ);
}

#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
namespace {
struct Triple_TQ { std::uint32_t Words[3]; };
static_assert(sizeof(Triple_TQ) == 12);
struct Float_Triple_TQ { float X, Y, Z; };
static_assert(sizeof(Float_Triple_TQ) == 12);
struct Quad_Face_TQ { game_stl::Vector<Triple_TQ> Points; game_stl::Vector<Triple_TQ> Normals; };
static_assert(sizeof(Quad_Face_TQ) == 0x30);
static_assert(offsetof(Quad_Face_TQ, Points) == 0);
static_assert(offsetof(Quad_Face_TQ, Normals) == 0x18);
struct Box_Corners_TQ { std::uint8_t Padding[0x90]; Triple_TQ Corners[8]; };
static_assert(offsetof(Box_Corners_TQ, Corners) == 0x90);
struct Grid_Node_TQ { std::int32_t X, Y; std::uint64_t Unknown; Grid_Node_TQ* Next; };
static_assert(offsetof(Grid_Node_TQ, X) == 0);
static_assert(offsetof(Grid_Node_TQ, Y) == 4);
static_assert(offsetof(Grid_Node_TQ, Next) == 0x10);
struct Path_Owner_TQ {
    std::uint8_t Padding[0x108];
    Float_Triple_TQ Destination;
    std::uint8_t Padding114[0x33];
    std::uint8_t Simplify;
};
static_assert(offsetof(Path_Owner_TQ, Destination) == 0x108);
static_assert(offsetof(Path_Owner_TQ, Simplify) == 0x147);

}
namespace leaf {
void Build_Box_Faces_TQ(void* self, const void* source) {
    engine::graphics::Build_Frustum_Faces(self,source);
}

bool Convert_Grid_Path_TQ(void* self, const void* nodes, void* output) {
    auto* owner = static_cast<Path_Owner_TQ*>(self);
    auto* node = *static_cast<Grid_Node_TQ* const*>(nodes);
    game_stl::Vector<Float_Triple_TQ> points{};
    const float base = engine::modes::Terrain_Grid().Offset_Y * 0.0f;
    auto append = [&](const Float_Triple_TQ* value) {
        if (points.Last == points.End) Insert_Triple_Vector_TB(&points, points.Last, value);
        else { *points.Last = *value; ++points.Last; }
    };
    if (node) {
        do {
            const Float_Triple_TQ value{static_cast<float>(node->X) * engine::modes::Terrain_Grid().Cell_Width + base,
                                       static_cast<float>(node->Y) * engine::modes::Terrain_Grid().Cell_Height + base, 0.0f};
            append(&value);
            node = node->Next;
        } while (node);
        if (points.First != points.Last) {
            const auto& last = points.Last[-1];
            if (last.X != owner->Destination.X || last.Y != owner->Destination.Y || last.Z != owner->Destination.Z) append(&owner->Destination);
        }
    }
    if (points.First != points.Last) {
        auto* first = points.First;
        auto* last = points.Last;
        while (first != --last) {
            const auto temporary = *first;
            *first = *last;
            ++first;
            *last = temporary;
            if (first == last) break;
        }
    }
    reimpl::original<void (*)(void*)>(0x14054e720)(output);
    if (owner->Simplify) Simplify_Path_Points_TH(self, &points, output);
    else {
        auto* records = static_cast<game_stl::Vector<leaf_h::Record52>*>(output);
        for (std::uint32_t i = 0; i < points.size(); ++i) {
            const std::uint32_t zero[3]{};
            // Original local occupies 0x58 bytes before the next stack local.
            struct { leaf_h::Record52 Value; std::uint8_t Tail[0x24]; } local;
            auto* value = leaf_h::Construct_Record52(&local.Value, reinterpret_cast<const std::uint32_t*>(points.First + i), zero);
            if (records->Last == records->End) Insert_Record52_SZ(records, records->Last, value);
            else {
                leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(records->Last), reinterpret_cast<const leaf_h::ToolTipInfo*>(value));
                ++records->Last;
            }
        }
    }
    if (points.First) game_stl::Free_Storage(&points);
    return true;
}
REIMPL_REPLACE(0x1405a0220, leaf::Convert_Grid_Path_TQ);

void Post_Selection_Event_TQ() {
    engine::ui::Clear_Targeting_HUD_Lines(engine::ui::HUD_Field<void,0x0>());
    DynamicVectorClass<void*> objects;
    Copy_Pointer_Vector_BS(&objects, engine::ui::HUD_Field<void,0x40>());
    objects.ActiveCount = 0;
    void* event = game_stl::Game_New(0x248);
    if (event) event = Construct_Select_Event_TA(event);
    Collect_Unique_Object_Ids(event, &objects);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    if (objects.Vector) {
        if (objects.IsAllocated) {
            using Heap = HANDLE (WINAPI*)();
            using Free = BOOL (WINAPI*)(HANDLE, DWORD, LPVOID);
            const auto heap = (*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, objects.Vector);
        } else game_stl::Game_Delete(objects.Vector, 0);
    }
}
REIMPL_REPLACE(0x1400375c0, leaf::Post_Selection_Event_TQ);
}

#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Text_Rows_TQ {
    std::uint8_t Padding[0x18];
    game_stl::Vector<game_stl::WString> Rows;
    std::uint8_t Padding30[0x68];
    std::uint32_t Limit;
};
static_assert(offsetof(Text_Rows_TQ, Rows) == 0x18);
static_assert(offsetof(Text_Rows_TQ, Limit) == 0x98);
struct Multi_List_TQ {
    void* VTable;
    void* Head;
    void* Sentinel;
    std::uint64_t Zero18, Zero20, Zero28;
    std::uint32_t Count, Version;
    std::int32_t Tag;
    std::uint32_t Padding3c;
    void* Tail;
};
static_assert(sizeof(Multi_List_TQ) == 0x48);
static_assert(offsetof(Multi_List_TQ, Head) == 8);
static_assert(offsetof(Multi_List_TQ, Sentinel) == 0x10);
static_assert(offsetof(Multi_List_TQ, Count) == 0x30);
static_assert(offsetof(Multi_List_TQ, Version) == 0x34);
static_assert(offsetof(Multi_List_TQ, Tag) == 0x38);
static_assert(offsetof(Multi_List_TQ, Tail) == 0x40);
struct Fixup_List_TQ { game_stl::Vector<std::uint64_t> Items; void* Owner; };
static_assert(sizeof(Fixup_List_TQ) == 0x20);
static_assert(offsetof(Fixup_List_TQ, Items) == 0);
static_assert(offsetof(Fixup_List_TQ, Owner) == 0x18);
struct Named_Node_TQ { Named_Node_TQ* Next; Named_Node_TQ* Previous; game_stl::String* Text; };
static_assert(offsetof(Named_Node_TQ, Next) == 0);
static_assert(offsetof(Named_Node_TQ, Text) == 0x10);
struct Named_List_TQ {
    Named_Node_TQ* Head;
    std::uint64_t Size;
    std::uint8_t Padding10[0x18];
    HANDLE Mutex;
    const char* Owner;
};
static_assert(offsetof(Named_List_TQ, Head) == 0);
static_assert(offsetof(Named_List_TQ, Size) == 8);
static_assert(offsetof(Named_List_TQ, Mutex) == 0x28);
static_assert(offsetof(Named_List_TQ, Owner) == 0x30);
struct Reward_Name_TQ { std::uint8_t Padding[0x50]; game_stl::String Name; };
static_assert(offsetof(Reward_Name_TQ, Name) == 0x50);
struct Mode_Manager_TQ { std::uint8_t Padding[0x18]; void* Objects; };
static_assert(offsetof(Mode_Manager_TQ, Objects) == 0x18);
#pragma pack(push, 4)
struct UI_Notification_TQ {
    std::int32_t Kind;
    std::uint32_t Padding04;
    game_stl::String Name;
    std::uint8_t Flag;
    std::uint8_t Padding29[3];
    std::uint64_t First;
    std::uint64_t Second;
    std::uint32_t Padding3c;
    game_stl::WString Text;
    std::uint64_t Data[2];
};
#pragma pack(pop)
static_assert(sizeof(UI_Notification_TQ) == 0x70);
static_assert(offsetof(UI_Notification_TQ, Kind) == 0);
static_assert(offsetof(UI_Notification_TQ, Name) == 8);
static_assert(offsetof(UI_Notification_TQ, Flag) == 0x28);
static_assert(offsetof(UI_Notification_TQ, First) == 0x2c);
static_assert(offsetof(UI_Notification_TQ, Second) == 0x34);
static_assert(offsetof(UI_Notification_TQ, Text) == 0x40);
static_assert(offsetof(UI_Notification_TQ, Data) == 0x60);
struct UI_Notify_Owner_TQ {
    std::uint8_t Padding[0x10]; game_stl::String Name;
    std::uint8_t Padding30[0x50]; void** Callbacks;
    std::uint8_t Padding88[0x58]; void* Listener;
    std::uint8_t Pending;
    std::uint8_t Paddinge9[0x127];
    std::uint8_t Texture[0x90];
    std::uint32_t Rect[4];
};
static_assert(offsetof(UI_Notify_Owner_TQ, Name) == 0x10);
static_assert(offsetof(UI_Notify_Owner_TQ, Callbacks) == 0x80);
static_assert(offsetof(UI_Notify_Owner_TQ, Listener) == 0xe0);
static_assert(offsetof(UI_Notify_Owner_TQ, Pending) == 0xe8);
static_assert(offsetof(UI_Notify_Owner_TQ, Texture) == 0x210);
static_assert(offsetof(UI_Notify_Owner_TQ, Rect) == 0x2a0);
}
namespace leaf {
void Advance_Text_Rows_TQ(void* self) {
 engine::console::Advance_Row(self);
}
REIMPL_REPLACE(0x14007e6c0, leaf::Advance_Text_Rows_TQ);

std::uint32_t Load_Build_Task_List_TQ(void* input, void** output) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::int32_t count = 0, index = 0;
    Fixup_List_TQ* fixup = nullptr;
    std::uint32_t success = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id == 5) {
            std::uint64_t identity = 0;
            success &= static_cast<std::uint8_t>(reader->Read(&identity, 8, nullptr));
            foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(fixup->Items.First + index), identity, 0, 0);
            ++index;
        } else if (id == 6) {
            success &= static_cast<std::uint8_t>(reader->Read(&count, 4, nullptr));
            if (!*output) {
                void* list=engine::production::Construct_Task_List(game_stl::Game_New(0x48));
                *output = list;
            } else {
                void* list = *output;
                while (List_Front_Value_Or_Null_LO_Entry(list)) {
                    void* detached[2];
                    Take_First_Membership(list, detached);
                }
            }
            fixup = static_cast<Fixup_List_TQ*>(game_stl::Game_New(0x20));
            if (fixup) *fixup = {};
            fixup->Owner = *output;
            foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x14053b380)), fixup);
            const auto wanted = static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            const auto old = fixup->Items.size();
            if (wanted < old) fixup->Items.Last = fixup->Items.First + wanted;
            else if (wanted > old) {
                if (wanted > fixup->Items.capacity()) Grow_Qwords_Zero_TA(&fixup->Items, wanted);
                else {
                    std::memset(fixup->Items.Last, 0, (wanted - old) * 8);
                    fixup->Items.Last += wanted - old;
                }
            }
        }
        reader->Close_Micro_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14053b140, leaf::Load_Build_Task_List_TQ);

std::uint32_t Contains_Locked_Name_TQ(void* self, const char* text) {
    auto* list = static_cast<Named_List_TQ*>(self);
    game_stl::String name{};
    game_stl::Construct_Empty(&name);
    Assign_String_TA(&name, text, std::strlen(text));
    bool found = false;
    if (list->Size) {
        using Wait = DWORD (WINAPI*)(HANDLE, DWORD);
        if ((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(list->Mutex, 10000) == 0) list->Owner = nullptr;
        else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\n", list->Owner ? list->Owner : "Unknown");
        for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
            if (node->Text && foundation::Compare_Case_Insensitive(node->Text->c_str(), name.c_str()) == 0) { found = true; break; }
        }
        const auto* owner = list->Owner;
        list->Owner = nullptr;
        using Release = BOOL (WINAPI*)(HANDLE);
        if (!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(list->Mutex)) {
            using Error = DWORD (WINAPI*)();
            const auto error = (*reimpl::at<Error>(reimpl::Import::KERNEL32_GetLastError))();
            Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\n", error, "RunDebugBuild", owner);
        }
    }
    game_stl::Tidy(&name);
    return found ? 1u : 0u;
}
REIMPL_REPLACE(0x1402172e0, leaf::Contains_Locked_Name_TQ);

void Force_Hero_Respawn_TQ(void* self) {
    auto* reward = static_cast<Reward_Name_TQ*>(self);
    if (!reward->Name.Size) {
        Story_Log_Printf_NL(reimpl::at<const char>(0x14045f1e5 + 0x4115cb));
        return;
    }
    char buffer[128];
    std::strcpy(buffer, reward->Name.c_str());
    const auto* upper = foundation::Uppercase(buffer);
    game_stl::String temporary{};
    game_stl::Construct_Empty(&temporary);
    Assign_String_TA(&temporary, upper, std::strlen(upper));
    void* type = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), reward->Name.c_str());
    if (!type) Story_Log_Printf_NL(reimpl::at<const char>(0x14045f2b0 + 0x411550), reward->Name.c_str());
    else {
        const float point[3]{};
        auto* manager = *engine::modes::Manager_Field<Mode_Manager_TQ*,0x38>();
        auto* objects = static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(manager->Objects, 3, -1, -1, point, 0.0f, 0x7fffffff, -1));
        for (std::int32_t i = 0; i < objects->ActiveCount; ++i) {
            void* object = objects->Vector[i];
            // signature from call site 0x14045f340: rcx=object, edx=3; r8 is vtable scratch.
            using Resolve = void* (*)(void*, std::uint32_t);
            auto* behavior = (*reinterpret_cast<Resolve* const*>(object))[2](object, 3);
            if (reimpl::original<bool (*)(void*,void*,void*,void*,void*)>(0x1403fa300)(behavior, type, nullptr, nullptr, nullptr)) {
                reimpl::original<void (*)(void*, void*)>(0x1403f8000)(behavior, type);
            }
        }
    }
    game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x14045f1d0, leaf::Force_Hero_Respawn_TQ);

void Clear_Pending_UI_Event_TQ(void* self) {
    auto* owner = static_cast<UI_Notify_Owner_TQ*>(self);
    if (!owner->Pending) return;
    owner->Pending = 0;
    Set_Texture_Pixel_Rect_BQ(owner->Texture, owner->Rect[0], owner->Rect[1], owner->Rect[2], owner->Rect[3]);
    UI_Notification_TQ event{};
    engine::ui::Control_Message_Guard owned(event.Name,event.Text);
    event.Kind = 9;
    Assign_String_TA(&event.Name, owner->Name.c_str(), owner->Name.Size);
    // signature from call site 0x1401e822a: rcx=&event, callback table +0xe8;
    // this is a callback array, not a virtual receiver call.
    engine::ui::Notify_Control(owner->Callbacks,&event);
    if (owner->Listener) {
        // signature from call site 0x1401e8246: rcx=listener, edx=pending byte zero-extended.
        using Notify = void (*)(void*, std::uint32_t);
        (*reinterpret_cast<Notify* const*>(owner->Listener))[10](owner->Listener, owner->Pending);
    }
    event.Kind = -1;
    event.Name.Size = 0;
    const_cast<char*>(event.Name.c_str())[0] = 0;
    event.Flag = 0;
    event.First = event.Second = 0;
    event.Data[0] = event.Data[1] = 0;
    event.Text.Size = 0;
    const_cast<wchar_t*>(event.Text.c_str())[0] = 0;

}
REIMPL_REPLACE(0x1401e8160, leaf::Clear_Pending_UI_Event_TQ);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
namespace {
struct Texture_Rect_TQ {
    void* VTable;
    std::uint8_t Geometry[0x40];
    std::uint32_t Color;
    std::uint32_t Padding4c;
    game_stl::String Name;
    std::uint8_t Flag;
    std::uint8_t Padding71[7];
    void* Reference;
    std::uint32_t Values[4];
};
static_assert(sizeof(Texture_Rect_TQ) == 0x90);
static_assert(offsetof(Texture_Rect_TQ, Color) == 0x48);
static_assert(offsetof(Texture_Rect_TQ, Name) == 0x50);
static_assert(offsetof(Texture_Rect_TQ, Flag) == 0x70);
static_assert(offsetof(Texture_Rect_TQ, Reference) == 0x78);
static_assert(offsetof(Texture_Rect_TQ, Values) == 0x80);
struct UI_Origin_TQ { std::uint8_t Padding[0xb8]; float X, Y; };
static_assert(offsetof(UI_Origin_TQ, X) == 0xb8);
static_assert(offsetof(UI_Origin_TQ, Y) == 0xbc);
struct UI_Texture_Owner_TQ {
    std::uint8_t Padding[0x10]; game_stl::String Name;
    std::uint8_t Padding30[0xc]; std::int32_t PixelWidth, PixelHeight;
    float X, Y, Width, Height;
    std::uint8_t Padding54[0x2c]; UI_Origin_TQ* Parent;
    std::uint8_t Padding88[0x10]; std::uint8_t Selected;
    std::uint8_t Padding99[0xf]; Texture_Rect_TQ Rectangle;
    std::uint8_t Padding138[0xc8]; std::uint32_t Rects[4][4];
};
static_assert(offsetof(UI_Texture_Owner_TQ, Name) == 0x10);
static_assert(offsetof(UI_Texture_Owner_TQ, PixelWidth) == 0x3c);
static_assert(offsetof(UI_Texture_Owner_TQ, PixelHeight) == 0x40);
static_assert(offsetof(UI_Texture_Owner_TQ, X) == 0x44);
static_assert(offsetof(UI_Texture_Owner_TQ, Y) == 0x48);
static_assert(offsetof(UI_Texture_Owner_TQ, Width) == 0x4c);
static_assert(offsetof(UI_Texture_Owner_TQ, Height) == 0x50);
static_assert(offsetof(UI_Texture_Owner_TQ, Parent) == 0x80);
static_assert(offsetof(UI_Texture_Owner_TQ, Selected) == 0x98);
static_assert(offsetof(UI_Texture_Owner_TQ, Rectangle) == 0xa8);
static_assert(offsetof(UI_Texture_Owner_TQ, Rects) == 0x200);
struct Movement_TQ {
    std::uint8_t Padding[0x200]; game_stl::Vector<Record52_TQ> Path;
    std::uint8_t Padding218[0x74]; std::uint8_t Ready;
    std::uint8_t Padding28d[0x1b]; std::int32_t State;
};
static_assert(offsetof(Movement_TQ, Path) == 0x200);
static_assert(offsetof(Movement_TQ, Ready) == 0x28c);
static_assert(offsetof(Movement_TQ, State) == 0x2a8);
struct Unit_Type_TQ {
    std::uint8_t Padding[0x169c]; std::int32_t Priority;
    std::uint8_t Padding16a0[0xd10]; float Speed;
};
static_assert(offsetof(Unit_Type_TQ, Priority) == 0x169c);
static_assert(offsetof(Unit_Type_TQ, Speed) == 0x23b0);
struct Collision_Unit_TQ {
    void** VTable;
    std::uint8_t Padding08[0x7c]; float Angle;
    std::uint8_t Padding88[0x20]; Movement_TQ* Movement;
    std::uint8_t Paddingb0[0x1e8]; Unit_Type_TQ* Type;
};
static_assert(offsetof(Collision_Unit_TQ, VTable) == 0);
static_assert(offsetof(Collision_Unit_TQ, Angle) == 0x84);
static_assert(offsetof(Collision_Unit_TQ, Movement) == 0xa8);
static_assert(offsetof(Collision_Unit_TQ, Type) == 0x298);
struct Collision_Pair_TQ {
    std::uint8_t Padding[0x38]; std::uint32_t Kind;
    std::uint32_t Padding3c; Collision_Unit_TQ** Units;
};
static_assert(offsetof(Collision_Pair_TQ, Kind) == 0x38);
static_assert(offsetof(Collision_Pair_TQ, Units) == 0x40);
struct Bounds_TQ { float Axis[4]; float X, Y, Width, Height; };
static_assert(sizeof(Bounds_TQ) == 0x20);
static_assert(offsetof(Bounds_TQ, X) == 0x10);
static_assert(offsetof(Bounds_TQ, Y) == 0x14);
static_assert(offsetof(Bounds_TQ, Width) == 0x18);
static_assert(offsetof(Bounds_TQ, Height) == 0x1c);
void* Resolve_Movement_TQ(Collision_Unit_TQ* unit) {
    // signature from call sites 0x140687075/08b/31f and 0x140684915:
    // rcx=unit, edx=1; the other volatile registers are scratch or undefined.
    return reinterpret_cast<void* (*)(void*,std::uint32_t)>(unit->VTable[2])(unit, 1);
}
}
namespace leaf {
void Refresh_UI_Texture_TQ(void* self) {engine::ui::Rebuild_Radio(self);}
REIMPL_REPLACE(0x1401f14a0, leaf::Refresh_UI_Texture_TQ);

bool Endpoint_Overlaps_Unit_TQ(void*, void* first, void* second) {
    auto* unit = static_cast<Collision_Unit_TQ*>(first);
    if (!first || !second || !unit->Movement) return false;
    auto* movement = unit->Movement;
    const auto count = static_cast<std::int32_t>(movement->Path.size());
    if (!count) return false;
    auto* endpoint = static_cast<float*>(Get_Entry_Clamped(&movement->Path, static_cast<std::uint32_t>(count-1)));
    auto* ticket = collision::Collision_Last_Ticket(movement);
    if (!ticket || !movement->Ready) return false;
    float line[4];
    behaviors::Locomotor_Path_Bisector(ticket,line,unit);
    const float dot=line[2]*(endpoint[0]-line[0])+line[3]*(endpoint[1]-line[1]);
    if (-0.1f > dot) return false; // unordered comparison continues, as COMISS/JA does.
    game_stl::Vector<void*> candidates{};
    const float query[4] = {endpoint[0]-80.0f,endpoint[1]-80.0f,160.0f,160.0f};
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x14068485e: only rcx=manager is defined.
    using Query = void* (*)(void*);
    void* system=(*reinterpret_cast<Query* const*>(manager))[71](manager);
    bool result=false;
    if (system) system=::leaf::Find_Element_By_Key_Int_20_Entry(system,0x10);
    if (system) {
        reimpl::original<void (*)(void*,const float*,void*)>(0x1405d7a00)(system,query,&candidates);
        Append_Pointer_TQ(&candidates,second);
        Bounds_TQ bounds;
        Construct_Rotated_Bounds_KR(unit,&bounds);
        bounds.X=endpoint[0]; bounds.Y=endpoint[1];
        const float extent=bounds.Width>bounds.Height ? bounds.Width : bounds.Height;
        bounds.Width=extent; bounds.Height=extent;
        for(std::uint32_t i=0;i<candidates.size();++i) {
            auto* other=static_cast<Collision_Unit_TQ*>(candidates.First[i]);
            if (!other) continue;
            void* behavior=Resolve_Movement_TQ(other);
            if (!behavior) continue;
            // signature from call sites 0x140684926/936: rcx=behavior only, AL tested.
            using Predicate=bool (*)(void*);
            auto* slots=*reinterpret_cast<Predicate* const*>(behavior);
            if (slots[53](behavior)) continue;
            slots=*reinterpret_cast<Predicate* const*>(behavior);
            if (slots[54](behavior)) continue;
            struct { Bounds_TQ Value; std::uint8_t Tail[8]; } otherBounds;
            Construct_Rotated_Bounds_KR(other,&otherBounds);
            if (reimpl::original<bool (*)(const void*,const void*)>(0x14020d690)(&otherBounds,&bounds)) { result=true; break; }
        }
    }
    if (candidates.First) game_stl::Free_Storage(&candidates);
    return result;
}
REIMPL_REPLACE(0x140684710, leaf::Endpoint_Overlaps_Unit_TQ);

void* Choose_Collision_Yield_Unit_TQ(void* self) {
    auto* pair=static_cast<Collision_Pair_TQ*>(self);
    const auto firstPriority=pair->Units[0]->Type->Priority;
    const auto secondPriority=pair->Units[1]->Type->Priority;
    void* firstBehavior=Resolve_Movement_TQ(pair->Units[0]);
    void* secondBehavior=Resolve_Movement_TQ(pair->Units[1]);
    if (!firstPriority || !firstBehavior) return pair->Units[1];
    if (!secondPriority || !secondBehavior) return pair->Units[0];
    if (pair->Units[0]->Movement->State==3) return pair->Units[1];
    if (pair->Units[1]->Movement->State==3) return pair->Units[0];
    const bool firstDisabled=pair->Units[0]->Type->Speed<=0.0f && (GameObject_Can_Move_OT(pair->Units[0]) || GameObjectClass_Is_Locomotor_State24_OI(pair->Units[0]));
    const bool secondDisabled=pair->Units[1]->Type->Speed<=0.0f && (GameObject_Can_Move_OT(pair->Units[1]) || GameObjectClass_Is_Locomotor_State24_OI(pair->Units[1]));
    if(firstDisabled) return secondDisabled ? nullptr : pair->Units[1];
    if(secondDisabled) return pair->Units[0];
    const bool firstAttached=Find_Attached_Target_BQ(pair->Units[0],nullptr)!=nullptr;
    const bool secondAttached=Find_Attached_Target_BQ(pair->Units[1],nullptr)!=nullptr;
    if(firstAttached && !secondAttached) return pair->Units[1];
    if(!firstAttached && secondAttached) return pair->Units[0];
    if(firstPriority==5 && secondPriority==5 && firstAttached && secondAttached) return nullptr;
    game_stl::Vector<std::uint64_t> candidates{};
    auto insert=[&](void* position, Collision_Unit_TQ** source){ Insert_Qword_Vector_TB(&candidates,position,reinterpret_cast<const std::uint64_t*>(source)); };
    auto* localEnd=candidates.Last;
    if(firstPriority<secondPriority && secondPriority==9) { insert(nullptr,pair->Units); localEnd=candidates.Last; }
    else if(firstPriority>secondPriority && firstPriority==9) { insert(nullptr,pair->Units+1); localEnd=candidates.Last; }
    else {
        float unused[2], headingFirst[4],headingSecond[4];
        Degrees_To_Cos_Sin_LB_Entry(&pair->Units[0]->Angle,unused);
        Degrees_To_Cos_Sin_LB_Entry(&pair->Units[1]->Angle,unused);
        Get_Collision_Facing_LA(self,headingFirst,pair->Units[0]);
        Get_Collision_Facing_LA(self,headingSecond,pair->Units[1]);
        const float firstTime=Estimate_Collision_Clearance_Time_LB(self,pair->Units[0],pair->Units[1],headingFirst);
        const float secondTime=Estimate_Collision_Clearance_Time_LB(self,pair->Units[1],pair->Units[0],headingSecond);
        const bool secondFirst=!(secondTime>firstTime); // JBE also takes unordered.
        insert(nullptr,pair->Units+(secondFirst?1:0));
        auto** remaining=pair->Units+(secondFirst?0:1);
        if(candidates.Last==candidates.End) { insert(candidates.Last,remaining); localEnd=candidates.Last; }
        else { *candidates.Last=reinterpret_cast<std::uintptr_t>(*remaining); localEnd=candidates.Last+1; }
        // Original fast second append advances only a local end, not vector.Last.
    }
    void* result=nullptr;
    const auto count=localEnd-candidates.First;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
        auto* unit=reinterpret_cast<Collision_Unit_TQ*>(candidates.First[i]);
        auto* behavior=Resolve_Movement_TQ(unit);
        if(!behavior) continue;
        // signature from call site 0x140687330: rcx=behavior, edx=pair kind; r8=vtable scratch.
        using Accept=bool (*)(void*,std::uint32_t);
        if((*reinterpret_cast<Accept* const*>(behavior))[45](behavior,pair->Kind)) { result=unit; break; }
    }
    if(candidates.First) game_stl::Free_Storage(&candidates);
    return result;
}
REIMPL_REPLACE(0x140687010, leaf::Choose_Collision_Yield_Unit_TQ);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
namespace {
game_stl::String Literal_Name_TQ(std::uintptr_t address,std::uint64_t size,std::uint64_t capacity) {
    game_stl::String name{};
    name.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));
    std::memcpy(name.Pointer,reimpl::at<char>(address),size);
    name.Pointer[size]=0; name.Size=size; name.Capacity=capacity;
    return name;
}
struct Sound_Samples_TQ { std::uint8_t Padding[0x58]; game_stl::Vector<game_stl::String> Samples; };
static_assert(offsetof(Sound_Samples_TQ,Samples)==0x58);
}
namespace leaf {
void Populate_Profile_Statistics_TQ(std::int32_t dialog) {
    if(dialog==-1) dialog=engine::ui::Current_UI_Dialog();
    game_stl::WString profile{};
    Copy_Construct_WString(&profile,player_profile::Field<game_stl::WString>(&PlayerProfileClass::Name));
    auto name=Literal_Name_TQ(0x140817f28,0x15,0x1f);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&name),&profile);
    game_stl::Tidy(&name);
    game_stl::WString labels{}; labels.Capacity=7;
    const std::uintptr_t labelAddresses[]={0x140100ae0+0x717460,0x140100b18+0x717448,0x140100b44+0x71743c,0x140100b70+0x717430,0x140100b9c+0x717424,0x140100bc8+0x717420,0x140100bf4+0x71741c,0x140100c20+0x717420,0x140100c4c+0x717414};
    const std::uint64_t labelLengths[]={14,14,12,14,16,19,20,13,13};
    for(unsigned i=0;i<9;++i) {
        Append_WString_ST(&labels,reimpl::at<wchar_t>(labelAddresses[i]),labelLengths[i]);
        Append_WString_ST(&labels,reimpl::at<wchar_t>(0x140817dac),1);
    }
    game_stl::WString values{}; values.Capacity=7;
    const std::uintptr_t valueAddresses[]={0x14081807c,0x140818080,0x140818088,0x14081807c,0x140818090,0x140818098,0x14081809c,0x1408180a0,0x1408180a8};
    const std::uint64_t valueLengths[]={1,2,2,1,2,1,1,2,10};
    for(unsigned i=0;i<9;++i) {
        Append_WString_ST(&values,reimpl::at<wchar_t>(valueAddresses[i]),valueLengths[i]);
        Append_WString_ST(&values,reimpl::at<wchar_t>(0x140817dac),1);
    }
    name=Literal_Name_TQ(0x1408180c0,0x20,0x2f);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&name),&labels);
    game_stl::Tidy(&name);
    name=Literal_Name_TQ(0x1408180e8,0x21,0x2f);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&name),&values);
    game_stl::Tidy(&name); game_stl::Tidy(&values); game_stl::Tidy(&labels); game_stl::Tidy(&profile);
}
REIMPL_REPLACE(0x140100970,leaf::Populate_Profile_Statistics_TQ);
void Populate_Sound_Samples_TQ() {
    auto name=Literal_Name_TQ(0x140816de0,0x10,0x1f);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),&name,0);
    game_stl::Tidy(&name);
    const auto index=*reimpl::at<std::int32_t>(0x140a11c8c);
    if(index>=0) {
        auto* sound=static_cast<Sound_Samples_TQ*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),index));
        if(sound) {
            const auto count=static_cast<std::int32_t>(sound->Samples.size());
            for(std::int32_t i=0;i<count;++i) {
                const char* text=sound->Samples.First[i].c_str();
                if(!text) continue;
                game_stl::String narrow{}; narrow.Capacity=15;
                Assign_String_TA(&narrow,text,std::strlen(text));
                game_stl::WString wide;
                Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
                game_stl::Tidy(&narrow);
                name=Literal_Name_TQ(0x140816de0,0x10,0x1f);
                void* first=engine::graphics::Palette_Color(1);
                void* second=engine::graphics::Palette_Color(1);
                Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),reinterpret_cast<const std::string*>(&name),&wide,static_cast<std::uint32_t>(i),second,first,0,0,0,0);
                game_stl::Tidy(&name); game_stl::Tidy(&wide);
            }
        }
    }
    name=Literal_Name_TQ(0x140816de0,0x10,0x1f);
    engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),&name);
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400e7f40,leaf::Populate_Sound_Samples_TQ);
}

namespace {
struct Text_Wrap_Context_TQ { std::uint8_t Padding[0x1008]; float Width; };
static_assert(offsetof(Text_Wrap_Context_TQ,Width)==0x1008);
void Append_Wide_Copy_TQ(game_stl::Vector<game_stl::WString>* output,const game_stl::WString* value) {
    if(output->Last==output->End) leaf::Insert_Wide_String_TC(output,output->Last,value);
    else { leaf::Copy_Construct_WString(output->Last,value); ++output->Last; }
}
}
namespace leaf {
void Wrap_Wide_Text_TQ(void* self,const void* source,void* destination,std::uint32_t width) {
    if(static_cast<Text_Wrap_Context_TQ*>(self)->Width==800.0f)
        width=static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(static_cast<std::uint64_t>(width))*0.95f));
    auto* output=static_cast<game_stl::Vector<game_stl::WString>*>(destination);
    auto* oldEnd=output->Last;
    for(auto* item=output->First;item!=oldEnd;++item) game_stl::Tidy(item);
    output->Last=output->First;
    const auto* input=static_cast<const game_stl::WString*>(source);
    if(!input->Size) return;
    if(input->Size<width) { Append_Wide_Copy_TQ(output,input); return; }
    const auto size=static_cast<std::uint32_t>(input->Size);
    if(size>1024) return;
    auto* scratch=engine::ui::Wrapped_Text_Scratch();
    const auto length=static_cast<std::int32_t>(size);
    if(length>0) std::memmove(scratch,input->c_str(),static_cast<std::uint64_t>(length)*2);
    wchar_t line[1025];
    std::int64_t cursor=0;
    do {
        std::int64_t used=0,lastSpace=-1,lastSpaceCursor=-1;
        for(;;) {
            if(cursor==length) return;
            line[used]=scratch[cursor]; line[used+1]=0;
            game_stl::WString measured{}; measured.Capacity=7;
            Assign_Wide_Text_TC(&measured,line,std::wcslen(line));
            if(static_cast<std::uint32_t>(measured.Size)>=width) {
                if(lastSpace<0) line[used]=0;
                else { line[lastSpace]=0; cursor=lastSpaceCursor+1; }
                game_stl::WString part{}; part.Capacity=7;
                Assign_Wide_Text_TC(&part,line,std::wcslen(line));
                Append_Wide_Copy_TQ(output,&part);
                game_stl::Tidy(&part); game_stl::Tidy(&measured);
                break;
            }
            if(line[used]==L' ') { lastSpace=used; lastSpaceCursor=cursor; }
            ++used; ++cursor;
            if(cursor==length) {
                game_stl::WString part{}; part.Capacity=7;
                Assign_Wide_Text_TC(&part,line,std::wcslen(line));
                Append_Wide_Copy_TQ(output,&part);
                game_stl::Tidy(&part); game_stl::Tidy(&measured); return;
            }
            game_stl::Tidy(&measured);
        }
    } while(cursor<length);
}
REIMPL_REPLACE(0x1402e4cc0,leaf::Wrap_Wide_Text_TQ);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
namespace {
// TheShipNamesManagerClass::NameListStruct, RTTI vtable 0x140879950.
struct Ship_Name_List_TQ {
    void* Vtable; std::uint32_t References; std::uint32_t Padding;
    game_stl::String Filename;
    game_stl::Vector<game_stl::WString> Names;
    std::uint64_t Cursor;
};
static_assert(offsetof(Ship_Name_List_TQ,References)==8);
static_assert(offsetof(Ship_Name_List_TQ,Filename)==0x10);
static_assert(offsetof(Ship_Name_List_TQ,Names)==0x30);
static_assert(offsetof(Ship_Name_List_TQ,Cursor)==0x48);
static_assert(sizeof(Ship_Name_List_TQ)==0x50);
struct Ship_Name_Node_TQ { Ship_Name_Node_TQ* Next; Ship_Name_Node_TQ* Prev; std::uint64_t Key; Ship_Name_List_TQ* Value; };
static_assert(offsetof(Ship_Name_Node_TQ,Value)==0x18);
struct Ship_Name_Manager_TQ {
    std::uint8_t Padding[8]; std::uint64_t HashPrefix;
    Ship_Name_Node_TQ* Head; std::uint8_t HashRest[0x48]; std::uint8_t Loaded;
};
static_assert(offsetof(Ship_Name_Manager_TQ,HashPrefix)==8);
static_assert(offsetof(Ship_Name_Manager_TQ,Head)==0x10);
static_assert(offsetof(Ship_Name_Manager_TQ,Loaded)==0x60);
struct Ship_Name_Source_TQ { std::uint64_t Prefix; std::uint64_t Key; game_stl::String Filename; };
static_assert(offsetof(Ship_Name_Source_TQ,Key)==8);
static_assert(offsetof(Ship_Name_Source_TQ,Filename)==0x10);
void Set_Ship_Name_List_TQ(Ship_Name_Node_TQ* node,Ship_Name_List_TQ* value,Ship_Name_Node_TQ* sourceNode=nullptr) {
    if(node->Value==value) return;
    // signature from call sites 0x1404e6c27/dd5: rcx=old reference; slot 1, no other arguments defined.
    using Ref=void (*)(void*);
    if(node->Value) {
        auto* old=node->Value;
        (*reinterpret_cast<Ref* const*>(old))[1](old);
        if(sourceNode) value=sourceNode->Value;
    }
    node->Value=value;
    // signature from call sites 0x1404e6c3e/de7: rcx=new reference; slot 0, no other arguments defined.
    if(value) (*reinterpret_cast<Ref* const*>(value))[0](value);
}
}
namespace leaf {
bool Load_Ship_Name_Lists_TQ(void* self) {
    return ::players::ship_names::Load_External_Names(self);
}
REIMPL_REPLACE(0x1404e6b20,leaf::Load_Ship_Name_Lists_TQ);
}

#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
#pragma pack(push,4)
struct Player_Vector_TQ { void* Vtable; void* Data; std::uint64_t CountAndCapacity; };
struct Player_List_TQ { game_stl::ListNode* Head; std::uint64_t Size; };
// PlayerClass, vtables 0x14085ae10/20. Fields from constructor 0x14027e4a0.
struct Player_Construction_TQ {
    void* Vtable;
    std::uint8_t Padding8[0x10];
    void* SecondaryVtable;
    std::uint32_t ReferenceCount;
    std::uint8_t Padding24[0x4];
    game_stl::WString Name;
    std::int64_t PlayerId;
    std::int64_t NetworkId;
    std::uint8_t Identity[8];
    std::uint16_t EnabledFlags;
    std::uint8_t Padding62[0x6];
    void* Faction;
    std::uint32_t State;
    float Rating;
    std::uint64_t Credits;
    std::uint64_t Income;
    std::uint32_t Difficulty;
    std::uint8_t Padding8c[0x4];
    Player_Vector_TQ IntegerVectors[10];
    std::uint16_t BuildFlags;
    std::uint8_t BuildPending;
    std::uint8_t Padding183[0x1];
    std::uint8_t BuildDisabled;
    std::uint8_t Padding185[0x3];
    void* BuildContext;
    Player_Vector_TQ History;
    Player_Vector_TQ TypeVectors[3];
    std::uint8_t ResourceData[2][0x40];
    Player_List_TQ HistoryList;
    std::uint64_t HistoryState;
    std::uint16_t HistoryFlags;
    std::uint8_t Padding28a[0x6];
    Player_Vector_TQ ObjectVectors[4];
    void* ObjectContext;
    std::uint8_t Padding2f8[0x8];
    Player_Vector_TQ ObjectRanges[2];
    Player_Vector_TQ IntegerRange;
    Player_Vector_TQ ObjectRange;
    void* ObjectRangeContext;
    std::uint32_t ObjectRangeState;
    std::uint8_t Padding36c[0x4];
    std::uint32_t* Relationships;
    std::uint8_t ListenerData[0x18];
    std::uint8_t ListenerEnabled;
    std::uint8_t Padding391[0x3];
    std::int64_t TargetId;
    std::uint8_t TargetEnabled;
    std::uint8_t Padding39d[0x3];
    void* Target;
    std::int64_t OwnerId;
    std::uint8_t OwnerEnabled;
    std::uint8_t Padding3b1[0x3];
    std::uint64_t OwnerData;
    std::uint32_t OwnerCount;
    std::uint8_t OwnerPending;
    std::uint8_t Padding3c1[0x7];
    std::uint64_t Statistics[3];
    std::uint32_t Delays[3];
    std::uint64_t Elapsed;
    std::uint32_t TimerState;
    std::uint16_t TimerFlags;
    std::uint8_t TimerEnabled;
    std::uint8_t Padding3fb[0x1];
    std::uint32_t TimerCount;
    std::uint8_t Active;
    std::uint8_t Padding401[0x3];
    std::uint32_t ActiveState;
    std::uint8_t ActivePending;
    std::uint8_t Padding409[0x7];
    Player_List_TQ MarketList;
    std::uint32_t MarketCount;
    std::uint8_t Padding424[0x4];
    void* MarketContext;
    Player_Vector_TQ MarketItems;
    std::uint16_t MarketFlags;
    std::uint8_t Padding44a[0x2];
    std::uint64_t MarketData;
    std::uint32_t MarketState;
    std::uint64_t MarketCounters[4];
    std::int32_t MarketId;
    std::uint64_t MarketTarget;
    std::int32_t MarketTargetId;
    std::uint8_t MarketPending;
};
#pragma pack(pop)
static_assert(offsetof(Player_Construction_TQ,Vtable)==0x0);
static_assert(offsetof(Player_Construction_TQ,SecondaryVtable)==0x18);
static_assert(offsetof(Player_Construction_TQ,ReferenceCount)==0x20);
static_assert(offsetof(Player_Construction_TQ,Name)==0x28);
static_assert(offsetof(Player_Construction_TQ,PlayerId)==0x48);
static_assert(offsetof(Player_Construction_TQ,NetworkId)==0x50);
static_assert(offsetof(Player_Construction_TQ,Identity)==0x58);
static_assert(offsetof(Player_Construction_TQ,EnabledFlags)==0x60);
static_assert(offsetof(Player_Construction_TQ,Faction)==0x68);
static_assert(offsetof(Player_Construction_TQ,State)==0x70);
static_assert(offsetof(Player_Construction_TQ,Rating)==0x74);
static_assert(offsetof(Player_Construction_TQ,Credits)==0x78);
static_assert(offsetof(Player_Construction_TQ,Income)==0x80);
static_assert(offsetof(Player_Construction_TQ,Difficulty)==0x88);
static_assert(offsetof(Player_Construction_TQ,IntegerVectors)==0x90);
static_assert(offsetof(Player_Construction_TQ,BuildFlags)==0x180);
static_assert(offsetof(Player_Construction_TQ,BuildPending)==0x182);
static_assert(offsetof(Player_Construction_TQ,BuildDisabled)==0x184);
static_assert(offsetof(Player_Construction_TQ,BuildContext)==0x188);
static_assert(offsetof(Player_Construction_TQ,History)==0x190);
static_assert(offsetof(Player_Construction_TQ,TypeVectors)==0x1a8);
static_assert(offsetof(Player_Construction_TQ,ResourceData)==0x1f0);
static_assert(offsetof(Player_Construction_TQ,HistoryList)==0x270);
static_assert(offsetof(Player_Construction_TQ,HistoryState)==0x280);
static_assert(offsetof(Player_Construction_TQ,HistoryFlags)==0x288);
static_assert(offsetof(Player_Construction_TQ,ObjectVectors)==0x290);
static_assert(offsetof(Player_Construction_TQ,ObjectContext)==0x2f0);
static_assert(offsetof(Player_Construction_TQ,ObjectRanges)==0x300);
static_assert(offsetof(Player_Construction_TQ,IntegerRange)==0x330);
static_assert(offsetof(Player_Construction_TQ,ObjectRange)==0x348);
static_assert(offsetof(Player_Construction_TQ,ObjectRangeContext)==0x360);
static_assert(offsetof(Player_Construction_TQ,ObjectRangeState)==0x368);
static_assert(offsetof(Player_Construction_TQ,Relationships)==0x370);
static_assert(offsetof(Player_Construction_TQ,ListenerData)==0x378);
static_assert(offsetof(Player_Construction_TQ,ListenerEnabled)==0x390);
static_assert(offsetof(Player_Construction_TQ,TargetId)==0x394);
static_assert(offsetof(Player_Construction_TQ,TargetEnabled)==0x39c);
static_assert(offsetof(Player_Construction_TQ,Target)==0x3a0);
static_assert(offsetof(Player_Construction_TQ,OwnerId)==0x3a8);
static_assert(offsetof(Player_Construction_TQ,OwnerEnabled)==0x3b0);
static_assert(offsetof(Player_Construction_TQ,OwnerData)==0x3b4);
static_assert(offsetof(Player_Construction_TQ,OwnerCount)==0x3bc);
static_assert(offsetof(Player_Construction_TQ,OwnerPending)==0x3c0);
static_assert(offsetof(Player_Construction_TQ,Statistics)==0x3c8);
static_assert(offsetof(Player_Construction_TQ,Delays)==0x3e0);
static_assert(offsetof(Player_Construction_TQ,Elapsed)==0x3ec);
static_assert(offsetof(Player_Construction_TQ,TimerState)==0x3f4);
static_assert(offsetof(Player_Construction_TQ,TimerFlags)==0x3f8);
static_assert(offsetof(Player_Construction_TQ,TimerEnabled)==0x3fa);
static_assert(offsetof(Player_Construction_TQ,TimerCount)==0x3fc);
static_assert(offsetof(Player_Construction_TQ,Active)==0x400);
static_assert(offsetof(Player_Construction_TQ,ActiveState)==0x404);
static_assert(offsetof(Player_Construction_TQ,ActivePending)==0x408);
static_assert(offsetof(Player_Construction_TQ,MarketList)==0x410);
static_assert(offsetof(Player_Construction_TQ,MarketCount)==0x420);
static_assert(offsetof(Player_Construction_TQ,MarketContext)==0x428);
static_assert(offsetof(Player_Construction_TQ,MarketItems)==0x430);
static_assert(offsetof(Player_Construction_TQ,MarketFlags)==0x448);
static_assert(offsetof(Player_Construction_TQ,MarketData)==0x44c);
static_assert(offsetof(Player_Construction_TQ,MarketState)==0x454);
static_assert(offsetof(Player_Construction_TQ,MarketCounters)==0x458);
static_assert(offsetof(Player_Construction_TQ,MarketId)==0x478);
static_assert(offsetof(Player_Construction_TQ,MarketTarget)==0x47c);
static_assert(offsetof(Player_Construction_TQ,MarketTargetId)==0x484);
static_assert(offsetof(Player_Construction_TQ,MarketPending)==0x488);

void Initialize_Player_Vector_TQ(Player_Vector_TQ* value,std::uintptr_t vtable) {
    engine::players::Install_Player_Vector(value,vtable); value->Data=nullptr; value->CountAndCapacity=0;
}
void Initialize_Player_List_TQ(Player_List_TQ* value) {
    value->Head=nullptr; value->Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x40));
    head->Next=head; head->Prev=head; value->Head=head;
}
}
namespace leaf {
void* Construct_Player_TQ(void* self) {
    auto* p=static_cast<Player_Construction_TQ*>(self);
    game::Construct_Signal_Generator(self);
    engine::players::Install_Player_Tables(p);
    p->ReferenceCount=0; p->Name.Pointer=nullptr; p->Name.Size=0; p->Name.Capacity=7;
    unsigned maps=0,lists=0;
    try {
    p->PlayerId=-1; p->NetworkId=-1;
    leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(p->Identity),0,0);
    // Semantic field names remain provisional;retain the recovered byte widths.
    p->EnabledFlags=0x101; p->Faction=nullptr; p->State=0; p->Rating=-1.0f;
    p->Credits=0; p->Income=0; p->Difficulty=5;
    for(auto& v:p->IntegerVectors) Initialize_Player_Vector_TQ(&v,0x1407ff900);
    p->BuildFlags=0x101; p->BuildPending=0; p->BuildDisabled=0; p->BuildContext=nullptr;
    Initialize_Player_Vector_TQ(&p->History,0x14085adf0);
    for(auto& v:p->TypeVectors) Initialize_Player_Vector_TQ(&v,0x1408159d8);
    engine::lua::Initialize_Member_Map(p->ResourceData[0]);++maps;
    engine::lua::Initialize_Member_Map(p->ResourceData[1]);++maps;
    Initialize_Player_List_TQ(&p->HistoryList);++lists;
    p->HistoryState=0; p->HistoryFlags=0;
    for(auto& v:p->ObjectVectors) Initialize_Player_Vector_TQ(&v,0x1408159d8);
    p->ObjectContext=nullptr;
    for(auto& v:p->ObjectRanges) { engine::players::Install_Player_Vector(&v,0x1408159d8); v.Data=nullptr; v.CountAndCapacity=0x8000000000000000ULL; }
    Initialize_Player_Vector_TQ(&p->IntegerRange,0x1407ff900);
    Initialize_Player_Vector_TQ(&p->ObjectRange,0x1408159d8);
    p->ObjectRangeContext=nullptr; p->ObjectRangeState=0;
    std::memset(p->ListenerData,0,sizeof p->ListenerData);
    p->ListenerEnabled=0; p->TargetId=-1; p->TargetEnabled=1;
    p->Target=nullptr; p->OwnerId=-1; p->OwnerEnabled=0; p->OwnerData=0; p->OwnerCount=1; p->OwnerPending=0;
    for(auto& v:p->Statistics) v=0;
    p->TimerCount=0; p->Active=1; p->ActiveState=0; p->ActivePending=0;
    Initialize_Player_List_TQ(&p->MarketList);++lists;
    p->MarketCount=0;
    Initialize_Player_Vector_TQ(&p->MarketItems,0x14085ae00);
    p->MarketFlags=0; p->MarketData=0; p->MarketState=0;
    p->MarketId=-1; p->MarketTarget=0; p->MarketTargetId=-1; p->MarketPending=0; p->MarketContext=nullptr;
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(::players::kPlayerCapacity));
    const auto bytes=count>UINT64_MAX/4 ? UINT64_MAX : count*4;
    p->Relationships=static_cast<std::uint32_t*>(foundation::Allocate(bytes));
    for(std::int32_t i=0;i<::players::kPlayerCapacity;++i) p->Relationships[static_cast<std::uint32_t>(i)]=2;
    p->TimerFlags=0x101; p->Delays[0]=90; p->Elapsed=0; p->Delays[1]=90; p->TimerEnabled=1; p->Delays[2]=90; p->TimerState=0;
    for(auto& v:p->MarketCounters) v=0;
    return p;
    }catch(...){
        if(lists==2)foundation::Deallocate_Sized(p->MarketList.Head,0x40);
        if(lists)foundation::Deallocate_Sized(p->HistoryList.Head,0x40);
        while(maps)engine::players::Destroy_Player_Map(p->ResourceData[--maps]);
        game_stl::Tidy(&p->Name);game::Destroy_Signal_Generator(p);throw;
    }
}
REIMPL_REPLACE(0x14027e4a0,leaf::Construct_Player_TQ);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include <cmath>
namespace {
struct Location_Type_TQ { std::uint8_t Padding[0x15]; std::uint8_t Special; std::uint8_t Padding16[0x1d56]; float Radius; };
static_assert(offsetof(Location_Type_TQ,Special)==0x15);
static_assert(offsetof(Location_Type_TQ,Radius)==0x1d6c);
struct Location_Unit_TQ {
    std::uint8_t Padding[0x58]; std::int32_t Player;
    std::uint8_t Padding5c[0x1c]; float Position[3];
    std::uint8_t Padding84[0x214]; Location_Type_TQ* Type;
};
static_assert(offsetof(Location_Unit_TQ,Player)==0x58);
static_assert(offsetof(Location_Unit_TQ,Position)==0x78);
static_assert(offsetof(Location_Unit_TQ,Type)==0x298);
struct Location_Manager_TQ { void** Vtable; std::uint8_t Padding[0x10]; void* Filter; };
static_assert(offsetof(Location_Manager_TQ,Filter)==0x18);
struct Location_Query_TQ { void* Vtable; Location_Unit_TQ** Data; std::int32_t Count; };
static_assert(offsetof(Location_Query_TQ,Data)==8);
static_assert(offsetof(Location_Query_TQ,Count)==0x10);
struct Location_Point_TQ { float Values[3]; };
static_assert(sizeof(Location_Point_TQ)==12);
}
namespace leaf {
float* Choose_Unit_Location_TQ(void*,float* output,void* object) {
    auto* unit=static_cast<Location_Unit_TQ*>(object);
    const auto player=unit->Player;
    const auto special=unit->Type->Special;
    auto manager=[] { return *engine::modes::Manager_Field<Location_Manager_TQ*,0x38>(); };
    float bounds[6];
    // signature from call site 0x140627d9b: rcx=manager, rdx=24-byte bounds, r8=entry object remains defined.
    using Bounds=void (*)(void*,float*,void*);
    reinterpret_cast<Bounds>(manager()->Vtable[63])(manager(),bounds,object);
    bool allZero=true;
    for(float v:bounds) if(v!=0.0f) allZero=false;
    auto choice=[&](const char* route,const void* candidate=nullptr) {
        engine::application::Observe_Hunt_Choice(object,route,candidate,output);
        return output;
    };
    if(allZero) { std::memcpy(output,unit->Position,12); return choice("stationary"); }
    // signature from call site 0x140627ee0: rcx=manager; xmm1/xmm2
    // contain the computed zero extents, xmm3 the loaded comparison scale; RAX is a pointer.
    using Camera=void* (*)(void*,float,float,float);
    void* camera=reinterpret_cast<Camera>(manager()->Vtable[61])(manager(),0.0f,0.0f,(0x1p-1f));
    if(camera) {
        float originalBounds[6],cameraBounds[6];
        if(Get_Camera_Bounds(camera,originalBounds,cameraBounds)) std::memcpy(bounds,cameraBounds,24);
    }
    float left=bounds[0]-bounds[3],bottom=bounds[1]-bounds[4];
    float right=bounds[3]+bounds[0],top=bounds[4]+bounds[1];
    auto* random=engine::simulation::Random_State_Field<std::uint32_t>();
    const float roll=foundation::random_range(random,0.0f,1.0f);
    // Hunt parameters at 0x140a442d8..e4, in original binary32 order.
    constexpr float maxDistance=1000.0f,minDistance=500.0f,divisions=100.0f,gridChance=0.5f;
    if(!special && roll>1.0f-gridChance) {
        game_stl::Vector<Location_Point_TQ> points{};
        Location_Point_TQ point; std::memcpy(point.Values,unit->Position,12);
        const float dx=(right-left)/divisions;
        const float dy=(top-bottom)/divisions;
        float startX=left,startY=bottom;
        for(std::int32_t i=0;static_cast<float>(i)<divisions-1.0f;++i) {
            point.Values[0]=foundation::random_range(random,startX,startX+dx);
            point.Values[1]=foundation::random_range(random,startY,startY+dy);
            if(GameModeClass_Grid_Point_OJ(manager(),player,point.Values,0)) {
                if(points.Last==points.End) Insert_Triple_Vector_TB(&points,points.Last,&point);
                else *points.Last++=point;
            }
            startX+=dx; startY+=dy;
        }
        const auto count=static_cast<std::int32_t>(points.size());
        if(count) {
            const auto index=foundation::random_integer(random,0,count-1);
            std::memcpy(output,points.First[index].Values,12);
            if(points.First) game_stl::Free_Storage(&points);
            return choice("grid");
        }
        if(points.First) game_stl::Free_Storage(&points);
    }
    const float origin[3]={0,0,0};
    auto* query=static_cast<Location_Query_TQ*>(Filter_Objects_KX(manager()->Filter,1,-1,unit->Player,origin,0.0f,0x80,unit->Player));
    if(query->Count) {
        game_stl::Vector<void*> specialUnits{},reachable{};
        for(std::int32_t i=0;i<query->Count;++i) {
            auto* candidate=query->Data[i];
            if(candidate->Type->Special && special) Append_Pointer_TQ(&specialUnits,candidate);
            if(Check_Mode_Grid_Points_PC(manager(),player,candidate,0)) Append_Pointer_TQ(&reachable,candidate);
        }
        Location_Unit_TQ* selected;
        if(special && specialUnits.size()) selected=static_cast<Location_Unit_TQ*>(specialUnits.First[foundation::random_integer(random,0,static_cast<std::int32_t>(specialUnits.size())-1)]);
        else if(reachable.size()) selected=static_cast<Location_Unit_TQ*>(reachable.First[foundation::random_integer(random,0,static_cast<std::int32_t>(reachable.size())-1)]);
        else selected=query->Data[foundation::random_integer(random,0,query->Count-1)];
        const char* route=special && specialUnits.size() ? "special" : reachable.size() ? "reachable" : "candidate";
        std::memcpy(output,selected->Position,12);
        if(specialUnits.First) game_stl::Free_Storage(&specialUnits);
        if(reachable.First) game_stl::Free_Storage(&reachable);
        return choice(route,selected);
    }
    float x=foundation::random_range(random,left,right);
    float y=foundation::random_range(random,bottom,top);
    const float oldX=unit->Position[0],oldY=unit->Position[1],oldZ=unit->Position[2];
    const float dx=x-oldX,dy=y-oldY,dz=0.0f-oldZ;
    const float length=std::sqrt(dx*dx+dy*dy+dz*dz);
    float z=0.0f;
    // COMISS/JA then COMISS/JBE: unordered takes the in-range branch.
    if(length>maxDistance || minDistance>length) {
        const float reciprocal=1.0f/length;
        const float travel=foundation::random_range(random,minDistance,maxDistance);
        y=oldY+reciprocal*dy*travel; z=oldZ+reciprocal*dz*travel; x=dx*reciprocal*travel+oldX;
        // signature from call sites 0x140628379/3af: rcx=manager only; EAX read as mode.
        auto mode=[&] { auto* m=manager(); return m ? reinterpret_cast<std::int32_t (*)(void*)>(m->Vtable[28])(m) : *engine::modes::Manager_Field<std::int32_t,0x1c>(); };
        float radius=0.0f;
        if(mode()==1) radius=Scale_By_Lookup_Or_One(unit->Type,reinterpret_cast<std::uintptr_t>(unit))/2.0f;
        else if(mode()==2) radius=unit->Type->Radius/2.0f;
        const float lowX=radius+left,highX=right-radius;
        x=lowX>x ? lowX : (highX<x ? highX:x);
        const float lowY=radius+bottom,highY=top-radius;
        y=lowY>y ? lowY : (highY<y ? highY:y);
    }
    output[0]=x; output[1]=y; output[2]=z;
    return choice("random");
}
REIMPL_REPLACE(0x140627d40,leaf::Choose_Unit_Location_TQ);
}

namespace leaf {
void Rebuild_Dialog_Frame_TQ(void* self) {
    engine::ui::Rebuild_Dialog_Frame(self);
}
REIMPL_REPLACE(0x1401e07a0,leaf::Rebuild_Dialog_Frame_TQ);
}
