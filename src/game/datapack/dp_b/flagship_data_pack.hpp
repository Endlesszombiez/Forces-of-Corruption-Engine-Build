#pragma once
// FlagshipDataPackClass: independent BaseDataPack and SignalListener vtables.
#include <cstddef>
#include <cstdint>
#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/render/multi_linked_list_member.hpp"

class FlagshipDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140865be0;
    static constexpr std::uintptr_t kListenerVTable = 0x140865bf8;
    FlagshipDataPackClass();
    ~FlagshipDataPackClass(); // Nonvirtual; deletion is through the secondary interface.
    bool Save(ChunkWriterClass* writer) override;
    bool Load(ChunkReaderClass* reader) override;
    struct ListenerStorage {
        void* VTable;
        MultiLinkedListNode* Chain;
    } Listener;
    GameObjectVectorClass Objects;
    std::uint8_t Flag_30;
    std::uint8_t Flag_31;
    std::uint8_t Padding_32[6];
};
static_assert(sizeof(FlagshipDataPackClass) == 0x38);
static_assert(offsetof(FlagshipDataPackClass, Listener) == 8);
static_assert(offsetof(FlagshipDataPackClass, Objects) == 0x18);
static_assert(offsetof(FlagshipDataPackClass, Flag_30) == 0x30);
static_assert(offsetof(FlagshipDataPackClass, Flag_31) == 0x31);
