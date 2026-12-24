#include "game/video/playback.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
// leaf_nw: descriptive names are used where original names are unknown.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p, std::size_t n) { return (*reinterpret_cast<F* const*>(p))[n]; }
using GetHeap = HANDLE (WINAPI*)();
HANDLE Heap() { return (*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Free(void* p, std::uint32_t flags) {
    if (flags & 0x80000000u) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,p);
    else reimpl::call<void>(0x140769c94,p);
}
void* Allocate(std::uint64_t n, std::uint64_t stride, bool heap) {
    const auto bytes=n*stride;
    if(heap) return (*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,static_cast<SIZE_T>(bytes));
    return reimpl::call<void*>(0x140769c9c,n>UINT64_MAX/stride?UINT64_MAX:bytes);
}
std::int32_t Capacity(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
// DynamicVectorClass layout, evidenced by all three allocation routines.
template<class T> struct Vector { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(Vector<void*>,VTable,0); FIELD(Vector<void*>,Data,8); FIELD(Vector<void*>,Count,0x10); FIELD(Vector<void*>,Flags,0x14);
// 14004ad70 initializes precisely the pointer at +0xc and pair at +0x20.
#pragma pack(push,4)
struct Record64 { std::uint64_t Key; std::uint32_t Value; std::uint64_t Link; std::uint8_t Unknown14[4]; std::uint64_t Payload; std::uint32_t Pair[4]; std::uint64_t Tail[2]; };
#pragma pack(pop)
FIELD(Record64,Key,0); FIELD(Record64,Value,8); FIELD(Record64,Link,0xc); FIELD(Record64,Payload,0x18); FIELD(Record64,Pair,0x20); FIELD(Record64,Tail,0x30); static_assert(sizeof(Record64)==0x40);
// 1405297f0 defaults and 140529bb5 member assignment. Padding is not copied.
struct Record72 {
    std::uint8_t Enabled,Selected; std::uint8_t Unknown02[2];
    std::int32_t Id,Delay,Value,Index; std::uint8_t Unknown14[4];
    void* Object; std::uint8_t Flag; std::uint8_t Unknown21[3];
    std::uint32_t Values[7]; std::uint8_t Active; std::uint8_t Unknown41[7];
};
FIELD(Record72,Enabled,0); FIELD(Record72,Selected,1); FIELD(Record72,Id,4); FIELD(Record72,Delay,8); FIELD(Record72,Value,0xc); FIELD(Record72,Index,0x10); FIELD(Record72,Object,0x18); FIELD(Record72,Flag,0x20); FIELD(Record72,Values,0x24); FIELD(Record72,Active,0x40); static_assert(sizeof(Record72)==0x48);
void Initialize(Record64& r) { r.Link=0; r.Pair[0]=0; r.Pair[1]=0; r.Pair[2]=0; r.Pair[3]=0; }
void Initialize(Record72& r) { r.Enabled=0; r.Selected=0; r.Id=-1; r.Delay=500; r.Index=-1; r.Object=nullptr; r.Flag=0; r.Active=1; }
void Copy(Record64& d,const Record64& s) {
    d.Key=s.Key; d.Value=s.Value;
    // Link is read as two dwords in the original; the surrounding padding remains untouched.
    d.Link=s.Link; d.Payload=s.Payload;
    for(int i=0;i<4;++i) d.Pair[i]=s.Pair[i];
    d.Tail[0]=s.Tail[0]; d.Tail[1]=s.Tail[1];
}
void Copy(Record72& d,const Record72& s) {
    d.Enabled=s.Enabled; d.Selected=s.Selected; d.Id=s.Id; d.Delay=s.Delay; d.Value=s.Value; d.Index=s.Index;
    d.Object=s.Object; d.Flag=s.Flag; for(int i=0;i<7;++i) d.Values[i]=s.Values[i]; d.Active=s.Active;
}
template<class T> void Resize(Vector<T>* v,std::int32_t n,std::uint8_t set_count,std::uint8_t copy) {
    if(!n) foundation::free_dynamic_vector_storage(v);
    else {
        T* old=v->Data; const bool heap=(v->Flags&0x80000000u)!=0;
        T* data;
        if(old && heap) data=static_cast<T*>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,old,static_cast<SIZE_T>(static_cast<std::int64_t>(n)*sizeof(T))));
        else {
            data=static_cast<T*>(Allocate(static_cast<std::uint64_t>(static_cast<std::int64_t>(n)),sizeof(T),heap));
            if(!heap && data) for(std::uint64_t i=0;i<static_cast<std::uint64_t>(static_cast<std::int64_t>(n));++i) Initialize(data[i]);
            if(old) {
                if(copy) {
                    const std::int32_t cap=Capacity(v->Flags); const auto count=n<cap?n:cap;
                    for(std::int32_t i=0;i<count;++i) Copy(data[i],v->Data[i]);
                }
                reimpl::call<void>(0x140769c94,v->Data);
            }
        }
        v->Data=data; v->Flags=(v->Flags&0x80000000u)|(static_cast<std::uint32_t>(n)&0x7fffffffu);
        v->Count=old?(v->Count<n?v->Count:n):0;
    }
    if(set_count) v->Count=Capacity(v->Flags);
}
// Selection owner: the vector assigned at +0x40 in 140038720.
struct Selection { std::uint8_t Unknown00[0x40]; Vector<void*> Objects; };
FIELD(Selection,Objects,0x40);
struct Manager { std::uint8_t Unknown00[0x18]; void* Filter; };
FIELD(Manager,Filter,0x18);
// TextureRectClass ctor 140260490, vtable 14084ec88; slot 5: 14026f7d0.
struct Texture { void* VTable; std::uint8_t Unknown08[0x88]; };
FIELD(Texture,VTable,0); static_assert(sizeof(Texture)==0x90);
struct TextureRange { Texture* First; Texture* Last; Texture* End; };
FIELD(TextureRange,First,0); FIELD(TextureRange,Last,8); FIELD(TextureRange,End,0x10);
std::uint64_t TextureCount(const TextureRange& v) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(v.Last)-reinterpret_cast<std::intptr_t>(v.First))/0x90); }
// GUIGadgetTrackbarSliderClass ctor 1401d49e0, receiver fields in 1401d7af0.
struct Slider { std::uint8_t Unknown00[0x79]; std::uint8_t Visible; std::uint8_t Unknown7a[0x66]; TextureRange Pieces; Texture Left,Middle,Right,Fourth,Fifth; };
FIELD(Slider,Visible,0x79); FIELD(Slider,Pieces,0xe0); FIELD(Slider,Left,0xf8); FIELD(Slider,Middle,0x188); FIELD(Slider,Right,0x218); FIELD(Slider,Fourth,0x2a8); FIELD(Slider,Fifth,0x338);
std::uintptr_t White(Texture* p,std::int32_t alpha) {
    // TextureRectClass slot 5 returns residual RAX; ignored by the caller.
    auto fn=Slot<std::uintptr_t(*)(void*,const float*)>(p,5);
    float color[4]; auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,alpha);
    const auto result=fn(p,value);  return result;
}
// Constructor 14027bb50: shift table, vector and 256 RAMFileClass objects.
struct ShiftTable { std::uint8_t Bytes[0xc08]; };
struct RamFile { alignas(8) std::uint8_t Bytes[0xa0]; };
struct ShiftOwner {
    std::uint8_t Unknown00[0x44]; std::int32_t State; std::uint8_t Unknown48[0xc]; ShiftTable Table;
    std::uint8_t Unknownc5c[4]; Vector<void*> Tables; void* Lookup;
    std::uint8_t Unknownc80[0x10]; RamFile Files[256]; std::uint8_t Unknownac90[0x424]; std::uint8_t Ready;
};
FIELD(ShiftOwner,State,0x44); FIELD(ShiftOwner,Table,0x54); FIELD(ShiftOwner,Tables,0xc60); FIELD(ShiftOwner,Lookup,0xc78); FIELD(ShiftOwner,Files,0xc90); FIELD(ShiftOwner,Ready,0xb0b4);
// BlackMarketAbilityClass; strings/vectors verified by 14061b0e0.
struct BlackMarket {
    std::uint8_t Unknown00[0x18]; game_stl::String Name; std::uint8_t Unknown38[4]; std::int32_t Mode;
    std::uint8_t Unknown40; std::uint8_t Despawn; std::uint8_t Unknown42[0x136]; Vector<float> Minimum,Maximum;
};
FIELD(BlackMarket,Name,0x18); FIELD(BlackMarket,Mode,0x3c); FIELD(BlackMarket,Despawn,0x41); FIELD(BlackMarket,Minimum,0x178); FIELD(BlackMarket,Maximum,0x190);
}
namespace leaf {
void Filter_Selection_NW(void* self,const void* source,std::uint8_t notify) {
    auto* s=static_cast<Selection*>(self);
    if(!source) { s->Objects.Count=0; return; }
    Vector<void*> temporary; // Copy constructor supplies every field it subsequently reads.
    Copy_Pointer_Vector_BS(&temporary,source);
    std::int32_t count=temporary.Count; void** data=temporary.Data;
    if(count>0) {
        const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        for(std::int32_t i=count-1;i>=0;--i) {
            if(!data[i] || reimpl::original<bool(*)(void*,void*,std::int32_t)>(0x14029c040)((*engine::modes::Manager_Field<Manager*,0x38>())->Filter,data[i],id)!=true) {
                Erase_Pointer_Vector_BP(&temporary,i); data=temporary.Data;
            }
        }
        count=temporary.Count;
    }
    const auto flags=temporary.Flags;
    if(&s->Objects!=&temporary) {
        if(s->Objects.Data) { Free(s->Objects.Data,s->Objects.Flags); s->Objects.Data=nullptr; s->Objects.Count=0; }
        s->Objects.Flags=flags; const auto capacity=Capacity(flags);
        if(capacity) {
            s->Objects.Data=static_cast<void**>(Allocate(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)),8,(flags&0x80000000u)!=0));
            s->Objects.Flags=(s->Objects.Flags&0x80000000u)|(static_cast<std::uint32_t>(capacity)&0x7fffffffu); s->Objects.Count=0;
            for(std::int32_t i=0;i<count;++i) s->Objects.Data[i]=data[i];
            s->Objects.Count=count;
        }
    }
    if(count>0 && notify==1) reimpl::original<void(*)(void*)>(0x140044280)(self);
    if(data) Free(data,flags);
}
REIMPL_REPLACE(0x140038720,leaf::Filter_Selection_NW);
void Resize_Records64_NW(void* self,std::int32_t capacity,std::uint8_t set_count,std::uint8_t copy) { Resize(static_cast<Vector<Record64>*>(self),capacity,set_count,copy); }
REIMPL_REPLACE(0x14004acd0,leaf::Resize_Records64_NW);
void Resize_Records72_NW(void* self,std::int32_t capacity,std::uint8_t set_count,std::uint8_t copy) { Resize(static_cast<Vector<Record72>*>(self),capacity,set_count,copy); }
REIMPL_REPLACE(0x140529740,leaf::Resize_Records72_NW);
// Native startup monitor selection: render/window_platform.cpp.
std::uintptr_t GUIGadgetTrackbarSliderClass_Set_Visible_NW(void* self,std::uint8_t visible) {
    auto* s=static_cast<Slider*>(self); s->Visible=visible; const std::int32_t alpha=visible?255:0;
    White(&s->Right,alpha); White(&s->Middle,alpha); White(&s->Fourth,alpha); White(&s->Fifth,alpha);
    for(std::uint32_t i=0;i<TextureCount(s->Pieces);++i) White(s->Pieces.First+i,alpha);
    return White(&s->Left,alpha);
}
REIMPL_REPLACE(0x1401d7af0,leaf::GUIGadgetTrackbarSliderClass_Set_Visible_NW);
void* Construct_Shift_Table_Owner_NW(void* self) {
 return engine::simulation::Construct_Synchronizer(self);
}
REIMPL_REPLACE(0x14027bb50,leaf::Construct_Shift_Table_Owner_NW);
std::uintptr_t BlackMarketAbilityClass_Validate_NW(void* self) {
    auto* s=static_cast<BlackMarket*>(self);Validate_Special_Ability_NT(self);
    const bool first=Validate_Respawn_Times_CS(self,&s->Minimum,"Min_Respawn_Time_Per_Tech_Level");
    const bool second=Validate_Respawn_Times_CS(self,&s->Maximum,"Max_Respawn_Time_Per_Tech_Level");
    std::uintptr_t result=second;bool clear=!first||!second;
    if(!clear) {
        result=reinterpret_cast<std::uintptr_t>(s->Maximum.Data);
        for(int i=0;i<5;++i) {
            if(s->Minimum.Data[i]>s->Maximum.Data[i]) {
                const auto text=std::string("Error: (%s) Min Respawn Time cannot be greater than Max Respawn Time!\nCheck the value for Tech Level ")+std::to_string(i+1)+".";
                engine::abilities::Warn(text.c_str(),s->Name.c_str());result=0;clear=true;break;
            }
            result+=4;
        }
    }
    if(clear) {
        for(auto* vector:{&s->Minimum,&s->Maximum})if(vector->Data) {
            if(vector->Flags&0x80000000u)result=static_cast<std::uint32_t>((*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,vector->Data));
            else {game_stl::Game_Delete(vector->Data,0);result=0;}
            vector->Flags&=0x80000000u;vector->Data=nullptr;vector->Count=0;
        }
    }
    if(s->Mode!=6){engine::abilities::Warn("Error: (%s) The only currently supported Activation_Style is Ground_Activated.",s->Name.c_str());result=0;s->Mode=6;}
    if(!s->Despawn){engine::abilities::Warn("Error: (%s) The Black Market ability must cause the owner to despawn.",s->Name.c_str());result=0;s->Despawn=1;}
    return result;
}
REIMPL_REPLACE(0x14061b0e0,leaf::BlackMarketAbilityClass_Validate_NW);
} // namespace leaf

namespace {
// DrawTextClass and TextureRectClass instances inserted by 14044e5a0.
// Slots 3/5/15: DrawText 14025ba60/14025bbd0/1401cec90;
// TextureRect 14026f300/14026f7d0/1401cec90, all same argument lists.
struct DrawNode { DrawNode* Next; DrawNode* Previous; void* Object; };
FIELD(DrawNode,Next,0); FIELD(DrawNode,Previous,8); FIELD(DrawNode,Object,0x10);
struct PauseOwner { std::uint8_t Unknown00[0x11c]; std::int32_t Paused; };
FIELD(PauseOwner,Paused,0x11c);
void MoveDraw(void* object,float delta) {
    Slot<std::uintptr_t(*)(void*,float,float)>(object,3)(object,0.0f,delta);
}
float Smooth(float low,float high,float value) {
    // The two comiss/jb tests send unordered values to interpolation.
    if(low>=value) return 0.0f;
    if(value>=high) return 1.0f;
    const float t=(value-low)/(high-low); const float square=t*t;
    return (3.0f-t*2.0f)*square;
}
// std::wstring_convert<codecvt_utf8<wchar_t>>: ctor 14056d1f0.
struct Converter {
    void* VTable; void* Facet; std::uint8_t Unknown10[8]; void* Locale;
    game_stl::String Narrow; game_stl::WString Wide; std::uint64_t Converted;
    std::uint16_t StateWord; std::uint8_t StateByte; std::uint8_t Unknown6b[5]; std::uint64_t Count;
};
FIELD(Converter,VTable,0); FIELD(Converter,Facet,8); FIELD(Converter,Locale,0x18); FIELD(Converter,Narrow,0x20); FIELD(Converter,Wide,0x40); FIELD(Converter,Converted,0x60); FIELD(Converter,StateWord,0x68); FIELD(Converter,StateByte,0x6a); FIELD(Converter,Count,0x70);
struct CvtVector { std::uint8_t Data[0x2c]; };
static_assert(sizeof(CvtVector)==0x2c);
struct Utf8Facet { void* VTable; std::int32_t References; std::uint8_t Unknown0c[4]; CvtVector Conversion; std::uint8_t Unknown3c[4]; };
FIELD(Utf8Facet,VTable,0); FIELD(Utf8Facet,References,8); FIELD(Utf8Facet,Conversion,0x10); static_assert(sizeof(Utf8Facet)==0x40);
struct LocaleText { char* Data; union { std::uint8_t Flag; std::uint16_t FlagWord; }; std::uint8_t Unknown0a[6]; };
FIELD(LocaleText,Data,0); FIELD(LocaleText,Flag,8);
struct LocaleInfo { std::uint64_t Lock; LocaleText Text[6]; std::uint8_t Unknown68[8]; };
FIELD(LocaleInfo,Lock,0); FIELD(LocaleInfo,Text,8); static_assert(sizeof(LocaleInfo)==0x70);
struct LocaleImpl { std::uint8_t Unknown00[0x20]; std::int32_t Category; std::uint8_t Unknown24[4]; char* Name; };
FIELD(LocaleImpl,Category,0x20); FIELD(LocaleImpl,Name,0x28);
// std::locale::_Locimp and std::locale::facet slots 1/2:
// 1405822d0 increments; 1405822a0 returns this when decremented to zero.
void ReleaseLocale(void* object) {
    auto* dead=Slot<void*(*)(void*)>(object,2)(object);
    if(dead) Slot<void*(*)(void*,std::uint32_t)>(dead,0)(dead,1);
}
}
namespace leaf {
void Update_Loading_Drawables_NW() {
    const auto now=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    auto* pause=*engine::video::Field<PauseOwner*,0x140b30690>();
    if(pause && pause->Paused) { *engine::video::Field<std::uint32_t,0x140b3069c>()=now; return; }
    const auto elapsed=now-*engine::video::Field<std::uint32_t,0x140b3069c>();
    *engine::video::Field<std::uint32_t,0x140b3069c>()=now;
    auto& phase=*engine::video::Field<float,0x140b306d8>();
    phase=phase+*engine::config::Game_Constants_Field<float,0x118b4>()*(static_cast<float>(elapsed)/1000.0f);
    const auto rate=leaf::Read_Second_Of_Zeroed_Pair();
    const float step=1.0f/static_cast<float>(rate);
    if(!(step>=phase)) return;
    phase=phase+step;
    for(auto* node=(*engine::video::Field<DrawNode*,0x140b306f8>())->Next;node!=*engine::video::Field<DrawNode*,0x140b306f8>();node=node->Next) {
        MoveDraw(node->Object,-step); Slot<float(*)(void*)>(node->Object,15)(node->Object);
    }
    for(auto* node=(*engine::video::Field<DrawNode*,0x140b30708>())->Next;node!=*engine::video::Field<DrawNode*,0x140b30708>();) {
        void* object=node->Object; MoveDraw(object,-step); const float y=Slot<float(*)(void*)>(object,15)(object);
        const float edge=*engine::config::Game_Constants_Field<float,0x11910>();
        float alpha;
        if(edge>y) alpha=0.0f;
        else if(edge*2.0f>y) alpha=Smooth(edge,edge*2.0f,y);
        else if(1.0f-edge*2.0f>y) alpha=1.0f;
        else alpha=1.0f-Smooth(1.0f-edge*2.0f,1.0f-edge,y);
        float color[4];
        ::Float4_Set_One(color);
        engine::graphics::Store_Four_Floats(color,1.0f,1.0f,1.0f,alpha);
        Slot<std::uintptr_t(*)(void*,const float*)>(object,5)(object,color);
        node=node->Next;
    }
}
REIMPL_REPLACE(0x14044e020,leaf::Update_Loading_Drawables_NW);
void* Construct_Utf8_Converter_NW(void* self) {
    auto* s=static_cast<Converter*>(self); reimpl::use_original_vtable(s,0x1408a23d0);
    s->Locale=reimpl::call<void*>(0x1407410dc,std::uint8_t{1});
    s->Narrow.Pointer=nullptr; s->Narrow.Size=0; s->Narrow.Capacity=15;
    s->Wide.Pointer=nullptr; s->Wide.Size=0; s->Wide.Capacity=7; s->StateWord=0; s->StateByte=0;
    auto* facet=static_cast<Utf8Facet*>(reimpl::call<void*>(0x140769c58,std::uint64_t{0x40}));
    LocaleImpl* locale;
    if(facet) {
        facet->References=0; reimpl::use_original_vtable(facet,0x14089a438);
        LocaleInfo info; // Original frame: rsp+0x20 through rsp+0x90, before _Cvtvec.
        reimpl::call<void>(0x140740b0c,&info.Lock,std::int32_t{0});
        for(auto& text:info.Text) { text.Data=nullptr; text.Flag=0; }
        info.Text[2].FlagWord=0; info.Text[3].FlagWord=0;
        reimpl::call<void>(0x140741250,&info,reimpl::at<const char>(0x140879944));
        CvtVector conversion;
        auto* cvt=reimpl::call<CvtVector*>(0x140740bb8,&conversion);
        std::memcpy(&facet->Conversion,cvt,sizeof(CvtVector));
        reimpl::call<void>(0x1407412bc,&info);
        for(int i=5;i>=0;--i) { if(info.Text[i].Data) reimpl::call<void>(0x1407864b8,info.Text[i].Data); info.Text[i].Data=nullptr; }
        reimpl::call<void>(0x140740b84,&info.Lock);
        reimpl::use_original_vtable(facet,0x1408a2378); s->Converted=0; s->Facet=facet;
        locale=reimpl::call<LocaleImpl*>(0x1407412d8,s->Locale);
        auto id=*reimpl::at<std::uintptr_t>(0x140b3b600);
        if(!id) {
            std::uint64_t lock; reimpl::call<void>(0x140740b0c,&lock,std::int32_t{0});
            if(!*reimpl::at<std::uintptr_t>(0x140b3b600)) {
                const auto next=++*reimpl::at<std::int32_t>(0x140b3b5c0);
                *reimpl::at<std::uintptr_t>(0x140b3b600)=static_cast<std::uintptr_t>(static_cast<std::int64_t>(next));
            }
            reimpl::call<void>(0x140740b84,&lock); id=*reimpl::at<std::uintptr_t>(0x140b3b600);
        }
        reimpl::call<void>(0x140745d30,locale,facet,id); locale->Category=0;
        const char* name=reimpl::at<const char>(0x14080272c);
        if(locale->Name!=name) {
            if(locale->Name) reimpl::call<void>(0x1407864b8,locale->Name);
            locale->Name=nullptr;
            const char* end=name; do { ++end; } while(*end);
            const auto length=static_cast<std::size_t>(end-name);
            locale->Name=reimpl::call<char*>(0x1407864cc,length+1);
            if(locale->Name) reimpl::call<void*>(0x14076bd80,locale->Name,name,length+1);
        }
    } else { s->Converted=0; s->Facet=nullptr; locale=reimpl::call<LocaleImpl*>(0x1407412d8,s->Locale); }
    if(s->Locale!=locale) { ReleaseLocale(s->Locale); s->Locale=locale; Slot<void(*)(void*)>(locale,1)(locale); }
    if(locale) ReleaseLocale(locale);
    s->Count=0; return self;
}
REIMPL_REPLACE(0x14056d1f0,leaf::Construct_Utf8_Converter_NW);
}

namespace {
// GUIGadgetListboxClass ctor 1401cad80, drawables constructed in 1401cc020:
// row header +8 is TextureRectClass; cells +48 are DrawTextClass or
// TeletypeTextClass (14025b070/140278010). Both text classes use slot 8
// 14025bc50, (this,float); DrawPrimitive/TextureRect use 1401d14a0.
struct Primitive { void* VTable; std::uint8_t Unknown08[0x38]; };
FIELD(Primitive,VTable,0); static_assert(sizeof(Primitive)==0x40);
struct Cell { std::uint8_t Unknown00[0x48]; void* Text; };
FIELD(Cell,Text,0x48); static_assert(sizeof(Cell)==0x50);
struct Row { std::uint8_t Unknown00[8]; Texture Header; Cell* First; Cell* Last; Cell* End; };
FIELD(Row,Header,8); FIELD(Row,First,0x98); FIELD(Row,Last,0xa0); FIELD(Row,End,0xa8);
struct Listbox {
    std::uint8_t Unknown00[0xa8]; Row** First; Row** Last; Row** End; std::uint8_t Unknownc0[0x30];
    TextureRange Pieces; Primitive Highlight,Selection;
};
FIELD(Listbox,First,0xa8); FIELD(Listbox,Last,0xb0); FIELD(Listbox,End,0xb8); FIELD(Listbox,Pieces,0xf0); FIELD(Listbox,Highlight,0x108); FIELD(Listbox,Selection,0x148);
std::uint64_t Rows(const Listbox* s) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(s->Last)-reinterpret_cast<std::intptr_t>(s->First))>>3); }
std::uint64_t Cells(const Row* r) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(r->Last)-reinterpret_cast<std::intptr_t>(r->First))/0x50); }
void ScaleDrawable(void* p,float scale) { Slot<std::uintptr_t(*)(void*,float)>(p,8)(p,scale); }
}
namespace leaf {
std::uintptr_t GUIGadgetListboxClass_Set_Scale_NW(void* self,float scale) {
    auto* s=static_cast<Listbox*>(self);
    for(std::uint32_t i=0;i<TextureCount(s->Pieces);++i) ScaleDrawable(s->Pieces.First+i,scale);
    ScaleDrawable(&s->Highlight,scale); ScaleDrawable(&s->Selection,scale);
    for(std::uint32_t i=0;i<Rows(s);++i) {
        ScaleDrawable(&s->First[i]->Header,scale);
        for(std::uint32_t j=0;j<Cells(s->First[i]);++j) {
            void* text=s->First[i]->First[j].Text; if(text) ScaleDrawable(text,scale);
        }
    }
    return Rows(s); // The final mov/sub/sar sequence leaves this count in RAX.
}
REIMPL_REPLACE(0x1401d14b0,leaf::GUIGadgetListboxClass_Set_Scale_NW);
}
