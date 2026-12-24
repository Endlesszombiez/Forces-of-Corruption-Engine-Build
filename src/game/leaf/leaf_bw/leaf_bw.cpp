#include "game/modes/manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/mesh_queries.hpp"
#include "game/net/packet_filter.hpp"
// Original names unknown. Exact FoC x64 routines; evidence accompanies this file.
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/static_templates.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <list>
#include <vector>
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"

namespace {
struct Vec3 { float X, Y, Z; };
struct Transform { float M[3][4]; };
static_assert(sizeof(Transform)==0x30);
struct CameraState { std::uint8_t Pad[0x84]; Transform View; float Projection[4][4]; };
static_assert(offsetof(CameraState,View)==0x84);
static_assert(offsetof(CameraState,Projection)==0xb4);
struct Camera { std::uint8_t Pad[0x40]; CameraState* State; };
static_assert(offsetof(Camera,State)==0x40);
struct Stream { std::uint8_t Pad[8]; void* Handle; std::uint8_t Pad10[0x18]; bool IndividuallyPaused; bool GloballyPaused; };
static_assert(offsetof(Stream,IndividuallyPaused)==0x28);
struct Audio { void* Driver; bool Enabled; std::uint8_t Pad9[3]; std::int32_t PauseCount; std::uint8_t Pad10[8]; std::list<Stream*> Streams; };
static_assert(offsetof(Audio,Streams)==0x18);
struct Packet { std::uint8_t Pad[0x80]; std::int32_t Sequence; };
struct PacketQueue { std::uint8_t Pad[0x20]; std::list<Packet*> Packets; std::uint8_t Pad30[0x3c]; std::uint32_t NextSequence; std::uint8_t Pad70[0x20]; CRITICAL_SECTION Lock; };
static_assert(offsetof(PacketQueue,NextSequence)==0x6c);
static_assert(offsetof(PacketQueue,Lock)==0x90);
struct Child { std::uint8_t Pad[0x38]; void* Owner; };
struct ChildOwner { std::uint8_t Pad[0x70]; DynamicVectorClass<Child*> Children; };
static_assert(offsetof(ChildOwner,Children)==0x70);
struct LightState { std::uint8_t Pad[0xa8]; float Yaw[3]; float Pitch[3]; Vec3 Direction[3]; std::uint8_t Tail[0xb4]; };
static_assert(offsetof(LightState,Direction)==0xc0);
static_assert(sizeof(LightState)==0x198);
struct LightOutput { std::uint8_t Pad[0x1d8]; Vec3 Direction; };
struct LightOwner { std::uint8_t Pad[0x80]; LightOutput* Output; std::uint8_t Pad88[8]; LightState* States; std::uint8_t Pad98[8]; std::int32_t CurrentState; };
static_assert(offsetof(LightOwner,CurrentState)==0xa0);
struct UIEntryOwner { std::uint8_t Pad[0x560]; DynamicVectorClass<void*> Entries; void* Extra[3]; void* Current; std::uint8_t Pad598[9]; std::uint8_t Flags[2]; };
static_assert(offsetof(UIEntryOwner,Extra)==0x578);
static_assert(offsetof(UIEntryOwner,Flags)==0x5a1);
struct OptionItem { void* Unknown; void* Type; };
struct ProductionEntry { void* Key; std::uint64_t Unknown8; OptionItem* Items; std::uint32_t Count; std::uint32_t Unknown1c; std::uint64_t Unknown20; };
static_assert(sizeof(ProductionEntry)==0x28);
static_assert(offsetof(ProductionEntry,Count)==0x18);
struct ProductionOwner { std::uint8_t Pad[0x9b8]; std::vector<ProductionEntry> Normal; std::vector<ProductionEntry> Alternate; };
static_assert(offsetof(ProductionOwner,Alternate)==0x9d0);
struct TierEntry { std::uint64_t Unknown; void* Key; std::uint32_t Value; std::uint32_t Unknown14; };
static_assert(sizeof(TierEntry)==0x18);
struct TierOwner { std::uint8_t Pad[0xad0]; std::vector<TierEntry> Tiers[6]; };
static_assert(offsetof(TierOwner,Tiers)==0xad0);
struct TypeStats { std::uint8_t Pad[0xa8]; bool LimitProgress; std::uint8_t PadA9[0x22b7]; std::uint32_t Capacity; std::uint8_t Pad2364[0x48]; std::uint32_t Cost; };
static_assert(offsetof(TypeStats,Capacity)==0x2360);
static_assert(offsetof(TypeStats,Cost)==0x23ac);
struct Object;
struct Members { std::uint8_t Pad[0x18]; DynamicVectorClass<Object*> Objects; };
struct ModifierFlag { std::uint8_t Pad[0x4d]; std::uint8_t Enabled; };
struct Modifier { std::uint8_t Pad[0x20]; ModifierFlag* Flag; };
struct Object { std::uint8_t Pad[0xf8]; Members* Contained; std::uint8_t Pad100[0x198]; TypeStats* Type; std::uint8_t Pad2a0[0x30]; DynamicVectorClass<Modifier*>* Modifiers; };
static_assert(offsetof(Object,Type)==0x298);
static_assert(offsetof(Object,Modifiers)==0x2d0);
float Sin_Original(float a) { std::uint32_t b; std::memcpy(&b,&a,4); return (b&0x7f800000)>0x1d000000 ? foundation::Sine(a) : a; }
float Cos_Original(float a) { std::uint32_t b; std::memcpy(&b,&a,4); return (b&0x7f800000)>0x1d000000 ? foundation::Cosine(a) : 1.0f; }
std::vector<ProductionEntry>& Options(ProductionOwner* p) {
    const auto mode=static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    return mode==1 || *engine::modes::Manager_Field<std::uint8_t,0xb0>()==1 ? p->Alternate : p->Normal;
}
}
namespace leaf {

void Invert_Uniform_Scale_Transform_BW(const void* source,void* target){engine::graphics::Invert_Query_Transform(source,target);}
void Insert_Child_After_BW(void* ptr,void* child_ptr,void* after) {
 engine::ui::Insert_UI_Primitive_After(ptr,child_ptr,after);
}
REIMPL_REPLACE(0x14025c100, Insert_Child_After_BW);
bool Project_World_Point_BW(void* ptr, const void* point, float* sx, float* sy, bool* front) {
    const auto* s=static_cast<Camera*>(ptr)->State; const auto& v=*static_cast<const Vec3*>(point);
    const auto& m=s->View.M; const auto& p=s->Projection;
    const float x=(v.Y*m[0][1]+v.X*m[0][0])+(v.Z*m[0][2]+m[0][3]);
    const float y=(v.Y*m[1][1]+v.X*m[1][0])+(v.Z*m[1][2]+m[1][3]);
    const float z=(v.Y*m[2][1]+v.X*m[2][0])+(v.Z*m[2][2]+m[2][3]);
    const float reciprocal=1.0f/((y*p[3][1]+x*p[3][0])+(z*p[3][2]+p[3][3]));
    const float px=((y*p[0][1]+x*p[0][0])+(z*p[0][2]+p[0][3]))*reciprocal;
    const float py=((y*p[1][1]+x*p[1][0])+(z*p[1][2]+p[1][3]))*reciprocal;
    if(sx) *sx=(px+1.0f)*0.5f;
    if(sy) *sy=0.5f-py*0.5f;
    if(front) *front=z>0.0f;
    return px>=-1.0f && px<=1.0f && py<=1.0f && py>=-1.0f;
}
REIMPL_REPLACE(0x140261e40, Project_World_Point_BW);
void Set_Light_Direction_Angles_BW(void* ptr, std::int32_t light, float yaw, float pitch, std::int32_t state) {
    auto* o=static_cast<LightOwner*>(ptr); if(state<0) state=o->CurrentState;
    auto& s=o->States[state]; s.Yaw[light]=yaw; s.Pitch[light]=pitch;
    const float sy=Sin_Original(yaw),cy=Cos_Original(yaw);
    const float complement=1.5707963705062866f-pitch;
    const float sp=Sin_Original(complement),cp=Cos_Original(complement);
    s.Direction[light]={sy*sp,-(sp*cy),cp};
    // Original always copies light zero to the renderer, regardless of light argument.
    o->Output->Direction=s.Direction[0];
}
REIMPL_REPLACE(0x140276d80, Set_Light_Direction_Angles_BW);
void Rotate_Transform_X_BW(void* ptr, float angle) {
    auto* m=static_cast<Transform*>(ptr); const float s=Sin_Original(angle),c=Cos_Original(angle);
    for(auto& r:m->M) { const float y=r[1],z=r[2]; r[2]=z*c-y*s; r[1]=y*c+z*s; }
}
REIMPL_REPLACE(0x1402cf8d0, Rotate_Transform_X_BW);
void Clear_UI_Entries_BW(void* ptr) {
    auto* o=static_cast<UIEntryOwner*>(ptr);
    for(int i=0;i<o->Entries.ActiveCount;++i) if(auto* e=o->Entries.Vector[i]) {
        leaf::Destroy_Text_Button_VM(e); game_stl::Game_Delete(e,std::uint32_t{0x7e8});
    }
    foundation::free_dynamic_vector_storage(&o->Entries);
    for(auto& e:o->Extra) if(e) { leaf::Destroy_Text_Button_VM(e); game_stl::Game_Delete(e,std::uint32_t{0x7e8}); e=nullptr; }
    o->Current=nullptr;
    // Original word store clears exactly bytes +5a1 and +5a2.
    o->Flags[0]=0;
    o->Flags[1]=0;
}
REIMPL_REPLACE(0x1402e7620, Clear_UI_Entries_BW);
std::uint64_t Production_Option_Count_BW(void* ptr, void* key) {
    auto& entries=Options(static_cast<ProductionOwner*>(ptr));
    if(!key) return entries.size();
    const auto count=static_cast<std::int32_t>(entries.size());
    for(std::int32_t i=0;i<count;++i) if(entries[i].Key==key) return entries[i].Count;
    return 0;
}
REIMPL_REPLACE(0x140372c10, Production_Option_Count_BW);
std::uint32_t Find_Tier_Value_BW(void* ptr, std::uint32_t tier, void* key) {
    auto* o=static_cast<TierOwner*>(ptr); if(tier>5) return 0;
    int i=static_cast<int>(tier); while(i>=0 && o->Tiers[i].empty()) --i;
    if(i<0) return 0;
    for(const auto& e:o->Tiers[i]) if(e.Key==key) return e.Value;
    return 0;
}
REIMPL_REPLACE(0x140373d30, Find_Tier_Value_BW);
void* Production_Option_At_BW(void* ptr, void* key, std::int32_t index) {
    auto& entries=Options(static_cast<ProductionOwner*>(ptr));
    const auto count=static_cast<std::int32_t>(entries.size());
    for(std::int32_t i=0;i<count;++i) if(entries[i].Key==key) return entries[i].Items[index].Type;
    return nullptr;
}
REIMPL_REPLACE(0x140374420, Production_Option_At_BW);
std::uint32_t Remaining_Capacity_BW(void* ptr) {
    auto* o=static_cast<Object*>(ptr); std::uint32_t used=0;
    if(o->Contained && reinterpret_cast<std::uintptr_t>(o->Contained)!=std::uintptr_t(-0x18)) {
        auto& v=o->Contained->Objects;
        for(int i=0;i<v.ActiveCount;++i) { auto* t=v.Vector[i]->Type;
            if(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x65,-1)) used+=t->Cost;
        }
    }
    return o->Type->Capacity-used;
}
REIMPL_REPLACE(0x1403954b0, Remaining_Capacity_BW);
float Get_Clamped_Progress_BW(void* ptr) {
    auto* o=static_cast<Object*>(ptr); const float base=static_cast<float>(leaf::Get_Speed_Fraction_RN(o));
    if(o->Modifiers && o->Modifiers->ActiveCount>0) {
        int count=0; auto& v=*o->Modifiers;
        for(int i=0;i<v.ActiveCount;++i) if(v.Vector[i] && v.Vector[i]->Flag->Enabled==1) ++count;
        if(count>=1 && o->Type->LimitProgress) {
            const float alternative=static_cast<float>(leaf::Get_Level_Hardpoint_Ratio_RO(o));
            float value=base>alternative?alternative:base;
            // NaN follows the original COMISS/J(A) paths and clamps to one.
            if(!(1.0f>value)) return 1.0f;
            if(!(value>0.0f)) value=0.0f;
            return value;
        }
    }
    return base;
}
REIMPL_REPLACE(0x140396470, Get_Clamped_Progress_BW);
}
