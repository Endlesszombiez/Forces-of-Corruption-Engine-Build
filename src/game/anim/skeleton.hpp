#pragma once
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include <string>
#include <windows.h>
class ChunkReaderClass;
namespace engine::animation {
struct Bone_Matrix {float Row[3][4];};
class Skeleton_Constants final:public RefCountClass {
public:
 std::uint32_t Animated=0;
 game_stl::Vector<std::string> Names{};
 game_stl::Vector<std::uint16_t> Parents{};
 game_stl::Vector<float> Lengths{};
 game_stl::Vector<Bone_Matrix> Local{},Inverse_Bind{};
 ~Skeleton_Constants() override;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
};
// The instance itself is not reference counted. Hierarchies own one instance;
// copies share immutable constants and own independent pose arrays.
struct Skeleton {
 Skeleton_Constants* Constants=nullptr;
 std::int32_t Count=0;
 std::uint32_t Reserved=0;
 game_stl::Vector<std::uint8_t> Flags{};
 game_stl::Vector<Bone_Matrix> Matrices[3]{};
 RefCountClass* Animation=nullptr;
 float Rate=0;
 std::uint32_t Tail=0;
 Skeleton() noexcept=default;
 ~Skeleton();
 Skeleton(const Skeleton&);
 Skeleton& operator=(const Skeleton&)=delete;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
};
static_assert(sizeof(Bone_Matrix)==0x30);
static_assert(sizeof(Skeleton_Constants)==0x90&&offsetof(Skeleton_Constants,Names)==0x18&&offsetof(Skeleton_Constants,Parents)==0x30&&offsetof(Skeleton_Constants,Lengths)==0x48&&offsetof(Skeleton_Constants,Local)==0x60&&offsetof(Skeleton_Constants,Inverse_Bind)==0x78);
static_assert(sizeof(Skeleton)==0x80&&offsetof(Skeleton,Flags)==0x10&&offsetof(Skeleton,Matrices)==0x28&&offsetof(Skeleton,Animation)==0x70&&offsetof(Skeleton,Rate)==0x78);
void Resize_Skeleton_Constants(void*,std::int32_t);
void Read_Skeleton_Bone(void*,std::int32_t,void*);
void Update_Skeleton_Bind_Pose(void*);
HRESULT Load_Skeleton(Skeleton&,ChunkReaderClass&) noexcept;
HRESULT Create_Loaded_Skeleton(ChunkReaderClass&,Skeleton**) noexcept;
// Context skeleton pointer remains borrowed; the hierarchy takes instance ownership.
bool Load_Skeleton_Into_Context(void*,void*,void*);
void* Copy_Skeleton(void*,const void*);
void Destroy_Skeleton(void*);
void* Delete_Skeleton_Constants(void*,std::uint32_t);
}
