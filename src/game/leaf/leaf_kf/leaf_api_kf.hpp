#pragma once

#include <cstdint>

// Entry points used by this group. None: every recovered routine here is only
// reached through its original address (vtable slots, pointers or callers that
// are not recovered yet), so nothing is exported.
// Leaf group kf: unrecovered routines in 0x1407d6xxx-0x1407d9xxx (parameter list
// printing, ParameterClass, BlockingStatus, camera effect trackers, saved asserts).
// Original names are unknown unless a class name comes from RTTI; the name
// describes the behaviour. REPORT.txt lists every assigned address.

namespace leaf {

void* Construct_Blocking_Status(void* self);                                       // 0x1407d8d80
std::uint8_t Write_Chunk_With_Callback(void* self, void* param_2, void* writer);   // 0x1407d9020
void Set_Ref_Field_28(void* self, void* value);                                    // 0x1407d9080
std::uint64_t Create_Camera_Effect_Tracker(void* list, void* target, std::uint32_t first, std::uint32_t second);  // 0x1407d92c0

}  // namespace leaf

namespace leaf {void* Destroy_Camera_Effect_Tracker_KF(void*,std::uint32_t);}
namespace leaf {void* Create_Camera_Effect_KF(std::int32_t kind);} // 0x1407d93a0 facade

namespace leaf {void* Construct_Parameter_KF(void*,const char*,const char*);
std::int32_t Print_Parameter_KF(void*,void*);}

namespace leaf {
float Accumulate_Scaled_Gradient_Noise_KF(const float* point, std::uint32_t count);
} // namespace leaf
