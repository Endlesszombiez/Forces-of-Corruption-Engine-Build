#include "game/events/queue.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/events/ev_b/stop_movement_event.hpp"
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
namespace leaf {
namespace {
// Original names unknown. GUI command-bar position snapshot.
struct CommandPosition {
    std::uint8_t Prefix[0x212c];
    std::uint32_t CurrentX, CurrentY;
    std::uint8_t Gap[0x2218 - 0x2134];
    std::uint8_t Capturing, Tracking;
    std::uint8_t Alignment[2];
    std::uint32_t CapturedX, CapturedY;
};
static_assert(offsetof(CommandPosition, CurrentX) == 0x212c);
static_assert(offsetof(CommandPosition, CurrentY) == 0x2130);
static_assert(offsetof(CommandPosition, Capturing) == 0x2218);
static_assert(offsetof(CommandPosition, Tracking) == 0x2219);
static_assert(offsetof(CommandPosition, CapturedX) == 0x221c);
static_assert(offsetof(CommandPosition, CapturedY) == 0x2220);
struct CommandHeight {
    std::uint8_t Prefix[0xffc];
    float ReferenceHeight;
    std::uint8_t Gap[4];
    float HeightScale;
    std::uint8_t Gap2[4];
    float CachedScreenHeight;
};
static_assert(offsetof(CommandHeight, ReferenceHeight) == 0xffc);
static_assert(offsetof(CommandHeight, HeightScale) == 0x1004);
static_assert(offsetof(CommandHeight, CachedScreenHeight) == 0x100c);
struct ImageSize { std::uint8_t Prefix[0x14]; std::int32_t Height; };
struct CommandImage {
    std::uint8_t Prefix[8];
    ImageSize* Image;
    std::uint8_t Gap[0x40 - 0x10];
    float Scale;
};
static_assert(offsetof(ImageSize, Height) == 0x14);
static_assert(offsetof(CommandImage, Image) == 8);
static_assert(offsetof(CommandImage, Scale) == 0x40);
}
// The original is a tail call: stack arguments five and six also survive.
void Flash_Command_Component_By_Id(void* self, std::int32_t id,
    std::uint8_t arrow, float duration, std::uint32_t style, const char* text) {
    const auto component = leaf_c::Global_Table72_Value(id);
    leaf::Flash_Command_Component_ZE(self, reinterpret_cast<void*>(component), arrow, duration, style, text);
}
REIMPL_REPLACE(0x1402f5440, Flash_Command_Component_By_Id);

bool Hit_Test_Command_Position(void* self, const float* position, void** result) {
    const float copy[2]{position[0], position[1]};
    // R8 passes unchanged to the helper; one caller requests its selected object.
    return static_cast<bool>(leaf::Select_Mouse_Widget_XP(self, copy, result));
}
REIMPL_REPLACE(0x1402f9c00, Hit_Test_Command_Position);

std::uint32_t Capture_Command_Position(void* object, std::uint8_t capture) {
    auto* self = static_cast<CommandPosition*>(object);
    self->Capturing = capture;
    self->Tracking = capture ^ 1;
    self->CapturedX = self->CurrentX;
    self->CapturedY = self->CurrentY;
    return self->CapturedY; // Original leaves the final dword load in EAX.
}
REIMPL_REPLACE(0x1402fdec0, Capture_Command_Position);

bool Queue_Selection_Event_29() {
    // Keep the native scheduled-event vtable for local input and wire dispatch.
    return Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), events::Create_Stop_Movement_Event());
}
REIMPL_REPLACE(0x14030e610, Queue_Selection_Event_29);

float Scaled_Command_Image_Height(void* object, void* image_object) {
    auto* self = static_cast<CommandHeight*>(object);
    auto* image = static_cast<CommandImage*>(image_object);
    if (!image->Image) return 0.0f;
    const auto height = leaf::Read_Second_Of_Zeroed_Pair();
    if (static_cast<float>(height) != self->CachedScreenHeight) {
        // Two calls are intentional. The original never refreshes CachedScreenHeight.
        self->HeightScale = self->ReferenceHeight /
            static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair());
    }
    return (static_cast<float>(image->Image->Height) * self->HeightScale) * image->Scale;
}
REIMPL_REPLACE(0x1403107b0, Scaled_Command_Image_Height);
}
