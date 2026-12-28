#include "game/ui/gameplay_options.hpp"
#include "game/render/scene2d.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/lua/script/user_factories.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/config/perception.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_identity.hpp"
#include "game/platform/steam_context.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/scanning.hpp"
#include "game/render/model_access.hpp"
// Original names unknown except RTTI names recorded below. Layout evidence is
// the field accesses in each registered function's original disassembly.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U = std::uintptr_t;
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}
struct Descriptor { void* Tag; Descriptor* Base; };
static_assert(offsetof(Descriptor, Base) == 8);
bool Is_Model(Descriptor* descriptor) {
    for (; descriptor; descriptor = descriptor->Base)
        if (descriptor == engine::graphics::Hierarchy_Type<Descriptor>()) return true;
    return false;
}
struct SteamContext {
    void* Client; void* User; void* Friends; void* Utils; void* Matchmaking;
    void* UserStats; void* Apps; void* MatchmakingServers; void* Networking;
    void* RemoteStorage; void* Screenshots; void* HTTP; void* UnifiedMessages;
    void* Controller; void* UGC;
};
static_assert(offsetof(SteamContext, User) == 8);
static_assert(offsetof(SteamContext, Friends) == 0x10);
static_assert(offsetof(SteamContext, Utils) == 0x18);
static_assert(offsetof(SteamContext, Matchmaking) == 0x20);
static_assert(offsetof(SteamContext, Apps) == 0x30);
static_assert(offsetof(SteamContext, Networking) == 0x40);
static_assert(offsetof(SteamContext, UGC) == 0x70);
SteamContext* Steam() {
    return engine::steam::Context_Call<SteamContext* (*)(void*)>();
}
struct SteamId { std::uint32_t Account; std::uint32_t Attributes; };
static_assert(sizeof(SteamId) == 8);
static_assert(offsetof(SteamId, Account) == 0);
static_assert(offsetof(SteamId, Attributes) == 4);
struct SocketState { std::uint8_t Pad[0x28]; std::int32_t Channel; std::uint32_t Unused; std::int32_t Error; };
static_assert(offsetof(SocketState, Channel) == 0x28);
static_assert(offsetof(SocketState, Error) == 0x30);
struct CallResult { std::uint8_t Header[0x10]; std::uint64_t Handle; void* Owner; void* Callback; };
static_assert(offsetof(CallResult, Handle) == 0x10);
static_assert(offsetof(CallResult, Owner) == 0x18);
static_assert(offsetof(CallResult, Callback) == 0x20);
struct SteamOwner {
    std::uint8_t Pad[0x110]; CallResult LobbyResult; CallResult UGCResult;
    std::uint8_t Pad160[0xf4]; std::int32_t State;
};
static_assert(offsetof(SteamOwner, LobbyResult) == 0x110);
static_assert(offsetof(SteamOwner, UGCResult) == 0x138);
static_assert(offsetof(SteamOwner, State) == 0x254);
void Register_Result(CallResult* result, void* owner, std::uint64_t handle, U callback) {
    if (result->Handle)
        engine::steam::Callbacks().Unregister_Result(result, result->Handle);
    result->Handle = handle;
    result->Callback = reimpl::at<void>(callback);
    result->Owner = owner;
    engine::steam::Callbacks().Register_Result(result, handle);
}
struct AnimationOwner { std::uint8_t Pad[0x48]; void* Model; std::uint8_t Pad50[0x68]; std::uint8_t States[3][0x30]; };
static_assert(offsetof(AnimationOwner, Model) == 0x48);
static_assert(offsetof(AnimationOwner, States) == 0xb8);
struct PairOwner { std::uint8_t Pad[0x60]; void* First; void* Second; void* Third; void* Raster; void* Extra; void* Header; std::uint8_t Pad90[8]; void* Pending; std::uint8_t Detached; std::uint8_t PadA1[3]; std::uint32_t State; };
static_assert(offsetof(PairOwner, First) == 0x60);
static_assert(offsetof(PairOwner, Second) == 0x68);
static_assert(offsetof(PairOwner, Third) == 0x70);
static_assert(offsetof(PairOwner, Raster) == 0x78);
static_assert(offsetof(PairOwner, Extra) == 0x80);
static_assert(offsetof(PairOwner, Header) == 0x88);
static_assert(offsetof(PairOwner, Pending) == 0x98);
static_assert(offsetof(PairOwner, Detached) == 0xa0);
static_assert(offsetof(PairOwner, State) == 0xa4);
struct PairRecord { void* First; void* Second; void* Owner; };
static_assert(sizeof(PairRecord) == 0x18);
struct EnabledOwner { std::uint8_t Pad[0x34]; std::uint8_t Enabled; };
static_assert(offsetof(EnabledOwner, Enabled) == 0x34);
struct ModelOwner { void** Vtable; std::uint8_t Pad[0xb0]; void* Model; };
static_assert(offsetof(ModelOwner, Model) == 0xb8);
struct Evaluator { std::uint8_t Pad[0x98]; void* Object; };
static_assert(offsetof(Evaluator, Object) == 0x98);
struct TypedObject { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(TypedObject, Type) == 0x298);
struct EntryOwner { std::uint8_t Pad[0x18]; void* Entries; std::uint8_t Pad20[0x20]; std::uint8_t Map[0x40]; };
static_assert(offsetof(EntryOwner, Entries) == 0x18);
static_assert(offsetof(EntryOwner, Map) == 0x40);
struct IdObject { std::uint8_t Pad[0x4c]; std::uint32_t Id; };
static_assert(offsetof(IdObject, Id) == 0x4c);
struct MapNodeValue { std::uint8_t Pad[0x28]; std::uint32_t Value; };
static_assert(offsetof(MapNodeValue, Value) == 0x28);
struct RegistryNode { void* Next; void* Previous; std::uint64_t Key; void* Value; };
static_assert(offsetof(RegistryNode, Value) == 0x18);
struct Registry { std::uint8_t Flag; std::uint8_t Pad[3]; float MaxLoad; game_stl::List List; game_stl::Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t BucketCount; };
static_assert(offsetof(Registry, Flag) == 0);
static_assert(offsetof(Registry, MaxLoad) == 4);
static_assert(offsetof(Registry, List) == 8);
static_assert(offsetof(Registry, Buckets) == 0x18);
static_assert(offsetof(Registry, Mask) == 0x30);
static_assert(offsetof(Registry, BucketCount) == 0x38);
static_assert(sizeof(Registry) == 0x40);
// RTTI: DifficultyAdjustmentManagerClass; its base hash manager starts at +8.
struct DifficultyManager { void** Vtable; Registry Records; game_stl::String Name; void* Current; };
static_assert(offsetof(DifficultyManager, Records) == 8);
static_assert(offsetof(DifficultyManager, Name) == 0x48);
static_assert(offsetof(DifficultyManager, Current) == 0x68);
struct CopyRecord { game_stl::WString Name; float First[4]; float Second[4]; std::uint32_t Flags; std::uint32_t Pad; void* Owned; };
static_assert(sizeof(CopyRecord) == 0x50);
static_assert(offsetof(CopyRecord, First) == 0x20);
static_assert(offsetof(CopyRecord, Second) == 0x30);
static_assert(offsetof(CopyRecord, Flags) == 0x40);
static_assert(offsetof(CopyRecord, Owned) == 0x48);
struct SignalSource { std::uint8_t Pad[0x30]; std::uint8_t Listener; };
static_assert(offsetof(SignalSource, Listener) == 0x30);
struct SignalTarget { std::uint8_t Pad[0x38]; std::uint8_t Generator; };
static_assert(offsetof(SignalTarget, Generator) == 0x38);
struct TreeSettings { std::uint8_t Tree[11][0x20]; };
static_assert(sizeof(TreeSettings) == 0x160);
static_assert(offsetof(TreeSettings, Tree) == 0);
struct TypeStats { std::uint8_t Pad[0xdcc]; float Speed; float OtherSpeed; };
static_assert(offsetof(TypeStats, Speed) == 0xdcc);
static_assert(offsetof(TypeStats, OtherSpeed) == 0xdd0);
struct PlayerObject { std::uint8_t Pad[0x58]; std::uint32_t PlayerId; };
static_assert(offsetof(PlayerObject, PlayerId) == 0x58);
struct Player { std::uint8_t Pad[0x360]; void* Adjustment; };
static_assert(offsetof(Player, Adjustment) == 0x360);
struct Adjustment { std::uint8_t Pad[0x50]; float SpeedScale; };
static_assert(offsetof(Adjustment, SpeedScale) == 0x50);
struct Context { Registry Aliases; std::uint8_t Pad40[0x10]; void* Object; };
static_assert(sizeof(Context) == 0x58);
static_assert(offsetof(Context, Object) == 0x50);
struct Plan { std::uint8_t Pad[0x68]; void* Negative; void* Positive; };
static_assert(offsetof(Plan, Negative) == 0x68);
static_assert(offsetof(Plan, Positive) == 0x70);
struct AIObject { std::uint8_t Pad[0x28]; void* Holder; std::uint8_t Pad30[8]; std::uint64_t Allocator; };
static_assert(offsetof(AIObject, Holder) == 0x28);
static_assert(offsetof(AIObject, Allocator) == 0x38);
struct ObjectHolder { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(ObjectHolder, Object) == 0x28);
struct PlayerId478 { std::uint8_t Pad[0x478]; std::int32_t Id; };
static_assert(offsetof(PlayerId478, Id) == 0x478);
struct BoundsObject { void** Vtable; std::uint8_t Pad8[8]; std::uint8_t Interior[0x10]; void** BoundsVtable; std::uint8_t Pad28[0xc]; std::uint32_t Mask; };
static_assert(offsetof(BoundsObject, Interior) == 0x10);
static_assert(offsetof(BoundsObject, BoundsVtable) == 0x20);
static_assert(offsetof(BoundsObject, Mask) == 0x34);
struct BoundsNode { std::uint64_t Unused; BoundsNode* Next; std::uint64_t Unknown; void* Interior; };
static_assert(offsetof(BoundsNode, Next) == 8);
static_assert(offsetof(BoundsNode, Interior) == 0x18);
struct BoundsList { std::uint64_t Unused; BoundsNode Sentinel; };
static_assert(offsetof(BoundsList, Sentinel) == 8);
struct MaskOwner { std::uint8_t Pad[0x1c]; std::uint32_t Mask; };
static_assert(offsetof(MaskOwner, Mask) == 0x1c);
}

namespace leaf {
bool Initialize_Steam_Identity_RJ() {
    return engine::steam::Initialize_Identity_API();
}
REIMPL_REPLACE(0x14006a050, Initialize_Steam_Identity_RJ);

bool Send_Steam_Packet_RJ(void* self, void* data, std::uint64_t size, std::uint64_t* sent, const std::uint64_t* id) {
    return static_cast<engine::steam::Steam_Socket*>(self)->Send(data,size,sent,id);
}
REIMPL_REPLACE(0x14006c010, Send_Steam_Packet_RJ);

bool Read_Lobby_Double_RJ(void*, std::uint64_t lobby, const void* key, double* output) {
    void* matchmaking = Steam()->Matchmaking;
    const char* text = static_cast<const game_stl::String*>(key)->c_str();
    // signature from call site 0x14006da0c: RCX=interface, RDX=lobby,
    // R8=string, RAX=char pointer. Slot 19.
    const char* value = Slot<const char* (*)(void*, std::uint64_t, const char*)>(matchmaking, 19)(matchmaking, lobby, text);
    if (!value) return false;
    double number = 0;
    if (foundation::scanning::Narrow_Secure(value, "%lf", &number) != 1) return false;
    *output = number; return true;
}
REIMPL_REPLACE(0x14006d9d0, Read_Lobby_Double_RJ);

bool Request_Lobby_List_RJ(void* self, std::uint64_t lobby) {
    auto* owner = static_cast<SteamOwner*>(self);
    if (owner->State != 1) return false;
    void* matchmaking = Steam()->Matchmaking;
    // signature from call site 0x140078745: RCX=interface, RDX=lobby, RAX=handle; slot 14.
    const auto handle = Slot<std::uint64_t (*)(void*, std::uint64_t)>(matchmaking, 14)(matchmaking, lobby);
    if (!handle) return false;
    Register_Result(&owner->LobbyResult, self, handle, 0x140072bf0);
    owner->State = 5; return true;
}
REIMPL_REPLACE(0x140078710, Request_Lobby_List_RJ);

// Entry body and registration moved to game/platform native module.

void Reset_Model_Animation_RJ(void* self) {
    auto* owner = static_cast<AnimationOwner*>(self);
    for (auto& state : owner->States) Reset_Animation_State_RB(state);
    if (!owner->Model) return;
    // signature from call site 0x14026410c: RCX=model, RAX=descriptor chain; slot 4.
    if (Is_Model(Slot<Descriptor* (*)(void*)>(owner->Model, 4)(owner->Model)))
        Set_Model_Animation_PF(owner->Model, nullptr, 0.0f);
}
REIMPL_REPLACE(0x1402640d0, Reset_Model_Animation_RJ);

std::uint32_t Read_Chunk_Sequence_RJ(void* self, void* context, void* input) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0)
            result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self, context, input));
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140699010, Read_Chunk_Sequence_RJ);

std::uintptr_t Queue_Hero_Pair_RJ(void* self) {
    auto* owner = static_cast<PairOwner*>(self);
    void* first = owner->First;
    if (!first || !owner->Second) return 0;
    // signature from call sites 0x14056ced8/0x14056cee9: RCX=first; slot 0.
    Slot<void (*)(void*)>(first, 0)(first);
    PairRecord record; record.First = first;
    void* second = owner->Second;
    Slot<void (*)(void*)>(first, 0)(first);
    record.Second = second; record.Owner = self;
    std::uint8_t iterator[0x10]; // rsp+20..30 in the original frame.
    Insert_Pair_Qword_NG(&engine::lua::Game_Object_Wrapper_Cache(), iterator, &record);
    // signature from call sites 0x14056cf1d/0x14056cf26: RCX only; release slot 1.
    // Rule 5: the final call's RAX is forwarded even if the implementation
    // returns residual RAX. Callback registered by 0x14057c8d0 at 0x14057cbbc.
    if (record.First) Slot<void (*)(void*)>(record.First, 1)(record.First);
    return Slot<std::uintptr_t (*)(void*)>(first, 1)(first);
}
REIMPL_REPLACE(0x14056ceb0, Queue_Hero_Pair_RJ);

void* Construct_Difficulty_Manager_RJ(void* self, const void* name) { return engine::ai::Construct_Difficulty_Registry(self,reinterpret_cast<std::uint64_t>(name)); }
REIMPL_REPLACE(0x140484b90, Construct_Difficulty_Manager_RJ);

bool Test_Model_Target_RJ(void* self, const std::uint64_t* target, void* candidate) {
    if (!static_cast<EnabledOwner*>(self)->Enabled || !candidate) return false;
    // signature from call site 0x14048a941: RCX=candidate, untouched RDX=target/R8=candidate; slot 4.
    auto* descriptor = Slot<Descriptor* (*)(void*, const void*, void*)>(candidate, 4)(candidate, target, candidate);
    if (!Is_Model(descriptor)) return false;
    void* model = static_cast<ModelOwner*>(candidate)->Model;
    if (!model) return false;
    // signature from call site 0x14048a97a: RCX=model, RAX=object; slot 10.
    void* object = Slot<void* (*)(void*)>(model, 10)(model);
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!mode || !object) return false;
    // signature from call site 0x14048a997: RCX=mode, RDX=object, R8=*target, R9=vtable; slot 82.
    return Slot<bool (*)(void*, void*, std::uint64_t, void*)>(mode, 82)(mode, object, *target, *static_cast<void**>(mode));
}
REIMPL_REPLACE(0x14048a920, Test_Model_Target_RJ);

bool Evaluate_Missing_Fraction_RJ(void* self, void*, double* output) {
    auto* evaluator = static_cast<Evaluator*>(self);
    void* object = evaluator->Object;
    if (!object) return false;
    // signature from call site 0x14065e876: RCX=object, EDX=3, untouched R8=output; slot 2.
    void* behavior = Slot<void* (*)(void*, std::uint32_t, double*)>(object, 2)(object, 3, output);
    const auto used = reimpl::original<std::int32_t (*)(void*, void*)>(0x1403f8ac0)(behavior, evaluator->Object);
    object = evaluator->Object;
    const auto total = static_cast<std::uint32_t>(reimpl::original<std::int32_t (*)(void*, void*)>(0x1403726f0)(static_cast<TypedObject*>(object)->Type, object));
    *output = total ? 1.0 - static_cast<double>(used) / static_cast<double>(total) : 0.0;
    return true;
}
REIMPL_REPLACE(0x14065e840, Evaluate_Missing_Fraction_RJ);

bool Has_Persistent_Entry_RJ(void*, void* object, void* mode) {
    auto* entry = static_cast<EntryOwner*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode));
    if (!entry) return false;
    // signature from call site 0x1402f8b62: RCX=mode, R9=vtable; slot 28, EAX kind.
    auto kind = Slot<std::uint32_t (*)(void*, U, U, void*)>(mode, 28)(mode, 0, 0, *static_cast<void**>(mode));
    void* collection;
    if (kind == 2) collection = Get_Item_470_If_Count_Positive_Entry(entry->Entries);
    else {
        // signature from call site 0x1402f8b7f: RCX=mode; slot 28.
        if (Slot<std::uint32_t (*)(void*)>(mode, 28)(mode) != 1) return false;
        collection = Get_Head_If_Count_Entry(entry->Entries);
    }
    if (!collection) return false;
    entry = static_cast<EntryOwner*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(), mode));
    const auto id = static_cast<IdObject*>(object)->Id;
    std::uint8_t result[0x10];
    auto** found = static_cast<MapNodeValue**>(Insert_Persistent_Units_QP(entry->Map, result, &id));
    return (*found)->Value != 0;
}
REIMPL_REPLACE(0x1402f8b30, Has_Persistent_Entry_RJ);

std::uintptr_t Register_Evaluator_RJ(std::uintptr_t passthrough, std::int32_t id, void* function) {
    engine::lua::Register_User_Value_Factory(static_cast<std::uint32_t>(id),function);
    return passthrough;
}
REIMPL_REPLACE(0x140696630, Register_Evaluator_RJ);

void* Copy_Owned_Records_RJ(void* begin, void* end, void* destination, void*) {
    auto* first = static_cast<CopyRecord*>(begin);
    auto* last = static_cast<CopyRecord*>(end);
    auto* output = static_cast<CopyRecord*>(destination);
    for (; first != last; ++first, ++output) {
        Copy_Construct_WString(&output->Name, &first->Name);
        Copy_Float4(output->First, first->First);
        Copy_Float4(output->Second, first->Second);
        output->Flags = first->Flags; output->Owned = nullptr;
        if (first->Owned) {
            // signature from call site 0x1401cac60: RCX=owned, RAX=clone; slot 22.
            output->Owned = Slot<void* (*)(void*)>(first->Owned, 22)(first->Owned);
        }
    }
    Destroy_Owned_Record_Range_RC(output, output);
    return output;
}
REIMPL_REPLACE(0x1401cabe0, Copy_Owned_Records_RJ);

void Detach_Hero_Pair_RJ(void* self) {
    auto* owner = static_cast<PairOwner*>(self);
    if (owner->First && owner->Second) {
        // The original snapshots the first receiver's vtable before the helper call.
        void* first = owner->First;
        auto detach = Slot<void (*)(void*, void*)>(first, 22);
        void* model = game::Get_Hierarchy_Model(owner->Second);
        // signature from call site 0x1405db2f2: RCX=first, RDX=model; slot 22.
        detach(first, model);
    }
    if (owner->Raster) { Release_Cached_Raster_QJ(engine::text::Font_Manager(), owner->Raster); owner->Raster = nullptr; }
    // signature from call sites 0x1405db322/33f/359/36c: RCX=smart pointer; slot 1 release.
    if (owner->Extra) { Slot<void (*)(void*)>(owner->Extra, 1)(owner->Extra); owner->Extra = nullptr; }
    if (owner->Header) { Slot<void (*)(void*)>(owner->Header, 1)(owner->Header); owner->Header = nullptr; }
    owner->Detached = 1;
    if (owner->First) { Slot<void (*)(void*)>(owner->First, 1)(owner->First); owner->First = nullptr; }
    if (owner->Pending) { engine::graphics::Delete_Scene2D(owner->Pending, 1); owner->Pending = nullptr; }
    if (owner->Third) { Slot<void (*)(void*)>(owner->Third, 1)(owner->Third); owner->Third = nullptr; }
    if (owner->Second) { Slot<void (*)(void*)>(owner->Second, 1)(owner->Second); owner->Second = nullptr; }
    owner->State = 0;
}
REIMPL_REPLACE(0x1405db2c0, Detach_Hero_Pair_RJ);

std::uintptr_t Attach_Three_Signals_RJ(void* self, void* value, void* target) {
    Set_Ref_Field_28(self, value);
    auto* source = static_cast<SignalSource*>(self);
    auto* generator = static_cast<SignalTarget*>(target);
    for (std::int32_t key : {15, 19})
        Attach_Signal_If_Present_QP(statics::Signal_Generator(), generator ? &generator->Generator : nullptr, source ? &source->Listener : nullptr, key);
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(), generator ? &generator->Generator : nullptr, source ? &source->Listener : nullptr, 20);
}
REIMPL_REPLACE(0x140511950, Attach_Three_Signals_RJ);

float Get_Modified_Other_Speed_RJ(void* self, void* object) {
    auto* type = static_cast<TypeStats*>(self);
    if (!object) return type->OtherSpeed;
    TreeSettings settings; // 0x160 bytes written by 0x140535cb0, not the apparent 0x80 local gap.
    Construct_Eleven_Tree_Settings_LA(&settings);
    float result;
    if (!(Merge_Object_Parameters_MC(object, &settings) & 0xff)) result = type->OtherSpeed;
    else {
        void* greater = engine::modifiers::Float_Greater_Table();
        void* plus = engine::modifiers::Float_Plus_Table();
        result = (Reduce_Float_Modifiers_OV(settings.Tree[4], &plus, &greater) + 1.0f) * type->OtherSpeed;
    }
    Destroy_Eleven_Trees_QQ(&settings);
    return result;
}
REIMPL_REPLACE(0x140372320, Get_Modified_Other_Speed_RJ);

// Legacy recovered name: +dcc is Tactical_Health; this computes modified health.
float Get_Modified_Speed_RJ(void* self, void* object) {
    float result = static_cast<TypeStats*>(self)->Speed;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (mode) {
        // signature from call site 0x1403727cb: RCX=mode, untouched RDX=object; slot 28, EAX kind.
        if (Slot<std::uint32_t (*)(void*, void*)>(mode, 28)(mode, object) == 1) result *= engine::config::Current_Perception_Configuration().Object_Max_Health_Multiplier_Land;
        else {
            mode = *engine::modes::Manager_Field<void*,0x38>();
            // signature from call site 0x1403727f7: RCX=mode; slot 28.
            const auto kind = mode ? Slot<std::uint32_t (*)(void*)>(mode, 28)(mode) : *engine::modes::Manager_Field<std::uint32_t,0x1c>();
            if (kind == 2) result *= engine::config::Current_Perception_Configuration().Object_Max_Health_Multiplier_Space;
        }
    }
    if (!object) return result;
    auto find_player = [object]() {
        return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<PlayerObject*>(object)->PlayerId));
    };
    if (find_player() && find_player()->Adjustment) {
        auto* adjustment = static_cast<Adjustment*>(Get_Adjustment_KZ(find_player()->Adjustment));
        result *= adjustment->SpeedScale;
    }
    TreeSettings settings;
    Construct_Eleven_Tree_Settings_LA(&settings);
    if (Merge_Object_Parameters_MC(object, &settings) & 0xff) {
        result = (engine::modifiers::Sum_Maxima(settings.Tree[2]) + 1.0f) * result;
    }
    Destroy_Eleven_Trees_QQ(&settings);
    return result;
}
REIMPL_REPLACE(0x1403727a0, Get_Modified_Speed_RJ);

std::uint32_t Evaluate_Plan_Condition_RJ(void* self, void* object) {
    auto* ai = static_cast<AIObject*>(object);
    Context context; // original rsp+20..78; constructor writes 0x58 bytes.
    Construct_Hash_Map_U32_JL(&context, ai->Allocator);
    auto insert = [&context](U global, void* player) {
        Insert_Evaluator_Alias_QQ(&context, *reinterpret_cast<std::int32_t*>(&engine::ai::Perception_Token_Slot(global)), static_cast<PlayerId478*>(player)->Id);
    };
    insert(0x140a43c4c, static_cast<ObjectHolder*>(ai->Holder)->Object);
    if (Owner_Index_Lookup_Field30(object)) insert(0x140a43c50, Owner_Index_Lookup_Field30(object));
    if (void* player = First_Flagged62_Element_Entry(::players::Primary_Field<void>())) insert(0x140a43c5c, player);
    context.Object = static_cast<ObjectHolder*>(ai->Holder)->Object;
    double value = 0;
    auto* plan = static_cast<Plan*>(self);
    void* function = plan->Positive ? plan->Positive : plan->Negative;
    // signature from call sites 0x140670dbb/dd7: imported Evaluate,
    // RCX=function, RDX=context, R8=double output. No return consumed.
    engine::ai::Evaluate_Perception(function, &context, &value);
    const bool result = plan->Positive ? value > 0.0 : value <= 0.0;
    foundation::Destroy_Trivial_Hash_Map32(&context);
    return result ? 1u : 0u;
}
REIMPL_REPLACE(0x140670cf0, Evaluate_Plan_Condition_RJ);

void Cull_Bounds_List_RJ(void*, void* filter, void* planes, void* list) {
    auto* owner = static_cast<BoundsList*>(list);
    for (BoundsNode* node = owner->Sentinel.Next; node != &owner->Sentinel; node = node->Next) {
        // Interior pointer refers to the member at +0x10 of this record.
        auto* object = node->Interior ? reinterpret_cast<BoundsObject*>(static_cast<std::uint8_t*>(node->Interior) - offsetof(BoundsObject, Interior)) : nullptr;
        if ((object->Mask & static_cast<MaskOwner*>(filter)->Mask) != static_cast<MaskOwner*>(filter)->Mask) continue;
        std::uint32_t clip[2]; // original 8-byte home slot at entry rsp+20.
        clip[0] = 0;
        // signature from call site 0x1401b3ea7: RCX=bounds subobject; slot 1, RAX=bounds pointer.
        void* bounds = Slot<void* (*)(void*)>(&object->BoundsVtable, 1)(&object->BoundsVtable);
        if (Classify_Box_Against_Planes_BV(planes, bounds, clip) != 1) {
            // signature from call site 0x1401b3ec8: RCX=object, RDX=filter; slot 8.
            Slot<void (*)(void*, void*)>(object, 8)(object, filter);
        }
    }
}
REIMPL_REPLACE(0x1401b3e50, Cull_Bounds_List_RJ);
}

namespace {
struct CombatObject {
    std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x2af];
    std::uint8_t LocomotorTag; std::uint8_t Pad334[5]; std::uint8_t CombatTag;
};
static_assert(offsetof(CombatObject, Position) == 0x78);
static_assert(offsetof(CombatObject, LocomotorTag) == 0x333);
static_assert(offsetof(CombatObject, CombatTag) == 0x339);
struct Clash { std::uint8_t Pad[0x18]; CombatObject* First; CombatObject* Second; std::uint8_t Pad28[0x18]; std::uint32_t State; };
static_assert(offsetof(Clash, First) == 0x18);
static_assert(offsetof(Clash, Second) == 0x20);
static_assert(offsetof(Clash, State) == 0x40);
struct Action {
    std::uint8_t Pad[8]; std::uint32_t Active; float StartTime; std::uint32_t TargetId;
    std::uint8_t Pad14[4]; void* Target; std::uint8_t Pad20[8]; float Fraction;
    std::uint8_t Pad2c[4]; std::uint64_t Context; std::uint32_t Mode; std::uint32_t Flags;
    std::uint32_t Position[3]; float Amount;
};
static_assert(offsetof(Action, Active) == 8);
static_assert(offsetof(Action, StartTime) == 0xc);
static_assert(offsetof(Action, TargetId) == 0x10);
static_assert(offsetof(Action, Target) == 0x18);
static_assert(offsetof(Action, Fraction) == 0x28);
static_assert(offsetof(Action, Context) == 0x30);
static_assert(offsetof(Action, Mode) == 0x38);
static_assert(offsetof(Action, Flags) == 0x3c);
static_assert(offsetof(Action, Position) == 0x40);
static_assert(offsetof(Action, Amount) == 0x4c);
struct ActionOwner { std::uint8_t Pad[0x188]; Action* Pending; };
static_assert(offsetof(ActionOwner, Pending) == 0x188);
struct ActionTarget { std::uint8_t Pad[0x38]; std::uint8_t Generator[0x18]; std::uint32_t Id; };
static_assert(offsetof(ActionTarget, Generator) == 0x38);
static_assert(offsetof(ActionTarget, Id) == 0x50);
struct ActionListener { std::uint8_t Pad[0x18]; std::uint8_t Listener; };
static_assert(offsetof(ActionListener, Listener) == 0x18);
struct CameraTrack { std::uint8_t Pad[0x160]; void* Camera; };
static_assert(offsetof(CameraTrack, Camera) == 0x160);
struct Camera {
    std::uint8_t Pad[0x18]; float Position[3]; std::uint8_t Pad24[0xb0];
    float TargetX; std::uint8_t PadD8[0xc]; float TargetY;
    std::uint8_t PadE8[0xc]; float TargetZ;
};
static_assert(offsetof(Camera, Position) == 0x18);
static_assert(offsetof(Camera, TargetX) == 0xd4);
static_assert(offsetof(Camera, TargetY) == 0xe4);
static_assert(offsetof(Camera, TargetZ) == 0xf4);
struct PositionObject { std::uint8_t Pad[0x78]; float Position[3]; };
static_assert(offsetof(PositionObject, Position) == 0x78);
// Both by-address keys occupy 0x54 bytes in the original frame.
struct TrackKey {
    float Position[3]; std::uint32_t Reserved[6];
    std::uint32_t Time; std::uint32_t Mode; std::int32_t First; std::int32_t Last;
    std::uint32_t Extra; float Weights[5]; std::uint32_t Duration;
    std::uint16_t Enabled; std::uint8_t Flag; std::uint8_t Padding;
};
static_assert(offsetof(TrackKey, Position) == 0);
static_assert(offsetof(TrackKey, Reserved) == 0xc);
static_assert(offsetof(TrackKey, Time) == 0x24);
static_assert(offsetof(TrackKey, Mode) == 0x28);
static_assert(offsetof(TrackKey, First) == 0x2c);
static_assert(offsetof(TrackKey, Last) == 0x30);
static_assert(offsetof(TrackKey, Extra) == 0x34);
static_assert(offsetof(TrackKey, Weights) == 0x38);
static_assert(offsetof(TrackKey, Duration) == 0x4c);
static_assert(offsetof(TrackKey, Enabled) == 0x50);
static_assert(offsetof(TrackKey, Flag) == 0x52);
static_assert(sizeof(TrackKey) == 0x54);
}

namespace leaf {
void Update_Speed_Sliders_RJ() {
    const auto id = engine::ui::Gameplay_Options().Id;
    if (id < 0) return;
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    const bool enabled = Expired_Event_Gate_MH();
    for (const char* label : {"IDC_GAME_SPEED_SLIDER", "IDC_STRATEGIC_GAME_SPEED_SLIDER"}) {
        const std::string name(label);
        if ((engine::ui::Named_Control_Active_Value(gui, id, &name) != 0) == enabled) continue;
        if (enabled) Named_Control_Slot11_RA(gui, id, &name);
        else Invoke_Named_Control_Slot12_RD(gui, id, &name);
    }
}
REIMPL_REPLACE(0x1400a27e0, Update_Speed_Sliders_RJ);

void Begin_Hero_Combat_RJ(void* self) {
    // Rule 7: callers 0x1406acc30 and 0x1406acfb0 ignore RAX; no vtable/callback entries.
    // The residual RAX from void 0x1403a8710 is consequently not a result.
    auto* clash = static_cast<Clash*>(self);
    clash->State = 3;
    float angles[4]; // original rsp+20..30.
    auto* direction = static_cast<float*>(Direction_To_Euler_BV(angles, clash->First->Position, clash->Second->Position));
    Set_Object_Position_Pair(clash->First, direction);
    direction = static_cast<float*>(Direction_To_Euler_BV(angles, clash->Second->Position, clash->First->Position));
    Set_Object_Position_Pair(clash->Second, direction);
    auto activate = [](CombatObject* object, std::uint32_t tag, bool vtable_in_rdx) {
        // signature from call sites 0x1406abd4d/70/9d/c1: RCX=object, EDX=tag; slot 2.
        void* behavior = Slot<void* (*)(void*, std::uint32_t)>(object, 2)(object, tag);
        // signature from call sites 0x1406abd56/79/da6/dca: RCX=behavior,
        // with its vtable in RDX or R8; slot 24. Callers ignore RAX.
        if (vtable_in_rdx) Slot<void (*)(void*, void*)>(behavior, 24)(behavior, *static_cast<void**>(behavior));
        else Slot<void (*)(void*, U, void*)>(behavior, 24)(behavior, 0, *static_cast<void**>(behavior));
    };
    CombatObject* object = clash->First;
    if (object) {
        if (object->CombatTag != 0xff) activate(object, 7, true);
        if (object->LocomotorTag != 0xff) activate(object, 1, false);
    }
    object = clash->Second;
    if (object) {
        if (object->CombatTag != 0xff) activate(object, 7, false);
        if (object->LocomotorTag != 0xff) activate(object, 1, true);
    }
}
REIMPL_REPLACE(0x1406abcd0, Begin_Hero_Combat_RJ);

bool Start_Pending_Action_RJ(void* self, void* owner, void* target, std::uint64_t context, std::uint32_t mode, float fraction, float amount, std::uint32_t flags, const std::uint32_t* position) {
    if (!owner || !target) return false;
    auto* action = static_cast<ActionOwner*>(owner)->Pending;
    if (!action || action->Active) return false;
    auto* object = static_cast<ActionTarget*>(target);
    action->Target = target; action->TargetId = object->Id;
    action->Mode = mode; action->Flags = flags; action->Fraction = fraction;
    action->Amount = amount; action->Context = context;
    action->Position[0] = position[0]; action->Position[1] = position[1]; action->Position[2] = position[2];
    auto* listener = static_cast<ActionListener*>(self);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), object->Generator, listener ? &listener->Listener : nullptr, 0x28);
    action->Active = 1;
    // EAX load zero extends the tick numerator before cvtsi2ss rax.
    action->StartTime = static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    Count_Selected_Behaviors_PU(owner, 1, 0);
    return true;
}
REIMPL_REPLACE(0x14063fe50, Start_Pending_Action_RJ);

void Add_Camera_Transition_RJ(void* self, void* object) {
    void* receiver = static_cast<CameraTrack*>(self)->Camera;
    // signature from call site 0x1404a15a7: RCX=camera receiver,
    // untouched RDX=object; slot 61 returns camera data in RAX.
    auto* camera = Slot<Camera* (*)(void*, void*)>(receiver, 61)(receiver, object);
    float x, y, z = 0;
    if (object) {
        const auto* position = static_cast<PositionObject*>(object)->Position;
        x = position[0]; y = position[1];
        Set_Clamped_Fraction_Lerp_AA(camera, 1.0f, 1);
        float xy[2] = {x, y};
        // R8/R9 are volatile residue of the previous call, not arguments (rule 6).
        Set_Active_Camera_Position_QX(engine::ui::Modal_State(), xy, 0, 0);
    } else { x = camera->Position[0]; y = camera->Position[1]; z = camera->Position[2]; }
    const float tx = camera->TargetX, ty = camera->TargetY, tz = camera->TargetZ;
    TrackKey position{}; // original rsp+20..74, all callee-readable fields initialized below.
    position.Position[0] = x + (y - ty);
    position.Position[1] = (x - tx) + y;
    position.Position[2] = z + 20.0f;
    position.Time = 0; position.Mode = 3; position.First = -1; position.Last = -1;
    position.Weights[0] = 0.5f; position.Weights[3] = 0.5f;
    position.Duration = 300; position.Enabled = 1;
    Insert_Position_Key(self, &position);
    position.Position[0] = tx; position.Position[1] = ty; position.Position[2] = tz;
    position.Time = 120; position.Mode = 1;
    position.Weights[3] = 0; position.Weights[4] = 0.5f;
    Insert_Position_Key(self, &position);
    TrackKey rotation{}; // original rbp-80..-2c, 0x54 bytes.
    rotation.Position[0] = x; rotation.Position[1] = y; rotation.Position[2] = z;
    rotation.Mode = 2; rotation.First = -1; rotation.Last = -1;
    rotation.Weights[0] = 0.5f; rotation.Weights[4] = 0.5f;
    rotation.Duration = 300; rotation.Enabled = 1;
    Insert_Rotation_Key(self, &rotation);
}
REIMPL_REPLACE(0x1404a1560, Add_Camera_Transition_RJ);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e840(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Missing_Fraction_RJ(self,context,const_cast<double*>(output)))!=0;}
}
