#include "game/datapack/dp_b/gui_data_pack.hpp"

#include "core/hook.hpp"

GUIDataPackClass::GUIDataPackClass()
    : Field_08(-1),
      Field_0C(1.0f),
      Field_10(0),
      Field_14(0),
      Field_18(0),
      Field_1C(0),
      Field_2C(0),
      Bytes_30{0x00, 0x00, 0x00, 0x01} {
    // Fields 0x20, 0x24 and 0x28 are left as allocated, as the original does.
    // Keep the compiler-installed native Save/Load table.
}
REIMPL_CONSTRUCTOR(0x140564ed0, GUIDataPackClass);

GUIDataPackClass::~GUIDataPackClass() {
    // Keep the compiler-installed native Save/Load table.
}
REIMPL_DESTRUCTOR(0x140564f00, GUIDataPackClass);

bool GUIDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Bytes_30[2], 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}
REIMPL_METHOD(0x140564f80, GUIDataPackClass, Save);

bool GUIDataPackClass::Load(ChunkReaderClass* reader) {
    if (!reader || reader->Micro_Active || reader->Depth <= 0 || reader->Depth > 256) return false;
    // Publish the index and leader flag together. Older records may omit a
    // field. Retain its existing value and skip extensions on known fields.
    auto index = Field_08;
    auto leader = Bytes_30[2];
    while (reader->Open_Micro_Chunk()) {
        bool ok = true;
        switch (reader->Cur_Micro_Chunk_Id()) {
            case 0: ok = reader->Read(&index, sizeof(index), nullptr); break;
            case 1: ok = reader->Read(&leader, sizeof(leader), nullptr); break;
            default: break;
        }
        if (!reader->Close_Micro_Chunk() || !ok) return false;
    }
    // A partial micro header or an overlong payload also stops Open_Micro_Chunk.
    if (static_cast<std::uint32_t>(reader->Counters[reader->Depth - 1]) != reader->Cur_Chunk_Length()) return false;
    Field_08 = index;
    Bytes_30[2] = leader;
    return true;
}
REIMPL_METHOD(0x140564f10, GUIDataPackClass, Load);
