#include "game/render/camera_fitting.hpp"
#include "game/render/mesh_queries.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/render_state.hpp"
// Leaf group jw: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>

namespace {

// minss / maxss as the x86 instructions compute them: minss dst, src yields dst when
// dst < src and src otherwise (so a NaN on either side yields src); maxss likewise.
// Operand order is kept at every call site because it decides the NaN result.
inline float Min_Scalar(float destination, float source) {
    return destination < source ? destination : source;
}

inline float Max_Scalar(float destination, float source) {
    return destination > source ? destination : source;
}

}  // namespace

// ---- SH irradiance staging ---------------------------------------------------------
// Three 4x4 matrices produced by leaf::SH_Irradiance_Matrices_CE (0x1402374a0) are stored
// into a global block of 48 floats, each matrix transposed (column-major): element
// (row, column) of matrix s goes to slot 16 * s + 4 * column + row.
void Store_SH_Irradiance_Matrices_Global(const float* red, const float* green, const float* blue) {
    float* stored = engine::graphics::Lighting_Field<float,0x140a70410>();
    const float* matrices[3] = {red, green, blue};
    for (int s = 0; s < 3; ++s) {
        for (int row = 0; row < 4; ++row) {
            for (int column = 0; column < 4; ++column) {
                stored[16 * s + 4 * column + row] = matrices[s][4 * row + column];
            }
        }
    }
}

// Stages 27 coefficients from the argument into a fixed global block, runs the SH irradiance
// builder on that block, stores the matrices, then sets the global flag 0x140a12b2e to 1.
void Stage_SH_Irradiance_Matrices(const float* coefficients) {
    engine::graphics::Stage_SH_Irradiance(coefficients);
}

// Consumes the staged coefficients when the flag at 0x140a12b2f is set: clears the flag,
// zeroes the 27-float global block, adds the vector at 0x140a70360 (scaled by 1/0.28209498),
// accumulates two directional samples (direction and colour tables at 0x140a70154 and
// 0x140a703f4, weights at 0x140a70554), then rebuilds the SH irradiance matrices.
void Accumulate_Staged_SH_Irradiance() {
    engine::graphics::Accumulate_Staged_SH_Irradiance();
}

REIMPL_REPLACE(0x140196440, Stage_SH_Irradiance_Matrices);
REIMPL_REPLACE(0x140197980, Accumulate_Staged_SH_Irradiance);

// ---- Min and max of three affine channels over a list of point ranges ------------
// The input is a list of 48-byte ranges (begin/end pointers to 12-byte points). Each point
// yields three affine channels from 12 rows of coefficients: R = (a*x + b*y) + (c*z + d),
// G = (e*x + f*y) + (g*z + h), H = (i*x + j*y) + (k*z + l). The minima and maxima of each
// channel are taken over all points; minss/maxss operand order is kept (it decides NaN).
// Both output pointers are optional. The ranges are stored by value in the list object.

struct Affine_Point3 {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Affine_Point3) == 0x0c);

struct Affine_Point_Range {
    const Affine_Point3* Begin_00;
    const Affine_Point3* End_08;
    std::uint8_t Unknown_10[0x20];
};
static_assert(sizeof(Affine_Point_Range) == 0x30);

struct Affine_Point_Range_List {
    Affine_Point_Range* Begin_00;
    Affine_Point_Range* End_08;
};
static_assert(offsetof(Affine_Point_Range_List, End_08) == 0x08);

constexpr float kAffineBoundsMinStart = 9.999999843067494e+17f;   // initial minimum (0x14019bfc9 constant)
constexpr float kAffineBoundsMaxStart = -9.999999843067494e+17f;  // initial maximum (0x14019bf84 constant)

void Affine_Channel_Min_Max(Affine_Point_Range_List* list, const float* rows, float* minima, float* maxima) {
    engine::graphics::Transform_Polygon_Bounds(list,rows,minima,maxima);
}


// ---- Move of a record holding one id, two narrow and eleven wide strings -----------
// The destination receives the source's bytes (the zero stores before each copy are
// overwritten), and every source string is reset to empty (size 0, capacity 15 or 7,
// first character 0). Returns the destination.

struct Move_Record_Layout {
    std::uint32_t Id_00;
    std::uint8_t Unknown_04[4];
    game_stl::String Name_08;
    game_stl::String Text_28;
    std::uint32_t Value_48;
    std::uint32_t Value_4c;
    game_stl::WString Wide_50;
    game_stl::WString Wide_70;
    game_stl::WString Wide_90;
    game_stl::WString Wide_b0;
    game_stl::WString Wide_d0;
    game_stl::WString Wide_f0;
    game_stl::WString Wide_110;
    game_stl::WString Wide_130;
    game_stl::WString Wide_150;
    game_stl::WString Wide_170;
    game_stl::WString Wide_190;
};
static_assert(offsetof(Move_Record_Layout, Name_08) == 0x08);
static_assert(offsetof(Move_Record_Layout, Text_28) == 0x28);
static_assert(offsetof(Move_Record_Layout, Value_48) == 0x48);
static_assert(offsetof(Move_Record_Layout, Wide_50) == 0x50);
static_assert(offsetof(Move_Record_Layout, Wide_190) == 0x190);
static_assert(sizeof(Move_Record_Layout) == 0x1b0);

namespace {

void Move_Narrow_String(game_stl::String* destination, game_stl::String* source) {
    *destination = *source;
    game_stl::Construct_Empty(source);
}

void Move_Wide_String(game_stl::WString* destination, game_stl::WString* source) {
    *destination = *source;
    source->Size = 0;
    source->Capacity = 7;
    source->Buffer[0] = 0;
}

}  // namespace

Move_Record_Layout* Move_Record_Strings(Move_Record_Layout* destination, Move_Record_Layout* source) {
    destination->Id_00 = source->Id_00;
    Move_Narrow_String(&destination->Name_08, &source->Name_08);
    Move_Narrow_String(&destination->Text_28, &source->Text_28);
    destination->Value_48 = source->Value_48;
    destination->Value_4c = source->Value_4c;
    Move_Wide_String(&destination->Wide_50, &source->Wide_50);
    Move_Wide_String(&destination->Wide_70, &source->Wide_70);
    Move_Wide_String(&destination->Wide_90, &source->Wide_90);
    Move_Wide_String(&destination->Wide_b0, &source->Wide_b0);
    Move_Wide_String(&destination->Wide_d0, &source->Wide_d0);
    Move_Wide_String(&destination->Wide_f0, &source->Wide_f0);
    Move_Wide_String(&destination->Wide_110, &source->Wide_110);
    Move_Wide_String(&destination->Wide_130, &source->Wide_130);
    Move_Wide_String(&destination->Wide_150, &source->Wide_150);
    Move_Wide_String(&destination->Wide_170, &source->Wide_170);
    Move_Wide_String(&destination->Wide_190, &source->Wide_190);
    return destination;
}

REIMPL_REPLACE(0x1401fd6d0, Move_Record_Strings);

// ---- Ray against triangle (Moller style) with the hit record update --------------
// The ray (origin at +0, direction at +0x18) is tested against the triangle (first vertex
// pointer at +0, edge 1 at +0x18, edge 2 at +0x24). The hit record keeps the best t at
// +0x4 (replaced only when strictly closer), and when its flag byte is non-zero also the
// normal e1 x e2 (normalised) at +0xc and the hit point at +0x18. NaN in any test takes
// the rejecting branch, as the original's jbe/ja chains do.

struct Ray_Test_Ray {
    float Origin_00[3];
    std::uint8_t Unknown_0c[0x0c];
    float Direction_18[3];
};
static_assert(offsetof(Ray_Test_Ray, Direction_18) == 0x18);

struct Ray_Test_Triangle {
    const float* Vertex0_00;
    std::uint8_t Unknown_08[0x10];
    float Edge1_18[3];
    float Edge2_24[3];
};
static_assert(offsetof(Ray_Test_Triangle, Edge1_18) == 0x18);
static_assert(offsetof(Ray_Test_Triangle, Edge2_24) == 0x24);

struct Ray_Test_Hit {
    std::uint8_t Want_Normal_00;
    std::uint8_t Unknown_01[3];
    float T_04;
    std::uint8_t Unknown_08[4];
    float Normal_0c[3];
    float Point_18[3];
};
static_assert(offsetof(Ray_Test_Hit, T_04) == 0x04);
static_assert(offsetof(Ray_Test_Hit, Normal_0c) == 0x0c);
static_assert(offsetof(Ray_Test_Hit, Point_18) == 0x18);

float normalize_constraint_vector(float* vector);  // 0x140139800 (animation_math.cpp)

bool Ray_Triangle_Hit_Test(Ray_Test_Ray* ray,Ray_Test_Triangle* triangle,Ray_Test_Hit* hit){return engine::graphics::Query_Ray_Triangle(ray,triangle,hit);}

// ---- Chunk with nine micro fields (0x14027b830) ----------------------------------------
// Begin_Chunk(0), then micro chunks 0 to 8 (each Begin_Micro_Chunk, Write, End_Micro_Chunk):
// four bytes at +0xc, +0x10, +0x14, +0x18, +0x1c, one byte at +0x20 (micro 5), then four
// bytes at +0x24, +0x28, +0x2c, then End_Chunk. Every call is made even after a failure;
// the result is the AND of all results.

struct Field_Chunk_Record {
    std::uint8_t Unknown_00[0x0c];
    std::uint32_t Word_0c;
    std::uint32_t Word_10;
    std::uint32_t Word_14;
    std::uint32_t Word_18;
    std::uint32_t Word_1c;
    std::uint8_t Byte_20;
    std::uint8_t Unknown_21[3];
    std::uint32_t Word_24;
    std::uint32_t Word_28;
    std::uint32_t Word_2c;
};
static_assert(offsetof(Field_Chunk_Record, Word_0c) == 0x0c);
static_assert(offsetof(Field_Chunk_Record, Byte_20) == 0x20);
static_assert(offsetof(Field_Chunk_Record, Word_24) == 0x24);
static_assert(offsetof(Field_Chunk_Record, Word_2c) == 0x2c);

namespace {

bool Write_Micro_Value(ChunkWriterClass* writer, std::uint8_t id, const void* source, std::int32_t bytes) {
    const bool begin = writer->Begin_Micro_Chunk(id);
    const bool wrote = writer->Write(source, bytes, nullptr);
    const bool end = writer->End_Micro_Chunk();
    return begin && wrote && end;
}

}  // namespace

bool Write_Field_Chunk_Record(Field_Chunk_Record* record, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok = Write_Micro_Value(writer, 0, &record->Word_0c, 4) && ok;
    ok = Write_Micro_Value(writer, 1, &record->Word_10, 4) && ok;
    ok = Write_Micro_Value(writer, 2, &record->Word_14, 4) && ok;
    ok = Write_Micro_Value(writer, 3, &record->Word_18, 4) && ok;
    ok = Write_Micro_Value(writer, 4, &record->Word_1c, 4) && ok;
    ok = Write_Micro_Value(writer, 5, &record->Byte_20, 1) && ok;
    ok = Write_Micro_Value(writer, 6, &record->Word_24, 4) && ok;
    ok = Write_Micro_Value(writer, 7, &record->Word_28, 4) && ok;
    ok = Write_Micro_Value(writer, 8, &record->Word_2c, 4) && ok;
    ok = writer->End_Chunk() && ok;
    return ok;
}

REIMPL_REPLACE(0x14027b830, Write_Field_Chunk_Record);
namespace leaf { bool Ray_Triangle_Hit_Test_Entry(void* ray, void* triangle, void* hit) { return Ray_Triangle_Hit_Test(static_cast<Ray_Test_Ray*>(ray), static_cast<Ray_Test_Triangle*>(triangle), static_cast<Ray_Test_Hit*>(hit)); } }  // 0x14020c410

namespace leaf { bool Write_Field_Chunk_Record_LR_Entry(void* self, void* writer) { return Write_Field_Chunk_Record(static_cast<Field_Chunk_Record*>(self), static_cast<ChunkWriterClass*>(writer)); } } // 0x14027b830
