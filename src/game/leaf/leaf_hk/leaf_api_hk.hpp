#pragma once
class ChunkReaderClass;
namespace leaf {
// Read nested chunk aa45bcd micro ids0..3 into a four-dword block. Unknown
// fields are skipped; absent fields retain their previous values. Preserves
// the original always-true result, including ignored field-read failures.
bool Read_Four_Dword_Micro_Chunks(void*,ChunkReaderClass*);
}
