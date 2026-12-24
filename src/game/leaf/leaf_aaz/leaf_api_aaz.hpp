#pragma once
#include <cstdint>
namespace leaf {
void Measure_Fill_Rates_Forward_AAZ(double* output); // 0x14013f400
void Movie_Done_AAZ(void* self); // 0x140455320
void Match_Story_Player_AAZ(void* self, void* player); // 0x140455590
void Clear_Battle_Selection_AAZ(void* self); // 0x14028c6c0
void Update_Elapsed_Story_AAZ(void* self, const float* elapsed, const std::uint8_t* paused); // 0x140454980
void Update_Inactive_Stories_AAZ(void* self, float elapsed); // 0x14052e7b0
void Check_Proximity_Story_AAZ(void* self, const float* position); // 0x140452030
bool Reparse_Referenced_Type_AAZ(void* self, void* type, void* cursor); // 0x140408160
void Update_Confusion_AAZ(void* self, void* source, void* context); // 0x140717330
}
namespace leaf {
void Match_Proximity_Story_AAZ(void* self,const void* name,const float* position); // 0x140454190
void Match_Linked_Story_AAZ(void* self,void* object,const std::int32_t* kind); // 0x140455130
void Match_String_Story_AAZ(void* self,const char* text); // 0x140455870
bool Update_Formations_AAZ(void* self); // 0x1404f80c0
void Resolve_Object_Effects_AAZ(void* self,void* target); // 0x140502e30
void Clear_Space_Mode_AAZ(void* self); // 0x1404d97a0
}
namespace leaf {
void Refresh_Key_Binding_Controls_AAZ(); // 0x1400aefa0
std::uintptr_t Resolve_Moving_Collision_AAZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140682d00
}
namespace leaf {
bool Begin_Or_Cycle_Cinematic_AAZ(void* self,std::int32_t key); // 0x1402cc080
void Process_Campaign_Selection_AAZ(void* self); // 0x1403e49f0
}
namespace leaf {
void Handle_Planet_Inspection_Event_AAZ(void* event); // 0x140118410
}
namespace leaf {
void Update_Fleet_Movement_AAZ(void* self,void* object); // 0x14068fde0
}
namespace leaf {
bool Select_Highlight_Target_AAZ(void* self,void* source); // 0x140716230
}
namespace leaf {
void Apply_Projectile_Impact_AAZ(void* self,void* projectile,void* impact,void* target,const char* name); // 0x1404cb280
}

namespace leaf {
std::uint32_t Update_Attack_Order_AAZ(void* self,std::uint32_t frame); // 0x14062eeb0
}

namespace leaf {
bool Check_Surface_Range_AAZ(void* self,void* source,void* target); // 0x1405031c0
}

namespace leaf {
std::uint32_t Quick_Load_Recording_AAZ(); // 0x140069040
}

namespace leaf {
void Select_Fleets_For_Budget_AAZ(void* self,float budget,void* destination,void* inputs,float rate,std::int32_t multiplier); // 0x1406d1100
}

namespace leaf {
void Remap_Players_And_Objects_AAZ(void* self,void* source); // 0x140295cf0
}
