#include "game/ui/preview_lists.hpp"
#include "game/config/game_constants.hpp"
#include "game/config/production.hpp"
#include "game/config/perception.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/timing/application_timer.hpp"
#include "game/render/model_access.hpp"
// Indirect-call recovery group pc. Original names are unknown except RTTI names.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_pc.hpp"
#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <windows.h>
#include <intrin.h>
#include <immintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define PC_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
using UnaryPointer = void* (*)(void*);
using RefFn = std::uint32_t (*)(void*);
using InterfaceFn = void* (*)(void*,std::int32_t);
// GameObjectClass primary slots 0/2: RootClass AddRef and Get_Interface,
// implementations 14033fb50 and 140395ac0 (id in EDX, pointer in RAX).
void* Interface(void* object, std::int32_t id) { return Slot<InterfaceFn>(object,2)(object,id); }

struct ArrayCookie { std::uint64_t Count; };
PC_FIELD(ArrayCookie,Count,0);
struct InternetPlayer { std::uint8_t Storage[0x1d8]; };
static_assert(sizeof(InternetPlayer)==0x1d8);
struct Record16 { std::uint64_t Values[2]; };
struct Record40 { std::uint64_t Values[5]; };
static_assert(sizeof(Record16)==16); static_assert(sizeof(Record40)==40);
// DynamicVectorClass<T>, decoded from both resize routines.
template<class T> struct DynamicVector {
    void* VTable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags;
};
PC_FIELD(DynamicVector<Record16>,Data,8); PC_FIELD(DynamicVector<Record16>,Count,0x10);
PC_FIELD(DynamicVector<Record16>,CapacityFlags,0x14);
PC_FIELD(DynamicVector<Record40>,Data,8); PC_FIELD(DynamicVector<Record40>,Count,0x10);
PC_FIELD(DynamicVector<Record40>,CapacityFlags,0x14);
std::int32_t Capacity(std::uint32_t word) { return static_cast<std::int32_t>(word << 1) >> 1; }
// RAX is the new allocation on first allocation, the masked requested capacity
// on reallocation, or the sign-extended 31-bit capacity zero-extended through EAX
// when set_count is true. The empty-storage free path returns zero (rule 5).
template<class T> std::uintptr_t Resize(DynamicVector<T>* v, std::int32_t count, std::uint8_t set_count, std::uint8_t copy) {
    std::uintptr_t result=0;
    if (count==0) foundation::free_dynamic_vector_storage(v);
    else {
        const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        const auto bytes=n*sizeof(T);
        T* old=v->Data;
        const bool heap=(v->CapacityFlags&0x80000000u)!=0;
        T* fresh;
        if (heap) {
            auto heap_handle=(*reimpl::at<HANDLE (WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            if (old) fresh=static_cast<T*>((*reimpl::at<LPVOID (WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap_handle,0,old,bytes));
            else fresh=static_cast<T*>((*reimpl::at<LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap_handle,0,bytes));
        } else {
            const auto checked=n>UINT64_MAX/sizeof(T)?UINT64_MAX:bytes;
            fresh=reimpl::call<T*>(0x140769c9c,checked);
            if (old) {
                if (copy) {
                    const auto old_capacity=Capacity(v->CapacityFlags);
                    const auto limit=count<old_capacity?count:old_capacity;
                    for (std::int32_t i=0;i<limit;++i) {
                        // The original reloads the source pointer on each element.
                        std::memcpy(fresh+i,v->Data+i,sizeof(T));
                    }
                }
                reimpl::call<void>(0x140769c94,v->Data);
            }
        }
        v->Data=fresh;
        v->CapacityFlags=(v->CapacityFlags&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if (!old) { v->Count=0; result=reinterpret_cast<std::uintptr_t>(fresh); }
        else {
            if (v->Count>=count) v->Count=count;
            result=static_cast<std::uint32_t>(count)&0x7fffffffu;
        }
    }
    if (set_count) {
        v->Count=Capacity(v->CapacityFlags);
        result=static_cast<std::uint32_t>(v->Count);
    }
    return result;
}

}
namespace leaf {


std::uintptr_t Resize_Record16_PC(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy) {
    return Resize(static_cast<DynamicVector<Record16>*>(self),count,set_count,copy);
}
REIMPL_REPLACE(0x14022eb30,leaf::Resize_Record16_PC);
std::uintptr_t Resize_Record40_PC(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy) {
    return Resize(static_cast<DynamicVector<Record40>*>(self),count,set_count,copy);
}
REIMPL_REPLACE(0x140303cf0,leaf::Resize_Record40_PC);
float Timer_Command_PC(std::int32_t command) {
    return engine::timing::Application_Timer_Command(command);
}

} // namespace leaf

namespace {
// GameObjectTypeClass: member type records used by 29bcd0 and 60c710.
struct ObjectType;
struct TypeRecord { std::uint64_t Key; ObjectType* Type; };
PC_FIELD(TypeRecord,Type,8); static_assert(sizeof(TypeRecord)==16);
struct ObjectType {
    std::uint8_t Pad0[0x958]; TypeRecord* Members; std::int32_t MemberCount;
    std::uint8_t Pad964[0x14]; TypeRecord* SecondaryMembers; std::int32_t SecondaryCount;
    std::uint8_t Pad984[0x11cc]; ObjectType* GroundVariant;
    std::uint8_t Pad1b58[8]; ObjectType* SpaceVariant;
    std::uint8_t Pad1b68[0x778]; ObjectType* ParentType;
};
PC_FIELD(ObjectType,Members,0x958); PC_FIELD(ObjectType,MemberCount,0x960);
PC_FIELD(ObjectType,SecondaryMembers,0x978); PC_FIELD(ObjectType,SecondaryCount,0x980);
PC_FIELD(ObjectType,GroundVariant,0x1b50); PC_FIELD(ObjectType,SpaceVariant,0x1b60);
PC_FIELD(ObjectType,ParentType,0x22e0);
struct Membership { void* VTable; void* Chain; };
// GameObjectClass: interface-index bytes are from constructor 140388720.
struct Object {
    void** VTable; std::uint8_t Pad8[0x10]; Membership Link;
    std::uint8_t Pad28[0x30]; std::int32_t Owner;
    std::uint8_t Pad5c[0x23c]; ObjectType* Type;
    std::uint8_t Pad2a0[0x10]; Object* Parent;
    std::uint8_t Pad2b8[0x7d]; std::uint8_t CombatInterface;
    std::uint8_t Pad336[2]; std::uint8_t ProductionInterface;
    std::uint8_t Pad339[0xf]; std::uint8_t FleetInterface;
    std::uint8_t Pad349; std::uint8_t HiddenInterface, OtherInterface;
};
PC_FIELD(Object,VTable,0); PC_FIELD(Object,Link,0x18); PC_FIELD(Object,Owner,0x58);
PC_FIELD(Object,Type,0x298); PC_FIELD(Object,Parent,0x2b0);
PC_FIELD(Object,CombatInterface,0x335); PC_FIELD(Object,ProductionInterface,0x338);
PC_FIELD(Object,FleetInterface,0x348); PC_FIELD(Object,HiddenInterface,0x34a);
PC_FIELD(Object,OtherInterface,0x34b);
struct Player { std::uint8_t Pad0[0x62]; std::uint8_t IsHuman; };
PC_FIELD(Player,IsHuman,0x62);
Player* PlayerByIndex(std::int32_t index) {
    return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index));
}
struct IntrusiveNode { IntrusiveNode* Next; IntrusiveNode* Previous; void* Unused; Membership* Member; };
PC_FIELD(IntrusiveNode,Next,0); PC_FIELD(IntrusiveNode,Previous,8); PC_FIELD(IntrusiveNode,Member,0x18);
struct ObjectSet { std::uint8_t Pad0[8]; IntrusiveNode Sentinel; std::uint8_t Pad28[0x20]; };
static_assert(sizeof(ObjectSet)==0x48); PC_FIELD(ObjectSet,Sentinel,8);
struct MembershipSet { std::uint8_t Data[0x48]; };
static_assert(sizeof(MembershipSet)==0x48);
struct ModeOwner {
    std::uint8_t Pad0[0x20]; game::GameModeClass* Mode;
    std::uint8_t Pad28[0xa0]; ObjectSet* Objects;
    std::uint8_t PadD0[0x478]; MembershipSet* Memberships;
};
PC_FIELD(ModeOwner,Mode,0x20); PC_FIELD(ModeOwner,Objects,0xc8); PC_FIELD(ModeOwner,Memberships,0x548);
struct TacticalData { std::uint8_t Pad0[0x198]; float Value; };
PC_FIELD(TacticalData,Value,0x198);
struct SelectionRecord { std::uint8_t Pad0[0x48]; std::uint32_t Flags; std::uint8_t Pad4c[0x1c]; };
PC_FIELD(SelectionRecord,Flags,0x48); static_assert(sizeof(SelectionRecord)==0x68);
struct Selection {
    Object** First; Object** Last; std::uint8_t Pad10[0xd8];
    SelectionRecord* RecordsFirst; SelectionRecord* RecordsLast;
    std::uint8_t PadF8[0x120]; std::int32_t Mode;
};
PC_FIELD(Selection,First,0); PC_FIELD(Selection,Last,8);
PC_FIELD(Selection,RecordsFirst,0xe8); PC_FIELD(Selection,RecordsLast,0xf0); PC_FIELD(Selection,Mode,0x218);
struct CombatChoice { std::uint8_t Pad0[0x3d]; std::uint8_t Ground; };
PC_FIELD(CombatChoice,Ground,0x3d);
struct PointerVector { void* VTable; Object** Data; std::int32_t Count; };
PC_FIELD(PointerVector,Data,8); PC_FIELD(PointerVector,Count,0x10);
}
namespace leaf {
void Distribute_Type_Value_PC(void* self,void* object,void* type) {
    auto* owner=static_cast<ModeOwner*>(self); auto* o=static_cast<Object*>(object);
    auto* target=static_cast<ObjectType*>(type);
    if (!o || !target || o->Owner<0) return;
    const auto table_count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
    if (o->Owner>=table_count) return;
    auto* set=owner->Memberships+o->Owner;
    if (!set) return;
    const auto mode=static_cast<std::int32_t>(owner->Mode->Get_Sub_Mode_Type());
    const float total=static_cast<float>(Field_Pair_By_Index(target,mode));
    float value=0.0f;
    if (o->Type==target || GameObject_Get_Effective_Type_OV(o)==target) value=total;
    else {
        auto* parent=target->ParentType;
        if (o->Type==parent || GameObject_Get_Effective_Type_OV(o)==parent) return;
        std::int32_t count=0;
        const auto n=target->MemberCount;
        for (std::int32_t i=0;i<n;++i) {
            auto* member=target->Members[i].Type;
            if (member!=parent) ++count;
            if (member==o->Type) value=total;
        }
        if (count>0) value/=static_cast<float>(count);
        count=0;
        const auto second_count=target->SecondaryCount;
        for (std::int32_t i=0;i<second_count;++i) {
            auto* member=target->SecondaryMembers[i].Type;
            if (member!=parent) ++count;
            if (member==o->Type) { value=total/static_cast<float>(second_count); break; }
        }
        if (count>0) value/=static_cast<float>(count);
    }
    // COMISS/JAE: unordered values also enter this branch.
    if (!(0.0f>=value)) {
        auto* data=reinterpret_cast<TacticalData*>(gameobject::Create_Tactical_Combatant_Data(reinterpret_cast<GameObjectClass*>(o)));
        data->Value=value;
        if (Attach_Intrusive_Membership_BP(set,&o->Link,1)==1) Slot<RefFn>(o,0)(o);
    }
}
REIMPL_REPLACE(0x14029bcd0,leaf::Distribute_Type_Value_PC);
std::int32_t Sum_Player_Production_PC(void* self,std::int32_t player,std::uint8_t include_queue) {
    auto* owner=static_cast<ModeOwner*>(self);
    if (!owner->Mode || owner->Mode->Get_Sub_Mode_Type()!=game::SubGameModeType::Galactic) return 0;
    auto* info=PlayerByIndex(player);
    if (!info || (!info->IsHuman && !engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap)) return 0;
    auto* sentinel=&owner->Objects[player].Sentinel;
    float sum=0.0f;
    for (auto* node=sentinel->Previous;node!=sentinel;node=node->Previous) {
        Object* object=node->Member?reinterpret_cast<Object*>(reinterpret_cast<std::uintptr_t>(node->Member)-offsetof(Object,Link)):nullptr;
        // Recover the containing GameObjectClass from its named Link member.
        if (!object) continue;
        if (!info->IsHuman) {
            auto* ancestor=object;
            while (ancestor && ancestor->CombatInterface==0xff) ancestor=ancestor->Parent;
            if (auto* combat=ancestor ? Interface(ancestor,3) : nullptr) {
                if (!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(combat),ancestor)) continue;
            }
        }
        if (object->Parent && static_cast<float>(Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object->Parent),0))>0.0f) continue;
        sum+=static_cast<float>(Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object),0));
        if (include_queue && object->ProductionInterface!=0xff) {
            if (auto* production=Interface(object,6)) sum+=static_cast<float>(Total_Production_Value_CQ(production));
        }
    }
    return _mm_cvttss_si32(_mm_set_ss(sum+0.5f)); // 1408007c0
}
REIMPL_REPLACE(0x1402abb20,leaf::Sum_Player_Production_PC);
float Minimum_Selected_Speed_PC(void* self) {
    auto* s=static_cast<Selection*>(self); float result=-1.0f;
    std::uint32_t i=0;
    if (static_cast<std::int32_t>(s->Last-s->First)!=0) do {
        if (i<static_cast<std::uint64_t>(s->Last-s->First)) {
            auto* object=s->First[i];
            if (object) {
                auto* type=s->Mode==1?object->Type:static_cast<ObjectType*>(GameObject_Get_Effective_Type_OV(object));
                if (auto* locomotor=Interface(object,1)) {
                    // LocomotorBehaviorClass slot 74: float(self), 14042c5e0;
                    // fleet 14035deb0 and JetPack 140640c00 also return XMM0.
                    float speed=Slot<float (*)(void*)>(locomotor,74)(locomotor);
                    if (object->FleetInterface!=0xff && game::Active_Game_Mode()->Get_Sub_Mode_Type()==game::SubGameModeType::Space)
                        speed=collision::Collision_Type_Speed(type,object);
                    if (result==-1.0f || result>speed) result=speed;
                }
            }
        }
        ++i;
    } while (i<static_cast<std::uint32_t>(s->Last-s->First));
    const auto count=s->RecordsLast-s->RecordsFirst;
    if (static_cast<std::int32_t>(count)!=0 && (s->RecordsFirst[count-1].Flags&0x10)) {
        const auto cap=*engine::config::Game_Constants_Field<float,0x1554>();
        // COMISS/JBE takes the uncapped result for unordered comparisons.
        if (cap>result) return cap;
    }
    return result;
}
REIMPL_REPLACE(0x14041b2a0,leaf::Minimum_Selected_Speed_PC);
void* Choose_Combat_Type_PC(void* self,void** combatant) {
    auto* choice=static_cast<CombatChoice*>(self);
    // BaseCombatantClass and CombatantBehaviorClass slot 46 -> GameObjectClass*,
    // common implementation 1406021a0. Slot 29 returns the type: 140638930,
    // 14025b990 and CompanyCombatantClass 1406cc0b0 all read only RCX.
    auto* object=static_cast<Object*>(Slot<UnaryPointer>(*combatant,46)(*combatant));
    void* selected;
    if (object->CombatInterface!=0xff) selected=Slot<UnaryPointer>(*combatant,29)(*combatant);
    else {
        auto* own=object->Type;
        auto* type=static_cast<ObjectType*>(GameObject_Get_Effective_Type_OV(object));
        selected=type;
        if (leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),5,-1)) {
            auto* members=reinterpret_cast<PointerVector*>(gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object)));
            if (members) for (std::int32_t i=0;i<members->Count;++i) {
                auto* member=members->Data[i];
                if (!member) continue;
                auto* variant=choice->Ground?member->Type->GroundVariant:member->Type->SpaceVariant;
                if (variant) { selected=variant; break; }
            }
        } else {
            const auto count=type->MemberCount;
            for (std::int32_t i=0;i<count;++i) {
                auto* member=type->Members[i].Type;
                if (!member) continue;
                auto* variant=choice->Ground==1?member->GroundVariant:member->SpaceVariant;
                if (variant) { selected=variant; break; }
            }
        }
        if (own && own!=selected) {
            const float a=Get_Type_Scaled_Value_MC(own);
            const float b=Get_Type_Scaled_Value_MC(selected);
            if (a>b) selected=own;
        }
    }
    if (*combatant) Slot<RefFn>(*combatant,1)(*combatant);
    *combatant=nullptr;
    return selected;
}
REIMPL_REPLACE(0x14060c710,leaf::Choose_Combat_Type_PC);
}

namespace {
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
struct Bounds { float Center[3], Extent[3]; };
PC_FIELD(Bounds,Center,0); PC_FIELD(Bounds,Extent,0xc); static_assert(sizeof(Bounds)==0x18);
struct ModelOwner {
    std::uint8_t Pad0[0x48]; game::RenderTypeObject* Model;
    std::uint8_t Pad50[0x34]; std::int32_t State;
    std::uint8_t Pad88[4]; std::uint8_t HasBounds;
    std::uint8_t Pad8d[3]; Bounds Box; std::int32_t Shield, Surface;
};
PC_FIELD(ModelOwner,Model,0x48); PC_FIELD(ModelOwner,State,0x84);
PC_FIELD(ModelOwner,HasBounds,0x8c); PC_FIELD(ModelOwner,Box,0x90);
PC_FIELD(ModelOwner,Shield,0xa8); PC_FIELD(ModelOwner,Surface,0xac);
struct SceneOwner { void* Scene; void* Camera; void* Model; std::int32_t Bone; std::uint8_t Alternate; };
PC_FIELD(SceneOwner,Scene,0); PC_FIELD(SceneOwner,Camera,8); PC_FIELD(SceneOwner,Model,0x10); PC_FIELD(SceneOwner,Alternate,0x1c);
struct SceneNode { SceneNode* Next; SceneNode* Previous; SceneOwner* Owner; };
PC_FIELD(SceneNode,Next,0); PC_FIELD(SceneNode,Previous,8); PC_FIELD(SceneNode,Owner,0x10);
struct SceneList { SceneNode* Head; std::uint64_t Size; };
PC_FIELD(SceneList,Head,0); PC_FIELD(SceneList,Size,8);
struct GridState { std::uint8_t Pad0[0x50]; std::uint8_t Disabled; };
PC_FIELD(GridState,Disabled,0x50);
struct Mode {
    void** VTable; std::uint8_t Pad8[0x190]; GridState** Grids;
};
PC_FIELD(Mode,VTable,0); PC_FIELD(Mode,Grids,0x198);
struct Point { float X,Y,Z; };
static_assert(sizeof(Point)==0xc);
struct Epoch { std::uint8_t Pad0[0xd4]; std::int32_t Value; };
PC_FIELD(Epoch,Value,0xd4);
struct GuiGadget {
    void** VTable; std::uint8_t Pad8[8]; game_stl::String Name;
    std::uint8_t Pad30[0x62]; std::uint8_t Selected;
};
PC_FIELD(GuiGadget,VTable,0); PC_FIELD(GuiGadget,Name,0x10); PC_FIELD(GuiGadget,Selected,0x92);
struct GuiNode { GuiNode* Next; GuiNode* Previous; GuiGadget* Gadget; };
PC_FIELD(GuiNode,Next,0); PC_FIELD(GuiNode,Gadget,0x10);
struct GuiWindow {
    std::int32_t Id; std::uint8_t Pad4[0xc4]; GuiNode* Gadgets;
    std::uint8_t PadD0[0x10]; std::uint8_t Removed;
};
PC_FIELD(GuiWindow,Id,0); PC_FIELD(GuiWindow,Gadgets,0xc8); PC_FIELD(GuiWindow,Removed,0xe0);
struct WindowNode { WindowNode* Next; WindowNode* Previous; GuiWindow* Window; };
PC_FIELD(WindowNode,Next,0); PC_FIELD(WindowNode,Window,0x10);
struct GuiManager { std::uint8_t Pad0[0x90]; WindowNode* Windows; std::uint64_t Count; };
PC_FIELD(GuiManager,Windows,0x90); PC_FIELD(GuiManager,Count,0x98);
// Original stack event occupies [rbp-40,rbp), a full 0x40 bytes.
#pragma pack(push,1)
struct alignas(16) GuiEvent {
    std::int32_t Kind; std::uint64_t Payload; std::uint8_t Flag;
    std::uint8_t PadD[3]; std::uint64_t Data; std::uint32_t Value;
    std::uint8_t Pad1c[4]; game_stl::WString Text;
};
#pragma pack(pop)
PC_FIELD(GuiEvent,Kind,0); PC_FIELD(GuiEvent,Payload,4); PC_FIELD(GuiEvent,Flag,0xc);
PC_FIELD(GuiEvent,Data,0x10); PC_FIELD(GuiEvent,Value,0x18); PC_FIELD(GuiEvent,Text,0x20);
static_assert(sizeof(GuiEvent)==0x40);
void SendSelection(GuiGadget* gadget,std::int32_t kind) {
    GuiEvent event; event.Kind=kind; event.Payload=0; event.Flag=0; event.Data=0; event.Value=0;
    event.Text.Pointer=nullptr; event.Text.Size=0; event.Text.Capacity=7;
    // GUIGadgetClass slot 14 receives (self, GUI event*). Checked listbox
    // 1401ceca0, trackbar 1401d6290, editbox 1401e5e90, combobox 1401e8970,
    // custom image 1401eaa80, scrollbar 1401ecb90, pushbutton 1401ef5d0,
    // checkbox 1401f0c40, radio 1401f19e0, progress 1401f2ba0, IME 1401f44c0.
    // All implementations take only RCX/RDX and have void event-handler returns.
    Slot<void (*)(void*,GuiEvent*)>(gadget,14)(gadget,&event);
    event.Kind=-1; event.Payload=0; event.Flag=0; event.Data=0; event.Value=0;
    event.Text.Size=0;
    if (event.Text.Capacity>=8) event.Text.Pointer[0]=0; else event.Text.Buffer[0]=0;
    if (event.Text.Capacity>=8) game_stl::Deallocate_Bytes(event.Text.Pointer,event.Text.Capacity*2+2);
}
}
namespace leaf {
void Clear_Preview_Scene_PC(void* self) {
    engine::ui::Preview_List(false);engine::ui::Preview_List(true);engine::ui::Preview_Mutation mutation;
    auto* o=static_cast<SceneOwner*>(self);
    // SceneClass/RtsSceneClass slot 6: remove ModelClass*, 140267c10.
    // Scene, Camera and Model slot 1 share RefCountClass::Release 1401f92c0.
    if (o->Model && o->Scene) Slot<std::uintptr_t (*)(void*,void*)>(o->Scene,6)(o->Scene,o->Model);
    if (o->Scene) { Slot<RefFn>(o->Scene,1)(o->Scene); o->Scene=nullptr; }
    if (o->Camera) { Slot<RefFn>(o->Camera,1)(o->Camera); o->Camera=nullptr; }
    if (o->Model) { Slot<RefFn>(o->Model,1)(o->Model); o->Model=nullptr; }
    auto* list=engine::ui::Preview_List<SceneList>(o->Alternate!=0);
    auto* head=list->Head;
    SceneNode* removed=nullptr; auto** tail=&removed;
    for (auto* node=head->Next;node!=head;) {
        auto* next=node->Next;
        if (node->Owner==o) {
            --list->Size; node->Next=nullptr;
            node->Previous->Next=next; next->Previous=node->Previous;
            *tail=node; tail=&node->Next;
        }
        node=next;
    }
    while (removed) {
        auto* next=removed->Next;
        game_stl::Game_Delete(removed,0x18);
        removed=next;
    }
}
REIMPL_REPLACE(0x140271a10,leaf::Clear_Preview_Scene_PC);

void Select_Named_Gadget_PC(void* self,std::int32_t window,const void* name,std::uint8_t selected) {
    auto* gui=static_cast<GuiManager*>(self);
    auto* text=static_cast<const game_stl::String*>(name);
    if (!gui->Count) return;
    auto* head=gui->Windows;
    for (auto* node=head->Next;node!=head;node=node->Next) {
        auto* w=node->Window;
        if (w->Removed || w->Id!=window) continue;
        if (!w) return;
        for (auto* g=w->Gadgets->Next;g!=w->Gadgets;g=g->Next) {
            auto* gadget=g->Gadget;
            const bool equal=std::strcmp(gadget->Name.c_str(),text->c_str())==0;
            if (equal) {
                if (selected==1) {
                    if (gadget->Selected==0) { gadget->Selected=1; SendSelection(gadget,0x11); }
                } else if (gadget->Selected==1) { gadget->Selected=0; SendSelection(gadget,0x12); }
            } else if (selected==1 && gadget->Selected==1) { gadget->Selected=0; SendSelection(gadget,0x12); }
        }
        return;
    }
}
REIMPL_REPLACE(0x1401c2d70,leaf::Select_Named_Gadget_PC);
}
