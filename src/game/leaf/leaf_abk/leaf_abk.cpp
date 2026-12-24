#include "game/audio/weather_audio.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/leaf/leaf_dx/name_value_dx.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_dy/record_access.hpp"
#include "game/foundation/fixed_enums.hpp"
#include <cstdlib>
#include <cstdlib>
#include "game/foundation/hardpoint_types.hpp"
#include "game/foundation/owned_c_string.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/audio/sfx_reference_array.hpp"
#include "game/render/color_components.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/scanning.hpp"
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_abk/leaf_api_abk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/audio/sfx_event_reference.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// DatabaseMapper member descriptor, as read by 14051a280. The union-like
// member at +10 is an offset for storage cases and a callback for case 50.
struct Member_Descriptor_ABK {
    const char* Name;
    std::uint32_t Type;
    std::uint32_t Padding;
    std::uintptr_t Member;
    union {
        void** Converter;
        std::uintptr_t Auxiliary_Offset;
    };
};
static_assert(offsetof(Member_Descriptor_ABK, Name) == 0);
static_assert(offsetof(Member_Descriptor_ABK, Type) == 8);
static_assert(offsetof(Member_Descriptor_ABK, Member) == 0x10);
static_assert(offsetof(Member_Descriptor_ABK, Converter) == 0x18);
static_assert(offsetof(Member_Descriptor_ABK, Auxiliary_Offset) == 0x18);

// The descriptor selects the stored type; all scalar values and coordinate
// arrays start at the named member's address, rather than at a fixed offset.
union Member_Storage_ABK {
    bool Boolean;
    std::uint8_t Byte;
    std::int32_t Integer;
    std::uint32_t Unsigned;
    std::uint64_t Qword;
    float Real;
    double Double;
    float Components[4];
    void* Pointer;
};
static_assert(offsetof(Member_Storage_ABK, Boolean) == 0);
static_assert(offsetof(Member_Storage_ABK, Byte) == 0);
static_assert(offsetof(Member_Storage_ABK, Integer) == 0);
static_assert(offsetof(Member_Storage_ABK, Unsigned) == 0);
static_assert(offsetof(Member_Storage_ABK, Qword) == 0);
static_assert(offsetof(Member_Storage_ABK, Real) == 0);
static_assert(offsetof(Member_Storage_ABK, Double) == 0);
static_assert(offsetof(Member_Storage_ABK, Components) == 0);
static_assert(offsetof(Member_Storage_ABK, Pointer) == 0);

// Instantiations of the game's STL containers and its virtual interpolator.
struct String_Node_ABK {
    String_Node_ABK* Next;
    String_Node_ABK* Previous;
    game_stl::String Text;
};
static_assert(offsetof(String_Node_ABK, Next) == 0);
static_assert(offsetof(String_Node_ABK, Previous) == 8);
static_assert(offsetof(String_Node_ABK, Text) == 0x10);
static_assert(sizeof(String_Node_ABK) == 0x30);
struct String_List_ABK {
    String_Node_ABK* Head;
    std::uint64_t Size;
};
static_assert(offsetof(String_List_ABK, Head) == 0);
static_assert(offsetof(String_List_ABK, Size) == 8);
struct Interpolator_ABK {
    void* VTable;
    std::uint8_t Cached;
    std::uint8_t Padding[7];
    game_stl::Vector<std::uint64_t> Points;
    std::uint64_t Extra_Pair;
    std::uint32_t Extra_Value;
};
static_assert(offsetof(Interpolator_ABK, Cached) == 8);
static_assert(offsetof(Interpolator_ABK, Points) == 0x10);
static_assert(offsetof(Interpolator_ABK, Extra_Pair) == 0x28);
static_assert(offsetof(Interpolator_ABK, Extra_Value) == 0x30);

struct Reference_ABK { void* Value; char* Name; };
static_assert(offsetof(Reference_ABK, Value) == 0);
static_assert(offsetof(Reference_ABK, Name) == 8);
static_assert(sizeof(Reference_ABK) == 0x10);
struct String_Pair_ABK {
    game_stl::String First;
    game_stl::String Second;
    std::uint64_t Extra[2];
};
static_assert(offsetof(String_Pair_ABK, First) == 0);
static_assert(offsetof(String_Pair_ABK, Second) == 0x20);
static_assert(offsetof(String_Pair_ABK, Extra) == 0x40);
static_assert(sizeof(String_Pair_ABK) == 0x50);
struct Weighted_Text_ABK {
    game_stl::String First;
    float Weight;
    std::uint32_t Padding;
    game_stl::String Second;
};
static_assert(offsetof(Weighted_Text_ABK, First) == 0);
static_assert(offsetof(Weighted_Text_ABK, Weight) == 0x20);
static_assert(offsetof(Weighted_Text_ABK, Second) == 0x28);
static_assert(sizeof(Weighted_Text_ABK) == 0x48);
struct Weather_ABK {
    game_stl::String First;
    game_stl::String Second;
    float Values[3];
    std::uint32_t Padding;
};
static_assert(offsetof(Weather_ABK, First) == 0);
static_assert(offsetof(Weather_ABK, Second) == 0x20);
static_assert(offsetof(Weather_ABK, Values) == 0x40);
static_assert(sizeof(Weather_ABK) == 0x50);
struct Ambient_ABK {
    game_stl::String First;
    game_stl::String Second;
    float Values[2];
};
static_assert(offsetof(Ambient_ABK, First) == 0);
static_assert(offsetof(Ambient_ABK, Second) == 0x20);
static_assert(offsetof(Ambient_ABK, Values) == 0x40);
static_assert(sizeof(Ambient_ABK) == 0x48);
struct String_Int_ABK { game_stl::String Text; std::int32_t Value; std::uint32_t Padding; };
static_assert(offsetof(String_Int_ABK, Text) == 0);
static_assert(offsetof(String_Int_ABK, Value) == 0x20);
static_assert(sizeof(String_Int_ABK) == 0x28);
struct Text_Reference_ABK { game_stl::String Text; Reference_ABK Reference; };
static_assert(offsetof(Text_Reference_ABK, Text) == 0);
static_assert(offsetof(Text_Reference_ABK, Reference) == 0x20);
static_assert(sizeof(Text_Reference_ABK) == 0x30);
struct Registered_Text_ABK { game_stl::String Text; std::uint64_t Extra; };
static_assert(offsetof(Registered_Text_ABK, Text) == 0);
static_assert(offsetof(Registered_Text_ABK, Extra) == 0x20);
static_assert(sizeof(Registered_Text_ABK) == 0x28);
struct Registry_Pair_ABK { Registered_Text_ABK Faction; Registered_Text_ABK Music; };
static_assert(offsetof(Registry_Pair_ABK, Faction) == 0);
static_assert(offsetof(Registry_Pair_ABK, Music) == 0x28);
static_assert(sizeof(Registry_Pair_ABK) == 0x50);
struct Registry_Triple_ABK { Reference_ABK References[3]; Registered_Text_ABK Speech; };
static_assert(offsetof(Registry_Triple_ABK, References) == 0);
static_assert(offsetof(Registry_Triple_ABK, Speech) == 0x30);
static_assert(sizeof(Registry_Triple_ABK) == 0x58);
struct Three_Text_ABK {
    game_stl::String First;
    game_stl::String Second;
    game_stl::String Third;
    std::uint64_t Extra[2];
};
static_assert(offsetof(Three_Text_ABK, First) == 0);
static_assert(offsetof(Three_Text_ABK, Second) == 0x20);
static_assert(offsetof(Three_Text_ABK, Third) == 0x40);
static_assert(offsetof(Three_Text_ABK, Extra) == 0x60);
static_assert(sizeof(Three_Text_ABK) == 0x70);
// IXMLLoadableClass's secondary RefCountClass vtable is at +8.
struct XML_Loadable_ABK { void* VTable; void* Reference_VTable; };
static_assert(offsetof(XML_Loadable_ABK, Reference_VTable) == 8);
struct Name_Enum_ABK { const char* Name; std::int32_t Value; std::uint32_t Padding; };
static_assert(offsetof(Name_Enum_ABK, Name) == 0);
static_assert(offsetof(Name_Enum_ABK, Value) == 8);
static_assert(sizeof(Name_Enum_ABK) == 0x10);
struct Named_References_ABK {
    DynamicVectorClass<Reference_ABK> Names;
    std::uint8_t Resolved;
    std::uint8_t Padding[7];
};
static_assert(offsetof(Named_References_ABK, Names) == 0);
static_assert(offsetof(Named_References_ABK, Resolved) == 0x18);
static_assert(sizeof(Named_References_ABK) == 0x20);
struct Key_References_ABK { std::uint64_t Key; Named_References_ABK References; };
static_assert(offsetof(Key_References_ABK, Key) == 0);
static_assert(offsetof(Key_References_ABK, References) == 8);
static_assert(sizeof(Key_References_ABK) == 0x28);
struct Key_Text_ABK { std::int32_t Key; std::uint32_t Padding; game_stl::String Text; };
static_assert(offsetof(Key_Text_ABK, Key) == 0);
static_assert(offsetof(Key_Text_ABK, Text) == 8);
static_assert(sizeof(Key_Text_ABK) == 0x28);
struct Reference_Text_ABK { Reference_ABK Reference; game_stl::String Text; };
static_assert(offsetof(Reference_Text_ABK, Reference) == 0);
static_assert(offsetof(Reference_Text_ABK, Text) == 0x10);
static_assert(sizeof(Reference_Text_ABK) == 0x30);
struct Reference_Int_ABK { Reference_ABK Reference; std::int32_t Value; std::uint32_t Padding; };
static_assert(offsetof(Reference_Int_ABK, Reference) == 0);
static_assert(offsetof(Reference_Int_ABK, Value) == 0x10);
static_assert(sizeof(Reference_Int_ABK) == 0x18);
struct Qword_Float_ABK { std::uint64_t Key; float Value; std::uint32_t Padding; };
static_assert(offsetof(Qword_Float_ABK, Key) == 0);
static_assert(offsetof(Qword_Float_ABK, Value) == 8);
static_assert(sizeof(Qword_Float_ABK) == 0x10);
struct Insert_Result_ABK { void* Node; bool Inserted; std::uint8_t Padding[7]; };
static_assert(offsetof(Insert_Result_ABK, Node) == 0);
static_assert(offsetof(Insert_Result_ABK, Inserted) == 8);
static_assert(sizeof(Insert_Result_ABK) == 0x10);

template<class T, class Resize>
T* Append_Dynamic_Slot_ABK(DynamicVectorClass<T>* vector, Resize resize) {
    std::int32_t count = vector->ActiveCount;
    const std::int32_t capacity = vector->VectorMax;
    if (capacity <= count) {
        resize(vector, capacity + (capacity / 10 < 10 ? 10 : capacity / 10), 0, 1);
        count = vector->ActiveCount;
    }
    vector->ActiveCount = count + 1;
    return vector->Vector + count;
}
void Construct_Empty_Text_ABK(game_stl::String* text) {
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 15;
}
void Destroy_Pair_ABK(void* pair) {
    leaf::Tidy_String_Pair_KQ_Entry(pair);
}
int Compare_No_Case_ABK(const char* left, const char* right) {
    return foundation::Compare_Case_Insensitive(left, right);
}
void Uppercase_ABK(char* text) { foundation::Uppercase(text); }
// Signature from call sites 14051b4b8, 14051dd9d, 14051df7d,
// 14051e468: rcx registry, rdx string, r8 output; r9 is volatile after
// earlier calls. The result is compared to 1 at the dd9d and df7d sites.
std::uint8_t Lookup_Name_ABK(std::uintptr_t registry_va, const void* text, void* out) {
    void* registry = registry_va==0x140b31020?foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category):registry_va==0x140b31050?foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Damage):registry_va==0x140b310c0?foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability):*reimpl::at<void*>(registry_va);
    using Find = std::uint8_t (*)(void*, const void*, void*);
    return (*static_cast<Find**>(registry))[4](registry, text, out);
}
bool Convert_Text_ABK(void* converter, const void* text, void* out) {
    // Signature from call sites 14051d955, 14051dabd, 14051dc4d,
    // 14051e21b, 14051e86b: rcx converter, rdx string, r8 result.
    // r9 holds only the vtable scratch at these sites (indirect rule 6).
    using Convert = bool (*)(void*, const void*, void*);
    return (*static_cast<Convert**>(converter))[1](converter, text, out);
}
void Add_XML_Reference_ABK(void* object) {
    auto* loadable = static_cast<XML_Loadable_ABK*>(object);
    void* references = &loadable->Reference_VTable;
    // IXMLLoadableClass implementation's RefCountClass, slot 0:
    // 1401f92b0 reads only rcx, increments +8, returns eax.
    using AddRef = std::uint32_t (*)(void*);
    (*static_cast<AddRef**>(references))[0](references);
}

void Assign_Text_ABK(void* out, const char* text) {
    leaf::Assign_String_TA(out, text, std::strlen(text));
}
std::uint32_t Parse_Hex_ABK(const char* text) {
    std::uint32_t n = 0;
    foundation::scanning::Narrow(
        text, "%x", &n);
    return n;
}
// Inlined list teardown, including the original temporary singly-linked tail.
void Clear_String_List_ABK(String_List_ABK* list) {
    auto* head = list->Head;
    head->Previous->Next = nullptr;
    for (auto* node = head->Next; node;) {
        auto* next = node->Next;
        reimpl::original<void (*)(std::uintptr_t, game_stl::String*)>(0x140515a40)(
            reinterpret_cast<std::uintptr_t>(list), &node->Text);
        game_stl::Game_Delete(node, 0x30);
        node = next;
    }
    list->Head->Next = list->Head;
    list->Head->Previous = list->Head;
    list->Size = 0;
}
void Append_String_List_ABK(String_List_ABK* list, game_stl::String* text) {
    auto* head = list->Head;
    if (list->Size == 0x555555555555555) {
        reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
    }
    auto* node = static_cast<String_Node_ABK*>(game_stl::Game_New(0x30));
    node->Text = *text;
    ++list->Size;
    auto* previous = head->Previous;
    node->Previous = previous;
    node->Next = head;
    head->Previous = node;
    previous->Next = node;
}

bool Parse_Boolean_ABK(const game_stl::String* text) {
    const char c = text->c_str()[0];
    return (text->Size == 1 && c == '1') || c == 'Y' || c == 'y' || c == 'T' || c == 't';
}
std::int32_t Parse_Integer_ABK(const char* text) {
    return foundation::Parse_Integer(text);
}
double Parse_Real_ABK(const char* text) {
    return std::atof(text);
}
char* Token_ABK(char* text, const char* separators) {
    return foundation::Tokenize(text, separators);
}
} // namespace

namespace leaf {
// Original name unknown: DatabaseMapper's type-directed member conversion.
bool Convert_Database_Member_ABK(void* object, const void* descriptor, const void* value, void* cursor, bool first) {
    const auto* member = static_cast<const Member_Descriptor_ABK*>(descriptor);
    const auto* text = static_cast<const game_stl::String*>(value);
    // The offset comes from the descriptor; case 50 uses this same word as
    // an already relocated callback. Integer addition preserves null sums.
    auto* destination = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(object) + member->Member);
    auto* scalar = reinterpret_cast<Member_Storage_ABK*>(destination);
    const char* separators = " ,\t\n\r";
    char buffer[0x2000];
    // The 87 dword RVAs at 14051e960 were decoded against image base
    // 140000000; case 2c and every value above 56 take the false return.
    // The unwind ranges are chained frames, with no exception handler.
    const std::uint32_t member_type = member->Type;
    switch (member_type) {
    case 0:
        scalar->Boolean = Parse_Boolean_ABK(text);
        return true;
    case 1: case 5: case 6:
        scalar->Integer = Parse_Integer_ABK(text->c_str());
        return true;
    case 2: case 3:
        scalar->Byte = static_cast<std::uint8_t>(Parse_Integer_ABK(text->c_str()));
        return true;
    case 4: {
        const auto n = static_cast<std::uint8_t>(Parse_Integer_ABK(text->c_str()));
        scalar->Byte = n > 100 ? 100 : n;
        return true;
    }
    case 7: {
        const auto n = static_cast<std::uint32_t>(Parse_Integer_ABK(text->c_str()));
        scalar->Unsigned = n > 100 ? 100 : n;
        return true;
    }
    case 8:
        scalar->Real = static_cast<float>(Parse_Real_ABK(text->c_str()));
        return true;
    case 9: {
        const float n = static_cast<float>(Parse_Real_ABK(text->c_str()));
        if (n < 0.0f || n > 1.0f)
            Debug_Printf("DatabaseMapper: Key(%s) needs to have a value between 0 and 1 inclusive, but value is %f!", member->Name, static_cast<double>(n));
        // MINSS returns its second operand for an unordered comparison.
        scalar->Real = n < 0.0f ? 0.0f : (n > 1.0f ? 1.0f : n);
        return true;
    }
    case 10:
        scalar->Double = Parse_Real_ABK(text->c_str());
        return true;
    case 11: {
        const double n = Parse_Real_ABK(text->c_str());
        if (n < 0.0 || n > 1.0)
            Debug_Printf("DatabaseMapper: Key(%s) needs to have a value between 0 and 1 inclusive, but value is %lf!", member->Name, n);
        scalar->Double = n < 0.0 ? 0.0 : (n > 1.0 ? 1.0 : n);
        return true;
    }
    case 12: case 13: {
        std::uint32_t n = 0;
        foundation::scanning::Narrow(
            text->c_str(), "%x", &n);
        scalar->Unsigned = n;
        return true;
    }
    case 14: case 0x54: case 0x56: {
        if (!member->Converter || !*member->Converter) {
            Debug_Printf("Class data member %s corresponds to an conversion type, but has no conversion object!", member->Name);
            return false;
        }
        void* converter = *member->Converter;
        std::uint64_t result = 0;
        // Signature from call sites 14051a647 / 14051a6db: rcx converter, rdx string,
        // r8 output; r9 still holds this function's cursor argument.
        using Convert = bool (*)(void*, const void*, void*, void*);
        const bool ok = (*static_cast<Convert**>(converter))[1](converter, text, &result, cursor);
        if (!ok) {
            Debug_Printf("Error: Class data member <%s>: Failed to convert value (%s)!\012", member->Name, text->c_str());
            return false;
        }
        if (member_type == 14) scalar->Unsigned = static_cast<std::uint32_t>(result);
        else scalar->Qword = result;
        return true;
    }
    case 15: case 16: case 17: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        for (std::uint32_t i = 0; i < member_type - 13 && token; ++i) {
            scalar->Components[i] = static_cast<float>(Parse_Real_ABK(token));
            if (i + 1 < member_type - 13) token = Token_ABK(nullptr, separators);
        }
        return true;
    }
    case 0x12: {
        if (first) foundation::free_dynamic_vector_storage(destination);
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            const std::int32_t n = Parse_Integer_ABK(token);
            Add_Vector_Dword_BV(destination, &n);
        }
        return true;
    }
    case 0x13: {
        auto* vector = reinterpret_cast<DynamicVectorClass<float>*>(destination);
        if (first) foundation::free_dynamic_vector_storage(vector);
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            const float n = static_cast<float>(Parse_Real_ABK(token));
            std::int32_t count = vector->ActiveCount;
            const std::int32_t capacity = vector->VectorMax;
            if (capacity <= count) {
                Resize_Dword_Vector_CE(vector, capacity + (capacity / 10 < 10 ? 10 : capacity / 10), false, true);
                count = vector->ActiveCount;
            }
            vector->Vector[count] = n;
            ++vector->ActiveCount;
        }
        return true;
    }
    case 0x14: case 0x15: {
        if (member_type == 0x14) {
            if (first) foundation::free_dynamic_vector_storage(destination);
        } else if (first) {
            auto* vector = reinterpret_cast<game_stl::Vector<std::uint64_t>*>(destination);
            vector->Last = vector->First;
        }
        const char* source = text->c_str();
        std::strcpy(buffer, source);
        const char* components = ",";
        char* token = Token_ABK(buffer, components);
        while (token) {
            float values[3];
            values[0] = static_cast<float>(Parse_Real_ABK(token));
            token = Token_ABK(nullptr, components);
            if (!token) break;
            values[1] = static_cast<float>(Parse_Real_ABK(token));
            if (member_type == 0x14) {
                token = Token_ABK(nullptr, components);
                if (!token) break;
                values[2] = static_cast<float>(Parse_Real_ABK(token));
                Append_Vector3_CQ(destination, values);
            } else {
                Append_Pair32_UB(destination, values);
            }
            token = Token_ABK(nullptr, separators);
        }
        return true;
    }
    case 0x16: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        Store_Byte_As_Unit_Float_LO_Entry(reinterpret_cast<float*>(destination), static_cast<std::uint8_t>(Parse_Integer_ABK(token)));
        token = Token_ABK(nullptr, separators);
        if (!token) return true;
        engine::graphics::Set_Color_Green(destination, static_cast<std::uint8_t>(Parse_Integer_ABK(token)));
        token = Token_ABK(nullptr, separators);
        if (!token) return true;
        engine::graphics::Set_Color_Blue(destination, static_cast<std::uint8_t>(Parse_Integer_ABK(token)));
        token = Token_ABK(nullptr, separators);
        if (!token) return true;
        engine::graphics::Set_Color_Alpha(destination, static_cast<std::uint8_t>(Parse_Integer_ABK(token)));
        return true;
    }
    case 0x17:
        Assign_String_UA(destination, text);
        return true;
    case 0x18: {
        auto* list = reinterpret_cast<String_List_ABK*>(destination);
        if (first) Clear_String_List_ABK(list);
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            game_stl::String item;
            item.Pointer = nullptr;
            item.Size = 0;
            item.Capacity = 15;
            Assign_Text_ABK(&item, token);
            Append_String_List_ABK(list, &item); // ownership moves into the node
        }
        return true;
    }
    case 0x19: case 0x1a: {
        auto* vector = reinterpret_cast<game_stl::Vector<std::uint32_t>*>(destination);
        if (first) vector->Last = vector->First;
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            const std::uint32_t n = member_type == 0x19 ? static_cast<std::uint32_t>(Parse_Integer_ABK(token)) : Parse_Hex_ABK(token);
            if (vector->Last == vector->End) {
                if (member_type == 0x19) Insert_Dword_SX(vector, vector->Last, &n);
                else Insert_Dword_SW(vector, vector->Last, &n);
            } else {
                *vector->Last = n;
                ++vector->Last;
            }
        }
        return true;
    }
    case 0x1b: {
        auto* vector = reinterpret_cast<game_stl::Vector<game_stl::String>*>(destination);
        if (first) {
            for(auto* item=vector->First;item!=vector->Last;++item)game_stl::Tidy(item);
            vector->Last = vector->First;
        }
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            game_stl::String item;
            item.Pointer = nullptr;
            item.Size = 0;
            item.Capacity = 15;
            struct Cleanup {game_stl::String& Text;~Cleanup(){game_stl::Tidy(&Text);}} cleanup{item};
            Assign_Text_ABK(&item, token);
            if (vector->Last == vector->End) {
                Insert_String_Move_Reallocate_TD(vector, vector->Last, &item);

            } else {
                vector->Last->Pointer = nullptr;
                vector->Last->Size = 0;
                vector->Last->Capacity = 0;
                *vector->Last = item;
                ++vector->Last;
                game_stl::Construct_Empty(&item);
            }
        }
        return true;
    }
    case 0x1c: {
        auto* copy = static_cast<char*>(game_stl::Game_New(text->Size + 16));
        struct Cleanup {char* Value;~Cleanup(){game_stl::Game_Delete(Value,0);}} cleanup{copy};
        std::strcpy(copy, text->c_str());
        foundation::Uppercase(copy);
        Assign_Text_ABK(destination, copy);
        return true;
    }
    case 0x20: case 0x21: case 0x43:
        if (destination != value) Assign_String_TA(destination, text->c_str(), text->Size);
        return true;
    case 0x1d:
        Assign_Registered_Owned_Cstr_CC(destination, reinterpret_cast<const std::string*>(text));
        return true;
    case 0x1e: case 0x2a: {
        if (member_type == 0x2a && first) foundation::clear_string_vector(reinterpret_cast<DynamicVectorClass<std::string>*>(destination));
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        for (char* token = Token_ABK(buffer, separators); token; token = Token_ABK(nullptr, separators)) {
            game_stl::String item;
            Construct_Empty_Text_ABK(&item);
            struct Cleanup {game_stl::String& Item;~Cleanup(){game_stl::Tidy(&Item);}} cleanup{item};
            Assign_Text_ABK(&item, token);
            if (member_type == 0x1e) Append_Registered_Text_PP(destination, &item);
            else Append_Dynamic_String_UB(destination, &item);
        }
        return true;
    }
    case 0x1f:
        Assign_Owned_Cstr_From_String(destination, reinterpret_cast<const std::string*>(text));
        return true;
    case 0x22: {
        String_Pair_ABK pair;
        Construct_Empty_Text_ABK(&pair.First);
        Construct_Empty_Text_ABK(&pair.Second);
        pair.Extra[0] = 0;
        pair.Extra[1] = 0;
        struct Pair_Cleanup {String_Pair_ABK& Pair;~Pair_Cleanup(){Destroy_Pair_ABK(&Pair);}} cleanup{pair};
        if (text->Size < 0x2000) {
            std::strcpy(buffer, text->c_str());
            char* token = Token_ABK(buffer, separators);
            if (token) {
                Assign_Text_ABK(&pair.First, token);
                token = Token_ABK(nullptr, separators);
                if (token) {
                    Assign_Text_ABK(&pair.Second, token);
                    auto* vector = reinterpret_cast<game_stl::Vector<String_Pair_ABK>*>(destination);
                    if (vector->Last == vector->End) Insert_String_Pair_SR(vector, vector->Last, &pair);
                    else {
                        game_stl::Construct_Empty(&vector->Last->First);game_stl::Construct_Empty(&vector->Last->Second);
                        try {Copy_String_Construct(&vector->Last->First, &pair.First);Copy_String_Construct(&vector->Last->Second, &pair.Second);}
                        catch(...) {Destroy_Pair_ABK(vector->Last);throw;}
                        vector->Last->Extra[0] = pair.Extra[0];
                        vector->Last->Extra[1] = pair.Extra[1];
                        ++vector->Last;
                    }
                }
            }
        }
        return true;
    }
    case 0x23: case 0x24: case 0x26:
        return audio::Convert_Weather_Audio_Record(destination,member_type,*text);
    case 0x25: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        game_stl::String kind, name;
        Construct_Empty_Text_ABK(&kind);
        Construct_Empty_Text_ABK(&name);
        char* token = Token_ABK(buffer, separators);
        if (token) {
            Assign_Text_ABK(&kind, token);
            token = Token_ABK(nullptr, separators);
            if (token) {
                Assign_Text_ABK(&name, token);
                unsigned index = 5;
                if (kind.Size == 5 && std::memcmp(kind.c_str(), "CLEAR", 5) == 0) index = 0;
                else if (kind.Size == 4 && std::memcmp(kind.c_str(), "RAIN", 4) == 0) index = 1;
                else if (kind.Size == 4 && std::memcmp(kind.c_str(), "SNOW", 4) == 0) index = 2;
                else if (kind.Size == 9 && std::memcmp(kind.c_str(), "SANDSTORM", 9) == 0) index = 3;
                else if (kind.Size == 3 && std::memcmp(kind.c_str(), "ASH", 3) == 0) index = 4;
                if (index < 5) Assign_Owned_Cstr_From_String(reinterpret_cast<Reference_ABK*>(destination) + index, reinterpret_cast<const std::string*>(&name));
            }
        }
        game_stl::Tidy(&name);
        if (kind.Capacity >= 16) game_stl::Deallocate_Bytes(kind.Pointer, kind.Capacity + 1);
        return true;
    }
    case 0x27: {
        audio::Append_SFX_Reference_Array(destination, *reinterpret_cast<const std::string*>(text));
        return true;
    }
    case 0x28: case 0x29: {
        if (member_type == 0x28 && text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        if (member_type == 0x28) {
            struct Triple_Guard {
                Registry_Triple_ABK Record{};
                Triple_Guard(){Construct_Speech_Event_Reference_CG(&Record.Speech);}
                ~Triple_Guard(){
                    Unregister_From_Registry_C_And_Clear_String(&Record.Speech);
                    for(int i=2;i>=0;--i)foundation::Destroy_Name_Reference(&Record.References[i]);
                }
            } pending;
            auto& record=pending.Record;
            char* token = Token_ABK(buffer, separators);
            unsigned i = 0;
            while (token && i < 4) {
                if (Compare_No_Case_ABK(token, "None") != 0) {
                    if (i < 3) Assign_Registered_String_QE(&record.References[i], token);
                    else Assign_String_TA(&record.Speech,token,std::strlen(token));
                }
                ++i;
                if (i < 4) token = Token_ABK(nullptr, separators);
            }
            if (i == 4) {
                auto* vector=reinterpret_cast<DynamicVectorClass<Registry_Triple_ABK>*>(destination);
                const auto count=vector->ActiveCount;
                if(vector->VectorMax<=count) {
                    const auto capacity=vector->VectorMax;
                    Resize_Registry_Records_TH(vector,capacity+(capacity/10<10?10:capacity/10),0,1);
                }
                auto* out=vector->Vector+count;
                try {Assign_Triple_Name_TX(out,&record);}
                catch(...) {
                    for(int n=2;n>=0;--n){foundation::Destroy_Name_Reference(&out->References[n]);out->References[n]={};}
                    game_stl::Tidy(&out->Speech.Text);out->Speech.Extra=0;throw;
                }
                vector->ActiveCount=count+1;
            }
        } else {
            struct Pair_Guard {
                Registry_Pair_ABK Record;
                Pair_Guard() {
                    Construct_Faction_Reference_CJ(&Record.Faction);
                    try { Construct_Music_Event_Reference_CG(&Record.Music); }
                    catch (...) { foundation::Destroy_Named_Reference(&Record.Faction,foundation::Named_Reference_Kind::Faction); throw; }
                }
                ~Pair_Guard() {
                    audio::Destroy_Music_Reference(&Record.Music);
                    foundation::Destroy_Named_Reference(&Record.Faction,foundation::Named_Reference_Kind::Faction);
                }
            } pending;
            auto& record=pending.Record;
            char* token = Token_ABK(buffer, separators);
            if (token) {
                for (unsigned i = 0; i < 2 && token; ++i) {
                    if (Compare_No_Case_ABK(token, "None") != 0) {
                        auto& out = i == 0 ? record.Faction.Text : record.Music.Text;
                        if(i==1)audio::Assign_Game_Music_Name(&record.Music,token,std::strlen(token));
                        else Assign_String_TA(&out, token, std::strlen(token));
                    }
                    if (i == 0) token = Token_ABK(nullptr, separators);
                }
                if (token) {
                    auto* vector=reinterpret_cast<DynamicVectorClass<Registry_Pair_ABK>*>(destination);
                    const auto count=vector->ActiveCount;
                    if(vector->VectorMax<=count) {
                        const auto capacity=vector->VectorMax;
                        Resize_Registry_Pair_Array_TJ(vector,capacity+(capacity/10<10?10:capacity/10),0,1);
                    }
                    auto* out=vector->Vector+count;
                    try { Assign_Name_Value_Pair_TX(out, &record); }
                    catch (...) {
                        // All capacity slots remain registered at stable addresses.
                        // Reset the unpublished slot without unregistering its members.
                        audio::Assign_Game_Music_Name(&out->Music,"",0);out->Music.Extra=0;
                        game_stl::Tidy(&out->Faction.Text);out->Faction.Extra=0;
                        throw;
                    }
                    vector->ActiveCount=count+1;
                }
            }
        }
        return true;
    }
    case 0x2b: case 0x2d: {
        if(first){if(member_type==0x2b)engine::resources::Clear_Campaign_Override_Values(destination);else engine::resources::Clear_Campaign_Override_Names(destination);}
        Text_Reference_ABK record;Construct_Empty_Text_ABK(&record.Text);
        if(member_type==0x2d)Clear_Pair16_Base(&record.Reference);
        struct Cleanup{Text_Reference_ABK& Record;bool Reference;~Cleanup(){if(Reference)foundation::Destroy_Name_Reference(&Record.Reference);game_stl::Tidy(&Record.Text);}}cleanup{record,member_type==0x2d};
        if(text->Size<0x2000){
            std::strcpy(buffer,text->c_str());char* token=Token_ABK(buffer,separators);
            if(token){Assign_Text_ABK(&record.Text,token);token=Token_ABK(nullptr,separators);
                if(token){
                    if(member_type==0x2b){
                        const auto number=Parse_Integer_ABK(token);auto* vector=reinterpret_cast<DynamicVectorClass<String_Int_ABK>*>(destination);const auto count=vector->ActiveCount;
                        auto* out=Append_Dynamic_Slot_ABK(vector,Resize_String_Value_Array_TS);
                        try{if(static_cast<void*>(out)!=&record)Assign_String_TA(&out->Text,record.Text.c_str(),record.Text.Size);out->Value=number;}
                        catch(...){game_stl::Tidy(&out->Text);out->Value=0;vector->ActiveCount=count;throw;}
                    }else{
                        Assign_Registered_String_QE(&record.Reference,token);auto* vector=reinterpret_cast<DynamicVectorClass<Text_Reference_ABK>*>(destination);const auto count=vector->ActiveCount;
                        auto* out=Append_Dynamic_Slot_ABK(vector,Resize_Name_Reference_Array_TJ);
                        try{if(out!=&record)Assign_String_TA(&out->Text,record.Text.c_str(),record.Text.Size);Assign_Registered_Text_KL(&out->Reference,&record.Reference);}
                        catch(...){foundation::Destroy_Name_Reference(&out->Reference);Clear_Pair16_Base(&out->Reference);game_stl::Tidy(&out->Text);vector->ActiveCount=count;throw;}
                    }
                }
            }
        }
        return true;
    }
    case 0x2e: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        float x0 = 0, y0 = 1, x1 = 0;
        char* token = Token_ABK(buffer, separators);
        if (token) {
            x0 = static_cast<float>(Parse_Real_ABK(token));
            token = Token_ABK(nullptr, separators);
            if (token) {
                y0 = static_cast<float>(Parse_Real_ABK(token));
                token = Token_ABK(nullptr, separators);
                if (token) {
                    x1 = static_cast<float>(Parse_Real_ABK(token));
                    token = Token_ABK(nullptr, separators);
                    if (token) {
                        const float y1 = static_cast<float>(Parse_Real_ABK(token));
                        token = Token_ABK(nullptr, separators);
                        float x2, y2;
                        if (!token) {
                            x2 = (x1 - x0) + x1;
                            y2 = (y1 - y0) + y1;
                        } else {
                            x2 = static_cast<float>(Parse_Real_ABK(token));
                            token = Token_ABK(nullptr, separators);
                            y2 = static_cast<float>(Parse_Real_ABK(token));
                        }
                        float constant = 0, linear = 1, quadratic = 0;
                        if (x0 != x1 && x0 != x2 && x1 != x2) {
                            quadratic = (y2 - y1) / ((x2 - x1) * (x2 - x0)) - (y0 - y1) / ((x0 - x1) * (x2 - x0));
                            linear = ((x1 * x1 - x0 * x0) * quadratic + (y0 - y1)) / (x0 - x1);
                            constant = (y0 - x0 * x0 * quadratic) - linear * x0;
                        }
                        auto* out = scalar->Components;
                        out[0] = quadratic;
                        out[1] = linear;
                        out[2] = constant;
                        return true;
                    }
                }
            }
        }
        auto* out = scalar->Components;
        out[0] = x0;
        out[1] = y0;
        out[2] = x1;
        return true;
    }
    case 0x2f: case 0x30: case 0x31: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        auto* interpolator = reinterpret_cast<Interpolator_ABK*>(destination);
        interpolator->Cached = 0;
        interpolator->Points.Last = interpolator->Points.First;
        if (member_type == 0x31) {
            interpolator->Extra_Pair = 0;
            interpolator->Extra_Value = 0;
        }
        char* token = Token_ABK(buffer, separators);
        while (token) {
            const float x = static_cast<float>(Parse_Real_ABK(token));
            token = Token_ABK(nullptr, separators);
            if (!token) break;
            const float y = static_cast<float>(Parse_Real_ABK(token));
            // Signature from call sites 14051aabc / 14051ab7c / 14051ac44:
            // rcx receiver, xmm1 x, xmm2 y; other volatile registers are stale.
            using Add = void (*)(void*, float, float);
            (*reinterpret_cast<Add**>(interpolator))[1](interpolator, x, y);
            token = Token_ABK(nullptr, separators);
        }
        return true;
    }
    case 0x2c:
        return false;
    case 0x33:
        return true;
    case 0x34: case 0x35: case 0x55: {
        if (!member->Converter || !*member->Converter) {
            Debug_Printf("Class data member %s corresponds to an conversion type, but has no conversion object!", member->Name);
            return false;
        }
        void* converter = *member->Converter;
        if (first) {
            if (member_type == 0x34) Resize_Named_Values_SV(destination, 0);
            else if (member_type == 0x35) Resize_Member_Records_TA(destination, 0);
            else Resize_Named_References_TB(destination, 0);
        }
        std::int32_t offset = 0;
        const char comma[2] = {',', 0};
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer,text->c_str());
        char* token = Tokenize_In_Place_KJ(&offset, buffer, comma);
        while (token) {
            std::uint64_t converted = 0;
            game_stl::String key;game_stl::Construct_Empty(&key);
            struct Key_Cleanup{game_stl::String* Text;bool Active;~Key_Cleanup(){if(Active)game_stl::Tidy(Text);}} key_cleanup{&key,true};
            if (member_type == 0x34) Construct_C_String_TY(&key, token);
            else Copy_String_Construct(&key, Trim_Text_TLS_UT(token));
            const bool ok = Convert_Text_ABK(converter, &key, &converted);
            if (member_type == 0x34) {
                game_stl::Tidy(&key);key_cleanup.Active=false;
                if (!ok) {
                    Debug_Printf("Error: Class data member <%s>: Failed to convert value (%s)!\012", member->Name, token);
                    return false;
                }
                token = Tokenize_In_Place_KJ(&offset, buffer, comma);
                if (!token) {
                    Debug_Printf("Class data member <%s>: Unexpected end of string.  Missing string for conversion/string pair!", member->Name);
                    return false;
                }
                const auto number = static_cast<std::int32_t>(converted);
                Key_Text_ABK record;record.Key=number;game_stl::Construct_Empty(&record.Text);
                struct Record_Cleanup{Key_Text_ABK* Value;~Record_Cleanup(){foundation::Destroy_Value_String8(Value);}} record_cleanup{&record};
                Copy_String_Construct(&record.Text,Trim_Text_TLS_UT(token));
                Append_Named_Value_TE(destination, &record);

            } else {
                if (!ok) {
                    const auto* records=reinterpret_cast<const game_stl::Vector<Key_References_ABK>*>(destination);
                    const auto count=records->First?records->size():0;
                    if (count == 0) {
                        Debug_Printf("Error: Class data member <%s>: Failed to convert value (%s)!\012", member->Name, token);
                        return false;
                    }
                    auto* vector = reinterpret_cast<game_stl::Vector<Key_References_ABK>*>(destination);
                    Append_Registered_Text_PP(&(vector->Last - 1)->References, &key);
                } else {
                    Named_References_ABK names;
                    Construct_NameRef_Vector_Register_Flag(&names);
                    struct Names_Cleanup{void* Value;~Names_Cleanup(){if(Value)foundation::Unregister_Name_Reference_Vector(Value);}} names_cleanup{&names};
                    Key_References_ABK record;
                    Names_Cleanup record_cleanup{nullptr};
                    if (member_type == 0x35) {
                        const auto number = static_cast<std::int32_t>(converted);
                        leaf_dy::Construct_Dword_Key_And_Vector(&record,&number,&names);
                        record_cleanup.Value=&record.References;
                        Append_Name_Record_SU(destination, &record);
                    } else {
                        leaf_dy::Construct_Qword_Key_And_Vector(&record,&converted,&names);
                        record_cleanup.Value=&record.References;
                        Append_Named_Value_SV(destination, &record);
                    }

                }
                token = Tokenize_In_Place_KJ(&offset, buffer, comma);
                continue;
            }
            token = Tokenize_In_Place_KJ(&offset, buffer, comma);
        }
        return true;
    }
    case 0x36: case 0x47: {
        if (member_type == 0x47 && !destination) return true;
        std::strcpy(buffer, text->c_str());
        std::int32_t offset = 0;
        char* token = Tokenize_In_Place_KJ(&offset, buffer, separators);
        while (token) {
            Reference_ABK name{};
            struct Name_Guard {void* Value;~Name_Guard(){foundation::Destroy_Name_Reference(Value);}} name_guard{&name};
            if (member_type == 0x36) {
                game_stl::String key;
                Copy_String_Construct(&key, Trim_Text_TLS_UT(token));
                struct Key_Guard {game_stl::String& Value;~Key_Guard(){game_stl::Tidy(&Value);}} key_guard{key};
                Clear_Pair16_Base(&name);
                Assign_Registered_Owned_Cstr_CC(&name, reinterpret_cast<const std::string*>(&key));
                token = Tokenize_In_Place_KJ(&offset, buffer, separators);
                if (token && destination) {
                    Reference_Text_ABK record;
                    leaf_dy::Construct_NameRef_And_Text(&record, &name, Trim_Text_TLS_UT(token));
                    struct Record_Guard {void* Value;~Record_Guard(){Destroy_String_Member_QE(Value);}} record_guard{&record};
                    Append_Registered_String_SU(destination, &record);
                    token = Tokenize_In_Place_KJ(&offset, buffer, separators);
                } else if (!token) {
                    const char* key_text = key.c_str();
                    Debug_Printf("Missing string value mapping type %s in type, string list %s\012", key_text, member->Name);
                }
                Release_Owned_Pointer_Base(reinterpret_cast<void**>(&name));
                if (!token || !destination) return true;
            } else {
                Clear_Pair16_Base(&name);
                Assign_Registered_Owned_Cstr_CC(&name, static_cast<const std::string*>(Trim_Text_TLS_UT(token)));
                token = Tokenize_In_Place_KJ(&offset, buffer, separators);
                if (!token) {
                    Release_Owned_Pointer_Base(reinterpret_cast<void**>(&name));
                    break;
                }
                const float duration = static_cast<float>(Parse_Real_ABK(token));
                Reference_ABK copied;
                Copy_Registered_String_QE(&copied, &name);
                Append_Timed_Reference_TC(destination, &copied, duration);
                token = Tokenize_In_Place_KJ(&offset, buffer, separators);
                Release_Owned_Pointer_Base(reinterpret_cast<void**>(&name));
            }
        }
        return true;
    }
    case 0x3b: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        game_stl::String key;game_stl::Construct_Empty(&key);
        struct Cleanup{game_stl::String& Value;~Cleanup(){game_stl::Tidy(&Value);}} key_cleanup{key};
        Assign_String_TA(&key,token,std::strlen(token));
        token = Token_ABK(nullptr, separators);
        if (token) {
            game_stl::String mapped;game_stl::Construct_Empty(&mapped);
            Cleanup mapped_cleanup{mapped};
            Assign_String_TA(&mapped,token,std::strlen(token));
            std::int32_t index = -1;
            bool stop = false;
            if (Lookup_Name_ABK(0x140b31050, &key, &index) == 1) {
                if (!destination) stop = true;
                else Append_Registered_Text_PP(Name_Reference_Value_QQ(destination, &index), &mapped);
            }
            if (!stop) {
                const auto crc = crc32_bytes_Entry(key.c_str(),static_cast<std::uint32_t>(key.Size),0);
                index = Find_Int_Index(engine::config::Game_Constants_Field<void,0x0>(),static_cast<std::int32_t>(crc));
                if (index >= 0 && destination) {
                    index += 0x18;
                    Append_Registered_Text_PP(Name_Reference_Value_QQ(destination, &index), &mapped);
                }
            }
        }
        return true;
    }
    case 0x3c: case 0x3d: case 0x4f: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        game_stl::String key;game_stl::Construct_Empty(&key);
        struct Cleanup{game_stl::String& Key;~Cleanup(){game_stl::Tidy(&Key);}} cleanup{key};
        Assign_String_TA(&key,token,std::strlen(token));
        token = Token_ABK(nullptr, separators);
        if (token) {
            if (member_type == 0x3d) {
                const float weight = static_cast<float>(Parse_Real_ABK(token));
                if (first) Clear_List32_QE(destination);
                std::uint64_t id = 0;
                if (Lookup_Name_ABK(0x140b31020, &key, &id) == 1) {
                    Qword_Float_ABK record;
                    record.Key = id;
                    record.Value = weight;
                    Append_Pair16_IL(destination,&record);
                }
            } else {
                const std::int32_t number = Parse_Integer_ABK(token);
                if (member_type == 0x3c) {
                    if (destination) {
                        String_Int_ABK record;
                        leaf_dx::Copy_String_Store_Dword_20(&record, &key, &number);
                        struct Record_Cleanup {String_Int_ABK& Record;~Record_Cleanup(){game_stl::Tidy(&Record.Text);}} record_cleanup{record};
                        Move_Append_Keyed_Text_ST(destination, &record);
                    }
                } else {
                    if (first) leaf::Clear_String_Int_List_IL(destination);
                    String_Int_ABK record;
                    leaf_dx::Construct_String_Int_Record(&record);
                    struct Record_Cleanup {String_Int_ABK& Record;~Record_Cleanup(){game_stl::Tidy(&Record.Text);}} record_cleanup{record};
                    Assign_String_UA(&record.Text, &key);
                    record.Value = number;
                    Append_String_Int_List_QE(destination, &record);
                }
            }
        }
        return true;
    }
    case 0x44: {
        void* weighted = scalar->Pointer;
        if (!weighted) return true;
        if (first) leaf_dy::Release_Owned_Records_And_Clear(weighted);
        std::int32_t offset = 0;
        const char comma[2] = {',', 0};
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Tokenize_In_Place_KJ(&offset, buffer, comma);
        while (token) {
            game_stl::String key;game_stl::Construct_Empty(&key);
            struct Cleanup{game_stl::String& Key;~Cleanup(){game_stl::Tidy(&Key);}} cleanup{key};
            Copy_String_Construct(&key, Trim_Text_TLS_UT(token));
            token = Tokenize_In_Place_KJ(&offset, buffer, comma);
            if (!token) {
                const char* key_text = key.c_str();
                Debug_Printf("Missing weight value mapping type/category %s in weighted type list %s\012", key_text, member->Name);
                return true;
            }
            const double weight = static_cast<double>(static_cast<float>(Parse_Real_ABK(token)));
            Append_Owned_Value_TZ(scalar->Pointer, &key, weight);
            token = Tokenize_In_Place_KJ(&offset, buffer, comma);
        }
        return true;
    }
    case 0x45: case 0x48: {
        if (!member->Converter || !*member->Converter) {
            Debug_Printf("Class data member %s corresponds to an conversion type, but has no conversion object!\012", member->Name);
            return false;
        }
        void* converter = *member->Converter;
        if (first) {
            if (member_type == 0x45) {
                auto* vector = reinterpret_cast<game_stl::Vector<std::uint32_t>*>(destination);
                vector->Last = vector->First;
            } else foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(destination));
        }
        if (member_type == 0x45 && text->Size >= 0x2000) return true;
        std::strcpy(buffer,text->c_str());
        std::int32_t offset = 0;
        const char comma[2] = {',', 0};
        char* token = Tokenize_In_Place_KJ(&offset, buffer, comma);
        while (token) {
            std::uint64_t converted = 0;
            game_stl::String key;game_stl::Construct_Empty(&key);
            struct Cleanup{game_stl::String* Text;~Cleanup(){game_stl::Tidy(Text);}} cleanup{&key};
            Copy_String_Construct(&key, Trim_Text_TLS_UT(token));
            const bool ok = Convert_Text_ABK(converter, &key, &converted);
            if (!ok) {
                Debug_Printf("Error: Class data member <%s>: Failed to convert value (%s)!\012", member->Name, token);
                if (member_type == 0x48) {
                    game_stl::Tidy(&key);
                    return true;
                }
            } else if (member_type == 0x45) {
                const auto number = static_cast<std::uint32_t>(converted);
                Append_Dword_UA(destination, &number);
            } else {
                token = Tokenize_In_Place_KJ(&offset, buffer, comma);
                if (!token) {
                    game_stl::Tidy(&key);
                    return true;
                }
                Qword_Float_ABK record;
                record.Key = converted;
                record.Value = static_cast<float>(Parse_Real_ABK(token));
                Insert_Result_ABK result;
                // Native140515aa0 stores the four raw float bytes at node+0x18;
                // reuse the identical owned uint64-key/dword-payload map.
                foundation::Insert_Identity_Dword(destination, &result, &record);
            }
            token = Tokenize_In_Place_KJ(&offset, buffer, comma);
            game_stl::Tidy(&key);
        }
        return true;
    }
    case 0x46: {
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        Reference_ABK key;
        Clear_Pair16_Base(&key);
        struct Reference_Guard {void* Value;~Reference_Guard(){foundation::Destroy_Name_Reference(Value);}} key_guard{&key};
        {
            game_stl::String name;
            Construct_C_String_TY(&name, token);
            struct String_Guard {game_stl::String* Value;~String_Guard(){game_stl::Tidy(Value);}} name_guard{&name};
            Assign_Registered_Owned_Cstr_CC(&key, reinterpret_cast<const std::string*>(&name));
        }
        token = Token_ABK(nullptr, separators);
        if (token) {
            std::int32_t number = Parse_Integer_ABK(token);
            if (destination) {
                Reference_Int_ABK record;
                leaf_dx::Call_1404c3d60_Store_Dword_10(&record, &key, &number);
                Reference_Guard record_guard{&record.Reference};
                Append_Name_Value_UC(destination, &record);
            }
        }
        return true;
    }
    case 0x51: {
        if (!destination) return true;
        auto* vector = reinterpret_cast<game_stl::Vector<std::uint32_t>*>(destination);
        if (first) vector->Last = vector->First;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        while (token) {
            game_stl::String name;
            Construct_C_String_TY(&name, token);
            struct Name_Cleanup {game_stl::String& Name;~Name_Cleanup(){game_stl::Tidy(&Name);}} cleanup{name};
            const auto type = static_cast<std::uint32_t>(Classify_Weapon_Type_Name_Entry(&name));
            Push_Dword_TX(destination, &type);
            token = Token_ABK(nullptr, separators);
        }
        return true;
    }
    case 0x53: {
        auto* breaks = reinterpret_cast<game_stl::Vector<std::uint32_t>*>(reinterpret_cast<std::uintptr_t>(object) + member->Auxiliary_Offset);
        const char* pipe_separators = " ,\t\n\r|";
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, pipe_separators);
        std::ptrdiff_t previous = 0;
        while (token) {
            const auto count = reinterpret_cast<DynamicVectorClass<Reference_ABK>*>(destination)->ActiveCount;
            const auto position = token - buffer;
            const auto old_break_count=breaks->First?breaks->size():0;
            if (count > 0 && previous < position) {
                do {
                    if (text->c_str()[previous] == '|') {
                        const auto index = static_cast<std::uint32_t>(count - 1);
                        if (breaks->Last == breaks->End) Insert_Dword_Reallocate_TA(breaks, breaks->Last, &index);
                        else { *breaks->Last = index; ++breaks->Last; }
                        break;
                    }
                    ++previous;
                } while (previous < position);
            }
            game_stl::String item;
            Construct_Empty_Text_ABK(&item);
            struct Cleanup{game_stl::String& Value;~Cleanup(){game_stl::Tidy(&Value);}} cleanup{item};
            previous = static_cast<std::ptrdiff_t>(std::strlen(token)) + position;
            try{Assign_Text_ABK(&item, token);Append_Registered_Text_PP(destination, &item);}
            catch(...){breaks->Last=breaks->First?breaks->First+old_break_count:nullptr;throw;}
            token = Token_ABK(nullptr, pipe_separators);
        }
        return true;
    }
    case 0x32: {
        // Native07da Ship_Class table;case-insensitive scan keeps unknown values unchanged.
        static constexpr Name_Enum_ABK entries[]={{"fighter",0,0},{"bomber",1,0},{"corvette",3,0},{"frigate",4,0},{"capital",5,0},{"super",6,0},{"transport",2,0},{"infantry",0,0},{"tank",4,0},{"artillery",2,0},{"walker",5,0}};
        for (unsigned i = 0; i < 11; ++i) {
            if (Compare_No_Case_ABK(entries[i].Name, text->c_str()) == 0) {
                scalar->Integer = entries[i].Value;
                break;
            }
        }
        return true;
    }
    case 0x37: {
        if(first)engine::resources::Clear_Campaign_Starting_Forces(destination);
        Three_Text_ABK record;Construct_Three_String_Record_IK(&record);
        struct Cleanup{Three_Text_ABK& Record;~Cleanup(){Clear_Three_Strings_KZ_Entry(&Record);}}cleanup{record};
        if(text->Size<0x2000){
            std::strcpy(buffer,text->c_str());char* token=Token_ABK(buffer,separators);
            if(token){Assign_Text_ABK(&record.Third,token);token=Token_ABK(nullptr,separators);
                if(token){Assign_Text_ABK(&record.First,token);token=Token_ABK(nullptr,separators);
                    if(token){Assign_Text_ABK(&record.Second,token);auto* vector=reinterpret_cast<DynamicVectorClass<Three_Text_ABK>*>(destination);const auto count=vector->ActiveCount;
                        auto* out=Append_Dynamic_Slot_ABK(vector,Resize_Triple_Text_Array_UK);
                        try{Copy_Text_Triple_TY(out,&record);}
                        catch(...){Clear_Three_Strings_KZ_Entry(out);vector->ActiveCount=count;throw;}
                    }
                }
            }
        }
        return true;
    }
    case 0x3a: return !destination||engine::modes::Append_Action_Children(cursor,*reinterpret_cast<game_stl::Vector<void*>*>(destination),first);
    case 0x38: case 0x39: return !destination||engine::abilities::Append_Children(cursor,*reinterpret_cast<game_stl::Vector<void*>*>(destination),first);
    case 0x3e: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        game_stl::String first_text;
        Construct_C_String_TY(&first_text, token);
        struct Text_Cleanup {game_stl::String& Text;~Text_Cleanup(){game_stl::Tidy(&Text);}} first_cleanup{first_text};
        token = Token_ABK(nullptr, separators);
        if (token) {
            game_stl::String second_text;
            Construct_C_String_TY(&second_text, token);
            Text_Cleanup second_cleanup{second_text};
            token = Token_ABK(nullptr, separators);
            if (token) {
                const float number = static_cast<float>(std::atof(token));
                Ambient_ABK record;
                Construct_Empty_Text_ABK(&record.First);Construct_Empty_Text_ABK(&record.Second);
                struct Pair_Cleanup {Ambient_ABK& Record;~Pair_Cleanup(){game_stl::Tidy(&Record.Second);game_stl::Tidy(&Record.First);}} record_cleanup{record};
                Assign_String_UA(&record.First, &first_text);
                Assign_String_UA(&record.Second, &second_text);
                record.Values[0] = number;
                Append_Name_Pair_SX(destination, &record);
            }
        }
        return true;
    }
    case 0x3f: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        if (buffer[0] == '"') {
            char* interior = buffer + 1;
            const std::size_t length = std::strlen(interior);
            if (interior[static_cast<std::ptrdiff_t>(length) - 1] == '"') {
                interior[static_cast<std::ptrdiff_t>(length) - 1] = 0;
                game_stl::String item;
                Construct_C_String_TY(&item, interior);
                Append_Dynamic_String_UB(destination, &item);
                Tidy_String_Member_Entry(&item);
            }
        }
        return true;
    }
    case 0x40: case 0x41: case 0x42: {
        if (text->Size >= 0x2000) return true;
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        const auto index = static_cast<std::uint32_t>(member_type == 0x40 ? Find_Name_Index_CaseInsensitive(token) : foundation::Find_Hardpoint_Type(token));
        token = Token_ABK(nullptr, separators);
        if (!token || index == 0xffffffff) return true;
        if (member_type == 0x40) {
            if (index < 11) {
                auto* out = reinterpret_cast<game_stl::String*>(destination) + index;
                if (out) Assign_Text_ABK(out, token);
            }
        } else if (index < 13) {
            if (member_type == 0x41) {
                auto* out = reinterpret_cast<DynamicVectorClass<game_stl::String>*>(destination) + index;
                if (out) {
                    game_stl::String item;
                    Construct_Empty_Text_ABK(&item);
                    struct Text_Cleanup { game_stl::String* Text; ~Text_Cleanup(){ game_stl::Tidy(Text); } } cleanup{&item};
                    Assign_Text_ABK(&item, token);
                    Append_Dynamic_String_UB(out, &item);
                }
            } else {
                auto* out = reinterpret_cast<Reference_ABK*>(destination) + index;
                if (out) foundation::Assign_Owned_C_String(out, token);
            }
        }
        return true;
    }
    case 0x49: {
        char name[0x80]; // rbp+70 through rbp+f0 (the next local)
        std::strcpy(name, text->c_str());
        Uppercase_ABK(name);
        std::int32_t result = -1;
        game_stl::String key;
        Construct_C_String_TY(&key, name);
        Lookup_Name_ABK(0x140b310c0, &key, &result);
        Tidy_String_Member_Entry(&key);
        scalar->Integer = result;
        return true;
    }
    case 0x4a: case 0x4b: {
        game_stl::String copy;
        Copy_String_Construct(&copy, text);
        struct Copy_Cleanup {game_stl::String& Text;~Copy_Cleanup(){game_stl::Tidy(&Text);}} cleanup{copy};
        std::int32_t result;
        if (member_type == 0x4a) result = Classify_Weapon_Type_Name_Entry(&copy);
        else {
            game_stl::String argument;
            result = static_cast<std::int32_t>(Consume_Render_Mode_CF(Copy_String_Construct(&argument, &copy)));
        }
        scalar->Integer = result;
        return true;
    }
    case 0x4c: case 0x4d: case 0x4e: case 0x52: {
        std::strcpy(buffer, text->c_str());
        char* token = Token_ABK(buffer, separators);
        if (!token) return true;
        char name[0x180]; // rbp-90 through the main input buffer at rbp+f0
        std::strcpy(name, token);
        Uppercase_ABK(name);
        if (member_type == 0x4c) {
            std::int32_t index = 0;
            game_stl::String key;
            Construct_Empty_Text_ABK(&key);
            Assign_Text_ABK(&key, name);
            Lookup_Name_ABK(0x140b310c0, &key, &index);
            if (key.Capacity >= 16) game_stl::Deallocate_Bytes(key.Pointer, key.Capacity + 1);
            if (index < 0x4d) {
                token = Token_ABK(nullptr, separators);
                if (token) foundation::Assign_Owned_C_String(reinterpret_cast<Reference_ABK*>(destination) + index, token);
            }
            return true;
        }
        static const Name_Enum_ABK modifiers[]={{"WEAPON_DELAY_MULTIPLIER",1,0},{"SHIELD_REGEN_MULTIPLIER",2,0},{"SHIELD_REGEN_INTERVAL_MULTIPLIER",3,0},{"ENERGY_REGEN_MULTIPLIER",4,0},{"ENERGY_REGEN_INTERVAL_MULTIPLIER",5,0},{"SPEED_MULTIPLIER",6,0},{"TAKE_DAMAGE_MULTIPLIER",7,0},{"CAUSE_DAMAGE_MULTIPLIER",8,0},{"FIRE_RATE_MULTIPLIER",9,0},{"SCATTER_RADIUS_MULTIPLIER",10,0},{"TARGET_SPEED_MULTIPLIER",11,0},{"TARGET_TAKE_DAMAGE_MULTIPLIER",12,0}};
        static const Name_Enum_ABK flags[]={{"WEAPONS_ENABLED_FLAG",1,0},{"CAN_BE_SQUASHED",2,0},{"ALLOW_TARGET_DIMINISHING_FIREPOWER",3,0}};
        static const Name_Enum_ABK combat_modifiers[]={{"COMBAT_MOD_DEFENSE",1,0},{"COMBAT_MOD_DAMAGE",2,0},{"COMBAT_MOD_HEALTH",3,0},{"COMBAT_MOD_SHIELD",4,0},{"COMBAT_MOD_ENERGY",5,0},{"COMBAT_MOD_SPEED",6,0},{"COMBAT_MOD_FIRE_RATE",7,0},{"COMBAT_MOD_FOW_REVEAL_RANGE",8,0},{"COMBAT_MOD_FIRE_RANGE",9,0},{"COMBAT_MOD_ABILITY_RECHARGE_TIME",10,0},{"COMBAT_MOD_TACTICAL_BUILD_TIME",11,0}};
        const unsigned count=member_type==0x4d?12u:member_type==0x4e?3u:11u;
        const auto* entries=member_type==0x4d?modifiers:member_type==0x4e?flags:combat_modifiers;
        std::int32_t index = 4;
        unsigned i = 0;
        for (; i < count; ++i) {
            if (Compare_No_Case_ABK(entries[i].Name, name) == 0) { index = entries[i].Value; break; }
        }
        if (member_type == 0x52) {
            if (i < count && index > 0) scalar->Integer = index;
            return true;
        }
        if ((member_type == 0x4d && i == count) || index >= 13 || !destination) return true;
        token = Token_ABK(nullptr, separators);
        if (!token) return true;
        std::strcpy(name, token);
        Uppercase_ABK(name);
        if (member_type == 0x4d) {
            if (static_cast<std::uint32_t>(index) < 13) {
                foundation::scanning::Narrow(token,"%f",reinterpret_cast<float*>(destination)+index);
            }
        } else if (static_cast<std::uint32_t>(index) < 4) {
            // The flags follow thirteen float modifiers at +34.
            struct Modifiers { float Values[13]; std::uint8_t Flags[4]; };
            static_assert(offsetof(Modifiers, Values) == 0);
            static_assert(offsetof(Modifiers, Flags) == 0x34);
            const char c = token[0];
            reinterpret_cast<Modifiers*>(destination)->Flags[index] = c == '1' || c == 'T' || c == 't' || c == 'Y' || c == 'y';
        }
        return true;
    }
    case 0x50: {
        // Signature from call sites 14051a3e3 / 14051a3f5: rcx object,
        // edx boolean, and untouched entry r8 (text) / r9 (cursor).
        using Set = void (*)(void*, std::uint32_t, const void*, void*);
        reinterpret_cast<Set>(member->Member)(object, Parse_Boolean_ABK(text) ? 1u : 0u, text, cursor);
        return true;
    }
    default:
        return false;
    }
}
} // namespace leaf

REIMPL_REPLACE(0x14051a280, leaf::Convert_Database_Member_ABK);
