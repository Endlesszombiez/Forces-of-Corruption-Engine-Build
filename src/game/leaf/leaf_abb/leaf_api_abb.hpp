#pragma once
#include <cstdint>
namespace leaf {
void Benchmark_Render_Effects_Forward_ABB(double* results); // 0x14013f410
void Story_Compare_Value_ABB(void* object, const std::int32_t* value); // 0x140453f80
void Story_Difficulty_ABB(void* object); // 0x140454940
void Story_Variable_Comparison_ABB(void* object); // 0x140454c00
void Story_Match_Name_ABB(void* object, const void* name, void* context); // 0x140453e20
void Story_Count_Type_ABB(void* object, void* type, void* context); // 0x140454780
void Story_Base_Destruction_ABB(void* object, void* target, const std::int32_t* kind); // 0x1404545f0
void Story_Credit_Threshold_ABB(void* object, void* target, void* player); // 0x1404543b0
std::uintptr_t Load_Standalone_Map_ABB(const void* filename); // 0x140065a30
void Tactical_Mode_Activate_ABB(void* object); // 0x1403b7af0
void Refresh_Land_Key_Bindings_ABB(); // 0x1400ac260
void Refresh_Space_Key_Bindings_ABB(); // 0x1400b0640
void Story_Planet_ABB(void* object, void* target); // 0x1405dc4f0
void Update_Hardpoint_Damage_ABB(void* object, std::uint32_t frame); // 0x1403a76b0
void Select_Parent_Planet_ABB(void* object, void* gadget); // 0x1403cd1b0
void Story_Battle_Won_ABB(void* object, const std::int32_t* kind, void* planet); // 0x140455a50
void Tactical_Mode_Deactivate_ABB(void* object); // 0x1403bbd70
std::uint32_t Surface_Progress_Update_ABB(void* object, void* target, std::int32_t frame); // 0x1406450b0
bool Confuse_Activate_ABB(void* object, void* source, void* context); // 0x140716c80
void Cancel_Speech_Events_ABB(void* object); // 0x1405303b0
void Update_Ability_Target_ABB(void* object, void* source); // 0x140715450
void Planet_Income_Event_ABB(void* event); // 0x14010fd30
void Resolve_Fleet_Target_ABB(void* object); // 0x140648370
void Open_Multiplayer_Connect_ABB(std::int32_t kind,std::uint8_t flag); // 0x1400c7680
void Refresh_Production_Panel_ABB(void* object); // 0x1403edd00
bool Select_Combat_Survivors_ABB(void* object,void* input,void* budget_pointer,void** preserved,std::uint8_t filter,std::int32_t layer,void** killer); // 0x14060a140
void Remap_Players_And_Objects_ABB(void* object,void* input,std::uint8_t preserve_relations); // 0x140294fa0
std::uint32_t Update_Attack_Target_ABB(void* object,void* owner,std::uint32_t frame); // 0x140633ae0
}
