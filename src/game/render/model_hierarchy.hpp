#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
namespace game {
// Engine custom type descriptors form a single parent chain.
struct RenderTypeDescriptor { std::uintptr_t ID; RenderTypeDescriptor* Parent; };
struct RenderTypeObject;
struct RenderTypeVTable { void* Slots0To3[4]; RenderTypeDescriptor* (*Get_Type)(RenderTypeObject*); };
struct RenderTypeObject { RenderTypeVTable* VTable; };
struct ModelHierarchyOwner { std::uint8_t Unknown00[0x48]; RenderTypeObject* Model; };
static_assert(offsetof(RenderTypeDescriptor,Parent)==8);
static_assert(offsetof(RenderTypeVTable,Get_Type)==0x20);
static_assert(offsetof(ModelHierarchyOwner,Model)==0x48);
void* Get_Hierarchy_Model(void* self); // 0x1402648b0
void Run_Model_Hierarchy_Selftest(FILE* out);
}
