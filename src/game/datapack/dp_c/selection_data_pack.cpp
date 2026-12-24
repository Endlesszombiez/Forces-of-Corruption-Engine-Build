#include "game/datapack/dp_c/selection_data_pack.hpp"

#include "core/hook.hpp"

SelectionDataPackClass::SelectionDataPackClass()
    : Flag08(false), Object10(nullptr), Object18(nullptr), Object20(nullptr), Object28(nullptr),
      Object30(nullptr), Flag38(true), Text(), Flag60(false) {
    // The original writes the wide string's capacity as 7 (its small-buffer
    // limit), which std::wstring's default constructor also sets.
    // C++ retains the native Save/Load table.
}
REIMPL_CONSTRUCTOR(0x14055be30, SelectionDataPackClass);

SelectionDataPackClass::~SelectionDataPackClass() {
    // C++ retains the native Save/Load table.
    // Releases the five pointers in order. The original repeats the same loop
    // after freeing the string; every slot is already null by then, so that
    // second pass does nothing and is not reproduced.
    ReferencedObjectClass** slots[] = {&Object10, &Object18, &Object20, &Object28, &Object30};
    for (ReferencedObjectClass** slot : slots) {
        if (*slot != nullptr) {
            (*slot)->Release();
            *slot = nullptr;
        }
    }
    // The member string is destroyed after this body, as the original tidies it.
}
REIMPL_DESTRUCTOR(0x14055be70, SelectionDataPackClass);

bool SelectionDataPackClass::Save(ChunkWriterClass* writer) {
    // Micro chunks 0..3 at the caller's level. Every call runs; results are ANDed.
    bool ok = writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Flag08, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Flag38, 1, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write_WString(Text.c_str(), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Flag60, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}
REIMPL_METHOD(0x14055bfe0, SelectionDataPackClass, Save);

bool SelectionDataPackClass::Load(ChunkReaderClass* reader) {
    // Unknown micro ids are skipped. The result is always true.
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0:
            reader->Read(&Flag08, 1, nullptr);
            break;
        case 1:
            reader->Read(&Flag38, 1, nullptr);
            break;
        case 2:
            reader->Read_WString(&Text, nullptr);
            break;
        case 3:
            reader->Read(&Flag60, 1, nullptr);
            break;
        default:
            break;
        }
        reader->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x14055bf50, SelectionDataPackClass, Load);
