#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
// Leaf group ic: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). The original names are unknown for all of them; the
// names describe what each routine does. Routines whose callees have unconfirmed
// signatures, return values that depend on unconfirmed tail calls, or that call
// through vtables of unidentified objects are listed in REPORT.txt and not
// written here.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/statics/static_templates.hpp"

#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {

// ---- 0x1401899a0 ------------------------------------------------------------
// Original name unknown. Reads a block of dwords from the current chunk into the
// dword vector at +0x80 of the owner: the count is the chunk length divided by 4
// (the length is a signed dword widened to 64 bits and shifted logically, then
// the low 32 bits are the count). The vector is resized first, with set_count and
// copy_old both 1, even when the count is zero or negative. Then each dword is
// read with ChunkReaderClass::Read (4 bytes, no bytes_read). The result is the
// last Read result in al (false when nothing was read).
struct Dword_Chunk_Owner_Ic {
    std::uint8_t Pad_0[0x80];
    DynamicVectorClass<std::int32_t> Dwords_80;
};
static_assert(offsetof(Dword_Chunk_Owner_Ic, Dwords_80) == 0x80);
static_assert(sizeof(DynamicVectorClass<std::int32_t>) == 0x18);

bool Read_Dword_Vector_From_Chunk(void* self, void* reader) {
    auto* owner = static_cast<Dword_Chunk_Owner_Ic*>(self);
    auto* chunk = static_cast<ChunkReaderClass*>(reader);

    const auto length = static_cast<std::int64_t>(static_cast<std::int32_t>(chunk->Cur_Chunk_Length()));
    const auto count = static_cast<std::uint32_t>(static_cast<std::uint64_t>(length) >> 2);
    foundation::set_dword_vector_capacity(&owner->Dwords_80, count, 1, 1);

    bool last_read = false;
    if (static_cast<std::int32_t>(count) > 0) {
        for (std::uint32_t i = 0; i < count; ++i) {
            auto* element = reinterpret_cast<std::uint8_t*>(owner->Dwords_80.Vector) + static_cast<std::size_t>(i) * 4;
            last_read = chunk->Read(element, 4, nullptr);
        }
    }
    return last_read;
}
REIMPL_REPLACE(0x1401899a0, Read_Dword_Vector_From_Chunk);

// ---- 0x140156650 ------------------------------------------------------------
// Original name unknown. Writes the current point of an embedded spline into a
// 12-byte record. The record is zeroed first. When the index at +0xec is
// non-negative and the spline at +0x20 has at least one point, the point at that
// index is copied (three dwords, from the pointer the point reader returns). The
// routine returns the record in every case.
struct Spline_Point_Owner_Ic {
    std::uint8_t Pad_0[0x20];
    std::uint8_t Spline_20[0xcc];
    std::int32_t Index_ec;
};
static_assert(offsetof(Spline_Point_Owner_Ic, Spline_20) == 0x20);
static_assert(offsetof(Spline_Point_Owner_Ic, Index_ec) == 0xec);

struct Point_Record_Ic {
    std::uint32_t Value_0;
    std::uint32_t Value_4;
    std::uint32_t Value_8;
};
static_assert(sizeof(Point_Record_Ic) == 0xc);

void* Copy_Current_Spline_Point(void* self, void* out) {const auto point=engine::graphics::Selected_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Spline*>(self));std::memcpy(out,&point,sizeof point);return out;}
REIMPL_REPLACE(0x140156650, Copy_Current_Spline_Point);

}  // namespace
