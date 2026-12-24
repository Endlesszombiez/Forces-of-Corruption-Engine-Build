#include "game/foundation/memory.hpp"
#include "game/core/frame_profiling.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_locale.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/render/cull_tree.hpp"
#include "game/net/connection.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"

namespace {
// Partial layouts. Original names are unknown.
struct ScrollValue {
    std::uint8_t Reserved_00[0x98];
    float Fraction;
    std::uint8_t Reserved_9c[4];
    void* Scrollbar;
    std::uint8_t Notifying;
};
static_assert(offsetof(ScrollValue, Fraction) == 0x98);
static_assert(offsetof(ScrollValue, Scrollbar) == 0xa0);
static_assert(offsetof(ScrollValue, Notifying) == 0xa8);
static_assert(sizeof(ScrollValue) == 0xb0);

struct Color {
    float Red, Green, Blue, Alpha;
};
static_assert(offsetof(Color, Red) == 0);
static_assert(offsetof(Color, Green) == 4);
static_assert(offsetof(Color, Blue) == 8);
static_assert(offsetof(Color, Alpha) == 0xc);
static_assert(sizeof(Color) == 0x10);

struct LanguageCodePage {
    std::uint32_t Language;
    std::uint32_t CodePage;
};
static_assert(offsetof(LanguageCodePage, CodePage) == 4);
static_assert(sizeof(LanguageCodePage) == 8);

struct NetworkAddress {
    std::uint32_t Host;
    std::uint16_t Port;
    std::uint16_t Reserved;
};
static_assert(offsetof(NetworkAddress, Host) == 0);
static_assert(offsetof(NetworkAddress, Port) == 4);
static_assert(sizeof(NetworkAddress) == 8);
struct SocketAddress {
    std::uint16_t Family;
    std::uint16_t Port;
    std::uint32_t Host;
};
static_assert(offsetof(SocketAddress, Family) == 0);
static_assert(offsetof(SocketAddress, Port) == 2);
static_assert(offsetof(SocketAddress, Host) == 4);
static_assert(sizeof(SocketAddress) == 8);

struct Connection {
    std::uint32_t State;
    std::uint8_t Reserved_04[0xc];
    const char* Name;
    std::uint8_t Reserved_18[0x10];
    void* Transport;
    std::uint8_t Reserved_30[0x10];
    NetworkAddress Address;
};
static_assert(offsetof(Connection, State) == 0);
static_assert(offsetof(Connection, Name) == 0x10);
static_assert(offsetof(Connection, Transport) == 0x28);
static_assert(offsetof(Connection, Address) == 0x40);
static_assert(sizeof(Connection) == 0x48);
struct NetworkMessage {
    std::uint8_t Reserved_00[0x78];
    std::uint32_t DeliveryMode;
    std::uint8_t Reserved_7c[0x1c];
    NetworkAddress Destination;
};
static_assert(offsetof(NetworkMessage, DeliveryMode) == 0x78);
static_assert(offsetof(NetworkMessage, Destination) == 0x98);
static_assert(sizeof(NetworkMessage) == 0xa0);

struct Vector2 { float X, Y; };
static_assert(offsetof(Vector2, Y) == 4);
static_assert(sizeof(Vector2) == 8);
struct OrientedBox2 {
    Vector2 AxisX;
    Vector2 AxisY;
    Vector2 Center;
    float HalfWidth;
};
static_assert(offsetof(OrientedBox2, AxisX) == 0);
static_assert(offsetof(OrientedBox2, AxisY) == 8);
static_assert(offsetof(OrientedBox2, Center) == 0x10);
static_assert(offsetof(OrientedBox2, HalfWidth) == 0x18);
static_assert(sizeof(OrientedBox2) == 0x1c);
struct BoxTree {
    float CenterX, CenterY, CenterZ;
    float HalfX, HalfY, HalfZ;
    std::uint8_t Reserved_18[0x18];
    BoxTree* Children[2];
};
static_assert(offsetof(BoxTree, HalfX) == 0xc);
static_assert(offsetof(BoxTree, HalfY) == 0x10);
static_assert(offsetof(BoxTree, HalfZ) == 0x14);
static_assert(offsetof(BoxTree, Children) == 0x30);
static_assert(sizeof(BoxTree) == 0x40);

struct ProfileNode {
    ProfileNode* Next;
    std::uint8_t Reserved_08[8];
    ProfileNode* Children;
    const char* Name;
    std::int32_t Hits;
    std::uint8_t Reserved_24[4];
    std::int64_t Elapsed;
    std::uint8_t Reserved_30[0x10];
};
static_assert(offsetof(ProfileNode, Next) == 0);
static_assert(offsetof(ProfileNode, Children) == 0x10);
static_assert(offsetof(ProfileNode, Name) == 0x18);
static_assert(offsetof(ProfileNode, Hits) == 0x20);
static_assert(offsetof(ProfileNode, Elapsed) == 0x28);
static_assert(sizeof(ProfileNode) == 0x40);

struct AudioChannel {
    float Gain;
    std::uint8_t Reserved_04[8];
    float CachedGain;
    std::uint8_t Reserved_10[4];
};
static_assert(offsetof(AudioChannel, CachedGain) == 0xc);
static_assert(sizeof(AudioChannel) == 0x14);
struct AudioManager {
    std::uint8_t Enabled;
    std::uint8_t Reserved_01[0xf9f];
    AudioChannel Channels[4];
};
static_assert(offsetof(AudioManager, Channels) == 0xfa0);
static_assert(sizeof(AudioManager) == 0xff0);
struct SampleSlot {
    void* Handle;
    std::uint8_t Active;
    std::uint8_t Reserved_09[0x23];
    std::uint8_t Suspended;
    std::uint8_t Reserved_2d[0x13];
};
static_assert(offsetof(SampleSlot, Active) == 8);
static_assert(offsetof(SampleSlot, Suspended) == 0x2c);
static_assert(sizeof(SampleSlot) == 0x40);
struct SamplePool {
    std::uint8_t Reserved_00[0xc];
    std::int32_t SuspendCount;
    std::uint8_t Reserved_10[0x18];
    SampleSlot Slots[16];
};
static_assert(offsetof(SamplePool, SuspendCount) == 0xc);
static_assert(offsetof(SamplePool, Slots) == 0x28);
static_assert(sizeof(SamplePool) == 0x428);

struct TextInputState {
    std::uint32_t Count;
    std::uint32_t Reserved_04;
    std::uint8_t Flags[0x100];
};
static_assert(offsetof(TextInputState, Flags) == 8);
static_assert(sizeof(TextInputState) == 0x108);
} // namespace

namespace leaf {
// Original name unknown. Remove the old occurrence before appending it.
void Register_UI_Object(void* object) {
    engine::ime::Register(object);
}

void* Reset_UI_Text_Input() {
    auto& input = *engine::ime::State_Alias<TextInputState>(engine::ime::Shared_State().Input);
    input.Count = 0;
    static_cast<bool>(leaf::Assign_Mutable_Wide_Buffer_BY(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition),
                       L""));
    return std::memset(input.Flags, 0, sizeof(input.Flags));
}
REIMPL_REPLACE(0x1401d40f0, Reset_UI_Text_Input);

void Notify_Scroll_Value(void* object) {
    auto* state = static_cast<ScrollValue*>(object);
    if (state->Scrollbar) {
        float value = state->Fraction;
        // The unordered comparison follows the zero branch: NaN becomes zero.
        if (!(value > 0.0f)) value = 0.0f;
        else if (value >= 1.0f) value = 1.0f; // .rdata 0x1407ffaf8
        state->Notifying = 1;
        try{leaf::Set_Listbox_Scroll_Fraction_NL(state->Scrollbar,value);}catch(...){state->Notifying=0;throw;}
        state->Notifying = 0;
    }
}
REIMPL_REPLACE(0x1401ed480, Notify_Scroll_Value);

void* Color_From_Bytes(void* color, std::uint8_t red, std::uint8_t green,
                       std::uint8_t blue, std::uint8_t alpha) {
    auto* result = static_cast<Color*>(color);
    constexpr float divisor = 255.0f; // .rdata 0x1408054e8
    result->Red = static_cast<float>(red) / divisor;
    result->Green = static_cast<float>(green) / divisor;
    result->Blue = static_cast<float>(blue) / divisor;
    result->Alpha = static_cast<float>(alpha) / divisor;
    return result;
}
REIMPL_REPLACE(0x1401f9370, Color_From_Bytes);

bool Color_Equal(const void* left, const void* right) {
    const auto& a = *static_cast<const Color*>(left);
    const auto& b = *static_cast<const Color*>(right);
    return a.Red == b.Red && a.Green == b.Green && a.Blue == b.Blue && a.Alpha == b.Alpha;
}
REIMPL_REPLACE(0x1401f9680, Color_Equal);

bool Color_Not_Equal(const void* left, const void* right) {
    const auto& a = *static_cast<const Color*>(left);
    const auto& b = *static_cast<const Color*>(right);
    return a.Red != b.Red || a.Green != b.Green || a.Blue != b.Blue || a.Alpha != b.Alpha;
}
REIMPL_REPLACE(0x1401f96c0, Color_Not_Equal);

std::uint32_t Lookup_Language_Code_Page(std::uint32_t language) {
    return engine::ime::Lookup_Codepage(language);
}




// Entry implemented by game/net/connection_manager.cpp.


// Entry implemented by game/net/connection_manager.cpp.



// Entry implemented by game/net/connection.cpp.



float Box_Overlap_Fraction(const void* left, const void* right) {
    const auto* a = static_cast<const OrientedBox2*>(left);
    const auto* b = static_cast<const OrientedBox2*>(right);
    float best = 1.0f; // .rdata 0x1407ffaf8
    float candidate = static_cast<float>(leaf::Projected_Overlap_Ratio_BT(a, b, &a->AxisX.X));
    if (!(candidate > best)) best = candidate;
    candidate = static_cast<float>(leaf::Projected_Overlap_Ratio_BT(a, b, &a->AxisY.X));
    if (!(candidate > best)) best = candidate;
    candidate = static_cast<float>(leaf::Projected_Overlap_Ratio_BT(a, b, &b->AxisX.X));
    if (!(candidate > best)) best = candidate;
    candidate = static_cast<float>(leaf::Projected_Overlap_Ratio_BT(a, b, &b->AxisY.X));
    // COMISS/JBE retains the last candidate when either operand is NaN.
    return candidate > best ? best : candidate;
}
REIMPL_REPLACE(0x14020d7a0, Box_Overlap_Fraction);

void* Find_Containing_Box(void* tree, const void* box) {return engine::graphics::Find_Cull_Node(tree,box);}

void Scale_Box_Extents(void* tree, float scale) {engine::graphics::Scale_Cull_Node_Bounds(tree,scale);}


void Delete_Profile_Subtree(void* node) {
    auto* profile = static_cast<ProfileNode*>(node);
    if (!profile) return;
    auto* child = profile->Children;
    while (child) {
        auto* next = child->Next;
        Delete_Profile_Subtree(child);
        child = next;
    }
    foundation::Deallocate_Sized(profile, 0x40);
}
REIMPL_REPLACE(0x140215e90, Delete_Profile_Subtree);

void Print_Profile_Subtree(void* node) {
    auto* profile = static_cast<ProfileNode*>(node);
    auto* root = engine::profiling::Root_As<ProfileNode>();
    std::uint32_t percent = 0;
    if (!root || !profile) percent = 100;
    else if (root->Hits && profile->Hits && root->Elapsed) {
        // IMUL wraps before signed IDIV; retain that wrap in C++.
        const auto product = std::bit_cast<std::int64_t>(
            static_cast<std::uint64_t>(profile->Elapsed) * std::uint64_t{100});
        percent = static_cast<std::uint32_t>(product / root->Elapsed);
    }
    // A null profile still faults here, as in the original.
    leaf::Append_Indented_Format_TX(0, "%s, %d, %d\015\012",
                                        profile->Name, percent, profile->Hits);
    for (auto* child = profile->Children; child; child = child->Next)
        Print_Profile_Subtree(child);
}
REIMPL_REPLACE(0x140215fd0, Print_Profile_Subtree);

void Write_Profile_Output(const char* filename) {
    FileClass output(filename);
    output.FileClass::Open(FILE_ACCESS_WRITE, false);
    auto& text = *reimpl::at<std::string>(0x140a15130);
    output.FileClass::Write(text.data(), static_cast<std::uint32_t>(text.size()));
    output.FileClass::Close();
    text.clear();
}
REIMPL_REPLACE(0x1402162b0, Write_Profile_Output);

float Cache_Audio_Channel_Gain(void* manager, std::uint32_t channel) {
    auto* audio = static_cast<AudioManager*>(manager);
    if (!audio->Enabled || channel > 3) return 1.0f; // .rdata 0x1407ffaf8
    const float gain = audio->Channels[channel].Gain;
    audio->Channels[channel].CachedGain = gain;
    return gain;
}
REIMPL_REPLACE(0x14021cf60, Cache_Audio_Channel_Gain);



// Native implementation in game/net/nat_utility.cpp.


} // namespace leaf
