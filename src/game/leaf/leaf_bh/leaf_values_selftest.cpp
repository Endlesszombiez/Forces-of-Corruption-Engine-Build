#include "game/ability/perceptual_evaluator.hpp"
#include <vector>
#include "game/net/bit_stream.hpp"
#include <string>
#include "game/io/dynamic_vector.hpp"
#include <map>
// Compare original entry points with replacements through selftest disable lines.
// Fixtures use local objects; the default-name query may populate its normal cache.
#include "core/hook.hpp"
#include "game/render/model_hierarchy.hpp"
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <windows.h>
#include "game/datapack/dp_c/squad_leader_data_pack.hpp"
#include <cstring>
#include "game/datapack/dp_c/radar_map_data_pack.hpp"

namespace game {void Run_Spatial_Partition_Selftest(FILE* out);void Run_Numeric_Token_Selftest(FILE* out);void Run_Viewport_Coordinates_Selftest(FILE* out);void Run_Hook_Progress_Selftest(FILE* out);}
namespace {
void Dump(FILE* out, const char* name, unsigned index, const void* data, std::size_t size) {
    std::fprintf(out, "%s %u", name, index);
    const auto* bytes = static_cast<const std::uint8_t*>(data);
    for (std::size_t i = 0; i < size; ++i) std::fprintf(out, " %02x", bytes[i]);
    std::fputc('\n', out);
}
struct QuantizedField { float Minimum, Scale, Maximum; std::int32_t Bits; };
static_assert(sizeof(QuantizedField) == 0x10);
struct DampedValue { float Current, Target, Velocity, Untouched, Frequency; };
static_assert(sizeof(DampedValue) == 0x14);
struct Viewport {
    std::uint8_t Prefix[0x60];
    float Left, Top, Right, Bottom;
    std::uint8_t Gap[0x450];
    std::uint8_t Inverted;
};
static_assert(offsetof(Viewport, Inverted) == 0x4c0);
struct Vector2 { float X, Y; };
struct Vector3Bits { std::uint32_t X, Y, Z; };
struct CameraTranslation {
    std::uint8_t Prefix[8];
    std::uint32_t X;
    std::uint8_t Gap[0xc];
    std::uint32_t Y;
};
struct CameraOwner { std::uint8_t Prefix[0x40]; CameraTranslation* Transform; };
static_assert(offsetof(CameraTranslation, Y) == 0x18);
static_assert(offsetof(CameraOwner, Transform) == 0x40);
struct PointerMode { std::uint8_t Prefix[0x10]; std::uint32_t NameCrc; std::uint8_t Tail[0x3c]; };
static_assert(sizeof(PointerMode) == 0x50);

void Run_Leaf_Value_Selftest() {
    FILE* out = _wfopen(reimpl::game_path(L"reimpl_selftest_leaf_values.txt").c_str(), L"w");
    if (!out) return;
    constexpr std::array<std::int32_t, 11> bits{
        INT32_MIN, -1, 0, 1, 8, 16, 31, 32, 33, 34, INT32_MAX};
    unsigned index = 0;
    for (const auto count : bits) {
        QuantizedField field;
        std::memset(&field, 0xa5, sizeof(field));
        reimpl::call<void>(0x140241940, &field, count);
        Dump(out, "quantized", index++, &field, sizeof(field));
    }
    constexpr std::array<std::uint32_t, 12> values{
        0u, 0x80000000u, 0x3f800000u, 0xbf800000u, 0x3f000000u, 0x3c888889u,
        0x7f800000u, 0xff800000u, 0x7fc01234u, 1u, 0x7f7fffffu, 0xc1200000u};
    for (unsigned i = 0; i < values.size(); ++i) {
        CameraTranslation transform{};
        transform.X = values[i];
        transform.Y = values[(i + 5) % values.size()];
        CameraOwner camera{};
        camera.Transform = &transform;
        std::array<Vector3Bits, 2> vectors;
        std::memset(vectors.data(), 0xa5, sizeof(vectors));
        reimpl::call<void>(0x140261690, &camera, &vectors[0], &vectors[1]);
        Dump(out, "camera_origin", i, vectors.data(), sizeof(vectors));
    }
    index = 0;
    for (unsigned i = 0; i < values.size(); ++i) {
        for (unsigned j = 0; j < values.size(); ++j) {
            DampedValue value{
                std::bit_cast<float>(values[i]), std::bit_cast<float>(values[j]),
                std::bit_cast<float>(values[(i + j + 3) % values.size()]),
                std::bit_cast<float>(0x4f123456u),
                std::bit_cast<float>(values[(j + 2) % values.size()])};
            reimpl::call<void>(0x1402d0d40, &value,
                              std::bit_cast<float>(values[(i + j + 1) % values.size()]));
            Dump(out, "damped", index++, &value, sizeof(value));
        }
    }
    index = 0;
    for (const auto inverted : {std::uint8_t{0}, std::uint8_t{1}, std::uint8_t{255}}) {
        for (unsigned i = 0; i < values.size(); ++i) {
            for (unsigned zero_width = 0; zero_width < 2; ++zero_width) {
                Viewport view{};
                view.Left = -2.0f; view.Top = -3.0f;
                view.Right = zero_width ? view.Left : 5.0f; view.Bottom = 7.0f;
                view.Inverted = inverted;
                Vector2 result{};
                auto* returned = reimpl::call<Vector2*>(0x14026af80, &view, &result,
                    std::bit_cast<float>(values[i]),
                    std::bit_cast<float>(values[(i + 3) % values.size()]));
                std::fprintf(out, "viewport_return %u %d\n", index, returned == &result);
                Dump(out, "viewport", index++, &result, sizeof(result));
            }
        }
    }
    std::array<PointerMode, 53> modes{};
    for (unsigned i = 0; i < modes.size(); ++i) {
        char name[16];
        const auto length = std::snprintf(name, sizeof(name), "mode%u", i);
        modes[i].NameCrc = reimpl::call<std::uint32_t>(0x140215a30, name,
            static_cast<std::uint32_t>(length), std::uint32_t{0});
    }
    for (unsigned i = 0; i < 54; ++i) {
        char name[16];
        std::snprintf(name, sizeof(name), "mode%u", i);
        std::fprintf(out, "pointer_mode %u %08x\n", i,
            reimpl::call<std::uint32_t>(0x140262510, modes.data(), name));
    }
    std::fprintf(out, "pointer_null %08x\n",
        reimpl::call<std::uint32_t>(0x140262510, modes.data(), static_cast<const char*>(nullptr)));
    // Pure round-16 helpers: probe independently generated fixtures through
    // original entry points, so disable lines choose which code executes.
    for (unsigned i = 0; i < 256; ++i) {
        std::array<float, 4> color{};
        auto* returned = reimpl::call<void*>(0x1401f9370, color.data(),
            static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(255 - i),
            static_cast<std::uint8_t>(i ^ 0x55), static_cast<std::uint8_t>(i * 73));
        std::fprintf(out, "color_return %u %d\n", i, returned == color.data());
        Dump(out, "color_bytes", i, color.data(), sizeof(color));
    }
    for (unsigned i = 0; i < values.size(); ++i) {
        for (unsigned j = 0; j < values.size(); ++j) {
            std::array<std::uint32_t, 4> a{values[i], values[(i+1)%values.size()], values[(i+2)%values.size()], values[(i+3)%values.size()]};
            auto b = a;
            b[j % 4] = values[j];
            const auto equal = reimpl::call<bool>(0x1401f9680, a.data(), b.data());
            const auto different = reimpl::call<bool>(0x1401f96c0, a.data(), b.data());
            std::fprintf(out, "color_compare %u %u %d %d\n", i, j, equal, different);
            std::array<std::uint32_t, 12> matrix{};
            for (unsigned k = 0; k < matrix.size(); ++k) matrix[k] = values[(i+k*j+k)%values.size()];
            std::fprintf(out, "basis_sign %u %u %d\n", i, j,
                reimpl::call<bool>(0x14022dd30, matrix.data()));
        }
    }
    struct LockedImageFixture {
        std::uint8_t Prefix[0x80]; std::uint8_t Locked;
        std::uint8_t Gap[7]; std::uint32_t Pitch;
        std::uint8_t Gap2[4]; std::uint8_t* Pixels;
    };
    static_assert(offsetof(LockedImageFixture, Pixels) == 0x90);
    for (unsigned lock : {0u, 1u, 2u, 255u}) {
        for (unsigned y = 0; y < 3; ++y) {
            for (unsigned x = 0; x < 4; ++x) {
                std::array<std::uint8_t, 64> pixels;
                pixels.fill(0xa5);
                LockedImageFixture image{};
                image.Locked = static_cast<std::uint8_t>(lock);
                image.Pitch = 20; image.Pixels = pixels.data();
                reimpl::call<void>(0x14018dd30, &image, x, y, std::uint32_t{0x12345678});
                std::uint32_t pixel = 0xfeedface;
                reimpl::call<void>(0x14018dd60, &image, x, y, &pixel);
                std::fprintf(out, "pixel_read %u %u %u %08x\n", lock, x, y, pixel);
                Dump(out, "pixel_memory", lock*12+y*4+x, pixels.data(), pixels.size());
            }
        }
    }
    struct BoundsNodeFixture {
        void* Parent; std::uint32_t Index; std::uint8_t Gap[0x34];
        BoundsNodeFixture *Left, *Right;
    };
    static_assert(sizeof(BoundsNodeFixture) == 0x50);
    for (unsigned depth = 0; depth < 4; ++depth) {
        for (auto initial : {std::uint32_t{0}, std::uint32_t{10}, UINT32_MAX-2}) {
            std::array<BoundsNodeFixture, 15> nodes{};
            const unsigned count = (1u << (depth+1)) - 1;
            for (unsigned i = 0; i < count; ++i) {
                nodes[i].Index = 0xa5a5a5a5;
                if (i) nodes[i].Parent = &nodes[(i-1)/2];
                if (i*2+2 < count) { nodes[i].Left = &nodes[i*2+1]; nodes[i].Right = &nodes[i*2+2]; }
            }
            auto next = initial;
            reimpl::call<void>(0x1401a4150, nodes.data(), &next);
            std::fprintf(out, "bounds_tree %u %u %u %u", depth, initial, next,
                reimpl::call<std::uint32_t>(0x1401a46f0, nodes.data()));
            for (unsigned i = 0; i < count; ++i) std::fprintf(out, " %u", nodes[i].Index);
            std::fputc('\n', out);
        }
    }
    using TrailEntry = SquadLeaderDataPackClass::LeaderTrailStruct;
    unsigned fixture = 0;
    for (unsigned heap : {0u, 1u}) {
        for (int previous : {0, 3, 9}) {
            for (std::uint32_t capacity : {0u, 2u, 5u}) {
                for (std::uint8_t activate : {std::uint8_t{0}, std::uint8_t{1}}) {
                    for (std::uint8_t preserve : {std::uint8_t{0}, std::uint8_t{1}}) {
                        DynamicVectorClass<TrailEntry> trail{};
                        trail.IsAllocated = heap ? -1 : 0;
                        trail.VectorMax = previous;
                        trail.ActiveCount = previous ? previous - 1 : 0;
                        if (previous) {
                            const auto bytes = std::size_t(previous) * sizeof(TrailEntry);
                            trail.Vector = static_cast<TrailEntry*>(heap
                                ? HeapAlloc(GetProcessHeap(), 0, bytes)
                                : reimpl::call<void*>(0x140769c58, bytes));
                            std::memset(trail.Vector, 0x5a, bytes);
                        }
                        reimpl::call<void>(0x140560e00, &trail, capacity, activate, preserve);
                        std::fprintf(out, "trail_resize %u %d %d %d %d", fixture++,
                            trail.VectorMax, trail.ActiveCount, int(trail.IsAllocated), trail.Vector != nullptr);
                        const auto overlap = (previous < int(capacity)) ? previous : int(capacity);
                        for (int i = 0; i < trail.VectorMax; ++i) {
                            // The first12 bytes of a new ordinary element are unspecified.
                            // HeapReAlloc preserves old entries even when preserve=false.
                            const bool known_position = i < overlap && (heap || preserve);
                            if (known_position) {
                                const auto* bytes = reinterpret_cast<const std::uint8_t*>(&trail.Vector[i]);
                                for (unsigned j = 0; j < 12; ++j) std::fprintf(out, " %02x", bytes[j]);
                            }
                            // New heap bytes are unspecified too; ordinary allocations
                            // initialize the final12 bytes and copies preserve old ones.
                            if (!heap || i < overlap) {
                                for (auto word : trail.Vector[i].Unknown_0c) std::fprintf(out, " %08x", word);
                            }
                        }
                        std::fputc('\n', out);
                        if (trail.Vector) {
                            if (heap) HeapFree(GetProcessHeap(), 0, trail.Vector);
                            else reimpl::call<void>(0x140769c94, trail.Vector);
                        }
                    }
                }
            }
        }
    }
    {
        const auto result = reimpl::call<std::uint32_t>(0x140371a10);
        const std::array<std::uint32_t, 2> words{result, *reimpl::at<std::uint32_t>(0x140b2c314)};
        Dump(out, "default_name_crc", 0, words.data(), sizeof(words));
        struct Owner { std::uint8_t Prefix[0x200]; void* Object; };
        static_assert(offsetof(Owner, Object) == 0x200);
        for (unsigned present = 0; present < 2; ++present) {
            std::uint64_t marker = 0;
            Owner owner{};
            owner.Object = present ? &marker : nullptr;
            void* object = reimpl::call<void*>(0x140390d90, &owner);
            std::fprintf(out, "ensure_radar %u %d %d", present, object != nullptr, object == owner.Object);
            if (!present && object) {
                auto* radar = static_cast<RadarMapDataPackClass*>(object);
                std::fprintf(out, " %d %d %u", int(radar->Flag08), radar->Target == nullptr, radar->Value18);
                reimpl::call<void>(0x1405329b0, radar);
                reimpl::call<void>(0x140769c94, radar);
            }
            std::fputc('\n', out);
        }
    }
    {
        struct Matrix { float M[3][4]; };
        static_assert(sizeof(Matrix) == 0x30);
        constexpr std::array<std::uintptr_t, 3> rotations{0x1402cf8d0, 0x1402cf9e0, 0x1400480f0};
        constexpr std::array<std::uint32_t, 12> angles{0u, 0x80000000u, 1u, 0x1d000000u,
            0x1d000001u, 0x3f000000u, 0xbf800000u, 0x3fc90fdbu, 0x40c90fdbu,
            0x7f800000u, 0xff800000u, 0x7fc01234u};
        for (unsigned axis = 0; axis < rotations.size(); ++axis) {
            for (unsigned ai = 0; ai < angles.size(); ++ai) {
                for (unsigned variant = 0; variant < 3; ++variant) {
                    Matrix matrix{};
                    for (int row = 0; row < 3; ++row) for (int col = 0; col < 4; ++col)
                        matrix.M[row][col] = variant == 0 ? float(row == col) :
                            (variant == 1 ? float((row * 4 + col) - 5) * 0.25f : -0.0f);
                    reimpl::call<void>(rotations[axis], &matrix, std::bit_cast<float>(angles[ai]));
                    Dump(out, "rotation_xyz", axis * 100 + ai * 3 + variant, &matrix, sizeof(matrix));
                }
            }
        }
        for (unsigned variant = 0; variant < 12; ++variant) {
            Matrix source{};
            for (unsigned row = 0; row < 3; ++row) for (unsigned col = 0; col < 4; ++col) {
                if (variant < 4) source.M[row][col] = row == col ? float(variant) : float(col == 3) * -2.0f;
                else source.M[row][col] = float(int(row * 4 + col) - int(variant)) * 0.25f;
            }
            if (variant == 10) source.M[0][0] = std::bit_cast<float>(0x7fc01234u);
            if (variant == 11) source.M[0][0] = std::bit_cast<float>(0x7f800000u);
            Matrix separate;
            std::memset(&separate, 0xa5, sizeof(separate));
            reimpl::call<void>(0x14022d410, &source, &separate);
            Dump(out, "inverse_separate", variant, &separate, sizeof(separate));
            reimpl::call<void>(0x14022d410, &source, &source);
            Dump(out, "inverse_in_place", variant, &source, sizeof(source));
        }
    }
    {
        struct SoundReference { void* Event; char* Name; };
        using SoundRegistry = DynamicVectorClass<SoundReference*>;
        auto* registry = reimpl::at<SoundRegistry>(0x140a2bb30);
        const int initial = registry->ActiveCount;
        alignas(16) std::uint8_t storage[24][sizeof(SoundReference)];
        std::uint64_t marker = 0;
        for (unsigned i = 0; i < 24; ++i) {
            std::memset(storage[i], 0xa5, sizeof(storage[i]));
            void* result = reimpl::call<void*>(0x1404c3ee0, storage[i]);
            SoundReference state;
            std::memcpy(&state, storage[i], sizeof(state));
            bool found = false;
            for (int j = 0; j < registry->ActiveCount; ++j)
                found |= registry->Vector[j] == reinterpret_cast<SoundReference*>(storage[i]);
            std::fprintf(out, "sound_construct %u %d %d %d %d %d\n", i,
                result == storage[i], state.Event == nullptr, state.Name == nullptr,
                found, registry->ActiveCount - initial);
            state.Event = &marker;
            if (i & 1) {
                state.Name = static_cast<char*>(reimpl::call<void*>(0x140769c58, std::size_t{48}));
                std::strcpy(state.Name, "owned sound reference fixture");
            }
            std::memcpy(storage[i], &state, sizeof(state));
        }
        for (unsigned i = 0; i < 24; ++i) {
            const unsigned sound_index = (i * 7) % 24;
            reimpl::call<void>(0x1404c47c0, storage[sound_index]);
            SoundReference state;
            std::memcpy(&state, storage[sound_index], sizeof(state));
            bool found = false;
            for (int j = 0; j < registry->ActiveCount; ++j)
                found |= registry->Vector[j] == reinterpret_cast<SoundReference*>(storage[sound_index]);
            std::fprintf(out, "sound_destroy %u %d %d %d %d\n", sound_index,
                state.Event == &marker, state.Name == nullptr, found, registry->ActiveCount - initial);
        }
    }
    {
        constexpr std::array<std::uint32_t,12> math_bits{0u,0x80000000u,1u,0x3f800000u,
            0xbf800000u,0x3a83126fu,0x43b40000u,0xc3b40000u,0x44340000u,
            0x7f800000u,0xff800000u,0x7fc01234u};
        unsigned math_case = 0;
        for (unsigned a = 0; a < math_bits.size(); ++a) for (unsigned c = 0; c < math_bits.size(); ++c) {
            float first[3]{0,0,0}, second[3]{0,0,0};
            const unsigned axis = (a + c) % 3;
            first[axis] = std::bit_cast<float>(math_bits[a]);
            second[axis] = std::bit_cast<float>(math_bits[c]);
            const bool same = reimpl::call<bool>(0x140386170, first, second);
            std::fprintf(out, "angle_tolerance %u %d\n", math_case++, same);
        }
        math_case = 0;
        for (unsigned variant = 0; variant < 24; ++variant) for (unsigned alias = 0; alias < 3; ++alias) {
            float memory[12];
            for (unsigned i = 0; i < 12; ++i) memory[i] = float(int(i) - 5) * 0.5f;
            memory[0] = std::bit_cast<float>(math_bits[variant % math_bits.size()]);
            memory[4] = std::bit_cast<float>(math_bits[(variant * 5 + 3) % math_bits.size()]);
            float* out_box = memory + (alias == 0 ? 6 : alias == 1 ? 0 : 3);
            reimpl::call<void>(0x14016f660, out_box, memory, memory + 3);
            Dump(out, "box_corners_alias", math_case++, out_box, 24);
        }
        math_case = 0;
        const float rectangles[12][4] = {
            {0,0,1,1}, {-2,3,4,5}, {-0.0f,0,0,1}, {4,5,-1,2},
            {0,0,1,0}, {1,-1,1,-1},
            {std::bit_cast<float>(0x7fc01234u),2,1,3},
            {1,std::bit_cast<float>(0x7fc05678u),2,3},
            {1,2,std::bit_cast<float>(0x7fc01234u),3},
            {1,2,3,std::bit_cast<float>(0x7fc05678u)},
            {std::bit_cast<float>(0x7f800000u),-0.0f,2,4},
            {-0.0f,-0.0f,std::bit_cast<float>(1u),std::bit_cast<float>(1u)}};
        for (const auto& a : rectangles) for (const auto& c : rectangles) for (unsigned alias = 0; alias < 3; ++alias) {
            float memory[12];
            std::memcpy(memory,a,16); std::memcpy(memory+4,c,16); std::memset(memory+8,0xa5,16);
            float* output = memory + (alias == 0 ? 8 : alias == 1 ? 0 : 4);
            reimpl::call<float*>(0x1406b0c90, output, memory, memory + 4);
            Dump(out,"rectangle_union_alias",math_case++,output,16);
        }
        math_case = 0;
        constexpr float spans[8][2]{{0,0},{0.25f,0.25f},{0.1f,0.9f},{0.9f,0.1f},
            {1,1},{-1,2},{2,-1},{0.5f,0.5f}};
        for (auto value : math_bits) for (const auto& span : spans) {
            const float result = reimpl::call<float>(0x14049bb40,std::uintptr_t{0},
                std::bit_cast<float>(value),span[0],span[1]);
            Dump(out,"integrated_ramp",math_case++,&result,4);
        }
    }
    {
        constexpr std::uint32_t fixture_bits[]{0,0x80000000u,1,0x3f800000u,0xbf800000u,0x3f000000u,
            0x40000000u,0x42c80000u,0x7f800000u,0xff800000u,0x7fc01234u,0x7fc05678u};
        unsigned fixture_index = 0;
        for (unsigned i = 0; i < 12; ++i) for (unsigned j = 0; j < 8; ++j) {
            float matrix[16]; std::memset(matrix,0xa5,sizeof(matrix));
            reimpl::call<void>(0x140232220,matrix,std::bit_cast<float>(fixture_bits[i]),
                float(int(j)-3)*0.5f,j==0?0.0f:0.125f,float(j)*64.0f);
            Dump(out,"perspective_matrix",fixture_index++,matrix,sizeof(matrix));
        }
        fixture_index = 0;
        for (unsigned i = 0; i < 12; ++i) for (unsigned j = 0; j < 8; ++j) {
            float matrix[16]; std::memset(matrix,0xa5,sizeof(matrix));
            reimpl::call<void>(0x140232370,matrix,std::bit_cast<float>(fixture_bits[i]),float(int(j)-3),
                float(j)*-0.5f,float(j)*0.75f,0.125f,float(j)*64.0f);
            Dump(out,"orthographic_matrix",fixture_index++,matrix,sizeof(matrix));
        }
        struct HeightCellFixture { std::int16_t Height; std::uint16_t Flags; };
        struct HeightmapFixture {
            std::uint8_t Prefix[0x10]; std::int32_t Width, Height;
            std::uint8_t Gap18[8]; HeightCellFixture* Cells;
            std::uint8_t Gap28[0x58]; bool BoundsDirty; std::uint8_t Gap81[3];
            float Center[3], Extent[3], CellSize, PositionScale, HeightScale;
        };
        static_assert(offsetof(HeightmapFixture,PositionScale)==0xa0);
        HeightCellFixture cells[35];
        for (unsigned i=0;i<35;++i) { cells[i].Height=static_cast<std::int16_t>(int(i)*2017-32768);cells[i].Flags=static_cast<std::uint16_t>(i); }
        HeightmapFixture terrain{}; terrain.Width=7;terrain.Height=5;terrain.Cells=cells;
        fixture_index=0;
        constexpr float coordinates[]{-100,-1.51f,-0.51f,-0.5f,-0.49f,-0.0f,0.0f,0.49f,0.5f,0.51f,1.5f,4.5f,6.49f,100};
        for(float scale : {0.0f,0.5f,1.0f,-2.0f}) for(float x:coordinates) for(float y:coordinates) {
            terrain.PositionScale=scale;
            const float position[]{x,y};
            auto* cell=reimpl::call<HeightCellFixture*>(0x140133b10,&terrain,position);
            const auto cell_index=static_cast<std::int32_t>(cell-cells);
            Dump(out,"heightmap_cell",fixture_index++,&cell_index,4);
        }
        fixture_index=0;
        for(float scale : {0.0f,0.125f,-2.0f}) for(int x : {-10,-1,0,3,6,7,100}) for(int y : {-10,-1,0,2,4,5,100}) {
            terrain.HeightScale=scale;
            const float height=reimpl::call<float>(0x140135920,&terrain,x,y);
            Dump(out,"heightmap_height",fixture_index++,&height,4);
        }
        fixture_index=0;
        for(float size : {0.5f,1.0f,2.0f,-1.0f}) for(float height_scale : {0.0f,0.125f,-2.0f}) {
            terrain.CellSize=size;terrain.PositionScale=1.0f/size;terrain.HeightScale=height_scale;
            for(float x:coordinates) for(float y:coordinates) {
                const float result=reimpl::call<float>(0x140135140,&terrain,x,y);
                Dump(out,"terrain_bilinear",fixture_index++,&result,4);
            }
        }
        fixture_index=0;
        for(float size : {0.0f,0.5f,1.0f,2.0f,-1.0f}) for(float height_scale : {0.0f,0.125f,-2.0f}) {
            terrain.CellSize=size;terrain.HeightScale=height_scale;terrain.BoundsDirty=true;
            float bounds[6];std::memset(bounds,0xa5,sizeof(bounds));
            reimpl::call<void>(0x1401320d0,&terrain,bounds);
            Dump(out,"terrain_bounds",fixture_index,bounds,sizeof(bounds));
            Dump(out,"terrain_bounds_dirty",fixture_index,&terrain.BoundsDirty,1);
            terrain.Center[0]=123.0f;terrain.Extent[2]=456.0f;
            reimpl::call<void>(0x1401320d0,&terrain,bounds);
            Dump(out,"terrain_bounds_cached",fixture_index++,bounds,sizeof(bounds));
        }
        struct FogFixture {
            std::uint8_t* Levels; std::uint16_t* Ages; std::uint8_t* Gaps;
            std::uint8_t Gap18[8]; std::int32_t Count; std::uint8_t Gap24[0x20];
            std::int32_t GapReference; std::uint8_t Gap48[8]; std::uint8_t Dirty;
        };
        static_assert(offsetof(FogFixture,GapReference)==0x44 && offsetof(FogFixture,Dirty)==0x50);
        fixture_index=0;
        for(std::uint16_t age : {std::uint16_t{0},std::uint16_t{1},std::uint16_t{65534},std::uint16_t{65535}}) {
            std::uint8_t levels[]{0,1,15,16,238,239,255};
            std::uint16_t ages[7];std::uint8_t gaps[7];
            for(unsigned i=0;i<7;++i) {ages[i]=age;gaps[i]=0x7b;}
            FogFixture fog{};fog.Levels=levels;fog.Ages=ages;fog.Gaps=gaps;fog.Count=7;
            reimpl::call<void>(0x1404c1560,&fog);
            Dump(out,"fog_levels",fixture_index,levels,sizeof(levels));
            Dump(out,"fog_ages",fixture_index,ages,sizeof(ages));
            Dump(out,"fog_gaps",fixture_index,gaps,sizeof(gaps));
            Dump(out,"fog_dirty",fixture_index++,&fog.Dirty,1);
        }
    }
    {
        struct RecordsFixture { std::uint8_t Prefix[0x40]; std::map<std::uint32_t,void*> Records; } records{};
        static_assert(offsetof(RecordsFixture,Records)==0x40);
        const std::uint32_t ids[]{0,1,7,31,1024,0x7fffffffu,0x80000000u,0xfffffffeu,0xffffffffu};
        unsigned fixture_index=0;
        for(unsigned count=0;count<=9;++count) {
            records.Records.clear();
            for(unsigned i=0;i<count;++i) records.Records[ids[(i*7)%9]]=reinterpret_cast<void*>(std::uintptr_t(i+1));
            for(auto id:ids) {
                const auto result=reimpl::call<std::uintptr_t>(0x140407db0,&records,id);
                Dump(out,"record_id_lookup",fixture_index++,&result,sizeof(result));
            }
            for(std::uint32_t id : {2u,6u,8u,30u,32u,1023u,1025u,0x80000001u}) {
                const auto result=reimpl::call<std::uintptr_t>(0x140407db0,&records,id);
                Dump(out,"record_id_absent",fixture_index++,&result,sizeof(result));
            }
        }
    }
    {
        const std::uint32_t fixture_bits[]{0,0x80000000u,1,0x3f800000u,0xbf800000u,0x43b40000u,
            0x44340000u,0x7f800000u,0xff800000u,0x7fc01234u,0x7fc05678u};
        unsigned fixture_index=0;
        for(unsigned i=0;i<11;++i) for(unsigned j=0;j<11;++j) for(unsigned alias=0;alias<3;++alias) {
            float memory[9];
            for(unsigned k=0;k<3;++k) {memory[k]=std::bit_cast<float>(fixture_bits[(i+k)%11]);memory[k+3]=std::bit_cast<float>(fixture_bits[(j+k*3)%11]);}
            std::memset(memory+6,0xa5,12);
            float* output=memory+(alias==0?6:alias==1?0:3);
            auto* returned=reimpl::call<float*>(0x14020b100,memory,output,memory+3);
            Dump(out,"euler_subtract",fixture_index,output,12);
            const std::uint8_t expected_return=returned==output;
            Dump(out,"euler_return",fixture_index++,&expected_return,1);
        }
        fixture_index=0;
        for(unsigned variant=0;variant<16;++variant) {
            float coefficients[27];
            for(unsigned i=0;i<27;++i) coefficients[i]=variant<4?float(int(i)-13)*float(variant)*0.03125f:
                std::bit_cast<float>(fixture_bits[(variant+i*3)%11]);
            float matrices[48];std::memset(matrices,0xa5,sizeof(matrices));
            reimpl::call<void>(0x1402374a0,coefficients,matrices,matrices+16,matrices+32);
            Dump(out,"sh_irradiance",fixture_index++,matrices,sizeof(matrices));
        }
        struct SplineKeyFixture {
            float Value[3],Tangent[3];std::uint8_t Unknown18[0x20];float Scale;
            std::uint8_t Unknown3c[0x18];
        };
        static_assert(sizeof(SplineKeyFixture)==0x54 && offsetof(SplineKeyFixture,Scale)==0x38);
        struct SplineFixture { DynamicVectorClass<SplineKeyFixture> Position,Rotation; };
        fixture_index=0;
        for(auto address : {std::uintptr_t{0x140499ef0},std::uintptr_t{0x14049a1d0}})
        for(int count : {0,1,2,3,5,6,9,10,17,30}) for(unsigned variant=0;variant<8;++variant) {
            SplineKeyFixture keys[30];std::memset(keys,0xa5,sizeof(keys));
            for(int i=0;i<count;++i) {
                for(unsigned k=0;k<3;++k) keys[i].Value[k]=variant<4?float(i*i+int(k)*3-20)*float(variant)*0.25f:
                    std::bit_cast<float>(fixture_bits[(unsigned(i)*3+k+variant)%11]);
                keys[i].Scale=variant<4?float(variant)*-0.125f:std::bit_cast<float>(fixture_bits[(unsigned(i)+variant)%11]);
            }
            SplineFixture track{};track.Position.Vector=track.Rotation.Vector=keys;
            track.Position.ActiveCount=track.Rotation.ActiveCount=count;
            track.Position.VectorMax=track.Rotation.VectorMax=count;
            reimpl::call<void>(address,&track);
            Dump(out,address==0x140499ef0?"position_tangents":"rotation_tangents",fixture_index++,keys,sizeof(keys));
        }
    }
    {
        struct NamedSoundFixture { std::string Name; void* Event; };
        static_assert(sizeof(NamedSoundFixture)==0x28 && offsetof(NamedSoundFixture,Event)==0x20);
        const std::uintptr_t constructors[]{0x1404c3b10,0x1404c41c0};
        const std::uintptr_t destructors[]{0x1404c46f0,0x1404c4800};
        const std::uintptr_t registries[]{0x140a2bb60,0x140a2bb48};
        unsigned fixture_index=0;
        for(unsigned kind=0;kind<2;++kind) {
            alignas(NamedSoundFixture) std::uint8_t memory[24][sizeof(NamedSoundFixture)];
            auto* registry=reimpl::at<DynamicVectorClass<void*>>(registries[kind]);
            int base_count=0;
            for(unsigned i=0;i<24;++i) {
                std::memset(memory[i],0xa5,sizeof(memory[i]));
                auto* sound=reimpl::call<NamedSoundFixture*>(constructors[kind],memory[i]);
                if(i==0)base_count=registry->ActiveCount-1;
                const std::uint32_t initialized[]{sound==reinterpret_cast<void*>(memory[i]),
                    sound->Name.empty(),sound->Event==nullptr,
                    static_cast<std::uint32_t>(registry->ActiveCount-base_count),
                    registry->Vector[registry->ActiveCount-1]==sound};
                Dump(out,"named_sound_construct",fixture_index++,initialized,sizeof(initialized));
                sound->Event=reinterpret_cast<void*>(std::uintptr_t(0x12340000u+i));
                const std::size_t lengths[]{0,1,15,16,31,255,4095,4096};
                sound->Name=std::string(lengths[i%8],char('A'+i));
            }
            for(unsigned i=0;i<24;++i) {
                const unsigned which=(i*7)%24;
                reimpl::call<void>(destructors[kind],memory[which]);
                std::uint64_t size_capacity[2];std::memcpy(size_capacity,memory[which]+0x10,16);
                std::uintptr_t event;std::memcpy(&event,memory[which]+0x20,8);
                bool present=false;
                for(int j=0;j<registry->ActiveCount;++j)present|=registry->Vector[j]==memory[which];
                const std::uint64_t destroyed[]{size_capacity[0],size_capacity[1],memory[which][0],
                    event==std::uintptr_t(0x12340000u+which),present,
                    static_cast<std::uint64_t>(registry->ActiveCount-base_count)};
                Dump(out,"named_sound_destroy",fixture_index++,destroyed,sizeof(destroyed));
            }
        }
    }
    {
        constexpr std::uint32_t samples[]{0,0x80000000,0x3f800000,0xbf800000,0x42340000,
            0xc2b40000,0x43b40000,0x00800000,1,0x7f800000,0xff800000,0x7fc01234};
        unsigned fixture_index=0;
        for(unsigned i=0;i<12;++i) for(unsigned j=0;j<12;++j) for(unsigned alias=0;alias<2;++alias) {
            float matrix[12];for(auto& value:matrix)value=std::bit_cast<float>(0x4a123456u);
            float angles[]{std::bit_cast<float>(samples[i]),std::bit_cast<float>(samples[j]),
                std::bit_cast<float>(samples[(i+j+3)%12])};
            const float* input=angles;
            if(alias){std::memcpy(matrix+3,angles,sizeof(angles));input=matrix+3;}
            reimpl::call<void>(0x14020b350,input,matrix);
            Dump(out,"euler_matrix",fixture_index++,matrix,sizeof(matrix));
        }
        fixture_index=0;
        for(unsigned i=0;i<12;++i) for(unsigned j=0;j<12;++j) {
            float start[]{std::bit_cast<float>(samples[i]),-3,7};
            float end[]{std::bit_cast<float>(samples[j]),float(int(i)-4),float(int(j)-7)};
            if(i==j)std::memcpy(end,start,sizeof(start));
            float matrix[12];std::memset(matrix,0xa5,sizeof(matrix));
            reimpl::call<void>(0x14022d600,matrix,start,end,std::bit_cast<float>(samples[(i+j)%12]));
            Dump(out,"look_at_matrix",fixture_index++,matrix,sizeof(matrix));
        }
        fixture_index=0;
        for(unsigned i=0;i<12;++i) for(unsigned j=0;j<12;++j) for(unsigned alias=0;alias<3;++alias) {
            float coefficients[27];
            for(unsigned k=0;k<27;++k)coefficients[k]=std::bit_cast<float>(samples[(i+k)%12]);
            float direction[]{std::bit_cast<float>(samples[j]),0.25f,-0.5f};
            float color[]{0.125f,std::bit_cast<float>(samples[(j+3)%12]),0.75f};
            reimpl::call<void>(0x140236550,coefficients,alias==1?coefficients+1:direction,
                alias==2?coefficients+3:color,std::bit_cast<float>(samples[i]));
            Dump(out,"sh_accumulate",fixture_index++,coefficients,sizeof(coefficients));
        }
    }
    {
        struct Vertex {float Position[3];std::uint8_t Other[0x20];};
        struct BoundsFixture {
            std::uint8_t Prefix[0x98];std::vector<Vertex> Vertices;
            std::uint8_t Gap[0x128-0xb0];float Center[3],Extent[3];
        };
        static_assert(sizeof(Vertex)==0x2c && offsetof(BoundsFixture,Center)==0x128);
        unsigned fixture_index=0;
        constexpr std::uint32_t specials[]{0,0x80000000,0x3f800000,0xbf800000,0x7fc01234,0x7f800000,0xff800000};
        for(unsigned count: {0u,1u,2u,3u,4u,5u,6u,8u,9u,10u,13u,17u,31u})
            for(unsigned variant=0;variant<7;++variant) {
                BoundsFixture owner{};owner.Vertices.resize(count);
                for(unsigned i=0;i<count;++i)for(unsigned j=0;j<3;++j)
                    owner.Vertices[i].Position[j]=std::bit_cast<float>(specials[(i+j+variant)%7]);
                for(unsigned j=0;j<3;++j){owner.Center[j]=float(j+71);owner.Extent[j]=float(j+97);}
                reimpl::call<void>(0x14015c6f0,&owner);
                Dump(out,"vertex_bounds",fixture_index++,owner.Center,24);
            }
    }
    {
        constexpr std::uint32_t samples[]{0,0x80000000,0x3f800000,0xbf800000,0x3f000000,
            0x40000000,0x7fc01234,0x7f800000,0xff800000,1};
        unsigned fixture_index=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(unsigned alias=0;alias<3;++alias) {
            float first[4],second[4],output[4];
            for(unsigned k=0;k<4;++k){first[k]=std::bit_cast<float>(samples[(i+k)%10]);second[k]=std::bit_cast<float>(samples[(j+k)%10]);}
            float* result=alias==1?first:alias==2?second:output;
            auto* returned=reimpl::call<float*>(0x1401f9700,first,result,second);
            Dump(out,"saturated_color",fixture_index,result,16);
            std::fprintf(out,"saturated_return %u %d\n",fixture_index++,returned==result);
        }
        fixture_index=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(unsigned alias=0;alias<4;++alias) {
            float memory[12];for(auto& value:memory)value=std::bit_cast<float>(0x4a123456u);
            const float parameters[]{std::bit_cast<float>(samples[i]),std::bit_cast<float>(samples[j]),
                std::bit_cast<float>(samples[(i+j)%10]),std::bit_cast<float>(samples[(j+3)%10])};
            std::memcpy(memory,parameters,sizeof(parameters));
            float* first=alias==1?nullptr:alias==2?memory:memory+4;
            float* second=alias==3?first:memory+8;
            reimpl::call<void>(0x14015d880,memory,std::bit_cast<float>(samples[(i+3)%10]),first,second);
            Dump(out,"texture_rows",fixture_index++,memory,sizeof(memory));
        }
        struct Plane {float Normal[3],Distance;};
        struct Planes {std::uint8_t Prefix[0x30];Plane Values[6];};
        Planes planes{};
        for(unsigned axis=0;axis<3;++axis){planes.Values[axis*2].Normal[axis]=1;planes.Values[axis*2+1].Normal[axis]=-1;
            planes.Values[axis*2].Distance=planes.Values[axis*2+1].Distance=1;}
        fixture_index=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j) {
            float point[]{std::bit_cast<float>(samples[i]),std::bit_cast<float>(samples[j]),
                std::bit_cast<float>(samples[(i+j)%10])};
            const auto result=reimpl::call<std::uint32_t>(0x14020bd00,&planes,point);
            Dump(out,"plane_classify",fixture_index++,&result,4);
        }
        struct TextureFixture {std::uint8_t Prefix[0x60];float Left,Bottom,Right,Top;
            std::uint8_t Gap[0xe8-0x70];std::int32_t Width,Height;
            std::uint8_t Gap2[0x4c0-0xf0];std::uint8_t Flipped;};
        static_assert(offsetof(TextureFixture,Flipped)==0x4c0);
        fixture_index=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(unsigned variant=0;variant<4;++variant) {
            TextureFixture view{};view.Left=-2;view.Right=variant==2?-2.0f:7.0f;view.Bottom=-3;view.Top=variant==3?-3.0f:9.0f;
            view.Width=variant==1?0:1024;view.Height=variant==1?0:768;view.Flipped=static_cast<std::uint8_t>(variant%2);
            float result[2];reimpl::call<float*>(0x14026b270,&view,result,std::bit_cast<float>(samples[i]),std::bit_cast<float>(samples[j]));
            Dump(out,"screen_texture",fixture_index++,result,sizeof(result));
        }
    }
    {
        const float angles[]{0,-0.0f,1,-1,90,180,-180,359,360,361,719,-721};
        unsigned fixture_index=0;
        for(float first:angles)for(float second:angles)for(float fraction:{-1.0f,0.0f,0.25f,0.5f,1.0f,2.0f}) {
            const float result=reimpl::call<float>(0x14063efd0,first,second,fraction);
            Dump(out,"wrapped_angle",fixture_index++,&result,4);
        }
        fixture_index=0;
        for(unsigned i=0;i<12;++i)for(unsigned j=0;j<12;++j)for(unsigned alias=0;alias<3;++alias) {
            float memory[9]{angles[i],angles[(i+3)%12],angles[(i+7)%12],
                angles[j],angles[(j+3)%12],angles[(j+7)%12],99,97,93};
            float* result=alias==0?memory+6:alias==1?memory:memory+3;
            auto* returned=reimpl::call<float*>(0x14063ea50,result,memory,memory+3,0.25f);
            Dump(out,"wrapped_angles",fixture_index,memory,sizeof(memory));
            std::fprintf(out,"wrapped_angles_return %u %d\n",fixture_index++,returned==result);
        }
    }
    {
        struct Reservation {std::uint32_t Used,Limit;std::uint8_t Gap[8];CRITICAL_SECTION Lock;};
        static_assert(offsetof(Reservation,Lock)==0x10);
        unsigned fixture_index=0;
        for(std::uint32_t used:{0u,1u,9u,10u,0x7fffffffu,0xffffffffu})
        for(std::uint32_t limit:{0u,10u,0xffffffffu})for(std::uint32_t count:{0u,1u,11u,0xffffffffu})
        for(std::uint8_t force:{std::uint8_t{0},std::uint8_t{1},std::uint8_t{255}}) {
            Reservation state{};state.Used=used;state.Limit=limit;InitializeCriticalSection(&state.Lock);
            const auto result=reimpl::call<std::uint32_t>(0x14023c340,&state,count,force);
            const std::uint32_t output[]{result,state.Used,state.Limit};
            Dump(out,"reservation",fixture_index++,output,sizeof(output));DeleteCriticalSection(&state.Lock);
        }
    }
    {
        struct Point { float Position[3]; std::uint8_t Padding[0x34-12]; };
        struct Path { Point* Begin; Point* End; Point* Capacity; };
        static_assert(sizeof(Point)==0x34);
        const std::uint32_t lateBits[]{0,0x80000000u,0x3f800000u,0xbf800000u,0x3e800000u,0x40000000u,
            1,0x80000001u,0x7f800000u,0xff800000u,0x7fc01234u,0xffc05678u};
        unsigned lateFixture=0;
        for(unsigned count:{0u,1u,2u,3u,7u})
        for(std::uint32_t lateIndex:{0u,1u,count?count-1:0u,count,count+7,0xffffffffu})
        for(unsigned sample=0;sample<12;++sample) for(unsigned alias=0;alias<3;++alias) {
            Point points[7]{};
            for(unsigned i=0;i<7;++i)for(unsigned axis=0;axis<3;++axis)
                points[i].Position[axis]=std::bit_cast<float>(lateBits[(sample+i*3+axis)%12]);
            Path path{points,points+count,points+7};
            float output[3]{91,93,97};
            float* target=alias==0?output:alias==1?points[0].Position:points[count?count-1:0].Position;
            auto* returned=reimpl::call<float*>(0x14054fd70,&path,target,lateIndex,std::bit_cast<float>(lateBits[(sample+5)%12]));
            Dump(out,"path_interpolate",lateFixture,target,12);
            Dump(out,"path_interpolate_source",lateFixture,points,sizeof(points));
            std::fprintf(out,"path_interpolate_return %u %d\n",lateFixture++,returned==target);
        }
    }
    {
        const float angles[]{0,-0.0f,1,-1,90,180,-180,360,-720,std::bit_cast<float>(0x7fc12345u)};
        const float tolerances[]{0,-1,0.01f,1,89,90,180,std::bit_cast<float>(0x7fc56789u)};
        unsigned lateFixture=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(const auto tolerance:tolerances) {
            const float first[]{angles[i],angles[(i+3)%10],angles[(i+7)%10]};
            const float second[]{angles[j],angles[(j+3)%10],angles[(j+7)%10]};
            const auto result=reimpl::call<bool>(0x14020ae40,first,second,tolerance);
            std::fprintf(out,"euler_within %u %d\n",lateFixture++,result);
        }
    }
    {
        struct Point {std::uint8_t Data[0x2c];};
        struct Ribbon {std::uint8_t Prefix[0x48];float Opacity;std::uint8_t Gap4c[0x18];
            std::int32_t Kind;float Start,End;std::uint8_t Gap70[4];float Time;std::uint8_t Gap78[0x20];
            std::vector<Point> Points;std::uint8_t Gapb0[0x18];float* Times;std::uint8_t Gapd0[0x10];std::uint8_t* Hidden;};
        static_assert(offsetof(Ribbon,Points)==0x98 && offsetof(Ribbon,Hidden)==0xe0);
        const std::uint32_t samples[]{0,0x80000000u,0x3f800000u,0xbf800000u,0x40000000u,1,
            0x7f800000u,0xff800000u,0x7fc01234u,0x7fc05678u};
        unsigned lateFixture=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(unsigned mode=0;mode<6;++mode) {
            Ribbon ribbon{};ribbon.Points.resize(3);ribbon.Opacity=std::bit_cast<float>(samples[(i+3)%10]);
            ribbon.Start=std::bit_cast<float>(samples[i]);ribbon.End=std::bit_cast<float>(samples[j]);
            ribbon.Time=std::bit_cast<float>(samples[(j+5)%10]);float times[3]{std::bit_cast<float>(samples[(i+j)%10]),0,0};
            std::uint8_t hidden[3]{static_cast<std::uint8_t>(mode==1?255:0),0,0};ribbon.Times=times;ribbon.Hidden=hidden;
            const auto result=reimpl::call<float>(0x14015d320,&ribbon,std::int32_t(mode>1?mode-2:0));
            Dump(out,"ribbon_opacity",lateFixture++,&result,4);
        }
    }
    {
        struct Cubic {float Constant,Linear,Quadratic,Term;};
        struct Curve {std::uint8_t Prefix[0x28];Cubic* X;void* EndX;void* CapacityX;Cubic* Y;void* EndY;void* CapacityY;Cubic* Z;};
        const std::uint32_t lateBits[]{0,0x80000000u,0x3f800000u,0xbf800000u,0x40000000u,1,0x7f800000u,0xff800000u,0x7fc01234u,0x7fc05678u};
        const auto saved_index=*reimpl::at<std::int32_t>(0x140a7e3a0);unsigned lateFixture=0;
        for(unsigned sample=0;sample<10;++sample)for(unsigned time=0;time<10;++time)for(std::int32_t lateIndex=0;lateIndex<3;++lateIndex) {
            Cubic lateValues[3][3];for(unsigned axis=0;axis<3;++axis)for(unsigned i=0;i<3;++i)
                lateValues[axis][i]={99,std::bit_cast<float>(lateBits[(sample+axis+i)%10]),std::bit_cast<float>(lateBits[(sample+axis+i+3)%10]),std::bit_cast<float>(lateBits[(sample+axis+i+7)%10])};
            Curve curve{};curve.X=lateValues[0];curve.Y=lateValues[1];curve.Z=lateValues[2];*reimpl::at<std::int32_t>(0x140a7e3a0)=lateIndex;
            const auto result=reimpl::call<float>(0x1402310d0,&curve,std::bit_cast<float>(lateBits[time]));
            Dump(out,"cubic_speed",lateFixture++,&result,4);
        }
        *reimpl::at<std::int32_t>(0x140a7e3a0)=saved_index;
    }
    {
        struct Settings {std::uint8_t Prefix[0x30];std::uint32_t Near,Far;std::uint8_t Gap[0xc];std::int32_t Orthographic;
            float Fov,Aspect,Left,Right,Bottom,Top;};
        struct Owner {std::uint8_t Prefix[0x40];Settings* Data;};
        static_assert(offsetof(Settings,Left)==0x50);
        const std::uint32_t lateBits[]{0,0x80000000u,0x3f800000u,0xbf800000u,0x40000000u,1,0x7f800000u,0xff800000u,0x7fc01234u,0x7fc05678u};
        unsigned lateFixture=0;
        for(unsigned i=0;i<10;++i)for(unsigned j=0;j<10;++j)for(unsigned mode=0;mode<8;++mode) {
            Settings settings{};settings.Near=lateBits[(i+1)%10];settings.Far=lateBits[(j+1)%10];settings.Orthographic=mode%2;
            settings.Fov=std::bit_cast<float>(lateBits[i]);settings.Aspect=std::bit_cast<float>(lateBits[j]);settings.Left=-7;settings.Right=11;settings.Bottom=-13;settings.Top=17;
            Owner owner{};owner.Data=&settings;std::uint32_t output[6]{71,73,79,83,89,97};auto* lateValues=reinterpret_cast<float*>(output);
            float* left=mode==2?nullptr:mode==4?&settings.Aspect:lateValues;
            float* right=mode==3?left:lateValues+1;float* top=mode==5?lateValues:lateValues+2;float* bottom=mode==6?top:lateValues+3;
            reimpl::call<void>(0x140261900,&owner,left,right,top,bottom,mode==7?&settings.Near:output+4,output+5);
            Dump(out,"projection_extents",lateFixture,output,sizeof(output));
            Dump(out,"projection_extents_source",lateFixture++,&settings.Near,sizeof(Settings)-0x30);
        }
    }
    {
        unsigned lateFixture=0;
        for(unsigned length:{0u,1u,5u,255u,256u,300u})for(std::int32_t limit:{0,7,8,9,40,2400,4096})
        for(std::int32_t position:{0,1,7})for(unsigned null_value=0;null_value<2;++null_value) {
            std::uint8_t buffer[512]{};BitStreamClass stream(buffer,4096);stream.Write_Position=position;stream.Write_Limit=limit;
            std::string value(length,'a');for(unsigned i=0;i<length;++i)value[i]=static_cast<char>(0x80u+(i%127));
            const auto result=reimpl::call<bool>(0x140204c90,&stream,null_value?nullptr:value.c_str());
            Dump(out,"byte_string",lateFixture,buffer,sizeof(buffer));
            std::fprintf(out,"byte_string_return %u %d %d\n",lateFixture++,result,stream.Write_Position);
        }
    }
    game::Run_Hook_Progress_Selftest(out);
    game::Run_Viewport_Coordinates_Selftest(out);
    game::Run_Numeric_Token_Selftest(out);
    game::Run_Spatial_Partition_Selftest(out);
    game::Run_Perceptual_Evaluator_Selftest(out);
    game::Run_Model_Hierarchy_Selftest(out);
    std::fclose(out);
}
}
REIMPL_SELFTEST("leaf_values", Run_Leaf_Value_Selftest);
