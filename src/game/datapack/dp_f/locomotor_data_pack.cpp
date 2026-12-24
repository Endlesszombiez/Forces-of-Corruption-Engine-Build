#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"

#include "core/hook.hpp"

LocomotorDataPackClass::LocomotorDataPackClass() {
    // Retain the compiler-owned concrete Save/Load table.

    Value_08 = 0;
    Value_10 = 0;
    Value_18 = 0;
    Value_20 = 0;
    Value_28 = 0;
    Value_30 = 0;
    Value_38 = 0;
    Value_40 = 0;
    Value_48 = 0;
    Value_50 = 9;
    Value_58 = 0;
    Value_60 = 0;

    Value_80 = 0;
    Value_84 = 0;
    Value_88 = 0;
    Value_90 = 0;
    Value_98 = 0;
    Value_a0 = 0;
    Value_a8 = 0;
    Value_b0 = 0;

    Value_d0 = 1;
    Value_d4 = -1;
    Value_d8 = 0;
    Value_e0 = 0;
    Value_e8 = 0;
    Value_f0 = 0;

    Value_110 = 0;
    Value_118 = 0;
    Value_120 = 0;
    Value_128 = 0;
    Value_130 = 0;

    Value_150 = 0;
    Value_158 = 0;
    Value_160 = 0;

    // The original writes the floats with qword stores: the low dword is the
    // float 1.0f and the high dword is zero. The high dword is written here
    // as Value_* so the padding is set exactly as the original sets it.
    Float_164 = 1.0f;
    Value_168 = 0;
    Value_16c[0] = 0;
    Value_16c[1] = 0;
    Value_174 = 0;
    Float_178 = 1.0f;
    Value_17c = 0;
    Value_180[0] = 0;
    Value_180[1] = 0;
    Value_188 = 0;
    Float_18c = 1.0f;
    Value_190 = 0;
    Float_194 = 1.0f;
    Value_198 = 0;
    Value_19c[0] = 0;
    Value_19c[1] = 0;
    Value_1a4 = 0;
    Float_1a8 = 1.0f;
    Value_1ac = 0;
    Value_1b0[0] = 0;
    Value_1b0[1] = 0;
    Value_1b8 = 0;
    Float_1bc = 1.0f;
    Value_1c0 = 0;

    Value_1c4[0] = 0xffffffff;
    Value_1c4[1] = 0xffffffff;
    Value_1cc[0] = 0xffffffff;
    Value_1cc[1] = 0xffffffff;
    Value_1d4 = 0;
    Value_1d8 = 0;
    Value_1e0 = 0;
    Value_1e8 = 0;
    Value_1f0 = 0;
    Value_1f8 = 0;

    // +0x200: Sub_200 is constructed by its own member constructor, which
    // calls the native Init_Default_Record owner of 0x14054e620.

    Value_248 = 0;
    Value_24c[0] = 0xffffffff;
    Value_24c[1] = 0xffffffff;
    Value_254[0] = 0;
    Value_254[1] = 0;
    Float_25c = 1.0f;
    Value_260 = 0;
    Value_264[0] = 0;
    Value_264[1] = 0;
    Value_26c[0] = 0;
    Value_26c[1] = 0;

    // The original divides two global ints (dividend at 0x140b15460, divisor
    // at 0x140b16ca8) and stores the low byte of the remainder (dl). Both
    // idiv sequences read the same two globals, so both bytes match.
    const std::int32_t dividend = *engine::modes::Manager_Field<std::int32_t,0x80>();
    const std::int32_t divisor = *engine::config::Game_Constants_Field<std::int32_t,0x14a8>();
    Value_274 = static_cast<std::uint8_t>(dividend % divisor);
    Value_275 = static_cast<std::uint8_t>(dividend % divisor);
    Value_276 = 1;
    Value_278 = 0;
    Value_280 = 0;
    Value_288 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    Value_28c = 0;
    Value_28e = 0;
    Value_290 = -1;
    Value_294 = 0xffff;
    Float_298 = 1.0f;
    Value_29c = 0;
    Value_2a0 = 0;
    Value_2a4 = 0;
    Value_2a8 = 0;
    Value_2ac = static_cast<std::int32_t>(*engine::config::Game_Constants_Field<float,0x155c>());
    Value_2b0 = 0;
    Value_2b4[0] = 0;
    Value_2b4[1] = 0;
}
REIMPL_CONSTRUCTOR(0x140553f00, LocomotorDataPackClass);

// The members are destroyed after this body, in reverse declaration order:
// Sub_200 (0x14054e660), Elements_138 (each element's sub-object, then its
// vector, then the buffer), Records_f8, Words_b8 and Items_68. That is the
// original's free order.
LocomotorDataPackClass::~LocomotorDataPackClass() {}
REIMPL_DESTRUCTOR(0x14038a050, LocomotorDataPackClass);

bool LocomotorDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: {
            bool group_ok = true;
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 2) {
                    Items_68.clear();
                    bool item_ok = true;
                    while (reader->Open_Micro_Chunk()) {
                        if (reader->Cur_Micro_Chunk_Id() == 3) {
                            LocomotorRecord12 item;
                            item_ok &= reader->Read(&item, 12, nullptr);
                            if (item_ok) Items_68.push_back(item);
                        }
                        reader->Close_Micro_Chunk();
                    }
                    group_ok &= item_ok;
                } else if (reader->Cur_Chunk_Id() == 3) {
                    Words_b8.clear();
                    bool item_ok = true;
                    while (reader->Open_Micro_Chunk()) {
                        if (reader->Cur_Micro_Chunk_Id() == 3) {
                            std::uint32_t item;
                            item_ok &= reader->Read(&item, 4, nullptr);
                            if (item_ok) Words_b8.push_back(item);
                        }
                        reader->Close_Micro_Chunk();
                    }
                    group_ok &= item_ok;
                }
                reader->Close_Chunk();
            }
            ok &= group_ok;
            break;
        }
        case 1: ok &= (Load_Metadata(reader) != 0); break;
        case 4: ok &= (Load_Elements(reader) != 0); break;
        case 6: {
            Records_f8.clear();
            bool group_ok = true;
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0x14) {
                    // Read status is deliberately ignored and the record is
                    // appended even after a short read, as in the original.
                    LocomotorRecord12 item;
                    reader->Read(&item, 12, nullptr);
                    Records_f8.push_back(item);
                } else group_ok = false;
                reader->Close_Micro_Chunk();
            }
            ok &= group_ok;
            break;
        }
        case 7: ok &= Sub_200.Load(reader) != 0; break;
        default: ok = false; break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140556ad0, LocomotorDataPackClass, Load);
