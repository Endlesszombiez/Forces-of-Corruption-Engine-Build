#pragma once

namespace leaf {
// Only the inverse transform is shared. Test the original yaw and pitch
// limits for every point, including unordered comparisons.
struct Aim_Angles {
    float Inverse[12];
    bool Ready = false;
    bool Classify = false;
    bool Bone_Ready = false;
    float Bone_Matrix[12];
    bool Verify = false;
};
bool Test_Attachment_Angles(void* self, const float* point, Aim_Angles& angles);
}
