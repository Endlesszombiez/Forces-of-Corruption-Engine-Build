#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/render/particle_sampling.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_stream.hpp"
#include "game/render/rigid_scene.hpp"
#include "game/render/frame_upload.hpp"
#include <cstdlib>
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery, group nr. Original names are unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_d/leaf_api_d.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <bit>
#include <xmmintrin.h>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
// Command-bar save records: offsets and 0x68 stride from 140304fxx.
struct TypeId { std::uint8_t Unknown00[0xa8]; std::uint32_t Id; };
static_assert(offsetof(TypeId, Id) == 0xa8);
struct NamedType { std::uint8_t Unknown00[0xf8]; game_stl::String Name; };
static_assert(offsetof(NamedType, Name) == 0xf8);
struct NamedObject { std::uint8_t Unknown00[0x298]; NamedType* Type; };
static_assert(offsetof(NamedObject, Type) == 0x298);
struct ButtonState {
    std::uint8_t Enabled, Flag1, Flag2, Unknown03;
    std::uint32_t Value;
    TypeId* Type;
    NamedObject* Object;
    std::uint32_t Value18, Value1c;
    std::uint8_t Payload[0x40];
    std::uint8_t Unknown60[8];
};
static_assert(sizeof(ButtonState) == 0x68);
static_assert(offsetof(ButtonState, Enabled) == 0);
static_assert(offsetof(ButtonState, Flag1) == 1);
static_assert(offsetof(ButtonState, Flag2) == 2);
static_assert(offsetof(ButtonState, Value) == 4);
static_assert(offsetof(ButtonState, Type) == 8);
static_assert(offsetof(ButtonState, Object) == 0x10);
static_assert(offsetof(ButtonState, Value18) == 0x18);
static_assert(offsetof(ButtonState, Value1c) == 0x1c);
static_assert(offsetof(ButtonState, Payload) == 0x20);
struct TextState {
    std::uint8_t Unknown00[8];
    std::uint32_t Id;
    std::uint8_t Unknown0c[4];
    game_stl::String Name;
    game_stl::WString Text;
    std::uint32_t Value50, Value54, Value58;
    std::uint8_t Flag5c, Flag5d, Unknown5e[2];
    float Color[4];
};
static_assert(offsetof(TextState, Id) == 8);
static_assert(offsetof(TextState, Name) == 0x10);
static_assert(offsetof(TextState, Text) == 0x30);
static_assert(offsetof(TextState, Value50) == 0x50);
static_assert(offsetof(TextState, Value54) == 0x54);
static_assert(offsetof(TextState, Value58) == 0x58);
static_assert(offsetof(TextState, Flag5c) == 0x5c);
static_assert(offsetof(TextState, Flag5d) == 0x5d);
static_assert(offsetof(TextState, Color) == 0x60);
struct QueuedState {
    std::uint8_t Unknown00[8];
    std::uint64_t Value08;
    std::uint32_t Value10, Value14, Value18, Value1c;
    std::uint8_t Flag20, Unknown21[7];
};
static_assert(sizeof(QueuedState) == 0x28);
static_assert(offsetof(QueuedState, Value08) == 8);
static_assert(offsetof(QueuedState, Value10) == 0x10);
static_assert(offsetof(QueuedState, Value14) == 0x14);
static_assert(offsetof(QueuedState, Value18) == 0x18);
static_assert(offsetof(QueuedState, Value1c) == 0x1c);
static_assert(offsetof(QueuedState, Flag20) == 0x20);
struct CommandBar {
    std::uint8_t Unknown0000[0x1170];
    TextState** Texts;
    std::int32_t TextCount;
    std::uint8_t Unknown117c[0xec4];
    std::uint8_t Flag2040, Flag2041;
    std::uint8_t Unknown2042[0xd6];
    std::uint8_t Flag2118;
    std::uint8_t Unknown2119[3];
    std::int32_t Mode;
    std::uint8_t Unknown2120[0x30];
    std::uint64_t Value2150;
    std::uint8_t Unknown2158[0x54];
    std::uint8_t Flag21ac;
    std::uint8_t Unknown21ad[0x17];
    std::uint32_t Value21c4;
    std::uint8_t Unknown21c8[0x68];
    QueuedState* Queue;
    std::int32_t QueueCount;
    std::uint8_t Unknown223c[0x54];
    ButtonState Buttons[10];
    std::uint8_t Unknown26a0[0x11];
    std::uint8_t HasName;
    std::uint8_t Unknown26b2[6];
    game_stl::String Name;
    std::uint8_t Unknown26d8;
    std::uint8_t Flag26d9;
    std::uint8_t Unknown26da[0x358];
    std::uint8_t Flag2a32, Flag2a33;
    std::uint8_t Unknown2a34[0xb1];
    std::uint8_t Flag2ae5;
    std::uint8_t Unknown2ae6[0xa];
    std::uint8_t Flag2af0;
};
#define NR_FIELD(field, offset) static_assert(offsetof(CommandBar, field) == offset)
NR_FIELD(Texts, 0x1170); NR_FIELD(TextCount, 0x1178);
NR_FIELD(Flag2040, 0x2040); NR_FIELD(Flag2041, 0x2041);
NR_FIELD(Flag2118, 0x2118); NR_FIELD(Mode, 0x211c); NR_FIELD(Value2150, 0x2150);
NR_FIELD(Flag21ac, 0x21ac); NR_FIELD(Value21c4, 0x21c4);
NR_FIELD(Queue, 0x2230); NR_FIELD(QueueCount, 0x2238); NR_FIELD(Buttons, 0x2290);
NR_FIELD(HasName, 0x26b1); NR_FIELD(Name, 0x26b8); NR_FIELD(Flag26d9, 0x26d9);
NR_FIELD(Flag2a32, 0x2a32); NR_FIELD(Flag2a33, 0x2a33);
NR_FIELD(Flag2ae5, 0x2ae5); NR_FIELD(Flag2af0, 0x2af0);
#undef NR_FIELD
// 140304c10 accumulates every result with AND, without short circuiting.
struct SaveState {
    ChunkWriterClass* Writer;
    bool Result = true;
    void Begin(std::uint32_t id) { Result &= Writer->Begin_Chunk(id); }
    void End() { Result &= Writer->End_Chunk(); }
    void Micro(std::uint8_t id) { Result &= Writer->Begin_Micro_Chunk(id); }
    void EndMicro() { Result &= Writer->End_Micro_Chunk(); }
    void Field(std::uint8_t id, const void* data, std::int32_t size) {
        Micro(id); Result &= Writer->Write(data, size, nullptr); EndMicro();
    }
    void String(std::uint8_t id, const char* text) {
        Micro(id); Result &= Writer->Write_String(text, nullptr); EndMicro();
    }
};
struct Vec3 { float X, Y, Z; };
static_assert(sizeof(Vec3) == 12);
static_assert(offsetof(Vec3, X) == 0);
static_assert(offsetof(Vec3, Y) == 4);
static_assert(offsetof(Vec3, Z) == 8);
// Writable vector temporaries occupy 16-byte slots in the original frames.
struct alignas(16) Vec3Temp : Vec3 {
    Vec3Temp() = default;
    Vec3Temp(float x, float y, float z) : Vec3{x, y, z} {}
    Vec3Temp(const Vec3& v) : Vec3(v) {}
    Vec3Temp& operator=(const Vec3& v) { static_cast<Vec3&>(*this) = v; return *this; }
};
static_assert(sizeof(Vec3Temp) == 16);
struct PathKey { Vec3 Position; std::uint8_t Unknown0c[0x28]; };
static_assert(sizeof(PathKey) == 0x34);
static_assert(offsetof(PathKey, Position) == 0);
struct Path { PathKey* First; PathKey* Last; };
static_assert(offsetof(Path, First) == 0);
static_assert(offsetof(Path, Last) == 8);
struct MovingObject {
    void* Vtable;
    std::uint8_t Unknown08[0x70];
    Vec3 Position;
    Vec3 Angles;
    std::uint8_t Unknown90[0x208];
    void* Type;
};
static_assert(offsetof(MovingObject, Vtable) == 0);
static_assert(offsetof(MovingObject, Position) == 0x78);
static_assert(offsetof(MovingObject, Angles) == 0x84);
static_assert(offsetof(MovingObject, Type) == 0x298);
float Sin(float angle) {
    return (std::bit_cast<std::uint32_t>(angle) & 0x7f800000) > 0x1d000000
        ? foundation::Sine(angle) : angle;
}
float Cos(float angle) {
    return (std::bit_cast<std::uint32_t>(angle) & 0x7f800000) > 0x1d000000
        ? foundation::Cosine(angle) : 1.0f;
}
float Sqrt(float value) { return foundation::Square_Root(value); }
double Abs(double value) { return foundation::Absolute(value); }
// GameObjectClass slot 2 (140395ac0), interface id 1 = LocomotorInterfaceClass.
void* Locomotor(void* object) {
    using Fn = void* (*)(void*, std::int32_t);
    return Slot<Fn>(object, 2)(object, 1);
}
// Search request read by 140440f90. Paths and per-path radii use separate arrays.
struct RingSearch {
    std::uint8_t Unknown00[0x18];
    void* Object;
    std::int32_t Mode;
    Vec3 Center;
    std::uint8_t Unknown30[8];
    float Angle, CutoffAngle, AlternateRadius;
    std::uint8_t Unknown44[4];
    float PaddingRadius;
    Vec3 ExclusionCenter;
    float ExclusionRadius;
    std::uint8_t IgnoreObstacles, Unknown5d, IgnorePaths, TestObject;
    std::uint8_t Unknown60[4];
    float Radius, RadiusStep;
    std::uint32_t RingIndex, PointIndex;
    std::uint8_t Unknown74[4];
    Path** Paths;
    Path** PathsEnd;
    std::uint8_t Unknown88[8];
    float* PathRadii;
    std::uint8_t Unknown98[0x10];
    std::int32_t Passability;
};
#define NR_RING(field, offset) static_assert(offsetof(RingSearch, field) == offset)
NR_RING(Object, 0x18); NR_RING(Mode, 0x20); NR_RING(Center, 0x24);
NR_RING(Angle, 0x38); NR_RING(CutoffAngle, 0x3c); NR_RING(AlternateRadius, 0x40);
NR_RING(PaddingRadius, 0x48); NR_RING(ExclusionCenter, 0x4c); NR_RING(ExclusionRadius, 0x58);
NR_RING(IgnoreObstacles, 0x5c); NR_RING(IgnorePaths, 0x5e); NR_RING(TestObject, 0x5f);
NR_RING(Radius, 0x64); NR_RING(RadiusStep, 0x68); NR_RING(RingIndex, 0x6c); NR_RING(PointIndex, 0x70);
NR_RING(Paths, 0x78); NR_RING(PathsEnd, 0x80); NR_RING(PathRadii, 0x90); NR_RING(Passability, 0xa8);
#undef NR_RING
// The complete 0x48-byte query is initialized by 1405c8a30. Local stack
// allocation is -0x70..-0x28; padding at +0x3c is not initialized originally.
struct RingQuery {
    float RadiusX, RadiusY, Unit, Zero;
    float StartX, StartY, EndX, EndY;
    float TimeStart, TimeEnd;
    std::uint32_t ObjectId, Mask;
    std::uint64_t Zero30;
    std::uint32_t Type;
    std::uint8_t Padding3c[4];
    std::uint64_t Zero40;
};
static_assert(sizeof(RingQuery) == 0x48);
#define NR_QUERY(field, offset) static_assert(offsetof(RingQuery, field) == offset)
NR_QUERY(RadiusX, 0); NR_QUERY(RadiusY, 4); NR_QUERY(Unit, 8); NR_QUERY(Zero, 0xc);
NR_QUERY(StartX, 0x10); NR_QUERY(StartY, 0x14); NR_QUERY(EndX, 0x18); NR_QUERY(EndY, 0x1c);
NR_QUERY(TimeStart, 0x20); NR_QUERY(TimeEnd, 0x24); NR_QUERY(ObjectId, 0x28); NR_QUERY(Mask, 0x2c);
NR_QUERY(Zero30, 0x30); NR_QUERY(Type, 0x38); NR_QUERY(Zero40, 0x40);
#undef NR_QUERY
struct ObjectId { std::uint8_t Unknown00[0x50]; std::uint32_t Id; };
static_assert(offsetof(ObjectId, Id) == 0x50);
struct PeerId { std::uint8_t Unknown00[0xc]; std::uint32_t Id; };
static_assert(offsetof(PeerId, Id) == 0xc);
// GameObjectClass fields at 1404425c3..140442778, primary vtable only.
struct PathObject {
    std::uint8_t Unknown00[0x50]; std::uint32_t Id;
    std::uint8_t Unknown54[0x24]; Vec3 Position; Vec3 Angles;
    std::uint8_t Unknown90[0x18]; void* Data;
    std::uint8_t Unknownb0[0x160]; PeerId* Peer;
    std::uint8_t Unknown218[0x80]; void* Type;
    std::uint8_t Unknown2a0[0xe3]; std::int8_t PeerSlot;
};
#define NR_PATHOBJECT(field, offset) static_assert(offsetof(PathObject, field) == offset)
NR_PATHOBJECT(Id, 0x50); NR_PATHOBJECT(Position, 0x78); NR_PATHOBJECT(Angles, 0x84);
NR_PATHOBJECT(Data, 0xa8); NR_PATHOBJECT(Peer, 0x210); NR_PATHOBJECT(Type, 0x298); NR_PATHOBJECT(PeerSlot, 0x383);
#undef NR_PATHOBJECT
struct PathData {
    std::uint8_t Unknown00[0xec]; float Speed;
    std::uint8_t Unknownf0[0x110]; std::uint8_t PathStorage[0x48];
    std::uint8_t Unknown248[0x60]; std::uint32_t Kind;
};
static_assert(offsetof(PathData, Speed) == 0xec);
static_assert(offsetof(PathData, PathStorage) == 0x200);
static_assert(offsetof(PathData, Kind) == 0x2a8);
float Length(const Vec3& v) { return Sqrt((v.X * v.X + v.Y * v.Y) + v.Z * v.Z); }
struct Vec2 { float X, Y; };
Vec2 Fast_Normalized(Vec2 v) {
    float square = v.X * v.X + v.Y * v.Y;
    if (square > 0.0f) {
        float inverse = std::bit_cast<float>(0x5f375a86u - static_cast<std::uint32_t>(std::bit_cast<std::int32_t>(square) >> 1));
        square = square * 0.5f;
        inverse = inverse * (1.5f - (square * inverse) * inverse);
        inverse = inverse * (1.5f - (square * inverse) * inverse);
        v.X = v.X * inverse; v.Y = inverse * v.Y;
    }
    return v;
}
struct Matrix34 { float Rows[3][4]; };
static_assert(sizeof(Matrix34) == 0x30);
struct Particle {
    Vec3 Position;
    std::uint8_t Unknown0c[0xc]; Vec3 Direction;
    std::uint8_t Unknown24[0x18]; float AgeScale;
    std::uint8_t Unknown40[8]; float Size;
    std::int8_t ColorDelta[4]; float Unknown50; float Age;
    std::uint8_t Unknown58[4]; std::int16_t PhaseLevel, VertexIndex;
    Vec3 WrappedPosition; std::uint8_t Unknown6c[4];
};
static_assert(sizeof(Particle) == 0x70);
#define NR_PARTICLE(field, offset) static_assert(offsetof(Particle, field) == offset)
NR_PARTICLE(Position, 0); NR_PARTICLE(Direction, 0x18); NR_PARTICLE(AgeScale, 0x3c);
NR_PARTICLE(Size, 0x48); NR_PARTICLE(ColorDelta, 0x4c); NR_PARTICLE(Age, 0x54);
NR_PARTICLE(PhaseLevel, 0x5c); NR_PARTICLE(VertexIndex, 0x5e); NR_PARTICLE(WrappedPosition, 0x60);
#undef NR_PARTICLE
struct ParticleSettings {
    std::uint8_t Unknown000[0x418]; std::int32_t BlendMode;
    std::uint8_t Bound[0x48]; std::uint8_t WrapBox[0xc0];
    std::uint8_t Red[32]; std::uint8_t Unknown544[0x30];
    std::uint8_t Green[32]; std::uint8_t Unknown594[0x30];
    std::uint8_t Blue[32]; std::uint8_t Unknown5e4[0x30];
    std::uint8_t Alpha[32]; std::uint8_t Unknown634[0xe0];
    float Frames[32]; std::uint8_t Unknown794[0xd5];
    std::uint8_t FreezePhase; std::uint8_t Unknown86a[6];
    std::int32_t VertexCount; std::uint8_t Unknown874[0xb];
    std::uint8_t Wrap; std::uint8_t Unknown880[4];
    float FadeStart, FadeRange, CameraOffset;
    std::uint8_t Stretch; std::uint8_t Unknown891[3]; float StretchScale;
    std::uint8_t Unknown898[0x844]; std::uint8_t OverrideRadius;
    std::uint8_t Unknown10dd[7]; float Radius;
    Vec3 Extent; std::uint8_t Unknown10f4[4]; float ExtraRadius;
    std::uint8_t Unknown10fc[0xa]; std::uint8_t TransformDirection;
};
#define NR_SETTINGS(field, offset) static_assert(offsetof(ParticleSettings, field) == offset)
NR_SETTINGS(BlendMode, 0x418); NR_SETTINGS(Bound, 0x41c); NR_SETTINGS(WrapBox, 0x464);
NR_SETTINGS(Red, 0x524); NR_SETTINGS(Green, 0x574); NR_SETTINGS(Blue, 0x5c4); NR_SETTINGS(Alpha, 0x614);
NR_SETTINGS(Frames, 0x714); NR_SETTINGS(FreezePhase, 0x869); NR_SETTINGS(VertexCount, 0x870);
NR_SETTINGS(Wrap, 0x87f); NR_SETTINGS(FadeStart, 0x884); NR_SETTINGS(FadeRange, 0x888);
NR_SETTINGS(CameraOffset, 0x88c); NR_SETTINGS(Stretch, 0x890); NR_SETTINGS(StretchScale, 0x894);
NR_SETTINGS(OverrideRadius, 0x10dc); NR_SETTINGS(Radius, 0x10e4); NR_SETTINGS(Extent, 0x10e8);
NR_SETTINGS(ExtraRadius, 0x10f8); NR_SETTINGS(TransformDirection, 0x1106);
#undef NR_SETTINGS
// alParticleGroup's attached alRenderable at +1f0 (constructor 140170e10;
// emitter assignment 14013b960). alParticles holds this group at +100.
struct ParticleGroup { std::uint8_t Unknown00[0x1f0]; void* Attached; };
static_assert(offsetof(ParticleGroup, Attached) == 0x1f0);
struct ParticleSystem {
    std::uint8_t Unknown00[0xc8]; Particle* Particles;
    std::uint8_t Unknownd0[0x18]; const Vec3* Directions;
    std::uint8_t Unknownf0[0x10]; ParticleGroup* Group;
    std::uint8_t Unknown108[0x10]; ParticleSettings* Settings;
    std::uint8_t Unknown120[0x38]; Matrix34 Transform;
    std::uint8_t Unknown188[0x6c]; std::uint32_t Count;
    std::uint8_t Unknown1f8[0x18]; Vec3 Origin; Vec3 WrapOffset;
};
#define NR_SYSTEM(field, offset) static_assert(offsetof(ParticleSystem, field) == offset)
NR_SYSTEM(Particles, 0xc8); NR_SYSTEM(Directions, 0xe8); NR_SYSTEM(Group, 0x100); NR_SYSTEM(Settings, 0x118);
NR_SYSTEM(Transform, 0x158); NR_SYSTEM(Count, 0x1f4); NR_SYSTEM(Origin, 0x210); NR_SYSTEM(WrapOffset, 0x21c);
#undef NR_SYSTEM
struct ParticleCamera {
    Matrix34 World;
    std::uint8_t Unknown30[0x54]; float View[2][4];
};
static_assert(offsetof(ParticleCamera, World) == 0);
static_assert(offsetof(ParticleCamera, View) == 0x84);
struct ParticleOutput {
    std::uint32_t Color;
    std::int32_t FramePart, FrameIndex;
    Vec3 Vertices[18];
};
static_assert(offsetof(ParticleOutput, Color) == 0);
static_assert(offsetof(ParticleOutput, FramePart) == 4);
static_assert(offsetof(ParticleOutput, FrameIndex) == 8);
static_assert(offsetof(ParticleOutput, Vertices) == 0xc);
std::int32_t Truncate(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }
float Root(float v) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v))); }
float Curve(const float* samples, float x, std::int32_t whole) {
    if (whole <= 0) return samples[0];
    if (whole >= 31) return samples[31];
    const float fraction = x - static_cast<float>(whole);
    return (1.0f - fraction) * samples[whole] + fraction * samples[whole + 1];
}
std::uint32_t ColorCurve(const std::uint8_t* samples, float x, std::int32_t whole, std::int8_t delta) {
    std::uint32_t sample;
    if (whole <= 0) sample = samples[0];
    else if (whole >= 31) sample = samples[31];
    else {
        const float fraction = x - static_cast<float>(whole);
        sample = static_cast<std::uint32_t>(Truncate(static_cast<float>(samples[whole]) * (1.0f - fraction) +
                                                     static_cast<float>(samples[whole + 1]) * fraction));
    }
    const auto value = static_cast<std::int32_t>(sample & 0xff) + delta;
    return static_cast<std::uint32_t>(value < 0 ? 0 : (value > 255 ? 255 : value));
}
Vec3 Scaled(Vec3 v, float scale) { return {v.X * scale, v.Y * scale, v.Z * scale}; }
Vec3 Transformed(Vec3 v, const Matrix34& m, bool position) {
    Vec3 result;
    float* out = &result.X;
    for (unsigned row = 0; row < 3; ++row) {
        const auto& r = m.Rows[row];
        out[row] = (v.Y * r[1] + v.X * r[0]) + v.Z * r[2];
        if (position) out[row] = out[row] + r[3];
    }
    return result;
}
}

namespace leaf {

std::uint32_t Save_Command_Bar_State_NR(void* self, void* writer) {
    auto* bar = static_cast<CommandBar*>(self);
    SaveState save{static_cast<ChunkWriterClass*>(writer)};
    save.Begin(0);
    save.Field(1, &bar->Flag2118, 1);
    save.Field(0xb, &bar->Value21c4, 4);
    save.Field(0x21, &bar->Flag2a32, 1);
    save.Field(0x22, &bar->Flag2a33, 1);
    save.Field(0x23, &bar->Value2150, 8);
    save.Field(0x24, &bar->Flag21ac, 1);
    save.Field(0x27, &bar->Flag2040, 1);
    save.Field(0x28, &bar->Flag2041, 1);
    save.Field(0x2c, &bar->Flag2ae5, 1);
    save.Field(0x2d, &bar->Flag2af0, 1);
    if (bar->Mode != 0) {
        auto* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(bar->Mode == 1 ? 0x26a : 0x26d));
        if (component) {
            // BaseComponentClass slot 59: 14006c530 and Button/TextButton
            // 14034bee0 return eax and read only this.
            using GetValue = std::uint32_t (*)(void*);
            const auto value = Slot<GetValue>(component, 59)(component);
            save.Field(0x29, &value, 4);
        }
    }
    if (bar->HasName) {
        save.String(9, bar->Name.c_str());
        save.Field(10, &bar->Flag26d9, 1);
    }
    save.End();
    // The loop gate is byte 2698, immediately before the ten-record array's end.
    // Kept separately from the records because the last eight bytes are padding.
    struct ButtonGate { std::uint8_t Unknown00[0x2698]; std::uint8_t Enabled; };
    static_assert(offsetof(ButtonGate, Enabled) == 0x2698);
    if (static_cast<ButtonGate*>(self)->Enabled) {
        for (std::int32_t i = 0; i < 10; ++i) {
            auto& button = bar->Buttons[i];
            if (!button.Enabled) continue;
            save.Begin(2);
            save.Field(3, &button.Enabled, 1);
            save.Field(4, &button.Flag1, 1);
            save.Field(5, &button.Flag2, 1);
            save.Field(6, &button.Value, 4);
            save.Field(0x25, &button.Value18, 4);
            save.Field(0x26, &button.Value1c, 4);
            if (button.Type) { const auto id = button.Type->Id; save.Field(7, &id, 4); }
            if (button.Object) {
                game_stl::String name;
                leaf::Copy_String_Construct(&name, &button.Object->Type->Name);
                save.String(0x19, name.c_str());
                game_stl::Tidy(&name);
            }
            save.Field(8, button.Payload, 0x40);
            save.End();
        }
    }
    for (std::int32_t i = 0; i < bar->TextCount; ++i) {
        save.Begin(0xc);
        save.Field(0xd, &bar->Texts[i]->Id, 4);
        save.String(0xe, bar->Texts[i]->Name.c_str());
        save.Micro(0xf);
        save.Result &= save.Writer->Write_WString(bar->Texts[i]->Text.c_str(), nullptr);
        save.EndMicro();
        save.Field(0x10, &bar->Texts[i]->Value50, 4);
        save.Field(0x11, &bar->Texts[i]->Value54, 4);
        save.Field(0x12, &bar->Texts[i]->Value58, 4);
        save.Field(0x13, &bar->Texts[i]->Flag5c, 1);
        save.Field(0x14, &bar->Texts[i]->Flag5d, 1);
        std::uint8_t color[4];
        for (unsigned channel = 0; channel < 4; ++channel)
            color[channel] = static_cast<std::uint8_t>(static_cast<std::int32_t>(bar->Texts[i]->Color[channel] * 255.0f));
        for (std::uint8_t channel = 0; channel < 4; ++channel)
            save.Field(static_cast<std::uint8_t>(0x15 + channel), &color[channel], 1);
        save.End();
    }
    if (bar->QueueCount > 0) {
        save.Begin(0x2a);
        const auto count = bar->QueueCount;
        save.Field(0x2b, &count, 4);
        save.End();
        for (std::int32_t i = 0; i < bar->QueueCount; ++i) {
            save.Begin(0x1b);
            save.Field(0x1a, &bar->Queue[i].Value08, 8);
            save.Field(0x1c, &bar->Queue[i].Value10, 4);
            save.Field(0x1d, &bar->Queue[i].Value14, 4);
            save.Field(0x1e, &bar->Queue[i].Value18, 4);
            save.Field(0x1f, &bar->Queue[i].Value1c, 4);
            save.Field(0x20, &bar->Queue[i].Flag20, 1);
            save.End();
        }
    }
    return save.Result;
}
REIMPL_REPLACE(0x140304c10, leaf::Save_Command_Bar_State_NR);

bool Find_Path_Intersection_NR(void*, void* object, void* other, void* path, float* distance) {
    auto* target = static_cast<MovingObject*>(other);
    auto* moving = static_cast<MovingObject*>(object);
    auto* keys = static_cast<Path*>(path);
    float movingWidth, movingHeight, targetWidth, targetHeight;
    collision::Collision_Object_Dimensions(object, &movingWidth, &movingHeight);
    collision::Collision_Object_Dimensions(other, &targetWidth, &targetHeight);
    const float offsetX = reimpl::original<float (*)(void*)>(0x140372020)(target->Type);
    const float offsetY = reimpl::original<float (*)(void*)>(0x1403721f0)(target->Type);
    // 140441c0e..25: retain the multiply/divide order for the degree conversion.
    const float radiansPerDegree = (3.1415927410125732421875f * 2.0f) / 360.0f;
    const float angle = radiansPerDegree * target->Angles.Z;
    const float sine = Sin(angle);
    const float cosine = Cos(angle);
    const double center[2] = {static_cast<double>((-sine * offsetY + cosine * offsetX) + target->Position.X),
                              static_cast<double>((sine * offsetX + cosine * offsetY) + target->Position.Y)};
    const double stationary[2] = {0.0, 0.0};
    float time = 0.0f;
    if (static_cast<std::uint32_t>(keys->Last - keys->First) <= 1) return false;
    for (std::uint32_t index = 0, next = 1; next < static_cast<std::uint32_t>(keys->Last - keys->First); ++index, ++next) {
        auto* a = static_cast<Vec3*>(Get_Entry_Clamped(path, index));
        auto* b = static_cast<Vec3*>(Get_Entry_Clamped(path, next));
        const double start[2] = {static_cast<double>(a->X), static_cast<double>(a->Y)};
        const double delta[2] = {static_cast<double>(b->X) - start[0], static_cast<double>(b->Y) - start[1]};
        double ax = center[0] - start[0], ay = center[1] - start[1];
        double magnitude = static_cast<double>(Sqrt(static_cast<float>(ax * ax + ay * ay)));
        if (magnitude != 0.0) { ax /= magnitude; ay /= magnitude; }
        double bx = center[0] - static_cast<double>(b->X), by = center[1] - static_cast<double>(b->Y);
        magnitude = static_cast<double>(Sqrt(static_cast<float>(bx * bx + by * by)));
        if (magnitude != 0.0) { bx /= magnitude; by /= magnitude; }
        double dx = delta[0], dy = delta[1];
        magnitude = static_cast<double>(Sqrt(static_cast<float>(dx * dx + dy * dy)));
        if (magnitude != 0.0) { dx /= magnitude; dy /= magnitude; }
        if (delta[0] == 0.0 && delta[1] == 0.0) {
            void* locomotor = Locomotor(object);
            // LocomotorInterfaceClass slot 54 (LocomotorCommon 14042cd30,
            // Fleet 14013b7d0): bool(this). Slot 63 (14042c9f0 / 14042c630):
            // Vec3* (this, output, byte flag); Fleet ignores the flag.
            using Predicate = bool (*)(void*);
            if (Slot<Predicate>(locomotor, 54)(locomotor)) {
                float destination[4]; // original stack local -0x58..-0x48
                using GetAngles = float* (*)(void*, float*, std::uint8_t);
                Slot<GetAngles>(locomotor, 63)(locomotor, destination, 0);
                float angles[3];
                Subtract_Euler_Once_CE(destination, angles, &moving->Angles.X);
                const float wrapped = ::Wrap_Degrees_180(angles[2]);
                const float ratio = static_cast<float>(Abs(static_cast<double>(wrapped))) / 90.0f;
                const float blend = 0.0f > ratio ? 0.0f : (1.0f < ratio ? 1.0f : ratio);
                const float maximum = movingWidth > movingHeight ? movingWidth : movingHeight;
                movingWidth = movingWidth + (maximum - movingWidth) * blend;
                movingHeight = movingHeight + (maximum - movingHeight) * blend;
                const float heading = radiansPerDegree * moving->Angles.Z;
                dy = static_cast<double>(Sin(heading));
                dx = static_cast<double>(Cos(heading));
                magnitude = static_cast<double>(Sqrt(static_cast<float>(dx * dx + dy * dy)));
                if (magnitude != 0.0) { dx /= magnitude; dy /= magnitude; }
            }
        }
        double projectionA = Abs(ax * dx + ay * dy);
        double projectionB = Abs(bx * dx + by * dy);
        const double movingA = (1.0 - projectionA * projectionA) * static_cast<double>(movingHeight) +
                               static_cast<double>(movingWidth) * (projectionA * projectionA);
        const double movingB = (1.0 - projectionB * projectionB) * static_cast<double>(movingHeight) +
                               static_cast<double>(movingWidth) * (projectionB * projectionB);
        const float heading = radiansPerDegree * target->Angles.Z;
        const double headingSin = static_cast<double>(Sin(heading));
        const double headingCos = static_cast<double>(Cos(heading));
        projectionA = Abs(ax * headingCos + ay * headingSin);
        projectionB = Abs(bx * headingCos + by * headingSin);
        const double radiusA = ((1.0 - projectionA * projectionA) * static_cast<double>(targetHeight) +
                                static_cast<double>(targetWidth) * (projectionA * projectionA)) + movingA;
        const double radiusB = ((1.0 - projectionB * projectionB) * static_cast<double>(targetHeight) +
                                static_cast<double>(targetWidth) * (projectionB * projectionB)) + movingB;
        if (Moving_Circle_Time_KY(center, stationary, start, delta, radiusA, radiusB, &time)) {
            *distance = static_cast<LocomotorSubObject*>(path)->Distance_At_Key(index, time);
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140441b60, leaf::Find_Path_Intersection_NR);

bool Find_Ring_Position_NR(void*, void* search, float* output) {
    auto* request = static_cast<RingSearch*>(search);
    void* object = request->Object;
    const float objectRadius = object ? collision::Collision_Object_Radius(object) : 0.0f;
    float maximumStep = objectRadius * 1.5f;
    if (maximumStep == 0.0f) maximumStep = 5.0f;
    // Constants: 1408007dc pi, 1408007d4 two, 1408007f4 360.
    const float angle = ((3.1415927410125732421875f * 2.0f) / 360.0f) * request->Angle;
    const float angleSin = Sin(angle), angleCos = Cos(angle);
    const Vec3 center = request->Center;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 71: 1403b8080 Land, 1403b8070 Space,
    // 14017d070 Galactic (zero). All return in rax, no extra parameters.
    using GetContainer = void* (*)(void*);
    void* obstacles = Slot<GetContainer>(mode, 71)(mode);
    if (!obstacles) return false;
    // Slot 28: Land 14018ceb0, Space 14018cec0, Galactic 14017d070.
    using GetMode = std::uint32_t (*)(void*);
    mode = *engine::modes::Manager_Field<void*,0x38>();
    if (Slot<GetMode>(mode, 28)(mode) != 1) return false;
    float bounds[6]; // rsp+0x70..+0x88, before query at rsp+0x88
    // GameModeClass slot 63: 1403b8020, 1404d7780, 14035e390:
    // all write a 24-byte box through rdx and return that pointer.
    using GetBounds = float* (*)(void*, float*);
    mode = *engine::modes::Manager_Field<void*,0x38>();
    Slot<GetBounds>(mode, 63)(mode, bounds);
    RingQuery query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.Unit = 1.0f;
    query.Zero = 0.0f;
    query.Type = 0x10;
    query.RadiusX = objectRadius + request->PaddingRadius;
    query.RadiusY = objectRadius + request->PaddingRadius;
    query.TimeStart = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    query.TimeEnd = query.TimeStart;
    query.ObjectId = object ? static_cast<ObjectId*>(object)->Id : 0x3fffff;
    while (request->RingIndex < 20) {
        // float radius*2, then double pi/division; cvttsd2si r12 followed
        // by a 32-bit increment and unsigned minimum point count.
        const double circumference = static_cast<double>(request->Radius * 2.0f) * 3.141592653589793;
        std::uint32_t count = objectRadius==0.0f ? 1u :
            static_cast<std::uint32_t>(static_cast<std::int64_t>(circumference / static_cast<double>(objectRadius))) + 1;
        if (request->RingIndex != 0 && count < 4) count = 4;
        const float countFloat = static_cast<float>(static_cast<std::uint64_t>(count));
        while (request->PointIndex < count) {
            const auto index = request->PointIndex;
            request->PointIndex = index + 1;
            const float phase = static_cast<float>((static_cast<double>(static_cast<float>(static_cast<std::uint64_t>(index)) / countFloat) * 3.141592653589793) * 2.0);
            const float cosine = Cos(phase), sine = Sin(phase);
            const float rotatedY = sine * angleCos + cosine * angleSin;
            const float rotatedX = cosine * angleCos - sine * angleSin;
            float radius = request->Radius;
            if (request->Mode == 2 && static_cast<float>(Abs(static_cast<double>(phase))) > request->CutoffAngle)
                radius = request->AlternateRadius;
            Vec3Temp position{center.X + rotatedX * radius, rotatedY * radius + center.Y, radius * 0.0f + center.Z};
            if (request->Mode == 3) {
                const float y = position.Y - request->ExclusionCenter.Y;
                const float z = position.Z - request->ExclusionCenter.Z;
                const float x = position.X - request->ExclusionCenter.X;
                if (request->ExclusionRadius > Sqrt((y * y + x * x) + z * z)) continue;
            }
            const float absX = std::bit_cast<float>(std::bit_cast<std::uint32_t>(position.X - bounds[0]) & 0x7fffffff);
            if (absX > bounds[3]) continue;
            const float absY = std::bit_cast<float>(std::bit_cast<std::uint32_t>(position.Y - bounds[1]) & 0x7fffffff);
            if (absY > bounds[4]) continue;
            if (request->TestObject) {
                if (!Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(&engine::modes::Collision_Grid(), object, &position.X)) continue;
            } else if (request->Passability != -1) {
                if (!Region_Cell_Is_Passable_CM(&engine::modes::Collision_Grid(), &position.X, request->Passability, 0)) continue;
            }
            if (!request->IgnorePaths) {
                if (!request->IgnoreObstacles) {
                    query.StartX = position.X;
                    query.StartY = position.Y;
                    query.EndX = position.X + 1.0f;
                    query.EndY = position.Y + 0.0f;
                    // Private leaf_l routine returns a pointer; original tests eax.
                    const auto hit = leaf::Find_Element_By_Key_From_Source_38_Entry(obstacles, &query);
                    if (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hit)) != 0) continue;
                }
                bool blocked = false;
                for (std::uint32_t pathIndex = 0;
                     static_cast<std::uint64_t>(pathIndex) < static_cast<std::uint64_t>(request->PathsEnd - request->Paths); ++pathIndex) {
                    Path* path = request->Paths[pathIndex];
                    if (static_cast<std::uint32_t>(path->Last - path->First) <= 1) continue;
                    const double radiusForPath = static_cast<double>(request->PathRadii[pathIndex]);
                    const double stationary[2] = {0.0, 0.0};
                    for (std::uint32_t i = 1; i < static_cast<std::uint32_t>(path->Last - path->First); ++i) {
                        auto* first = static_cast<Vec3*>(Get_Entry_Clamped(path, i - 1));
                        auto* last = static_cast<Vec3*>(Get_Entry_Clamped(path, i));
                        const double point[2] = {static_cast<double>(position.X), static_cast<double>(position.Y)};
                        const double start[2] = {static_cast<double>(first->X), static_cast<double>(first->Y)};
                        const double delta[2] = {static_cast<double>(last->X) - start[0], static_cast<double>(last->Y) - start[1]};
                        float time;
                        if (Moving_Circle_Time_KY(point, stationary, start, delta, radiusForPath, radiusForPath, &time)) { blocked = true; break; }
                    }
                    if (blocked) break;
                }
                if (blocked) continue;
            }
            output[0] = position.X;
            output[2] = position.Z;
            output[1] = position.Y;
            return true;
        }
        request->Radius = request->RadiusStep + request->Radius;
        request->PointIndex = 0;
        const float limit = 20.0f * 0.5f < maximumStep ? 20.0f * 0.5f : maximumStep;
        request->RadiusStep = limit > request->RadiusStep + 0.800000011920929f ? request->RadiusStep + 0.800000011920929f : limit;
        ++request->RingIndex;
    }
    return false;
}
REIMPL_REPLACE(0x140440f90, leaf::Find_Ring_Position_NR);

bool Moving_Paths_Intersect_NR(void* first, void* second, float seconds, float padding) {
    auto* a = static_cast<PathObject*>(first);
    auto* b = static_cast<PathObject*>(second);
    if (!a || !b) return false;
    if (a->PeerSlot != -1 && a->Peer && a->Peer->Id == b->Id) return false;
    if (b->PeerSlot != -1 && b->Peer && b->Peer->Id == a->Id) return false;
    using Related = bool (*)(void*, void*);
    using Predicate = bool (*)(void*);
    if ((reimpl::original<Related>(0x1405c8900)(first, second) && reimpl::original<Predicate>(0x1405c8890)(second)) ||
        (reimpl::original<Related>(0x1405c8900)(second, first) && reimpl::original<Predicate>(0x1405c8890)(first)))
        seconds = seconds + 1.5f;
    // GameObjectClass primary slot 2, implementation 140395ac0, confirmed
    // (this, int32 interface id) -> pointer for both objects.
    void* locomotorA = Locomotor(first);
    void* locomotorB = Locomotor(second);
    if (!locomotorA || !locomotorB) return false;
    auto* dataA = static_cast<PathData*>(a->Data);
    auto* dataB = static_cast<PathData*>(b->Data);
    if (!dataA || !dataB) return false;
    if ((dataA->Kind == 1) != (dataB->Kind == 1)) return false;
    auto* pathA = reinterpret_cast<LocomotorSubObject*>(dataA->PathStorage);
    auto* pathB = reinterpret_cast<LocomotorSubObject*>(dataB->PathStorage);
    auto* keysA = reinterpret_cast<Path*>(pathA);
    auto* keysB = reinterpret_cast<Path*>(pathB);
    if (static_cast<std::int32_t>(keysA->Last - keysA->First) == 0 ||
        static_cast<std::int32_t>(keysB->Last - keysB->First) == 0 || !a->Type || !b->Type) return false;
    float facingA[2], facingB[2];
    Degrees_To_Cos_Sin_LB_Entry(&a->Angles, facingA);
    Degrees_To_Cos_Sin_LB_Entry(&b->Angles, facingB);
    float dx = b->Position.X - a->Position.X, dy = b->Position.Y - a->Position.Y;
    const float separation = Sqrt(dx * dx + dy * dy);
    if (separation > 0.0f) { const float inverse = 1.0f / separation; dx = dx * inverse; dy = inverse * dy; }
    const float speedA = 0.0f > facingA[0] * dx + facingA[1] * dy ? dataA->Speed : collision::Collision_Type_Speed(a->Type, first);
    const float speedB = facingB[0] * dx + facingB[1] * dy > 0.0f ? dataB->Speed : collision::Collision_Type_Speed(b->Type, second);
    const auto horizon = static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * seconds));
    std::uint32_t elapsed = 0, indexA = 0, indexB = 0;
    float fractionA = 0.0f, fractionB = 0.0f;
    float widthA, heightA, widthB, heightB;
    collision::Collision_Object_Dimensions(first, &widthA, &heightA);
    collision::Collision_Object_Dimensions(second, &widthB, &heightB);
    for (;;) {
        Vec3Temp startA, startB;
        Interpolate_Path_Position_CS(pathA, &startA.X, indexA, fractionA);
        Interpolate_Path_Position_CS(pathB, &startB.X, indexB, fractionB);
        const Vec3 endA = *static_cast<Vec3*>(Get_Entry_Clamped(pathA, indexA + 1));
        const Vec3 endB = *static_cast<Vec3*>(Get_Entry_Clamped(pathB, indexB + 1));
        const bool stoppedA = startA.X == endA.X && startA.Y == endA.Y && startA.Z == endA.Z;
        const bool stoppedB = startB.X == endB.X && startB.Y == endB.Y && startB.Z == endB.Z;
        Vec3Temp nextA, nextB;
        float duration;
        if (stoppedA) {
            if (stoppedB) {
                if (indexA != 0 || indexB != 0 || fractionA != 0.0f || fractionB != 0.0f) return false;
                float boundsA[8], boundsB[8]; // each original stack local occupies 0x20
                Construct_Rotated_Bounds_KR(first, boundsA);
                Construct_Rotated_Bounds_KR(second, boundsB);
                // Private leaf_n overlap helper, boolean in al on all paths.
                return reimpl::original<bool (*)(const void*, const void*)>(0x14020d690)(boundsA, boundsB);
            }
            nextA = startA; nextB = endB; ++indexB; fractionB = 0.0f;
            const Vec3 delta{endB.X - startB.X, endB.Y - startB.Y, endB.Z - startB.Z};
            duration = Length(delta) / speedB;
        } else if (stoppedB) {
            nextB = startB; nextA = endA; ++indexA; fractionA = 0.0f;
            const Vec3 delta{endA.X - startA.X, endA.Y - startA.Y, endA.Z - startA.Z};
            duration = Length(delta) / speedA;
        } else {
            const Vec3 deltaA{startA.X - endA.X, startA.Y - endA.Y, startA.Z - endA.Z};
            const float lengthA = Length(deltaA);
            const Vec3 deltaB{startB.X - endB.X, startB.Y - endB.Y, startB.Z - endB.Z};
            const float lengthB = Length(deltaB);
            const float timeA = lengthA / speedA, timeB = lengthB / speedB;
            if (timeA == 0.0f || timeB == 0.0f) {
                if (timeA == 0.0f) { ++indexA; fractionA = 0.0f; }
                if (timeB == 0.0f) { ++indexB; fractionB = 0.0f; }
                continue;
            }
            if (timeB > timeA) {
                ++indexA; fractionA = 0.0f; nextA = endA;
                pathB->Advance_Position(timeA * speedB, &indexB, &fractionB, &nextB.X);
                duration = timeA;
            } else {
                ++indexB; fractionB = 0.0f; nextB = endB;
                pathA->Advance_Position(timeB * speedA, &indexA, &fractionA, &nextA.X);
                duration = timeB;
            }
            duration = duration + 0.5f;
        }
        const auto ticks = static_cast<std::uint32_t>(static_cast<std::int64_t>(duration));
        const Vec2 directionStart = Fast_Normalized({startB.X - startA.X, startB.Y - startA.Y});
        const Vec2 directionEnd = Fast_Normalized({nextB.X - nextA.X, nextB.Y - nextA.Y});
        const Vec2 travelA = Fast_Normalized({nextA.X - startA.X, nextA.Y - startA.Y});
        const float dotStartA = static_cast<float>(Abs(static_cast<double>(directionStart.X * travelA.X + directionStart.Y * travelA.Y)));
        const float dotEndA = static_cast<float>(Abs(static_cast<double>(directionEnd.X * travelA.X + directionEnd.Y * travelA.Y)));
        const float squareStartA = dotStartA * dotStartA, squareEndA = dotEndA * dotEndA;
        float radiusStartA = (1.0f - squareStartA) * heightA + squareStartA * widthA;
        float radiusEndA = (1.0f - squareEndA) * heightA + squareEndA * widthA;
        const float crossStartA = (startB.Y - startA.Y) * travelA.X + (startB.X - startA.X) * -travelA.Y;
        const float crossEndA = (nextB.Y - nextA.Y) * travelA.X + (nextB.X - nextA.X) * -travelA.Y;
        if (static_cast<float>(Abs(static_cast<double>(crossStartA))) >= heightA &&
            static_cast<float>(Abs(static_cast<double>(crossStartA))) >= heightA && crossEndA * crossStartA > 0.0f) {
            radiusStartA = heightA; radiusEndA = heightA;
        }
        const Vec2 travelB = Fast_Normalized({nextB.X - startB.X, nextB.Y - startB.Y});
        const float dotStartB = static_cast<float>(Abs(static_cast<double>(directionStart.X * travelB.X + directionStart.Y * travelB.Y)));
        const float dotEndB = static_cast<float>(Abs(static_cast<double>(directionEnd.X * travelB.X + directionEnd.Y * travelB.Y)));
        const float squareStartB = dotStartB * dotStartB, squareEndB = dotEndB * dotEndB;
        float radiusStartB = (1.0f - squareStartB) * heightB + squareStartB * widthB;
        float radiusEndB = (1.0f - squareEndB) * heightB + squareEndB * widthB;
        const float crossStartB = (startA.Y - startB.Y) * travelB.X + (startA.X - startB.X) * -travelB.Y;
        const float crossEndB = (nextA.Y - nextB.Y) * travelB.X + (nextA.X - nextB.X) * -travelB.Y;
        if (static_cast<float>(Abs(static_cast<double>(crossStartB))) >= heightB &&
            static_cast<float>(Abs(static_cast<double>(crossStartB))) >= heightB && crossEndB * crossStartB > 0.0f) {
            radiusStartB = heightB; radiusEndB = heightB;
        }
        const double initialRadius = static_cast<double>(radiusStartB + radiusStartA) - static_cast<double>(padding);
        const double finalRadius = static_cast<double>(radiusEndB + radiusEndA) - static_cast<double>(padding);
        const double pA[2] = {static_cast<double>(startA.X), static_cast<double>(startA.Y)};
        const double pB[2] = {static_cast<double>(startB.X), static_cast<double>(startB.Y)};
        const double vA[2] = {static_cast<double>(nextA.X) - pA[0], static_cast<double>(nextA.Y) - pA[1]};
        const double vB[2] = {static_cast<double>(nextB.X) - pB[0], static_cast<double>(nextB.Y) - pB[1]};
        float time = 0.0f;
        if (Moving_Circle_Time_KY(pA, vA, pB, vB, initialRadius < 0.0 ? 0.0 : initialRadius, finalRadius < 0.0 ? 0.0 : finalRadius, &time)) {
            const auto partial = static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(static_cast<std::uint64_t>(ticks)) * time));
            return elapsed + partial < horizon;
        }
        elapsed += ticks;
        if (elapsed > horizon) return false;
    }
}
REIMPL_REPLACE(0x140442540, leaf::Moving_Paths_Intersect_NR);

void Prepare_Particle_Render_Data_NR(void* self, std::int32_t index, void* camera, std::int32_t frameColumns, std::uint8_t advance, void* output) {
    auto* system = static_cast<ParticleSystem*>(self);
    Particle* particle = system->Particles + index;
    auto* settings = system->Settings;
    auto* result = static_cast<ParticleOutput*>(output);
    auto** cameraHolder = static_cast<ParticleCamera**>(camera);
    float fade = 1.0f;
    if (settings->Wrap) {
        particle->WrappedPosition = particle->Position;
        particle->WrappedPosition.X = particle->Position.X - system->WrapOffset.X;
        particle->WrappedPosition.Y = particle->Position.Y - system->WrapOffset.Y;
        particle->WrappedPosition.Z = particle->Position.Z - system->WrapOffset.Z;
        Vec3Temp wrapped;
        if (Wrap_Vector_KV_Entry(system->Settings->WrapBox, &particle->WrappedPosition, &wrapped)) {
            particle->WrappedPosition.X = wrapped.X;
            particle->WrappedPosition.Z = wrapped.Z;
            particle->WrappedPosition.Y = wrapped.Y;
        }
        auto* view = *cameraHolder;
        settings = system->Settings;
        Vec3Temp facing{view->World.Rows[0][2], view->World.Rows[1][2], view->World.Rows[2][2]};
        const float nearDistance = settings->FadeStart, range = settings->FadeRange;
        Normalize_Vector3_Fast_BP(&facing);
        const float offset = settings->CameraOffset;
        const float x = (view->World.Rows[0][3] - offset * facing.X) - (particle->WrappedPosition.X - system->Origin.X);
        const float y = (view->World.Rows[1][3] - offset * facing.Y) - (particle->WrappedPosition.Y - system->Origin.Y);
        const float z = (view->World.Rows[2][3] - offset * facing.Z) - (particle->WrappedPosition.Z - system->Origin.Z);
        const float distance = Root((y * y + x * x) + z * z);
        if (!(distance >= nearDistance)) fade = 0.0f;
        else if (!(distance >= nearDistance + range) && range != 0.0f && range == range) fade = (distance - nearDistance) / range;
    }
    float curvePosition = (particle->Age * particle->AgeScale) * 31.0f;
    float frame = Curve(settings->Frames, curvePosition, Truncate(curvePosition));
    if (frameColumns != 0) {
        const auto integer = Truncate(frame);
        result->FrameIndex = integer / frameColumns;
        result->FramePart = integer - result->FrameIndex * frameColumns;
    }
    // Reuse the recovered native size/phase implementations directly.
    particle->Size = engine::graphics::Sample_Particle_Size(self, index);
    if (advance && !system->Settings->FreezePhase)
        engine::graphics::Advance_Particle_Phase(self, index);
    settings = system->Settings;
    curvePosition = (particle->Age * particle->AgeScale) * 31.0f;
    const auto whole = Truncate(curvePosition);
    std::uint32_t colors[4] = {
        ColorCurve(settings->Red, curvePosition, whole, particle->ColorDelta[0]),
        ColorCurve(settings->Green, curvePosition, whole, particle->ColorDelta[1]),
        ColorCurve(settings->Blue, curvePosition, whole, particle->ColorDelta[2]),
        ColorCurve(settings->Alpha, curvePosition, whole, particle->ColorDelta[3])
    };
    if (settings->BlendMode == 1 || settings->BlendMode == 4) {
        for (unsigned channel = 0; channel < 3; ++channel)
            colors[channel] = static_cast<std::uint32_t>(Truncate(static_cast<float>(colors[channel] & 0xff) * fade));
    } else if (settings->BlendMode == 2 || settings->BlendMode == 5 || settings->BlendMode == 7) {
        colors[3] = static_cast<std::uint32_t>(Truncate(static_cast<float>(colors[3] & 0xff) * fade));
    }
    if (system->Group) {
        auto* tint = static_cast<float*>(Select_Slot_Address_By_Index_Entry(system->Group, 4));
        for (unsigned channel = 0; channel < 4; ++channel)
            colors[channel] = static_cast<std::uint32_t>(Truncate(static_cast<float>(colors[channel] & 0xff) * tint[channel]));
    }
    result->Color = (((((colors[3] & 0xff) << 8) | (colors[0] & 0xff)) << 8) | (colors[1] & 0xff)) << 8 | (colors[2] & 0xff);
    const auto ordinary = [&] {
        for (std::int32_t corner = 0; corner < system->Settings->VertexCount; ++corner) {
            Vec3Temp vertex;
            Read_Transformed_Vertex_KO(self, particle->VertexIndex + corner, &vertex.X);
            const float scale = particle->Size;
            result->Vertices[corner].X = vertex.X * scale;
            result->Vertices[corner].Y = vertex.Y * scale;
            result->Vertices[corner].Z = vertex.Z * scale;
        }
    };
    if (!camera || !system->Settings->Stretch) { ordinary(); return; }
    // Original frame allocates exactly 224 bytes at rsp+0x78 for this range.
    struct VertexScratch { Vec3 Vertices[18]; std::uint8_t Tail[8]; } scratch;
    static_assert(sizeof(VertexScratch) == 224);
    for (std::int32_t corner = 0; corner < system->Settings->VertexCount; ++corner)
        Read_Transformed_Vertex_KO(self, particle->VertexIndex + corner, &scratch.Vertices[corner].X);
    settings = system->Settings;
    Vec3 direction = particle->Direction;
    const float stretchScale = settings->StretchScale;
    const float directionSquare = (direction.Y * direction.Y + direction.X * direction.X) + direction.Z * direction.Z;
    if (directionSquare == 0.0f || directionSquare != directionSquare) { ordinary(); return; }
    Vec3 position;
    if (settings->Wrap) {
        position = {system->Origin.X + particle->WrappedPosition.X, system->Origin.Y + particle->WrappedPosition.Y, system->Origin.Z + particle->WrappedPosition.Z};
    } else if (settings->TransformDirection) {
        Matrix34 transform = system->Transform;
        if (system->Group->Attached) {
            // alRenderable slot 12, 14013f890 in alRenderable/alEmitter/alHModel:
            // const Matrix34* (this), no further parameters.
            using GetTransform = const Matrix34* (*)(void*);
            transform = *Slot<GetTransform>(system->Group->Attached, 12)(system->Group->Attached);
        }
        position = Transformed(particle->Position, transform, true);
        direction = Transformed(direction, transform, false);
    } else position = particle->Position;
    Vec3Temp normalized = direction;
    Normalize_Vector3_Fast_BP(&normalized);
    Vec3 endpoint{normalized.X * 100.0f + position.X, normalized.Y * 100.0f + position.Y, normalized.Z * 100.0f + position.Z};
    Vec3Temp projectedEnd, projectedPosition;
    Project_Position_CB(*cameraHolder, &endpoint.X, &projectedEnd.X);
    Project_Position_CB(*cameraHolder, &position.X, &projectedPosition.X);
    float screen[2] = {projectedPosition.X, projectedPosition.Y};
    Vec3Temp nearPosition, nearEnd, nearSide;
    Camera_Point_On_Near_Plane_BY(*cameraHolder, screen, &nearPosition.X);
    screen[0] = projectedEnd.X; screen[1] = projectedEnd.Y;
    Camera_Point_On_Near_Plane_BY(*cameraHolder, screen, &nearEnd.X);
    screen[0] = -(projectedEnd.Y - projectedPosition.Y) + projectedPosition.X;
    screen[1] = (projectedEnd.X - projectedPosition.X) + projectedPosition.Y;
    Camera_Point_On_Near_Plane_BY(*cameraHolder, screen, &nearSide.X);
    Vec3Temp along{-(nearEnd.X - nearPosition.X), -(nearEnd.Y - nearPosition.Y), -(nearEnd.Z - nearPosition.Z)};
    Vec3Temp side{-(nearSide.X - nearPosition.X), -(nearSide.Y - nearPosition.Y), -(nearSide.Z - nearPosition.Z)};
    auto* view = *cameraHolder;
    const float vx = (-direction.Y * view->View[0][1] + -direction.X * view->View[0][0]) + -direction.Z * view->View[0][2];
    const float vy = (-direction.Y * view->View[1][1] + -direction.X * view->View[1][0]) + -direction.Z * view->View[1][2];
    const float px = vy * view->World.Rows[0][1] + vx * view->World.Rows[0][0];
    const float py = vy * view->World.Rows[1][1] + vx * view->World.Rows[1][0];
    const float pz = vy * view->World.Rows[2][1] + vx * view->World.Rows[2][0];
    const float bound = Bound_Radius_MI(system->Settings->Bound);
    settings = system->Settings;
    float radius = Root((settings->Extent.X * settings->Extent.X + settings->Extent.Y * settings->Extent.Y) + settings->Extent.Z * settings->Extent.Z) + (bound + settings->ExtraRadius);
    if (settings->OverrideRadius) radius = settings->Radius;
    const float speed = Root((py * py + px * px) + pz * pz);
    const float denominator = speed > radius ? speed : radius;
    float stretch = 1.0f;
    if (denominator == denominator && denominator != 0.0f) stretch = (speed * stretchScale) / denominator + 1.0f;
    Normalize_Vector3_Fast_BP(&side);
    Normalize_Vector3_Fast_BP(&along);
    const float size = particle->Size;
    if (settings->VertexCount == 4) {
        result->Vertices[0] = Scaled(side, size);
        const float negative = -size;
        result->Vertices[3] = Scaled(along, negative);
        side = Scaled(side, negative);
        result->Vertices[1] = {size * along.X * stretch, size * along.Y * stretch, size * along.Z * stretch};
    } else {
        result->Vertices[0] = {size * along.X * stretch, size * along.Y * stretch, size * along.Z * stretch};
        result->Vertices[1] = Scaled(side, size);
        side = Scaled(along, -size);
    }
    result->Vertices[2] = side;
}
REIMPL_REPLACE(0x140168ac0, leaf::Prepare_Particle_Render_Data_NR);

// Capture the entire sorted emitter before the next callback can replace
// its direction table. The owner commits size, phase and its RNG exactly
// once. No group, settings, slot, or camera pointer survives the fill.
bool Stage_Billboards_NR(void* object,const void* entries,unsigned count,int columns,
                         bool advance,bool encode_direction,void* output) {
    namespace gfx=engine::graphics;
    auto* s=static_cast<ParticleSystem*>(object);
    const auto* settings=s->Settings;
    if (count<8 || columns<=0 || !s->Group || !s->Directions || settings->Wrap ||
        settings->TransformDirection || settings->Stretch || settings->VertexCount!=4) return false;
    gfx::effects::Style style;
    style.columns=columns;
    std::memcpy(style.frames,settings->Frames,sizeof style.frames);
    std::memcpy(style.colors[0],settings->Red,32);
    std::memcpy(style.colors[1],settings->Green,32);
    std::memcpy(style.colors[2],settings->Blue,32);
    std::memcpy(style.colors[3],settings->Alpha,32);
    std::memcpy(style.tint,Select_Slot_Address_By_Index_Entry(s->Group,4),sizeof style.tint);
    const bool verify=gfx::particle_stream::Setting()==gfx::particle_stream::Mode::Verify;
    const auto* colors=encode_direction ? gfx::Particle_Color_Table<std::uint8_t>() : nullptr;
    if (!gfx::frames::Stage_Quads(output,count,gfx::rigid::fraction,gfx::rigid::epoch,&style)) return false;
    // The emitter may be depth sorted. Hint the actual upcoming record,
    // never the ordinal, and never read beyond this emitter's sorted span.
    constexpr unsigned ahead=6;
    const bool hints=gfx::effects::active->Hints();
    for (unsigned i=0;i<count;++i) {
        if (hints && count-i>ahead) {
            unsigned next;
            std::memcpy(&next,static_cast<const std::byte*>(entries)+(i+ahead)*8,4);
            if (next<s->Count) {
                const auto* future=s->Particles+next;
                _mm_prefetch(reinterpret_cast<const char*>(future),_MM_HINT_T0);
                _mm_prefetch(reinterpret_cast<const char*>(&future->Age),_MM_HINT_T0);
                gfx::effects::active->Prefetch(future);
            }
        }
        int index;
        std::memcpy(&index,static_cast<const std::byte*>(entries)+i*8,4);
        auto& p=s->Particles[index];
        p.Size=gfx::Sample_Particle_Size(s,index);
        if (advance && !settings->FreezePhase) gfx::Advance_Particle_Phase(s,index);
        gfx::effects::Billboard sample;
        gfx::effects::Quad history;
        history.identity=0;
        history.previous=history.current={{p.Position.X,p.Position.Y,p.Position.Z}};
        gfx::rigid::active->Sample_Effect(s,&p,history.current.xyz,&history);
        sample.identity=history.identity;
        sample.previous=history.previous;
        sample.current=history.current;
        sample.size=p.Size;
        sample.age=(p.Age*p.AgeScale)*31.f;
        std::memcpy(sample.delta,p.ColorDelta,4);
        std::memcpy(sample.axes,s->Directions+p.VertexIndex,sizeof sample.axes);
        sample.direction=0;
        if (colors) {
            auto* rgb=colors+int(p.PhaseLevel)*3;
            sample.direction=0xff000000u|(unsigned(rgb[0])<<16)|(unsigned(rgb[1])<<8)|rgb[2];
        }
        if (verify) {
            // Phase and its random draw have already been committed.
            ParticleOutput reference;
            Prepare_Particle_Render_Data_NR(s,index,nullptr,columns,0,&reference);
            const auto q=sample.Sample(style);
            const auto color=colors ? (reference.Color&0xff000000u)|(sample.direction&0xffffffu) : reference.Color;
            if (q.color!=color || q.u!=float(reference.FramePart)*q.scale ||
                q.v!=float(reference.FrameIndex)*q.scale ||
                std::memcmp(q.corners,reference.Vertices,sizeof q.corners)) {
                std::fprintf(stderr,"Fork billboard mismatch sync=%u ordinal=%u\n",gfx::rigid::tick,i);
                std::abort();
            }
        }
        std::memcpy(static_cast<std::byte*>(output)+i*sizeof sample,&sample,sizeof sample);
    }
    return true;
}
}
