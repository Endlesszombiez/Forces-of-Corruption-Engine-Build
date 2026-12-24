#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include <stdexcept>
#include "game/modes/manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
// Recovery group pr. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "leaf_api_pr.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object,std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// RefCountClass slots 0/1: 1401f92b0/1401f92c0, including TextureRectClass+40.
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
template<class T> struct Dynamic { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(Dynamic<void*>,VTable,0); FIELD(Dynamic<void*>,Data,8); FIELD(Dynamic<void*>,Count,0x10); FIELD(Dynamic<void*>,Flags,0x14);
std::int32_t Capacity(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
struct Cookie { std::uint64_t Count; };
Cookie* Header(void* data) { return static_cast<Cookie*>(data)-1; }
std::size_t Array_Bytes(std::uint64_t n,std::size_t stride) {
    const auto max=std::numeric_limits<std::size_t>::max();
    if(n>max/stride) return max;
    auto bytes=n*stride; return bytes>max-8 ? max : bytes+8;
}
HANDLE Heap() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Allocate(std::size_t bytes) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,bytes); }
void* Heap_Reallocate(void* data,std::size_t bytes) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,data,bytes); }
void Heap_Free(void* data) { (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,data); }
// TextureRectClass reference subobject, from constructor 14025ff10.
struct Rectangle { std::uint8_t Unknown[0x40]; void* Reference; };
FIELD(Rectangle,Reference,0x40);
// TargetingHUD's 32-byte record (14003ed90 and assignment 140046bd0).
struct Overlay { void* Target; Rectangle* Drawable; std::uint32_t Countdown,BlinkCountdown; std::uint8_t Blink; std::uint8_t Unknown19[7]; };
FIELD(Overlay,Target,0); FIELD(Overlay,Drawable,8); FIELD(Overlay,Countdown,0x10); FIELD(Overlay,BlinkCountdown,0x14); FIELD(Overlay,Blink,0x18); static_assert(sizeof(Overlay)==0x20);
// BomberStateType, initialization in 140495440; assignment 140492560.
struct BomberState {
    std::uint8_t Enabled,Pending; std::uint8_t Unknown02[2]; std::int32_t Index,Timeout,TargetIndex;
    std::uint8_t Unknown10[0x10]; void* Owner; std::uint8_t Flag; std::uint8_t Unknown29[7];
    Dynamic<void*> Objects,Targets,States;
};
FIELD(BomberState,Enabled,0); FIELD(BomberState,Pending,1); FIELD(BomberState,Index,4); FIELD(BomberState,Timeout,8); FIELD(BomberState,TargetIndex,0xc); FIELD(BomberState,Owner,0x20); FIELD(BomberState,Flag,0x28); FIELD(BomberState,Objects,0x30); FIELD(BomberState,Targets,0x48); FIELD(BomberState,States,0x60); static_assert(sizeof(BomberState)==0x78);
// SetupPhaseManagerClass, destructor 1403bd2f0, RTTI vtables 1408676b0/1408676d0.
struct Setup {
    void* Listener; std::uint8_t Unknown08[8]; void* Reference; std::uint8_t Unknown18[0x20];
    game_stl::WString Name; game_stl::Vector<std::uint8_t> Records;
    std::uint8_t Map[0x40]; game_stl::Vector<void*> Models;
    game_stl::Vector<void*> References; Rectangle* Drawable;
};
FIELD(Setup,Listener,0); FIELD(Setup,Reference,0x10); FIELD(Setup,Name,0x38); FIELD(Setup,Records,0x58); FIELD(Setup,Map,0x70); FIELD(Setup,Models,0xb0); FIELD(Setup,References,0xc8); FIELD(Setup,Drawable,0xe0);

// Cursor manager's 53 records, string at +18 and texture vector at +40.
struct CursorEntry { std::uint8_t Unknown00[8]; game_stl::String Name; std::uint8_t Unknown28[8]; Dynamic<void*> Textures; std::uint8_t Unknown48[8]; };
FIELD(CursorEntry,Name,8); FIELD(CursorEntry,Textures,0x30); static_assert(sizeof(CursorEntry)==0x50);
struct Cursor { std::uint8_t Enabled; std::uint8_t Unknown01[0xf]; CursorEntry Entries[53]; std::uint8_t Unknown10a0[0x10]; void* Drawable; std::uint8_t Unknown10b8[3]; std::uint8_t Active; };
FIELD(Cursor,Enabled,0); FIELD(Cursor,Entries,0x10); FIELD(Cursor,Drawable,0x10b0); FIELD(Cursor,Active,0x10bb);
// alRenderable's shader pairs (+f0) and derived alHModel child pairs use stride 16.
struct ShaderPair { void* Key; void* Value; };
FIELD(ShaderPair,Value,8); static_assert(sizeof(ShaderPair)==16);
struct Renderable { std::uint8_t Unknown00[0xf0]; ShaderPair* Pairs; std::int32_t Count; };
FIELD(Renderable,Pairs,0xf0); FIELD(Renderable,Count,0xf8);
struct TypeInfo { std::uintptr_t Id; TypeInfo* Parent; }; FIELD(TypeInfo,Parent,8);
// alRenderable slot 4: 14013b810; alHModel 14012ef90, alRenderableMesh 14014e0f0.
bool Is_Type(void* object,std::uintptr_t type) {
    auto* info=Slot<TypeInfo*(*)(void*)>(object,4)(object);
    for(;info;info=info->Parent) if(info==(type==0x140a12370?engine::graphics::Hierarchy_Type<TypeInfo>():(type==0x140a12540?engine::graphics::Mesh_Type<TypeInfo>():reimpl::at<TypeInfo>(type)))) return true;
    return false;
}
// alRenderable slot 6 Get_Name: alHModel 14012be30 and mesh 14014c250.
const char* Render_Name(void* object) { return Slot<const char*(*)(void*)>(object,6)(object); }
std::int32_t Compare_Text(const char* a,const char* b) { return foundation::Compare_Case_Insensitive(a,b); }
std::int32_t Child_Count(void* object) { return static_cast<std::int32_t>(engine::graphics::Hierarchy_Count_As<std::int64_t>(object)); }
// Tread owner layout in 140629cc0, parent world transform slot 12 -> 14013f890.
struct Transform { float Rows[3][4]; }; static_assert(sizeof(Transform)==0x30);
struct Treads { std::uint8_t Unknown00[0x58]; void* Left; void* Right; float Radius; };
FIELD(Treads,Left,0x58); FIELD(Treads,Right,0x60); FIELD(Treads,Radius,0x68);
struct TextDefinition { std::uint8_t Unknown00[0xf8]; game_stl::String ModelName,ParameterName; };
FIELD(TextDefinition,ModelName,0xf8); FIELD(TextDefinition,ParameterName,0x118);
struct TextOwner { std::uint8_t Unknown00[0x68]; void* Model; std::uint8_t Unknown70[0x10]; void* Text; void* HeaderText; std::uint8_t Unknown90[0x58]; TextDefinition* Definition; };
FIELD(TextOwner,Model,0x68); FIELD(TextOwner,Text,0x80); FIELD(TextOwner,HeaderText,0x88); FIELD(TextOwner,Definition,0xe8);

// GameObjectClass and GameObjectTypeClass fields in avoidance and faction selection.
struct AvoidType { std::uint8_t Unknown00[0xd3]; std::uint8_t Disabled; std::uint8_t UnknownD4[0x185c]; std::int32_t Faction; };
FIELD(AvoidType,Disabled,0xd3); FIELD(AvoidType,Faction,0x1930);
struct AvoidState { std::uint8_t Unknown00[0xec]; float Speed; }; FIELD(AvoidState,Speed,0xec);
struct Object { std::uint8_t Unknown00[0xa8]; AvoidState* State; std::uint8_t UnknownB0[0x1e8]; AvoidType* Type; };
FIELD(Object,State,0xa8); FIELD(Object,Type,0x298);
struct FactionOwner { std::uint8_t Unknown00[0x2708]; game_stl::String Empire,Rebel,Underworld; };
FIELD(FactionOwner,Empire,0x2708); FIELD(FactionOwner,Rebel,0x2728); FIELD(FactionOwner,Underworld,0x2748);
struct PlayerFaction { std::uint8_t Unknown00[0x68]; void* Faction; }; FIELD(PlayerFaction,Faction,0x68);
struct OwnerRecord { std::uint32_t Unknown; std::int32_t Player; }; FIELD(OwnerRecord,Player,4);
// GUIGadgetListboxClass: TextureRectClass frames (stride90), row rectangle at
// +8, and DrawTextClass cells (ctor 14025be50 via listbox row construction).
struct Frame { std::uint8_t Storage[0x90]; }; static_assert(sizeof(Frame)==0x90);
struct Cell { std::uint8_t Unknown00[0x20]; float Color[4],Highlight[4]; std::uint8_t Unknown40[8]; void* Text; };
FIELD(Cell,Color,0x20); FIELD(Cell,Highlight,0x30); FIELD(Cell,Text,0x48); static_assert(sizeof(Cell)==0x50);
struct Row { std::uint8_t Unknown00[8]; Frame Rectangle; game_stl::Vector<Cell> Cells; };
FIELD(Row,Rectangle,8); FIELD(Row,Cells,0x98);
struct Listbox {
    void* VTable; std::uint8_t Unknown08[0x70]; std::uint8_t Dirty; std::uint8_t Unknown79[0x2f];
    Row** Rows; std::uint8_t UnknownB0[0x10]; std::uint8_t Enabled; std::uint8_t UnknownC1[0x17];
    void* Scrollbar; std::uint8_t UnknownE0[0x10]; game_stl::Vector<Frame> Frames;
    std::uint8_t Unknown108[0x90]; std::int32_t Count;
};
FIELD(Listbox,VTable,0); FIELD(Listbox,Dirty,0x78); FIELD(Listbox,Rows,0xa8); FIELD(Listbox,Enabled,0xc0); FIELD(Listbox,Scrollbar,0xd8); FIELD(Listbox,Frames,0xf0); FIELD(Listbox,Count,0x198);
// Inspection sort records are opaque here: all member operations use the
// recovered move constructor/assignment/destructor for the 1a8-byte record.
struct Inspect { std::uint8_t Storage[0x1a8]; }; static_assert(sizeof(Inspect)==0x1a8);
struct SortRecord { std::uint64_t Object,Keys; }; static_assert(sizeof(SortRecord)==0x10);
struct Partition { SortRecord* First; SortRecord* Last; };
FIELD(Partition,First,0); FIELD(Partition,Last,8);
void Swap(SortRecord* a,SortRecord* b) { const auto x=*a,y=*b; *a=y; *b=x; }
// Targeting HUD and GameObject fields read by 14003f330.
struct OverlayOwner { std::uint8_t Unknown[0x870]; Overlay* Records; std::int32_t Count; std::uint32_t Flags; std::uint8_t Enabled; std::uint8_t Pad[3]; std::uint32_t TargetId; };
FIELD(OverlayOwner,Records,0x870); FIELD(OverlayOwner,Count,0x878); FIELD(OverlayOwner,Flags,0x87c); FIELD(OverlayOwner,Enabled,0x880); FIELD(OverlayOwner,TargetId,0x884);
struct TargetState { std::uint8_t Unknown[0x4d]; std::uint8_t Expired; }; FIELD(TargetState,Expired,0x4d);
struct OverlayTarget { std::uint8_t Unknown[0x20]; TargetState* State; float Health; std::uint8_t Pad2c[0x42]; std::uint8_t Special; std::uint8_t Pad6f[0x2dc]; std::uint8_t Visibility; };
FIELD(OverlayTarget,State,0x20); FIELD(OverlayTarget,Health,0x28); FIELD(OverlayTarget,Special,0x6e); FIELD(OverlayTarget,Visibility,0x34b);
struct OverlayRectangle { std::uint8_t Unknown[0x78]; void* Texture; }; FIELD(OverlayRectangle,Texture,0x78);
struct SceneOwner { std::uint8_t Unknown[0x48]; void* Scene; }; FIELD(SceneOwner,Scene,0x48);
struct Registry { std::uint8_t Unknown[0x20]; SceneOwner* Owner; }; FIELD(Registry,Owner,0x20);
struct Mode { std::uint8_t Unknown[0x18]; Registry* Objects; }; FIELD(Mode,Objects,0x18);
struct SelectionData { std::uint8_t Unknown[0x32]; std::uint8_t Preferred; }; FIELD(SelectionData,Preferred,0x32);
struct SelectionObject { std::uint8_t Unknown[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x15c]; SelectionData* GUI; };
FIELD(SelectionObject,Id,0x50); FIELD(SelectionObject,GUI,0x1b0);
struct SelectionType { std::uint8_t Unknown[0xf8]; game_stl::String Name; }; FIELD(SelectionType,Name,0xf8);
struct IdList { std::uint32_t* Data=nullptr; std::int32_t Count=0; std::uint32_t Flags=0; };
// Inlined DynamicVector<uint32> growth from 14029c0c0. These local vectors
// start with flags zero, so their heap-allocator bit remains zero throughout.
void Append_Id(IdList& v,const std::uint32_t* source) {
    const auto cap=Capacity(v.Flags);
    if(cap<=v.Count) {
        const auto step=cap/10<10 ? 10 : cap/10;
        const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(step));
        if(!next) {
            if(v.Data) { reimpl::call<void>(0x140769c94,v.Data); v.Data=nullptr; v.Flags=0; v.Count=0; }
        } else {
            const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
            auto* data=reimpl::call<std::uint32_t*>(0x140769c9c,n>std::numeric_limits<std::size_t>::max()/4 ? std::numeric_limits<std::size_t>::max() : n*4);
            if(v.Data) {
                const auto limit=next<cap ? next : cap;
                for(std::int32_t i=0;i<limit;++i) data[i]=v.Data[i];
                reimpl::call<void>(0x140769c94,v.Data);
                if(v.Count>=next) v.Count=next;
            } else v.Count=0;
            v.Data=data; v.Flags=static_cast<std::uint32_t>(next)&0x7fffffffu;
        }
    }
    v.Data[v.Count++]=*source;
}
#undef FIELD
} // namespace

namespace leaf {
void Resize_Targeting_Overlays_PR(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* v=static_cast<Dynamic<Overlay>*>(self);
    if(!count) Tidy_Targeting_Reticles_OU(self);
    else {
        auto* old=v->Data; Overlay* data; const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        if(v->Flags&0x80000000u) data=static_cast<Overlay*>(old ? Heap_Reallocate(old,n*0x20) : Heap_Allocate(n*0x20));
        else {
            auto* block=reimpl::call<Cookie*>(0x140769c9c,Array_Bytes(n,0x20)); data=nullptr;
            if(block) { block->Count=n; data=reinterpret_cast<Overlay*>(block+1); for(std::uint64_t i=0;i<n;++i) { auto& x=data[i]; x.Target=nullptr; x.Drawable=nullptr; x.Countdown=0; x.BlinkCountdown=0; x.Blink=0; } }
            if(old) {
                if(copyOld) { auto limit=Capacity(v->Flags); if(count<limit) limit=count; for(std::int32_t i=0;i<limit;++i) Assign_Overlay_Record_OT(data+i,v->Data+i); }
                auto* cookie=Header(v->Data); auto remaining=cookie->Count; auto* end=v->Data+remaining;
                while(remaining) { --end; --remaining; end->Target=nullptr; if(end->Drawable) { Release(&end->Drawable->Reference); end->Drawable=nullptr; } }
                reimpl::call<void>(0x140769ca4,cookie,cookie->Count*0x20+8);
            }
        }
        v->Data=data; v->Flags=(v->Flags&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if(!old) v->Count=0; else if(v->Count>=count) v->Count=count;
    }
    if(setCount) v->Count=Capacity(v->Flags);
}
REIMPL_REPLACE(0x140047e80,leaf::Resize_Targeting_Overlays_PR);

void Resize_Story_Event_Vectors_PR(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* v=static_cast<Dynamic<Dynamic<void*>>*>(self);
    if(!(v->Flags&0x80000000u)){Resize_Nested_Pointer_Vectors_PQ(self,count,setCount,copyOld);return;}
    if(count<0||count>0x3fffffff)throw std::length_error("Invalid story dependency capacity");
    if(!count)Destroy_Nested_String_Vector_OZ(self);
    else{
        auto* old=v->Data;auto bytes=static_cast<std::size_t>(count)*0x18;
        auto* data=static_cast<Dynamic<void*>*>(old?HeapReAlloc(GetProcessHeap(),0,old,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
        v->Data=data;v->Flags=(v->Flags&0x80000000u)|static_cast<std::uint32_t>(count);
        v->Count=old?(std::min)(v->Count,count):0;
    }
    if(setCount)v->Count=Capacity(v->Flags);
}
REIMPL_REPLACE(0x14045e670,leaf::Resize_Story_Event_Vectors_PR);

void Resize_Bomber_States_PR(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* v=static_cast<Dynamic<BomberState>*>(self);
    if(!count) reimpl::original<void(*)(void*)>(0x1404928b0)(self);
    else {
        auto* old=v->Data; BomberState* data; const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        if(v->Flags&0x80000000u) data=static_cast<BomberState*>(old ? Heap_Reallocate(old,n*0x78) : Heap_Allocate(n*0x78));
        else {
            auto* block=reimpl::call<Cookie*>(0x140769c9c,Array_Bytes(n,0x78)); data=nullptr;
            if(block) { block->Count=n; data=reinterpret_cast<BomberState*>(block+1); for(std::uint64_t i=0;i<n;++i) {
                Initialize_Bomber_State_PF(data+i);
            } }
            if(old) {
                if(copyOld) { auto limit=Capacity(v->Flags); if(count<limit) limit=count; for(std::int32_t i=0;i<limit;++i) reimpl::original<void*(*)(void*,void*)>(0x140492560)(data+i,v->Data+i); }
                if(v->Data) Delete_Bomber_States_PO(v->Data,3);
            }
        }
        v->Data=data; v->Flags=(v->Flags&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
        if(!old) v->Count=0; else if(v->Count>=count) v->Count=count;
    }
    if(setCount) v->Count=Capacity(v->Flags);
}
REIMPL_REPLACE(0x140495440,leaf::Resize_Bomber_States_PR);

void* SetupPhaseManagerClass_Delete_PR(void* self,std::uint32_t flags) {
    return engine::modes::Delete_Setup_Phase(self,flags);
}
REIMPL_REPLACE(0x1403bd2f0,leaf::SetupPhaseManagerClass_Delete_PR);

void Destroy_Cursor_Manager_PR(void* self) {
    engine::input::Destroy_Cursor_Manager(self);
}
REIMPL_REPLACE(0x140262310,leaf::Destroy_Cursor_Manager_PR);

void Find_Tread_Shaders_PR(void* self,void* model) {
    auto* tread=static_cast<Treads*>(self); tread->Left=nullptr; tread->Right=nullptr;
    if(!model || !Is_Type(model,0x140a12370)) return;
    // alHModel/alRenderable slot 12, 14013f890: pointer to 3x4 world transform.
    auto* transform=Slot<const Transform*(*)(void*)>(model,12)(model);
    const float x=transform->Rows[0][3],y=transform->Rows[1][3],z=transform->Rows[2][3];
    for(std::int32_t i=0;i<Child_Count(model);++i) {
        void* child=Pair16_Value_At(model,i);
        if(child && Is_Type(child,0x140a12540)) {
            auto* mesh=static_cast<Renderable*>(child);
            if(!mesh->Pairs || mesh->Count<1 || !mesh->Pairs[0].Value)continue;
            if(!Compare_Text(Render_Name(child),"Tread_L")) {
                Clone_Material_Shader_OY(child,0); tread->Left=static_cast<Renderable*>(child)->Pairs[0].Value;
                float position[8]; // +20 to next local at +40, original frame.
                Update_Renderable_Bounds_OW(child,position);
                const float dx=position[0]-x,dy=position[1]-y,dz=position[2]-z;
                tread->Radius=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
            }
            if(!Compare_Text(Render_Name(child),"Tread_R")) { Clone_Material_Shader_OY(child,0); tread->Right=static_cast<Renderable*>(child)->Pairs[0].Value; }
        }
    }
}
REIMPL_REPLACE(0x140629cc0,leaf::Find_Tread_Shaders_PR);

void Bind_Model_Text_PR(void* self) {
    auto* owner=static_cast<TextOwner*>(self);
    if(!owner->Definition || !owner->Text || !owner->Model || !game::Get_Hierarchy_Model(owner->Model)) return;
    void* model=game::Get_Hierarchy_Model(owner->Model);
    for(std::int32_t i=0;i<Child_Count(model);++i) {
        void* child=Pair16_Value_At(model,i); if(!child || !Is_Type(child,0x140a12540)) continue;
        auto* mesh=static_cast<Renderable*>(child);
        for(std::int32_t j=0;j<mesh->Count;++j) {
            const bool text=Compare_Text(Render_Name(child),reimpl::at<const char>(0x1408a68e0))==0;
            bool header=false;
            if(!text) header=Compare_Text(Render_Name(child),reimpl::at<const char>(0x1408a68e8))==0;
            if(!text && !header) continue;
            void* shader=mesh->Pairs[j].Value;
            if(!shader || Compare_Text(Render_Name(shader),owner->Definition->ModelName.c_str())) continue;
            Clone_Material_Shader_OY(child,j); shader=mesh->Pairs[j].Value;
            // alShaderInstance/alD3dEffectInstance slots 17 Find_Parameter (1401b5640/14018b7d0),
            // 15 Parameter_Type (14018cea0/14018b730), 23 Set_Texture (1401b5710/14018b9c0).
            const auto index=Slot<std::int32_t(*)(void*,const char*)>(shader,17)(shader,owner->Definition->ParameterName.c_str());
            if(index!=-1 && Slot<std::int32_t(*)(void*,std::int32_t)>(shader,15)(shader,index)==6)
                Slot<std::uintptr_t(*)(void*,std::int32_t,void*)>(shader,23)(shader,index,text ? owner->Text : owner->HeaderText);
        }
    }
}
REIMPL_REPLACE(0x1405dacc0,leaf::Bind_Model_Text_PR);

float* Compute_Avoidance_PR(float* output,void* object,const float* direction,void* other,float scale) {
    auto* obj=static_cast<Object*>(object);
    if(!obj || !other || obj->Type->Disabled) { output[0]=0.0f; output[1]=0.0f; output[2]=0.0f; return output; }
    float x=0.0f,y=0.0f,z=0.0f;
    auto* root=static_cast<IRootClass*>(other);
    void* locomotor=root->Get_Interface(1);
    // LocomotorBehaviorClass/common and all derived slot 70: bool(self),
    // 14013b7d0 false; LandTeamContainerLocomotorBehaviorClass 14017dc70 true.
    const bool team=locomotor && Slot<bool(*)(void*)>(locomotor,70)(locomotor);
    float buffer[4]; // original rsp+30 .. rsp+40, next local is saved xmm10.
    if(!team || !root->Get_Interface(0x16)) {
        auto* value=Compute_Avoidance_Side_PK(buffer,object,other,direction,scale); x=value[0]; y=value[1]; z=value[2];
    } else {
        void* members=root->Get_Interface(0x16);
        const auto count=members ? collision::Interface_Member_Count(members) : 0;
        if(!members || !count) { output[0]=0.0f; output[1]=0.0f; output[2]=0.0f; return output; }
        for(std::uint32_t i=0;i<static_cast<std::uint32_t>(count);++i) {
            void* member=collision::Interface_Member_At(members,static_cast<std::int32_t>(i));
            if(member && member!=object) { auto* value=Compute_Avoidance_Side_PK(buffer,object,member,direction,scale); x=x+value[0]; y=y+value[1]; z=z+value[2]; }
        }
    }
    auto* state=obj->State;
    if(state) {
        const float speed=collision::Collision_Type_Speed(obj->Type,object);
        const float ratio=state->Speed/speed;
        // COMISS followed by MINSS: unordered ratio survives as NaN.
        const float factor=0.0f>ratio ? 0.0f : (1.0f<ratio ? 1.0f : ratio);
        z=z*factor; y=y*factor; x=x*factor;
    }
    output[0]=x; output[1]=y; output[2]=z; return output;
}
REIMPL_REPLACE(0x1405c6d40,leaf::Compute_Avoidance_PR);

std::int32_t Select_Object_Faction_PR(void* self,void* object) {
    Dynamic<Object*> objects; engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers); objects.Data=nullptr; objects.Count=0; objects.Flags=0;
    Append_Contained_Objects_CF(object,&objects,0);
    std::int32_t faction=-1;
    for(std::int32_t i=0;i<objects.Count;++i) if(objects.Data[i] && objects.Data[i]->Type && objects.Data[i]->Type->Faction!=-1) { faction=objects.Data[i]->Type->Faction; break; }
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    if(objects.Data) { if(objects.Flags&0x80000000u) Heap_Free(objects.Data); else reimpl::call<void>(0x140769c94,objects.Data); }
    if(faction!=-1) return faction;
    void* behavior=static_cast<IRootClass*>(object)->Get_Interface(4);
    auto* record=static_cast<OwnerRecord*>(Get_Cached_Owner_Value_KR(object));
    auto* player=::players::Native_Index_Lookup<PlayerFaction*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),record->Player);
    void* type=player->Faction;
    if(behavior && static_cast<std::uint8_t>(Selection_Matches_Masks_OW(behavior,object))) return 5;
    auto* owner=static_cast<FactionOwner*>(self);
    void* table=(&engine::factions::Primary());
    if(type==Find_Named_Element_Entry(table,&owner->Empire)) return 0;
    if(type==Find_Named_Element_Entry(table,&owner->Rebel)) return 1;
    if(type==Find_Named_Element_Entry(table,&owner->Underworld)) return 3;
    game_stl::String pirate{}; pirate.Size=6; pirate.Capacity=15;
    std::memcpy(pirate.Buffer,"Pirate",6); pirate.Buffer[6]=0;
    const bool match=type==Find_Named_Element_Entry(table,&pirate); game_stl::Tidy(&pirate); return match ? 2 : 4;
}
REIMPL_REPLACE(0x1403d18f0,leaf::Select_Object_Faction_PR);

std::uintptr_t GUIGadgetListboxClass_Reset_Colors_PR(void* self) {
    auto* list=static_cast<Listbox*>(self);
    if(list->Scrollbar) {
        // GUIGadgetVScrollbarClass slot 11, 1401eca40: refresh(self).
        Slot<std::uintptr_t(*)(void*)>(list->Scrollbar,11)(list->Scrollbar); Refresh_Listbox_Scrollbar_OU(self);
    }
    float color[4];
    for(std::int32_t i=0;i<static_cast<std::int32_t>(list->Frames.Last-list->Frames.First);++i) {
        auto* frame=list->Frames.First+i; auto fn=Slot<std::uintptr_t(*)(void*,const float*)>(frame,5);
        Float4_Set_One(color); fn(frame,color);
    }
    for(std::int32_t row=0;row<list->Count;++row) {
        auto* rectangle=&list->Rows[row]->Rectangle; auto fn=Slot<std::uintptr_t(*)(void*,const float*)>(rectangle,5);
        Float4_Set_One(color); fn(rectangle,color);
        // TextureRectClass slot 5 -> 14026f7d0 (self, const float4*).
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Rows[row]->Cells.Last-list->Rows[row]->Cells.First);++i) {
            auto& cell=list->Rows[row]->Cells.First[i];
            // DrawTextClass/TeletypeTextClass slot 24: 14025be40/140278e10.
            Slot<std::uintptr_t(*)(void*,const float*)>(cell.Text,24)(cell.Text,cell.Color);
        }
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(list->Rows[row]->Cells.Last-list->Rows[row]->Cells.First);++i) {
            auto& cell=list->Rows[row]->Cells.First[i];
            // DrawTextClass/TeletypeTextClass slot 25: 14025bb60/140278ad0.
            Slot<std::uintptr_t(*)(void*,const float*)>(cell.Text,25)(cell.Text,cell.Highlight);
        }
    }
    // GUIGadgetListboxClass slot 10 -> 1401d1790, (self, uint8 enabled).
    const auto result=Slot<std::uintptr_t(*)(void*,std::uint8_t)>(self,10)(self,list->Enabled); list->Dirty=1; return result;
}
REIMPL_REPLACE(0x1401ce400,leaf::GUIGadgetListboxClass_Reset_Colors_PR);

void* Insertion_Sort_Inspection_PR(void* begin,void* end,std::uintptr_t(*compare)(const void*,const void*)) {
    auto* first=static_cast<Inspect*>(begin); auto* last=static_cast<Inspect*>(end);
    if(first==last) return end;
    alignas(8) std::uint8_t temporary[0x1b8]; // original rsp+30 .. rsp+1e8.
    auto* previous=first;
    for(auto* current=first+1;current!=last;++current,++previous) {
        Move_Inspection_Record_OK(temporary,current); auto* hole=current;
        if(static_cast<std::uint8_t>(compare(temporary,first))) { Move_Sort_Records_Backward_NI(first,current,previous+2); hole=first; }
        else if(static_cast<std::uint8_t>(compare(temporary,previous))) {
            auto* source=previous;
            do {
                // The inline move assignment in 14010cc20..14010cf23 is the same
                // member operation recovered at 14010f070 (TextureClass slots 0/1).
                Move_Inspect_Record_OW(hole,source); hole=source; --source;
            } while(static_cast<std::uint8_t>(compare(temporary,source)));
        }
        Move_Inspect_Record_OW(hole,temporary); Destroy_Inspection_Record_OK(temporary);
    }
    return end;
}
REIMPL_REPLACE(0x14010cb60,leaf::Insertion_Sort_Inspection_PR);

void* Partition_Records16_PR(void* output,void* begin,void* end,std::uintptr_t(*compare)(const void*,const void*)) {
    auto* first=static_cast<SortRecord*>(begin); auto* last=static_cast<SortRecord*>(end);
    auto* pivot=first+(last-first)/2;
    auto distance=last-first-1;
    SortRecord* low; SortRecord* high;
    if(distance>40) {
        const auto step=(distance+1)>>3;
        Sort_Three_Records_OU(first,first+step,first+step*2,compare);
        Sort_Three_Records_OU(pivot-step,pivot,pivot+step,compare);
        Sort_Three_Records_OU(last-step*2-1,last-step-1,last-1,compare);
        low=first+step; high=last-step-1;
    } else { low=first; high=last-1; }
    Sort_Three_Records_OU(low,pivot,high,compare);
    auto* equalFirst=pivot; auto* equalLast=pivot+1;
    const auto less=[compare](const SortRecord* a,const SortRecord* b) { return static_cast<std::uint8_t>(compare(a,b))!=0; };
    while(first<equalFirst && !less(equalFirst-1,equalFirst) && !less(equalFirst,equalFirst-1)) --equalFirst;
    while(equalLast<last && !less(equalLast,equalFirst) && !less(equalFirst,equalLast)) ++equalLast;
    auto* scanRight=equalLast; auto* scanLeft=equalFirst;
    for(;;) {
        while(scanRight<last) {
            if(less(equalFirst,scanRight)) { ++scanRight; continue; }
            if(less(scanRight,equalFirst)) break;
            if(equalLast!=scanRight) Swap(equalLast,scanRight);
            ++equalLast; ++scanRight;
        }
        while(first<scanLeft) {
            auto* candidate=scanLeft-1;
            if(less(candidate,equalFirst)) { --scanLeft; continue; }
            if(less(equalFirst,candidate)) break;
            --equalFirst; if(equalFirst!=candidate) Swap(equalFirst,candidate); --scanLeft;
        }
        if(scanLeft==first) {
            if(scanRight==last) break;
            if(equalLast!=scanRight) Swap(equalFirst,equalLast);
            Swap(equalFirst,scanRight); ++equalLast; ++equalFirst; ++scanRight;
        } else {
            --scanLeft;
            if(scanRight==last) {
                --equalFirst; if(scanLeft!=equalFirst) Swap(scanLeft,equalFirst);
                --equalLast; Swap(equalFirst,equalLast);
            } else { Swap(scanRight,scanLeft); ++scanRight; }
        }
    }
    auto* result=static_cast<Partition*>(output); result->First=equalFirst; result->Last=equalLast; return output;
}
REIMPL_REPLACE(0x1402d8e10,leaf::Partition_Records16_PR);

void Update_Targeting_Overlays_PR(void* self,const float* point) {
    auto* owner=static_cast<OverlayOwner*>(self);
    if(!owner->Enabled) return;
    auto* target=static_cast<OverlayTarget*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode*,0x38>())->Objects,owner->TargetId));
    if(!target || (target->Visibility!=0xff && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<Mode*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>()),target,0))) { Clear_Targeting_Reticles_PA(self); return; }
    void* selected=Hit_Test_Reticle_PO(self,point);
    const auto count=owner->Count; std::int32_t remove=-1;
    for(std::int32_t i=0;i<count;++i) {
        auto* record=owner->Records+i; if(!record) continue;
        if(static_cast<std::int32_t>(record->Countdown)>0) {
            --record->Countdown;
            if(static_cast<std::int32_t>(record->Countdown)<1) { record->Countdown=0; record->BlinkCountdown=0; record->Blink=0; }
            else if(static_cast<std::int32_t>(record->BlinkCountdown)>0 && static_cast<std::int32_t>(--record->BlinkCountdown)<1) { record->Blink^=1; record->BlinkCountdown=3; }
        }
        float width=*engine::config::Game_Constants_Field<float,0x6f8>(),height=(width*4.0f)/3.0f;
        if(record->Blink==1) { width=width*0.5f; height=height*0.5f; }
        float position[2]; // original home slots +130 .. +138.
        Project_Bone_Marker_CQ(record->Target,position);
        // TextureRectClass slots 2/4/5, 14026f360/14026f820/14026f7d0.
        Slot<std::uintptr_t(*)(void*,float,float)>(record->Drawable,2)(record->Drawable,position[0]-width/2.0f,position[1]-height/2.0f);
        void* texture=Select_Status_Image_LH(self,target,record->Target,selected,record);
        if(texture) {
            Slot<std::uintptr_t(*)(void*,float,float)>(record->Drawable,4)(record->Drawable,width,height);
            auto* rect=reinterpret_cast<OverlayRectangle*>(record->Drawable);
            if(rect->Texture!=texture) { if(rect->Texture) Release(rect->Texture); rect->Texture=texture; Slot<std::uint32_t(*)(void*)>(texture,0)(texture); }
            auto* object=static_cast<OverlayTarget*>(record->Target);
            const float* color;
            if(!object) color=engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Health_Unavailable);
            else if(object->Special==1) color=engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Health_Disabled);
            else {
                const float health=Clamp_Field_28_By_Value(object);
                color=engine::graphics::Health_Color_For_Factor(health);
            }
            float copied[6]; // +38 to saved xmm14 at +50.
            Copy_Float4(copied,color); Slot<std::uintptr_t(*)(void*,const float*)>(record->Drawable,5)(record->Drawable,copied);

        }
        auto* object=static_cast<OverlayTarget*>(record->Target);
        if(object->State && object->State->Expired==1 && object->Health<=0.0f) remove=i;
    }
    if(remove<0) return;
    Remove_From_Six_Render_Lists_CE((*engine::modes::Manager_Field<Mode*,0x38>())->Objects->Owner->Scene,owner->Records[remove].Drawable);
    auto* records=owner->Records;
    if(records[remove].Drawable) { Release(&records[remove].Drawable->Reference); records[remove].Drawable=nullptr; }
    if(remove<owner->Count) {
        const auto remaining=owner->Count-remove-1;
        if(remaining) {
            if(owner->Flags&0x80000000u) reimpl::call<void*>(0x14076bd80,owner->Records+remove,owner->Records+remove+1,static_cast<std::size_t>(remaining)*0x20);
            else for(std::int32_t i=0;i<remaining;++i) Assign_Overlay_Record_OT(owner->Records+remove+i,owner->Records+remove+i+1);
        }
        --owner->Count;
    }
    if(owner->Count<1) Clear_Targeting_Reticles_PA(self);
}
REIMPL_REPLACE(0x14003f330,leaf::Update_Targeting_Overlays_PR);

std::uint32_t Select_Preferred_Object_PR(void* registry,void* values,void* preferredType) {
    auto* ids=static_cast<Dynamic<std::uint32_t>*>(values); IdList ordinary,fallback;
    std::uint32_t result=0x3fffff;
    for(std::int32_t i=0;i<ids->Count;++i) {
        auto* object=static_cast<SelectionObject*>(collision::Find_Object_By_Id(registry,ids->Data[i]));
        if(!object) continue;
        if((object->GUI && object->GUI->Preferred) || (preferredType && GameObject_Get_Effective_Type_OV(object)==preferredType)) { result=object->Id; goto cleanup; }
        const bool special=::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object));
        IdList& list=(!special && !Find_Space_Or_Ground_Descendant_CQ(object)) ? ordinary : fallback;
        const auto* source=ids->Data+i; Append_Id(list,source);
    }
    {
        auto names=*engine::config::Game_Constants_Field<std::uint64_t,0x11a00>();
        for(auto* list:{&ordinary,&fallback}) {
            for(std::int32_t name=0;name<static_cast<std::int32_t>(names);++name) {
                for(std::int32_t i=0;i<list->Count;++i) {
                    void* object=collision::Find_Object_By_Id(registry,list->Data[i]);
                    if(object) {
                        auto* type=static_cast<SelectionType*>(GameObject_Get_Effective_Type_OV(object));
                        if(!Compare_Text(type->Name.c_str(),(*engine::config::Game_Constants_Field<game_stl::String*,0x119f8>())[name].c_str())) { result=list->Data[i]; goto cleanup; }
                    }
                    names=*engine::config::Game_Constants_Field<std::uint64_t,0x11a00>();
                }
            }
        }
    }
    if(ordinary.Count) result=ordinary.Data[0]; else if(fallback.Count) result=fallback.Data[0];
cleanup:
    if(ordinary.Data) reimpl::call<void>(0x140769c94,ordinary.Data);
    if(fallback.Data) reimpl::call<void>(0x140769c94,fallback.Data);
    return result;
}
REIMPL_REPLACE(0x14029c0c0,leaf::Select_Preferred_Object_PR);

void Configure_Paired_Components_PR(void*,void* first,void* second,std::int32_t firstIndex,std::int32_t secondIndex,void* firstName,void* secondName) {
    float firstColor[4],secondColor[4];
    void* players=::players::Primary_Field<void>();
    auto* player=static_cast<PlayerFaction*>(Current_Pointer(players));
    Copy_Float4(firstColor,static_cast<const float*>(Select_Field_By_Current(player->Faction,0)));
    player=static_cast<PlayerFaction*>(First_Player_With_Flag_OS(Current_Pointer(players)));
    Copy_Float4(secondColor,static_cast<const float*>(Select_Field_By_Current(player->Faction,0)));
    const auto configure=[](void* component,std::int32_t index,game_stl::String* name,const float* color) {
        // BaseComponentClass/ButtonClass/TextButtonClass: slots 22 (140351050),
        // 20 (140352d80), 8 (140353340), 85 (14034c300), 87 (14034bdc0),
        // 72 (140353300), 3 (140351140). Base stubs preserve these arguments.
        auto setImage=Slot<std::uintptr_t(*)(void*,const char*)>(component,22);
        const char* image=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(component,index);
        setImage(component,image);
        Slot<std::uintptr_t(*)(void*,const char*,std::uintptr_t)>(component,20)(component,name->c_str(),0);
        auto setScale=Slot<std::uintptr_t(*)(void*,float)>(component,8);
        const float* scale=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(component)); setScale(component,*scale);
        float size[2],otherSize[2]; // each occupies an 8-byte original home slot.
        Slot<float*(*)(void*,float*)>(component,85)(component,size);
        Slot<float*(*)(void*,float*)>(component,87)(component,otherSize);
        const float difference=otherSize[1]-size[1];
        const float* spacing=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(component));
        float offset[2]={0.0f,difference/-2.0f+static_cast<float>(index)* *spacing};
        Slot<std::uintptr_t(*)(void*,const float*)>(component,72)(component,offset);
        Slot<std::uintptr_t(*)(void*,const float*)>(component,3)(component,color);
    };
    configure(first,firstIndex,static_cast<game_stl::String*>(firstName),firstColor);
    configure(second,secondIndex,static_cast<game_stl::String*>(secondName),secondColor);

    game_stl::Tidy(static_cast<game_stl::String*>(firstName)); game_stl::Tidy(static_cast<game_stl::String*>(secondName));
}
REIMPL_REPLACE(0x1403dec00,leaf::Configure_Paired_Components_PR);
} // namespace leaf
