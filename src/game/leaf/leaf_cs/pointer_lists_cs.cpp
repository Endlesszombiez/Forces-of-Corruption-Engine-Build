#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstring>
#include <new>
#include <vector>
#include "game/leaf/leaf_api.hpp"
namespace {
struct CompactPointersCS { void** Entries;std::uint8_t Pad8[0x28-8];std::int8_t Count; };
struct ListValueCS { void* Owner;std::int32_t ID; };
struct ListNodeCS { ListNodeCS* Next;ListNodeCS* Previous;ListValueCS* Value; };
struct ListCS { ListNodeCS* Head; };
static_assert(offsetof(CompactPointersCS,Count)==0x28);
static_assert(offsetof(ListValueCS,ID)==8);
static_assert(offsetof(ListNodeCS,Value)==0x10);
}
namespace leaf {
bool Remove_Compact_Pointer_CS(void* object,void* value) {
    auto* self=static_cast<CompactPointersCS*>(object);
    auto* entries=self->Entries;
    auto count=self->Count;
    if (!entries || count<=0) return false;
    for (std::int8_t index=0;index<count;++index) {
        if (entries[index]!=value) continue;
        const auto remaining=static_cast<std::int8_t>(count-index-1);
        if (remaining) {
            std::memmove(entries+index,entries+index+1,static_cast<std::size_t>(remaining)*8);
            count=self->Count;
        }
        self->Count=static_cast<std::int8_t>(count-1);
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x14059ef20,Remove_Compact_Pointer_CS);
void* Collect_List_Entries_By_ID_CS(void* object,void* output,std::int32_t id) {
    auto* result=::new(output) std::vector<void*>;
    auto* self=static_cast<ListCS*>(object);
    auto* node=self->Head->Next;
    while (node!=self->Head) {
        auto* value=node->Value;
        if (value && value->ID==id) result->push_back(value);
        node=node->Next;
    }
    return output;
}
REIMPL_REPLACE(0x140537960,Collect_List_Entries_By_ID_CS);
void* Collect_List_Entries_By_Owner_CS(void* object,void* output,void* owner,std::uint32_t category) {
    auto* result=::new(output) std::vector<void*>;
    auto* self=static_cast<ListCS*>(object);
    auto* node=self->Head->Next;
    while (node!=self->Head) {
        auto* value=node->Value;
        if (value && value->Owner==owner && static_cast<std::uint8_t>(leaf::Object_Has_Category_CV(value,category))) result->push_back(value);
        node=node->Next;
    }
    return output;
}
REIMPL_REPLACE(0x140537a00,Collect_List_Entries_By_Owner_CS);
}
