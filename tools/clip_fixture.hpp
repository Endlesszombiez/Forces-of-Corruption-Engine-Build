#pragma once
// Standalone MSVC tests linking animation_sampling.cpp and animation_math.cpp.
#include "game/anim/animation_clip.hpp"
#include <cstdlib>

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }
std::uint32_t RefCountClass::AddRef() { std::abort(); }
std::uint32_t RefCountClass::Release() { std::abort(); }
RefCountClass::~RefCountClass()=default;
void RefCountClass::Destroy() { std::abort(); }
const char* AnimationClipBase::Resource_Name() const { std::abort(); }
std::int32_t AnimationClipBase::Frame_Count() const { return FrameCount; }
std::int32_t AnimationClipBase::Last_Frame() const { return FrameCount-1; }
float AnimationClipBase::Frame_Rate() const { return FrameRate; }

RawAnimation::RawAnimation() : Tracks{} {}
RawAnimation::~RawAnimation()=default;
std::int32_t RawAnimation::Track_Count() const { return Tracks.Count; }
const char* RawAnimation::Track_Name(std::int32_t) const { std::abort(); }
std::int32_t RawAnimation::Find_Track(const char*) const { std::abort(); }
bool RawAnimation::Track_Flag_Default() const { std::abort(); }

QuantizedAnimation::QuantizedAnimation() : RecordBegin(nullptr),RecordEnd(nullptr),RecordCap(nullptr),
    RotationStride(0),TranslationStride(0),Unrecovered_A0(0) {}
QuantizedAnimation::~QuantizedAnimation()=default;
std::int64_t QuantizedAnimation::Track_Count() const { return RecordEnd-RecordBegin; }
const char* QuantizedAnimation::Track_Name(std::int32_t) const { std::abort(); }
std::int32_t QuantizedAnimation::Find_Track(const char*) const { std::abort(); }
std::uint32_t QuantizedAnimation::Track_Flag(std::int32_t) const { std::abort(); }
