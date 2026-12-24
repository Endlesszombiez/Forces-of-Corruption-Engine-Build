#include "game/story/dialog_runtime.hpp"
#include "game/visibility/grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
// Leaf group eh: counter-table routines, a global list notification, name
// formatting and a forwarder. Original names are unknown; the names describe
// what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"

namespace game {
// 0x140215a30: CRC of bytes bytes at source, seeded with previous.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_eh {
namespace {

// Table object: byte table at +0, word table at +8, byte table at +0x10, an
// element count at +0x20 and a flag byte at +0x50.
struct WordCounterTable {
    std::uint8_t* Bytes00;
    std::uint16_t* Words08;
    std::uint8_t* Bytes10;
    std::uint8_t Unknown18[0x8];
    std::int32_t Count20;
    std::uint8_t Unknown24[0x2c];
    std::uint8_t Flag50;
};
static_assert(offsetof(WordCounterTable, Words08) == 0x8);
static_assert(offsetof(WordCounterTable, Bytes10) == 0x10);
static_assert(offsetof(WordCounterTable, Count20) == 0x20);
static_assert(offsetof(WordCounterTable, Flag50) == 0x50);

// Range of int indices: [Begin00, End08).
struct IndexRange {
    std::int32_t* Begin00;
    std::int32_t* End08;
};
static_assert(sizeof(IndexRange) == 0x10);

// Object whose qword at +0xd8 is formatted into a label.
struct LabelSource {
    std::uint8_t Unknown00[0xd8];
    void* Value_d8;
};
static_assert(offsetof(LabelSource, Value_d8) == 0xd8);

// Object whose first dword is the plot index and whose qword at +0xe0 is
// formatted into the key (int* arithmetic in the original: +0x38 dwords).
struct PlotSource {
    std::int32_t Index00;
    std::uint8_t Unknown04[0xdc];
    void* Value_e0;
};
static_assert(offsetof(PlotSource, Value_e0) == 0xe0);

// Registry manager at 0x140b15418; its sub-object at +0xa0 is passed to
// 0x14032ab70.
struct RegistryManager {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t SubObjectA0;
};
static_assert(offsetof(RegistryManager, SubObjectA0) == 0xa0);

}  // namespace

// 0x1404c0b20. Original name unknown. Forwards to 0x1404c1000 with the fixed
// flags 0, 1, 1, 0 for the stack arguments; the first four arguments (the
// float third) pass through unchanged.
// Native query/selected-counter clear moved to game/visibility/grid.cpp.
// Original clears the word-table entries at each
// index in the range (the word table at +8).
// 0x1404c17f0. For each of the Count20 entries: when
// clear_bytes is zero, the byte tables at +0 and +0x10 are cleared; the word
// table at +8 is always cleared.
void Clear_Table_Entries(WordCounterTable* self, std::uint8_t clear_bytes) {
    for (std::int32_t i = 0; i < self->Count20; ++i) {
        if (clear_bytes == 0) {
            self->Bytes00[i] = 0;
            self->Bytes10[i] = 0;
        }
        self->Words08[i] = 0;
    }
}

// 0x1404c1970. Original name unknown. Decrements every nonzero word counter
// (Count20 of them) and then clears the flag byte at +0x50.
void Decay_Table_And_Clear_Flag50(WordCounterTable* self) {
    for (std::int32_t i = 0; i < self->Count20; ++i) {
        std::uint16_t& counter = self->Words08[i];
        if (counter != 0) {
            counter = static_cast<std::uint16_t>(counter - 1);
        }
    }
    self->Flag50 = 0;
}

// 0x1404c19b0. Original name unknown. Decrements the nonzero word counters at
// each index in the range.
void Decay_Table_At_Indices(WordCounterTable* self, IndexRange* range) {
    for (std::int32_t* index = range->Begin00; index != range->End08; ++index) {
        std::uint16_t& counter = self->Words08[*index];
        if (counter != 0) {
            counter = static_cast<std::uint16_t>(counter - 1);
        }
    }
}

// 0x1404bdf60. Original name unknown. Draws a random integer in [1, 3] from the
// global state at 0x140a13e20 and formats "%s%d" with the qword at +0xd8 and
// that integer into a 32-byte temporary through 0x140048ec0. The original never
// reads the temporary, so the formatted text has no effect here; the call
// sequence (including the draw) is kept. The formatter's count is returned, as
// the original's tail call leaves it in eax.
std::int32_t Format_Unused_Label(LabelSource* self) {
    char buffer[32];
    const std::int32_t choice = foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), 1, 3);
    return static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%s%d", self->Value_d8, choice));
}

// 0x1404c0620. Original name unknown. Formats "Random_Plot_%d" (index - 1)
// into a 32-byte temporary, hashes its characters with the game's CRC
// (0x140215a30 over strlen bytes, seed 0) and passes the hash to the registry
// manager's sub-object (0x14032ab70). The temporary is then released through
// 0x14047ee20, a random choice in [1, 2] is drawn, and "%s%d" of the qword at
// +0xe0 and the choice is formatted into the same temporary, which the original
// never releases. Returns the formatter's count (eax of the tail call).
std::int32_t Format_Random_Plot_Key_And_Notify_Manager(PlotSource* self) {
    char buffer[32];
    static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "Random_Plot_%d", self->Index00 - 1));
    const auto length = static_cast<std::uint32_t>(std::strlen(buffer));
    const std::uint32_t hash = game::crc32_bytes(buffer, length, 0);
    RegistryManager* manager = *engine::modes::Manager_Field<RegistryManager*,0x38>();
    leaf::Erase_Id_KR(&manager->SubObjectA0, hash);
    leaf::Erase_Registered_Name_QE(buffer);
    const std::int32_t choice = foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), 1, 2);
    return static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%s%d", self->Value_e0, choice));
}

}  // namespace leaf_eh



REIMPL_REPLACE(0x1404c17f0, leaf_eh::Clear_Table_Entries);
REIMPL_REPLACE(0x1404c1970, leaf_eh::Decay_Table_And_Clear_Flag50);
REIMPL_REPLACE(0x1404c19b0, leaf_eh::Decay_Table_At_Indices);
REIMPL_REPLACE(0x1404bdf60, leaf_eh::Format_Unused_Label);
REIMPL_REPLACE(0x1404c0620, leaf_eh::Format_Random_Plot_Key_And_Notify_Manager);
namespace leaf { void Decay_Table_And_Clear_Flag50(void* self) { leaf_eh::Decay_Table_And_Clear_Flag50(static_cast<leaf_eh::WordCounterTable*>(self)); } }  // 0x1404c1970

void engine::visibility::Decay_Table_At_Indices(void* grid,void* indices){leaf_eh::Decay_Table_At_Indices(static_cast<leaf_eh::WordCounterTable*>(grid),static_cast<leaf_eh::IndexRange*>(indices));}

std::int32_t engine::story::Accept_Random_Plot(void* self){return leaf_eh::Format_Unused_Label(static_cast<leaf_eh::LabelSource*>(self));}
std::int32_t engine::story::Cancel_Random_Plot(void* self){return leaf_eh::Format_Random_Plot_Key_And_Notify_Manager(static_cast<leaf_eh::PlotSource*>(self));}
