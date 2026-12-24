#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/foundation/reference_fixups.hpp"

// Original scalar and byte Read statuses are intentionally ignored.
std::uint32_t LocomotorDataPackClass::Load_Metadata(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0x0:
            ok &= reader->Read(&Parts_08.First, 4, nullptr);
            ok &= reader->Read(&Parts_08.Second, 4, nullptr);
            ok &= reader->Read(&Parts_10.First, 4, nullptr);
            break;
        case 0x1:
            ok &= reader->Read(&Parts_10.Second, 4, nullptr);
            ok &= reader->Read(&Parts_18.First, 4, nullptr);
            ok &= reader->Read(&Parts_18.Second, 4, nullptr);
            break;
        case 0x2:
            ok &= reader->Read(&Parts_38.First, 4, nullptr);
            ok &= reader->Read(&Parts_38.Second, 4, nullptr);
            ok &= reader->Read(&Parts_40.First, 4, nullptr);
            break;
        case 0x3:
            reader->Read(&Parts_40.Second, 4, nullptr);
            break;
        case 0x4:
            reader->Read(&Parts_48.First, 4, nullptr);
            break;
        case 0x5:
            reader->Read(&Parts_50.Second, 4, nullptr);
            break;
        case 0x6:
            reader->Read(&Parts_58.First, 4, nullptr);
            break;
        case 0x7:
            reader->Read(&Parts_58.Second, 4, nullptr);
            break;
        case 0x8:
            reader->Read(&Value_60, 4, nullptr);
            break;
        case 0x9:
            reader->Read(&Value_80, 4, nullptr);
            break;
        case 0xa:
            reader->Read(&Value_84, 1, nullptr);
            break;
        case 0xb:
            reader->Read(&Bytes_84.Second, 1, nullptr);
            break;
        case 0xc:
            ok &= reader->Read(&Parts_88.First, 4, nullptr);
            ok &= reader->Read(&Parts_88.Second, 4, nullptr);
            ok &= reader->Read(&Parts_90.First, 4, nullptr);
            break;
        case 0xd:
            ok &= reader->Read(&Parts_90.Second, 4, nullptr);
            ok &= reader->Read(&Parts_98.First, 4, nullptr);
            ok &= reader->Read(&Parts_98.Second, 4, nullptr);
            break;
        case 0xe:
            ok &= reader->Read(&Parts_a0.First, 4, nullptr);
            ok &= reader->Read(&Parts_a0.Second, 4, nullptr);
            ok &= reader->Read(&Parts_a8.First, 4, nullptr);
            break;
        case 0xf:
            ok &= reader->Read(&Parts_a8.Second, 4, nullptr);
            ok &= reader->Read(&Parts_b0.First, 4, nullptr);
            ok &= reader->Read(&Parts_b0.Second, 4, nullptr);
            break;
        case 0x10:
            reader->Read(&Value_d0, 1, nullptr);
            break;
        case 0x11:
            ok &= reader->Read(&Parts_20.First, 4, nullptr);
            ok &= reader->Read(&Parts_20.Second, 4, nullptr);
            ok &= reader->Read(&Parts_28.First, 4, nullptr);
            break;
        case 0x12:
            ok &= reader->Read(&Parts_120.First, 4, nullptr);
            ok &= reader->Read(&Parts_120.Second, 4, nullptr);
            ok &= reader->Read(&Parts_128.First, 4, nullptr);
            break;
        case 0x13:
            ok &= reader->Read(&Parts_110.Second, 4, nullptr);
            ok &= reader->Read(&Parts_118.First, 4, nullptr);
            ok &= reader->Read(&Parts_118.Second, 4, nullptr);
            break;
        case 0x15:
            ok &= reader->Read(&Parts_128.Second, 4, nullptr);
            ok &= reader->Read(&Parts_130.First, 4, nullptr);
            ok &= reader->Read(&Parts_130.Second, 4, nullptr);
            break;
        case 0x16:
            reader->Read(&Parts_150.Second, 4, nullptr);
            break;
        case 0x17:
            reader->Read(&Parts_158.First, 4, nullptr);
            break;
        case 0x19:
            reader->Read(&Value_160, 1, nullptr);
            break;
        case 0x1a:
            reader->Read(&Parts_110.First, 4, nullptr);
            break;
        case 0x1b:
            reader->Read(&Parts_e8.First, 4, nullptr);
            break;
        case 0x1c:
            reader->Read(&Parts_e8.Second, 4, nullptr);
            break;
        case 0x1d:
            reader->Read(&Parts_48.Second, 4, nullptr);
            break;
        case 0x1e:
            ok &= reader->Read(&Parts_28.Second, 4, nullptr);
            ok &= reader->Read(&Parts_30.First, 4, nullptr);
            ok &= reader->Read(&Parts_30.Second, 4, nullptr);
            break;
        case 0x1f:
            reader->Read(&Parts_50.First, 4, nullptr);
            break;
        case 0x20:
            ok &= reader->Read(&Float_164, 16, nullptr);
            ok &= reader->Read(&Value_174, 16, nullptr);
            ok &= reader->Read(&Value_180[1], 16, nullptr);
            break;
        case 0x21:
            reader->Read(&Value_1d4, 1, nullptr);
            break;
        case 0x22:
            reader->Read(&Value_1cc[0], 4, nullptr);
            break;
        case 0x23:
            reader->Read(&Value_1cc[1], 4, nullptr);
            break;
        case 0x24:
            reader->Read(&Value_1c4[0], 4, nullptr);
            break;
        case 0x25:
            reader->Read(&Value_1c4[1], 4, nullptr);
            break;
        case 0x26:
            reader->Read(&Value_1e8, 4, nullptr);
            break;
        case 0x28:
            ok &= reader->Read(&Parts_1e0.First, 8, nullptr);
            if (Value_1e0) foundation::enqueue_reference_fixup(
                reinterpret_cast<std::uint64_t>(&Value_1e0), Value_1e0, 0, 0);
            break;
        case 0x29:
            ok &= reader->Read(&Parts_1f0.First, 8, nullptr);
            if (Value_1f0) foundation::enqueue_reference_fixup(
                reinterpret_cast<std::uint64_t>(&Value_1f0), Value_1f0, 0, 0);
            break;
        case 0x2a:
            reader->Read(&Value_d4, 4, nullptr);
            break;
        case 0x2b:
            reader->Read(&Parts_1f8.First, 4, nullptr);
            break;
        case 0x2c:
            reader->Read(&Parts_1f8.Second, 4, nullptr);
            break;
        case 0x2d:
            reader->Read(&Bytes_d0.Second, 1, nullptr);
            break;
        case 0x2e:
            reader->Read(&Value_248, 4, nullptr);
            break;
        case 0x2f:
            reader->Read(&Value_24c[0], 4, nullptr);
            break;
        case 0x30:
            reader->Read(&Value_24c[1], 4, nullptr);
            break;
        case 0x31:
            reader->Read(&Value_254[0], 4, nullptr);
            break;
        case 0x32:
            reader->Read(&Value_254[1], 4, nullptr);
            break;
        case 0x33:
            reader->Read(&Float_25c, 4, nullptr);
            break;
        case 0x34:
            reader->Read(&Value_260, 1, nullptr);
            break;
        case 0x35:
            reader->Read(&Value_274, 1, nullptr);
            break;
        case 0x36:
            reader->Read(&Parts_f0.First, 4, nullptr);
            break;
        case 0x37:
            reader->Read(&Parts_f0.Second, 4, nullptr);
            break;
        case 0x38:
            reader->Read(&Value_276, 1, nullptr);
            break;
        case 0x39:
            ok &= reader->Read(&Float_194, 16, nullptr);
            ok &= reader->Read(&Value_1a4, 16, nullptr);
            ok &= reader->Read(&Value_1b0[1], 16, nullptr);
            break;
        case 0x3a:
            ok &= reader->Read(&Parts_278.First, 8, nullptr);
            if (Value_278) foundation::enqueue_reference_fixup(
                reinterpret_cast<std::uint64_t>(&Value_278), Value_278, 0, 0);
            break;
        case 0x3b:
            reader->Read(&Parts_280.First, 4, nullptr);
            break;
        case 0x3c:
            reader->Read(&Parts_280.Second, 4, nullptr);
            break;
        case 0x3d:
            reader->Read(&Value_28c, 1, nullptr);
            break;
        case 0x3e:
            reader->Read(&Value_288, 4, nullptr);
            break;
        case 0x3f:
            reader->Read(&Bytes_28c.Second, 1, nullptr);
            break;
        case 0x40:
            reader->Read(&Value_28e, 1, nullptr);
            break;
        case 0x41:
            reader->Read(&Value_290, 4, nullptr);
            break;
        case 0x42:
            reader->Read(&Value_294, 4, nullptr);
            break;
        case 0x43:
            reader->Read(&Float_298, 4, nullptr);
            break;
        case 0x44:
            reader->Read(&Value_29c, 1, nullptr);
            break;
        case 0x45:
            reader->Read(&Value_2a0, 4, nullptr);
            break;
        case 0x46:
            reader->Read(&Value_275, 1, nullptr);
            break;
        case 0x47:
            reader->Read(&Value_2b0, 1, nullptr);
            break;
        case 0x48:
            reader->Read(&Value_264[0], 4, nullptr);
            break;
        case 0x49:
            reader->Read(&Bytes_2b0[1], 1, nullptr);
            break;
        case 0x4a:
            reader->Read(&Value_264[1], 12, nullptr);
            break;
        case 0x4b:
            reader->Read(&Parts_d8.First, 12, nullptr);
            break;
        case 0x4c:
            reader->Read(&Parts_150.First, 4, nullptr);
            break;
        case 0x4d:
            reader->Read(&Parts_158.Second, 4, nullptr);
            break;
        case 0x4e:
            reader->Read(&Parts_e0.Second, 4, nullptr);
            break;
        case 0x4f:
            reader->Read(&Value_2a4, 1, nullptr);
            break;
        case 0x50:
            reader->Read(&Bytes_2b0[2], 1, nullptr);
            break;
        case 0x51:
            reader->Read(&Value_2ac, 4, nullptr);
            break;
        case 0x52:
            reader->Read(&Value_2b4[0], 4, nullptr);
            break;
        case 0x54:
            reader->Read(&Bytes_2b0[3], 1, nullptr);
            break;
        case 0x55:
            reader->Read(&Value_2a8, 4, nullptr);
            break;
        case 0x56:
            reader->Read(&Value_2b4[1], 4, nullptr);
            break;
        case 0x53: ok &= foundation::load_dword_pair(&Parts_1d8.First, reader); break;
        default: ok = false; break;
        }
        reader->Close_Micro_Chunk();
    }
    return static_cast<std::uint32_t>(ok);
}
REIMPL_METHOD(0x140556dc0, LocomotorDataPackClass, Load_Metadata);
