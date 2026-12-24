#include "game/saves/space_behavior_order.hpp"
#include "game/modes/land_search.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include <bit>
#include "game/statics/tiny_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/object_extents.hpp"
#include "game/players/index_lookup.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
namespace leaf {void Add_Item_To_Set_E8(void*,void*);}
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/input/mouse_state.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/anim/animated_pose.hpp"
#include "game/render/render_features.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group pu. See REPORT.txt for disassembly and virtual-slot evidence.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/net/bit_stream.hpp"
#include <windows.h>
#include <d3d9.h>
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <initializer_list>
#include "game/lua/script/game_interfaces.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
namespace {
template<class F> F Slot(void* object, std::size_t index) { return (*static_cast<F**>(object))[index]; }
// IRefCountClass slots 0/1: RefCountClass implementations 1401f92b0/c0
// read only RCX, return the new uint32 reference count.
void Release(void* object) { Slot<std::uint32_t(*)(void*)>(object,1)(object); }
struct Vector { void* VTable; void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Vector,VTable)==0); static_assert(offsetof(Vector,Data)==8);
static_assert(offsetof(Vector,Count)==0x10); static_assert(offsetof(Vector,Capacity)==0x14);
std::uintptr_t Free_Vector(Vector& vector,std::uintptr_t result=0) {
    if (!vector.Data) return result;
    if (vector.Capacity & 0x80000000u) {
        result=static_cast<std::uint32_t>(HeapFree(GetProcessHeap(),0,vector.Data));
    } else { foundation::Deallocate(vector.Data); result=0; }
    vector.Capacity &= 0x80000000u; vector.Data=nullptr; vector.Count=0;
    return result;
}
struct AlignedStringPU { void* Allocation; char Bytes[1]; }; static_assert(offsetof(AlignedStringPU,Allocation)==0); static_assert(offsetof(AlignedStringPU,Bytes)==8);
std::uintptr_t Tidy_String_PU(game_stl::String& text,std::uintptr_t result) {
    if(text.Capacity>=16) {
        auto* memory=text.Pointer; auto bytes=text.Capacity+1;
        if(bytes>=0x1000) {
            auto* prefix=reinterpret_cast<AlignedStringPU*>(reinterpret_cast<std::uintptr_t>(memory)-offsetof(AlignedStringPU,Bytes));
            auto* allocation=prefix->Allocation; bytes+=0x27;
            if(reinterpret_cast<std::uintptr_t>(memory)-reinterpret_cast<std::uintptr_t>(allocation)-8>0x1f) game_stl::Invalid_Parameter();
            memory=static_cast<char*>(allocation);
        }
        foundation::Deallocate_Sized(memory,bytes);result=0;
    }
    text.Size=0; text.Buffer[0]=0; text.Capacity=15; return result;
}
// Original name unknown: parsed ALO asset's string and retained animation objects.
struct Asset { game_stl::String Name; std::uint8_t Gap20[8]; void* Root; Vector Renderables,Animations,Emitters; };
static_assert(offsetof(Asset,Name)==0); static_assert(offsetof(Asset,Root)==0x28);
static_assert(offsetof(Asset,Renderables)==0x30); static_assert(offsetof(Asset,Animations)==0x48); static_assert(offsetof(Asset,Emitters)==0x60);
void Release_Elements(Vector& vector) {
    for (std::int32_t i=0;i<vector.Count;++i) {
        auto** data=static_cast<void**>(vector.Data);
        if(data[i]) { Release(data[i]); static_cast<void**>(vector.Data)[i]=nullptr; }
    }
}
// Original name unknown: two GameObjectType vectors and a string, 140522dd0.
struct TypeSelection { std::int32_t Index,Flags; Vector First; std::int32_t State,OtherIndex,OtherFlags; std::uint8_t Gap2c[4]; Vector Second; game_stl::String Name; };
static_assert(offsetof(TypeSelection,Index)==0); static_assert(offsetof(TypeSelection,Flags)==4);
static_assert(offsetof(TypeSelection,First)==8); static_assert(offsetof(TypeSelection,State)==0x20);
static_assert(offsetof(TypeSelection,OtherIndex)==0x24); static_assert(offsetof(TypeSelection,OtherFlags)==0x28);
static_assert(offsetof(TypeSelection,Second)==0x30); static_assert(offsetof(TypeSelection,Name)==0x48);
struct PlayerRecord { std::int32_t Id,Value,Detail; }; static_assert(sizeof(PlayerRecord)==12);
struct PlayerValues { std::uint8_t Gap00[0x18]; PlayerRecord* Records; std::uint8_t Gap20[0x20]; std::uint32_t Kind; std::uint8_t Gap44[4]; std::int32_t Count; };
static_assert(offsetof(PlayerValues,Records)==0x18); static_assert(offsetof(PlayerValues,Kind)==0x40); static_assert(offsetof(PlayerValues,Count)==0x48);
struct Player { std::uint8_t Gap00[0x4c]; std::int32_t Id; std::uint8_t Gap50[0x12]; std::uint8_t Active; std::uint8_t Gap63[0x11d]; std::uint8_t Connected; };
static_assert(offsetof(Player,Id)==0x4c); static_assert(offsetof(Player,Active)==0x62); static_assert(offsetof(Player,Connected)==0x180);
struct PointerBounds { void** Begin; void** End; }; static_assert(offsetof(PointerBounds,Begin)==0); static_assert(offsetof(PointerBounds,End)==8);
std::int32_t Player_Count() { auto* b=::players::Primary_Field<PointerBounds>(); return static_cast<std::int32_t>(b->End-b->Begin); }
}
namespace leaf {
std::uintptr_t Clear_Type_Selection_PU(void* self) {
    auto* selection=static_cast<TypeSelection*>(self);
    selection->Index=-1; selection->Flags=0; Free_Vector(selection->First);
    selection->State=0; selection->OtherIndex=-1; selection->OtherFlags=0; Free_Vector(selection->Second);
    selection->Name.Size=0; auto* buffer=const_cast<char*>(selection->Name.c_str()); buffer[0]=0;
    auto result=Tidy_String_PU(selection->Name,reinterpret_cast<std::uintptr_t>(buffer));
    engine::ui::Install_Command_Vector(&selection->Second,engine::ui::CommandVector::Types); result=Free_Vector(selection->Second,result);
    engine::ui::Install_Command_Vector(&selection->First,engine::ui::CommandVector::Types); return Free_Vector(selection->First,result);
}
REIMPL_REPLACE(0x140522dd0,leaf::Clear_Type_Selection_PU);
std::uintptr_t Set_Player_Values_PU(void* self,std::int32_t value,std::int32_t detail) {
    auto* owner=static_cast<PlayerValues*>(self);
    auto current=[] { return Current_Pointer_Field_4C(::players::Primary_Field<void>()); };
    if(leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(engine::modes::Manager_Field<void,0x0>()))) {
        const auto id=current();
        for(std::int32_t i=0;i<owner->Count;++i) if(owner->Records[i].Id==id) {
            auto* record=owner->Records+i;
            if(record && record->Value==value && record->Detail==detail) return reinterpret_cast<std::uintptr_t>(record);
            break;
        }
        for(std::int32_t i=0;i<Player_Count();++i) {
            auto* player=::players::Native_Index_Lookup<Player*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
            if(!player || !player->Active || !player->Connected || player->Id==current()) continue;
            auto* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0); if(!packet) continue;
            // PacketClass slot 0 = Reset, 14023bf90 (no arguments beyond this).
            Slot<void(*)(void*)>(packet,0)(packet);
            net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind5),packet);
            auto* stream=static_cast<BitStreamClass*>(packet);
            stream->Write_Bits(owner->Kind,32); stream->Write_Bits(static_cast<std::uint32_t>(current()),32);
            stream->Write_Bits(static_cast<std::uint32_t>(value),32); stream->Write_Bits(static_cast<std::uint32_t>(detail),32);
            auto* connection=net::Manager_By_Id<void>(net::Primary_Connections(),player->Id);
            if(connection) leaf::Query_Connection_Reliable(connection,packet,nullptr);
        }
    }
    std::uintptr_t result=static_cast<std::uint32_t>(owner->Count);
    if(owner->Count==1) { auto* records=owner->Records; records[0].Value=value; return reinterpret_cast<std::uintptr_t>(records); }
    else for(std::int32_t i=0;i<owner->Count;++i) {
        auto* records=owner->Records; const auto id=current(); result=static_cast<std::uint32_t>(id);
        if(records[i].Id==id) { records[i].Value=value; auto* updated=owner->Records; updated[i].Detail=detail; return reinterpret_cast<std::uintptr_t>(updated); }
    }
    return result;
}
REIMPL_REPLACE(0x140490ba0,leaf::Set_Player_Values_PU);
}

namespace {
void Add(void* object) { Slot<std::uint32_t(*)(void*)>(object,0)(object); }
// Camera input state, original class name unknown; 1402cc3e0.
struct CameraInput { std::uint8_t Gap00[0x348]; std::uint8_t Captured,Gap349,Enabled; std::uint8_t Gap34b[0x31]; std::uint32_t Mode; std::uint8_t Gap380[0x10]; float X,Y,PreviousX,PreviousY; };
static_assert(offsetof(CameraInput,Captured)==0x348); static_assert(offsetof(CameraInput,Enabled)==0x34a);
static_assert(offsetof(CameraInput,Mode)==0x37c); static_assert(offsetof(CameraInput,X)==0x390); static_assert(offsetof(CameraInput,Y)==0x394); static_assert(offsetof(CameraInput,PreviousX)==0x398); static_assert(offsetof(CameraInput,PreviousY)==0x39c);
POINT Cursor_Position() {
    CURSORINFO info; info.cbSize=sizeof info; info.flags=0;
    if((*reimpl::at<BOOL(WINAPI*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&info)) return info.ptScreenPos;
    return POINT{0,0};
}
// alD3dRenderTarget fields from 140198540; alD3dTexture wrappers are RefCountClass.
struct RenderTarget { std::uint8_t Gap00[0x38]; void* Texture; IUnknown* Surface; std::uint8_t Gap48[4]; std::int32_t Type,Width,Height; float WidthScale,HeightScale; D3DFORMAT Format; std::uint32_t Generation; };
static_assert(offsetof(RenderTarget,Texture)==0x38); static_assert(offsetof(RenderTarget,Surface)==0x40);
static_assert(offsetof(RenderTarget,Type)==0x4c); static_assert(offsetof(RenderTarget,Width)==0x50); static_assert(offsetof(RenderTarget,Height)==0x54);
static_assert(offsetof(RenderTarget,WidthScale)==0x58); static_assert(offsetof(RenderTarget,HeightScale)==0x5c); static_assert(offsetof(RenderTarget,Format)==0x60); static_assert(offsetof(RenderTarget,Generation)==0x64);
void Release_Target(RenderTarget* target) {
    // IUnknown slot 2: Release. Texture is alTexture, IRefCountClass slot 1.
    if(target->Surface) { target->Surface->Release(); target->Surface=nullptr; }
    if(target->Texture) { Release(target->Texture); target->Texture=nullptr; }
}
// alRenderableMesh's retained SubMesh pair vector at +e8.
struct Submesh { void* Mesh; void* Material; }; static_assert(sizeof(Submesh)==16);
struct RenderableMesh { std::uint8_t Gap00[0xe8]; Vector Submeshes; };
static_assert(offsetof(RenderableMesh,Submeshes)==0xe8);
// GUID/material render-pass cache record, 14048a3e0 stores OcclusionRenderPassClass.
struct PassRecord { float Color[4]; std::int32_t Kind; std::uint8_t Gap14[4]; void* Pass; };
static_assert(offsetof(PassRecord,Color)==0); static_assert(offsetof(PassRecord,Kind)==0x10); static_assert(offsetof(PassRecord,Pass)==0x18); static_assert(sizeof(PassRecord)==0x20);
struct PassArray { std::uint64_t Count; PassRecord Records[1]; }; static_assert(offsetof(PassArray,Records)==8);
PassRecord* New_Pass_Array(std::uint64_t count) {
    const auto bytes=count>(UINT64_MAX-8)/32 ? UINT64_MAX : count*32+8;
    auto* block=static_cast<PassArray*>(foundation::Allocate(bytes)); if(!block) return nullptr;
    block->Count=count;
    for(std::uint64_t i=0;i<count;++i) { ::Float4_Set_One(block->Records[i].Color); block->Records[i].Pass=nullptr; }
    return block->Records;
}
}
namespace leaf {
bool Process_Camera_Input_PU(void* self,std::int32_t event,const float* data) {
    auto* camera=static_cast<CameraInput*>(self);
    if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()) || !camera->Enabled) return false;
    if(camera->Captured) return true;
    if(camera->Mode<=1) return false;
    if(camera->Mode==2) {
        if(event==12 && data) { Cinematic_Adjust_Distance_PK(self,*data); return true; }
        if(event!=11) return true;
        auto position=Cursor_Position(); camera->X=static_cast<float>(position.x); camera->Y=static_cast<float>(position.y);
        float delta[2]={camera->X-camera->PreviousX,camera->Y-camera->PreviousY};
        if(!(1.0f>static_cast<float>(std::fabs(static_cast<double>(delta[0])))) || !(1.0f>static_cast<float>(std::fabs(static_cast<double>(delta[1]))))) {
            Camera_Orbit_Delta_PL(self,delta);
            const auto height=Read_Second_Of_Zeroed_Pair(); const auto width=Read_First_Of_Zeroed_Pair();
            (*reimpl::at<BOOL(WINAPI*)(int,int)>(reimpl::Import::USER32_SetCursorPos))(width/2,height/2);
            position=Cursor_Position(); camera->X=static_cast<float>(position.x); camera->Y=static_cast<float>(position.y);
            camera->PreviousX=camera->X; camera->PreviousY=camera->Y;
        }
        return true;
    }
    if(camera->Mode==3 && event==11) {
        auto position=Cursor_Position(); camera->X=static_cast<float>(position.x); camera->Y=static_cast<float>(position.y);
        const float dx=camera->X-camera->PreviousX,dy=camera->Y-camera->PreviousY;
        camera->PreviousX=camera->X; camera->PreviousY=camera->Y;
        const float width=static_cast<float>(Read_First_Of_Zeroed_Pair())/20.0f;
        const float height=static_cast<float>(Read_Second_Of_Zeroed_Pair())/20.0f;
        if(width>static_cast<float>(std::fabs(static_cast<double>(dx))) && height>static_cast<float>(std::fabs(static_cast<double>(dy)))) return true;
    }
    Reset_State_Block(self); return true;
}
REIMPL_REPLACE(0x1402cc3e0,leaf::Process_Camera_Input_PU);

std::uintptr_t Append_Submesh_PU(void* self,void* mesh,void* material){return engine::graphics::Append_Renderable_Submesh(*static_cast<engine::graphics::Renderable_Mesh*>(self),static_cast<RefCountClass*>(mesh),static_cast<RefCountClass*>(material));}
std::uintptr_t Resize_Pass_Cache_PU(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* vector=static_cast<Vector*>(self);
    std::uintptr_t result=0;
    if(!count) result=leaf::Destroy_Pass_Record_Array_OV(self);
    else {
        auto* old=static_cast<PassRecord*>(vector->Data); const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)));
        PassRecord* fresh;
        if(!old) {
            if(vector->Capacity&0x80000000u) { fresh=static_cast<PassRecord*>(HeapAlloc(GetProcessHeap(),0,n*32)); if(!fresh)throw std::bad_alloc(); }
            else fresh=New_Pass_Array(n);
            result=reinterpret_cast<std::uintptr_t>(fresh);
            if(fresh && !(vector->Capacity&0x80000000u)) result=reinterpret_cast<std::uintptr_t>(&fresh[n-1].Color);
            vector->Data=fresh; vector->Capacity=(vector->Capacity&0x80000000u)|(count&0x7fffffffu); vector->Count=0;
        } else {
            if(vector->Capacity&0x80000000u) { fresh=static_cast<PassRecord*>(HeapReAlloc(GetProcessHeap(),0,old,n*32)); if(!fresh)throw std::bad_alloc(); }
            else {
                fresh=New_Pass_Array(n);
                if(copyOld) {
                    auto copy=static_cast<std::int32_t>(vector->Capacity<<1)>>1; if(static_cast<std::int32_t>(count)<copy) copy=static_cast<std::int32_t>(count);
                    for(std::int32_t i=0;i<copy;++i) {
                        auto* source=static_cast<PassRecord*>(vector->Data)+i;
                        const float a=source->Color[0],b=source->Color[1],c=source->Color[2],d=source->Color[3];
                        fresh[i].Color[0]=a; fresh[i].Color[1]=b; fresh[i].Color[2]=c; fresh[i].Color[3]=d; fresh[i].Kind=source->Kind;
                        auto* pass=source->Pass;
                        // OcclusionRenderPassClass slots 0/1: 1401f92b0/c0.
                        if(fresh[i].Pass!=pass) { if(fresh[i].Pass) { Release(fresh[i].Pass); pass=source->Pass; } fresh[i].Pass=pass; if(pass) Add(pass); }
                    }
                }
                old=static_cast<PassRecord*>(vector->Data);
                if(old) {
                    auto* block=reinterpret_cast<PassArray*>(old); // allocation cookie immediately precedes records
                    block=reinterpret_cast<PassArray*>(reinterpret_cast<std::uintptr_t>(block)-offsetof(PassArray,Records));
                    auto elements=block->Count;
                    for(auto i=elements;i!=0;) { --i; if(old[i].Pass) Release(old[i].Pass);  }
                    foundation::Deallocate_Sized(block,block->Count*32+8);
                }
            }
            result=count&0x7fffffffu;
            vector->Data=fresh; vector->Capacity=(vector->Capacity&0x80000000u)|(count&0x7fffffffu);
            if(vector->Count<static_cast<std::int32_t>(count)) count=static_cast<std::uint32_t>(vector->Count); vector->Count=static_cast<std::int32_t>(count);
        }
    }
    if(setCount) { vector->Count=static_cast<std::int32_t>(vector->Capacity<<1)>>1; result=static_cast<std::uint32_t>(vector->Count); }
    return result;
}
REIMPL_REPLACE(0x14048a690,leaf::Resize_Pass_Cache_PU);
}

namespace {
// GameObjectClass: only fields used by these behavior dispatch routines.
struct Object {
    std::uint8_t Gap00[0x78]; float X,Y; std::uint8_t Gap80[0x1f8];
    void** Behaviors; std::uint8_t Gap280[8]; std::int8_t BehaviorCount,BehaviorCapacity; std::uint8_t Gap28a[6];
    std::int32_t PriorityCount; std::uint8_t Gap294[4]; void* Type; std::uint8_t Gap2a0[0x10]; Object* Parent; void* Manager;
    std::uint8_t Gap2c0[0x71]; std::int8_t BeforeMap,InterfaceMap[0x6a]; std::uint8_t Gap39c[2]; std::uint8_t Registered,Gap39f,Flags;
};
static_assert(offsetof(Object,X)==0x78); static_assert(offsetof(Object,Y)==0x7c);
static_assert(offsetof(Object,Behaviors)==0x278); static_assert(offsetof(Object,BehaviorCount)==0x288); static_assert(offsetof(Object,BehaviorCapacity)==0x289);
static_assert(offsetof(Object,PriorityCount)==0x290); static_assert(offsetof(Object,Type)==0x298); static_assert(offsetof(Object,Parent)==0x2b0); static_assert(offsetof(Object,Manager)==0x2b8);
static_assert(offsetof(Object,BeforeMap)==0x331); static_assert(offsetof(Object,InterfaceMap)==0x332); static_assert(offsetof(Object,Registered)==0x39e); static_assert(offsetof(Object,Flags)==0x3a0);
// RootClass/GameObjectClass slot 2 = Get_Interface, BehaviorClass slot 3 = Get_Behavior_Interface.
void* Interface(void* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
bool Loco_Test(void* object,std::size_t slot) { return Slot<bool(*)(void*)>(object,slot)(object); }
// BehaviorClass slots 23/24: Count_Down/Count_Up, implementations 1404c30a0/b0.
// Some overrides are void; uintptr_t retains the call/tail-call RAX (INDIRECT rule 5).
std::uintptr_t Count_Behavior(void* behavior,bool up) { return Slot<std::uintptr_t(*)(void*)>(behavior,up?24:23)(behavior); }
std::int32_t Mode_Type(void* mode) { return Slot<std::int32_t(*)(void*)>(mode,28)(mode); }
}
namespace leaf {
std::uint64_t Attach_Behavior_PU(void* self,void* behavior,std::uint8_t reattach) {
    if(!behavior) return false; auto* object=static_cast<Object*>(self);
    // BehaviorClass slot 4 priority test; slot 3 interface lookup, slot 7 initialize,
    // slot 9 attach. Declared by game/behaviors/behavior.hpp.
    const bool priority=Slot<bool(*)(void*)>(behavior,4)(behavior);
    if(object->BehaviorCount>=object->BehaviorCapacity)
        Resize_Small_Vector_PN(&object->Behaviors,static_cast<std::int8_t>(object->BehaviorCapacity*2));
    std::uint8_t savedSlot[8];std::memcpy(savedSlot,object->Behaviors+object->BehaviorCount,8);
    if(priority) {
        if(object->BehaviorCount>0) std::memmove(object->Behaviors+1,object->Behaviors,static_cast<std::uint64_t>(object->BehaviorCount)*8);
        object->Behaviors[0]=behavior; ++object->BehaviorCount; ++object->PriorityCount;
        if(!object->Registered) {
            // Membership allocation precedes publication and AddRef. If it
            // fails, this priority behavior has not acquired an owner yet.
            struct Registration {Object* ObjectValue;void* Behavior;const std::uint8_t* SavedSlot;bool Complete;};Registration registration{object,behavior,savedSlot,false};
            engine::lua::With_Cleanup(&registration,+[](void* raw) noexcept {
                auto* p=static_cast<Registration*>(raw);if(p->Complete)return;
                --p->ObjectValue->BehaviorCount;--p->ObjectValue->PriorityCount;
                if(p->ObjectValue->BehaviorCount>0)std::memmove(p->ObjectValue->Behaviors,p->ObjectValue->Behaviors+1,static_cast<std::size_t>(p->ObjectValue->BehaviorCount)*8);
                std::memcpy(p->ObjectValue->Behaviors+p->ObjectValue->BehaviorCount,p->SavedSlot,8);
                reinterpret_cast<RefCountClass*>(static_cast<unsigned char*>(p->Behavior)+8)->RefCountClass::Release();
            },[&]{Add_Item_To_Set_E8(object->Manager,self);object->Registered=1;registration.Complete=true;});
        }
        Refresh_Int34_From_Slot5(behavior);
    } else { object->Behaviors[object->BehaviorCount]=behavior; ++object->BehaviorCount; }
    std::uint8_t savedInterfaces[107];std::memcpy(savedInterfaces,&object->BeforeMap,107);
    std::int32_t last=-1;
    for(std::int32_t id=0;id<0x6a;++id) {
        if(priority && object->InterfaceMap[id]!=-1) ++object->InterfaceMap[id];
        if(Slot<void*(*)(void*,std::int32_t)>(behavior,3)(behavior,id)) last=id;
    }
    // -1 intentionally selects the byte immediately before the interface map.
    auto& destination=last<0?object->BeforeMap:object->InterfaceMap[last];
    destination=priority?0:static_cast<std::int8_t>(object->BehaviorCount-1);
    if(priority)Slot<void(*)(void*,void*)>(behavior,7)(behavior,self);
    else {
        struct Prefix {Object* ObjectValue;void* Behavior;const std::uint8_t* SavedSlot;const std::uint8_t* Interfaces;bool Complete;};Prefix prefix{object,behavior,savedSlot,savedInterfaces,false};
        engine::lua::With_Cleanup(&prefix,+[](void* raw) noexcept {
            auto* p=static_cast<Prefix*>(raw);if(p->Complete)return;
            // Initialization has not attached the behavior. Its native detach
            // callback may require a data record that failed to construct.
            --p->ObjectValue->BehaviorCount;
            std::memcpy(p->ObjectValue->Behaviors+p->ObjectValue->BehaviorCount,p->SavedSlot,8);
            std::memcpy(&p->ObjectValue->BeforeMap,p->Interfaces,107);
            reinterpret_cast<RefCountClass*>(static_cast<unsigned char*>(p->Behavior)+8)->RefCountClass::Release();
        },[&]{Slot<void(*)(void*,void*)>(behavior,7)(behavior,self);prefix.Complete=true;});
    }
    if(!reattach) Slot<void(*)(void*,void*)>(behavior,9)(behavior,self);
    return true;
}
REIMPL_REPLACE(0x14038c570,leaf::Attach_Behavior_PU);
bool Restore_Space_Behaviors_PU(void* self) noexcept {
    auto* object=static_cast<Object*>(self);
    return engine::saves::Restore_Priority_Order(object->Behaviors,object->BehaviorCount,
                                                 object->PriorityCount,object->InterfaceMap);
}

std::uintptr_t Count_Selected_Behaviors_PU(void* self,std::uint8_t up,std::uint8_t includeLoco) {
    if(!self) return 0; auto* object=static_cast<Object*>(self); if(object->Flags&2) return 0;
    auto* loco=Interface(self,1);
    if(loco && includeLoco==1) {
        // LocomotorBehaviorClass slots 64/65 Suspend/Resume; 14042d000/14042ce70.
        if(up==1) Slot<void(*)(void*)>(loco,64)(loco);
        else {
            auto* query=gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(self))?object->Parent:object;
            auto* child=Interface(query,0x51);
            if(!child || !reimpl::original<bool(*)(void*)>(0x140443cc0)(child)) Slot<void(*)(void*)>(loco,65)(loco);
        }
    }
    std::uintptr_t result=0;
    for(const auto id:{9,10,11,7,32}) { auto* behavior=Interface(self,id); if(behavior) result=Count_Behavior(behavior,up==1); else result=0; }
    return result;
}
REIMPL_REPLACE(0x14063f060,leaf::Count_Selected_Behaviors_PU);
std::uintptr_t Count_Unexcluded_Behaviors_PU(void* self,void* target,std::uint8_t up) {
    auto* object=static_cast<Object*>(target); std::uintptr_t result=0;
    for(std::int32_t i=0;i<(+[](void* receiver) -> std::int32_t { return static_cast<std::int32_t>(std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(::tiny::Get_Byte_Field<0x288>(receiver)))); })(target);++i) {
        auto* behavior=reimpl::original<void*(*)(void*,std::int32_t)>(0x140395af0)(target,i);
        bool excluded=false;
        for(const auto id:{7,2,25,54,41,42,43}) if(behavior==Interface(target,id)) { excluded=true; break; }
        if(!excluded) { if(up==1) Count_Behavior(behavior,true); else if(!up) Count_Behavior(behavior,false); }
    }
    struct Owner { std::uint8_t Gap00[0x28]; void* Mode; }; static_assert(offsetof(Owner,Mode)==0x28);
    const auto mode=Mode_Type(static_cast<Owner*>(self)->Mode); result=static_cast<std::uint32_t>(mode);
    if(mode==2 && object->Parent) {
        auto* behavior=Interface(object->Parent,22); result=reinterpret_cast<std::uintptr_t>(behavior);
        if(behavior) { if(up==1) return Count_Behavior(behavior,true); if(!up) result=Count_Behavior(behavior,false); }
    }
    return result;
}
REIMPL_REPLACE(0x1403c0680,leaf::Count_Unexcluded_Behaviors_PU);
bool Can_Move_Object_PU(void*,void* target) {
    if(!target) return false; auto* object=static_cast<Object*>(target); auto* loco=Interface(target,1);
    // LocomotorBehaviorClass slots 68/69/70/86, 14017dc70/14013b7d0,
    // TeamLocomotor override 1406305a0 and slot86 14042c640: bool(this).
    if(!loco || !Loco_Test(loco,68)) return false;
    if(Loco_Test(loco,69) && object->Parent) { auto* parentLoco=Interface(object->Parent,1); if(parentLoco && Loco_Test(parentLoco,70)) return false; }
    auto* mode=*engine::modes::Manager_Field<void*,0x38>(); auto type=mode?Mode_Type(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(type==1 && object->InterfaceMap[0x16]!=-1) { if(!Loco_Test(loco,70)) return false; }
    else {
        mode=*engine::modes::Manager_Field<void*,0x38>(); type=mode?Mode_Type(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(type==2 && gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(target))) return false;
    }
    if(object->InterfaceMap[0x29]!=-1) {
        auto* transport=Interface(target,41);
        if(statics::Field_Of_Field_Or_Null<0x150,0x10>(transport,static_cast<const std::uint8_t*>(target))) return false;
        if(statics::Field_Of_Field_Or_Null<0x150,0x8>(transport,static_cast<const std::uint8_t*>(target))) return false;
    }
    return !Loco_Test(loco,86);
}
REIMPL_REPLACE(0x140425e30,leaf::Can_Move_Object_PU);
std::uintptr_t Select_Primitive_Effect_PU(void*,std::uint32_t index) {
    const int quality=index==8 && engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;
    return engine::graphics::End_Primitive_Mode(index,quality);
}
REIMPL_REPLACE(0x140183260,leaf::Select_Primitive_Effect_PU);
}


namespace {
// Camera track's six custom vectors, transform defaults and retained shake effect.
#pragma pack(push,4)
struct TrackPU {
    Vector First,Second,Third,Fourth,Fifth,Sixth; std::uint8_t Gap90[0x50];
    std::uint64_t DefaultE0,ZeroE8; std::uint32_t ZeroF0; std::uint64_t DefaultF4,ZeroFC; std::uint32_t Zero104;
    std::uint64_t Default108,Default110,Zero118; std::uint32_t Zero120; std::uint64_t Default124,Zero12C; std::uint32_t Zero134;
    std::uint64_t Default138; std::uint16_t Zero140; std::uint8_t Gap142[2]; std::uint64_t Zero144;
    std::uint8_t Gap14c[0x12c]; Vector References; std::uint8_t Gap290[0x10]; void* Effect;
};
#pragma pack(pop)
static_assert(offsetof(TrackPU,First)==0); static_assert(offsetof(TrackPU,Second)==0x18); static_assert(offsetof(TrackPU,Third)==0x30);
static_assert(offsetof(TrackPU,Fourth)==0x48); static_assert(offsetof(TrackPU,Fifth)==0x60); static_assert(offsetof(TrackPU,Sixth)==0x78);
static_assert(offsetof(TrackPU,DefaultE0)==0xe0); static_assert(offsetof(TrackPU,ZeroE8)==0xe8); static_assert(offsetof(TrackPU,ZeroF0)==0xf0);
static_assert(offsetof(TrackPU,DefaultF4)==0xf4); static_assert(offsetof(TrackPU,ZeroFC)==0xfc); static_assert(offsetof(TrackPU,Zero104)==0x104);
static_assert(offsetof(TrackPU,Default108)==0x108); static_assert(offsetof(TrackPU,Default110)==0x110); static_assert(offsetof(TrackPU,Zero118)==0x118);
static_assert(offsetof(TrackPU,Zero120)==0x120); static_assert(offsetof(TrackPU,Default124)==0x124); static_assert(offsetof(TrackPU,Zero12C)==0x12c);
static_assert(offsetof(TrackPU,Zero134)==0x134); static_assert(offsetof(TrackPU,Default138)==0x138); static_assert(offsetof(TrackPU,Zero140)==0x140); static_assert(offsetof(TrackPU,Zero144)==0x144);
static_assert(offsetof(TrackPU,References)==0x278); static_assert(offsetof(TrackPU,Effect)==0x2a0);
struct ObjectPosePU { std::uint8_t Gap00[0x78]; float Position[3],Orientation[3]; };
static_assert(offsetof(ObjectPosePU,Position)==0x78); static_assert(offsetof(ObjectPosePU,Orientation)==0x84);
struct TargetWrapperPU { std::uint8_t Gap00[0x38]; void* Target; }; static_assert(offsetof(TargetWrapperPU,Target)==0x38);
struct PositionWrapperPU { std::uint8_t Gap00[0x28]; float Position[3]; }; static_assert(offsetof(PositionWrapperPU,Position)==0x28);
void Copy_Three_PU(float* out,const float* in) { out[0]=in[0]; out[1]=in[1]; out[2]=in[2]; }
void* Cast_Wrapper_PU(void* wrapper,std::uintptr_t type) {
    if(wrapper && luascript::Is_Kind_Of(static_cast<luascript::LuaVar*>(wrapper),type)) { Add(wrapper); return wrapper; }
    return nullptr;
}
}
namespace leaf {
void* Blend_Animation_PU(void* self,std::uintptr_t unused,const float* root,void* a,float ta,void* b,float tb,float blend) {
    return engine::animation::Evaluate_Blended_Skeleton(self,unused,root,a,ta,b,tb,blend);
}
std::uintptr_t Reset_Camera_Track_PU(void* self) {
    auto* track=static_cast<TrackPU*>(self);
    Free_Vector(track->First); Free_Vector(track->Third); Free_Vector(track->Fourth); Free_Vector(track->Second); Free_Vector(track->Fifth); Free_Vector(track->Sixth);
    auto result=reinterpret_cast<std::uintptr_t>(Release_Reference_Vector_NM(&track->References));
    // CameraShakeEffectClass, constructed by 1407d93a0 in track setup;
    // CameraEffectClass/RefCountClass slot1 1401f92c0 returns uint32.
    if(track->Effect) { result=Slot<std::uint32_t(*)(void*)>(track->Effect,1)(track->Effect); track->Effect=nullptr; }
    track->ZeroE8=0; track->ZeroF0=0; track->ZeroFC=0; track->Zero104=0;
    track->Zero118=0; track->Zero120=0; track->Zero12C=0; track->Zero134=0; track->Zero140=0; track->Zero144=0;
    track->DefaultE0=0x3f800000; track->DefaultF4=0x3f800000; track->Default108=0x3f800000;
    track->Default110=0x3f800000; track->Default124=0x3f800000; track->Default138=0x3f800000;
    return result;
}
REIMPL_REPLACE(0x1404a7a90,leaf::Reset_Camera_Track_PU);
std::uint64_t Resolve_Wrapper_Position_PU(void* wrapper,void* position_raw,void* orientation_raw) {
    auto* position=static_cast<float*>(position_raw); auto* orientation=static_cast<float*>(orientation_raw);
    struct References {void *Target,*Object,*Force,*Point;} held{};
    return engine::lua::With_Cleanup(&held,+[](void* raw) noexcept {
        auto* refs=static_cast<References*>(raw);
        for(auto* value:{refs->Point,refs->Force,refs->Object,refs->Target})if(value)Release(value);
    },[&]()->std::uint64_t {
    auto*& target=held.Target;auto*& object=held.Object;auto*& force=held.Force;auto*& point=held.Point;
    target=Cast_Wrapper_PU(wrapper,0x140a44280);object=Cast_Wrapper_PU(wrapper,0x140a43b18);
    force=Cast_Wrapper_PU(wrapper,0x140a441e0);point=Cast_Wrapper_PU(wrapper,0x140a44290);
    std::uint64_t result=1;
    if(object) {
        auto get=[&] { return reinterpret_cast<ObjectPosePU*>(static_cast<luascript::GameObjectWrapper*>(object)->Object); };
        if(!get()) result=0;
        else { Copy_Three_PU(position,get()->Position); if(orientation) Copy_Three_PU(orientation,get()->Orientation); }
    } else if(target) {
        auto* targetObject=static_cast<TargetWrapperPU*>(target);
        if(!targetObject->Target) result=0;
        else {
            // AITargetLocationClass slots13 Get_Position (140665750/1407254e0) and6
            // Get_Target_Object; signatures declared by game_interfaces.hpp.
            auto* value=static_cast<game::AITargetLocationClass*>(targetObject->Target)->Get_Position(); Copy_Three_PU(position,value);
            if(orientation && reinterpret_cast<ObjectPosePU*>(static_cast<game::AITargetLocationClass*>(targetObject->Target)->Get_Target_Object()))
                Copy_Three_PU(orientation,reinterpret_cast<ObjectPosePU*>(static_cast<game::AITargetLocationClass*>(targetObject->Target)->Get_Target_Object())->Orientation);
        }
    } else if(force) {
        // TaskForceClass slot46 Get_Position: (this,float* out)->float*.
        float temporary[4]; Copy_Three_PU(position,static_cast<game::TaskForceClass*>(force)->Get_Position(temporary));
    } else if(point) Copy_Three_PU(position,static_cast<PositionWrapperPU*>(point)->Position);
    else result=0;
    return result;
    });
}
REIMPL_REPLACE(0x1404990b0,leaf::Resolve_Wrapper_Position_PU);
std::uint32_t Classify_Movement_Collision_PU(void* self,void* other) {
    if(!self) return 0; auto* object=static_cast<Object*>(self); auto* loco=Interface(self,1);
    // LocomotorBehaviorClass slots53/54 bool(this), implementations 14042cc60/cd30;
    // slot63 (14042c9f0/14042c630) -> float*(this,float*,uint8).
    if(!loco || (!Loco_Test(loco,53) && !Loco_Test(loco,54))) return 0;
    auto mode=[] { return *engine::modes::Manager_Field<void*,0x38>(); };
    // GameModeClass slots70 collision system /69 movement coordinator;
    // LandMode implementations return +390/+388; other modes return nullptr.
    auto system=[&](std::size_t slot) { auto* m=mode(); return Slot<void*(*)(void*)>(m,slot)(m); };
    auto* collision=system(70); if(!collision) return 0;
    auto speed=[](Object* o) { return collision::Collision_Type_Speed(o->Type,o); };
    float ownSpeed=speed(object); std::uint8_t flag[8]; flag[0]=0;
    if(Minimum_Collision_Speed_OK(collision,ownSpeed,self,flag)==0.0f) return 2;
    float temporary[8],facing[2],otherFacing[2];
    auto heading=[&](void* l,float* out) {
        auto* angle=Slot<float*(*)(void*,float*,std::uint8_t)>(l,63)(l,temporary,0);
        Degrees_To_Cos_Sin_LB_Entry(angle,out);
        Normalize_Vec2_Fast_Entry(out);
    };
    heading(loco,facing); if(!other) other=(engine::pathfinding::Land_Search::Current ? engine::pathfinding::Query().Object : nullptr); if(!other) return 0;
    auto* otherLoco=Interface(other,1); if(!otherLoco) return 0; heading(otherLoco,otherFacing);
    auto* coordinator=system(69); if(!coordinator) return 0;
    const float dot=facing[0]*otherFacing[0]+facing[1]*otherFacing[1]; auto* otherObject=static_cast<Object*>(other);
    if(dot>0.5f) {
        auto otherSpeed=speed(otherObject);
        auto* movement=gameobject::Locomotor_Formation(coordinator,other);
        if(movement) otherSpeed=::tiny::Get_Float_Field<0x21c>(movement);
        movement=gameobject::Locomotor_Formation(coordinator,self);
        if(movement) ownSpeed=::tiny::Get_Float_Field<0x21c>(movement);
        return otherSpeed>ownSpeed ? 32u : 16u;
    }
    const float ownY=object->Y,ownX=object->X;
    const float length=foundation::Square_Root(facing[0]*facing[0]+facing[1]*facing[1]);
    if(static_cast<double>(length)>0.0) { const float inverse=1.0f/length; facing[0]*=inverse; facing[1]*=inverse; }
    const float projection=(otherObject->X-ownX)*facing[0]+facing[1]*(otherObject->Y-ownY);
    const float height=collision::Collision_Object_Height(other);
    if(height>projection) {
        collision=system(70);
        if(collision) {
            auto* contact=reimpl::original<void*(*)(void*,void*,void*)>(0x140508f00)(collision,self,other);
            // CollisionClass slot9 Get_Type int32 (MovingVsMoving 14001fc30=4),
            // slot11 bool(this): 140680ed0/140684a00 and folded false agree.
            if(!contact || Slot<std::int32_t(*)(void*)>(contact,9)(contact)!=4 || !Slot<bool(*)(void*)>(contact,11)(contact)) return 16;
        }
    }
    return dot>-0.5f ? 8u : 4u;
}
REIMPL_REPLACE(0x140679750,leaf::Classify_Movement_Collision_PU);
}

namespace {
struct TooltipRowPU { void* First; void* Second; void* Third; void* Fourth; float Width,Height; };
static_assert(offsetof(TooltipRowPU,First)==0); static_assert(offsetof(TooltipRowPU,Second)==8); static_assert(offsetof(TooltipRowPU,Third)==0x10); static_assert(offsetof(TooltipRowPU,Fourth)==0x18);
static_assert(offsetof(TooltipRowPU,Width)==0x20); static_assert(offsetof(TooltipRowPU,Height)==0x24);
struct GridPU { std::int32_t X,Y; }; static_assert(sizeof(GridPU)==8); static_assert(offsetof(GridPU,X)==0); static_assert(offsetof(GridPU,Y)==4);
struct TooltipPU { std::int32_t Id; std::uint8_t Gap04[12]; void* First; void* Second; Vector Widgets; Vector Offsets; Vector GridWidgets; Vector Coordinates; Vector Rows; float ColumnWidth; std::uint8_t Gap9c[16]; float Width,Height,CellWidth,CellHeight; };
static_assert(offsetof(TooltipPU,Id)==0); static_assert(offsetof(TooltipPU,First)==0x10); static_assert(offsetof(TooltipPU,Second)==0x18);
static_assert(offsetof(TooltipPU,Widgets)==0x20); static_assert(offsetof(TooltipPU,Offsets)==0x38); static_assert(offsetof(TooltipPU,GridWidgets)==0x50); static_assert(offsetof(TooltipPU,Coordinates)==0x68);
static_assert(offsetof(TooltipPU,Rows)==0x80); static_assert(offsetof(TooltipPU,ColumnWidth)==0x98); static_assert(offsetof(TooltipPU,Width)==0xac); static_assert(offsetof(TooltipPU,Height)==0xb0);
static_assert(offsetof(TooltipPU,CellWidth)==0xb4); static_assert(offsetof(TooltipPU,CellHeight)==0xb8);
struct TooltipModePU { std::uint8_t Gap00[0x18]; void* Objects; }; static_assert(offsetof(TooltipModePU,Objects)==0x18);
// DrawPrimitiveClass slot2 Set_Position(float,float), 14025bab0/268330/26c8c0/26f360;
// slots16/17 Width/Height float(this), 1401cec70/1cec40 and 14025ba30/25b690.
using PositionPU=std::uintptr_t(*)(void*,float,float);
std::uintptr_t Position_PU(void* widget,float x,float y) { return Slot<PositionPU>(widget,2)(widget,x,y); }
float Height_PU(void* widget) { return Slot<float(*)(void*)>(widget,17)(widget); }
}
namespace leaf {
std::uintptr_t Layout_Tooltip_PU(void* self) {
    auto* tooltip=static_cast<TooltipPU*>(self);
    if(tooltip->Id!=0x3fffff) {
        auto* mode=*engine::modes::Manager_Field<TooltipModePU*,0x38>(); void* object=nullptr;
        if(mode) object=::collision::Find_Object_By_Id(mode->Objects,static_cast<std::uint32_t>(tooltip->Id));
        bool clear=true;
        if(object) {
            const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            clear=reimpl::original<std::uint8_t(*)(void*,std::int32_t,void*,std::uint8_t)>(0x14035f470)(*engine::modes::Manager_Field<void*,0x38>(),player,object,0)==1;
        }
        if(clear) return reimpl::original<std::uintptr_t(*)(void*)>(0x1403b1660)(self);
    }
    const auto mouseY=engine::input::Mouse_Position()[1]+32;
    float x=static_cast<float>(engine::input::Mouse_Position()[0]); x/=static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
    float y=static_cast<float>(mouseY)/static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair());
    const auto edge=(0x1.f5c29p-1f); if(x+tooltip->Width>edge) x=edge-tooltip->Width; if(y+tooltip->Height>edge) y=edge-tooltip->Height;
    std::uintptr_t result=0;
    if(tooltip->First) result=Position_PU(tooltip->First,x,y); if(tooltip->Second) result=Position_PU(tooltip->Second,x,y);
    const float gap=(0x1.cac084p-9f); float runningY=y+gap;
    for(std::int32_t i=0;i<tooltip->Widgets.Count;++i) {
        auto* widget=static_cast<void**>(tooltip->Widgets.Data)[i]; Position_PU(widget,x+gap,(y+static_cast<float*>(tooltip->Offsets.Data)[i])+gap);
        widget=static_cast<void**>(tooltip->Widgets.Data)[i]; runningY+=Height_PU(widget);
    }
    for(std::int32_t i=0;i<tooltip->GridWidgets.Count;++i) {
        auto* widget=static_cast<void**>(tooltip->GridWidgets.Data)[i]; auto* coords=static_cast<GridPU*>(tooltip->Coordinates.Data)+i;
        result=Position_PU(widget,static_cast<float>(coords->X)*tooltip->CellWidth+(x+gap),(static_cast<float>(coords->Y)*tooltip->CellHeight+y)+gap);
    }
    for(std::int32_t i=0;i<tooltip->Rows.Count;++i) {
        auto row=[&] { return static_cast<TooltipRowPU**>(tooltip->Rows.Data)[i]; };
        if(row()->First) Position_PU(row()->First,x+gap,runningY);
        auto* r=row(); auto* second=r->Second;
        if(second) { auto position=Slot<PositionPU>(second,2); const auto height=r->Height; const auto h=Height_PU(second); position(second,(x+gap)+tooltip->ColumnWidth,(height-h)/2.0f+runningY); }
        r=row(); auto* third=r->Third;
        if(third) {
            auto position=Slot<PositionPU>(third,2); second=r->Second;
            if(second) {
                const auto height=r->Height; const auto h=Height_PU(third); const auto cy=(height-h)/2.0f+runningY;
                const auto width=Slot<float(*)(void*)>(second,16)(second); position(third,width+((x+gap)+tooltip->ColumnWidth),cy);
            } else {
                const auto h=Height_PU(third); position(third,(x+gap)+tooltip->ColumnWidth,(r->Height-h)/2.0f+runningY);
            }
        }
        r=row(); if(r->Fourth) Position_PU(r->Fourth,((x+gap)+tooltip->ColumnWidth)+r->Width,runningY);
        r=row(); result=reinterpret_cast<std::uintptr_t>(r); runningY+=r->Height;
    }
    return result;
}
REIMPL_REPLACE(0x1403b1b50,leaf::Layout_Tooltip_PU);
}
