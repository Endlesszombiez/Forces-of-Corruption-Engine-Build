#include "game/ai/galactic_evaluators.hpp"
#include "game/ai/free_store.hpp"
#include "game/ui/notifications.hpp"
#include "game/ui/retry_callbacks.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <windows.h>
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Recovery group oe. Original names are unknown except where RTTI identifies a class.
#include "core/hook.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/io/file_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
// Each layout follows the field accesses in the corresponding assigned routine.
struct DynamicArray { void* VTable; void* Data; std::int32_t Count; std::uint32_t CapacityAndHeap; };
static_assert(offsetof(DynamicArray, Data)==8);
static_assert(offsetof(DynamicArray, Count)==0x10);
static_assert(offsetof(DynamicArray, CapacityAndHeap)==0x14);
struct Record16 { std::uint64_t Words[2]; };
static_assert(sizeof(Record16)==0x10);
struct DrawRecord { void* Text; std::uint8_t Unknown08[0x10]; void* Texture; std::uint8_t Unknown20[0x20]; };
static_assert(sizeof(DrawRecord)==0x40);
static_assert(offsetof(DrawRecord, Text)==0);
static_assert(offsetof(DrawRecord, Texture)==0x18);
struct DrawQueue { std::uint8_t Unknown00[0x38]; DrawRecord* Records; std::int32_t Count; };
static_assert(offsetof(DrawQueue, Records)==0x38);
static_assert(offsetof(DrawQueue, Count)==0x40);
struct Matrix34 { std::uint32_t Words[12]; };
static_assert(sizeof(Matrix34)==0x30);
// alParticleGroup: parent alRenderable at +0x1f0, cached transform +0x22c.
struct ParticleGroup { std::uint8_t Unknown00[0x1f0]; void* Parent; std::uint8_t Unknown1f8[0x18]; std::uint32_t Position[3]; std::uint8_t Unknown21c[0x10]; Matrix34 Transform; };
static_assert(offsetof(ParticleGroup, Parent)==0x1f0);
static_assert(offsetof(ParticleGroup, Position)==0x210);
static_assert(offsetof(ParticleGroup, Transform)==0x22c);
// alD3dEffect::EffectTex: alTexture smart pointer and game string, stride 0x38.
struct EffectTex { void* Texture; game_stl::String Name; std::uint8_t Unknown28[0x10]; };
static_assert(offsetof(EffectTex, Texture)==0);
static_assert(offsetof(EffectTex, Name)==8);
static_assert(sizeof(EffectTex)==0x38);
struct FileNode { FileNode* Next; std::uint8_t Unknown08[0x28]; FileClass File; };
static_assert(offsetof(FileNode, Next)==0);
static_assert(offsetof(FileNode, File)==0x30);
struct Stream { std::uint8_t Unknown00[8]; void* Handle; std::uint8_t Unknown10[0x20]; };
static_assert(sizeof(Stream)==0x30);
static_assert(offsetof(Stream, Handle)==8);
struct StreamNode { StreamNode* Next; StreamNode* Prev; Stream* Value; };
static_assert(sizeof(StreamNode)==0x18);
static_assert(offsetof(StreamNode, Next)==0);
static_assert(offsetof(StreamNode, Prev)==8);
static_assert(offsetof(StreamNode, Value)==0x10);
struct StreamOwner { void* Driver; std::uint8_t Enabled; std::uint8_t Unknown09[0xf]; StreamNode* Head; std::uint64_t Size; std::int32_t Count; };
static_assert(offsetof(StreamOwner, Driver)==0);
static_assert(offsetof(StreamOwner, Enabled)==8);
static_assert(offsetof(StreamOwner, Head)==0x18);
static_assert(offsetof(StreamOwner, Size)==0x20);
static_assert(offsetof(StreamOwner, Count)==0x28);
struct ScriptRecord { std::uint64_t Key; void* Value; game_stl::String Name; std::uint32_t Index; std::uint8_t Flag; std::uint8_t Unknown35[3]; void* Callback; };
static_assert(sizeof(ScriptRecord)==0x40);
static_assert(offsetof(ScriptRecord, Key)==0);
static_assert(offsetof(ScriptRecord, Value)==8);
static_assert(offsetof(ScriptRecord, Name)==0x10);
static_assert(offsetof(ScriptRecord, Index)==0x30);
static_assert(offsetof(ScriptRecord, Flag)==0x34);
static_assert(offsetof(ScriptRecord, Callback)==0x38);
struct CameraSettings { std::uint32_t Value00; std::uint8_t Unknown04[0x18]; std::uint32_t Value1c; std::uint8_t Unknown20[0xc]; float Zoom; std::uint8_t Unknown30[0x10]; float Distance; };
static_assert(offsetof(CameraSettings, Value00)==0);
static_assert(offsetof(CameraSettings, Value1c)==0x1c);
static_assert(offsetof(CameraSettings, Zoom)==0x2c);
static_assert(offsetof(CameraSettings, Distance)==0x40);
struct Camera { std::uint8_t Unknown00[0x10]; std::uint32_t ModeValues[2]; float Position[2]; std::uint8_t Unknown20[0x10]; float Distance[3]; std::uint8_t Unknown3c[8]; float Zoom[3]; std::uint8_t Unknown50[0xbe]; std::uint8_t Dirty; std::uint8_t Unknown10f[0x19]; float TacticalPosition[2]; std::uint8_t Unknown130[0x18]; CameraSettings* Settings; };
static_assert(offsetof(Camera, ModeValues)==0x10);
static_assert(offsetof(Camera, Position)==0x18);
static_assert(offsetof(Camera, Distance)==0x30);
static_assert(offsetof(Camera, Zoom)==0x44);
static_assert(offsetof(Camera, Dirty)==0x10e);
static_assert(offsetof(Camera, TacticalPosition)==0x128);
static_assert(offsetof(Camera, Settings)==0x148);
struct Blip { std::uint64_t Words[5]; };
static_assert(sizeof(Blip)==0x28);
struct RadarEntry { void* RenderObject; };
static_assert(offsetof(RadarEntry, RenderObject)==0);
struct RadarOwner { std::uint8_t Unknown00[0x138]; void* Scene; std::uint8_t Unknown140[0x380]; RadarEntry** First; RadarEntry** Last; };
static_assert(offsetof(RadarOwner, Scene)==0x138);
static_assert(offsetof(RadarOwner, First)==0x4c0);
static_assert(offsetof(RadarOwner, Last)==0x4c8);
struct DisplaySettings { std::uint8_t Enabled; std::uint8_t Unknown01[0x2f]; float Scales[6]; std::uint32_t Zero48; std::uint32_t Zero4c[2]; std::uint8_t Unknown54[0x44]; float Limits[2]; std::uint8_t UnknownA0[0x108]; DynamicArray Strings; std::uint8_t Unknown1c0[8]; std::int32_t Defaults[4]; std::uint8_t Active; };
static_assert(offsetof(DisplaySettings, Enabled)==0);
static_assert(offsetof(DisplaySettings, Scales)==0x30);
static_assert(offsetof(DisplaySettings, Zero48)==0x48);
static_assert(offsetof(DisplaySettings, Zero4c)==0x4c);
static_assert(offsetof(DisplaySettings, Limits)==0x98);
static_assert(offsetof(DisplaySettings, Strings)==0x1a8);
static_assert(offsetof(DisplaySettings, Defaults)==0x1c8);
static_assert(offsetof(DisplaySettings, Active)==0x1d8);
struct PersistentNode { PersistentNode* Next; PersistentNode* Prev; std::uint64_t Key; DynamicArray Units; };
static_assert(sizeof(PersistentNode)==0x30);
static_assert(offsetof(PersistentNode, Next)==0);
static_assert(offsetof(PersistentNode, Prev)==8);
static_assert(offsetof(PersistentNode, Units)==0x18);
struct NodeRange { PersistentNode* First; PersistentNode* Last; };
static_assert(offsetof(NodeRange, First)==0);
static_assert(offsetof(NodeRange, Last)==8);
// RTTI std::wstring_convert<codecvt_utf8<wchar_t,...>>; +0x18 is locale::_Locimp.
struct WideConverter { void* VTable; std::uint8_t Unknown08[0x10]; void* Locale; game_stl::String Narrow; game_stl::WString Wide; };
static_assert(offsetof(WideConverter, Locale)==0x18);
static_assert(offsetof(WideConverter, Narrow)==0x20);
static_assert(offsetof(WideConverter, Wide)==0x40);
struct GameObjectWrapperLayout { void* VTable; std::uint8_t Unknown08[0x20]; void* ListenerVTable; std::uint8_t ListenerFields[0x10]; game_stl::Vector<Blip> Records; void* PositionWrapper; void* Object; };
static_assert(offsetof(GameObjectWrapperLayout, ListenerVTable)==0x28);
static_assert(offsetof(GameObjectWrapperLayout, Records)==0x40);
static_assert(offsetof(GameObjectWrapperLayout, PositionWrapper)==0x58);
static_assert(offsetof(GameObjectWrapperLayout, Object)==0x60);
// AIFreeStoreClass, RTTI 0x140878f80, destructor accesses these members.
struct FreeStore { void* VTable; std::uint8_t Unknown08[0x20]; void* ListenerVTable; std::uint8_t ListenerFields[0x10]; void* Map; std::uint8_t Unknown48[8]; game_stl::Vector<void*> Objects; game_stl::Vector<game_stl::String> Names; void* Script; game_stl::Vector<void*> Pending; std::uint8_t MapA0[0x40]; std::uint8_t MapE0[0x40]; game_stl::Vector<void*> Tail; };
static_assert(offsetof(FreeStore, ListenerVTable)==0x28);
static_assert(offsetof(FreeStore, Map)==0x40);
static_assert(offsetof(FreeStore, Objects)==0x50);
static_assert(offsetof(FreeStore, Names)==0x68);
static_assert(offsetof(FreeStore, Script)==0x80);
static_assert(offsetof(FreeStore, Pending)==0x88);
static_assert(offsetof(FreeStore, MapA0)==0xa0);
static_assert(offsetof(FreeStore, MapE0)==0xe0);
static_assert(offsetof(FreeStore, Tail)==0x120);
// GalacticPlayerPerceptualEvaluatorClass, constructor and RTTI 0x1408b4828.
struct GalacticEvaluator { void* VTable; std::uint8_t Unknown08[0x10]; void* Interface18; std::uint8_t Unknown20[0x68]; void* Interface88; std::uint8_t Unknown90[0x18]; std::int64_t CacheA; std::int64_t CacheB; };
static_assert(sizeof(GalacticEvaluator)==0xb8);
static_assert(offsetof(GalacticEvaluator, Interface18)==0x18);
static_assert(offsetof(GalacticEvaluator, Interface88)==0x88);
static_assert(offsetof(GalacticEvaluator, CacheA)==0xa8);
static_assert(offsetof(GalacticEvaluator, CacheB)==0xb0);

// Timer fields in 0x140344670; callbacks are installed by 0x14004b250 -> 0x140463c80.
struct RetryTimer { std::uint8_t Unknown00[0x20]; std::uint8_t State; std::uint8_t Unknown21[3]; std::int32_t Remaining; std::uint8_t Unknown28[0x30]; std::int32_t PreviousTick; std::uint8_t Unknown5c[0x1d]; std::uint8_t RetryEnabled; std::uint8_t DialogOpened; };
static_assert(offsetof(RetryTimer, State)==0x20);
static_assert(offsetof(RetryTimer, Remaining)==0x24);
static_assert(offsetof(RetryTimer, PreviousTick)==0x58);
static_assert(offsetof(RetryTimer, RetryEnabled)==0x79);
static_assert(offsetof(RetryTimer, DialogOpened)==0x7a);

static_assert(offsetof(DynamicArray, VTable)==0);
static_assert(offsetof(WideConverter, VTable)==0);
static_assert(offsetof(GameObjectWrapperLayout, VTable)==0);
static_assert(offsetof(FreeStore, VTable)==0);
static_assert(offsetof(GalacticEvaluator, VTable)==0);

// Typed slots; receivers and implementations are documented at each use below.
template<class Fn> Fn Slot(void* object, std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
using ReleaseFn = std::uint32_t (*)(void*);
using DeleteFn = void* (*)(void*, std::uint32_t);
void Heap_Free(void* data) {
    using GetHeapFn = void* (*)();
    using FreeFn = std::int32_t (*)(void*, std::uint32_t, void*);
    void* heap = (*reimpl::at<GetHeapFn>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<FreeFn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, data);
}
void Free_Dynamic_Array(DynamicArray* array, bool sound) {
    if (!array->Data) return;
    if (array->CapacityAndHeap & 0x80000000u) {
        Heap_Free(array->Data);
    } else {
        auto* first = static_cast<Record16*>(array->Data);
        auto* count = reinterpret_cast<std::uint64_t*>(first) - 1;
        auto* current = first + *count;
        for (std::uint64_t remaining = *count; remaining; --remaining) {
            --current;
            if (sound) reinterpret_cast<SFXEventReferenceClass*>(current)->~SFXEventReferenceClass();

        }
        reimpl::call<void>(0x140769ca4, count, *count * 0x10 + 8);
    }
    array->CapacityAndHeap &= 0x80000000u;
    array->Data = nullptr;
    array->Count = 0;
}
}

namespace leaf {
std::uintptr_t Clear_Draw_Queue_OE(void* self) {
    return engine::ui::Clear_Notifications(*static_cast<engine::ui::Notification_Owner*>(self));
}
REIMPL_REPLACE(0x140049350, leaf::Clear_Draw_Queue_OE);

std::uint32_t alParticleGroup_Copy_Parent_Transform_OE(void* self) {
    auto* group=static_cast<ParticleGroup*>(self);
    using ThreadFn=std::uint32_t (*)();
    std::uint32_t result=(*reimpl::at<ThreadFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if ((result!=*engine::threading::Main_Id_Field<std::uint32_t>() || !*engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) && group->Parent) {
        // alRenderable slot 12: 0x14013f890, shared by alHModel and alParticleGroup.
        using TransformFn=const Matrix34* (*)(void*);
        const Matrix34* matrix=Slot<TransformFn>(group->Parent,12)(group->Parent);
        for (std::size_t i=0;i<12;++i) group->Transform.Words[i]=matrix->Words[i];
        group->Position[0]=group->Transform.Words[3];
        group->Position[1]=group->Transform.Words[7];
        group->Position[2]=group->Transform.Words[11];
        result=group->Transform.Words[11];
    }
    return result;
}
REIMPL_REPLACE(0x140173900, leaf::alParticleGroup_Copy_Parent_Transform_OE);


void* alD3dEffect_Delete_EffectTex_OE(void* self, std::uint32_t flags) {
    return engine::graphics::Delete_Effect_Texture_Records(self,flags);
}
REIMPL_REPLACE(0x1401b1370, leaf::alD3dEffect_Delete_EffectTex_OE);





void Copy_Script_Record_Range_OE(void*, void* begin, void* end, void* destination) {
    auto* source=static_cast<ScriptRecord*>(begin);
    auto* last=static_cast<ScriptRecord*>(end);
    auto* target=static_cast<ScriptRecord*>(destination);
    auto* first=target;
    bool function=false,name=false,argument=false;
    try { while (source!=last) {
        target->Key=source->Key;
        target->Value=source->Value;
        // LuaVar / LuaScriptClass slot 0, RefCountClass::Add_Ref (0x1401f92b0).
        if (target->Value) {Slot<ReleaseFn>(target->Value,0)(target->Value);function=true;}
        Copy_String_Construct(&target->Name,&source->Name);name=true;
        target->Index=source->Index;
        target->Flag=source->Flag;
        target->Callback=source->Callback;
        if (target->Callback) {Slot<ReleaseFn>(target->Callback,0)(target->Callback);argument=true;}
        ++source; ++target;function=name=argument=false;
    }}catch(...){
        if(argument)Slot<ReleaseFn>(target->Callback,1)(target->Callback);
        if(name)game_stl::Tidy(&target->Name);
        if(function)Slot<ReleaseFn>(target->Value,1)(target->Value);
        for(auto* p=first;p!=target;++p){if(p->Callback)Slot<ReleaseFn>(p->Callback,1)(p->Callback);game_stl::Tidy(&p->Name);if(p->Value)Slot<ReleaseFn>(p->Value,1)(p->Value);}
        throw;
    }
}
REIMPL_REPLACE(0x140248de0, leaf::Copy_Script_Record_Range_OE);

void Clear_Record16_Array_OE(void* self) { Free_Dynamic_Array(static_cast<DynamicArray*>(self),false); }
REIMPL_REPLACE(0x1402932d0, leaf::Clear_Record16_Array_OE);

void TacticalCameraControllerClass_Reset_OE(void* self) {
    auto* camera=static_cast<Camera*>(self);
    auto* mode=game::Active_Game_Mode();
    if (!mode) return;
    // GameModeClass slot 28: Land 0x14018ceb0, Space 0x14018cec0, Galactic 0x14017d070.
    float x=0.0f,y=0.0f;
    if (mode->Get_Sub_Mode_Type()==game::SubGameModeType::Land) {
        x=camera->TacticalPosition[0]; y=camera->TacticalPosition[1];
    }
    auto* settings=camera->Settings;
    camera->Dirty=1;
    camera->ModeValues[0]=settings->Value00;
    camera->ModeValues[1]=settings->Value1c;
    camera->Zoom[0]=settings->Zoom; camera->Zoom[1]=settings->Zoom; camera->Zoom[2]=0;
    camera->Distance[0]=settings->Distance; camera->Distance[1]=settings->Distance; camera->Distance[2]=0;
    camera->Position[0]=x; camera->Position[1]=y;
    Refresh_Terrain_Height_NF(self,1);
    TacticalCameraControllerClass_Update_Transform_NX(self);
}
REIMPL_REPLACE(0x1402ce460, leaf::TacticalCameraControllerClass_Reset_OE);

void* Construct_Blip_Array_OE(void* self, std::uint8_t heap, std::int32_t capacity) {
    auto* array=static_cast<DynamicArray*>(self);
    engine::ui::Install_Command_Vector(array,engine::ui::CommandVector::Blips); // DynamicVectorClass<BlipStruct>.
    array->Data=nullptr; array->Count=0;
    array->CapacityAndHeap=static_cast<std::uint32_t>(heap)<<31;
    if (capacity) {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if (array->CapacityAndHeap&0x80000000u) {
            array->Data=HeapAlloc(GetProcessHeap(),0,count*0x28);
        } else {
            const auto bytes=count>std::numeric_limits<std::uint64_t>::max()/0x28 ? std::numeric_limits<std::uint64_t>::max() : count*0x28;
            array->Data=game_stl::Game_New(bytes);
        }
        array->CapacityAndHeap=(array->CapacityAndHeap&0x80000000u)|(static_cast<std::uint32_t>(capacity)&0x7fffffffu);
        array->Count=0;
    }
    return self;
}
REIMPL_REPLACE(0x1402d96f0, leaf::Construct_Blip_Array_OE);


void Update_Retry_Timer_OE(void* self, std::int32_t tick) {
    auto* timer=static_cast<RetryTimer*>(self);
    if (timer->State==1 && timer->Remaining>0) {
        // Arithmetic is dword wrapping, including subtraction across timer rollover.
        timer->Remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(timer->PreviousTick)-static_cast<std::uint32_t>(tick)+static_cast<std::uint32_t>(timer->Remaining));
        if (timer->Remaining<=0) {
            if (!timer->RetryEnabled) {
                timer->Remaining=0;
            } else {
                // 0x14004fe70: no parameters, movzx eax,[0x140a62152]; ret.
                auto ready=engine::ui::Retry_Callbacks().Ready;
                if ((!ready || !(ready()&0xff)) && !timer->DialogOpened) {
                    // 0x1400dca70: void(), opens IDD_RETRY_DIALOG; reads no incoming argument.
                    if (auto open=engine::ui::Retry_Callbacks().Open) open();
                    timer->DialogOpened=1;
                }
                timer->Remaining=1;
            }
        }
    }
    timer->PreviousTick=tick;
}
REIMPL_REPLACE(0x140344670, leaf::Update_Retry_Timer_OE);

void Remove_Radar_Entry_OE(void* self, void* entry) {
    if (!entry) return;
    auto* owner=static_cast<RadarOwner*>(self);
    auto* value=static_cast<RadarEntry*>(entry);
    auto* found=owner->First;
    auto* end=owner->Last;
    while (found!=end && *found!=value) ++found;
    if (found==end) return;
    // alSimpleScene slot 22, 0x1401b3540: remove an alHModel; vtable is captured before Get_Hierarchy_Model.
    using RemoveFn=std::uintptr_t (*)(void*,void*);
    auto remove=Slot<RemoveFn>(owner->Scene,22);
    void* model=game::Get_Hierarchy_Model(value->RenderObject);
    remove(owner->Scene,model);
    // ModelClass primary RefCountClass slot 1 (0x1401f92c0).
    if (value->RenderObject) {
        Slot<ReleaseFn>(value->RenderObject,1)(value->RenderObject);
        value->RenderObject=nullptr;
    }
    std::memmove(found,found+1,static_cast<std::size_t>(owner->Last-(found+1))*sizeof(*found));
    --owner->Last;
}
REIMPL_REPLACE(0x140358630, leaf::Remove_Radar_Entry_OE);

void Reset_Display_Settings_OE(void* self) {
    audio::Reset_Audio_Constants(*static_cast<audio::AudioConstants*>(self));
}
REIMPL_REPLACE(0x1404456f0, leaf::Reset_Display_Settings_OE);

void* AIFreeStoreClass_Destroy_OE(void* self) {
    return engine::ai::Destroy_Free_Store(self);
}
REIMPL_REPLACE(0x1404d2780, leaf::AIFreeStoreClass_Destroy_OE);

void Destroy_Persistent_Unit_Nodes_OE(void*, void* range) {
    auto* bounds=static_cast<NodeRange*>(range);
    bounds->Last->Next=nullptr;
    auto* node=bounds->First;
    while (node) {
        void* data=node->Units.Data;
        auto* next=node->Next;
        engine::modes::Install_Vector_Table(&node->Units,engine::modes::Vector_Kind::Object_Pointers); // DynamicVectorClass<ObjectPersistenceClass::tPersistentUnit>.
        if (data) {
            if (node->Units.CapacityAndHeap&0x80000000u) Heap_Free(data);
            else foundation::Deallocate(data);
            node->Units.CapacityAndHeap&=0x80000000u;
            node->Units.Data=nullptr; node->Units.Count=0;
        }
        game_stl::Game_Delete(node,0x30);
        node=next;
    }
}
REIMPL_REPLACE(0x1404f2d80, leaf::Destroy_Persistent_Unit_Nodes_OE);

bool Query_Targeting_Segment_OE(void* position, void* object, void* target, std::uintptr_t context, const void* offset) {
    if (!object || !target) return 0;
    // GameObjectClass slot 2, 0x140395ac0: behavior by enum, Targeting is 9.
    using BehaviorFn=void* (*)(void*,std::int32_t);
    void* behavior=Slot<BehaviorFn>(object,2)(object,9);
    if (!behavior) return 0;
    // TargetingBehaviorClass and TeamTargetingBehaviorClass slot 43, both 0x1405673b0.
    // Both implementations share the bool-in-AL return. Fifth parameter is a copied Vector3.
    struct alignas(16) Vector3 { std::uint32_t Words[3]; };
    Vector3 local;
    std::memcpy(&local,offset,sizeof(local.Words));
    using QueryFn=bool (*)(void*,void*,void*,std::uintptr_t,const Vector3*);
    return Slot<QueryFn>(behavior,43)(behavior,position,target,context,&local);
}
REIMPL_REPLACE(0x1405672b0, leaf::Query_Targeting_Segment_OE);

std::uintptr_t Destroy_Wide_Converter_OE(void* self) {
    auto* converter=static_cast<WideConverter*>(self);
    reimpl::use_original_vtable(converter,0x1408a23d0);
    reimpl::original<void (*)(game_stl::WString*)>(0x14001eb00)(&converter->Wide);
    game_stl::Tidy(&converter->Narrow);
    if (!converter->Locale) return 0;
    // std::locale::_Locimp slot 2 (0x1405822a0) returns self iff reference count reaches zero.
    using DecFn=void* (*)(void*);
    void* unused=Slot<DecFn>(converter->Locale,2)(converter->Locale);
    if (!unused) return 0;
    // std::locale::_Locimp slot 0, scalar deleting destructor 0x140741040.
    return reinterpret_cast<std::uintptr_t>(Slot<DeleteFn>(unused,0)(unused,1));
}
REIMPL_REPLACE(0x140570330, leaf::Destroy_Wide_Converter_OE);

void* GameObjectWrapper_Delete_OE(void* self, std::uint32_t flags) {
    return engine::lua::Delete_Game_Object_Wrapper(self,flags);
}
REIMPL_REPLACE(0x140570460, leaf::GameObjectWrapper_Delete_OE);

void* GalacticPlayerPerceptualEvaluatorClass_Create_OE(void* player, void* owner) {
    if (!player) return nullptr;
    auto* evaluator=static_cast<GalacticEvaluator*>(game_stl::Game_New(0xb8));
    if (evaluator) {
        Construct_PlayerPerceptualEvaluator(evaluator,owner);
        evaluator->CacheA=-1;
        engine::ai::Install_Galactic_Player_Evaluator_Tables(evaluator);
        evaluator->CacheB=-1;
    }
    // GalacticPlayerPerceptualEvaluatorClass slots 12 (0x14066d6c0), 8 (0x14066b9f0).
    // Keep the original allocation-failure null dereference rather than inventing an exit.
    using SetFn=void (*)(void*,void*,std::uintptr_t,std::uintptr_t);
    using InitFn=void (*)(void*);
    Slot<SetFn>(evaluator,12)(evaluator,player,0,0);
    Slot<InitFn>(evaluator,8)(evaluator);
    return evaluator;
}
REIMPL_REPLACE(0x140666850, leaf::GalacticPlayerPerceptualEvaluatorClass_Create_OE);
} // namespace leaf
