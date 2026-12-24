#pragma once
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
class Occlusion_Pass final : public RefCountClass, public MultiLinkedListMember {
public:
    Occlusion_Pass() noexcept = default;
    ~Occlusion_Pass() override;
    virtual bool Test(const std::uint64_t*,void*);
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    std::uint32_t Flags=0;
    std::uint32_t Padding24;
    RefCountClass* Effect=nullptr;
    std::int32_t Mode=0;
    std::uint8_t Enabled=1;
    std::uint8_t Padding35[3];
};
static_assert(sizeof(Occlusion_Pass)==0x38);
static_assert(offsetof(Occlusion_Pass,Flags)==0x20);
static_assert(offsetof(Occlusion_Pass,Effect)==0x28);
static_assert(offsetof(Occlusion_Pass,Mode)==0x30);
static_assert(offsetof(Occlusion_Pass,Enabled)==0x34);
struct Occlusion_Record {float Color[4];std::int32_t Mode;std::uint32_t Padding14;Occlusion_Pass* Pass;};
struct Occlusion_Vector {const void* Table;Occlusion_Record* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Occlusion_Record)==0x20 && offsetof(Occlusion_Record,Pass)==0x18);
static_assert(sizeof(Occlusion_Vector)==0x18);
void* Occlusion_Cache();
template<class T=void,std::size_t Offset=0>T* Occlusion_Field(){static_assert(Offset<=0x18);return reinterpret_cast<T*>(static_cast<unsigned char*>(Occlusion_Cache())+Offset);}
std::uint8_t Occlusion_Enabled();
void Set_Occlusion_Enabled(std::uint8_t);
void Install_Occlusion_Vector(void*) noexcept;
void Shutdown_Occlusion_Cache() noexcept;
void* Delete_Occlusion_Pass(void*,std::uint32_t);
}
