#include "game/foundation/memory.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/render/ref_count.hpp"
#include "game/visibility/grid.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/text/mutable_text.hpp"
#include "game/input/keyboard_state.hpp"
#include "game/modes/manager.hpp"
#include "game/text/raster_font.hpp"
#include "game/input/ime_locale.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/hierarchy_model.hpp"
// Indirect-call recovery group pn. Descriptive names are original-name unknown.
#include "game/net/callbacks.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstdarg>
#include <cstring>

namespace {
template<class F> F Import(reimpl::Import va) { return *reimpl::at<F>(va); } template<class F> F Import(std::uintptr_t va) { return *reimpl::at<F>(va); }
template<class F> F Slot(void* object, std::size_t index) { return (*static_cast<F**>(object))[index]; }
// RefCountClass slots 0/1, 1401f92b0/1401f92c0; both take only this,
// return uint32. alRenderable, ModelClass, LineSubClass inherit this interface.
std::uint32_t AddRef(void* object) { return Slot<std::uint32_t(*)(void*)>(object,0)(object); }
std::uint32_t Release(void* object) { return Slot<std::uint32_t(*)(void*)>(object,1)(object); }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// alHModel, RTTI 140818d90. alRenderable parent at b0, children at f0/f8.
struct ChildRecord { std::uint32_t Key; std::uint32_t Padding; void* Object; };
FIELD(ChildRecord,Key,0); FIELD(ChildRecord,Object,8); static_assert(sizeof(ChildRecord)==0x10);
struct HModel { std::uint8_t Pad[0xb0]; void* Parent; std::uint8_t Padb8[0x38]; ChildRecord* First; ChildRecord* Last; };
FIELD(HModel,Parent,0xb0); FIELD(HModel,First,0xf0); FIELD(HModel,Last,0xf8);
// GUIGadgetEditboxClass; wide-text state is a 0x20-byte embedded member.
struct Editbox { std::uint8_t Pad[0x298]; std::uint8_t Text[0x20]; std::uint8_t Pad2b8[0xc]; std::uint32_t Cursor; };
FIELD(Editbox,Text,0x298); FIELD(Editbox,Cursor,0x2c4);
// Glyph cache, 16-byte entries, signed word width and pointer at +8.
struct Glyph { std::int16_t Width; std::uint8_t Pad[6]; void* Pixels; };
FIELD(Glyph,Width,0); FIELD(Glyph,Pixels,8); static_assert(sizeof(Glyph)==16);
struct Font { std::uint8_t Pad[0x20]; HDC DC; std::uint8_t Pad28[0x10]; LONG Width; std::uint8_t Pad3c[0x1c]; Glyph* Glyphs; std::int32_t Count; };
FIELD(Font,DC,0x20); FIELD(Font,Width,0x38); FIELD(Font,Glyphs,0x58); FIELD(Font,Count,0x60);
// Heap-backed small pointer vectors. Signed byte count/capacity are deliberate.
struct SmallVector1 { std::uint64_t* Data; std::uint64_t Inline[1]; std::int8_t Count,Capacity; };
FIELD(SmallVector1,Data,0); FIELD(SmallVector1,Inline,8); FIELD(SmallVector1,Count,0x10); FIELD(SmallVector1,Capacity,0x11);
struct SmallVector4 { std::uint64_t* Data; std::uint64_t Inline[4]; std::int8_t Count,Capacity; };
FIELD(SmallVector4,Data,0); FIELD(SmallVector4,Inline,8); FIELD(SmallVector4,Count,0x28); FIELD(SmallVector4,Capacity,0x29);
HANDLE ProcessHeap() { return GetProcessHeap(); }
void FreeHeap(void* p) { HeapFree(ProcessHeap(),0,p); }
void* AllocHeap(std::int8_t n) { return HeapAlloc(ProcessHeap(),0,static_cast<SIZE_T>(static_cast<std::int64_t>(n)*8)); }
void* ReallocHeap(void* p,std::int8_t n) { return HeapReAlloc(ProcessHeap(),0,p,static_cast<SIZE_T>(static_cast<std::int64_t>(n)*8)); }
// Render attachment used by SetupPhaseManager, Formation, CollisionSystem and
// TacticalMode path display. SceneClass slot 6 = 140267c10(this, ModelClass*);
// ModelClass and LineSubClass primary slot 1 = RefCountClass::Release.
struct Attachment { void* Primitive; void* Scene; void* Model; std::uint64_t Extra; };
FIELD(Attachment,Primitive,0); FIELD(Attachment,Scene,8); FIELD(Attachment,Model,0x10); static_assert(sizeof(Attachment)==0x20);
struct AttachmentRange { Attachment** First; Attachment** Last; };
FIELD(AttachmentRange,First,0); FIELD(AttachmentRange,Last,8);
struct Setup { std::uint8_t Pad[0xb0]; AttachmentRange Attachments; };
FIELD(Setup,Attachments,0xb0);
struct Formation { std::uint8_t Pad[0x1d0]; AttachmentRange FirstAttachments; std::uint8_t Gap[8]; AttachmentRange SecondAttachments; };
FIELD(Formation,FirstAttachments,0x1d0); FIELD(Formation,SecondAttachments,0x1e8);
struct CollisionSystem { std::uint8_t Pad[0xc0]; AttachmentRange Attachments; };
FIELD(CollisionSystem,Attachments,0xc0);
struct PathDisplay { std::uint8_t Pad[0x168]; AttachmentRange Attachments; };
FIELD(PathDisplay,Attachments,0x168);
void DestroyAttachment(Attachment* entry) {
    if(entry->Model && entry->Scene) Slot<std::uintptr_t(*)(void*,void*)>(entry->Scene,6)(entry->Scene,entry->Model);
    void* model=entry->Model;
    if(model) { Release(model); entry->Model=nullptr; model=nullptr; }
    entry->Scene=nullptr;
    void* primitive=entry->Primitive;
    if(primitive) { Release(primitive); entry->Primitive=nullptr; primitive=nullptr; model=entry->Model; }
    if(model) { Release(model); primitive=entry->Primitive; }
    if(primitive) Release(primitive);
    game_stl::Game_Delete(entry,0x20);
}
std::uint64_t Count(const AttachmentRange& r) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(r.Last)-reinterpret_cast<std::intptr_t>(r.First))>>3); }
std::uintptr_t ClearAttachments(AttachmentRange& r,bool conditional) {
    std::uint64_t count=Count(r);
    if(count) {
        std::uint32_t index=0;
        do { if(auto* e=r.First[index]) DestroyAttachment(e); ++index; count=Count(r); } while(index<count);
    }
    if(!conditional || count) r.Last=r.First;
    return count;
}
// GameModeClass and its three mode subclasses: slot 28 is mode enum
// (Land 14018ceb0, Space 14018cec0, Galactic 14017d070), slots 30/72
// are AL predicates (14017dc70/14013b7d0). Abstract slots are purecall.
std::int32_t Mode(void* self) { return Slot<std::int32_t(*)(void*)>(self,28)(self); }
struct ModeState { std::uint8_t Pad[0x14]; float Scale; std::uint8_t Pad18[0x178]; std::int32_t Count; std::uint8_t Pad194[4]; void** Players; };
FIELD(ModeState,Scale,0x14); FIELD(ModeState,Count,0x190); FIELD(ModeState,Players,0x198);
struct PlayerMatch { std::uint32_t Unknown; std::int32_t SpacePlayer,LandPlayer; };
FIELD(PlayerMatch,SpacePlayer,4); FIELD(PlayerMatch,LandPlayer,8);
struct OwnerNode { std::uint8_t Pad[0x18]; void* Owner; };
FIELD(OwnerNode,Owner,0x18);
struct FilterObject { std::uint8_t Pad[0x3a0]; std::uint8_t Flags; };
FIELD(FilterObject,Flags,0x3a0);
struct FilterOwner { std::uint8_t Pad[0x10]; FilterObject* Object; };
FIELD(FilterOwner,Object,0x10);
struct FilterRule { std::uint8_t Pad[0x3c]; std::uint32_t Kind; };
FIELD(FilterRule,Kind,0x3c);
// AIBuildTaskClass: ctor 1406478c0 installs secondary RefCountClass at +30.
struct BuildTask { std::uint8_t Pad[0x30]; void* RefVTable; std::uint8_t Pad38[8]; std::uint8_t Membership[0x18]; };
FIELD(BuildTask,RefVTable,0x30); FIELD(BuildTask,Membership,0x40);
struct TaskOwner { std::uint8_t Pad[0x40]; void* Tasks; };
FIELD(TaskOwner,Tasks,0x40);
// Four LuaVar references and flag, as used by 14056cf40/14056cfb0.
struct LuaTuple { void* Values[4]; std::uint8_t Flag; std::uint8_t Pad[7]; };
FIELD(LuaTuple,Values,0); FIELD(LuaTuple,Flag,0x20); static_assert(sizeof(LuaTuple)==0x28);
// GameObjectClass motion snapshot; Get_Interface(1) is LocomotorBehaviorClass.
struct ObjectState { std::uint8_t Pad[0x50]; std::uint32_t ID; std::uint8_t Pad54[0x24]; std::uint32_t Position[3]; std::uint32_t Angles[3]; std::uint8_t Pad90[0x208]; void* Type; };
FIELD(ObjectState,ID,0x50); FIELD(ObjectState,Position,0x78); FIELD(ObjectState,Angles,0x84); FIELD(ObjectState,Type,0x298);
struct MotionSnapshot { std::uint32_t Position[3],Start[3]; void* Object; std::uint32_t Angles[3],End[3]; float Speed,TurnRate,Radius; std::uint8_t Pad44[4]; std::uint32_t ID; std::uint8_t Pad4c[0x1e]; std::uint8_t Moving; std::uint8_t Pad6b[0xb]; std::uint8_t LandFlag,SpaceFlag; };
FIELD(MotionSnapshot,Position,0); FIELD(MotionSnapshot,Start,0xc); FIELD(MotionSnapshot,Object,0x18); FIELD(MotionSnapshot,Angles,0x20); FIELD(MotionSnapshot,End,0x2c); FIELD(MotionSnapshot,Speed,0x38); FIELD(MotionSnapshot,TurnRate,0x3c); FIELD(MotionSnapshot,Radius,0x40); FIELD(MotionSnapshot,ID,0x48); FIELD(MotionSnapshot,Moving,0x6a); FIELD(MotionSnapshot,LandFlag,0x76); FIELD(MotionSnapshot,SpaceFlag,0x77);
}
namespace leaf {
bool alHModel_Remove_Child_PN(void* self,void* target) {
 return static_cast<engine::graphics::Hierarchy_Model*>(self)->Remove_Child(static_cast<engine::graphics::Renderable*>(target));
}
REIMPL_REPLACE(0x14012d860,leaf::alHModel_Remove_Child_PN);
std::uintptr_t Swap_Referenced_Objects_PN(void* first,void* second) {
    auto** a=static_cast<void**>(first); auto** b=static_cast<void**>(second);
    void* saved=*a; void* current=saved; std::uintptr_t result=0;
    if(saved) { result=AddRef(saved); current=*a; }
    void* other=*b;
    if(current!=other) {
        if(current) { result=Release(current); other=*b; }
        *a=other;
        if(other) result=AddRef(other);
    }
    other=*b;
    if(other!=saved) {
        if(other) result=Release(other);
        *b=saved;
        if(!saved) return result;
        result=AddRef(saved);
    } else if(!saved) return result;
    return Release(saved);
}
REIMPL_REPLACE(0x140175cd0,leaf::Swap_Referenced_Objects_PN);
std::uintptr_t Write_Art_Process_Log_PN(const char* format,...) {
    va_list arguments; va_start(arguments,format);
    char buffer[0x408];
    const auto options=*(&foundation::formatting::Printf_Options());
    foundation::formatting::Narrow(options|1,buffer,0x400,format,nullptr,arguments);
    va_end(arguments);
    auto* initialized=reimpl::at<std::uint8_t>(0x140a78500);
    HANDLE file=Import<decltype(&CreateFileA)>(reimpl::Import::KERNEL32_CreateFileA)(*reimpl::at<const char*>(0x140a13500),GENERIC_WRITE,1,nullptr,*initialized?4:2,0x80,nullptr);
    if(!*initialized) *initialized=1;
    if(file==INVALID_HANDLE_VALUE) return reinterpret_cast<std::uintptr_t>(file);
    DWORD written=0;
    Import<decltype(&SetFilePointer)>(reimpl::Import::KERNEL32_SetFilePointer)(file,0,nullptr,2);
    Import<decltype(&WriteFile)>(reimpl::Import::KERNEL32_WriteFile)(file,buffer,static_cast<DWORD>(std::strlen(buffer)+1),&written,nullptr);
    return static_cast<std::uint32_t>(Import<decltype(&CloseHandle)>(reimpl::Import::KERNEL32_CloseHandle)(file));
}
REIMPL_REPLACE(0x1401bde60,leaf::Write_Art_Process_Log_PN);
std::uintptr_t Update_IME_Status_PN(void* window) {
    return engine::ime::Update_Shared_Status(window);
}
std::uintptr_t Probe_Keyboard_Mapping_PN(std::uint32_t layout) {
    return engine::ime::Probe_Shared_Mapping(layout);
}
std::uint32_t Paste_Clipboard_PN(void* self) {
    leaf::Erase_IME_Selection_AH(self);if(!OpenClipboard(nullptr))return 0;
    struct Clipboard_Guard {bool Active=true;~Clipboard_Guard(){if(Active)CloseClipboard();}} clipboard;
    if(HANDLE memory=GetClipboardData(CF_UNICODETEXT)) {
        if(auto* text=static_cast<const wchar_t*>(GlobalLock(memory))) {
            struct Lock_Guard {HANDLE Memory;~Lock_Guard(){GlobalUnlock(Memory);}} lock{memory};
            auto* box=static_cast<Editbox*>(self);
            if(engine::text::Insert(box->Text,static_cast<std::int32_t>(box->Cursor),text,-1))Update_Hook_Origin_KW(self,static_cast<std::uint32_t>(lstrlenW(text))+box->Cursor,1);
        }
    }
    clipboard.Active=false;return static_cast<std::uint32_t>(CloseClipboard());
}

REIMPL_REPLACE(0x1401f6740,leaf::Paste_Clipboard_PN);
std::uint8_t Translate_Key_PN(std::uint32_t key,std::int32_t state) {
    if(state<0) return 0;
    auto get=GetKeyState;
    auto* keys=engine::input::Keyboard_State();
    if(get(0x10)<0) keys[0x10]=0x80;
    else { const auto caps=get(0x14); keys[0x10]=0; if(caps&1) keys[0x10]=0x80; }
    keys[0x12]=static_cast<BYTE>((static_cast<std::uint16_t>(get(0x12))>>8)&0x80);
    keys[0x11]=static_cast<BYTE>((static_cast<std::uint16_t>(get(0x11))>>8)&0x80);
    const auto scan=MapVirtualKeyA(key&0xff,0);
    WORD translated[8];
    if(ToAscii(key,scan,keys,translated,0)==1) return static_cast<std::uint8_t>(translated[0]);
    return 0;
}
REIMPL_REPLACE(0x14020e030,leaf::Translate_Key_PN);
void* Get_Glyph_PN(void* self,std::uint16_t character,std::int32_t* width) {
 return engine::text::Get_Glyph(self,character,width);
}
REIMPL_REPLACE(0x140270340,leaf::Get_Glyph_PN);
std::uintptr_t Resize_Small_Vector_PN(void* self,std::int8_t capacity) {
    auto* vector=static_cast<SmallVector1*>(self); auto* old=vector->Data;
    std::uintptr_t result=0;
    if(!capacity) {
        if(old) { if(old!=vector->Inline) { result=static_cast<std::uint32_t>(HeapFree(ProcessHeap(),0,old)); vector->Data=vector->Inline; } vector->Count=0; vector->Capacity=1; }
        return result;
    }
    if(old==vector->Inline) {
        vector->Data=static_cast<std::uint64_t*>(AllocHeap(capacity));
        result=reinterpret_cast<std::uintptr_t>(std::memmove(vector->Data,vector->Inline,static_cast<std::size_t>(static_cast<std::int64_t>(vector->Count)*8)));
    } else {
        vector->Data=static_cast<std::uint64_t*>(ReallocHeap(old,capacity));
        result=reinterpret_cast<std::uintptr_t>(vector->Data);
        if(vector->Count>=capacity) vector->Count=capacity;
    }
    vector->Capacity=capacity;
    return result;
}
REIMPL_REPLACE(0x1403a59f0,leaf::Resize_Small_Vector_PN);
std::uintptr_t Append_Small_Vector_PN(void* self,std::uint64_t value) {
    auto* v=static_cast<SmallVector4*>(self); std::int8_t count=v->Count;
    if(count>=v->Capacity) {
        auto* old=v->Data; const auto capacity=static_cast<std::int8_t>(static_cast<std::uint8_t>(v->Capacity)*2);
        if(!capacity) {
            if(old) { if(old!=v->Inline) { FreeHeap(old); v->Data=v->Inline; } v->Count=0; v->Capacity=4; count=0; }
        } else {
            if(old==v->Inline) {
                v->Data=static_cast<std::uint64_t*>(AllocHeap(capacity));
                reimpl::original<void*(*)(void*,const void*,std::size_t)>(0x14076bd80)(v->Data,v->Inline,static_cast<std::size_t>(static_cast<std::int64_t>(v->Count)*8));
                count=v->Count;
            } else {
                v->Data=static_cast<std::uint64_t*>(ReallocHeap(old,capacity));
                count=v->Count<capacity?v->Count:capacity; v->Count=count;
            }
            v->Capacity=capacity;
        }
    }
    auto* result=v->Data;
    result[count]=value;
    v->Count=static_cast<std::int8_t>(static_cast<std::uint8_t>(v->Count)+1);
    return reinterpret_cast<std::uintptr_t>(result);
}
REIMPL_REPLACE(0x14059ee20,leaf::Append_Small_Vector_PN);
std::uintptr_t Clear_Setup_Attachments_Body_PN(void* self) {
    auto& range=static_cast<Setup*>(self)->Attachments;
    std::uint64_t count=Count(range); std::uint32_t index=0; std::size_t position=0;
    while(static_cast<std::int32_t>(index)<static_cast<std::int32_t>(count)) {
        if(auto* entry=range.First[position]) {
            if(entry->Model && entry->Scene) Slot<std::uintptr_t(*)(void*,void*)>(entry->Scene,6)(entry->Scene,entry->Model);
            entry->Scene=nullptr;
            if(entry->Model){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(entry->Model));entry->Model=nullptr;}
            if(entry->Primitive){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(entry->Primitive));entry->Primitive=nullptr;}
            game_stl::Game_Delete(entry,0x20);range.First[position]=nullptr;
        }
        ++index; ++position; count=Count(range);
    }
    if(count) range.Last=range.First;
    return count;
}
std::uintptr_t Clear_Setup_Attachments_PN(void* self){return engine::modes::Clear_Setup_Attachments(self);}
REIMPL_REPLACE(0x1403be390,leaf::Clear_Setup_Attachments_PN);
std::uintptr_t Clear_Formation_Secondary_PN(void* self) { return ClearAttachments(static_cast<Formation*>(self)->SecondAttachments,false); }
REIMPL_REPLACE(0x140410c60,leaf::Clear_Formation_Secondary_PN);
std::uintptr_t Clear_Formation_Primary_PN(void* self) { return ClearAttachments(static_cast<Formation*>(self)->FirstAttachments,true); }
REIMPL_REPLACE(0x140410d80,leaf::Clear_Formation_Primary_PN);
std::uintptr_t Clear_Collision_Attachments_PN(void* self) { return ClearAttachments(static_cast<CollisionSystem*>(self)->Attachments,false); }
REIMPL_REPLACE(0x140506f90,leaf::Clear_Collision_Attachments_PN);
std::uintptr_t Clear_Path_Attachments_PN(void* self) { return ClearAttachments(static_cast<PathDisplay*>(self)->Attachments,false); }
REIMPL_REPLACE(0x1405a17f0,leaf::Clear_Path_Attachments_PN);
float Sort_Three_Collisions_PN(void* first,void* second,void* third) {
    auto** a=static_cast<void**>(first); auto** b=static_cast<void**>(second); auto** c=static_cast<void**>(third);
    // CollisionClass and all derived classes share slot 12 = 1405c7700,
    // float(this). The final getter leaves XMM0 even after pointer swaps.
    auto value=[](void* object) { return Slot<float(*)(void*)>(object,12)(object); };
    void* saved=*a;
    float right=value(*b); float left=value(saved);
    if(left>right) { saved=*a; *a=*b; *b=saved; }
    saved=*b; right=value(*c); left=value(saved);
    if(left>right) {
        void* next=*c; *c=*b; *b=next;
        saved=*a; right=value(next); left=value(saved);
        if(left>right) { saved=*a; *a=*b; *b=saved; }
    }
    return left;
}
REIMPL_REPLACE(0x140503a30,leaf::Sort_Three_Collisions_PN);
void* Create_Build_Task_PN(void* self,void* a,void* b,void* c,std::uint32_t value,std::uint8_t flag) {
    void* allocation=reimpl::call<void*>(0x140769c58,std::size_t{0xe8});
    auto* task=static_cast<BuildTask*>(allocation?Construct_AI_Build_Task_KN(allocation):nullptr);
    Initialize_Build_Task_PF(task,a,b,c,value,flag);
    if(Prepend_Intrusive_Membership_BS(static_cast<TaskOwner*>(self)->Tasks,task?task->Membership:nullptr,1)) {
        // AIBuildTaskClass secondary RefCountClass slot 0 = 1401f92b0.
        AddRef(&task->RefVTable);
    }
    return task;
}
REIMPL_REPLACE(0x140524ee0,leaf::Create_Build_Task_PN);
std::uintptr_t Copy_Lua_Tuples_PN(void*,void* first,void* last,void* destination) {
    auto* source=static_cast<LuaTuple*>(first); auto* end=static_cast<LuaTuple*>(last); auto* out=static_cast<LuaTuple*>(destination);
    while(source!=end) {
        for(std::size_t i=0;i<4;++i) { void* value=source->Values[i]; out->Values[i]=value; if(value) AddRef(value); }
        ++out; out[-1].Flag=source->Flag; ++source;
    }
    return Destroy_Lua_Tuples_PE(out,out);
}
REIMPL_REPLACE(0x140582310,leaf::Copy_Lua_Tuples_PN);
bool Capture_Object_Motion_PN(void* self,void* object,const std::uint32_t* start,const std::uint32_t* end) {
    if(!object) return false;
    auto* state=static_cast<ObjectState*>(object); auto* out=static_cast<MotionSnapshot*>(self);
    out->Object=object;
    for(int i=0;i<3;++i) out->Angles[i]=state->Angles[i];
    for(int i=0;i<3;++i) out->Position[i]=state->Position[i];
    out->ID=state->ID;
    if(!state->Type) return false;
    out->Radius=GameObject_Get_Bounds_Radius_OV(object);
    // GameObjectClass slot 2 = 140395ac0, (this,int)->interface pointer.
    void* locomotor=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,1);
    if(!locomotor) return false;
    // LocomotorBehaviorClass slots 74/75: float(this), 14042c5e0/14042c5c0;
    // Fleet 14035deb0 and JetPack 140640c00/140640bb0 agree on ABI.
    out->Speed=Slot<float(*)(void*)>(locomotor,74)(locomotor);
    out->TurnRate=Slot<float(*)(void*)>(locomotor,75)(locomotor);
    out->Moving=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)))!=0;
    out->LandFlag=Mode(*engine::modes::Manager_Field<void*,0x38>())!=1;
    out->SpaceFlag=Mode(*engine::modes::Manager_Field<void*,0x38>())!=1;
    for(int i=0;i<3;++i) out->Start[i]=start[i];
    for(int i=0;i<3;++i) out->End[i]=end[i];
    return true;
}
REIMPL_REPLACE(0x14059d120,leaf::Capture_Object_Motion_PN);
}

namespace {
struct DynamicArray { void* VTable; void* Data; std::uint32_t Count,Capacity; };
FIELD(DynamicArray,VTable,0); FIELD(DynamicArray,Data,8); FIELD(DynamicArray,Count,0x10); FIELD(DynamicArray,Capacity,0x14); static_assert(sizeof(DynamicArray)==0x18);
struct ListNode { ListNode* Next; ListNode* Prev; void* Value; };
FIELD(ListNode,Next,0); FIELD(ListNode,Prev,8); static_assert(sizeof(ListNode)==0x18);
// PacketHandlerClass ctor, RTTI 140851d40; ThreadClass prefix is 0x28 bytes.
struct PacketHandler {
    std::uint8_t Thread[0x28]; DynamicArray RawCallbacks,RawContexts,PacketCallbacks,PacketContexts;
    ListNode* Head; std::uint64_t Size; std::uint64_t Extra; std::uint16_t Flags; std::uint8_t PadA2[6];
    CRITICAL_SECTION Lock; void* Mutex[2]; void* Current; DynamicArray ConnectCallbacks,ConnectContexts;
};
FIELD(PacketHandler,RawCallbacks,0x28); FIELD(PacketHandler,RawContexts,0x40); FIELD(PacketHandler,PacketCallbacks,0x58); FIELD(PacketHandler,PacketContexts,0x70); FIELD(PacketHandler,Head,0x88); FIELD(PacketHandler,Size,0x90); FIELD(PacketHandler,Extra,0x98); FIELD(PacketHandler,Flags,0xa0); FIELD(PacketHandler,Lock,0xa8); FIELD(PacketHandler,Mutex,0xd0); FIELD(PacketHandler,Current,0xe0); FIELD(PacketHandler,ConnectCallbacks,0xe8); FIELD(PacketHandler,ConnectContexts,0x100);
// ProductionDataPackClass 1408998e0: two dynamic vectors, two build queues,
// and two 0x40-byte hash maps (constructor 140559680).
struct Production { void* VTable; DynamicArray Objects[2]; void* Queues[2]; std::uint8_t MapA[0x40],MapB[0x40]; };
FIELD(Production,Objects,8); FIELD(Production,Queues,0x38); FIELD(Production,MapA,0x48); FIELD(Production,MapB,0x88);
// Camera shake owner: parameters at +2a8 are also a packed 0x1c vector entry.
struct CameraOwner {
    std::uint8_t Pad[0x60]; DynamicArray Samples; std::uint8_t Pad78[0xdc]; std::uint32_t EffectID;
    std::uint8_t Pad158[0x120]; std::uint8_t Tracker[0x28]; void* Effect;
    std::uint32_t SampleID; std::int32_t Duration; float Frequency,AmplitudeY,AmplitudeX,EaseOut,EaseIn;
};
FIELD(CameraOwner,Samples,0x60); FIELD(CameraOwner,EffectID,0x154); FIELD(CameraOwner,Tracker,0x278); FIELD(CameraOwner,Effect,0x2a0); FIELD(CameraOwner,SampleID,0x2a8); FIELD(CameraOwner,Duration,0x2ac); FIELD(CameraOwner,Frequency,0x2b0); FIELD(CameraOwner,AmplitudeY,0x2b4); FIELD(CameraOwner,AmplitudeX,0x2b8); FIELD(CameraOwner,EaseOut,0x2bc); FIELD(CameraOwner,EaseIn,0x2c0);
}
namespace leaf {

std::uintptr_t Apply_Scaled_Player_Effect_PN(void* self,std::int32_t player,void* data,float first,float second,std::uint64_t extra) {
    // Preserve the predicate's residual RAX as well as AL (indirect rule 5).
    std::uintptr_t result=Slot<std::uintptr_t(*)(void*)>(self,72)(self);
    if(!static_cast<std::uint8_t>(result)) return result;
    float scale=(1.0f);
    auto* node=static_cast<OwnerNode*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),self));
    result=reinterpret_cast<std::uintptr_t>(node);
    if(node) {
        void* owner=node->Owner; PlayerMatch* match=nullptr;
        result=static_cast<std::uint32_t>(Mode(self));
        if(result==1) {
            match=static_cast<PlayerMatch*>(Get_Head_If_Count_Entry(owner));
            result=reinterpret_cast<std::uintptr_t>(match);
        } else {
            result=static_cast<std::uint32_t>(Mode(self));
            if(result==2) {
                match=static_cast<PlayerMatch*>(Get_Item_470_If_Count_Positive_Entry(owner));
                result=reinterpret_cast<std::uintptr_t>(match);
            }
        }
        if(match) {
            bool matched=false;
            if(player==match->LandPlayer) { result=static_cast<std::uint32_t>(Mode(self)); matched=result==1; }
            if(!matched && player==match->SpacePlayer) { result=static_cast<std::uint32_t>(Mode(self)); matched=result==2; }
            if(matched) scale=static_cast<ModeState*>(self)->Scale;
        }
    }
    auto* mode=static_cast<ModeState*>(self);
    if(mode->Players && player>=0 && player<mode->Count) {
        void* target=mode->Players[player];
        if(target){engine::visibility::Call_Ordered_Float_Pair(target,data,scale*first,scale*second,extra);return result;} // Callee has no semantic return; callers use only mutations.
    }
    return result;
}
REIMPL_REPLACE(0x14035d080,leaf::Apply_Scaled_Player_Effect_PN);
std::uintptr_t Check_Mode_Filter_PN(void* self,void* rule,void* mode) {
    if(static_cast<FilterOwner*>(self)->Object->Flags&0x80) return 0;
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()==1 || !rule) return 0;
    if(!mode) { mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return 0; }
    // Image-relative table at 14037c348 decoded: 1 true, 2/9/10/11 slot30,
    // 3/6/7/8 mode0, 4 mode2, 5 mode1, 12 global tactical-owner predicate.
    switch(static_cast<FilterRule*>(rule)->Kind) {
        case 1: return 1;
        case 2: case 9: case 10: case 11: return Slot<std::uintptr_t(*)(void*)>(mode,30)(mode);
        case 3: case 6: case 7: case 8: return Mode(mode)==0;
        case 4: return Mode(mode)==2;
        case 5: return Mode(mode)==1;
        case 12: return Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
        default: return 0;
    }
}
REIMPL_REPLACE(0x14037c270,leaf::Check_Mode_Filter_PN);
std::uintptr_t Restart_Camera_Shake_PN(void* self,std::int32_t duration) {
    auto* camera=static_cast<CameraOwner*>(self);
    Release_Reference_Vector_NM(camera->Tracker);
    if(camera->Effect) { Release(camera->Effect); camera->Effect=nullptr; }
    if(camera->Samples.Data) {
        if(camera->Samples.Capacity&0x80000000) FreeHeap(camera->Samples.Data);
        else foundation::Deallocate(camera->Samples.Data);
        camera->Samples.Capacity&=0x80000000; camera->Samples.Data=nullptr; camera->Samples.Count=0;
    }
    camera->Duration=duration;
    Append_Record28_EG(&camera->Samples,&camera->SampleID);
    void* effect=Create_Camera_Effect_KF(0);
    void* current=camera->Effect;
    if(current!=effect) {
        if(current) Release(current);
        camera->Effect=effect; current=effect;
        if(effect) { AddRef(effect); current=camera->Effect; }
    }
    // CameraShakeEffectClass primary slots 0/1 = 1401f92b0/1401f92c0.
    auto result=Set_Camera_Shake_Parameters_NF(self,current,(camera->Frequency / 1000.0f)*static_cast<float>(camera->Duration),camera->AmplitudeX,camera->AmplitudeY,camera->EaseIn,camera->EaseOut);
    if(camera->Effect) result=Create_Camera_Effect_Tracker(camera->Tracker,camera->Effect,camera->EffectID,static_cast<std::uint32_t>(duration));
    return result;
}
REIMPL_REPLACE(0x1404ab780,leaf::Restart_Camera_Shake_PN);
}

namespace {
// GameObjectManagerClass 14029a0c0; 1402af130 allocates TreeCullClass
// arrays at +d0 using 14020e370 (vtable 140852548), 0x38-byte stride.
struct IntrusiveList { std::uint8_t Storage[0x48]; };
struct TreeCull { void* VTable; std::uint8_t Pad[0x30]; };
FIELD(TreeCull,VTable,0); static_assert(sizeof(TreeCull)==0x38); static_assert(sizeof(IntrusiveList)==0x48);
struct ObjectManager { std::uint8_t Pad[0xc8]; IntrusiveList* Players; TreeCull* Culls; std::uint8_t PadD8[0x470]; IntrusiveList* Pending; };
FIELD(ObjectManager,Players,0xc8); FIELD(ObjectManager,Culls,0xd0); FIELD(ObjectManager,Pending,0x548);
struct ManagedObject { std::uint8_t Root[0x18]; std::uint8_t Membership[0x10]; std::uint8_t Cullable[0x10]; std::uint8_t Pad38[0x20]; std::int32_t Owner; };
FIELD(ManagedObject,Membership,0x18); FIELD(ManagedObject,Cullable,0x28); FIELD(ManagedObject,Owner,0x58);
}
namespace leaf {
std::uintptr_t Move_Object_Owner_Lists_PN(void* self,void* object,std::int32_t owner) {
    if(!object) return 0;
    auto* manager=static_cast<ObjectManager*>(self); auto* item=static_cast<ManagedObject*>(object);
    std::int32_t previous=item->Owner; std::uintptr_t result=reinterpret_cast<std::uintptr_t>(manager->Players);
    auto* oldList=manager->Players+previous;
    if(oldList) {
        auto* oldCull=manager->Culls+previous;
        if(oldCull) {
            if(Detach_Intrusive_Membership_BP(oldList,item->Membership)) result=Release(object);
            // TreeCullClass slot 2 = 14020e6d0(this,CullableClass*), residual
            // RAX; slot 1 = 14020e600 with the same two pointer parameters.
            result=Slot<std::uintptr_t(*)(void*,void*)>(oldCull,2)(oldCull,item->Cullable);
            auto* newCull=manager->Culls+owner;
            if(Attach_Intrusive_Membership_BP(manager->Players+owner,item->Membership,1)) result=AddRef(object);
            result=Slot<std::uintptr_t(*)(void*,void*)>(newCull,1)(newCull,item->Cullable);
            previous=item->Owner;
        }
    }
    const auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);
    if(previous>=0) result=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    if(previous>=0 && previous<count) {
        result=reinterpret_cast<std::uintptr_t>(manager->Pending);
        auto* list=manager->Pending+previous;
        if(list) {
            void* removed=Detach_Intrusive_Membership_BP(list,item->Membership);
            result=reinterpret_cast<std::uintptr_t>(removed);
            if(removed) result=Release(object);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1402b3ac0,leaf::Move_Object_Owner_Lists_PN);
}
