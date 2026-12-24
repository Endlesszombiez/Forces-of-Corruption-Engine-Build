#pragma once

// Entry points used by this group. None: the routines recovered here are only called
// through their original addresses, so nothing is exported.

namespace leaf {

// Constructor of the parameter-pointer vector (DynamicVectorRefClass), forwarded to by other groups.
void* Construct_Parameter_Ref_Vector(void* self);  // 0x1407d6400

}  // namespace leaf
