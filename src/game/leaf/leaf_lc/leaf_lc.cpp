#include "game/ai/execution_path.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Virtual leaf group lc. Method names describe the recovered behavior.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_lc/leaf_api_lc.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
#define FIELD_CHECK(type, field, offset) static_assert(offsetof(type, field) == offset)
// BarComponentClass, vtable 1408647a8. Render arrays have 0x50-byte records.
struct Bar_Render_Record {
    std::uint8_t Unknown_00[0x30];
    float Depth;
    std::uint32_t Layer;
    std::uint8_t Alpha, Red, Green, Blue;
    std::uint8_t Unknown_3c[0x14];
};
static_assert(sizeof(Bar_Render_Record) == 0x50);
FIELD_CHECK(Bar_Render_Record, Depth, 0x30);
FIELD_CHECK(Bar_Render_Record, Layer, 0x34);
FIELD_CHECK(Bar_Render_Record, Alpha, 0x38);
FIELD_CHECK(Bar_Render_Record, Red, 0x39);
FIELD_CHECK(Bar_Render_Record, Green, 0x3a);
FIELD_CHECK(Bar_Render_Record, Blue, 0x3b);
struct BarComponent_Layout {
    std::uint8_t Unknown_00[0x70];
    float Color[4];
    std::uint8_t Unknown_80[0x2c];
    float Flash_Time, Flash_Intensity;
    std::int32_t Flash_Count;
    std::uint8_t Unknown_b8[8];
    std::uint8_t Flags;
    std::uint8_t Unknown_c1[7];
    game_stl::Vector<Bar_Render_Record> Bars, Overlays;
    std::uint8_t Unknown_f8[0x170];
    float Depth;
    std::uint32_t Layer;
    std::uint8_t Alpha, Red, Green, Blue;
    std::uint8_t Unknown_274[0x4d];
    std::uint8_t Flash_Red, Flash_Green, Flash_Blue;
    std::uint8_t Unknown_2c4[0x14];
    float Transition_Time;
    std::int32_t Transition_From, Transition_To;
    std::uint8_t Unknown_2e4[4];
    std::int32_t Has_Background;
};
FIELD_CHECK(BarComponent_Layout, Color, 0x70);
FIELD_CHECK(BarComponent_Layout, Flash_Time, 0xac);
FIELD_CHECK(BarComponent_Layout, Flash_Intensity, 0xb0);
FIELD_CHECK(BarComponent_Layout, Flash_Count, 0xb4);
FIELD_CHECK(BarComponent_Layout, Flags, 0xc0);
FIELD_CHECK(BarComponent_Layout, Bars, 0xc8);
FIELD_CHECK(BarComponent_Layout, Overlays, 0xe0);
FIELD_CHECK(BarComponent_Layout, Depth, 0x268);
FIELD_CHECK(BarComponent_Layout, Layer, 0x26c);
FIELD_CHECK(BarComponent_Layout, Alpha, 0x270);
FIELD_CHECK(BarComponent_Layout, Red, 0x271);
FIELD_CHECK(BarComponent_Layout, Green, 0x272);
FIELD_CHECK(BarComponent_Layout, Blue, 0x273);
FIELD_CHECK(BarComponent_Layout, Flash_Red, 0x2c1);
FIELD_CHECK(BarComponent_Layout, Flash_Green, 0x2c2);
FIELD_CHECK(BarComponent_Layout, Flash_Blue, 0x2c3);
FIELD_CHECK(BarComponent_Layout, Transition_Time, 0x2d8);
FIELD_CHECK(BarComponent_Layout, Transition_From, 0x2dc);
FIELD_CHECK(BarComponent_Layout, Transition_To, 0x2e0);
FIELD_CHECK(BarComponent_Layout, Has_Background, 0x2e8);
std::uint8_t Color_Byte(float value) {
    return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value)));
}
// AbilityBlockStatus and BombingBlockStatus share a saved identity subobject at +0x30.
struct Identity_Block_Layout {
    std::uint8_t Unknown_00[0x30];
    std::uint8_t Identity[0x10];
    std::uint32_t Value, Value_44, Value_48;
};
FIELD_CHECK(Identity_Block_Layout, Identity, 0x30);
FIELD_CHECK(Identity_Block_Layout, Value, 0x40);
FIELD_CHECK(Identity_Block_Layout, Value_44, 0x44);
FIELD_CHECK(Identity_Block_Layout, Value_48, 0x48);
// BaseBlockStatus, vtable 1408b8238: pointer, flag, and integer micro chunks.
struct Base_Block_Layout {
    std::uint8_t Unknown_00[0x30];
    void* Object;
    std::uint8_t Flag;
    std::uint8_t Unknown_39[3];
    std::uint32_t Value;
};
FIELD_CHECK(Base_Block_Layout, Object, 0x30);
FIELD_CHECK(Base_Block_Layout, Flag, 0x38);
FIELD_CHECK(Base_Block_Layout, Value, 0x3c);
// BudgetBlockStatus, vtable 1408be6f8, uses a different chunk numbering.
struct Budget_Block_Layout {
    std::uint8_t Unknown_00[0x30];
    std::uint8_t Flag;
    std::uint8_t Unknown_31[7];
    void* Object;
    std::uint32_t Value;
};
FIELD_CHECK(Budget_Block_Layout, Flag, 0x30);
FIELD_CHECK(Budget_Block_Layout, Object, 0x38);
FIELD_CHECK(Budget_Block_Layout, Value, 0x40);
// AITemplateSystemClass, vtable 1408be5c0: linked string pointers and settings.
struct Template_Node { Template_Node* Next; Template_Node* Prev; game_stl::String* Text; };
FIELD_CHECK(Template_Node, Next, 0);
FIELD_CHECK(Template_Node, Text, 0x10);
struct Template_System_Layout {
    std::uint8_t Unknown_00[0x38];
    Template_Node* Head;
    std::uint8_t Unknown_40[8];
    std::uint32_t Setting_48, Setting_4c;
    game_stl::String* Name;
};
FIELD_CHECK(Template_System_Layout, Head, 0x38);
FIELD_CHECK(Template_System_Layout, Setting_48, 0x48);
FIELD_CHECK(Template_System_Layout, Setting_4c, 0x4c);
FIELD_CHECK(Template_System_Layout, Name, 0x50);
// Combine results without short-circuiting any writer operation.
std::uint8_t Write_Micro(ChunkWriterClass* writer, std::uint8_t id, const void* data, std::int32_t size) {
    std::uint8_t result = writer->Begin_Micro_Chunk(id);
    result &= static_cast<std::uint8_t>(writer->Write(data, size, nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return result;
}
std::uint8_t Write_Block_Base(void* self, void* context, ChunkWriterClass* writer, std::uint32_t id) {
    std::uint8_t result = writer->Begin_Chunk(id);
    result &= leaf::Write_Chunk_With_Callback(self, context, writer);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(id + 1));
    return result;
}
} // namespace

namespace leaf {
void BarComponentClass_Set_Color(void* self, const float* color) {
    if (!color) return;
    auto* bar = static_cast<BarComponent_Layout*>(self);
    std::memmove(bar->Color, color, sizeof(bar->Color));
    for (std::uint32_t i = 0; i < bar->Bars.size(); ++i) {
        bar->Bars.First[i].Alpha = Color_Byte(bar->Color[3] * 255.0f);
        bar->Bars.First[i].Red = Color_Byte(bar->Color[0] * 255.0f);
        bar->Bars.First[i].Green = Color_Byte(bar->Color[1] * 255.0f);
        bar->Bars.First[i].Blue = Color_Byte(bar->Color[2] * 255.0f);
    }
    if (bar->Has_Background) {
        bar->Alpha = Color_Byte(bar->Color[3] * 255.0f);
        bar->Red = Color_Byte(bar->Color[0] * 255.0f);
        bar->Green = Color_Byte(bar->Color[1] * 255.0f);
        bar->Blue = Color_Byte(bar->Color[2] * 255.0f);
    }
}
REIMPL_REPLACE(0x140351600, BarComponentClass_Set_Color);
extern "C" void* Owned_Component_Method_140351600() noexcept { return reinterpret_cast<void*>(&BarComponentClass_Set_Color); }
void BarComponentClass_Set_Depth(void* self, float depth) {
    auto* bar = static_cast<BarComponent_Layout*>(self);
    for (std::uint32_t i = 0; i < bar->Bars.size(); ++i) bar->Bars.First[i].Depth = depth;
    for (std::uint32_t i = 0; i < bar->Overlays.size(); ++i) bar->Overlays.First[i].Depth = depth;
    bar->Depth = depth;
}
REIMPL_REPLACE(0x140354570, BarComponentClass_Set_Depth);
extern "C" void* Owned_Component_Method_140354570() noexcept { return reinterpret_cast<void*>(&BarComponentClass_Set_Depth); }
void BarComponentClass_Set_Layer(void* self, std::uint32_t layer) {
    auto* bar = static_cast<BarComponent_Layout*>(self);
    for (std::uint32_t i = 0; i < bar->Bars.size(); ++i) bar->Bars.First[i].Layer = layer;
    for (std::uint32_t i = 0; i < bar->Overlays.size(); ++i) bar->Overlays.First[i].Layer = layer;
    bar->Layer = layer;
}
REIMPL_REPLACE(0x140354880, BarComponentClass_Set_Layer);
extern "C" void* Owned_Component_Method_140354880() noexcept { return reinterpret_cast<void*>(&BarComponentClass_Set_Layer); }
void BarComponentClass_Update_Fades(void* self, float elapsed) {
    auto* bar = static_cast<BarComponent_Layout*>(self);
    if (bar->Bars.First == bar->Bars.Last && bar->Overlays.First == bar->Overlays.Last) return;
    bar->Flash_Time -= elapsed;
    // COMISS zero,time: unordered takes the same branch as a positive time.
    if (bar->Flash_Time <= 0.0f) {
        bar->Flash_Count = static_cast<std::int32_t>(static_cast<std::uint32_t>(bar->Flash_Count) - 1);
        if (bar->Flash_Count <= 0 && !(bar->Flags & 0x10)) {
            bar->Flash_Count = 0;
            bar->Flash_Time = 0.0f;
        } else bar->Flash_Time += 0.5f; // .rdata 1408007c0
    }
    if (bar->Flash_Time > 0.0f) {
        bar->Flash_Intensity = (bar->Flash_Time * 255.0f) / 0.5f;
        const auto c = Color_Byte(bar->Flash_Intensity);
        bar->Flash_Red = c; bar->Flash_Green = c; bar->Flash_Blue = c;
    }
    bar->Transition_Time -= elapsed;
    if (bar->Transition_Time > 0.0f) {
        const float intensity = (bar->Transition_Time / 0.1f) * 255.0f; // 1408007b4
        std::uint8_t from = 255, to = Color_Byte(intensity);
        if (bar->Transition_From > bar->Transition_To) { from = static_cast<std::uint8_t>(~to); to = 255; }
        bar->Bars.First[bar->Transition_From].Alpha = from;
        bar->Bars.First[bar->Transition_To].Alpha = to;
        if (bar->Overlays.size() != 0) {
            bar->Overlays.First[bar->Transition_From].Alpha = from;
            bar->Overlays.First[bar->Transition_To].Alpha = to;
        }
    } else {
        bar->Bars.First[bar->Transition_From].Alpha = 255;
        if (bar->Overlays.size() != 0) bar->Overlays.First[bar->Transition_From].Alpha = 255;
    }
}
REIMPL_REPLACE(0x14034fd80, BarComponentClass_Update_Fades);
extern "C" void* Owned_Component_Method_14034fd80() noexcept { return reinterpret_cast<void*>(&BarComponentClass_Update_Fades); }
std::uint8_t AITemplateSystemClass_Save(void* self, void* output) {
    auto* object = static_cast<Template_System_Layout*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0x60000);
    result &= Write_Micro(writer, 0, &object->Setting_48, 4);
    result &= Write_Micro(writer, 1, &object->Setting_4c, 4);
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));
    result &= static_cast<std::uint8_t>(writer->Write_String(object->Name->c_str(), nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    for (auto* node = object->Head->Next; node != object->Head; node = node->Next) {
        result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
        result &= static_cast<std::uint8_t>(writer->Write_String(node->Text->c_str(), nullptr));
        result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1406bc490, AITemplateSystemClass_Save);
std::uint8_t AbilityBlockStatus_Save(void* self, void* context, void* output) {
    auto* object = static_cast<Identity_Block_Layout*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = Write_Block_Base(self, context, writer, 0);
    void* identity = self ? object->Identity : nullptr;
    result &= Write_Micro(writer, 2, &identity, 8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result &= Write_Micro(writer, 3, &object->Value, 4);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1406ae2d0, AbilityBlockStatus_Save);
std::uint8_t BombingBlockStatus_Save(void* self, void* context, void* output) {
    auto* object = static_cast<Identity_Block_Layout*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = Write_Block_Base(self, context, writer, 0);
    void* identity = self ? object->Identity : nullptr;
    result &= Write_Micro(writer, 2, &identity, 8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result &= Write_Micro(writer, 3, &object->Value, 4);
    result &= Write_Micro(writer, 4, &object->Value_44, 4);
    result &= Write_Micro(writer, 5, &object->Value_48, 4);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x14073d820, BombingBlockStatus_Save);
std::uint8_t BaseBlockStatus_Save(void* self, void* context, void* output) {
    auto* object = static_cast<Base_Block_Layout*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = Write_Block_Base(self, context, writer, 0);
    result &= Write_Micro(writer, 2, &object->Object, 8);
    result &= Write_Micro(writer, 3, &object->Value, 4);
    result &= Write_Micro(writer, 4, &object->Flag, 1);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x14069acd0, BaseBlockStatus_Save);
std::uint8_t BudgetBlockStatus_Save(void* self, void* context, void* output) {
    auto* object = static_cast<Budget_Block_Layout*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = Write_Block_Base(self, context, writer, 2);
    result &= Write_Micro(writer, 4, &object->Flag, 1);
    result &= Write_Micro(writer, 5, &object->Value, 4);
    result &= Write_Micro(writer, 6, &object->Object, 8);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1406bd610, BudgetBlockStatus_Save);
} // namespace leaf

namespace leaf {
std::uint32_t AbilityBlockStatus_Load(void* self, void* context, void* input) {
    auto* object = static_cast<Identity_Block_Layout*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader)); break;
        case 1:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uint64_t>(object->Identity) : 0);
                    break;
                }
                case 3: reader->Read(&object->Value, 4, nullptr); break;
                default: result = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: result = 0; break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1406ae3d0, AbilityBlockStatus_Load);
std::uint32_t BombingBlockStatus_Load(void* self, void* context, void* input) {
    auto* object = static_cast<Identity_Block_Layout*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader)); break;
        case 1:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uint64_t>(object->Identity) : 0);
                    break;
                }
                case 3: reader->Read(&object->Value, 4, nullptr); break;
                case 4: reader->Read(&object->Value_44, 4, nullptr); break;
                case 5: reader->Read(&object->Value_48, 4, nullptr); break;
                default: break; // Unknown chunks are ignored in BombingBlockStatus.
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14073d980, BombingBlockStatus_Load);
std::uint32_t BaseBlockStatus_Load(void* self, void* context, void* input) {
    auto* object = static_cast<Base_Block_Layout*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader)); break;
        case 1:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2:
                    result &= static_cast<std::uint8_t>(reader->Read(&object->Object, 8, nullptr));
                    if (object->Object) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->Object), reinterpret_cast<std::uint64_t>(object->Object), 0, 0);
                    break;
                case 3: reader->Read(&object->Value, 4, nullptr); break;
                case 4: reader->Read(&object->Flag, 1, nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14069aba0, BaseBlockStatus_Load);
std::uint32_t BudgetBlockStatus_Load(void* self, void* context, void* input) {
    auto* object = static_cast<Budget_Block_Layout*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 2: result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader)); break;
        case 3:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 4: reader->Read(&object->Flag, 1, nullptr); break;
                case 5: reader->Read(&object->Value, 4, nullptr); break;
                case 6:
                    result &= static_cast<std::uint8_t>(reader->Read(&object->Object, 8, nullptr));
                    if (object->Object) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->Object), reinterpret_cast<std::uint64_t>(object->Object), 0, 0);
                    break;
                default: result = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1406bd410, BudgetBlockStatus_Load);
} // namespace leaf

namespace {
// AIExecutionPathFinderClass, vtable 1408b6ca8; vector reset and owned scratch buffers.
struct Path_Record { std::uint8_t Unknown[0x10]; };
static_assert(sizeof(Path_Record) == 0x10);
struct Path_Finder_Layout {
    void* Vtable;
    game_stl::Vector<Path_Record> Paths;
    std::uint64_t Count;
    void* Scratch_28;
    void* Scratch_30;
    std::uint8_t Buffer_Vectors[0x30];
    std::uint8_t Lookup_Map[0x40];
};
FIELD_CHECK(Path_Finder_Layout, Paths, 8);
FIELD_CHECK(Path_Finder_Layout, Count, 0x20);
FIELD_CHECK(Path_Finder_Layout, Scratch_28, 0x28);
FIELD_CHECK(Path_Finder_Layout, Scratch_30, 0x30);
FIELD_CHECK(Path_Finder_Layout, Buffer_Vectors, 0x38);
FIELD_CHECK(Path_Finder_Layout, Lookup_Map, 0x68);
static_assert(sizeof(Path_Finder_Layout) == 0xa8);
// AIHintZoneClass, vtable 1408a3600. Four hash maps and a game string.
struct Hint_Zone_Layout {
    void* Vtable;
    std::uint8_t Unknown_08[8];
    game_stl::String Name;
    std::uint8_t Unknown_30[0xc];
    std::uint8_t Color[0x14];
    std::uint8_t Map_50[0x40], Map_90[0x40], Map_d0[0x40], Map_110[0x40];
    std::uint8_t Unknown_150[8];
};
FIELD_CHECK(Hint_Zone_Layout, Name, 0x10);
FIELD_CHECK(Hint_Zone_Layout, Color, 0x3c);
FIELD_CHECK(Hint_Zone_Layout, Map_50, 0x50);
FIELD_CHECK(Hint_Zone_Layout, Map_90, 0x90);
FIELD_CHECK(Hint_Zone_Layout, Map_d0, 0xd0);
FIELD_CHECK(Hint_Zone_Layout, Map_110, 0x110);
static_assert(sizeof(Hint_Zone_Layout) == 0x158);
// AttackActionClass, vtable 1408cde20; base ActionClass occupies the first 0xc8 bytes.
struct Attack_Action_Layout {
    std::uint8_t Base_Action[0xc8];
    void* Owned_Object;
    std::uint8_t Unknown_d0[8];
    std::int32_t Target_Id;
    std::uint32_t Target_Mask;
    float Weight;
    std::uint32_t Weight_Flags;
    float Scale;
    std::uint8_t Unknown_ec[4];
    game_stl::String Name;
    SFXEventReferenceClass Sound;
    std::uint8_t Enabled;
    std::uint8_t Unknown_121[3];
    std::uint32_t State;
    std::uint64_t Invalid_Ids;
};
FIELD_CHECK(Attack_Action_Layout, Owned_Object, 0xc8);
FIELD_CHECK(Attack_Action_Layout, Target_Id, 0xd8);
FIELD_CHECK(Attack_Action_Layout, Target_Mask, 0xdc);
FIELD_CHECK(Attack_Action_Layout, Weight, 0xe0);
FIELD_CHECK(Attack_Action_Layout, Weight_Flags, 0xe4);
FIELD_CHECK(Attack_Action_Layout, Scale, 0xe8);
FIELD_CHECK(Attack_Action_Layout, Name, 0xf0);
FIELD_CHECK(Attack_Action_Layout, Sound, 0x110);
FIELD_CHECK(Attack_Action_Layout, Enabled, 0x120);
FIELD_CHECK(Attack_Action_Layout, State, 0x124);
FIELD_CHECK(Attack_Action_Layout, Invalid_Ids, 0x128);
static_assert(sizeof(Attack_Action_Layout) == 0x130);
// AutoResolveClass, vtable 1408755b8. Two 0xb8-byte participants and eight result slots.
struct Resolve_Participant { std::uint8_t Unknown[0xb8]; };
static_assert(sizeof(Resolve_Participant) == 0xb8);
struct Resolve_Result { std::uint64_t Count; void* First; void* Last; void* End; };
static_assert(sizeof(Resolve_Result) == 0x20);
FIELD_CHECK(Resolve_Result, Count, 0);
FIELD_CHECK(Resolve_Result, First, 8);
FIELD_CHECK(Resolve_Result, Last, 0x10);
struct Auto_Resolve_Layout {
    void* Vtable;
    std::uint8_t Active;
    std::uint8_t Unknown_09;
    std::uint8_t Flag_0a;
    std::uint8_t Unknown_0b[5];
    std::uint64_t Ids_10, Ids_18, State_20, State_28;
    std::uint32_t State_30;
    std::int32_t Id_34;
    std::uint32_t Frame;
    std::uint8_t Flag_3c;
    std::uint8_t Flag_3d, Flag_3e;
    std::uint8_t Unknown_3f;
    std::int32_t Id_40;
    std::uint8_t Unknown_44[4];
    std::uint64_t State_48;
    std::int32_t Id_50;
    std::uint8_t Unknown_54[4];
    std::uint64_t State_58;
    std::uint8_t Unknown_60[0x20];
    Resolve_Participant Participants[2];
    std::int32_t Result_Index;
    std::uint8_t Unknown_1f4[4];
    Resolve_Result Results[8];
};
FIELD_CHECK(Auto_Resolve_Layout, Active, 8);
FIELD_CHECK(Auto_Resolve_Layout, Flag_0a, 0xa);
FIELD_CHECK(Auto_Resolve_Layout, Ids_10, 0x10);
FIELD_CHECK(Auto_Resolve_Layout, Ids_18, 0x18);
FIELD_CHECK(Auto_Resolve_Layout, State_20, 0x20);
FIELD_CHECK(Auto_Resolve_Layout, State_28, 0x28);
FIELD_CHECK(Auto_Resolve_Layout, State_30, 0x30);
FIELD_CHECK(Auto_Resolve_Layout, Id_34, 0x34);
FIELD_CHECK(Auto_Resolve_Layout, Frame, 0x38);
FIELD_CHECK(Auto_Resolve_Layout, Flag_3c, 0x3c);
FIELD_CHECK(Auto_Resolve_Layout, Flag_3d, 0x3d);
FIELD_CHECK(Auto_Resolve_Layout, Flag_3e, 0x3e);
FIELD_CHECK(Auto_Resolve_Layout, Id_40, 0x40);
FIELD_CHECK(Auto_Resolve_Layout, State_48, 0x48);
FIELD_CHECK(Auto_Resolve_Layout, Id_50, 0x50);
FIELD_CHECK(Auto_Resolve_Layout, State_58, 0x58);
FIELD_CHECK(Auto_Resolve_Layout, Participants, 0x80);
FIELD_CHECK(Auto_Resolve_Layout, Result_Index, 0x1f0);
FIELD_CHECK(Auto_Resolve_Layout, Results, 0x1f8);
// BountyOnFactionAbilityClass, vtable 1408c5818; related-player selector at +0x198.
struct Bounty_Ability_Layout { std::uint8_t Unknown[0x198]; std::uint8_t All_Related; };
FIELD_CHECK(Bounty_Ability_Layout, All_Related, 0x198);
struct Bounty_Object_Layout {
    std::uint8_t Unknown_00[0x58]; std::int32_t Player;
    std::uint8_t Unknown_5c[0x23c]; void* Behavior;
};
FIELD_CHECK(Bounty_Object_Layout, Player, 0x58);
FIELD_CHECK(Bounty_Object_Layout, Behavior, 0x298);
struct Bounty_Player_Layout { std::uint8_t Unknown[0x4c]; std::int32_t Id; };
FIELD_CHECK(Bounty_Player_Layout, Id, 0x4c);
struct Player_Table_Layout { void** First; void** Last; };
FIELD_CHECK(Player_Table_Layout, First, 0);
FIELD_CHECK(Player_Table_Layout, Last, 8);
std::int32_t Player_Count(Player_Table_Layout* players) {
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(players->Last) - reinterpret_cast<std::intptr_t>(players->First)) >> 3);
}
} // namespace

namespace leaf {
void* AIExecutionPathFinderClass_Delete(void* self, std::uint32_t flags) {
    auto* object = static_cast<Path_Finder_Layout*>(self);
    engine::ai::Install_Execution_Path_Base_Table(self);
    object->Paths.Last = object->Paths.First;
    object->Count = 0;
    game_stl::Game_Delete(object->Scratch_30, 4);
    void* scratch_28 = object->Scratch_28;
    object->Scratch_30 = nullptr;
    game_stl::Game_Delete(scratch_28, 4);
    object->Scratch_28 = nullptr;
    statics::Destroy_Hash_Map_Trivial<0x20>(object->Lookup_Map);
    Tidy_Two_Byte_Vectors_Masked_KN_Entry(object->Buffer_Vectors);
    if (object->Paths.First) {
        const auto bytes = (reinterpret_cast<std::uintptr_t>(object->Paths.End) -
                            reinterpret_cast<std::uintptr_t>(object->Paths.First)) & ~std::uintptr_t{0xf};
        game_stl::Deallocate_Bytes(object->Paths.First, bytes);
        object->Paths.First = nullptr;
        object->Paths.Last = nullptr;
        object->Paths.End = nullptr;
    }
    if (flags & 1) game_stl::Game_Delete(self, 0xa8);
    return self;
}
REIMPL_REPLACE(0x140690e40, AIExecutionPathFinderClass_Delete);
void* ActionClass_Delete(void* self, std::uint32_t flags) {
    Destroy_Action_KM(self);
    if (flags & 1) game_stl::Game_Delete(self, 0xc8);
    return self;
}
REIMPL_REPLACE(0x1405e9080, ActionClass_Delete);
void* AttackActionClass_Delete(void* self, std::uint32_t flags) {
    auto* object = static_cast<Attack_Action_Layout*>(self);
    object->Target_Id = -1;
    object->Target_Mask = 0xffff;
    engine::modes::Install_Action_Table(self,engine::modes::Action_Kind::Attack);
    object->Name.Size = 0;
    object->Weight = 1.0f;
    object->Weight_Flags = 0;
    object->Scale = 1.0f;
    (object->Name.Capacity >= 16 ? object->Name.Pointer : object->Name.Buffer)[0] = 0;
    object->Enabled = 1;
    object->State = 0;
    object->Invalid_Ids = ~std::uint64_t{0};
    object->Sound.~SFXEventReferenceClass();
    game_stl::Tidy(&object->Name);
    Release_Owned_Pointer_Base(&object->Owned_Object);
    Destroy_Action_KM(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x130);
    return self;
}
REIMPL_REPLACE(0x14071e900, AttackActionClass_Delete);
std::uint32_t AutoResolveClass_Begin(void* self) {
    auto* object = static_cast<Auto_Resolve_Layout*>(self);
    if (object->Active) return 0x80670003u;
    object->Active = 1;
    object->Flag_3d = 1; object->Flag_3e = 0;
    object->Ids_10 = ~std::uint64_t{0}; object->Ids_18 = ~std::uint64_t{0};
    object->State_20 = 0; object->State_28 = 0; object->State_30 = 0;
    object->Id_40 = -1; object->State_48 = 0; object->Flag_0a = 0; object->Id_34 = -1;
    Reset_Owner_Handles(&object->Participants[0]);
    Reset_Owner_Handles(&object->Participants[1]);
    object->Id_50 = -1; object->State_58 = 0;
    object->Frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    object->Flag_3c = 0;
    const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(object->Result_Index) + 1);
    object->Result_Index = next % 8;
    object->Results[object->Result_Index].Count = 0;
    auto& result = object->Results[object->Result_Index];
    result.Last = result.First;
    return 0;
}
REIMPL_REPLACE(0x14060d040, AutoResolveClass_Begin);
std::uint8_t BountyOnFactionAbilityClass_Remove(void* self, void* target, void* other) {
    auto* object = static_cast<Bounty_Object_Layout*>(target);
    if (!object || !object->Behavior || other) return false;
    auto* ability = static_cast<Bounty_Ability_Layout*>(self);
    const std::int32_t player = object->Player;
    std::uint8_t result = 0;
    if (ability->All_Related == 1) {
        auto* players = ::players::Primary_Field<Player_Table_Layout>();
        for (std::int32_t i = 0; i < Player_Count(players); ++i) {
            auto* entry = static_cast<Bounty_Player_Layout*>(collision::Find_Owner_By_Index(players, i));
            if (entry && Flag_Table_Is_Clear(entry, player)) result |= Remove_Bounty_Faction_Modifiers_CX(self, target, entry->Id);
        }
    } else result = Remove_Bounty_Faction_Modifiers_CX(self, target, player);
    return result;
}
REIMPL_REPLACE(0x1406f1fb0, BountyOnFactionAbilityClass_Remove);
} // namespace leaf
