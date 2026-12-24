#include "game/visibility/grid.hpp"
#include <memory>
#include <stdexcept>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_fp/leaf_api_fp.hpp"
#include "game/players/index_lookup.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_container_cleanup.hpp"
// Recovery group mz. Original names are unknown unless an RTTI name is given.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
// Fields are named by their serialized micro-chunk IDs; the original member
// names are unknown. Each offset is established by the corresponding loader.
struct Environment_Micros {
    std::uint8_t Unused_0[0x10];
    std::uint32_t Micro_0;
    std::uint32_t Micro_1;
    std::uint32_t Micro_2[3];
    std::uint8_t Unused_24[0xc];
    std::uint32_t Micro_3;
    std::uint32_t Micro_4;
    std::uint32_t Micro_5;
    std::uint32_t Micro_6;
    std::uint32_t Micro_7;
    std::uint32_t Micro_8;
    std::uint32_t Micro_9;
    std::uint32_t Micro_10;
    std::uint32_t Micro_11;
    std::uint32_t Micro_12;
    std::uint32_t Micro_13;
    std::uint32_t Micro_14;
    std::uint32_t Micro_15;
    std::uint32_t Micro_16;
    std::uint32_t Micro_17;
    std::uint32_t Micro_18;
    std::uint32_t Micro_19;
    std::uint32_t Micro_20;
    std::uint32_t Micro_21;
    std::uint32_t Micro_22[3];
    std::uint32_t Micro_40;
    std::uint8_t Micro_23;
    std::uint8_t Unused_8D[0x3];
    std::uint32_t Micro_24;
    std::uint8_t Unused_94[0x4];
    std::uint32_t Micro_25;
    std::uint32_t Micro_26;
    std::uint32_t Micro_41;
    std::uint32_t Micro_27;
    std::uint32_t Micro_34;
    std::uint32_t Micro_35;
    std::uint32_t Micro_37;
    std::uint32_t Micro_36;
    std::uint32_t Micro_38;
    std::uint32_t Micro_39[3];
    std::uint8_t Unused_C8[0x30];
    std::uint32_t Micro_29;
    std::uint32_t Micro_30;
    std::uint32_t Micro_31;
    std::uint32_t Micro_32;
    std::uint32_t Micro_33;
    std::uint8_t Unused_10C[0x2];
    std::uint8_t Micro_28;
};
static_assert(offsetof(Environment_Micros, Micro_0) == 0x10);
static_assert(offsetof(Environment_Micros, Micro_1) == 0x14);
static_assert(offsetof(Environment_Micros, Micro_2) == 0x18);
static_assert(offsetof(Environment_Micros, Micro_3) == 0x30);
static_assert(offsetof(Environment_Micros, Micro_4) == 0x34);
static_assert(offsetof(Environment_Micros, Micro_5) == 0x38);
static_assert(offsetof(Environment_Micros, Micro_6) == 0x3c);
static_assert(offsetof(Environment_Micros, Micro_7) == 0x40);
static_assert(offsetof(Environment_Micros, Micro_8) == 0x44);
static_assert(offsetof(Environment_Micros, Micro_9) == 0x48);
static_assert(offsetof(Environment_Micros, Micro_10) == 0x4c);
static_assert(offsetof(Environment_Micros, Micro_11) == 0x50);
static_assert(offsetof(Environment_Micros, Micro_12) == 0x54);
static_assert(offsetof(Environment_Micros, Micro_13) == 0x58);
static_assert(offsetof(Environment_Micros, Micro_14) == 0x5c);
static_assert(offsetof(Environment_Micros, Micro_15) == 0x60);
static_assert(offsetof(Environment_Micros, Micro_16) == 0x64);
static_assert(offsetof(Environment_Micros, Micro_17) == 0x68);
static_assert(offsetof(Environment_Micros, Micro_18) == 0x6c);
static_assert(offsetof(Environment_Micros, Micro_19) == 0x70);
static_assert(offsetof(Environment_Micros, Micro_20) == 0x74);
static_assert(offsetof(Environment_Micros, Micro_21) == 0x78);
static_assert(offsetof(Environment_Micros, Micro_22) == 0x7c);
static_assert(offsetof(Environment_Micros, Micro_40) == 0x88);
static_assert(offsetof(Environment_Micros, Micro_23) == 0x8c);
static_assert(offsetof(Environment_Micros, Micro_24) == 0x90);
static_assert(offsetof(Environment_Micros, Micro_25) == 0x98);
static_assert(offsetof(Environment_Micros, Micro_26) == 0x9c);
static_assert(offsetof(Environment_Micros, Micro_41) == 0xa0);
static_assert(offsetof(Environment_Micros, Micro_27) == 0xa4);
static_assert(offsetof(Environment_Micros, Micro_34) == 0xa8);
static_assert(offsetof(Environment_Micros, Micro_35) == 0xac);
static_assert(offsetof(Environment_Micros, Micro_37) == 0xb0);
static_assert(offsetof(Environment_Micros, Micro_36) == 0xb4);
static_assert(offsetof(Environment_Micros, Micro_38) == 0xb8);
static_assert(offsetof(Environment_Micros, Micro_39) == 0xbc);
static_assert(offsetof(Environment_Micros, Micro_29) == 0xf8);
static_assert(offsetof(Environment_Micros, Micro_30) == 0xfc);
static_assert(offsetof(Environment_Micros, Micro_31) == 0x100);
static_assert(offsetof(Environment_Micros, Micro_32) == 0x104);
static_assert(offsetof(Environment_Micros, Micro_33) == 0x108);
static_assert(offsetof(Environment_Micros, Micro_28) == 0x10e);
struct Reference_Micros {
    std::uint32_t Micro_0[3];
    std::uint32_t Micro_4[3];
    std::uint32_t Micro_14[3];
    std::uint32_t Micro_3;
    std::uint64_t Micro_1;
    std::uint64_t Micro_2;
    std::uint32_t Micro_12;
    std::uint32_t Micro_10;
    std::uint32_t Micro_11;
    std::uint32_t Micro_5;
    std::uint32_t Micro_8;
    std::uint32_t Micro_13;
    std::uint32_t Micro_16;
    std::uint32_t Micro_9;
    std::uint32_t Micro_20;
    std::uint8_t Micro_6;
    std::uint8_t Micro_7;
    std::uint8_t Unused_5E[0x1];
    std::uint8_t Micro_15;
    std::uint8_t Micro_17;
    std::uint8_t Micro_18;
    std::uint8_t Micro_19;
    std::uint8_t Micro_21;
};
static_assert(offsetof(Reference_Micros, Micro_0) == 0x0);
static_assert(offsetof(Reference_Micros, Micro_4) == 0xc);
static_assert(offsetof(Reference_Micros, Micro_14) == 0x18);
static_assert(offsetof(Reference_Micros, Micro_3) == 0x24);
static_assert(offsetof(Reference_Micros, Micro_1) == 0x28);
static_assert(offsetof(Reference_Micros, Micro_2) == 0x30);
static_assert(offsetof(Reference_Micros, Micro_12) == 0x38);
static_assert(offsetof(Reference_Micros, Micro_10) == 0x3c);
static_assert(offsetof(Reference_Micros, Micro_11) == 0x40);
static_assert(offsetof(Reference_Micros, Micro_5) == 0x44);
static_assert(offsetof(Reference_Micros, Micro_8) == 0x48);
static_assert(offsetof(Reference_Micros, Micro_13) == 0x4c);
static_assert(offsetof(Reference_Micros, Micro_16) == 0x50);
static_assert(offsetof(Reference_Micros, Micro_9) == 0x54);
static_assert(offsetof(Reference_Micros, Micro_20) == 0x58);
static_assert(offsetof(Reference_Micros, Micro_6) == 0x5c);
static_assert(offsetof(Reference_Micros, Micro_7) == 0x5d);
static_assert(offsetof(Reference_Micros, Micro_15) == 0x5f);
static_assert(offsetof(Reference_Micros, Micro_17) == 0x60);
static_assert(offsetof(Reference_Micros, Micro_18) == 0x61);
static_assert(offsetof(Reference_Micros, Micro_19) == 0x62);
static_assert(offsetof(Reference_Micros, Micro_21) == 0x63);
struct Registered_Micros {
    std::uint32_t Micro_5;
    std::uint32_t Micro_6[2];
    std::uint32_t Micro_7[2];
    std::uint32_t Micro_8;
    std::uint32_t Micro_9;
    std::uint32_t Micro_10;
    std::uint32_t Micro_11[2];
    std::uint32_t Micro_0[4];
    std::uint32_t Micro_1[4];
    std::uint32_t Micro_2[4];
    std::uint32_t Micro_3;
};
static_assert(offsetof(Registered_Micros, Micro_5) == 0x0);
static_assert(offsetof(Registered_Micros, Micro_6) == 0x4);
static_assert(offsetof(Registered_Micros, Micro_7) == 0xc);
static_assert(offsetof(Registered_Micros, Micro_8) == 0x14);
static_assert(offsetof(Registered_Micros, Micro_9) == 0x18);
static_assert(offsetof(Registered_Micros, Micro_10) == 0x1c);
static_assert(offsetof(Registered_Micros, Micro_11) == 0x20);
static_assert(offsetof(Registered_Micros, Micro_0) == 0x28);
static_assert(offsetof(Registered_Micros, Micro_1) == 0x38);
static_assert(offsetof(Registered_Micros, Micro_2) == 0x48);
static_assert(offsetof(Registered_Micros, Micro_3) == 0x58);
struct Record52 {
    std::uint32_t Identities[10];
    std::uint32_t Micro_16;
    std::uint8_t Micro_17;
    std::uint8_t Unused_2D[0x3];
    std::uint32_t Micro_29;
};
static_assert(offsetof(Record52, Identities) == 0x0);
static_assert(offsetof(Record52, Micro_16) == 0x28);
static_assert(offsetof(Record52, Micro_17) == 0x2c);
static_assert(offsetof(Record52, Micro_29) == 0x30);
static_assert(sizeof(Record52) == 0x34);
struct Record52_Owner {
    std::uint8_t Unused_0[0x540];
    void* Record_Lists;
};
static_assert(offsetof(Record52_Owner, Record_Lists) == 0x540);

std::uint8_t Read_Field(ChunkReaderClass* reader, void* field, std::int32_t bytes) {
    return static_cast<std::uint8_t>(reader->Read(field, bytes, nullptr));
}
void Fix_Reference(std::uint64_t* field) {
    if (*field != 0) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(field), *field, 0, 0);
}
} // namespace

namespace leaf {
// Jump table 0x1402ced80: only the two triples contribute read status.
std::uint32_t Load_Environment_Micros_MZ(void* object, void* input) {
    auto* self = static_cast<Environment_Micros*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0: Read_Field(reader, &self->Micro_0, 4); break;
        case 1: Read_Field(reader, &self->Micro_1, 4); break;
        case 3: Read_Field(reader, &self->Micro_3, 4); break;
        case 4: Read_Field(reader, &self->Micro_4, 4); break;
        case 5: Read_Field(reader, &self->Micro_5, 4); break;
        case 6: Read_Field(reader, &self->Micro_6, 4); break;
        case 7: Read_Field(reader, &self->Micro_7, 4); break;
        case 8: Read_Field(reader, &self->Micro_8, 4); break;
        case 9: Read_Field(reader, &self->Micro_9, 4); break;
        case 10: Read_Field(reader, &self->Micro_10, 4); break;
        case 11: Read_Field(reader, &self->Micro_11, 4); break;
        case 12: Read_Field(reader, &self->Micro_12, 4); break;
        case 13: Read_Field(reader, &self->Micro_13, 4); break;
        case 14: Read_Field(reader, &self->Micro_14, 4); break;
        case 15: Read_Field(reader, &self->Micro_15, 4); break;
        case 16: Read_Field(reader, &self->Micro_16, 4); break;
        case 17: Read_Field(reader, &self->Micro_17, 4); break;
        case 18: Read_Field(reader, &self->Micro_18, 4); break;
        case 19: Read_Field(reader, &self->Micro_19, 4); break;
        case 20: Read_Field(reader, &self->Micro_20, 4); break;
        case 21: Read_Field(reader, &self->Micro_21, 4); break;
        case 24: Read_Field(reader, &self->Micro_24, 4); break;
        case 25: Read_Field(reader, &self->Micro_25, 4); break;
        case 26: Read_Field(reader, &self->Micro_26, 4); break;
        case 27: Read_Field(reader, &self->Micro_27, 4); break;
        case 29: Read_Field(reader, &self->Micro_29, 4); break;
        case 30: Read_Field(reader, &self->Micro_30, 4); break;
        case 31: Read_Field(reader, &self->Micro_31, 4); break;
        case 32: Read_Field(reader, &self->Micro_32, 4); break;
        case 33: Read_Field(reader, &self->Micro_33, 4); break;
        case 34: Read_Field(reader, &self->Micro_34, 4); break;
        case 35: Read_Field(reader, &self->Micro_35, 4); break;
        case 36: Read_Field(reader, &self->Micro_36, 4); break;
        case 37: Read_Field(reader, &self->Micro_37, 4); break;
        case 38: Read_Field(reader, &self->Micro_38, 4); break;
        case 40: Read_Field(reader, &self->Micro_40, 4); break;
        case 41: Read_Field(reader, &self->Micro_41, 4); break;
        case 2:
            result &= Read_Field(reader, &self->Micro_2[0], 4);
            result &= Read_Field(reader, &self->Micro_2[1], 4);
            result &= Read_Field(reader, &self->Micro_2[2], 4);
            break;
        case 22:
            result &= Read_Field(reader, &self->Micro_22[0], 4);
            result &= Read_Field(reader, &self->Micro_22[1], 4);
            result &= Read_Field(reader, &self->Micro_22[2], 4);
            break;
        case 23: Read_Field(reader, &self->Micro_23, 1); break;
        case 28: Read_Field(reader, &self->Micro_28, 1); break;
        case 39: Read_Field(reader, self->Micro_39, 12); break;
        default: result = 0; break;
        }
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1402cea90, leaf::Load_Environment_Micros_MZ);

// Jump table 0x14058422c; references are queued even after a failed read.
std::uint32_t Load_Reference_Micros_MZ(void* object, void* input) {
    auto* self = static_cast<Reference_Micros*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 3: Read_Field(reader, &self->Micro_3, 4); break;
        case 5: Read_Field(reader, &self->Micro_5, 4); break;
        case 8: Read_Field(reader, &self->Micro_8, 4); break;
        case 9: Read_Field(reader, &self->Micro_9, 4); break;
        case 10: Read_Field(reader, &self->Micro_10, 4); break;
        case 11: Read_Field(reader, &self->Micro_11, 4); break;
        case 12: Read_Field(reader, &self->Micro_12, 4); break;
        case 13: Read_Field(reader, &self->Micro_13, 4); break;
        case 16: Read_Field(reader, &self->Micro_16, 4); break;
        case 20: Read_Field(reader, &self->Micro_20, 4); break;
        case 6: Read_Field(reader, &self->Micro_6, 1); break;
        case 7: Read_Field(reader, &self->Micro_7, 1); break;
        case 15: Read_Field(reader, &self->Micro_15, 1); break;
        case 17: Read_Field(reader, &self->Micro_17, 1); break;
        case 18: Read_Field(reader, &self->Micro_18, 1); break;
        case 19: Read_Field(reader, &self->Micro_19, 1); break;
        case 21: Read_Field(reader, &self->Micro_21, 1); break;
        case 0:
            result &= Read_Field(reader, &self->Micro_0[0], 4);
            result &= Read_Field(reader, &self->Micro_0[1], 4);
            result &= Read_Field(reader, &self->Micro_0[2], 4);
            break;
        case 4:
            result &= Read_Field(reader, &self->Micro_4[0], 4);
            result &= Read_Field(reader, &self->Micro_4[1], 4);
            result &= Read_Field(reader, &self->Micro_4[2], 4);
            break;
        case 1: result &= Read_Field(reader, &self->Micro_1, 8); Fix_Reference(&self->Micro_1); break;
        case 2: result &= Read_Field(reader, &self->Micro_2, 8); Fix_Reference(&self->Micro_2); break;
        case 14: Read_Field(reader, self->Micro_14, 12); break;
        default: result = 0; break;
        }
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140583f70, leaf::Load_Reference_Micros_MZ);

// Jump table 0x1406b455c. Failed identity reads are deliberately ignored.
std::uint32_t Load_Registered_Micros_MZ(void* object, void* input) {
    auto* self = static_cast<Registered_Micros*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint64_t saved = 0;
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0: result &= static_cast<std::uint8_t>(reimpl::original<bool (*)(void*, void*)>(0x140681140)(reader, self->Micro_0)); break;
        case 1: result &= static_cast<std::uint8_t>(reimpl::original<bool (*)(void*, void*)>(0x140681140)(reader, self->Micro_1)); break;
        case 2: result &= static_cast<std::uint8_t>(reimpl::original<bool (*)(void*, void*)>(0x140681140)(reader, self->Micro_2)); break;
        case 3: Read_Field(reader, &self->Micro_3, 4); break;
        case 5: Read_Field(reader, &self->Micro_5, 4); break;
        case 8: Read_Field(reader, &self->Micro_8, 4); break;
        case 9: Read_Field(reader, &self->Micro_9, 4); break;
        case 10: Read_Field(reader, &self->Micro_10, 4); break;
        case 6: {
            const auto first = Read_Field(reader, &self->Micro_6[0], 4);
            const auto second = Read_Field(reader, &self->Micro_6[1], 4);
            result &= first & second & 1;
            break;
        }
        case 7: {
            const auto first = Read_Field(reader, &self->Micro_7[0], 4);
            const auto second = Read_Field(reader, &self->Micro_7[1], 4);
            result &= first & second & 1;
            break;
        }
        case 11: {
            const auto first = Read_Field(reader, &self->Micro_11[0], 4);
            const auto second = Read_Field(reader, &self->Micro_11[1], 4);
            result &= first & second & 1;
            break;
        }
        case 4: Read_Field(reader, &saved, 8); break;
        default: result = 0; break;
        }
        reader->Close_Micro_Chunk();
    }
    result &= saved != 0;
    if (saved != 0) foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(object));
    return result;
}
REIMPL_REPLACE(0x1406b4360, leaf::Load_Registered_Micros_MZ);

// Jump table 0x1402b1cc4. The payload is registered before the list is checked.
std::uint32_t Load_Record52_MZ(void* object, void* input) {
    auto* self = static_cast<Record52_Owner*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    auto* record = static_cast<Record52*>(game_stl::Game_New(0x34));
    if (record != nullptr) {
        for (auto& identity : record->Identities) identity = 0x3fffff;
        record->Micro_16 = 0;
        record->Micro_17 = 0;
        record->Micro_29 = 0;
    }
    std::int32_t index = -1;
    std::uint64_t saved = 0;
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 13: Read_Field(reader, &index, 4); break;
        case 14: Read_Field(reader, &saved, 8); break;
        case 15: Read_Field(reader, record, 40); break;
        case 16: Read_Field(reader, &record->Micro_16, 4); break;
        case 17: Read_Field(reader, &record->Micro_17, 1); break;
        case 29: Read_Field(reader, &record->Micro_29, 4); break;
        default: result = 0; break;
        }
        reader->Close_Micro_Chunk();
    }
    if (saved != 0) {
        foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(record));
        struct Pointer_List {
            void* VTable;
            Record52** Data;
            std::int32_t Count;
            std::uint32_t Capacity_Flags;
        };
        static_assert(sizeof(Pointer_List) == 24);
        static_assert(offsetof(Pointer_List, Data) == 8);
        static_assert(offsetof(Pointer_List, Count) == 16);
        static_assert(offsetof(Pointer_List, Capacity_Flags) == 20);
        auto* list = static_cast<Pointer_List*>(self->Record_Lists) + index;
        if (list != nullptr) {
            const auto capacity = static_cast<std::int32_t>(list->Capacity_Flags << 1) >> 1;
            if (list->Count >= capacity) {
                const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
                Resize_Pointer_Vector_BV(list, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
            }
            list->Data[list->Count] = record;
            ++list->Count;
            return result;
        }
    }
    if (record != nullptr) game_stl::Game_Delete(record, 0x34);
    return 0;
}
REIMPL_REPLACE(0x1402b1ad0, leaf::Load_Record52_MZ);
} // namespace leaf

namespace {
// Serialized fields of the object loaded at 0x1404edaa0.
struct Indexed_Reference_Micros {
    std::uint8_t Unused00[0x20];
    game_stl::String Micro_1;
    std::uint64_t Micro_2;
    void* Indexed_Record;
    std::uint32_t Micro_4;
    std::uint8_t Unused54[0xc];
    std::int32_t Micro_19[2];
    std::uint32_t Micro_7;
    std::uint8_t Unused6C[4];
    std::uint64_t Micro_8;
    std::uint8_t Unused78[0x18];
    std::uint32_t Micro_10;
    std::uint8_t Unused94[0x24];
    std::uint32_t Micro_12;
    std::uint8_t Micro_13;
    std::uint8_t Micro_14;
    std::uint8_t UnusedBE[2];
    std::uint32_t Micro_15;
    std::uint32_t Micro_16;
    std::uint8_t Micro_17;
    std::uint8_t Micro_18;
};
static_assert(offsetof(Indexed_Reference_Micros, Micro_1) == 0x20);
static_assert(offsetof(Indexed_Reference_Micros, Micro_2) == 0x40);
static_assert(offsetof(Indexed_Reference_Micros, Indexed_Record) == 0x48);
static_assert(offsetof(Indexed_Reference_Micros, Micro_4) == 0x50);
static_assert(offsetof(Indexed_Reference_Micros, Micro_19) == 0x60);
static_assert(offsetof(Indexed_Reference_Micros, Micro_7) == 0x68);
static_assert(offsetof(Indexed_Reference_Micros, Micro_8) == 0x70);
static_assert(offsetof(Indexed_Reference_Micros, Micro_10) == 0x90);
static_assert(offsetof(Indexed_Reference_Micros, Micro_12) == 0xb8);
static_assert(offsetof(Indexed_Reference_Micros, Micro_13) == 0xbc);
static_assert(offsetof(Indexed_Reference_Micros, Micro_14) == 0xbd);
static_assert(offsetof(Indexed_Reference_Micros, Micro_15) == 0xc0);
static_assert(offsetof(Indexed_Reference_Micros, Micro_16) == 0xc4);
static_assert(offsetof(Indexed_Reference_Micros, Micro_17) == 0xc8);
static_assert(offsetof(Indexed_Reference_Micros, Micro_18) == 0xc9);
} // namespace
namespace leaf {
// Jump table 0x1404edca8. Unrecognized IDs leave the success byte alone.
std::uint32_t Load_Indexed_Reference_Micros_MZ(void* object, void* input) {
    auto* self = static_cast<Indexed_Reference_Micros*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 1:
            reader->Read_String(reinterpret_cast<std::string*>(&self->Micro_1), nullptr);
            break;
        case 2:
            result &= Read_Field(reader, &self->Micro_2, 8);
            Fix_Reference(&self->Micro_2);
            break;
        case 3: {
            // The original leaves this local uninitialized before Read, including
            // on a failed read. Taking its address preserves partial-read behavior.
            std::uint32_t id;
            Read_Field(reader, &id, 4);
            self->Indexed_Record = id == 0 ? nullptr : Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), id);
            break;
        }
        case 4: Read_Field(reader, &self->Micro_4, 4); break;
        case 7: Read_Field(reader, &self->Micro_7, 4); break;
        case 8:
            result &= Read_Field(reader, &self->Micro_8, 8);
            Fix_Reference(&self->Micro_8);
            break;
        case 10: Read_Field(reader, &self->Micro_10, 4); break;
        case 12: Read_Field(reader, &self->Micro_12, 4); break;
        case 13: Read_Field(reader, &self->Micro_13, 1); break;
        case 14: Read_Field(reader, &self->Micro_14, 1); break;
        case 15: Read_Field(reader, &self->Micro_15, 4); break;
        case 16: Read_Field(reader, &self->Micro_16, 4); break;
        case 17: Read_Field(reader, &self->Micro_17, 1); break;
        case 18: Read_Field(reader, &self->Micro_18, 1); break;
        case 19: result &= static_cast<std::uint8_t>(foundation::load_dword_pair(self->Micro_19, reader)); break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1404edaa0, leaf::Load_Indexed_Reference_Micros_MZ);
} // namespace leaf

namespace {
struct Cell_Mask {
    std::uint8_t* Cells;
    std::uint16_t* Counters;
    std::uint8_t* Flags;
    std::uint8_t* Shared_Mask;
    std::int32_t Cell_Count;
    std::int32_t Columns;
    std::int32_t Rows;
    float Cell_Width;
    float Cell_Height;
    float Top;
    float Left;
    float Bottom;
    float Right;
    std::int32_t Cursor;
    std::uint32_t Kind;
    std::int32_t Last_Index;
    std::uint8_t Dirty;
};
static_assert(offsetof(Cell_Mask, Cells) == 0x0);
static_assert(offsetof(Cell_Mask, Counters) == 0x8);
static_assert(offsetof(Cell_Mask, Flags) == 0x10);
static_assert(offsetof(Cell_Mask, Shared_Mask) == 0x18);
static_assert(offsetof(Cell_Mask, Cell_Count) == 0x20);
static_assert(offsetof(Cell_Mask, Columns) == 0x24);
static_assert(offsetof(Cell_Mask, Rows) == 0x28);
static_assert(offsetof(Cell_Mask, Cell_Width) == 0x2c);
static_assert(offsetof(Cell_Mask, Cell_Height) == 0x30);
static_assert(offsetof(Cell_Mask, Top) == 0x34);
static_assert(offsetof(Cell_Mask, Left) == 0x38);
static_assert(offsetof(Cell_Mask, Bottom) == 0x3c);
static_assert(offsetof(Cell_Mask, Right) == 0x40);
static_assert(offsetof(Cell_Mask, Cursor) == 0x44);
static_assert(offsetof(Cell_Mask, Kind) == 0x48);
static_assert(offsetof(Cell_Mask, Last_Index) == 0x4c);
static_assert(offsetof(Cell_Mask, Dirty) == 0x50);
// GameModeClass: slot 72 and fields read at 14035e870.
struct Mode_Masks {
    void** VTable;
    std::uint8_t Unused_8[0x10];
    void* Objects;
    std::uint8_t Unused_20[0x170];
    std::int32_t Mask_Count;
    std::uint32_t Pad194;
    Cell_Mask** Masks;
    std::uint8_t Unused_1A0[0x10];
    std::uint8_t* Shared_Mask;
};
static_assert(offsetof(Mode_Masks, VTable) == 0x0);
static_assert(offsetof(Mode_Masks, Objects) == 0x18);
static_assert(offsetof(Mode_Masks, Mask_Count) == 0x190);
static_assert(offsetof(Mode_Masks, Masks) == 0x198);
static_assert(offsetof(Mode_Masks, Shared_Mask) == 0x1b0);
struct Counted_Object_List {
    std::uint8_t Unused_0[0x68];
    std::int32_t Count;
};
static_assert(offsetof(Counted_Object_List, Count) == 0x68);
struct Mask_Object_Type {
    std::uint8_t Unused_0[0x54];
    std::uint8_t Flags54[4];
    std::uint8_t Unused_58[0x168c];
    float Offset[3];
    float Radius;
};
static_assert(offsetof(Mask_Object_Type, Flags54) == 0x54);
static_assert(offsetof(Mask_Object_Type, Offset) == 0x16e4);
static_assert(offsetof(Mask_Object_Type, Radius) == 0x16f0);
struct Mask_Object {
    std::uint8_t Unused_0[0x78];
    float Position[3];
    std::uint8_t Unused_84[0x214];
    Mask_Object_Type* Type;
    std::uint8_t Unused_2A0[0xde];
    std::int8_t Mask_Owner;
};
static_assert(offsetof(Mask_Object, Position) == 0x78);
static_assert(offsetof(Mask_Object, Type) == 0x298);
static_assert(offsetof(Mask_Object, Mask_Owner) == 0x37e);
// AutoResolveClass fields from 14060c010 and slot 5 implementation 14060cf00.
struct Auto_Resolve {
    void** VTable;
    std::uint8_t Unused_8[0x2];
    std::uint8_t Forced;
    std::uint8_t Unused_B[0x1];
    std::int32_t Tie_Player;
    std::int32_t Forced_Player;
    std::uint8_t Unused_14[0x6c];
    std::int32_t First_Player;
    std::uint8_t Unused_84[0x2c];
    void* First_Active;
    void* First_Reserve;
    std::uint8_t Unused_C0[0x78];
    std::int32_t Second_Player;
    std::uint8_t Unused_13C[0x2c];
    void* Second_Active;
    void* Second_Reserve;
};
static_assert(offsetof(Auto_Resolve, VTable) == 0x0);
static_assert(offsetof(Auto_Resolve, Forced) == 0xa);
static_assert(offsetof(Auto_Resolve, Tie_Player) == 0xc);
static_assert(offsetof(Auto_Resolve, Forced_Player) == 0x10);
static_assert(offsetof(Auto_Resolve, First_Player) == 0x80);
static_assert(offsetof(Auto_Resolve, First_Active) == 0xb0);
static_assert(offsetof(Auto_Resolve, First_Reserve) == 0xb8);
static_assert(offsetof(Auto_Resolve, Second_Player) == 0x138);
static_assert(offsetof(Auto_Resolve, Second_Active) == 0x168);
static_assert(offsetof(Auto_Resolve, Second_Reserve) == 0x170);
struct Player_Type {
    std::uint8_t Unused_0[0x20a8];
    std::uint8_t Resolve_Priority;
};
static_assert(offsetof(Player_Type, Resolve_Priority) == 0x20a8);
struct Resolve_Player {
    std::uint8_t Unused_0[0x62];
    std::uint8_t Excluded;
    std::uint8_t Unused_63[0x5];
    Player_Type* Type;
};
static_assert(offsetof(Resolve_Player, Excluded) == 0x62);
static_assert(offsetof(Resolve_Player, Type) == 0x68);
struct Strength_Record {
    std::uint64_t Identity;
    double Strength;
    std::uint64_t Other;
};
static_assert(offsetof(Strength_Record, Identity) == 0x0);
static_assert(offsetof(Strength_Record, Strength) == 0x8);
static_assert(offsetof(Strength_Record, Other) == 0x10);
static_assert(sizeof(Strength_Record) == 24);

std::int32_t Mode_Table_Count() {
    return static_cast<std::int32_t>(static_cast<std::int64_t>(
        *::players::Primary_Field<std::uintptr_t, 0x8>() - *::players::Primary_Field<std::uintptr_t>()) >> 3);
}
// MSVC's uint64 -> float conversion, including its round-to-odd upper-half path.
float Unsigned_Float(std::uint64_t value) {
    if (value < (std::uint64_t{1} << 63)) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
} // namespace
namespace leaf {
void* Construct_Cell_Mask_MZ(void* object, std::uint32_t kind, const float* top_left,
                             const float* bottom_right, float width, float height) {
    auto* self = static_cast<Cell_Mask*>(object);
    self->Cell_Width = width;
    self->Cell_Height = height;
    self->Cells = nullptr;
    self->Counters = nullptr;
    self->Flags = nullptr;
    self->Shared_Mask = nullptr;
    self->Cell_Count = 0;
    self->Columns = 0;
    self->Rows = 0;
    self->Top = top_left[1];
    self->Left = top_left[0];
    self->Bottom = bottom_right[1];
    self->Right = bottom_right[0];
    self->Cursor = 0;
    self->Kind = kind;
    self->Last_Index = -1;
    self->Dirty = 0;
    // GameModeClass slot 28: Galactic 14017d070, Land 14018ceb0,
    // Space 14018cec0. All take only self and return int32 in eax.
    const auto mode = game::Active_Game_Mode()->Get_Sub_Mode_Type();
    float spacing = 0.0f;
    if (mode == game::SubGameModeType::Land) spacing = *engine::config::Game_Constants_Field<float,0x11c0>();
    else if (mode == game::SubGameModeType::Space) spacing = *engine::config::Game_Constants_Field<float,0x11c4>();
    const bool explicit_spacing = self->Cell_Width > 0.0f && self->Cell_Height > 0.0f;
    const float x_divisor = explicit_spacing ? self->Cell_Width : spacing;
    const float y_divisor = explicit_spacing ? self->Cell_Height : spacing;
    const auto columns = leaf_fp::Round_Away_From_Zero_Entry((self->Right - self->Left) / x_divisor);
    const float rows_value = (self->Top - self->Bottom) / y_divisor;
    self->Columns = columns;
    self->Rows = leaf_fp::Round_Away_From_Zero_Entry(rows_value);
    self->Columns = self->Columns < 0 ? 0 : self->Columns > 512 ? 512 : self->Columns;
    self->Rows = self->Rows < 0 ? 0 : self->Rows > 512 ? 512 : self->Rows;
    self->Cell_Count = self->Rows * self->Columns;
    self->Cell_Width = (self->Right - self->Left) / static_cast<float>(self->Columns);
    self->Cell_Height = (self->Top - self->Bottom) / static_cast<float>(self->Rows);
    try {
    // The original's jae exits on ordered <= 0; NaNs continue here.
    if (!(0.0f >= self->Cell_Width) && !(0.0f >= self->Cell_Height)) {
        if (self->Cells != nullptr) {
            foundation::Deallocate(self->Cells);
            self->Cells = nullptr;
        }
        if (self->Cell_Count > 0) {
            self->Cells = static_cast<std::uint8_t*>(foundation::Allocate(static_cast<std::uint64_t>(self->Cell_Count)));
            std::memset(self->Cells, 0, static_cast<std::size_t>(self->Cell_Count));
            const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(self->Cell_Count));
            const auto bytes = count > UINT64_MAX / 2 ? UINT64_MAX : count * 2;
            self->Counters = static_cast<std::uint16_t*>(foundation::Allocate(bytes));
            std::int32_t i = 0;
            while (i < self->Cell_Count) self->Counters[i++] = 0;
            self->Flags = static_cast<std::uint8_t*>(foundation::Allocate(static_cast<std::uint64_t>(static_cast<std::int64_t>(self->Cell_Count))));
            std::memset(self->Flags, 0, static_cast<std::size_t>(self->Cell_Count));
        }
    }
    } catch(...) {
        foundation::Deallocate(self->Cells); self->Cells=nullptr;
        foundation::Deallocate(self->Counters); self->Counters=nullptr;
        foundation::Deallocate(self->Flags); self->Flags=nullptr;
        throw;
    }
    return object;
}
REIMPL_REPLACE(0x1404c0890, leaf::Construct_Cell_Mask_MZ);

void Rebuild_Mode_Shared_Mask_MZ(void* object) {
    auto* self = static_cast<Mode_Masks*>(object);
    // GameModeClass slot 72: 14013b7d0 false; Land/Space 14017dc70 true.
    using Is_Tactical = bool (*)(void*);
    if (!reinterpret_cast<Is_Tactical>(self->VTable[72])(self) ||
        *engine::modes::Manager_Field<std::uint8_t,0xb0>() != 0 || self->Masks == nullptr) return;
    const auto count = Mode_Table_Count();
    if (count <= 0) return;
    if (count != self->Mask_Count) throw std::logic_error("World mask player count changed");
    std::int32_t first = 0;
    while (self->Masks[first] == nullptr) {
        if (++first >= count) return;
    }
    auto* mask = self->Masks[first];
    if (mask == nullptr) return;
    const auto cells = static_cast<std::int64_t>(mask->Rows) * mask->Columns;
    if (mask->Rows < 0 || mask->Columns < 0 || cells > (std::numeric_limits<std::int32_t>::max)())
        throw std::length_error("World shared mask dimensions exceeded");
    const auto cell_count = static_cast<std::int32_t>(cells);
    // Preserve the recovered <= boundary with an owned sentinel byte.
    const auto bytes = static_cast<std::size_t>(cell_count) + 1;
    std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)> pending(
        static_cast<std::uint8_t*>(foundation::Allocate(bytes)),&foundation::Deallocate);
    std::memset(pending.get(), 0, bytes);
    for (std::int32_t i = 0; i < static_cast<Counted_Object_List*>(self->Objects)->Count; ++i) {
        auto* item = static_cast<Mask_Object*>(Cached_List_Element_At_Entry(self->Objects, i));
        if (item == nullptr) continue;
        auto* type = item->Type;
        if (type->Flags54[2] == 0 && type->Flags54[0] == 0 && type->Flags54[3] == 0 && type->Flags54[1] == 0) continue;
        if (item->Mask_Owner == -1) continue;
        float position[3];
        position[0] = type->Offset[0] + item->Position[0];
        position[2] = type->Offset[2] + item->Position[2];
        position[1] = type->Offset[1] + item->Position[1];
        const float radius = type->Radius;
        game_stl::Vector<std::int32_t> indices{};
        struct Scratch {
            game_stl::Vector<std::int32_t>& Values;
            ~Scratch() { if (Values.First) game_stl::Free_Storage(&Values); }
        } scratch{indices};
        Reallocate_Exactly_Dwords_JK(&indices, 100);
        engine::visibility::Forward_Range_Query_With_Defaults(mask, position, radius, &indices);
        for (auto* index = indices.First; index != indices.Last; ++index) {
            if (*index >= 0 && *index <= cell_count) pending.get()[*index] = 1;
        }
    }
    // A reentrant registry change must fail before any pointer is published.
    if (Mode_Table_Count() != count || self->Mask_Count != count)
        throw std::logic_error("World mask player count changed during rebuild");
    auto* old = self->Shared_Mask;
    self->Shared_Mask = pending.release();
    for (std::int32_t i = 0; i < count; ++i)
        if (self->Masks[i] != nullptr) self->Masks[i]->Shared_Mask = self->Shared_Mask;
    foundation::Deallocate(old);
}
REIMPL_REPLACE(0x14035e870, leaf::Rebuild_Mode_Shared_Mask_MZ);

std::uint32_t Compare_Resolve_Strength_MZ(void* object, void* first_records, void* second_records) {
    auto* self = static_cast<Auto_Resolve*>(object);
    // AutoResolveClass slot 5, 14060cf00: uint32(self, int32 player).
    using Force_Player = std::uint32_t (*)(void*, std::int32_t);
    const auto force = reinterpret_cast<Force_Player>(self->VTable[5]);
    if (self->First_Active != nullptr && self->Second_Reserve == nullptr) force(self, self->Second_Player);
    else if (self->Second_Active != nullptr && self->First_Reserve == nullptr) force(self, self->First_Player);
    if (self->Forced != 0) return self->Forced_Player == self->First_Player;
    const auto* first = static_cast<game_stl::Vector<Strength_Record>*>(first_records);
    const auto* second = static_cast<game_stl::Vector<Strength_Record>*>(second_records);
    double first_sum = 0.0;
    double second_sum = 0.0;
    bool first_positive = false;
    bool second_positive = false;
    const auto first_count = static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(first->Last) - reinterpret_cast<std::uintptr_t>(first->First)) / 24);
    const auto second_count = static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(second->Last) - reinterpret_cast<std::uintptr_t>(second->First)) / 24);
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < first_count; ++i) {
        const double value = first->First[i].Strength;
        if (value > 0.0) { first_positive = true; first_sum += value; }
    }
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < second_count; ++i) {
        const double value = second->First[i].Strength;
        if (value > 0.0) { second_positive = true; second_sum += value; }
    }
    if (first_positive && second_positive) {
        using Lookup = void* (*)(void*, std::int32_t);
        auto* first_player = static_cast<Resolve_Player*>(::players::Native_Index_Lookup<Lookup>()(::players::Primary_Field<void>(), self->First_Player));
        auto* second_player = static_cast<Resolve_Player*>(::players::Native_Index_Lookup<Lookup>()(::players::Primary_Field<void>(), self->Second_Player));
        if (first_player != nullptr && first_player->Excluded == 0 && second_player != nullptr && second_player->Excluded == 0) {
            if (first_player->Type->Resolve_Priority == 0) return 1;
            if (second_player->Type->Resolve_Priority == 0) return 0;
        }
        // COMISD / SETBE includes unordered.
        return !(first_sum > second_sum);
    }
    if ((!first_positive && !second_positive) || first_sum == second_sum) return self->Tie_Player != self->First_Player;
    return !(first_sum > second_sum);
}
REIMPL_REPLACE(0x14060c010, leaf::Compare_Resolve_Strength_MZ);
} // namespace leaf

namespace {
// GameModeClass's story member at +0xa0. The map stores StorySubPlotClass*
// (140329aa0 inserts objects constructed by 14052d400).
struct Story_String_Record { std::uint64_t Extra; game_stl::String Text; };
static_assert(sizeof(Story_String_Record) == 0x28);
static_assert(offsetof(Story_String_Record, Text) == 8);
struct Story_Members {
    game_stl::String Name;
    game_stl::String Filename;
    std::uint8_t Unused40[8];
    game_stl::Vector<Story_String_Record> Strings;
    foundation::IdentityMap Plots;
    std::uint8_t Objective_Vector[24];
    std::uint8_t Other_Vector[24];
};
static_assert(offsetof(Story_Members, Name) == 0);
static_assert(offsetof(Story_Members, Filename) == 0x20);
static_assert(offsetof(Story_Members, Strings) == 0x48);
static_assert(offsetof(Story_Members, Plots) == 0x60);
static_assert(offsetof(Story_Members, Objective_Vector) == 0xa0);
static_assert(offsetof(Story_Members, Other_Vector) == 0xb8);

// MSVC unordered_map<int, SmartPtr<LuaVar>> inside PerceptionParameterBindingsClass.
struct Binding_Node {
    Binding_Node* Next;
    Binding_Node* Previous;
    std::int32_t Key;
    std::uint32_t Unused14;
    void* Value;
};
static_assert(sizeof(Binding_Node) == 0x20);
static_assert(offsetof(Binding_Node, Next) == 0);
static_assert(offsetof(Binding_Node, Previous) == 8);
static_assert(offsetof(Binding_Node, Key) == 0x10);
static_assert(offsetof(Binding_Node, Value) == 0x18);
struct Binding_Bucket { Binding_Node* First; Binding_Node* Last; };
static_assert(sizeof(Binding_Bucket) == 16);
static_assert(offsetof(Binding_Bucket, First) == 0);
static_assert(offsetof(Binding_Bucket, Last) == 8);
struct Binding_Map {
    std::uint32_t Unused00;
    float Max_Load;
    Binding_Node* Head;
    std::uint64_t Count;
    Binding_Bucket* Buckets;
    Binding_Bucket* Buckets_End;
    Binding_Bucket* Buckets_Capacity;
    std::uint64_t Mask;
    std::uint64_t Bucket_Count;
};
static_assert(sizeof(Binding_Map) == 0x40);
static_assert(offsetof(Binding_Map, Max_Load) == 4);
static_assert(offsetof(Binding_Map, Head) == 8);
static_assert(offsetof(Binding_Map, Count) == 0x10);
static_assert(offsetof(Binding_Map, Buckets) == 0x18);
static_assert(offsetof(Binding_Map, Mask) == 0x30);
static_assert(offsetof(Binding_Map, Bucket_Count) == 0x38);
std::uint64_t Binding_Hash(std::int32_t key) {
    const std::uint32_t seed = (static_cast<std::uint32_t>(key) ^ 0xdeadbeef) & 0x7fffffff;
    const std::int32_t mixed = static_cast<std::int32_t>((seed % 0x1f31d) * 0x41a7 - (seed / 0x1f31d) * 0xb14);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(mixed < 0 ?
        static_cast<std::int32_t>(static_cast<std::uint32_t>(mixed) + 0x7fffffff) : mixed));
}
// Returns the insertion point immediately after an equal or lower key.
Binding_Node* Binding_Position(Binding_Map* map, std::uint64_t hash, std::int32_t key, bool* found) {
    const auto bucket = map->Buckets[hash & map->Mask];
    auto* node = bucket.Last;
    *found = false;
    if (node == map->Head) return map->Head;
    while (key < node->Key) {
        if (node == bucket.First) return node;
        node = node->Previous;
    }
    *found = node->Key >= key;
    return node->Next;
}
} // namespace
namespace leaf {


void Copy_Parameter_Bindings_MZ(void* object, void* first, void* last) {
    auto* map = static_cast<Binding_Map*>(object);
    auto* end = static_cast<Binding_Node*>(last);
    for (auto* source = static_cast<Binding_Node*>(first); source != end; source = source->Next) {
        const auto hash = Binding_Hash(source->Key);
        bool found;
        auto* position = Binding_Position(map, hash, source->Key, &found);
        if (found) continue;
        if (map->Count == 0x7ffffffffffffff) {
            reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800768));
        }
        auto* node = static_cast<Binding_Node*>(game_stl::Game_New(0x20));
        node->Key = source->Key;
        node->Value = source->Value;
        if (node->Value != nullptr) {
            // LuaVar/RefCountClass slot 0: 1401f92b0 (LuaValue<double,4>,
            // LuaUserVar too), uint32(self), increments +8 and returns the count.
            using Add_Reference = std::uint32_t (*)(void*);
            (*reinterpret_cast<Add_Reference* const*>(node->Value))[0](node->Value);
        }
        auto count = map->Count;
        const float load = Unsigned_Float(count + 1) / Unsigned_Float(map->Bucket_Count);
        if (load > map->Max_Load) {
            const auto buckets = leaf::Bucket_Count_For_Size_JL(map, count + 1);
            Rehash_Integer_Table_KU(map, buckets);
            position = Binding_Position(map, hash, node->Key, &found);
            count = map->Count;
        }
        auto* previous = position->Previous;
        map->Count = count + 1;
        node->Next = position;
        node->Previous = previous;
        previous->Next = node;
        position->Previous = node;
        auto& bucket = map->Buckets[map->Mask & hash];
        if (bucket.First == map->Head) { bucket.First = node; bucket.Last = node; }
        else if (bucket.First == position) bucket.First = node;
        else if (bucket.Last == previous) bucket.Last = node;
    }
}
REIMPL_REPLACE(0x14064c5c0, leaf::Copy_Parameter_Bindings_MZ);
} // namespace leaf

namespace {
// Terrain height grid: 140137560 indexes 4-byte height records and a byte
// visibility cache, with the generation number in bits 1..7 of each byte.
struct Height_Record { std::int16_t Height; std::uint16_t Other; };
static_assert(sizeof(Height_Record) == 4);
static_assert(offsetof(Height_Record, Height) == 0);
struct Height_Grid {
    std::uint8_t Unused00[0x10];
    std::int32_t Columns;
    std::int32_t Rows;
    std::uint8_t Unused18[8];
    Height_Record* Heights;
    std::uint8_t Unused28[0x38];
    std::uint32_t Generation;
    std::uint8_t Unused64[0xc];
    std::uint8_t* Cache;
    std::uint8_t Unused78[0x24];
    float Cell_Scale;
    float Inverse_Scale;
    float Height_Scale;
};
static_assert(offsetof(Height_Grid, Columns) == 0x10);
static_assert(offsetof(Height_Grid, Rows) == 0x14);
static_assert(offsetof(Height_Grid, Heights) == 0x20);
static_assert(offsetof(Height_Grid, Generation) == 0x60);
static_assert(offsetof(Height_Grid, Cache) == 0x70);
static_assert(offsetof(Height_Grid, Cell_Scale) == 0x9c);
static_assert(offsetof(Height_Grid, Height_Scale) == 0xa4);
// 0x30 bytes in the original frame (rsp+0x20 up to the ray at rsp+0x50); the
// ray cast writes past +0x24, so a smaller local overran the stack cookie.
struct Ray_Result {
    std::uint16_t Flags;
    std::uint16_t Padding;
    float Fraction;
    std::uint32_t Unknown08;
    float Normal[3];
    float Other[3];
    std::uint8_t Tail[0xc];
};
static_assert(sizeof(Ray_Result) == 0x30);
static_assert(offsetof(Ray_Result, Flags) == 0);
static_assert(offsetof(Ray_Result, Fraction) == 4);
static_assert(offsetof(Ray_Result, Normal) == 0xc);
static_assert(offsetof(Ray_Result, Other) == 0x18);
struct Terrain_Ray {
    Ray_Result* Result;
    void* Hit_Object;
    std::uint8_t Flag;
    std::uint8_t Padding[3];
    std::uint32_t Collision_Type;
    float Start[3];
    float End[3];
    float Delta[3];
    float Normalized[3];
    float Length_Squared;
    float Length;
};
static_assert(sizeof(Terrain_Ray) == 80);
static_assert(offsetof(Terrain_Ray, Result) == 0);
static_assert(offsetof(Terrain_Ray, Hit_Object) == 8);
static_assert(offsetof(Terrain_Ray, Flag) == 16);
static_assert(offsetof(Terrain_Ray, Collision_Type) == 20);
static_assert(offsetof(Terrain_Ray, Start) == 24);
static_assert(offsetof(Terrain_Ray, End) == 36);
static_assert(offsetof(Terrain_Ray, Delta) == 48);
static_assert(offsetof(Terrain_Ray, Normalized) == 60);
static_assert(offsetof(Terrain_Ray, Length_Squared) == 72);
static_assert(offsetof(Terrain_Ray, Length) == 76);
std::int32_t Clamp_Grid_Index(std::int32_t value, std::int32_t maximum) {
    if (value < 0) return 0;
    return value > maximum ? maximum : value;
}
std::int32_t Grid_Index(std::int32_t columns, std::int32_t x, std::int32_t y) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(columns) * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x));
}
} // namespace
namespace leaf {
std::uint32_t Query_Terrain_Ray_Cache_MZ(void* object, std::int32_t x, std::int32_t y, const float* matrix, void* scene) {
    auto* self = static_cast<Height_Grid*>(object);
    const auto columns = self->Columns;
    const auto maximum_x = static_cast<std::int32_t>(static_cast<std::uint32_t>(columns) - 1);
    const auto maximum_y = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Rows) - 1);
    x = Clamp_Grid_Index(x, maximum_x);
    y = Clamp_Grid_Index(y, maximum_y);
    const auto index = static_cast<std::int64_t>(Grid_Index(columns, x, y));
    if (static_cast<std::uint32_t>(self->Cache[index] >> 1) != self->Generation) {
        const float target_x = matrix[3];
        const float target_y = matrix[7];
        const float target_z = matrix[11];
        const float origin_y = static_cast<float>(y) * self->Cell_Scale;
        const float origin_x = static_cast<float>(x) * self->Cell_Scale;
        const auto height_index = Grid_Index(columns, Clamp_Grid_Index(x, maximum_x), Clamp_Grid_Index(y, maximum_y));
        constexpr float ray_origin_offset=2.0f;
        const float origin_z = static_cast<float>(self->Heights[height_index].Height) * self->Height_Scale + ray_origin_offset;
        std::uint8_t hit = 0;
        if (scene != nullptr) {
            float dy = target_y - origin_y;
            float dx = target_x - origin_x;
            float dz = target_z - origin_z;
            const float distance = std::sqrt((dy * dy + dx * dx) + dz * dz);
            if (distance > 0.0f) {
                const float inverse = 1.0f / distance; // 0x1407ffaf8
                dy = dy * inverse;
                dx = inverse * dx;
                dz = inverse * dz;
            }
            constexpr float scale = 256.0f;
            dy *= scale;
            dz *= scale;
            dx *= scale;
            Ray_Result result;
            result.Flags = 1;
            result.Fraction = 1.0f;
            result.Unknown08 = 0;
            result.Normal[0] = 0.0f;
            result.Normal[1] = 0.0f;
            result.Normal[2] = 1.0f;
            result.Other[0] = 0.0f;
            result.Other[1] = 0.0f;
            result.Other[2] = 0.0f;
            Terrain_Ray ray;
            ray.Result = &result;
            ray.Hit_Object = nullptr;
            ray.Flag = 0;
            ray.Collision_Type = 1;
            ray.Start[0] = origin_x; ray.Start[1] = origin_y; ray.Start[2] = origin_z;
            ray.End[0] = dx + origin_x; ray.End[1] = dy + origin_y; ray.End[2] = dz + origin_z;
            ray.Delta[0] = dx; ray.Delta[1] = dy; ray.Delta[2] = dz;
            const float length_squared = (dy * dy + dx * dx) + dz * dz;
            const float length = std::sqrt(length_squared);
            ray.Length_Squared = length_squared;
            ray.Length = length;
            const float inverse = 1.0f / length;
            ray.Normalized[0] = inverse * dx; ray.Normalized[1] = inverse * dy; ray.Normalized[2] = inverse * dz;
            // alScene/alSimpleScene slot 26: 14013b7d0 / 1401b2a10,
            // byte(self, Terrain_Ray*). RtsSceneClass slot 15 (1402734b0)
            // returns its +0x80 alSimpleScene built by 1401b2660 in 140272100.
            using Cast_Ray = std::uint8_t (*)(void*, Terrain_Ray*);
            hit = (*reinterpret_cast<Cast_Ray* const*>(scene))[26](scene, &ray);
        }
        self->Cache[index] = static_cast<std::uint8_t>((self->Cache[index] & 0xfe) | (hit != 0));
        self->Cache[index] = static_cast<std::uint8_t>((self->Cache[index] & 1) | static_cast<std::uint8_t>(self->Generation * 2));
    }
    return self->Cache[index] & 1;
}
REIMPL_REPLACE(0x140137560, leaf::Query_Terrain_Ray_Cache_MZ);
} // namespace leaf
