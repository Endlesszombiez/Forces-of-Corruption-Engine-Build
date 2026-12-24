#pragma once
#include <cstdint>
#include <type_traits>

namespace gameobject {
std::uint64_t Object_Animation_State_Bits(void* object);
std::int32_t Object_Animation_State(void* object);
std::uint64_t Object_Animation_State_Raw(void* object, std::uintptr_t, std::uintptr_t, std::uintptr_t);
static_assert(std::is_same_v<std::uintptr_t, std::uint64_t>);
}


namespace gameobject {
// Original397040: optional object+2a0,exact raw model+108 byte;null model gives0.
std::uint8_t Model_Flag_108(void* object);
}

namespace gameobject {
// Original writable a43a8c is binary32 0x3ecccccd in the image.
float& Firing_Animation_Blend() noexcept;
// Original27b4f0: exact recovered set of animation codes; no source mutation.
bool Animation_Is_Listed(const std::int32_t* code);
}
