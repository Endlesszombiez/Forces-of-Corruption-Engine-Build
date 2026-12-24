#include "game/ui/ingame_options_state.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/custom_image.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group gd: routines that use fixed global addresses. Each one repeats the
// shape of a recovered sibling with this routine's own globals and callees.
// Original names are unknown; the names describe what each one does.

#include "core/hook.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"

// Defined in leaf_ao.cpp (0x140160410); declared here because it has no header.
namespace leaf {
std::uint64_t Relink_Inner_1108_1110(void* self_);
}  // namespace leaf

namespace leaf_gd {
namespace {

// ---- 0x140095770 ----------------------------------------------------------
// Original name unknown. Copies the 36-byte global block at 0x140a621e8 to
// 0x140a61e20 (the two ranges do not overlap). The sibling 0x1400f4840 copies
// the same block shape to 0x140a622b8.
void Copy_Global_Block_36_To_61e20() {
    std::memcpy(reimpl::at<void>(0x140a61e20), reimpl::at<void>(0x140a621e8), 36);
}

// ---- 0x1400a3b80 ----------------------------------------------------------
// Original name unknown. The pause counterpart of Resume_Global_Sound_State
// (0x1400a3be0). Does nothing when the flag at 0x140a61eba is set. Otherwise it
// calls five routines with the address of each global (rcx only), then sets the flag.
void Pause_Global_Sound_State() {
    if (engine::ui::Ingame_Options().Audio_Paused != 0) return;
    leaf::Call_Pending_Handles(audio::Primary_Audio_Field<void,0x490>());
    leaf::Stop_Finished_Voice_Slots(audio::Primary_Audio_Field<void,0x68>());
    leaf::Pause_Streams_Nested_CB(audio::Primary_Audio_Field<void,0xf40>());
    leaf::Increment_Enabled_Counter_RV(audio::Speech_Field<void,0x0>());
    leaf::Increment_Enabled_Counter_RV(static_cast<void*>(&audio::Weather_Audio()));
    engine::ui::Ingame_Options().Audio_Paused = 1;
}

// ---- 0x1401070c0 ----------------------------------------------------------
// Original name unknown. Same two dialog-control calls as Refresh_Image_Control_CW
// (0x140109bf0), on the dialog at 0x140a78510 with the dialog id read from
// 0x140a121f0 (the sibling reads 0x140a12218). Both calls use the key "IDC_IMAGE".
void Refresh_Image_Control_Alt_CW() {
    {
        const std::string key = "IDC_IMAGE";
        engine::ui::Custom_Image_Action<engine::ui::Clear_Custom_Image_Tint>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),
                                                    *reimpl::at<std::int32_t>(0x140a121f0), &key);
    }
    {
        const std::string key = "IDC_IMAGE";
        engine::ui::Custom_Image_Action<engine::ui::Hide_Custom_Image_Background>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),
                                                    *reimpl::at<std::int32_t>(0x140a121f0), &key);
    }
}

// ---- 0x14017fed0 ----------------------------------------------------------
// Original name unknown. Calls 0x140185400 with the 64-bit value of the global at
// 0x140a6fe50 and the 32-bit count (ecx, passed on as edx), stores the result
// through the second argument, and returns true. The sibling 0x14017fbe0 does the
// same with the global at 0x140a6fe48 and callee 0x1401854d0.
bool Store_Lookup_Result_From_Global_140a6fe50(std::uint32_t count, void** out) {
    const auto global_value = *engine::graphics::Primitive_Buffer_Field<std::uintptr_t,0x50>();
    *out = leaf::Lock_Vertex_Stream36_BY(reinterpret_cast<void*>(global_value), static_cast<std::int32_t>(count));
    return true;
}

// ---- 0x140173ee0 ----------------------------------------------------------
// Original name unknown. Same as Call_Each_Entry_Unless_Owner_Thread (0x1401731a0,
// leaf_ag) except that each element goes to 0x140160410. Unless the calling thread
// is the thread in global 0x140a155d0 while the flag at 0x140a62740 is set, calls
// 0x140160410 on each pointer of the vector at +0xd0 (begin) / +0xd8 (end). The
// count is re-read after every call. The thread id comes from the import slot
// 0x1407fd358 (GetCurrentThreadId).
struct PtrVectorOwner_D0 {
    std::uint8_t Pad_0[0xd0];
    void** Begin_d0;
    void** End_d8;
};
static_assert(offsetof(PtrVectorOwner_D0, Begin_d0) == 0xd0);
static_assert(offsetof(PtrVectorOwner_D0, End_d8) == 0xd8);

using Get_Current_Thread_Id_Fn = std::uint32_t (*)();

void Call_Each_Entry_160410_Unless_Owner_Thread(void* self) {
    auto* owner = static_cast<PtrVectorOwner_D0*>(self);
    const std::uint32_t thread_id = (*reimpl::at<Get_Current_Thread_Id_Fn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if (thread_id == *engine::threading::Main_Id_Field<std::uint32_t>() &&
        *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() != 0) {
        return;
    }
    const auto element_count = [owner]() {
        return static_cast<std::uint64_t>(owner->End_d8 - owner->Begin_d0);
    };
    if (element_count() != 0) {
        std::uint32_t index = 0;
        do {
            leaf::Relink_Inner_1108_1110(owner->Begin_d0[index]);
            index = static_cast<std::uint32_t>(index + 1);
        } while (static_cast<std::uint64_t>(index) < element_count());
    }
}

}  // namespace

void Copy_Global_Block_36_To_61e20_Entry() {
    Copy_Global_Block_36_To_61e20();
}

}  // namespace leaf_gd

REIMPL_REPLACE(0x140095770, leaf_gd::Copy_Global_Block_36_To_61e20);
REIMPL_REPLACE(0x1400a3b80, leaf_gd::Pause_Global_Sound_State);
REIMPL_REPLACE(0x1401070c0, leaf_gd::Refresh_Image_Control_Alt_CW);
REIMPL_REPLACE(0x14017fed0, leaf_gd::Store_Lookup_Result_From_Global_140a6fe50);
REIMPL_REPLACE(0x140173ee0, leaf_gd::Call_Each_Entry_160410_Unless_Owner_Thread);
