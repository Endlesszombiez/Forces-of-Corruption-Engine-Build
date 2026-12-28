#pragma once
#include <cstdint>
namespace engine::lua {
struct User_Method_Table;
const void* Land_Reinforcement_Status_Type() noexcept;
const void* Land_Reinforcement_Descriptor(void*);
void Install_Land_Reinforcement_Status(void*);
const void* Explore_Status_Type() noexcept;
const void* Explore_Status_Descriptor(void*);
void* Construct_Explore_Status(void*);
void* New_Explore_Status(std::int32_t);
void* Delete_Explore_Status(void*,std::uint32_t);
const void* Ability_Status_Type() noexcept;
const void* Ability_Status_Descriptor(void*);
void* Construct_Ability_Status(void*);
void* New_Ability_Status(std::int32_t type=0x825);
void* Delete_Ability_Status(void*,std::uint32_t);
const void* Tactical_Build_Status_Type() noexcept;
const void* Tactical_Build_Status_Descriptor(void*);
void* Construct_Tactical_Build_Status(void*);
void* New_Tactical_Build_Status(std::int32_t);
void* Delete_Tactical_Build_Status(void*,std::uint32_t);
const User_Method_Table& Blocking_Status_Table() noexcept;
const void* Budget_Status_Type() noexcept;
void* New_Budget_Status(std::int32_t type);
const void* Lightning_Status_Type() noexcept;
void* New_Lightning_Status(std::uint32_t type);
const void* Blocking_Status_Type(bool forever=false) noexcept;
void* Construct_Blocking_Status(void*,bool forever=false);
const void* Bink_Movie_Status_Type() noexcept;
void* New_Bink_Movie_Status(std::int32_t type);
void* New_Blocking_Status(std::uint32_t type,bool forever=false);
void* Delete_Blocking_Status(void*,std::uint32_t flags);
void Publish_Block_Forever(void* script);
}
