#pragma once
#include <cstdint>

namespace leaf {
void Transform_Point_Affine3x4_Entry(void* matrix,void* point,void* output);
void* Construct_Event_Queue(void* self); // 0x1404b39e0
}

namespace leaf {void* Find_Entry_By_Key_B8_AX(void*,std::int32_t);}
namespace leaf {std::int32_t Pair_Span_Against_Frame_Base_Clamped_AX(void*);}

namespace leaf {float Production_Group_Progress_AX(void* self,std::int32_t group);}
namespace leaf {std::uint64_t Campaign_Start_Planet(void* config,const void* faction_name);}
namespace leaf {std::int32_t Income_Name_Value_AX(void* owner,const void* key);} // 0x1404af380
namespace leaf {std::int32_t Technology_Name_Value_AX(void* owner,const void* key);} // 0x1404af410
namespace leaf {std::int32_t Technology_Limit_Name_Value_AX(void* owner,const void* key);} // 0x1404af2d0
