#include "delayed_damage.hpp"
namespace gameobject {
void Destroy_Delayed_Damage(void* record){game_stl::Tidy(&static_cast<Delayed_Damage*>(record)->Target);}
void Destroy_Delayed_Damage_Range(void* first,void* last){for(auto* p=static_cast<Delayed_Damage*>(first);p!=last;++p)Destroy_Delayed_Damage(p);}
void Clear_Delayed_Damage(void* storage){auto& v=*static_cast<game_stl::Vector<Delayed_Damage>*>(storage);Destroy_Delayed_Damage_Range(v.First,v.Last);v.Last=v.First;}
void Tidy_Delayed_Damage(void* storage){auto& v=*static_cast<game_stl::Vector<Delayed_Damage>*>(storage);if(!v.First)return;Destroy_Delayed_Damage_Range(v.First,v.Last);game_stl::Deallocate_Bytes(v.First,static_cast<std::uint64_t>(v.End-v.First)*sizeof(Delayed_Damage));v.First=v.Last=v.End=nullptr;}
}
REIMPL_REPLACE(0x140389330,gameobject::Tidy_Delayed_Damage);
REIMPL_REPLACE(0x14038a1f0,gameobject::Destroy_Delayed_Damage);
REIMPL_REPLACE(0x1403ac860,gameobject::Destroy_Delayed_Damage_Range);
REIMPL_REPLACE(0x1403ac8a0,gameobject::Clear_Delayed_Damage);
