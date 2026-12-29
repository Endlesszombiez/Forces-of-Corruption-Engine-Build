#include "game/anim/animation_clip.hpp"
#include "game/anim/pose_session.hpp"

#include <cstring>

#include "core/hook.hpp"
#include "game/anim/animation_records.hpp"
#include "game/anim/clip_storage.hpp"
#include "game/foundation/memory.hpp"

// ---- Shared accessors (slots 4 to 7 of both clips). ----

const char* AnimationClipBase::Resource_Name() const { return Name.c_str(); }
REIMPL_METHOD(0x14019f3f0, AnimationClipBase, Resource_Name);

std::int32_t AnimationClipBase::Frame_Count() const { return FrameCount; }
REIMPL_METHOD(0x14019f3b0, AnimationClipBase, Frame_Count);

// Index of the last frame (frame count - 1); not clamped at zero.
std::int32_t AnimationClipBase::Last_Frame() const { return FrameCount - 1; }
REIMPL_METHOD(0x14019f3e0, AnimationClipBase, Last_Frame);

float AnimationClipBase::Frame_Rate() const { return FrameRate; }
REIMPL_METHOD(0x14019f3c0, AnimationClipBase, Frame_Rate);

// ---- Quantized animation. ----

QuantizedAnimation::QuantizedAnimation() {
    engine::animation::Pose_Session::Native(this,true);
    // The original stores the reference count (+0x08) as 0 and zeroes +0x38..+0x97.
    // Initialize formerly unwritten scalar state for deterministic empty clips.
    RefCount = 0;
    FrameCount=0;FrameRate=0;
    RotationStride=0;TranslationStride=0;Unrecovered_A0=0;
    RecordBegin = nullptr;
    RecordEnd = nullptr;
    RecordCap = nullptr;
}
REIMPL_CONSTRUCTOR(0x14019f990, QuantizedAnimation);

// Native 14019fa00 releases tables +0x80, +0x68, +0x50 before records
// +0x38 (14019fb06). Empty the vectors in that order here; automatic member
// destruction then has no backing storage left to release after the records.
QuantizedAnimation::~QuantizedAnimation() {
    engine::animation::Pose_Session::Invalidate();
    std::vector<std::uint8_t>{}.swap(Bytes80);
    std::vector<std::uint16_t>{}.swap(TranslationWords);
    std::vector<std::uint16_t>{}.swap(RotationWords);
    engine::animation::Clear_Quantized_Records(&RecordBegin);
}
REIMPL_DESTRUCTOR(0x14019fa00, QuantizedAnimation);
REIMPL_DELETING_DESTRUCTOR(0x1401a1c30, QuantizedAnimation);

// Track count from the 0x88-byte record vector (exact division).
std::int64_t QuantizedAnimation::Track_Count() const { return RecordBegin?RecordEnd - RecordBegin:0; }
REIMPL_METHOD(0x1401a1c70, QuantizedAnimation, Track_Count);

// No bounds check, as in the original.
const char* QuantizedAnimation::Track_Name(std::int32_t index) const {
    return RecordBegin[index].Name.c_str();
}
REIMPL_METHOD(0x1401a0120, QuantizedAnimation, Track_Name);

// Searches the track names through the virtual count (slot 8) and name (slot 9).
// The count is re-read after every track, as in the original.
std::int32_t QuantizedAnimation::Find_Track(const char* name) const {
    int total = static_cast<int>(Track_Count());
    if (0 < total) {
        int index = 0;
        do {
            if (_stricmp(Track_Name(index), name) == 0) return index;
            ++index;
            total = static_cast<int>(Track_Count());
        } while (index < total);
    }
    return -1;
}
REIMPL_METHOD(0x1401a0140, QuantizedAnimation, Find_Track);

std::uint32_t QuantizedAnimation::Track_Flag(std::int32_t index) const {
    return static_cast<std::uint32_t>(RecordBegin[index].Flags24 & 1);
}
REIMPL_METHOD(0x1401a1ca0, QuantizedAnimation, Track_Flag);

// ---- Raw animation. ----

RawAnimation::RawAnimation() {
    engine::animation::Pose_Session::Native(this,false);
    RefCount = 0;
    FrameCount=0;FrameRate=0;
    Tracks.VTable=engine::animation::Raw_Record_Table();
    Tracks.Data = nullptr;
    Tracks.Count = 0;
    Tracks.Flags = 0;
}
REIMPL_CONSTRUCTOR(0x14019de90, RawAnimation);

RawAnimation::~RawAnimation() {
    engine::animation::Pose_Session::Invalidate();
    Tracks.VTable=engine::animation::Raw_Record_Table();
    clear_raw_animation_records(&Tracks);
}
REIMPL_DESTRUCTOR(0x14019ded0, RawAnimation);
REIMPL_DELETING_DESTRUCTOR(0x14019f240, RawAnimation);

std::int32_t RawAnimation::Track_Count() const { return Tracks.Count; }
REIMPL_METHOD(0x14019f3d0, RawAnimation, Track_Count);

// Stride 0x90, as in the original.
const char* RawAnimation::Track_Name(std::int32_t index) const {
    return Tracks.Data[index].Name.c_str();
}
REIMPL_METHOD(0x14019e660, RawAnimation, Track_Name);

std::int32_t RawAnimation::Find_Track(const char* name) const {
    int total = static_cast<int>(Track_Count());
    if (0 < total) {
        int index = 0;
        do {
            if (_stricmp(Track_Name(index), name) == 0) return index;
            ++index;
            total = static_cast<int>(Track_Count());
        } while (index < total);
    }
    return -1;
}
REIMPL_METHOD(0x14019e680, RawAnimation, Find_Track);

// Slot 15. Original name unknown; the address is a shared stub returning 0 that
// eleven other classes also use, so it is not registered here.
bool RawAnimation::Track_Flag_Default() const { return false; }
