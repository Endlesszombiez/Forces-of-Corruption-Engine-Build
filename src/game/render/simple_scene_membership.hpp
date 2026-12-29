#pragma once
#include "scene.hpp"
#include "cull_tree.hpp"
namespace engine::graphics {
// ACT-only invalidation for same-count replacements. Hash collisions
// cost a missed sample, never a false match. No native layout change.
inline unsigned long long& Membership_Revision(const void* scene) noexcept {
 static thread_local unsigned long long revisions[256]{};
 return revisions[motion::Index(scene)&255];
}
// Recovered alSimpleScene layout. simple_scene owns its complete lifetime and
// tables; scene_frame owns orchestration. Membership helpers borrow this layout.
struct Simple_Scene_Members {
 std::byte Base[0x220];Scene_Reference_List Renderables;
 std::uint8_t Debug_Camera,Fit_Camera,Submit,Padding26B[5];
 Cull_Tree* Static_Tree;Cull_Tree* Dynamic_Tree;RefCountClass* Light;
};
static_assert(sizeof(Simple_Scene_Members)==0x288&&offsetof(Simple_Scene_Members,Static_Tree)==0x270);
std::uintptr_t Add_Simple_Scene_Object(void*,void*);
std::uintptr_t Remove_Simple_Scene_Object(void*,void*);
std::uintptr_t Clear_Simple_Scene_Culling(void*);
void Construct_Simple_Scene_Culling(void*);
void Enable_Simple_Scene_Culling(void*,std::uint8_t);
void Release_Simple_Scene_Objects(void*);
std::uintptr_t Queue_Simple_Scene(void*,void*);
std::uint32_t Intersect_Simple_Scene(void*,void*);
std::uint32_t Cast_Simple_Scene_Ray(void*,void*);
std::uint32_t Intersect_Scene_Cull_Chain(void*,void*,void*);
}
