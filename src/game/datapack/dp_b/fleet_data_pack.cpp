#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/modes/mode_vectors.hpp"
#include <cstring>
#include <new>

FleetDataPackClass::FleetDataPackClass() {
    // Begin the union member's lifetime without changing the original's unused
    // inline-string bytes at +0x28. The field helper preserves every other gap.
    unsigned char retained[8];
    auto* unused = reinterpret_cast<unsigned char*>(this) + 0x28;
    std::memcpy(retained, unused, sizeof retained);
    ::new (static_cast<void*>(&Name)) std::wstring();
    std::memcpy(unused, retained, sizeof retained);
    leaf::Initialize_FleetDataPack_Fields(this);
    engine::modes::Install_Vector_Table(&Objects, engine::modes::Vector_Kind::Object_Pointers);
    // The compiler-owned primary table retains Save and Load, plus native RTTI.
}

FleetDataPackClass::~FleetDataPackClass() {
    foundation::free_dynamic_vector_storage(&Objects);
    Name.clear();
    Saved_40 = 0;
    Saved_48 = Saved_4c = -2;
    Saved_50 = 0;
    Saved_64 = Saved_68 = 0; // Original qword+0x64 leaves Saved_60 unchanged.
    Type = nullptr;
    Saved_80 = 0;
    leaf::Tidy_WString_Member_Entry(&Name);
    engine::modes::Install_Vector_Table(&Objects, engine::modes::Vector_Kind::Object_Pointers);
    foundation::free_dynamic_vector_storage(&Objects);
}
REIMPL_DESTRUCTOR(0x140552970, FleetDataPackClass);

bool FleetDataPackClass::Save(ChunkWriterClass* writer) {
    const std::uint32_t type_id = Type ? Type->Identifier : 0;
    bool ok = writer->Begin_Chunk(0);
    const auto count = Objects.ActiveCount; // Snapshot before second Begin_Chunk.
    ok &= writer->Begin_Chunk(0);
    for (std::int32_t i = 0; i < count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Objects.Vector[i], 8, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write_WString(Name.c_str(), nullptr);
    ok &= writer->End_Micro_Chunk();
    const auto write_micro = [&](std::uint8_t id, const void* value, std::int32_t bytes) {
        ok &= writer->Begin_Micro_Chunk(id);
        ok &= writer->Write(value, bytes, nullptr);
        ok &= writer->End_Micro_Chunk();
    };
    write_micro(2, &Saved_40, 8);
    write_micro(11, &Saved_48, 4);
    write_micro(12, &Saved_4c, 4);
    write_micro(3, &Saved_50, 8);
    write_micro(5, &Saved_60, 4);
    write_micro(10, &Saved_64, 4);
    write_micro(6, &Saved_68, 4);
    write_micro(7, &type_id, 4);
    write_micro(8, &Saved_78, 4);
    write_micro(9, &Flag_7c, 1);
    write_micro(13, &Flag_7d, 1);
    write_micro(14, &Saved_80, 8);
    write_micro(15, &Flag_94, 1);
    write_micro(16, &Flag_95, 1);
    write_micro(17, &Flag_96, 1);
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140552e10, FleetDataPackClass, Save);

bool FleetDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: {
            bool vectors_ok = true;
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 0) {
                    const bool loaded = Load_Game_Object_References(reader, &Objects);
                    if (loaded) {
                        // Count/base are reloaded after each fixup registration.
                        for (std::int32_t i = 0; i < Objects.ActiveCount; ++i) {
                            foundation::enqueue_reference_fixup(
                                reinterpret_cast<std::uint64_t>(&Objects.Vector[i]),
                                reinterpret_cast<std::uint64_t>(Objects.Vector[i]), 0, 0);
                        }
                    }
                    vectors_ok &= loaded;
                }
                reader->Close_Chunk();
            }
            ok &= vectors_ok;
            break;
        }
        case 1:
            ok &= Load_Metadata(reader) != 0;
            break;
        default:
            break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140552a70, FleetDataPackClass, Load);

std::uint32_t FleetDataPackClass::Load_Metadata(ChunkReaderClass* reader) {
    bool ok = true;
    const auto read_reference = [&](std::uint64_t& value) {
        ok &= reader->Read(&value, 8, nullptr);
        if (value != 0) foundation::enqueue_reference_fixup(
            reinterpret_cast<std::uint64_t>(&value), value, 0, 0);
    };
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 1: reader->Read_WString(&Name, nullptr); break;
        case 2: read_reference(Saved_40); break;
        case 3: read_reference(Saved_50); break;
        case 5: reader->Read(&Saved_60, 4, nullptr); break;
        case 6: reader->Read(&Saved_68, 4, nullptr); break;
        case 7: {
            // Original ignores read failure and leaves this local uninitialized.
            std::uint32_t id;
            reader->Read(&id, 4, nullptr);
            Type = id == 0 ? nullptr : static_cast<FleetTypeRecord*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), id));
            break;
        }
        case 8: reader->Read(&Saved_78, 4, nullptr); break;
        case 9: reader->Read(&Flag_7c, 1, nullptr); break;
        case 10: reader->Read(&Saved_64, 4, nullptr); break;
        case 11: reader->Read(&Saved_48, 4, nullptr); break;
        case 12: reader->Read(&Saved_4c, 4, nullptr); break;
        case 13: reader->Read(&Flag_7d, 1, nullptr); break;
        case 14: read_reference(Saved_80); break;
        case 15: reader->Read(&Flag_94, 1, nullptr); break;
        case 16: reader->Read(&Flag_95, 1, nullptr); break;
        case 17: reader->Read(&Flag_96, 1, nullptr); break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    return ok ? 1u : 0u;
}
REIMPL_METHOD(0x140552b90, FleetDataPackClass, Load_Metadata);
