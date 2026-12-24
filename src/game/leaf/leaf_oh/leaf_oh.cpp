#include "game/leaf/leaf_di/leaf_api_di.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_records.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/memory.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/lobby_storage.hpp"
#include "game/platform/steam_workshop.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
template<class F> F Import(reimpl::Import va) { return *reimpl::at<F>(va); } template<class F> F Import(std::uintptr_t va) { return *reimpl::at<F>(va); }
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
using GetHeap = HANDLE (WINAPI*)();
using HeapAllocate = LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T);
using HeapRelease = BOOL (WINAPI*)(HANDLE,DWORD,LPVOID);
void Free_Array(void* data, std::uint32_t flags) {
    if (flags & 0x80000000u) Import<HeapRelease>(reimpl::Import::KERNEL32_HeapFree)(Import<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap)(),0,data);
    else reimpl::call<void>(0x140769c94,data);
}
struct Array { void* VTable; void* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Array,Data)==8); static_assert(offsetof(Array,Count)==0x10); static_assert(offsetof(Array,Flags)==0x14);
// SteamPeerLobbyClass: callback subobjects and container members from 14006cdf0.
struct Callback { void* VTable; std::uint8_t Flags; std::uint8_t Padding[0x17]; };
struct CallResult { void* VTable; std::uint64_t Unknown08; std::uint64_t Handle; std::uint8_t Padding[0x10]; };
static_assert(sizeof(Callback)==0x20); static_assert(offsetof(Callback,Flags)==8);
static_assert(sizeof(CallResult)==0x28); static_assert(offsetof(CallResult,Handle)==0x10);
struct Lobby {
    Callback Callbacks[6]; CallResult Results[4]; std::uint8_t Strings160[0xa0];
    std::uint8_t Unknown200[0x58]; game_stl::WString WideName;
    game_stl::String Name; game_stl::String Path; Array PlayersA; Array PlayersB;
    game_stl::List Ring; std::uint8_t Unknown2f8[0x18]; Array Records310; Array Records328;
};
static_assert(offsetof(Lobby,Results)==0xc0); static_assert(offsetof(Lobby,Strings160)==0x160);
static_assert(offsetof(Lobby,WideName)==0x258); static_assert(offsetof(Lobby,Name)==0x278);
static_assert(offsetof(Lobby,Path)==0x298); static_assert(offsetof(Lobby,PlayersA)==0x2b8);
static_assert(offsetof(Lobby,PlayersB)==0x2d0); static_assert(offsetof(Lobby,Ring)==0x2e8);
static_assert(offsetof(Lobby,Records310)==0x310); static_assert(offsetof(Lobby,Records328)==0x328);
// GameObjectClass fields tested by the pending-object predicate.
struct PendingType { std::uint8_t Pad[0xa1]; std::uint8_t Inactive; };
struct PendingData { std::uint8_t Pad[0x95]; std::uint8_t Active; };
struct PendingObject {
    std::uint8_t Pad[0xc0]; PendingData* Data; std::uint8_t PadC8[0x1d0];
    PendingType* Type; std::uint8_t Pad2a0[0x96]; std::uint8_t TeamMarker;
};
static_assert(offsetof(PendingType,Inactive)==0xa1); static_assert(offsetof(PendingData,Active)==0x95);
static_assert(offsetof(PendingObject,Data)==0xc0); static_assert(offsetof(PendingObject,Type)==0x298);
static_assert(offsetof(PendingObject,TeamMarker)==0x336);
bool Pending(PendingObject* object) {
    if (object->TeamMarker==255) return object->Type->Inactive!=0;
    if (object->Data && object->Data->Active) return true;
    Array members{reimpl::at<void>(0x140800488),nullptr,0,0};
    leaf::Append_Contained_Objects_CF(object,&members,1);
    bool found=false;
    auto** data=static_cast<PendingObject**>(members.Data);
    const auto memberCount=members.Count;
    for (std::int32_t i=0;i<memberCount;++i) {
        auto* member=data[i];
        if (member && (member->Type->Inactive || (member->Data && member->Data->Active))) { found=true; break; }
    }
    members.VTable=reimpl::at<void>(0x140800488);
    if (members.Data) Free_Array(members.Data,members.Flags);
    return found;
}
}

namespace leaf {

std::uint64_t Find_DirectX_Media_File_OH(char* output,std::int32_t capacity,const char* filename) {
    if (!filename || !output || capacity<1) return 0x80070057u;
    using Copy=LPSTR(WINAPI*)(LPSTR,LPCSTR); using CopyN=LPSTR(WINAPI*)(LPSTR,LPCSTR,int);
    using Full=DWORD(WINAPI*)(LPCSTR,DWORD,LPSTR,LPSTR*);
    using Open=HANDLE(WINAPI*)(LPCSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE);
    using Close=BOOL(WINAPI*)(HANDLE); using Length=int(WINAPI*)(LPCSTR);
    char basename[0x110]; char* part=nullptr;
    Import<Copy>(reimpl::Import::KERNEL32_lstrcpyA)(output,"");
    Import<Copy>(reimpl::Import::KERNEL32_lstrcpyA)(basename,"");
    const auto length=Import<Full>(reimpl::Import::KERNEL32_GetFullPathNameA)(filename,static_cast<DWORD>(capacity),output,&part);
    if (!length || capacity<=static_cast<std::int32_t>(length)) return 0x80004005u;
    if (part) Import<CopyN>(reimpl::Import::KERNEL32_lstrcpynA)(basename,part,0x104);
    auto open=[&](const char* name) { return Import<Open>(reimpl::Import::KERNEL32_CreateFileA)(name,0x80000000u,1,nullptr,3,0,nullptr); };
    HANDLE file=open(output);
    if (file!=INVALID_HANDLE_VALUE) { Import<Close>(reimpl::Import::KERNEL32_CloseHandle)(file); return 0; }
    file=open(basename);
    if (file!=INVALID_HANDLE_VALUE) {
        reimpl::original<char*(*)(char*,const char*,std::size_t)>(0x140783a84)(output,basename,static_cast<std::size_t>(capacity));
        output[capacity-1]=0; Import<Close>(reimpl::Import::KERNEL32_CloseHandle)(file); return 0;
    }
    const auto result=Find_DirectX_SDK_Media_CT(output,capacity);
    if (static_cast<std::int32_t>(result)<0) return result;
    const std::uint32_t sum=static_cast<std::uint32_t>(Import<Length>(reimpl::Import::KERNEL32_lstrlenA)(output))+static_cast<std::uint32_t>(Import<Length>(reimpl::Import::KERNEL32_lstrlenA)(basename));
    if (static_cast<std::int32_t>(sum)>=capacity) return 0x80070057u;
    Import<Copy>(reimpl::Import::KERNEL32_lstrcatA)(output,basename);
    file=open(output);
    if (file!=INVALID_HANDLE_VALUE) { Import<Close>(reimpl::Import::KERNEL32_CloseHandle)(file); return 0; }
    reimpl::original<char*(*)(char*,const char*,std::size_t)>(0x140783a84)(output,filename,static_cast<std::size_t>(capacity));
    output[capacity-1]=0; return 0x80070002u;
}
REIMPL_REPLACE(0x1401a6dd0,leaf::Find_DirectX_Media_File_OH);

std::uint32_t Get_Chinese_IME_Version_OH(std::uint32_t index) {
    return engine::ime::Shared_Chinese_Version(index);
}

std::uint32_t Has_Pending_Contained_Object_OH(void* self) {
    Array second{reimpl::at<void>(0x140800488),nullptr,0,0};
    Array first{reimpl::at<void>(0x140800488),nullptr,0,0};
    bool found=false;
    if (Split_Pending_Owner_Objects_KX(self,&first,&second)) {
        const auto firstCount=first.Count;
        for (std::int32_t i=0;i<firstCount;++i) {
            auto* object=static_cast<PendingObject**>(first.Data)[i];
            if (object && Pending(object)) { found=true; break; }
        }
        const auto secondCount=second.Count;
        if (!found) for (std::int32_t i=0;i<secondCount;++i) {
            auto* object=static_cast<PendingObject**>(second.Data)[i];
            if (object && Pending(object)) { found=true; break; }
        }
    }
    if (first.Data) Free_Array(first.Data,first.Flags);
    if (second.Data) Free_Array(second.Data,second.Flags);
    return found?1u:0u;
}
REIMPL_REPLACE(0x1402affb0,leaf::Has_Pending_Contained_Object_OH);


} // namespace leaf

namespace {
// PacketClass's IRefCountClass base at +0x60: slots 0/1 = 1401f92b0/1401f92c0.
struct Packet { std::uint8_t Pad[0x60]; void* RefVTable; std::uint8_t Pad68[0x18]; std::uint32_t Sequence; };
static_assert(offsetof(Packet,RefVTable)==0x60); static_assert(offsetof(Packet,Sequence)==0x80);
struct PacketNode { PacketNode* Next; PacketNode* Previous; Packet* Value; };
static_assert(offsetof(PacketNode,Next)==0); static_assert(offsetof(PacketNode,Previous)==8); static_assert(offsetof(PacketNode,Value)==0x10);
struct PacketQueue {
    std::uint8_t Pad[0x20]; PacketNode* Head; std::uint64_t Count;
    std::uint8_t Pad30[0x3c]; std::uint32_t Minimum; std::uint8_t Pad70[0x20]; CRITICAL_SECTION Lock;
};
static_assert(offsetof(PacketQueue,Head)==0x20); static_assert(offsetof(PacketQueue,Count)==0x28);
static_assert(offsetof(PacketQueue,Minimum)==0x6c); static_assert(offsetof(PacketQueue,Lock)==0x90);
using RefFn=std::uint32_t(*)(void*);
void AddRef(void* object) { Slot<RefFn>(object,0)(object); }
void Release(void* object) { Slot<RefFn>(object,1)(object); }
// GameObjectWrapper range-event records: LuaNumber, LuaFunction, GameObjectTypeWrapper, PlayerWrapper.
struct RangeEvent { void* Number; void* Function; void* Type; void* Player; std::uint8_t Flag; std::uint8_t Pad[7]; };
static_assert(sizeof(RangeEvent)==0x28);
static_assert(offsetof(RangeEvent,Number)==0); static_assert(offsetof(RangeEvent,Function)==8);
static_assert(offsetof(RangeEvent,Type)==0x10); static_assert(offsetof(RangeEvent,Player)==0x18); static_assert(offsetof(RangeEvent,Flag)==0x20);
struct EventVector { RangeEvent* First; RangeEvent* Last; RangeEvent* End; };
static_assert(offsetof(EventVector,Last)==8);
void AssignRef(void*& destination,void*& source) {
    if (destination!=source) { if (destination) Release(destination); destination=source; if (destination) AddRef(destination); }
}
struct Behavior { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
struct ObjectFlags { std::uint8_t Pad[0x336]; std::uint8_t Container,Team; std::uint8_t Pad338[3]; std::uint8_t Targeting; std::uint8_t Pad33c[0xc]; std::uint8_t Members; };
static_assert(offsetof(ObjectFlags,Container)==0x336); static_assert(offsetof(ObjectFlags,Team)==0x337);
static_assert(offsetof(ObjectFlags,Targeting)==0x33b); static_assert(offsetof(ObjectFlags,Members)==0x348);
void* Interface(void* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
float Ability(void* object) { return gameobject::Get_Special_Ability_Value_94(static_cast<GameObjectClass*>(object)); }
struct MovementTask {
    std::uint8_t Pad[0x10]; void** First; void** Last; std::uint8_t Pad20[0x1b0]; std::uint32_t State;
    std::uint8_t Pad1d4[0x48]; float Timer; std::uint8_t Pad220[0x24]; std::uint32_t Priority;
};
static_assert(offsetof(MovementTask,First)==0x10); static_assert(offsetof(MovementTask,Last)==0x18);
static_assert(offsetof(MovementTask,State)==0x1d0); static_assert(offsetof(MovementTask,Timer)==0x21c); static_assert(offsetof(MovementTask,Priority)==0x244);
struct Counter { std::uint8_t Pad[0x10]; std::uint32_t Value; };
static_assert(offsetof(Counter,Value)==0x10);
}
namespace leaf {

void* Erase_Range_Event_OH(void* self,void** result,void* position) {
    auto* vector=static_cast<EventVector*>(self); auto* record=static_cast<RangeEvent*>(position);
    auto* source=record+1; auto* end=vector->Last;
    if (source!=end) {
        auto* target=record;
        do {
            // All four classes use IRefCountClass slots 0/1, 1401f92b0/1401f92c0.
            AssignRef(target->Number,source->Number); AssignRef(target->Function,source->Function);
            AssignRef(target->Type,source->Type); AssignRef(target->Player,source->Player);
            target->Flag=source->Flag; ++target; ++source;
        } while (source!=end);
        end=vector->Last;
    }
    auto* last=end-1;
    if (last->Player) Release(last->Player); if (last->Type) Release(last->Type);
    if (last->Function) Release(last->Function); if (last->Number) Release(last->Number);
    --vector->Last; *result=position; return result;
}
REIMPL_REPLACE(0x140582b00,leaf::Erase_Range_Event_OH);

bool Update_Movement_Task_Readiness_OH(void* self) {
    auto* task=static_cast<MovementTask*>(self); auto* counter=*engine::modes::Manager_Field<Counter*,0x38>();
    task->Priority=(counter?counter->Value:0)+2;
    bool allTargeting=true,allFree=true;
    const auto count=[&] { return static_cast<std::uint32_t>(task->Last-task->First); };
    if (count()) {
        for (std::uint32_t i=0;;) {
            if (i<static_cast<std::uint64_t>(task->Last-task->First)) {
                void* object=task->First[i];
                if (object) {
                    auto checkTargeting=[&](void* target) {
                        void* behavior=Interface(target,9);
                        // TargetingBehaviorClass slots 34 (140566b80, uint32) and 28 (140567080, bool).
                        const auto priority=Slot<std::uint32_t(*)(void*)>(behavior,34)(behavior);
                        if (priority<task->Priority) task->Priority=priority;
                        if (!Slot<bool(*)(void*)>(behavior,28)(behavior)) allTargeting=false;
                    };
                    auto* flags=static_cast<ObjectFlags*>(object);
                    if (flags->Targeting!=255) checkTargeting(object);
                    else if (flags->Members!=255) {
                        void* team=Interface(object,0x16);
                        for (std::int32_t j=0;j<collision::Interface_Member_Count(team);++j) {
                            void* member=collision::Interface_Member_At(team,j);
                            if (static_cast<ObjectFlags*>(member)->Targeting!=255) checkTargeting(member);
                        }
                    }
                    void* locomotor=Interface(object,1);
                    // LocomotorCommonClass slots 53 (14042cc60) and 56 (14042cbd0), bool.
                    if (locomotor && (Slot<bool(*)(void*)>(locomotor,53)(locomotor) || Slot<bool(*)(void*,std::int32_t)>(locomotor,56)(locomotor,0))) allFree=false;
                }
            }
            if (++i>=count()) break;
        }
        if (!allTargeting || !allFree) { task->State=6; return false; }
    }
    task->Timer=-1.0f; task->State=0; return false;
}
REIMPL_REPLACE(0x140422e50,leaf::Update_Movement_Task_Readiness_OH);

float CombatantBehaviorClass_Maximum_Ability_OH(void* self) {
    auto* behavior=static_cast<Behavior*>(self);
    float maximum=Ability(behavior->Owner);
    auto* object=static_cast<ObjectFlags*>(behavior->Owner);
    if (object->Team!=255) {
        auto* team=static_cast<Behavior*>(Interface(object,5)); if (team) AddRef(team);
        using Count=std::uint32_t(*)(void*,void*); using At=void*(*)(void*,void*,std::uint32_t);
        if (reimpl::original<Count>(0x1404f3ba0)(team,team->Owner)) {
            std::uint32_t i=0;
            do {
                void* member=reimpl::original<At>(0x1404f3b80)(team,team->Owner,i);
                if (member) { const float value=Ability(member); maximum=value>maximum?value:maximum; }
            } while (++i<reimpl::original<Count>(0x1404f3ba0)(team,team->Owner));
        }
        Release(team); object=static_cast<ObjectFlags*>(behavior->Owner);
    }
    if (object->Container!=255) {
        auto* fleet=static_cast<Behavior*>(Interface(object,4)); if (fleet) AddRef(fleet);
        using Count=std::uint32_t(*)(void*,void*); using At=void*(*)(void*,void*,std::uint32_t);
        if (static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner))) {
            std::uint32_t i=0;
            do {
                void* member=reimpl::original<At>(0x140432710)(fleet,fleet->Owner,i);
                if (member) {
                    void* combatant=Interface(member,0x13);
                    if (combatant) {
                        AddRef(combatant);
                        // CombatantBehaviorClass slot 43 = this routine; BaseCombatantClass 14035deb0 returns float zero.
                        const float value=Slot<float(*)(void*)>(combatant,43)(combatant);
                        maximum=value>maximum?value:maximum; Release(combatant);
                    }
                }
            } while (++i<static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner)));
        }
        Release(fleet);
    }
    return maximum;
}
REIMPL_REPLACE(0x140638960,leaf::CombatantBehaviorClass_Maximum_Ability_OH);
} // namespace leaf

namespace {
// Tooltip drawing state (original class name unknown). Constructors 14026c4e0,
// 14026ecf0 and 14025b070 establish DrawPrimitiveClass-derived receivers.
struct DrawGroup { void* Header; void* Text; void* Icon; void* Footer; std::uint64_t Height; };
static_assert(sizeof(DrawGroup)==0x28);
static_assert(offsetof(DrawGroup,Header)==0); static_assert(offsetof(DrawGroup,Text)==8);
static_assert(offsetof(DrawGroup,Icon)==0x10); static_assert(offsetof(DrawGroup,Footer)==0x18); static_assert(offsetof(DrawGroup,Height)==0x20);
struct Tooltip {
    std::uint32_t ObjectId; std::uint32_t Pad04; void* Context; void* Border; void* Background;
    Array Text; Array TextPositions; Array Icons; Array IconPositions; Array Groups;
    std::uint32_t Height; std::uint8_t Pad9c[0x10]; std::uint32_t Extent[2];
};
static_assert(offsetof(Tooltip,ObjectId)==0); static_assert(offsetof(Tooltip,Context)==8);
static_assert(offsetof(Tooltip,Border)==0x10); static_assert(offsetof(Tooltip,Background)==0x18);
static_assert(offsetof(Tooltip,Text)==0x20); static_assert(offsetof(Tooltip,TextPositions)==0x38);
static_assert(offsetof(Tooltip,Icons)==0x50); static_assert(offsetof(Tooltip,IconPositions)==0x68);
static_assert(offsetof(Tooltip,Groups)==0x80); static_assert(offsetof(Tooltip,Height)==0x98); static_assert(offsetof(Tooltip,Extent)==0xac);
void DeleteDraw(void* object) {
    // DrawPrimitiveClass slot 0, scalar deleting dtor (14026ee80); DrawRect 14026c710, DrawText 14025b4e0.
    Slot<void*(*)(void*,std::uint32_t)>(object,0)(object,1);
}
void ErasePointer(Array* array,std::int32_t index,std::int32_t source) {
    if (index<0 || index>=array->Count) return;
    const auto remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(array->Count)-static_cast<std::uint32_t>(index)-1);
    if (remaining) {
        if (array->Flags&0x80000000u) {
            auto** data=static_cast<void**>(array->Data);
            std::memmove(data+index,data+source,static_cast<std::size_t>(static_cast<std::int64_t>(remaining)*8));
        } else if (remaining>0) {
            if (index>source) {
                for (std::int32_t i=remaining;i>0;--i) { auto** data=static_cast<void**>(array->Data); data[static_cast<std::int64_t>(index)+i-1]=data[static_cast<std::int64_t>(source)+i-1]; }
            } else for (std::int32_t i=0;i<remaining;++i) { auto** data=static_cast<void**>(array->Data); data[static_cast<std::int64_t>(index)+i]=data[static_cast<std::int64_t>(source)+i]; }
        }
    }
    --array->Count;
}
// Movement planner's member cleanup: all offsets are established by 1404ae7a0.
struct Planner {
    game_stl::String Name; std::uint32_t Mode; std::uint32_t Pad24; game_stl::String Text28,Text48,Text68,Text88,TextA8;
    std::uint8_t Enabled; std::uint8_t PadC9[3]; float Position[2]; float Radius;
    Array ValuesD8,ValuesF0,Values108,Reference120; std::uint8_t Pad138[8];
    game_stl::Vector<game_stl::String> Texts140; Array Texts158,Values170,Strings188,Strings1a0,Values1b8,Values1d0;
    game_stl::String Text1e8; std::uint32_t Count208; std::uint32_t Pad20c; Array Texts210;
    std::uint8_t Pad228[0x18]; game_stl::String Text240; std::uint8_t Pad260[8]; game_stl::Vector<std::uint32_t> Values268;
    std::uint8_t Pad280[0x10]; Array Texts290,Texts2a8,Texts2c0; game_stl::Vector<std::uint32_t> Values2d8;
    std::uint8_t Pad2f0[0x10]; Array Texts300,Texts318,Texts330,Texts348,Texts360;
};
#define CHECK_PLANNER(field,offset) static_assert(offsetof(Planner,field)==offset)
CHECK_PLANNER(Name,0); CHECK_PLANNER(Mode,0x20); CHECK_PLANNER(Text28,0x28); CHECK_PLANNER(Text48,0x48);
CHECK_PLANNER(Text68,0x68); CHECK_PLANNER(Text88,0x88); CHECK_PLANNER(TextA8,0xa8);
CHECK_PLANNER(Enabled,0xc8); CHECK_PLANNER(Position,0xcc); CHECK_PLANNER(Radius,0xd4);
CHECK_PLANNER(ValuesD8,0xd8); CHECK_PLANNER(ValuesF0,0xf0); CHECK_PLANNER(Values108,0x108); CHECK_PLANNER(Reference120,0x120);
CHECK_PLANNER(Texts140,0x140); CHECK_PLANNER(Texts158,0x158); CHECK_PLANNER(Values170,0x170); CHECK_PLANNER(Strings188,0x188);
CHECK_PLANNER(Strings1a0,0x1a0); CHECK_PLANNER(Values1b8,0x1b8); CHECK_PLANNER(Values1d0,0x1d0);
CHECK_PLANNER(Text1e8,0x1e8); CHECK_PLANNER(Count208,0x208); CHECK_PLANNER(Texts210,0x210); CHECK_PLANNER(Text240,0x240);
CHECK_PLANNER(Values268,0x268); CHECK_PLANNER(Texts290,0x290); CHECK_PLANNER(Texts2a8,0x2a8); CHECK_PLANNER(Texts2c0,0x2c0);
CHECK_PLANNER(Values2d8,0x2d8); CHECK_PLANNER(Texts300,0x300); CHECK_PLANNER(Texts318,0x318); CHECK_PLANNER(Texts330,0x330);
CHECK_PLANNER(Texts348,0x348); CHECK_PLANNER(Texts360,0x360);
#undef CHECK_PLANNER
void ClearString(game_stl::String* text) { text->Size=0; if(text->Capacity>=16) text->Pointer[0]=0; else text->Buffer[0]=0; }
void FreePlannerArray(Array* array,bool strings) {
    void* data=array->Data;
    if (!data) return;
    if (array->Flags&0x80000000u) HeapFree(GetProcessHeap(),0,data);
    else if (strings) leaf::Delete_Cleared_Three_Strings_KZ(data,3);
    else foundation::Deallocate(data);
    array->Flags&=0x80000000u; array->Data=nullptr; array->Count=0;
}
}
namespace leaf {
void Clear_Tooltip_Drawings_OH(void* self) {
    auto* tooltip=static_cast<Tooltip*>(self); tooltip->ObjectId=0x3fffff; tooltip->Context=nullptr;
    if (tooltip->Border) { DeleteDraw(tooltip->Border); tooltip->Border=nullptr; }
    if (tooltip->Background) { DeleteDraw(tooltip->Background); tooltip->Background=nullptr; }
    for (auto* array:{&tooltip->Text,&tooltip->Icons}) {
        auto count=array->Count;
        while (count) {
            const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1);
            void* object=static_cast<void**>(array->Data)[index];
            if (object) DeleteDraw(object);
            ErasePointer(array,index,count); count=array->Count;
        }
    }
    auto* array=&tooltip->Groups;
    auto count=array->Count;
    while (count) {
        const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1);
        auto* group=static_cast<DrawGroup**>(array->Data)[static_cast<std::int64_t>(count)-1];
        if (group) {
            if (group->Header) { DeleteDraw(group->Header); group->Header=nullptr; }
            if (group->Text) { DeleteDraw(group->Text); group->Text=nullptr; }
            if (group->Icon) { DeleteDraw(group->Icon); group->Icon=nullptr; }
            if (group->Footer) { DeleteDraw(group->Footer); group->Footer=nullptr; }
            group->Height=0; foundation::Deallocate_Sized(group,0x28);
        }
        ErasePointer(array,index,count); count=array->Count;
    }
    tooltip->TextPositions.Count=0; tooltip->IconPositions.Count=0; tooltip->Extent[0]=0; tooltip->Extent[1]=0; tooltip->Height=0;
}
REIMPL_REPLACE(0x1403b1660,leaf::Clear_Tooltip_Drawings_OH);

void Destroy_Planner_Members_OH(void* self) {
    auto* planner=static_cast<Planner*>(self);
    ClearString(&planner->Name); planner->Mode=0; ClearString(&planner->Text28);
    planner->Enabled=0; planner->Position[0]=0; planner->Position[1]=0; planner->Radius=1200.0f;
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(planner->Texts140.First),reinterpret_cast<std::uint8_t*>(planner->Texts140.Last));
    planner->Texts140.Last=planner->Texts140.First;
    FreePlannerArray(&planner->Values170,false); FreePlannerArray(&planner->Strings188,true); FreePlannerArray(&planner->Strings1a0,true);
    ClearString(&planner->Text1e8); planner->Count208=0;
    foundation::Destroy_String_Records(&planner->Texts360); String_DynamicVector_Destroy_Body(&planner->Texts348);
    foundation::Destroy_String_Records(&planner->Texts330); foundation::Destroy_String_Records(&planner->Texts318); foundation::Destroy_String_Records(&planner->Texts300);
    if (planner->Values2d8.First) game_stl::Free_Storage(&planner->Values2d8);
    foundation::Destroy_String_Records(&planner->Texts2c0); foundation::Destroy_String_Records(&planner->Texts2a8); foundation::Destroy_String_Records(&planner->Texts290);
    if (planner->Values268.First) game_stl::Free_Storage(&planner->Values268);
    game_stl::Tidy(&planner->Text240); foundation::Destroy_String_Records(&planner->Texts210); game_stl::Tidy(&planner->Text1e8);
    engine::resources::Destroy_Campaign_Override_Values(&planner->Values1d0);
    engine::resources::Destroy_Campaign_Override_Names(&planner->Values1b8);
    engine::resources::Install_Campaign_Vector_Table(&planner->Strings1a0,engine::resources::Campaign_Vector_Kind::Starting_Forces); FreePlannerArray(&planner->Strings1a0,true);
    engine::resources::Install_Campaign_Vector_Table(&planner->Strings188,engine::resources::Campaign_Vector_Kind::Starting_Forces); FreePlannerArray(&planner->Strings188,true);
    engine::resources::Install_Campaign_Vector_Table(&planner->Values170,engine::resources::Campaign_Vector_Kind::Trade_Routes); FreePlannerArray(&planner->Values170,false);
    foundation::Destroy_String_Records(&planner->Texts158); foundation::Destroy_String_Records(&planner->Texts140);
    foundation::Unregister_Name_Reference_Vector(&planner->Reference120);
    engine::resources::Destroy_Campaign_Override_Values(&planner->Values108);
    engine::resources::Destroy_Campaign_Override_Values(&planner->ValuesF0);
    engine::resources::Destroy_Campaign_Override_Values(&planner->ValuesD8);
    game_stl::Tidy(&planner->TextA8); game_stl::Tidy(&planner->Text88); game_stl::Tidy(&planner->Text68);
    game_stl::Tidy(&planner->Text48); game_stl::Tidy(&planner->Text28); game_stl::Tidy(&planner->Name);
}
REIMPL_REPLACE(0x1404ae7a0,leaf::Destroy_Planner_Members_OH);
} // namespace leaf

#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <cmath>
#include <bit>
namespace {
// Movement planner fields from 140596d40 (original class name unknown).
struct MotionPlanner {
    std::uint8_t Pad[0xc4]; float Destination[3]; std::uint8_t PadD0[0x1c]; float Facing,Speed,TurnSpeed;
    std::uint8_t PadF8[0x28]; std::uint8_t Curved,Unrestricted,Pad122,AllowFast;
    std::uint8_t Pad124[0x64]; float StepDistance,ArcDistance; std::uint32_t Pad190; float MaxSpeed,TurnAngle;
    std::uint32_t Pad19c; float TurnRadius,Forward,Sideways; std::uint8_t Pad1ac[0x30]; float SpeedScale;
    std::uint8_t Pad1e0[0xc]; float Acceleration,Deceleration; std::uint32_t Pad1f4; float LeftTurn,RightTurn;
};
#define CHECK_MOTION(field,offset) static_assert(offsetof(MotionPlanner,field)==offset)
CHECK_MOTION(Destination,0xc4); CHECK_MOTION(Facing,0xec); CHECK_MOTION(Speed,0xf0); CHECK_MOTION(TurnSpeed,0xf4);
CHECK_MOTION(Curved,0x120); CHECK_MOTION(Unrestricted,0x121); CHECK_MOTION(AllowFast,0x123);
CHECK_MOTION(StepDistance,0x188); CHECK_MOTION(ArcDistance,0x18c); CHECK_MOTION(MaxSpeed,0x194); CHECK_MOTION(TurnAngle,0x198);
CHECK_MOTION(TurnRadius,0x1a0); CHECK_MOTION(Forward,0x1a4); CHECK_MOTION(Sideways,0x1a8); CHECK_MOTION(SpeedScale,0x1dc);
CHECK_MOTION(Acceleration,0x1ec); CHECK_MOTION(Deceleration,0x1f0); CHECK_MOTION(LeftTurn,0x1f8); CHECK_MOTION(RightTurn,0x1fc);
#undef CHECK_MOTION
struct MotionNode { float Position[3]; float Heading; std::int32_t Mode; float Time,Speed; std::uint32_t Pad1c; MotionNode* Previous; };
static_assert(offsetof(MotionNode,Position)==0); static_assert(offsetof(MotionNode,Heading)==0xc);
static_assert(offsetof(MotionNode,Mode)==0x10); static_assert(offsetof(MotionNode,Time)==0x14); static_assert(offsetof(MotionNode,Speed)==0x18); static_assert(offsetof(MotionNode,Previous)==0x20);
float Wrap(float value) { return ::Wrap_Degrees_180(value); }
bool Fast(std::uint32_t mode) { return leaf_di::Is_Fast_Path_Move(mode); }
float Sqrt(float value) { return foundation::Square_Root(value); }
float Sin(float value) { return (std::bit_cast<std::uint32_t>(value)&0x7f800000u)>0x1d000000u?foundation::Sine(value):value; }
float Cos(float value) { return (std::bit_cast<std::uint32_t>(value)&0x7f800000u)>0x1d000000u?foundation::Cosine(value):1.0f; }
float DistanceXYFirst(const float* a,const float* b,bool yFirst=false) {
    float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];
    return Sqrt((yFirst?y*y+x*x:x*x+y*y)+z*z);
}
}
namespace leaf {
static bool Movement_Step_OH(void* self,std::uint32_t mode,void* nodePointer,float* out,float* heading,float* time,float* speed,bool aligned_stop) {
    auto* planner=static_cast<MotionPlanner*>(self);
    if ((mode==6 || mode==7 || mode==18) && !planner->AllowFast) return false;
    auto* node=*static_cast<MotionNode**>(nodePointer);
    const float initialTime=node->Time,initialSpeed=node->Speed;
    if (!planner->Unrestricted && mode!=8 && mode!=9 && mode!=23 && mode!=24) {
        const bool normal=planner->Acceleration>std::fabs(initialSpeed-planner->Speed);
        const bool fast=planner->Acceleration>std::fabs(initialSpeed-planner->SpeedScale*planner->MaxSpeed);
        if (!normal && !Fast(mode) && mode!=5 && mode!=19) return false;
        if (!fast && Fast(mode) && (mode>20 || !(0x118050u&(1u<<mode)))) return false;
        // First two-level table at 140597cfc/140597d1c, indexed by node mode + 1.
        switch (node->Mode) {
        case -1: if (!normal && !fast) { const auto delta=mode-(planner->Curved?19u:5u); if (delta>1) return false; } break;
        case 6: if (mode!=7) return false; break;
        case 7: if (((mode-5)&0xfffffffdu)!=0) return false; break;
        case 11: if (mode!=15) return false; break;
        case 12: if (mode!=16) return false; break;
        case 15: case 16: if (mode!=17) return false; break;
        case 21: case 22: if (mode!=19) return false; break;
        default: break;
        }
    }
    // Preserve the initial scratch float: Tangent_To_Destination can leave its
    // sweep output untouched when Curved is false (case 17 uses that value).
    // Rdata constants 1408007dc/7d4/7f4 are pi, 2 and 360; 1408007a8 is 0.01f.
    float scratch=((0x1.921fb6p+1f)* (2.0f)/ (360.0f))*node->Heading;
    float sy=Sin(scratch),cx=Cos(scratch);
    float length=cx*cx+sy*sy;
    if (length>0.0f) {
        scratch=std::bit_cast<float>(0x5f375a86u-static_cast<std::uint32_t>(std::bit_cast<std::int32_t>(length)>>1));
        const float half=length*0.5f;
        float inverse=scratch*(1.5f-(scratch*half)*scratch);
        inverse=inverse*(1.5f-(inverse*half)*inverse);
        sy=inverse*sy; cx=inverse*cx;
    }
    const float initialHeading=node->Heading;
    *time=initialTime; *speed=initialSpeed;
    auto straight=[&](float distance) { out[2]=node->Position[2]+0.0f; out[1]=sy*distance+node->Position[1]; out[0]=cx*distance+node->Position[0]; *heading=initialHeading; };
    auto finish=[&](float distance,std::uint32_t kind) { Integrate_Speed_Profile_MJ(self,initialTime,initialSpeed,distance,kind,time,speed); out[2]=planner->Destination[2]; return true; };
    // Second table at 140597d34: cases 0..32, everything else false.
    switch (mode) {
    case 0: {
        const float distance=DistanceXYFirst(planner->Destination,node->Position);
        const float step=distance<planner->StepDistance?distance:planner->StepDistance; // minss selects second on NaN
        straight(step); return finish(step,0);
    }
    case 1: {
        float euler[3]; Direction_To_Euler_BV(euler,node->Position,planner->Destination);
        const float delta=Wrap(euler[2]-initialHeading);
        scratch=std::fabs(delta);
        if (scratch>planner->TurnAngle || 0.01f>scratch) return false;
        scratch=0;
        if (!Compute_Turn_Tangent_NZ(self,node->Position,initialHeading,out,heading,&scratch)) return false;
        return finish(scratch,1);
    }
    case 2: case 3: case 13: case 14: {
        float y=planner->Forward*sy+node->Position[1];
        float x=planner->Forward*cx+node->Position[0];
        const float sideY=planner->Sideways*cx,sideX=planner->Sideways*(-sy);
        out[2]=node->Position[2]+0.0f;
        if (mode==2 || mode==13) { out[2]=out[2]+0.0f; y=y+sideY; x=sideX+x; }
        else { out[2]=out[2]-0.0f; y=y-sideY; x=x-sideX; }
        out[1]=y; out[0]=x;
        *heading=Wrap((mode==2 || mode==13)?initialHeading+planner->TurnAngle:initialHeading-planner->TurnAngle);
        return finish(planner->ArcDistance,mode);
    }
    case 4:
        if (node->Mode!=1) {
            // A straight approach has no tangent (case 1 rejects sweeps below 0.01).
            // Only the strict retry may continue directly into the braking segment.
            if (!aligned_stop || (node->Mode!=-1 && node->Mode!=0 && node->Mode!=5)) return false;
            const float dx=planner->Destination[0]-node->Position[0];
            const float dy=planner->Destination[1]-node->Position[1];
            const float length2=dx*dx+dy*dy;
            if (!std::isfinite(length2) || !(length2>0.0f) || !(dx*cx+dy*sy>0.0f) ||
                !std::isfinite(initialHeading) || !std::isfinite(planner->Destination[2]-node->Position[2])) return false;
            float euler[3];
            Direction_To_Euler_BV(euler,node->Position,planner->Destination);
            if (!(std::fabs(Wrap(euler[2]-initialHeading))<0.01f)) return false;
        }
        out[0]=planner->Destination[0]; out[1]=planner->Destination[1]; out[2]=planner->Destination[2]; *heading=initialHeading;
        return finish(DistanceXYFirst(out,node->Position,true),4);
    case 5: case 6: case 19: case 20: {
        const float target=Fast(mode)?planner->SpeedScale*planner->MaxSpeed:planner->Speed;
        if (initialSpeed==target) return false;
        const float acceleration=target>initialSpeed?planner->Acceleration:planner->Deceleration;
        const float distance=std::fabs(initialSpeed*initialSpeed-target*target)/(acceleration*2.0f);
        straight(distance); *time=std::fabs(target-initialSpeed)/acceleration+initialTime; *speed=target;
        out[2]=planner->Destination[2]; return true;
    }
    case 7: case 18: {
        const float distance=(*engine::config::Game_Constants_Field<float,0x1440>()/planner->MaxSpeed)*planner->MaxSpeed*planner->SpeedScale;
        straight(distance); return finish(distance,mode);
    }
    case 8: case 9: case 23: case 24: {
        const float turn=(mode==8 || mode==23)?planner->LeftTurn:planner->RightTurn;
        if (turn==0.0f) return false;
        out[0]=node->Position[0]; out[1]=node->Position[1]; out[2]=node->Position[2];
        *heading=Wrap(initialHeading+turn);
        const float reread=(mode==8 || mode==23)?planner->LeftTurn:planner->RightTurn;
        *time=std::fabs(reread)/planner->TurnSpeed+*time; *speed=0; out[2]=planner->Destination[2]; return true;
    }
    case 10: straight(planner->StepDistance); return finish(planner->StepDistance,10);
    case 11: case 12: {
        float tangent[3],euler[3];
        if (!Tangent_To_Destination_OF(self,node->Position,node->Heading,mode==11,tangent,&scratch)) return false;
        Direction_To_Euler_BV(euler,node->Position,tangent);
        const float delta=Wrap(euler[2]-initialHeading);
        scratch=std::fabs(delta);
        if (scratch>planner->TurnAngle || 0.01f>scratch) return false;
        const float radians=((0x1.921fb6p+1f)* (2.0f)/ (360.0f))*euler[2];
        const float tangentSin=Sin(radians),tangentCos=Cos(radians);
        float distance=DistanceXYFirst(node->Position,tangent,true);
        if (distance>planner->StepDistance) distance=planner->StepDistance;
        else distance=DistanceXYFirst(node->Position,tangent);
        out[2]=node->Position[2]+0.0f; out[1]=tangentSin*distance+node->Position[1]; out[0]=tangentCos*distance+node->Position[0];
        *heading=Wrap(euler[2]); return finish(distance,mode);
    }
    case 15: case 16: {
        if (node->Mode!=static_cast<std::int32_t>(mode-4)) return false;
        float tangent[3];
        if (!Tangent_To_Destination_OF(self,node->Position,node->Heading,mode==15,tangent,&scratch)) return false;
        out[0]=tangent[0]; out[2]=tangent[2]; out[1]=tangent[1]; *heading=initialHeading;
        return finish(DistanceXYFirst(out,node->Position),mode);
    }
    case 17: {
        if (static_cast<std::uint32_t>(node->Mode)-15u>1) return false;
        out[0]=planner->Destination[0]; out[1]=planner->Destination[1]; out[2]=planner->Destination[2]; *heading=Wrap(planner->Facing);
        float tangent[3];
        if (!Tangent_To_Destination_OF(self,node->Position,node->Heading,node->Mode==15,tangent,&scratch)) return false;
        return finish(scratch*planner->TurnRadius,17);
    }
    case 21: case 22: {
        if (node->Mode!=-1 && (!node->Previous || node->Previous->Mode!=-1)) return false;
        const float sideX=planner->TurnRadius*(-sy),sideY=planner->TurnRadius*cx;
        float x,y,z;
        if (mode==21) { x=sideX+node->Position[0]; y=sideY+node->Position[1]; z=node->Position[2]+0.0f; }
        else { x=node->Position[0]-sideX; y=node->Position[1]-sideY; z=node->Position[2]-0.0f; }
        x=x-planner->Destination[0]; y=y-planner->Destination[1]; z=z-planner->Destination[2];
        if (planner->TurnRadius>Sqrt((y*y+x*x)+z*z)) return false;
        if (!Tangent_From_Point_OF(self,node->Position,initialHeading,planner->Destination,mode==21,out,&scratch)) return false;
        float euler[3]; Direction_To_Euler_BV(euler,out,planner->Destination); *heading=Wrap(euler[2]);
        return finish(scratch*planner->TurnRadius,mode);
    }
    default:
        if (mode>32) return false;
        { float distance=DistanceXYFirst(planner->Destination,node->Position,true);
          if (distance>planner->StepDistance) distance=planner->StepDistance;
          else distance=DistanceXYFirst(planner->Destination,node->Position,true);
          const auto direction=engine::pathfinding::Space_Search_Move_Directions()[mode-25];
          out[2]=node->Position[2]+0.0f; out[0]=distance*direction.X+node->Position[0]; out[1]=distance*direction.Y+node->Position[1]; *heading=initialHeading;
          *time=DistanceXYFirst(out,node->Position)/planner->MaxSpeed+*time; out[2]=planner->Destination[2]; return true;
        }
    }
}
bool Compute_Movement_Step_OH(void* self,std::uint32_t mode,void* nodePointer,float* out,float* heading,float* time,float* speed) {
    return Movement_Step_OH(self,mode,nodePointer,out,heading,time,speed,false);
}
bool Compute_Aligned_Stop_OH(void* self,void* nodePointer,float* out,float* heading,float* time,float* speed) {
    const float start=(*static_cast<MotionNode**>(nodePointer))->Time;
    return Movement_Step_OH(self,4,nodePointer,out,heading,time,speed,true) &&
           std::isfinite(*time) && *time>start && std::isfinite(*speed) && *speed>0.0f;
}
REIMPL_REPLACE(0x140596d40,leaf::Compute_Movement_Step_OH);
} // namespace leaf
