#pragma once
#include "game/foundation/uint32_pointer_map.hpp"
#include <string>
namespace engine::graphics {
inline constexpr char Light_Database_Filename[]="./Data/XML/LightSources.xml";
struct Light_Database {
 foundation::UInt32PointerMap Map{};
 std::string Filename;
 std::uint32_t Generation=0;
 bool Loaded=false;
};
Light_Database& Light_Types();
const Light_Database* Peek_Light_Types() noexcept;
void Clear_Light_Types();
void Shutdown_Light_Types();
void* Find_Light_Type(const char*);
bool Load_Light_Types(const char*);
void Parse_Light_Type(void*,void*);
}
