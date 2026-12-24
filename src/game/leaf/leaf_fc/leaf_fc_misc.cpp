#include "game/text/text_record.hpp"
#include "game/text/text_texture.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group fc: small state, mask, text-measure and list routines. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_fc/leaf_api_fc.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"

namespace leaf_fc {
namespace {

// Thread guard shared by the routines that check it. The body runs unless the
// current thread is the owner recorded at 0x140a155d0 while the byte at
// 0x140a62740 is set. GetCurrentThreadId comes from the import slot.
bool Body_Runs_On_This_Thread() {
    using GetCurrentThreadIdFn = std::uint32_t (*)();
    const std::uint32_t thread_id = (*reimpl::at<GetCurrentThreadIdFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return thread_id != *engine::threading::Main_Id_Field<std::uint32_t>() ||
           *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0;
}

// ---- 0x140268e30 -----------------------------------------------------------
// Original name unknown. Calls 0x14026a7d0 on self, then for each of two
// vectors of 84-byte elements (begin/end pairs at +0x18/+0x20 and +0x30/+0x38)
// sets end = begin when the vector holds at least one element. The original
// divides the byte size by 84 with a multiply-high sequence; the result is
// nonzero exactly when the truncated quotient is nonzero, which is what the
// C++ division below tests.
struct TwoVectorOwner {
    std::uint8_t Unknown00[0x18];
    std::uintptr_t Begin_18;
    std::uintptr_t End_20;
    std::uint8_t Unknown28[0x08];
    std::uintptr_t Begin_30;
    std::uintptr_t End_38;
};
static_assert(offsetof(TwoVectorOwner, Begin_18) == 0x18);
static_assert(offsetof(TwoVectorOwner, End_20) == 0x20);
static_assert(offsetof(TwoVectorOwner, Begin_30) == 0x30);
static_assert(offsetof(TwoVectorOwner, End_38) == 0x38);

void Clear_Nonempty_Vector_Ends(void* self) {
    leaf::Render_Minimap_WK(self);
    auto* owner = static_cast<TwoVectorOwner*>(self);
    constexpr std::int64_t kElementSize = 84;
    const auto bytes_30 = static_cast<std::int64_t>(owner->End_38 - owner->Begin_30);
    if (bytes_30 / kElementSize != 0) {
        owner->End_38 = owner->Begin_30;
    }
    const auto bytes_18 = static_cast<std::int64_t>(owner->End_20 - owner->Begin_18);
    if (bytes_18 / kElementSize != 0) {
        owner->End_20 = owner->Begin_18;
    }
}

// ---- 0x140268ea0 -----------------------------------------------------------
// Original name unknown. Under the thread guard, if the pointer at +0x470 is
// set, calls 0x14013e5c0 with the handle at +0xb8 and clears +0x470.
struct PendingHandleOwner {
    std::uint8_t Unknown00[0xb8];
    void* Handle_B8;
    std::uint8_t UnknownC0[0x3b0];
    void* Pending_470;
};
static_assert(offsetof(PendingHandleOwner, Handle_B8) == 0xb8);
static_assert(offsetof(PendingHandleOwner, Pending_470) == 0x470);

void Release_Pending_Handle_470(void* self) {
    auto* owner = static_cast<PendingHandleOwner*>(self);
    if (!Body_Runs_On_This_Thread()) {
        return;
    }
    if (owner->Pending_470 == nullptr) {
        return;
    }
    leaf::Unlock_2D_Texture_MG(owner->Handle_B8);
    owner->Pending_470 = nullptr;
}

// ---- 0x140268f00 -----------------------------------------------------------
// Original name unknown. Under the thread guard, calls 0x14026c1e0(self,
// extent_e8, extent_ec, false), then returns the two extents through the
// out pointers when they are not null. The extents are read after the call.
struct ExtentPairOwner {
    std::uint8_t Unknown00[0xe8];
    std::int32_t Extent_E8;
    std::int32_t Extent_EC;
};
static_assert(offsetof(ExtentPairOwner, Extent_E8) == 0xe8);
static_assert(offsetof(ExtentPairOwner, Extent_EC) == 0xec);

void Refresh_And_Read_Extent_Pair(void* self, std::int32_t* out_e8, std::int32_t* out_ec) {
    auto* owner = static_cast<ExtentPairOwner*>(self);
    if (!Body_Runs_On_This_Thread()) {
        return;
    }
    leaf::Ensure_Minimap_Textures_VU(self, owner->Extent_E8, owner->Extent_EC, std::uint8_t{0});
    if (out_e8 != nullptr) {
        *out_e8 = owner->Extent_E8;
    }
    if (out_ec != nullptr) {
        *out_ec = owner->Extent_EC;
    }
}

// ---- 0x14026b000 -----------------------------------------------------------
// Original name unknown. Under the thread guard, clamps value to [0, 1] (NaN
// and negative values give 0) and, when the result differs from the fraction
// at +0xa0 (an unordered compare counts as equal), stores it and calls
// 0x14026b350 on self.
struct FractionOwner {
    std::uint8_t Unknown00[0xa0];
    float Fraction_A0;
};
static_assert(offsetof(FractionOwner, Fraction_A0) == 0xa0);

void Set_Clamped_Fraction_A0(void* self, float value) {
    auto* owner = static_cast<FractionOwner*>(self);
    if (!Body_Runs_On_This_Thread()) {
        return;
    }
    float clamped = 0.0f;
    if (value >= 0.0f) {
        clamped = value < 1.0f ? value : 1.0f;
    }
    if (clamped < owner->Fraction_A0 || clamped > owner->Fraction_A0) {
        owner->Fraction_A0 = clamped;
        leaf::Update_Viewport_Coordinates_MY(self);
    }
}

// ---- 0x14026cba0 -----------------------------------------------------------
// Original name unknown. Writes in[0] / int_a and in[1] / int_b into out, where
// int_a comes from 0x14025e960 and int_b from 0x14025e930 (both called in that
// order). out[0] and out[1] are zeroed before the calls. Returns out.
float* Divide_Float_Pair_By_Ints(float* out, const float* in) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    const std::int32_t divisor_x = leaf::Read_First_Of_Zeroed_Pair();
    out[0] = in[0] / static_cast<float>(divisor_x);
    const std::int32_t divisor_y = leaf::Read_Second_Of_Zeroed_Pair();
    out[1] = in[1] / static_cast<float>(divisor_y);
    return out;
}

// ---- 0x14026d0b0 -----------------------------------------------------------
// Original name unknown. For each cell of a width x height byte mask (width at
// +0x10, height at +0x14) whose value is nonzero, writes that value to four
// consecutive bytes of dst. Rows of dst are stride bytes apart.
struct MaskOwner {
    std::uint8_t Unknown00[0x10];
    std::int32_t Width_10;
    std::int32_t Height_14;
};
static_assert(offsetof(MaskOwner, Width_10) == 0x10);
static_assert(offsetof(MaskOwner, Height_14) == 0x14);

void Fill_Pixels_From_Mask(void* self, const std::uint8_t* src, std::uint8_t* dst,
                           std::int32_t stride) {
 engine::text::Fill_Mask(self,src,dst,stride);
}

// ---- 0x14026db70 -----------------------------------------------------------
// Original name unknown. Same walk as Fill_Pixels_From_Mask, but writes only
// the fourth byte of each cell: (uint8)(int)(value * scale), truncated.
void Scale_Alpha_From_Mask(void* self, const std::uint8_t* src, std::uint8_t* dst,
                           std::int32_t stride, float scale) {
 engine::text::Alpha_Mask(self,src,dst,stride,scale);
}

// ---- 0x14026dc90 -----------------------------------------------------------
// Original name unknown. Returns 0.0 when object is null. Otherwise takes
// the extent of text from 0x140270450 (object, text); when add_extra is set,
// adds int(0x14025e930() / 600.0f + 0.5f) to it, then returns it divided by
// divisor as a float.
float Text_Width_Ratio(const wchar_t* text, void* object, std::uint8_t add_extra,
                       std::int32_t divisor) {
    if (object == nullptr) {
        return 0.0f;
    }
    std::int32_t width = static_cast<std::int32_t>(leaf::Measure_Wide_Text_MT(object, text));
    if (add_extra != 0) {
        const float extra = static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair()) / 600.0f + 0.5f;
        width += static_cast<std::int32_t>(extra);
    }
    return static_cast<float>(width) / static_cast<float>(divisor);
}

// ---- 0x14026dd20 -----------------------------------------------------------
// Enable justification and rebuild when WString.Size at +0x30 is nonzero.
void Set_Flag_And_Value_Then_Flush(void* self, std::uint32_t value) {
    engine::text::Set_Text_Justification(self,value);
}

// ---- 0x14026dd40 -----------------------------------------------------------
// Refresh the owned TextRecord registry, rereading count and data each time.
void Call_Each_Global_Entry() {
    engine::text::Refresh_Text_Records();
}

// ---- 0x1402716c0 -----------------------------------------------------------
// Original name unknown. Looks up key through 0x14025ec10(key, null); when a
// result is found, calls 0x1402713b0(self, result, flag).
void Apply_Found_Entry(void* self, const void* key, std::uint8_t flag) {
    void* found = static_cast<void*>(leaf::Load_Model_Animations_YP(static_cast<const char*>(key), nullptr));
    if (found != nullptr) {
        leaf::Initialize_Scene_Preview_UV(self, found, flag);
    }
}

}  // namespace

void Clear_Nonempty_Vector_Ends_Entry(void* self) {
    Clear_Nonempty_Vector_Ends(self);
}

}  // namespace leaf_fc

REIMPL_REPLACE(0x140268e30, leaf_fc::Clear_Nonempty_Vector_Ends);
REIMPL_REPLACE(0x140268ea0, leaf_fc::Release_Pending_Handle_470);
REIMPL_REPLACE(0x140268f00, leaf_fc::Refresh_And_Read_Extent_Pair);
REIMPL_REPLACE(0x14026b000, leaf_fc::Set_Clamped_Fraction_A0);
REIMPL_REPLACE(0x14026cba0, leaf_fc::Divide_Float_Pair_By_Ints);
REIMPL_REPLACE(0x14026d0b0, leaf_fc::Fill_Pixels_From_Mask);
REIMPL_REPLACE(0x14026db70, leaf_fc::Scale_Alpha_From_Mask);
REIMPL_REPLACE(0x14026dc90, leaf_fc::Text_Width_Ratio);
REIMPL_REPLACE(0x14026dd20, leaf_fc::Set_Flag_And_Value_Then_Flush);
REIMPL_REPLACE(0x14026dd40, leaf_fc::Call_Each_Global_Entry);
REIMPL_REPLACE(0x1402716c0, leaf_fc::Apply_Found_Entry);

namespace leaf {
void Release_Pending_Handle_470(void* self) { leaf_fc::Release_Pending_Handle_470(self); }  // 0x140268ea0
}  // namespace leaf

namespace leaf_fc { void Set_Clamped_Fraction_A0_Entry(void* self, float value) { Set_Clamped_Fraction_A0(self, value); } }
