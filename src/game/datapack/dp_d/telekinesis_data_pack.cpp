#include "game/datapack/dp_d/telekinesis_data_pack.hpp"

TelekinesisDataPackClass::TelekinesisDataPackClass()
    : Value_08(0), Value_0c(0), Value_10(0), Value_14(0), Value_18(0), Value_1c(0),
      Value_20(0), Value_24(0), Value_28(0), Value_2c(0), Value_30(0), Value_34(0),
      Value_38(0), Value_3c(0), Value_40(0), Value_44(0), Value_48(0),
      Value_4c(0x3fffff), Value_50(0x3fffff) {
}
REIMPL_CONSTRUCTOR(0x140561a30, TelekinesisDataPackClass);

TelekinesisDataPackClass::~TelekinesisDataPackClass() {
    Value_08 = 0;
    Value_0c = 0;
    Value_10 = 0;
    Value_14 = 0;
    Value_18 = 0;
    Value_1c = 0;
    Value_20 = 0;
    Value_24 = 0;
    Value_28 = 0;
    Value_2c = 0;
    Value_30 = 0;
    Value_34 = 0;
    Value_38 = 0;
    Value_3c = 0;
    Value_40 = 0;
    Value_44 = 0;
    Value_48 = 0;
    Value_4c = 0x3fffff;
    Value_50 = 0x3fffff;
}
REIMPL_DESTRUCTOR(0x140561a80, TelekinesisDataPackClass);

bool TelekinesisDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value_08, sizeof(Value_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_0c, sizeof(Value_0c), nullptr);
    ok &= writer->Write(&Value_10, sizeof(Value_10), nullptr);
    ok &= writer->Write(&Value_14, sizeof(Value_14), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_18, sizeof(Value_18), nullptr);
    ok &= writer->Write(&Value_1c, sizeof(Value_1c), nullptr);
    ok &= writer->Write(&Value_20, sizeof(Value_20), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_24, sizeof(Value_24), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_28, sizeof(Value_28), nullptr);
    ok &= writer->Write(&Value_2c, sizeof(Value_2c), nullptr);
    ok &= writer->Write(&Value_30, sizeof(Value_30), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value_34, sizeof(Value_34), nullptr);
    ok &= writer->Write(&Value_38, sizeof(Value_38), nullptr);
    ok &= writer->Write(&Value_3c, sizeof(Value_3c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Value_40, sizeof(Value_40), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Value_44, sizeof(Value_44), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&Value_48, sizeof(Value_48), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(9);
    ok &= writer->Write(&Value_4c, sizeof(Value_4c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(10);
    ok &= writer->Write(&Value_50, sizeof(Value_50), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140561d10, TelekinesisDataPackClass, Save);

bool TelekinesisDataPackClass::Load(ChunkReaderClass* reader) {
    if (!reader || reader->Micro_Active || reader->Depth < 0 || reader->Depth >= 256) return false;

    // Decode into a copy so a damaged timer, source ID or vector cannot
    // publish half of a lift. Older saves may omit fields. Unknown chunks
    // and extra bytes on a known field are skipped by the close operations.
    auto pending = *this;
    auto consumed = [&]() {
        if (!reader->Depth) return reader->Get_Position() == reader->Get_File_Size();
        return static_cast<std::uint32_t>(reader->Counters[reader->Depth - 1]) == reader->Cur_Chunk_Length();
    };
    auto read = [&](std::int32_t& value) { return reader->Read_Dword(&value, nullptr); };
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: ok &= read(pending.Value_08); break;
                case 1: ok &= read(pending.Value_0c) && read(pending.Value_10) && read(pending.Value_14); break;
                case 2: ok &= read(pending.Value_18) && read(pending.Value_1c) && read(pending.Value_20); break;
                case 3: ok &= read(pending.Value_24); break;
                case 4: ok &= read(pending.Value_28) && read(pending.Value_2c) && read(pending.Value_30); break;
                case 5: ok &= read(pending.Value_34) && read(pending.Value_38) && read(pending.Value_3c); break;
                case 6: ok &= read(pending.Value_40); break;
                case 7: ok &= read(pending.Value_44); break;
                case 8: ok &= read(pending.Value_48); break;
                case 9: ok &= read(pending.Value_4c); break;
                case 10: ok &= read(pending.Value_50); break;
                default: break;
                }
                if (!reader->Close_Micro_Chunk()) return false;
            }
            // Open_Micro_Chunk also returns false for an incomplete header.
            ok &= consumed();
        }
        if (!reader->Close_Chunk()) return false;
    }
    if (!ok || !consumed()) return false;
    *this = pending;
    return true;
}
REIMPL_METHOD(0x140561ac0, TelekinesisDataPackClass, Load);
