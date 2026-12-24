#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_abo/leaf_api_abo.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/statics/msvc_stl.hpp"
#include <array>
namespace folded {bool Return_True();bool Return_False();}
namespace leaf {void Empty_Routine_XA();}
namespace leaf_hc {void Call_Each_Pointer_Element_140420f70(void*,void*);}
namespace {
using Kind=engine::modes::Coordinator_Kind;
template<class F> void* Method(F p) noexcept{return reinterpret_cast<void*>(p);}
const auto& Tables() noexcept {
 static const auto tables=[] {
  std::array<std::array<void*,13>,3> t{};
  t[0]={Method(leaf::Destroy_Movement_Coordinator_ZZ),Method(leaf::Handle_Steering_Signal_QS),Method(folded::Return_True),
        Method(leaf::Add_Pending_Object_UM),Method(leaf::Remove_Movement_Target_UY),Method(leaf::LandMovementCoordinatorClass_Run_OZ),
        Method(leaf_hc::Call_Each_Pointer_Element_140420f70),Method(folded::Return_False),Method(leaf::Issue_Degenerate_Move_ZT),
        Method(leaf::Empty_Routine_XA),Method(leaf::Empty_Routine_XA),Method(leaf::Update_Formations_AAZ),Method(folded::Return_True)};
  t[1]=t[0];t[1][0]=Method(engine::modes::Delete_Land_Movement_Coordinator);t[1][3]=Method(leaf::Add_Land_Pending_Object_UR);
  t[1][8]=Method(leaf::LandMovementCoordinatorClass_Add_Object_ABO);t[1][12]=Method(leaf::Rebuild_Movement_Formations_AAK);
  t[2]=t[0];t[2][0]=Method(engine::modes::Delete_Space_Movement_Coordinator);t[2][3]=Method(leaf::Add_Unclassified_Pending_Object_UR);
  t[2][4]=Method(leaf::Remove_Inactive_Movement_Target_VB);t[2][5]=Method(leaf::Update_Movement_Groups_ABI);
  t[2][7]=Method(leaf::Select_Nearest_Moving_Target_TO);t[2][8]=Method(leaf::Issue_Space_Degenerate_Move_AAD);
  t[2][9]=Method(leaf::Merge_Compatible_Formations_UJ);t[2][10]=Method(leaf::Merge_Compatible_Formations_UM);
  t[2][12]=Method(leaf::Service_State_Composition_Changed_ABD);return t;
 }();return tables;
}
void* Construct(void* p,std::uint32_t id,Kind kind){engine::modes::Construct_Base_Movement_Coordinator(p,static_cast<std::int32_t>(id));engine::modes::Install_Movement_Coordinator_Table(p,kind);return p;}
void* Delete(void* p,std::uint32_t flags,Kind kind){engine::modes::Install_Movement_Coordinator_Table(p,kind);leaf::Destroy_Movement_Coordinator_AAE(p);if(flags&1)game_stl::Game_Delete(p,0xb8);return p;}
}
const void* engine::modes::Formation_Table() noexcept {
 static const std::array<void*,3> table={Method(leaf::Delete_Formation_UH),Method(leaf::Update_Path_Object_Signal_SK),Method(folded::Return_True)};
 return table.data();
}
void engine::modes::Install_Formation_Table(void* p) noexcept{*static_cast<const void**>(p)=Formation_Table();}
std::uint32_t& engine::modes::Next_Formation_Id() noexcept{static std::uint32_t value=1;return value;}
const void* engine::modes::Movement_Coordinator_Table(Coordinator_Kind k) noexcept{return Tables()[static_cast<unsigned>(k)].data();}
void engine::modes::Install_Movement_Coordinator_Table(void* p,Coordinator_Kind k) noexcept{*static_cast<const void**>(p)=Movement_Coordinator_Table(k);}
void* engine::modes::Construct_Land_Movement_Coordinator(void* p,std::uint32_t id){return Construct(p,id,Kind::Land);}
void* engine::modes::Construct_Space_Movement_Coordinator(void* p,std::uint32_t id){return Construct(p,id,Kind::Space);}
void* engine::modes::Delete_Land_Movement_Coordinator(void* p,std::uint32_t flags){return Delete(p,flags,Kind::Land);}
void* engine::modes::Delete_Space_Movement_Coordinator(void* p,std::uint32_t flags){return Delete(p,flags,Kind::Space);}

namespace {
struct Retirement_Storage {
 game_stl::Vector<std::uint32_t> Indices{};
 void Clear() noexcept {if(Indices.First) game_stl::Free_Storage(&Indices);}
 ~Retirement_Storage(){Clear();}
};
Retirement_Storage& Retirement_State() noexcept {static Retirement_Storage state;return state;}
}
game_stl::Vector<std::uint32_t>& engine::modes::Formation_Retirement_Indices() noexcept {return Retirement_State().Indices;}
void engine::modes::Shutdown_Formation_Retirement_Indices() noexcept {Retirement_State().Clear();}

namespace {
struct Moving_Target_Storage {
 game_stl::Vector<std::uint64_t> Candidates{};
 void Clear() noexcept {if(Candidates.First) game_stl::Free_Storage(&Candidates);}
 ~Moving_Target_Storage(){Clear();}
};
Moving_Target_Storage& Moving_Target_State() noexcept {static Moving_Target_Storage state;return state;}
}
game_stl::Vector<std::uint64_t>& engine::modes::Moving_Target_Candidates() noexcept {return Moving_Target_State().Candidates;}
void engine::modes::Shutdown_Moving_Target_Candidates() noexcept {Moving_Target_State().Clear();}
