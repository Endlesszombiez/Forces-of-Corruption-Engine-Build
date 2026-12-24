#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::ui {
// Process-owned tech-tree state;Active/Space retain adjacent-byte aliasing.
// These survive GUI owner recreation,as the original independent globals do.
struct Tech_Tree_State {std::uint8_t Active=0,Space=0,Reserved[2]{};std::int32_t Dialog=-1;};
static_assert(sizeof(Tech_Tree_State)==8&&offsetof(Tech_Tree_State,Space)==1&&offsetof(Tech_Tree_State,Dialog)==4);
Tech_Tree_State& Tech_Tree() noexcept;
struct Droid_Log_State {std::uint8_t Active=0;std::int32_t Dialog=-1;};
Droid_Log_State& Droid_Log() noexcept;
std::uint32_t* Panel_Offset_Bits() noexcept;
// Shared wrap workspace;both recovered consumers bound writes to1024 UTF16 units.
wchar_t* Wrapped_Text_Scratch() noexcept;
// Shared panel selector survives GUI owner recreation;raw signed/unsigned views.
std::uint32_t& Panel_Phase() noexcept;
template<class T> T* Panel_Phase_Field() noexcept {
 static_assert(std::is_same_v<T,std::int32_t>||std::is_same_v<T,std::uint32_t>);
 return reinterpret_cast<T*>(&Panel_Phase());
}
// Independent process-owned name-to-type map;values are borrowed type pointers.
void* Tech_Tree_Map();
void* Peek_Tech_Tree_Map() noexcept;
void* Tech_Tree_Map_Sentinel();
void Initialize_Tech_Tree_Map();
void Shutdown_Tech_Tree_Map() noexcept;
using Help_Update_Callback=std::uint32_t(*)();
// Separate startup publication;the original slot was beyond GUI_Manager storage.
Help_Update_Callback& Encyclopedia_Help_Callback() noexcept;
int Initialize_Primary_GUI_Manager();
void* Primary_GUI_Manager_Pointer();
void* Peek_Primary_GUI_Manager() noexcept;
void Shutdown_Primary_GUI_Manager();
template<class T=void> T* Primary_GUI_Manager(){return static_cast<T*>(Primary_GUI_Manager_Pointer());}
template<class T,std::size_t Offset> T* Primary_GUI_Field(){
 static_assert(Offset<0x1370);
 if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=0x1370);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Primary_GUI_Manager_Pointer())+Offset);
}
}
