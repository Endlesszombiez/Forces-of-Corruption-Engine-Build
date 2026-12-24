#pragma once
#include "game/chunk/chunk_types.hpp"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

namespace engine::saves {
// A space coordinator's constructor ID also selects its attachment refresh
// tick (Update_Movement_Groups_ABI). The base list stores only the next ID,
// and creating the loaded coordinators consumes IDs from that counter.
// Store the original IDs in the same order as the list's child chunks.
class Space_Schedules {
    using Word = std::uint32_t;
    static constexpr Word Limit = 65536;
    static constexpr unsigned Schedule = 0xac;
    std::vector<Word> words; // version, next ID, count, then one ID per coordinator
    bool seen = false;

    static Word Id(const void* coordinator) noexcept {
        Word id;
        std::memcpy(&id, static_cast<const char*>(coordinator) + Schedule, sizeof id);
        return id;
    }

    static bool Valid(const std::vector<Word>& data, Word next, std::size_t count) {
        if (!count || count > Limit || data.size() != count + 3 ||
            data[0] != 1 || data[1] != next || data[2] != count) return false;
        std::vector<Word> sorted(data.begin() + 3, data.end());
        std::sort(sorted.begin(), sorted.end());
        return sorted.back() < next && std::adjacent_find(sorted.begin(), sorted.end()) == sorted.end();
    }

public:
    static constexpr Word Tag = 0x48435346; // FSCH

    template<class Writer>
    static bool Write(Writer& writer, void* const* items, std::size_t count, Word next) {
        if (!count || count > Limit || !items) return true;
        std::vector<Word> data{1, next, static_cast<Word>(count)};
        data.reserve(count + 3);
        for (std::size_t i = 0; i < count; ++i) {
            if (!items[i]) return true;
            data.push_back(Id(items[i]));
        }
        // An unrepresentable list (e.g. after counter wrap) keeps the base format.
        if (!Valid(data, next, count)) return true;
        if (!writer.Begin_Chunk(Tag)) return false;
        const bool wrote = writer.Write(data.data(), static_cast<int>(data.size() * sizeof(Word)), nullptr);
        return writer.End_Chunk() && wrote;
    }

    template<class Reader> bool Read(Reader& reader) {
        const auto size = reader.Cur_Chunk_Length();
        if (seen || size < 4 * sizeof(Word) || size > (Limit + 3) * sizeof(Word) ||
            size % sizeof(Word) || (reader.Headers[reader.Depth - 1].Size & kChunkHasSubchunks)) {
            seen = true;
            words.clear();
            return true; // Close_Chunk skips an unusable optional payload.
        }
        seen = true;
        words.resize(size / sizeof(Word));
        if (reader.Read(words.data(), static_cast<int>(size), nullptr)) return true;
        words.clear();
        return false;
    }

    bool Present() const noexcept { return seen; }

    bool Restore(void* const* items, std::size_t count, Word& next) const {
        // The normal loader allocated consecutive temporary IDs. Validate the
        // whole list, including the original counter, before changing any ID.
        const auto saved = next - static_cast<Word>(count);
        if (!items || !Valid(words, saved, count)) return false;
        for (std::size_t i = 0; i < count; ++i)
            if (!items[i] || Id(items[i]) != saved + static_cast<Word>(i)) return false;
        for (std::size_t i = 0; i < count; ++i)
            std::memcpy(static_cast<char*>(items[i]) + Schedule, &words[i + 3], sizeof(Word));
        next = saved;
        return true;
    }
};
}
