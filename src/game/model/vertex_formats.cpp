// Vertex format descriptors and converters. Each recovered address is one
// format's routine. The general record is 0x90 bytes of dwords, and the packed
// record is the format's stride. Pack routines write a packed record from a
// general one; unpack routines fill a general record from a packed one.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include "game/model/vertex_formats.hpp"

#include "core/hook.hpp"

namespace model {
namespace {

// Dword and byte access at the offsets the original uses. Indexes are dword
// indexes (undefined4* arithmetic) unless the name says byte.
template <class T>
T get(const void* base, std::size_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof(value));
    return value;
}

template <class T>
void put(void* base, std::size_t offset, T value) noexcept {
    std::memcpy(static_cast<unsigned char*>(base) + offset, &value, sizeof(value));
}

std::uint32_t dw(const void* base, std::size_t index) noexcept { return get<std::uint32_t>(base, index * 4); }
void set_dw(void* base, std::size_t index, std::uint32_t value) noexcept { put<std::uint32_t>(base, index * 4, value); }
float fl(const void* base, std::size_t index) noexcept { return get<float>(base, index * 4); }
void set_fl(void* base, std::size_t index, float value) noexcept { put<float>(base, index * 4, value); }

// Copies `count` dwords from src[src_index..] to dst[dst_index..].
void copy(void* dst, std::size_t dst_index, const void* src, std::size_t src_index, std::size_t count) noexcept {
    for (std::size_t i = 0; i < count; ++i) set_dw(dst, dst_index + i, dw(src, src_index + i));
}

float as_float(std::uint32_t bits) noexcept {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// Scale factors as the original stores them: 1/255, 1/16384 and 1/4096.
const float kUnitByte = as_float(0x3b808081);
const float kInvShort14 = as_float(0x38800000);
const float kInvShort12 = as_float(0x39800000);

// Match CVTTSS2SI, including its INT_MIN result for NaNs and overflow.
std::int32_t truncate_float(float value) noexcept { return _mm_cvttss_si32(_mm_set_ss(value)); }

// (int)(value * 255.0) & 0xff, the byte used to pack a color channel.
std::uint32_t color_byte(float value) noexcept {
    return static_cast<std::uint32_t>(truncate_float(value * 255.0f)) & 0xffu;
}

// Packs the color from general floats 0x17, 0x14, 0x15 and 0x16 (in that
// order from the top byte down).
std::uint32_t pack_color(const void* general) noexcept {
    std::uint32_t value = color_byte(fl(general, 0x17));
    value = (value << 8) | color_byte(fl(general, 0x14));
    value = (value << 8) | color_byte(fl(general, 0x15));
    value = (value << 8) | color_byte(fl(general, 0x16));
    return value;
}

// Unpacks a color. Original quirk: general 0x17 gets the low byte, while
// pack reads general 0x17 as the top byte.
void unpack_color(void* general, std::uint32_t value) noexcept {
    set_fl(general, 0x17, static_cast<float>(value & 0xffu) * kUnitByte);
    set_fl(general, 0x14, static_cast<float>(value >> 24) * kUnitByte);
    set_fl(general, 0x15, static_cast<float>((value >> 16) & 0xffu) * kUnitByte);
    set_fl(general, 0x16, static_cast<float>((value >> 8) & 0xffu) * kUnitByte);
}

// Stores float * scale as a truncated 16-bit value at a byte offset.
void put_short_scaled(void* packed, std::size_t offset, float value, float scale) noexcept {
    put<std::int16_t>(packed, offset, static_cast<std::int16_t>(truncate_float(value * scale)));
}

// Reads a 16-bit value at a byte offset as float, times `scale`.
void set_fl_from_short(void* general, std::size_t index, const void* packed, std::size_t offset, float scale) noexcept {
    set_fl(general, index,
           static_cast<float>(static_cast<std::int32_t>(get<std::int16_t>(packed, offset))) * scale);
}

// Skin normal: three 16-bit values at packed bytes 0xc, 0xe and 0x10 from general 3..5.
void pack_skin_normal(void* packed, const void* general) noexcept {
    put_short_scaled(packed, 0xc, fl(general, 3), 16384.0f);
    put_short_scaled(packed, 0xe, fl(general, 4), 16384.0f);
    put_short_scaled(packed, 0x10, fl(general, 5), 16384.0f);
}

void unpack_skin_normal(void* general, const void* packed) noexcept {
    set_fl_from_short(general, 3, packed, 0xc, kInvShort14);
    set_fl_from_short(general, 4, packed, 0xe, kInvShort14);
    set_fl_from_short(general, 5, packed, 0x10, kInvShort14);
}

// Four bone indexes: low bytes of general dwords at 0x70, 0x74, 0x78, 0x7c.
void pack_bones(void* packed, const void* general) noexcept {
    for (std::size_t i = 0; i < 4; ++i) put<std::uint8_t>(packed, 0x1c + i, get<std::uint8_t>(general, 0x70 + i * 4));
}

// Unpacks bones; each byte becomes its own dword in the general record.
void unpack_bones(void* general, const void* packed) noexcept {
    for (std::size_t i = 0; i < 4; ++i) set_dw(general, 0x1c + i, get<std::uint8_t>(packed, 0x1c + i));
}

// Bone formats: general 3..5 and 6..7 come from the packed dwords at the given
// offsets. Only the B4I4 formats have bone bytes.
void pack_b4i4_head(void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 3);
    copy(packed, 3, general, 0x20, 4);
    pack_bones(packed, general);
    copy(packed, 8, general, 3, 3);
}

// Skin formats share the same packed header: position, skin normal, bone
// short at 0x12 copied from general 0x70 and a 16-bit uv pair.
void pack_rskin_head(void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 3);
    pack_skin_normal(packed, general);
    put<std::int16_t>(packed, 0x12, get<std::int16_t>(general, 0x70));
}

void unpack_rskin_head(void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    unpack_skin_normal(general, packed);
    set_dw(general, 0x1c, static_cast<std::uint32_t>(static_cast<std::int32_t>(get<std::int16_t>(packed, 0x12))));
}

}  // namespace

// --- Pack (packed <- general) ----------------------------------------------

// 14017cad0: position, normal, uv-less. Stride 24. Also serves as unpack for the
// same layout since the body is a plain dword copy.
std::uint32_t vertex_format_pack_n(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 6);
    return dw(general, 5);
}
REIMPL_REPLACE(0x14017cad0, model::vertex_format_pack_n);

// 14017d7a0: stride 32, color at packed dword 6.
std::uint32_t vertex_format_pack_nc(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 6);
    set_dw(packed, 7, 0);
    set_dw(packed, 6, pack_color(general));
    return static_cast<std::uint32_t>(truncate_float(fl(general, 0x16) * 255.0f));
}
REIMPL_REPLACE(0x14017d7a0, model::vertex_format_pack_nc);

// 14017cba0: stride 32, uv at dwords 6..7. Plain dword copy.
std::uint32_t vertex_format_pack_nu2(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 8);
    return dw(general, 7);
}
REIMPL_REPLACE(0x14017cba0, model::vertex_format_pack_nu2);

// 14017d840: stride 36, color at 6, uv at 7..8.
std::uint32_t vertex_format_pack_nu2c(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 6);
    set_dw(packed, 6, pack_color(general));
    copy(packed, 7, general, 6, 2);
    return static_cast<std::uint32_t>(truncate_float(fl(general, 0x16) * 255.0f));
}
REIMPL_REPLACE(0x14017d840, model::vertex_format_pack_nu2c);

// 14017d8e0: stride 44, uv at 6..7, extra vector at 8..10.
std::uint32_t vertex_format_pack_nu2u3(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 8);
    copy(packed, 8, general, 0xe, 3);
    return dw(general, 0x10);
}
REIMPL_REPLACE(0x14017d8e0, model::vertex_format_pack_nu2u3);

// 14017d930: stride 56, uv at 6..7, two vectors at 8..13.
std::uint32_t vertex_format_pack_nu2u3u3(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 8);
    copy(packed, 8, general, 0xe, 6);
    return dw(general, 0x13);
}
REIMPL_REPLACE(0x14017d930, model::vertex_format_pack_nu2u3u3);

// 14017d9a0: stride 60, color at 6, uv at 7..8, two vectors at 9..14.
std::uint32_t vertex_format_pack_nu2u3u3c(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 6);
    set_dw(packed, 6, pack_color(general));
    copy(packed, 7, general, 6, 2);
    copy(packed, 9, general, 0xe, 6);
    return dw(general, 0x13);
}
REIMPL_REPLACE(0x14017d9a0, model::vertex_format_pack_nu2u3u3c);

// 14017da70: skin, stride 24, uv shorts at 0x14..0x16.
std::uint32_t vertex_format_pack_rskin_nu2(std::uint64_t, void* packed, const void* general) noexcept {
    pack_rskin_head(packed, general);
    put_short_scaled(packed, 0x14, fl(general, 6), 4096.0f);
    put_short_scaled(packed, 0x16, fl(general, 7), 4096.0f);
    return static_cast<std::uint32_t>(truncate_float(fl(general, 7) * 4096.0f));
}
REIMPL_REPLACE(0x14017da70, model::vertex_format_pack_rskin_nu2);

// 14017db00: skin, stride 32, color at 5, uv at 6..7.
std::uint32_t vertex_format_pack_rskin_nu2c(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 3);
    pack_skin_normal(packed, general);
    put<std::int16_t>(packed, 0x12, get<std::int16_t>(general, 0x70));
    set_dw(packed, 5, pack_color(general));
    copy(packed, 6, general, 6, 2);
    return dw(general, 7);
}
REIMPL_REPLACE(0x14017db00, model::vertex_format_pack_rskin_nu2c);

// 14017dbd0: skin, stride 52, two vectors at 5..6 and 7..12.
std::uint32_t vertex_format_pack_rskin_nu2u3u3(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 3);
    pack_skin_normal(packed, general);
    put<std::int16_t>(packed, 0x12, get<std::int16_t>(general, 0x70));
    copy(packed, 5, general, 6, 2);
    copy(packed, 7, general, 0xe, 6);
    return dw(general, 0x13);
}
REIMPL_REPLACE(0x14017dbd0, model::vertex_format_pack_rskin_nu2u3u3);

// 14017d400: bone format, stride 52, uv at 0xb..0xc.
std::uint32_t vertex_format_pack_b4i4_nu2(std::uint64_t, void* packed, const void* general) noexcept {
    pack_b4i4_head(packed, general);
    copy(packed, 0xb, general, 6, 2);
    return dw(general, 7);
}
REIMPL_REPLACE(0x14017d400, model::vertex_format_pack_b4i4_nu2);

// 14017d480: bone format, stride 56, color at 0xb, uv at 0xc..0xd.
std::uint32_t vertex_format_pack_b4i4_nu2c(std::uint64_t, void* packed, const void* general) noexcept {
    pack_b4i4_head(packed, general);
    set_dw(packed, 0xb, pack_color(general));
    copy(packed, 0xc, general, 6, 2);
    return dw(general, 7);
}
REIMPL_REPLACE(0x14017d480, model::vertex_format_pack_b4i4_nu2c);

// 14017d570: bone format, stride 76, uv at 0xb..0xc, vectors at 0xd..0x12.
std::uint32_t vertex_format_pack_b4i4_nu2u3u3(std::uint64_t, void* packed, const void* general) noexcept {
    pack_b4i4_head(packed, general);
    copy(packed, 0xb, general, 6, 2);
    copy(packed, 0xd, general, 0xe, 6);
    return dw(general, 0x13);
}
REIMPL_REPLACE(0x14017d570, model::vertex_format_pack_b4i4_nu2u3u3);

// 14017d620: bone format, stride 80, color at 0xb, uv at 0xc..0xd, vectors at 0xe..0x13.
std::uint32_t vertex_format_pack_b4i4_nu2u3u3c(std::uint64_t, void* packed, const void* general) noexcept {
    pack_b4i4_head(packed, general);
    set_dw(packed, 0xb, pack_color(general));
    copy(packed, 0xc, general, 6, 2);
    copy(packed, 0xe, general, 0xe, 6);
    return dw(general, 0x13);
}
REIMPL_REPLACE(0x14017d620, model::vertex_format_pack_b4i4_nu2u3u3c);

// 14017d740: stride 24, two uv shorts at 0xc..0xf, then two dwords at 4..5.
std::uint32_t vertex_format_pack_grass(std::uint64_t, void* packed, const void* general) noexcept {
    copy(packed, 0, general, 0, 3);
    put_short_scaled(packed, 0xc, fl(general, 6), 4096.0f);
    put_short_scaled(packed, 0xe, fl(general, 7), 4096.0f);
    copy(packed, 4, general, 0x20, 2);
    return dw(general, 0x21);
}
REIMPL_REPLACE(0x14017d740, model::vertex_format_pack_grass);

// --- Unpack (general <- packed) ---------------------------------------------

// 14017cb00: stride 32, color at packed 6.
std::uint32_t vertex_format_unpack_nc(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 6);
    unpack_color(general, dw(packed, 6));
    return dw(packed, 6) & 0xffu;
}
REIMPL_REPLACE(0x14017cb00, model::vertex_format_unpack_nc);

// 14017cbe0: stride 36, color at 6, uv at 7..8.
std::uint32_t vertex_format_unpack_nu2c(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 6);
    copy(general, 6, packed, 7, 2);
    unpack_color(general, dw(packed, 6));
    return dw(packed, 6) & 0xffu;
}
REIMPL_REPLACE(0x14017cbe0, model::vertex_format_unpack_nu2c);

// 14017cc80: stride 44.
std::uint32_t vertex_format_unpack_nu2u3(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 8);
    copy(general, 0xe, packed, 8, 3);
    return dw(packed, 10);
}
REIMPL_REPLACE(0x14017cc80, model::vertex_format_unpack_nu2u3);

// 14017ccd0: stride 56.
std::uint32_t vertex_format_unpack_nu2u3u3(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 8);
    copy(general, 0xe, packed, 8, 3);
    copy(general, 0x11, packed, 0xb, 3);
    return dw(packed, 13);
}
REIMPL_REPLACE(0x14017ccd0, model::vertex_format_unpack_nu2u3u3);

// 14017cd40: stride 60, color at 6.
std::uint32_t vertex_format_unpack_nu2u3u3c(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 6);
    unpack_color(general, dw(packed, 6));
    copy(general, 6, packed, 7, 2);
    copy(general, 0xe, packed, 9, 6);
    return dw(packed, 14);
}
REIMPL_REPLACE(0x14017cd40, model::vertex_format_unpack_nu2u3u3c);

// 14017ce10: skin, stride 24.
std::uint32_t vertex_format_unpack_rskin_nu2(std::uint64_t, void* general, const void* packed) noexcept {
    unpack_rskin_head(general, packed);
    set_fl_from_short(general, 6, packed, 0x14, kInvShort12);
    set_fl_from_short(general, 7, packed, 0x16, kInvShort12);
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(get<std::int16_t>(packed, 0x16)));
}
REIMPL_REPLACE(0x14017ce10, model::vertex_format_unpack_rskin_nu2);

// 14017ceb0: skin, stride 32, color at packed 5.
std::uint32_t vertex_format_unpack_rskin_nu2c(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    unpack_skin_normal(general, packed);
    set_dw(general, 0x1c, static_cast<std::uint32_t>(static_cast<std::int32_t>(get<std::int16_t>(packed, 0x12))));
    copy(general, 6, packed, 6, 2);
    unpack_color(general, dw(packed, 5));
    return dw(packed, 5) & 0xffu;
}
REIMPL_REPLACE(0x14017ceb0, model::vertex_format_unpack_rskin_nu2c);

// 14017cf90: skin, stride 52.
std::uint32_t vertex_format_unpack_rskin_nu2u3u3(std::uint64_t, void* general, const void* packed) noexcept {
    unpack_rskin_head(general, packed);
    copy(general, 6, packed, 5, 2);
    copy(general, 0xe, packed, 7, 6);
    return dw(packed, 12);
}
REIMPL_REPLACE(0x14017cf90, model::vertex_format_unpack_rskin_nu2u3u3);

// 14017c7c0: bone format, stride 52.
std::uint32_t vertex_format_unpack_b4i4_nu2(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    copy(general, 3, packed, 8, 3);
    copy(general, 6, packed, 0xb, 2);
    unpack_bones(general, packed);
    return get<std::uint8_t>(packed, 0x1f);
}
REIMPL_REPLACE(0x14017c7c0, model::vertex_format_unpack_b4i4_nu2);

// 14017c820: bone format, stride 56, color at packed 0xb.
std::uint32_t vertex_format_unpack_b4i4_nu2c(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    copy(general, 3, packed, 8, 3);
    copy(general, 6, packed, 0xc, 2);
    unpack_bones(general, packed);
    unpack_color(general, dw(packed, 0xb));
    return dw(packed, 0xb) & 0xffu;
}
REIMPL_REPLACE(0x14017c820, model::vertex_format_unpack_b4i4_nu2c);

// 14017c8e0: bone format, stride 76.
std::uint32_t vertex_format_unpack_b4i4_nu2u3u3(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    copy(general, 3, packed, 8, 3);
    copy(general, 6, packed, 0xb, 2);
    unpack_bones(general, packed);
    copy(general, 0xe, packed, 0xd, 6);
    return dw(packed, 18);
}
REIMPL_REPLACE(0x14017c8e0, model::vertex_format_unpack_b4i4_nu2u3u3);

// 14017c970: bone format, stride 80, color at packed 0xb.
std::uint32_t vertex_format_unpack_b4i4_nu2u3u3c(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    copy(general, 3, packed, 8, 3);
    copy(general, 6, packed, 0xc, 2);
    unpack_bones(general, packed);
    unpack_color(general, dw(packed, 0xb));
    copy(general, 0xe, packed, 0xe, 6);
    return dw(packed, 19);
}
REIMPL_REPLACE(0x14017c970, model::vertex_format_unpack_b4i4_nu2u3u3c);

// 14017ca60: stride 24. Fills general 3..4 with zero, 5 with 1.0.
std::uint32_t vertex_format_unpack_grass(std::uint64_t, void* general, const void* packed) noexcept {
    copy(general, 0, packed, 0, 3);
    set_dw(general, 3, 0);
    set_dw(general, 4, 0);
    set_dw(general, 5, 0x3f800000);
    set_fl_from_short(general, 6, packed, 0xc, kInvShort12);
    set_fl_from_short(general, 7, packed, 0xe, kInvShort12);
    copy(general, 0x20, packed, 4, 2);
    return dw(packed, 5);
}
REIMPL_REPLACE(0x14017ca60, model::vertex_format_unpack_grass);

// --- Accessors (position and normal read from packed records) ---------------

// 14017d280: position is the first three dwords of the packed record.
std::uint32_t vertex_format_position(std::uint64_t, const void* packed, void* xyz) noexcept {
    copy(xyz, 0, packed, 0, 3);
    return dw(packed, 2);
}
REIMPL_REPLACE(0x14017d280, model::vertex_format_position);

// 14017d210: normal as three floats at packed 0xc.
std::uint32_t vertex_format_normal_float(std::uint64_t, const void* packed, void* xyz) noexcept {
    copy(xyz, 0, packed, 3, 3);
    return dw(packed, 5);
}
REIMPL_REPLACE(0x14017d210, model::vertex_format_normal_float);

// 14017d230: normal as three 16-bit values at packed 0xc, scaled by 1/16384.
std::uint32_t vertex_format_normal_short(std::uint64_t, const void* packed, void* xyz) noexcept {
    set_fl_from_short(xyz, 0, packed, 0xc, kInvShort14);
    set_fl_from_short(xyz, 1, packed, 0xe, kInvShort14);
    set_fl_from_short(xyz, 2, packed, 0x10, kInvShort14);
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(get<std::int16_t>(packed, 0x10)));
}
REIMPL_REPLACE(0x14017d230, model::vertex_format_normal_short);

// 14017d1e0: normal as three floats at packed 0x20 (bone formats).
std::uint32_t vertex_format_normal_bone(std::uint64_t, const void* packed, void* xyz) noexcept {
    copy(xyz, 0, packed, 8, 3);
    return dw(packed, 10);
}
REIMPL_REPLACE(0x14017d1e0, model::vertex_format_normal_bone);

// 14017d200: no normal (grass). Writes (0, 0, 1).
std::uint32_t vertex_format_normal_default(std::uint64_t, std::uint64_t, void* xyz) noexcept {
    set_dw(xyz, 0, 0);
    set_dw(xyz, 1, 0);
    set_dw(xyz, 2, 0x3f800000);
    return 0;
}
REIMPL_REPLACE(0x14017d200, model::vertex_format_normal_default);

// --- Constant descriptors ---------------------------------------------------

// Packed record sizes. Stride 36, 52, 56, 60 and flags 0x12 are also vtable
// slots of EventFactoryClass and GravityControlFieldBehaviorClass, so they stay
// unregistered (the stride functions are kept for reference, not hooked).
std::uint64_t vertex_format_stride_24() noexcept { return 0x18; }
std::uint64_t vertex_format_stride_32() noexcept { return 0x20; }
std::uint64_t vertex_format_stride_36() noexcept { return 0x24; }
std::uint64_t vertex_format_stride_44() noexcept { return 0x2c; }
REIMPL_REPLACE(0x14017d2f0, model::vertex_format_stride_44);
std::uint64_t vertex_format_stride_52() noexcept { return 0x34; }
std::uint64_t vertex_format_stride_56() noexcept { return 0x38; }
std::uint64_t vertex_format_stride_60() noexcept { return 0x3c; }
std::uint64_t vertex_format_stride_76() noexcept { return 0x4c; }
REIMPL_REPLACE(0x14017d2c0, model::vertex_format_stride_76);
std::uint64_t vertex_format_stride_80() noexcept { return 0x50; }
REIMPL_REPLACE(0x14017d2d0, model::vertex_format_stride_80);

// Format flag words. The zero value is shared by the skin formats and grass.
std::uint64_t vertex_format_flags_zero() noexcept { return 0; }
std::uint64_t vertex_format_flags_12() noexcept { return 0x12; }
std::uint64_t vertex_format_flags_d2() noexcept { return 0xd2; }
REIMPL_REPLACE(0x14017d090, model::vertex_format_flags_d2);
std::uint64_t vertex_format_flags_112() noexcept { return 0x112; }
REIMPL_REPLACE(0x14017d0a0, model::vertex_format_flags_112);
std::uint64_t vertex_format_flags_152() noexcept { return 0x152; }
REIMPL_REPLACE(0x14017d0b0, model::vertex_format_flags_152);
std::uint64_t vertex_format_flags_40212() noexcept { return 0x40212; }
REIMPL_REPLACE(0x14017d0c0, model::vertex_format_flags_40212);
std::uint64_t vertex_format_flags_140312() noexcept { return 0x140312; }
REIMPL_REPLACE(0x14017d0d0, model::vertex_format_flags_140312);
std::uint64_t vertex_format_flags_140352() noexcept { return 0x140352; }
REIMPL_REPLACE(0x14017d0e0, model::vertex_format_flags_140352);
std::uint64_t vertex_format_flags_811e() noexcept { return 0x811e; }
REIMPL_REPLACE(0x14017d030, model::vertex_format_flags_811e);
std::uint64_t vertex_format_flags_815e() noexcept { return 0x815e; }
REIMPL_REPLACE(0x14017d040, model::vertex_format_flags_815e);
std::uint64_t vertex_format_flags_14831e() noexcept { return 0x14831e; }
REIMPL_REPLACE(0x14017d050, model::vertex_format_flags_14831e);
std::uint64_t vertex_format_flags_14835e() noexcept { return 0x14835e; }
REIMPL_REPLACE(0x14017d060, model::vertex_format_flags_14835e);

// Whether the format carries bone weights (the bone formats are 7..13; the
// original returns this as a bool in AL).
bool vertex_format_weights_none() noexcept { return false; }
bool vertex_format_weights_present() noexcept { return true; }

// Format names, one per recovered accessor.
const char* vertex_format_name_b4i4_nu2() noexcept { return "alD3dVertB4I4NU2"; }
REIMPL_REPLACE(0x14017d0f0, model::vertex_format_name_b4i4_nu2);
const char* vertex_format_name_b4i4_nu2c() noexcept { return "alD3dVertB4I4NU2C"; }
REIMPL_REPLACE(0x14017d100, model::vertex_format_name_b4i4_nu2c);
const char* vertex_format_name_b4i4_nu2u3u3() noexcept { return "alD3dVertB4I4NU2U3U3"; }
REIMPL_REPLACE(0x14017d110, model::vertex_format_name_b4i4_nu2u3u3);
const char* vertex_format_name_b4i4_nu2u3u3c() noexcept { return "alD3dVertB4I4NU2U3U3C"; }
REIMPL_REPLACE(0x14017d120, model::vertex_format_name_b4i4_nu2u3u3c);
const char* vertex_format_name_grass() noexcept { return "alD3dVertGrass"; }
REIMPL_REPLACE(0x14017d130, model::vertex_format_name_grass);
const char* vertex_format_name_n() noexcept { return "alD3dVertN"; }
REIMPL_REPLACE(0x14017d140, model::vertex_format_name_n);
const char* vertex_format_name_nc() noexcept { return "alD3dVertNC"; }
REIMPL_REPLACE(0x14017d150, model::vertex_format_name_nc);
const char* vertex_format_name_nu2() noexcept { return "alD3dVertNU2"; }
REIMPL_REPLACE(0x14017d160, model::vertex_format_name_nu2);
const char* vertex_format_name_nu2c() noexcept { return "alD3dVertNU2C"; }
REIMPL_REPLACE(0x14017d170, model::vertex_format_name_nu2c);
const char* vertex_format_name_nu2u3() noexcept { return "alD3dVertNU2U3"; }
REIMPL_REPLACE(0x14017d180, model::vertex_format_name_nu2u3);
const char* vertex_format_name_nu2u3u3() noexcept { return "alD3dVertNU2U3U3"; }
REIMPL_REPLACE(0x14017d190, model::vertex_format_name_nu2u3u3);
const char* vertex_format_name_nu2u3u3c() noexcept { return "alD3dVertNU2U3U3C"; }
REIMPL_REPLACE(0x14017d1a0, model::vertex_format_name_nu2u3u3c);
const char* vertex_format_name_rskin_nu2() noexcept { return "alD3dVertRSkinNU2"; }
REIMPL_REPLACE(0x14017d1b0, model::vertex_format_name_rskin_nu2);
const char* vertex_format_name_rskin_nu2c() noexcept { return "alD3dVertRSkinNU2C"; }
REIMPL_REPLACE(0x14017d1c0, model::vertex_format_name_rskin_nu2c);
const char* vertex_format_name_rskin_nu2u3u3() noexcept { return "alD3dVertRSkinNU2U3U3"; }
REIMPL_REPLACE(0x14017d1d0, model::vertex_format_name_rskin_nu2u3u3);

}  // namespace model
