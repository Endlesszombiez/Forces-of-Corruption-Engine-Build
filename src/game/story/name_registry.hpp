#pragma once
namespace engine::story {
void Initialize_Name_Registry();
void Destroy_Name_Registry() noexcept;
void Populate_Name_Registry();
void* Name_Registry();
template<class T>T* Name_Registry_As(){return static_cast<T*>(Name_Registry());}
}
