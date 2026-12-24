#pragma once
#include <cstdint>
namespace leaf {
bool Query_Category_Weight_RT(void* self,void* table,double* result,std::uint8_t desired); // 0x1407356f0
float* Best_List_Threat_Cell_RT(void* self,float* result,void* cells,std::uint64_t mask,void* player); // 0x1406556c0
float* Best_Rectangle_Threat_Cell_RT(void* self,float* result,const float* rectangle,std::uint64_t mask,void* player); // 0x140655400
float Score_Weighted_Category_RT(void* unused,std::int32_t index,void* policy); // 0x14072b940
float* Solve_Curved_Motion_Intercept_RT(void* unused,float* result,void* object,const float* destination,const float* origin,float radius); // 0x140399450
}

namespace leaf {
// Original shared zero-initialized b2c380..b2c397;producer RT and curve IW.
struct Curved_Intercept_Parameters {float Radius,Travel_Per_Second,Origin_X,Origin_Y,Origin_Z,Projectile_Per_Second;};
static_assert(sizeof(Curved_Intercept_Parameters)==0x18);
Curved_Intercept_Parameters& Curved_Intercept_State() noexcept;
float Evaluate_Curved_Intercept_IW(float time);
}
