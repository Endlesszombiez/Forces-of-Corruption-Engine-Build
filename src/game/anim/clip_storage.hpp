#pragma once
#include "game/anim/animation_clip.hpp"
namespace engine::animation {
void* Raw_Record_Table() noexcept;
void* Construct_Raw_Record(void*);
void Destroy_Raw_Record(void*);
void* Construct_Quantized_Record(void*);
void Clear_Quantized_Records(void*);
void* Delete_Raw_Record_Vector(void*,std::uint32_t);
void Allocate_Raw_Records(RawRecordVector&,std::size_t);
void Allocate_Quantized_Records(QuantizedAnimation&,std::size_t);
void Clear_Raw_Sample(AnimationSampleStorage&) noexcept;
}
