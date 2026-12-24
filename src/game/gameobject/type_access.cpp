#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
namespace {
struct Ext110 {std::uint8_t Pad[0x50];void* Ptr_50;void* Ptr_58;};
struct Data28 {std::uint8_t Pad[0x110];Ext110* Ext_110;};
struct Holder28 {std::uint8_t Pad[0x28];Data28* Data_28;};
static_assert(offsetof(Ext110,Ptr_58)==0x58&&offsetof(Data28,Ext_110)==0x110&&offsetof(Holder28,Data_28)==0x28);
void* Query(void* self,std::int32_t id){return (*static_cast<void*(***)(void*,std::int32_t)>(self))[2](self,id);}
}
namespace leaf {
void* Owner_Ext110_Ptr_58_Or_Null(void* self) {
    auto* holder = static_cast<Holder28*>(self);
    Ext110* ext = holder->Data_28->Ext_110;
    if (ext != nullptr) {
        return ext->Ptr_58;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140404be0,Owner_Ext110_Ptr_58_Or_Null);
void* Owner_Ext110_Ptr_50_Or_Null(void* self) {
    auto* holder = static_cast<Holder28*>(self);
    if (holder->Data_28 != nullptr) {
        Ext110* ext = holder->Data_28->Ext_110;
        if (ext != nullptr) {
            return ext->Ptr_50;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140404c20, Owner_Ext110_Ptr_50_Or_Null);
void* Query_Slot2_Then_Forward(void* self) {
    using SlotFn = void* (*)(void*, std::int32_t);
    void** vtable = *static_cast<void***>(self);
    void* result = reinterpret_cast<SlotFn>(vtable[2])(self, 0x16);
    if (result != nullptr) {
        void* second = static_cast<void*>(leaf::Owner_Ext110_Ptr_58_Or_Null(result));
        if (second != nullptr) {
            return second;
        }
    }
    return static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self));
}
REIMPL_REPLACE(0x140396380, leaf::Query_Slot2_Then_Forward);
void* GameObject_Get_Effective_Type_OV(void* self) {
    if(!self) return nullptr;
    void* a=Query(self,4); void* b=Query(self,5); void* c=Query(self,0x16); void* type=nullptr;
    auto* object = static_cast<GameObjectClass*>(self);
    if (a) {
        if (!object->FleetData) return nullptr;
        type = reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc0,0x70>(a,self));
    } else if (b) {
        if (!object->TransportData) return nullptr;
        type = reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc8,0x48>(b,self));
    }
    else if(c) type=Owner_Ext110_Ptr_50_Or_Null(c);
    return type ? type : object->Type;
}
REIMPL_REPLACE(0x1403973b0,leaf::GameObject_Get_Effective_Type_OV);
}
