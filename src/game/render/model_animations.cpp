#include "model_animations.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include <new>
namespace game { std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept; }
namespace {
void Release_Clip(void* object) {if(object)(*reinterpret_cast<void(***)(void*)>(object))[1](object);}
// Native ownership policy: allocation failure must release the temporary ref.
// An ID allocation failure still leaves the preceding clip publication intact.
struct Temporary_Reference {
    void* Object;
    ~Temporary_Reference(){Release_Clip(Object);}
    void Release(){auto* object=Object;Object=nullptr;Release_Clip(object);}
};
struct ReferenceAndIds {std::uint8_t Pad[0x10];game_stl::Vector<void*> References[119];game_stl::Vector<std::uint32_t> Ids[119];};
static_assert(offsetof(ReferenceAndIds,References)==0x10&&offsetof(ReferenceAndIds,Ids)==0xb38);
struct PointerRangeSlot {void** Begin;void** End;};
struct RangeEntry {std::intptr_t Begin_00,End_08;std::uintptr_t Capacity;};
struct RangeTable {std::uint8_t Pad[0x10];RangeEntry Entries_10[1];};
struct RangeOwner {std::uint8_t Pad[0xb0];void* Table_b0;};
struct Entry24 {std::int32_t* Values_0;std::uint8_t Pad[0x10];};
struct OwnerEntries_b38 {std::uint8_t Pad[0xb38];Entry24 Entries_b38[0x100];};
static_assert(sizeof(Entry24)==0x18&&sizeof(RangeEntry)==0x18);
}
namespace engine::graphics {
void* Model_Animations::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Model_Animations::operator delete(void* object) noexcept {foundation::Deallocate_Sized(object,sizeof(Model_Animations));}
Model_Animations::~Model_Animations(){
    for(int i=118;i>=0;--i)if(Ids[i].First)game_stl::Free_Storage(&Ids[i]);
    for(int i=118;i>=0;--i){auto& group=Animations[i];if(!group.First)continue;
        auto* stop=group.Last;for(auto* item=group.First;item!=stop;++item)Release_Clip(*item);
        game_stl::Free_Storage(&group);
    }
}
}
namespace leaf {
void* Construct_Model_Anims_List_KX(void* self) {
    return ::new(self) engine::graphics::Model_Animations;
}
REIMPL_REPLACE(0x1402634a0,leaf::Construct_Model_Anims_List_KX);
void* ModelAnimsListClass_Delete_NT(void* self,std::uint32_t flags) {
    auto* object=static_cast<engine::graphics::Model_Animations*>(self);
    if(flags&1) delete object;
    else object->~Model_Animations();
    return self;
}
REIMPL_REPLACE(0x140263cd0,leaf::ModelAnimsListClass_Delete_NT);
void Append_Reference_And_Id_UC(void* self,void* object,std::uint32_t id,std::int32_t index) {
    auto* p=static_cast<ReferenceAndIds*>(self);auto& v=p->References[index];
    // Signatures from call sites 140278f13/36/58: slots 0 AddRef, 1 Release; results ignored.
    if(object) reinterpret_cast<void(*)(void*,void*,std::uint32_t,std::uint32_t)>((*static_cast<void***>(object))[0])(object,object,id,static_cast<std::uint32_t>(index));
    Temporary_Reference temporary{object};
    if(v.Last==v.End) Insert_Ref_Vector_TB(&v,v.Last,&object);else {*v.Last=object;if(object) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[0])(object);++v.Last;}
    temporary.Release();auto& ids=p->Ids[index];if(ids.Last==ids.End) Insert_Dword_SX(&ids,ids.Last,&id);else {*ids.Last=id;++ids.Last;}
}
REIMPL_REPLACE(0x140278ee0,leaf::Append_Reference_And_Id_UC);
void* Slot_Pointer_At_Or_Null(void* self, std::int32_t group, std::uint32_t index) {
    if (static_cast<std::uint32_t>(group) > 0x76u) {
        return nullptr;
    }
    auto* slot = reinterpret_cast<PointerRangeSlot*>(static_cast<std::uint8_t*>(self) +
                                                     static_cast<std::int64_t>(group) * 24 + 0x10);
    const auto span = reinterpret_cast<std::intptr_t>(slot->End) - reinterpret_cast<std::intptr_t>(slot->Begin);
    const auto count = static_cast<std::uint32_t>(span >> 3);
    if (index >= count) {
        return nullptr;
    }
    return slot->Begin[index];
}
REIMPL_REPLACE(0x14027b480, leaf::Slot_Pointer_At_Or_Null);
std::int32_t Get_Int_From_Table24(void* self, std::int32_t index, std::uint32_t sub) {
    auto* owner = static_cast<OwnerEntries_b38*>(self);
    const std::int32_t* values = owner->Entries_b38[index].Values_0;
    return values[sub];
}
REIMPL_REPLACE(0x14027b4b0,Get_Int_From_Table24);
std::int64_t Pointer_Range_Count(void* self, std::int32_t index) {
    auto* table = static_cast<RangeTable*>(self);
    const RangeEntry& entry = (&table->Entries_10[0])[index];
    return (entry.End_08 - entry.Begin_00) >> 3;
}
REIMPL_REPLACE(0x14027b4d0, Pointer_Range_Count);
std::int64_t Pointer_Range_Count_Of_Field_B0(void* self, std::int32_t index) {
    auto* owner = static_cast<RangeOwner*>(self);
    if (owner->Table_b0 == nullptr) {
        return 0;
    }
    return Pointer_Range_Count(owner->Table_b0, index);
}
REIMPL_REPLACE(0x140264a40, Pointer_Range_Count_Of_Field_B0);
std::int64_t Object_Model_Animation_Count(void* self,std::int32_t group) {
    void* model=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(self)+0x2a0);
    return model?Pointer_Range_Count_Of_Field_B0(model,group):0;
}
REIMPL_REPLACE(0x140397ae0,Object_Model_Animation_Count);
}
namespace leaf_fb {
// ---- 0x140263fa0 ------------------------------------------------------------
// Original name unknown. Computes the length of the text argument (the fifth
// argument, on the stack), converts it to a 32-bit value and calls 0x140215a30
// (text, length, 0) to get an id, then tail-jumps to 0x140278ee0 with
// (owner.+0xb0, arg2, id, arg3). The fourth argument (r9) is overwritten by
// arg3 before the call, so it is unused.
struct TextForwardOwner {
    std::uint8_t Unknown00[0xb0];
    void* Object_B0;
};
static_assert(offsetof(TextForwardOwner, Object_B0) == 0xb0);

void Forward_Text_To_Object_B0(void* self_void, void* arg2, std::int32_t arg3, std::uintptr_t /*unused r9*/,
                               const char* text) {
    std::size_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    const auto length32 = static_cast<std::uint32_t>(length);
    const std::uint32_t id = game::crc32_bytes(text, length32, std::uint32_t{0});
    leaf::Append_Reference_And_Id_UC(static_cast<TextForwardOwner*>(self_void)->Object_B0, arg2, id, arg3);
}


REIMPL_REPLACE(0x140263fa0,Forward_Text_To_Object_B0);
}
