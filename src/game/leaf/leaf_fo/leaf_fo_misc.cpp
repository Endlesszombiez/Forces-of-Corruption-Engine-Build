#include "game/application/build_version.hpp"
// Leaf group fo: build-version text, network statistics counters, the sum of
// one counter over the statistics table, and registry value helpers. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>

namespace leaf {
// Recovered elsewhere; called directly because the original addresses are
// replaced (reimpl::call would forward to the replacement by address).
void* Find_Or_Create_Network_Statistics_CU(const void* address, std::uint8_t create);  // 0x14021e910 (leaf_cu)
std::uint64_t Read_Qword_Global_140a7d078();                                          // 0x140216870 (leaf_u)
}  // namespace leaf

namespace leaf_fo {
namespace {

// Network statistics record (0x28 bytes): an address, seven 32-bit counters at
// +8 and an unused dword at +0x24. Counters_08[k] is at offset 8 + 4 * k.
struct NetworkStatisticsRecordFo {
    std::uint64_t Address_00;
    std::uint32_t Counters_08[7];
    std::uint32_t Unknown_24;
};
static_assert(sizeof(NetworkStatisticsRecordFo) == 0x28);
static_assert(offsetof(NetworkStatisticsRecordFo, Counters_08) == 0x08);

// ---- 0x14021d740 -----------------------------------------------------------
// Original name unknown. Returns the version text stored in the object at
// Read_Qword_Global_140a7d078() (a char array at +0x60), or the built-in
// "autobuild" text when that object is missing.
struct VersionInfoFo {
    std::uint8_t Unknown_00[0x60];
    char Text_60[1];
};
static_assert(offsetof(VersionInfoFo, Text_60) == 0x60);

const char* Get_Build_Version_Text() {
    return engine::build::Current().Author();
}

// ---- 0x14021db70 -----------------------------------------------------------
// Original name unknown. When the global at 0x140a7d078 is already set, stores
// its own value back (no change). Otherwise stores the address of the
// placeholder version string at 0x140852e90. The original goes through the
// setter at 0x140216860, which only stores its argument.
void Set_Build_Version_Source_If_Unset() {
    engine::build::Current().Ensure_Source();
}

// ---- 0x14021e3b0 -----------------------------------------------------------
// Original name unknown. Adds amount + 0x1c to counter 1 (+0xc) of the network
// statistics record for the address, creating the record if needed. The first
// argument is not read.


// ---- 0x14021e3e0 -----------------------------------------------------------
// Original name unknown. Same as Add_To_Statistics_Counter_1 for counter 2
// (+0x10), but under the critical section at 0x140a7e2a0.


// Sum of one counter over every statistics record (32-bit wrapping sum).


// ---- 0x14021e730 -----------------------------------------------------------
// Original name unknown. Sums counter 4 (+0x18) over the statistics records.


// ---- 0x14021e770 -----------------------------------------------------------
// Original name unknown. Sums counter 3 (+0x14) over the statistics records.


// ---- 0x14021f8e0 -----------------------------------------------------------
// Original name unknown. Reads a DWORD registry value through the key held at
// the first pointer's target. The float default is stored as its bit pattern in
// the buffer, RegQueryValueExA may overwrite it, and the buffer is read back as
// a float. Returns the default when the key is null.
struct RegistryKeyHolderFo {
    void* Key_00;
};
static_assert(offsetof(RegistryKeyHolderFo, Key_00) == 0x00);

float Read_Registry_Float_Or_Default(void* holder_pointer, const char* name, float default_value) {
    auto* holder = static_cast<RegistryKeyHolderFo*>(holder_pointer);
    if (holder->Key_00 == nullptr) {
        return default_value;
    }
    using RegQueryValueExAFn = std::int32_t (*)(void*, const char*, std::uint32_t*, std::uint32_t*, std::uint8_t*, std::uint32_t*);
    std::uint32_t buffer = std::bit_cast<std::uint32_t>(default_value);
    std::uint32_t size = 4;
    (*reimpl::at<RegQueryValueExAFn>(reimpl::Import::ADVAPI32_RegQueryValueExA))(holder->Key_00, name, nullptr, nullptr,
                                                  reinterpret_cast<std::uint8_t*>(&buffer), &size);
    return std::bit_cast<float>(buffer);
}

// ---- 0x14021fbb0 -----------------------------------------------------------
// Original name unknown. Writes a float to a registry value as REG_DWORD (its
// bit pattern) when the key is not null.
void Write_Registry_Float_Value(void* holder_pointer, const char* name, float value) {
    auto* holder = static_cast<RegistryKeyHolderFo*>(holder_pointer);
    if (holder->Key_00 == nullptr) {
        return;
    }
    using RegSetValueExAFn = std::int32_t (*)(void*, const char*, std::uint32_t, std::uint32_t, const std::uint8_t*, std::uint32_t);
    std::uint32_t bits = std::bit_cast<std::uint32_t>(value);
    (*reimpl::at<RegSetValueExAFn>(reimpl::Import::ADVAPI32_RegSetValueExA))(holder->Key_00, name, 0, 4, reinterpret_cast<const std::uint8_t*>(&bits), 4);
}

}  // namespace
}  // namespace leaf_fo

REIMPL_REPLACE(0x14021d740, leaf_fo::Get_Build_Version_Text);
REIMPL_REPLACE(0x14021db70, leaf_fo::Set_Build_Version_Source_If_Unset);
REIMPL_REPLACE(0x14021f8e0, leaf_fo::Read_Registry_Float_Or_Default);
REIMPL_REPLACE(0x14021fbb0, leaf_fo::Write_Registry_Float_Value);
