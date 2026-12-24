#include "game/modes/mode_vectors.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"

#include <windows.h>

#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"

namespace {

// Storage release done inline by the original for the GameObject vector at
// +0x08 (and again after it). A block with the sign bit of the capacity word
// set came from GetProcessHeap; otherwise it came from operator new. Only the
// IsAllocated bit survives in the capacity word.
void Free_Vector_Storage(GameObjectVectorClass& vector) {
    engine::modes::Delete_Object_Pointers(&vector,0);
}

// Reference fixup (0x1401fe4a0) for a saved GameObject pointer: the original
// passes (slot, value, 0, 0) and ignores the returned record index.
void Enqueue_Reference_Fixup(void* slot, void* value) {
    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(slot), reinterpret_cast<std::uint64_t>(value),
                                        0, 0);
}

// After a successful GameObject vector load, every element is fixed up in
// order. The count and base are re-read on each pass, as the original does.
void Fix_Up_Game_Object_Vector(GameObjectVectorClass& vector) {
    for (int i = 0; i < vector.ActiveCount; ++i) {
        Enqueue_Reference_Fixup(&vector.Vector[i], vector.Vector[i]);
    }
}

// 0x1404edaa0: chunk 1 body. Micro chunks 1 to 0x13 in a switch; ids outside
// the table (0, 0x14 and up, and 5, 6, 9, 0xb inside it) are skipped. Reads
// whose result the original drops are called without combining it.
bool Load_Chunk_1(TransportDataPackClass& self, ChunkReaderClass* reader) {
    bool ok = true;
    if (!reader->Open_Micro_Chunk()) {
        return ok;
    }
    do {
        switch (reader->Cur_Micro_Chunk_Id()) {
            case 1:
                // The wide string result is not combined (the original ignores it).
                reader->Read_WString(reinterpret_cast<std::wstring*>(&self.Name_Buffer[0]), nullptr);
                break;
            case 2:
                ok &= reader->Read(&self.Value_40, sizeof(self.Value_40), nullptr);
                if (self.Value_40 != 0) {
                    Enqueue_Reference_Fixup(&self.Value_40, reinterpret_cast<void*>(self.Value_40));
                }
                break;
            case 3: {
                // The saved id is read into a local. If the read fails the
                // original uses whatever the stack slot held; here it is zero.
                std::int32_t target_id = 0;
                reader->Read(&target_id, sizeof(target_id), nullptr);
                if (target_id == 0) {
                    self.Target_48 = nullptr;
                } else {
                    self.Target_48 = static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), target_id));
                }
                break;
            }
            case 4:
                reader->Read(&self.Value_50, sizeof(self.Value_50), nullptr);
                break;
            case 7:
                reader->Read(&self.Value_68, sizeof(self.Value_68), nullptr);
                break;
            case 8:
                ok &= reader->Read(&self.Value_70, sizeof(self.Value_70), nullptr);
                if (self.Value_70 != 0) {
                    Enqueue_Reference_Fixup(&self.Value_70, reinterpret_cast<void*>(self.Value_70));
                }
                break;
            case 0xa:
                reader->Read(&self.Value_90, sizeof(self.Value_90), nullptr);
                break;
            case 0xc:
                reader->Read(&self.Value_b8, sizeof(self.Value_b8), nullptr);
                break;
            case 0xd:
                reader->Read(&self.Value_bc, sizeof(self.Value_bc), nullptr);
                break;
            case 0xe:
                reader->Read(&self.Value_bd, sizeof(self.Value_bd), nullptr);
                break;
            case 0xf:
                reader->Read(&self.Scale_c0, sizeof(self.Scale_c0), nullptr);
                break;
            case 0x10:
                reader->Read(&self.Scale_c4, sizeof(self.Scale_c4), nullptr);
                break;
            case 0x11:
                reader->Read(&self.Value_c8, sizeof(self.Value_c8), nullptr);
                break;
            case 0x12:
                reader->Read(&self.Value_c9, sizeof(self.Value_c9), nullptr);
                break;
            case 0x13:
                // Two dwords read by 0x1404ad3d0 (both reads run; results combined).
                ok &= reader->Read(&self.Value_60, sizeof(self.Value_60), nullptr);
                ok &= reader->Read(&self.Value_64, sizeof(self.Value_64), nullptr);
                break;
            default:
                break;
        }
        reader->Close_Micro_Chunk();
    } while (reader->Open_Micro_Chunk());
    return ok;
}

// 0x1404edd00 helper for micro 0x13 (0x1404ad430): two dwords at +0x60.
bool Save_Pair_60(TransportDataPackClass& self, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Micro_Chunk(0x13);
    ok &= writer->Write(&self.Value_60, sizeof(self.Value_60), nullptr);
    ok &= writer->Write(&self.Value_64, sizeof(self.Value_64), nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}

}  // namespace

TransportDataPackClass::TransportDataPackClass() {

    // +0x08: empty GameObject vector, capacity word 0x80000000.
    engine::modes::Install_Vector_Table(&Objects,engine::modes::Vector_Kind::Object_Pointers);
    Objects.Vector = nullptr;
    Objects.ActiveCount = 0;
    Objects.VectorMax = 0;
    Objects.IsAllocated = -1;

    // +0x20: empty wide string. The original writes a zero qword at the
    // buffer and capacity 7 (small buffer); size 0 is at +0x30.
    Name_Buffer[0] = 0;
    Name_Size = 0;
    Name_Capacity = 7;

    Value_40 = 0;
    Target_48 = nullptr;
    Value_50 = 0;
    Value_58 = 0;
    Value_60 = 0;
    Value_64 = 0;
    Value_68 = 0;
    Value_70 = 0;
    Entries[0] = 0;
    Entries[1] = 0;
    Entries[2] = 0;
    Value_90 = 0;

    engine::production::Install_Reinforcements_Unloaded_Table(&Subobject_VTable);

    // +0xa0: empty GameObject vector with IsAllocated clear.
    engine::modes::Install_Vector_Table(&Second,engine::modes::Vector_Kind::Object_Pointers);
    Second.Vector = nullptr;
    Second.ActiveCount = 0;
    Second.VectorMax = 0;
    Second.IsAllocated = 0;

    // The original writes these as words (two bytes each).
    Value_b8 = 0;
    Value_bc = 0;
    Value_bd = 0;
    Scale_c0 = 1.0f;
    Scale_c4 = 2.0f;
    Value_c8 = 0;
    Value_c9 = 0;
}
REIMPL_CONSTRUCTOR(0x1404ed470, TransportDataPackClass);

TransportDataPackClass::~TransportDataPackClass() {

    // +0x08 storage is released first, then the string, then +0xa0.
    Free_Vector_Storage(Objects);

    Name_Size = 0;
    // Clears the first character; the buffer is at +0x20 unless the capacity
    // is above 7 (heap block, pointer stored at +0x20).
    void* chars = (Name_Capacity > 7)
                      ? reinterpret_cast<void*>(Name_Buffer[0])
                      : static_cast<void*>(&Name_Buffer[0]);
    *static_cast<std::uint16_t*>(chars) = 0;
    Value_40 = 0;
    Target_48 = nullptr;
    engine::modes::Delete_Object_Pointers(&Second,0);

    engine::production::Install_Signal_Data_Table(&Subobject_VTable);
    statics::Tidy_Vector<0xc>(reinterpret_cast<std::uint8_t**>(&Entries[0]));  // 0x1401415b0
    // The wide string's tidy helper frees the heap block if one exists.
    leaf::Tidy_WString_Member_Entry(static_cast<void*>(&Name_Buffer[0]));

    engine::modes::Install_Vector_Table(&Objects,engine::modes::Vector_Kind::Object_Pointers);
    Free_Vector_Storage(Objects);
}
REIMPL_DESTRUCTOR(0x1404ed540, TransportDataPackClass);

bool TransportDataPackClass::Save(ChunkWriterClass* writer) {
    // Before any chunk is written, the original reads dword +0x11c of the
    // object at +0x48 when that pointer is non-null; otherwise the id is 0.
    std::int32_t target_id = 0;
    if (Target_48 != nullptr) {
        target_id = *reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(Target_48) + 0x11c);
    }

    // Every call runs and the results are combined; the original has no early
    // return, so one accumulator gives the same result as its separate ones.
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Chunk(0);

    // Child 0: Objects, one micro 4 per reference.
    const std::int32_t object_count = Objects.ActiveCount;
    for (std::int32_t i = 0; i < object_count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Objects.Vector[i], sizeof(Objects.Vector[i]), nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();

    // Child 9: Entries, one micro 3 per 12-byte record. The count is
    // (end - begin) / 12 with signed division.
    const std::uint32_t entry_count = static_cast<std::uint32_t>(
        static_cast<std::int64_t>(Entries[1] - Entries[0]) / 12);
    ok &= writer->Begin_Chunk(9);
    for (std::uint32_t i = 0; i < entry_count; ++i) {
        const std::uint64_t offset = std::uint64_t{i} * 12;
        ok &= writer->Begin_Micro_Chunk(3);
        ok &= writer->Write(reinterpret_cast<const void*>(Entries[0] + offset), 12, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();

    // Child 0xb: Second, one micro 4 per reference.
    const std::int32_t second_count = Second.ActiveCount;
    ok &= writer->Begin_Chunk(0xb);
    for (std::int32_t i = 0; i < second_count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Second.Vector[i], sizeof(Second.Vector[i]), nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();   // closes 0xb
    ok &= writer->End_Chunk();   // closes the outer chunk 0

    // Chunk 1: micro chunks.
    ok &= writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(1);
    // Name: the inline buffer, or the heap pointer when the capacity is 8 or more.
    const wchar_t* name_text = (Name_Capacity >= 8)
                                   ? reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(Name_Buffer[0]))
                                   : reinterpret_cast<const wchar_t*>(&Name_Buffer[0]);
    ok &= writer->Write_WString(name_text, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_40, sizeof(Value_40), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&target_id, sizeof(target_id), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_50, sizeof(Value_50), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= Save_Pair_60(*this, writer);

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Value_68, sizeof(Value_68), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xa);
    ok &= writer->Write(&Value_90, sizeof(Value_90), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&Value_70, sizeof(Value_70), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xc);
    ok &= writer->Write(&Value_b8, sizeof(Value_b8), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xd);
    ok &= writer->Write(&Value_bc, sizeof(Value_bc), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xe);
    ok &= writer->Write(&Value_bd, sizeof(Value_bd), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0xf);
    ok &= writer->Write(&Scale_c0, sizeof(Scale_c0), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x10);
    ok &= writer->Write(&Scale_c4, sizeof(Scale_c4), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x11);
    ok &= writer->Write(&Value_c8, sizeof(Value_c8), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(0x12);
    ok &= writer->Write(&Value_c9, sizeof(Value_c9), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}

bool TransportDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    if (!reader->Open_Chunk()) {
        return ok;
    }
    do {
        const std::uint32_t chunk_id = reader->Cur_Chunk_Id();
        if (chunk_id == 0) {
            // Child chunks of chunk 0: 0 = Objects, 9 = Entries, 0xb = Second.
            if (reader->Open_Chunk()) {
                do {
                    switch (reader->Cur_Chunk_Id()) {
                        case 0: {
                            const bool loaded = Load_Game_Object_References(reader, &Objects);
                            if (loaded) {
                                Fix_Up_Game_Object_Vector(Objects);
                            }
                            ok &= loaded;
                            break;
                        }
                        case 9: {
                            // Entries: cleared (end = begin), then each micro 3
                            // record is appended. The record is pushed only while
                            // every read in this chunk has succeeded.
                            Entries[1] = Entries[0];
                            bool entry_ok = true;
                            if (reader->Open_Micro_Chunk()) {
                                do {
                                    if (reader->Cur_Micro_Chunk_Id() == 3) {
                                        float record[3] = {0.0f, 0.0f, 0.0f};
                                        entry_ok &= reader->Read(record, 12, nullptr);
                                        if (entry_ok) {
                                            if (Entries[1] == Entries[2]) {
                                                leaf::Insert_Triple_Vector_TB(&Entries[0],
                                                                   reinterpret_cast<void*>(Entries[1]), record);
                                            } else {
                                                float* slot = reinterpret_cast<float*>(Entries[1]);
                                                slot[0] = record[0];
                                                slot[1] = record[1];
                                                slot[2] = record[2];
                                                Entries[1] += 12;
                                            }
                                        }
                                    }
                                    reader->Close_Micro_Chunk();
                                } while (reader->Open_Micro_Chunk());
                            }
                            ok &= entry_ok;
                            break;
                        }
                        case 0xb: {
                            const bool loaded = Load_Game_Object_References(reader, &Second);
                            if (loaded) {
                                Fix_Up_Game_Object_Vector(Second);
                            }
                            ok &= loaded;
                            break;
                        }
                        default:
                            break;
                    }
                    reader->Close_Chunk();
                } while (reader->Open_Chunk());
            }
        } else if (chunk_id == 1) {
            ok &= Load_Chunk_1(*this, reader);
        }
        reader->Close_Chunk();
    } while (reader->Open_Chunk());
    return ok;
}
REIMPL_METHOD(0x1404edd00, TransportDataPackClass, Save);
REIMPL_METHOD(0x1404ed840, TransportDataPackClass, Load);
