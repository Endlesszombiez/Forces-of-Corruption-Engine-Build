// Leaf group ge: small original routines called from many places. Each
// function below is a same-shape twin of an already recovered routine; the
// differences (a constant, a callee, a field offset) are written out here.
// Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <windows.h>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_gi/leaf_api_gi.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/static_templates.hpp"

namespace {

struct KindObjectGe {
    std::uint8_t Pad0[0x30];
    std::int32_t Kind_30;
};
static_assert(offsetof(KindObjectGe, Kind_30) == 0x30);

struct AxisPairGe {
    float X;
    float Y;
};
struct AxisBoxGe {
    AxisPairGe AxisX;  // +0x00
    AxisPairGe AxisY;  // +0x08
};
static_assert(offsetof(AxisBoxGe, AxisY) == 0x8);

}  // namespace

namespace leaf_ge {

// 0x1401fd240: qsort/bsearch comparator over u32 keys: -1, 0 or 1 by value.
// Same instructions as the recovered compare_archive_checksums (0x140240540).
std::int32_t Compare_Uint32_Pointers(const void* left, const void* right) noexcept {
    const std::uint32_t a = *static_cast<const std::uint32_t*>(left);
    const std::uint32_t b = *static_cast<const std::uint32_t*>(right);
    return a > b ? 1 : (a < b ? -1 : 0);
}
REIMPL_REPLACE(0x1401fd240, leaf_ge::Compare_Uint32_Pointers);

// 0x1401c4980. Original name unknown. For a non-null object of kind 0xb,
// tail-calls 0x1401d1690 (leaf::Reset_List_Scroll_CU) with the object. The
// first argument is unused; the callee returns nothing.
void Dispatch_If_Kind_B_Reset(void* unused, void* object) {
    (void)unused;
    auto* kind_object = static_cast<KindObjectGe*>(object);
    if (kind_object != nullptr && kind_object->Kind_30 == 0xb) {
        leaf::Reset_List_Scroll_CU(object);
    }
}
REIMPL_REPLACE(0x1401c4980, leaf_ge::Dispatch_If_Kind_B_Reset);

// 0x140204e20. Original name unknown. A BitStreamClass method that tail-calls
// Write_CString(value.c_str()) with the same instructions as Write_String
// (0x140204e00). Returns that bool.
bool Write_String_Forward(BitStreamClass* self, const std::string& value) {
    return self->Write_CString(value.c_str());
}
REIMPL_REPLACE(0x140204e20, leaf_ge::Write_String_Forward);

// 0x14020d8f0. Original name unknown. Same as Box_Overlap_Fraction (0x14020d7a0)
// but each of the four projections calls 0x14020d980 (not recovered; takes
// (a, b, direction) and returns float in xmm0) instead of 0x14020d830.
float Box_Overlap_Fraction_Alt(const void* left, const void* right) {
    const auto* a = static_cast<const AxisBoxGe*>(left);
    const auto* b = static_cast<const AxisBoxGe*>(right);
    float best = 1.0f;  // .rdata 0x1407ffaf8
    float candidate = leaf::Overlap_Fraction_Along_Axis(left, right, &a->AxisX.X);
    if (!(candidate > best)) best = candidate;
    candidate = leaf::Overlap_Fraction_Along_Axis(left, right, &a->AxisY.X);
    if (!(candidate > best)) best = candidate;
    candidate = leaf::Overlap_Fraction_Along_Axis(left, right, &b->AxisX.X);
    if (!(candidate > best)) best = candidate;
    candidate = leaf::Overlap_Fraction_Along_Axis(left, right, &b->AxisY.X);
    // COMISS/JBE retains the last candidate when either operand is NaN.
    return candidate > best ? best : candidate;
}
REIMPL_REPLACE(0x14020d8f0, leaf_ge::Box_Overlap_Fraction_Alt);

// Raw callback registrations moved to game/net/callbacks.cpp; raw and packet
// vectors have distinct offsets in PacketHandlerClass.

// 0x14021d610. Original name unknown. Tail-jumps through the import slot
// 0x1407fdbe8 when the handle is non-null (same shape as
// Call_Import_If_Not_Null<0x1407fdb70>, which is the sibling 0x14021d4d0).

// 0x140264c70. Original name unknown. Forwards to the object at +0x48 through
// 0x14013fc40 (void callee) with rdx, r8, r9 passed through, as the sibling
// Forward_To_Field does. A null field returns 0 here.
REIMPL_REPLACE(0x140264c70, (statics::Forward_To_Field<0x48, 0x14013fc40>));

// 0x1402d95e0. Original name unknown. Same as Copy_Pointer_Vector_BS (0x140046190)
// except that the copy's vtable is DynamicVectorClass<const GameObjectTypeClass*>
// (0x1408159d8) instead of 0x140800488.
void* Copy_Object_Type_Pointer_Vector(void* object, const void* source) {
    auto* self = static_cast<DynamicVectorClass<void*>*>(object);
    auto* other = static_cast<const DynamicVectorClass<void*>*>(source);
    reimpl::use_original_vtable(self, 0x1408159d8);
    self->Vector = nullptr;
    self->ActiveCount = 0;
    self->VectorMax = other->VectorMax;
    self->IsAllocated = other->IsAllocated;
    const auto capacity = self->VectorMax;
    if (capacity != 0) {
        const auto count = static_cast<std::size_t>(capacity);
        if (self->IsAllocated) {
            using GetHeap = HANDLE(WINAPI*)();
            using Allocate = LPVOID(WINAPI*)(HANDLE, DWORD, SIZE_T);
            const HANDLE heap = (*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            self->Vector = static_cast<void**>((*reimpl::at<Allocate>(reimpl::Import::KERNEL32_HeapAlloc))(heap, 0, count * 8));
        } else {
            const auto bytes = count > std::numeric_limits<std::size_t>::max() / 8
                ? std::numeric_limits<std::size_t>::max() : count * 8;
            self->Vector = static_cast<void**>(reimpl::call<void*>(0x140769c9c, bytes));
        }
        self->VectorMax = capacity;
        self->ActiveCount = 0;
        for (std::int32_t i = 0; i < other->ActiveCount; ++i) self->Vector[i] = other->Vector[i];
        self->ActiveCount = other->ActiveCount;
    }
    return self;
}
REIMPL_REPLACE(0x1402d95e0, leaf_ge::Copy_Object_Type_Pointer_Vector);

}  // namespace leaf_ge

namespace engine::ui {
void Reset_Listbox_If_Kind11(void* unused,void* object) {
    leaf_ge::Dispatch_If_Kind_B_Reset(unused,object);
}
}
