#include "game/modes/manager.hpp"
#include "game/datapack/dp_a/affected_by_shield_data_pack.hpp"

#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"

AffectedByShieldDataPackClass::AffectedByShieldDataPackClass() : Target(0), Index(0x3fffff) {
}
REIMPL_CONSTRUCTOR(0x14053e0f0, AffectedByShieldDataPackClass);

AffectedByShieldDataPackClass::~AffectedByShieldDataPackClass() {
    // The original releases the target only when it is set and its int at
    // +0x50 is below 0x3fffff. The release routine (0x1402a6280) is not
    // recovered; it is passed the value at +0x18 of the global at 0x140b15418.
    if (Target != 0 && *reinterpret_cast<const std::int32_t*>(Target + 0x50) < 0x3fffff) {
        auto manager = *engine::modes::Manager_Field<std::uintptr_t,0x38>();
        auto argument = *reinterpret_cast<std::uintptr_t*>(manager + 0x18);
        // The id (Target +0x50) is still in edx at the call: the callee takes
        // (manager, id) and looks the object up by id.
        leaf::Remove_Object_By_Id_AAG(reinterpret_cast<void*>(argument),
                           *reinterpret_cast<const std::int32_t*>(Target + 0x50));
        Target = 0;
        Index = 0x3fffff;
        return;
    }
    Index = 0x3fffff;
    Target = 0;
}
REIMPL_DESTRUCTOR(0x14053e110, AffectedByShieldDataPackClass);

bool AffectedByShieldDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Target, sizeof(Target), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Index, sizeof(Index), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x14053e300, AffectedByShieldDataPackClass, Save);

bool AffectedByShieldDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 0) {
                    ok &= reader->Read(&Target, sizeof(Target), nullptr);
                    if (Target != 0) {
                        // Queued as a fixup: Target still holds the saved identity.
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&Target),
                                                            Target, 0, 0);
                    }
                } else if (id == 2) {
                    // The original ignores this read's result.
                    reader->Read(&Index, sizeof(Index), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x14053e1d0, AffectedByShieldDataPackClass, Load);
