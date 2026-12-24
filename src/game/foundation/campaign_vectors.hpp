#pragma once
#include <cstdint>
namespace engine::resources {
enum class Campaign_Vector_Kind { Override_Values, Trade_Routes, Starting_Forces, Override_Names };
void Install_Campaign_Vector_Table(void*,Campaign_Vector_Kind) noexcept;
void Destroy_Campaign_Override_Values(void*);
void Destroy_Campaign_Trade_Routes(void*);
void Destroy_Campaign_Starting_Forces(void*);
void Destroy_Campaign_Override_Names(void*);
void Clear_Campaign_Override_Values(void*);
void Clear_Campaign_Override_Names(void*);
void Clear_Campaign_Starting_Forces(void*);
void Resize_Campaign_Override_Values(void*,std::int32_t,std::uint8_t,std::uint8_t);
void Resize_Campaign_Override_Names(void*,std::int32_t,std::uint8_t,std::uint8_t);
void Resize_Campaign_Starting_Forces(void*,std::int32_t,std::uint8_t,std::uint8_t);
}
