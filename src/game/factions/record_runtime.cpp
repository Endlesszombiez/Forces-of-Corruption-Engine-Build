#include "record_runtime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <cstdlib>
namespace engine::factions {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
void* Delete_Vector(void* p,std::uint32_t flags,Vector_Kind kind){Destroy_Vector(p,kind);if(flags&1)game_stl::Game_Delete(p,0x18);return p;}
void* Delete_Faction_Music(void* p,std::uint32_t flags){return Delete_Vector(p,flags,Vector_Kind::Faction_Music);}
void* Delete_Object_Speech(void* p,std::uint32_t flags){return Delete_Vector(p,flags,Vector_Kind::Object_Speech);}
void* Delete_Music_Pointers(void* p,std::uint32_t flags){return Delete_Vector(p,flags,Vector_Kind::Music_Pointers);}
void Destroy_Music_Pointers(void* p){Destroy_Vector(p,Vector_Kind::Music_Pointers);}
const Delete vector_tables[][1]={{Delete_Faction_Music},{Delete_Object_Speech},{Delete_Music_Pointers}};
void* Delete_Interpolator(void* p,std::uint32_t flags){leaf::Linear_Interpolator_Destroy_JL(p);if(flags&1)game_stl::Game_Delete(p,0x28);return p;}
void* Delete_Interpolator_Base(void* p,std::uint32_t flags){Install_Interpolator_Table(p,true);if(flags&1)game_stl::Game_Delete(p,8);return p;}
const void* const interpolator_table[]={reinterpret_cast<const void*>(Delete_Interpolator),reinterpret_cast<const void*>(leaf::Append_Curve_Point_TC),reinterpret_cast<const void*>(leaf::Evaluate_Linear_Pair_Curve_WT),reinterpret_cast<const void*>(leaf::Get_Float_Pair_Bounds_WR)};
const void* const interpolator_base_table[]={reinterpret_cast<const void*>(Delete_Interpolator_Base),reinterpret_cast<const void*>(_purecall),reinterpret_cast<const void*>(_purecall),reinterpret_cast<const void*>(_purecall)};
void* configuration=nullptr;
}
void Install_Vector_Table(void* p,Vector_Kind kind) noexcept{*static_cast<const Delete**>(p)=vector_tables[static_cast<unsigned>(kind)];}
void Destroy_Vector(void* p,Vector_Kind kind){
 Install_Vector_Table(p,kind);
 switch(kind){case Vector_Kind::Faction_Music:leaf::Clear_Registry_Record50_Vector_OJ(p);break;case Vector_Kind::Object_Speech:leaf::Clear_Registry_Record58_Vector_OJ(p);break;case Vector_Kind::Music_Pointers:foundation::free_dynamic_vector_storage(p);break;}
}
void Install_Interpolator_Table(void* p,bool base) noexcept{*static_cast<const void* const**>(p)=base?interpolator_base_table:interpolator_table;}
std::int32_t& Parse_Depth() noexcept{static thread_local std::int32_t depth=0;return depth;}
void Bind_Configuration(void* p) noexcept{configuration=p;}
void Unbind_Configuration(void* p) noexcept{if(configuration==p)configuration=nullptr;}
void* Configuration_Owner() noexcept{return configuration;}
const float* Configuration_Color(bool enemy){if(!configuration)throw std::logic_error("Faction construction requires bound GameConstants");return reinterpret_cast<const float*>(static_cast<const unsigned char*>(configuration)+(enemy?0x344:0x334));}
REIMPL_REPLACE(0x14033df00,Delete_Faction_Music);
REIMPL_REPLACE(0x14033df80,Delete_Object_Speech);
REIMPL_REPLACE(0x14033bfd0,Destroy_Music_Pointers);
REIMPL_REPLACE(0x14033dec0,Delete_Music_Pointers);
REIMPL_REPLACE(0x1402c7340,Delete_Interpolator);
REIMPL_REPLACE(0x1402c7310,Delete_Interpolator_Base);
}
