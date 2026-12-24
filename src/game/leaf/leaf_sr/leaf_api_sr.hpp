#pragma once
#include <cstdint>
namespace leaf {
void Set_Global_Uniform_Quad_Thunk_SR(float value); // 0x14013d9a0
std::uintptr_t Tick_Editbox_Cursor_SR(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1401e75d0
void Create_UI_Event_SR(void* unused, void* event); // 0x1402e71b0
float Get_Target_Minimum_SR(void* self, void* target); // 0x140566ba0
std::uint32_t Has_Queued_ID_SR(void* self, std::int32_t id); // 0x1402174b0
void* Assign_Named_Int_Vector_SR(void* self, const void* source); // 0x14036beb0
void Fixup_Loaded_Connections_SR(); // 0x1400cc650
void Discard_And_Grow_References_SR(void* self, std::uint64_t count); // 0x1400cd060
void Restore_Fogged_Models_SR(void* self); // 0x1404ea900
void Update_Command_Cost_SR(void* self, void* button); // 0x1402fee40
void Grow_Deque_Map_SR(void* self, std::uint64_t requested); // 0x14007c6b0
void Grow_Pair_Vector_SR(void* self, std::uint64_t count); // 0x1404c06c0
void Grow_Reference_Value_Vector_SR(void* self, std::uint64_t count); // 0x140693a50
void* Insert_Moved_Named_Int_SR(void* self, void* position, void* value); // 0x1405f85d0
void* Insert_Reference_Value_SR(void* self, void* position, void* value); // 0x1406a34f0
void* Insert_Record28_SR(void* self, void* position, const void* value); // 0x140231900
void Grow_Two_String_Vector_SR(void* self, std::uint64_t count, const std::uint8_t* tag); // 0x14024cc00
void Destroy_Particle_Constants_SR(void* self); // 0x14019d950
void Initialize_Async_Socket_SR(void* self); // 0x140227410
void Swap_Command_Objects_SR(void* self, void* first, void* second); // 0x1403d9c10
void Populate_Command_Icons_SR(void* self, void* objects, std::int32_t first, std::int32_t last, std::int32_t visible); // 0x1403e1280
void* Insert_String_Pair_SR(void* self, void* position, const void* value); // 0x140513d80
void Restore_Link_Owners_SR(void* self); // 0x1406c2b20
void Grow_Lua_Map_Vector_SR(void* self, std::uint64_t count); // 0x140253d30
void* Insert_Record12_SR(void* self, void* position, const void* value); // 0x1402d33e0
void Process_Scripts_Response_SR(void* self, void* message, void* stream); // 0x14024f4b0
void* Insert_Composite_State_SR(void* self, void* position, const void* value); // 0x14040af80
std::uintptr_t Update_Network_Timing_SR(void* self); // 0x14027bff0
void* Insert_Interface_Reference_SR(void* self, void* position, const void* value); // 0x140514d70
float Update_Income_Adjustment_SR(void* unused, void* object, void* income_list, std::uint8_t use_global); // 0x1403f5470
bool Load_Shape_Collection_SR(void* self, void* reader); // 0x1404a7ce0
void Create_Trade_Route_Link_SR(void* unused, void* first, void* second, void* route, std::uint8_t force); // 0x1403f5e10
std::uint32_t Send_Reliable_Fragmented_SR(void* self, void* source, std::uint8_t* would_block); // 0x14023d370
void* Construct_Game_Mode_SR(void* self); // 0x14035a5e0
bool Sample_Steering_Curve_SR(void* self, void* records, std::uint32_t time, const float* position, const float* direction, float speed, float* out_position, float* out_direction, float* out_speed); // 0x140625990
}
namespace leaf {void* Create_Trade_Route_Visual_DJ(void* route,const float* from,const float* to,void* first_player,void* second_player,void* scene);} // 0x1405c37d0
namespace leaf {void Set_Trade_Route_Visible_DJ(void* route,std::uint32_t visible);} // 0x1405c3bb0, reached void caller
