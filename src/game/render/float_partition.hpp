#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics::sorting_detail {
struct Partition_Value_LI { std::uint32_t Payload; float Key; };
static_assert(sizeof(Partition_Value_LI) == 8);
static_assert(offsetof(Partition_Value_LI, Payload) == 0);
static_assert(offsetof(Partition_Value_LI, Key) == 4);
struct Partition_Object_LI { std::uint8_t Unknown[0x28]; float Key; };
static_assert(offsetof(Partition_Object_LI, Key) == 0x28);
struct Partition_Bounds_LI { void* First; void* Last; };
static_assert(offsetof(Partition_Bounds_LI, First) == 0);
static_assert(offsetof(Partition_Bounds_LI, Last) == 8);
inline float Partition_Key_LI(const Partition_Value_LI& value) { return value.Key; }
inline float Partition_Key_LI(Partition_Object_LI* value) { return value->Key; }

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

}
