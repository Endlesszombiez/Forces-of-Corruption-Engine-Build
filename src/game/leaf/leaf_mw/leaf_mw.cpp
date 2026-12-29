#include "game/render/vulkan_display.hpp"
#include "game/render/render_target.hpp"
#include <memory>
#include <cstdio>
#include "game/gameobject/hardpoint_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/ui/radio.hpp"
#include "game/input/keyboard_state.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/render_target_state.hpp"
// leaf_mw: names without RTTI are descriptive; original names unknown.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <immintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class F> F Slot(void* object, std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
using Ref = std::uint32_t (*)(void*);
using Result = std::uintptr_t (*)(void*);
using ColorCall = std::uintptr_t (*)(void*, const float*);
using PositionCall = std::uintptr_t (*)(void*, float, float);
// RefCountClass slots 0/1, implementations 1401f92b0/1401f92c0.
// Used by the alD3dRenderTarget, alD3dDepthBuffer, alD3dEffectInstance,
// alTexture, LuaVar, PacketClass secondary base, and BehaviorClass interfaces.
std::uint32_t AddRef(void* p) { return Slot<Ref>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<Ref>(p,1)(p); }
// IRootClass slot 2 (GameObjectClass 140395ac0): (this, interface id) -> pointer.
void* Interface(void* p,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(p,2)(p,id); }

// TextureRectClass ctor 140260490, slot 5 = 14026f7d0 (color pointer).
struct Texture { void* VTable; std::uint8_t Unknown08[0x88]; };
static_assert(offsetof(Texture,VTable)==0);
static_assert(sizeof(Texture)==0x90);
struct TextureRange { Texture* First; Texture* Last; Texture* End; };
static_assert(offsetof(TextureRange,First)==0);
static_assert(offsetof(TextureRange,Last)==8);
static_assert(offsetof(TextureRange,End)==0x10);
std::int64_t Count(const TextureRange& v) { return static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(v.Last)-reinterpret_cast<std::uintptr_t>(v.First))/0x90; }
std::uintptr_t White(Texture* p,std::int32_t alpha) {
    auto fn=Slot<ColorCall>(p,5); // Load the vtable before constructing the temporary.
    float color[4];
    const float* value=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,alpha);
    const auto result=fn(p,value);
     // Empty destructor, preserves RAX.
    return result;
}
// GUIGadgetTrackbarSliderClass ctor 1401d49e0; field use 1401d60f0.
struct Slider { std::uint8_t Unknown00[0x78]; std::uint8_t Dirty; std::uint8_t Unknown79[0x67]; TextureRange Pieces; Texture Left,Middle,Right; };
static_assert(offsetof(Slider,Dirty)==0x78);
static_assert(offsetof(Slider,Pieces)==0xe0);
static_assert(offsetof(Slider,Left)==0xf8);
static_assert(offsetof(Slider,Middle)==0x188);
static_assert(offsetof(Slider,Right)==0x218);
// GUIGadgetVScrollbarClass: embedded TextureRectClass objects and vector.
struct Scrollbar { std::uint8_t Unknown00[0x9c]; std::uint8_t Visible; std::uint8_t Unknown9d[0x13]; TextureRange Pieces; Texture Track,Top,Bottom; };
static_assert(offsetof(Scrollbar,Visible)==0x9c);
static_assert(offsetof(Scrollbar,Pieces)==0xb0);
static_assert(offsetof(Scrollbar,Track)==0xc8);
static_assert(offsetof(Scrollbar,Top)==0x158);
static_assert(offsetof(Scrollbar,Bottom)==0x1e8);
// DrawTextClass is 0xc8 bytes; ctor 14025b360. TextureRectClass has texture +0x78.
struct ButtonImage { std::uint8_t Unknown00[0x78]; void* TextureObject; std::uint8_t Unknown80[0x10]; };
static_assert(offsetof(ButtonImage,TextureObject)==0x78);
static_assert(sizeof(ButtonImage)==0x90);
struct PixelRect { std::uint32_t Left,Top,Width,Height; };
static_assert(offsetof(PixelRect,Left)==0);
static_assert(offsetof(PixelRect,Top)==4);
static_assert(offsetof(PixelRect,Width)==8);
static_assert(offsetof(PixelRect,Height)==12);
// GUIGadgetPushbuttonClass fields read by 1401ef4a0.
struct Button {
    std::uint8_t Unknown00[0x78]; std::uint8_t Dirty; std::uint8_t Unknown79[0x27];
    ButtonImage Normal,Pressed,Disabled;
    PixelRect NormalRect; std::uint8_t Unknown260[0x30]; PixelRect PressedRect;
    std::uint8_t Unknown2a0[0x30]; PixelRect DisabledRect;
    std::uint8_t Unknown2e0[0x30]; void* SelectedTexture;
    std::uint8_t Unknown318[0x18]; std::uint8_t Text[0xc8];
    float Foreground[4],Background[4],TextX,TextY;
};
static_assert(offsetof(Button,Dirty)==0x78);
static_assert(offsetof(Button,Normal)==0xa0);
static_assert(offsetof(Button,Pressed)==0x130);
static_assert(offsetof(Button,Disabled)==0x1c0);
static_assert(offsetof(Button,NormalRect)==0x250);
static_assert(offsetof(Button,PressedRect)==0x290);
static_assert(offsetof(Button,DisabledRect)==0x2d0);
static_assert(offsetof(Button,SelectedTexture)==0x310);
static_assert(offsetof(Button,Text)==0x330);
static_assert(offsetof(Button,Foreground)==0x3f8);
static_assert(offsetof(Button,Background)==0x408);
static_assert(offsetof(Button,TextX)==0x418);
static_assert(offsetof(Button,TextY)==0x41c);
struct Radio { std::uint8_t Unknown00[0x78]; std::uint8_t Dirty,Visible; std::uint8_t Unknown7a[0x2e]; Texture Image; std::uint8_t Text[0xc8]; };
static_assert(offsetof(Radio,Dirty)==0x78);
static_assert(offsetof(Radio,Visible)==0x79);
static_assert(offsetof(Radio,Image)==0xa8);
static_assert(offsetof(Radio,Text)==0x138);
// DrawRectClass ctor 14026c4e0 constructs its four FillRectClass edges.
struct DrawRectangle { void* VTable; std::uint8_t Unknown08[0x14]; float X,Y,Width,Height; std::uint8_t Unknown2c[0x24]; void* Top; void* Left; void* Bottom; void* Right; float Thickness; };
static_assert(offsetof(DrawRectangle,VTable)==0);
static_assert(offsetof(DrawRectangle,X)==0x1c);
static_assert(offsetof(DrawRectangle,Y)==0x20);
static_assert(offsetof(DrawRectangle,Width)==0x24);
static_assert(offsetof(DrawRectangle,Height)==0x28);
static_assert(offsetof(DrawRectangle,Top)==0x50);
static_assert(offsetof(DrawRectangle,Left)==0x58);
static_assert(offsetof(DrawRectangle,Bottom)==0x60);
static_assert(offsetof(DrawRectangle,Right)==0x68);
static_assert(offsetof(DrawRectangle,Thickness)==0x70);
// alD3dTransitionEffectLinearWipe ctor 1401b1b10 and texture setup 1401b1cd0.
struct Wipe { void* VTable; std::uint8_t Unknown08[8]; std::uint8_t Membership[0x10]; std::uint8_t Unknown20[0x10]; void* PreviousTexture; void* CurrentTexture; void* Effect; };
static_assert(offsetof(Wipe,VTable)==0);
static_assert(offsetof(Wipe,Membership)==0x10);
static_assert(offsetof(Wipe,PreviousTexture)==0x30);
static_assert(offsetof(Wipe,CurrentTexture)==0x38);
static_assert(offsetof(Wipe,Effect)==0x40);
// PacketClass RefCountClass subobject +0x60 (vtable 1408558a8).
struct Packet { std::uint8_t Unknown00[0x60]; std::uint8_t References[0x10]; std::uint8_t Unknown70[0x20]; std::uint32_t CompletedAt; };
static_assert(offsetof(Packet,References)==0x60);
static_assert(offsetof(Packet,CompletedAt)==0x90);
struct PacketNode { PacketNode* Next; PacketNode* Previous; void* Value; };
static_assert(offsetof(PacketNode,Next)==0);
static_assert(offsetof(PacketNode,Previous)==8);
static_assert(offsetof(PacketNode,Value)==0x10);
static_assert(sizeof(PacketNode)==0x18);
struct PacketQueue { std::uint8_t Unknown00[0x30]; PacketNode* Head; std::uint64_t Size; std::uint8_t Unknown40[0xa0]; CRITICAL_SECTION Lock; };
static_assert(offsetof(PacketQueue,Head)==0x30);
static_assert(offsetof(PacketQueue,Size)==0x38);
static_assert(offsetof(PacketQueue,Lock)==0xe0);
// LuaVar's type-chain and LuaScriptWrapper payload (1402585f0).
struct TypeInfo { void* Unused; TypeInfo* Parent; };
static_assert(offsetof(TypeInfo,Parent)==8);
struct ScriptWrapper { std::uint8_t Unknown00[0x38]; void* Script; };
static_assert(offsetof(ScriptWrapper,Script)==0x38);
bool IsType(void* p,std::uintptr_t va) {
    // LuaVar slot 4: LuaScriptClass 140245770 / LuaScriptWrapper 140258440.
    for(auto* t=Slot<TypeInfo*(*)(void*)>(p,4)(p);t;t=t->Parent) if(engine::lua::Type_Matches(t,va)) return true;
    return false;
}
// DynamicVectorClass<string> is a 0x18-byte object; array cookie precedes it.
struct StringVector { void* VTable; void* Data; std::uint32_t Count,CapacityFlags; };
static_assert(offsetof(StringVector,VTable)==0);
static_assert(offsetof(StringVector,Data)==8);
static_assert(offsetof(StringVector,Count)==0x10);
static_assert(offsetof(StringVector,CapacityFlags)==0x14);
static_assert(sizeof(StringVector)==0x18);
// IconComponentClass: texture is an alTexture/RefCountClass object.
struct Icon { std::uint8_t Unknown00[0x15c]; float Width,Height,U,V,UScale,VScale; std::uint8_t Unknown174[0xc]; std::uint8_t Color[4]; std::uint8_t Unknown184[4]; void* TextureObject; };
static_assert(offsetof(Icon,Width)==0x15c);
static_assert(offsetof(Icon,Height)==0x160);
static_assert(offsetof(Icon,U)==0x164);
static_assert(offsetof(Icon,V)==0x168);
static_assert(offsetof(Icon,UScale)==0x16c);
static_assert(offsetof(Icon,VScale)==0x170);
static_assert(offsetof(Icon,Color)==0x180);
static_assert(offsetof(Icon,TextureObject)==0x188);
// BehaviorClass owner, GameObjectClass metadata, TacticalAIManagerClass products.
struct Behavior { std::uint8_t Unknown00[0x28]; void* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
struct AIManager { std::uint8_t Unknown00[0x28]; void* Owner; std::uint8_t Unknown30[4]; std::int32_t Mode; void* Products[6]; };
static_assert(offsetof(AIManager,Owner)==0x28);
static_assert(offsetof(AIManager,Mode)==0x34);
static_assert(offsetof(AIManager,Products)==0x38);
struct ObjectType { std::uint8_t Unknown00[0x2d]; std::uint8_t Inactive; };
static_assert(offsetof(ObjectType,Inactive)==0x2d);
struct GameObject { std::uint8_t Unknown00[0x18]; std::uint8_t Membership[0x10]; std::uint8_t Unknown28[0x10]; std::uint8_t Signals[0x20]; std::int32_t OwnerId; std::uint8_t Unknown5c[0x23c]; ObjectType* Type; std::uint8_t Unknown2a0[0x97]; std::uint8_t Marker; };
static_assert(offsetof(GameObject,Membership)==0x18);
static_assert(offsetof(GameObject,Signals)==0x38);
static_assert(offsetof(GameObject,OwnerId)==0x58);
static_assert(offsetof(GameObject,Type)==0x298);
static_assert(offsetof(GameObject,Marker)==0x337);
struct Grid { std::uint8_t Unknown00[0x88]; void** Memberships; };
static_assert(offsetof(Grid,Memberships)==0x88);
struct Player { std::uint8_t Unknown00[0x48]; std::int32_t Index; };
static_assert(offsetof(Player,Index)==0x48);
struct Registry { void** First; void** Last; };
static_assert(offsetof(Registry,First)==0);
static_assert(offsetof(Registry,Last)==8);
std::int32_t PlayerCount() { auto* r=::players::Primary_Field<Registry>(); return static_cast<std::int32_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(r->Last)-reinterpret_cast<std::uintptr_t>(r->First))>>3); }
// LocomotorBehaviorClass slot 68: 14017dc70/14013b7d0 and Team's 1406305a0;
// slot 52: 14042ccb0, Walk 14061e380, Team 14062fc70; no extra parameters.
std::uint32_t TeamPredicate(void* self,std::size_t predicate) {
    void* team=Interface(static_cast<Behavior*>(self)->Owner,0x16); if(!team) return 0;
    bool seen=false,result=false;
    for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
        void* member=collision::Interface_Member_At(team,i); if(!member) continue;
        void* locomotor=Interface(member,1); if(!locomotor) continue;
        if(!Slot<bool(*)(void*)>(locomotor,68)(locomotor)) continue;
        if(!seen) { seen=true; result=Slot<bool(*)(void*)>(locomotor,predicate)(locomotor); }
        else if(result) result=Slot<bool(*)(void*)>(locomotor,predicate)(locomotor);
    }
    return result?1u:0u;
}
}

// HardPointClass reset/deleting destructor 140381c20. Dword arrays describe
// the original unaligned qword clears and five sentinel indices without aliasing.
struct HardPoint {
    void* VTable; std::uint8_t Unknown08[8]; void* Target; std::int32_t TargetIndex;
    std::uint8_t Unknown1c[4]; void* Owner; std::uint32_t State;
    std::int32_t Indices[5]; void* Links[6]; void* VectorVTable;
    void* Data; std::uint32_t Count,CapacityFlags; std::uint32_t Unknown88,Active;
    std::int32_t Index; std::int32_t Pair[2]; std::uint32_t Position[3];
    void* Auxiliary; void* Other; std::uint32_t OtherCount; std::uint8_t Unknownbc[4];
    void* Cached; std::int32_t CacheIndex; std::uint32_t CacheCount; std::uint8_t Enabled;
};
static_assert(offsetof(HardPoint,VTable)==0);
static_assert(offsetof(HardPoint,Target)==0x10);
static_assert(offsetof(HardPoint,TargetIndex)==0x18);
static_assert(offsetof(HardPoint,Owner)==0x20);
static_assert(offsetof(HardPoint,State)==0x28);
static_assert(offsetof(HardPoint,Indices)==0x2c);
static_assert(offsetof(HardPoint,Links)==0x40);
static_assert(offsetof(HardPoint,VectorVTable)==0x70);
static_assert(offsetof(HardPoint,Data)==0x78);
static_assert(offsetof(HardPoint,Count)==0x80);
static_assert(offsetof(HardPoint,CapacityFlags)==0x84);
static_assert(offsetof(HardPoint,Active)==0x8c);
static_assert(offsetof(HardPoint,Index)==0x90);
static_assert(offsetof(HardPoint,Pair)==0x94);
static_assert(offsetof(HardPoint,Position)==0x9c);
static_assert(offsetof(HardPoint,Auxiliary)==0xa8);
static_assert(offsetof(HardPoint,Other)==0xb0);
static_assert(offsetof(HardPoint,OtherCount)==0xb8);
static_assert(offsetof(HardPoint,Cached)==0xc0);
static_assert(offsetof(HardPoint,CacheIndex)==0xc8);
static_assert(offsetof(HardPoint,CacheCount)==0xcc);
static_assert(offsetof(HardPoint,Enabled)==0xd0);
void FreeHardPointData(HardPoint* s) {
    foundation::Free_Dynamic_Vector_Storage(reinterpret_cast<foundation::AnyDynamicVector*>(&s->VectorVTable),nullptr);
}

namespace leaf {

std::uintptr_t Compile_Effect_File_MW(const char* source,const char* destination) {
    return engine::graphics::Compile_Effect_File(source,destination);
}


void* HardPointClass_Delete_MW(void* self,std::uint32_t flags) {
    auto* s=static_cast<HardPoint*>(self); s->TargetIndex=-1; s->Target=nullptr;
    gameobject::Install_Hardpoint_Table(self); s->Owner=nullptr; s->State=0;
    s->Links[0]=nullptr; s->Links[1]=nullptr; s->Links[2]=nullptr; s->Cached=nullptr;
    s->Links[3]=nullptr; s->Links[4]=nullptr; s->Links[5]=nullptr; s->Active=0;
    for(auto& index:s->Indices) index=-1;
    FreeHardPointData(s);
    s->Pair[0]=-1; s->Pair[1]=-1; s->Index=-1;
    s->Position[0]=0; s->Position[1]=0; s->Position[2]=0; s->Auxiliary=nullptr;
    s->Enabled=0; s->CacheIndex=-1; s->CacheCount=0; s->Other=nullptr; s->OtherCount=0;
    engine::modes::Install_Vector_Table(&s->VectorVTable,engine::modes::Vector_Kind::Indices); FreeHardPointData(s);
    SignalListenerClass native_base;
    std::memcpy(self,&native_base,sizeof(void*));
    static_cast<MultiLinkedListMember*>(self)->Unlink_All();
    if(flags&1) game_stl::Game_Delete(self,0xd8); return self;
}
REIMPL_REPLACE(0x140381c20,leaf::HardPointClass_Delete_MW);

std::uintptr_t GUIGadgetTrackbarSliderClass_Reset_Color_MW(void* self) {
    auto* s=static_cast<Slider*>(self); std::uint32_t i=0;
    if(Count(s->Pieces)!=0) do { White(s->Pieces.First+i,255); ++i; } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(Count(s->Pieces)));
    White(&s->Right,255); White(&s->Middle,255); auto result=White(&s->Left,255); s->Dirty=1; return result;
}
REIMPL_REPLACE(0x1401d60f0,leaf::GUIGadgetTrackbarSliderClass_Reset_Color_MW);
std::uintptr_t GUIGadgetVScrollbarClass_Set_Visible_MW(void* self,std::uint8_t visible) {
    auto* s=static_cast<Scrollbar*>(self); s->Visible=visible; const int alpha=visible?255:0;
    White(&s->Top,alpha); White(&s->Bottom,alpha); std::uint32_t i=0;
    if(Count(s->Pieces)!=0) do { White(s->Pieces.First+i,alpha); ++i; } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(Count(s->Pieces)));
    return White(&s->Track,alpha);
}
REIMPL_REPLACE(0x1401ed700,leaf::GUIGadgetVScrollbarClass_Set_Visible_MW);
std::uintptr_t GUIGadgetPushbuttonClass_Refresh_MW(void* self) {
    engine::ui::Activate_Pushbutton(self); return 0;
}
REIMPL_REPLACE(0x1401ef4a0,leaf::GUIGadgetPushbuttonClass_Refresh_MW);
std::uintptr_t GUIGadgetRadiobuttonClass_Set_Visible_MW(void* self,std::uint8_t visible) {engine::ui::Set_Radio_Visible(self,visible);return 0;}
REIMPL_REPLACE(0x1401f1fb0,leaf::GUIGadgetRadiobuttonClass_Set_Visible_MW);
std::uint32_t Key_To_Unicode_MW(std::uint32_t key,std::int32_t state,void* layout) {
    if(state<0) return 0;
    auto get=GetKeyState;
    if(get(VK_SHIFT)<0) engine::input::Keyboard_State()[0x10]=0x80;
    else { const auto caps=get(VK_CAPITAL); engine::input::Keyboard_State()[0x10]=0; if(caps&1) engine::input::Keyboard_State()[0x10]=0x80; }
    engine::input::Keyboard_State()[0x12]=static_cast<std::uint8_t>((static_cast<std::uint16_t>(get(VK_MENU))>>8)&0x80);
    engine::input::Keyboard_State()[0x11]=static_cast<std::uint8_t>((static_cast<std::uint16_t>(get(VK_CONTROL))>>8)&0x80);
    auto hkl=static_cast<HKL>(layout);
    const auto scan=MapVirtualKeyExA(key&255,0,hkl);
    WCHAR chars[16];
    const auto n=ToUnicodeEx(key,scan,engine::input::Keyboard_State(),chars,10,0,hkl);
    return n==1?static_cast<std::uint32_t>(chars[0]):0;
}
REIMPL_REPLACE(0x14020e1c0,leaf::Key_To_Unicode_MW);

std::uint32_t LuaScriptClass_Equals_MW(void* self,void* value) {
    void* script=nullptr; void* wrapper=nullptr; bool equal=false;
    if(value&&IsType(value,0x140a15740)) { AddRef(value); script=value; }
    if(value&&IsType(value,0x140a15918)) { AddRef(value); wrapper=value; equal=static_cast<ScriptWrapper*>(value)->Script==self; }
    else { if(!script) return 0; equal=script==self; }
    if(wrapper) Release(wrapper); if(script) Release(script); return equal?1u:0u;
}
REIMPL_REPLACE(0x140245b90,leaf::LuaScriptClass_Equals_MW);
std::uintptr_t DrawRectClass_Set_Size_MW(void* self,float width,float height) {
    auto* s=static_cast<DrawRectangle*>(self); const float y=(s->Height+s->Y)-height;
    s->Width=width; s->Height=height; s->Y=y;
    // FillRectClass slot 4 (140268350), two floats, tails to empty slot 9.
    Slot<PositionCall>(s->Top,4)(s->Top,width,s->Thickness);
    Slot<PositionCall>(s->Left,4)(s->Left,s->Thickness,height);
    Slot<PositionCall>(s->Bottom,4)(s->Bottom,width-s->Thickness,s->Thickness);
    Slot<PositionCall>(s->Right,4)(s->Right,s->Thickness,height-s->Thickness);
    // DrawRectClass slot 2 (14026c8c0): two floats, integer residual tail result.
    return Slot<PositionCall>(self,2)(self,s->X,1.0f-(s->Height+s->Y));
}
REIMPL_REPLACE(0x14026ca70,leaf::DrawRectClass_Set_Size_MW);

bool IconComponentClass_Set_Texture_MW(void* self,void** texture,const float* color) {
    auto* s=static_cast<Icon*>(self); void* incoming=*texture;
    if(s->TextureObject!=incoming) {
        void* old=s->TextureObject;
        if(old) { Release(old); s->TextureObject=nullptr; old=nullptr; incoming=*texture; }
        if(old!=incoming) { if(old) { Release(old); incoming=*texture; } s->TextureObject=incoming; if(incoming) AddRef(incoming); }
        s->U=0; s->V=0; s->UScale=1; s->VScale=1;
        if(*texture) {
            s->Width=static_cast<float>(leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(*texture)));
            s->Height=static_cast<float>(leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(*texture)));
            if(color) { const int order[4]={3,0,1,2}; for(int i=0;i<4;++i) s->Color[i]=static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(color[order[i]]*255.0f))); }
            else { s->Color[0]=255; s->Color[1]=255; s->Color[2]=255; s->Color[3]=255; }
            if(*texture) Release(*texture); return true;
        }
        s->Width=0; s->Height=0;
    }
    if(*texture) Release(*texture); return false;
}
REIMPL_REPLACE(0x140351bb0,leaf::IconComponentClass_Set_Texture_MW);
std::uintptr_t Initialize_Render_Targets_MW() {
    auto size=*engine::config::Game_Constants_Field<std::int32_t,0x11d8>(); if(size<256) size=256; else if(size>1024) size=1024;
    std::uintptr_t result=0;
    auto replace=[&result](engine::graphics::Startup_Target slot,void* value) {result=engine::graphics::Replace_Startup_Target(slot,value);};
    // Allocate the set together. A failed upgrade must leave room for the original set.
    using namespace engine::graphics;
    const auto water=[&](int edge,bool optional) {
        std::unique_ptr<alD3dRenderTarget> reflection(static_cast<alD3dRenderTarget*>(Create_Render_Target(edge,edge)));
        std::unique_ptr<alD3dRenderTarget> refraction(static_cast<alD3dRenderTarget*>(Create_Render_Target(edge,edge)));
        std::unique_ptr<alD3dDepthBuffer> depth(static_cast<alD3dDepthBuffer*>(Create_Depth_Buffer(edge,edge)));
        if (optional && (!reflection || !refraction || !depth)) return false;
        std::fprintf(stderr,"Water targets: stock=%d selected=%d ready=%d\n",size,edge,int(reflection && refraction && depth));
        replace(Startup_Target::Reflection,reflection.release());
        replace(Startup_Target::Refraction,refraction.release());
        replace(Startup_Target::Depth,depth.release());
        return true;
    };
    if (!Enhanced_Water() || size>=1024 || !water(1024,true)) water(size,false);
    replace(engine::graphics::Startup_Target::Cube,engine::graphics::Create_Cube_Render_Target(128));
    replace(engine::graphics::Startup_Target::Cube_Depth,engine::graphics::Create_Depth_Buffer(128,128)); return result;
}
REIMPL_REPLACE(0x14035c9c0,leaf::Initialize_Render_Targets_MW);
bool TacticalAIManagerClass_Create_Products_MW(void* self,std::int32_t mode,void* owner) {
    auto* s=static_cast<AIManager*>(self); s->Mode=mode; s->Owner=owner;
    // TacticalAIManagerClass slots 4..9: 1405f52e0,1405f5230,1405f5360,
    // 1405f51e0,1405f52b0,1405f5390; all take only self and return objects.
    for(std::size_t i=0;i<6;++i) { void* product=Slot<void*(*)(void*)>(self,i+4)(self); s->Products[i]=product; if(!product) return false; }
    return true;
}
REIMPL_REPLACE(0x1405f55f0,leaf::TacticalAIManagerClass_Create_Products_MW);
std::uint32_t TeamLocomotorBehaviorClass_All_Ready_MW(void* self) { return TeamPredicate(self,52); }
REIMPL_REPLACE(0x14062fc70,leaf::TeamLocomotorBehaviorClass_All_Ready_MW);
std::uint32_t TeamLocomotorBehaviorClass_All_Enabled_MW(void* self) { return TeamPredicate(self,68); }
REIMPL_REPLACE(0x1406305a0,leaf::TeamLocomotorBehaviorClass_All_Enabled_MW);
std::uintptr_t TeamLocomotorBehaviorClass_Pop_Queued_MW(void* self,std::int32_t marker) {
    leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches(self,marker);
    // LocomotorBehaviorClass slot 46: 14042cba0, folded Fleet 14017dc70.
    auto result=Slot<Result>(self,46)(self); if(!(result&255)) return result;
    void* team=Interface(static_cast<Behavior*>(self)->Owner,0x16); if(!team) return 0;
    auto count=collision::Interface_Member_Count(team); result=static_cast<std::uint32_t>(count);
    for(std::int32_t i=0;i<count;) {
        void* member=collision::Interface_Member_At(team,i);
        if(member) { void* locomotor=Interface(member,1); if(locomotor&&Slot<bool(*)(void*)>(locomotor,68)(locomotor)) {
            // Locomotor slot 43: queue marker int32, 14042ce30/14061e3d0/
            // 1406255d0/140639b20/14063c2f0, and folded no-op 14001fa90.
            Slot<std::uintptr_t(*)(void*,std::int32_t)>(locomotor,43)(locomotor,0);
        } }
        ++i; count=collision::Interface_Member_Count(team); result=static_cast<std::uint32_t>(count);
    }
    return result;
}
REIMPL_REPLACE(0x14062fd50,leaf::TeamLocomotorBehaviorClass_Pop_Queued_MW);
bool CombatantBehaviorClass_Has_Active_Member_MW(void* self) {
    auto* owner=static_cast<GameObject*>(static_cast<Behavior*>(self)->Owner);
    if(!owner||owner->Type->Inactive||owner->Marker==255) return false;
    auto* team=static_cast<Behavior*>(Interface(owner,5)); if(team) AddRef(team);
    // Original dereferences team even when interface 5 is absent.
    using CountFn=std::uint32_t(*)(void*,void*); using AtFn=void*(*)(void*,void*,std::uint32_t);
    auto count=reimpl::original<CountFn>(0x1404f3ba0)(team,team->Owner);
    for(std::uint32_t i=0;i<count;) {
        auto* member=static_cast<GameObject*>(reimpl::original<AtFn>(0x1404f3b80)(team,team->Owner,i));
        if(member) { void* combatant=Interface(member,0x13); if(combatant) {
            AddRef(combatant);
            // CombatantBehaviorClass slot 29 = 140638930, returns GameObjectTypeClass*.
            void* type=Slot<void*(*)(void*)>(combatant,29)(combatant);
            const float value=Get_Type_Scaled_Value_MC(type);
            if(value>0.0f&&!member->Type->Inactive) { Release(combatant); Release(team); return true; }
            Release(combatant);
        } }
        ++i; count=reimpl::original<CountFn>(0x1404f3ba0)(team,team->Owner);
    }
    Release(team); return false;
}
REIMPL_REPLACE(0x140638430,leaf::CombatantBehaviorClass_Has_Active_Member_MW);

}
