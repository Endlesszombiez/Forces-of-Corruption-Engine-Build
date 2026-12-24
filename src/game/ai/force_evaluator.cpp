#include "force_evaluator.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include <cstring>
namespace leaf_du {bool PlanetPerceptualEvaluatorClass_Evaluate_Target(void*,void*);}
namespace leaf_ed {
std::uint64_t PlanetFriendlyForcePerceptualEvaluatorClass_Forward_Args_To_Helper(void*,void*,void*);
bool PlanetEnemyForcePerceptualEvaluatorClass_Forward_Args_To_Check(void*,void*,void*);
}
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);bool(*Alias)(void*,void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Initialize)(void*);
 void(*Target)(void*,void*);void(*Gather)(void*);std::uint64_t(*Relation)(void*,void*,void*);bool(*Contains)(void*,void*,void*);
 std::uint32_t(*First)(void*);std::uint32_t(*Second)(void*);std::uint32_t(*Player)(void*);bool(*Enemy)(void*);
};
struct Diagnostics {Delete Destroy;void*(*Make)(void*);};
struct Listener {Delete Destroy;void(*Notify)(void*,std::uintptr_t,std::uint32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Table)==17*8&&sizeof(Diagnostics)==16&&sizeof(Listener)==24);
void* Null(void*){return nullptr;}bool False(void*){return false;}bool True(void*){return true;}
std::uint32_t FriendlyToken(void*){return *Perception_Token_Field<std::uint32_t,0x140a43c78>();}
std::uint32_t EnemyToken(void*){return *Perception_Token_Field<std::uint32_t,0x140a43c7c>();}
std::uint32_t PlayerToken(void*){return *Perception_Token_Field<std::uint32_t,0x140a43c4c>();}
std::uint32_t OtherPlayerToken(void*){return *Perception_Token_Field<std::uint32_t,0x140a43c50>();}
std::uint64_t EnemyRelation(void* p,void* object,void* player){return leaf_ed::PlanetEnemyForcePerceptualEvaluatorClass_Forward_Args_To_Check(p,object,player);}
void* DeleteSecondary(void* p,std::uint32_t flags){return Delete_Planet_Force_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* DeleteListener(void* p,std::uint32_t flags){return Delete_Planet_Force_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Table enemy{Delete_Planet_Force_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,leaf_du::PlanetPerceptualEvaluatorClass_Evaluate_Target,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Register_Planet_Force_Evaluators_ZP,leaf::Set_Nearby_Evaluator_Object_VB,leaf::PlanetForcePerceptualEvaluatorClass_Gather_Nearby_MJ,EnemyRelation,leaf::PlanetEnemyForcePerceptualEvaluatorClass_Contains_Force,EnemyToken,FriendlyToken,OtherPlayerToken,True};
const Table friendly{Delete_Planet_Force_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,leaf_du::PlanetPerceptualEvaluatorClass_Evaluate_Target,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Register_Planet_Force_Evaluators_ZP,leaf::Set_Nearby_Evaluator_Object_VB,leaf::PlanetForcePerceptualEvaluatorClass_Gather_Nearby_MJ,leaf_ed::PlanetFriendlyForcePerceptualEvaluatorClass_Forward_Args_To_Helper,leaf::PlanetFriendlyForcePerceptualEvaluatorClass_Contains_Force,FriendlyToken,EnemyToken,PlayerToken,False};
const Diagnostics diagnostics{DeleteSecondary,leaf::Create_Evaluator_Diagnostics_QX};
const Listener listener{DeleteListener,leaf::PlanetForceEvaluator_Receive_Signal_ABN,True};
}
void* Construct_Force_Evaluator_Header(void* p,void* owner,bool is_friendly){
 leaf::Construct_GameObjectPerceptualEvaluator(p,owner);
 *static_cast<const Table**>(p)=is_friendly?&friendly:&enemy;
 *reinterpret_cast<const Diagnostics**>(static_cast<unsigned char*>(p)+0x18)=&diagnostics;
 *reinterpret_cast<const Listener**>(static_cast<unsigned char*>(p)+0x88)=&listener;
 auto* vector=static_cast<unsigned char*>(p)+0xa8;
 engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);
 std::memset(vector+8,0,16);return p;
}
std::uint64_t& Capital_Category_Mask() noexcept {static std::uint64_t value=0;return value;}
void Resolve_Capital_Category(){
 game_stl::String capital{};game_stl::Construct_Empty(&capital);std::memcpy(capital.Buffer,"Capital",8);capital.Size=7;
 foundation::Parse_UInt64_Mask(foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category),&capital,&Capital_Category_Mask());
 game_stl::Tidy(&capital);
}
}
