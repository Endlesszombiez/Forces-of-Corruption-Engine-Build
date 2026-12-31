#pragma once
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace leaf {
// Private to one nearby-target search. One weapon normally has one source
// matrix, so keep only the latest. The key is every input bit and the FP
// controls. No model, bone or matrix address survives a lookup.
struct Search_Aim {
    enum class Result { Miss, Hit, Mismatch };
    bool Verify;
    bool Ready = false;
    unsigned Controls = 0;
    float Matrix[12];
    float Inverse[12];

    explicit Search_Aim(bool verify = false) noexcept : Verify(verify) {}
    Search_Aim(const Search_Aim&) = delete;
    Search_Aim& operator=(const Search_Aim&) = delete;

    // Fetch the live matrix before every call. A hit only skips its inversion.
    template<class Invert>
    Result Resolve(const float (&matrix)[12], float (&inverse)[12], Invert&& invert) {
        const unsigned controls = _mm_getcsr() & ~0x3fu;
        if (Ready && controls == Controls && !std::memcmp(matrix, Matrix, sizeof Matrix)) {
            if (Verify) {
                float reference[12];
                invert(matrix, reference);
                if (std::memcmp(reference, Inverse, sizeof Inverse)) return Result::Mismatch;
            }
            std::memcpy(inverse, Inverse, sizeof Inverse);
            return Result::Hit;
        }
        invert(matrix, inverse);
        std::memcpy(Matrix, matrix, sizeof Matrix);
        std::memcpy(Inverse, inverse, sizeof Inverse);
        Controls = controls;
        Ready = true;
        return Result::Miss;
    }
};
// Only the inverse transform is shared. Test the original yaw and pitch
// limits for every point, including unordered comparisons.
struct Aim_Angles {
    float Inverse[12];
    bool Ready = false;
    bool Classify = false;
    bool Bone_Ready = false;
    float Bone_Matrix[12];
    bool Verify = false;
    Search_Aim* Search = nullptr;
};
bool Test_Attachment_Angles(void* self, const float* point, Aim_Angles& angles);
// Within_Attachment_Angles_UC with arc classification and the search's inverse.
bool Test_Search_Angles(void* self, const float* point, Search_Aim& search);
// Find_Reachable_Target_Point_UM for a caller that owns a search scope.
float* Find_Search_Target_Point(void* self, float* output, void* target, std::uint8_t* found, Search_Aim& search);
}
