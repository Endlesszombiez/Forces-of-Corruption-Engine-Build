#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "execution_path.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_lc/leaf_api_lc.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
namespace leaf_ec {std::int64_t LandExecutionPathFinderClass_Positive_Value_Or_Zero(void*,std::int32_t);}
namespace engine::ai {
namespace {
// Only the synchronous reconstruction of a loaded galactic route matrix
// needs the saved observations. Scheduled updates must refresh normally.
thread_local bool restoring_paths = false;
using Delete=void*(*)(void*,std::uint32_t);
struct Base_Table {Delete Destroy;int(*Initialize)();int(*Edge)();int(*Weight)();};
struct Galactic_Table {Delete Destroy;void*(*Initialize)(void*,void*);std::uint32_t(*Edge)(void*,std::int32_t,std::int32_t);std::int64_t(*Weight)(void*,std::int32_t);};
static_assert(sizeof(Base_Table)==32&&sizeof(Galactic_Table)==32);
struct Land_Table {
    Delete Destroy;
    decltype(&leaf::Initialize_Identity_Matrices_TG) Initialize;
    decltype(&leaf::LandExecutionPathFinderClass_Edge_Cost) Edge;
    decltype(&leaf_ec::LandExecutionPathFinderClass_Positive_Value_Or_Zero) Weight;
};
static_assert(sizeof(Land_Table)==32);
void* Delete_Land_Execution_Path(void* p,std::uint32_t flags) {
    leaf::Destroy_Execution_Path_Finder_KN(p);
    if(flags&1)game_stl::Game_Delete(p,0xa8);
    return p;
}
const Land_Table land{Delete_Land_Execution_Path,leaf::Initialize_Identity_Matrices_TG,
    leaf::LandExecutionPathFinderClass_Edge_Cost,leaf_ec::LandExecutionPathFinderClass_Positive_Value_Or_Zero};
const Base_Table base{leaf::AIExecutionPathFinderClass_Delete,_purecall,_purecall,_purecall};
const Galactic_Table galactic{Delete_Galactic_Execution_Path,leaf::Initialize_Object_Matrices_TT,leaf::GalacticExecutionPathFinderClass_Edge_Cost_NC,leaf::Evaluate_Player_Income_WW};
}
void Build_Initial_Galactic_Paths(void* finder) {
    struct Restore_Flag {
        bool previous = restoring_paths;
        ~Restore_Flag() { restoring_paths = previous; }
    } scope;
    restoring_paths = foundation::load_flag() != 0;
    leaf::Build_Execution_Paths_NI(finder);
}
bool Restoring_Galactic_Paths() noexcept { return restoring_paths; }

void Install_Execution_Path_Base_Table(void* p) noexcept{*static_cast<const Base_Table**>(p)=&base;}
void Install_Land_Execution_Path_Table(void* p) noexcept{*static_cast<const Land_Table**>(p)=&land;}
void Install_Galactic_Execution_Path_Table(void* p) noexcept{*static_cast<const Galactic_Table**>(p)=&galactic;}
void* Delete_Galactic_Execution_Path(void* p,std::uint32_t flags){leaf::Destroy_Execution_Path_Finder_KN(p);if(flags&1)game_stl::Game_Delete(p,0xb0);return p;}
}
