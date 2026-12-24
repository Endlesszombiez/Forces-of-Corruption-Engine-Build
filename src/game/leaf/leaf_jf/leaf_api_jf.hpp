#pragma once
namespace leaf {
// 0x140234340: stride-4 rotation matrix to four floats (x,y,z,w).
void Matrix4_To_Quaternion_JF_Entry(float* out,const float* matrix);
}
