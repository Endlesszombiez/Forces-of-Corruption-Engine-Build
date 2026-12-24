#pragma once
#include <array>
#include <cstdint>
#include <cmath>
#include <limits>

namespace engine::production {
// Production chunks 14 and 15 each store parallel 4-byte columns. A micro
// chunk's unsigned byte length can hold at most 63 entries per column.
struct Saved_Queue {
    static constexpr int Capacity = 255 / 4;
    std::int32_t Count = 0;
    std::uint32_t Type[Capacity], Player[Capacity], Flags[Capacity];
    float Time[Capacity], Span[Capacity], Remaining[Capacity], Cost[Capacity];
    std::int32_t Building[Capacity];

    bool Valid_Count() const { return Count >= 0 && Count <= Capacity; }

    // The head's billed remainder is sampled during the update. Its running
    // clock can already be one frame closer to completion at save time.
    // Waiting entries and spans sampled against a different mode's clock
    // must not acquire elapsed time on load.
    std::int32_t Restore_Ticks(int index, int rate, std::int32_t fallback) const {
        if (index != 0 || rate <= 0) return fallback;
        const double span = static_cast<double>(Span[0]) * rate;
        const double remaining = static_cast<double>(Remaining[0]) * rate;
        const double ticks = std::round(span);
        if (span >= 0 && ticks <= std::numeric_limits<std::int32_t>::max() &&
            std::abs(span - ticks) < 0.001 && std::abs(remaining - ticks - 1) < 0.001)
            return static_cast<std::int32_t>(ticks);
        return fallback;
    }

    template<class Writer> bool Write(Writer& writer) {
        auto put = [&](std::uint8_t tag, void* data, int bytes) {
            if (!writer.Begin_Micro_Chunk(tag)) return false;
            const bool wrote = writer.Write(data, bytes, nullptr);
            return writer.End_Micro_Chunk() && wrote;
        };
        if (!Valid_Count() || !put(0, &Count, 4)) return false;
        if (!Count) return true;
        for (auto field : Fields())
            if (!put(field.Tag, field.Data, 4 * Count)) return false;
        return true;
    }

    template<class Reader> bool Read(Reader& reader) {
        bool counted = false;
        auto fields = Fields();
        auto left = reader.Cur_Chunk_Length();
        while (left) {
            if (!reader.Open_Micro_Chunk()) return false;
            const auto tag = reader.Cur_Micro_Chunk_Id();
            const auto bytes = reader.Cur_Micro_Chunk_Length();
            bool valid = bytes + 2 <= left;
            if (tag == 0) {
                valid = valid && !counted && bytes == 4 && reader.Read(&Count, 4, nullptr) && Valid_Count();
                counted = true;
            } else {
                // Skip unknown extensions, but never guess a missing column.
                for (auto& field : fields) {
                    if (field.Tag != tag) continue;
                    valid = valid && counted && !field.Seen && Count > 0 &&
                            bytes == static_cast<unsigned>(4 * Count) && reader.Read(field.Data, 4 * Count, nullptr);
                    field.Seen = true;
                    break;
                }
            }
            if (!reader.Close_Micro_Chunk() || !valid) return false;
            left -= bytes + 2;
        }
        if (Count) for (auto field : fields) if (!field.Seen) return false;
        return counted;
    }

private:
    struct Column { std::uint8_t Tag; void* Data; bool Seen = false; };
    std::array<Column, 8> Fields() {
        return {{{1, Type}, {2, Time}, {3, Span}, {4, Player}, {5, Flags},
                 {8, Remaining}, {11, Cost}, {12, Building}}};
    }
};
}
