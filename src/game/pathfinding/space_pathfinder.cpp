#include <bit>
#include "game/foundation/angle_wrap.hpp"
#include <immintrin.h>
#include "game/statics/msvc_stl.hpp"
#include "space_pathfinder.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::pathfinding {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Holder_Table {std::uintptr_t(*Reset)(void*);void*(*Delete)(void*,std::uint32_t) noexcept;};
constinit const Delete instance_table[]={Delete_Space_Pathfinder};
constinit const Holder_Table holder_table{Release_Space_Pathfinder_Holder,Delete_Space_Pathfinder_Holder};
constinit Space_Holder holder{const_cast<Holder_Table*>(&holder_table),nullptr};
constinit bool exit_registered=false;
}
Space_Holder& Space_Pathfinder_Holder() noexcept{return holder;}
void*& Space_Pathfinder_Instance() noexcept{return holder.Instance;}
void* Space_Pathfinder_Table() noexcept{return const_cast<Delete*>(instance_table);}
void* Get_Space_Pathfinder(){
 if(holder.Instance)return holder.Instance;
 if(!exit_registered && Register_Space_Pathfinder_Exit()!=0)throw std::runtime_error("Space pathfinder exit registration failed");
 void* memory=game_stl::Game_New(0x200);
 // Preserve construction, publication, then holder-registration order. A failed
 // registration retains the published instance, as in the original getter.
 holder.Instance=memory?leaf::Construct_SpacePathFinder_KT(memory):nullptr;
 auto& registry=foundation::Singleton_Registry();
 if(registry.Last!=registry.End)*registry.Last++=&holder;
 else foundation::Append_Singleton_Holder(&holder);
 return holder.Instance;
}
REIMPL_REPLACE(0x14041a240,Get_Space_Pathfinder);
void* Delete_Space_Pathfinder(void* self,std::uint32_t flags){
 leaf::Destroy_Space_Path_Finder_VZ(self);
 if(flags&1)foundation::Deallocate_Sized(self,0x200);return self;
}
REIMPL_REPLACE(0x140596d00,Delete_Space_Pathfinder);
std::uintptr_t Release_Space_Pathfinder_Holder(void* self){
 return engine::signals::Reset_Dispatcher_Holder(self,foundation::Singleton_Registry());
}
void* Delete_Space_Pathfinder_Holder(void* self,std::uint32_t flags) noexcept{
 static_cast<Space_Holder*>(self)->VTable=const_cast<Holder_Table*>(&holder_table);
 if(flags&1)foundation::Deallocate_Sized(self,0x10);return self;
}
REIMPL_REPLACE(0x1403ac9a0,Delete_Space_Pathfinder_Holder);
void Restore_Space_Pathfinder_Holder_Table() noexcept{holder.VTable=const_cast<Holder_Table*>(&holder_table);}
std::int32_t Register_Space_Pathfinder_Exit(){
 const auto result=std::atexit(Restore_Space_Pathfinder_Holder_Table);if(!result)exit_registered=true;return result;
}
REIMPL_REPLACE(0x140017e30,Register_Space_Pathfinder_Exit);
}

namespace engine::pathfinding {
namespace {constinit Space_Search_Grid_State search_grid{};}
Space_Search_Grid_State& Space_Search_Grid() noexcept {return search_grid;}
Space_Search_Cell Quantize_Space_Search_Cell(const float* point,float heading) {
    const auto quantize=[](float value) {
        if(0.0f>value)value=value-1.0f;
        return _mm_cvttss_si32(_mm_set_ss(value));
    };
    return {quantize((point[0]-search_grid.Origin[0])*search_grid.Scale[0]),
            quantize((point[1]-search_grid.Origin[1])*search_grid.Scale[1]),
            quantize(::Wrap_Degrees_180(heading)*search_grid.Scale[2])};
}
}

namespace engine::pathfinding {
namespace {constinit Space_Search_Direction move_directions[8]={
    {std::bit_cast<float>(0x00000000u),std::bit_cast<float>(0x3f800000u)},
    {std::bit_cast<float>(0x3f800000u),std::bit_cast<float>(0x3f800000u)},
    {std::bit_cast<float>(0x3f800000u),std::bit_cast<float>(0x00000000u)},
    {std::bit_cast<float>(0x3f800000u),std::bit_cast<float>(0xbf800000u)},
    {std::bit_cast<float>(0x00000000u),std::bit_cast<float>(0xbf800000u)},
    {std::bit_cast<float>(0xbf800000u),std::bit_cast<float>(0xbf800000u)},
    {std::bit_cast<float>(0xbf800000u),std::bit_cast<float>(0x00000000u)},
    {std::bit_cast<float>(0xbf800000u),std::bit_cast<float>(0x3f800000u)}
};}
Space_Search_Direction* Space_Search_Move_Directions() noexcept {return move_directions;}
}

namespace engine::pathfinding {
namespace {constinit float path_sample_interval=1.5f*20.0f;}
float& Path_Sample_Interval() noexcept {return path_sample_interval;}
void Initialize_Path_Sample_Interval() noexcept {path_sample_interval=1.5f*20.0f;}
}

namespace engine::pathfinding {
namespace {constinit std::uint8_t path_widths_debug_flag=0;}
std::uint8_t& Path_Widths_Debug_Flag() noexcept {return path_widths_debug_flag;}
}
