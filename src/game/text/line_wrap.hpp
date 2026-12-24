#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::text {
using Wide_Lines=DynamicVectorClass<game_stl::WString>;
// Cookie arrays own every capacity element. Heap-mode arrays retain the original
// raw-storage contract: free/reallocate raw bytes without element destruction.
void Clear_Wide_Lines(Wide_Lines*) noexcept;
void Resize_Wide_Lines(Wide_Lines*,std::int32_t capacity,bool set_count,bool preserve);
void Append_Wide_Line(Wide_Lines*,const game_stl::WString&);
class Owned_Wide_Lines {
public:
 Owned_Wide_Lines() noexcept=default;
 virtual ~Owned_Wide_Lines(){Clear_Wide_Lines(Storage());}
 Owned_Wide_Lines(const Owned_Wide_Lines&)=delete;
 Owned_Wide_Lines& operator=(const Owned_Wide_Lines&)=delete;
 Wide_Lines* Storage() noexcept{return reinterpret_cast<Wide_Lines*>(this);}
 game_stl::WString* Vector=nullptr;std::int32_t ActiveCount=0;
 std::int32_t VectorMax:31=0;std::int32_t IsAllocated:1=0;
};
static_assert(sizeof(Owned_Wide_Lines)==0x18 && offsetof(Owned_Wide_Lines,Vector)==8);
}
