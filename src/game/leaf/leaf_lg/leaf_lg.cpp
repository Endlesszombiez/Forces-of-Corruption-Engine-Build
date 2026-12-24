#include "game/ability/leech_shields_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/float_quantizer.hpp"
// Virtual methods for the RTTI classes in ASSIGNMENT.txt. Method names are
// descriptive (original method names unknown); layouts follow the disassembly.
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/events/event.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <intrin.h>

namespace {
#define FIELD_CHECK(type, member, offset) static_assert(offsetof(type, member) == offset)
// InvasionBlockStatus: slot 14 writes the identity base and two byte flags.
struct InvasionStatus {
    std::uint8_t Base[0x30];
    std::uint8_t Identity[0x10];
    std::uint8_t Flag40;
    std::uint8_t Flag41;
};
FIELD_CHECK(InvasionStatus, Identity, 0x30);
FIELD_CHECK(InvasionStatus, Flag40, 0x40);
FIELD_CHECK(InvasionStatus, Flag41, 0x41);
// LandMovementBlockStatus: widths and micro-chunk order from slot 14.
struct MovementStatus {
    std::uint8_t Base[0x30];
    std::uint8_t Identity[0x10];
    std::uint8_t Flag40;
    std::uint8_t Pad41[7];
    void* Object48;
    std::uint32_t Value50;
    std::uint8_t Flag54, Flag55, Flag56, Pad57;
    void* List58;
    void* List60;
    float Position[3];
    std::uint8_t Pad74[4];
    void* Object78;
    void* Object80;
    std::uint32_t Value88;
};
FIELD_CHECK(MovementStatus, Identity, 0x30);
FIELD_CHECK(MovementStatus, Flag40, 0x40);
FIELD_CHECK(MovementStatus, Object48, 0x48);
FIELD_CHECK(MovementStatus, Value50, 0x50);
FIELD_CHECK(MovementStatus, Flag54, 0x54);
FIELD_CHECK(MovementStatus, Flag55, 0x55);
FIELD_CHECK(MovementStatus, Flag56, 0x56);
FIELD_CHECK(MovementStatus, List58, 0x58);
FIELD_CHECK(MovementStatus, List60, 0x60);
FIELD_CHECK(MovementStatus, Position, 0x68);
FIELD_CHECK(MovementStatus, Object78, 0x78);
FIELD_CHECK(MovementStatus, Object80, 0x80);
FIELD_CHECK(MovementStatus, Value88, 0x88);
struct PathNode { std::uint8_t Pad[0x30]; float Position[3]; };
FIELD_CHECK(PathNode, Position, 0x30);
struct PathEntry { PathNode* Node; std::uint32_t Weight; std::uint32_t Pad; };
FIELD_CHECK(PathEntry, Node, 0);
FIELD_CHECK(PathEntry, Weight, 8);
static_assert(sizeof(PathEntry) == 0x10);
struct PathFinder { void* Vtable; PathEntry* Entries; };
FIELD_CHECK(PathFinder, Entries, 8);
struct LandMode { std::uint8_t Pad[0x3a0]; void** First; void** Last; };
FIELD_CHECK(LandMode, First, 0x3a0);
FIELD_CHECK(LandMode, Last, 0x3a8);
struct LaserAbility { std::uint8_t Pad[0x178]; float Duration; };
FIELD_CHECK(LaserAbility, Duration, 0x178);
struct DefenseState { std::uint8_t Pad[0x318]; std::int32_t Frames; std::uint32_t Elapsed; };
FIELD_CHECK(DefenseState, Frames, 0x318);
FIELD_CHECK(DefenseState, Elapsed, 0x31c);
struct DefenseObject { std::uint8_t Pad[0x100]; DefenseState* State; };
FIELD_CHECK(DefenseObject, State, 0x100);
// LeechShieldsAbilityClass (RTTI 1408cc740/1408cc848), destructor members.
struct LeechAbility {
    void* Vtable; void* SecondaryVtable;
    std::uint8_t Pad10[0x17c];
    float Color[3];
    std::uint8_t Pad198[8];
    game_stl::String FirstName;
    std::uint8_t Pad1c0[8];
    game_stl::String SecondName;
    game_stl::String ThirdName;
    void* Owned;
};
FIELD_CHECK(LeechAbility, SecondaryVtable, 8);
FIELD_CHECK(LeechAbility, Color, 0x18c);
FIELD_CHECK(LeechAbility, FirstName, 0x1a0);
FIELD_CHECK(LeechAbility, SecondName, 0x1c8);
FIELD_CHECK(LeechAbility, ThirdName, 0x1e8);
FIELD_CHECK(LeechAbility, Owned, 0x208);
struct Line { std::uint8_t Pad[0xcc]; float Start[3]; float End[3]; };
FIELD_CHECK(Line, Start, 0xcc);
FIELD_CHECK(Line, End, 0xd8);
struct LuaExternal {
    std::uint8_t Base[0x28]; std::uint8_t Identity[0x10];
    void* Function; void* Owner; std::uint8_t Pad48[8]; std::uint8_t Serializable;
};
FIELD_CHECK(LuaExternal, Identity, 0x28);
FIELD_CHECK(LuaExternal, Function, 0x38);
FIELD_CHECK(LuaExternal, Owner, 0x40);
FIELD_CHECK(LuaExternal, Serializable, 0x50);
struct LuaScript { std::uint8_t Base[0x28]; std::uint8_t Identity[0x10]; void* Script; };
FIELD_CHECK(LuaScript, Identity, 0x28);
FIELD_CHECK(LuaScript, Script, 0x38);
struct FOWCells { std::uint8_t Base[0x28]; game_stl::Vector<std::uint32_t> Cells; std::uint32_t Value; };
FIELD_CHECK(FOWCells, Cells, 0x28);
FIELD_CHECK(FOWCells, Value, 0x40);
struct LuaUser { void* Vtable; std::uint8_t Pad08[8]; std::uint8_t* Members; };
FIELD_CHECK(LuaUser, Members, 0x10);
struct LuaStringValue { void* Vtable; std::uint8_t Pad08[8]; game_stl::String Value; };
FIELD_CHECK(LuaStringValue, Value, 0x10);
struct MarkupStatus {
    std::uint8_t Base[0x30]; std::uint8_t Identity[0x10];
    std::uint32_t Value; std::uint8_t Pad44[4]; game_stl::Vector<void*> Objects;
};
FIELD_CHECK(MarkupStatus, Identity, 0x30);
FIELD_CHECK(MarkupStatus, Value, 0x40);
FIELD_CHECK(MarkupStatus, Objects, 0x48);
// MoveActionClass contains unaligned qwords; packing matches its reset stores.
#pragma pack(push, 1)
struct MoveAction {
    std::uint8_t Base[0xc8]; std::uint64_t Target; std::uint32_t Index;
    std::uint64_t Flags; std::uint64_t State; std::uint32_t Mode;
    std::uint16_t FlagsE8; std::uint16_t PadEA; std::uint64_t Pending;
};
#pragma pack(pop)
FIELD_CHECK(MoveAction, Target, 0xc8);
FIELD_CHECK(MoveAction, Index, 0xd0);
FIELD_CHECK(MoveAction, Flags, 0xd4);
FIELD_CHECK(MoveAction, State, 0xdc);
FIELD_CHECK(MoveAction, Mode, 0xe4);
FIELD_CHECK(MoveAction, FlagsE8, 0xe8);
FIELD_CHECK(MoveAction, Pending, 0xec);
struct FacingEvent {
    std::uint8_t Base[0x48]; float Position[3]; float Facing;
    std::uint32_t Mode; std::uint32_t Objects[127]; std::int32_t Count;
};
FIELD_CHECK(FacingEvent, Position, 0x48);
FIELD_CHECK(FacingEvent, Facing, 0x54);
FIELD_CHECK(FacingEvent, Mode, 0x58);
FIELD_CHECK(FacingEvent, Objects, 0x5c);
FIELD_CHECK(FacingEvent, Count, 0x258);
#undef FIELD_CHECK

std::uint8_t Write_Micro(ChunkWriterClass* writer, std::uint8_t id, const void* data, std::int32_t size) {
    std::uint8_t result = writer->Begin_Micro_Chunk(id);
    result &= static_cast<std::uint8_t>(writer->Write(data, size, nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return result;
}
std::uint8_t Write_Identity(ChunkWriterClass* writer, std::uint8_t id, void* identity) {
    const auto result = Write_Micro(writer, id, &identity, 8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    return result;
}
void* Delete_Lua_User(void* object, std::uint32_t flags, std::uint64_t size) {
    return engine::lua::Destroy_User_Value(object,flags,size);
}
}

namespace leaf {
std::uint32_t InvasionBlockStatus_Load(void* object, void* context, void* input) {
    auto* self = static_cast<InvasionStatus*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 0) result &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader)));
        else if (id == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: reader->Read(&self->Flag40, 1, nullptr); break;
                case 3: reader->Read(&self->Flag41, 1, nullptr); break;
                case 4: {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self ? self->Identity : nullptr));
                    break;
                }
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140511ad0, leaf::InvasionBlockStatus_Load);

std::uint8_t InvasionBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<InvasionStatus*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    result &= static_cast<std::uint8_t>(Write_Chunk_With_Callback(self, context, writer));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 2, &self->Flag40, 1));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 3, &self->Flag41, 1));
    result &= static_cast<std::uint8_t>(Write_Identity(writer, 4, self ? self->Identity : nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x140511d90, leaf::InvasionBlockStatus_Save);

std::uint32_t LandExecutionPathFinderClass_Edge_Cost(void* object, std::int32_t from, std::int32_t to) {
    auto* self = static_cast<PathFinder*>(object);
    auto* first = self->Entries[from].Node;
    auto* second = self->Entries[to].Node;
    if ((Lookup_Key_Mask_KM(second, reinterpret_cast<std::uint64_t>(first), 0xffffffff) & 0xff) == 0)
        return (std::uint32_t{0xffffffffu});
    const float x = second->Position[0] - first->Position[0];
    const float y = second->Position[1] - first->Position[1];
    const float z = second->Position[2] - first->Position[2];
    const float distance = foundation::Square_Root((x*x + y*y) + z*z);
    const auto quantized = static_cast<std::uint16_t>(_mm_cvttss_si64(_mm_set_ss(distance / (0x1.4p+3f))));
    auto weight = self->Entries[to].Weight;
    return ((weight ? weight : 1u) << 16) + quantized;
}
REIMPL_REPLACE(0x140694010, leaf::LandExecutionPathFinderClass_Edge_Cost);

void* LandModeClass_Find_Path_Node(void* object, std::uint32_t low, std::uint32_t high) {
    auto* self = static_cast<LandMode*>(object);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->Last - self->First); ++i) {
        void* node = self->First[i];
        if (Map_Contains_Composed_U32_Key_Entry(node, low, high)) return node;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1403b7c10, leaf::LandModeClass_Find_Path_Node);

std::uint8_t LandMovementBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<MovementStatus*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    result &= static_cast<std::uint8_t>(Write_Chunk_With_Callback(self, context, writer));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 3, &self->Flag40, 1));
    result &= static_cast<std::uint8_t>(Write_Identity(writer, 5, self ? self->Identity : nullptr));
    if (self->Object48) result &= static_cast<std::uint8_t>(Write_Micro(writer, 4, &self->Object48, 8));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 6, &self->Value50, 4));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 2, &self->Flag55, 1));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 7, &self->Flag56, 1));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 8, &self->Value88, 4));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 9, &self->Flag54, 1));
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(10));
    result &= static_cast<std::uint8_t>(writer->Write(&self->Position[0], 4, nullptr));
    result &= static_cast<std::uint8_t>(writer->Write(&self->Position[1], 4, nullptr));
    result &= static_cast<std::uint8_t>(writer->Write(&self->Position[2], 4, nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    if (self->Object78) result &= static_cast<std::uint8_t>(Write_Micro(writer, 11, &self->Object78, 8));
    if (self->Object80) result &= static_cast<std::uint8_t>(Write_Micro(writer, 12, &self->Object80, 8));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(13));
    result &= static_cast<std::uint8_t>(Save_Intrusive_Object_List_CR(writer, self->List60, nullptr, 0));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(14));
    result &= static_cast<std::uint8_t>(Save_Intrusive_Object_List_CR(writer, self->List58, nullptr, 0));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x14073d340, leaf::LandMovementBlockStatus_Save);

bool LaserDefenseAbilityClass_Activate(void* ability, void* object) {
    auto* target = static_cast<DefenseObject*>(object);
    if (!target || !target->State) return false;
    auto* state = target->State;
    Set_Interface_46_Value(static_cast<GameObjectClass*>(object), 0x38);
    const float frames = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * static_cast<LaserAbility*>(ability)->Duration;
    state->Elapsed = 0;
    state->Frames = _mm_cvttss_si32(_mm_set_ss(frames));
    return true;
}
REIMPL_REPLACE(0x1407161b0, leaf::LaserDefenseAbilityClass_Activate);

void* LeechShieldsAbilityClass_Delete(void* object, std::uint32_t flags) {
    auto* self = static_cast<LeechAbility*>(object);
    engine::abilities::Install_Leech_Shields_Table(self);
    Release_Owned_Pointer_Base(&self->Owned);
    game_stl::Tidy(&self->ThirdName);
    game_stl::Tidy(&self->SecondName);
    game_stl::Tidy(&self->FirstName);
    tiny::Do_Nothing(); // 0x1401f9440, Color3 destructor at +0x18c.
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x218);
    return self;
}
REIMPL_REPLACE(0x140717610, leaf::LeechShieldsAbilityClass_Delete);

float LineSubClass_Get_Bounds(void* object, float* bounds) {
    auto* self = static_cast<Line*>(object);
    const float half = (0.5f);
    float x = self->Start[0] + self->End[0];
    bounds[0] = x;
    float y = self->End[1] + self->Start[1];
    bounds[1] = y;
    float z = self->End[2] + self->Start[2];
    bounds[0] = x * half;
    bounds[1] = y * half;
    bounds[2] = z * half;
    bounds[3] = self->End[0] - self->Start[0];
    y = self->End[1] - self->Start[1];
    bounds[4] = y;
    bounds[5] = self->End[2] - self->Start[2];
    z = bounds[5];
    bounds[3] = std::fabs(bounds[3]);
    bounds[4] = std::fabs(y);
    bounds[5] = std::fabs(z);
    bounds[3] *= half;
    bounds[4] *= half;
    bounds[5] *= half;
    return bounds[5]; // xmm0 holds the last half-extent at ret.
}
REIMPL_REPLACE(0x14037f5d0, leaf::LineSubClass_Get_Bounds);

std::uint8_t LuaExternalFunction_Save(void* object, void*, void* output) {
    auto* self = static_cast<LuaExternal*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    if (!self->Serializable) return 0;
    std::uint8_t result = 1;
    if (self->Function) result &= static_cast<std::uint8_t>(Write_Micro(writer, 0, &self->Function, 8));
    if (self->Owner) result &= static_cast<std::uint8_t>(Write_Micro(writer, 1, &self->Owner, 8));
    result &= static_cast<std::uint8_t>(Write_Identity(writer, 2, self->Identity));
    return result;
}
REIMPL_REPLACE(0x140259b00, leaf::LuaExternalFunction_Save);

std::uint8_t LuaFOWCellsClass_Save(void* object, void*, void* output) {
    auto* self = static_cast<FOWCells*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 2, &self->Value, 4));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    const auto count = static_cast<std::uint32_t>(self->Cells.Last - self->Cells.First);
    std::uint8_t cells = writer->Begin_Chunk(1);
    for (std::uint64_t i = 0; i < count; ++i) cells &= static_cast<std::uint8_t>(Write_Micro(writer, 3, &self->Cells.First[i], 4));
    cells &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result & cells;
}
REIMPL_REPLACE(0x1406a5bf0, leaf::LuaFOWCellsClass_Save);

void* LuaMemberFunctionWrapper_LuaUserVar_Delete(void* self, std::uint32_t flags) { return Delete_Lua_User(self, flags, 0x40); }
REIMPL_REPLACE(0x14024a120, leaf::LuaMemberFunctionWrapper_LuaUserVar_Delete);
void* LuaUserVar_Delete(void* self, std::uint32_t flags) { return Delete_Lua_User(self, flags, 0x28); }
REIMPL_REPLACE(0x14024a1e0, leaf::LuaUserVar_Delete);

std::uint8_t LuaScriptWrapper_Save(void* object, void*, void* output) {
    auto* self = static_cast<LuaScript*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = Write_Identity(writer, 1, self ? self->Identity : nullptr);
    if (self->Script) result &= static_cast<std::uint8_t>(Write_Micro(writer, 0, &self->Script, 8));
    return result;
}
REIMPL_REPLACE(0x140258b00, leaf::LuaScriptWrapper_Save);

void* LuaValue_String_Delete(void* object, std::uint32_t flags) {
    return engine::lua::Delete_String_Value(object,flags);
}
REIMPL_REPLACE(0x140242b90, leaf::LuaValue_String_Delete);

std::uint8_t MarkupBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<MarkupStatus*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    Write_Chunk_With_Callback(self, context, writer); // Native intentionally ignores this result.
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
    result &= static_cast<std::uint8_t>(Write_Identity(writer, 5, self ? self->Identity : nullptr));
    result &= static_cast<std::uint8_t>(Write_Micro(writer, 4, &self->Value, 4));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    const auto count = static_cast<std::uint32_t>(self->Objects.Last - self->Objects.First);
    std::uint8_t entries = writer->Begin_Chunk(2);
    for (std::uint64_t i = 0; i < count; ++i) {
        if (self->Objects.First[i]) tiny::Do_Nothing(); // 0x1401fed10 (0, 0, object).
        entries &= static_cast<std::uint8_t>(Write_Micro(writer, 3, &self->Objects.First[i], 8));
    }
    entries &= static_cast<std::uint8_t>(writer->End_Chunk());
    entries &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result & entries;
}
REIMPL_REPLACE(0x14069d8d0, leaf::MarkupBlockStatus_Save);


void* MoveActionClass_Delete(void* object, std::uint32_t flags) {
    auto* self = static_cast<MoveAction*>(object);
    self->Index = 0xffffffff;
    engine::modes::Install_Action_Table(self,engine::modes::Action_Kind::Move);
    self->Flags = 0xffff;
    self->Target = 0;
    self->State = 0;
    self->FlagsE8 = 0;
    self->Pending = 0;
    self->Mode = 0x1000000;
    Destroy_Action_KM(self);
    if (flags & 1) game_stl::Game_Delete(self, 0xf8);
    return self;
}
REIMPL_REPLACE(0x1405e9bb0, leaf::MoveActionClass_Delete);

std::uint8_t MoveToPositionFacingEventClass_Unpack(void* object, void* input) {
    if (!input) return 0;
    auto* self = static_cast<FacingEvent*>(object);
    auto* stream = static_cast<BitStreamClass*>(input);
    std::uint8_t result = static_cast<ScheduledEventClass*>(object)->ScheduledEventClass::Unpack(stream);
    if (!result) return result;
    std::uint32_t bits = static_cast<std::uint32_t>(net::Event_Quantizers()[1].Bits);
    bits += static_cast<std::uint32_t>(net::Event_Quantizers()[2].Bits);
    bits += static_cast<std::uint32_t>(net::Event_Quantizers()[3].Bits);
    bits += static_cast<std::uint32_t>(net::Event_Quantizers()[6].Bits) + 0x28u;
    if (!stream->Can_Read_Bits(static_cast<std::int32_t>(bits))) return 0;
    self->Position[0] = Read_Quantized_Field(stream, 1);
    self->Position[1] = Read_Quantized_Field(stream, 2);
    self->Position[2] = Read_Quantized_Field(stream, 3);
    self->Facing = Read_Quantized_Field(stream, 6);
    self->Mode = stream->Read_Bits(8);
    self->Count = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (self->Count > 0) {
        if (!stream->Can_Read_Bits(static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Count) << 5))) return 0;
        for (std::int32_t i = 0; i < self->Count; ++i) self->Objects[i] = stream->Read_Bits(32);
    }
    return result;
}
REIMPL_REPLACE(0x1403ade20, leaf::MoveToPositionFacingEventClass_Unpack);

std::uint8_t MoveToPositionFacingEventClass_Pack(void* object, void* output) {
    if (!output) return 0;
    auto* self = static_cast<FacingEvent*>(object);
    auto* stream = static_cast<BitStreamClass*>(output);
    std::uint8_t result = static_cast<ScheduledEventClass*>(object)->ScheduledEventClass::Pack(stream);
    result &= static_cast<std::uint8_t>(Write_Quantized_Field(stream, self->Position[0], 1));
    result &= static_cast<std::uint8_t>(Write_Quantized_Field(stream, self->Position[1], 2));
    result &= static_cast<std::uint8_t>(Write_Quantized_Field(stream, self->Position[2], 3));
    result &= static_cast<std::uint8_t>(Write_Quantized_Field(stream, self->Facing, 6));
    result &= static_cast<std::uint8_t>(stream->Write_Bits(self->Mode, 8));
    result &= static_cast<std::uint8_t>(stream->Write_Bits(static_cast<std::uint32_t>(self->Count), 32));
    if (result) {
        for (std::int32_t i = 0; i < self->Count; ++i) {
            result &= static_cast<std::uint8_t>(stream->Write_Bits(self->Objects[i], 32));
            if (!result) break;
        }
    }
    return result;
}
REIMPL_REPLACE(0x1403adf70, leaf::MoveToPositionFacingEventClass_Pack);
}
