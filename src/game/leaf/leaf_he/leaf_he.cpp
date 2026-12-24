#include "game/simulation/random_state.hpp"
#include "game/foundation/trigonometry.hpp"
// Leaf group he: retries of routines skipped by earlier groups. Original names
// are unknown for all of them; the names here describe what each routine does.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"

// ---- 0x1404ea660 -----------------------------------------------------------
// Copies the three floats of the point to the stack, reads the object at
// this+0x28, squares the float at +0x500 of the object's type record (+0x298)
// and returns whether that square is greater than the squared distance from
// the object to the point (double comparison; NaN gives false).
namespace {

struct OwnerRefHE {
    std::uint8_t Pad_0[0x28];
    GameObjectClass* Object_28;
};
static_assert(offsetof(OwnerRefHE, Object_28) == 0x28);

struct TypeRecordHE {
    std::uint8_t Pad_0[0x500];
    float Float_500;
};
static_assert(offsetof(TypeRecordHE, Float_500) == 0x500);

}  // namespace

bool Is_Squared_Float_Above_Distance_HE(void* self, const float* point) {
    auto* owner = static_cast<OwnerRefHE*>(self);
    const float local_point[3] = {point[0], point[1], point[2]};
    GameObjectClass* object = owner->Object_28;
    const float squared = static_cast<TypeRecordHE*>(object->Type)->Float_500 *
                          static_cast<TypeRecordHE*>(object->Type)->Float_500;
    const double distance = gameobject::Get_Squared_Distance_To_Point(object, local_point);
    return static_cast<double>(squared) > distance;
}
REIMPL_REPLACE(0x1404ea660, Is_Squared_Float_Above_Distance_HE);

// ---- 0x1404c6ce0 -----------------------------------------------------------
// Adds a random rotation of the vector pair to the output vector: an angle
// drawn from [0, 2*pi) gives sine and cosine (a tiny-exponent angle skips the
// CRT call: sine is the angle itself and cosine is 1), then out += (cos*a +
// sin*b) * scale, where scale is a second draw from [0, amplitude). The two
// draws use the same random state. The CRT sine and cosine are unrecovered
// and go through reimpl::call.
namespace {

std::uint32_t Float_Bits_HE(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

}  // namespace

void Add_Random_Rotated_Pair_HE(float* out, float amplitude, const float* a, const float* b) {
    // 2*pi as the .rdata float 0x40c90fdb.
    constexpr float kTwoPi = 6.2831854820251465f;
    float angle = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), 0.0f, kTwoPi);

    const bool large_exponent = (Float_Bits_HE(angle) & 0x7f800000u) > 0x1d000000u;
    float sine = angle;
    if (large_exponent) {
        sine = foundation::Sine(angle);
    }
    float cosine = 1.0f;
    if (large_exponent) {
        cosine = foundation::Cosine(angle);
    }

    const float scale = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), 0.0f, amplitude);
    out[0] = (cosine * a[0] + sine * b[0]) * scale + out[0];
    out[1] = (cosine * a[1] + sine * b[1]) * scale + out[1];
    out[2] = (cosine * a[2] + sine * b[2]) * scale + out[2];
}
REIMPL_REPLACE(0x1404c6ce0, Add_Random_Rotated_Pair_HE);

// ---- 0x1404d9d50 -----------------------------------------------------------
// Reads chunks from the reader into two 4-byte fields of the object: for each
// chunk with id 0, each micro chunk with id 1 fills +0x8 and id 2 fills +0xc
// (other micro ids are skipped). Always returns true, even when a chunk
// cannot be opened (the original returns al = 1 on every path).
namespace {

struct ChunkPairHE {
    std::uint8_t Pad_0[8];
    std::int32_t Field_8;
    std::int32_t Field_C;
};
static_assert(offsetof(ChunkPairHE, Field_8) == 0x8);
static_assert(offsetof(ChunkPairHE, Field_C) == 0xc);

}  // namespace

bool Read_Chunk_Pair_Fields_HE(void* fields, ChunkReaderClass* reader) {
    auto* self = static_cast<ChunkPairHE*>(fields);
    if (!reader->Open_Chunk()) {
        return true;
    }
    do {
        if (reader->Cur_Chunk_Id() == 0 && reader->Open_Micro_Chunk()) {
            do {
                const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
                if (micro_id == 1) {
                    reader->Read(&self->Field_8, 4, nullptr);
                } else if (micro_id == 2) {
                    reader->Read(&self->Field_C, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
            } while (reader->Open_Micro_Chunk());
        }
        reader->Close_Chunk();
    } while (reader->Open_Chunk());
    return true;
}
REIMPL_REPLACE(0x1404d9d50, Read_Chunk_Pair_Fields_HE);

// ---- 0x1404d9ed0 -----------------------------------------------------------
// Writer counterpart of 0x1404d9d50: begins chunk 0, micro chunk 1 with the
// field at +0x8, micro chunk 2 with the field at +0xc, and ends the chunk. The
// original runs every call (no short circuit) and returns the AND of the
// results, so every call is made here before the result is combined.
bool Write_Chunk_Pair_Fields_HE(void* fields, ChunkWriterClass* writer) {
    auto* self = static_cast<ChunkPairHE*>(fields);
    const bool begin = writer->Begin_Chunk(0);
    const bool micro_one = writer->Begin_Micro_Chunk(1);
    const bool write_one = writer->Write(&self->Field_8, 4, nullptr);
    const bool end_one = writer->End_Micro_Chunk();
    const bool micro_two = writer->Begin_Micro_Chunk(2);
    const bool write_two = writer->Write(&self->Field_C, 4, nullptr);
    const bool end_two = writer->End_Micro_Chunk();
    const bool end = writer->End_Chunk();
    return begin && micro_one && write_one && end_one && micro_two && write_two && end_two &&
           end;
}
REIMPL_REPLACE(0x1404d9ed0, Write_Chunk_Pair_Fields_HE);

// ---- 0x140446f40 -----------------------------------------------------------
// Pointer-vector find-or-append at this+0x280 (DynamicVectorClass<void*>).
// Finds the first element equal to item. If found: when erase_if_found is set,
// the element is erased (0x1400475e0, a tail jump whose bool result is
// dropped; the caller 0x140456970 ignores the result). If not found and
// erase_if_found is clear, the item is appended, growing the vector through
// 0x140047aa0 first when it is full: the new capacity is max(capacity/10, 10)
// + capacity, activate 0 and preserve 1.
namespace {

struct PointerListHE {
    std::uint8_t Pad_0[0x280];
    DynamicVectorClass<void*> Items_280;
};
static_assert(offsetof(PointerListHE, Items_280) == 0x280);
static_assert(sizeof(DynamicVectorClass<void*>) == 0x18);

}  // namespace

void Find_Or_Append_Pointer_HE(void* list, void* item, std::uint8_t erase_if_found) {
    auto* self = static_cast<PointerListHE*>(list);
    DynamicVectorClass<void*>& vector = self->Items_280;

    const std::int32_t count = vector.ActiveCount;
    for (std::int32_t index = 0; index < count; ++index) {
        if (vector[index] == item) {
            if (erase_if_found != 0) {
                leaf::Erase_Pointer_Vector_BP(&vector, index);
            }
            return;
        }
    }

    if (erase_if_found != 0) {
        return;
    }

    // VectorMax is the 31-bit capacity (sign-extended, as the original's
    // add/sar pair computes it).
    const std::int32_t capacity = vector.VectorMax;
    if (capacity <= vector.ActiveCount) {
        std::int32_t growth = capacity / 10;
        if (growth < 10) {
            growth = 10;
        }
        leaf::Resize_Pointer_Vector_BV(&vector, static_cast<std::uint32_t>(growth + capacity),
                                       0, 1);
    }
    vector[vector.ActiveCount] = item;
    ++vector.ActiveCount;
}
REIMPL_REPLACE(0x140446f40, Find_Or_Append_Pointer_HE);
