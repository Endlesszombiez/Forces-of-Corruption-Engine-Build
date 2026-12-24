#include "game/datapack/dp_b/hint_data_pack.hpp"

#include "core/hook.hpp"

bool Save_Name_Chunk(ChunkWriterClass* writer, const std::string& name) {
    // Every call runs; the results are ANDed without short circuit.
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write_String(name.c_str(), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}

bool Load_Name_Chunk(ChunkReaderClass* reader, std::string& name) {
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        if (reader->Cur_Chunk_Id() == 0) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                if (reader->Cur_Micro_Chunk_Id() == 1) {
                    // The string is the rest of the micro chunk.
                    reader->Read_String(&name, nullptr);
                }
                reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return true;
}

HintDataPackClass::HintDataPackClass() : Name() {
    // Compiler-owned Save/Load table.
}
REIMPL_CONSTRUCTOR(0x1404ee250, HintDataPackClass);

HintDataPackClass::~HintDataPackClass() {
    // The string's storage is released by the member destructor after this body.
    // Compiler-owned Save/Load table.
}
REIMPL_DESTRUCTOR(0x1404ee270, HintDataPackClass);

bool HintDataPackClass::Save(ChunkWriterClass* writer) {
    return Save_Name_Chunk(writer, Name);
}
REIMPL_METHOD(0x1404ee370, HintDataPackClass, Save);

bool HintDataPackClass::Load(ChunkReaderClass* reader) {
    return Load_Name_Chunk(reader, Name);
}
REIMPL_METHOD(0x1404ee2e0, HintDataPackClass, Load);
