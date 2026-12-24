// Recovered descending float-key introsort, including original NaN/tie branches.
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "core/hook.hpp"
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <utility>
namespace {
std::int64_t Span_Bytes_VQ(const void* first, const void* last) {
    return static_cast<std::int64_t>((reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first)) &
                                     ~std::uintptr_t{7});
}

template <class T, class Partition, class Recurse, class Small, class Heap>
void Sort_Unchecked_VQ(T* first, T* last, std::int64_t ideal, Partition partition, Recurse recurse, Small small, Heap heap) {
    for (;;) {
        if (Span_Bytes_VQ(first, last) <= 0x100) {
            small(first, last);
            return;
        }
        if (ideal <= 0) {
            heap(first, last);
            return;
        }
        T* middle[2];
        partition(middle, first, last);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (Span_Bytes_VQ(first, middle[0]) < Span_Bytes_VQ(middle[1], last)) {
            recurse(first, middle[0], ideal);
            first = middle[1];
        } else {
            recurse(middle[1], last, ideal);
            last = middle[0];
        }
    }
}

// ---- 8-byte key pairs -----------------------------------------------------------------

// Record of the 8-byte sorts: a 32-bit payload and the float key at +4.
struct Key_Pair_VQ {
    std::uint32_t Value_00;
    float Key_04;
};
static_assert(sizeof(Key_Pair_VQ) == 8);
static_assert(offsetof(Key_Pair_VQ, Key_04) == 4);

// Inlined insertion sort: a value that goes before the first element moves the whole
// prefix up one (memmove); otherwise it walks down while `shift` holds.
template <class Front, class Shift>
void Insertion_Sort_Keys_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, Front front, Shift shift) {
    if (first == last) return;
    for (Key_Pair_VQ* next = first + 1; next != last; ++next) {
        const Key_Pair_VQ value = *next;
        if (front(value, *first)) {
            std::memmove(first + 1, first, static_cast<std::size_t>(reinterpret_cast<std::uint8_t*>(next) -
                                                                    reinterpret_cast<std::uint8_t*>(first)));
            *first = value;
        } else {
            Key_Pair_VQ* hole = next;
            while (shift(value, hole[-1])) {
                *hole = hole[-1];
                --hole;
            }
            *hole = value;
        }
    }
}

// Inlined heap adjust: the hole moves to the child `take_left` picks down to the bottom,
// then the value rises while `rises(value, parent)` holds.
template <class TakeLeft, class Rises>
void Adjust_Key_Heap_VQ(Key_Pair_VQ* first, std::int64_t hole, std::int64_t length, Key_Pair_VQ value, TakeLeft take_left,
                        Rises rises) {
    const std::int64_t top = hole;
    const std::int64_t bottom = (length - 1) >> 1;
    while (hole < bottom) {
        const std::int64_t left = hole * 2 + 1;
        const std::int64_t child = take_left(first[left], first[left + 1]) ? left : left + 1;
        first[hole] = first[child];
        hole = child;
    }
    if (hole == bottom && (length & 1) == 0) {
        first[hole] = first[length - 1];
        hole = length - 1;
    }
    while (top < hole) {
        const std::int64_t parent = (hole - 1) >> 1;
        if (!rises(value, first[parent])) break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

template <class TakeLeft, class Rises>
void Make_Key_Heap_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, TakeLeft take_left, Rises rises) {
    const std::int64_t length = last - first;
    for (std::int64_t start = length >> 1; start > 0;) {
        --start;
        Adjust_Key_Heap_VQ(first, start, length, first[start], take_left, rises);
    }
}

// Inlined sort-heap phase: the last element is swapped out for the root and the heap is
// re-adjusted from the root, while at least two elements remain.
template <class TakeLeft, class Rises>
void Sort_Key_Heap_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, TakeLeft take_left, Rises rises) {
    if (last - first < 2) return;
    for (Key_Pair_VQ* position = last - 1;;) {
        const Key_Pair_VQ value = *position;
        *position = *first;
        Adjust_Key_Heap_VQ(first, 0, position - first, value, take_left, rises);
        --position;
        if (Span_Bytes_VQ(first, position + 1) < 0x10) break;
    }
}

struct Partition_Value_LI { std::uint32_t Payload; float Key; };
static_assert(sizeof(Partition_Value_LI) == 8);
static_assert(offsetof(Partition_Value_LI, Payload) == 0);
static_assert(offsetof(Partition_Value_LI, Key) == 4);
struct Partition_Object_LI { std::uint8_t Unknown[0x28]; float Key; };
static_assert(offsetof(Partition_Object_LI, Key) == 0x28);
struct Partition_Bounds_LI { void* First; void* Last; };
static_assert(offsetof(Partition_Bounds_LI, First) == 0);
static_assert(offsetof(Partition_Bounds_LI, Last) == 8);
float Partition_Key_LI(const Partition_Value_LI& value) { return value.Key; }
float Partition_Key_LI(Partition_Object_LI* value) { return value->Key; }

template <class T> void Exchange_Partition_LI(T* first, T* second) {
    T value = *first;
    *first = *second;
    *second = value;
}

enum class Partition_Order_LI { Descending, Ascending_Qword, Ascending_Pair };

// Keep the four-element scan: the qword ascending instantiation uses JB in
// this scan but JA in its scalar remainder, making their NaN paths differ.
template <Partition_Order_LI Order, class T, class Median>
void* Partition_Equal_LI(void* result, T* first, T* last, Median median) {
    T* pivot_first = first + ((last - first) >> 1);
    median(first, pivot_first, last - 1);
    T* pivot_last = pivot_first + 1;
    auto unequal = [](float a, float b) {
        if constexpr (Order == Partition_Order_LI::Ascending_Pair) {
            return !(a >= b) || !(b >= a);
        } else {
            return a > b || b > a;
        }
    };
    while (first < pivot_first && !unequal(Partition_Key_LI(pivot_first[-1]), Partition_Key_LI(*pivot_first))) --pivot_first;
    while (pivot_last < last && !unequal(Partition_Key_LI(*pivot_last), Partition_Key_LI(*pivot_first))) ++pivot_last;
    T* left = pivot_first;
    T* right = pivot_last;
    for (;;) {
        auto inspect_right = [&](bool unrolled) {
            (void)unrolled;
            const float pivot = Partition_Key_LI(*pivot_first);
            const float key = Partition_Key_LI(*right);
            bool skip;
            bool stop;
            if constexpr (Order == Partition_Order_LI::Descending) {
                skip = pivot > key;
                stop = key > pivot;
            } else if constexpr (Order == Partition_Order_LI::Ascending_Pair) {
                skip = !(pivot >= key);
                stop = !(key >= pivot);
            } else {
                skip = unrolled ? !(pivot >= key) : key > pivot;
                stop = pivot > key;
            }
            if (skip) return false;
            if (stop) return true;
            if (pivot_last != right) Exchange_Partition_LI(pivot_last, right);
            ++pivot_last;
            return false;
        };
        bool stopped = false;
        if (last - right >= 4) {
            do {
                for (unsigned i = 0; i < 4; ++i) {
                    if (inspect_right(true)) { stopped = true; break; }
                    ++right;
                }
                if (stopped) break;
            } while (last - right > 3);
        }
        if (!stopped) {
            while (right < last) {
                if (inspect_right(false)) break;
                ++right;
            }
        }
        while (first < left) {
            const float key = Partition_Key_LI(left[-1]);
            const float pivot = Partition_Key_LI(*pivot_first);
            bool skip;
            bool stop;
            if constexpr (Order == Partition_Order_LI::Descending) {
                skip = key > pivot;
                stop = pivot > key;
            } else if constexpr (Order == Partition_Order_LI::Ascending_Pair) {
                skip = !(key >= pivot);
                stop = !(pivot >= key);
            } else {
                skip = pivot > key;
                stop = key > pivot;
            }
            if (!skip) {
                if (stop) break;
                --pivot_first;
                if (pivot_first != left - 1) Exchange_Partition_LI(pivot_first, left - 1);
            }
            --left;
        }
        if (left == first) {
            if (right == last) {
                auto* bounds = static_cast<Partition_Bounds_LI*>(result);
                bounds->First = pivot_first;
                bounds->Last = pivot_last;
                return result;
            }
            if (pivot_last != right) Exchange_Partition_LI(pivot_first, pivot_last);
            ++pivot_last;
            Exchange_Partition_LI(pivot_first, right);
            ++pivot_first;
            ++right;
        } else {
            --left;
            if (right == last) {
                --pivot_first;
                if (left != pivot_first) Exchange_Partition_LI(left, pivot_first);
                --pivot_last;
                Exchange_Partition_LI(pivot_first, pivot_last);
            } else {
                Exchange_Partition_LI(right, left);
                ++right;
            }
        }
    }
}

void Descending_Triple(Key_Pair_VQ* a, Key_Pair_VQ* b, Key_Pair_VQ* c) {
    if (b->Key_04 > a->Key_04) std::swap(*a, *b);
    if (!(b->Key_04 >= c->Key_04)) {
        std::swap(*b, *c);
        if (!(a->Key_04 >= b->Key_04)) std::swap(*a, *b);
    }
}
}
namespace leaf {
void Median_Descending_KV(void* first, void* middle, void* last) {
    auto* a = static_cast<Key_Pair_VQ*>(first);
    auto* b = static_cast<Key_Pair_VQ*>(middle);
    auto* c = static_cast<Key_Pair_VQ*>(last);
    const auto distance = c - a;
    if (distance > 40) {
        const auto step = (distance + 1) >> 3;
        Descending_Triple(a, a + step, a + step * 2);
        Descending_Triple(b - step, b, b + step);
        Descending_Triple(c - step * 2, c - step, c);
        Descending_Triple(a + step, b, c - step);
    } else Descending_Triple(a, b, c);
}
REIMPL_REPLACE(0x14016c190, leaf::Median_Descending_KV);

void* Partition_Descending_Values_LI(void* result, void* first, void* last) {
    return Partition_Equal_LI<Partition_Order_LI::Descending>(result, static_cast<Partition_Value_LI*>(first), static_cast<Partition_Value_LI*>(last), Median_Descending_KV);
}
REIMPL_REPLACE(0x14016cbf0, leaf::Partition_Descending_Values_LI);
void Sort_Descending_Key_Pairs_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred) {
    const auto take_left = [](const Key_Pair_VQ& left, const Key_Pair_VQ& right) { return right.Key_04 > left.Key_04; };
    const auto rises = [](const Key_Pair_VQ& value, const Key_Pair_VQ& parent) { return !(value.Key_04 >= parent.Key_04); };
    Sort_Unchecked_VQ(
        static_cast<Key_Pair_VQ*>(first), static_cast<Key_Pair_VQ*>(last), ideal,
        [](Key_Pair_VQ** middle, Key_Pair_VQ* a, Key_Pair_VQ* b) { leaf::Partition_Descending_Values_LI(middle, a, b); },
        [pred](Key_Pair_VQ* a, Key_Pair_VQ* b, std::int64_t next) { Sort_Descending_Key_Pairs_VQ(a, b, next, pred); },
        [](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Insertion_Sort_Keys_VQ(
                a, b, [](const Key_Pair_VQ& value, const Key_Pair_VQ& head) { return value.Key_04 > head.Key_04; },
                [](const Key_Pair_VQ& value, const Key_Pair_VQ& previous) { return value.Key_04 > previous.Key_04; });
        },
        [&](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Make_Key_Heap_VQ(a, b, take_left, rises);
            Sort_Key_Heap_VQ(a, b, take_left, rises);
        });
}
REIMPL_REPLACE(0x14016e1c0, leaf::Sort_Descending_Key_Pairs_VQ);

}
