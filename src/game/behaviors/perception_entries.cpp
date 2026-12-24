#include "perception_entries.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/modes/perception_grid.hpp"
#include <stdexcept>
namespace {
struct EntryOwner {std::uint8_t Pad[8];DynamicVectorClass<void*> Entries;};
struct Object {std::uint8_t Pad[0x108];EntryOwner* Data;};
struct Behavior {std::uint8_t Pad[0x28];Object* Owner;};
static_assert(offsetof(EntryOwner,Entries)==8);
static_assert(offsetof(Object,Data)==0x108);
static_assert(offsetof(Behavior,Owner)==0x28);
}
namespace engine::behaviors {
DynamicVectorClass<void*>* Perception_Entries(void* behavior) noexcept {
    auto* data=static_cast<Behavior*>(behavior)->Owner->Data;
    return data?&data->Entries:nullptr;
}
bool Append_Perception_Entry(void* behavior,void* entry) {
    auto* entries=Perception_Entries(behavior);if(!entries)return false;
    foundation::append_trivial_vector(entries,entry);return true;
}
engine::modes::Perception_Entry* Create_And_Append_Perception_Entry(void* behavior,void* object,std::int32_t index) {
    if(!Perception_Entries(behavior))throw std::logic_error("perception entry requires AI data owner");
    auto* entry=static_cast<engine::modes::Perception_Entry*>(foundation::Allocate(0xb8));
    bool constructed=false;
    try {
        leaf::Construct_Perception_Grid_Entry_UA(entry);constructed=true;
        entry->Object=object;entry->Index=index;
        if(!Append_Perception_Entry(behavior,entry))throw std::logic_error("perception entry owner disappeared");
    } catch(...) {
        if(constructed)entry->Table->Delete(entry,1);else foundation::Deallocate(entry);
        throw;
    }
    return entry;
}
}
namespace leaf_ei {
void Push_Pointer_To_Holder_Vector(void* self,void* value) {
    (void)engine::behaviors::Append_Perception_Entry(self,value);
}
REIMPL_REPLACE(0x1404f4820,Push_Pointer_To_Holder_Vector);
}
namespace leaf {
void Clear_UnitAI_Grid_Entries_OV(void* self) {
    auto* entries=engine::behaviors::Perception_Entries(self);if(!entries)return;
    if(void* grid=engine::modes::Tactical_Perception_Grid())
        Remove_Object_From_Influence_Grid_MW(grid,static_cast<Behavior*>(self)->Owner);
    for(std::int32_t i=0;i<entries->ActiveCount;++i){
        void* entry=entries->Vector[i];
        if(entry)(*static_cast<void*(***)(void*,std::uint32_t)>(entry))[0](entry,1);
    }
    if(entries->Vector)foundation::resize_trivial_vector(entries,0,false,false);
}
REIMPL_REPLACE(0x1404f4ba0,Clear_UnitAI_Grid_Entries_OV);
}
