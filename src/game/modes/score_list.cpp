#include "score_list.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include <stdexcept>
namespace {
void Require_Empty(void* raw){
 const auto& list=*static_cast<game_stl::List*>(raw);
 if(list.Size)throw std::logic_error("Populated score-list replacement is not supported");
 if(!list.Head||list.Head->Next!=list.Head||list.Head->Prev!=list.Head)throw std::logic_error("Invalid empty score list");
}
void Retire(void* p,unsigned bytes) noexcept {foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uint64_t>(p),bytes);}
}
void* engine::modes::Create_Score_List(){
 void* raw=game_stl::Game_New(0x10);
 try{return Construct_Score_List(raw);}catch(...){Retire(raw,0x10);game_stl::Game_Delete(raw,0x10);throw;}
}
void engine::modes::Delete_Score_List(void* raw){
 if(!raw)return;
 auto& list=*static_cast<game_stl::List*>(raw);
 if(!list.Size){Require_Empty(raw);Retire(list.Head,0x18);}
 // Populated QL cleanup can throw after partial record effects. Leave the owner
 // allocated and propagate; no rollback or populated lifetime guarantee here.
 leaf::Destroy_Score_List_QL(raw);
 Retire(raw,0x10);game_stl::Game_Delete(raw,0x10);
}
void* engine::modes::Replace_Empty_Score_List(void* previous){
 if(previous)Require_Empty(previous);
 void* fresh=Create_Score_List();
 // Valid empty teardown has no record callbacks and cannot allocate.
 Delete_Score_List(previous);return fresh;
}
