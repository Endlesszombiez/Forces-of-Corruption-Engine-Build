#include "game/ui/control_notification.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/custom_image.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/model_access.hpp"
#include "game/text/raster_font.hpp"
#include "game/render/device_state.hpp"
// Original names are unknown except RTTI class names. Evidence: assigned disassemblies.
#include "core/hook.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/root_class.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include <Windows.h>
#include <d3d9.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace {
using ReleaseFn = std::uint32_t (*)(void*);
// IRefCountClass slot 1: RefCountClass implementation 1401f92c0;
// alRenderable/alHModel/alTerrainShadowBlob and the DrawText/Player secondary tables agree.
void Release(void* object) {
    (*reinterpret_cast<ReleaseFn* const*>(object))[1](object);
}
struct DrawTextView { std::uint8_t Unknown[0x40]; std::uintptr_t* References; };
static_assert(offsetof(DrawTextView, References) == 0x40);
struct PlayerView { std::uint8_t Unknown[0x18]; std::uintptr_t* References; };
static_assert(offsetof(PlayerView, References) == 0x18);
struct ChildRecord { std::uint32_t Node; std::uint32_t Padding; void* Renderable; };
static_assert(offsetof(ChildRecord, Node) == 0);
static_assert(offsetof(ChildRecord, Renderable) == 8);
static_assert(sizeof(ChildRecord) == 0x10);
template<class T, class Destroy>
void Discard(game_stl::Vector<T>* vector, Destroy destroy) {
    auto* first = vector->First;
    if (!first) return;
    auto* last = vector->Last;
    if (first != last) {
        do { destroy(*first); ++first; } while (first != last);
    }
    // Element releases can change the vector's storage; reload the first pointer.
    game_stl::Deallocate_Bytes(vector->First, static_cast<std::uint64_t>(vector->End - vector->First) * sizeof(T));
}
struct MicroFields {
    std::uint8_t Unknown00[0xc]; std::uint32_t Fields[9];
};
static_assert(offsetof(MicroFields, Fields) == 0xc);
struct ClashNode { ClashNode* Next; ClashNode* Previous; void* Clash; };
static_assert(offsetof(ClashNode, Next) == 0);
static_assert(offsetof(ClashNode, Previous) == 8);
static_assert(offsetof(ClashNode, Clash) == 0x10);
static_assert(sizeof(ClashNode) == 0x18);
struct ClashManager { void* VTable; ClashNode* Head; std::uint64_t Size; };
static_assert(offsetof(ClashManager, Head) == 8);
static_assert(offsetof(ClashManager, Size) == 0x10);
// GUIGadgetVScrollbarClass, RTTI 140850688; setter 1401ed390.
struct ScrollbarView { std::uint8_t Unknown00[0x98]; float Position; std::uint8_t Unknown9c[0xc]; std::uint8_t Updating; };
static_assert(offsetof(ScrollbarView, Position) == 0x98);
static_assert(offsetof(ScrollbarView, Updating) == 0xa8);
struct GadgetEvent {
    std::int32_t Type; std::uint32_t X, Y; std::uint8_t Flag;
    std::uint8_t Padding0d[3]; std::uint64_t Payload; std::uint32_t Value;
    std::uint8_t Padding1c[4]; game_stl::WString Text;
};
static_assert(offsetof(GadgetEvent, Type) == 0);
static_assert(offsetof(GadgetEvent, X) == 4);
static_assert(offsetof(GadgetEvent, Y) == 8);
static_assert(offsetof(GadgetEvent, Flag) == 0xc);
static_assert(offsetof(GadgetEvent, Payload) == 0x10);
static_assert(offsetof(GadgetEvent, Value) == 0x18);
static_assert(offsetof(GadgetEvent, Text) == 0x20);
static_assert(sizeof(GadgetEvent) == 0x40);
// TextureRectClass objects constructed by 140260490, stride 0x90.
struct TextureRect { std::uintptr_t* VTable; std::uint8_t Unknown08[0x88]; };
static_assert(offsetof(TextureRect, VTable) == 0);
static_assert(sizeof(TextureRect) == 0x90);
struct ImageGadget { std::uint8_t Unknown00[0x138]; TextureRect* First; TextureRect* Last; };
static_assert(offsetof(ImageGadget, First) == 0x138);
static_assert(offsetof(ImageGadget, Last) == 0x140);
// StoryEventClass flags tested by 1405306b0; list fields belong to StorySubPlotClass.
struct StoryEventView {
    std::uintptr_t* VTable; std::uint8_t Unknown08[0x44];
    std::uint8_t Disabled, Enabled, GlobalEnabled, Triggered;
};
static_assert(offsetof(StoryEventView, VTable) == 0);
static_assert(offsetof(StoryEventView, Disabled) == 0x4c);
static_assert(offsetof(StoryEventView, Enabled) == 0x4d);
static_assert(offsetof(StoryEventView, GlobalEnabled) == 0x4e);
static_assert(offsetof(StoryEventView, Triggered) == 0x4f);
struct EventList { std::uint8_t Unknown00[8]; StoryEventView** Items; std::int32_t Count; std::uint32_t Padding; };
static_assert(offsetof(EventList, Items) == 8);
static_assert(offsetof(EventList, Count) == 0x10);
static_assert(sizeof(EventList) == 0x18);
struct StorySubPlotView { std::uint8_t Unknown00[0x58]; EventList Events[0x3e]; std::uint8_t Unknown628[0x10]; void* Player; };
static_assert(offsetof(StorySubPlotView, Events) == 0x58);
static_assert(offsetof(StorySubPlotView, Player) == 0x638);
struct WeightedLuaVar { void* Variable; std::uint32_t Weight; std::uint32_t Padding; };
static_assert(offsetof(WeightedLuaVar, Variable) == 0);
static_assert(offsetof(WeightedLuaVar, Weight) == 8);
static_assert(sizeof(WeightedLuaVar) == 0x10);

}
namespace leaf {
void* Reset_DrawText_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<DrawTextView*>*>(self);
    // DrawTextClass constructor 14025b070 installs RefCountClass at +0x40.
    Discard(vector, [](DrawTextView* text) { if (text) Release(&text->References); });
    auto* first = static_cast<DrawTextView**>(storage);
    vector->First = first; vector->Last = first + size; vector->End = first + capacity;
    return vector->End;
}
REIMPL_REPLACE(0x1400224e0, leaf::Reset_DrawText_Vector_MT);
void* Reset_RefCount_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<void*>*>(self);
    // Smart-pointer vector used by 140033d50 (alTerrainShadowBlob constructor 14012f3e0).
    Discard(vector, [](void* object) { if (object) Release(object); });
    auto* first = static_cast<void**>(storage);
    vector->First = first; vector->Last = first + size; vector->End = first + capacity;
    return vector->End;
}
REIMPL_REPLACE(0x1400484a0, leaf::Reset_RefCount_Vector_MT);
void Reset_Renderable_Children_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<ChildRecord>*>(self);
    // alHModel child attachment 14012d770 stores alRenderable at record+8.
    Discard(vector, [](const ChildRecord& record) { if (record.Renderable) Release(record.Renderable); });
    auto* first = static_cast<ChildRecord*>(storage);
    vector->First = first; vector->Last = first + size; vector->End = first + capacity;
}
REIMPL_REPLACE(0x14012f160, leaf::Reset_Renderable_Children_MT);
void Set_Device_Gamma_MT(std::uint32_t chain, float gamma) {
    // ucomiss/jne substitutes the minimum for zero AND unordered (NaN).
    if (gamma == 0.0f || std::isnan(gamma)) gamma = 0.001f;
    auto* device = *engine::graphics::Device_Field<IDirect3DDevice9*>();
    const float exponent = 1.0f / gamma;
    if (!device) return;
    D3DGAMMARAMP ramp;
    for (std::int32_t i = 0; i < 256; ++i) {
        const float power = std::pow(static_cast<float>(i) * 0.00390625f, exponent);
        const auto value = static_cast<WORD>(_mm_cvtt_ss2si(_mm_set_ss(power * 65535.0f)));
        ramp.red[i] = value; ramp.green[i] = value; ramp.blue[i] = value;
    }
    // Device created through IDirect3D9::CreateDevice in 1401797f0.
    // IDirect3DDevice9 slot 21 = SetGammaRamp (0xa8 / 8).
    device->SetGammaRamp(chain, 0, &ramp);
}
REIMPL_REPLACE(0x1401790c0, leaf::Set_Device_Gamma_MT);
void GUIGadgetVScrollbarClass_Set_Position_MT(void* self, float position) {
    auto* scrollbar = static_cast<ScrollbarView*>(self);
    if (scrollbar->Updating == 1) return;
    if (!(position > 0.0f)) position = 0.0f; // maxss chooses +0 for NaN and -0.
    if (position >= 1.0f) position = 1.0f;
    scrollbar->Position = position;
    GadgetEvent event{};
    event.X = 0; event.Y = 0; event.Flag = 0; event.Payload = 0; event.Value = 0;
    event.Text.Pointer = nullptr; event.Text.Size = 0; event.Text.Capacity = 7; event.Type = 14;engine::ui::Control_Wide_Guard owned(event.Text);
    // GUIGadgetVScrollbarClass slot 14, implementation 1401ecb90 reads (this,event).
    using EventFn = void (*)(void*, GadgetEvent*);
    (*reinterpret_cast<EventFn* const*>(self))[14](self, &event);
    event.X = 0; event.Y = 0; event.Flag = 0; event.Payload = 0; event.Value = 0;
    event.Text.Size = 0; event.Type = -1;
    const_cast<wchar_t*>(event.Text.c_str())[0] = 0;
    
}
REIMPL_REPLACE(0x1401ed390, leaf::GUIGadgetVScrollbarClass_Set_Position_MT);

std::int32_t Measure_Wide_Text_MT(void* self, const void* text) {
    return engine::text::Measure_Wide_Text(self,text);
}
REIMPL_REPLACE(0x140270450, leaf::Measure_Wide_Text_MT);
bool Read_Model_Micro_Fields_MT(void* self, void* stream) {
    auto* fields = static_cast<MicroFields*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(stream);
    // Jump table at 14027b7ac maps cases 0..8 to consecutive dwords at +c..+2c.
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        switch (id) {
        case 0: case 1: case 2: case 3: case 4: case 6: case 7: case 8:
            reader->Read(&fields->Fields[id], 4, nullptr); break;
        case 5: reader->Read(&fields->Fields[5], 1, nullptr); break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x14027b6f0, leaf::Read_Model_Micro_Fields_MT);
void* Reset_Player_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<PlayerView*>*>(self);
    // PlayerClass constructor 14027df90 installs RefCountClass at +0x18.
    Discard(vector, [](PlayerView* player) { if (player) Release(&player->References); });
    auto* first = static_cast<PlayerView**>(storage);
    vector->First = first; vector->Last = first + size; vector->End = first + capacity;
    return vector->End;
}
REIMPL_REPLACE(0x1402980c0, leaf::Reset_Player_Vector_MT);

void Clear_Image_Rect_Colors_MT(void* self) {
    engine::ui::Clear_Custom_Image_Border_Color(self);
}
REIMPL_REPLACE(0x1401eae20, leaf::Clear_Image_Rect_Colors_MT);
std::uintptr_t Dispatch_Story_Event_MT(void* self, std::int32_t event, void* player, void* first, void* second) {
    auto* plot = static_cast<StorySubPlotView*>(self);
    auto* list = &plot->Events[event];
    std::uintptr_t result = static_cast<std::uintptr_t>(static_cast<std::int64_t>(event));
    for (std::int32_t i = 0; i < list->Count; ++i) {
        auto* listener = list->Items[i];
        if (!listener || !listener->Enabled || listener->Disabled || listener->Triggered) continue;
        const auto mode = *engine::modes::Manager_Field<std::uint32_t,0x18>();
        result = mode;
        if (mode != 0 && mode != 3 && !listener->GlobalEnabled) continue;
        if (player && player != plot->Player) continue;
        // StoryEventClass slot 3. Implementations 140453e20 (notification),
        // 140454190 (command), 140455710 (tactical), 140455870 (string)
        // consume subsets of the two pointer arguments; none returns xmm0.
        // The slot has heterogeneous/residual rax, forwarded under CODEX_INDIRECT rule 5.
        using EventFn = std::uintptr_t (*)(void*, void*, void*);
        result = reinterpret_cast<EventFn>(listener->VTable[3])(listener, first, second);
    }
    return result;
}
REIMPL_REPLACE(0x1405306b0, leaf::Dispatch_Story_Event_MT);
void Destroy_Lua_Function_Vectors_MT(void* begin, void* end) {
    auto* first = static_cast<game_stl::Vector<void*>*>(begin);
    auto* last = static_cast<game_stl::Vector<void*>*>(end);
    // 140688820 checks LuaFunctionVoid type descriptor 140a15820 before insertion.
    // LuaValue<void(*)(),8> slot 1 is 1401f92c0 (same RefCountClass signature).
    while (first != last) {
        if (first->First) {
            Discard(first, [](void* variable) { if (variable) Release(variable); });
            first->First = nullptr; first->Last = nullptr; first->End = nullptr;
        }
        ++first;
    }
}
REIMPL_REPLACE(0x140688150, leaf::Destroy_Lua_Function_Vectors_MT);
void Reset_Weighted_Lua_Vector_MT(void* self, void* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<WeightedLuaVar>*>(self);
    // 1406a3be0 takes LuaVar from LuaTable arg 0; LuaVar : RefCountClass,
    // all LuaValue slot-1 entries use 1401f92c0, as declared in lua_script.hpp.
    Discard(vector, [](const WeightedLuaVar& record) { if (record.Variable) Release(record.Variable); });
    auto* first = static_cast<WeightedLuaVar*>(storage);
    vector->First = first; vector->Last = first + size; vector->End = first + capacity;
}
REIMPL_REPLACE(0x1406a4270, leaf::Reset_Weighted_Lua_Vector_MT);

}
