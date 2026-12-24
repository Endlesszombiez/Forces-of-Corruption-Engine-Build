#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
namespace {
struct Span18 {
    std::uint8_t* First;
    std::uint8_t* Last;
    std::uint8_t* End;
};
static_assert(sizeof(Span18) == 0x18);

void Destroy_Span18_Impl(Span18* first, Span18* last) {
    if (first == last) return;
    for (Span18* record = first; record != last; ++record) {
        if (record->First == nullptr) continue;
        const std::uint64_t bytes = static_cast<std::uint64_t>(record->End - record->First) & ~std::uint64_t{3};
        game_stl::Deallocate_Bytes(record->First, bytes);
        record->First = nullptr;
        record->Last = nullptr;
        record->End = nullptr;
    }
}

}
namespace leaf {
void Destroy_Span18_Range_Entry(void* first,void* last) {
    Destroy_Span18_Impl(static_cast<Span18*>(first),static_cast<Span18*>(last));
}
REIMPL_REPLACE(0x14050c680,Destroy_Span18_Range_Entry);
}
