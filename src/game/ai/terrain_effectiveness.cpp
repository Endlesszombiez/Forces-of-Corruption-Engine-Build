#include "terrain_effectiveness.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::ai {
namespace {
template<class M,class F>void Destroy(M& map,F tidy)noexcept{
 if(map.Head){auto* n=map.Head->Next;while(n!=map.Head){auto* next=n->Next;tidy(n);game_stl::Game_Delete(n,sizeof(typename M::Node));n=next;}game_stl::Game_Delete(map.Head,sizeof(typename M::Node));}
 if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*sizeof(void*));map={};
}
void Destroy_Inner(Terrain_Weights& map)noexcept{Destroy(map,[](auto*){});}
void Destroy_Outer(Terrain_Map& map)noexcept{Destroy(map,[](auto* n){Destroy_Inner(n->Value);});}
struct Owner{Terrain_Map Map{};bool Active=false,Busy=false;~Owner(){Destroy_Outer(Map);}};
Owner& State(){static Owner owner;return owner;}
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
bool Lookup(void* table,const char* name,std::uint32_t& value){if(!table||!name)return false;const std::string key=name;using Find=bool(*)(void*,const void*,std::uint32_t*);return (*static_cast<Find**>(table))[4](table,&key,&value);}
}
Terrain_Map& Terrain_Effectiveness(){auto& o=State();if(o.Busy)throw std::logic_error("Reentrant terrain map initialization");if(!o.Active){o.Busy=true;Terrain_Map pending{};try{pending.Construct();o.Map=pending;o.Active=true;o.Busy=false;}catch(...){Destroy_Outer(pending);o.Busy=false;throw;}}return o.Map;}
void Initialize_Terrain_Effectiveness(){(void)Terrain_Effectiveness();}
void Shutdown_Terrain_Effectiveness()noexcept{auto& o=State();if(o.Busy)return;Destroy_Outer(o.Map);o.Active=false;}
bool Load_Terrain_Effectiveness(){
 auto* environments=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment);auto* movement=foundation::Movement_Class_Enum_Slot();if(!environments||!movement)return false;
 Document doc;if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,".\\Data\\XML\\AITerrainEffectiveness.xml",true))<0)return false;
 auto* root=doc.Value.Root;if(!root)return false;bool good=true;
 for(std::int32_t i=0;i<root->Children.ActiveCount;++i){auto* environment=root->Children.Vector[i];std::uint32_t terrain=0;if(!environment||!Lookup(environments,environment->Name,terrain)){good=false;continue;}
  for(std::int32_t j=0;j<environment->Children.ActiveCount;++j){auto* entry=environment->Children.Vector[j];std::uint32_t type=0;if(!entry||!Lookup(movement,entry->Name,type)){good=false;continue;}
   const double parsed=std::atof(entry->Text?entry->Text:"");struct Pair{std::uint32_t Key,Padding;double Value;} pair{type,0,0.0>parsed?0.0:parsed};
   struct Result{Terrain_Map::Node* Node;std::uint64_t Inserted;} outer{};struct InnerResult{void* Node;std::uint64_t Inserted;} inner{};
   leaf::Insert_Nested_Map_OF(&Terrain_Effectiveness(),&outer,&terrain);leaf::Insert_Integer_Pointer_QJ(&outer.Node->Value,&inner,&pair);
  }
 }
 return good;
}
}
