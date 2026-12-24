#pragma once
#include <cstddef>
#include <cstdint>
namespace leaf {
float Planet_Transition_Progress_X(void* data,std::uint32_t frame);
float Lerp_Planet_Transition_X(void* data,std::size_t offset,std::uint32_t frame);
}
