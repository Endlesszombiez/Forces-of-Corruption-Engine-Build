#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/render_state.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include <windows.h>
#include <d3d9.h>
#include <bit>
#include <cstddef>
#include <limits>
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"

namespace {
// Original names unknown; the partial types name the fields used here.
struct ResourceNameInterface {
    virtual void Slot00() = 0; virtual void Slot01() = 0;
    virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual const char* Get_Name() = 0;
};
struct ResourcePair { void* Instance; ResourceNameInterface* Resource; };
struct ResourceOwner { std::uint8_t Unknown00[0xf0]; std::vector<ResourcePair> Resources; };
static_assert(sizeof(ResourcePair) == 0x10);
static_assert(offsetof(ResourcePair, Resource) == 8);
static_assert(offsetof(ResourceOwner, Resources) == 0xf0);
struct ChildInterface { virtual void Add_Ref() = 0; };
struct ChildOwner { std::uint8_t Unknown00[0x140]; DynamicVectorClass<ChildInterface*> Children; };
static_assert(offsetof(ChildOwner, Children) == 0x140);
struct IndexBufferRange {
    IDirect3DIndexBuffer9* Buffer;
    std::int32_t Capacity;
    std::int32_t Position;
    std::int32_t Pending;
    std::uint8_t Discard;
};
static_assert(offsetof(IndexBufferRange, Capacity) == 8);
static_assert(offsetof(IndexBufferRange, Position) == 0xc);
static_assert(offsetof(IndexBufferRange, Pending) == 0x10);
static_assert(offsetof(IndexBufferRange, Discard) == 0x14);
static_assert(offsetof(D3DLIGHT9, Diffuse) == 4);
static_assert(offsetof(D3DLIGHT9, Specular) == 0x14);
static_assert(offsetof(D3DLIGHT9, Ambient) == 0x24);
static_assert(offsetof(D3DLIGHT9, Position) == 0x34);
static_assert(offsetof(D3DLIGHT9, Direction) == 0x40);
static_assert(offsetof(D3DLIGHT9, Range) == 0x4c);
static_assert(offsetof(D3DLIGHT9, Falloff) == 0x50);
static_assert(offsetof(D3DLIGHT9, Attenuation0) == 0x54);
static_assert(offsetof(D3DLIGHT9, Attenuation1) == 0x58);
static_assert(offsetof(D3DLIGHT9, Attenuation2) == 0x5c);
static_assert(offsetof(D3DLIGHT9, Theta) == 0x60);
static_assert(offsetof(D3DLIGHT9, Phi) == 0x64);
static_assert(sizeof(D3DLIGHT9) == 0x68);
struct BufferStatistics { float Locks; std::uint8_t Unknown04[0x2c]; };
static_assert(sizeof(BufferStatistics) == 0x30);
struct Packet {
    std::uint8_t Unknown00[0x10]; std::int32_t BitCount;
    std::uint8_t Unknown14[0x84]; std::uint8_t Address[0x10]; void* Data;
};
static_assert(offsetof(Packet, BitCount) == 0x10);
static_assert(offsetof(Packet, Address) == 0x98);
static_assert(offsetof(Packet, Data) == 0xa8);
struct PacketSender {
    std::uint8_t Unknown00[0x98]; void* Connection;
    std::uint8_t UnknownA0[0x40]; void* RateLimiter;
};
static_assert(offsetof(PacketSender, Connection) == 0x98);
static_assert(offsetof(PacketSender, RateLimiter) == 0xe0);
struct Link { Link* Next; Link* Previous; };
struct Membership;
struct Member { void* VTable; Membership* Memberships; };
struct Membership { Link Links; Membership* ObjectNext; Member* Object; void* List; };
struct MembershipList {
    void* VTable; Link Sentinel; std::uint8_t Unknown18[0x18];
    std::uint32_t Count; std::uint32_t Unknown34; std::int32_t Cache;
};
static_assert(offsetof(Member, Memberships) == 8);
static_assert(offsetof(Membership, ObjectNext) == 0x10);
static_assert(offsetof(Membership, Object) == 0x18);
static_assert(offsetof(Membership, List) == 0x20);
static_assert(sizeof(Membership) == 0x28);
static_assert(offsetof(MembershipList, Sentinel) == 8);
static_assert(offsetof(MembershipList, Count) == 0x30);
static_assert(offsetof(MembershipList, Cache) == 0x38);
struct PairBits { std::uint32_t X, Y; };
struct FourPairs { PairBits Third, Fourth, First, Second; };
static_assert(sizeof(PairBits) == 8);
static_assert(offsetof(FourPairs, Third) == 0);
static_assert(offsetof(FourPairs, Fourth) == 8);
static_assert(offsetof(FourPairs, First) == 0x10);
static_assert(offsetof(FourPairs, Second) == 0x18);
}

namespace leaf {
void* Copy_Pointer_Vector_BS(void* object, const void* source) {
    auto* self = static_cast<DynamicVectorClass<void*>*>(object);
    auto* other = static_cast<const DynamicVectorClass<void*>*>(source);
    engine::modes::Install_Vector_Table(self, engine::modes::Vector_Kind::Object_Pointers);
    self->Vector = nullptr;
    self->ActiveCount = 0;
    self->VectorMax = other->VectorMax;
    self->IsAllocated = other->IsAllocated;
    const auto capacity = self->VectorMax;
    if (capacity != 0) {
        const auto count = static_cast<std::size_t>(capacity);
        if (self->IsAllocated) {
            self->Vector = static_cast<void**>(HeapAlloc(GetProcessHeap(), 0, count * 8));
        } else {
            const auto bytes = count > std::numeric_limits<std::size_t>::max() / 8
                ? std::numeric_limits<std::size_t>::max() : count * 8;
            self->Vector = static_cast<void**>(foundation::Allocate(bytes));
        }
        self->VectorMax = capacity;
        self->ActiveCount = 0;
        for (std::int32_t i = 0; i < other->ActiveCount; ++i) self->Vector[i] = other->Vector[i];
        self->ActiveCount = other->ActiveCount;
    }
    return self;
}
REIMPL_REPLACE(0x140046190, Copy_Pointer_Vector_BS);
void Append_Child_And_Set_Owner_BS(void* object, void* child_object) { engine::graphics::Attach_Terrain_Shadow(object,child_object); }
void Fill_Spot_Light_BS(std::int32_t index, void* output) { engine::graphics::Fill_Spot_Light(index,output); }
REIMPL_REPLACE(0x140197df0, Fill_Spot_Light_BS);
void* Lock_Index_Buffer_Range_BS(void* object, std::int32_t count) {return engine::graphics::Lock_Dynamic_Index_Buffer(object,count);}


}
