#include "planet_evaluator.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include <cstdint>
namespace leaf_du {bool PlanetPerceptualEvaluatorClass_Evaluate_Target(void*,void*);}
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);bool(*Alias)(void*,void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Initialize)(void*);
 void(*Target)(void*,void*);void(*Gather)(void*);
};
struct Diagnostics {Delete Destroy;void*(*Make)(void*);};
struct Listener {Delete Destroy;std::uintptr_t(*Notify)(void*,std::uintptr_t,std::uint32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Table)==0x58&&sizeof(Diagnostics)==0x10&&sizeof(Listener)==0x18);
std::uint32_t Kind(void*){return 3;}
bool False(void*){return false;}
bool True(void*){return true;}
void* Null(void*){return nullptr;}
void* Delete_Diagnostics(void* p,std::uint32_t flags){return leaf::PlanetPerceptualEvaluator_Destroy_RA(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Listener(void* p,std::uint32_t flags){return leaf::PlanetPerceptualEvaluator_Destroy_RA(static_cast<unsigned char*>(p)-0x88,flags);}
// Original primary8b44b8, diagnostics8b4518 and listener8b4530.
const Table table{leaf::PlanetPerceptualEvaluator_Destroy_RA,leaf::PerceptualEvaluatorClass_Evaluate_MI,Kind,False,leaf_du::PlanetPerceptualEvaluatorClass_Evaluate_Target,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Initialize_Planet_Evaluators_XQ,leaf::Set_Nearby_Child_Evaluators_VB,leaf::PlanetPerceptualEvaluatorClass_Gather_Nearby_MJ};
const Diagnostics diagnostics{Delete_Diagnostics,leaf::Create_Evaluator_Diagnostics_QX};
const Listener listener{Delete_Listener,leaf::Handle_Evaluator_Signal_UN,True};
}
void Install_Planet_Evaluator_Tables(void* p) noexcept {
 *static_cast<const Table**>(p)=&table;
 *reinterpret_cast<const Diagnostics**>(static_cast<unsigned char*>(p)+0x18)=&diagnostics;
 *reinterpret_cast<const Listener**>(static_cast<unsigned char*>(p)+0x88)=&listener;
}
}
