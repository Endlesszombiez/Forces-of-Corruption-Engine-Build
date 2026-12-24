#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Save_Manager_OF(void* object, void* writer, std::uint8_t flag); // 0x1404b0af0
std::uint8_t Save_Flags_OF(void* object, void* writer); // 0x140529e00
std::uint32_t Save_Grid_OF(void* object, void* writer); // 0x1404fa9e0
std::uint8_t Save_Hints_OF(void* object, void* writer); // 0x1405a9670
}
namespace leaf {
void Queue_Movement_OF(void* object,float* position,float seconds,float x,float y,float z,std::uint8_t polar,void* target,std::uint8_t disabled,std::uint8_t extra); // 0x1404ab990
bool Tangent_From_Point_OF(void* object,const float* position,float heading,const float* point,std::uint8_t side,float* out,float* sweep); // 0x14059c1c0
bool Tangent_To_Destination_OF(void* object,const float* position,float heading,std::uint8_t side,float* out,float* sweep); // 0x14059c640
}
namespace leaf {
void* Partition_First_Float_OF(void* result,void* first,void* last); // 0x1405aa130
void* Partition_Second_Float_OF(void* result,void* first,void* last); // 0x1405aa4d0
void* Partition_Goal_Weights_OF(void* result,std::uint32_t* firstEnd,std::uint32_t* lastBegin,void* weights); // 0x1406c7260
}
namespace leaf {
void* Grow_Grid_Rectangle_OF(void* object,const std::int32_t* values,const std::int32_t* occupied,std::uint32_t maxWidth,std::uint32_t maxHeight,void* result,std::uint8_t checkLeft,std::uint8_t checkTop); // 0x14050cf80
bool Compare_Weighted_Ratio_OF(const void* first,const void* second,float threshold,std::uint8_t category); // 0x14072ac70
float* Path_Bisector_OF(void* object,float* out,std::uint32_t index); // 0x1405c5060
}
namespace leaf {
float* Formation_Position_OF(void* behavior,void* object,float* angles,std::uint8_t* fallback); // 0x1405c3d10
void* Insert_Nested_Map_OF(void* object,void* result,const std::uint32_t* key); // 0x1405f12a0
}
