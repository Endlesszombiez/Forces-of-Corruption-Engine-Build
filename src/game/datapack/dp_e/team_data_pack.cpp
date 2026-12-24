#include "game/modes/mode_vectors.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_e/team_data_pack.hpp"

#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/reference_fixups.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

TeamDataPackClass::TeamDataPackClass() {
    // Retain compiler-owned two-slot Save/Load table.

    // +0x08: empty GameObject vector. Capacity word 0x80000000: VectorMax 0
    // with the sign bit (IsAllocated) set, as in the original.
    engine::modes::Install_Vector_Table(&Objects,engine::modes::Vector_Kind::Object_Pointers);
    Objects.Vector = nullptr;
    Objects.ActiveCount = 0;
    Objects.VectorMax = 0;
    Objects.IsAllocated = -1;

    Value_20 = 0;
    Value_24 = 0;
    Value_28 = 0;
    Value_30 = nullptr;
    Value_38 = -1;
    Value_3c = 0;
    Value_40 = 0;
    Value_44 = 0;
    Value_45 = 0;
    Value_48 = 9;
    Value_50 = nullptr;
    Value_58 = nullptr;
    Value_60 = 0;
    Value_64 = 0;
    Value_68 = 0;

    // +0x70: empty Vector3 vector with IsAllocated clear.
    engine::modes::Install_Vector_Table(&Vectors,engine::modes::Vector_Kind::Positions);
    Vectors.Vector = nullptr;
    Vectors.ActiveCount = 0;
    Vectors.VectorMax = 0;
    Vectors.IsAllocated = 0;

    Value_88 = 0;
    // The original computes 0.0f * 0.5f for each float (+0 result). Written
    // as zeros here.
    Vector_8c = TeamVector3{0.0f, 0.0f, 0.0f};
    Vector_98 = TeamVector3{0.0f, 0.0f, 0.0f};
    for (std::uint32_t& word : Value_a4) {
        word = 0;
    }
    Value_bc = 1;
    Value_bd = 0;
    Value_c0 = 0;
}
REIMPL_CONSTRUCTOR(0x1404ec680, TeamDataPackClass);

TeamDataPackClass::~TeamDataPackClass() {
    // Retain compiler-owned two-slot Save/Load table.
    // Free position storage before pointer storage; pointees are borrowed.
    engine::modes::Destroy_Positions(&Vectors);
    engine::modes::Delete_Object_Pointers(&Objects,0);
}
REIMPL_DESTRUCTOR(0x1404ec7f0, TeamDataPackClass);

namespace {

// Micro 6 and micro 0x13 save the id stored in the object pointer (dword at
// +0x11c); a null pointer saves 0. The original reads it before the micro
// chunk begins.
std::int32_t Object_Id_Or_Zero(const void* object) {
    if (object == nullptr) {
        return 0;
    }
    return *reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(object) + 0x11c);
}

// Micro 2 saves the id of the object that the Value_30 identity resolves to:
// the lookup 0x140396cb0 (a list at +0x2d0 of the first argument) returns an
// object whose pointer at +0x20 leads to an object whose dword at +0x20 is the
// id. Returns false when any step gives null.
bool Resolved_Object_Id(void* identity, std::int32_t index, std::int32_t* id) {
    if (identity == nullptr || index == -1) {
        return false;
    }
    void* found = static_cast<void*>(leaf::Vector_Element_Or_Null(identity, index));
    if (found == nullptr) {
        return false;
    }
    const auto* inner = *reinterpret_cast<const std::uint8_t* const*>(static_cast<const std::uint8_t*>(found) + 0x20);
    *id = *reinterpret_cast<const std::int32_t*>(inner + 0x20);
    return true;
}

}  // namespace

bool TeamDataPackClass::Save(ChunkWriterClass* writer) {
    // Every call runs and its result is ANDed in; the original has no early
    // return. Reads that can fault happen in the original's order: the
    // object pointers are dereferenced just before their micro chunk begins.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value_20, 4, nullptr);
    ok &= writer->Write(&Value_24, 4, nullptr);
    ok &= writer->Write(&Value_28, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_30, 8, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_44, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_45, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value_48, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    std::int32_t id_50 = Object_Id_Or_Zero(Value_50);
    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&id_50, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Value_60, 4, nullptr);
    ok &= writer->Write(&Value_64, 4, nullptr);
    ok &= writer->Write(&Value_68, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(9);
    ok &= writer->Write(&Vector_8c.X, 4, nullptr);
    ok &= writer->Write(&Vector_8c.Y, 4, nullptr);
    ok &= writer->Write(&Vector_8c.Z, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xa);
    ok &= writer->Write(&Vector_98.X, 4, nullptr);
    ok &= writer->Write(&Vector_98.Y, 4, nullptr);
    ok &= writer->Write(&Vector_98.Z, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xb);
    ok &= writer->Write(&Value_88, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xc);
    ok &= writer->Write(&Value_a4[0], 4, nullptr);
    ok &= writer->Write(&Value_a4[1], 4, nullptr);
    ok &= writer->Write(&Value_a4[2], 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xd);
    ok &= writer->Write(&Value_a4[3], 4, nullptr);
    ok &= writer->Write(&Value_a4[4], 4, nullptr);
    ok &= writer->Write(&Value_a4[5], 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xe);
    ok &= writer->Write(&Value_40, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x12);
    ok &= writer->Write(&Value_bd, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x10);
    ok &= writer->Write(&Value_bc, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x11);
    ok &= writer->Write(&Value_c0, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    std::int32_t id_58 = Object_Id_Or_Zero(Value_58);
    ok &= writer->Begin_Micro_Chunk(0x13);
    ok &= writer->Write(&id_58, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    // Micro 2 exists only when the Value_30 identity resolves; otherwise the
    // original skips the micro chunk entirely.
    std::int32_t id_30 = 0;
    if (Resolved_Object_Id(Value_30, Value_38, &id_30)) {
        ok &= writer->Begin_Micro_Chunk(2);
        ok &= writer->Write(&id_30, 4, nullptr);
        ok &= writer->End_Micro_Chunk();
    }

    ok &= writer->End_Chunk();

    ok &= writer->Begin_Chunk(0);

    // Nested chunk 0xf: one 8-byte micro per GameObject reference. The count
    // is read before the chunk begins, as in the original.
    const std::int32_t object_count = Objects.ActiveCount;
    ok &= writer->Begin_Chunk(0xf);
    for (std::int32_t i = 0; i < object_count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Objects.Vector[i], 8, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();

    // Nested chunk 8: one 12-byte micro per Vector3.
    const std::int32_t vector_count = Vectors.ActiveCount;
    ok &= writer->Begin_Chunk(8);
    for (std::int32_t i = 0; i < vector_count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Vectors.Vector[i], 12, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1404ece10, TeamDataPackClass, Save);

bool TeamDataPackClass::Load(ChunkReaderClass* reader) {
    // Matches the original's loop structure: a failed read clears `ok` but the
    // loop keeps going; unknown chunk and micro ids are skipped silently.
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        const std::uint32_t chunk_id = reader->Cur_Chunk_Id();
        if (chunk_id == 0) {
            // Nested chunks 8 and 0xf; other nested ids are skipped.
            bool sub_open = reader->Open_Chunk();
            while (sub_open) {
                const std::uint32_t sub_id = reader->Cur_Chunk_Id();
                if (sub_id == 8) {
                    // Micro 4: one Vector3 (12 bytes), appended to Vectors. A
                    // failed read stops the appends for the rest of this chunk.
                    bool micro_ok = true;
                    bool micro_open = reader->Open_Micro_Chunk();
                    while (micro_open) {
                        if (reader->Cur_Micro_Chunk_Id() == 4) {
                            TeamVector3 point{};
                            micro_ok &= reader->Read(&point, 12, nullptr);
                            if (micro_ok) {
                                // Growth: when ActiveCount reaches VectorMax the
                                // capacity becomes VectorMax + max(VectorMax / 10,
                                // 10), with the magic-multiply division as in the
                                // original (0x14019f6a0 set-capacity, not recovered).
                                if (Vectors.ActiveCount >= Vectors.VectorMax) {
                                    const std::int32_t max = Vectors.VectorMax;
                                    const std::int64_t product = static_cast<std::int64_t>(0x66666667) * max;
                                    std::int32_t extra = static_cast<std::int32_t>(product >> 32) >> 2;
                                    extra += static_cast<std::int32_t>(static_cast<std::uint32_t>(extra) >> 31);
                                    if (extra < 10) {
                                        extra = 10;
                                    }
                                    const auto new_max = static_cast<std::int32_t>(
                                        static_cast<std::uint32_t>(extra) + static_cast<std::uint32_t>(max));
                                    leaf::Resize_Vector3_Vector_CE(static_cast<void*>(&Vectors), new_max, '\0', '\x01');
                                }
                                Vectors.Vector[Vectors.ActiveCount] = point;
                                ++Vectors.ActiveCount;
                            }
                        }
                        reader->Close_Micro_Chunk();
                        micro_open = reader->Open_Micro_Chunk();
                    }
                    ok &= micro_ok;
                } else if (sub_id == 0xf) {
                    // The GameObject list is loaded by the original chunk loader
                    // (0x14033f6e0). Each element is then queued for a reference
                    // fix-up only when the load succeeded.
                    const bool loaded = Load_Game_Object_References(reader, &Objects);
                    if (loaded) {
                        for (std::int32_t i = 0; i < Objects.ActiveCount; ++i) {
                            foundation::enqueue_reference_fixup(
                                reinterpret_cast<std::uint64_t>(&Objects.Vector[i]),
                                reinterpret_cast<std::uint64_t>(Objects.Vector[i]), 0, 0);
                        }
                    }
                    ok &= loaded;
                }
                reader->Close_Chunk();
                sub_open = reader->Open_Chunk();
            }
        } else if (chunk_id == 1) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                    case 0:
                        ok &= reader->Read(&Value_20, 4, nullptr);
                        ok &= reader->Read(&Value_24, 4, nullptr);
                        ok &= reader->Read(&Value_28, 4, nullptr);
                        break;
                    case 1:
                        ok &= reader->Read(&Value_30, 8, nullptr);
                        if (Value_30 != nullptr) {
                            foundation::enqueue_reference_fixup(
                                reinterpret_cast<std::uint64_t>(&Value_30),
                                reinterpret_cast<std::uint64_t>(Value_30), 0, 0);
                        }
                        break;
                    case 2:
                        // The id is read but not used (the original ignores the result).
                        reader->Read(&Value_3c, 4, nullptr);
                        break;
                    case 3:
                        reader->Read(&Value_44, 1, nullptr);
                        break;
                    case 4:
                        reader->Read(&Value_45, 1, nullptr);
                        break;
                    case 5:
                        reader->Read(&Value_48, 4, nullptr);
                        break;
                    case 6: {
                        // Reads the id and looks up the object (0 when unset).
                        std::int32_t target_id = -1;
                        ok &= reader->Read(&target_id, 4, nullptr);
                        Value_50 = target_id != 0
                                       ? static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), target_id))
                                       : nullptr;
                        break;
                    }
                    case 7:
                        ok &= reader->Read(&Value_60, 4, nullptr);
                        ok &= reader->Read(&Value_64, 4, nullptr);
                        ok &= reader->Read(&Value_68, 4, nullptr);
                        break;
                    case 9:
                        ok &= reader->Read(&Vector_8c.X, 4, nullptr);
                        ok &= reader->Read(&Vector_8c.Y, 4, nullptr);
                        ok &= reader->Read(&Vector_8c.Z, 4, nullptr);
                        break;
                    case 0xa:
                        ok &= reader->Read(&Vector_98.X, 4, nullptr);
                        ok &= reader->Read(&Vector_98.Y, 4, nullptr);
                        ok &= reader->Read(&Vector_98.Z, 4, nullptr);
                        break;
                    case 0xb:
                        reader->Read(&Value_88, 4, nullptr);
                        break;
                    case 0xc:
                        ok &= reader->Read(&Value_a4[0], 4, nullptr);
                        ok &= reader->Read(&Value_a4[1], 4, nullptr);
                        ok &= reader->Read(&Value_a4[2], 4, nullptr);
                        break;
                    case 0xd:
                        ok &= reader->Read(&Value_a4[3], 4, nullptr);
                        ok &= reader->Read(&Value_a4[4], 4, nullptr);
                        ok &= reader->Read(&Value_a4[5], 4, nullptr);
                        break;
                    case 0xe:
                        reader->Read(&Value_40, 4, nullptr);
                        break;
                    case 0x10:
                        reader->Read(&Value_bc, 1, nullptr);
                        break;
                    case 0x11:
                        reader->Read(&Value_c0, 4, nullptr);
                        break;
                    case 0x12:
                        reader->Read(&Value_bd, 1, nullptr);
                        break;
                    case 0x13: {
                        std::int32_t target_id = -1;
                        ok &= reader->Read(&target_id, 4, nullptr);
                        Value_58 = target_id != 0
                                       ? static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), target_id))
                                       : nullptr;
                        break;
                    }
                    default:
                        // Micro 8 and 0xf do nothing; other ids are skipped.
                        break;
                }
                reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1404ec840, TeamDataPackClass, Load);
