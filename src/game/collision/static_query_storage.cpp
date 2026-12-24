#include "static_query_storage.hpp"
namespace collision {
namespace {
game_stl::Vector<void*>* objects[3]{};
game_stl::Vector<std::uint32_t>* ids=nullptr;
game_stl::Vector<std::uint32_t>* nearest_ids=nullptr;
game_stl::Vector<std::uint32_t>* overlap_ids=nullptr;
game_stl::Vector<std::uint32_t>* ion_storm_ids=nullptr;
template<class T>void Clear(game_stl::Vector<T>* p) noexcept {if(p){if(p->First)game_stl::Free_Storage(p);*p={};}}
template<unsigned Index>struct Object_Storage {
 game_stl::Vector<void*> Value{};
 Object_Storage(){objects[Index]=&Value;}
 ~Object_Storage(){Clear(&Value);objects[Index]=nullptr;}
};
template<unsigned Kind=0>struct Id_Storage {
 game_stl::Vector<std::uint32_t> Value{};
 static auto& Slot() noexcept {
  static_assert(Kind<=3);
  if constexpr(Kind==3)return ion_storm_ids;
  else if constexpr(Kind==2)return overlap_ids;
  else if constexpr(Kind==1)return nearest_ids;
  else return ids;
 }
 Id_Storage(){Slot()=&Value;}
 ~Id_Storage(){Clear(&Value);Slot()=nullptr;}
};
}
game_stl::Vector<void*>& Static_Query_Objects(Static_Query kind){
 switch(kind){case Static_Query::Nebula:{static Object_Storage<0> owner;return owner.Value;}
 case Static_Query::IonStorm:{static Object_Storage<1> owner;return owner.Value;}
 default:{static Object_Storage<2> owner;return owner.Value;}}
}
game_stl::Vector<void*>* Peek_Static_Query_Objects(Static_Query kind) noexcept{return objects[static_cast<unsigned>(kind)];}
game_stl::Vector<std::uint32_t>& Static_Query_Ids(){static Id_Storage<> owner;return owner.Value;}
game_stl::Vector<std::uint32_t>* Peek_Static_Query_Ids() noexcept{return ids;}
game_stl::Vector<std::uint32_t>& Nearest_Space_Field_Ids(){static Id_Storage<true> owner;return owner.Value;}
game_stl::Vector<std::uint32_t>* Peek_Nearest_Space_Field_Ids() noexcept{return nearest_ids;}
void Shutdown_Nearest_Space_Field_Ids() noexcept{Clear(nearest_ids);}
game_stl::Vector<std::uint32_t>& Overlapping_Mask_Ids(){static Id_Storage<2> owner;return owner.Value;}
void Shutdown_Overlapping_Mask_Ids() noexcept{Clear(overlap_ids);}
game_stl::Vector<std::uint32_t>& Ion_Storm_Mask_Ids(){static Id_Storage<3> owner;return owner.Value;}
void Shutdown_Ion_Storm_Mask_Ids() noexcept{Clear(ion_storm_ids);}
void Shutdown_Nebula_Objects() noexcept{Clear(objects[0]);}
void Shutdown_Ion_Storm_Objects() noexcept{Clear(objects[1]);}
void Shutdown_Asteroid_Field_Objects() noexcept{Clear(objects[2]);}
void Shutdown_Static_Query_Ids() noexcept{Clear(ids);}
}
