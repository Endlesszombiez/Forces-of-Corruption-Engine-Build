#include "game/foundation/math_runtime.hpp"
#include "leaf_api_cf.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {
struct PositionCF { float X, Y, Z; };
// Partial LineSubClass layout, identified by its Create_Line caller's debug
// message. The original names of the animation fields are unknown.
struct LineSegmentCF {
    float StartFraction;
    float Period;
    float Width;
    std::uint8_t Unknown0C[0x24 - 0xc];
    std::int32_t Tick;
    std::uint8_t Unknown28[8];
    PositionCF Vertices[5];
    float LastPosition;
    std::int32_t TickStep;
};
struct LineViewCF {
    std::uint8_t Unknown00[0xcc];
    PositionCF Start;
    PositionCF End;
    std::uint8_t UnknownE4[0x114 - 0xe4];
    std::uint8_t Animated;
    std::uint8_t Unknown115[3];
    std::int32_t Tick;
    std::int32_t Period;
    std::uint8_t Unknown120[0x948 - 0x120];
    float Progress;
    float AuxiliaryProgress;
    std::vector<LineSegmentCF> Segments;
    std::int32_t Mode;
};
static_assert(sizeof(LineSegmentCF) == 0x74);
static_assert(offsetof(LineSegmentCF, Tick) == 0x24);
static_assert(offsetof(LineSegmentCF, Vertices) == 0x30);
static_assert(offsetof(LineSegmentCF, LastPosition) == 0x6c);
static_assert(offsetof(LineSegmentCF, TickStep) == 0x70);
static_assert(offsetof(LineViewCF, Start) == 0xcc);
static_assert(offsetof(LineViewCF, End) == 0xd8);
static_assert(offsetof(LineViewCF, Animated) == 0x114);
static_assert(offsetof(LineViewCF, Tick) == 0x118);
static_assert(offsetof(LineViewCF, Period) == 0x11c);
static_assert(offsetof(LineViewCF, Progress) == 0x948);
static_assert(offsetof(LineViewCF, AuxiliaryProgress) == 0x94c);
static_assert(offsetof(LineViewCF, Segments) == 0x950);
static_assert(offsetof(LineViewCF, Mode) == 0x968);
}
namespace leaf {
void Update_Line_Segments_CF(void* line) {
    auto* self = static_cast<LineViewCF*>(line);
    self->Progress = 0.0f;
    self->AuxiliaryProgress = 0.0f;
    if (self->Mode == 1) {
        if (self->Animated && self->Period != 0)
            self->Progress = static_cast<float>(self->Tick) / static_cast<float>(self->Period);
        return;
    }
    if (self->Mode != 0 || !self->Animated) return;
    const float x = self->Start.X - self->End.X;
    const float y = self->Start.Y - self->End.Y;
    const float z = self->Start.Z - self->End.Z;
    const float length = foundation::Square_Root((x * x + y * y) + z * z);
    for (std::uint32_t index = 0; index < self->Segments.size(); ++index) {
        auto& segment = self->Segments[index];
        segment.Tick = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(segment.Tick) + static_cast<std::uint32_t>(segment.TickStep));
        if (static_cast<float>(segment.Tick) >= segment.Period) segment.Tick = 0;
        float position = length * segment.StartFraction + (static_cast<float>(segment.Tick) / segment.Period) * length;
        if (position > length) {
            position = reimpl::call<float>(0x140782638, position - length, length - 0.0f) + 0.0f;
        } else if (position < 0.0f) {
            position = length - reimpl::call<float>(0x140782638, 0.0f - position, length - 0.0f);
        }
        const float center = segment.Width * 0.5f + segment.Vertices[0].X;
        const float difference = center - position;
        float delta = std::bit_cast<float>(std::bit_cast<std::uint32_t>(difference) & 0x7fffffffU);
        if (center > position) delta = std::bit_cast<float>(std::bit_cast<std::uint32_t>(delta) ^ 0x80000000U);
        // Reacquire after the CRT remainder call, matching original storage reads.
        auto& output = self->Segments[index];
        for (auto& vertex : output.Vertices) vertex.X = delta + vertex.X;
        output.LastPosition = delta + output.LastPosition;
    }
}
REIMPL_REPLACE(0x14037f6f0, Update_Line_Segments_CF);
}
