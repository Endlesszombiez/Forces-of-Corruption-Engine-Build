// Leaf group fl: record copy and element sorting. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/ui/listbox_sort.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

namespace leaf_fl {
namespace {

// ---- 0x1401ca0b0 -----------------------------------------------------------
// Original name unknown. Sorts the three element pointers stored at a, b and c
// with a three-compare network. Every compare calls the comparator held in the
// global at 0x140a79890 (read at run time, the same pointer for all three
// compares) as compare(later, earlier) and swaps the two slots when the result
// is negative. The second compare's first argument is the value of *c read
// before the first swap check; the third reuses that same value.
using ElementCompareFn = std::int32_t (*)(void*, void*);

std::int32_t Compare_Elements(void* first, void* second) {
    return engine::ui::Listbox_Sort_Comparator()(first, second);
}

void Sort_Three_Element_Slots(void** a, void** b, void** c) {
    if (Compare_Elements(*b, *a) < 0) {
        std::swap(*a, *b);
    }
    void* const c_value = *c;
    if (Compare_Elements(c_value, *b) < 0) {
        std::swap(*b, *c);
        // Only after the second swap (fixed in review: the original's
        // third compare is skipped when the second one is not negative).
        if (Compare_Elements(c_value, *a) < 0) {
            std::swap(*a, *b);
        }
    }
}

}  // namespace
}  // namespace leaf_fl


REIMPL_REPLACE(0x1401ca0b0, leaf_fl::Sort_Three_Element_Slots);
namespace leaf_fl {
void Sort_Three_Element_Slots_Entry(void** a,void** b,void** c) {
    Sort_Three_Element_Slots(a,b,c);
}
}
