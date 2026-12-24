#include "game/ai/hint_fallback.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ability/infection_runtime.hpp"
#include "game/ability/hack_runtime.hpp"
#include "game/ability/generic_runtime.hpp"
// Virtual leaf group lf. RTTI class names are verified; original method names
// are unknown. Field layouts follow the assigned methods' disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_lf.hpp"
#include "core/hook.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

namespace {
#define LF_FIELD(type, member, offset) static_assert(offsetof(type, member) == offset)

// GameObjectClass portions used by eligibility checks and signal callbacks.
struct GameObjectLF {
    std::uint8_t Base[0x38];
    std::uint8_t Signals[0x20];
    std::int32_t Owner_Index;
    std::uint8_t Gap5c[0x244];
    void* Infection_Type;
    std::uint8_t Gap2a8[0x8b];
    std::uint8_t State333;
    std::uint8_t Gap334;
    std::uint8_t State335;
    std::uint8_t Gap336[4];
    std::uint8_t State33a;
    std::uint8_t Gap33b[0x65];
    std::uint8_t Flags3a0;
    std::uint8_t Gap3a1[6];
    std::uint8_t Busy;
};
LF_FIELD(GameObjectLF, Signals, 0x38);
LF_FIELD(GameObjectLF, Owner_Index, 0x58);
LF_FIELD(GameObjectLF, Infection_Type, 0x2a0);
LF_FIELD(GameObjectLF, State333, 0x333);
LF_FIELD(GameObjectLF, State335, 0x335);
LF_FIELD(GameObjectLF, State33a, 0x33a);
LF_FIELD(GameObjectLF, Flags3a0, 0x3a0);
LF_FIELD(GameObjectLF, Busy, 0x3a7);
struct OwnerInfoLF { std::uint32_t Unknown; std::int32_t Owner; std::uint32_t Unknown8; std::int32_t Type; };
LF_FIELD(OwnerInfoLF, Owner, 4);
LF_FIELD(OwnerInfoLF, Type, 0xc);
struct BoundsLF { float Center_X, Center_Y, Center_Z, Extent_X, Extent_Y, Extent_Z; };
LF_FIELD(BoundsLF, Center_X, 0);
LF_FIELD(BoundsLF, Center_Y, 4);
LF_FIELD(BoundsLF, Center_Z, 8);
LF_FIELD(BoundsLF, Extent_X, 0xc);
LF_FIELD(BoundsLF, Extent_Y, 0x10);
LF_FIELD(BoundsLF, Extent_Z, 0x14);
struct ObjectEvaluatorLF {
    void* Vtable;
    std::uint8_t Gap8[0x10];
    void* Secondary_Vtable;
    std::uint8_t Gap20[0x68];
    std::uint8_t Listener[0x10];
    GameObjectLF* Target;
};
LF_FIELD(ObjectEvaluatorLF, Vtable, 0);
LF_FIELD(ObjectEvaluatorLF, Secondary_Vtable, 0x18);
LF_FIELD(ObjectEvaluatorLF, Listener, 0x88);
LF_FIELD(ObjectEvaluatorLF, Target, 0x98);
struct TypeLF { std::uint8_t Gap[0x11c]; std::uint32_t ID; };
LF_FIELD(TypeLF, ID, 0x11c);
struct TypeWrapperLF { std::uint8_t Gap[0x28]; TypeLF* Type; };
LF_FIELD(TypeWrapperLF, Type, 0x28);
struct GarrisonRecordLF { std::uint64_t Unknown; void* Value; };
static_assert(sizeof(GarrisonRecordLF) == 0x10);
LF_FIELD(GarrisonRecordLF, Value, 8);
struct GarrisonLF {
    std::uint8_t Gap[0x178];
    std::uint8_t All_Allies;
    std::uint8_t Gap179[0xf];
    GarrisonRecordLF* Records;
    std::int32_t Count;
};
LF_FIELD(GarrisonLF, All_Allies, 0x178);
LF_FIELD(GarrisonLF, Records, 0x188);
LF_FIELD(GarrisonLF, Count, 0x190);
struct GarrisonOwnerLF { std::uint8_t Gap[0x2a8]; std::uint8_t Garrison_Vector[0x18]; };
LF_FIELD(GarrisonOwnerLF, Garrison_Vector, 0x2a8);
struct GenericAttackLF {
    void* Vtable;
    void* Secondary_Vtable;
    std::uint8_t Gap10[0x168];
    std::uint64_t State178, State180;
    std::uint32_t State188, Index18c, Index190, State194, State198;
    std::uint8_t Gap19c[4];
    SFXEventReferenceClass Sound;
};
LF_FIELD(GenericAttackLF, Vtable, 0);
LF_FIELD(GenericAttackLF, Secondary_Vtable, 8);
LF_FIELD(GenericAttackLF, State178, 0x178);
LF_FIELD(GenericAttackLF, State180, 0x180);
LF_FIELD(GenericAttackLF, State188, 0x188);
LF_FIELD(GenericAttackLF, Index18c, 0x18c);
LF_FIELD(GenericAttackLF, Index190, 0x190);
LF_FIELD(GenericAttackLF, State194, 0x194);
LF_FIELD(GenericAttackLF, State198, 0x198);
LF_FIELD(GenericAttackLF, Sound, 0x1a0);
struct SignalStatusLF {
    std::uint8_t Base[0x30];
    std::uint8_t Listener[0x10];
    std::uint8_t Finished;
};
LF_FIELD(SignalStatusLF, Listener, 0x30);
LF_FIELD(SignalStatusLF, Finished, 0x40);
struct DesireStatusLF {
    std::uint8_t Base[0x30];
    std::uint32_t Desire;
    std::uint8_t Gap34[4];
    std::uint64_t Object;
    game_stl::String* Name;
    std::uint64_t Value;
    std::uint32_t State;
};
LF_FIELD(DesireStatusLF, Desire, 0x30);
LF_FIELD(DesireStatusLF, Object, 0x38);
LF_FIELD(DesireStatusLF, Name, 0x40);
LF_FIELD(DesireStatusLF, Value, 0x48);
LF_FIELD(DesireStatusLF, State, 0x50);
struct HackLF {
    void* Vtable;
    void* Secondary_Vtable;
    std::uint8_t Gap10[0x168];
    std::uint64_t State;
    game_stl::String Text180, Text1a0, Text1c0;
    std::uint8_t Gap1e0[8];
    void* Owned;
};
LF_FIELD(HackLF, Vtable, 0);
LF_FIELD(HackLF, Secondary_Vtable, 8);
LF_FIELD(HackLF, State, 0x178);
LF_FIELD(HackLF, Text180, 0x180);
LF_FIELD(HackLF, Text1a0, 0x1a0);
LF_FIELD(HackLF, Text1c0, 0x1c0);
LF_FIELD(HackLF, Owned, 0x1e8);
struct HardPointLF {
    std::uint8_t Base[0x40];
    GameObjectLF* Target;
    std::uint64_t Target_State;
    GameObjectLF* Secondary_Target;
    std::uint8_t Gap58[0x50];
    GameObjectLF* Target_A8;
    std::uint8_t Gapb0[0x10];
    GameObjectLF* Target_C0;
};
LF_FIELD(HardPointLF, Target, 0x40);
LF_FIELD(HardPointLF, Target_State, 0x48);
LF_FIELD(HardPointLF, Secondary_Target, 0x50);
LF_FIELD(HardPointLF, Target_A8, 0xa8);
LF_FIELD(HardPointLF, Target_C0, 0xc0);
// HeroInstantiationMarshallerClass reads one 0xb8-byte global record per input.
struct HeroRecordLF {
    std::uint8_t Gap[0x40];
    std::int32_t Count;
    std::uint8_t Gap44[0x10];
    std::uint8_t Enabled;
    std::uint8_t Gap55[3];
    void* Evaluator;
    std::uint8_t Gap60[0x58];
};
static_assert(sizeof(HeroRecordLF) == 0xb8);
LF_FIELD(HeroRecordLF, Count, 0x40);
LF_FIELD(HeroRecordLF, Enabled, 0x54);
LF_FIELD(HeroRecordLF, Evaluator, 0x58);
struct HeroContextLF {
    std::uint8_t Gap[0x60];
    void** Key_End;
    std::uint8_t Gap68[0x68];
    void** First;
    void** Last;
};
LF_FIELD(HeroContextLF, Key_End, 0x60);
LF_FIELD(HeroContextLF, First, 0xd0);
LF_FIELD(HeroContextLF, Last, 0xd8);
struct ProtectionLF { std::uint8_t Gap[0x178]; float Relation; };
LF_FIELD(ProtectionLF, Relation, 0x178);
struct IntNodeLF {
    IntNodeLF* Next;
    IntNodeLF* Previous;
    std::int32_t Key;
    std::uint32_t Padding;
    std::uint64_t Value;
};
LF_FIELD(IntNodeLF, Previous, 8);
LF_FIELD(IntNodeLF, Key, 0x10);
LF_FIELD(IntNodeLF, Value, 0x18);
struct IntBucketLF { IntNodeLF* First; IntNodeLF* Last; };
LF_FIELD(IntBucketLF, First, 0);
LF_FIELD(IntBucketLF, Last, 8);
struct IntMapLF {
    std::uint8_t Header[8];
    IntNodeLF* Head;
    std::uint64_t Count;
    IntBucketLF* Buckets;
    void* End;
    void* Capacity;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(sizeof(IntMapLF) == 0x40);
LF_FIELD(IntMapLF, Head, 8);
LF_FIELD(IntMapLF, Buckets, 0x18);
LF_FIELD(IntMapLF, Mask, 0x30);
struct HintLF { std::uint8_t Base[0x88]; game_stl::String Name; IntMapLF Values; };
LF_FIELD(HintLF, Name, 0x88);
LF_FIELD(HintLF, Values, 0xa8);
struct HintContextLF { std::uint8_t Gap[0x60]; std::int32_t* First; std::int32_t* Last; };
LF_FIELD(HintContextLF, First, 0x60);
LF_FIELD(HintContextLF, Last, 0x68);
struct IconTypeLF {
    std::uint8_t Gap[0x3a4];
    float Flash_Duration;
    std::uint8_t Gap3a8[0x3b];
    std::uint8_t Flags;
};
LF_FIELD(IconTypeLF, Flash_Duration, 0x3a4);
LF_FIELD(IconTypeLF, Flags, 0x3e3);
struct IconLF {
    std::uint8_t Gap[0x70];
    float Red, Green, Blue;
    std::uint8_t Gap7c[4];
    IconTypeLF* Type;
    std::uint8_t Gap88[0xf9];
    std::uint8_t Color_Red, Color_Green, Color_Blue;
    std::uint8_t Gap184[0xb8];
    float Flash_Timer;
    std::uint8_t Gap240[0x30];
    std::uint8_t Flags;
};
LF_FIELD(IconLF, Red, 0x70);
LF_FIELD(IconLF, Green, 0x74);
LF_FIELD(IconLF, Blue, 0x78);
LF_FIELD(IconLF, Type, 0x80);
LF_FIELD(IconLF, Color_Red, 0x181);
LF_FIELD(IconLF, Color_Green, 0x182);
LF_FIELD(IconLF, Color_Blue, 0x183);
LF_FIELD(IconLF, Flash_Timer, 0x23c);
LF_FIELD(IconLF, Flags, 0x270);
struct InfectionLF {
    void* Vtable;
    void* Secondary_Vtable;
    std::uint8_t Gap10[0x178];
    game_stl::String Name;
    std::uint8_t Gap1a8[8];
    void* Owned1b0;
    std::uint8_t Gap1b8[8];
    std::uint64_t Mask;
    std::uint8_t Gap1c8[0x10];
    void* Owned1d8;
};
LF_FIELD(InfectionLF, Vtable, 0);
LF_FIELD(InfectionLF, Secondary_Vtable, 8);
LF_FIELD(InfectionLF, Name, 0x188);
LF_FIELD(InfectionLF, Owned1b0, 0x1b0);
LF_FIELD(InfectionLF, Mask, 0x1c0);
LF_FIELD(InfectionLF, Owned1d8, 0x1d8);
#undef LF_FIELD

std::int32_t Owner_Count_LF() {
    return static_cast<std::int32_t>(static_cast<std::int64_t>(
        *::players::Primary_Field<std::uintptr_t, 0x8>() - *::players::Primary_Field<std::uintptr_t>()) >> 3);
}
void* Owner_LF(std::int32_t index) {
    return collision::Find_Owner_By_Index(collision::Owner_Manager(), index);
}
std::uint8_t Save_Micro_LF(ChunkWriterClass* writer, std::uint8_t id, const void* field, std::int32_t bytes, std::uint8_t result) {
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
    result &= static_cast<std::uint8_t>(writer->Write(field, bytes, nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return result;
}
void Unsubscribe_HardPoint_LF(HardPointLF* self, GameObjectLF* object) {
    leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), object->Signals, self, 0x28);
    leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), object->Signals, self, 1);
}
}

namespace leaf {
bool GalaxyWideUpgradeAbilityClass_Remove(void* self, void* source, void* target) {
    if (!source || !target || static_cast<GameObjectLF*>(source)->State335 == 0xff || source != target) return false;
    auto* info = static_cast<OwnerInfoLF*>(Get_Cached_Owner_Value_KR(source));
    void* player = Owner_LF(info->Owner);
    if (Remove_Player_Type_Effect_CP(self, source, player) != true) return false;
    Remove_Named_Object_Effect(self, source, target, 1);
    return true;
}
REIMPL_REPLACE(0x1406ff8f0, leaf::GalaxyWideUpgradeAbilityClass_Remove);

void* GameModeClass_Get_Empty_Bounds(void*, void* output) {
    auto* bounds = static_cast<BoundsLF*>(output);
    // The original constructs a zero box then scales its center and extents by 0.5.
    bounds->Center_Y = 0.0f;
    bounds->Center_X = 0.0f;
    bounds->Center_Z = 0.0f;
    bounds->Extent_X = 0.0f;
    bounds->Extent_Y = 0.0f;
    bounds->Extent_X *= 0.5f; // .rdata 0x1408007c0
    bounds->Extent_Z = 0.0f;
    bounds->Extent_Z *= 0.5f;
    bounds->Extent_Y *= 0.5f;
    return output;
}
REIMPL_REPLACE(0x14035e390, leaf::GameModeClass_Get_Empty_Bounds);

void* GameObjectPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Game_Object_Evaluator(self,flags);
}
REIMPL_REPLACE(0x1406d7f70, leaf::GameObjectPerceptualEvaluatorClass_Delete);

std::uint8_t GameObjectTypeWrapper_Save(void* self, void*, void* stream) {
    const auto* type = static_cast<TypeWrapperLF*>(self)->Type;
    const std::uint32_t id = type ? type->ID : 0;
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    std::uint8_t result = static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)) & 1;
    result &= static_cast<std::uint8_t>(writer->Write(&id, 4, nullptr));
    return static_cast<std::uint8_t>(writer->End_Micro_Chunk()) & result;
}
REIMPL_REPLACE(0x140606630, leaf::GameObjectTypeWrapper_Save);

bool GarrisonUpgradeAbilityClass_Apply(void* self, void* source) {
    if (!source) return false;
    void* player = Owner_LF(static_cast<GameObjectLF*>(source)->Owner_Index);
    if (!player) return false;
    auto* ability = static_cast<GarrisonLF*>(self);
    if (ability->All_Allies) {
        for (std::int32_t index = 0; index < Owner_Count_LF(); ++index) {
            void* other = Owner_LF(index);
            if (other && Flag_Table_Is_Clear_For_Entry(player, other)) {
                // Deliberately modifies player again, rather than other.
                for (std::int32_t i = 0; i < ability->Count; ++i) Append_Garrison_Pointer_CX(player, ability->Records[i].Value);
            }
        }
    } else {
        for (std::int32_t i = 0; i < ability->Count; ++i) Append_Garrison_Pointer_CX(player, ability->Records[i].Value);
    }
    return true;
}
REIMPL_REPLACE(0x1406ffc60, leaf::GarrisonUpgradeAbilityClass_Apply);

bool GarrisonUpgradeAbilityClass_Remove(void* self, void* source) {
    if (!source) return false;
    void* player = Owner_LF(static_cast<GameObjectLF*>(source)->Owner_Index);
    if (!player) return false;
    auto* ability = static_cast<GarrisonLF*>(self);
    auto remove = [&] {
        for (std::int32_t i = 0; i < ability->Count; ++i) {
            void* value = ability->Records[i].Value;
            Remove_First_Vector_Pointer_BV(static_cast<GarrisonOwnerLF*>(player)->Garrison_Vector, &value);
        }
    };
    if (ability->All_Allies) {
        for (std::int32_t index = 0; index < Owner_Count_LF(); ++index) {
            void* other = Owner_LF(index);
            if (other && Flag_Table_Is_Clear_For_Entry(player, other)) remove();
        }
    } else remove();
    return true;
}
REIMPL_REPLACE(0x1406ffe30, leaf::GarrisonUpgradeAbilityClass_Remove);

void* GenericAttackAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<GenericAttackLF*>(self);
    ability->Index18c = 0xffffffff;
    ability->Index190 = 0xffffffff;
    engine::abilities::Install_Generic_Table(self);
    ability->State178 = 0;
    ability->State180 = 0;
    ability->State188 = 0;
    ability->State194 = 0;
    ability->State198 = 0;
    ability->Sound.~SFXEventReferenceClass();
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1b0);
    return self;
}
REIMPL_REPLACE(0x140700080, leaf::GenericAttackAbilityClass_Delete);

std::uint8_t GenericSignalBlockStatus_Save(void* self, void* context, void* stream) {
    auto* status = static_cast<SignalStatusLF*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    std::uint8_t result = writer->Begin_Chunk(0);
    result &= Write_Chunk_With_Callback(self, context, stream);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    void* identity = self ? status->Listener : nullptr;
    result = Save_Micro_LF(writer, 2, &identity, 8, result);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result = Save_Micro_LF(writer, 3, &status->Finished, 1, result);
    return static_cast<std::uint8_t>(writer->End_Chunk()) & result;
}
REIMPL_REPLACE(0x1406afb70, leaf::GenericSignalBlockStatus_Save);

std::uint8_t GenericSignalBlockStatus_Load(void* self, void* context, void* stream) {
    auto* status = static_cast<SignalStatusLF*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(stream);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            result &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self, context, stream));
            break;
        case 1:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: {
                    std::uint64_t saved = 0;
                    result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uint64_t>(status->Listener) : 0);
                    break;
                }
                case 3:
                    // This read's success flag is intentionally ignored.
                    reader->Read(&status->Finished, 1, nullptr);
                    break;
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
REIMPL_REPLACE(0x1406afc70, leaf::GenericSignalBlockStatus_Load);

std::uint8_t GiveDesireBlockStatus_Save(void* self, void* context, void* stream) {
    auto* status = static_cast<DesireStatusLF*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    std::uint8_t result = static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
    result &= Write_Chunk_With_Callback(self, context, stream);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    result = Save_Micro_LF(writer, 2, &status->Desire, 4, result);
    result = Save_Micro_LF(writer, 6, &status->State, 4, result);
    result = Save_Micro_LF(writer, 3, &status->Object, 8, result);
    result = Save_Micro_LF(writer, 5, &status->Value, 8, result);
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(4));
    result &= static_cast<std::uint8_t>(writer->Write_String(status->Name->c_str(), nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return static_cast<std::uint8_t>(writer->End_Chunk()) & result;
}
REIMPL_REPLACE(0x14069a210, leaf::GiveDesireBlockStatus_Save);

void* HackAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<HackLF*>(self);
    ability->State = 0;
    engine::abilities::Install_Hack_Table(self);
    ability->Text180.Size = 0;
    if (ability->Text180.Capacity >= 16) ability->Text180.Pointer[0] = 0;
    else ability->Text180.Buffer[0] = 0;
    Release_Owned_Pointer_Base(&ability->Owned);
    game_stl::Tidy(&ability->Text1c0);
    game_stl::Tidy(&ability->Text1a0);
    game_stl::Tidy(&ability->Text180);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1f8);
    return self;
}
REIMPL_REPLACE(0x140701240, leaf::HackAbilityClass_Delete);

void HardPointClass_Receive_Signal(void* self, void* sender, std::int32_t signal, void* replacement) {
    auto* hardpoint = static_cast<HardPointLF*>(self);
    auto* object = sender ? reinterpret_cast<GameObjectLF*>(reinterpret_cast<std::uintptr_t>(sender) - offsetof(GameObjectLF, Signals)) : nullptr;
    if (signal == 0x28) {
        if (!object) return;
        if (hardpoint->Target == object) { hardpoint->Target = nullptr; hardpoint->Target_State = 0; }
        if (hardpoint->Secondary_Target == object) hardpoint->Secondary_Target = nullptr;
        if (hardpoint->Target_A8 == object) hardpoint->Target_A8 = nullptr;
        if (hardpoint->Target_C0 == object) hardpoint->Target_C0 = nullptr;
    } else if (signal == 1 && object && object != replacement) {
        if (hardpoint->Target == object) {
            hardpoint->Target_State = 0;
            if (&hardpoint->Target && object) {
                hardpoint->Target = nullptr;
                if (object != hardpoint->Target_C0 && object != hardpoint->Target_A8 && object != hardpoint->Secondary_Target)
                    Unsubscribe_HardPoint_LF(hardpoint, object);
            }
            if (replacement) Set_Slot_Notify_On_Change_Entry(self, replacement, reinterpret_cast<void**>(&hardpoint->Target));
        }
        object = sender ? reinterpret_cast<GameObjectLF*>(reinterpret_cast<std::uintptr_t>(sender) - offsetof(GameObjectLF, Signals)) : nullptr;
        auto* secondary = hardpoint->Secondary_Target;
        if (secondary == object) {
            if (&hardpoint->Secondary_Target && secondary) {
                hardpoint->Secondary_Target = nullptr;
                if (secondary != hardpoint->Target_C0 && secondary != hardpoint->Target_A8 && secondary != hardpoint->Target)
                    Unsubscribe_HardPoint_LF(hardpoint, secondary);
            }
            if (replacement) Set_Slot_Notify_On_Change_Entry(self, replacement, reinterpret_cast<void**>(&hardpoint->Secondary_Target));
        }
    }
}
REIMPL_REPLACE(0x140386a90, leaf::HardPointClass_Receive_Signal);

std::uint64_t HeroInstantiationMarshallerClass_Evaluate(void*, std::int32_t, void* context) {
    auto* input = static_cast<HeroContextLF*>(context);
    auto count = [&] { return static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(input->Last) - reinterpret_cast<std::uintptr_t>(input->First)) >> 3; };
    std::int64_t size = count();
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(size); ++index) {
        auto* records = *engine::ai::Selection_Cache_Buffer<HeroRecordLF*>(engine::ai::Selection_Buffer::GoalRecords);
        if (records[index].Enabled && records[index].Count != -1) {
            if (void* evaluator = records[index].Evaluator) Average_Matching_Records_JN(evaluator, input->Key_End[-1]);
            // Original xmm6 is zero throughout (the evaluation returns in xmm0).
            // The zero comparison at 0x1407272ab therefore skips all score updates.
        }
        size = count();
    }
    return static_cast<std::uint64_t>(size);
}
REIMPL_REPLACE(0x1407271f0, leaf::HeroInstantiationMarshallerClass_Evaluate);

bool HeroProtectionAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (!source || !target || static_cast<GameObjectLF*>(target)->State335 == 0xff) return false;
    if (source == target) return true;
    void* owner = Owner_LF(static_cast<GameObjectLF*>(source)->Owner_Index);
    if (!owner) return false;
    auto* info = static_cast<OwnerInfoLF*>(Get_Cached_Owner_Value_KR(target));
    const float relation = static_cast<ProtectionLF*>(self)->Relation;
    if (relation > 1.0f) return Flag_Table_Is_Clear(owner, info->Type);
    if (relation < 1.0f) return !Flag_Table_Is_Clear(owner, info->Type);
    return false; // Includes unordered comparisons.
}
REIMPL_REPLACE(0x140703470, leaf::HeroProtectionAbilityClass_Can_Target);

void* HintPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Hint_Evaluator(self,flags);
}
REIMPL_REPLACE(0x1406de6c0, leaf::HintPerceptualEvaluatorClass_Delete);

bool HintPerceptualEvaluatorClass_Evaluate(void* self, void* context, std::uint64_t* output) {
    auto* evaluator = static_cast<HintLF*>(self);
    auto* input = static_cast<HintContextLF*>(context);
    const auto* first = input->First;
    const auto* last = input->Last;
    const std::int32_t key = first == last ? -1 : *first;
    std::int32_t hash = 0x1f2d9287;
    if (first != last) {
        const std::uint32_t value = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefU) & 0x7fffffffU;
        hash = static_cast<std::int32_t>((value % 127773U) * 16807U - (value / 127773U) * 2836U);
        if (hash < 0) hash += 0x7fffffff;
    }
    auto& map = evaluator->Values;
    auto& bucket = map.Buckets[map.Mask & static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))];
    auto* node = bucket.Last;
    if (node != map.Head) {
        bool exhausted = false;
        while (key < node->Key) {
            if (node == bucket.First) { exhausted = true; break; }
            node = node->Previous;
        }
        if (!exhausted && !(node->Key < key)) {
            if (!node) node = map.Head;
            if (node != map.Head) { *output = node->Value; return true; }
        }
    }
    // The original re-reads *first after the lookup.
    const std::uint32_t fallback = first == last ? 0xffffffffU : static_cast<std::uint32_t>(*first);
    return Find_Global_Name_Int_Value_KS(&evaluator->Name, fallback, output);
}
REIMPL_REPLACE(0x1406dee80, leaf::HintPerceptualEvaluatorClass_Evaluate);

void IconComponentClass_Set_Flashing(void* self, std::uint8_t enabled, std::uint8_t mode, std::uint8_t force) {
    auto* icon = static_cast<IconLF*>(self);
    const auto flags = icon->Flags;
    if (!(flags & 1)) return;
    if (!enabled) {
        icon->Flash_Timer = 0.0f;
        icon->Flags = flags & 0xfb;
        if (icon->Type && (icon->Type->Flags & 0x10)) {
            // cvttss2si preserves the original out-of-range/NaN conversion.
            const float red = icon->Red * 255.0f; // .rdata 0x1408054e8
            const float blue = icon->Blue * 255.0f;
            icon->Color_Red = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(red)));
            const float green = icon->Green * 255.0f;
            icon->Color_Green = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(green)));
            icon->Color_Blue = static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(blue)));
        }
    } else if (!(flags & 4) || force) {
        icon->Flags = static_cast<std::uint8_t>((flags & 0xf7) | static_cast<std::uint8_t>(mode << 3) | 4);
        icon->Flash_Timer = icon->Type ? icon->Type->Flash_Duration : 0.0f;
    }
}
REIMPL_REPLACE(0x1403513f0, leaf::IconComponentClass_Set_Flashing);

void* InfectionAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<InfectionLF*>(self);
    engine::abilities::Install_Infection_Table(self);
    Release_Owned_Pointer_Base(&ability->Owned1d8);
    Release_Owned_Pointer_Base(&ability->Owned1b0);
    game_stl::Tidy(&ability->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1e8);
    return self;
}
REIMPL_REPLACE(0x1406cc570, leaf::InfectionAbilityClass_Delete);

bool InfectionAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (!source || !target || source == target) return false;
    auto* object = static_cast<GameObjectLF*>(target);
    if ((object->Flags3a0 & 0xc2) || object->State33a != 0xff || object->State333 == 0xff || !object->Infection_Type || object->Busy) return false;
    return Mask_Pair_Filter(target, static_cast<InfectionLF*>(self)->Mask, nullptr, 0, nullptr);
}
REIMPL_REPLACE(0x1406cc810, leaf::InfectionAbilityClass_Can_Target);
}
