#pragma once
#include <cstdint>
namespace engine::graphics {
void* Hierarchy_Type_Identity() noexcept;
void* Model_Gate_Type_Identity() noexcept;
template<class T>T* Model_Gate_Type() noexcept{return static_cast<T*>(Model_Gate_Type_Identity());}
template<class T> T* Hierarchy_Type() noexcept{return static_cast<T*>(Hierarchy_Type_Identity());}
std::int64_t Hierarchy_Part_Count(void* model);
std::int32_t Hierarchy_Part_Key(void* model,std::int32_t index);
std::uint64_t Hierarchy_Part_By_Name_Id(void* model,std::int32_t index);
std::int32_t Geometry_Vertex_Count(const void* geometry);
std::uint32_t Resolve_Hierarchy_Part_Id(void* owner,void* hierarchy,void** output);
template<class R> R Hierarchy_Count_As(void* p){return static_cast<R>(Hierarchy_Part_Count(p));}
template<class R> R Hierarchy_Key_As(void* p,std::int32_t i){return static_cast<R>(Hierarchy_Part_Key(p,i));}
template<class R> R Geometry_Count_As(const void* p){return static_cast<R>(Geometry_Vertex_Count(p));}
}
