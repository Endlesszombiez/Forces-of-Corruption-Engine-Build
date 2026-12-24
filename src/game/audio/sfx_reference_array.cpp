#include "game/audio/sfx_reference_array.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <limits>
#include <new>
#include <stdexcept>

namespace {
using Array = audio::SFXReferenceArray;
struct ArrayDispatch { void* (*Destroy)(void*, std::uint32_t); };
const ArrayDispatch kDispatch{audio::Destroy_SFX_Reference_Array};

void Destroy_Cookie_Array(SFXEventReferenceClass* elements) noexcept {
    auto* cookie = reinterpret_cast<std::uint64_t*>(elements) - 1;
    for (auto i = *cookie; i > 0; --i) elements[i - 1].~SFXEventReferenceClass();
    foundation::Deallocate(cookie);
}
// Unlike DynamicArrayStage, sound-reference construction can throw while growing
// its registry, and preserving an array copies every capacity slot, including inactive ones.
class ReferenceArrayStage {
public:
    SFXEventReferenceClass* Elements;
    explicit ReferenceArrayStage(std::uint32_t capacity) {
        auto* cookie = static_cast<std::uint64_t*>(foundation::Allocate(std::size_t(capacity) * 16 + 8));
        *cookie = 0;
        Elements = reinterpret_cast<SFXEventReferenceClass*>(cookie + 1);
        try {
            for (std::uint32_t i = 0; i < capacity; ++i) {
                new (Elements + i) SFXEventReferenceClass;
                ++*cookie;
            }
        } catch (...) {
            Destroy_Cookie_Array(Elements);
            throw;
        }
    }
    ReferenceArrayStage(const ReferenceArrayStage&) = delete;
    ReferenceArrayStage& operator=(const ReferenceArrayStage&) = delete;
    ~ReferenceArrayStage() { if (Elements) Destroy_Cookie_Array(Elements); }
    SFXEventReferenceClass* Release() noexcept {
        auto* result = Elements;
        Elements = nullptr;
        return result;
    }
};
}

namespace audio {
void Bind_SFX_Reference_Array_VTable(void* array) noexcept {
    static_cast<Array*>(array)->VTable = const_cast<ArrayDispatch*>(&kDispatch);
}
void Initialize_SFX_Reference_Array(void* array) noexcept {
    auto* value = static_cast<Array*>(array);
    Bind_SFX_Reference_Array_VTable(array);
    value->Vector = nullptr;
    value->ActiveCount = 0;
    value->VectorMax = 0;
    value->IsAllocated = 0;
}
void Append_SFX_Reference_Array(void* array, const std::string& name) {
    SFXEventReferenceClass reference;
    Set_SFX_Reference_Name(&reference, name);
    auto* value = static_cast<Array*>(array);
    if (value->ActiveCount >= value->VectorMax) {
        const auto capacity = static_cast<std::uint32_t>(value->VectorMax);
        const auto growth = (std::max)(capacity / 10, 10u);
        const auto next = capacity + growth;
        if (next > static_cast<unsigned>((std::numeric_limits<int>::max)() >> 1))
            throw std::length_error("Sound reference array capacity exceeded");
        leaf::Resize_SFX_Reference_Array_OH(value, static_cast<std::int32_t>(next), 0, 1);
    }
    value->Vector[value->ActiveCount] = reference;
    ++value->ActiveCount;
}
void* Destroy_SFX_Reference_Array(void* array, std::uint32_t flags) {
    Bind_SFX_Reference_Array_VTable(array);
    leaf::Clear_SFX_Reference_Array_OE(array);
    if (flags & 1) foundation::Deallocate(array);
    return array;
}
}
REIMPL_REPLACE(0x14033df40, audio::Destroy_SFX_Reference_Array);

void leaf::Clear_SFX_Reference_Array_OE(void* self) {
    auto* array = static_cast<Array*>(self);
    if (!array->Vector) return;
    if (array->IsAllocated) {
        // The recovered heap path is raw storage: no constructors or registration.
        HeapFree(GetProcessHeap(), 0, array->Vector);
    } else {
        Destroy_Cookie_Array(array->Vector);
    }
    array->Vector = nullptr;
    array->VectorMax = 0;
    array->ActiveCount = 0;
}
REIMPL_REPLACE(0x14033e080, leaf::Clear_SFX_Reference_Array_OE);

void leaf::Resize_SFX_Reference_Array_OH(void* self, std::int32_t capacity,
                                      std::uint8_t activate, std::uint8_t preserve) {
    if (capacity < 0 || static_cast<unsigned>(capacity) >
        static_cast<unsigned>((std::numeric_limits<int>::max)() >> 1))
        throw std::length_error("Sound reference array capacity exceeded");
    auto* array = static_cast<Array*>(self);
    if (!capacity) {
        Clear_SFX_Reference_Array_OE(array);
    } else {
        const bool had_data = array->Vector != nullptr;
        const int old_count = array->ActiveCount;
        SFXEventReferenceClass* fresh;
        if (array->IsAllocated) {
            const auto bytes = static_cast<std::size_t>(capacity) * 16;
            fresh = static_cast<SFXEventReferenceClass*>(had_data
                ? HeapReAlloc(GetProcessHeap(), 0, array->Vector, bytes)
                : HeapAlloc(GetProcessHeap(), 0, bytes));
            if (!fresh) throw std::bad_alloc();
        } else {
            ReferenceArrayStage stage(static_cast<std::uint32_t>(capacity));
            if (had_data && preserve) {
                const auto count = (std::min)(capacity, static_cast<int>(array->VectorMax));
                for (int i = 0; i < count; ++i) stage.Elements[i] = array->Vector[i];
            }
            // Only complete construction/copying can retire the previous array.
            if (had_data) Destroy_Cookie_Array(array->Vector);
            fresh = stage.Release();
        }
        array->Vector = fresh;
        array->VectorMax = capacity;
        array->ActiveCount = had_data ? (std::min)(old_count, capacity) : 0;
    }
    if (activate) array->ActiveCount = array->VectorMax;
}
REIMPL_REPLACE(0x14033f050, leaf::Resize_SFX_Reference_Array_OH);
