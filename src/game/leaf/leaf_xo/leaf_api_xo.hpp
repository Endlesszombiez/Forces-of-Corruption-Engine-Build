#include "game/io/dynamic_vector.hpp"
#pragma once
#include <cstdint>
#include "game/statics/msvc_stl.hpp"
class ChunkReaderClass;
namespace leaf {
std::uint64_t Notify_Speech_Done_XO(game_stl::String* name); // 0x14032e230
void Append_Global_Record_XO(std::int32_t value,void* pointer); // 0x14022e7a0
void Register_Visible_Evaluator_XO(void* self); // 0x14064dc60
void* New_Position_Wrapper_XO(std::uint32_t type); // 0x14060ebd0
void* Construct_Story_Plot_Wrapper_XO(void* self); // 0x140724120
void Load_Effect_Float_XO(void* self,ChunkReaderClass* reader); // 0x14018c1f0
void Load_Effect_Vector4_XO(void* self,ChunkReaderClass* reader); // 0x14018c530
}

namespace leaf {
void* Construct_AI_Free_Store_XO(void* self,void* owner,std::uint8_t flag); // 0x1404d22b0
void Ensure_Key_And_Notify_XO(void* self,std::uint64_t key); // 0x14006bae0
std::uint32_t Load_Budget_Categories_XO(void* self,ChunkReaderClass* reader); // 0x140613bb0
}

namespace leaf {
void* Build_Changed_Game_Entries_XO(void* self); // 0x1400700a0
bool Add_Steam_Workshop_Item_XO(void* self,std::uint64_t id); // 0x140078e20
}

namespace leaf {
bool Load_Quantized_Animation_XO(void* self,ChunkReaderClass* reader,const game_stl::String* name); // 0x14019fb80
}

namespace leaf {
void* Load_Dynamic_Goal_Enum_XO(const void* prefix,const game_stl::String* name); // 0x14046b950
}

namespace leaf {
bool Load_Animation_Sounds_XO(void* self,const game_stl::String* filename,std::uint8_t incremental); // 0x1404770a0
}

namespace leaf {
void* Get_Tactical_Killed_List_XO(void* self); // 0x140485b50
}

namespace leaf {
void Initialize_Planet_Schedule_XO(void* self,void* mode); // 0x1405284b0
}

namespace leaf {
std::uint64_t Rank_Camera_Objects_XO(void* self,DynamicVectorClass<void*>* input); // 0x140520df0
}
