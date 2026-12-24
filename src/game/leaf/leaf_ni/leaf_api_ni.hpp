#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
bool Select_Windowed_Display_NI(bool hardware, bool reference, void* monitor); // 0x140179210
bool Any_File_Newer_NI(const char* directory, const char* target, const char* pattern); // 0x1401bdf70
void Update_Stream_Fades_NI(void* self, std::uint32_t tick); // 0x14022c550
void Recompute_Mode_Modifier_NI(void* self); // 0x14035cd90
void Build_Execution_Paths_NI(void* self); // 0x1406913e0
std::uint32_t TacticalRegionAITargetLocationClass_Load_NI(void* self, ChunkReaderClass* reader); // 0x140725580
}

namespace leaf {
void* Move_Sort_Records_Backward_NI(void* begin, void* end, void* outputEnd); // 0x14010d0a0
void* Insert_Flare_NI(void* self, void* result, const void* pair); // 0x1404829b0
}

namespace leaf {
std::uint32_t Match_Grid_Units_NI(void* self, std::int32_t x, std::int32_t y, void* selector, void* player, std::uint8_t flag, void* excluded); // 0x140654d90
bool Evaluate_Special_Player_Targets_NI(void* self, void* context, double* result); // 0x140666900
void Orient_Units_From_Entry_NI(void* self); // 0x140533220
}
