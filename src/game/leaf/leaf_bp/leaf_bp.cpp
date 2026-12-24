#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/utf8.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include <windows.h>
#include <bit>
#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"

namespace {
// Original names unknown. Partial layouts describe only recovered fields.
struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34) == 0x30);
static_assert(offsetof(Matrix34, Row) == 0);
struct Vector3 { float X, Y, Z; };
static_assert(offsetof(Vector3, X) == 0);
static_assert(offsetof(Vector3, Y) == 4);
static_assert(offsetof(Vector3, Z) == 8);
static_assert(sizeof(Vector3) == 12);
static_assert(offsetof(DynamicVectorClass<void*>, Vector) == 8);
static_assert(offsetof(DynamicVectorClass<void*>, ActiveCount) == 0x10);
struct Link { Link* Next; Link* Previous; };
struct Membership;
struct ListObject { void* VTable; Membership* Memberships; };
struct Membership { Link Links; Membership* ObjectNext; ListObject* Object; void* List; };
struct MembershipList {
    void* VTable;
    Link Sentinel;
    std::uint8_t Unknown18[0x18];
    std::uint32_t Count;
    std::uint32_t Unknown34;
    std::int32_t Cache;
};
static_assert(offsetof(Link, Next) == 0);
static_assert(offsetof(Link, Previous) == 8);
static_assert(offsetof(ListObject, Memberships) == 8);
static_assert(offsetof(Membership, Links) == 0);
static_assert(offsetof(Membership, ObjectNext) == 0x10);
static_assert(offsetof(Membership, Object) == 0x18);
static_assert(offsetof(Membership, List) == 0x20);
static_assert(sizeof(Membership) == 0x28);
static_assert(offsetof(MembershipList, Sentinel) == 8);
static_assert(offsetof(MembershipList, Count) == 0x30);
static_assert(offsetof(MembershipList, Cache) == 0x38);
struct TextAttribute { const char* Key; const char* Value; };
struct AttributeTable { std::uint8_t Unknown00[0x28]; TextAttribute* Entries; std::int32_t Count; };
struct AttributeView { AttributeTable* Table; void* Valid; };
static_assert(sizeof(TextAttribute) == 0x10);
static_assert(offsetof(TextAttribute, Key) == 0);
static_assert(offsetof(TextAttribute, Value) == 8);
static_assert(offsetof(AttributeTable, Entries) == 0x28);
static_assert(offsetof(AttributeTable, Count) == 0x30);
static_assert(offsetof(AttributeView, Table) == 0);
static_assert(offsetof(AttributeView, Valid) == 8);
struct Entry {
    std::int32_t Id;
    std::uint32_t Unknown04;
    std::string Name;
    std::uint8_t Unknown28[0xb8];
    std::uint8_t Disabled;
    std::uint8_t UnknownE1[0x57];
    float Fade;
};
struct EntryNode { EntryNode* Next; EntryNode* Previous; Entry* Value; };
struct EntryOwner { std::uint8_t Unknown00[0x90]; EntryNode* Head; std::uint64_t Count; };
static_assert(offsetof(Entry, Id) == 0);
static_assert(offsetof(Entry, Name) == 8);
static_assert(offsetof(Entry, Disabled) == 0xe0);
static_assert(offsetof(Entry, Fade) == 0x138);
static_assert(offsetof(EntryNode, Next) == 0);
static_assert(offsetof(EntryNode, Value) == 0x10);
static_assert(offsetof(EntryOwner, Head) == 0x90);
static_assert(offsetof(EntryOwner, Count) == 0x98);
Entry* Find_Enabled_Entry(EntryOwner* self, std::int32_t id) {
    if (self->Count == 0) return nullptr;
    for (EntryNode* node = self->Head->Next; node != self->Head; node = node->Next) {
        Entry* entry = node->Value;
        if (entry->Disabled == 0 && entry->Id == id) return entry;
    }
    return nullptr;
}
template<class T> bool Erase_Element(DynamicVectorClass<T>* self, std::int32_t index) {
    if (index < 0 || index >= self->ActiveCount) return false;
    const int remaining = self->ActiveCount - index - 1;
    if (remaining != 0) {
        if (self->IsAllocated != 0) {
            std::memmove(self->Vector + index, self->Vector + index + 1,
                         static_cast<std::size_t>(remaining) * sizeof(T));
        } else {
            for (int i = 0; i < remaining; ++i) self->Vector[index + i] = self->Vector[index + i + 1];
        }
    }
    --self->ActiveCount;
    return true;
}
}
namespace leaf {

bool Erase_Pointer_Vector_BP(void* self, std::int32_t index) {
    return Erase_Element(static_cast<DynamicVectorClass<void*>*>(self), index);
}
REIMPL_REPLACE(0x1400475e0, Erase_Pointer_Vector_BP);
void Rotate_Matrix_Z_BP(void* object, float radians) {
    auto* self = static_cast<Matrix34*>(object);
    const bool trig = (std::bit_cast<std::uint32_t>(radians) & 0x7f800000u) > 0x1d000000u;
    const float sine = trig ? foundation::Sine(radians) : radians;
    const float cosine = trig ? foundation::Cosine(radians) : 1.0f; // .rdata 1407ffaf8
    for (auto& row : self->Row) {
        const float x = row[0];
        const float y = row[1];
        row[1] = y * cosine - x * sine;
        row[0] = x * cosine + y * sine;
    }
}
REIMPL_REPLACE(0x1400480f0, Rotate_Matrix_Z_BP);
// Shipped0x1401c1d20..1df8:Count0 leaves incoming RAX untouched;rule5 uses0.
// ID miss returns the sentinel;matching name leaves comparison EAX0 unless
// immediate fade forwards its full native RAX. Keep the second name scan.
std::uintptr_t Disable_Entry_By_Id_Result_BP(void* object, std::int32_t id, std::uint8_t defer) {
    auto* self=static_cast<EntryOwner*>(object);
    if(self->Count==0)return 0;
    auto* head=self->Head;auto* first=head->Next;
    for(auto* node=first;node!=head;node=node->Next) {
        auto* found=node->Value;
        if(found->Disabled!=0 || found->Id!=id)continue;
        std::uintptr_t result=reinterpret_cast<std::uintptr_t>(node);
        for(auto* named=first;named!=self->Head;named=named->Next) {
            auto* entry=named->Value;
            if(entry->Disabled!=0)continue;
            const auto compared=foundation::Compare_Case_Insensitive(entry->Name.c_str(),found->Name.c_str());
            result=static_cast<std::uint32_t>(compared);
            if(compared!=0)continue;
            entry=named->Value;if(!entry)return result;
            entry->Disabled=1;
            if(defer==0) {entry->Fade=0.0f;return leaf::Update_Dialog_Fade_OQ(entry);}
            return result;
        }
        return result;
    }
    return reinterpret_cast<std::uintptr_t>(head);
}
void Disable_Entry_By_Id_BP(void* object, std::int32_t id, std::uint8_t defer) {
    static_cast<void>(Disable_Entry_By_Id_Result_BP(object,id,defer));
}
REIMPL_REPLACE(0x1401c1d20, Disable_Entry_By_Id_BP);
std::uint32_t Read_Entry_Wide_Text_BP(void* object, std::int32_t id, const std::string* name, void* output, void* first, void* second, void* third) {
    static_cast<std::wstring*>(output)->clear();
    Entry* entry = Find_Enabled_Entry(static_cast<EntryOwner*>(object), id);
    if (!entry) return 0xffffffffu;
    void* child = Find_Entry_By_Name(entry, name);
    if (!child) return 0xffffffffu;
    return static_cast<std::uint32_t>(leaf::Get_Selected_Player_UP(child, output, first, second, reinterpret_cast<std::uintptr_t *>(third)));
}
REIMPL_REPLACE(0x1401c45d0, Read_Entry_Wide_Text_BP);
void* Construct_Wide_From_UTF8_BP(void* output, const std::string* source) {
    return ::new(output) std::wstring(foundation::UTF8_To_Wide(*source));
}
REIMPL_REPLACE(0x140200870, Construct_Wide_From_UTF8_BP);
bool Erase_Dword_Vector_BP(void* self, std::int32_t index) {
    return Erase_Element(static_cast<DynamicVectorClass<std::uint32_t>*>(self), index);
}
REIMPL_REPLACE(0x1402052a0, Erase_Dword_Vector_BP);
}
