#include "game/model/vertex_types.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/model/vertex_formats.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <utility>
namespace model {
namespace {
Vertex_Type* Delete_Type(Vertex_Type* object, std::uint32_t flags) noexcept {
    if (!object) return nullptr;
    std::destroy_at(object);
    if (flags & 1) foundation::Deallocate_Sized(object, sizeof(Vertex_Type));
    return object;
}
template <std::size_t Index> struct Format;
template <> struct Format<0> {
    static auto Size() noexcept { return vertex_format_stride_24(); }
    static auto Flags() noexcept { return vertex_format_flags_12(); }
    static auto Name() noexcept { return vertex_format_name_n(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_n;
    static constexpr auto Unpack = vertex_format_pack_n;
};
template <> struct Format<1> {
    static auto Size() noexcept { return vertex_format_stride_32(); }
    static auto Flags() noexcept { return vertex_format_flags_d2(); }
    static auto Name() noexcept { return vertex_format_name_nc(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nc;
    static constexpr auto Unpack = vertex_format_unpack_nc;
};
template <> struct Format<2> {
    static auto Size() noexcept { return vertex_format_stride_32(); }
    static auto Flags() noexcept { return vertex_format_flags_112(); }
    static auto Name() noexcept { return vertex_format_name_nu2(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nu2;
    static constexpr auto Unpack = vertex_format_pack_nu2;
};
template <> struct Format<3> {
    static auto Size() noexcept { return vertex_format_stride_36(); }
    static auto Flags() noexcept { return vertex_format_flags_152(); }
    static auto Name() noexcept { return vertex_format_name_nu2c(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nu2c;
    static constexpr auto Unpack = vertex_format_unpack_nu2c;
};
template <> struct Format<4> {
    static auto Size() noexcept { return vertex_format_stride_44(); }
    static auto Flags() noexcept { return vertex_format_flags_40212(); }
    static auto Name() noexcept { return vertex_format_name_nu2u3(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nu2u3;
    static constexpr auto Unpack = vertex_format_unpack_nu2u3;
};
template <> struct Format<5> {
    static auto Size() noexcept { return vertex_format_stride_56(); }
    static auto Flags() noexcept { return vertex_format_flags_140312(); }
    static auto Name() noexcept { return vertex_format_name_nu2u3u3(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nu2u3u3;
    static constexpr auto Unpack = vertex_format_unpack_nu2u3u3;
};
template <> struct Format<6> {
    static auto Size() noexcept { return vertex_format_stride_60(); }
    static auto Flags() noexcept { return vertex_format_flags_140352(); }
    static auto Name() noexcept { return vertex_format_name_nu2u3u3c(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_float;
    static constexpr auto Pack = vertex_format_pack_nu2u3u3c;
    static constexpr auto Unpack = vertex_format_unpack_nu2u3u3c;
};
template <> struct Format<7> {
    static auto Size() noexcept { return vertex_format_stride_24(); }
    static auto Flags() noexcept { return vertex_format_flags_zero(); }
    static auto Name() noexcept { return vertex_format_name_rskin_nu2(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_short;
    static constexpr auto Pack = vertex_format_pack_rskin_nu2;
    static constexpr auto Unpack = vertex_format_unpack_rskin_nu2;
};
template <> struct Format<8> {
    static auto Size() noexcept { return vertex_format_stride_32(); }
    static auto Flags() noexcept { return vertex_format_flags_zero(); }
    static auto Name() noexcept { return vertex_format_name_rskin_nu2c(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_short;
    static constexpr auto Pack = vertex_format_pack_rskin_nu2c;
    static constexpr auto Unpack = vertex_format_unpack_rskin_nu2c;
};
template <> struct Format<9> {
    static auto Size() noexcept { return vertex_format_stride_52(); }
    static auto Flags() noexcept { return vertex_format_flags_zero(); }
    static auto Name() noexcept { return vertex_format_name_rskin_nu2u3u3(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_short;
    static constexpr auto Pack = vertex_format_pack_rskin_nu2u3u3;
    static constexpr auto Unpack = vertex_format_unpack_rskin_nu2u3u3;
};
template <> struct Format<10> {
    static auto Size() noexcept { return vertex_format_stride_52(); }
    static auto Flags() noexcept { return vertex_format_flags_811e(); }
    static auto Name() noexcept { return vertex_format_name_b4i4_nu2(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_bone;
    static constexpr auto Pack = vertex_format_pack_b4i4_nu2;
    static constexpr auto Unpack = vertex_format_unpack_b4i4_nu2;
};
template <> struct Format<11> {
    static auto Size() noexcept { return vertex_format_stride_56(); }
    static auto Flags() noexcept { return vertex_format_flags_815e(); }
    static auto Name() noexcept { return vertex_format_name_b4i4_nu2c(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_bone;
    static constexpr auto Pack = vertex_format_pack_b4i4_nu2c;
    static constexpr auto Unpack = vertex_format_unpack_b4i4_nu2c;
};
template <> struct Format<12> {
    static auto Size() noexcept { return vertex_format_stride_76(); }
    static auto Flags() noexcept { return vertex_format_flags_14831e(); }
    static auto Name() noexcept { return vertex_format_name_b4i4_nu2u3u3(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_bone;
    static constexpr auto Pack = vertex_format_pack_b4i4_nu2u3u3;
    static constexpr auto Unpack = vertex_format_unpack_b4i4_nu2u3u3;
};
template <> struct Format<13> {
    static auto Size() noexcept { return vertex_format_stride_80(); }
    static auto Flags() noexcept { return vertex_format_flags_14835e(); }
    static auto Name() noexcept { return vertex_format_name_b4i4_nu2u3u3c(); }
    static constexpr bool Skin = true;
    static constexpr auto Normal = vertex_format_normal_bone;
    static constexpr auto Pack = vertex_format_pack_b4i4_nu2u3u3c;
    static constexpr auto Unpack = vertex_format_unpack_b4i4_nu2u3u3c;
};
template <> struct Format<14> {
    static auto Size() noexcept { return vertex_format_stride_24(); }
    static auto Flags() noexcept { return vertex_format_flags_zero(); }
    static auto Name() noexcept { return vertex_format_name_grass(); }
    static constexpr bool Skin = false;
    static constexpr auto Normal = vertex_format_normal_default;
    static constexpr auto Pack = vertex_format_pack_grass;
    static constexpr auto Unpack = vertex_format_unpack_grass;
};
template <std::size_t Index> std::uint32_t Size(const Vertex_Type*) noexcept { return static_cast<std::uint32_t>(Format<Index>::Size()); }
template <std::size_t Index> std::uint32_t Flags(const Vertex_Type*) noexcept { return static_cast<std::uint32_t>(Format<Index>::Flags()); }
template <std::size_t Index> const char* Name(const Vertex_Type*) noexcept { return Format<Index>::Name(); }
template <std::size_t Index> bool Skin(const Vertex_Type*) noexcept { return Format<Index>::Skin; }
template <std::size_t Index> const D3DVERTEXELEMENT9* Elements(const Vertex_Type*) noexcept { return Vertex_Declaration_Elements(Index); }
std::uint32_t Position(const Vertex_Type* self, const void* packed, void* out) noexcept { return vertex_format_position(reinterpret_cast<std::uintptr_t>(self),packed,out); }
template <std::size_t Index> std::uint32_t Normal(const Vertex_Type* self, const void* packed, void* out) noexcept {
    if constexpr (Index==14) return vertex_format_normal_default(reinterpret_cast<std::uintptr_t>(self),reinterpret_cast<std::uintptr_t>(packed),out);
    else return Format<Index>::Normal(reinterpret_cast<std::uintptr_t>(self),packed,out);
}
template <std::size_t Index> std::uint32_t Pack(const Vertex_Type* self, void* packed, const void* general) noexcept { return Format<Index>::Pack(reinterpret_cast<std::uintptr_t>(self),packed,general); }
template <std::size_t Index> std::uint64_t Unpack(const Vertex_Type* self, void* general, const void* packed) noexcept { return Format<Index>::Unpack(reinterpret_cast<std::uintptr_t>(self),general,packed); }
template <std::size_t Index> constexpr Vertex_Type_Methods Methods{Delete_Type,Size<Index>,Flags<Index>,Elements<Index>,Name<Index>,Skin<Index>,Position,Normal<Index>,Pack<Index>,Unpack<Index>};
constexpr const Vertex_Type_Methods* Tables[] = {
    &Methods<0>,
    &Methods<1>,
    &Methods<2>,
    &Methods<3>,
    &Methods<4>,
    &Methods<5>,
    &Methods<6>,
    &Methods<7>,
    &Methods<8>,
    &Methods<9>,
    &Methods<10>,
    &Methods<11>,
    &Methods<12>,
    &Methods<13>,
    &Methods<14>,
};
using Types = std::array<Vertex_Type*,Vertex_Declaration_Count>;
void Release(Types& types) noexcept { for(auto*& object:types) if(auto* old=std::exchange(object,nullptr)) old->Methods->Delete(old,1); }
struct Type_Storage { Types Items{}; ~Type_Storage(){Release(Items);} };
Type_Storage& Storage() noexcept { static Type_Storage storage; return storage; }
} // namespace
HRESULT Initialize_Vertex_Types() noexcept {
    if(Storage().Items[0]) return S_OK;
    Types pending{};
    try {
        for(std::size_t i=0;i<pending.size();++i) pending[i]=::new(foundation::Allocate(sizeof(Vertex_Type))) Vertex_Type{Tables[i]};
    } catch(const std::bad_alloc&) { Release(pending); return E_OUTOFMEMORY; }
    Storage().Items.swap(pending); return S_OK;
}
void Clear_Vertex_Types() noexcept { Release(Storage().Items); }
int Register_Vertex_Types_Exit() noexcept { (void)Storage(); return std::atexit(Clear_Vertex_Types); }
Vertex_Type* Get_Vertex_Type(std::int32_t index) noexcept { return index>=0 && static_cast<std::size_t>(index)<Vertex_Declaration_Count ? Storage().Items[index] : nullptr; }
const char* Vertex_Type_Name(std::int32_t index) noexcept { auto* type=Get_Vertex_Type(index);return type ? type->Methods->Name(type) : nullptr; }
std::int32_t Find_Vertex_Type(const char* name) noexcept {
    if(!name) return -1;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(Vertex_Declaration_Count);++i) {
        if(const auto* candidate=Vertex_Type_Name(i);candidate && _stricmp(name,candidate)==0) return i;
    }
    return -1;
}
std::uint64_t Unpack_Vertex(std::int32_t index, void* general, const void* packed) noexcept {
    initialize_general_vertex(general);auto* type=Get_Vertex_Type(index);
    return type ? type->Methods->Unpack(type,general,packed) : 0;
}
REIMPL_REPLACE(0x14017c790,model::Delete_Type);
REIMPL_REPLACE(0x1400139c0,model::Register_Vertex_Types_Exit);
REIMPL_REPLACE(0x1407eb540,model::Clear_Vertex_Types);
} // namespace model
