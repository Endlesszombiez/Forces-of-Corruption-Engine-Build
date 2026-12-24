#include "game/datapack/dp_b/marker_data_pack.hpp"

#include "core/hook.hpp"
#include "game/datapack/dp_b/hint_data_pack.hpp"

MarkerDataPackClass::MarkerDataPackClass() : Name() {
    // Compiler-owned Save/Load table.
}
REIMPL_CONSTRUCTOR(0x1405628b0, MarkerDataPackClass);

MarkerDataPackClass::~MarkerDataPackClass() {
    // The string's storage is released by the member destructor after this body.
    // Compiler-owned Save/Load table.
}
REIMPL_DESTRUCTOR(0x1405628d0, MarkerDataPackClass);

// Same body as the shared original at 0x1404ee370 (registered under Hint).
bool MarkerDataPackClass::Save(ChunkWriterClass* writer) {
    return Save_Name_Chunk(writer, Name);
}

// Same body as the shared original at 0x1404ee2e0 (registered under Hint).
bool MarkerDataPackClass::Load(ChunkReaderClass* reader) {
    return Load_Name_Chunk(reader, Name);
}
