#include "space_entry_formations.hpp"
#include "mode_vectors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "core/hook.hpp"
namespace engine::modes {
namespace {
void Destroy_Pairs(void* vector){
    Install_Space_Entry_Pair_Table(vector);
    foundation::free_dynamic_vector_storage(vector);
}
void* Delete_Pairs(void* vector,std::uint32_t flags){
    Destroy_Pairs(vector);
    if(flags&1)foundation::Deallocate_Sized(vector,0x18);
    return vector;
}
void Install(Space_Entry_Formation_State& state){
    Install_Vector_Table(&state.Anchors,Vector_Kind::Object_Pointers);
    Install_Space_Entry_Pair_Table(&state.Ships);
    for(auto& category:state.Categories)Install_Vector_Table(&category,Vector_Kind::Object_Pointers);
}
}
void Install_Space_Entry_Pair_Table(void* vector){
    static void* table[]={reinterpret_cast<void*>(&Delete_Pairs)};
    *static_cast<void***>(vector)=table;
}
Space_Entry_Formation_State* Space_Entry_Formations(){
    static Space_Entry_Formation_State state=[] {Space_Entry_Formation_State value;Install(value);return value;}();
    return &state;
}
void Shutdown_Space_Entry_Formations(){
    auto* state=Space_Entry_Formations();
    // Original clears all eight arrays, then finalizes their empty tables.
    leaf::Clear_Eight_Dynamic_Vectors_PT(state);
    Install(*state);
}
REIMPL_REPLACE(0x1404fb910,Destroy_Pairs);
REIMPL_REPLACE(0x1404fb980,Delete_Pairs);
}
